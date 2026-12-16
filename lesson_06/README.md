# Lesson 6. Seven-Segment Display and Button

The display shows a single digit. Each button press increases it by 1, and after 9 it goes back to 0. The decimal point also lights up for 6 and 9.

![Assembled circuit](docs/overview.jpg)

## Components

- STM32 Nucleo-64 board (STM32F446RET6)
- 1-digit seven-segment display, common cathode
- 8 resistors for the segments <!-- TODO: value, Ω -->
- Push button
- Breadboard and jumper wires

## Wiring

Each segment is connected through a resistor: pin → resistor → display pin.

| STM32 | Arduino header | Connects to |
|-------|----------------|-------------|
| PA10 | D2 | segment a |
| PB3  | D3 | segment b |
| PB5  | D4 | segment c |
| PB4  | D5 | segment d |
| PB10 | D6 | segment e |
| PA8  | D7 | segment f |
| PA9  | D8 | segment g |
| PC7  | D9 | decimal point (DP) |
| GND  | GND | display common cathode |
| PC0  | A5 | button, contact 1 |
| GND  | GND | button, contact 2 |

Segment layout:

```
   -- a --
  |       |
  f       b
  |       |
   -- g --
  |       |
  e       c
  |       |
   -- d --   . DP
```

## How the code works

- **Segments.** Macros such as `SEG_A_1` and `SEG_A_0` turn individual segments on and off. `show_number_switch(num)` lights up the right set for each digit.
- **Button.** PC0 uses the internal pull-up resistor: it reads 1 when the button is released and 0 when pressed.
- **Debouncing.** When the state changes, `debounce()` waits 6 ms and reads the pin again.
- **One press, one step.** The digit changes only on the transition from 1 to 0, so holding the button does not keep counting.

`main.c` also contains commented-out alternatives: showing digits using arrays of ports (`show_number`), automatic counting, and two other ways to handle button bounce.

## Glossary

- **CC** - Common Cathode: a segment lights up when its pin is 1
- **DP** - Decimal Point
- **Pull-up** - a resistor that keeps the input at 1 by default
- **Bounce / Debouncing** - rapid false switching of button contacts / filtering it out
- **Falling edge** - signal transition from 1 to 0
