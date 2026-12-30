# Portable Voice Assistant using ESP32-S3

[![Host model tests](https://github.com/niketansorte2005-sketch/esp32-s3-portable-voice-assistant/actions/workflows/ci.yml/badge.svg)](https://github.com/niketansorte2005-sketch/esp32-s3-portable-voice-assistant/actions/workflows/ci.yml)

[Verified GitHub Actions run](https://github.com/niketansorte2005-sketch/esp32-s3-portable-voice-assistant/actions/runs/52763960174) · Workflow runs the repository's documented host model tests and demo.

**Electronics & Communication Engineering | Third-Year Mini Project | 2025–2026**

<p align="center">
  <img src="images/prototype/prototype-top-view.jpg" alt="Top view of the assembled ESP32-S3 voice assistant prototype" width="850">
</p>

*Actual breadboard prototype developed for the academic project. The photograph is cropped at the right edge to keep the focus on the hardware.*

### Project at a glance

| Category | Details |
|---|---|
| Microcontroller | ESP32-S3 N16R8 |
| Audio interfaces | INMP441 digital MEMS microphone; MAX98357A I2S audio amplifier |
| Display | SSD1306 OLED, 128 × 64 pixels, I2C |
| Communication | Wi-Fi and JSON/HTTPS request architecture for Google Gemini |
| Development | Arduino IDE, Embedded C/C++, Wokwi |
| Demonstration | Physical breadboard assembly and Wokwi assistant workflow |
| Academic context | Group 07, KITS Ramtek, Department of ECE |

[Detailed project report](docs/PROJECT_REPORT.md) · [Hardware and pin map](docs/HARDWARE.md) · [Firmware notes](docs/FIRMWARE.md) · [Test evidence](docs/TESTING.md) · [Project gallery](docs/PROJECT_GALLERY.md)

## 1. Introduction

Conventional switches and buttons are effective for device control, but they can make interaction less convenient when a user needs a hands-free interface. Commercial voice assistants have extensive cloud capabilities, yet their hardware and firmware are not always accessible for embedded-systems experimentation.

The aim of this mini-project was to investigate a customizable, low-cost voice-assistant architecture using the ESP32-S3. The design brings digital audio, cloud connectivity, visual status feedback and GPIO-based device control into a single portable embedded prototype.

The academic work was completed by **Group 07** during the third year of the B.Tech Electronics and Communication Engineering programme at Kavikulguru Institute of Technology and Science, Ramtek. Niketan Sorte was a member of the project team, guided by Dr. P. S. Ashtankar.

## 2. Project objectives

1. Integrate a Wi-Fi-enabled microcontroller with an I2S microphone and digital audio output subsystem.
2. Implement an OLED-based interface to indicate assistant states such as sleeping, listening, processing and responding.
3. Explore a cloud-assisted command and response workflow using the Gemini API.
4. Demonstrate the assistant's ability to control external low-voltage test outputs using GPIO.
5. Investigate a rechargeable power architecture for portability.
6. Validate core state transitions and peripheral interactions using a reproducible simulation.

## 3. System architecture

![System block diagram from the academic report](images/report/system-block-diagram.jpg)

*Original conceptual block diagram from section 3.5 of the academic report. The drawing describes the intended system; the full audio, cloud and power paths were not independently validated.*

The design is organized into five subsystems:

| Subsystem | Components | Function |
|---|---|---|
| Input | INMP441 I2S MEMS microphone, buttons, switch | Proposed audio acquisition and user input |
| Processing | ESP32-S3 | Peripheral coordination, control logic, networking |
| Cloud | Wi-Fi connection, Gemini API | Designed natural-language processing and response generation |
| Output | SSD1306 OLED, status LEDs, MAX98357A and speaker | Display feedback, GPIO output and designed audio response |
| Power | Li-ion cell, TP4056 charger, MT3608 converter, switch | Proposed portable power regulation and charging |

### Signal and communication paths

- **I2S input:** the microphone interface uses serial bit clock, word-select and digital data signals. The archived sketch configures a nominal 16 kHz receive interface.
- **I2C display:** the ESP32-S3 updates the OLED using a two-wire interface; the report sketch initializes the screen at address `0x3C`.
- **Wi-Fi and JSON:** the report firmware forms a JSON request containing a fixed input string and uses the historical Gemini endpoint to illustrate cloud communication.
- **GPIO:** the Wokwi simulation connects three LED outputs, an OLED and a slide switch, providing a reproducible platform for testing the interaction logic.
- **I2S output:** the physical design incorporates the MAX98357A and speaker as the intended response path; playback is not implemented in the provided sample firmware.

The full physical prototype photographs and simulation screenshots are preserved separately so that readers can distinguish real assembly from simulated operation.

## 4. Hardware components

| Component | Reported specification or interface | Role |
|---|---|---|
| ESP32-S3 N16R8 | 16 MB flash, 8 MB PSRAM variant; Wi-Fi, GPIO, I2C, I2S | Central controller |
| INMP441 | Digital MEMS microphone; 3.3 V I2S | Audio acquisition |
| SSD1306 OLED | 128 × 64; I2C | Assistant animation and status |
| MAX98357A | Digital I2S class-D amplifier | Intended speaker drive |
| Mini speaker | 4/8 Ω type, 3 W typical as specified in report | Intended audio output |
| Li-ion battery | 3.7 V nominal cell type | Portable energy source |
| TP4056 | Single-cell charging module | Rechargeable power design |
| MT3608 | DC–DC step-up module | Voltage regulation design |
| Slide switch | SPDT | Power or state control, depending on implementation |
| LEDs | Red, green, yellow indicators | State and device-control demonstration |
| Resistors | 220 Ω and 4.7 kΩ values in report | LED current limiting and proposed I2C pull-ups |
| Push buttons | Momentary switches | Intended volume control |

The values above reflect the report's component specifications, not independently measured performance. Refer to the [detailed hardware documentation](docs/HARDWARE.md) before interpreting the pin or power connections.

### Circuit design

The [original circuit drawing](images/report/original-circuit.png) is preserved in the detailed project report as academic design evidence. The report's conceptual schematic, the simplified Wokwi circuit and the supplied example firmware are not necessarily identical. The physical battery circuit and audio stages were not independently checked, so the drawing should not be used as an unverified wiring or charging guide.

## 5. Working principle

![Proposed voice assistant workflow from original report](images/report/assistant-flowchart.png)

*Original flowchart from section 3.6 of the report, representing the designed end-to-end workflow.*

| Stage | System behaviour |
|---|---|
| Power control | Slide switch enables or disables the assistant workflow. |
| Initialization | The controller initializes serial communication, the OLED and interfaces. |
| Idle | The OLED displays the assistant's sleeping state. |
| Activation | A wake command is modeled as a transition to listening. |
| Processing | Proposed input is processed and sent to a cloud response service. The archived sketch uses a fixed text prompt. |
| Response | The assistant presents a visual response or output confirmation; speech playback is the designed extension. |
| Device control | The simulated assistant turns on the corresponding LED when a supported command is received. |
| Recovery | The system returns to listening or is disabled using the switch. |

The software and hardware were approached as separate subsystems to make debugging easier. The report uses Wokwi to observe state transitions and display/LED behavior without requiring real-time microphone capture.

## 6. Implementation and testing

### Physical prototype

| Speaker-side view | Indicator and OLED-side view |
|---|---|
| ![Speaker and breadboard wiring](images/prototype/prototype-speaker-side.jpg) | ![Breadboard LEDs and display](images/prototype/prototype-led-side.jpg) |

[View the OLED close-up and all original hardware photos](docs/PROJECT_GALLERY.md).

### Simulation results (Wokwi)

The academic report records five main scenarios, supported by the original simulation screenshots:

| Test scenario | Observed result in the report | Evidence |
|---|---|---|
| System disabled | Assistant entered the OFF condition; report describes “System OFF” | [Power-off screenshot](images/wokwi/01-power-off.png) |
| Assistant initialization | Sleeping/idle expression on the OLED | [Idle screenshot](images/wokwi/02-idle-sleeping.png) |
| Listening | OLED displayed the listening animation | [Listening screenshot](images/wokwi/03-listening.png) |
| Greeting | OLED showed “Hello!” with response animation | [Greeting screenshot](images/wokwi/04-greeting.png) |
| LED1 control | LED1 illuminated and OLED indicated confirmation | [LED1 screenshot](images/wokwi/05-led1-on.png) |

| Listening mode | LED1 command output |
|---|---|
| ![Wokwi listening state](images/wokwi/03-listening.png) | ![Wokwi LED1 output](images/wokwi/05-led1-on.png) |

These observations demonstrate the OLED interface, state progression, simulated activation and GPIO output. See the [test results and limitations](docs/TESTING.md) for the distinction between original report evidence and the separately tested local model.

## 7. Software implementation

### Archived academic sketch

[firmware/ReportExample/ReportExample.ino](firmware/ReportExample/ReportExample.ino) preserves the sketch printed in section 3.3 of the original report, with an archival header. It includes:

- ESP32 Wi-Fi, HTTPClient and ArduinoJson initialization
- SSD1306 OLED and I2C setup
- I2S microphone input configuration
- Status LED control
- JSON construction using a fixed text prompt, `Hello Gemini`
- Serial response output and OLED state messages

It is **not** the complete physical voice-processing firmware. The sample does not read the microphone audio buffer, transmit recorded speech, implement speaker playback or include the full Wokwi command logic. A complete original hardware sketch was not supplied. The archived endpoint and driver compatibility have not been revalidated.

### Runnable offline workflow model

The repository also contains a lightweight C++ companion added after the academic project. It models the documented assistant states and LED command logic for demonstration without cloud credentials or hardware. It is not the original Wokwi firmware.

```bash
make test
make demo
```

Requirements: a C++11 compiler and Make. Five actual host test groups passed:

1. Power gating and reset
2. Wake/listening state
3. Greeting response
4. LED commands and invalid inputs
5. Response completion and safe reset

The complete [firmware notes](docs/FIRMWARE.md) explain the historical Arduino setup, architecture boundaries and next integration steps.

### Reproducible companion-model output

The separately added C++ state model also runs automatically in GitHub Actions. Its actual local output is preserved in [the example transcript](docs/demo/state-demo.txt):

```text
System OFF | LEDs: 000
Sleeping | LEDs: 000
Listening | LEDs: 000
Hello! | LEDs: 000
LED1 ON | LEDs: 100
Listening | LEDs: 100
System OFF | LEDs: 000
```

This is a model of the reported interaction states, not a live ESP32 flash, speech-to-text, Wokwi rerun or Gemini test. The actual academic project photos and historical evidence remain the primary project record.

## 8. Practical applications and future scope

The prototype explores embedded human–machine interaction for low-voltage IoT demonstrations, smart-home test interfaces, educational assistants and accessibility research.

Future improvements include validated speech acquisition and playback, supported secure cloud requests, offline wake-word detection, network failure recovery, robust audio timing, battery/power measurements and enclosure design. Recognition accuracy, real-time response latency, battery life and physical audio playback require dedicated testing before real-world use.

## 9. Repository structure

```text
firmware/ReportExample/    Original report Arduino sketch
simulation/                Separate local workflow model and demo
tests/                     Companion model verification
images/prototype/          Supplied physical prototype photographs
images/wokwi/              Original academic simulation screenshots
images/report/             Report circuit, block and flow diagrams
docs/PROJECT_REPORT.md     Detailed report-based engineering overview
docs/HARDWARE.md           Component specifications and interface notes
docs/FIRMWARE.md           Archived firmware and implementation scope
docs/TESTING.md            Documented and independently tested outcomes
docs/PROJECT_GALLERY.md    Photo and simulation evidence gallery
Makefile                   Local test and demo targets
```

## Acknowledgements and provenance

Third-year group mini-project, Department of ECE, KITS Ramtek, academic year 2025–2026. Prepared from the project team's report and genuine prototype photographs; credit belongs to the group. The original full report contains student identifiers and administrative paperwork and has not been posted publicly. Historical material has no stated public reuse license.

The report's physical assembly is shown in photos; verified original results are Wokwi simulations. The later C++ companion has been tested locally. No live voice recognition, cloud response accuracy or physical playback claims are made beyond the supplied evidence.
