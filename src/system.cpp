#include <WiFi.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <driver/i2s.h>
#include <base64.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "config.h"
#include "action.h"
#include "tfidf.h"

void displayText(
	const String& line1 = "",
	const String& line2 = "",
	const String& line3 = "",
	int size1 = 1,
	int size2 = 1,
	int size3 = 1
) {
	display.clearDisplay();
	display.setTextColor(WHITE);
	
	display.setTextSize(size1);
	display.setCursor(0, 10);
	display.println(line1);
	
	display.setTextSize(size2);
	display.setCursor(0, 30);
	display.println(line2);
	
	display.setTextSize(size3);
	display.setCursor(0, 50);
	display.println(line3);
	
	display.display(); 
}

void initSystem() {
	Serial.begin(115200);
	pinMode(BUTTON_PIN, INPUT_PULLUP);	
	i2sBuffer = (int32_t*) malloc(512 * sizeof(int32_t));
	pcmBuffer = (int16_t*) malloc(TOTAL_SAMPLES * sizeof(int16_t));

	if (!i2sBuffer || !pcmBuffer) {
		displayText("Malloc failed");
		while (1);
	}
}

void initMic() {
	i2s_driver_install(I2S_PORT, &i2s_config, 0, NULL);
	i2s_set_pin(I2S_PORT, &i2s_pin_config);
}

void initDisplay() {
	if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
		displayText("SSD1306 allocation failed");
		for(;;);
	}
	display.clearDisplay();
}

void initTime() {
	configTime(GMT_OFFSET, DAYLIGHT_OFFSET, NTP_SERVER);
}

void connectToWifi() {
	WiFi.mode(WIFI_STA);
	WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
	displayText("Connecting to WiFi...");
	while (WiFi.status() != WL_CONNECTED) {
		delay(500);
	}
	displayText("WiFi OK!");
}

String recordAudio() {
	size_t bytesRead;
	int pcmIndex = 0;

	while (pcmIndex < TOTAL_SAMPLES) {
		i2s_read(I2S_PORT, i2sBuffer, 512*sizeof(i2sBuffer), &bytesRead, portMAX_DELAY);

		int samplesRead = bytesRead / sizeof(int32_t);

		for (int i = 0; i < samplesRead && pcmIndex < TOTAL_SAMPLES; i++) {
			pcmBuffer[pcmIndex++] = (int16_t)(i2sBuffer[i] >> 14);
		}
	}

	return base64::encode((uint8_t*) pcmBuffer, TOTAL_SAMPLES * sizeof(int16_t));
}

String speechToText(String base64Audio) {
	HTTPClient http;
	
	http.begin(GOOGLESTT_URL);
	http.addHeader("Content-Type", "application/json");
	
	String json = "{";
	json += "\"config\":{";
	json += "\"encoding\":\"LINEAR16\",";
	json += "\"sampleRateHertz\":16000,";
	json += "\"languageCode\":\"en-US\"},";
	json += "\"audio\":{\"content\":\"";
	json += base64Audio;
	json += "\"}}";

	int httpCode = http.POST(json);
	if (httpCode != HTTP_CODE_OK) {
		displayText("An error occured while converting speech to text", String(httpCode));
		return "";
	}

	String response = http.getString();

	http.end();

	StaticJsonDocument<2048> resDoc;
	DeserializationError err = deserializeJson(resDoc, response);

	if (err) {
		displayText("JSON Parse Error");
		return "";
	}

	JsonArray results = resDoc["results"].as<JsonArray>();
	if (results.isNull() || results.size() == 0) {
		return "";
	}

	JsonArray alternatives = results[0]["alternatives"].as<JsonArray>();
	if (alternatives.isNull() || alternatives.size() == 0 || !alternatives[0].containsKey("transcript")) {
		return "";
	}

	const char* text = alternatives[0]["transcript"];
	return String(text);
}

void handleIntent(int32_t predicted_index) {
	switch ((Intent)predicted_index) {
		case TIME:
			handleTime();
			break;

		case WEATHER:
			handleWeather();
			break;

		case NONSENSE:
			displayText("I did not understand", ":(", "", 1, 2);
			break;

		default:
			displayText("Unknown intent");
			break;
	}
}