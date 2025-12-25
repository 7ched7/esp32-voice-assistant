# ESP32 Voice-Controlled Assistant

This project presents a voice-controlled system built on an ESP32 microcontroller, combining cloud-based speech-to-text with on-device intent understanding. The system captures spoken input, interprets user intent locally using a built-in machine learning model, and performs predefined actions.

## Quick Start
Follow these steps to get your assistant up and running:
1. **Project Setup**:
Clone the repository and open the project folder with PlatformIO

2. **Install Libraries**:
Make sure the following libraries are installed in your environment:
- Adafruit SSD1306
- Adafruit GFX Library
- ArduinoJson

3. **Configure Credentials**:
Set the following values ​​in `config.cpp`:
- WiFi SSID
- WiFi password
- Required API keys

4. **Flash The ESP32**:
Connect your board and upload

## Hardware Setup

![ESP32 Voice Assistant](images/project.jpg)

### Components
- ESP32-S3-DevKitC-1 microcontroller
- INMP441 I2S digital microphone
- SSD1306 OLED display
- Push button

### Pin Connections

| Component | ESP32 Pin |
| --- | --- |
| INMP441 WS | GPIO 18 |
| INMP441 SD | GPIO 17 |
| INMP441 SCK | GPIO 5 |
| OLED SDA | GPIO 8 |
| OLED SCL | GPIO 9 |
| Button | GPIO 15 |

> Pin assignments may vary depending on your board configuration

## Features
- Voice recording using INMP441 I2S microphone
- Google Speech-to-Text API 
- On-device intent recognition model
- Real-time data retrieval from public APIs
- Output visualization on SSD1306 OLED display

## Edge ML

This project uses [emlearn](https://github.com/emlearn/emlearn) to convert a trained ML model into pure C code that can run directly on the ESP32.

### Model Pipeline
1. Text preprocessing
2. TF-IDF vectorization
3. Random forest classifier
4. C code generation
5. Embedded inference on ESP32

## System Flow

```mermaid
flowchart LR
    A(Push Button) --> B(INMP441 Microphone)
    B --> C(Speech-to-Text API)
    C --> D(Intent Recognition Model)
    D --> E(Action)
```

## Adding New Intents & Actions
### Add a New Intent

1. Add training phrases to the CSV dataset in the format:
```csv
text,label
```
2. Train the intent recognition model
3. Export TF-IDF vectors and parameters into `tfidf.h`
4. Convert the trained model to C using `emlearn`
5. Place the generated model into the `src/` directory

### Add a New Action

1. Create your logic in `action.cpp` and declare it in `action.h`
```cpp
// action.cpp
void handleLightOn() {
    digitalWrite(LED_PIN, HIGH); 
}
```

2. Link the predicted intent to your function inside the `handleIntent()`
```cpp
// system.cpp
void handleIntent(int32_t predicted_index) {
    switch ((Intent)predicted_index) {
        case LIGHT_ON:
            handleLightOn();
            break;
        default:
            displayText("Unknown intent");
            break;
    }
}
```

## Privacy & Performance
This system is designed with both privacy and performance in mind. Audio data is transmitted to the cloud only for speech-to-text processing and is not stored or reused beyond that purpose. After transcription, all intent recognition and decision logic are performed entirely on the ESP32 device, ensuring low latency and reduced reliance on continuous network connectivity. Voice capture is explicitly triggered by a physical button, preventing unintended listening and giving the user full control over when audio is recorded. As a future improvement, fully offline speech-to-text processing can be explored to further enhance privacy, reduce cloud dependency, and enable completely independent operation.

## License
[MIT](LICENSE)