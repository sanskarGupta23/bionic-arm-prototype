# Architecture Notes — Bionic Arm Prototype

This document records **only what can be verified from the archived visual artifacts** (`Block Diagram.png`, `Circuit Diagram .png`, and `Prototype.png`). Any missing specifications or unverified behaviors are marked explicitly.

## 1. Intended Control Flow

From the redrawn [block diagram](./assets/block-diagram.svg):

1. **User Input:** Two dual-axis analog thumbstick modules (`Joystick 1`, `Joystick 2`) feed analog voltages into the **Arduino Uno**.
2. **Controller:** The **Arduino Uno** was intended to read those analog inputs and command servo positions over `I2C` (`SDA` / `SCL`).
3. **PWM Expansion:** A **PCA9685 16-channel 12-bit PWM driver** generates PWM signals on channels `0–3`.
4. **Actuation:** Four servo motors (`Servo 1–4`) drive the arm joints.

*Note:* The original block diagram also showed an `Actuators` block attached directly to the controller. It is preserved as a dashed box in `block-diagram.svg` because no separate non-servo actuators appear in the wiring diagram or prototype photo.

## 2. Verified Pin Connections (from `wiring-diagram.png`)

### Arduino Uno R3 ↔ PCA9685

| Arduino Uno Pin | Wire Color | PCA9685 Pin | Purpose |
|---|---|---|---|
| `SCL` (above `AREF`) | Green | `SCL` | I2C clock |
| `SDA` (above `AREF`) | Yellow | `SDA` | I2C data |
| `5V` (via breadboard `+` rail) | Red | `VCC` | Logic supply |
| `GND` (via breadboard `-` rail) | Black | `GND` | Common ground |
| `VIN` | Cyan | `V+` | **Flagged — requires electrical review** |
| — | — | `OE` | Unconnected |

### PCA9685 ↔ Servos

| PCA9685 Header | Connected Component | Joint Assignment |
|---|---|---|
| Channel `0` (`PWM`, `V+`, `GND`) | Servo 1 | Not documented |
| Channel `1` (`PWM`, `V+`, `GND`) | Servo 2 | Not documented |
| Channel `2` (`PWM`, `V+`, `GND`) | Servo 3 | Not documented |
| Channel `3` (`PWM`, `V+`, `GND`) | Servo 4 | Not documented |

### Arduino Uno R3 ↔ Analog Joysticks

| Joystick | Pin | Wire Color | Destination |
|---|---|---|---|
| Joystick 1 (left) | `VRX` | Green | `A0` |
| Joystick 1 (left) | `VRY` | Green | `A1` |
| Joystick 1 (left) | `+5V` | Red | Breadboard `+` (`5V`) rail |
| Joystick 1 (left) | `GND` | Yellow | Breadboard `-` (`GND`) rail |
| Joystick 1 (left) | `SW` | — | Unconnected |
| Joystick 2 (right) | `VRY` | Black | `A2` |
| Joystick 2 (right) | `VRX` | Black | `A3` |
| Joystick 2 (right) | `+5V` | Red | Breadboard `+` (`5V`) rail |
| Joystick 2 (right) | `GND` | Yellow | Breadboard `-` (`GND`) rail |
| Joystick 2 (right) | `SW` | — | Unconnected |

### Power-Rail Indicator

- One blue LED with a series resistor is wired directly across the breadboard `5V` (red) and `GND` (black) rails.
- It acts only as a power-present indicator; it is **not** connected to any digital I/O pin.
- Exact resistance value is **not** labeled in the archived diagram and should be verified against the chosen LED forward voltage/current before replication.

## 3. Electrical Review Item — Servo Power (`PCA9685 V+`)

In the archived Fritzing image, the cyan wire connects **PCA9685 `V+`** to **Arduino Uno `VIN`**. Before building or powering this circuit:

1. **Disconnect `V+` from Arduino `VIN`.**
2. Supply the PCA9685 `V+` screw terminal from a **dedicated regulated external 5 V or 6 V DC supply** sized for the worst-case stall current of all four servos combined (for example, check the exact servo datasheets — stall current varies widely between micro and standard servos).
3. Keep **logic `VCC` at 5 V** from the Arduino Uno and ensure **GND is shared** between the external supply, PCA9685, and Arduino Uno.

## 4. What Is *Not* Proven by the Archive

- Exact servo model numbers, torque ratings, or operating voltage.
- Which physical joint corresponds to channels `0`, `1`, `2`, and `3`.
- Whether joystick deadbands, angle clamping, smoothing, or trajectory planning were implemented.
- Whether the mechanical cardboard linkages were tested under load.
