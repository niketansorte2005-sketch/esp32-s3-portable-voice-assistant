# Testing and verification

## Original academic report (April 2026)

Chapter 4, sections 4.2–4.3, lists five Wokwi simulation scenarios. Chapter 5 explicitly states that real-time voice input was not physically tested at the time of the report.

| Scenario | Documented result | Evidence |
|---|---|---|
| Power-disabled state | System off; report describes a “System OFF” message | [Fig. 4.1](../images/wokwi/01-power-off.png) (the supplied screenshot does not visibly show the text) |
| Switch ON / idle | Sleeping OLED animation | [Fig. 4.2](../images/wokwi/02-idle-sleeping.png) |
| Listening | Listening OLED animation | [Fig. 4.3](../images/wokwi/03-listening.png) |
| Greeting | “Hello!” OLED response | [Fig. 4.4](../images/wokwi/04-greeting.png) |
| LED1 command | LED activated and confirmation on OLED | [Fig. 4.5](../images/wokwi/05-led1-on.png) |

The report also describes commands for LED2 and LED3. No separate screenshots or logs for those two outputs are supplied. Measurements for latency, battery life, speech recognition accuracy, wireless performance or physical audio playback are not established by the report or supplied photos.

## Repository companion (December 30, 2026)

The separate host C++ state model was added to provide a reproducible engineering demo for this repository. It is not the original firmware or a Wokwi rerun. It has no microphone, network or actual device-control access.

Commands run from the repository root:

```bash
make test
make demo
```

Five host test groups passed: power gating and reset; wake/listening; greeting; LED command handling and invalid input; response recovery. The demo emitted the expected state sequence from OFF → SLEEPING → LISTENING → HELLO → LED1 ON → LISTENING → OFF. These are actual tests of the companion model only.

## Verification boundaries

- Original report: historical Wokwi observations.
- User-supplied images: assembled prototype.
- Repository test run: local C++ state model.
- Not independently verified: ESP32 board firmware compile/flash, microphone capture, live Gemini API, speaker playback and physical performance.

This distinction is retained for an accurate project discussion with technical reviewers.
