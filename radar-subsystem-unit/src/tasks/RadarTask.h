#ifndef RADAR_TASK_H
#define RADAR_TASK_H

#include "kernel/Task.h"
#include "model/RadarFSM.h"
#include "devices/ServoMotor.h"
#include "devices/Sonar.h"
#include "devices/Potentiometer.h"
#include "devices/TempSensor.h"
#include "devices/LcdDisplay.h"
#include "communication/SerialReporter.h"

class RadarTask : public Task {
private:
    static constexpr int N_SECTORS = 9;
    static constexpr unsigned long WORKING_INTERVAL = 400;
    static constexpr unsigned long PRE_ALARM_INTERVAL = 200;

    ServoMotor& motor;
    Sonar& sonar;
    Potentiometer& potentiometer;
    TempSensor& tempSensor;
    LcdDisplay& display;
    SerialReporter& reporter;
    RadarFSM& fsm;
    RadarInputs& inputs;

    bool positioned;
    int currentSector;
    int direction;
    unsigned long lastMoveTime;

    float distances[N_SECTORS];
    bool nearbySeen;

    // Tracks which sectors have been measured
    unsigned int scannedSectorsMask;

public:
    RadarTask(ServoMotor& motor, Sonar& sonar,
              Potentiometer& potentiometer,
              TempSensor& tempSensor,
              LcdDisplay& display,
              SerialReporter& reporter,
              RadarFSM& fsm, RadarInputs& inputs);

    void tick() override;

    float getSectorDistance(int index) const;
};

#endif
