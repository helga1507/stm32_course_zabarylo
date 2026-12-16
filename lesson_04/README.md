# Lesson 4. LEDs

Five LEDs turn on one by one, then turn off in reverse order. Each step takes 360 ms, and the cycle repeats forever.

## Components

- STM32 Nucleo-64 board (STM32F446RET6)
- 5 LEDs
- 5 resistors <!-- TODO: value, Ω -->
- Breadboard and jumper wires

## Wiring

Each line: pin → resistor → LED anode (+), cathode (-) → GND.

| Order | STM32 | Arduino header |
|-------|-------|----------------|
| 1 | PA10 | D2 |
| 2 | PB3  | D3 |
| 3 | PB5  | D4 |
| 4 | PB4  | D5 |
| 5 | PB10 | D6 |

A high level (1) on the pin turns the LED on, a low level (0) turns it off.

PA8 (D7) is also configured as an output but is not used in this lesson's code.

## How the code works

The `toggle_pin(i, pin_value)` function in `Core/Src/main.c` selects a pin by LED number, writes 0 or 1 to it and waits 360 ms. The first `for` loop goes from 0 to 4 and turns the LEDs on; the second goes from 4 to 0 and turns them off.

## Glossary

- **GPIO** - General-Purpose Input/Output
- **LED** - Light-Emitting Diode
- **Anode / Cathode** - positive (+) / negative (-) side of an LED
- **HAL** - Hardware Abstraction Layer, ST's library for working with peripherals
