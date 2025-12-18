#ifndef CONFIG_H
#define CONFIG_H

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <driver/i2s.h>

// WIFI
extern const char* WIFI_SSID;
extern const char* WIFI_PASSWORD;

// NTP
extern const char* NTP_SERVER;
extern const long GMT_OFFSET;
extern const int DAYLIGHT_OFFSET;

// URLS
extern const String OPENWEATHER_APIKEY;
extern const String OPENWEATHER_URL;
extern const String GOOGLESTT_APIKEY;
extern const String GOOGLESTT_URL;

// BUTTON
extern const gpio_num_t BUTTON_PIN;
extern bool lastButtonState;
extern bool currentButtonState;

// INMP441
extern const gpio_num_t I2S_MIC_SERIAL_CLOCK;
extern const gpio_num_t I2S_MIC_LEFT_RIGHT_CLOCK;
extern const gpio_num_t I2S_MIC_SERIAL_DATA;
extern const i2s_port_t I2S_PORT;

extern const int SAMPLE_RATE;
extern const int RECORD_SECONDS;
extern const int TOTAL_SAMPLES;

extern int32_t* i2sBuffer;
extern int16_t* pcmBuffer;

extern i2s_config_t i2s_config;
extern i2s_pin_config_t i2s_pin_config;

// SSD1306
extern const int SCREEN_WIDTH;
extern const int SCREEN_HEIGHT;
extern const int OLED_RESET;
extern const uint8_t SCREEN_ADDRESS;
extern bool screenState;

extern Adafruit_SSD1306 display;

#endif