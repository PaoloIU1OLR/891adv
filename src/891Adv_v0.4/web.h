// ============================================================================
//  web.h  -  891Adv  -  IU1OLR
//  Italiano / English: pulsante IT/EN in alto (stessa lingua del Cardputer).
//  Memorie rapide: 6 pulsanti personalizzabili (sezione richiudibile).
//  Pagina web completa (servita dal Cardputer ADV). Nessuna libreria esterna:
//  funziona anche in modalita' Access Point senza internet.
//  Contiene la tabella del menu dell'FT-891 (comando EX) con nomi come sulla
//  radio, descrizione in italiano e valori leggibili.
// ============================================================================
#pragma once

static const char WEB_PAGE[] = R"HTMLPAGE(<!DOCTYPE html>
<html lang="it"><head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1">
<title>891Adv - FT-891</title>
<style>
:root{--bg:#0b0e13;--pn:#151a22;--pn2:#1d2430;--tx:#e6e9ef;--dim:#8b93a3;--ac:#ffd400;--ac2:#00d8ff;--ok:#2ecc71;--bad:#ff4d4d}
*{box-sizing:border-box}body{margin:0;background:var(--bg);color:var(--tx);font:15px/1.35 system-ui,-apple-system,Segoe UI,Roboto,sans-serif}
header{display:flex;align-items:center;gap:12px;padding:10px 14px;background:var(--pn);position:sticky;top:0;z-index:5}
header b{font-size:19px}#dot{width:12px;height:12px;border-radius:50%;background:var(--bad);flex:none}
#msg{color:var(--dim);flex:1;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
#txb{display:none;background:var(--bad);color:#fff;border-radius:6px;padding:2px 8px;font-weight:700}
main{display:grid;grid-template-columns:1fr 380px;gap:12px;padding:12px}
@media(max-width:950px){main{grid-template-columns:1fr}}
.card{background:var(--pn);border-radius:12px;padding:12px;margin-bottom:12px}
button{background:var(--pn2);color:var(--tx);border:1px solid #2c3544;border-radius:9px;padding:8px 10px;font-size:14px;cursor:pointer}
button.on{background:#0b5f87;border-color:#1586bb}button:active{transform:scale(.97)}button.w{width:100%}
button.warn{border-color:#8a5a00}
h3{margin:4px 0 8px;font-size:14px;color:var(--dim);text-transform:uppercase;letter-spacing:.06em}
.row{display:flex;gap:6px;margin:6px 0;align-items:center;flex-wrap:wrap}
input,select{background:#0b0e13;color:var(--tx);border:1px solid #2c3544;border-radius:8px;padding:7px;font-size:14px;width:100%}
input[type=range]{padding:0;border:0;background:none;accent-color:var(--ac2)}
label{font-size:12px;color:var(--dim)}
.g2{display:grid;grid-template-columns:1fr 1fr;gap:6px}.g3{display:grid;grid-template-columns:repeat(3,1fr);gap:6px}
.g4{display:grid;grid-template-columns:repeat(4,1fr);gap:6px}.g6{display:grid;grid-template-columns:repeat(6,1fr);gap:5px}
@media(max-width:500px){.g6{grid-template-columns:repeat(4,1fr)}}
#freq{font:700 46px/1.1 ui-monospace,Consolas,monospace;color:var(--ac);text-align:center;letter-spacing:1px;user-select:none;cursor:ns-resize;touch-action:none}
#mode{color:var(--ac2);font-weight:700;text-align:center;font-size:18px}
#fb{color:var(--dim);text-align:center;font-family:ui-monospace,Consolas,monospace}
.meter{height:14px;background:#06080b;border-radius:7px;overflow:hidden;margin:3px 0 8px}
.meter div{height:100%;width:0;background:linear-gradient(90deg,#2ecc71,#ffd400 60%,#ff4d4d);transition:width .15s}
.sl{display:grid;grid-template-columns:92px 1fr 64px;gap:8px;align-items:center;margin:5px 0}
.sl span{text-align:right;font-family:ui-monospace,Consolas,monospace;color:var(--ac2)}
pre{background:#06080b;border-radius:8px;padding:8px;height:200px;overflow:auto;font-size:12px;margin:6px 0;white-space:pre-wrap}
details{margin-top:10px}summary{cursor:pointer;color:var(--ac2);font-weight:600;padding:4px 0}
.note{font-size:12px;color:var(--dim)}
.tabs{display:flex;gap:5px;flex-wrap:wrap;margin-bottom:8px}.tabs button{padding:6px 9px;font-size:13px}
.mi{display:grid;grid-template-columns:1fr 170px;gap:8px;align-items:center;padding:7px 4px;border-bottom:1px solid #222a36}
.mi b{font-size:13px;font-family:ui-monospace,Consolas,monospace}.mi small{display:block;color:var(--dim);font-size:12px}
.mi .chg{color:var(--ac)}
.pb{padding:7px 6px;line-height:1.2}.pb b{display:block;font-size:15px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}.pb small{color:var(--dim);font-size:12px}
.pb.on small{color:#cfe9f5}
.prow{display:grid;grid-template-columns:30px 1.2fr 1fr 1fr 80px auto auto;gap:5px;align-items:center;margin:6px 0}
.prow b{color:var(--ac);font-family:ui-monospace,Consolas,monospace}
@media(max-width:640px){.prow{grid-template-columns:30px 1fr 1fr 1fr;padding-bottom:7px;border-bottom:1px solid #222a36}
.prow .pn{grid-column:2/4}.prow .pf{grid-column:4}.prow .pm{grid-column:2;grid-row:2}.prow .pp{grid-column:3;grid-row:2}
.prow .pr{grid-column:4;grid-row:2;padding:8px 4px}.prow .px{grid-column:1;grid-row:2;padding:7px 0}}
@media(max-width:500px){.mi{grid-template-columns:1fr}}
</style></head><body>
<header><div id="dot"></div><b>891Adv</b><span id="msg">...</span><span id="txb">TX</span><button id="bLang" onclick="setLang(lang=='en'?'it':'en')" style="padding:4px 9px">EN</button></header>
<main>
<section>
 <div class="card">
  <div id="freq" title="rotella o trascina su/giu' per sintonizzare">--.---.---</div>
  <div id="mode">-</div>
  <div id="fb">VFO-B -</div>
  <div class="row" style="justify-content:center">
   <button onclick="tune(-1)">&laquo;</button>
   <select id="step" style="width:auto"><option value="10">10 Hz</option><option value="100" selected>100 Hz</option><option value="500">500 Hz</option><option value="1000">1 kHz</option><option value="5000">5 kHz</option><option value="10000">10 kHz</option></select>
   <button onclick="tune(1)">&raquo;</button>
   <input id="iF" style="width:130px" inputmode="decimal" placeholder="MHz o kHz" onkeydown="if(event.key=='Enter')setF()">
   <button onclick="setF()">Vai</button>
  </div>
  <div class="g4"><button onclick="vfo('AB;')">A &rarr; B</button><button onclick="vfo('BA;')">B &rarr; A</button><button onclick="vfo('SV;')">A &harr; B</button><button id="bLK" onclick="tog('LK')">Lock</button></div>
 </div>

 <div class="card">
  <details id="pdet" style="margin-top:0"><summary>Memorie rapide</summary>
   <div class="g3" id="pbtn" style="margin-top:8px"></div>
   <div class="row"><button id="pEditB" onclick="pEdit(!pEditing)">Modifica</button></div>
   <div id="pedit" style="display:none"></div>
  </details>
 </div>

 <div class="card">
  <h3>Bande</h3><div class="g6" id="bands"></div>
  <h3 style="margin-top:12px">Modo</h3><div class="g6" id="modes"></div>
 </div>

 <div class="card">
  <h3>Misure</h3>
  <div id="mRX"><label>S-meter <span id="vS"></span></label><div class="meter"><div id="mS"></div></div></div>
  <div id="mTX" style="display:none">
   <label>Potenza (PO)</label><div class="meter"><div id="mPO"></div></div>
   <label>SWR</label><div class="meter"><div id="mSWR"></div></div>
   <label>ALC</label><div class="meter"><div id="mALC"></div></div>
  </div>
  <p class="note">Valori grezzi della radio (0-255): l'S-meter in unita' S e' indicativo.</p>
 </div>

 <div class="card">
  <details id="mdet" style="margin-top:0"><summary>Menu radio</summary>
  <div class="tabs" id="mtabs"></div>
  <div class="row"><button onclick="readGroup(curG)">Rileggi gruppo</button><button onclick="backup()">Salva profilo (file)</button>
   <button onclick="$('fRest').click()">Carica profilo</button><input type="file" id="fRest" accept=".json" style="display:none" onchange="restore(this)"></div>
  <p class="note" id="mnote"></p>
  <div id="mlist"></div>
  </details>
 </div>
</section>

<aside>
 <div class="card">
  <h3>Livelli</h3><div id="sliders"></div>
 </div>
 <div class="card">
  <h3>Ricezione</h3>
  <div class="g3" id="tg1"></div>
  <h3 style="margin-top:12px">AGC</h3><div class="g3" id="agc"></div>
  <h3 style="margin-top:12px">DSP e filtri</h3><div class="g3" id="tg2"></div>
  <div id="sliders2" style="margin-top:8px"></div>
 </div>
 <div class="card">
  <h3>CW, VOX, tuner</h3>
  <div class="g3" id="tg3"></div>
  <div id="sliders3" style="margin-top:8px"></div>
 </div>
 <div class="card">
  <details><summary>Console CAT</summary>
   <pre id="con"></pre>
   <div class="row"><input id="iC" placeholder="comando (es. FA; MD0; EX0506;)" onkeydown="if(event.key=='Enter')sendC()"><button onclick="sendC()">Invia</button></div>
   <p class="note">La trasmissione (TX1/TX2), il cambio di 05-06 e il reset 17-01 sono bloccati.</p>
  </details>
  <details><summary>WiFi</summary>
   <p class="note" id="wInfo"></p>
   <button class="w" onclick="wscan()">Cerca reti</button>
   <div id="wList" style="margin:6px 0"></div>
   <label>Rete (SSID)</label><input id="wS"><label>Password</label><input id="wP" type="password">
   <div class="g2" style="margin-top:6px"><button onclick="wsave()">Salva e riavvia</button><button onclick="if(confirm(L('Dimenticare la rete salvata?')))api('wifi?forget=1')">Dimentica</button></div>
  </details>
  <p class="note" id="fwv"></p>
 </div>
</aside>
</main>
<script>
const $=id=>document.getElementById(id);
const P=(n,d)=>String(Math.abs(Math.round(n))).padStart(d,'0');
const sleep=ms=>new Promise(r=>setTimeout(r,ms));
let st={},conFrom=0,curG=0,exv={},exg=-1,dragging=null;
// ---------- lingua IT / EN ----------
let lang='it';
const EN={'rotella o trascina su/giu\' per sintonizzare':'mouse wheel or drag up/down to tune','MHz o kHz':'MHz or kHz','Vai':'Go',
 'Bande':'Bands','Modo':'Mode','Misure':'Meters','Potenza (PO)':'Power (PO)',
 'Valori grezzi della radio (0-255): l\'S-meter in unita\' S e\' indicativo.':'Raw radio values (0-255): the S-meter in S units is approximate.',
 'Menu radio':'Radio menu','Rileggi gruppo':'Read group again','Salva profilo (file)':'Save profile (file)','Carica profilo':'Load profile',
 'Livelli':'Levels','Ricezione':'Receive','DSP e filtri':'DSP and filters','CW, VOX, tuner':'CW, VOX, tuner',
 'comando (es. FA; MD0; EX0506;)':'command (e.g. FA; MD0; EX0506;)','Invia':'Send',
 'La trasmissione (TX1/TX2), il cambio di 05-06 e il reset 17-01 sono bloccati.':'Transmit (TX1/TX2), changing 05-06 and the 17-01 reset are blocked.',
 'Console CAT':'CAT console','Memorie rapide':'Quick memories','Modifica':'Edit','Chiudi modifica':'Close editor','vuota':'empty',
 'Nome':'Name','Da radio':'From radio','Salva memorie':'Save memories','Memorie salvate':'Memories saved','Errore di salvataggio':'Save error',
 'Frequenza non valida: memoria ':'Invalid frequency: memory ','Potenza 5-100 W o vuota: memoria ':'Power 5-100 W or empty: memory ',
 'Potenza vuota = resta quella della radio. "Da radio" copia frequenza e modo attuali.':'Empty power = keep the radio setting. "From radio" copies the current frequency and mode.','Cerca reti':'Scan networks','Rete (SSID)':'Network (SSID)','Salva e riavvia':'Save and restart','Dimentica':'Forget',
 'Dimenticare la rete salvata?':'Forget the saved network?',
 'Potenza W':'Power W','Volume AF':'AF volume','Larghezza':'Width','NB livello':'NB level','NR livello':'NR level','CW velocita\'':'CW speed',
 'Avviare l\'accordatura del tuner esterno? La radio trasmette una portante.':'Start tuning with the external tuner? The radio transmits a carrier.',
 '05-06 CAT RATE va cambiato dalla radio (e poi nelle impostazioni del Cardputer).':'05-06 CAT RATE must be changed on the radio (and then in the Cardputer settings).',
 'Lettura di tutto il menu dalla radio...':'Reading the whole menu from the radio...','Errore di lettura':'Read error',
 'Nome del profilo (es. POTA SSB, FT8, CW portatile):':'Profile name (e.g. POTA SSB, FT8, portable CW):','Profilo salvato: ':'Profile saved: ',
 'File non valido':'Invalid file','Caricare il profilo':'Load profile','CAT RATE / TOT / RTS non vengono toccati.':'CAT RATE / TOT / RTS are not changed.',
 'Scrittura ':'Writing ','Profilo caricato. Rilettura...':'Profile loaded. Reading back...','Profilo caricato:':'Profile loaded:',
 'Ricerca...':'Scanning...','Salvato. Il Cardputer si riavvia e si collega a ':'Saved. The Cardputer restarts and joins ',
 '. Poi apri http://891adv.local oppure l\'IP che compare sul Cardputer.':'. Then open http://891adv.local or the IP shown on the Cardputer.',
 'FT-891 collegato':'FT-891 connected','Nessuna risposta CAT':'No CAT reply','controlla menu 05-06 e 05-08':'check menu 05-06 and 05-08',
 'Radio non collegata alla USB-C del Cardputer':'Radio not connected to the Cardputer USB-C',
 'Scegli un gruppo: i valori vengono letti dalla radio. Ogni modifica e\' scritta subito.':'Choose a group: values are read from the radio. Every change is written immediately.'};
const L=t=>lang=='en'&&EN[t]!=null?EN[t]:t;
const NOTR='script,#con,#mlist,#pbtn,#pedit,#pEditB,#wList,#msg,#freq,#mode,#fb,#vS,#mnote,#fwv,#wInfo,#mtabs,.sl span,#bLang';
const ORIG=new WeakMap();
function applyLang(l){
 lang=l;document.documentElement.lang=l;
 const w=document.createTreeWalker(document.body,NodeFilter.SHOW_TEXT);let n;
 while(n=w.nextNode()){if(n.parentNode.closest(NOTR))continue;
  if(!ORIG.has(n))ORIG.set(n,n.nodeValue);const o=ORIG.get(n),k=o.trim();if(!k)continue;
  n.nodeValue=(lang=='en'&&EN[k]!=null)?o.replace(k,EN[k]):o}
 document.querySelectorAll('[placeholder],[title]').forEach(e=>['placeholder','title'].forEach(a=>{if(!e.hasAttribute(a)||e.closest(NOTR))return;
  const ka='o'+a;if(e.dataset[ka]==null)e.dataset[ka]=e.getAttribute(a);const o=e.dataset[ka];e.setAttribute(a,lang=='en'&&EN[o]!=null?EN[o]:o)}));
 $('bLang').textContent=lang=='en'?'IT':'EN';
 $('mnote').textContent=L('Scegli un gruppo: i valori vengono letti dalla radio. Ogni modifica e\' scritta subito.');
 if(typeof mkTabs=='function'){mkTabs();renderMenu(true)}
 if(typeof pRender=='function')pRender();
}
function setLang(l){api('lang?l='+l);applyLang(l)}

async function api(p){try{const r=await fetch('/api/'+p);return await r.json()}catch(e){return null}}
function cmd(s,r){let q='cmd?';if(s)q+='s='+encodeURIComponent(s);if(r)q+=(s?'&':'')+'r='+encodeURIComponent(r);return api(q)}
function sendC(){const v=$('iC').value.trim();if(v){api('cmd?q='+encodeURIComponent(v));$('iC').value=''}}
function fmtF(hz){const s=P(hz,9);return (+s.slice(0,3))+'.'+s.slice(3,6)+'.'+s.slice(6)}

// ---------- frequenza ----------
function setHz(hz){hz=Math.max(30000,Math.min(56000000,Math.round(hz)));st.fa=hz;$('freq').textContent=fmtF(hz);cmd('FA'+P(hz,9)+';','FA;')}
let tuneT=0,tuneAcc=0;
function tune(n){const s=+$('step').value;const base=Math.round((st.fa||0)/s)*s;setHz(base+n*s)}
function setF(){let v=parseFloat($('iF').value.replace(',','.'));if(!v)return;setHz(v<100?v*1e6:v*1e3);$('iF').value=''}
$('freq').addEventListener('wheel',e=>{e.preventDefault();tune(e.deltaY<0?1:-1)},{passive:false});
let ty=null;$('freq').addEventListener('pointerdown',e=>{ty=e.clientY;$('freq').setPointerCapture(e.pointerId)});
$('freq').addEventListener('pointermove',e=>{if(ty==null)return;const d=ty-e.clientY;if(Math.abs(d)>12){tune(d>0?1:-1);ty=e.clientY}});
$('freq').addEventListener('pointerup',()=>ty=null);
function vfo(c){cmd(c,'FA;,FB;,MD0;')}

// ---------- bande e modi ----------
const BANDS=[["160",0,1800000,2000000],["80",1,3500000,4000000],["40",3,7000000,7300000],["30",4,10100000,10150000],["20",5,14000000,14350000],["17",6,18068000,18168000],
 ["15",7,21000000,21450000],["12",8,24890000,24990000],["10",9,28000000,29700000],["6",10,50000000,54000000],["GEN",11,0,0],["MW",12,0,0]];
const MODES=[["LSB","1"],["USB","2"],["CW-U","3"],["CW-L","7"],["AM","5"],["AM-N","D"],["FM","4"],["FM-N","B"],["DATA-U","C"],["DATA-L","8"],["RTTY-L","6"],["RTTY-U","9"],["DATA-FM","A"]];
const MN={};MODES.forEach(m=>MN[m[1]]=m[0]);
BANDS.forEach(b=>{const e=document.createElement('button');e.textContent=b[0];e.onclick=()=>cmd('BS'+P(b[1],2)+';','FA;,MD0;');b.el=e;$('bands').appendChild(e)});
MODES.forEach(m=>{const e=document.createElement('button');e.textContent=m[0];e.onclick=()=>cmd('MD0'+m[1]+';','MD0;,SH0;,NA0;');m.el=e;$('modes').appendChild(e)});

// ---------- controlli ----------
// slider: [etichetta, chiave stato, min, max, passo, set(v), lettura, mostra(v)]
const SL1=[["Potenza W","pc",5,100,1,v=>'PC'+P(v,3)+';','PC;'],["Volume AF","ag",0,255,1,v=>'AG0'+P(v,3)+';','AG0;'],["RF gain","rg",0,100,1,v=>'RG0'+P(v,3)+';','RG0;'],
 ["Squelch","sq",0,100,1,v=>'SQ0'+P(v,3)+';','SQ0;'],["Mic gain","mg",0,100,1,v=>'MG'+P(v,3)+';','MG;']];
const SL2=[["Larghezza","sh",0,21,1,v=>'SH0'+P(v,2)+';','SH0;',v=>'#'+v],["IF shift","is",-1000,1000,20,v=>'IS0'+(v<0?'-':'+')+P(v,4)+';','IS0;',v=>v+' Hz'],
 ["NB livello","nl",0,10,1,v=>'NL0'+P(v,3)+';','NL0;'],["NR livello","rl",1,15,1,v=>'RL0'+P(v,2)+';','RL0;'],
 ["Notch freq","bpF",1,320,1,v=>'BP01'+P(v,3)+';','BP01;',v=>(v*10)+' Hz'],["Contour freq","coF",10,3200,10,v=>'CO01'+P(v,4)+';','CO01;',v=>v+' Hz']];
const SL3=[["CW velocita'","ks",4,60,1,v=>'KS'+P(v,3)+';','KS;',v=>v+' wpm'],["CW pitch","kp",0,75,1,v=>'KP'+P(v,2)+';','KP;',v=>(300+10*v)+' Hz']];
// interruttori: [etichetta, chiave, comando on, comando off, lettura, valore "on"]
const TG1=[["IPO / AMP","pa","PA01;","PA00;","PA0;"],["ATT","ra","RA01;","RA00;","RA0;"],["Narrow","na","NA01;","NA00;","NA0;,SH0;"]];
const TG2=[["NB","nb","NB01;","NB00;","NB0;"],["DNR","nr","NR01;","NR00;","NR0;"],["DNF","bc","BC01;","BC00;","BC0;"],
 ["Notch","bpOn","BP00001;","BP00000;","BP00;"],["Contour","coOn","CO000001;","CO000000;","CO00;"],["APF","apfOn","CO020001;","CO020000;","CO02;"]];
const TG3=[["VOX","vx","VX1;","VX0;","VX;"],["Tuner","ac","AC001;","AC000;","AC;"]];
const AGC=[["OFF",0],["FAST",1],["MID",2],["SLOW",3],["AUTO",4]];
const allSl=[],allTg=[];
function mkSl(list,host){list.forEach(s=>{const d=document.createElement('div');d.className='sl';
 d.innerHTML='<label>'+s[0]+'</label><input type="range" min="'+s[2]+'" max="'+s[3]+'" step="'+s[4]+'"><span>-</span>';
 const r=d.querySelector('input'),sp=d.querySelector('span');let t=0;
 const show=v=>sp.textContent=s[7]?s[7](+v):v;
 r.addEventListener('pointerdown',()=>dragging=r);r.addEventListener('pointerup',()=>setTimeout(()=>{if(dragging==r)dragging=null},800));
 r.addEventListener('input',()=>{show(r.value);clearTimeout(t);t=setTimeout(()=>cmd(s[5](+r.value),s[6]),150)});
 r.addEventListener('change',()=>{clearTimeout(t);cmd(s[5](+r.value),s[6])});
 allSl.push({s,r,show});$(host).appendChild(d)})}
function mkTg(list,host){list.forEach(t=>{const e=document.createElement('button');e.textContent=t[0];
 e.onclick=()=>{const on=st[t[1]]>0;cmd(on?t[3]:t[2],t[4])};allTg.push({t,e});$(host).appendChild(e)})}
mkSl(SL1,'sliders');mkSl(SL2,'sliders2');mkSl(SL3,'sliders3');mkTg(TG1,'tg1');mkTg(TG2,'tg2');mkTg(TG3,'tg3');
{const e=document.createElement('button');e.textContent='TUNE';e.className='warn';e.onclick=()=>{if(confirm(L('Avviare l\'accordatura del tuner esterno? La radio trasmette una portante.')))cmd('AC002;','AC;')};$('tg3').appendChild(e)}
AGC.forEach(a=>{const e=document.createElement('button');e.textContent=a[0];e.onclick=()=>cmd('GT0'+a[1]+';','GT0;');a.el=e;$('agc').appendChild(e)});
function tog(k){const on=st.lk>0;cmd(on?'LK0;':'LK1;','LK;')}

// ---------- aggiornamento stato ----------
function bar(id,v){$(id).style.width=Math.max(0,Math.min(100,v/255*100))+'%'}
function sUnits(v){if(v<=130)return 'S'+Math.round(v/130*9);return 'S9+'+Math.round((v-130)/125*60)+' dB'}
async function poll(){
 const s=await api('state');if(!s)return;st=s;
 $('dot').style.background=s.ok?'var(--ok)':(s.usb?'var(--ac)':'var(--bad)');
 $('msg').textContent=s.ok?(L('FT-891 collegato')+(s.id?' (ID '+s.id+')':'')):(s.usb?(L('Nessuna risposta CAT')+(s.msg?' - '+s.msg:'')+' - '+s.baud+' baud: '+L('controlla menu 05-06 e 05-08')):L('Radio non collegata alla USB-C del Cardputer'));
 if(s.lang&&s.lang!=lang)applyLang(s.lang);
 $('txb').style.display=s.tx?'inline':'none';
 $('fwv').textContent='891Adv '+s.fw+' - IU1OLR - '+s.net;$('wInfo').textContent=s.net;
 if(s.fa&&ty==null)$('freq').textContent=fmtF(s.fa);
 $('mode').textContent=MN[s.md]||'-';$('fb').textContent='VFO-B '+(s.fb?fmtF(s.fb):'-');
 BANDS.forEach(b=>b.el.classList.toggle('on',s.fa>=b[2]&&s.fa<=b[3]));
 MODES.forEach(m=>m.el.classList.toggle('on',s.md==m[1]));
 AGC.forEach(a=>a.el.classList.toggle('on',a[1]==4?s.gt>=4:s.gt==a[1]));
 $('bLK').classList.toggle('on',s.lk>0);
 allTg.forEach(o=>o.e.classList.toggle('on',s[o.t[1]]>0));
 allSl.forEach(o=>{const v=s[o.s[1]];if(v==null||v<-9000||(v<0&&o.s[2]>=0))return;if(o.s[1]=='rg'&&v>100)o.r.max=255;if(dragging!==o.r&&document.activeElement!==o.r){o.r.value=v;o.show(v)}});
 $('mRX').style.display=s.tx?'none':'block';$('mTX').style.display=s.tx?'block':'none';
 pMark();
 bar('mS',s.sm);$('vS').textContent=sUnits(s.sm)+' ('+s.sm+')';bar('mPO',s.po);bar('mSWR',s.swr);bar('mALC',s.alc);
 if(s.exg!=exg){exg=s.exg;const r=await api('exv');if(r){exv=r.v;renderMenu(false)}}
 const c=await api('console?from='+conFrom);
 if(c&&c.t){const p=$('con');p.textContent+=c.t;if(p.textContent.length>20000)p.textContent=p.textContent.slice(-15000);p.scrollTop=p.scrollHeight}if(c)conFrom=c.next;
}
setInterval(poll,450);

// ---------- menu radio (EX) ----------
// tipi: ['L',[opzioni],base] lista | ['N',min,max,passo,unita',divisore] numero | ['S',min,max,unita'] con segno
//       ['F',codiceMax,base,passo,unita'] 00=OFF poi base+(n-1)*passo
const LC=['F',19,100,50,'Hz'],HC=['F',67,700,50,'Hz'],SLP=['L',['6 dB/oct','18 dB/oct']],ONF=['L',['DISABLE','ENABLE']],PTT=['L',['DAKY','RTS','DTR']],L100=['N',0,100,1,''],
 EQL=['S',-20,10,'dB'],EQW=['N',1,10,1,''],
 EQ1=['L',['OFF','100 Hz','200 Hz','300 Hz','400 Hz','500 Hz','600 Hz','700 Hz']],
 EQ2=['L',['OFF','700 Hz','800 Hz','900 Hz','1000 Hz','1100 Hz','1200 Hz','1300 Hz','1400 Hz','1500 Hz']],
 EQ3=['F',18,1500,100,'Hz'];
const GROUPS={1:'AGC',2:'Display',3:'Voice memory',4:'Keyer CW',5:'Generali / CAT',6:'AM',7:'CW',8:'DATA',9:'FM',10:'RTTY',11:'SSB',12:'APF / Contour / Notch',13:'Scope',14:'Passi sintonia',15:'Equalizzatori',16:'Potenza / guadagni / VOX'};
const MENU=[
['0101','AGC FAST DELAY','Tempo di rilascio AGC FAST',4,['N',20,4000,20,'ms']],
['0102','AGC MID DELAY','Tempo di rilascio AGC MID',4,['N',20,4000,20,'ms']],
['0103','AGC SLOW DELAY','Tempo di rilascio AGC SLOW',4,['N',20,4000,20,'ms']],
['0201','LCD CONTRAST','Contrasto del display',2,['N',1,15,1,'']],
['0202','DIMMER BACKLIT','Luminosita\' retroilluminazione tasti',2,['N',1,15,1,'']],
['0203','DIMMER LCD','Luminosita\' del display',2,['N',1,15,1,'']],
['0204','DIMMER TX/BUSY','Luminosita\' del LED TX/BUSY',2,['N',1,15,1,'']],
['0205','PEAK HOLD','Tenuta del picco dello strumento',1,['L',['OFF','0.5 s','1.0 s','2.0 s']]],
['0206','ZIN LED','LED di sintonia zero-in CW',1,ONF],
['0207','POP-UP MENU','Posizione dei menu a comparsa',1,['L',['UPPER','LOWER']]],
['0301','DVS RX OUT LVL','Livello di ascolto messaggi registrati',3,L100],
['0302','DVS TX OUT LVL','Livello di trasmissione messaggi vocali',3,L100],
['0401','KEYER TYPE','Tipo di keyer',1,['L',['OFF','BUG','ELEKEY-A','ELEKEY-B','ELEKEY-Y','ACS']]],
['0402','KEYER DOT/DASH','Inverte punto e linea del tasto',1,['L',['NOR','REV']]],
['0403','CW WEIGHT','Rapporto punto/linea',2,['N',25,45,1,'',10]],
['0404','BEACON INTERVAL','Intervallo del beacon CW (0 = OFF)',3,['N',0,690,1,'s']],
['0405','NUMBER STYLE','Abbreviazione numeri nel contest',1,['L',['1290','AUNO','AUNT','A2NO','A2NT','12NO','12NT']]],
['0406','CONTEST NUMBER','Numero progressivo contest',4,['N',0,9999,1,'']],
['0407','CW MEMORY 1','Memoria CW 1: testo o messaggio',1,['L',['TEXT','MESSAGE']]],
['0408','CW MEMORY 2','Memoria CW 2: testo o messaggio',1,['L',['TEXT','MESSAGE']]],
['0409','CW MEMORY 3','Memoria CW 3: testo o messaggio',1,['L',['TEXT','MESSAGE']]],
['0410','CW MEMORY 4','Memoria CW 4: testo o messaggio',1,['L',['TEXT','MESSAGE']]],
['0411','CW MEMORY 5','Memoria CW 5: testo o messaggio',1,['L',['TEXT','MESSAGE']]],
['0501','NB WIDTH','Durata impulso del noise blanker',1,['L',['1 ms','3 ms','10 ms']]],
['0502','NB REJECTION','Attenuazione del noise blanker',1,['L',['10 dB','30 dB','50 dB']]],
['0503','NB LEVEL','Livello del noise blanker',2,['N',0,10,1,'']],
['0504','BEEP LEVEL','Volume dei bip',3,L100],
['0505','RF/SQL VR','Funzione della manopola RF/SQL',1,['L',['RF','SQL']]],
['0506','CAT RATE','Velocita\' CAT (si cambia solo dalla radio)',1,['L',['4800','9600','19200','38400']]],
['0507','CAT TOT','Timeout comandi CAT',1,['L',['10 ms','100 ms','1000 ms','3000 ms']]],
['0508','CAT RTS','Controllo RTS sulla porta CAT (lasciare ENABLE)',1,ONF],
['0509','MEM GROUP','Gruppi di memorie',1,ONF],
['0510','FM SETTING','Modo FM abilitato',1,ONF],
['0511','REC SETTING','Registrazione abilitata',1,ONF],
['0512','ATAS SETTING','Antenna ATAS',1,ONF],
['0513','QUICK SPL FREQ','Scostamento del quick split',3,['S',-20,20,'kHz']],
['0514','TX TOT','Timeout di trasmissione (0 = OFF)',2,['N',0,30,1,'min']],
['0515','MIC SCAN','Scansione dai tasti del microfono',1,ONF],
['0516','MIC SCAN RESUME','Ripresa della scansione',1,['L',['PAUSE','TIME']]],
['0517','REF FREQ ADJ','Taratura dell\'oscillatore di riferimento',3,['S',-25,25,'']],
['0518','CLAR SELECT','Clarifier su RX, TX o entrambi',1,['L',['RX','TX','TRX']]],
['0519','APO','Spegnimento automatico',1,['L',['OFF','1 h','2 h','4 h','6 h','8 h','10 h','12 h']]],
['0520','FAN CONTROL','Ventola',1,['L',['NORMAL','CONTEST']]],
['0601','AM LCUT FREQ','Filtro passa-alto AM',2,LC],['0602','AM LCUT SLOPE','Pendenza passa-alto AM',1,SLP],
['0603','AM HCUT FREQ','Filtro passa-basso AM',2,HC],['0604','AM HCUT SLOPE','Pendenza passa-basso AM',1,SLP],
['0605','AM MIC SELECT','Ingresso audio in AM',1,['L',['MIC','REAR']]],['0606','AM OUT LEVEL','Livello uscita audio AM',3,L100],
['0607','AM PTT SELECT','Comando PTT in AM',1,PTT],
['0701','CW LCUT FREQ','Filtro passa-alto CW',2,LC],['0702','CW LCUT SLOPE','Pendenza passa-alto CW',1,SLP],
['0703','CW HCUT FREQ','Filtro passa-basso CW',2,HC],['0704','CW HCUT SLOPE','Pendenza passa-basso CW',1,SLP],
['0705','CW OUT LEVEL','Livello uscita audio CW',3,L100],
['0706','CW AUTO MODE','Trasmissione CW premendo il tasto in SSB',1,['L',['OFF','50M','ON']]],
['0707','CW BFO','Lato BFO in CW',1,['L',['USB','LSB','AUTO']]],
['0708','CW BK-IN TYPE','Tipo di break-in',1,['L',['SEMI','FULL']]],
['0709','CW BK-IN DELAY','Ritardo del semi break-in',4,['N',30,3000,10,'ms']],
['0710','CW WAVE SHAPE','Fronti di salita/discesa CW',1,['L',['2 ms','4 ms'],1]],
['0711','CW FREQ DISPLAY','Display: frequenza o pitch',1,['L',['FREQ','PITCH']]],
['0712','PC KEYING','Manipolazione CW da PC',1,['L',['OFF','DAKY','RTS','DTR']]],
['0713','QSK DELAY TIME','Ritardo QSK',1,['L',['15 ms','20 ms','25 ms','30 ms']]],
['0801','DATA MODE','Tipo di modo DATA',1,['L',['PSK','OTHERS']]],
['0802','PSK TONE','Tono PSK',1,['L',['1000 Hz','1500 Hz','2000 Hz']]],
['0803','OTHER DISP','Offset del display (OTHERS)',5,['S',-3000,3000,'Hz',10]],
['0804','OTHER SHIFT','Shift di frequenza (OTHERS)',5,['S',-3000,3000,'Hz',10]],
['0805','DATA LCUT FREQ','Filtro passa-alto DATA',2,LC],['0806','DATA LCUT SLOPE','Pendenza passa-alto DATA',1,SLP],
['0807','DATA HCUT FREQ','Filtro passa-basso DATA',2,HC],['0808','DATA HCUT SLOPE','Pendenza passa-basso DATA',1,SLP],
['0809','DATA IN SELECT','Ingresso audio in DATA',1,['L',['MIC','REAR']]],['0810','DATA PTT SELECT','Comando PTT in DATA',1,PTT],
['0811','DATA OUT LEVEL','Livello uscita audio DATA',3,L100],['0812','DATA BFO','Lato BFO in DATA',1,['L',['USB','LSB']]],
['0901','FM MIC SELECT','Ingresso audio in FM',1,['L',['MIC','REAR']]],['0902','FM OUT LEVEL','Livello uscita audio FM',3,L100],
['0903','PKT PTT SELECT','Comando PTT packet',1,PTT],
['0904','RPT SHIFT 28MHz','Shift ripetitori 28 MHz',4,['N',0,1000,10,'kHz']],
['0905','RPT SHIFT 50MHz','Shift ripetitori 50 MHz',4,['N',0,4000,10,'kHz']],
['0906','DCS POLARITY','Polarita\' DCS',1,['L',['Tn-Rn','Tn-Riv','Tiv-Rn','Tiv-Riv']]],
['1001','RTTY LCUT FREQ','Filtro passa-alto RTTY',2,LC],['1002','RTTY LCUT SLOPE','Pendenza passa-alto RTTY',1,SLP],
['1003','RTTY HCUT FREQ','Filtro passa-basso RTTY',2,HC],['1004','RTTY HCUT SLOPE','Pendenza passa-basso RTTY',1,SLP],
['1005','RTTY SHIFT PORT','Ingresso di manipolazione RTTY',1,['L',['SHIFT','DTR','RTS']]],
['1006','RTTY POLARITY-R','Polarita\' RTTY in ricezione',1,['L',['NOR','REV']]],
['1007','RTTY POLARITY-T','Polarita\' RTTY in trasmissione',1,['L',['NOR','REV']]],
['1008','RTTY OUT LEVEL','Livello uscita audio RTTY',3,L100],
['1009','RTTY SHIFT FREQ','Shift RTTY',1,['L',['170 Hz','200 Hz','425 Hz','850 Hz']]],
['1010','RTTY MARK FREQ','Frequenza mark',1,['L',['1275 Hz','2125 Hz']]],
['1011','RTTY BFO','Lato BFO in RTTY',1,['L',['USB','LSB']]],
['1101','SSB LCUT FREQ','Filtro passa-alto SSB',2,LC],['1102','SSB LCUT SLOPE','Pendenza passa-alto SSB',1,SLP],
['1103','SSB HCUT FREQ','Filtro passa-basso SSB',2,HC],['1104','SSB HCUT SLOPE','Pendenza passa-basso SSB',1,SLP],
['1105','SSB MIC SELECT','Ingresso audio in SSB',1,['L',['MIC','REAR']]],['1106','SSB OUT LEVEL','Livello uscita audio SSB',3,L100],
['1107','SSB BFO','Lato BFO in SSB',1,['L',['USB','LSB','AUTO']]],['1108','SSB PTT SELECT','Comando PTT in SSB',1,PTT],
['1109','SSB TX BPF','Banda passante in trasmissione SSB',1,['L',['100-3000','100-2900','200-2800','300-2700','400-2600']]],
['1201','APF WIDTH','Larghezza APF',1,['L',['NARROW','MEDIUM','WIDE']]],
['1202','CONTOUR LEVEL','Livello del contour',3,['S',-40,20,'dB']],
['1203','CONTOUR WIDTH','Larghezza del contour',2,['N',1,11,1,'']],
['1204','IF NOTCH WIDTH','Larghezza del notch IF',1,['L',['NARROW','WIDE']]],
['1301','SCP START CYCLE','Avvio periodico dello scope',1,['L',['OFF','3 s','5 s','10 s']]],
['1302','SCP SPAN FREQ','Ampiezza dello scope',1,['L',['37.5 kHz','75 kHz','150 kHz','375 kHz','750 kHz']]],
['1401','QUICK DIAL','Passo del quick dial',1,['L',['50 kHz','100 kHz','500 kHz']]],
['1402','SSB DIAL STEP','Passo di sintonia SSB',1,['L',['2 Hz','5 Hz','10 Hz']]],
['1403','AM DIAL STEP','Passo di sintonia AM',1,['L',['10 Hz','100 Hz']]],
['1404','FM DIAL STEP','Passo di sintonia FM',1,['L',['10 Hz','100 Hz']]],
['1405','DIAL STEP','Passo di sintonia (CW/DATA/RTTY)',1,['L',['2 Hz','5 Hz','10 Hz']]],
['1406','AM CH STEP','Passo canali AM',1,['L',['2.5 kHz','5 kHz','9 kHz','10 kHz','12.5 kHz','25 kHz']]],
['1407','FM CH STEP','Passo canali FM',1,['L',['5 kHz','6.25 kHz','10 kHz','12.5 kHz','15 kHz','20 kHz','25 kHz']]],
['1501','EQ1 FREQ','EQ microfono banda 1: frequenza',2,EQ1],['1502','EQ1 LEVEL','EQ banda 1: livello',3,EQL],['1503','EQ1 BWTH','EQ banda 1: larghezza',2,EQW],
['1504','EQ2 FREQ','EQ microfono banda 2: frequenza',2,EQ2],['1505','EQ2 LEVEL','EQ banda 2: livello',3,EQL],['1506','EQ2 BWTH','EQ banda 2: larghezza',2,EQW],
['1507','EQ3 FREQ','EQ microfono banda 3: frequenza',2,EQ3],['1508','EQ3 LEVEL','EQ banda 3: livello',3,EQL],['1509','EQ3 BWTH','EQ banda 3: larghezza',2,EQW],
['1510','P-EQ1 FREQ','EQ processore banda 1: frequenza',2,EQ1],['1511','P-EQ1 LEVEL','EQ processore banda 1: livello',3,EQL],['1512','P-EQ1 BWTH','EQ processore banda 1: larghezza',2,EQW],
['1513','P-EQ2 FREQ','EQ processore banda 2: frequenza',2,EQ2],['1514','P-EQ2 LEVEL','EQ processore banda 2: livello',3,EQL],['1515','P-EQ2 BWTH','EQ processore banda 2: larghezza',2,EQW],
['1516','P-EQ3 FREQ','EQ processore banda 3: frequenza',2,EQ3],['1517','P-EQ3 LEVEL','EQ processore banda 3: livello',3,EQL],['1518','P-EQ3 BWTH','EQ processore banda 3: larghezza',2,EQW],
['1601','HF SSB PWR','Potenza massima HF in SSB',3,['N',5,100,1,'W']],['1602','HF AM PWR','Potenza massima HF in AM',3,['N',5,40,1,'W']],
['1603','HF PWR','Potenza massima HF (altri modi)',3,['N',5,100,1,'W']],['1604','50M SSB PWR','Potenza massima 50 MHz SSB',3,['N',5,100,1,'W']],
['1605','50M AM PWR','Potenza massima 50 MHz AM',3,['N',5,40,1,'W']],['1606','50M PWR','Potenza massima 50 MHz (altri modi)',3,['N',5,100,1,'W']],
['1607','SSB MIC GAIN','Guadagno microfono SSB',3,L100],['1608','AM MIC GAIN','Guadagno microfono AM',3,L100],
['1609','FM MIC GAIN','Guadagno microfono FM',3,L100],['1610','DATA MIC GAIN','Guadagno microfono DATA',3,L100],
['1611','SSB DATA GAIN','Guadagno ingresso dati SSB',3,L100],['1612','AM DATA GAIN','Guadagno ingresso dati AM',3,L100],
['1613','FM DATA GAIN','Guadagno ingresso dati FM',3,L100],['1614','DATA DATA GAIN','Guadagno ingresso dati DATA',3,L100],
['1615','TUNER SELECT','Tipo di accordatore',1,['L',['OFF','EXTERNAL','ATAS','LAMP']]],
['1616','VOX SELECT','Sorgente del VOX',1,['L',['MIC','DATA']]],['1617','VOX GAIN','Guadagno VOX',3,L100],
['1618','VOX DELAY','Ritardo VOX',4,['N',30,3000,10,'ms']],['1619','ANTI VOX GAIN','Guadagno anti-VOX',3,L100],
['1620','DATA VOX GAIN','Guadagno VOX dati',3,L100],['1621','DATA VOX DELAY','Ritardo VOX dati',4,['N',30,3000,10,'ms']],
['1622','ANTI DVOX GAIN','Guadagno anti-VOX dati',3,L100],['1623','EMERGENCY FREQ','Frequenza di emergenza (solo USA)',1,ONF]
];
const GROUPS_EN={1:'AGC',2:'Display',3:'Voice memory',4:'CW keyer',5:'General / CAT',6:'AM',7:'CW',8:'DATA',9:'FM',10:'RTTY',11:'SSB',12:'APF / Contour / Notch',13:'Scope',14:'Tuning steps',15:'Equalizers',16:'Power / gain / VOX'};
const MENU_EN={
'0101':'AGC FAST release time','0102':'AGC MID release time','0103':'AGC SLOW release time',
'0201':'Display contrast','0202':'Key backlight brightness','0203':'Display brightness','0204':'TX/BUSY LED brightness',
'0205':'Meter peak hold','0206':'CW zero-in LED','0207':'Pop-up menu position','0301':'Recorded message playback level','0302':'Voice message transmit level',
'0401':'Keyer type','0402':'Swap dot and dash','0403':'Dot/dash ratio','0404':'CW beacon interval (0 = OFF)','0405':'Contest number abbreviation',
'0406':'Contest serial number','0407':'CW memory 1: text or message','0408':'CW memory 2: text or message','0409':'CW memory 3: text or message',
'0410':'CW memory 4: text or message','0411':'CW memory 5: text or message',
'0501':'Noise blanker pulse width','0502':'Noise blanker rejection','0503':'Noise blanker level','0504':'Beep volume','0505':'RF/SQL knob function',
'0506':'CAT speed (change it on the radio only)','0507':'CAT command timeout','0508':'RTS control on the CAT port (keep ENABLE)','0509':'Memory groups',
'0510':'FM mode enabled','0511':'Recording enabled','0512':'ATAS antenna','0513':'Quick split offset','0514':'Transmit timeout (0 = OFF)',
'0515':'Scan from microphone keys','0516':'Scan resume','0517':'Reference oscillator adjustment','0518':'Clarifier on RX, TX or both','0519':'Auto power off','0520':'Fan',
'0601':'AM high-pass filter','0602':'AM high-pass slope','0603':'AM low-pass filter','0604':'AM low-pass slope','0605':'AM audio input','0606':'AM audio output level','0607':'AM PTT control',
'0701':'CW high-pass filter','0702':'CW high-pass slope','0703':'CW low-pass filter','0704':'CW low-pass slope','0705':'CW audio output level',
'0706':'CW transmit by keying in SSB','0707':'CW BFO side','0708':'Break-in type','0709':'Semi break-in delay','0710':'CW rise/fall time',
'0711':'Display: frequency or pitch','0712':'CW keying from PC','0713':'QSK delay',
'0801':'DATA mode type','0802':'PSK tone','0803':'Display offset (OTHERS)','0804':'Frequency shift (OTHERS)','0805':'DATA high-pass filter','0806':'DATA high-pass slope',
'0807':'DATA low-pass filter','0808':'DATA low-pass slope','0809':'DATA audio input','0810':'DATA PTT control','0811':'DATA audio output level','0812':'DATA BFO side',
'0901':'FM audio input','0902':'FM audio output level','0903':'Packet PTT control','0904':'28 MHz repeater shift','0905':'50 MHz repeater shift','0906':'DCS polarity',
'1001':'RTTY high-pass filter','1002':'RTTY high-pass slope','1003':'RTTY low-pass filter','1004':'RTTY low-pass slope','1005':'RTTY keying input',
'1006':'RTTY receive polarity','1007':'RTTY transmit polarity','1008':'RTTY audio output level','1009':'RTTY shift','1010':'Mark frequency','1011':'RTTY BFO side',
'1101':'SSB high-pass filter','1102':'SSB high-pass slope','1103':'SSB low-pass filter','1104':'SSB low-pass slope','1105':'SSB audio input','1106':'SSB audio output level',
'1107':'SSB BFO side','1108':'SSB PTT control','1109':'SSB transmit bandwidth',
'1201':'APF width','1202':'Contour level','1203':'Contour width','1204':'IF notch width','1301':'Scope periodic start','1302':'Scope span',
'1401':'Quick dial step','1402':'SSB tuning step','1403':'AM tuning step','1404':'FM tuning step','1405':'Tuning step (CW/DATA/RTTY)','1406':'AM channel step','1407':'FM channel step',
'1501':'Mic EQ band 1: frequency','1502':'EQ band 1: level','1503':'EQ band 1: width','1504':'Mic EQ band 2: frequency','1505':'EQ band 2: level','1506':'EQ band 2: width',
'1507':'Mic EQ band 3: frequency','1508':'EQ band 3: level','1509':'EQ band 3: width','1510':'Processor EQ band 1: frequency','1511':'Processor EQ band 1: level',
'1512':'Processor EQ band 1: width','1513':'Processor EQ band 2: frequency','1514':'Processor EQ band 2: level','1515':'Processor EQ band 2: width',
'1516':'Processor EQ band 3: frequency','1517':'Processor EQ band 3: level','1518':'Processor EQ band 3: width',
'1601':'HF max power in SSB','1602':'HF max power in AM','1603':'HF max power (other modes)','1604':'50 MHz max power SSB','1605':'50 MHz max power AM',
'1606':'50 MHz max power (other modes)','1607':'SSB mic gain','1608':'AM mic gain','1609':'FM mic gain','1610':'DATA mic gain','1611':'SSB data input gain',
'1612':'AM data input gain','1613':'FM data input gain','1614':'DATA data input gain','1615':'Tuner type','1616':'VOX source','1617':'VOX gain','1618':'VOX delay',
'1619':'Anti-VOX gain','1620':'Data VOX gain','1621':'Data VOX delay','1622':'Data anti-VOX gain','1623':'Emergency frequency (USA only)'};
const NOWRITE={'0506':1};                 // il firmware rifiuta questa modifica
const NORESTORE={'0506':1,'0507':1,'0508':1};

function optList(t){if(t[0]=='L')return t[1].map((o,i)=>[i+(t[2]||0),o]);
 if(t[0]=='F'){const a=[[0,'OFF']];for(let n=1;n<=t[1];n++)a.push([n,(t[2]+(n-1)*t[3])+' '+t[4]]);return a}return null}
function enc(m,v){const t=m[4],d=m[3];if(t[0]=='S')return (v<0?'-':'+')+P(v,d-1);return P(v,d)}
function dec(m,s){return parseInt(s,10)}
function showVal(m,v){const t=m[4];if(t[0]=='N'&&t[5])return (v/t[5]).toFixed(1);return v}

function mkTabs(){$('mtabs').innerHTML='';Object.keys(GROUPS).forEach(g=>{const e=document.createElement('button');e.textContent=P(g,2)+' '+(lang=='en'?GROUPS_EN[g]:GROUPS[g]);e.classList.toggle('on',+g==curG);e.onclick=()=>openGroup(+g);e.dataset.g=g;$('mtabs').appendChild(e)})}
mkTabs();
function groupItems(g){return MENU.filter(m=>+m[0].slice(0,2)==g)}
function openGroup(g){curG=g;document.querySelectorAll('#mtabs button').forEach(b=>b.classList.toggle('on',+b.dataset.g==g));renderMenu(true);readGroup(g)}
async function readList(list){for(let i=0;i<list.length;i+=12){await api('ex?r='+list.slice(i,i+12).join(','));await sleep(i+12<list.length?900:0)}}
function readGroup(g){if(!g)return;readList(groupItems(g).map(m=>m[0]))}
function writeItem(m,v){if(NOWRITE[m[0]]){alert(L('05-06 CAT RATE va cambiato dalla radio (e poi nelle impostazioni del Cardputer).'));renderMenu(true);return}
 cmd('EX'+m[0]+enc(m,v)+';','EX'+m[0]+';')}
function renderMenu(full){
 if(!curG){$('mlist').innerHTML='';return}
 const host=$('mlist');
 if(full){host.innerHTML='';groupItems(curG).forEach(m=>{
  const d=document.createElement('div');d.className='mi';d.id='m'+m[0];
  d.innerHTML='<div><b>'+m[0].slice(0,2)+'-'+m[0].slice(2)+' '+m[1]+'</b><small>'+(lang=='en'?(MENU_EN[m[0]]||m[1]):m[2])+'</small></div><div class="ctl"></div>';
  const c=d.querySelector('.ctl'),ol=optList(m[4]);
  if(ol){const s=document.createElement('select');s.innerHTML='<option value="">...</option>'+ol.map(o=>'<option value="'+o[0]+'">'+o[1]+'</option>').join('');
   s.onchange=()=>{if(s.value!=='')writeItem(m,+s.value)};c.appendChild(s)}
  else{const t=m[4],row=document.createElement('div');row.className='row';row.style.margin='0';row.style.flexWrap='nowrap';
   const i=document.createElement('input');i.type='number';i.min=t[1];i.max=t[2];i.step=(t[0]=='S'?(t[4]||1):t[3]);i.style.width='90px';
   const u=document.createElement('span');u.className='note';u.textContent=(t[0]=='N'&&t[5])?'(x'+t[5]+')':(t[0]=='S'?t[3]:t[4]);
   const b=document.createElement('button');b.textContent='OK';b.onclick=()=>{let v=parseInt(i.value,10);if(isNaN(v))return;v=Math.max(t[1],Math.min(t[2],v));writeItem(m,v)};
   row.append(i,u,b);c.appendChild(row)}
  host.appendChild(d)})}
 groupItems(curG).forEach(m=>{const d=$('m'+m[0]);if(!d)return;const raw=exv[m[0]];if(raw==null)return;const v=dec(m,raw);
  const s=d.querySelector('select');if(s&&document.activeElement!==s){s.value=String(v)}
  const i=d.querySelector('input');if(i&&document.activeElement!==i){i.value=v}})
}

// ---------- profilo: salva e carica tutto il menu ----------
async function backup(){
 $('mnote').textContent=L('Lettura di tutto il menu dalla radio...');
 await readList(MENU.map(m=>m[0]));await sleep(1500);
 const r=await api('exv');if(!r){$('mnote').textContent=L('Errore di lettura');return}
 const v={};let n=0;MENU.forEach(m=>{if(r.v[m[0]]!=null){v[m[0]]=r.v[m[0]];n++}});
 const name=prompt(L('Nome del profilo (es. POTA SSB, FT8, CW portatile):'),'FT-891');if(name===null){$('mnote').textContent='';return}
 const o={app:'891Adv',radio:'FT-891',name:name,date:new Date().toISOString(),values:v};
 const a=document.createElement('a');a.href=URL.createObjectURL(new Blob([JSON.stringify(o,null,1)],{type:'application/json'}));
 a.download='891Adv_'+name.replace(/[^A-Za-z0-9_-]+/g,'_')+'.json';a.click();
 $('mnote').textContent=L('Profilo salvato: ')+n+' / '+MENU.length;
}
async function restore(inp){
 const f=inp.files[0];inp.value='';if(!f)return;
 let o;try{o=JSON.parse(await f.text())}catch(e){alert(L('File non valido'));return}
 if(!o||!o.values){alert(L('File non valido'));return}
 const keys=Object.keys(o.values).filter(k=>!NORESTORE[k]&&MENU.some(m=>m[0]==k)&&/^[+-]?\d{1,5}$/.test(o.values[k]));
 if(!confirm(L('Caricare il profilo')+' "'+(o.name||'')+'" ('+keys.length+') ?\n'+L('CAT RATE / TOT / RTS non vengono toccati.')))return;
 for(let i=0;i<keys.length;i++){$('mnote').textContent=L('Scrittura ')+(i+1)+' / '+keys.length+'...';
  await cmd('EX'+keys[i]+o.values[keys[i]]+';');await sleep(90)}
 $('mnote').textContent=L('Profilo caricato. Rilettura...');await readList(keys);
 $('mnote').textContent=L('Profilo caricato:')+' "'+(o.name||'')+'"';
}

// ---------- memorie rapide ----------
const PN=6;let presets=[],pEditing=false,pBtns=[];
function parseF(t){const v=parseFloat(String(t).replace(',','.'));if(!v)return 0;const hz=Math.round(v<100?v*1e6:v*1e3);return hz>=30000&&hz<=56000000?hz:0}
function fmtM(hz){let s=(hz/1e6).toFixed(6).replace(/0+$/,'');if(s.endsWith('.'))s+='0';return s}
async function pLoad(){const r=await api('presets');presets=Array.isArray(r)?r.slice(0,PN):[];while(presets.length<PN)presets.push({});pRender()}
function pRender(){
 const h=$('pbtn');h.innerHTML='';pBtns=[];
 presets.forEach((p,i)=>{const b=document.createElement('button');b.className='pb';
  if(p.f){b.innerHTML='<b></b><small></small>';b.querySelector('b').textContent=p.n||('M'+(i+1));
   b.querySelector('small').textContent=fmtM(p.f)+' '+(MN[p.m]||'')+(p.p?' - '+p.p+' W':'');b.onclick=()=>pGo(p)}
  else{b.textContent='M'+(i+1)+' - '+L('vuota');b.disabled=true;b.style.opacity=.45}
  pBtns.push(b);h.appendChild(b)});
 $('pEditB').textContent=pEditing?L('Chiudi modifica'):L('Modifica');
 $('pedit').style.display=pEditing?'block':'none';if(pEditing)pEditRender();pMark()}
function pMark(){pBtns.forEach((b,i)=>{const p=presets[i];b.classList.toggle('on',!!(p&&p.f&&st.fa==p.f&&st.md==p.m))})}
async function pGo(p){await cmd('FA'+P(p.f,9)+';','FA;');await cmd('MD0'+p.m+';','MD0;,SH0;,NA0;');if(p.p)await cmd('PC'+P(p.p,3)+';','PC;')}
function pEdit(on){pEditing=on;pRender()}
function pEditRender(){
 const h=$('pedit');h.innerHTML='';
 presets.forEach((p,i)=>{const d=document.createElement('div');d.className='prow';
  d.innerHTML='<b>M'+(i+1)+'</b><input class="pn" maxlength="14"><input class="pf" inputmode="decimal"><select class="pm"></select><input class="pp" type="number" min="5" max="100" inputmode="numeric"><button class="pr"></button><button class="px" title="X">&#x2715;</button>';
  const q=c=>d.querySelector(c);
  q('.pn').placeholder=L('Nome');q('.pn').value=p.n||'';
  q('.pf').placeholder=L('MHz o kHz');q('.pf').value=p.f?fmtM(p.f):'';
  q('.pm').innerHTML=MODES.map(m=>'<option value="'+m[1]+'">'+m[0]+'</option>').join('');q('.pm').value=p.m||'2';
  q('.pp').placeholder='W';q('.pp').value=p.p||'';
  q('.pr').textContent=L('Da radio');q('.pr').onclick=()=>{if(st.fa){q('.pf').value=fmtM(st.fa);if(MN[st.md])q('.pm').value=st.md}};
  q('.px').onclick=()=>{q('.pn').value='';q('.pf').value='';q('.pp').value=''};
  h.appendChild(d)});
 const n=document.createElement('p');n.className='note';n.textContent=L('Potenza vuota = resta quella della radio. "Da radio" copia frequenza e modo attuali.');h.appendChild(n);
 const b=document.createElement('button');b.className='w';b.textContent=L('Salva memorie');b.onclick=pSave;h.appendChild(b);
}
async function pSave(){
 const out=[];const rows=[...$('pedit').querySelectorAll('.prow')];
 for(let i=0;i<rows.length;i++){const r=rows[i],q=c=>r.querySelector(c);
  const ft=q('.pf').value.trim(),pt=q('.pp').value.trim();
  if(!ft){out.push({});continue}
  const f=parseF(ft);if(!f){alert(L('Frequenza non valida: memoria ')+(i+1));return}
  let pw=0;if(pt){pw=parseInt(pt,10);if(!(pw>=5&&pw<=100)){alert(L('Potenza 5-100 W o vuota: memoria ')+(i+1));return}}
  const o={n:q('.pn').value.trim().slice(0,14),f:f,m:q('.pm').value};if(pw)o.p=pw;out.push(o)}
 try{const r=await fetch('/api/presets',{method:'POST',body:JSON.stringify(out)});if(!r.ok)throw 0}catch(e){alert(L('Errore di salvataggio'));return}
 presets=out;pEditing=false;pRender();
}
try{if(localStorage.getItem('891pdet')=='1')$('pdet').open=true}catch(e){}
$('pdet').addEventListener('toggle',()=>{try{localStorage.setItem('891pdet',$('pdet').open?'1':'0')}catch(e){}});
pLoad();

applyLang('it');poll();

// ---------- WiFi ----------
async function wscan(){$('wList').textContent=L('Ricerca...');const r=await api('wifiscan');$('wList').innerHTML='';if(!r)return;
 r.forEach(n=>{const b=document.createElement('button');b.style.margin='2px';b.textContent=n.ssid+' ('+n.rssi+')';b.onclick=()=>$('wS').value=n.ssid;$('wList').appendChild(b)})}
function wsave(){const s=$('wS').value;if(!s)return;api('wifi?ssid='+encodeURIComponent(s)+'&pass='+encodeURIComponent($('wP').value));alert(L('Salvato. Il Cardputer si riavvia e si collega a ')+s+L('. Poi apri http://891adv.local oppure l\'IP che compare sul Cardputer.'))}
</script></body></html>)HTMLPAGE";
