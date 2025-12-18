#ifndef SYSTEM_H
#define SYSTEM_H

void displayText(
	const String& line1 = "", 
	const String& line2 = "", 
	const String& line3 = "", 
	int size1 = 1, 
	int size2 = 1,
	int size3 = 1
);
void initSystem();
void initMic();
void initDisplay();
void initTime();
void connectToWifi();
String recordAudio();
String speechToText(String base64_audio);
void handleIntent(int32_t predicted_index);

#endif