# Detailed project report

## Portable Voice Assistant using ESP32-S3

**Academic year:** 2025–2026  
**Programme:** Third-year B.Tech, Electronics and Communication Engineering  
**Institution:** Kavikulguru Institute of Technology and Science, Ramtek  
**Project team:** Group 07 (Niketan Sorte and teammates)  
**Project guide:** Dr. P. S. Ashtankar

This technical overview is based on the team's original mini-project report and photographs. It excludes administrative pages, student identifiers and personal records. It distinguishes historical simulation results, photographed hardware and proposed functionality.

## 1. Abstract

The project investigates a compact embedded voice-assistant system based on the ESP32-S3. Its intended architecture combines I2S digital audio input, an OLED display, Wi-Fi networking and a Gemini cloud-assisted response path with I2S audio output. The team developed a breadboard prototype and evaluated core assistant interactions in Wokwi, including power and initialization behavior, display states, greeting feedback and GPIO device control. Real-time voice input and the full audio/cloud path were not physically validated in the submitted report.

## 2. Problem statement and motivation

Many microcontroller-based devices depend on manual controls or a limited set of preprogrammed commands. The ESP32-S3 provides an accessible platform for exploring an intelligent assistant that combines local peripheral interfacing with cloud-assisted processing. The challenge is to manage audio and visual interfaces together, handle state transitions reliably, and integrate communication and power subsystems in a small embedded prototype.

The team selected the ESP32-S3 to investigate a practical hardware-software interface rather than a standalone mobile or web application.

## 3. Aim and objectives

The project aimed to design a portable and affordable voice-assistant prototype that could:

- accept an intended digital audio input;
- provide OLED state feedback during interaction;
- connect over Wi-Fi to an external response service;
- control low-voltage indicators and demonstrate output handling;
- investigate digital audio output and a rechargeable portable power design;
- demonstrate embedded logic through simulation where hardware validation was unavailable.

## 4. System design

![Original report block diagram](../images/report/system-block-diagram.jpg)

*Figure 3.14 of the report: conceptual block diagram.*

### 4.1 Input subsystem

The INMP441 MEMS microphone is designed to deliver digital audio directly to an I2S receive interface. A slide switch and push buttons are proposed for user control, with GPIO and power-control functions dependent on the final implementation. A nominal sample rate of 16 kHz and a buffer length of 1024 are defined in the supplied report sketch. The example configures the receive interface but does not acquire or transmit its samples.

### 4.2 Processing subsystem

The ESP32-S3 acts as the central coordinator. It initializes the OLED and status GPIO, manages Wi-Fi connectivity, configures the I2S interface and constructs the example cloud request. The prototype's central engineering concept is the combination of real-time peripheral state coordination with a cloud-assisted natural-language path.

The archived C++ example contains separate functions for Wi-Fi connection, I2S setup, cloud request and OLED updates. These separation points make the intended architecture easier to understand, although full error handling, actual audio streaming and secure current API integration require further development.

### 4.3 Communication subsystem

The proposed cloud path consists of a Wi-Fi-connected microcontroller transmitting a structured request and receiving a response. The archived example serializes a fixed text input into a JSON body and sends it to a historical Gemini `generateContent` endpoint. A full voice assistant would additionally require validated audio input handling, a supported API, response processing, synthesis or audio generation, and playback. The archival sketch does not demonstrate those functions.

### 4.4 Output subsystem

The OLED uses I2C to provide a visible representation of the assistant's current state. The Wokwi environment demonstrates sleeping, listening, greeting and LED-control status.

The GPIO output subsystem demonstrates how commands can be mapped to individual LEDs as low-voltage test loads. The intended physical audio-output stage consists of a MAX98357A I2S amplifier and small speaker. Actual speech playback was not independently established by the report.

### 4.5 Power subsystem

The original design includes a rechargeable Li-ion cell, a TP4056 charging module, a slide switch and an MT3608 boost module. The report describes this as a portable power system. Component configuration, charge/load sharing, battery protection, voltage rails and maximum load current must be verified before practical operation. The report and photographs do not establish battery runtime, power-supply stability or charging safety.

### 4.6 Original circuit drawing

![Original circuit drawing from the report](../images/report/original-circuit.png)

*Figure 3.1 of the report: historical design drawing. Retained for academic documentation, not approved as a build-ready schematic. The pin assignments in this figure, the Wokwi circuit and the supplied code are not identical. Verify the actual board and firmware before wiring; do not rely on this image for safe battery or audio connections.*

The [hardware documentation](HARDWARE.md) lists the exact pin constants from the supplied sketch and describes the design/simulation differences.

## 5. Methodology and software workflow

![Original assistant flowchart](../images/report/assistant-flowchart.png)

*Figure 3.15 of the report: proposed workflow.*

The system was structured around a sequence of initialization, activation, listening, processing, response and recovery:

1. The controller starts and initializes communication interfaces.
2. The OLED represents the assistant's idle or sleeping condition.
3. A wake command transitions the modeled system into listening.
4. The intended audio path acquires the request; the report's program instead supplies a fixed text value for the sample request.
5. In the intended cloud path, the ESP32 sends the input and receives a response. In the archived code, the raw response is written to serial.
6. The OLED shows status or command feedback. A supported simulated device command activates the corresponding output.
7. The workflow returns to listening or is disabled through the switch.

### Software responsibilities

| Function in archival sketch | Responsibility |
|---|---|
| `setup()` | Initialize serial, LED, I2C OLED, Wi-Fi and I2S receiver |
| `loop()` | Progress through OLED states and send a fixed example text prompt |
| `connectWiFi()` | Connect using placeholder network configuration |
| `setupI2SMic()` | Configure I2S receive mode, pins and buffer settings |
| `sendToGemini()` | Serialize JSON and issue an HTTP request to the historical endpoint |
| `updateOLED()` | Write a text state message to the SSD1306 display |

The original report code is preserved at [ReportExample.ino](../firmware/ReportExample/ReportExample.ino). The full original Wokwi project source and compiled physical firmware are not included in the provided material.

## 6. Physical prototype implementation

![Physical breadboard prototype](../images/prototype/prototype-top-view.jpg)

The supplied physical photographs show the ESP32 development board, OLED, indicators, wiring, small speaker and power/audio modules arranged on a breadboard. The photograph has been cropped along the right edge for presentation; the hardware content is unchanged.

![Prototype from OLED side](../images/prototype/prototype-led-side.jpg)

The breadboard assembly served as the physical representation of the proposed system. Photos confirm assembly, not the measured performance of each interface. The report records simulation as the principal verification method. The remaining [project gallery](PROJECT_GALLERY.md) includes a speaker-side image and OLED module close-up.

## 7. Simulation and test outcomes

The academic report documents the following Wokwi verification scenarios:

| Test ID | Procedure described in report | Report result and evidence |
|---|---|---|
| T01 | Disable the slide switch | System deactivated; [power-off screenshot](../images/wokwi/01-power-off.png) |
| T02 | Enable the switch and observe initialization | Sleeping assistant display; [idle screenshot](../images/wokwi/02-idle-sleeping.png) |
| T03 | Advance the assistant workflow into listening | Listening animation; [listening screenshot](../images/wokwi/03-listening.png) |
| T04 | Activate a greeting response | “Hello!” on OLED; [greeting screenshot](../images/wokwi/04-greeting.png) |
| T05 | Trigger LED1 output | Corresponding GPIO indicator lit and OLED confirmation; [LED1 screenshot](../images/wokwi/05-led1-on.png) |

The test environment contains the ESP32-S3 board model, OLED display, switch and LED output circuits. It does not demonstrate real-time audio streaming, cloud-response accuracy or speaker reproduction. The report also describes LED2 and LED3 commands but provides no separate screenshots for those outputs.

### Results and discussion

The Wokwi results illustrate the feasibility of state-machine-based control of an embedded user interface. An OLED provides clear feedback without relying on an audio response, while the LED outputs offer a concrete way to exercise command-handling and GPIO behavior. Wi-Fi and audio interfaces are represented in the larger design and sample firmware, but need a separate integrated hardware validation.

The report explicitly notes that real-time voice input was not physically tested at the time of submission. Consequently, no experimental speech accuracy, latency, audio quality or battery/runtime performance is claimed.

## 8. Repository verification

A standalone C++ workflow companion was added during repository preparation for reviewers to run without board hardware or credentials. It is a new model of the reported interaction behavior, not the original Wokwi source. It was compiled with C++11 and exercised using five passing test groups. See [verification record](TESTING.md) for exact scope.

## 9. Practical applications

Potential uses include educational embedded-assistant design, low-voltage IoT interface experiments, accessibility-oriented interaction prototypes and research into visual/audio user feedback systems. These are possible extensions, not deployed or safety-certified implementations.

## 10. Limitations and future scope

- Retrieve and validate the original complete hardware firmware and exact board configuration.
- Implement and verify real PCM capture and digital audio playback.
- Use a supported, authenticated and securely configured cloud interface.
- Add timeouts, reconnect handling, error indicators and offline operation.
- Measure noise sensitivity, response latency, supply current and battery endurance under controlled hardware conditions.
- Verify the charging/load-sharing design and use an appropriate enclosure.

## 11. Conclusion

The mini-project provides an educational example of bringing an ESP32-S3, digital audio subsystem, OLED interface, GPIO logic and a cloud-assisted design together. The original simulation evidence verifies important parts of assistant state and output-device behavior. The physical photographs show the prototype assembly. The project remains a foundation for completing and validating the complete embedded voice and audio pipeline.

**Source:** Group 07's *Portable Voice Assistant using ESP32-S3* mini-project report, 2025–2026 (sections 1.3–1.5, 3.1–3.6, 4.1–4.3 and 5.1–6). Team attribution is retained; private student identifiers and administrative pages are omitted.
