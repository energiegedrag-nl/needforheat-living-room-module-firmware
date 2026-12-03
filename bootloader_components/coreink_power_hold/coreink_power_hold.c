// M5Stack CoreInk: take the power hold pin (GPIO12) as early as possible.
//
// On battery the CoreInk is switched on by the power button, USB or the BM8563 RTC alarm (INT pulls PWR_TRIG low).
// The firmware must then drive GPIO12 high to keep the power switch (Q4) on. Until this commit the application did
// that, after the ROM and the 2nd-stage bootloader (which on ESP-IDF 6 also verifies the 1.7 MB app image).
// An NFH developer found in 2022 that a CoreInk woken by its RTC did not come up when GPIO12 was taken too late
// (community.m5stack.com/topic/4472). Doing it in bootloader_before_init() takes it within a few milliseconds.
//
// GPIO12 is also the VDD_SDIO strap (MTDI); the strap is latched at reset, before this code runs, so driving it high
// here does not change the flash voltage. The application keeps the level: gpio_config() leaves the output latch
// alone and powerpin_set() writes 1 again.

#include "esp_rom_gpio.h"
#include "soc/gpio_reg.h"
#include "soc/gpio_sig_map.h"
#include "soc/soc.h"

#if CONFIG_IDF_TARGET_ESP32

#define COREINK_POWER_HOLD_GPIO 12

// Referenced by "-u bootloader_hooks_include" so that the linker keeps this file.
void bootloader_hooks_include(void) {}

void bootloader_before_init(void)
{
    // Level first, then enable the output: no low glitch on the hold pin.
    REG_WRITE(GPIO_OUT_W1TS_REG, BIT(COREINK_POWER_HOLD_GPIO));
    esp_rom_gpio_pad_select_gpio(COREINK_POWER_HOLD_GPIO);
    esp_rom_gpio_connect_out_signal(COREINK_POWER_HOLD_GPIO, SIG_GPIO_OUT_IDX, false, false);
    REG_WRITE(GPIO_ENABLE_W1TS_REG, BIT(COREINK_POWER_HOLD_GPIO));
}

#endif
