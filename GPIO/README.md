# GPIO (General-Purpose Input/Output)

GPIO lets your code drive a pin high or low, or read whether a pin is high or low. Use it for
simple on/off signals such as LEDs, buttons, and enable lines. For a signal with precise timing
use a [timer](../Pulse%20Width%20Modulation), and for serial data use a peripheral such as the [UART](../UART).

## How it works

Two peripherals work together:

- **IOMUX** connects the physical pin to a peripheral, and controls the pull-up/pull-down
  resistors and the input path. Each pin has its own `PINCM` register.
- **GPIO** holds the data. There is one GPIO peripheral per port (`GPIOA`, `GPIOB`), and bit *n* of each
  register below belongs to pin *n* of that port. For example, bit 22 of `GPIOB` is PB22.

```mermaid
flowchart LR
    CPU["Your code"] -->|"DOUT: value to drive"| GPIO["GPIO port"]
    CPU -->|"DOE: output on/off"| GPIO
    GPIO -->|"DIN: value read"| CPU
    GPIO <--> IOMUX["IOMUX (PINCM)<br/>function, pull resistors,<br/>input enable"]
    IOMUX <--> PIN(("Pin"))
```

An output pin needs `PINCM` and `DOE`. An input pin needs `PINCM` with the input enable bit (`INENA`) set.

## Setup steps

1. **Reset and power on** the port with `RSTCTL`, then `PWREN`. Wait a few clock cycles before touching
   its other registers (the demos wait 24).
2. **Pin setup:** write the pin's `PINCM` register to select GPIO, plus input enable and a pull resistor for inputs.
3. **Clock:** nothing to do. The demos run on the default 32 MHz clock.
4. **Configure:** for outputs, set the starting level with `DOUTSET` or `DOUTCLR`.
5. **Enable:** for outputs, set the pin's bit in `DOE`.

## Key registers

Page numbers are for the [Technical Reference Manual](../Resources/MSPM0G-TRM.pdf) in this repo.

| Register | What it does | Bits you'll use | Manual page |
| --- | --- | --- | --- |
| `GPRCM.PWREN` | Powers the port | Key `0x26` in bits 31:24, ENABLE (bit 0) | 471 |
| `GPRCM.RSTCTL` | Resets the port | Key `0xB1` in bits 31:24, RESETSTKYCLR (bit 1), RESETASSERT (bit 0) | 472 |
| `SECCFG.PINCM[i]` (IOMUX) | Configures one pin | INENA (18), PIPU (17), PIPD (16), PC (7), PF (5:0) | 456 |
| `DOE31_0` | Turns output drivers on | Bit *n* = pin *n* | 536 |
| `DOUT31_0` | Holds the output values | Bit *n* = pin *n* | 524 |
| `DOUTSET31_0` | Write 1 to set a pin high | Bit *n* = pin *n*, 0 has no effect | 527 |
| `DOUTCLR31_0` | Write 1 to set a pin low | Bit *n* = pin *n*, 0 has no effect | 530 |
| `DOUTTGL31_0` | Write 1 to toggle a pin | Bit *n* = pin *n*, 0 has no effect | 533 |
| `DIN31_0` | Reads the pins | Bit *n* = pin *n* | 553 |

## Worked example

SW1 is on PA18. The [data sheet](../Resources/data%20sheet%20mspm0g3507.pdf) (page 14) lists PA18 as PINCM **40**.
The array in C starts at 0, so the index is 40 - 1 = **39**:

```c
IOMUX->SECCFG.PINCM[39] = 0x00050081;
```

`0x00050081` in binary is `0000 0000 0000 0101 0000 0000 1000 0001`. Four bits are set:

| Bit | Field | Value | Meaning |
| --- | --- | --- | --- |
| 18 | INENA | 1 | Input is enabled, so `DIN31_0` can see the pin |
| 16 | PIPD | 1 | Pull-down resistor on, so the pin reads 0 when SW1 is released |
| 7 | PC | 1 | The peripheral is connected to the pin |
| 5:0 | PF | 1 | Function 1, which is GPIO |

SW2 (PB21) connects to ground when pressed, so it needs a pull-**up** instead. That swaps bit 16 for bit 17: `0x00060081`.
For more practice, see [Hexadecimal Representation and Pin Configuration](../Prerequisites/Hexadecimal%20Representation%20and%20Pin%20Configuration).

![PINCM register from the Technical Reference Manual](../images/PINCM_TRM_1.png)

## C and assembly

Both versions set PA0 as a GPIO pin, then clear it.

```c
IOMUX->SECCFG.PINCM[0] = 0x81;      // PC = 1, PF = 1
GPIOA->DOUTCLR31_0 = (1 << 0);      // PA0 low
```

```asm
        LDR     R0, =0x40428004     @ address of PINCM[0]
        MOVS    R1, #0x81           @ PC = 1, PF = 1
        STR     R1, [R0]

        LDR     R0, =0x400A12A0     @ address of GPIOA DOUTCLR31_0
        MOVS    R1, #1              @ bit 0 = PA0
        STR     R1, [R0]
```

Each address is the peripheral's base plus the register's offset:

- `PINCM[0]`: IOMUX base `0x40428000` + `0x4`. Each later index adds 4 bytes.
- `DOUTCLR31_0`: GPIOA base `0x400A0000` + `0x12A0`.

## Demos

| File | Language | What it shows | Pins / jumpers | Expected result |
| --- | --- | --- | --- | --- |
| [Blink.c](Blink.c) | C | Output with a software delay | PA0 (red LED1), J4 ON | Red LED is off for 1 s, then on for 1 s, repeating |
| [Onboard_Switches.c](Onboard_Switches.c) | C | Inputs with pull resistors, checked about every 9 ms | SW1: PA18, J8 ON<br>SW2: PB21<br>Red LED1: PA0, J4 ON<br>Blue LED2: PB22, J5 ON | Holding SW1 lights red, holding SW2 lights blue |

All of these jumpers are installed by default. SW1 and SW2 are labeled S1 and S2 in the LaunchPad guide.

<!-- TODO: oscilloscope capture of PA0 running Blink.c (expected: 0.5 Hz square wave, 1 s high, 1 s low). Keep J19 on so PA0 has its pull-up.
![PA0 while running Blink.c](../images/gpio_blink_pa0.png)
-->

<!-- TODO: photo of the board with SW1 held and the red LED on.
![SW1 lighting the red LED](../images/gpio_switches_demo.png)
-->

## Common mistakes

- **Using the PINCM number as the index.** The data sheet counts from 1 and the array counts from 0, so subtract 1.
- **Expecting the red LED to turn on when PA0 is high.** It is active-low: 0 turns it on. The blue LED on PB22 is the opposite.
- **Expecting PA0 to drive high by itself.** PA0 is an open-drain pin, so it can only pull low. Jumper J19 connects its pull-up resistor.
- **Forgetting INENA on an input.** `DIN31_0` then reads 0 no matter what the pin is doing.
- **Using the wrong pull resistor.** SW1 needs a pull-down and SW2 needs a pull-up.
- **Forgetting `DOE`.** `DOUT` changes, but the pin is never driven.
- **Forgetting to power the port.** Each port has its own `PWREN`. Using PB22 means powering `GPIOB` too.
- **Using `|=` on the set, clear, and toggle registers.** Use plain `=`. Zeros have no effect, so other pins are safe.

## References

- [Technical Reference Manual](../Resources/MSPM0G-TRM.pdf): IOMUX is chapter 8 (page 445), GPIO is chapter 9 (page 459)
- [MSPM0G3507 data sheet](../Resources/data%20sheet%20mspm0g3507.pdf): PINCM numbers and pin functions start on page 12
- [LaunchPad user's guide](../Resources/LP_MSPM0G3507_users_guide.pdf): jumpers on page 6, schematics start on page 17
