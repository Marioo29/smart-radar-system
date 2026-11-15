#include "TempSensorTMP36.h"
#include <Arduino.h>

TempSensorTMP36::TempSensorTMP36(int pin)
    : pin(pin) {
}

float TempSensorTMP36::getTemperature() {
    int value = analogRead(pin);

    // Convert ADC reading to voltage (Arduino Uno, 5V reference)
    float voltage = value * 5.0f / 1023.0f;

    // TMP36: 500 mV at 0°C, 10 mV per °C
    return (voltage - 0.5f) / 0.01f;
}
