# LP-MSPM0G3507-Micro1-Labs
## Description
This repository contains code examples for the _Texas Instruments MSPM0G3507 Microcontroller_ at the **Register** level and acts as supplementary material to **_Microprocessor Systems 1 ECE 2304_** @ **_The University of Texas at El Paso_**

The examples are written in C for the [LP-MSPM0G3507 LaunchPad](https://www.ti.com/tool/LP-MSPM0G3507) and use only what is on the board: the LEDs, the switches, and the USB cable.

## Table of Contents
New here? Start with the Prerequisites, then follow the topics in order.

- [Prerequisites](Prerequisites)
  - [Binary Operators](Prerequisites/Binary%20Operators)
  - [Hexadecimal Representation and Pin Configuration](Prerequisites/Hexadecimal%20Representation%20and%20Pin%20Configuration)
- [Resources](Resources) (reference manual, data sheet, LaunchPad guide, and Arm documents)

| Topic | Demo | What it does |
| --- | --- | --- |
| [GPIO](GPIO) | [Blink.c](GPIO/Blink.c) | Blinks the red LED |
| | [Onboard_Switches.c](GPIO/Onboard_Switches.c) | Lights an LED while its switch is held |
| [Interrupts - Event Driven](Interrupts%20-%20Event-Driven) | [toggle-sleep.c](Interrupts%20-%20Event-Driven/toggle-sleep.c) | Sleeps until a switch is pressed, then toggles an LED (with debounce) |
| [SysTick Timer](Systick%20Timer) | [softwareVsHardwareTimerDemo.c](Systick%20Timer/softwareVsHardwareTimerDemo.c) | Blinks one LED with a software delay and another with the SysTick interrupt |
| [Pulse Width Modulation](Pulse%20Width%20Modulation) | [timer_pwm.c](Pulse%20Width%20Modulation/timer_pwm.c) | Fades the red and green LEDs in opposite directions |
| [Universal Asynchronous Receiver Transmitter](UART) | [echo.c](UART/echo.c) | Sends back every character you type in a serial terminal |
| | [event-driven-demo.c](UART/event-driven-demo.c) | Sends a message to the PC when SW2 is pressed |

## Getting Started
**You need:** an LP-MSPM0G3507 LaunchPad, a USB cable, [Code Composer Studio](https://www.ti.com/tool/CCSTUDIO), and the [MSPM0 SDK](https://www.ti.com/tool/MSPM0-SDK).

1. In Code Composer Studio, import the SDK's **empty** DriverLib example for the LP_MSPM0G3507 (no RTOS, TI Clang).
2. Replace everything in `empty.c` with the code from one of the demos above.
3. Connect the LaunchPad, then build and flash the project.

Use one demo per project, since each has its own `main`. The UART demos also need a serial terminal set to 115200 baud. See the [UART](UART) page.

## Development
Planned additions:
- Assembly versions of the demos
- Measurements and pictures taken with an oscilloscope, an ADALM2000, and an Analog Discovery 2

## License
[This repo has an MIT license.](LICENSE)

## Authors:
- **Alejandro Medina** _M.S. Computer Engineering Summer 2026_, _B.S. Electrical Engineering Spring 2024_ @ **_The University of Texas at El Paso_**

```c
  printf("If you are reading this, then hi. Go Miners!\n");
```
