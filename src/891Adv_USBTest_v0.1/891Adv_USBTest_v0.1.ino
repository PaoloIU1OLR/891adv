/*
  891Adv_USBTest - IU1OLR
  Test di collegamento USB host: Cardputer ADV  <-->  Yaesu FT-891 (CP2105)

  Il Cardputer fa da USB host, apre una delle due porte del CP2105 della radio,
  la configura (4800 baud, 8N2, RTS on) e invia comandi CAT:
    - "ID;" alla connessione (l'FT-891 dovrebbe rispondere con il suo ID)
    - "FA;" ogni secondo (frequenza VFO-A)

  Tasti:
    a  = polling automatico FA; on/off
    f  = invia FA; una volta
    d  = invia ID;
    i  = cambia interfaccia CP2105 (0 <-> 1) per provare Enhanced/Standard
    b  = cambia baud (4800 / 9600 / 19200 / 38400)

  Impostazioni Arduino IDE (core esp32 3.x):
    Scheda:           M5Cardputer (o ESP32S3 Dev Module)
    USB CDC On Boot:  Disabled
    USB Mode:         USB-OTG (TinyUSB)
  ATTENZIONE: con questo sketch la USB-C del Cardputer fa da HOST, quindi
  per ricaricare un firmware va messo in download mode (tenere premuto G0
  mentre si collega il cavo al PC).

  Menu FT-891 da controllare:
    05-06 CAT RATE = 4800bps (o quello scelto col tasto b)
    05-08 CAT RTS  = Enable  (lo sketch tiene RTS alto)
*/

#include <M5Cardputer.h>
#include "usb/usb_host.h"
#include "usb/usb_helpers.h"
#include "freertos/semphr.h"
#include "freertos/stream_buffer.h"

#define APP_NAME     "891Adv"
#define APP_SUB      "Yaesu FT-891 Remote"
#define APP_VERSION  "v0.1 test USB"
#define APP_AUTHOR   "IU1OLR"

// ---------------- configurazione ----------------
static const uint32_t BAUDS[] = {4800, 9600, 19200, 38400};
static int baudIdx = 0;
static int wantIntf = 0;            // CP2105: 0 = Enhanced (attesa), 1 = Standard

// richieste vendor CP210x
#define CP_IFC_ENABLE    0x00
#define CP_SET_LINE_CTL  0x03
#define CP_SET_MHS       0x07
#define CP_SET_BAUDRATE  0x1E
#define CP_REQTYPE_OUT   0x41       // host->device, vendor, interface

// ---------------- stato USB ----------------
static volatile bool hostReady = false;
static volatile bool clientReady = false;
static usb_host_client_handle_t clientHdl = nullptr;
static volatile uint8_t newDevAddr = 0;
static volatile bool devGone = false;

static usb_device_handle_t devHdl = nullptr;
static bool intfClaimed = false;
static int curIntf = -1;
static uint8_t epIn = 0, epOut = 0;
static uint16_t mpsIn = 64;
static uint16_t vid = 0, pid = 0;
static uint8_t numIntf = 0;

static usb_transfer_t *ctrlXfer = nullptr, *inXfer = nullptr, *outXfer = nullptr;
static SemaphoreHandle_t ctrlSem, outSem, inStopSem;
static volatile usb_transfer_status_t ctrlStatus, outStatus;
static volatile bool inRunning = false;
static StreamBufferHandle_t rxStream;

// ---------------- stato app ----------------
static String usbState = "Avvio USB host...";
static String lastTx = "-";
static String lastRx = "-";
static String lastId = "-";
static String freqStr = "-";
static String cfgErr = "";
static bool autoPoll = true;
static uint32_t lastPoll = 0;
static uint32_t rxCount = 0, txCount = 0;
static String rxLine;

M5Canvas canvas(&M5Cardputer.Display);

// ================= task USB =================
static void usbLibTask(void *) {
  usb_host_config_t cfg = {};
  cfg.skip_phy_setup = false;
  cfg.intr_flags = ESP_INTR_FLAG_LEVEL1;
  if (usb_host_install(&cfg) != ESP_OK) {
    usbState = "ERRORE usb_host_install";
    vTaskDelete(nullptr);
  }
  hostReady = true;
  while (true) {
    uint32_t flags = 0;
    usb_host_lib_handle_events(portMAX_DELAY, &flags);
    if (flags & USB_HOST_LIB_EVENT_FLAGS_NO_CLIENTS) usb_host_device_free_all();
  }
}

static void clientEventCb(const usb_host_client_event_msg_t *msg, void *) {
  if (msg->event == USB_HOST_CLIENT_EVENT_NEW_DEV) {
    newDevAddr = msg->new_dev.address;
  } else if (msg->event == USB_HOST_CLIENT_EVENT_DEV_GONE) {
    devGone = true;
  }
}

static void usbClientTask(void *) {
  while (!hostReady) vTaskDelay(pdMS_TO_TICKS(10));
  usb_host_client_config_t c = {};
  c.is_synchronous = false;
  c.max_num_event_msg = 5;
  c.async.client_event_callback = clientEventCb;
  c.async.callback_arg = nullptr;
  if (usb_host_client_register(&c, &clientHdl) != ESP_OK) {
    usbState = "ERRORE client_register";
    vTaskDelete(nullptr);
  }
  clientReady = true;
  while (true) usb_host_client_handle_events(clientHdl, portMAX_DELAY);
}

// ================= callback transfer =================
static void ctrlCb(usb_transfer_t *t) { ctrlStatus = t->status; xSemaphoreGive(ctrlSem); }
static void outCb(usb_transfer_t *t)  { outStatus = t->status;  xSemaphoreGive(outSem); }

static void inCb(usb_transfer_t *t) {
  if (t->status == USB_TRANSFER_STATUS_COMPLETED && t->actual_num_bytes > 0) {
    xStreamBufferSend(rxStream, t->data_buffer, t->actual_num_bytes, 0);
  }
  if (inRunning && t->status == USB_TRANSFER_STATUS_COMPLETED) {
    if (usb_host_transfer_submit(t) == ESP_OK) return;
  }
  inRunning = false;
  xSemaphoreGive(inStopSem);
}

// ================= CP210x =================
static bool cpCtrl(uint8_t req, uint16_t value, const uint8_t *data, uint16_t len) {
  usb_setup_packet_t *s = (usb_setup_packet_t *)ctrlXfer->data_buffer;
  s->bmRequestType = CP_REQTYPE_OUT;
  s->bRequest = req;
  s->wValue = value;
  s->wIndex = (uint16_t)curIntf;
  s->wLength = len;
  if (len) memcpy(ctrlXfer->data_buffer + sizeof(usb_setup_packet_t), data, len);
  ctrlXfer->num_bytes = sizeof(usb_setup_packet_t) + len;
  ctrlXfer->device_handle = devHdl;
  ctrlXfer->bEndpointAddress = 0;
  ctrlXfer->callback = ctrlCb;
  ctrlXfer->context = nullptr;
  ctrlXfer->timeout_ms = 1000;
  if (usb_host_transfer_submit_control(clientHdl, ctrlXfer) != ESP_OK) return false;
  if (xSemaphoreTake(ctrlSem, pdMS_TO_TICKS(1500)) != pdTRUE) return false;
  return ctrlStatus == USB_TRANSFER_STATUS_COMPLETED;
}

static bool cpConfigure() {
  bool ok = true;
  ok &= cpCtrl(CP_IFC_ENABLE, 0x0001, nullptr, 0);
  uint32_t b = BAUDS[baudIdx];
  uint8_t bb[4] = {(uint8_t)b, (uint8_t)(b >> 8), (uint8_t)(b >> 16), (uint8_t)(b >> 24)};
  ok &= cpCtrl(CP_SET_BAUDRATE, 0, bb, 4);
  ok &= cpCtrl(CP_SET_LINE_CTL, 0x0802, nullptr, 0);  // 8 bit, no parity, 2 stop
  ok &= cpCtrl(CP_SET_MHS, 0x0302, nullptr, 0);       // RTS on, DTR off (evita PTT/keying)
  return ok;
}

// ================= apertura / chiusura =================
static void stopIn() {
  if (!inRunning) return;
  inRunning = false;
  usb_host_endpoint_halt(devHdl, epIn);
  usb_host_endpoint_flush(devHdl, epIn);
  xSemaphoreTake(inStopSem, pdMS_TO_TICKS(500));
  usb_host_endpoint_clear(devHdl, epIn);
}

static void closeInterface() {
  if (!devHdl) return;
  stopIn();
  if (intfClaimed) usb_host_interface_release(clientHdl, devHdl, curIntf);
  intfClaimed = false;
  curIntf = -1;
}

static bool openInterface(int n) {
  const usb_config_desc_t *cd;
  if (usb_host_get_active_config_descriptor(devHdl, &cd) != ESP_OK) { cfgErr = "no config desc"; return false; }
  int off = 0;
  const usb_intf_desc_t *id = usb_parse_interface_descriptor(cd, n, 0, &off);
  if (!id) { cfgErr = "interfaccia " + String(n) + " assente"; return false; }

  epIn = epOut = 0;
  for (int i = 0; i < id->bNumEndpoints; i++) {
    int eoff = off;
    const usb_ep_desc_t *ep = usb_parse_endpoint_descriptor_by_index(id, i, cd->wTotalLength, &eoff);
    if (!ep) continue;
    if ((ep->bmAttributes & 0x03) != USB_BM_ATTRIBUTES_XFER_BULK) continue;
    if (ep->bEndpointAddress & 0x80) { epIn = ep->bEndpointAddress; mpsIn = ep->wMaxPacketSize & 0x7FF; }
    else epOut = ep->bEndpointAddress;
  }
  if (!epIn || !epOut) { cfgErr = "endpoint bulk non trovati"; return false; }

  if (usb_host_interface_claim(clientHdl, devHdl, n, 0) != ESP_OK) { cfgErr = "claim fallito"; return false; }
  intfClaimed = true;
  curIntf = n;

  if (!cpConfigure()) cfgErr = "config CP210x KO"; else cfgErr = "";

  inXfer->device_handle = devHdl;
  inXfer->bEndpointAddress = epIn;
  inXfer->callback = inCb;
  inXfer->context = nullptr;
  inXfer->num_bytes = mpsIn;
  inXfer->timeout_ms = 0;
  inRunning = true;
  if (usb_host_transfer_submit(inXfer) != ESP_OK) { inRunning = false; cfgErr = "submit IN fallito"; return false; }
  return true;
}

static void openDevice(uint8_t addr) {
  if (usb_host_device_open(clientHdl, addr, &devHdl) != ESP_OK) {
    usbState = "ERRORE device_open";
    devHdl = nullptr;
    return;
  }
  const usb_device_desc_t *dd;
  usb_host_get_device_descriptor(devHdl, &dd);
  vid = dd->idVendor;
  pid = dd->idProduct;
  const usb_config_desc_t *cd;
  usb_host_get_active_config_descriptor(devHdl, &cd);
  numIntf = cd->bNumInterfaces;

  if (openInterface(wantIntf)) usbState = "Connesso";
  else usbState = "Device visto, porta KO";
}

static void closeDevice() {
  closeInterface();
  if (devHdl) usb_host_device_close(clientHdl, devHdl);
  devHdl = nullptr;
  vid = pid = 0;
  numIntf = 0;
}

// ================= CAT =================
static bool catSend(const char *cmd) {
  if (!devHdl || !intfClaimed) return false;
  size_t n = strlen(cmd);
  memcpy(outXfer->data_buffer, cmd, n);
  outXfer->num_bytes = n;
  outXfer->device_handle = devHdl;
  outXfer->bEndpointAddress = epOut;
  outXfer->callback = outCb;
  outXfer->context = nullptr;
  outXfer->timeout_ms = 1000;
  if (usb_host_transfer_submit(outXfer) != ESP_OK) return false;
  if (xSemaphoreTake(outSem, pdMS_TO_TICKS(1500)) != pdTRUE) return false;
  if (outStatus != USB_TRANSFER_STATUS_COMPLETED) return false;
  lastTx = cmd;
  txCount++;
  return true;
}

static String fmtFreq(const String &digits) {
  long hz = digits.toInt();
  char buf[20];
  snprintf(buf, sizeof(buf), "%ld.%03ld.%03ld", hz / 1000000, (hz / 1000) % 1000, hz % 1000);
  return String(buf);
}

static void handleResponse(const String &r) {
  lastRx = r;
  if (r.startsWith("FA") && r.length() >= 11) freqStr = fmtFreq(r.substring(2, r.length() - 1));
  else if (r.startsWith("ID")) lastId = r;
}

static void pumpRx() {
  uint8_t buf[64];
  size_t n;
  while ((n = xStreamBufferReceive(rxStream, buf, sizeof(buf), 0)) > 0) {
    rxCount += n;
    for (size_t i = 0; i < n; i++) {
      char c = (char)buf[i];
      if (c < 32 && c != ';') continue;
      rxLine += c;
      if (c == ';') { handleResponse(rxLine); rxLine = ""; }
      if (rxLine.length() > 60) rxLine = "";
    }
  }
}

// ================= display =================
static void drawScreen() {
  canvas.fillSprite(BLACK);
  canvas.setTextSize(1);
  canvas.setCursor(0, 0);
  canvas.setTextColor(ORANGE);
  canvas.println("891Adv - test USB CAT");
  canvas.setTextColor(WHITE);
  canvas.printf("USB: %s\n", usbState.c_str());
  if (vid) canvas.printf("VID:PID %04X:%04X  intf:%d/%d\n", vid, pid, curIntf, numIntf);
  else canvas.println("VID:PID ----:----");
  canvas.printf("EP in %02X out %02X  %lu baud 8N2\n", epIn, epOut, (unsigned long)BAUDS[baudIdx]);
  if (cfgErr.length()) { canvas.setTextColor(RED); canvas.printf("! %s\n", cfgErr.c_str()); canvas.setTextColor(WHITE); }
  canvas.printf("TX(%lu): %s\n", (unsigned long)txCount, lastTx.c_str());
  canvas.printf("RX(%lu): %s\n", (unsigned long)rxCount, lastRx.c_str());
  canvas.printf("ID: %s\n", lastId.c_str());
  canvas.setTextColor(GREEN);
  canvas.setTextSize(2);
  canvas.printf("%s\n", freqStr.c_str());
  canvas.setTextSize(1);
  canvas.setTextColor(DARKGREY);
  canvas.printf("a:auto %s f:FA d:ID i:intf b:baud", autoPoll ? "ON" : "off");
  canvas.pushSprite(0, 0);
}

// ================= splash (stile nanoAdv) =================
#define C_SPL_BG 0x0006
#define C_DIM    0x8C51
#define C_TXT    0xFFFF
#define C_BAD    0xF9A6
#define C_AC     0xFEA0
#define C_AC2    0x06DF

static uint16_t hue565(float h) {          // h 0..1 -> colore saturo
  float r, g, b; int i = (int)(h * 6) % 6; float f = h * 6 - (int)(h * 6);
  switch (i) {
    case 0: r = 1; g = f; b = 0; break;     case 1: r = 1 - f; g = 1; b = 0; break;
    case 2: r = 0; g = 1; b = f; break;     case 3: r = 0; g = 1 - f; b = 1; break;
    case 4: r = f; g = 0; b = 1; break;     default: r = 1; g = 0; b = 1 - f; break;
  }
  return M5Cardputer.Display.color565(r * 255, g * 255, b * 255);
}

static void splashDraw() {
  auto &d = M5Cardputer.Display;
  d.startWrite();
  d.fillScreen(C_SPL_BG);
  // fasce arcobaleno sopra e sotto
  for (int x = 0; x < 240; x++) {
    uint16_t c = hue565(x / 240.0f);
    d.drawFastVLine(x, 0, 4, c);
    d.drawFastVLine(x, 131, 4, c);
  }
  // portante RF stilizzata con modulazione d'ampiezza
  int py = -1;
  for (int x = 6; x < 234; x++) {
    float env = 0.35f + 0.65f * fabsf(sinf((x - 6) * 3.14159f / 114.0f));
    int y = 96 + (int)(9 * env * sinf(x * 0.45f));
    if (py >= 0) d.drawLine(x - 1, py, x, y, hue565(0.13f + 0.5f * (x / 240.0f)));
    py = y;
  }
  // titolo "891ADV" lettera per lettera
  d.setFont(&fonts::FreeSansBold18pt7b);
  d.setTextDatum(top_left);
  const char *title = "891ADV";
  const uint16_t cols[] = {0xFEA0, 0xFD20, 0xFB4B, 0xF81F, 0x07FF, 0x06DF};
  int w = d.textWidth(title), x = (240 - w) / 2;
  for (int i = 0; title[i]; i++) {
    char ch[2] = {title[i], 0};
    d.setTextColor(0x0000);
    d.drawString(ch, x + 2, 12);           // ombra
    d.setTextColor(cols[i]);
    d.drawString(ch, x, 10);
    x += d.textWidth(ch);
  }
  d.setTextDatum(top_center);
  d.setFont(&fonts::FreeSansBold9pt7b);
  d.setTextColor(C_AC2);
  d.drawString("remote FT-891", 120, 46);
  d.setFont(&fonts::Font2);
  d.setTextColor(C_DIM);
  d.drawString("de", 88, 68);
  d.setFont(&fonts::FreeSansBold9pt7b);
  d.setTextColor(C_AC);
  d.drawString("IU1OLR", 136, 66);
  d.setTextDatum(top_left);
  d.setFont(&fonts::Font0);
  d.endWrite();
}

static void splashStatus(const String &s, uint16_t col = C_TXT) {
  auto &d = M5Cardputer.Display;
  d.fillRect(0, 112, 240, 18, C_SPL_BG);
  d.setFont(&fonts::Font2);
  d.setTextDatum(top_center);
  d.setTextColor(col, C_SPL_BG);
  d.drawString(s, 120, 114);
  d.setTextDatum(top_left);
  d.setFont(&fonts::Font0);
}

// ================= setup / loop =================
void setup() {
  auto cfg = M5.config();
  M5Cardputer.begin(cfg, true);
  // come nanoAdv: si tiene la rotazione della libreria, se verticale si gira
  if (M5Cardputer.Display.width() < M5Cardputer.Display.height())
    M5Cardputer.Display.setRotation((M5Cardputer.Display.getRotation() + 1) & 3);
  M5Cardputer.Display.setBrightness(120);
  uint32_t tSplash = millis();
  splashDraw();
  splashStatus("Avvio " APP_VERSION "...");
  canvas.createSprite(M5Cardputer.Display.width(), M5Cardputer.Display.height());

  ctrlSem = xSemaphoreCreateBinary();
  outSem = xSemaphoreCreateBinary();
  inStopSem = xSemaphoreCreateBinary();
  rxStream = xStreamBufferCreate(1024, 1);

  xTaskCreatePinnedToCore(usbLibTask, "usbLib", 4096, nullptr, 5, nullptr, 0);
  xTaskCreatePinnedToCore(usbClientTask, "usbCli", 4096, nullptr, 5, nullptr, 0);
  while (!clientReady) delay(10);

  usb_host_transfer_alloc(64 + sizeof(usb_setup_packet_t), 0, &ctrlXfer);
  usb_host_transfer_alloc(64, 0, &inXfer);
  usb_host_transfer_alloc(64, 0, &outXfer);

  usbState = "In attesa della radio...";
  splashStatus("Avvio USB host...");
  delay(300);
  splashStatus("Collega l'FT-891 alla USB-C", C_AC);
  while (millis() - tSplash < 2500) delay(20);
}

void loop() {
  M5Cardputer.update();

  // eventi USB
  if (newDevAddr) {
    uint8_t a = newDevAddr;
    newDevAddr = 0;
    devGone = false;
    openDevice(a);
    if (intfClaimed) { delay(100); catSend("ID;"); }
  }
  if (devGone) {
    devGone = false;
    closeDevice();
    usbState = "Radio scollegata";
    freqStr = "-";
  }

  // tastiera
  if (M5Cardputer.Keyboard.isChange() && M5Cardputer.Keyboard.isPressed()) {
    auto st = M5Cardputer.Keyboard.keysState();
    for (auto c : st.word) {
      if (c == 'a') autoPoll = !autoPoll;
      else if (c == 'f') catSend("FA;");
      else if (c == 'd') catSend("ID;");
      else if (c == 'i' && devHdl) {
        wantIntf = wantIntf ? 0 : 1;
        closeInterface();
        usbState = openInterface(wantIntf) ? "Connesso" : "Porta KO";
      } else if (c == 'b') {
        baudIdx = (baudIdx + 1) % (sizeof(BAUDS) / sizeof(BAUDS[0]));
        if (intfClaimed) { if (!cpConfigure()) cfgErr = "config CP210x KO"; else cfgErr = ""; }
      }
    }
  }

  // polling
  if (autoPoll && intfClaimed && millis() - lastPoll > 1000) {
    lastPoll = millis();
    catSend("FA;");
  }

  pumpRx();

  static uint32_t lastDraw = 0;
  if (millis() - lastDraw > 200) { lastDraw = millis(); drawScreen(); }
  delay(5);
}
