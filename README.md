# STM32 Course

Learning projects for STM32 microcontrollers. Each lesson is a separate STM32CubeIDE project in its own folder.

## Lessons

| Lesson | Topic | What it uses |
|--------|-------|--------------|
| [04](lesson_04/) | LEDs: turning on and off one by one | GPIO output, `HAL_Delay` |
| [06](lesson_06/) | Seven-segment display and button | GPIO output and input, pull-up, debouncing |

## Hardware and software

- Board: STM32 Nucleo-64 with an STM32F446RET6 microcontroller (ARM Cortex-M4)
- Breadboard, jumper wires, resistors
- STM32CubeMX 6.18.1 - pin configuration and code generation
- STM32CubeIDE - coding, building and flashing

## How to run a lesson

1. Clone the repository:
   ```bash
   git clone https://github.com/helga1507/stm32_course_zabarylo.git
   ```
2. In STM32CubeIDE, open *File → Import → General → Existing Projects into Workspace* and select the lesson folder.
3. Build the circuit using the wiring table in the lesson README.
4. Connect the board via USB, click *Build*, then *Run*.

## Lesson folder structure

| File or folder | Purpose |
|----------------|---------|
| `lesson_XX.ioc` | CubeMX configuration: pins, clock, peripherals |
| `Core/Src/main.c` | main lesson code |
| `Drivers/` | HAL and CMSIS libraries |
| `docs/` | photos and wiring diagrams |
