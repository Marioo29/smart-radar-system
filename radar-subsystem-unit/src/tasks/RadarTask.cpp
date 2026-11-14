#include "RadarTask.h"
#include <Arduino.h>

RadarTask::RadarTask(ServoMotor& motor, Sonar& sonar,
                     RadarFSM& fsm, RadarInputs& inputs)
    : motor(motor), sonar(sonar), fsm(fsm), inputs(inputs),
      positioned(false), currentSector(-1),
      direction(1), lastMoveTime(0),
        nearbySeen(false) {
    for (int i = 0; i < N_SECTORS; i++) {
        distances[i] = NO_OBJ_DETECTED;
    }
}

void RadarTask::tick() {
    RadarState state = fsm.getState();

    if (state == RadarState::IDLE) {
        if (motor.isOn()) {
            motor.off();
        }

        positioned = false;
        return;
    }

    if (state == RadarState::ALARM) {
        // tbc
        positioned = false;
        return;
    }

    // Initial positioning at 0 degrees
    if (!positioned) {
        if (!motor.isOn()) {
            motor.on();
        }

        motor.setPosition(0);

        currentSector = -1;
        direction = 1;
        lastMoveTime = millis();
        positioned = true;
        return;
    }

    // select scanning interval by current state
    unsigned long scanInterval =
        (state == RadarState::PRE_ALARM)
            ? PRE_ALARM_INTERVAL
            : WORKING_INTERVAL;

    // wait
    if (millis() - lastMoveTime < scanInterval) {
        return;
    }

    // misuro distanza prima di passare al prossimo settore
    if (currentSector >= 0) {
        float distance = sonar.getDistance();

        distances[currentSector] = distance;
        inputs.objectDetected = (distance != NO_OBJ_DETECTED);
        inputs.distance = distance;

        if (inputs.objectDetected && distance <= 0.40f) {
            nearbySeen = true;
        }
    }

    int nextSector = currentSector + direction;

    if (nextSector >= N_SECTORS || nextSector < 0) {

        // a full sweep has been completed
        inputs.scanCompleted = true;
        inputs.nearbyObjectSeen = nearbySeen;

        //next sweep:
        nearbySeen = false;

        direction = -direction;
        nextSector = currentSector + direction;
    }

    currentSector = nextSector;

    // Move to the centre of the sector
    int angle = 10 + currentSector * 20;
    motor.setPosition(angle);

    lastMoveTime = millis();
}

float RadarTask::getSectorDistance(int index) const {
    if (index < 0 || index >= N_SECTORS) {
        return NO_OBJ_DETECTED;
    }

    return distances[index];
}
