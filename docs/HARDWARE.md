# Hardware and interfaces

The original mini-project report describes an ESP32-S3 N16R8 development board, an INMP441 digital microphone, SSD1306 128×64 OLED, MAX98357A audio amplifier, speaker, status LEDs, switches and a rechargeable power subsystem. The supplied photographs show the assembled breadboard prototype with modules and interconnections.

## Complete bill of materials from the report

| Component | Reported role / type |
|---|---|
| ESP32-S3 N16R8 module | Wi-Fi microcontroller development board |
| INMP441 microphone | 3.3 V digital I2S microphone |
| SSD1306 OLED | 128×64, I2C |
| MAX98357A amplifier | I2S digital class-D audio stage |
| Speaker | Small 4/8 Ω, 3 W typical per report |
| Rechargeable Li-ion cell | 3.7 V nominal type |
| TP4056 module | Single-cell charging stage |
| MT3608 module | Step-up voltage conversion design |
| SPDT slide switch | Manual activation/power control |
| Three indicator LEDs | State and output demonstration |
| 220 Ω / 4.7 kΩ resistors | Current limiting and proposed pull-up components |
| Momentary push buttons | Proposed volume control |
| Breadboard and jumper wires | Prototype assembly |

The values are the report's design specifications, not measurements of the assembled board. The [historical circuit drawing and block diagram](PROJECT_REPORT.md#46-original-circuit-drawing) are for project documentation only.

## Interfaces recorded in the report

| Subsystem | Interface | Purpose |
|---|---|---|
| INMP441 | I2S receive | Digital audio input design |
| SSD1306 OLED | I2C | Display status and expression states |
| MAX98357A | I2S transmit | Designed speech playback |
| LEDs | GPIO outputs | State feedback and device-control demonstration |
| Slide switch and push buttons | GPIO / power control as designed | State and volume inputs |
| Gemini API | Wi-Fi, HTTPS JSON request | Cloud response architecture |

### Pin definitions in the supplied Arduino example

These are the exact definitions in report section 3.3, not a verified final physical pinout.

| Function | Sample definition |
|---|---|
| INMP441 BCLK / SCK | GPIO 4 |
| INMP441 WS / LRCLK | GPIO 5 |
| INMP441 data input | GPIO 6 |
| OLED SDA | GPIO 8 |
| OLED SCL | GPIO 9 |
| OLED address | 0x3C |
| Status LED | GPIO 2 |
| Audio sample rate configured in code | 16 kHz |
| I2S DMA buffer length constant | 1024 |

The Wokwi demonstration screenshots show a different, simplified circuit with a slide switch, OLED and three LEDs. They do not show a live microphone/speaker path. Do not combine the sample sketch pinout and simulation circuit without checking the actual firmware and board connections.

### Power and audio precautions

The report describes a Li-ion cell with a TP4056 charging module and MT3608 boost stage. Battery protection, charge/load sharing, output voltage, current capacity, logic-level compatibility and the final audio wiring were not independently checked; this is not an assembly guide. When reviewing or testing an academic prototype, use a suitable regulated low-voltage supply and follow the exact component manufacturer instructions. Do not connect a higher voltage to 3.3 V GPIO or a speaker terminal to ground without verifying the amplifier topology. Physical battery/charging and speaker tests require a supervised hardware check.

[View the original prototype photographs](PROJECT_GALLERY.md).
