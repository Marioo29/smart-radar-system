#include "SerialReporter.h"
#include <Arduino.h>

void SerialReporter::sendState(RadarState state) {
    Serial.print("STATE,");

    switch (state) {
        case RadarState::IDLE:
            Serial.println("IDLE");
            break;

        case RadarState::WORKING:
            Serial.println("WORKING");
            break;

        case RadarState::PRE_ALARM:
            Serial.println("PRE_ALARM");
            break;

        case RadarState::ALARM:
            Serial.println("ALARM");
            break;
    }
}

void SerialReporter::sendSector(int sector, float distance) {
    Serial.print("SECTOR,");
    Serial.print(sector);
    Serial.print(",");
    Serial.println(distance, 3);
}
