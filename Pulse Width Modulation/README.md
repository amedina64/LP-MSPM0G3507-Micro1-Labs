# Timer PWM (register level)

Generates PWM with one TimerG and one TimerA on the LP-MSPM0G3507 LaunchPad by writing
the timer registers directly. Red and green on LED2 fade in opposite directions.

| Timer | Channel | Pin | PINCM value | LED2 color | Jumper |
| --- | --- | --- | --- | --- | --- |
| TIMG6 (TimerG) | 0 | PB26 | `0x85` (function 5) | Red | J6 ON |
| TIMA1 (TimerA) | 1 | PB27 | `0x86` (function 6) | Green | J7 ON |

## The math

The timer runs at 32 MHz and counts from 0 to `LOAD`, then starts over.

- Timer clock = 32 MHz / (`CLKDIV` + 1) / (`CPS` + 1)
- Frequency = timer clock / (`LOAD` + 1)
- Duty cycle = `CC` / (`LOAD` + 1)

For 1 kHz: 32,000,000 / 1,000 = 32,000 ticks, so `LOAD` = 31,999. A `CC` of 8,000 is 25%.

These timers are 16-bit, so `LOAD` can be at most 65,535. At 32 MHz the slowest PWM is about
488 Hz. To go slower, raise `CPS`. For a 50 Hz servo signal, `CPS` = 31 gives a 1 MHz clock
(1 tick = 1 us), `LOAD` = 19,999, and `CC` = 1,500 is a 1.5 ms pulse.

## Registers used

| Register | What it does here |
| --- | --- |
| `GPRCM.RSTCTL`, `GPRCM.PWREN` | Reset the timer and turn it on |
| `CLKSEL`, `CLKDIV`, `COMMONREGS.CPS` | Choose and divide the clock |
| `COMMONREGS.CCLKCTL` | Turn on the counter clock |
| `COUNTERREGS.LOAD` | Period |
| `COUNTERREGS.CC_01[n]` | Duty cycle of channel n |
| `COUNTERREGS.CCCTL_01[n]` | Compare mode, and when a new `CC` takes effect |
| `COUNTERREGS.CCACT_01[n]` | What the pin does at counter = 0 and counter = `CC` |
| `COUNTERREGS.OCTL_01[n]` | Starting level and inversion |
| `COMMONREGS.CCPD` | Make the channel an output |
| `COMMONREGS.GCTL` | Hold new values until counter = 0, so no pulse is cut short |
| `COUNTERREGS.CTRCTL` | Count direction, repeat, and start |

## Notes

- `CC` should be 1 to `LOAD` + 1 (`LOAD` + 1 is always on). At 0, "go high" and "go low" land on the same tick.
- To use another pin, look it up in the pin table of the [data sheet](../Resources/data%20sheet%20mspm0g3507.pdf)
  (starts on page 12). The number in brackets after each signal, such as `TIMG6_C0 [5]`, is the function
  number, and the PINCM value is `0x80` + that number. The table counts PINCM from 1 and the C array
  counts from 0, so subtract 1 to get the index.
- Timers do not all have the same clock. TIMG0 and TIMG8 are in a different power domain (PD0),
  so check their clock before reusing this math at higher CPU speeds.
- TimerA also has extras for motor control, such as dead band and fault inputs. This example does not use them.
