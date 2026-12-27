#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <DHT.h>
#include <Wire.h>
#include <Adafruit_BMP085.h>
#include "web_ui.h"

// ===== WI-FI AP LOCAL =====
const char* AP_SSID = "atalaia3";
const char* AP_PASS = "12345678";
WebServer server(80);
DNSServer dnsServer;
const byte DNS_PORT = 53;

// ===== PINOUT ATALAIA 3 — SOLAR TRACKER (ESP32 DevKit V1) =====
#define PIN_MQ135   32   // ADC1_CH4 (divisor resistivo)
#define PIN_MQ2     35   // ADC1_CH7 (input only, divisor resistivo)
#define PIN_MQ3     34   // ADC1_CH6 (input only, divisor resistivo)
#define PIN_SOLAR   33   // ADC1_CH5 (ADC1 compativel com Wi-Fi ativo)
#define PIN_SERVO   27   // Saida PWM 50 Hz (LEDC nativo)
#define PIN_DHT     4    // DATA do DHT22
#define PIN_SDA     21   // BMP180 SDA
#define PIN_SCL     22   // BMP180 SCL
#define PIN_LED1    18   // LED Wi-Fi conectado (330 ohm)
#define PIN_LED2    19   // LED Pico solar encontrado (330 ohm)
#define PIN_BUZZER  25   // Buzzer 3V

#define DHT_TYPE    DHT22

// ===== PARAMETROS DO SERVO =====
const int SERVO_FREQ_HZ  = 50;      // 20 ms
const int SERVO_RES_BITS = 16;      // ~0.3 us de resolucao
const int SERVO_MIN_US   = 500;     // 0.0 graus
const int SERVO_MAX_US   = 2400;    // 180.0 graus
const int SERVO_CH_V2    = 0;       // Canal LEDC (Core 2.x)

// ===== PARAMETROS PWM DO LED 1 (D18 - DUPLA FUNCAO) =====
const int     LED1_FREQ_HZ     = 5000;
const int     LED1_RES_BITS    = 8;     // 0..255
const int     LED1_CH_V2       = 1;     // Canal LEDC separado do servo (Core 2.x)
const uint8_t LED1_DUTY_OFF    = 0;     // Sem usuario e fora da coleta
const uint8_t LED1_DUTY_WIFI   = 45;    // Brilho reduzido (~18%) com >=1 cliente Wi-Fi
const uint8_t LED1_DUTY_PULSE  = 255;   // Brilho forte (100%) no pulso de coleta
const unsigned long LED1_PULSE_MS = 80; // Duracao rapida do pulso (nao bloqueante)

// ===== INTERVALOS (MS) =====
const unsigned long SERIAL_INTERVAL_MS = 2000; // 0.5 Hz: alinhado ao DHT22/BMP180
const unsigned long DHT_INTERVAL_MS    = 2000;
const unsigned long SCAN_SETTLE_MS     = 140;
const float         SCAN_STEP_DEG      = 10.0f;
const int           SOLAR_AVG_SAMPLES  = 16;

unsigned long rescanIntervalMs = 15000; // Configuravel em segundos (3..3600)
const unsigned long REST_INTERVAL_MS = 900000UL; // 15 min apos 3 angulos iguais
const uint8_t       SAME_ANG_LIMIT   = 3;

// ===== BUFFER ESTATICO DE LOG (RAM SEGURA: 20 B x 1200 = 23,44 KB) =====
const unsigned long LOG_INTERVAL_MS = 10000; // Gravacao a cada 10 s
const uint16_t      LOG_MAX_SAMPLES = 1200;
const uint16_t      LOG_DROP_BATCH  = 300;
const uint16_t      LOG_BATCH_SIZE  = 100;

struct LogSample {
  uint32_t ms;
  uint16_t mq135;
  uint16_t mq2;
  uint16_t mq3;
  uint16_t solar;
  int16_t  temp_x10;   // temp_oficial x10
  int16_t  hum_x10;
  uint16_t press_x10;  // hPa x10
  int16_t  servo_x10;
  uint8_t  flags;      // bit0=dhtOk, bit1=manual, bit2=bmpOk
  uint8_t  pad;
};

LogSample     logBuf[LOG_MAX_SAMPLES];
LogSample     batchBuf[LOG_BATCH_SIZE];
uint16_t      logCount     = 0;
uint16_t      batchCount   = 0;
uint16_t      batchFlushes = 0;
uint32_t      logDropped   = 0;
uint16_t      logRotates   = 0;
unsigned long lastLogMs    = 0;

void logClear() {
  logCount     = 0;
  batchCount   = 0;
  batchFlushes = 0;
  logDropped   = 0;
  logRotates   = 0;
}

void logFlushBatch() {
  if (batchCount == 0) return;
  if (logCount + batchCount > LOG_MAX_SAMPLES) {
    uint16_t drop = LOG_DROP_BATCH;
    if (drop > logCount) drop = logCount;
    memmove(logBuf, logBuf + drop, (logCount - drop) * sizeof(LogSample));
    logCount   -= drop;
    logDropped += drop;
    logRotates++;
  }
  memcpy(logBuf + logCount, batchBuf, batchCount * sizeof(LogSample));
  logCount += batchCount;
  batchCount = 0;
  batchFlushes++;
}

// ===== ESTADOS =====
enum TrackerMode { MODE_AUTO = 0, MODE_MANUAL = 1 };
enum ScanState   { SCAN_IDLE = 0, SCAN_MOVING = 1 };

DHT dht(PIN_DHT, DHT_TYPE);
Adafruit_BMP085 bmp;
bool          bmpOk        = false;
float         lastBmpT     = NAN;
float         lastPress    = NAN;
float         lastAlt      = NAN;
float         lastTempOf   = NAN;
bool          led1WifiOn      = false;
bool          led1PulseActive = false;
unsigned long led1PulseEndMs  = 0;
bool          led2Active      = false;
bool          buzzerEn        = false; // Desligado por padrao no boot
unsigned long alertEndMs      = 0;
unsigned long lastWifiChk  = 0;
uint8_t       wifiClients  = 0;

unsigned long lastSerialMs = 0;
unsigned long lastDhtMs    = 0;
unsigned long nextScanMs   = 0;
unsigned long scanStepMs   = 0;

bool  dhtOk   = false;
float lastTmp = NAN;
float lastHum = NAN;
float lastHi  = NAN;

int lastMq135 = 0;
int lastMq2   = 0;
int lastMq3   = 0;
int lastSolar = 0;
int lastSolarMv = 0;

TrackerMode trackerMode = MODE_AUTO;
ScanState   scanState   = SCAN_IDLE;

float currentAngle = 90.0f;
int   currentUs    = 1450;
float scanAngle    = 0.0f;
bool  scanForward  = true;

float bestAngle      = 90.0f;
int   bestSolar      = 0;
float curBestAngle   = 90.0f;
int   curBestSolar   = -1;
float lastBestAngle  = -999.0f;
uint8_t sameAngleCnt = 0;
bool    isResting15m = false;

String cmdBuf = "";

// ===== PAINEL MOBILE SUPER RESPONSIVO (EMBUTIDO EM PROGMEM) =====
const char MOBILE_HTML[] PROGMEM = R"HTML(<!doctype html>
<html lang="pt-BR">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no">
<title>Atalaia 3 // Mobile</title>
<link rel="manifest" href="/manifest.json">
<link rel="icon" type="image/svg+xml" href="/icon.svg">
<link rel="apple-touch-icon" href="/icon.svg">
<meta name="theme-color" content="#050906">
<meta name="mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
<meta name="apple-mobile-web-app-title" content="Atalaia 3">
<style>
  :root{--bg:#050906;--card:#0c140e;--line:#1d3323;--txt:#dcfce7;--mut:#7da388;--acc:#5cff8d;--warn:#ffd166;--info:#4dd2ff;--bad:#ff6b6b;--tmp:#ff9f43;--hum:#38bdf8}
  *{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
  body{margin:0;background:var(--bg);color:var(--txt);font:14px/1.35 system-ui,-apple-system,Segoe UI,Roboto,Consolas,monospace;padding:10px;padding-bottom:28px}
  .wrap{max-width:680px;margin:0 auto;display:flex;flex-direction:column;gap:10px}
  header{background:var(--card);border:1px solid var(--line);border-radius:12px;padding:10px 12px;display:flex;justify-content:space-between;align-items:center;gap:8px;flex-wrap:wrap}
  h1{margin:0;font-size:16px;color:var(--acc);letter-spacing:.3px}
  .sub{font-size:11px;color:var(--mut)}
  .pill{font-size:11px;padding:4px 9px;border-radius:999px;border:1px solid var(--line);background:#09110b;color:var(--mut);font-weight:600}
  .pill.ok{border-color:#2d6b3f;color:var(--acc)}
  .pill.warn{border-color:#7d601d;color:var(--warn)}
  .grid{display:grid;grid-template-columns:repeat(2,1fr);gap:8px}
  @media(min-width:520px){.grid.g3{grid-template-columns:repeat(3,1fr)}}
  .card{background:var(--card);border:1px solid var(--line);border-radius:12px;padding:10px 12px}
  .k{font-size:10.5px;color:var(--mut);text-transform:uppercase;letter-spacing:.4px}
  .v{font-size:22px;font-weight:700;margin-top:2px}
  .s{font-size:11px;color:var(--mut);margin-top:2px}
  .panel{background:var(--card);border:1px solid var(--line);border-radius:12px;padding:12px}
  .ptitle{font-size:12px;color:#a9f5be;text-transform:uppercase;font-weight:700;margin:0 0 10px;display:flex;justify-content:space-between;align-items:center}
  .row{display:flex;gap:8px;flex-wrap:wrap;align-items:center}
  .row>*{flex:1}
  button,input[type=number]{font:inherit;border-radius:10px;border:1px solid #2b5938;background:#132418;color:var(--txt);padding:11px 10px;min-height:44px;font-weight:600}
  button{cursor:pointer;touch-action:manipulation}
  button:active{transform:scale(.98);background:#1c3824}
  button.primary{background:#15361f;border-color:var(--acc);color:var(--acc)}
  button.active{background:var(--acc);color:#051008;border-color:var(--acc)}
  input[type=number]{background:#08100a;text-align:center;min-width:74px}
  input[type=range]{width:100%;height:34px;accent-color:var(--acc);margin:4px 0;touch-action:none}
  canvas{width:100%;max-width:360px;height:auto;display:block;margin:0 auto;touch-action:none;cursor:crosshair}
  .chips{display:grid;grid-template-columns:repeat(6,1fr);gap:6px;margin-top:8px}
  .chips button{padding:9px 2px;font-size:12.5px;min-height:40px}
  .chips3{display:grid;grid-template-columns:repeat(3,1fr);gap:6px;margin-top:6px}
  .chips3 button{padding:9px 4px;font-size:13px;min-height:40px}
  .statline{display:grid;grid-template-columns:repeat(2,1fr);gap:6px;margin:8px 0}
  .mini{background:#08100a;border:1px solid #16261b;border-radius:8px;padding:7px 9px}
  .mini span{display:block;font-size:10px;color:var(--mut)}
  .mini b{font-size:15px}
  .note{font-size:11px;color:var(--mut);margin-top:8px;text-align:center}
</style>
</head>
<body>
<div class="wrap">
  <header>
    <div>
      <h1>ATALAIA 3 // WI-FI</h1>
      <div class="sub">ESP32 Solar Tracker • 192.168.4.1</div>
    </div>
    <span id="badge" class="pill ok">CONECTADO</span>
  </header>

  <section id="pwaBar" class="panel" style="padding:10px 12px;display:flex;gap:8px;align-items:center;justify-content:space-between;flex-wrap:wrap">
    <div>
      <div class="k" style="color:var(--acc)">Instalar como App (PWA)</div>
      <div id="pwaMsg" class="s">Android, iOS e PC — acesso rapido em tela cheia.</div>
    </div>
    <button id="btnPwa" class="primary" style="flex:0 0 auto;min-height:40px;padding:8px 14px" onclick="installPwa()">INSTALAR APP</button>
  </section>

  <section class="panel">
    <div class="ptitle">
      <span>Servo Solar (D27)</span>
      <span id="srvMode" class="pill ok">AUTO</span>
    </div>
    <canvas id="dial" width="360" height="205"></canvas>
    <div class="statline">
      <div class="mini"><span>Angulo Atual</span><b id="vAng" style="color:var(--acc)">90.0°</b></div>
      <div class="mini"><span>Pulso PWM</span><b id="vUs" style="color:var(--info)">1450 µs</b></div>
      <div class="mini"><span>Melhor Pico</span><b id="vBest" style="color:var(--warn)">—</b></div>
      <div class="mini"><span>Proxima Busca</span><b id="vNext" style="color:var(--acc)">—</b></div>
    </div>

    <div class="row" style="margin-bottom:8px">
      <button id="bAuto" class="primary" onclick="cmd('mode=auto')">AUTO</button>
      <button id="bMan" onclick="cmd('mode=manual')">MANUAL</button>
      <button onclick="cmd('scan=1')">BUSCAR SOL</button>
    </div>

    <label class="k" style="display:block;margin-top:6px">Ajuste Fino (0,0° a 180,0°)</label>
    <input id="sld" type="range" min="0" max="180" step="0.1" value="90">

    <div class="row" style="margin-top:6px">
      <input id="inpAng" type="number" min="0" max="180" step="0.1" value="90.0" inputmode="decimal">
      <button class="primary" onclick="sendAngle(parseFloat(inpAng.value)||0,true)">IR PARA ANGULO</button>
    </div>

    <div class="chips">
      <button onclick="step(-5)">-5°</button>
      <button onclick="step(-1)">-1°</button>
      <button onclick="step(-0.1)">-0.1</button>
      <button onclick="step(0.1)">+0.1</button>
      <button onclick="step(1)">+1°</button>
      <button onclick="step(5)">+5°</button>
    </div>
    <div class="chips3">
      <button onclick="sendAngle(0,true)">0°</button>
      <button onclick="sendAngle(90,true)">90°</button>
      <button onclick="sendAngle(180,true)">180°</button>
    </div>

    <div style="margin-top:12px;border-top:1px solid var(--line);padding-top:10px">
      <label class="k" style="display:block;margin-bottom:6px">Intervalo da Busca Automatica (segundos)</label>
      <div class="row">
        <input id="inpInt" type="number" min="3" max="3600" step="1" value="15" inputmode="numeric">
        <button class="primary" onclick="setInt()">SALVAR (s)</button>
      </div>
    </div>
  </section>

  <section class="grid g3">
    <div class="card"><div class="k">Solar (D33)</div><div id="vSol" class="v" style="color:var(--bad)">—</div><div class="s">ADC 12-bit</div></div>
    <div class="card"><div class="k">Temp (D4)</div><div id="vTmp" class="v" style="color:var(--tmp)">—</div><div id="vHi" class="s">HI: —</div></div>
    <div class="card"><div class="k">Umid (D4)</div><div id="vHum" class="v" style="color:var(--hum)">—</div><div id="vDht" class="s">DHT22</div></div>
    <div class="card"><div class="k">MQ135 (D32)</div><div id="vM135" class="v" style="color:var(--acc)">—</div><div class="s">Ar / VOCs</div></div>
    <div class="card"><div class="k">MQ2 (D35)</div><div id="vM2" class="v" style="color:var(--info)">—</div><div class="s">Gas / Fumaca</div></div>
    <div class="card"><div class="k">MQ3 (D34)</div><div id="vM3" class="v" style="color:var(--warn)">—</div><div class="s">Alcool</div></div>
  </section>

  <div class="note">Use <b>atalaia3</b> / <b>12345678</b> • Atualizacao a cada 500 ms • USB (115200) continua ativo</div>
</div>

<script>
const $=id=>document.getElementById(id);
let angCur=90, bestCur=NaN, lastTx=0, drag=false, intDirty=false;

function drawDial(a,b){
  const c=$('dial'), ctx=c.getContext('2d'), w=c.width, h=c.height;
  ctx.clearRect(0,0,w,h);
  const cx=w/2, cy=h-20, r=Math.min(w*0.43,h-36);
  ctx.strokeStyle='#1d3323'; ctx.lineWidth=3;
  ctx.beginPath(); ctx.arc(cx,cy,r,Math.PI,0,false); ctx.stroke();
  ctx.font='11px Consolas,monospace'; ctx.fillStyle='#7da388';
  for(let d=0;d<=180;d+=15){
    const rd=Math.PI-(d*Math.PI)/180, len=d%45===0?12:6;
    ctx.strokeStyle=d%45===0?'#3b784e':'#1d3323'; ctx.lineWidth=d%45===0?2:1;
    ctx.beginPath(); ctx.moveTo(cx+Math.cos(rd)*(r-len),cy-Math.sin(rd)*(r-len)); ctx.lineTo(cx+Math.cos(rd)*r,cy-Math.sin(rd)*r); ctx.stroke();
    if(d%45===0) ctx.fillText(d+'°',cx+Math.cos(rd)*(r+15)-10,cy-Math.sin(rd)*(r+15)+4);
  }
  if(Number.isFinite(b)){
    const br=Math.PI-(b*Math.PI)/180;
    ctx.save(); ctx.setLineDash([5,4]); ctx.strokeStyle='#ffd166'; ctx.lineWidth=2;
    ctx.beginPath(); ctx.moveTo(cx,cy); ctx.lineTo(cx+Math.cos(br)*r,cy-Math.sin(br)*r); ctx.stroke(); ctx.restore();
  }
  const rd=Math.PI-(a*Math.PI)/180;
  ctx.strokeStyle='#5cff8d'; ctx.lineWidth=4;
  ctx.beginPath(); ctx.moveTo(cx,cy); ctx.lineTo(cx+Math.cos(rd)*(r-5),cy-Math.sin(rd)*(r-5)); ctx.stroke();
  ctx.fillStyle='#5cff8d'; ctx.beginPath(); ctx.arc(cx,cy,6,0,Math.PI*2); ctx.fill();
  ctx.font='bold 14px Consolas,monospace'; ctx.fillText(a.toFixed(1)+'°',cx-22,cy+17);
}

async function cmd(qs){
  try{ await fetch('/api/cmd?'+qs,{cache:'no-store'}); }catch(e){}
}

function sendAngle(a,force){
  const v=Math.max(0,Math.min(180,Math.round(a*10)/10));
  angCur=v; $('sld').value=v; $('inpAng').value=v.toFixed(1);
  drawDial(v,bestCur);
  const now=performance.now();
  if(force||now-lastTx>=55){ lastTx=now; cmd('angle='+v.toFixed(1)); }
}
function step(d){ sendAngle(angCur+d,true); }
function setInt(){
  const s=Math.max(3,Math.min(3600,Math.round(parseFloat($('inpInt').value)||15)));
  $('inpInt').value=s; intDirty=false; cmd('interval='+s);
}
$('inpInt').addEventListener('focus',()=>intDirty=true);
$('sld').addEventListener('input',e=>sendAngle(parseFloat(e.target.value),false));
$('sld').addEventListener('change',e=>sendAngle(parseFloat(e.target.value),true));

const dial=$('dial');
function pick(ev){
  const rc=dial.getBoundingClientRect();
  const x=(ev.clientX-rc.left)*(dial.width/rc.width);
  const y=(ev.clientY-rc.top)*(dial.height/rc.height);
  const deg=180-(Math.atan2(Math.max(0,(dial.height-20)-y),x-dial.width/2)*180)/Math.PI;
  sendAngle(deg,false);
}
dial.addEventListener('pointerdown',e=>{drag=true;dial.setPointerCapture(e.pointerId);pick(e);});
dial.addEventListener('pointermove',e=>{if(drag)pick(e);});
dial.addEventListener('pointerup',()=>{if(drag){drag=false;sendAngle(angCur,true);}});

async function poll(){
  try{
    const r=await fetch('/api/data',{cache:'no-store'});
    const d=await r.json();
    $('badge').textContent='ONLINE'; $('badge').className='pill ok';
    $('vSol').textContent=d.solar;
    $('vM135').textContent=d.mq135;
    $('vM2').textContent=d.mq2;
    $('vM3').textContent=d.mq3;
    if(d.dht_ok===1&&d.temp!==null){
      $('vTmp').textContent=d.temp.toFixed(1)+'°C';
      $('vHum').textContent=d.hum.toFixed(1)+'%';
      $('vHi').textContent='HI: '+d.hi.toFixed(1)+'°C';
      $('vDht').textContent='DHT22 OK';
    }else{
      $('vDht').textContent='SEM SINAL';
    }
    if(!drag){
      angCur=d.servo;
      $('sld').value=d.servo;
      if(document.activeElement!==$('inpAng')) $('inpAng').value=d.servo.toFixed(1);
    }
    bestCur=d.best_ang;
    $('vAng').textContent=d.servo.toFixed(1)+'°';
    $('vUs').textContent=d.servo_us+' µs';
    $('vBest').textContent=d.best_ang.toFixed(1)+'° ('+d.best_sol+')';
    if(!intDirty && document.activeElement!==$('inpInt')) $('inpInt').value=d.scan_interval_s;

    if(d.scanning===1){
      $('srvMode').textContent='BUSCANDO...'; $('srvMode').className='pill warn';
      $('vNext').textContent='varrendo';
    }else if(d.mode==='manual'){
      $('srvMode').textContent='MANUAL'; $('srvMode').className='pill';
      $('vNext').textContent='pausado';
    }else{
      $('srvMode').textContent='AUTO ('+d.scan_interval_s+'s)'; $('srvMode').className='pill ok';
      $('vNext').textContent=d.next_scan_s.toFixed(1)+' s';
    }
    $('bAuto').className=d.mode==='auto'?'active':'';
    $('bMan').className=d.mode==='manual'?'active':'';
    drawDial(angCur,bestCur);
  }catch(e){
    $('badge').textContent='OFFLINE'; $('badge').className='pill warn';
  }
}

let deferredPrompt=null;
window.addEventListener('beforeinstallprompt',e=>{
  e.preventDefault();
  deferredPrompt=e;
  $('pwaMsg').textContent='Pronto para instalar direto no aparelho.';
});
window.addEventListener('appinstalled',()=>{
  $('pwaMsg').textContent='App instalado com sucesso!';
  $('btnPwa').style.display='none';
});
if('serviceWorker' in navigator){
  navigator.serviceWorker.register('/sw.js').catch(()=>{});
}
async function installPwa(){
  if(deferredPrompt){
    deferredPrompt.prompt();
    await deferredPrompt.userChoice;
    deferredPrompt=null;
    return;
  }
  const ua=navigator.userAgent||'';
  const isIos=/iPhone|iPad|iPod/i.test(ua);
  const isStandalone=window.matchMedia('(display-mode: standalone)').matches||window.navigator.standalone;
  if(isStandalone){
    $('pwaMsg').textContent='Ja esta rodando em modo app.';
    return;
  }
  if(isIos){
    $('pwaMsg').textContent='iOS: toque em Compartilhar (quadrado com seta) e depois em Adicionar a Tela de Inicio.';
  }else{
    $('pwaMsg').textContent='Android/PC: abra o menu do navegador (3 pontos) e toque em Instalar app ou Adicionar a tela inicial.';
  }
}
drawDial(90,NaN);
setInterval(poll,500);
poll();
</script>
</body>
</html>)HTML";

// ===== ASSETS PWA EM PROGMEM (ZERO SPIFFS) =====
const char PWA_MANIFEST[] PROGMEM = R"JSON({
  "name": "Atalaia 3 Solar Tracker",
  "short_name": "Atalaia 3",
  "start_url": "/",
  "scope": "/",
  "display": "standalone",
  "background_color": "#050906",
  "theme_color": "#050906",
  "orientation": "portrait",
  "icons": [
    { "src": "/icon.svg", "sizes": "192x192 512x512", "type": "image/svg+xml", "purpose": "any maskable" }
  ]
})JSON";

const char PWA_ICON_SVG[] PROGMEM = R"SVG(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 192 192">
  <rect width="192" height="192" rx="36" fill="#050906"/>
  <circle cx="96" cy="96" r="68" fill="none" stroke="#1d3323" stroke-width="8"/>
  <path d="M40 124 A56 56 0 0 1 152 124" fill="none" stroke="#5cff8d" stroke-width="10" stroke-linecap="round"/>
  <line x1="96" y1="124" x2="134" y2="70" stroke="#ffd166" stroke-width="10" stroke-linecap="round"/>
  <circle cx="96" cy="124" r="10" fill="#5cff8d"/>
  <text x="96" y="164" fill="#dcfce7" font-family="monospace" font-size="22" font-weight="bold" text-anchor="middle">ATALAIA 3</text>
</svg>)SVG";

const char PWA_SW_JS[] PROGMEM = R"JS(
const C='atalaia3-v1';
self.addEventListener('install',e=>{self.skipWaiting();});
self.addEventListener('activate',e=>{e.waitUntil(clients.claim());});
self.addEventListener('fetch',e=>{
  if(e.request.url.includes('/api/')) return;
  e.respondWith(fetch(e.request).catch(()=>caches.match('/')));
});
)JS";

// ===== PWM SERVO & LED 1 (COMPATIVEL CORE 2.x E 3.x) =====
void servoSetupPWM() {
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(PIN_SERVO, SERVO_FREQ_HZ, SERVO_RES_BITS);
#else
  ledcSetup(SERVO_CH_V2, SERVO_FREQ_HZ, SERVO_RES_BITS);
  ledcAttachPin(PIN_SERVO, SERVO_CH_V2);
#endif
}

void led1SetupPWM() {
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(PIN_LED1, LED1_FREQ_HZ, LED1_RES_BITS);
#else
  ledcSetup(LED1_CH_V2, LED1_FREQ_HZ, LED1_RES_BITS);
  ledcAttachPin(PIN_LED1, LED1_CH_V2);
#endif
}

void setLed1Duty(uint8_t duty) {
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(PIN_LED1, duty);
#else
  ledcWrite(LED1_CH_V2, duty);
#endif
}

void triggerCollectPulse(unsigned long durMs = LED1_PULSE_MS) {
  led1PulseActive = true;
  led1PulseEndMs  = millis() + durMs;
  setLed1Duty(LED1_DUTY_PULSE);
}

void setServoAngle(float angleDeg) {
  if (angleDeg < 0.0f)   angleDeg = 0.0f;
  if (angleDeg > 180.0f) angleDeg = 180.0f;
  currentAngle = angleDeg;
  float us = SERVO_MAX_US - (angleDeg / 180.0f) * (SERVO_MAX_US - SERVO_MIN_US);
  currentUs = (int)(us + 0.5f);
  uint32_t maxDuty = (1UL << SERVO_RES_BITS) - 1;
  uint32_t duty = (uint32_t)((us / 20000.0f) * maxDuty);
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(PIN_SERVO, duty);
#else
  ledcWrite(SERVO_CH_V2, duty);
#endif
}

int readSolarAvg() {
  long sum = 0;
  long sumMv = 0;
  for (int i = 0; i < SOLAR_AVG_SAMPLES; i++) {
    sum += analogRead(PIN_SOLAR);
    sumMv += analogReadMilliVolts(PIN_SOLAR);
    delayMicroseconds(150);
  }
  lastSolarMv = (int)(sumMv / SOLAR_AVG_SAMPLES);
  return (int)(sum / SOLAR_AVG_SAMPLES);
}

void setScanIntervalSec(long sec) {
  if (sec < 3) sec = 3;
  if (sec > 3600) sec = 3600;
  rescanIntervalMs = (unsigned long)sec * 1000UL;
  if (trackerMode == MODE_AUTO && scanState == SCAN_IDLE) {
    nextScanMs = millis() + rescanIntervalMs;
  }
}

void triggerPeakFeedback(unsigned long durMs = 140) {
  led2Active = true;
  alertEndMs = millis() + durMs;
  digitalWrite(PIN_LED2, HIGH);
  if (buzzerEn) digitalWrite(PIN_BUZZER, HIGH);
}

void updateFeedback(unsigned long now) {
  if (led2Active && (long)(now - alertEndMs) >= 0) {
    led2Active = false;
    digitalWrite(PIN_LED2, LOW);
    digitalWrite(PIN_BUZZER, LOW);
  }
  if (now - lastWifiChk >= 250) {
    lastWifiChk = now;
    wifiClients = (uint8_t)WiFi.softAPgetStationNum();
    led1WifiOn  = (wifiClients > 0);
    if (!led1PulseActive) {
      setLed1Duty(led1WifiOn ? LED1_DUTY_WIFI : LED1_DUTY_OFF);
    }
  }
  if (led1PulseActive && (long)(now - led1PulseEndMs) >= 0) {
    led1PulseActive = false;
    setLed1Duty(led1WifiOn ? LED1_DUTY_WIFI : LED1_DUTY_OFF);
  }
}

void startSolarScan(unsigned long now) {
  if (scanState == SCAN_MOVING) return; // evita sobrepor varredura
  scanState    = SCAN_MOVING;
  curBestSolar = -1;
  curBestAngle = currentAngle;
  if (currentAngle <= 90.0f) { scanForward = true; scanAngle = 0.0f; }
  else { scanForward = false; scanAngle = 180.0f; }
  setServoAngle(scanAngle);
  scanStepMs = now;
}

void updateSolarScan(unsigned long now) {
  if (trackerMode != MODE_AUTO) { scanState = SCAN_IDLE; return; }
  if (scanState == SCAN_IDLE) {
    if ((long)(now - nextScanMs) >= 0) startSolarScan(now);
    return;
  }
  if (now - scanStepMs < SCAN_SETTLE_MS) return;

  readSolarAvg();
  int val = lastSolarMv; // Usa mV calibrado (evita zona morta do analogRead bruto)
  if (val > curBestSolar) { curBestSolar = val; curBestAngle = scanAngle; }

  bool done = false;
  if (scanForward) { scanAngle += SCAN_STEP_DEG; if (scanAngle > 180.0f) done = true; }
  else { scanAngle -= SCAN_STEP_DEG; if (scanAngle < 0.0f) done = true; }

  if (done) {
    bestSolar = curBestSolar;
    bestAngle = curBestAngle;
    setServoAngle(bestAngle);
    scanState = SCAN_IDLE;

    if (bestSolar <= 155) { // Piso ADC sem luz direta (~142 mV)
      // Evita travar em 0.0 graus por 15 min quando sem luz / sinal baixo
      sameAngleCnt = 0;
      isResting15m = false;
    } else if (fabsf(bestAngle - lastBestAngle) < 0.1f) {
      sameAngleCnt++;
    } else {
      lastBestAngle = bestAngle;
      sameAngleCnt  = 1;
    }

    if (sameAngleCnt >= SAME_ANG_LIMIT) {
      isResting15m = true;
      sameAngleCnt = 0; // zera para o proximo ciclo apos 15 min
      nextScanMs   = now + REST_INTERVAL_MS;
    } else {
      isResting15m = false;
      nextScanMs   = now + rescanIntervalMs;
    }

    triggerPeakFeedback(140);
  } else {
    setServoAngle(scanAngle);
    scanStepMs = now;
  }
}

void lerDHT() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  if (!isnan(h) && !isnan(t)) {
    dhtOk   = true;
    lastHum = h;
    lastTmp = t;
    lastHi  = dht.computeHeatIndex(t, h, false);
  } else {
    dhtOk = false;
  }

  if (bmpOk) {
    float bt = bmp.readTemperature();
    float bp = bmp.readPressure() / 100.0f;
    if (!isnan(bt) && bp > 300.0f && bp < 1200.0f) {
      lastBmpT  = bt;
      lastPress = bp;
      lastAlt   = bmp.readAltitude(101325);
    }
  }

  bool okD = dhtOk && !isnan(lastTmp);
  bool okB = bmpOk && !isnan(lastBmpT);
  if (okD && okB) lastTempOf = (lastTmp + lastBmpT) * 0.5f;
  else if (okD)   lastTempOf = lastTmp;
  else if (okB)   lastTempOf = lastBmpT;
  else            lastTempOf = NAN;
}

String buildTelemetryJson(unsigned long now) {
  long nextScanInMs = 0;
  if (trackerMode == MODE_AUTO && scanState == SCAN_IDLE) {
    nextScanInMs = (long)(nextScanMs - now);
    if (nextScanInMs < 0) nextScanInMs = 0;
  }
  char buf[704];
  const char* modeStr = (trackerMode == MODE_AUTO) ? "auto" : "manual";
  int scanning = (scanState == SCAN_MOVING) ? 1 : 0;
  int intervalS = (int)(rescanIntervalMs / 1000UL);

  char sTemp[12], sHum[12], sHi[12], sBmpT[12], sPress[12], sAlt[12], sOf[12];
  if (dhtOk && !isnan(lastTmp))   snprintf(sTemp, sizeof(sTemp), "%.2f", lastTmp);   else strcpy(sTemp, "null");
  if (dhtOk && !isnan(lastHum))   snprintf(sHum, sizeof(sHum), "%.2f", lastHum);     else strcpy(sHum, "null");
  if (dhtOk && !isnan(lastHi))    snprintf(sHi, sizeof(sHi), "%.2f", lastHi);        else strcpy(sHi, "null");
  if (bmpOk && !isnan(lastBmpT))  snprintf(sBmpT, sizeof(sBmpT), "%.2f", lastBmpT);  else strcpy(sBmpT, "null");
  if (bmpOk && !isnan(lastPress)) snprintf(sPress, sizeof(sPress), "%.2f", lastPress); else strcpy(sPress, "null");
  if (bmpOk && !isnan(lastAlt))   snprintf(sAlt, sizeof(sAlt), "%.1f", lastAlt);     else strcpy(sAlt, "null");
  if (!isnan(lastTempOf))         snprintf(sOf, sizeof(sOf), "%.2f", lastTempOf);    else strcpy(sOf, "null");

  snprintf(buf, sizeof(buf),
    "{\"ms\":%lu,\"mq135\":%d,\"mq2\":%d,\"mq3\":%d,\"solar\":%d,\"solar_mv\":%d,\"dht_ok\":%d,\"bmp_ok\":%d,\"temp\":%s,\"temp_dht\":%s,\"temp_bmp\":%s,\"hum\":%s,\"hi\":%s,\"press_hpa\":%s,\"alt_m\":%s,\"wifi_sta\":%u,\"led1\":%d,\"led2\":%d,\"buzz\":%d,\"servo\":%.1f,\"servo_us\":%d,\"mode\":\"%s\",\"scanning\":%d,\"best_ang\":%.1f,\"best_sol\":%d,\"next_scan_s\":%.1f,\"scan_interval_s\":%d,\"log_n\":%u,\"log_batch\":%u,\"log_flushes\":%u,\"log_max\":%u,\"log_rot\":%u,\"log_drop\":%lu,\"same_cnt\":%u,\"resting15m\":%d}",
    now, lastMq135, lastMq2, lastMq3, lastSolar, lastSolarMv, dhtOk ? 1 : 0, bmpOk ? 1 : 0,
    sOf, sTemp, sBmpT, sHum, sHi, sPress, sAlt, wifiClients, led1WifiOn ? 1 : 0, led2Active ? 1 : 0, buzzerEn ? 1 : 0,
    currentAngle, currentUs, modeStr, scanning, bestAngle, bestSolar, nextScanInMs / 1000.0f, intervalS,
    logCount, batchCount, batchFlushes, LOG_MAX_SAMPLES, logRotates, (unsigned long)logDropped, sameAngleCnt, isResting15m ? 1 : 0
  );
  return String(buf);
}

// ===== COMANDOS SERIAL (USB) =====
void handleCommand(String line) {
  line.trim();
  if (!line.length()) return;
  unsigned long now = millis();

  if (line.equalsIgnoreCase("AUTO") || line.indexOf("\"auto\"") >= 0) {
    trackerMode  = MODE_AUTO;
    isResting15m = false;
    sameAngleCnt = 0;
    nextScanMs   = now + 200;
    return;
  }
  if (line.equalsIgnoreCase("MANUAL") || line.indexOf("\"manual\"") >= 0) {
    trackerMode  = MODE_MANUAL;
    scanState    = SCAN_IDLE;
    isResting15m = false;
    sameAngleCnt = 0;
    return;
  }
  if (line.equalsIgnoreCase("FLUSHLOG") || line.indexOf("\"flushlog\"") >= 0) { logFlushBatch(); return; }
  if (line.equalsIgnoreCase("BEEP") || line.indexOf("\"beep\"") >= 0) { triggerPeakFeedback(140); return; }
  if (line.equalsIgnoreCase("BUZZ:1") || line.indexOf("\"buzz\":1") >= 0) { buzzerEn = true; return; }
  if (line.equalsIgnoreCase("BUZZ:0") || line.indexOf("\"buzz\":0") >= 0) { buzzerEn = false; return; }
  if (line.equalsIgnoreCase("CLEARLOG") || line.indexOf("\"clearlog\"") >= 0) {
    logClear();
    return;
  }
  if (line.equalsIgnoreCase("SCAN") || line.indexOf("\"scan\"") >= 0) {
    trackerMode  = MODE_AUTO;
    isResting15m = false;
    sameAngleCnt = 0;
    startSolarScan(now);
    return;
  }
  if (line.startsWith("A:") || line.startsWith("a:")) {
    trackerMode = MODE_MANUAL;
    scanState   = SCAN_IDLE;
    setServoAngle(line.substring(2).toFloat());
    return;
  }
  if (line.startsWith("I:") || line.startsWith("i:")) {
    setScanIntervalSec(line.substring(2).toInt());
    return;
  }
  int idxAng = line.indexOf("\"angle\":");
  if (idxAng >= 0) {
    trackerMode = MODE_MANUAL;
    scanState   = SCAN_IDLE;
    setServoAngle(line.substring(idxAng + 8).toFloat());
    return;
  }
  int idxSec = line.indexOf("\"sec\":");
  if (idxSec >= 0) {
    setScanIntervalSec(line.substring(idxSec + 6).toInt());
    return;
  }
}

void pollSerialCommands() {
  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    if (c == '\n' || c == '\r') {
      if (cmdBuf.length() > 0) { handleCommand(cmdBuf); cmdBuf = ""; }
    } else if (cmdBuf.length() < 128) {
      cmdBuf += c;
    }
  }
}

// ===== ROTAS HTTP (WI-FI AP) =====
void setupWebServer() {
  server.on("/", HTTP_GET, []() {
    server.send_P(200, "text/html; charset=utf-8", ANALYTICS_HTML);
  });

  server.on("/api/data", HTTP_GET, []() {
    server.sendHeader("Access-Control-Allow-Origin", "*");
    server.send(200, "application/json", buildTelemetryJson(millis()));
  });

  server.on("/api/cmd", HTTP_GET, []() {
    unsigned long now = millis();
    if (server.hasArg("mode")) {
      String m = server.arg("mode");
      isResting15m = false;
      sameAngleCnt = 0;
      if (m == "auto") { trackerMode = MODE_AUTO; nextScanMs = now + 200; }
      else if (m == "manual") { trackerMode = MODE_MANUAL; scanState = SCAN_IDLE; }
    }
    if (server.hasArg("scan")) {
      trackerMode  = MODE_AUTO;
      isResting15m = false;
      sameAngleCnt = 0;
      startSolarScan(now);
    }
    if (server.hasArg("angle")) {
      trackerMode = MODE_MANUAL;
      scanState   = SCAN_IDLE;
      setServoAngle(server.arg("angle").toFloat());
    }
    if (server.hasArg("interval")) {
      setScanIntervalSec(server.arg("interval").toInt());
    }
    if (server.hasArg("buzz")) { buzzerEn = server.arg("buzz") == "1"; }
    if (server.hasArg("beep")) { triggerPeakFeedback(140); }
    if (server.hasArg("flushlog")) { logFlushBatch(); }
    server.sendHeader("Access-Control-Allow-Origin", "*");
    server.send(200, "application/json", buildTelemetryJson(now));
  });

  server.on("/api/log", HTTP_GET, []() {
    server.sendHeader("Access-Control-Allow-Origin", "*");
    server.sendHeader("Content-Disposition", "attachment; filename=\"atalaia3_ram_log.csv\"");
    server.setContentLength(CONTENT_LENGTH_UNKNOWN);
    server.send(200, "text/csv; charset=utf-8", "");
    logFlushBatch();
    server.sendContent("ms,mq135,mq2,mq3,solar,temp_of,hum,press_hpa,servo,dht_ok,bmp_ok,mode\n");
    char row[112];
    for (uint16_t i = 0; i < logCount; i++) {
      const LogSample &s = logBuf[i];
      const char* m = (s.flags & 2) ? "manual" : "auto";
      int dok = (s.flags & 1) ? 1 : 0;
      int bok = (s.flags & 4) ? 1 : 0;
      snprintf(row, sizeof(row), "%lu,%u,%u,%u,%u,%.1f,%.1f,%.1f,%.1f,%d,%d,%s\n",
        (unsigned long)s.ms, s.mq135, s.mq2, s.mq3, s.solar,
        s.temp_x10 == -32768 ? 0.0f : s.temp_x10 / 10.0f,
        s.hum_x10 == -32768 ? 0.0f : s.hum_x10 / 10.0f,
        s.press_x10 / 10.0f, s.servo_x10 / 10.0f, dok, bok, m);
      server.sendContent(row);
    }
    server.sendContent("");
  });

  server.on("/api/log/clear", HTTP_GET, []() {
    logClear();
    server.sendHeader("Access-Control-Allow-Origin", "*");
    server.send(200, "application/json", buildTelemetryJson(millis()));
  });

  auto redirectPortal = []() {
    server.sendHeader("Location", "http://192.168.4.1/", true);
    server.send(302, "text/plain", "");
  };

  server.on("/manifest.json", HTTP_GET, []() {
    server.send_P(200, "application/manifest+json; charset=utf-8", PWA_MANIFEST);
  });
  server.on("/icon.svg", HTTP_GET, []() {
    server.send_P(200, "image/svg+xml", PWA_ICON_SVG);
  });
  server.on("/sw.js", HTTP_GET, []() {
    server.sendHeader("Service-Worker-Allowed", "/");
    server.send_P(200, "application/javascript; charset=utf-8", PWA_SW_JS);
  });

  // Deteccao Captive Portal (Android, iOS, macOS, Windows)
  server.on("/generate_204", HTTP_GET, redirectPortal);
  server.on("/gen_204", HTTP_GET, redirectPortal);
  server.on("/hotspot-detect.html", HTTP_GET, redirectPortal);
  server.on("/library/test/success.html", HTTP_GET, redirectPortal);
  server.on("/connecttest.txt", HTTP_GET, redirectPortal);
  server.on("/ncsi.txt", HTTP_GET, redirectPortal);
  server.on("/redirect", HTTP_GET, redirectPortal);
  server.onNotFound(redirectPortal);

  server.begin();
}

void logRecordSample(unsigned long now) {
  LogSample &s = batchBuf[batchCount++];
  s.ms        = (uint32_t)now;
  s.mq135     = (uint16_t)lastMq135;
  s.mq2       = (uint16_t)lastMq2;
  s.mq3       = (uint16_t)lastMq3;
  s.solar     = (uint16_t)lastSolar;
  s.temp_x10  = !isnan(lastTempOf) ? (int16_t)(lastTempOf * 10.0f) : (int16_t)-32768;
  s.hum_x10   = (dhtOk && !isnan(lastHum)) ? (int16_t)(lastHum * 10.0f) : (int16_t)-32768;
  s.press_x10 = (bmpOk && !isnan(lastPress)) ? (uint16_t)(lastPress * 10.0f) : 0;
  s.servo_x10 = (int16_t)(currentAngle * 10.0f);
  s.flags     = (uint8_t)((dhtOk ? 1 : 0) | ((trackerMode == MODE_MANUAL) ? 2 : 0) | (bmpOk ? 4 : 0));
  s.pad       = 0;
  if (batchCount >= LOG_BATCH_SIZE) logFlushBatch();
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  servoSetupPWM();
  setServoAngle(90.0f);

  led1SetupPWM();
  setLed1Duty(LED1_DUTY_OFF);
  pinMode(PIN_LED2, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_LED2, LOW);
  digitalWrite(PIN_BUZZER, LOW);
  Wire.begin(PIN_SDA, PIN_SCL);
  bmpOk = bmp.begin();
  dht.begin();
  delay(1200);
  lerDHT();

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  WiFi.setSleep(false); // Sem modem sleep: mantem AP estavel
  dnsServer.start(DNS_PORT, "*", WiFi.softAPIP());
  setupWebServer();

  unsigned long now = millis();
  lastDhtMs  = now;
  nextScanMs = now + 800;
  lastLogMs  = now;
}

void loop() {
  dnsServer.processNextRequest();
  server.handleClient();
  pollSerialCommands();

  unsigned long now = millis();
  updateFeedback(now);
  updateSolarScan(now);

  if (now - lastDhtMs >= DHT_INTERVAL_MS) {
    lastDhtMs = now;
    lerDHT();
  }

  if (now - lastSerialMs >= SERIAL_INTERVAL_MS) {
    lastSerialMs = now;
    lastMq135 = analogRead(PIN_MQ135);
    lastMq2   = analogRead(PIN_MQ2);
    lastMq3   = analogRead(PIN_MQ3);
    lastSolar = readSolarAvg();
    triggerCollectPulse(LED1_PULSE_MS);
    Serial.println(buildTelemetryJson(now));
  }

  if (now - lastLogMs >= LOG_INTERVAL_MS) {
    lastLogMs = now;
    logRecordSample(now);
  }
}
