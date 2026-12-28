# Lesson 7. External Interrupts (EXTI)

Three buttons work through interrupts; the main loop is empty.

- **Button on PB0** is a counter: each press increases the digit by 1, after 9 it goes back to 0. Debouncing is done with `HAL_GetTick()`.
- **Buttons on PC1 and PA4** show 1 or 4 and hold the program in the interrupt for a few seconds.

The display shows 0 after start.

![Assembled circuit](docs/overview.jpeg)

## Components

- STM32 Nucleo-64 board (STM32F446RET6)
- 1-digit seven-segment display, common cathode
- 8 resistors for the segments <!-- TODO: value, Ω -->
- 3 push buttons
- Breadboard and jumper wires

## Wiring

The display is wired the same way as in [lesson 6](../lesson_06/): segments a-g and DP on PA10, PB3, PB5, PB4, PB10, PA8, PA9, PC7 (D2-D9), common cathode to GND.

Buttons:

| STM32 | Arduino header | Button connects to | Mode | Action |
|-------|----------------|--------------------|------|--------|
| PB0 | A3 | **3.3V** | pull-down, rising edge | next digit |
| PC1 | A4 | GND | pull-up, falling edge | shows 1 |
| PA4 | A2 | GND | pull-up, falling edge | shows 4 |

The PB0 button goes to **3.3V, not GND**: the pin is pulled down to 0 and becomes 1 when pressed. Do not connect it to 5V.

PC0 (A5) is still configured as an input from lesson 6, but this lesson's code does not use it.

## Interrupt priorities

| Interrupt | Pin | Priority |
|-----------|-----|----------|
| EXTI0 | PB0 | 3 (highest) |
| EXTI1 | PC1 | 4 |
| EXTI4 | PA4 | 5 |
| SysTick (`HAL_Delay`) | - | 15 (lowest) |

A lower number means a higher priority. While the "1" or "4" handler is running, the counter button still works: its interrupt preempts the lower-priority one (nested interrupts).

## How the code works

1. CubeMX generates `EXTI0_IRQHandler`, `EXTI1_IRQHandler` and `EXTI4_IRQHandler` in `Core/Src/stm32f4xx_it.c`. Each one calls `HAL_GPIO_EXTI_IRQHandler(pin)`.
2. HAL then calls `HAL_GPIO_EXTI_Callback(GPIO_Pin)`. In HAL it is declared as `__weak`, so the version written in `main.c` replaces it. This keeps all lesson logic in one file.
3. One callback serves all EXTI lines, so it checks `GPIO_Pin` to find out which button was pressed.
4. **PB0, counter.** Two `static` variables live inside the `if`:
   - `numb` - the current digit;
   - `time_del` - the time of the last accepted press.

   `static` variables keep their value between calls; a regular local variable is created anew on every call. Both start at 0.

   A press is accepted only if more than 150 ms have passed since the previous one:
   ```c
   if (HAL_GetTick() - time_del > 150) { ... }
   ```
   Extra interrupts caused by contact bounce within those 150 ms are ignored.
5. **PC1 and PA4.** The callback shows 1 or 4 and waits in an empty `for` loop for a few seconds. The rest of the program is paused during this time.

The previous versions (counting in the main loop, showing 0 on PB0) are kept in `main.c` as comments.

## Notes

- **`HAL_Delay` hangs inside an interrupt.** It counts time using the SysTick interrupt, which has the lowest priority (15) and cannot run while a button handler (3-5) is active, so the time never increases.
- **The empty `for` loop is only for the demo.** Its duration depends on the clock and compiler optimization. In real projects an interrupt handler should be short: set a flag and do the work in the main loop.
- **`HAL_GetTick()` can be read inside an interrupt**, unlike `HAL_Delay`, which waits for it to change. The tick does not increase while the handler runs, but that does not matter here: it is only read once.
- **`HAL_GetTick() - time_del` stays correct when the counter overflows** (after about 49 days), because unsigned subtraction wraps around.
- **PC1 and PA4 have no debouncing.** Their long delay hides the bounce.

## Glossary

- **Interrupt** - a signal that pauses the main program to run a handler
- **EXTI** - External Interrupt/Event Controller
- **IRQ / IRQHandler** - Interrupt Request / the function that handles it
- **ISR** - Interrupt Service Routine, another name for the handler
- **NVIC** - Nested Vectored Interrupt Controller, manages interrupt priorities
- **Callback** - a function that the library calls for you
- **`__weak`** - a default function that is replaced if you define one with the same name
- **Rising / falling edge** - transition from 0 to 1 / from 1 to 0
- **Pull-down** - a resistor that keeps the input at 0 by default
- **SysTick** - the system timer that `HAL_Delay` relies on
- **Debouncing** - filtering out the bounce of button contacts
- **Tick** - one millisecond count of `HAL_GetTick()`
- **`static` variable** - a local variable that keeps its value between function calls
- **Preemption** - a higher-priority interrupt interrupting a lower-priority one