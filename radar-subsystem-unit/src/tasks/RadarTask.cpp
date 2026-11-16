#include "RadarTask.h"
#include <Arduino.h>

RadarTask::RadarTask(ServoMotor& motor, Sonar& sonar,
                     Potentiometer& potentiometer,
                     TempSensor& tempSensor,
                     LcdDisplay& display,
                     SerialReporter& reporter,
                     RadarFSM& fsm, RadarInputs& inputs)
    : motor(motor),
      sonar(sonar),
      potentiometer(potentiometer),
      tempSensor(tempSensor),
      display(display),
      reporter(reporter),
      fsm(fsm),
      inputs(inputs),
      positioned(false),
      currentSector(-1),
      direction(1),
      lastMoveTime(0),
      nearbySeen(false),
      scannedSectorsMask(0) {

    for (int i = 0; i < N_SECTORS; i++) {
        distances[i] = NO_OBJ_DETECTED;
    }
}

float RadarTask::getSectorDistance(int index) const {
    if (index < 0 || index >= N_SECTORS) {
        return NO_OBJ_DETECTED;
    }

    return distances[index];
}

void RadarTask::tick() {
    RadarState state = fsm.getState();

    // Turn off the LCD while the radar is idle
    display.setEnabled(state != RadarState::IDLE);

    // IDLE: disable the servo
    if (state == RadarState::IDLE) {
        if (motor.isOn()) {
            motor.off();
        }

        positioned = false;
        nearbySeen = false;
        scannedSectorsMask = 0;
        return;
    }

    // ALARM: manual servo control
    if (state == RadarState::ALARM) {
        if (!motor.isOn()) {
            motor.on();
        }

        int value = potentiometer.readValue();
        int angle = map(value, 0, 1023, 0, 180);

        motor.setPosition(angle);

        positioned = false;
        nearbySeen = false;
        scannedSectorsMask = 0;
        return;
    }

    // WORKING / PRE_ALARM: initial positioning
    if (!positioned) {
        if (!motor.isOn()) {
            motor.on();
        }

        motor.setPosition(0);

        currentSector = -1;
        direction = 1;
        lastMoveTime = millis();
        nearbySeen = false;
        scannedSectorsMask = 0;
        positioned = true;
        return;
    }

    // Select scanning speed
    unsigned long scanInterval =
        (state == RadarState::PRE_ALARM)
            ? PRE_ALARM_INTERVAL
            : WORKING_INTERVAL;

    if (millis() - lastMoveTime < scanInterval) {
        return;
    }

    // Measure distance in the current sector
    if (currentSector >= 0) {
        float temperature = tempSensor.getTemperature();
        sonar.setTemperature(temperature);

        float distance = sonar.getDistance();

        distances[currentSector] = distance;

        display.showSector(currentSector + 1, distance);
        reporter.sendSector(currentSector + 1, distance);


        bool detected = (distance != NO_OBJ_DETECTED);

        if (detected) {
            // Keep the closest detection until ControlTask processes it
            if (!inputs.objectDetected || distance < inputs.distance) {
                inputs.distance = distance;
            }

            inputs.objectDetected = true;

            if (distance <= 0.40f) {
                nearbySeen = true;
            }
        }

        // Mark current sector as measured
        scannedSectorsMask |= (1U << currentSector);

        // All nine sectors must have been measured
        const unsigned int allSectorsMask =
            (1U << N_SECTORS) - 1U;


        if (scannedSectorsMask == allSectorsMask) {
            if (inputs.scanCompleted) {
                // Preserve any nearby detection in a pending scan event
                inputs.nearbyObjectSeen =
                    inputs.nearbyObjectSeen || nearbySeen;
            } else {
                inputs.scanCompleted = true;
                inputs.nearbyObjectSeen = nearbySeen;
            }

            scannedSectorsMask = 0;
            nearbySeen = false;
        }
    }

    // Calculate next sector
    int nextSector = currentSector + direction;

    // Reverse direction at the boundaries
    if (nextSector >= N_SECTORS || nextSector < 0) {
        direction = -direction;
        nextSector = currentSector + direction;
    }

    currentSector = nextSector;

    // Move servo to next sector
    int angle = 10 + currentSector * 20;
    motor.setPosition(angle);

    lastMoveTime = millis();
}
