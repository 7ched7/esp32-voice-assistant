#include <Arduino.h>
#include "config.h"
#include "system.h"
#include "intent_model.h"
#include "tfidf.h"

void setup() {
	initSystem();
	initMic();
	initDisplay();
	connectToWifi();  
	initTime();
	
	displayText("Press the button to talk");

	delay(1000);
}

void loop() {
	bool currentButtonState = digitalRead(BUTTON_PIN);

	if (lastButtonState == HIGH && currentButtonState == LOW) {
		if (!screenState) {
			displayText("Listening", "", "", 2);
			String base64Audio = recordAudio();

			displayText("Thinking", "", "", 2);
			String text = speechToText(base64Audio);

			std::vector<float> result_vector = tfidfVectorize(text);
			const int32_t predicted_index = intent_model_predict(result_vector.data(), VOCAB_SIZE);
			
			handleIntent(predicted_index);
		} else {
			displayText("Press the button to talk");
		}

		screenState = !screenState;
	}

	lastButtonState = currentButtonState;
	delay(100);
}