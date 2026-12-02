# 4-Way Traffic Signal Controller (Arduino Uno)

A hardware prototype of a 4-road junction. Each road has its own red/yellow/green signal, and an 8x8 LED matrix shows a live countdown for the active phase. Roads get their turn one after another in a fixed cycle.

![Prototype](images/prototype.jpg)

![Demo](demo/demo.gif)

Full video: [`demo/demo.mp4`](demo/demo.mp4)

## Features

- 4 independent signals (12 LEDs: red, yellow, green per road)
- Countdown on an 8x8 MAX7219 matrix, with a custom 3x5 pixel font that handles 1 and 2 digits
- Safe phase switching: `allRed()` forces every green/yellow OFF and every red ON before each road starts, so no light is left on by mistake
- 0.5 s all-red clearance gap between roads
- Timings set with two constants (`GREEN_TIME`, `YELLOW_TIME`)

## Signal cycle

For each road, in order R1 -> R2 -> R3 -> R4, then repeat:

| Phase | Duration | Active road | Other roads |
|---|---|---|---|
| All red (clearance) | 0.5 s | Red | Red |
| Green | 15 s | Green | Red |
| Yellow | 2 s | Yellow | Red |

One road takes 17.5 s, so a full cycle of all four takes 70 s.

## Hardware

| Part | Qty |
|---|---|
| Arduino Uno | 1 |
| MAX7219 8x8 LED matrix module | 1 |
| Red LED | 4 |
| Yellow LED | 4 |
| Green LED | 4 |
| Resistors (220 ohm, one per LED) | 12 |
| Breadboard + jumper wires | - |

## Wiring

| Road | Red | Yellow | Green |
|---|---|---|---|
| R1 | D2 | D3 | D4 |
| R2 | D5 | D6 | D7 |
| R3 | D8 | D9 | D13 |
| R4 | A0 | A1 | A2 |

| MAX7219 | Arduino |
|---|---|
| VCC | 5V |
| GND | GND |
| DIN | D12 |
| CLK | D11 |
| CS | D10 |

Connect each LED through a 220 ohm resistor to GND.

## Getting started

1. Install the **LedControl** library in the Arduino IDE (Library Manager -> search "LedControl").
2. Open `src/traffic_signal/traffic_signal.ino`.
3. Select **Arduino Uno** and your COM port, then upload.

## How it works

- `runRoad(road)` runs one full cycle (all-red -> green -> yellow -> red) for a single road.
- `loop()` calls `runRoad()` for roads 0 to 3 forever.
- `showNumber(n)` clears the matrix and draws `n` using the 3x5 font table (`drawDigit`).

## Possible improvements

- Replace `delay()` with `millis()` so the controller never blocks
- Add vehicle sensors (IR/ultrasonic) for adaptive green times
- Add a pedestrian button and walk signal
- Port to ESP32 with a web dashboard

## Author

**Abdul Kayyum Mujawar** - AI Engineering, AITM Belagavi

## License

MIT, see [LICENSE](LICENSE).
