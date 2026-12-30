# Portable Voice Assistant using ESP32-S3

**Third-year B.Tech Electronics and Communication Engineering mini-project, 2025–26**

An embedded voice-assistant prototype built around the ESP32-S3. The team designed a portable interface combining digital audio peripherals, an OLED display, Wi-Fi connectivity and a cloud-assisted response architecture using Google's Gemini API.

![Assembled breadboard prototype](images/prototype/prototype-top-view.jpg)

*Actual breadboard prototype photograph supplied with the project materials. Historical testing in the report was performed in Wokwi.*

## Project overview

The objective was to explore a low-cost, customizable human–machine interface that could indicate an assistant's state, accept commands and control connected outputs. The ESP32-S3 coordinates the microphone interface, OLED status feedback, GPIO and proposed cloud/audio response pipeline. A rechargeable power subsystem was included in the physical prototype design.

This is a record of a **team academic project** from Group 07, Kavikulguru Institute of Technology and Science, Ramtek, Department of Electronics and Communication Engineering. Niketan Sorte was a member of the project team, under the guidance of Dr. P. S. Ashtankar. The original report credits the complete group; student identifiers and other personal records are deliberately not published.

## System architecture

```mermaid
flowchart LR
    MIC["INMP441 microphone"] -->|I2S input| ESP["ESP32-S3"]
    ESP <-->|Wi-Fi / HTTPS JSON| GEM["Gemini API (designed cloud path)"]
    ESP -->|I2C| OLED["128×64 SSD1306 OLED"]
    ESP -->|GPIO| LED["Status / device-control LEDs"]
    ESP -->|I2S output (designed)| AMP["MAX98357A amplifier"]
    AMP --> SPK["Speaker"]
    SW["Switch / volume buttons"] --> ESP
    PWR["Rechargeable power subsystem"] --> ESP
```

The documented architecture includes an audio capture and playback path. The archived report sketch demonstrates I2S input configuration, OLED states and a fixed text prompt through the Gemini endpoint; it does **not** implement actual microphone audio streaming, speech-to-text or audio playback. The Wokwi screenshots validate the assistant workflow and GPIO/visual feedback rather than a live cloud voice exchange.

### Hardware used in the project design

| Component | Purpose |
|---|---|
| ESP32-S3 N16R8 | Central controller, Wi-Fi, audio and I/O interfaces |
| INMP441 I2S MEMS microphone | Digital audio input |
| SSD1306 OLED, 128×64 | Assistant state and visual feedback |
| MAX98357A I2S amplifier and small speaker | Designed audio output |
| LEDs, current-limiting resistors, slide switch and push buttons | State indicators, simulated device control and user inputs |
| Rechargeable Li-ion battery, TP4056 charging module and MT3608 boost module | Portable power subsystem in the original design |

See [hardware and interfaces](docs/HARDWARE.md) for documented pin information and the distinction between the report sketch and Wokwi circuit. It is not a certified wiring or power-safety guide.

## Implementation and evidence

The report documents five Wokwi test scenarios.

| Scenario | Reported result |
|---|---|
| Switch OFF | Assistant deactivated |
| Initialization | OLED displayed sleeping/idle animation |
| Listening mode | OLED transitioned to listening animation |
| Greeting | OLED displayed “Hello!” |
| LED control | LED1 activated, with OLED confirmation |

![Wokwi listening state](images/wokwi/03-listening.png)

![Wokwi LED control state](images/wokwi/05-led1-on.png)

[See all prototype photos and original simulation screenshots](docs/PROJECT_GALLERY.md). [Read test results and verification limits](docs/TESTING.md).

## Source and getting started

### Original report sketch

The Arduino C++ sketch from the report is preserved in [firmware/ReportExample/ReportExample.ino](firmware/ReportExample/ReportExample.ino), with an explanatory archival header. It demonstrates peripheral initialization and the text-based Gemini request format. It retains the original placeholder credentials; no private Wi-Fi or API keys are included. The original endpoint and ESP32 I2S driver API are historical; current cloud compatibility and compilation against a newer ESP32 core have not been verified.

The full original hardware firmware and Wokwi project source were not included in the supplied report. See [firmware notes](docs/FIRMWARE.md) for setup context and known gaps.

### Offline workflow demonstration

A separate C++ host model was added while preparing this repository to make the reported interaction logic reproducible without a board, internet connection or API key. It is a documentation companion, not a claim that it is the exact original Wokwi or physical-device firmware.

With a C++11 compiler and Make:

```bash
make test
make demo
```

The demo covers power control, wake/idle/listening/responding states, greeting and three LED outputs. It performs no speech recognition or cloud requests.

## Applications and next steps

- Hands-free user interfaces for embedded systems.
- Interactive IoT and smart-home experimentation with low-voltage test outputs.
- Assistive-interface and edge/cloud integration research.

The next engineering steps are to connect verified PCM capture to the chosen speech-processing interface, implement secure cloud requests and response playback, validate on the physical prototype, measure latency and battery performance, and evaluate actual speech recognition in realistic audio conditions.

## Repository notes

The original group report and photographs were used to prepare this portfolio documentation. The full report contains student identifiers and institutional paperwork and is not included publicly. The archived team code and images are shared here as project evidence; the report does not specify a public reuse license for them. Third-party libraries and services retain their respective terms.
