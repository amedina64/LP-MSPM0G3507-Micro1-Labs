/*
    PWM with the general purpose timers of the MSPM0G3507 (register level)

    Two timers each drive one color of LED2 on the LP-MSPM0G3507 LaunchPad:

        TIMG6 channel 0 (TimerG) -> PB26 (red)
        TIMA1 channel 1 (TimerA) -> PB27 (green)

    One color fades in while the other fades out.

    How the PWM is made (edge aligned, counting up):

        LOAD  -            /|          /|
                         /  |        /  |
        CC    -        /    |      /    |
                     /|     |    /|     |
        0     -    /  |     |  /  |     |
              pin  ____       ____
                  |    |_____|    |_____

        counter = 0   -> pin goes HIGH
        counter = CC  -> pin goes LOW

        Frequency  = timer clock / (LOAD + 1)
        Duty cycle = CC / (LOAD + 1)
*/

#include "ti/devices/msp/m0p/mspm0g350x.h"
#include "ti/driverlib/dl_common.h"
#include "IndexMacros.h"

#define TIMER_CLOCK_HZ 32000000  // Default clock after reset
#define PWM_FREQ_HZ    1000      // 1 kHz, too fast for the eye to see flicker
#define PWM_PERIOD     (TIMER_CLOCK_HZ / PWM_FREQ_HZ)  // 32000 ticks (must be <= 65536, these are 16-bit timers)

void init_Ports()
{
    // Reset and power up GPIO ports A and B
    GPIOA->GPRCM.RSTCTL = 0xB1000003;
    GPIOB->GPRCM.RSTCTL = 0xB1000003;
    GPIOA->GPRCM.PWREN = 0x26000001;
    GPIOB->GPRCM.PWREN = 0x26000001;

    // Small delay for stabilization
    DL_Common_delayCycles(24);
}

// TimerG example: PWM on TIMG6 channel 0
void TIMG6_PWM_Init(uint32_t period, uint32_t highTicks)
{
    // Reset and enable TIMG6
    TIMG6->GPRCM.RSTCTL = 0xB1000003;
    TIMG6->GPRCM.PWREN = 0x26000001;
    DL_Common_delayCycles(24);

    // Connect the pin to the timer: bit 7 = connected, bits 5-0 = pin function
    IOMUX->SECCFG.PINCM[PB26INDEX] = 0x00000085; // Function 5 = TIMG6_C0 [red LED]

    // Set timer clock: 32 MHz / 1 / 1
    TIMG6->CLKSEL = 0x08;          // BUSCLK (32 MHz)
    TIMG6->CLKDIV = 0x00;          // Divide by 1 (0 to 7 means divide by 1 to 8)
    TIMG6->COMMONREGS.CPS = 0;     // Prescaler: divide by CPS + 1
    TIMG6->COMMONREGS.CCLKCTL = 1; // Turn on the counter clock

    // Set period and duty cycle
    TIMG6->COUNTERREGS.LOAD = period - 1;      // Counts 0 to LOAD, so period is LOAD + 1
    TIMG6->COUNTERREGS.CC_01[0] = highTicks;   // Ticks the pin stays high

    // Set up channel 0 as a PWM output
    TIMG6->COUNTERREGS.CCCTL_01[0] = 0x00040000; // Compare mode, new CC values take effect when counter = 0
    TIMG6->COUNTERREGS.CCACT_01[0] = 0x00000401; // High when counter = 0, low when counter = CC (counting up)
    TIMG6->COUNTERREGS.OCTL_01[0] = 0x00000000;  // Pin starts low, not inverted
    TIMG6->COMMONREGS.CCPD = 0x01;               // Bit 0: channel 0 is an output
    TIMG6->COMMONREGS.GCTL = 0x01;               // Let CC (and LOAD) updates wait for counter = 0

    // Start the timer: start from 0 (bits 29-28 = 2), count up (bits 5-4 = 2), repeat (bit 1), enable (bit 0)
    TIMG6->COUNTERREGS.CTRCTL = 0x20000022;
    TIMG6->COUNTERREGS.CTRCTL |= 0x01;
}

// TimerA example: PWM on TIMA1 channel 1
// The basic PWM registers are the same as TimerG. Only the pin and the channel settings change.
void TIMA1_PWM_Init(uint32_t period, uint32_t highTicks)
{
    // Reset and enable TIMA1
    TIMA1->GPRCM.RSTCTL = 0xB1000003;
    TIMA1->GPRCM.PWREN = 0x26000001;
    DL_Common_delayCycles(24);

    // Connect the pin to the timer: bit 7 = connected, bits 5-0 = pin function
    IOMUX->SECCFG.PINCM[PB27INDEX] = 0x00000086; // Function 6 = TIMA1_C1 [green LED]

    // Set timer clock: 32 MHz / 1 / 1
    TIMA1->CLKSEL = 0x08;          // BUSCLK (32 MHz)
    TIMA1->CLKDIV = 0x00;          // Divide by 1 (0 to 7 means divide by 1 to 8)
    TIMA1->COMMONREGS.CPS = 0;     // Prescaler: divide by CPS + 1
    TIMA1->COMMONREGS.CCLKCTL = 1; // Turn on the counter clock

    // Set period and duty cycle
    TIMA1->COUNTERREGS.LOAD = period - 1;      // Counts 0 to LOAD, so period is LOAD + 1
    TIMA1->COUNTERREGS.CC_01[1] = highTicks;   // Ticks the pin stays high

    // Set up channel 1 as a PWM output
    TIMA1->COUNTERREGS.CCCTL_01[1] = 0x00040000; // Compare mode, new CC values take effect when counter = 0
    TIMA1->COUNTERREGS.CCACT_01[1] = 0x00000401; // High when counter = 0, low when counter = CC (counting up)
    TIMA1->COUNTERREGS.OCTL_01[1] = 0x00000000;  // Pin starts low, not inverted
    TIMA1->COMMONREGS.CCPD = 0x02;               // Bit 1: channel 1 is an output
    TIMA1->COMMONREGS.GCTL = 0x01;               // Let CC (and LOAD) updates wait for counter = 0

    // Start the timer: start from 0 (bits 29-28 = 2), count up (bits 5-4 = 2), repeat (bit 1), enable (bit 0)
    // Bits 15-7 = 0x2480 select channel 1's CCCTL to control the counter (they are 0 for channel 0)
    TIMA1->COUNTERREGS.CTRCTL = 0x200024A2;
    TIMA1->COUNTERREGS.CTRCTL |= 0x01;
}

// Change the duty cycle while the timer runs.
// Use 1 to PWM_PERIOD. At 0, "go high" and "go low" would happen on the same tick.
void TIMG6_SetDuty(uint32_t highTicks)
{
    TIMG6->COUNTERREGS.CC_01[0] = highTicks;
}

void TIMA1_SetDuty(uint32_t highTicks)
{
    TIMA1->COUNTERREGS.CC_01[1] = highTicks;
}

int main(void)
{
    uint32_t percent;

    init_Ports();
    TIMG6_PWM_Init(PWM_PERIOD, PWM_PERIOD / 100);       // Red starts at 1%
    TIMA1_PWM_Init(PWM_PERIOD, PWM_PERIOD * 99 / 100);  // Green starts at 99%

    while (1)
    {
        // Red fades in, green fades out
        for (percent = 1; percent < 99; percent++)
        {
            TIMG6_SetDuty(PWM_PERIOD * percent / 100);
            TIMA1_SetDuty(PWM_PERIOD * (100 - percent) / 100);
            DL_Common_delayCycles(320000);  // 10 ms @ 32 MHz
        }

        // Red fades out, green fades in
        for (percent = 99; percent > 1; percent--)
        {
            TIMG6_SetDuty(PWM_PERIOD * percent / 100);
            TIMA1_SetDuty(PWM_PERIOD * (100 - percent) / 100);
            DL_Common_delayCycles(320000);  // 10 ms @ 32 MHz
        }
    }
}
