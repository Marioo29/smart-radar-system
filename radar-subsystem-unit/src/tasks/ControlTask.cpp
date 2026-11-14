
#include "ControlTask.h"

ControlTask::ControlTask(RadarFSM& fsm, RadarInputs& inputs,
                         Button& start, Button& stop, Button& reset)
    : fsm(fsm), inputs(inputs),
      startButton(start), stopButton(stop), resetButton(reset) {}

void ControlTask::tick() {
    // reading buttons
    inputs.startPressed = startButton.isPressed();
    inputs.stopPressed = stopButton.isPressed();
    inputs.resetPressed = resetButton.isPressed();

    fsm.step(inputs);

    inputs = RadarInputs{};
}
