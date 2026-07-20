# Custom 3×3 Macro Pad

A hand-wired 3×3 mechanical macro pad built with a Pro Micro and QMK firmware.

## Features

- 9 programmable mechanical keys
- Rotary encoder for volume control
- Encoder press toggles mute
- Power status LED
- Mute status LED
- Custom 3D-printed enclosure
- QMK firmware
- Mac-focused shortcuts

## Default Keymap

| Command + V | Command + C | Command + Z |
|---|---|---|
| Command + F | Command + S | Command + X |
| Command + Tab | Control + Command + Q | Command + Shift + 4 |

## Rotary Encoder

- Rotate left: volume down
- Rotate right: volume up
- Press: toggle mute

## Hardware

- Arduino Pro Micro
- 9 mechanical switches
- Rotary encoder
- 2 status LEDs
- Hand-wired 3×3 matrix
- Custom 3D-printed case

## Matrix Pins

Rows:

```text
D1, D0, D4