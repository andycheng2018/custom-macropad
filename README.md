# Custom 3×3 Macro Pad

A hand-wired 3×3 mechanical macro pad built with a Pro Micro, QMK firmware, a rotary encoder, two status LEDs, and a custom 3D-printed enclosure.

![Finished custom macro pad](docs/finished-macropad.jpeg)

## Demo

[![Watch the macro pad demo](https://drive.google.com/file/d/1nzSAtsuSzPoANagTqvSOY9ypDpwWJ7aN/view?usp=sharing)](https://drive.google.com/file/d/1nzSAtsuSzPoANagTqvSOY9ypDpwWJ7aN/view?usp=sharing)


## Features

- 9 programmable mechanical keys
- Rotary encoder for volume control
- Encoder press toggles mute
- Green power/status LED
- Red mute-status LED
- Hand-wired 3×3 switch matrix
- Per-switch diodes
- Custom 3D-printed top and bottom enclosure
- QMK firmware
- Mac-focused shortcuts

## Default Keymap

| Command + V | Command + C | Command + Z |
|---|---|---|
| Command + F | Command + S | Command + X |
| Command + Tab | Control + Command + Q | Command + Shift + 4 |

## Rotary Encoder

- Rotate counterclockwise: volume down
- Rotate clockwise: volume up
- Press: toggle mute

The encoder rotation is connected through pins `B4` and `B5`. The encoder push switch is connected to `B6` and handled manually in `matrix_scan_user()`.

## Hardware

- Arduino Pro Micro
- 9 mechanical switches
- 9 diodes
- Rotary encoder with push switch
- Green status LED
- Red mute LED
- Hook-up wire
- USB cable
- Custom 3D-printed enclosure

## Wiring

The switches are arranged as a 3×3 matrix.

### Matrix pins

Rows:

```text
D1, D0, D4
```

Columns:

```text
C6, D7, E6
```

Encoder rotation:

```text
B4, B5
```

Encoder push switch:

```text
B6
```

### Matrix wiring progress

Each switch has a diode, with the firmware configured for `COL2ROW` diode direction.

![Early hand-wired switch matrix](docs/matrix-wiring.jpeg)

### Final internal wiring

The finished build connects the switch matrix, rotary encoder, LEDs, and Pro Micro inside the printed enclosure.

![Completed internal wiring](docs/final-wiring.jpeg)

## Firmware

The firmware is built with QMK.

Main configuration:

- Development board: `promicro`
- Bootloader: `caterina`
- Diode direction: `COL2ROW`
- Encoder support enabled
- Mouse keys, extra keys, NKRO, and Bootmagic enabled

The mute button is implemented manually:

1. Read the encoder push switch on `B6`
2. Detect the falling edge
3. Toggle the local mute state
4. Send `KC_MUTE`
5. Update the red mute-status LED

The two LEDs use simple software PWM so their brightness can be controlled without additional hardware.

## CAD Files

The printable enclosure files are included in the repository:

- [`cad/top-case.stl`](cad/top-case.stl)
- [`cad/bottom-case.stl`](cad/bottom-case.stl)
- [`cad/macropad.3mf`](cad/macropad.3mf)

## Repository Structure

```text
custom-macropad/
├── keyboard.json
├── keymaps/
│   └── default/
│       ├── keymap.c
│       └── rules.mk
├── cad/
│   ├── top-case.stl
│   ├── bottom-case.stl
│   └── macropad.3mf
├── docs/
│   ├── finished-macropad.jpeg
│   ├── matrix-wiring.jpeg
│   └── final-wiring.jpeg
└── README.md
```

## What I Learned

- Designing and hand-wiring a keyboard matrix
- Choosing row and column pins for a microcontroller
- Using per-switch diodes to prevent ghosting
- Writing and configuring QMK firmware
- Reading a rotary encoder and push switch
- Driving status LEDs with software PWM
- Soldering and debugging physical connections
- Designing and iterating on a 3D-printed enclosure
- Integrating electronics, firmware, and mechanical design into one finished device

## Status

The main hardware and firmware are working. Future improvements may include cleaner internal cable routing, legends for the keycaps, and additional programmable layers.