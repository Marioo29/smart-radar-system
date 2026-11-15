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
      nearbySeen(false) {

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

    // IDLE: disable the servo
    if (state == RadarState::IDLE) {
        if (motor.isOn()) {
            motor.off();
        }

        positioned = false;
        nearbySeen = false;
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
        positioned = true;
        return;
    }

    // Select scanning speed
    unsigned long scanInterval =
        (state == RadarState::PRE_ALARM)
            ? PRE_ALARM_INTERVAL
            : WORKING_INTERVAL;

    // Wait before the next measurement and movement
    if (millis() - lastMoveTime < scanInterval) {
        return;
    }

    // Measure distance in the current sector
    if (currentSector >= 0) {
        // Calibrate the sonar
        float temperature = tempSensor.getTemperature();
        sonar.setTemperature(temperature);

        float distance = sonar.getDistance();

        // Store measurement
        distances[currentSector] = distance;

        // Update LCD
        display.showSector(currentSector + 1, distance);

        // Send measurement to PC
        reporter.sendSector(currentSector + 1, distance);

        // Share measurement with ControlTask
        inputs.objectDetected = (distance != NO_OBJ_DETECTED);
        inputs.distance = distance;

        // Track nearby objects during the sweep
        if (inputs.objectDetected && distance <= 0.40f) {
            nearbySeen = true;
        }
    }

    // Calculate next sector
    int nextSector = currentSector + direction;

    // Reverse direction at the boundaries
    if (nextSector >= N_SECTORS || nextSector < 0) {
        inputs.scanCompleted = true;
        inputs.nearbyObjectSeen = nearbySeen;

        nearbySeen = false;

        direction = -direction;
        nextSector = currentSector + direction;
    }

    currentSector = nextSector;

    // Move servo to the next sector
    int angle = 10 + currentSector * 20;
    motor.setPosition(angle);

    lastMoveTime = millis();
}
