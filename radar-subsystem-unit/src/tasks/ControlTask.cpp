#include "ControlTask.h"

ControlTask::ControlTask(RadarFSM& fsm, RadarInputs& inputs)
    : fsm(fsm), inputs(inputs) {}

void ControlTask::tick() {
    fsm.step(inputs);
    inputs = RadarInputs{};

}
