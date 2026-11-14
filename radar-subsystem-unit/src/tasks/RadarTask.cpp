#include "RadarTask.h"
#include <Arduino.h>

RadarTask::RadarTask(ServoMotor& motor, Sonar& sonar,
                     RadarFSM& fsm, RadarInputs& inputs)
    : motor(motor), sonar(sonar), fsm(fsm), inputs(inputs),
      positioned(false), currentSector(-1),
      direction(1), lastMoveTime(0) {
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

    // Wait
    if (millis() - lastMoveTime < SCAN_INTERVAL) {
        return;
    }

    int nextSector = currentSector + direction;

    // Reverse direction at  boundaries
    if (nextSector >= N_SECTORS || nextSector < 0) {
        direction = -direction;
        nextSector = currentSector + direction;
    }

    currentSector = nextSector;

    // Move to the centre of the sector
    int angle = 10 + currentSector * 20;
    motor.setPosition(angle);

    lastMoveTime = millis();
}
