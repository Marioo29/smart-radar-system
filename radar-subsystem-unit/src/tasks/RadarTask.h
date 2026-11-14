#ifndef RADAR_TASK_H
#define RADAR_TASK_H

#include "kernel/Task.h"
#include "model/RadarFSM.h"
#include "devices/ServoMotor.h"
#include "devices/Sonar.h"

class RadarTask : public Task {
private:
    ServoMotor& motor;
    Sonar& sonar;
    RadarFSM& fsm;
    RadarInputs& inputs;
    bool positioned;

public:
    RadarTask(ServoMotor& motor, Sonar& sonar,
              RadarFSM& fsm, RadarInputs& inputs);

    void tick() override;
};

#endif
