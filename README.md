<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:020617,50:0284c7,100:38bdf8&height=230&section=header&text=ATALAIA%203&fontSize=80&fontColor=ffffff&animation=fadeIn&fontAlignY=38&desc=Esta%C3%A7%C3%A3o%20Aut%C3%B4noma%20de%20Monitoramento%20Ambiental%2C%20Gases%2C%20Barometria%20%26%20Rastreador%20Solar&descAlignY=60&descSize=17" width="100%" alt="ATALAIA 3 Header"/>

[![Demo ao Vivo](https://img.shields.io/badge/DEMO%20AO%20VIVO-Abrir%20Dashboard%20Interativo-10B981?style=for-the-badge&logo=githubpages&logoColor=white)](https://oldboy465.github.io/atalaia3/demo.html)


```text
  █████╗ ████████╗ █████╗ ██╗      █████╗ ██╗ █████╗     ██████╗ 
 ██╔══██╗╚══██╔══╝██╔══██╗██║     ██╔══██╗██║██╔══██╗    ╚════██╗
 ███████║   ██║   ███████║██║     ███████║██║███████║     █████╔╝
 ██╔══██║   ██║   ██╔══██║██║     ██╔══██║██║██╔══██║     ╚═══██╗
 ██║  ██║   ██║   ██║  ██║███████╗██║  ██║██║██║  ██║    ██████╔╝
 ╚═╝  ╚═╝   ╚═╝   ╚═╝  ╚═╝╚══════╝╚═╝  ╚═╝╚═╝╚═╝  ╚═╝    ╚═════╝ 
```

### ESTACAO AUTONOMA DE MONITORAMENTO AMBIENTAL, GASES, BAROMETRIA & RASTREADOR SOLAR
**ESP32 DevKit V1 (30 pinos) • C/C++ Nao-Bloqueante • RAM 1.200 amostras @ 10s • Web Analytics 11 Abas (PWA) & USB Serial**

<a href="https://git.io/typing-svg">
  <img src="https://readme-typing-svg.demolab.com?font=JetBrains+Mono&weight=600&size=19&duration=3100&pause=850&color=38BDF8&center=true&vCenter=true&width=880&lines=MQ-135+(D32)%2C+MQ-2+(D35)+%26+MQ-3+(D34)+em+ADC1+12-bit;DHT22+(D4)+%2B+BMP180+(D21%2FD22)+com+temperatura+oficial+media;Rastreador+solar+com+servo+(D27)+e+repouso+inteligente+15+min;LED+1+PWM+(D18)+dupla+funcao%3A+Wi-Fi+%2B+pulso+de+coleta;SoftAP+%27atalaia3%27+(192.168.4.1)+sem+sleep+%2B+Dashboard+PWA" alt="Typing SVG" />
</a>

---

[![MCU](https://img.shields.io/badge/MCU-ESP32%20DevKit%20V1%2030--Pin-E7352C?style=for-the-badge&logo=espressif&logoColor=white)](https://www.espressif.com/)
[![Framework](https://img.shields.io/badge/Firmware-Arduino%20C%2B%2B-00979D?style=for-the-badge&logo=arduino&logoColor=white)](https://www.arduino.cc/)
[![RAM](https://img.shields.io/badge/Storage-RAM%201.200%20Samples-0284C7?style=for-the-badge&logo=buffer&logoColor=white)](https://github.com/oldboy465/atalaia3)
[![PWA](https://img.shields.io/badge/UI-Analytics%2011%20Abas%20PWA-26A5E4?style=for-the-badge&logo=pwa&logoColor=white)](https://github.com/oldboy465/atalaia3)
[![WiFi](https://img.shields.io/badge/Wi--Fi-SoftAP%20No--Sleep-F59E0B?style=for-the-badge&logo=wi-fi&logoColor=white)](https://en.wikipedia.org/wiki/Wi-Fi)
[![NonBlocking](https://img.shields.io/badge/Loop-100%25%20Non--Blocking-10B981?style=for-the-badge)](https://github.com/oldboy465/atalaia3)

[Visao Geral](#visao-geral) • [Componentes](#lista-de-componentes-do-hardware) • [Esquema MQ](#esquema-eletrico-dos-sensores-mq) • [Arquitetura](#arquitetura-do-repositorio) • [Operacao](#operacao-local-wi-fi-e-usb-serial) • [Compilacao](#compilacao-e-upload)

</div>

---

## Visao Geral

O **ATALAIA 3** e uma estacao embarcada modular de monitoramento ambiental, deteccao de gases/compostos volateis, barometria e rastreamento solar automatico construida sobre o **ESP32 DevKit V1 (30 pinos)** com **Arduino Framework**.

* **Coleta Nao-Bloqueante (500 ms / 2 s):** Leitura de `MQ-135`, `MQ-2`, `MQ-3` e painel solar a cada `500 ms`, e leitura de `DHT22` + `BMP180` a cada `2 s` com calculo automatico da temperatura oficial (`temp_oficial` = media dos dois sensores).
* **Rastreador Solar com Repouso Inteligente:** Varredura automatica configuravel (`3..3600 s`, padrao `15 s`) via servo em `D27` (PWM LEDC 50 Hz, 16-bit). Apos `3` angulos identicos consecutivos, o movimento entra em pausa por `15 min` sem desligar Wi-Fi, sensores ou servidor web.
* **Sem Sleep Mode:** `WiFi.setSleep(false)` mantem o SoftAP **`atalaia3`** (`192.168.4.1`) sempre acessivel e responsivo.
* **LED 1 Dupla Funcao (PWM LEDC):** No pino `D18`, emite pulso rapido de brilho forte (`255`) a cada coleta e permanece em brilho reduzido (`45`, ~18%) continuo enquanto houver `>= 1` cliente Wi-Fi conectado (mesmo durante o pulso).
* **Buzzer Silencioso por Padrao:** `buzzerEn = false` no boot (`D25`), sincronizado com o botao `Bip: MUTADO` no dashboard.
* **Buffer Circular em RAM:** Armazena `1.200` amostras (gravacao a cada `10 s`) com lote de `100` e rotacao de `25%` (`300` amostras mais antigas) ao atingir o limite.
* **Dashboard Unico (USB + Wi-Fi PWA):** O mesmo painel `monitor_atalaia3_analytics.html` (11 abas, dial do servo `0,1°`, BMP180, probabilidade heuristica de gases e glossario) e servido diretamente em `http://192.168.4.1/` via `web_ui.h` com responsividade mobile-first.

---

## Lista de Componentes do Hardware

| Componente | Funcao no Sistema | Interface / Pino ESP32 |
| :--- | :--- | :--- |
| **ESP32 DevKit V1 (30 pinos)** | Unidade principal de processamento e Wi-Fi SoftAP | Logica **3,3 V**; ADC1 em `3,3 V` (`ADC_11db`) |
| **MQ-135** | Qualidade geral do ar (CO2 eq., NH3, VOCs) | **D32** (`ADC1_CH4`) via divisor resistivo |
| **MQ-2** | Gases inflamaveis (GLP/metano) e fumaca | **D35** (`ADC1_CH7`, input-only) via divisor resistivo |
| **MQ-3** | Vapor de alcool (etanol) e solventes | **D34** (`ADC1_CH6`, input-only) via divisor resistivo |
| **Painel Solar** | Sensor de irradiancia relativa | **D33** (`ADC1_CH5`) |
| **Servo Motor** | Rastreamento solar `0°–180°` | **D27** (PWM LEDC 50 Hz, 16-bit, canal `0` no Core 2.x) |
| **DHT22** | Temperatura e umidade relativa | **D4** (1-Wire digital) |
| **BMP180** | Pressao atmosferica, altitude est. e temperatura | **D21** (`SDA`) / **D22** (`SCL`) via I2C |
| **LED 1 (330 Ω)** | Dupla funcao: cliente Wi-Fi AP + pulso de coleta | **D18** (PWM LEDC 5 kHz, 8-bit, canal `1` no Core 2.x) |
| **LED 2 (330 Ω)** | Indicacao curta (`140 ms`) ao travar no pico solar | **D19** (saida digital) |
| **Buzzer 3V** | Alerta sonoro de pico solar (desligado no boot) | **D25** (saida digital) |

### Pinagem de Referencia

| Componente / Sinal | Pino ESP32 | Modo |
| :--- | :---: | :--- |
| **DHT22 DATA** | `D4` | Digital 1-Wire |
| **BMP180 SDA / SCL** | `D21` / `D22` | I2C (`Adafruit_BMP085`) |
| **MQ-135 AO** | `D32` | Entrada Analogica `ADC1_CH4` (max. `3,3 V`) |
| **Painel Solar** | `D33` | Entrada Analogica `ADC1_CH5` |
| **MQ-3 AO** | `D34` | Entrada Analogica `ADC1_CH6` (input-only) |
| **MQ-2 AO** | `D35` | Entrada Analogica `ADC1_CH7` (input-only) |
| **Servo PWM** | `D27` | Saida PWM LEDC Canal `0` (Core 2.x) |
| **LED 1 Wi-Fi / Coleta** | `D18` | Saida PWM LEDC Canal `1` (Core 2.x) |
| **LED 2 Pico Solar** | `D19` | Saida Digital Push-Pull |
| **Buzzer 3V** | `D25` | Saida Digital Push-Pull (boot OFF) |

---

## Esquema Eletrico dos Sensores MQ

Os sensores da familia MQ operam em **5 V**, enquanto as entradas `ADC1` do ESP32 suportam no maximo **3,3 V**.

```text
  MQ (5V) ──► [ R1 ] ──┬──► ESP32 ADC1 (D32 / D34 / D35, max. 3.3V)
                       │
                     [ R2 ]
                       │
                      GND
```

> **Nota Tecnica:** As estimativas heuristicas de gases apresentadas no painel sao relativas ao baseline `B0` e nao substituem analisador quimico certificado.

---

## Fluxo Operacional

```mermaid
flowchart LR
    A[Loop Nao-Bloqueante] --> B[Coleta 500 ms<br/>MQ135/MQ2/MQ3 + Solar]
    B --> C[LED 1 D18 PWM<br/>Pulso 255 -> Base Wi-Fi 45]
    A --> D[Clima 2 s<br/>DHT22 + BMP180]
    A --> E[Rastreador Solar D27<br/>Auto + Repouso 15 min]
    A --> F[Log RAM 10 s<br/>Lote 100 -> 1.200 amostras]
    A --> G[SoftAP atalaia3<br/>192.168.4.1 • No-Sleep]
    G --> H[Dashboard 11 Abas PWA<br/>Wi-Fi ou USB 115200]
```

---

## Arquitetura do Repositorio

```text
atalaia3/
├── atalaia3.ino                    # Firmware ESP32 DevKit V1 (compativel Core 2.x e 3.x)
├── web_ui.h                        # Dashboard HTML completo em PROGMEM (gerado)
├── monitor_atalaia3_analytics.html # Dashboard single-file (fonte unica USB/Wi-Fi)
├── .gitignore                      # Regras de exclusao Git
└── README.md                       # Documentacao oficial
```

---

## Operacao Local, Wi-Fi e USB Serial

* **Modo Wi-Fi AP (Mobile & PC):** Conecte na rede **`atalaia3`** (senha `12345678`) e acesse **`http://192.168.4.1/`**. O Captive Portal redireciona automaticamente e suporta instalacao como **PWA**.
* **Modo USB Serial (prioridade sobre Wi-Fi):** Abra `monitor_atalaia3_analytics.html` em navegador Chromium, clique em **Conectar COM (115200)** e utilize o painel completo sem depender de Wi-Fi.
* **Endpoints HTTP:** `/` (Dashboard completo), `/api/data` (JSON telemetria), `/api/cmd` (comandos `mode`, `scan`, `angle`, `interval`, `buzz`, `beep`, `flushlog`), `/api/log` (CSV do buffer RAM) e `/api/log/clear`.

---

## Compilacao e Upload

1. Instale o **Arduino ESP32 Core** (`2.x` ou `3.x`) e as bibliotecas **`DHT sensor library`**, **`Adafruit Unified Sensor`** e **`Adafruit BMP085 Library`**.
2. Abra `atalaia3.ino` na pasta `atalaia3/` e selecione **DOIT ESP32 DEVKIT V1** (ou `ESP32 Dev Module`).
3. Compile e grave no ESP32 via USB (`115200` bps).
4. Conecte ao Wi-Fi **`atalaia3`** / `12345678` ou acesse via USB pelo `monitor_atalaia3_analytics.html`.

---

## Licenca

Este projeto e distribuido sob a licenca **MIT**.

<div align="center">
<img src="https://capsule-render.vercel.app/api?type=waving&color=0:38bdf8,50:0284c7,100:020617&height=120&section=footer" width="100%" alt="footer wave"/>
</div>
