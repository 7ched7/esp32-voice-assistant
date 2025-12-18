#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "config.h"
#include "system.h"

void handleTime() {
	struct tm timeinfo;
	if (!getLocalTime(&timeinfo)) {
		displayText("An error occured while retrieving the time information");
		return;
	}

	char dateString[20];
	char timeString[20];

	strftime(dateString, sizeof(dateString), "%A, %B %d %Y", &timeinfo);
	strftime(timeString, sizeof(timeString), "%H:%M", &timeinfo);

	displayText(String(dateString), String(timeString), "", 1, 2);
}

void handleWeather() {
	if (WiFi.status() != WL_CONNECTED) {
		displayText("WiFi not connected");
		return;
	}

	HTTPClient http;

	http.begin(OPENWEATHER_URL);

	int httpCode = http.GET();
	if (httpCode != HTTP_CODE_OK) {
		displayText("An error occured while retrieving the weather information", String(httpCode));
		return;
	}

	StaticJsonDocument<2048> doc;
	DeserializationError err = deserializeJson(doc, http.getString());

	if (err) {
		displayText("JSON Parse Error");
		return;
	}

	const char* description = doc["weather"][0]["description"];
	float kelvinTemp = doc["main"]["temp"];
	float celciusTemp = kelvinTemp - 273.15;
	int humidity = doc["main"]["humidity"];

	http.end();
	
	displayText(
		"Weather: " + String(description), 
		String(celciusTemp, 1) + " C", 
		"Humidity: " + String(humidity) + "%",
		1,
		2,
		1
	);
}