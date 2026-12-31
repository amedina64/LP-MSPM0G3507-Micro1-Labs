#include "ti/driverlib/m0p/dl_interrupt.h"
#include "ti_msp_dl_config.h"

// SW2 (PB21, Pull-up) - Falling edge interrupt, toggles LED1 (PA0)
// SW1 (PA18, Pull-down) - Rising edge interrupt, toggles LED2 (PB22)
//
// Debounce: the first edge turns off that switch's interrupt and starts a 20 ms timer.
// When the timer ends, the LED toggles only if the switch is still pressed.
// SW2 uses TIMG0 and SW1 uses TIMG8, so the switches don't affect each other.

#define DEBOUNCE_TICKS 800  // 20 ms at 40 kHz (32 MHz / 8 / 100)

void Debounce_Init(GPTIMER_Regs *timer);

int main(void)
{
    // Enable GPIO power for ports A and B
    GPIOB->GPRCM.RSTCTL = 0xB1000003;
    GPIOB->GPRCM.PWREN = 0x26000001;
    GPIOA->GPRCM.RSTCTL = 0xB1000003;
    GPIOA->GPRCM.PWREN = 0x26000001;
    DL_Common_delayCycles(24);

    // --- Configure LEDs ---
    // Configure LED1 (PA0)
    IOMUX->SECCFG.PINCM[IOMUX_PINCM1] = 0x81;    // Set pinmux for PA0 (LED1)
    GPIOA->DOE31_0 |= (1 << 0);               // Set PA0 as output (LED1)

    // Configure LED2 (PB22 - Blue component of RGB LED)
    IOMUX->SECCFG.PINCM[IOMUX_PINCM50] = 0x81;    // Set pinmux for PB22 (LED2 - Blue)
    GPIOB->DOE31_0 |= (1 << 22);              // Set PB22 as output (LED2)

    // --- Configure Debounce Timers ---
    Debounce_Init(TIMG0);  // SW2
    Debounce_Init(TIMG8);  // SW1

    // --- Configure Switches ---
    // TI's PINCM number is one higher than the array index: IOMUX_PINCM49 = 48
    // Configure SW2 (PB21 - Pull-up, falling edge trigger)
    IOMUX->SECCFG.PINCM[IOMUX_PINCM49] = 0x00060081;  // Set pinmux for PB21 (input, pull-up)
    GPIOB->POLARITY31_16 = 0x00000800;             // Falling edge trigger for PB21
    GPIOB->CPU_INT.ICLR = 0x00200000;              // Clear any pending interrupt on PB21
    GPIOB->CPU_INT.IMASK = 0x00200000;             // Enable interrupt for PB21

    // Configure SW1 (PA18 - Pull-down, rising edge trigger)
    IOMUX->SECCFG.PINCM[IOMUX_PINCM40] = 0x00050081;   // Set pinmux for PA18 (input, pull-down)
    GPIOA->POLARITY31_16 = 0x00000010;             // Rising edge trigger for PA18
    GPIOA->CPU_INT.ICLR = 0x00040000;              // Clear any pending interrupt on PA18
    GPIOA->CPU_INT.IMASK = 0x00040000;             // Enable interrupt for PA18

    // --- Configure NVIC ---
    // Group 1 covers both GPIOA (PA18) and GPIOB (PB21)
    // All three use the same priority, so the handlers can't interrupt each other
    NVIC->IP[0] = (NVIC->IP[0] & (~0x0000FF00)) | (2 << 14);  // Priority for IRQ1 (Group1)
    NVIC->IP[0] = (NVIC->IP[0] & (~0x00FF0000)) | (2 << 22);  // Priority for IRQ2 (TIMG8)
    NVIC->IP[4] = (NVIC->IP[4] & (~0x000000FF)) | (2 << 6);   // Priority for IRQ16 (TIMG0)
    NVIC->ISER[0] = (1 << 1) | (1 << 2) | (1 << 16);          // Enable IRQ1, IRQ2 and IRQ16

    // Enable global interrupts and enter sleep mode
    __enable_irq();

    while (1)
    {
        __WFI();  // Wait For Interrupt (sleep mode)
    }
}

// Set up a timer to count down once for 20 ms and then interrupt. This does not start it.
void Debounce_Init(GPTIMER_Regs *timer)
{
    timer->GPRCM.RSTCTL = 0xB1000003;
    timer->GPRCM.PWREN = 0x26000001;
    DL_Common_delayCycles(24);

    // Set timer clock: 32 MHz / 8 / 100 = 40 kHz
    timer->CLKSEL = 0x08;          // BUSCLK (32 MHz)
    timer->CLKDIV = 0x07;          // Divide by 8
    timer->COMMONREGS.CPS = 99;    // Prescaler: divide by CPS + 1
    timer->COMMONREGS.CCLKCTL = 1; // Turn on the counter clock

    timer->COUNTERREGS.LOAD = DEBOUNCE_TICKS - 1;
    timer->COUNTERREGS.CTRCTL = 0x00000000;  // Start from LOAD, count down, no repeat, not running yet

    timer->CPU_INT.ICLR = 0x01;    // Clear any pending zero event
    timer->CPU_INT.IMASK = 0x01;   // Interrupt when the counter reaches 0
}

// Interrupt handler for Group 1: first edge from SW2 (PB21) or SW1 (PA18)
// Reading IIDX also clears the flag it reports, so ICLR isn't needed here
void GROUP1_IRQHandler(void)
{
    if (GPIOB->CPU_INT.IIDX == 22)  // Check if PB21 triggered the interrupt
    {
        GPIOB->CPU_INT.IMASK &= ~(1 << 21);  // Ignore PB21 while it bounces
        TIMG0->COUNTERREGS.CTRCTL |= 0x01;   // Start the 20 ms timer (stops itself at 0)
    }

    if (GPIOA->CPU_INT.IIDX == 19)  // Check if PA18 triggered the interrupt
    {
        GPIOA->CPU_INT.IMASK &= ~(1 << 18);  // Ignore PA18 while it bounces
        TIMG8->COUNTERREGS.CTRCTL |= 0x01;   // Start the 20 ms timer (stops itself at 0)
    }
}

// SW2 debounce time is over
void TIMG0_IRQHandler(void)
{
    if (TIMG0->CPU_INT.IIDX == 1)  // Zero event (reading IIDX clears it)
    {
        GPIOB->CPU_INT.ICLR = (1 << 21);  // Throw away edges caused by bouncing

        if ((GPIOB->DIN31_0 & (1 << 21)) == 0)  // Still pressed? (SW2 reads 0 when pressed)
        {
            GPIOA->DOUTTGL31_0 = (1 << 0);  // Toggle LED1 (PA0)
        }

        GPIOB->CPU_INT.IMASK |= (1 << 21);  // Listen for the next press
    }
}

// SW1 debounce time is over
void TIMG8_IRQHandler(void)
{
    if (TIMG8->CPU_INT.IIDX == 1)  // Zero event (reading IIDX clears it)
    {
        GPIOA->CPU_INT.ICLR = (1 << 18);  // Throw away edges caused by bouncing

        if ((GPIOA->DIN31_0 & (1 << 18)) != 0)  // Still pressed? (SW1 reads 1 when pressed)
        {
            GPIOB->DOUTTGL31_0 = (1 << 22);  // Toggle LED2 (PB22)
        }

        GPIOA->CPU_INT.IMASK |= (1 << 18);  // Listen for the next press
    }
}
