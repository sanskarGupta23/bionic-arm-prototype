# Bionic Arm Prototype

![Status](https://img.shields.io/badge/Status-Archived%20Hardware%20Prototype-d97706?style=flat-square)
![Controller](https://img.shields.io/badge/Controller-Arduino%20Uno-0e7490?style=flat-square)
![Driver](https://img.shields.io/badge/PWM%20Driver-PCA9685%20(16--ch)-334155?style=flat-square)
![Firmware](https://img.shields.io/badge/Firmware-Not%20Archived-64748b?style=flat-square)

> **Archive Notice:** This repository preserves documentation and visual artifacts from an early college hardware prototype (non-CV Project Exhibition 1, October 2024). It is **not** a completed, tested, or production-ready robotics system. No Arduino firmware (`.ino`), CAD files, or quantitative test logs are currently archived here.

---

## Overview

The **Bionic Arm Prototype** explored a low-cost, joystick-driven multi-servo arm built with cardboard structural segments, an **Arduino Uno**, a **PCA9685 16-channel PWM servo driver**, **four servo motors**, and **two dual-axis analog thumbstick joysticks**.

This repository intentionally separates **intended design** from **evidenced artifacts**:

| Area | Status | What Available Evidence Shows |
|---|---|---|
| Structural prototype | **Photographed** | Cardboard arm segments with micro servo(s) mounted on a cardboard/box base with two thumbstick joysticks and a USB cable. |
| System block diagram | **Archived (redrawn SVG)** | High-level design redrawn from the original diagram with the `Aruino Uno` label corrected to `Arduino Uno`. |
| Wiring diagram | **Archived (Fritzing PNG)** | Preserves original plotted connections; contains a power-rail design (`PCA9685 V+` → `Arduino VIN`) requiring electrical review before replication. |
| Joystick control / motion | **Not verified** | Original `.ino` firmware is missing from the archive; joystick mapping, servo sweeps, trajectory planning, and repeatability cannot be verified. |
| CAD / 3D-printed structure | **Not archived** | No `.f3d`, `.stl`, or `.step` files are included; the photographed build uses cardboard. |
| Quantitative performance | **Not measured** | No payload, accuracy, range-of-motion, power-draw, or endurance logs exist. |

---

## Prototype Photograph

<p align="center">
  <img alt="Cardboard-built Bionic Arm prototype mounted on a box base with two analog thumbstick joysticks, micro servo wiring, and a USB cable" src="./docs/assets/prototype.png" width="460">
</p>

*Physical cardboard prototype photographed with dual thumbstick joystick modules and visible servo wiring (cropped to focus on the hardware; original photo preserved unchanged).*

---

## System Block Diagram

<p align="center">
  <img alt="Redrawn Bionic Arm system block diagram showing Power Supply, Arduino Uno, Joystick 1 (A0/A1), Joystick 2 (A2/A3), PCA9685 Servo Driver over I2C, Servos 1 through 4, and the Actuators block from the original diagram" src="./docs/assets/block-diagram.svg" width="100%">
</p>

*Clean SVG redraw of the archived block diagram with `"Aruino Uno"` corrected to `"Arduino Uno"`. The dashed `Actuators` block is retained from the original sketch for fidelity; no non-servo actuators appear in the wiring diagram.*

---

## Wiring Diagram

<p align="center">
  <img alt="Archived Fritzing wiring diagram connecting Arduino Uno, PCA9685 16-channel PWM driver, 4 servo motors on channels 0 to 3, 2 analog joysticks on A0 to A3, a breadboard, and a power-rail indicator LED with series resistor" src="./docs/assets/wiring-diagram.png" width="100%">
</p>

> [!WARNING]
> **Electrical Power-Supply Caveat (Requires Review Before Replication):**
> In the archived Fritzing diagram, the cyan wire connects **PCA9685 `V+`** directly to **Arduino Uno `VIN`**. Do **not** replicate this power path without electrical review:
> - Powering four servos from the Arduino Uno `VIN` pin is **not** a reliable high-current servo rail (and provides no regulated 5 V/6 V servo supply when running from USB alone).
> - Stall currents from multiple servos can cause voltage sag, controller resets, or hardware damage.
> - Use a **dedicated, regulated external 5 V or 6 V power supply** rated for the combined servo stall current on the PCA9685 `V+` terminal block, sharing a **common ground** with the Arduino Uno.

---

## Hardware Components & Archived Pin Mapping

Traced directly from [`docs/assets/wiring-diagram.png`](./docs/assets/wiring-diagram.png). Joint assignments for individual servo channels and exact resistor value are **not documented** in the archived materials.

| Component | Qty | Interface / Pins (from Wiring Diagram) | Notes |
|---|---|---|---|
| Arduino Uno | 1 | `I2C` (`SDA`, `SCL`), `A0–A3`, `5V`, `GND`, `VIN` | Controller board; USB cable visible in prototype photo. |
| PCA9685 16-channel 12-bit PWM driver | 1 | `SCL` → Uno `SCL`, `SDA` → Uno `SDA`, `VCC` → `5V` rail, `GND` → `GND` rail, `V+` → Uno `VIN` *(flagged)*, `OE` unconnected | Drives servo PWM channels `0–3`. |
| Servo motors | 4 | PCA9685 channels `0`, `1`, `2`, `3` | Channel-to-joint mapping not recorded. |
| Analog thumbstick joystick 1 (left) | 1 | `VRX` → `A0`, `VRY` → `A1`, `+5V` → `5V` rail, `GND` → `GND` rail, `SW` unconnected | Axis mapping unverified without firmware. |
| Analog thumbstick joystick 2 (right) | 1 | `VRY` → `A2`, `VRX` → `A3`, `+5V` → `5V` rail, `GND` → `GND` rail, `SW` unconnected | Axis mapping unverified without firmware. |
| Blue LED + series resistor | 1 each | Across breadboard `5V` and `GND` rails | Power-rail indicator only (not wired to a digital GPIO); resistor value unverified. |
| Solderless breadboard | 1 | Power distribution rails | Distributes `5V` and `GND` from Uno to driver, joysticks, and LED. |

See [`docs/architecture.md`](./docs/architecture.md) for a fuller breakdown of the archived design versus unverified elements.

---

## Kinematics Reference (From Presentation)

The original progress presentation referenced a standard two-link planar forward-kinematics model to describe end-effector position in the arm plane:

$$x = L_1 \cos(\theta_1) + L_2 \cos(\theta_1 + \theta_2)$$

$$y = L_1 \sin(\theta_1) + L_2 \sin(\theta_1 + \theta_2)$$

where $L_1$ and $L_2$ are the lengths of the two arm segments and $\theta_1, \theta_2$ are the corresponding joint angles.

*These equations were presented as conceptual background only; no link lengths, measured joint angles, inverse-kinematics solver, or implemented control code are archived in this repository.*

---

## Limitations & Missing Source Files

- **No firmware archived:** See [`firmware/README.md`](./firmware/README.md). No `.ino` or C++ source code is present.
- **No CAD or Fritzing source files:** Only exported diagram images are available (`.f3d`, `.stl`, `.step`, and `.fzz` files are missing).
- **Power-rail design unreviewed:** PCA9685 `V+` wired to Arduino Uno `VIN` in the archived Fritzing image must be redesigned before powering servos safely.
- **No test data or demonstration video:** Motion smoothness, torque limits, positioning accuracy, and joystick responsiveness have not been verified here.
- **No exact BOM specs:** Exact servo models (torque/voltage ratings), resistor value, and power-supply rating are not documented in the archived files.

---

## Repository Structure

```text
bionic-arm-prototype/
├── README.md
├── .gitignore
├── docs/
│   ├── architecture.md          # Detailed component notes, pin table & caveats
│   └── assets/
│       ├── block-diagram.svg    # Redrawn SVG ("Arduino Uno" spelling fixed)
│       ├── wiring-diagram.png   # Original Fritzing layout + electrical review note
│       └── prototype.png        # Cropped cardboard prototype photograph
└── firmware/
    └── README.md                # Placeholder noting missing Arduino sketch
```

---

## References & Attribution

- **Project contributors (college prototype archive, October 2024):** Irwin Borges, Sanskar Gupta, Millan Aggarwal.
- **Literature reference cited in original presentation:** H. Kareemullah, *"Robotic Arm"*, *Computers & Electrical Engineering*, Vol. 105, January 2023, 108539 — [ScienceDirect](https://www.sciencedirect.com/science/article/pii/S0045790622007546).
