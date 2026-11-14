#include <Arduino.h>
#include "model/RadarState.h"

RadarState currentState = RadarState::IDLE;

void setup() {
    Serial.begin(115200);
}

void loop() {

}
