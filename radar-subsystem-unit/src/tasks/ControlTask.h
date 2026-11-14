#ifndef CONTROL_TASK_H
#define CONTROL_TASK_H

#include "kernel/Task.h"
#include "model/RadarFSM.h"
#include "devices/Button.h"
#include "devices/Light.h"

class ControlTask : public Task {
private:
    RadarFSM& fsm;
    RadarInputs& inputs;

    Button& startButton;
    Button& stopButton;
    Button& resetButton;

    Light& onLed;
    Light& alarmLed;

    int blinkTicks;
    bool alarmLedOn;

public:
    ControlTask(RadarFSM& fsm, RadarInputs& inputs,
                Button& start, Button& stop, Button& reset,
                Light& onLed, Light& alarmLed);

    void tick() override;
};

#endif
