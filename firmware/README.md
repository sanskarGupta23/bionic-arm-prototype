# Firmware

The joystick-control Arduino sketch recovered from the faculty-checked Project Exhibition I report (`docs/reports/BIONIC_ARM-REPORT.docx`, Appendix) is archived here:

- [`bionic_arm_joystick.ino`](./bionic_arm_joystick.ino) — Arduino Uno + PCA9685 (`Adafruit_PWMServoDriver`, 50 Hz) reading two dual-axis analog joysticks (`A0`–`A3`) with deadzone (`20`) and reverse-mapping support.

## Channel-Mapping Note

- The sketch in the report defines `SERVO1`–`SERVO4` on PCA9685 channels **`4`, `5`, `6`, and `7`**.
- The archived Fritzing wiring diagram (`docs/assets/wiring-diagram.png`) depicts servos on channels **`0`–`3`**.
- Verify exact channel-to-joint wiring and use a **dedicated regulated external 5 V/6 V servo supply** (common `GND` with Arduino Uno) before powering physical servos.
