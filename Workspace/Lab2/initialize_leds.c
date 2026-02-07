#include "initialize_leds.h"
#include "delay.h"
#include <ti/devices/msp/msp.h>

#define POWER_STARTUP_DELAY (16)


pin_config_t hour_leds[12] = {
    { .pin_number = 0, .iomux = 1 }, // PA0
    { .pin_number = 26, .iomux = 59 }, // PA26
    { .pin_number = 24, .iomux = 54 }, // PA24
    { .pin_number = 22, .iomux = 47 }, // PA22
    { .pin_number = 18, .iomux = 40 }, // PA18
    { .pin_number = 16, .iomux = 38 }, // PA16
    { .pin_number = 14, .iomux = 36 }, // PA14
    { .pin_number = 12, .iomux = 34 }, // PA12
    { .pin_number = 10, .iomux = 21 }, // PA10
    { .pin_number = 8, .iomux = 19 }, // PA8
    { .pin_number = 6, .iomux = 11 }, // PA6
    { .pin_number = 28, .iomux = 3 }, // PA28
};

pin_config_t minute_leds[12] = {
    { .pin_number = 27, .iomux = 60 }, // PA27
    { .pin_number = 25, .iomux = 55 }, // PA25
    { .pin_number = 23, .iomux = 53 }, // PA23
    { .pin_number = 21, .iomux = 46 }, // PA21
    { .pin_number = 17, .iomux = 39 }, // PA17
    { .pin_number = 15, .iomux = 37 }, // PA15
    { .pin_number = 13, .iomux = 35 }, // PA13
    { .pin_number = 11, .iomux = 22 }, // PA11
    { .pin_number = 9, .iomux = 20 }, // PA9
    { .pin_number = 7, .iomux = 14 }, // PA7
    { .pin_number = 5, .iomux = 10 }, // PA5
    { .pin_number = 1, .iomux = 2 }, // PA1
};

void InitializeGPIO() {
    // 1. Reset GPIO port (the one(s) for pins that you will use)
    GPIOA->GPRCM.RSTCTL = (GPIO_RSTCTL_KEY_UNLOCK_W | GPIO_RSTCTL_RESETSTKYCLR_CLR | GPIO_RSTCTL_RESETASSERT_ASSERT);

    // 2. Enable power on LED GPIO port
    GPIOA->GPRCM.PWREN = (GPIO_PWREN_KEY_UNLOCK_W | GPIO_PWREN_ENABLE_ENABLE);

    delay_cycles(POWER_STARTUP_DELAY); // delay to enable GPIO to turn on and reset

    // initialize pins for hours and minutes
    led_mask = 0;

    for (int i = 0; i < 12; i++) {
        // hours
        int iomux_entry = hour_leds[i].iomux - 1;
        IOMUX->SECCFG.PINCM[iomux_entry] = (IOMUX_PINCM_PC_CONNECTED | ((uint32_t) 0x00000001));
        GPIOA->DOUTSET31_0 = (0x1 << hour_leds[i].pin_number);
        GPIOA->DOESET31_0 = (0x1 << hour_leds[i].pin_number);
        led_mask |= (0x1 << hour_leds[i].pin_number);

        // minutes
        iomux_entry = minute_leds[i].iomux - 1;
        IOMUX->SECCFG.PINCM[iomux_entry] = (IOMUX_PINCM_PC_CONNECTED | ((uint32_t) 0x00000001));
        GPIOA->DOUTSET31_0 = (0x1 << minute_leds[i].pin_number);
        GPIOA->DOESET31_0 = (0x1 << minute_leds[i].pin_number);
        led_mask |= (0x1 << minute_leds[i].pin_number);
    }
}
