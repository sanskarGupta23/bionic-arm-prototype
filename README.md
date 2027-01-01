<a id="top"></a>

<div align="center">

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="./docs/assets/hero-dark.svg">
  <source media="(prefers-color-scheme: light)" srcset="./docs/assets/hero-light.svg">
  <img alt="Bionic Arm Prototype — Archived Hardware Project using Arduino Uno, PCA9685 16-channel PWM driver, and 4 servos. Firmware not archived." src="./docs/assets/hero-dark.svg" width="100%">
</picture>

<br/>

<sub>**ARCHIVED HARDWARE PROTOTYPE** &nbsp;·&nbsp; **ARDUINO UNO** &nbsp;·&nbsp; **PCA9685 16-CHANNEL PWM DRIVER** &nbsp;·&nbsp; **FIRMWARE NOT ARCHIVED**</sub>

<br/><br/>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="./docs/assets/status-panel-dark.svg">
  <source media="(prefers-color-scheme: light)" srcset="./docs/assets/status-panel-light.svg">
  <img alt="Project Status: Hardware prototype documented; Firmware not archived; CAD files unavailable; Performance testing not documented; Electrical design requires review (PCA9685 V+ to Arduino VIN)." src="./docs/assets/status-panel-dark.svg" width="100%">
</picture>

</div>

> [!NOTE]
> **Archive Notice:** This repository preserves documentation and recovered firmware from an early college hardware prototype (Project Exhibition I, Dec 2024, supervised by Dr. Anurag Tiwari). It is **not** a production-ready robotics system. The faculty-checked report is archived at [`docs/reports/BIONIC_ARM-REPORT.docx`](./docs/reports/BIONIC_ARM-REPORT.docx), and the joystick-control Arduino sketch recovered from its Appendix is at [`firmware/bionic_arm_joystick.ino`](./firmware/bionic_arm_joystick.ino).

<details>
  <summary><sub>Accessible status summary (text)</sub></summary>

- **Hardware prototype:** Documented — physical cardboard prototype photo, diagrams, and faculty-checked report archived.
- **Firmware:** Archived — [`firmware/bionic_arm_joystick.ino`](./firmware/bionic_arm_joystick.ino) recovered from the Project Exhibition I report Appendix (uses channels `4–7`; verify against wiring diagram channels `0–3`).
- **CAD:** Unavailable — no `.f3d`, `.stl`, or `.step` files are included.
- **Performance testing:** Not documented — no payload, accuracy, repeatability, or endurance logs exist.
- **Electrical design:** Requires review — archived wiring connects `PCA9685 V+` to `Arduino Uno VIN`.

</details>

---

## `01` &nbsp; Prototype Photograph

<div align="center">

<img alt="Cardboard-built Bionic Arm prototype mounted on a box base with two analog thumbstick joysticks, micro servo wiring, and a USB cable" src="./docs/assets/prototype.png" width="460">

<sub>*Physical cardboard prototype photographed with dual analog thumbstick modules, visible servo wiring, and USB cable.*<br/>*Cropped to emphasize the actual hardware; original photograph preserved unchanged.*</sub>

</div>

<br/>

| Evidenced by Archive | Not Evidenced by Archive |
|---|---|
| Cardboard structural arm mounted on a box base | 3D-printed or load-rated chassis / CAD model |
| Micro servo(s) and orange jumper leads attached to arm | Exact servo model numbers, torque, or operating voltage |
| Dual analog thumbstick modules on the base | Verified joystick-to-joint mapping or smooth motion |
| USB cable exiting the base enclosure | Quantitative payload, accuracy, or endurance tests |

---

## `02` &nbsp; Technical Gallery

### System Block Diagram

<p align="center">
  <img alt="Redrawn Bionic Arm system block diagram showing Power Supply, Arduino Uno, Joystick 1 (A0/A1), Joystick 2 (A2/A3), PCA9685 Servo Driver over I2C, Servos 1 through 4, and the Actuators block from the original diagram" src="./docs/assets/block-diagram.svg" width="100%">
</p>

<sub>*Clean SVG redraw of the archived block diagram with `"Aruino Uno"` corrected to `"Arduino Uno"`. The dashed `Actuators` block reflects the original sketch; no non-servo actuators appear in the wiring diagram.*</sub>

### Wiring Diagram (Original Connections Preserved)

<p align="center">
  <img alt="Archived Fritzing wiring diagram connecting Arduino Uno, PCA9685 16-channel PWM driver, 4 servo motors on channels 0 to 3, 2 analog joysticks on A0 to A3, a breadboard, and a power-rail indicator LED with series resistor" src="./docs/assets/wiring-diagram.png" width="100%">
</p>

<sub>*Exported from the archived Fritzing diagram with all plotted connections left unchanged. See the electrical power-supply warning below before replicating.*</sub>

> [!WARNING]
> **Electrical Power-Supply Caveat (Requires Review Before Replication):**
> In the archived Fritzing diagram, the cyan wire connects **PCA9685 `V+`** directly to **Arduino Uno `VIN`**. Do **not** replicate this power path without electrical review:
> - Powering four servos from the Arduino Uno `VIN` pin is **not** a reliable high-current servo rail (and provides no regulated 5 V/6 V servo supply when running from USB alone).
> - Stall currents from multiple servos can cause voltage sag, controller resets, or hardware damage.
> - Use a **dedicated, regulated external 5 V or 6 V power supply** rated for the combined servo stall current on the PCA9685 `V+` terminal block, sharing a **common ground** with the Arduino Uno.

---

## `03` &nbsp; Hardware Specification &amp; Pin Map

Traced directly from [`docs/assets/wiring-diagram.png`](./docs/assets/wiring-diagram.png). Unrecorded specifications (exact servo models, channel-to-joint mapping, LED resistor value) are intentionally left blank rather than guessed.

| Component | Qty | Archived Pin / Bus Mapping | Status / Notes |
|---|---|---|---|
| **Arduino Uno** | 1 | `I2C` (`SDA`, `SCL`) · `A0–A3` · `5V`, `GND`, `VIN` | Controller; USB cable visible in prototype photo. |
| **PCA9685 16-ch PWM Driver** | 1 | `SCL`→`SCL`, `SDA`→`SDA`, `VCC`→`5V`, `GND`→`GND`, `V+`→`VIN` *(flagged)*, `OE` open | Generates PWM on channels `0–3`. |
| **Servo Motors** | 4 | PCA9685 channels `0`, `1`, `2`, `3` | Channel-to-joint mapping &amp; ratings not documented. |
| **Joystick 1 (left)** | 1 | `VRX`→`A0`, `VRY`→`A1`, `+5V`→`5V`, `GND`→`GND`, `SW` open | Axis behavior unverified without firmware. |
| **Joystick 2 (right)** | 1 | `VRY`→`A2`, `VRX`→`A3`, `+5V`→`5V`, `GND`→`GND`, `SW` open | Axis behavior unverified without firmware. |
| **Blue LED + Resistor** | 1 ea | Across breadboard `5V` and `GND` rails | Power-rail indicator only (not GPIO-driven); resistor value unverified. |
| **Breadboard** | 1 | Power rails | Distributes `5V` and `GND` from Uno. |

Full pin tables and design caveats: [`docs/architecture.md`](./docs/architecture.md).

---

## `04` &nbsp; Two-Link Forward Kinematics

Conceptual planar model referenced in the original October 2024 progress presentation for estimating end-effector position in the arm plane:

$$x = L_1 \cos(\theta_1) + L_2 \cos(\theta_1 + \theta_2)$$

$$y = L_1 \sin(\theta_1) + L_2 \sin(\theta_1 + \theta_2)$$

| Symbol | Meaning | Archived Value |
|---|---|---|
| $L_1, L_2$ | Lengths of the first and second arm links | Not recorded |
| $\theta_1, \theta_2$ | Joint angles measured in the arm plane | Not recorded |
| $(x, y)$ | Planar end-effector coordinates | Conceptual only |

<sub>*No physical link lengths, inverse-kinematics solver, trajectory planner, or implemented control loop are archived in this repository.*</sub>

---

## `05` &nbsp; Limitations &amp; Notes

- **Firmware channel check:** See [`firmware/README.md`](./firmware/README.md). The recovered sketch (`firmware/bionic_arm_joystick.ino`) uses PCA9685 channels `4–7`, whereas the archived wiring diagram shows channels `0–3`.
- **CAD &amp; Fritzing sources unavailable:** Only exported diagram images exist (`.f3d`, `.stl`, `.step`, and `.fzz` files are missing).
- **Electrical design requires review:** `PCA9685 V+` → `Arduino Uno VIN` must be replaced with a dedicated regulated external servo supply sharing common `GND`.
- **Unverified quantitative performance:** Positioning accuracy, torque limits, and endurance logs are not documented here.
- **Incomplete BOM details:** Exact servo part numbers, voltage/current ratings, LED series resistor value, and external power-supply rating are omitted from the archive.

---

## `06` &nbsp; Repository Layout &amp; References

```text
bionic-arm-prototype/
├── README.md
├── .gitignore
├── docs/
│   ├── architecture.md
│   ├── reports/
│   │   └── BIONIC_ARM-REPORT.docx
│   └── assets/
│       ├── hero-dark.svg / hero-light.svg
│       ├── status-panel-dark.svg / status-panel-light.svg
│       ├── footer-dark.svg / footer-light.svg
│       ├── block-diagram.svg
│       ├── wiring-diagram.png
│       └── prototype.png
└── firmware/
    ├── README.md
    └── bionic_arm_joystick.ino
```

- **Contributors (college prototype archive, October 2024):** Irwin Borges, Sanskar Gupta, Millan Aggarwal.
- **Literature citation (from original presentation):** H. Kareemullah, *"Robotic Arm"*, *Computers &amp; Electrical Engineering*, Vol. 105, January 2023, 108539 — [ScienceDirect](https://www.sciencedirect.com/science/article/pii/S0045790622007546).

<br/>

<div align="center">

<a href="#top">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="./docs/assets/footer-dark.svg">
    <source media="(prefers-color-scheme: light)" srcset="./docs/assets/footer-light.svg">
    <img alt="sanskarGupta23/bionic-arm-prototype — Archived Hardware Prototype — Back to top" src="./docs/assets/footer-dark.svg" width="100%">
  </picture>
</a>

<sub>[Repository](https://github.com/sanskarGupta23/bionic-arm-prototype) &nbsp;·&nbsp; [Architecture Notes](./docs/architecture.md) &nbsp;·&nbsp; [Firmware Status](./firmware/README.md) &nbsp;·&nbsp; Classification: **Archived Hardware Prototype**</sub>

</div>
