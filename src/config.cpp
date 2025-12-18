#include "config.h"
#include <Wire.h>

// WIFI
const char* WIFI_SSID = "";
const char* WIFI_PASSWORD = "";

// NTP
const char* NTP_SERVER = "pool.ntp.org";
const long GMT_OFFSET = 3 * 3600;
const int DAYLIGHT_OFFSET = 0;

// URLS
const String OPENWEATHER_APIKEY = "";
const String CITY = "";
const String OPENWEATHER_URL = "https://api.openweathermap.org/data/2.5/weather?q=" + CITY + "&appid=" + OPENWEATHER_APIKEY;

const String GOOGLESTT_APIKEY = "";
const String GOOGLESTT_URL = "https://speech.googleapis.com/v1/speech:recognize?key=" + GOOGLESTT_APIKEY;

// BUTTON
const gpio_num_t BUTTON_PIN = GPIO_NUM_15;
bool lastButtonState = HIGH;
bool currentButtonState = HIGH;

// INMP441
const gpio_num_t I2S_MIC_SERIAL_CLOCK = GPIO_NUM_5;
const gpio_num_t I2S_MIC_LEFT_RIGHT_CLOCK = GPIO_NUM_18;
const gpio_num_t I2S_MIC_SERIAL_DATA = GPIO_NUM_17;
const i2s_port_t I2S_PORT = I2S_NUM_0;

const int SAMPLE_RATE = 16000;
const int RECORD_SECONDS = 3;
const int TOTAL_SAMPLES = SAMPLE_RATE * RECORD_SECONDS;

int32_t* i2sBuffer = nullptr;
int16_t* pcmBuffer = nullptr;

i2s_config_t i2s_config = {
  .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
  .sample_rate = SAMPLE_RATE,
  .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT,
  .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
  .communication_format = I2S_COMM_FORMAT_I2S_MSB,
  .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
  .dma_buf_count = 8,
  .dma_buf_len = 256,
  .use_apll = false
};

i2s_pin_config_t i2s_pin_config = {
  .bck_io_num = I2S_MIC_SERIAL_CLOCK,
  .ws_io_num = I2S_MIC_LEFT_RIGHT_CLOCK,
  .data_out_num = I2S_PIN_NO_CHANGE,
  .data_in_num = I2S_MIC_SERIAL_DATA
};

// SSD1306
const int SCREEN_WIDTH = 128;
const int SCREEN_HEIGHT = 64;
const int OLED_RESET = -1;
const uint8_t SCREEN_ADDRESS = 0x3C;
bool screenState = false;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);