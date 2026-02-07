#include "initialize_leds.h"
#include "delay.h"
#include <ti/devices/msp/msp.h>

#define POWER_STARTUP_DELAY (16)
#define MY_BITS ( (1) | (1<<26) | (1<<24) | (1<<22) | (1<<18) | (1<<16) | (1<<14) | (1<<12) | (1<<10) | (1<<8) | (1<<6) | (1<<28) | (1<<27) | (1<<25) | (1<<23) | (1<<21) | (1<<17) | (1<<15) | (1<<13) | (1<<11) | (1<<9) | (1<<7) | (1<<5) | (1<<1) )

#define MY_HOURS ((1) | (1<<26) | (1<<24) | (1<<22) | (1<<18) | (1<<16) | (1<<14) | (1<<12) | (1<<10) | (1<<8) | (1<<6) | (1<<28))

#define MY_MINS ((1<<27) | (1<<25) | (1<<23) | (1<<21) | (1<<17) | (1<<15) | (1<<13) | (1<<11) | (1<<9) | (1<<7) | (1<<5) | (1<<1))

#define HOUR12 = (0x01)
#define HOUR1 = (0x01<<26)
#define HOUR2 = (1<<24)
#define HOUR3 = (1<<22)
#define HOUR4 = (1<<18)
#define HOUR5 = (1<<16)
#define HOUR6 = (1<<14)
#define HOUR7 = (1<<12)
#define HOUR8 = (1<<10)
#define HOUR9 = (1<<8)
#define HOUR10 = (1<<6)
#define HOUR11 = (1<<28)

#define MIN12 = (1<<27)
#define MIN1 = (1<<25)
#define MIN2 = (1<<23)
#define MIN3 = (1<<21)
#define MIN4 = (1<<17)
#define MIN5 = (1<<15)
#define MIN6 = (1<<13)
#define MIN7 = (1<<11)
#define MIN8 = (1<<9)
#define MIN9 = (1<<7)
#define MIN10 = (1<<5)
#define MIN11 = (1<<1)



void InitializeGPIO() {
    // 1. Reset GPIO port (the one(s) for pins that you will use)
    GPIOA->GPRCM.RSTCTL = (GPIO_RSTCTL_KEY_UNLOCK_W | GPIO_RSTCTL_RESETSTKYCLR_CLR | GPIO_RSTCTL_RESETASSERT_ASSERT);

    // 2. Enable power on LED GPIO port
    GPIOA->GPRCM.PWREN = (GPIO_PWREN_KEY_UNLOCK_W | GPIO_PWREN_ENABLE_ENABLE);

    delay_cycles(POWER_STARTUP_DELAY); // delay to enable GPIO to turn on and reset

    /* Code to initialize specific GPIO PIN */
    
    // PA0, 12Hour, 0x00000001, PINCM1
    IOMUX->SECCFG.PINCM[(IOMUX_PINCM1)] = (IOMUX_PINCM_PC_CONNECTED | ((uint32_t) 0x00000001));
    // PA26, 1Hour, 0x04000000, PINCM59
    IOMUX->SECCFG.PINCM[(IOMUX_PINCM59)] = (IOMUX_PINCM_PC_CONNECTED | ((uint32_t) 0x00000001));
    // PA24, 2Hour, 0x01000000, PINCM54
    IOMUX->SECCFG.PINCM[(IOMUX_PINCM54)] = (IOMUX_PINCM_PC_CONNECTED | ((uint32_t) 0x00000001));
    // PA22, 3Hour, 0x00400000, PINCM47
    IOMUX->SECCFG.PINCM[(IOMUX_PINCM47)] = (IOMUX_PINCM_PC_CONNECTED | ((uint32_t) 0x00000001));    
    // PA18, 4Hour, 0x00040000, PINCM40
    IOMUX->SECCFG.PINCM[(IOMUX_PINCM40)] = (IOMUX_PINCM_PC_CONNECTED | ((uint32_t) 0x00000001));
    // PA16, 5Hour, 0x00010000, PINCM38
    IOMUX->SECCFG.PINCM[(IOMUX_PINCM38)] = (IOMUX_PINCM_PC_CONNECTED | ((uint32_t) 0x00000001));    
    // PA14, 6Hour, 0x00004000, PINCM36
    IOMUX->SECCFG.PINCM[(IOMUX_PINCM36)] = (IOMUX_PINCM_PC_CONNECTED | ((uint32_t) 0x00000001));    
    // PA12, 7Hour, 0x00001000, PINCM34
    IOMUX->SECCFG.PINCM[(IOMUX_PINCM34)] = (IOMUX_PINCM_PC_CONNECTED | ((uint32_t) 0x00000001));    
    // PA10, 8Hour, 0x00000400, PINCM21
    IOMUX->SECCFG.PINCM[(IOMUX_PINCM21)] = (IOMUX_PINCM_PC_CONNECTED | ((uint32_t) 0x00000001));    
    // PA8, 9Hour, 0x00000100, PINCM19
    IOMUX->SECCFG.PINCM[(IOMUX_PINCM19)] = (IOMUX_PINCM_PC_CONNECTED | ((uint32_t) 0x00000001));    
    // PA6, 10Hour, 0x00000040, PINCM11
    IOMUX->SECCFG.PINCM[(IOMUX_PINCM11)] = (IOMUX_PINCM_PC_CONNECTED | ((uint32_t) 0x00000001));    
    // PA28, 11Hour, 0x10000000, PINCM3
    IOMUX->SECCFG.PINCM[(IOMUX_PINCM3)] = (IOMUX_PINCM_PC_CONNECTED | ((uint32_t) 0x00000001));


    // PA27, 12Minute, 0x08000000, PINCM60
    IOMUX->SECCFG.PINCM[(IOMUX_PINCM60)] = (IOMUX_PINCM_PC_CONNECTED | ((uint32_t) 0x00000001));    
    // PA25, 1Minute, 0x02000000, PINCM55
    IOMUX->SECCFG.PINCM[(IOMUX_PINCM55)] = (IOMUX_PINCM_PC_CONNECTED | ((uint32_t) 0x00000001));
    // PA23, 2Minute, 0x00800000, PINCM53
    IOMUX->SECCFG.PINCM[(IOMUX_PINCM53)] = (IOMUX_PINCM_PC_CONNECTED | ((uint32_t) 0x00000001));
    // PA21, 3Minute, 0x00200000, PINCM46
    IOMUX->SECCFG.PINCM[(IOMUX_PINCM46)] = (IOMUX_PINCM_PC_CONNECTED | ((uint32_t) 0x00000001));
    // PA17, 4Minute, 0x00020000, PINCM39
    IOMUX->SECCFG.PINCM[(IOMUX_PINCM39)] = (IOMUX_PINCM_PC_CONNECTED | ((uint32_t) 0x00000001));
    // PA15, 5Minute, 0x00008000, PINCM37
    IOMUX->SECCFG.PINCM[(IOMUX_PINCM37)] = (IOMUX_PINCM_PC_CONNECTED | ((uint32_t) 0x00000001));
    // PA13, 6Minute, 0x00002000, PINCM35
    IOMUX->SECCFG.PINCM[(IOMUX_PINCM35)] = (IOMUX_PINCM_PC_CONNECTED | ((uint32_t) 0x00000001));
    // PA11, 7Minute, 0x00000800, PINCM22
    IOMUX->SECCFG.PINCM[(IOMUX_PINCM22)] = (IOMUX_PINCM_PC_CONNECTED | ((uint32_t) 0x00000001));
    // PA9, 8Minute, 0x000000200, PINCM20
    IOMUX->SECCFG.PINCM[(IOMUX_PINCM20)] = (IOMUX_PINCM_PC_CONNECTED | ((uint32_t) 0x00000001));
    // PA7, 9Minute, 0x00000080, PINCM14
    IOMUX->SECCFG.PINCM[(IOMUX_PINCM14)] = (IOMUX_PINCM_PC_CONNECTED | ((uint32_t) 0x00000001));
    // PA5, 10Minute, 0x00000020, PINCM10
    IOMUX->SECCFG.PINCM[(IOMUX_PINCM10)] = (IOMUX_PINCM_PC_CONNECTED | ((uint32_t) 0x00000001));
    // PA1, 11Minute, 0x00000002, PINCM2
    IOMUX->SECCFG.PINCM[(IOMUX_PINCM2)] = (IOMUX_PINCM_PC_CONNECTED | ((uint32_t) 0x00000001));


    //GPIOA->DOUTSET31_0 = (0x00000000);
    //GPIOA->DOESET31_0 = (0x00000001); // PA0 is our output pin for the Led
}
