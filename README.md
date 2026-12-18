# Low-Cost ECG Monitoring System (ESP32 + AD8232)

An embedded biomedical signal-acquisition capstone prototype that captures and amplifies single-lead ECG signals using an **AD8232** heart rate monitor front-end, digitizes them using an **ESP32** microcontroller's built-in ADC, and visualizes real-time ECG waveforms in the **Arduino IDE Serial Plotter**.

## Signal Chain

```text
ECG Electrodes
      │
      ▼
AD8232 Front-End  ──► Analog biopotential acquisition, amplification & lead-off detection
      │
      ▼
ESP32 Dev Module  ──► Analog-to-Digital Conversion (GPIO 34) + Lead-off monitoring (GPIO 32, 33)
      │
      ▼  UART Serial (115200 baud)
Arduino IDE       ──► Real-time waveform visualization via Serial Plotter
```

## Hardware Components

- **AD8232 Single-Lead Heart Rate Monitor Module** (signal acquisition, instrumentation amplification, and lead-off detection)
- **ESP32 Dev Module** (12-bit ADC sampling and serial data transmission)
- **3-lead ECG Electrode Cable & Disposable Electrodes**
- **USB Data Cable & Jumper Wires**

## Pin Connections (AD8232 ↔ ESP32)

| AD8232 Pin | ESP32 Pin | Purpose |
| :--- | :--- | :--- |
| `OUTPUT` | `GPIO 34` (`ECG_PIN`) | Analog ECG signal input to ESP32 ADC1 |
| `LO+` | `GPIO 32` (`LO_PLUS`) | Digital lead-off detection (+) |
| `LO-` | `GPIO 33` (`LO_MINUS`) | Digital lead-off detection (-) |
| `3.3V` | `3V3` | 3.3V power supply |
| `GND` | `GND` | Common ground |

## How It Works

1. The **AD8232** extracts and amplifies the small differential ECG biopotential from the electrodes and drives the `LO+` and `LO-` pins high if an electrode disconnects.
2. The **ESP32** continuously reads the analog output on `GPIO 34` via `analogRead(ECG_PIN)` and checks `LO_PLUS` (`GPIO 32`) and `LO_MINUS` (`GPIO 33`).
3. If either lead-off pin reads `HIGH`, the firmware outputs `0` over serial; otherwise, it streams the digitized ADC value at **115200 baud**.
4. Opening **Tools → Serial Plotter** in Arduino IDE plots the incoming stream as a live ECG waveform.

> **Sampling Rate Note:** With `delay(10)`, samples are taken roughly every 10 ms (~100 Hz effective sampling rate). Adjusting the delay tunes the sampling interval (for example, `delay(5)` for ~200 Hz).

## Setup & Usage

1. Install **Arduino IDE 2.x** and add the **ESP32** board package (by Espressif Systems) in Boards Manager.
2. Open [`_ecg_code/_ecg_code.ino`](_ecg_code/_ecg_code.ino) in Arduino IDE.
3. Select **Board:** `ESP32 Dev Module` and choose the connected COM port.
4. Click **Upload**.
5. Open **Tools → Serial Plotter** and set the baud rate to **`115200`** to view the real-time ECG waveform.

## Project Structure

```text
esp32-ecg-monitoring-system/
├── _ecg_code/
│   └── _ecg_code.ino
├── .gitignore
└── README.md
```

## Disclaimer

This repository documents an academic B.Tech ECE capstone prototype built for educational and signal-acquisition demonstration purposes. It is **not** a certified medical device and should not be used for clinical diagnosis.
