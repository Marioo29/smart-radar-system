#ifndef CONTROL_TASK_H
#define CONTROL_TASK_H

#include "kernel/Task.h"
#include "model/RadarFSM.h"

class ControlTask : public Task {
private:
    RadarFSM& fsm;
    RadarInputs& inputs;

public:
    ControlTask(RadarFSM& fsm, RadarInputs& inputs);

    void tick() override;
};

#endif
