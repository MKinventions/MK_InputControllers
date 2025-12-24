#include "rotaryEncoder.h"

#define LED_PIN 5

RotaryEncoder encoder(11, 10, 0, 255);  // A, B, min, max

void setup() {
    Serial.begin(9600);
    pinMode(LED_PIN, OUTPUT);
    encoder.begin();
}

void loop() {
    encoder.update();

    uint8_t pwmValue = encoder.getScaledValue(0, 255, CLOCKWISE);
    analogWrite(LED_PIN, pwmValue);

    if (encoder.getDirection() != ENCODER_NONE) {
        Serial.print("Raw: ");
        Serial.print(encoder.getRawValue());
        Serial.print("  PWM: ");
        Serial.println(pwmValue);
    }
}
