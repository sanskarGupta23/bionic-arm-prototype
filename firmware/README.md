# Firmware

No Arduino sketch (`.ino`) or C++ source code is currently archived in this repository.

## Why This Folder Is Empty

When this prototype archive was organized, only the visual documentation (`Block Diagram.png`, `Circuit Diagram .png`, and `Prototype.png`) was available. Rather than inventing placeholder code and presenting it as the original implementation, this directory intentionally remains empty.

## Expected Scope (If Recovered Later)

Based solely on the archived wiring diagram, the original sketch would have needed to:

- Communicate with the **PCA9685** over I2C (`SDA`, `SCL`) to command PWM channels `0–3`.
- Read analog values from **Joystick 1** (`A0`, `A1`) and **Joystick 2** (`A2`, `A3`).

If the original `.ino` sketch is recovered from a backup later, it should be placed here alongside the exact Arduino library versions and servo channel-to-joint mapping verified on the hardware.
