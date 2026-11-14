#include "Potentiometer.h"
#include <Arduino.h>

Potentiometer::Potentiometer(int pin)
    : pin(pin) {
}

int Potentiometer::readValue() const {
    return analogRead(pin);
}
