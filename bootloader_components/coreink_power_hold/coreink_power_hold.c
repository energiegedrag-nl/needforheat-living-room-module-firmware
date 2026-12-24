// M5Stack CoreInk: keep the power on after a short press on the power button.
//
// On battery the button powers the module only while it is pressed; the firmware must then drive GPIO12 high. The
// application does that after the bootloader has loaded and verified its 1.8 MB image, so after a short press the
// module was off again before it (24-12-2026: nothing happened until the button was held longer).
//
// v2.0.0-rc.7 took GPIO12 at every start and was reverted: a restart while the power went down took the power again.
// So only here: after a power-on, and with the button really pressed. While the power goes down the button can look
// pressed too (powerpin.c in the generic firmware), so it must stay low for HOLD_CHECK_MS. The RTC alarm pulls the same
// line low, so a start by the alarm may be held early as well, which is fine.
//
// GPIO12 is also the flash voltage strap (MTDI), which is latched at reset, before this code runs.

#include <stdbool.h>

#include "esp_rom_gpio.h"
#include "esp_rom_sys.h"
#include "sdkconfig.h"
#include "soc/gpio_reg.h"
#include "soc/gpio_sig_map.h"
#include "soc/io_mux_reg.h"
#include "soc/reset_reasons.h"
#include "soc/soc.h"

// Referenced by "-u bootloader_hooks_include" so that the linker keeps this file.
void bootloader_hooks_include(void) {}

#if CONFIG_IDF_TARGET_ESP32

#define POWER_HOLD_GPIO 12
#define POWER_BUTTON_GPIO 27
#define HOLD_CHECK_MS 30

static bool button_pressed(void)
{
    esp_rom_gpio_pad_select_gpio(POWER_BUTTON_GPIO);
    PIN_INPUT_ENABLE(IO_MUX_GPIO27_REG);
    esp_rom_gpio_pad_pullup_only(POWER_BUTTON_GPIO); // else a released button floats
    esp_rom_delay_us(1000);
    bool pressed = true;
    for (int i = 0; i < HOLD_CHECK_MS && pressed; i++)
    {
        esp_rom_delay_us(1000);
        pressed = (REG_READ(GPIO_IN_REG) & BIT(POWER_BUTTON_GPIO)) == 0;
    }
    REG_CLR_BIT(IO_MUX_GPIO27_REG, FUN_PU); // as found; the application sets it again
    return pressed;
}

void bootloader_after_init(void)
{
    if (esp_rom_get_reset_reason(0) != RESET_REASON_CHIP_POWER_ON || !button_pressed())
        return;
    // Level first, then enable the output: no low glitch on the hold pin. The application keeps it high.
    REG_WRITE(GPIO_OUT_W1TS_REG, BIT(POWER_HOLD_GPIO));
    esp_rom_gpio_pad_select_gpio(POWER_HOLD_GPIO);
    esp_rom_gpio_connect_out_signal(POWER_HOLD_GPIO, SIG_GPIO_OUT_IDX, false, false);
    REG_WRITE(GPIO_ENABLE_W1TS_REG, BIT(POWER_HOLD_GPIO));
}

#endif
