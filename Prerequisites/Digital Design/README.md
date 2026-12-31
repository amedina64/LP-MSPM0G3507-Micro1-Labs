# Digital Design

The digital concepts behind the labs: how to read and build a register value, and how clocks and counters measure time.

## Binary and hex

Each bit is worth a power of 2, starting from bit 0 on the right. One hexadecimal digit represents exactly 4 bits (a nibble),
so hex is a compact way to write binary.

| Hex | Binary | Hex | Binary | Hex | Binary | Hex | Binary |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0000 | 4 | 0100 | 8 | 1000 | C | 1100 |
| 1 | 0001 | 5 | 0101 | 9 | 1001 | D | 1101 |
| 2 | 0010 | 6 | 0110 | A | 1010 | E | 1110 |
| 3 | 0011 | 7 | 0111 | B | 1011 | F | 1111 |

Convert one digit at a time: `0xA5` is `1010 0101`. In C, `0x` in front means the number is hex.

## Reading a register table

The registers in these labs have 32 bits (4 bytes). Each bit, or group of bits, controls a specific feature. A group is called
a **field** and is written with its highest and lowest bit, such as 5:0.

For example, this line sets up PB21, the pin for switch SW2:

~~~c
IOMUX->SECCFG.PINCM[48] = 0x00060081;
~~~

PINCM is the Pin Control Management register. PB21 is PINCM 49 in the data sheet, and the array starts at 0, so its index is 48.
The Technical Reference Manual shows what each bit does:

![PINCM bit layout and field descriptions, bits 31 to 14](../../images/PINCM_TRM_1.png)

![PINCM field descriptions, bits 13 to 0](../../images/PINCM_TRM_2.png)

Write the value in binary and look up only the bits that are 1:

~~~
hex       0    0    0    6    0    0    8    1
binary  0000 0000 0000 0110 0000 0000 1000 0001
bit     31                18,17         7     0
~~~

| Bit | Field | Value | Meaning |
| --- | --- | --- | --- |
| 18 | INENA | 1 | Input is enabled |
| 17 | PIPU | 1 | Pull-up is enabled |
| 7 | PC | 1 | The peripheral is connected to the pin |
| 5:0 | PF (Peripheral Function) | 1 | Function 1, which is GPIO |

The other bits are 0, meaning those features are disabled.

## Active-high and active-low

A signal is **active-high** if 1 turns it on, and **active-low** if 0 turns it on. The LaunchPad has both:

| Part | Pin | Type | Meaning |
| --- | --- | --- | --- |
| Blue LED | PB22 | Active-high | Write 1 to turn it on |
| Red LED | PA0 | Active-low | Write 0 to turn it on |
| SW1 | PA18 | Active-high | Reads 1 when pressed |
| SW2 | PB21 | Active-low | Reads 0 when pressed |

## Levels and edges

A **level** is the value of a signal right now. An **edge** is the moment it changes:

~~~
            ________
           |        |
  _________|        |_________
           ^        ^
        rising   falling
~~~

The [GPIO](../../GPIO) demos check the level of each switch in a loop. The [interrupt](../../Interrupts%20-%20Event-Driven) demo
reacts to an edge. Pressing SW1 makes a rising edge, and pressing SW2 makes a falling edge.

## Clocks

A clock is a signal that repeats at a fixed frequency. The time for one cycle is the period:

- Period = 1 / frequency
- At 32 MHz, the default clock in these labs, one cycle is 1 / 32,000,000 = 31.25 ns

A divider slows a clock down. The interrupt demo divides twice: 32 MHz / 8 / 100 = 40 kHz, or 25 us per cycle.

## Counters

A timer is a counter that changes by 1 every clock cycle (a **tick**). To measure a time, count ticks:

- Ticks = time x clock frequency
- For 20 ms at 40 kHz: 0.020 x 40,000 = 800 ticks

A counter that includes 0 needs one less than the number of ticks. Counting from 799 down to 0 is 800 ticks, which is why
the demos load values such as `800 - 1`.

The number of bits limits the count. A 16-bit counter goes up to 65,535, so a longer time needs a slower clock.

## Self-check

1. What is `0x00050081` in binary, and which bits are 1?
2. A register has a field at bits 5:0. How many different values can it hold?
3. How many ticks is 100 ms at 32 MHz? Does it fit in a 16-bit counter?
4. SW2 is pressed and then released. Which edge comes first?

<details>
<summary>Answers</summary>

1. `0000 0000 0000 0101 0000 0000 1000 0001`. Bits 18, 16, 7, and 0 are 1.
2. 6 bits, so 2^6 = 64 values (0 to 63)
3. 0.1 x 32,000,000 = 3,200,000 ticks. No, a 16-bit counter only goes up to 65,535.
4. The falling edge. SW2 reads 1 when released and 0 when pressed.

</details>

Next: [GPIO](../../GPIO)
