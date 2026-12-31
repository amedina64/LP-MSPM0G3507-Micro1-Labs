# Prerequisites

This is a quick refresher on what you should already know before starting the labs. It does not replace
the courses, so if a topic is new to you, review it before moving on.

| Page | What to review | Where you'll use it |
| --- | --- | --- |
| [C Programming Language](C%20Programming%20Language) | Fixed-size types, bitwise operators, shifts and masks, `#define`, pointers and `->`, arrays, functions, `volatile` | Every demo |
| [Digital Design](Digital%20Design) | Binary and hex, register tables, active-high and active-low, edges, clocks, counters | Every demo, especially pin setup, interrupts, and timers |

## Quick self-check

If you can answer these without help, you are ready for the [GPIO](../GPIO) labs.

1. What is `(1 << 4) | 1` in hex?
2. How do you clear bit 3 of a variable without changing the other bits?
3. What does the `->` in `GPIOA->DOE31_0` do?
4. What is `0xA5` in binary?
5. An LED is active-low. Do you write 0 or 1 to turn it on?
6. A counter runs at 32 MHz. How many ticks is 1 ms?

<details>
<summary>Answers</summary>

1. `0x11` ([Shifts and masks](C%20Programming%20Language#shifts-and-masks))
2. `x &= ~(1 << 3);` ([Set, clear, toggle, and test a bit](C%20Programming%20Language#set-clear-toggle-and-test-a-bit))
3. It accesses a member of a struct through a pointer. Here, that is one register of port A ([Pointers, structs, and `->`](C%20Programming%20Language#pointers-structs-and--))
4. `1010 0101` ([Binary and hex](Digital%20Design#binary-and-hex))
5. 0 ([Active-high and active-low](Digital%20Design#active-high-and-active-low))
6. 32,000 ([Counters](Digital%20Design#counters))

</details>
