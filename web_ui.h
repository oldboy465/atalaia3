#pragma once
#include <pgmspace.h>

// Gerado automaticamente a partir de monitor_atalaia3_analytics.html
const char ANALYTICS_HTML[] PROGMEM = R"ATALAIA(<!doctype html>
<html lang="pt-BR">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Atalaia 3 — Analytics Engine</title>
<link rel="manifest" href="/manifest.json">
<link rel="icon" type="image/svg+xml" href="/icon.svg">
<link rel="apple-touch-icon" href="/icon.svg">
<meta name="theme-color" content="#050906">
<meta name="mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
<meta name="apple-mobile-web-app-title" content="Atalaia 3">
<style>
  :root {
    --bg:#050906; --panel:#0b130d; --panel2:#0f1912; --line:#1d3323;
    --txt:#d9f9e1; --mut:#7da388; --acc:#5cff8d; --warn:#ffd166;
    --bad:#ff6b6b; --info:#4dd2ff; --purp:#c77dff; --tmp:#ff9f43; --hum:#38bdf8;
  }
  * { box-sizing:border-box; }
  body {
    margin:0; background:var(--bg); color:var(--txt);
    font:12.5px/1.4 Consolas,"Courier New",monospace; padding:12px;
  }
  h1,h2,h3 { margin:0 0 6px; font-weight:700; letter-spacing:.3px; }
  h1 { font-size:16px; color:var(--acc); }
  h2 { font-size:12.5px; color:#a9f5be; text-transform:uppercase; }
  h3 { font-size:11.5px; color:var(--mut); text-transform:uppercase; }
  .top {
    display:flex; gap:8px; flex-wrap:wrap; align-items:center; justify-content:space-between;
    background:var(--panel); border:1px solid var(--line); padding:10px 12px; margin-bottom:10px;
  }
  .controls { display:flex; gap:6px; flex-wrap:wrap; align-items:center; }
  button, select, input[type="number"], label.btn {
    background:#132418; color:#9df7b6; border:1px solid #2b5938;
    padding:5px 9px; font:inherit; cursor:pointer;
  }
  button:hover, label.btn:hover { background:#1b3623; }
  button.danger { background:#2a1212; border-color:#6e2a2a; color:#ffa0a0; }
  input[type="number"] { width:62px; padding:4px 6px; color:var(--txt); background:#09110b; }
  .pill { padding:3px 8px; border:1px solid var(--line); background:#0a120c; font-size:11.5px; color:var(--mut); }
  .pill.ok { border-color:#2d6b3f; color:var(--acc); }
  .pill.err { border-color:#7d2e2e; color:#ff9e9e; }

  .tabs { display:flex; gap:4px; flex-wrap:wrap; margin-bottom:10px; border-bottom:1px solid var(--line); padding-bottom:6px; }
  .tab {
    background:#142619; border:1px solid #356343; color:#c8f0d3;
    padding:7px 12px; cursor:pointer; font:inherit; font-weight:600;
    border-radius:4px; transition:background .15s, border-color .15s, color .15s;
  }
  .tab:hover {
    background:#1f3d28; border-color:#5cff8d; color:#ecfff1;
  }
  .tab.active {
    background:#1e462a; border-color:var(--acc); color:#7dffaa;
    font-weight:700; box-shadow:0 0 8px rgba(92,255,141,.28);
  }
  .pane { display:none; }
  .pane.active { display:block; }

  .kpis { display:grid; grid-template-columns:repeat(6,1fr); gap:8px; margin-bottom:10px; }
  @media (max-width:1200px){ .kpis { grid-template-columns:repeat(3,1fr); } }
  @media (max-width:650px){ .kpis { grid-template-columns:repeat(2,1fr); } }
  .kpi { background:var(--panel); border:1px solid var(--line); padding:8px 10px; }
  .kpi .k { font-size:10.5px; color:var(--mut); text-transform:uppercase; }
  .kpi .v { font-size:18px; font-weight:700; color:var(--acc); margin-top:2px; }
  .kpi .s { font-size:10.5px; color:var(--mut); }

  .grid2 { display:grid; grid-template-columns:1fr 1fr; gap:10px; margin-bottom:10px; }
  .grid3 { display:grid; grid-template-columns:repeat(3,1fr); gap:8px; margin-bottom:10px; }
  .grid4 { display:grid; grid-template-columns:repeat(4,1fr); gap:8px; margin-bottom:10px; }
  @media (max-width:1150px){ .grid4 { grid-template-columns:repeat(2,1fr); } .grid3 { grid-template-columns:1fr 1fr; } }
  @media (max-width:800px){ .grid2,.grid3,.grid4 { grid-template-columns:1fr; } }

  .panel { background:var(--panel); border:1px solid var(--line); padding:10px; margin-bottom:10px; }
  .card { background:var(--panel); border:1px solid var(--line); padding:9px; }
  .card-head {
    display:flex; justify-content:space-between; align-items:center;
    border-bottom:1px solid #16261b; padding-bottom:5px; margin-bottom:5px;
  }
  .badge { font-size:10.5px; padding:2px 6px; border:1px solid #2b5938; background:#132418; color:#9df7b6; }
  .badge.warn { background:#33280d; border-color:#7d601d; color:var(--warn); }
  .badge.bad  { background:#361313; border-color:#822e2e; color:#ff9e9e; }
  .badge.info { background:#0e2530; border-color:#235f78; color:#8de2ff; }
  .big { font-size:22px; font-weight:700; }
  .bar { height:5px; background:#09110b; border:1px solid #182b1e; margin:5px 0; overflow:hidden; }
  .bar > i { display:block; height:100%; width:0%; }
  .mini-grid { display:grid; grid-template-columns:repeat(2,1fr); gap:4px; font-size:10.5px; }
  .mcell { background:#08100a; border:1px solid #152419; padding:3px 6px; }
  .mcell span { display:block; color:var(--mut); font-size:9.5px; }

  canvas { width:100%; background:#050806; border:1px solid #182b1e; display:block; }
  .toggles { display:flex; gap:10px; flex-wrap:wrap; margin-top:6px; font-size:11.5px; align-items:center; }
  .toggles label { display:flex; align-items:center; gap:4px; cursor:pointer; }
  .dot { display:inline-block; width:9px; height:9px; }

  table { width:100%; border-collapse:collapse; font-size:11px; }
  th, td { border:1px solid #182b1e; padding:4px 6px; text-align:right; white-space:nowrap; }
  th { background:#0e1911; color:#a9f5be; text-align:center; position:sticky; top:0; }
  td.left, th.left { text-align:left; }
  td.center { text-align:center; }
  .scroll { max-height:290px; overflow:auto; border:1px solid #182b1e; }
  .note { font-size:11px; color:var(--mut); margin-top:6px; border-left:2px solid #2b5938; padding-left:8px; }
  .foot { font-size:10.5px; color:var(--mut); text-align:center; padding:8px 0 2px; }

  html, body { max-width:100%; overflow-x:hidden; }
  canvas { max-width:100%; height:auto; }
  .tabs { -webkit-overflow-scrolling:touch; scrollbar-width:thin; }
  @media (max-width:720px){
    body{padding:8px 8px 24px;font-size:12.5px}
    .top{padding:10px;gap:10px}
    .controls{width:100%;gap:6px}
    .controls button,.controls label.btn,.controls select,.controls input[type="number"]{
      min-height:44px;font-size:12.5px;flex:1 1 calc(50% - 6px);text-align:center;
      display:inline-flex;align-items:center;justify-content:center;border-radius:6px;
    }
    .controls .pill{flex:1 1 100%;text-align:center;min-height:36px;display:inline-flex;align-items:center;justify-content:center}
    .tabs{flex-wrap:nowrap;overflow-x:auto;overflow-y:hidden;padding-bottom:8px;gap:6px;scroll-snap-type:x proximity}
    .tab{white-space:nowrap;min-height:44px;padding:8px 14px;flex:0 0 auto;scroll-snap-align:start}
    .kpis{grid-template-columns:repeat(2,1fr);gap:6px}
    .grid2,.grid3,.grid4{grid-template-columns:1fr;gap:8px}
    .kpi .v{font-size:16px}
    .big{font-size:19px}
    .panel,.card{padding:10px}
    .scroll{overflow-x:auto;-webkit-overflow-scrolling:touch}
    input[type="range"]{min-height:36px;touch-action:none}
    #servoDial{width:100%;max-width:340px;height:auto;touch-action:none}
  }
</style>
</head>
<body>

<div class="top">
  <div>
    <h1>ATALAIA 3 // ANALYTICS ENGINE</h1>
    <div style="font-size:11px;color:var(--mut)">ESP32 DevKit V1 • ADC1 (MQ135 D32, MQ2 D35, MQ3 D34, SOLAR D33) • DHT22 (D4) • BMP180 (D21/D22) • Servo (D27) • LEDs (D18/D19) • Buzzer (D25)</div>
  </div>
  <div class="controls">
    <button id="btnConnect">Conectar COM (115200)</button>
    <button id="btnPause">Pausar</button>
    <button id="btnBaseline">Fixar Baseline (B₀)</button>
    <label class="btn">Carregar CSV<input id="fileCsv" type="file" accept=".csv" hidden></label>
    <button id="btnCsv">Exportar CSV Enriquecido</button>
    <button id="btnClear" class="danger">Limpar</button>
    <button id="btnWifi">Wi-Fi (192.168.4.1)</button>
    <button id="btnMute" class="danger">Bip: MUTADO</button>
    <button id="btnBeep">Testar Beep</button>
    <button id="btnFlush">Flush Lote</button>
    <span id="status" class="pill">Desconectado</span>
  </div>
</div>

<!-- KPIs GLOBAIS -->
<div class="kpis">
  <div class="kpi"><div class="k">Amostras / Descarte</div><div id="kSamples" class="v">0</div><div id="kBad" class="s">Descartadas: 0 (0,0%)</div></div>
  <div class="kpi"><div class="k">Duração / Taxa</div><div id="kDur" class="v">0,0 s</div><div id="kRate" class="s">Taxa: — Hz</div></div>
  <div class="kpi"><div class="k">IAG (Alteração Gas.)</div><div id="kIag" class="v">—</div><div id="kIagLbl" class="s">Experimental vs B₀</div></div>
  <div class="kpi"><div class="k">VPD (Clima DHT)</div><div id="kVpd" class="v">—</div><div id="kDht" class="s">DHT OK: 0 / 0</div></div>
  <div class="kpi"><div class="k">Confiabilidade</div><div id="kQual" class="v">—</div><div id="kSat" class="s">Saturação ADC: 0</div></div>
  <div class="kpi"><div class="k">Anomalias (Robusto)</div><div id="kAnom" class="v">0</div><div id="kAlert" class="s">Estado: AGUARDANDO</div></div>
</div>

<!-- ABAS DOS MÓDULOS -->
<div class="tabs">
  <button class="tab active" data-tab="overview">00. Visão Geral</button>
  <button class="tab" data-tab="stats">01. Estatística Avançada</button>
  <button class="tab" data-tab="air">02. Qualidade do Ar (MQ)</button>
  <button class="tab" data-tab="ts">03. Séries Temporais</button>
  <button class="tab" data-tab="corr">04. Correlações</button>
  <button class="tab" data-tab="climate">05. Clima &amp; VPD</button>
  <button class="tab" data-tab="solar">06. Solar &amp; Servo</button>
  <button class="tab" data-tab="quality">07. Confiabilidade</button>
  <button class="tab" data-tab="anomaly">08. Inteligência &amp; Anomalias</button>
  <button class="tab" data-tab="log">09. Log Bruto</button>
  <button class="tab" data-tab="glossary">10. Glossário &amp; Faixas</button>
</div>

<!-- 00. VISÃO GERAL -->
<div id="pane-overview" class="pane active">
  <div id="cards" class="grid4"></div>
  <div class="panel">
    <div style="display:flex;justify-content:space-between;align-items:center;flex-wrap:wrap;gap:6px;margin-bottom:6px">
      <h2>Séries Temporais ao Vivo (ADC 12-bit)</h2>
      <div class="controls">
        <select id="selScale"><option value="fixed">Escala fixa (0–4095)</option><option value="auto">Auto-escala</option></select>
        <select id="selWindow"><option value="60">Janela: 60 pts</option><option value="120">Janela: 120 pts</option><option value="240" selected>Janela: 240 pts</option><option value="0">Tudo</option></select>
        <label style="font-size:11px"><input type="checkbox" id="chkBase" checked> B₀</label>
        <label style="font-size:11px"><input type="checkbox" id="chkEma"> EMA</label>
      </div>
    </div>
    <canvas id="chartMain" width="1300" height="290"></canvas>
    <div id="toggles" class="toggles"></div>
  </div>
  <div class="note">
    Indicadores derivados são <b>relativos ao baseline e experimentais</b> (não representam ppm certificado nem W/m² calibrado). Para janelas curtas (&lt; 30 amostras), interprete correlações e anomalias com cautela.
  </div>
</div>

<!-- 01. ESTATÍSTICA AVANÇADA -->
<div id="pane-stats" class="pane">
  <div class="panel">
    <h2>Estatística Robusta &amp; Distribuição por Canal</h2>
    <div class="scroll" style="max-height:none">
      <table>
        <thead>
          <tr>
            <th class="left">Canal</th><th>n</th><th>Mín</th><th>P05</th><th>P25</th><th>Mediana</th><th>P75</th><th>P95</th><th>Máx</th>
            <th>Média</th><th>Variância</th><th>σ</th><th>SE</th><th>IQR</th><th>MAD</th><th>Ampl.</th><th>Skew</th><th>Kurt</th><th>CV%</th><th>SNR(dB)</th>
          </tr>
        </thead>
        <tbody id="statsBody"></tbody>
      </table>
    </div>
    <div class="note">
      <b>MAD</b> (desvio absoluto mediano) e <b>IQR</b> resistem a picos extremos. <b>Skewness</b> &gt; 0 indica cauda à direita (picos altos); <b>Curtose em excesso</b> &gt; 0 indica caudas pesadas (eventos extremos frequentes).
    </div>
  </div>
  <div class="panel">
    <div style="display:flex;justify-content:space-between;align-items:center;margin-bottom:6px">
      <h2>Histograma &amp; Percentis (P05 / Mediana / P95)</h2>
      <select id="selHist">
        <option value="mq135">MQ135 (D32)</option><option value="mq2">MQ2 (D35)</option>
        <option value="mq3">MQ3 (D34)</option><option value="solar">SOLAR (D33)</option>
        <option value="temp">Temp. Oficial (°C)</option>
        <option value="temp_dht">DHT Temp (°C)</option>
        <option value="temp_bmp">BMP180 Temp (°C)</option>
        <option value="hum">DHT Umidade (%)</option>
        <option value="press_hpa">BMP180 Pressão (hPa)</option>
        <option value="alt_m">BMP180 Altitude (m)</option>
      </select>
    </div>
    <canvas id="chartHist" width="1200" height="240"></canvas>
    <div id="histMeta" class="note">Sem dados.</div>
  </div>
</div>

<!-- 02. QUALIDADE DO AR -->
<div id="pane-air" class="pane">
  <div class="grid4" id="airCards"></div>
  <div class="panel">
    <h2>Probabilidade Heurística de Gases (Perfil MQ135 / MQ2 / MQ3)</h2>
    <div id="gasProbCards" class="grid4"></div>
    <div class="note">Estimativa relativa por assinatura cruzada dos 3 sensores MQ (não substitui analisador químico).</div>
  </div>
  <div class="panel">
    <h2>Índice de Alteração Gasosa (IAG) ao longo do tempo</h2>
    <canvas id="chartIag" width="1200" height="220"></canvas>
    <div class="note">
      <b>IAG_t = (1/3) · Σ |ADC_i,t − B₀,i| / B₀,i × 100</b> — mede a intensidade relativa combinada dos sensores MQ135, MQ2 e MQ3 frente ao baseline fixado. Não é índice sanitário oficial nem ppm.
    </div>
  </div>
</div>

<!-- 03. SÉRIES TEMPORAIS -->
<div id="pane-ts" class="pane">
  <div class="panel">
    <div style="display:flex;justify-content:space-between;align-items:center;flex-wrap:wrap;gap:6px;margin-bottom:6px">
      <h2>Decomposição Temporal (Bruto + SMA + EMA)</h2>
      <div class="controls">
        <select id="selTsCh">
          <option value="mq135">MQ135 (D32)</option><option value="mq2">MQ2 (D35)</option>
          <option value="mq3">MQ3 (D34)</option><option value="solar">SOLAR (D33)</option>
          <option value="temp">Temp. Oficial (°C)</option><option value="hum">DHT Umid. (%)</option>
          <option value="press_hpa">BMP180 Pressão (hPa)</option><option value="temp_bmp">BMP180 Temp (°C)</option>
          <option value="alt_m">BMP180 Altitude (m)</option>
        </select>
        <select id="selTsWin">
          <option value="10">Janela: 10 s</option><option value="30" selected>Janela: 30 s</option>
          <option value="60">Janela: 60 s</option><option value="120">Janela: 120 s</option>
        </select>
      </div>
    </div>
    <canvas id="chartTs" width="1200" height="260"></canvas>
    <div class="toggles" style="font-size:11px">
      <span><i class="dot" style="background:#5cff8d"></i>Bruto</span>
      <span><i class="dot" style="background:#4dd2ff"></i>SMA (média móvel simples)</span>
      <span><i class="dot" style="background:#ffd166"></i>EMA (média móvel exponencial)</span>
    </div>
  </div>
  <div class="panel">
    <h2>Indicadores Temporais por Canal (Janela Selecionada)</h2>
    <div class="scroll" style="max-height:none">
      <table>
        <thead>
          <tr>
            <th class="left">Canal</th><th>Inclinação (/s)</th><th>Aceleração (/s²)</th><th>Var. % Janela</th>
            <th>SMA</th><th>EMA</th><th>Ampl. Móvel</th><th>Volatilidade (σ)</th><th>Tempo &gt; B₀</th><th>Recuperação Est.</th>
          </tr>
        </thead>
        <tbody id="tsBody"></tbody>
      </table>
    </div>
  </div>
</div>

<!-- 04. CORRELAÇÕES -->
<div id="pane-corr" class="pane">
  <div class="panel">
    <div style="display:flex;justify-content:space-between;align-items:center;flex-wrap:wrap;gap:6px;margin-bottom:6px">
      <h2>Matriz de Associação Ambiental</h2>
      <select id="selCorrMode">
        <option value="pearson">Pearson (linear r)</option>
        <option value="spearman">Spearman (monotônica ρ)</option>
        <option value="cov">Covariância (escala original)</option>
      </select>
    </div>
    <div id="corrWrap"></div>
  </div>
  <div class="panel">
    <div style="display:flex;justify-content:space-between;align-items:center;flex-wrap:wrap;gap:6px;margin-bottom:6px">
      <h2>Correlação Cruzada com Defasagem (Cross-Correlation)</h2>
      <div class="controls">
        <select id="selX1">
          <option value="mq135">MQ135</option><option value="mq2" selected>MQ2</option><option value="mq3">MQ3</option>
          <option value="solar">SOLAR</option><option value="temp">TEMP OF.</option><option value="hum">UMID</option>
          <option value="press_hpa">PRESSÃO</option><option value="temp_bmp">TEMP BMP</option>
        </select>
        <span>×</span>
        <select id="selX2">
          <option value="mq135">MQ135</option><option value="mq2">MQ2</option><option value="mq3" selected>MQ3</option>
          <option value="solar">SOLAR</option><option value="temp">TEMP OF.</option><option value="hum">UMID</option>
          <option value="press_hpa">PRESSÃO</option><option value="temp_bmp">TEMP BMP</option>
        </select>
      </div>
    </div>
    <canvas id="chartXcorr" width="1200" height="200"></canvas>
    <div id="xcorrMeta" class="note">Necessário ao menos 12 amostras.</div>
  </div>
</div>

<!-- 05. CLIMA & VPD -->
<div id="pane-climate" class="pane">
  <div class="grid4" id="climateCards"></div>
  <div class="grid4" id="bmpCards"></div>
  <div class="panel">
    <h2>Série Higrotérmica — Temperatura, Índice de Calor, Orvalho (°C) &amp; Umidade (%)</h2>
    <canvas id="chartDht" width="1200" height="240"></canvas>
    <div class="toggles" style="font-size:11px">
      <span><i class="dot" style="background:var(--tmp)"></i>Temp (°C)</span>
      <span><i class="dot" style="background:var(--bad)"></i>Índice de Calor (°C)</span>
      <span><i class="dot" style="background:var(--purp)"></i>Ponto de Orvalho (°C)</span>
      <span><i class="dot" style="background:var(--hum)"></i>Umidade (%)</span>
    </div>
  </div>
  <div class="panel">
    <h2>Série Barométrica &amp; Comparativo Térmico — BMP180 (D21/D22) vs DHT22 (D4)</h2>
    <canvas id="chartBmp" width="1200" height="240"></canvas>
    <div class="toggles" style="font-size:11px">
      <span><i class="dot" style="background:#38ef7d"></i>Pressão (hPa)</span>
      <span><i class="dot" style="background:#ff9f43"></i>Temp. Oficial (°C)</span>
      <span><i class="dot" style="background:#ffd166"></i>Temp. DHT22 (°C)</span>
      <span><i class="dot" style="background:#a29bfe"></i>Temp. BMP180 (°C)</span>
    </div>
    <div id="bmpChartMeta" class="note">Aguardando leituras do BMP180.</div>
  </div>
</div>

<!-- 06. SOLAR & SERVO -->
<div id="pane-solar" class="pane">
  <div class="panel">
    <div style="display:flex;justify-content:space-between;align-items:center;flex-wrap:wrap;gap:8px;margin-bottom:8px">
      <h2>Controle de Precisao — Servo Solar Tracker (D27)</h2>
      <div class="controls">
        <button id="btnModeAuto" style="border-color:var(--acc);color:var(--acc)">AUTO (15s)</button>
        <button id="btnModeManual">MANUAL</button>
        <button id="btnScanNow">Buscar Sol Agora</button>
        <label style="font-size:11px;color:var(--mut)">Intervalo (s): <input id="srvInterval" type="number" min="3" max="3600" step="1" value="15" style="width:66px"></label>
        <button id="btnSrvInt">Salvar s</button>
        <span id="srvState" class="pill">AGUARDANDO</span>
      </div>
    </div>
    <div class="grid2" style="align-items:center">
      <div style="display:flex;justify-content:center">
        <canvas id="servoDial" width="380" height="220" style="max-width:380px;cursor:crosshair"></canvas>
      </div>
      <div>
        <div class="grid2" style="margin-bottom:8px">
          <div class="mcell"><span>Angulo Atual</span><b id="srvAng" style="font-size:18px;color:var(--acc)">90,0°</b></div>
          <div class="mcell"><span>Pulso PWM</span><b id="srvUs" style="font-size:18px;color:var(--info)">1450 µs</b></div>
          <div class="mcell"><span>Melhor Angulo / ADC</span><b id="srvBest" style="color:var(--warn)">—</b></div>
          <div class="mcell"><span>Proxima Busca (15s)</span><b id="srvNext" style="color:var(--purp)">—</b></div>
        </div>
        <div style="margin-bottom:8px">
          <label style="font-size:11px;color:var(--mut);display:block;margin-bottom:4px">Ajuste Fino com Mouse (0,0° a 180,0° • passo 0,1°)</label>
          <input id="srvSlider" type="range" min="0" max="180" step="0.1" value="90" style="width:100%;accent-color:var(--acc)">
        </div>
        <div class="controls">
          <label style="font-size:11px;color:var(--mut)">Injetar Angulo:</label>
          <input id="srvInput" type="number" min="0" max="180" step="0.1" value="90.0" style="width:78px">
          <button id="btnSrvApply">Aplicar</button>
          <button data-step="-5">-5°</button>
          <button data-step="-1">-1°</button>
          <button data-step="-0.1">-0,1°</button>
          <button data-step="0.1">+0,1°</button>
          <button data-step="1">+1°</button>
          <button data-step="5">+5°</button>
          <button data-abs="0">0°</button>
          <button data-abs="90">90°</button>
          <button data-abs="180">180°</button>
        </div>
        <div class="note">Arraste sobre o transferidor ou use o slider/input para travar imediatamente em modo MANUAL com resolucao de 0,1°.</div>
      </div>
    </div>
  </div>
  <div class="grid2">
    <div class="panel">
      <h2>Sensor SOLAR (D33) — Luminosidade Relativa</h2>
      <div class="grid2" id="solarCards" style="margin-bottom:0"></div>
      <div class="note">Integral acumulada expressa em <b>ADC·s</b> (sem calibração radiométrica em W/m²).</div>
    </div>
    <div class="panel">
      <h2>BMP180 &amp; Feedback de Hardware (D18 / D19 / D25)</h2>
      <div class="grid2" id="hwStatusCards" style="margin-bottom:0"></div>
      <div class="note">LED1 (D18): Wi-Fi AP conectado • LED2 (D19) + Buzzer (D25): pulso 140 ms ao travar no pico solar.</div>
    </div>
  </div>
</div>

<!-- 07. CONFIABILIDADE -->
<div id="pane-quality" class="pane">
  <div class="grid4" id="qualCards"></div>
  <div class="panel">
    <h2>Auditoria de Saturação ADC &amp; Sensores Congelados</h2>
    <div class="scroll" style="max-height:none">
      <table>
        <thead>
          <tr><th class="left">Canal</th><th>Sat. Baixa (=0)</th><th>Sat. Alta (≥4090)</th><th>% Saturado</th><th>% Valores Repetidos</th><th>Status</th></tr>
        </thead>
        <tbody id="qualBody"></tbody>
      </table>
    </div>
  </div>
</div>

<!-- 08. INTELIGÊNCIA & ANOMALIAS -->
<div id="pane-anomaly" class="pane">
  <div class="panel">
    <div style="display:flex;justify-content:space-between;align-items:center;flex-wrap:wrap;gap:6px;margin-bottom:6px">
      <h2>Monitoramento de Deriva &amp; Anomalias (Z-Robusto, EWMA &amp; CUSUM)</h2>
      <select id="selAnCh">
        <option value="mq135">MQ135 (D32)</option><option value="mq2">MQ2 (D35)</option>
        <option value="mq3">MQ3 (D34)</option><option value="solar">SOLAR (D33)</option>
        <option value="temp">Temp. Oficial (°C)</option><option value="hum">DHT Umid. (%)</option>
        <option value="press_hpa">BMP180 Pressão (hPa)</option><option value="temp_bmp">BMP180 Temp (°C)</option>
      </select>
    </div>
    <canvas id="chartCusum" width="1200" height="230"></canvas>
    <div class="note">
      <b>CUSUM+</b> detecta subida persistente; <b>CUSUM−</b> detecta queda persistente. <b>Z-score robusto</b> usa mediana e MAD: <code>0,6745 × (x − Mediana) / MAD</code> (anomalias quando |Z| &gt; 3,5).
    </div>
  </div>
  <div class="panel">
    <h2>Resumo de Anomalias &amp; Mudanças de Regime por Canal</h2>
    <div class="scroll" style="max-height:none">
      <table>
        <thead>
          <tr><th class="left">Canal</th><th>Z-Clássico</th><th>Z-Robusto (MAD)</th><th>Outliers IQR</th><th>EWMA Atual</th><th>CUSUM+ / CUSUM−</th><th>Regime</th></tr>
        </thead>
        <tbody id="anomBody"></tbody>
      </table>
    </div>
  </div>
</div>

<!-- 10. GLOSSARIO & FAIXAS -->
<div id="pane-glossary" class="pane">
  <div class="panel">
    <h2>Glossário Rápido, Faixas de Leitura e Conceitos Simples</h2>
    <div class="scroll" style="max-height:none">
      <table>
        <thead>
          <tr><th class="left">Variável / Componente</th><th class="left">Pino / Origem</th><th class="left">Conceito simples</th><th>Normal / Ideal</th><th>Atenção / Evento</th></tr>
        </thead>
        <tbody>
          <tr><td class="left"><b>LED 1 (Wi-Fi)</b></td><td class="left">D18 (330 Ω)</td><td class="left">Dupla função PWM (LEDC): pulso forte (100%) a cada coleta e brilho reduzido (~18%) contínuo com cliente Wi-Fi conectado.</td><td>Fraco = ≥1 cliente | Pulso = coleta</td><td>Apagado entre coletas se 0 clientes</td></tr>
          <tr><td class="left"><b>LED 2 + Buzzer</b></td><td class="left">D19 (330 Ω) + D25</td><td class="left">Pulso curto (140 ms) quando o servo trava no pico de luz.</td><td>Em repouso (apagado)</td><td>Pisca + bipa ao definir melhor ângulo</td></tr>
          <tr><td class="left"><b>Temp. Oficial (°C)</b></td><td class="left">Média DHT22 + BMP180</td><td class="left">Temperatura oficial unindo os dois sensores.</td><td>20 – 28 °C</td><td>&gt; 32 °C ou &lt; 18 °C</td></tr>
          <tr><td class="left"><b>Umidade (%)</b></td><td class="left">D4 (DHT22)</td><td class="left">Vapor de água no ar.</td><td>40 – 65%</td><td>&lt; 35% (seco) | &gt; 80% (condensação)</td></tr>
          <tr><td class="left"><b>Pressão (hPa)</b></td><td class="left">D21/D22 (BMP180)</td><td class="left">Peso do ar; queda rápida costuma preceder chuva.</td><td>1008 – 1020 hPa</td><td>&lt; 1002 hPa ou queda &gt; 2 hPa/h</td></tr>
          <tr><td class="left"><b>Altitude Est. (m)</b></td><td class="left">BMP180 (1013,25 hPa)</td><td class="left">Altura estimada sobre o nível do mar.</td><td>Referência local</td><td>Oscila com o clima</td></tr>
          <tr><td class="left"><b>Densidade do Ar (kg/m³)</b></td><td class="left">Derivado (P e T)</td><td class="left">Quão "pesado" está o ar; cai quando esquenta.</td><td>1,15 – 1,22</td><td>&lt; 1,12 (ar muito quente/raro)</td></tr>
          <tr><td class="left"><b>MQ135 (ADC)</b></td><td class="left">D32 (ADC1)</td><td class="left">Qualidade geral do ar (CO₂ eq., NH₃, VOCs, fumaça).</td><td>&lt; 1300</td><td>1301 – 2200 | &gt; 2200 alto</td></tr>
          <tr><td class="left"><b>MQ2 (ADC)</b></td><td class="left">D35 (ADC1)</td><td class="left">Gás inflamável (GLP/metano) e fumaça.</td><td>&lt; 1200</td><td>1201 – 2000 | &gt; 2000 alto</td></tr>
          <tr><td class="left"><b>MQ3 (ADC)</b></td><td class="left">D34 (ADC1)</td><td class="left">Vapor de álcool (etanol) e solventes.</td><td>&lt; 1200</td><td>1201 – 2000 | &gt; 2000 alto</td></tr>
          <tr><td class="left"><b>IAG (%)</b></td><td class="left">Derivado (MQs vs B₀)</td><td class="left">Variação média dos 3 MQs frente ao ar base.</td><td>0 – 10%</td><td>10 – 25% | &gt; 25% evento gasoso</td></tr>
          <tr><td class="left"><b>VPD (kPa)</b></td><td class="left">Derivado (T e UR)</td><td class="left">Quão seco/abafado está o ar.</td><td>0,4 – 1,2 kPa</td><td>&gt; 1,8 (seco) | &lt; 0,3 (úmido)</td></tr>
          <tr><td class="left"><b>Orvalho (°C)</b></td><td class="left">Derivado (T e UR)</td><td class="left">Temperatura onde o vapor vira gotícula.</td><td>ΔT−Orv &gt; 5 °C</td><td>ΔT−Orv &lt; 2 °C (condensação)</td></tr>
          <tr><td class="left"><b>Lote Memória (100)</b></td><td class="left">ESP32 SRAM</td><td class="left">Junta 100 amostras antes de gravar no buffer principal.</td><td>0 – 100 no lote</td><td>Botão Flush Lote força envio</td></tr>
        </tbody>
      </table>
    </div>
  </div>
</div>

<!-- 09. LOG BRUTO -->
<div id="pane-log" class="pane">
  <div class="panel">
    <h2>Calibração de Divisor Resistivo (V<sub>real</sub> = V<sub>pino</sub> × fator)</h2>
    <div class="controls" style="font-size:11.5px">
      <label>MQ135 <input type="number" step="0.01" min="1" value="1.00" id="f_mq135"></label>
      <label>MQ2 <input type="number" step="0.01" min="1" value="1.00" id="f_mq2"></label>
      <label>MQ3 <input type="number" step="0.01" min="1" value="1.00" id="f_mq3"></label>
      <label>SOLAR <input type="number" step="0.01" min="1" value="1.00" id="f_solar"></label>
      <span style="color:var(--mut)">BMP180 (D21/D22) opera via I2C digital — calibração direta em hPa / °C.</span>
    </div>
  </div>
  <div class="panel">
    <h2>Log Recente (Últimas 80 amostras)</h2>
    <div class="scroll">
      <table>
        <thead>
          <tr><th>#</th><th class="left">Hora</th><th>ms</th><th>MQ135</th><th>MQ2</th><th>MQ3</th><th>SOLAR</th><th>DHT</th><th>BMP</th><th>T_OF</th><th>T_DHT</th><th>T_BMP</th><th>%</th><th>hPa</th><th>ALT(m)</th><th>IAG%</th></tr>
        </thead>
        <tbody id="logBody"></tbody>
      </table>
    </div>
  </div>
</div>

<div class="foot">Atalaia 3 // Analytics Engine • Web Serial + CSV Offline • 9 módulos analíticos locais</div>

<script>
const VREF = 3.30;
const CHANNELS = [
  { key:"mq135",   name:"MQ135",   pin:"D32", color:"#5cff8d", isAdc:true },
  { key:"mq2",     name:"MQ2",     pin:"D35", color:"#4dd2ff", isAdc:true },
  { key:"mq3",     name:"MQ3",     pin:"D34", color:"#ffd166", isAdc:true },
  { key:"solar",   name:"SOLAR",   pin:"D33", color:"#ff6b6b", isAdc:true }
];
const ALL_ANALYTIC = [
  ...CHANNELS,
  { key:"temp",      name:"Temp. Oficial", pin:"DHT+BMP", color:"#ff9f43", isAdc:false, unit:"°C",  minR:0,   maxR:50 },
  { key:"hum",       name:"DHT Umid",      pin:"D4",      color:"#38bdf8", isAdc:false, unit:"%",   minR:0,   maxR:100 },
  { key:"press_hpa", name:"BMP Pressão",   pin:"D21/22",  color:"#38ef7d", isAdc:false, unit:"hPa", minR:980, maxR:1040 },
  { key:"temp_bmp",  name:"BMP Temp",      pin:"D21/22",  color:"#a29bfe", isAdc:false, unit:"°C",  minR:0,   maxR:50 },
  { key:"alt_m",     name:"BMP Altitude",  pin:"D21/22",  color:"#2dd4bf", isAdc:false, unit:"m",   minR:-20, maxR:200 }
];
const CORR_KEYS = ["mq135","mq2","mq3","solar","temp","hum","press_hpa","temp_bmp"];
const CORR_LBLS = ["MQ135","MQ2","MQ3","SOLAR","T_OF","UMID","hPa","T_BMP"];

let rows = [], badLines = 0, baselines = {};
let visible = { mq135:true, mq2:true, mq3:true, solar:true };
let port, reader, writer = null, keepReading = false, paused = false;
let srvCmdAngle = 90.0, srvLastSend = 0;
const $ = id => document.getElementById(id);
const fmt = (n, d=0) => Number.isFinite(n) ? n.toLocaleString("pt-BR", { minimumFractionDigits:d, maximumFractionDigits:d }) : "—";
const getFactor = k => { const v = parseFloat(($("f_"+k)||{}).value); return Number.isFinite(v) && v >= 1 ? v : 1; };

/* ===== 1. StatsEngine ===== */
const StatsEngine = {
  quantile(sorted, p) {
    if (!sorted.length) return NaN;
    const idx = (sorted.length - 1) * p;
    const lo = Math.floor(idx), hi = Math.ceil(idx);
    return sorted[lo] + (sorted[hi] - sorted[lo]) * (idx - lo);
  },
  calc(arr) {
    const f = arr.filter(Number.isFinite);
    const n = f.length;
    if (!n) return null;
    const s = [...f].sort((a,b)=>a-b);
    const min = s[0], max = s[n-1];
    const mean = f.reduce((a,b)=>a+b,0) / n;
    let m2=0, m3=0, m4=0;
    for (const x of f) { const d = x - mean; m2 += d*d; m3 += d*d*d; m4 += d*d*d*d; }
    const variance = n > 1 ? m2 / (n - 1) : 0;
    const std = Math.sqrt(variance);
    const se = std / Math.sqrt(n);
    const med = this.quantile(s, 0.5);
    const p05 = this.quantile(s, 0.05), p25 = this.quantile(s, 0.25), p75 = this.quantile(s, 0.75), p95 = this.quantile(s, 0.95);
    const iqr = p75 - p25;
    const absDev = f.map(x => Math.abs(x - med)).sort((a,b)=>a-b);
    const mad = this.quantile(absDev, 0.5);
    const popStd = Math.sqrt(m2 / n);
    const skew = popStd > 0 ? (m3 / n) / (popStd ** 3) : 0;
    const kurt = popStd > 0 ? (m4 / n) / (popStd ** 4) - 3 : 0;
    const cv = mean !== 0 ? (std / Math.abs(mean)) * 100 : 0;
    const snr = std > 0 && mean !== 0 ? 20 * Math.log10(Math.abs(mean) / std) : (std === 0 && mean !== 0 ? 99 : NaN);
    return { n, min, max, amp: max - min, mean, med, variance, std, se, p05, p25, p75, p95, iqr, mad, skew, kurt, cv, snr };
  }
};

/* ===== 2. AirQualityEngine ===== */
const AirQualityEngine = {
  iagAt(r) {
    const ks = ["mq135","mq2","mq3"];
    let sum = 0, cnt = 0;
    for (const k of ks) {
      const b = baselines[k];
      if (Number.isFinite(b) && b > 0 && Number.isFinite(r[k])) { sum += Math.abs((r[k] - b) / b) * 100; cnt++; }
    }
    return cnt ? sum / cnt : NaN;
  },
  summary(data) {
    if (!data.length) return null;
    const series = data.map(r => this.iagAt(r));
    const st = StatsEngine.calc(series);
    const last = series[series.length - 1];
    const above = series.filter(v => v > 10).length;
    const mqKeys = ["mq135","mq2","mq3"];
    const signs = mqKeys.map(k => (data[data.length-1][k] - (baselines[k] ?? data[data.length-1][k])) >= 0 ? 1 : -1);
    const conc = signs.every(s => s === signs[0]) ? "Concordante" : "Divergente";
    const lastDt = data.length > 1 ? Math.max(0.1, (data[data.length-1].ms - data[0].ms) / 1000 / (data.length - 1)) : 0.5;
    let rec = null;
    for (let i = series.length - 1; i >= 0; i--) {
      if (series[i] > 10) { rec = (series.length - 1 - i) * lastDt; break; }
    }
    return { series, last, mean: st ? st.mean : NaN, max: st ? st.max : NaN, persistPct: (above / data.length) * 100, conc, recSec: rec };
  }
};

/* ===== 3. TimeSeriesEngine ===== */
const TimeSeriesEngine = {
  sma(arr, win) {
    const out = [];
    for (let i = 0; i < arr.length; i++) {
      const sl = arr.slice(Math.max(0, i - win + 1), i + 1).filter(Number.isFinite);
      out.push(sl.length ? sl.reduce((a,b)=>a+b,0)/sl.length : NaN);
    }
    return out;
  },
  ema(arr, alpha=0.25) {
    const out = [];
    let prev = NaN;
    for (const x of arr) {
      if (!Number.isFinite(x)) { out.push(prev); continue; }
      prev = Number.isFinite(prev) ? alpha * x + (1 - alpha) * prev : x;
      out.push(prev);
    }
    return out;
  },
  slope(times, vals) {
    const p = [];
    for (let i = 0; i < times.length; i++) if (Number.isFinite(times[i]) && Number.isFinite(vals[i])) p.push([times[i], vals[i]]);
    const n = p.length;
    if (n < 2) return NaN;
    const mx = p.reduce((a,b)=>a+b[0],0)/n, my = p.reduce((a,b)=>a+b[1],0)/n;
    let num=0, den=0;
    for (const [x,y] of p) { num += (x-mx)*(y-my); den += (x-mx)**2; }
    return den > 0 ? num / den : NaN;
  }
};

/* ===== 4. CorrEngine ===== */
const CorrEngine = {
  ranks(arr) {
    const idx = arr.map((v,i)=>[v,i]).sort((a,b)=>a[0]-b[0]);
    const r = new Array(arr.length);
    for (let i = 0; i < idx.length; ) {
      let j = i;
      while (j + 1 < idx.length && idx[j+1][0] === idx[i][0]) j++;
      const avg = (i + j) / 2 + 1;
      for (let k = i; k <= j; k++) r[idx[k][1]] = avg;
      i = j + 1;
    }
    return r;
  },
  pair(a, b, mode="pearson") {
    const xa=[], xb=[];
    for (let i=0;i<a.length;i++) if (Number.isFinite(a[i]) && Number.isFinite(b[i])) { xa.push(a[i]); xb.push(b[i]); }
    const n = xa.length;
    if (n < 3) return NaN;
    const va = mode === "spearman" ? this.ranks(xa) : xa;
    const vb = mode === "spearman" ? this.ranks(xb) : xb;
    const ma = va.reduce((p,c)=>p+c,0)/n, mb = vb.reduce((p,c)=>p+c,0)/n;
    let num=0, da=0, db=0;
    for (let i=0;i<n;i++){ const dx=va[i]-ma, dy=vb[i]-mb; num+=dx*dy; da+=dx*dx; db+=dy*dy; }
    if (mode === "cov") return num / (n - 1);
    const den = Math.sqrt(da*db);
    return den > 0 ? num / den : NaN;
  },
  xcorr(a, b, maxLag=10) {
    const out = [];
    for (let lag = -maxLag; lag <= maxLag; lag++) {
      const xa=[], xb=[];
      for (let i=0;i<a.length;i++) {
        const j = i + lag;
        if (j >= 0 && j < b.length && Number.isFinite(a[i]) && Number.isFinite(b[j])) { xa.push(a[i]); xb.push(b[j]); }
      }
      out.push({ lag, r: this.pair(xa, xb, "pearson") });
    }
    return out;
  }
};

/* ===== 5. ClimateEngine ===== */
const ClimateEngine = {
  es(t) { return 0.6108 * Math.exp((17.27 * t) / (t + 237.3)); }, // kPa (Tetens)
  ea(t, rh) { return this.es(t) * (rh / 100); },
  vpd(t, rh) { return Math.max(0, this.es(t) - this.ea(t, rh)); },
  dew(t, rh) {
    if (!Number.isFinite(t) || !Number.isFinite(rh) || rh <= 0) return NaN;
    const a=17.27, b=237.7, alpha=((a*t)/(b+t))+Math.log(rh/100);
    return (b*alpha)/(a-alpha);
  },
  thi(t, rh) { return t - (0.55 - 0.0055 * rh) * (t - 14.5); }
};

/* ===== 6. AnomalyEngine ===== */
const AnomalyEngine = {
  cusum(arr, mean, std, k=0.5) {
    const kp = k * (std || 1);
    const cp=[], cm=[];
    let sp=0, sm=0;
    for (const x of arr) {
      if (!Number.isFinite(x)) { cp.push(sp); cm.push(sm); continue; }
      sp = Math.max(0, sp + (x - mean - kp));
      sm = Math.max(0, sm + (mean - x - kp));
      cp.push(sp); cm.push(sm);
    }
    return { cp, cm };
  },
  analyze(arr) {
    const st = StatsEngine.calc(arr);
    if (!st) return null;
    const last = arr[arr.length - 1];
    const zClassic = st.std > 0 ? (last - st.mean) / st.std : 0;
    const zRobust = st.mad > 0 ? 0.6745 * (last - st.med) / st.mad : 0;
    const lo = st.p25 - 1.5 * st.iqr, hi = st.p75 + 1.5 * st.iqr;
    const outliers = arr.filter(x => Number.isFinite(x) && (x < lo || x > hi)).length;
    const ewmaArr = TimeSeriesEngine.ema(arr, 0.2);
    const { cp, cm } = this.cusum(arr, st.mean, st.std, 0.5);
    const lastCp = cp[cp.length-1], lastCm = cm[cm.length-1];
    const h = 4 * (st.std || 1);
    let regime = "ESTÁVEL";
    if (lastCp > h) regime = "SUBIDA PERSIST.";
    else if (lastCm > h) regime = "QUEDA PERSIST.";
    else if (Math.abs(zRobust) > 3.5) regime = "ANOMALIA";
    return { zClassic, zRobust, outliers, ewma: ewmaArr[ewmaArr.length-1], cp, cm, lastCp, lastCm, h, regime };
  }
};

/* ===== UI & ABAS ===== */
document.querySelectorAll(".tab").forEach(btn => {
  btn.onclick = () => {
    document.querySelectorAll(".tab").forEach(b=>b.classList.remove("active"));
    document.querySelectorAll(".pane").forEach(p=>p.classList.remove("active"));
    btn.classList.add("active");
    $("pane-" + btn.dataset.tab).classList.add("active");
    renderAll();
  };
});

function buildStaticUI() {
  $("cards").innerHTML = ALL_ANALYTIC.map(c => `
    <div class="card">
      <div class="card-head">
        <span style="font-weight:700;color:${c.color}">${c.name} <span style="color:var(--mut);font-weight:400">(${c.pin})</span></span>
        <span id="bdg_${c.key}" class="badge">AGUARD.</span>
      </div>
      <div style="display:flex;justify-content:space-between;align-items:baseline">
        <div id="val_${c.key}" class="big" style="color:${c.color}">—</div>
        <div id="sub_${c.key}" style="font-size:10.5px;color:var(--mut)">—</div>
      </div>
      <div class="bar"><i id="bar_${c.key}" style="background:${c.color}"></i></div>
      <div class="mini-grid">
        <div class="mcell"><span>Média ± σ</span><b id="ms_${c.key}">—</b></div>
        <div class="mcell"><span>MAD / IQR</span><b id="mi_${c.key}">—</b></div>
        <div class="mcell"><span>Δ vs B₀</span><b id="dl_${c.key}">—</b></div>
        <div class="mcell"><span>P05 / P95</span><b id="pp_${c.key}">—</b></div>
      </div>
    </div>
  `).join("");

  $("toggles").innerHTML = CHANNELS.map(c => `
    <label><input type="checkbox" checked data-ch="${c.key}"><i class="dot" style="background:${c.color}"></i>${c.name}</label>
  `).join("");
  $("toggles").querySelectorAll("input").forEach(inp => inp.onchange = () => { visible[inp.dataset.ch] = inp.checked; drawMainChart(); });
}

function fixBaseline() {
  if (!rows.length) return;
  const sl = rows.slice(-Math.min(10, rows.length));
  ALL_ANALYTIC.forEach(c => {
    const vals = sl.map(r=>r[c.key]).filter(Number.isFinite);
    if (vals.length) baselines[c.key] = vals.reduce((a,b)=>a+b,0)/vals.length;
  });
  renderAll();
}

function renderAll() {
  const n = rows.length;
  const totalIn = n + badLines;
  const dropPct = totalIn ? (badLines / totalIn) * 100 : 0;
  $("kSamples").textContent = n;
  $("kBad").textContent = `Descartadas: ${badLines} (${fmt(dropPct,1)}%)`;
  if (!n) return;

  if (!Object.keys(baselines).length) {
    const bs = rows.slice(0, Math.min(5, n));
    ALL_ANALYTIC.forEach(c => {
      const vals = bs.map(r=>r[c.key]).filter(Number.isFinite);
      if (vals.length) baselines[c.key] = vals.reduce((a,b)=>a+b,0)/vals.length;
    });
  }

  const dts = [];
  for (let i=1;i<n;i++){ const dt = rows[i].ms - rows[i-1].ms; if (dt>0 && dt<60000) dts.push(dt); }
  const dtSt = StatsEngine.calc(dts);
  const durS = Math.max(0, (rows[n-1].ms - rows[0].ms)/1000);
  $("kDur").textContent = `${fmt(durS,1)} s`;
  $("kRate").textContent = dtSt ? `Taxa: ${fmt(1000/dtSt.mean,2)} Hz` : "Taxa: — Hz";
  const last = rows[n-1];

  // Overview cards
  ALL_ANALYTIC.forEach(c => {
    const arr = rows.map(r=>r[c.key]);
    const st = StatsEngine.calc(arr);
    const v = last[c.key];
    if (!st || !Number.isFinite(v)) {
      $("val_"+c.key).textContent = "—";
      $("bdg_"+c.key).textContent = "SEM DADO"; $("bdg_"+c.key).className = "badge bad";
      return;
    }
    const b0 = baselines[c.key] ?? st.mean;
    const delta = v - b0;
    const unit = c.unit ? (" " + c.unit) : "";
    const dec = c.isAdc ? 0 : (c.key === "press_hpa" ? 2 : 1);
    $("val_"+c.key).textContent = `${fmt(v,dec)}${unit}`;
    if (c.isAdc) {
      const vp = (v/4095)*VREF * getFactor(c.key);
      const mvTxt = (c.key === "solar" && Number.isFinite(last.solar_mv)) ? `${fmt(last.solar_mv,0)} mV` : `${fmt(vp,2)} V`;
      $("sub_"+c.key).textContent = `${fmt((v/4095)*100,1)}% • ${mvTxt}`;
      $("bar_"+c.key).style.width = `${Math.max(0,Math.min(100,(v/4095)*100))}%`;
    } else {
      const loR = Number.isFinite(c.minR) ? c.minR : 0;
      const hiR = Number.isFinite(c.maxR) ? c.maxR : 100;
      const pct = ((v - loR) / Math.max(0.001, hiR - loR)) * 100;
      $("sub_"+c.key).textContent = `CV ${fmt(st.cv,1)}%`;
      $("bar_"+c.key).style.width = `${Math.max(0,Math.min(100,pct))}%`;
    }
    $("ms_"+c.key).textContent = `${fmt(st.mean,dec)} ± ${fmt(st.std,1)}`;
    $("mi_"+c.key).textContent = `${fmt(st.mad,1)} / ${fmt(st.iqr,1)}`;
    $("dl_"+c.key).textContent = `${delta>=0?"+":""}${fmt(delta,dec)}${unit}`;
    $("pp_"+c.key).textContent = `${fmt(st.p05,dec)} / ${fmt(st.p95,dec)}`;
    const an = AnomalyEngine.analyze(arr);
    const bdg = $("bdg_"+c.key);
    bdg.textContent = an ? an.regime : "OK";
    bdg.className = "badge " + (an && an.regime !== "ESTÁVEL" ? "warn" : "");
  });

  const dtAvgS = dtSt ? dtSt.mean/1000 : 0.5;

  // Air Quality / IAG
  const air = AirQualityEngine.summary(rows);
  $("kIag").textContent = air && Number.isFinite(air.last) ? `${fmt(air.last,1)}%` : "—";
  $("kIagLbl").textContent = air ? `${air.conc} • Persist. ${fmt(air.persistPct,0)}%` : "—";
  $("airCards").innerHTML = air ? `
    <div class="card"><h3>IAG Atual</h3><div class="big" style="color:var(--acc)">${fmt(air.last,1)}%</div><div style="font-size:10.5px;color:var(--mut)">Média: ${fmt(air.mean,1)}% • Máx: ${fmt(air.max,1)}%</div></div>
    <div class="card"><h3>Persistência (&gt;10%)</h3><div class="big" style="color:var(--warn)">${fmt(air.persistPct,1)}%</div><div style="font-size:10.5px;color:var(--mut)">Tempo acima da faixa base</div></div>
    <div class="card"><h3>Concordância MQs</h3><div class="big" style="color:var(--info)">${air.conc}</div><div style="font-size:10.5px;color:var(--mut)">Direção conjunta MQ135/MQ2/MQ3</div></div>
    <div class="card"><h3>Recuperação Est.</h3><div class="big" style="color:var(--purp)">${air.recSec!==null?fmt(air.recSec,1)+" s":"OK"}</div><div style="font-size:10.5px;color:var(--mut)">Retorno estimado ao baseline</div></div>
  ` : "";

  // Climate / VPD
  const tNow = last.temp, hNow = last.hum;
  const dhtOk = rows.filter(r=>r.dht_ok===1 && Number.isFinite(r.temp_dht)).length;
  const bmpOkCnt = rows.filter(r=>r.bmp_ok===1 && Number.isFinite(r.press_hpa)).length;
  $("kDht").textContent = `DHT ${dhtOk}/${n} • BMP ${bmpOkCnt}/${n}`;
  let vpdNow=NaN, esNow=NaN, eaNow=NaN, dewNow=NaN, thiNow=NaN;
  if (Number.isFinite(tNow) && Number.isFinite(hNow)) {
    esNow = ClimateEngine.es(tNow); eaNow = ClimateEngine.ea(tNow, hNow);
    vpdNow = ClimateEngine.vpd(tNow, hNow); dewNow = ClimateEngine.dew(tNow, hNow);
    thiNow = ClimateEngine.thi(tNow, hNow);
  }
  $("kVpd").textContent = Number.isFinite(vpdNow) ? `${fmt(vpdNow,2)} kPa` : "—";
  const condRisk = Number.isFinite(tNow) && Number.isFinite(dewNow) ? (tNow - dewNow) : NaN;
  $("climateCards").innerHTML = `
    <div class="card"><h3>VPD (Déficit Pressão Vapor)</h3><div class="big" style="color:var(--acc)">${fmt(vpdNow,2)} kPa</div><div style="font-size:10.5px;color:var(--mut)">0,4–1,2 kPa faixa interna comum</div></div>
    <div class="card"><h3>Pressões de Vapor (es / ea)</h3><div class="big" style="color:var(--info);font-size:18px">${fmt(esNow,2)} / ${fmt(eaNow,2)} kPa</div><div style="font-size:10.5px;color:var(--mut)">Saturação vs vapor real</div></div>
    <div class="card"><h3>Orvalho / Margem Cond.</h3><div class="big" style="color:var(--purp)">${fmt(dewNow,1)} °C</div><div style="font-size:10.5px;color:var(--mut)">ΔT−Orv: ${fmt(condRisk,1)} °C</div></div>
    <div class="card"><h3>Desconforto Térmico (THI)</h3><div class="big" style="color:var(--tmp)">${fmt(thiNow,1)}</div><div style="font-size:10.5px;color:var(--mut)">Índice combinado T/UR</div></div>
  `;

  // Data Quality
  let satTotal=0, satCells=0;
  let qualHtml = "";
  ALL_ANALYTIC.forEach(c => {
    const arr = rows.map(r=>r[c.key]);
    const sLo = c.isAdc ? arr.filter(x=>x===0).length : arr.filter(x=>!Number.isFinite(x)).length;
    const sHi = c.isAdc ? arr.filter(x=>x>=4090).length : 0;
    const rep = arr.filter((x,i)=>i>0 && Number.isFinite(x) && x===arr[i-1]).length;
    const sPct = ((sLo+sHi)/n)*100;
    const rPct = n>1 ? (rep/(n-1))*100 : 0;
    if (c.isAdc) { satTotal += (sLo + sHi); satCells += n; }
    const stLbl = !c.isAdc ? (sPct > 50 ? "SEM SINAL" : "OK") : (sPct > 50 ? "SATURADO" : (rPct > 85 ? "CONGELADO" : "OK"));
    qualHtml += `<tr><td class="left"><b>${c.name}</b></td><td>${sLo}</td><td>${sHi}</td><td>${fmt(sPct,1)}%</td><td>${fmt(rPct,1)}%</td><td class="center">${stLbl}</td></tr>`;
  });
  $("qualBody").innerHTML = qualHtml;
  const dhtAvail = (dhtOk / n) * 100;
  const satGlobal = satCells ? (satTotal / satCells) * 100 : 0;
  const qScore = Math.max(0, Math.min(100, 100 - dropPct * 1.5 - (100 - dhtAvail) * 0.4 - satGlobal * 0.25));
  $("kQual").textContent = `${fmt(qScore,0)}/100`;
  $("kSat").textContent = `Saturação ADC: ${satTotal}`;
  $("qualCards").innerHTML = `
    <div class="card"><h3>Score de Confiabilidade</h3><div class="big" style="color:var(--acc)">${fmt(qScore,0)} / 100</div><div style="font-size:10.5px;color:var(--mut)">Composto: descarte, DHT e saturação</div></div>
    <div class="card"><h3>Disp. DHT / BMP180</h3><div class="big" style="color:var(--hum);font-size:18px">${fmt(dhtAvail,1)}% / ${fmt((bmpOkCnt/n)*100,1)}%</div><div style="font-size:10.5px;color:var(--mut)">DHT ${dhtOk} • BMP ${bmpOkCnt} de ${n}</div></div>
    <div class="card"><h3>Regularidade / Jitter</h3><div class="big" style="color:var(--warn)">±${dtSt?fmt(dtSt.std,1):"—"} ms</div><div style="font-size:10.5px;color:var(--mut)">Intervalo médio: ${dtSt?fmt(dtSt.mean,0):"—"} ms</div></div>
    <div class="card"><h3>Taxa de Descarte</h3><div class="big" style="color:var(--bad)">${fmt(dropPct,1)}%</div><div style="font-size:10.5px;color:var(--mut)">${badLines} linhas JSON inválidas</div></div>
  `;

  // Solar & TCRT Cards
  const solArr = rows.map(r=>r.solar);
  const solSt = StatsEngine.calc(solArr);
  let integral = 0, lowSol=0, hiSol=0, solTrans=0;
  for (let i=0;i<n;i++){
    if (i>0) {
      integral += ((solArr[i]+solArr[i-1])/2) * Math.max(0, (rows[i].ms-rows[i-1].ms)/1000);
      const bPrev = solArr[i-1]<50?0:solArr[i-1]<=600?1:2;
      const bCur  = solArr[i]<50?0:solArr[i]<=600?1:2;
      if (bPrev!==bCur) solTrans++;
    }
    if (solArr[i]<50) lowSol++; if (solArr[i]>600) hiSol++;
  }
  $("solarCards").innerHTML = `
    <div class="mcell"><span>Exposição Acumulada</span><b>${fmt(integral,0)} ADC·s</b></div>
    <div class="mcell"><span>Variação vs B₀</span><b>${fmt(((last.solar-(baselines.solar||1))/(baselines.solar||1))*100,1)}%</b></div>
    <div class="mcell"><span>Tempo Baixo (&lt;50)</span><b>${fmt(lowSol*dtAvgS,1)} s</b></div>
    <div class="mcell"><span>Tempo Alto (&gt;600)</span><b>${fmt(hiSol*dtAvgS,1)} s</b></div>
    <div class="mcell"><span>Transições de Faixa</span><b>${solTrans}</b></div>
    <div class="mcell"><span>CV Luminosidade</span><b>${solSt?fmt(solSt.cv,1):"—"}%</b></div>
  `;
  const pSt = StatsEngine.calc(rows.map(r=>r.press_hpa));
  if ($("hwStatusCards")) $("hwStatusCards").innerHTML = `
    <div class="mcell"><span>Pressão Atual</span><b>${fmt(last.press_hpa,2)} hPa</b></div>
    <div class="mcell"><span>Pressão Mín / Máx</span><b>${pSt?fmt(pSt.min,1)+" / "+fmt(pSt.max,1):"—"}</b></div>
    <div class="mcell"><span>Temp. BMP / DHT</span><b>${fmt(last.temp_bmp,1)} / ${fmt(last.temp_dht,1)} °C</b></div>
    <div class="mcell"><span>Altitude Est.</span><b>${fmt(last.alt_m,1)} m</b></div>
    <div class="mcell"><span>LED1 Wi-Fi (D18)</span><b>${(last.wifi_sta||0)>0?"ACESO ("+last.wifi_sta+")":"APAGADO"}</b></div>
    <div class="mcell"><span>Buzzer (D25)</span><b>${last.buzz===0?"MUTADO":"ATIVO"}</b></div>
  `;

  // Stats table & Anomaly table
  let anomCount = 0;
  $("statsBody").innerHTML = ALL_ANALYTIC.map(c => {
    const st = StatsEngine.calc(rows.map(r=>r[c.key]));
    if (!st) return "";
    return `<tr><td class="left"><b>${c.name}</b></td><td>${st.n}</td><td>${fmt(st.min,1)}</td><td>${fmt(st.p05,1)}</td><td>${fmt(st.p25,1)}</td>
      <td>${fmt(st.med,1)}</td><td>${fmt(st.p75,1)}</td><td>${fmt(st.p95,1)}</td><td>${fmt(st.max,1)}</td><td>${fmt(st.mean,2)}</td>
      <td>${fmt(st.variance,2)}</td><td>${fmt(st.std,2)}</td><td>${fmt(st.se,2)}</td><td>${fmt(st.iqr,1)}</td><td>${fmt(st.mad,1)}</td>
      <td>${fmt(st.amp,1)}</td><td>${fmt(st.skew,2)}</td><td>${fmt(st.kurt,2)}</td><td>${fmt(st.cv,1)}%</td><td>${fmt(st.snr,1)}</td></tr>`;
  }).join("");

  $("anomBody").innerHTML = ALL_ANALYTIC.map(c => {
    const an = AnomalyEngine.analyze(rows.map(r=>r[c.key]));
    if (!an) return "";
    if (an.regime !== "ESTÁVEL") anomCount++;
    return `<tr><td class="left"><b>${c.name}</b></td><td>${fmt(an.zClassic,2)}</td><td>${fmt(an.zRobust,2)}</td><td>${an.outliers}</td>
      <td>${fmt(an.ewma,2)}</td><td>${fmt(an.lastCp,1)} / ${fmt(an.lastCm,1)}</td><td class="center">${an.regime}</td></tr>`;
  }).join("");
  $("kAnom").textContent = anomCount;
  $("kAlert").textContent = `Estado: ${anomCount > 0 ? "DERIVA/ALERTA" : "ESTÁVEL"}`;

  // Time Series table
  const winSec = parseInt($("selTsWin").value, 10);
  const cutoffMs = rows[n-1].ms - winSec * 1000;
  const winRows = rows.filter(r => r.ms >= cutoffMs);
  const tsTimes = winRows.map(r => (r.ms - winRows[0].ms) / 1000);
  $("tsBody").innerHTML = ALL_ANALYTIC.map(c => {
    const vals = winRows.map(r=>r[c.key]);
    const st = StatsEngine.calc(vals);
    if (!st) return "";
    const slp = TimeSeriesEngine.slope(tsTimes, vals);
    const mid = Math.floor(vals.length / 2);
    const s1 = mid > 1 ? TimeSeriesEngine.slope(tsTimes.slice(0,mid), vals.slice(0,mid)) : NaN;
    const s2 = vals.length - mid > 1 ? TimeSeriesEngine.slope(tsTimes.slice(mid), vals.slice(mid)) : NaN;
    const acc = (Number.isFinite(s1) && Number.isFinite(s2) && winSec>0) ? (s2 - s1) / (winSec / 2) : NaN;
    const smaArr = TimeSeriesEngine.sma(vals, Math.min(6, vals.length));
    const emaArr = TimeSeriesEngine.ema(vals, 0.25);
    const vPct = vals[0] ? ((vals[vals.length-1]-vals[0])/vals[0])*100 : NaN;
    const b0 = baselines[c.key] ?? st.mean;
    const tAbove = vals.filter(x => Number.isFinite(x) && x > b0).length * dtAvgS;
    return `<tr><td class="left"><b>${c.name}</b></td><td>${fmt(slp,2)}</td><td>${fmt(acc,3)}</td><td>${fmt(vPct,1)}%</td>
      <td>${fmt(smaArr[smaArr.length-1],1)}</td><td>${fmt(emaArr[emaArr.length-1],1)}</td><td>${fmt(st.amp,1)}</td><td>${fmt(st.std,2)}</td>
      <td>${fmt(tAbove,1)} s</td><td>${vals[vals.length-1]>b0?"Acima":"Normal"}</td></tr>`;
  }).join("");

  // Log
  $("logBody").innerHTML = rows.slice(-80).reverse().map((r,i)=>{
    const iag = AirQualityEngine.iagAt(r);
    return `<tr><td class="center">${n-i}</td><td class="left">${(r.iso||"").slice(11,19)}</td><td>${r.ms}</td>
      <td>${r.mq135}</td><td>${r.mq2}</td><td>${r.mq3}</td><td>${r.solar}</td>
      <td class="center">${r.dht_ok===1?"OK":"ERR"}</td><td class="center">${r.bmp_ok===1?"OK":"ERR"}</td>
      <td>${Number.isFinite(r.temp)?fmt(r.temp,1):"—"}</td><td>${Number.isFinite(r.temp_dht)?fmt(r.temp_dht,1):"—"}</td>
      <td>${Number.isFinite(r.temp_bmp)?fmt(r.temp_bmp,1):"—"}</td><td>${Number.isFinite(r.hum)?fmt(r.hum,1):"—"}</td>
      <td>${Number.isFinite(r.press_hpa)?fmt(r.press_hpa,2):"—"}</td><td>${Number.isFinite(r.alt_m)?fmt(r.alt_m,1):"—"}</td>
      <td>${Number.isFinite(iag)?fmt(iag,1):"—"}</td></tr>`;
  }).join("");

  drawMainChart(); drawHist(); drawIag(air ? air.series : []); drawTsChart(); renderCorr(); drawXcorr(); drawDhtChart(); drawBmpChart(); drawCusum(); renderServoUI(); renderV3Extras();
}

function drawMainChart() {
  const ctx = $("chartMain").getContext("2d"), w = ctx.canvas.width, h = ctx.canvas.height;
  ctx.clearRect(0,0,w,h);
  const win = parseInt($("selWindow").value,10);
  const data = win>0 ? rows.slice(-win) : rows;
  if (!data.length) return;
  let yMin=0, yMax=4095;
  if ($("selScale").value==="auto") {
    yMin=Infinity; yMax=-Infinity;
    for (const r of data) for (const c of CHANNELS) if (visible[c.key]) { if(r[c.key]<yMin)yMin=r[c.key]; if(r[c.key]>yMax)yMax=r[c.key]; }
    if (!Number.isFinite(yMin)) { yMin=0; yMax=4095; }
    const pad = Math.max(20,(yMax-yMin)*0.08); yMin=Math.max(0,yMin-pad); yMax=Math.min(4095,yMax+pad);
  }
  ctx.strokeStyle="#16261b"; ctx.fillStyle="#6c9176"; ctx.font="11px Consolas";
  for (let i=0;i<=4;i++){ const y=(h*i)/4; ctx.beginPath(); ctx.moveTo(0,y); ctx.lineTo(w,y); ctx.stroke(); ctx.fillText(Math.round(yMax-((yMax-yMin)*i)/4),4,Math.max(11,y-3)); }
  const toY = v => h - ((v-yMin)/Math.max(1,yMax-yMin))*h;
  const showEma = $("chkEma").checked, showB = $("chkBase").checked;
  CHANNELS.forEach(c => {
    if (!visible[c.key]) return;
    if (showB && Number.isFinite(baselines[c.key])) {
      ctx.save(); ctx.setLineDash([5,5]); ctx.strokeStyle=c.color+"55";
      const by=toY(baselines[c.key]); ctx.beginPath(); ctx.moveTo(0,by); ctx.lineTo(w,by); ctx.stroke(); ctx.restore();
    }
    const vals = data.map(r=>r[c.key]);
    const plot = showEma ? TimeSeriesEngine.ema(vals, 0.25) : vals;
    ctx.strokeStyle=c.color; ctx.lineWidth=2; ctx.beginPath();
    plot.forEach((v,i)=>{ const x=plot.length===1?w:(i/(plot.length-1))*w; i?ctx.lineTo(x,toY(v)):ctx.moveTo(x,toY(v)); });
    ctx.stroke();
  });
}

function drawHist() {
  const ctx = $("chartHist").getContext("2d"), w = ctx.canvas.width, h = ctx.canvas.height;
  ctx.clearRect(0,0,w,h);
  const k = $("selHist").value;
  const arr = rows.map(r=>r[k]).filter(Number.isFinite);
  if (!arr.length) { $("histMeta").textContent="Sem dados válidos."; return; }
  const st = StatsEngine.calc(arr), bins=20, span=Math.max(0.001, st.max-st.min), counts=new Array(bins).fill(0);
  for (const x of arr){ let i=Math.floor(((x-st.min)/span)*bins); if(i>=bins)i=bins-1; counts[i]++; }
  const maxC=Math.max(...counts,1), bw=w/bins;
  counts.forEach((c,i)=>{ const bh=(c/maxC)*(h-24); ctx.fillStyle="#5cff8daa"; ctx.fillRect(i*bw+2,h-18-bh,Math.max(2,bw-4),bh); });
  const mark = (v,col,lbl) => { const x=((v-st.min)/span)*w; ctx.strokeStyle=col; ctx.beginPath(); ctx.moveTo(x,0); ctx.lineTo(x,h-18); ctx.stroke(); ctx.fillStyle=col; ctx.fillText(lbl,Math.min(w-35,x+3),12); };
  mark(st.p05,"#4dd2ff","P05"); mark(st.med,"#ffd166","MED"); mark(st.p95,"#ff6b6b","P95");
  $("histMeta").textContent = `n=${st.n} | Média=${fmt(st.mean,2)} | Mediana=${fmt(st.med,2)} | MAD=${fmt(st.mad,2)} | IQR=${fmt(st.iqr,2)} | Skew=${fmt(st.skew,2)} | Kurt=${fmt(st.kurt,2)}`;
}

function drawSimpleSeries(ctx, seriesList, yMinOpt, yMaxOpt) {
  const w=ctx.canvas.width, h=ctx.canvas.height;
  ctx.clearRect(0,0,w,h);
  const all = seriesList.flatMap(s=>s.arr).filter(Number.isFinite);
  if (!all.length) return;
  let yMin = Number.isFinite(yMinOpt) ? yMinOpt : Math.min(...all);
  let yMax = Number.isFinite(yMaxOpt) ? yMaxOpt : Math.max(...all);
  if (yMax <= yMin) yMax = yMin + 1;
  ctx.strokeStyle="#16261b"; ctx.fillStyle="#6c9176"; ctx.font="11px Consolas";
  for (let i=0;i<=4;i++){ const y=(h*i)/4; ctx.beginPath(); ctx.moveTo(0,y); ctx.lineTo(w,y); ctx.stroke(); ctx.fillText(fmt(yMax-((yMax-yMin)*i)/4,1),4,Math.max(11,y-3)); }
  seriesList.forEach(s => {
    ctx.strokeStyle=s.color; ctx.lineWidth=s.w||2; ctx.beginPath();
    s.arr.forEach((v,i)=>{ if(!Number.isFinite(v))return; const x=s.arr.length===1?w:(i/(s.arr.length-1))*w; const y=h-((v-yMin)/(yMax-yMin))*h; i?ctx.lineTo(x,y):ctx.moveTo(x,y); });
    ctx.stroke();
  });
}

function drawIag(series) { drawSimpleSeries($("chartIag").getContext("2d"), [{ arr:series, color:"#5cff8d" }], 0, undefined); }

function drawTsChart() {
  const k = $("selTsCh").value;
  const arr = rows.map(r=>r[k]);
  drawSimpleSeries($("chartTs").getContext("2d"), [
    { arr, color:"#5cff8d", w:1.5 },
    { arr:TimeSeriesEngine.sma(arr, 6), color:"#4dd2ff", w:2 },
    { arr:TimeSeriesEngine.ema(arr, 0.25), color:"#ffd166", w:2 }
  ]);
}

function renderCorr() {
  if (rows.length < 3) { $("corrWrap").innerHTML = `<div class="note">Necessário ao menos 3 amostras.</div>`; return; }
  const mode = $("selCorrMode").value;
  const cols = CORR_KEYS.map(k => rows.map(r => r[k]));
  let html = `<table><thead><tr><th></th>${CORR_LBLS.map(l=>`<th>${l}</th>`).join("")}</tr></thead><tbody>`;
  for (let i=0;i<CORR_KEYS.length;i++){
    html += `<tr><th class="left">${CORR_LBLS[i]}</th>`;
    for (let j=0;j<CORR_KEYS.length;j++){
      const v = CorrEngine.pair(cols[i], cols[j], mode);
      let bg="#09100b";
      if (mode !== "cov" && Number.isFinite(v) && i!==j){ const a=Math.abs(v); bg=v>0?`rgba(92,255,141,${(a*.35).toFixed(2)})`:`rgba(255,107,107,${(a*.35).toFixed(2)})`; }
      html += `<td class="center" style="background:${bg};font-weight:700">${Number.isFinite(v)?v.toFixed(mode==="cov"?1:2):"—"}</td>`;
    }
    html += `</tr>`;
  }
  $("corrWrap").innerHTML = html + `</tbody></table>`;
}

function drawXcorr() {
  const ctx = $("chartXcorr").getContext("2d"), w = ctx.canvas.width, h = ctx.canvas.height;
  ctx.clearRect(0,0,w,h);
  if (rows.length < 12) { $("xcorrMeta").textContent="Necessário ao menos 12 amostras."; return; }
  const a = rows.map(r=>r[$("selX1").value]), b = rows.map(r=>r[$("selX2").value]);
  const res = CorrEngine.xcorr(a, b, 10);
  const bw = w / res.length;
  let best = res[0];
  ctx.strokeStyle="#1d3323"; ctx.beginPath(); ctx.moveTo(0,h/2); ctx.lineTo(w,h/2); ctx.stroke();
  res.forEach((p,i)=>{
    if (Number.isFinite(p.r) && (!Number.isFinite(best.r) || Math.abs(p.r)>Math.abs(best.r))) best=p;
    const bh = Number.isFinite(p.r) ? Math.abs(p.r)*(h/2-20) : 0;
    ctx.fillStyle = p.r>=0 ? "#5cff8dcc" : "#ff6b6bcc";
    ctx.fillRect(i*bw+4, p.r>=0 ? h/2-bh : h/2, Math.max(4,bw-8), bh);
    ctx.fillStyle="#8cb597"; ctx.font="10px Consolas";
    ctx.fillText(p.lag, i*bw+bw/2-6, h-4);
  });
  $("xcorrMeta").textContent = `Defasagem máxima: lag=${best.lag} amostra(s) • r=${Number.isFinite(best.r)?best.r.toFixed(3):"—"}`;
}

function drawDhtChart() {
  const ctx = $("chartDht").getContext("2d"), w=ctx.canvas.width, h=ctx.canvas.height;
  ctx.clearRect(0,0,w,h);
  const data = rows.filter(r=>Number.isFinite(r.temp) && Number.isFinite(r.hum));
  if (!data.length) return;
  const plot = (arr, maxV, col) => {
    ctx.strokeStyle=col; ctx.lineWidth=2; ctx.beginPath();
    arr.forEach((v,i)=>{ if(!Number.isFinite(v))return; const x=arr.length===1?w:(i/(arr.length-1))*w; const y=h-(Math.max(0,Math.min(maxV,v))/maxV)*h; i?ctx.lineTo(x,y):ctx.moveTo(x,y); });
    ctx.stroke();
  };
  ctx.strokeStyle="#16261b";
  for (let i=0;i<=4;i++){ const y=(h*i)/4; ctx.beginPath(); ctx.moveTo(0,y); ctx.lineTo(w,y); ctx.stroke(); }
  plot(data.map(r=>r.temp), 50, "#ff9f43");
  plot(data.map(r=>r.hi), 50, "#ff6b6b");
  plot(data.map(r=>ClimateEngine.dew(r.temp,r.hum)), 50, "#c77dff");
  plot(data.map(r=>r.hum), 100, "#38bdf8");
}

function drawBmpChart() {
  const cvs = $("chartBmp"); if (!cvs) return;
  const ctx = cvs.getContext("2d"), w = cvs.width, h = cvs.height;
  ctx.clearRect(0, 0, w, h);
  const data = rows.filter(r => Number.isFinite(r.press_hpa) || Number.isFinite(r.temp_bmp) || Number.isFinite(r.temp_dht));
  if (!data.length) { if ($("bmpChartMeta")) $("bmpChartMeta").textContent = "Aguardando leituras do BMP180."; return; }
  const pVals = data.map(r => r.press_hpa).filter(Number.isFinite);
  let pMin = pVals.length ? Math.min(...pVals) - 0.5 : 1000;
  let pMax = pVals.length ? Math.max(...pVals) + 0.5 : 1020;
  if (pMax <= pMin) { pMin -= 1; pMax += 1; }
  const tVals = [...data.map(r=>r.temp), ...data.map(r=>r.temp_dht), ...data.map(r=>r.temp_bmp)].filter(Number.isFinite);
  let tMin = tVals.length ? Math.floor(Math.min(...tVals) - 1) : 15;
  let tMax = tVals.length ? Math.ceil(Math.max(...tVals) + 1) : 40;
  if (tMax <= tMin) { tMin -= 1; tMax += 1; }

  ctx.strokeStyle = "#16261b"; ctx.fillStyle = "#6c9176"; ctx.font = "11px Consolas";
  for (let i = 0; i <= 4; i++) {
    const y = (h * i) / 4;
    ctx.beginPath(); ctx.moveTo(0, y); ctx.lineTo(w, y); ctx.stroke();
    ctx.fillText(`${fmt(pMax - ((pMax - pMin) * i) / 4, 1)} hPa`, 4, Math.max(11, y - 3));
    ctx.fillText(`${fmt(tMax - ((tMax - tMin) * i) / 4, 1)} °C`, w - 58, Math.max(11, y - 3));
  }
  const plot = (arr, lo, hi, col, lw=2) => {
    ctx.strokeStyle = col; ctx.lineWidth = lw; ctx.beginPath();
    let started = false;
    arr.forEach((v, i) => {
      if (!Number.isFinite(v)) return;
      const x = arr.length === 1 ? w : (i / (arr.length - 1)) * w;
      const y = h - ((v - lo) / Math.max(0.001, hi - lo)) * h;
      if (!started) { ctx.moveTo(x, y); started = true; } else ctx.lineTo(x, y);
    });
    ctx.stroke();
  };
  plot(data.map(r => r.press_hpa), pMin, pMax, "#38ef7d", 2.2);
  plot(data.map(r => r.temp),      tMin, tMax, "#ff9f43", 2);
  plot(data.map(r => r.temp_dht),  tMin, tMax, "#ffd166", 1.5);
  plot(data.map(r => r.temp_bmp),  tMin, tMax, "#a29bfe", 1.8);
  const last = data[data.length - 1];
  if ($("bmpChartMeta")) {
    $("bmpChartMeta").textContent = `${data.length} pts | Pressão: ${fmt(last.press_hpa,2)} hPa | T_OF: ${fmt(last.temp,1)}°C | T_DHT: ${fmt(last.temp_dht,1)}°C | T_BMP: ${fmt(last.temp_bmp,1)}°C | Alt: ${fmt(last.alt_m,1)} m`;
  }
}

function drawCusum() {
  const k = $("selAnCh").value;
  const an = AnomalyEngine.analyze(rows.map(r=>r[k]));
  if (!an) return;
  drawSimpleSeries($("chartCusum").getContext("2d"), [
    { arr:an.cp, color:"#5cff8d", w:2 },
    { arr:an.cm, color:"#ff6b6b", w:2 }
  ], 0, undefined);
}

function toNumOrNaN(v) { if (v===null||v===undefined||v==="") return NaN; const n=Number(v); return Number.isFinite(n)?n:NaN; }
function pushObj(o) {
  const t=toNumOrNaN(o.temp), h=toNumOrNaN(o.hum), hi=toNumOrNaN(o.hi);
  rows.push({
    iso: o.iso || new Date().toISOString(),
    ms: Number(o.ms ?? Date.now()),
    mq135: Number(o.mq135 ?? 0), mq2: Number(o.mq2 ?? 0), mq3: Number(o.mq3 ?? 0),
    solar: Number(o.solar ?? 0),
    solar_mv: toNumOrNaN(o.solar_mv),
    dht_ok: o.dht_ok !== undefined ? Number(o.dht_ok) : (Number.isFinite(t)&&Number.isFinite(h)?1:0),
    temp:t, hum:h, hi:hi,
    servo: toNumOrNaN(o.servo),
    servo_us: toNumOrNaN(o.servo_us),
    mode: o.mode || "",
    scanning: Number(o.scanning ?? 0),
    best_ang: toNumOrNaN(o.best_ang),
    best_sol: toNumOrNaN(o.best_sol),
    next_scan_s: toNumOrNaN(o.next_scan_s),
    scan_interval_s: toNumOrNaN(o.scan_interval_s),
    temp_dht: toNumOrNaN(o.temp_dht),
    temp_bmp: toNumOrNaN(o.temp_bmp),
    press_hpa: toNumOrNaN(o.press_hpa),
    alt_m: toNumOrNaN(o.alt_m),
    bmp_ok: Number(o.bmp_ok ?? 0),
    wifi_sta: Number(o.wifi_sta ?? 0),
    led1: Number(o.led1 ?? 0),
    led2: Number(o.led2 ?? 0),
    buzz: o.buzz !== undefined ? Number(o.buzz) : 1,
    log_batch: Number(o.log_batch ?? 0),
    log_flushes: Number(o.log_flushes ?? 0)
  });
}

$("btnConnect").onclick = async () => {
  try {
    port = await navigator.serial.requestPort();
    await port.open({ baudRate:115200 });
    keepReading = true;
    $("status").textContent = "Conectado (115200)"; $("status").className = "pill ok";
    if (port.writable) { writer = port.writable.getWriter(); }
    const dec = new TextDecoderStream(); port.readable.pipeTo(dec.writable);
    reader = dec.readable.getReader();
    let buf = "";
    while (keepReading) {
      const { value, done } = await reader.read(); if (done) break;
      buf += value; const lines = buf.split("\n"); buf = lines.pop();
      for (const line of lines) {
        if (paused || !line.trim()) continue;
        try { const obj = JSON.parse(line.trim()); if ("mq135" in obj) { pushObj(obj); renderAll(); } else badLines++; }
        catch { badLines++; }
      }
    }
  } catch (e) { $("status").textContent = "Erro: " + e.message; $("status").className = "pill err"; }
};

$("fileCsv").onchange = async (ev) => {
  const f = ev.target.files[0]; if (!f) return;
  const lines = (await f.text()).split(/\r?\n/).filter(l=>l.trim());
  if (lines.length < 2) return;
  const hdr = lines[0].split(",").map(s=>s.trim().toLowerCase());
  const idx = k => hdr.indexOf(k);
  rows=[]; baselines={}; badLines=0;
  for (let i=1;i<lines.length;i++){
    const p = lines[i].split(",");
    if (p.length < 6) { badLines++; continue; }
    pushObj({
      iso: idx("iso")>=0?p[idx("iso")]:"", ms: idx("ms")>=0?p[idx("ms")]:i*500,
      mq135:p[idx("mq135")], mq2:p[idx("mq2")], mq3:p[idx("mq3")], solar:p[idx("solar")],
      dht_ok: idx("dht_ok")>=0?p[idx("dht_ok")]:undefined,
      bmp_ok: idx("bmp_ok")>=0?p[idx("bmp_ok")]:undefined,
      temp: idx("temp")>=0?p[idx("temp")]:(idx("temp_of")>=0?p[idx("temp_of")]:NaN),
      temp_dht: idx("temp_dht")>=0?p[idx("temp_dht")]:NaN,
      temp_bmp: idx("temp_bmp")>=0?p[idx("temp_bmp")]:NaN,
      hum: idx("hum")>=0?p[idx("hum")]:NaN, hi: idx("hi")>=0?p[idx("hi")]:NaN,
      press_hpa: idx("press_hpa")>=0?p[idx("press_hpa")]:NaN,
      alt_m: idx("alt_m")>=0?p[idx("alt_m")]:NaN
    });
  }
  $("status").textContent = `CSV: ${f.name} (${rows.length} pts)`; $("status").className = "pill ok";
  renderAll(); ev.target.value = "";
};

$("btnCsv").onclick = () => {
  if (!rows.length) return;
  const head = "iso,ms,mq135,mq2,mq3,solar,dht_ok,bmp_ok,temp_of,temp_dht,temp_bmp,hum,hi,press_hpa,alt_m,iag_pct,vpd_kpa,dew_c";
  const body = rows.map(r => {
    const iag = AirQualityEngine.iagAt(r);
    const vpd = Number.isFinite(r.temp)&&Number.isFinite(r.hum) ? ClimateEngine.vpd(r.temp,r.hum) : NaN;
    const dew = Number.isFinite(r.temp)&&Number.isFinite(r.hum) ? ClimateEngine.dew(r.temp,r.hum) : NaN;
    return [
      r.iso, r.ms, r.mq135, r.mq2, r.mq3, r.solar, r.dht_ok, r.bmp_ok,
      Number.isFinite(r.temp)?r.temp.toFixed(2):"", Number.isFinite(r.temp_dht)?r.temp_dht.toFixed(2):"", Number.isFinite(r.temp_bmp)?r.temp_bmp.toFixed(2):"",
      Number.isFinite(r.hum)?r.hum.toFixed(2):"", Number.isFinite(r.hi)?r.hi.toFixed(2):"",
      Number.isFinite(r.press_hpa)?r.press_hpa.toFixed(2):"", Number.isFinite(r.alt_m)?r.alt_m.toFixed(1):"",
      Number.isFinite(iag)?iag.toFixed(2):"", Number.isFinite(vpd)?vpd.toFixed(3):"", Number.isFinite(dew)?dew.toFixed(2):""
    ].join(",");
  });
  const a = document.createElement("a");
  a.href = URL.createObjectURL(new Blob([[head,...body].join("\n")], { type:"text/csv" }));
  a.download = "atalaia3_analytics.csv";
  a.click();
};

$("btnPause").onclick = () => { paused=!paused; $("btnPause").textContent=paused?"Retomar":"Pausar"; };
$("btnBaseline").onclick = fixBaseline;
$("btnClear").onclick = () => { rows=[]; baselines={}; badLines=0; renderAll(); };
["selScale","selWindow","chkBase","chkEma","selHist","selTsCh","selTsWin","selCorrMode","selX1","selX2","selAnCh","f_mq135","f_mq2","f_mq3","f_solar"].forEach(id => {
  $(id).onchange = () => renderAll();
});


/* ===== SERVO SOLAR TRACKER (ALTA PRECISAO) ===== */
let cmdQueue = [], cmdBusy = false, lastCmdMs = 0, buzzMuted = true;
async function processCmdQueue() {
  if (cmdBusy || !cmdQueue.length) return;
  cmdBusy = true;
  while (cmdQueue.length) {
    const item = cmdQueue.shift();
    const wait = Math.max(0, 80 - (performance.now() - lastCmdMs));
    if (wait > 0) await new Promise(r => setTimeout(r, wait));
    try {
      if (writer) {
        await writer.write(new TextEncoder().encode(JSON.stringify(item.usb) + "\n"));
      } else if (item.wifiQs) {
        await fetch(((location.protocol.startsWith("http") && location.hostname === "192.168.4.1") ? "" : "http://192.168.4.1") + "/api/cmd?" + item.wifiQs, { cache:"no-store" });
      }
      lastCmdMs = performance.now();
    } catch (e) { console.warn("Cmd falhou:", e); }
  }
  cmdBusy = false;
}
function sendCmd(obj, wifiQs="") {
  if (cmdQueue.length > 6) cmdQueue.shift();
  cmdQueue.push({ usb: obj, wifiQs });
  processCmdQueue();
}

function sendServoAngle(ang, forceNow=false) {
  const clamped = Math.max(0, Math.min(180, Math.round(ang * 10) / 10));
  srvCmdAngle = clamped;
  $("srvSlider").value = clamped;
  $("srvInput").value = clamped.toFixed(1);
  drawServoDial(clamped, rows.length ? rows[rows.length-1].best_ang : NaN);
  const now = performance.now();
  if (forceNow || now - srvLastSend >= 45) {
    srvLastSend = now;
    sendCmd({ cmd:"servo", angle:clamped }, "angle=" + clamped.toFixed(1));
  }
}

function drawServoDial(angDeg, bestDeg) {
  const cvs = $("servoDial");
  if (!cvs) return;
  const ctx = cvs.getContext("2d"), w = cvs.width, h = cvs.height;
  ctx.clearRect(0, 0, w, h);
  const cx = w / 2, cy = h - 22, r = Math.min(w * 0.43, h - 38);

  // Semicirculo base
  ctx.strokeStyle = "#1d3323"; ctx.lineWidth = 2;
  ctx.beginPath(); ctx.arc(cx, cy, r, Math.PI, 0, false); ctx.stroke();

  // Marcas a cada 15 graus
  ctx.font = "10px Consolas"; ctx.fillStyle = "#7da388";
  for (let d = 0; d <= 180; d += 15) {
    const rad = Math.PI - (d * Math.PI) / 180;
    const x1 = cx + Math.cos(rad) * (r - (d % 45 === 0 ? 12 : 6));
    const y1 = cy - Math.sin(rad) * (r - (d % 45 === 0 ? 12 : 6));
    const x2 = cx + Math.cos(rad) * r;
    const y2 = cy - Math.sin(rad) * r;
    ctx.strokeStyle = d % 45 === 0 ? "#3c754d" : "#1d3323";
    ctx.beginPath(); ctx.moveTo(x1, y1); ctx.lineTo(x2, y2); ctx.stroke();
    if (d % 45 === 0) {
      const tx = cx + Math.cos(rad) * (r + 14) - 8;
      const ty = cy - Math.sin(rad) * (r + 14) + 3;
      ctx.fillText(d + "°", tx, ty);
    }
  }

  // Melhor angulo encontrado na varredura
  if (Number.isFinite(bestDeg)) {
    const brad = Math.PI - (bestDeg * Math.PI) / 180;
    ctx.save(); ctx.setLineDash([4,4]); ctx.strokeStyle = "#ffd166"; ctx.lineWidth = 2;
    ctx.beginPath(); ctx.moveTo(cx, cy);
    ctx.lineTo(cx + Math.cos(brad) * r, cy - Math.sin(brad) * r); ctx.stroke();
    ctx.restore();
  }

  // Ponteiro atual
  const ang = Number.isFinite(angDeg) ? angDeg : 90;
  const rad = Math.PI - (ang * Math.PI) / 180;
  ctx.strokeStyle = "#5cff8d"; ctx.lineWidth = 3;
  ctx.beginPath(); ctx.moveTo(cx, cy);
  ctx.lineTo(cx + Math.cos(rad) * (r - 4), cy - Math.sin(rad) * (r - 4)); ctx.stroke();
  ctx.fillStyle = "#5cff8d";
  ctx.beginPath(); ctx.arc(cx, cy, 5, 0, Math.PI * 2); ctx.fill();
  ctx.font = "bold 12px Consolas";
  ctx.fillText(ang.toFixed(1) + "°", cx - 18, cy + 16);
}

function renderServoUI() {
  if (!rows.length) { drawServoDial(srvCmdAngle, NaN); return; }
  const last = rows[rows.length - 1];
  const ang = Number.isFinite(last.servo) ? last.servo : srvCmdAngle;
  $("srvAng").textContent = `${fmt(ang, 1)}°`;
  $("srvUs").textContent = Number.isFinite(last.servo_us) ? `${fmt(last.servo_us, 0)} µs` : "—";
  $("srvBest").textContent = Number.isFinite(last.best_ang) ? `${fmt(last.best_ang, 1)}° (${fmt(last.best_sol, 0)})` : "—";
  if (last.scanning === 1) {
    $("srvState").textContent = "BUSCANDO SOL..."; $("srvState").className = "pill ok";
    $("srvNext").textContent = "varrendo";
  } else if (last.mode === "manual") {
    $("srvState").textContent = "MANUAL"; $("srvState").className = "pill";
    $("srvNext").textContent = "pausado";
  } else if (last.mode === "auto") {
    const iv = Number.isFinite(last.scan_interval_s) ? last.scan_interval_s : 15;
    $("srvState").textContent = `AUTO (${iv}s)`; $("srvState").className = "pill ok";
    if ($("srvInterval") && document.activeElement !== $("srvInterval")) $("srvInterval").value = iv;
    $("srvNext").textContent = Number.isFinite(last.next_scan_s) ? `${fmt(last.next_scan_s, 1)} s` : "—";
  }
  drawServoDial(ang, last.best_ang);
}

(function bindServoControls() {
  const dial = $("servoDial");
  let dragging = false;
  const pickAngle = (ev) => {
    const rect = dial.getBoundingClientRect();
    const x = (ev.clientX - rect.left) * (dial.width / rect.width);
    const y = (ev.clientY - rect.top) * (dial.height / rect.height);
    const dx = x - dial.width / 2;
    const dy = (dial.height - 22) - y;
    const deg = 180 - (Math.atan2(Math.max(0, dy), dx) * 180) / Math.PI;
    sendServoAngle(deg, false);
  };
  dial.addEventListener("pointerdown", e => { dragging = true; pickAngle(e); });
  window.addEventListener("pointermove", e => { if (dragging) pickAngle(e); });
  window.addEventListener("pointerup", () => { if (dragging) { dragging = false; sendServoAngle(srvCmdAngle, true); } });

  $("srvSlider").oninput = e => sendServoAngle(parseFloat(e.target.value), false);
  $("srvSlider").onchange = e => sendServoAngle(parseFloat(e.target.value), true);
  $("btnSrvApply").onclick = () => sendServoAngle(parseFloat($("srvInput").value) || 0, true);
  $("btnModeAuto").onclick = () => sendCmd({ cmd:"mode", val:"auto" }, "mode=auto");
  $("btnModeManual").onclick = () => sendCmd({ cmd:"mode", val:"manual" }, "mode=manual");
  $("btnScanNow").onclick = () => sendCmd({ cmd:"scan" }, "scan=1");
  if ($("btnSrvInt")) $("btnSrvInt").onclick = () => { const s = Math.max(3, Math.min(3600, Math.round(parseFloat($("srvInterval").value) || 15))); $("srvInterval").value = s; sendCmd({ cmd:"interval", sec:s }, "interval=" + s); };
  document.querySelectorAll("[data-step]").forEach(b => {
    b.onclick = () => sendServoAngle(srvCmdAngle + parseFloat(b.dataset.step), true);
  });
  document.querySelectorAll("[data-abs]").forEach(b => {
    b.onclick = () => sendServoAngle(parseFloat(b.dataset.abs), true);
  });
  drawServoDial(90, NaN);
})();


/* ===== V3: BMP180, PROBABILIDADE GASES, PRIORIDADE USB > WI-FI ===== */
let wifiTimer = null;

function renderV3Extras() {
  if (!rows.length) return;
  const last = rows[rows.length - 1];

  const bc = $("bmpCards");
  if (bc) {
    const p = last.press_hpa;
    const tK = Number.isFinite(last.temp) ? (last.temp + 273.15) : NaN;
    const rho = (Number.isFinite(p) && Number.isFinite(tK) && tK > 0) ? ((p * 100) / (287.05 * tK)) : NaN;
    const pFirst = rows[Math.max(0, rows.length - 60)].press_hpa;
    const pTrend = (Number.isFinite(p) && Number.isFinite(pFirst)) ? (p - pFirst) : NaN;
    bc.innerHTML = `
      <div class="card"><h3>Temp. Oficial (DHT+BMP)</h3><div class="big" style="color:var(--tmp)">${fmt(last.temp,1)} °C</div><div style="font-size:10.5px;color:var(--mut)">DHT: ${fmt(last.temp_dht,1)} • BMP: ${fmt(last.temp_bmp,1)}</div></div>
      <div class="card"><h3>Pressão (BMP180)</h3><div class="big" style="color:var(--info)">${fmt(p,1)} hPa</div><div style="font-size:10.5px;color:var(--mut)">Tend.: ${Number.isFinite(pTrend)?(pTrend>=0?"+":"")+fmt(pTrend,2)+" hPa":"—"}</div></div>
      <div class="card"><h3>Altitude / Densidade</h3><div class="big" style="color:var(--acc);font-size:18px">${fmt(last.alt_m,0)} m • ${fmt(rho,3)}</div><div style="font-size:10.5px;color:var(--mut)">kg/m³ (ar seco)</div></div>
      <div class="card"><h3>Wi-Fi AP / Lote 100</h3><div class="big" style="color:var(--purp)">${last.wifi_sta || 0} • ${last.log_batch || 0}/100</div><div style="font-size:10.5px;color:var(--mut)">Flushes: ${last.log_flushes || 0}</div></div>
    `;
  }

  const gc = $("gasProbCards");
  if (gc) {
    const r135 = Math.max(0, (last.mq135 - (baselines.mq135 || last.mq135)) / Math.max(100, baselines.mq135 || 800));
    const r2   = Math.max(0, (last.mq2   - (baselines.mq2   || last.mq2))   / Math.max(100, baselines.mq2   || 800));
    const r3   = Math.max(0, (last.mq3   - (baselines.mq3   || last.mq3))   / Math.max(100, baselines.mq3   || 800));
    const raw = {
      limpo: Math.max(0.1, 1.0 - (r135 + r2 + r3) * 1.4),
      voc:   r135 * 1.5 + r3 * 0.25,
      comb:  r2 * 1.6 + r135 * 0.35,
      alc:   r3 * 1.8 + r2 * 0.2
    };
    const sum = raw.limpo + raw.voc + raw.comb + raw.alc;
    const pct = k => Math.round((raw[k] / sum) * 100);
    gc.innerHTML = `
      <div class="card"><h3>Ar Limpo / Base</h3><div class="big" style="color:var(--acc)">${pct("limpo")}%</div><div style="font-size:10.5px;color:var(--mut)">Sem desvio forte nos MQs</div></div>
      <div class="card"><h3>CO₂ eq. / VOCs / NH₃</h3><div class="big" style="color:var(--info)">${pct("voc")}%</div><div style="font-size:10.5px;color:var(--mut)">Dominância MQ135</div></div>
      <div class="card"><h3>GLP / Metano / Fumaça</h3><div class="big" style="color:var(--bad)">${pct("comb")}%</div><div style="font-size:10.5px;color:var(--mut)">Dominância MQ2</div></div>
      <div class="card"><h3>Etanol / Solventes</h3><div class="big" style="color:var(--warn)">${pct("alc")}%</div><div style="font-size:10.5px;color:var(--mut)">Dominância MQ3</div></div>
    `;
  }
}

function syncMuteBtn() {
  const b = $("btnMute"); if (!b) return;
  b.textContent = buzzMuted ? "Bip: MUTADO" : "Bip: ATIVO";
  b.className = buzzMuted ? "danger" : "";
}
async function sendHwCmd(usbObj, wifiQs) { sendCmd(usbObj, wifiQs); }

if ($("btnMute")) $("btnMute").onclick = () => {
  buzzMuted = !buzzMuted;
  syncMuteBtn();
  const v = buzzMuted ? 0 : 1;
  sendCmd({ buzz: v }, "buzz=" + v);
};
if ($("btnBeep"))  $("btnBeep").onclick  = () => sendHwCmd({ cmd:"beep" }, "beep=1");
if ($("btnFlush")) $("btnFlush").onclick = () => sendHwCmd({ cmd:"flushlog" }, "flushlog=1");

let wifiInFlight = false, wifiActive = false;
async function wifiLoop() {
  if (!wifiActive || keepReading) {
    wifiActive = false; wifiTimer = null;
    if ($("btnWifi")) $("btnWifi").textContent = "Wi-Fi (192.168.4.1)";
    return;
  }
  if (!paused && !wifiInFlight) {
    wifiInFlight = true;
    try {
      const r = await fetch(((location.protocol.startsWith("http") && location.hostname === "192.168.4.1") ? "" : "http://192.168.4.1") + "/api/data", { cache:"no-store" });
      const o = await r.json();
      if ("mq135" in o) {
        if (o.buzz !== undefined) { buzzMuted = Number(o.buzz) === 0; syncMuteBtn(); }
        pushObj(o); renderAll();
      }
    } catch {
      $("status").textContent = "Wi-Fi offline"; $("status").className = "pill err";
    } finally {
      wifiInFlight = false;
    }
  }
  wifiTimer = setTimeout(wifiLoop, 750);
}

if ($("btnWifi")) {
  $("btnWifi").onclick = () => {
    if (keepReading && writer) {
      $("status").textContent = "USB ativo (prioridade)";
      return;
    }
    if (wifiActive) {
      wifiActive = false;
      if (wifiTimer) { clearTimeout(wifiTimer); wifiTimer = null; }
      $("btnWifi").textContent = "Wi-Fi (192.168.4.1)";
      $("status").textContent = "Desconectado"; $("status").className = "pill";
      return;
    }
    wifiActive = true;
    $("btnWifi").textContent = "Parar Wi-Fi";
    $("status").textContent = "Conectado via Wi-Fi"; $("status").className = "pill ok";
    wifiLoop();
  };
}

syncMuteBtn();
if ("serviceWorker" in navigator && location.hostname === "192.168.4.1") {
  navigator.serviceWorker.register("/sw.js").catch(() => {});
}
buildStaticUI();
if (location.protocol.startsWith("http") && location.hostname === "192.168.4.1") {
  setTimeout(() => { if (!keepReading && !wifiActive && $("btnWifi")) $("btnWifi").click(); }, 150);
}
</script>
</body>
</html>
)ATALAIA";
