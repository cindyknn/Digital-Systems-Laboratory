#ifndef initialize_leds_include
#define initialize_leds_include

typedef struct {
 int pin_number; /* PAx → x */
 int iomux; /* PINCMx index */
} pin_config_t;

extern pin_config_t hour_leds[12];
extern pin_config_t minute_leds[12];

int led_mask; // to remember which pins are output

void InitializeGPIO();

#endif /* initialize_leds_include */
