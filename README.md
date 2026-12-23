# Bluetooth Combat Robot

High-power Bluetooth battle bot with two BTS7960 drive channels and an ESC-driven brushless weapon.

**Category:** Robotics · **Board:** Arduino Uno

## Overview

A combat robot chassis driven by two BTS7960 H-bridges, with a brushless weapon motor controlled through a standard ESC. Commands arrive over an HC-05 serial link.

## Features

- Differential drive with diagonal moves
- Ten speed levels
- Separate weapon start/stop commands

## Components

| Qty | Component |
|----:|-----------|
| 1 | Arduino Uno |
| 1 | HC-05 Bluetooth module |
| 2 | BTS7960 43 A motor driver |
| 2 | High-torque DC gear motors |
| 1 | Brushless motor + ESC (weapon) |
| 1 | LiPo battery sized for the motors |
| 1 | Main power switch |

## Circuit

![Combat robot wiring](docs/circuit.svg)

| Module | Module pin | Arduino Uno pin |
|---|---|---|
| BTS7960 (right) | L_EN | D8 |
| BTS7960 (right) | R_EN | D12 |
| BTS7960 (right) | LPWM | D10 |
| BTS7960 (right) | RPWM | D11 |
| BTS7960 (left) | L_EN | D3 |
| BTS7960 (left) | R_EN | D4 |
| BTS7960 (left) | LPWM | D5 |
| BTS7960 (left) | RPWM | D6 |
| Weapon ESC | Signal | D9 |
| Weapon ESC | Signal GND | GND |
| HC-05 Bluetooth | VCC | 5V |
| HC-05 Bluetooth | GND | GND |
| HC-05 Bluetooth | TXD | D0 (RX) |
| HC-05 Bluetooth | RXD (via 1k/2k divider) | D1 (TX) |

> **Power:** Motors and ESC run from the LiPo; logic from a 5 V BEC; common GND.

## Software setup

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Select **Tools → Board → Arduino Uno** (a Nano works with the same pin numbers).

### Libraries

- Servo (built in)

## Build and upload

1. Clone or download this repository.
2. Open `combat_robot/combat_robot.ino` in the Arduino IDE.
3. Install the libraries listed above with **Library Manager**.
4. **Disconnect the HC-05 TXD wire** while uploading.
5. Select the board and port, then click **Upload**.

## Usage

Connect from a Bluetooth controller app at 9600 baud.

| Command | Action |
|---|---|
| `F` / `B` | Forward / backward |
| `L` / `R` | Turn left / right |
| `G` / `I` | Forward-left / forward-right |
| `H` / `J` | Backward-left / backward-right |
| `S` | Stop |
| `0`–`9`, `q` | Speed levels |
| `U` / `u` | Weapon on / off |

## How it works

The enable pins of both drivers are held high; direction and speed are set by PWM on RPWM or LPWM. The weapon ESC is driven with servo pulses (1500 µs when on, minimum when off).

## Repository layout

```
bluetooth-combat-robot/
├── combat_robot/
│   └── combat_robot.ino
├── docs/
│   └── circuit.svg
├── .gitignore
└── README.md
```

## Known limitations

- The Uno’s `Servo` library disables PWM on D9 and D10, so D10 (right LPWM) acts as on/off and speed levels do not apply to that direction. Moving that wire to another free PWM-capable board (e.g. a Mega) resolves it.
- No signal-loss fail-safe.

## Safety

Combat robots can cause serious injury. Test with the weapon removed, keep a physical power switch accessible and only run the weapon inside a proper enclosed arena.

## Author

[Mukut313](https://github.com/Mukut313)
