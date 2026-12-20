#include "core/bus_HAL.h"
#include "core/powerSave.h"
#include "core/utils.h"
#include "hal/bright/bright.h"
#include "hal/device.h"
#include <Arduino.h>
#include <interface.h>

namespace {
constexpr gpio_num_t PIN_SD_CLK  = GPIO_NUM_18;
constexpr gpio_num_t PIN_SD_MISO = GPIO_NUM_8;
constexpr gpio_num_t PIN_SD_MOSI = GPIO_NUM_17;
constexpr gpio_num_t PIN_SD_CS   = GPIO_NUM_3;

constexpr gpio_num_t PIN_IR_TX   = GPIO_NUM_5;
constexpr gpio_num_t PIN_IR_RX   = GPIO_NUM_4;

constexpr gpio_num_t PIN_PN532_SDA = GPIO_NUM_47;
constexpr gpio_num_t PIN_PN532_SCL = GPIO_NUM_48;

constexpr gpio_num_t PIN_RF_SCK  = GPIO_NUM_13;
constexpr gpio_num_t PIN_RF_MOSI = GPIO_NUM_12;
constexpr gpio_num_t PIN_RF_MISO = GPIO_NUM_11;
constexpr gpio_num_t PIN_NRF_CE  = GPIO_NUM_21;
constexpr gpio_num_t PIN_NRF_CSN = GPIO_NUM_14;
constexpr gpio_num_t PIN_CC_CSN  = GPIO_NUM_46; // Warning: GPIO46 is input-only strapping pin on ESP32-S3

constexpr int PIN_BTN_OK    = 0;
constexpr int PIN_BTN_DOWN  = 40;
constexpr int PIN_BTN_RIGHT = 38;
constexpr int PIN_BTN_LEFT  = 39;
constexpr int PIN_BTN_UP    = 41;
} // namespace

void _setup_gpio() {
    bruceConfigPins.irTx = PIN_IR_TX;
    bruceConfigPins.irRx = PIN_IR_RX;
    bruceConfigPins.rotation = 1;
    bruceConfigPins.badusb_bus = {GPIO_NUM_NC, GPIO_NUM_NC};

    // SD Card SPI bus (shared CLK/MOSI with TFT on your wiring; verify CS timing)
    bruceConfigPins.SDCARD_bus = {PIN_SD_CLK, PIN_SD_MISO, PIN_SD_MOSI, PIN_SD_CS};

    // Generic / RF SPI bus (CC1101 + NRF24)
    bruceConfigPins.outer_bus = {PIN_RF_SCK, PIN_RF_MISO, PIN_RF_MOSI, PIN_NRF_CSN};

    // PN532 I2C/bus pins
    bruceConfigPins.PN532_bus = {PIN_PN532_SCL, PIN_PN532_SDA, GPIO_NUM_NC, GPIO_NUM_NC};

    // Keep NRF24 CE/CSN inactive until driver initializes
    pinMode(PIN_NRF_CE, OUTPUT);
    digitalWrite(PIN_NRF_CE, LOW);
    pinMode(PIN_NRF_CSN, OUTPUT);
    digitalWrite(PIN_NRF_CSN, HIGH);

    // Physical switches (active-low assumed if wired to GND with pullup)
    pinMode(PIN_BTN_OK, INPUT_PULLUP);
    pinMode(PIN_BTN_DOWN, INPUT_PULLUP);
    pinMode(PIN_BTN_RIGHT, INPUT_PULLUP);
    pinMode(PIN_BTN_LEFT, INPUT_PULLUP);
    pinMode(PIN_BTN_UP, INPUT_PULLUP);
}

void _post_setup_gpio() {
    hal_bright_attach(TFT_BL);
    hal_bright_set(TFT_BL, 100);
}

void _setBrightness(uint8_t brightval) {
    hal_bright_set(TFT_BL, brightval);
}

void InputHandler(void) {
    // Physical switch polling hooks into Bruce input system if your firmware build expects it.
    // If your branch already polls buttons inside hal/inputs, keep this lightweight to avoid double reads.
    (void)PIN_BTN_OK;
    (void)PIN_BTN_DOWN;
    (void)PIN_BTN_RIGHT;
    (void)PIN_BTN_LEFT;
    (void)PIN_BTN_UP;
}

void powerOff() {}

void checkReboot() {}
