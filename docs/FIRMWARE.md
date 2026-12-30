# Firmware notes

The archived sketch is transcribed from section 3.3 of the 2025–26 mini-project report. The source itself contains placeholders for the Wi-Fi name, password and Gemini API key.

## What the sample does

- Initializes serial at 115200 baud, a status LED and an SSD1306 OLED at address 0x3C.
- Calls Wi-Fi connection and configures the ESP32 I2S receive interface.
- Cycles through display states and constructs a JSON `generateContent` text request for the literal string `Hello Gemini`.
- Prints the raw HTTP response to serial output.

## What is not in the sample

The sample allocates an audio buffer but does not call I2S audio-read routines; it does not transmit recorded audio, parse the text response for speech synthesis, configure I2S audio output or implement the full switch/LED command logic shown in the report simulation. The original Wokwi sketch and complete physical firmware were not included in the uploaded report.

## Historical Arduino context

The report uses the Arduino IDE, ESP32 board support, ArduinoJson, Adafruit SSD1306 (and display library dependencies), Wire, WiFi, HTTPClient and the ESP32 legacy I2S driver. Board/core and library versions are not recorded. The Gemini model endpoint is retained exactly as a historical reference and may no longer be available. A current implementation would require supported API/model and TLS configuration, input/audio handling, error handling, credential isolation and testing.

Never place real Wi-Fi secrets or API keys in public source. Actual voice recordings may be sensitive; get permission before sending someone's audio to a cloud service. The example is not intended to be flashed as a complete, production-ready assistant. Use the local [workflow model](../simulation/) to explore the documented states without credentials.

The repository was prepared from the report and photos after the course; the archived sketch was not independently compiled or run against a live Gemini service.
