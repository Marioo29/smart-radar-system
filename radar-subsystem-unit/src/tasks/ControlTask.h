#ifndef CONTROL_TASK_H
#define CONTROL_TASK_H

#include "kernel/Task.h"
#include "model/RadarFSM.h"
#include "devices/Button.h"

class ControlTask : public Task {
private:
    RadarFSM& fsm;
    RadarInputs& inputs;

    Button& startButton;
    Button& stopButton;
    Button& resetButton;

public:
    ControlTask(RadarFSM& fsm, RadarInputs& inputs,
                Button& start, Button& stop, Button& reset);

    void tick() override;
};

#endif
