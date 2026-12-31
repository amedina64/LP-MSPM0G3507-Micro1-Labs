#include "ti/devices/msp/m0p/mspm0g350x.h"
#include "ti/driverlib/dl_common.h" // For DL_Common_delayCycles function

int main(void)
{
    // Step 1: Reset ports A and B (only once)
    // Power ports and wait 24 clock cyles
    GPIOA->GPRCM.RSTCTL = 0xB1000003;
    GPIOB->GPRCM.RSTCTL = 0xB1000003;
    GPIOA->GPRCM.PWREN = 0x26000001;
    GPIOB->GPRCM.PWREN = 0x26000001;
    DL_Common_delayCycles(24);


    // Step 2: Select mode for each pin you will be using

    /* 
        Bit     Field               Meaning if 1                            Meaning if 0
        25      HiZ                 Open-drain: 1 = HiZ, 0 = driven low     Push-pull: 1 = driven high, 0 = driven low
        20      DRV                 Output pins are high drive              Output pins are regular drive
        18      INENA               Input operation enabled                 Input operation disabled
        17      PIPU                Input: Pullup Resistor                  Input: No pullup resistor
        16      PIPD                Input: Pulldown Resistor                Input: No pulldown resistor
        7       PC                  Software connected to pin               Software is disconnected to pin
        5:0     PF                  Function select: 1 = GPIO               No digital function
    */

    // onboard leds
    // LED01 [Red only] --- PA0 --- index 0
    // LED02 [RGB] --- PB22 [Only Using Blue LED in this example] --- Index 49

    // Onboard Switches 
    // SW1 --- PA18, Index 39. Pull-down only
    // SW2 --- PB21, Index 48. Pull-Up only

    IOMUX->SECCFG.PINCM[0] = 0x81; // PA0
    IOMUX->SECCFG.PINCM[49] = 0x00100081; // PB22

    IOMUX->SECCFG.PINCM[48] = 0x00060081;         // PB21. Onboard switch 2. (SW2 is PULL-UP ONLY)
    IOMUX->SECCFG.PINCM[39] = 0x00050081;         // PA18. Onboard switch 1. (SW1 is PULL-DOWN ONLY)

    // Set both LEDs to off before enabling the outputs, so red doesn't blip at startup
    GPIOA->DOUTSET31_0 = (1 << 0);                // PA0 high = red LED off (active-low)
    GPIOB->DOUTCLR31_0 = (1 << 22);               // PB22 low = blue LED off (active-high)

    // DOE enables the output driver for each pin (GPIO mode itself is set by PF = 1 in PINCM)
    GPIOA->DOE31_0 |= (1 << 0);
    GPIOB->DOE31_0 |= (1 << 22);

    while (1)
    {
        // Handle SW1 (pull-down, reads 0 when released). Red LED is active-low
        if (!(GPIOA->DIN31_0 & (1 << 18)))
        {
            GPIOA->DOUTSET31_0 = (1 << 0);        // released: red off
        }
        else
        {
            GPIOA->DOUTCLR31_0 = (1 << 0);        // pressed: red on
        }

        // Handle SW2 (pull-up, reads 0 when pressed). Blue LED is active-high
        if (!(GPIOB->DIN31_0 & (1 << 21)))
        {
            GPIOB->DOUTSET31_0 = (1 << 22);       // pressed: blue on
        }
        else
        {
            GPIOB->DOUTCLR31_0 = (1 << 22);       // released: blue off
        }

        DL_Common_delayCycles(300000);
    }
}
