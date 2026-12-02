#include <i2c_hal_port_1.h>
#include <driver/i2c_master.h>
#include <driver/gpio.h>
#include <esp_log.h>

// SCD41 on its own I²C bus (I2C_NUM_1), with the I²C master driver of ESP-IDF 5+ (the legacy driver/i2c.h is gone in
// ESP-IDF 6, and both drivers cannot be mixed: the generic firmware uses the new one on I2C_NUM_0).
#if defined CONFIG_TWOMES_SCD41_PROTO_HAT
#define SCD41_GPIO_SDA GPIO_NUM_25
#define SCD41_GPIO_SCL GPIO_NUM_26
#elif defined CONFIG_TWOMES_SCD41_CO2L
#define SCD41_GPIO_SDA GPIO_NUM_32
#define SCD41_GPIO_SCL GPIO_NUM_33
#endif

#define PORT_1_SPEED_HZ 40000
#define PORT_1_TIMEOUT_MS 100
#define PORT_1_MAX_DEVICES 4

static const char *TAG = "I2C1";
static i2c_master_bus_handle_t s_bus = NULL;
static struct
{
    uint8_t address;
    i2c_master_dev_handle_t handle;
} s_devices[PORT_1_MAX_DEVICES];
static int s_deviceCount = 0;

void i2c_hal_init_port_1() {
    if (s_bus != NULL)
        return;
    i2c_master_bus_config_t config = {
        .i2c_port = I2C_NUM_1,
        .sda_io_num = SCD41_GPIO_SDA,
        .scl_io_num = SCD41_GPIO_SCL,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    esp_err_t err = i2c_new_master_bus(&config, &s_bus);
    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "Could not create the I2C bus: %s", esp_err_to_name(err));
        s_bus = NULL;
    }
}

static i2c_master_dev_handle_t device(uint8_t address) {
    i2c_hal_init_port_1();
    if (s_bus == NULL)
        return NULL;
    for (int i = 0; i < s_deviceCount; i++)
        if (s_devices[i].address == address)
            return s_devices[i].handle;
    if (s_deviceCount >= PORT_1_MAX_DEVICES)
        return NULL;
    i2c_device_config_t config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = address,
        .scl_speed_hz = PORT_1_SPEED_HZ,
    };
    i2c_master_dev_handle_t handle = NULL;
    if (i2c_master_bus_add_device(s_bus, &config, &handle) != ESP_OK)
        return NULL;
    s_devices[s_deviceCount].address = address;
    s_devices[s_deviceCount].handle = handle;
    s_deviceCount++;
    return handle;
}

int32_t i2c_hal_read_port_1(void *handle, uint8_t address, uint8_t reg, uint8_t *buffer, uint16_t size) {
    (void)handle;
    i2c_master_dev_handle_t dev = device(address);
    if (dev == NULL)
        return ESP_FAIL;
    return i2c_master_transmit_receive(dev, &reg, 1, buffer, size, PORT_1_TIMEOUT_MS);
}

int32_t i2c_hal_write_port_1(void *handle, uint8_t address, uint8_t reg, const uint8_t *buffer, uint16_t size) {
    (void)handle;
    i2c_master_dev_handle_t dev = device(address);
    if (dev == NULL)
        return ESP_FAIL;
    uint8_t data[1 + 32];
    if (size > sizeof(data) - 1)
        return ESP_ERR_INVALID_SIZE;
    data[0] = reg;
    for (uint16_t i = 0; i < size; i++)
        data[1 + i] = buffer[i];
    return i2c_master_transmit(dev, data, 1 + size, PORT_1_TIMEOUT_MS);
}

// The new driver always ends a write with a stop. That is what the SCD41 datasheet asks anyway: command, stop, wait
// (the callers wait SCD41_WAIT_MS), then a separate read. sendStop is kept for the signature.
esp_err_t twomes_i2c_write_port_1(uint8_t address, uint8_t *buffer, uint8_t len, bool sendStop) {
    (void)sendStop;
    if (len == 0)
    {
        i2c_hal_init_port_1();
        return s_bus != NULL ? i2c_master_probe(s_bus, address, PORT_1_TIMEOUT_MS) : ESP_FAIL;
    }
    i2c_master_dev_handle_t dev = device(address);
    if (dev == NULL)
        return ESP_FAIL;
    return i2c_master_transmit(dev, buffer, len, PORT_1_TIMEOUT_MS);
}

esp_err_t twomes_i2c_read_port_1(uint8_t address, uint8_t *buffer, uint8_t len) {
    i2c_master_dev_handle_t dev = device(address);
    if (dev == NULL)
        return ESP_FAIL;
    return i2c_master_receive(dev, buffer, len, PORT_1_TIMEOUT_MS);
}
