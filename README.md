# 891Adv - Yaesu FT-891 web remote for M5Stack Cardputer ADV

![YaesuAdv](docs/cover.jpg)

> **891Adv continues as [YaesuAdv](https://github.com/PaoloIU1OLR/YaesuAdv)**: same web remote, now also for
> FT-991/A, FTDX10, FTDX101 and FT-710 (beta), with automatic radio and baud-rate detection.

**891Adv** turns an M5Stack **Cardputer ADV** into a pocket remote for the **Yaesu FT-891**.
The Cardputer talks to the radio over a single USB cable (CAT) and serves a web page
that you open on a smartphone, tablet or PC. From the page you control the main
functions of the radio and **the whole FT-891 menu**, with readable names and values
instead of the small display and the MULTI knob.

by **IU1OLR** - YouTube [@iu1olr](https://youtube.com/@iu1olr)

> Status: **v0.4** - quick memories and Auto Information. v0.2 tested and working on a real FT-891 (USB CAT link, web control and menu).

## Screenshots

Tested on a real FT-891 (photos from the first tests, v0.1 / v0.2):

| Web page: bands and modes | Web page: radio menu | Cardputer: USB CAT test |
|---|---|---|
| <img src="docs/web_bands_modes.png" width="260"> | <img src="docs/web_radio_menu.png" width="260"> | <img src="docs/cardputer_usb_test.jpg" width="260"> |

## Features (v0.4)

**Web page** (no internet needed, works on the Cardputer's own WiFi):
- Large frequency display: tune with mouse wheel, drag up/down, step buttons or direct entry
- VFO A/B: A→B, B→A, swap, dial lock
- **6 quick memories**: custom buttons with name, frequency, mode and optional power (empty = keep the radio setting), saved on the Cardputer
- Band and mode buttons (LSB, USB, CW-U/L, AM, AM-N, FM, FM-N, DATA, RTTY)
- Meters: S-meter in RX, PO / SWR / ALC in TX
- Levels: power, AF, RF gain, squelch, mic gain
- RX: IPO/AMP, ATT, narrow, AGC, NB, DNR, DNF, manual notch, contour, APF, width, IF shift
- CW speed and pitch, VOX, external tuner and TUNE
- **Full menu (EX command)**: 16 groups, every item with its radio name, description and
  readable values; values are read from the radio and written immediately
- **Profiles**: save the whole menu to a `.json` file (e.g. "POTA SSB", "FT8") and load it back
- Quick memories, radio menu, CAT console and WiFi setup are collapsible sections
- **Auto Information** (AI1): changes made on the radio front panel show up immediately
- CAT console and WiFi setup (join your home network, `891adv.local`)
- **Italian / English**: IT/EN button in the page, same language as the Cardputer

**Cardputer screen**: startup screen, radio status, frequency and mode, network name,
password and page address. Press **S** or **OK** for settings: network name and
password, CAT baud rate, radio USB port, language (Italiano / English).

**Safety**: the firmware never puts the radio in transmit through CAT (TX1/TX2 blocked),
keeps DTR low, refuses changes to menu 05-06 (CAT RATE) and the 17-01 reset.

## Hardware

- M5Stack Cardputer ADV
- Yaesu FT-891
- USB cable from the Cardputer USB-C (host / OTG) to the USB port of the FT-891
  (an OTG adapter may be needed depending on the cable)

## Radio settings (FT-891 menu)

| Menu | Value |
|---|---|
| 05-06 CAT RATE | same as "Baud CAT" on the Cardputer (default 4800; 38400 is faster) |
| 05-08 CAT RTS | ENABLE |

## Install

Files in [`bin/`](bin) - also available on the [IU1OLR web flasher](https://paoloiu1olr.github.io/iu1olr-firmware/) (install from the browser or download for M5Launcher):

| File | Use |
|---|---|
| `891Adv_v0.4.bin` | app only - install with **M5Launcher** from the SD card |
| `891Adv_v0.4_merged.bin` | full image - write at address **0x0** (web flasher / esptool) |
| `891Adv_v0.3*.bin`, `891Adv_v0.2*.bin` | previous versions |
| `usb-test/891Adv_USBTest_v0.1.bin` / `_merged.bin` | USB link test: shows VID:PID, `ID;` answer and frequency |

**Note:** while 891Adv runs, the Cardputer USB-C works as USB **host**. To flash from a PC,
hold **G0** while plugging the cable in (download mode). Installing from SD with M5Launcher
is not affected.

## First use

1. Connect to the WiFi network **891Adv** (password **891adv73**).
2. Open **http://192.168.4.1**.
3. Optional: in the page, open "WiFi" and enter your home network; the Cardputer
   restarts and is reachable at **http://891adv.local** or at the IP shown on its screen.

## Build

Arduino IDE 2.x, board **M5Cardputer** (M5Stack ESP32 core 3.3.x), library M5Cardputer.

| Option | Value |
|---|---|
| Partition scheme | Huge APP (3MB No OTA/1MB SPIFFS) |
| USB CDC On Boot | Disabled |
| USB Mode | USB-OTG (TinyUSB) |

Sources: [`src/891Adv_v0.4`](src/891Adv_v0.4)
(`891Adv_v0.4.ino`, `cat.h` USB host + Yaesu CAT, `ui.h` Cardputer screens, `web.h` web page and menu table).

## License

Non-commercial use only: [PolyForm Noncommercial License 1.0.0](https://polyformproject.org/licenses/noncommercial/1.0.0/)
with additional conditions - see [LICENSE](LICENSE).
If you want to use, modify or redistribute substantial parts of this code, please contact me first
(GitHub [@PaoloIU1OLR](https://github.com/PaoloIU1OLR) or iu1oscarlimaradio@gmail.com) and share your changes with me.

If you like the project, a donation is welcome: [paypal.me/PaoloRendano](https://paypal.me/PaoloRendano)

73 de IU1OLR
