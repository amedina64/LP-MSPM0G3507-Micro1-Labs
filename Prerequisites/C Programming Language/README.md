# C Programming Language

The parts of C that the labs use the most. Most of them come down to one skill: changing some bits of a
register without disturbing the others.

## Fixed-size types

On a microcontroller the size of a variable matters, so use the types from `<stdint.h>`.

| Type | Bits | Range |
| --- | --- | --- |
| `uint8_t` | 8 | 0 to 255 |
| `uint16_t` | 16 | 0 to 65,535 |
| `uint32_t` | 32 | 0 to 4,294,967,295 |

The registers in these labs are 32 bits wide, which matches `uint32_t`.

## Bitwise operators

These work on each bit separately. Do not confuse them with the logical operators `&&`, `||`, and `!`,
which treat the whole value as true or false.

- OR (`|`): the result is 1 if **either** bit is 1

    ~~~c
    uint8_t x = 1;
    uint8_t y = 2;
    x |= y; // same as x = x | y
    //   0000 0001
    // | 0000 0010
    // -----------
    //   0000 0011 -> 3
    ~~~

- AND (`&`): the result is 1 only if **both** bits are 1

    ~~~c
    uint8_t x = 1;
    uint8_t y = 3;
    x &= y; // same as x = x & y
    //   0000 0001
    // & 0000 0011
    // -----------
    //   0000 0001 -> 1
    ~~~

- NOT (`~`): flips every bit

    ~~~c
    uint8_t x = 1;
    x = ~x;
    // ~ 0000 0001
    // -----------
    //   1111 1110 -> 254
    ~~~

- XOR (`^`): the result is 1 if the bits are **different**. XOR with 1 toggles a bit.

    ~~~c
    uint8_t x = 1;
    x ^= 1; // same as x = x ^ 1
    //   0000 0001
    // ^ 0000 0001
    // -----------
    //   0000 0000 -> 0

    x ^= 1; // toggle it again
    //   0000 0000
    // ^ 0000 0001
    // -----------
    //   0000 0001 -> 1
    ~~~

## Shifts and masks

`1 << n` moves a 1 to bit position *n*. Bits are counted from 0, starting at the right.

~~~c
1 << 0      // 0000 0001 = 0x01
1 << 3      // 0000 1000 = 0x08
1 << 22     // 0x00400000
~~~

A **mask** is a value with 1s in the bits you care about. `(1 << 22)` is the mask for pin 22 of a port, such as PB22.
Combine masks with OR: `(1 << 3) | (1 << 0)` is `0x09`.

For bit 31, write `1u << 31`. The `u` makes the 1 unsigned, because bit 31 is the sign bit of a normal `int`.

## Set, clear, toggle, and test a bit

~~~c
reg |=  (1 << 22);          // set bit 22 to 1
reg &= ~(1 << 22);          // clear bit 22 to 0
reg ^=  (1 << 22);          // toggle bit 22
if (reg & (1 << 22)) { }    // true if bit 22 is 1
~~~

All the other bits keep their value. A plain `reg = (1 << 22);` would set every other bit to 0.

## Changing a group of bits

Some settings use several bits, called a **field**. Clear the field first, then write the new value.

~~~c
// Bits 5:0 select the function of a pin. Change them to 1 and keep the rest.
reg = (reg & ~0x3F) | 0x01;
~~~

With only `reg |= 0x01`, any old 1s in the field would stay there.

## `#define`

Gives a name to a value, so the code explains itself. The name is replaced by the value before compiling.

~~~c
#define BLUE_LED_PIN 22

GPIOB->DOE31_0 |= (1 << BLUE_LED_PIN);
~~~

Put parentheses around any math: `#define SYSTICK_LOAD_VALUE (3200000 - 1)`.

## Pointers, structs, and `->`

A register is a memory location at a fixed address. The TI header file groups the registers of a peripheral
into a `struct`, and `GPIOA` is a pointer to that struct.

~~~c
GPIOA->DOE31_0 |= (1 << 0);
~~~

- `GPIOA` points to address `0x400A0000`, where the port A registers start.
- `->` picks one member of the struct. `DOE31_0` is `0x12C0` bytes after the start.
- So this line changes the register at `0x400A12C0`.

A `.` picks a member when you have the struct itself and not a pointer. In `GPIOA->GPRCM.PWREN`,
`GPRCM` is a struct inside the GPIOA struct.

## Arrays

Array indexes start at **0**. The pin setup registers are an array called `PINCM`, but the data sheet numbers them from 1:

~~~c
IOMUX->SECCFG.PINCM[39] = 0x00050081; // PA18 is PINCM 40 in the data sheet
~~~

## Integer math

Dividing integers throws away the remainder, so the order matters. Multiply before you divide.

~~~c
32000 * 25 / 100    // 8000
25 / 100 * 32000    // 0, because 25 / 100 is 0
~~~

## Functions and the main loop

Setup code goes in functions, such as `init_Ports()`. On a microcontroller `main` should never end, since there is
no operating system to return to. The program does its setup once and then stays in a loop:

~~~c
int main(void)
{
    init_Ports();

    while (1)
    {
        // runs forever
    }
}
~~~

## `volatile`

`volatile` tells the compiler that a variable can change at any time, so it must read it from memory every time.
Use it for variables shared between an interrupt and the main code.

~~~c
volatile uint8_t tics = 0;  // changed inside SysTick_Handler
~~~

Without it, the compiler may keep an old copy, and a loop waiting for the variable to change might never end.
TI's header files already mark the registers as `volatile`.

## Self-check

1. `x` is `0x0F`. What is it after `x &= ~(1 << 3);`?
2. Write the mask for bits 7 and 0.
3. `reg` is `0x85`. What is it after `reg = (reg & ~0x3F) | 0x01;`?
4. What is wrong with `if (reg && (1 << 4))` for testing bit 4?

<details>
<summary>Answers</summary>

1. `0x07`
2. `(1 << 7) | (1 << 0)`, which is `0x81`
3. `0x81`. Bit 7 is outside the field, so it stays.
4. `&&` is the logical AND. The result is true whenever `reg` is not 0, even if bit 4 is 0. Use `&`.

</details>

Next: [Digital Design](../Digital%20Design)
