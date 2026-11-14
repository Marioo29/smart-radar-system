#include "ControlTask.h"

ControlTask::ControlTask(
    RadarFSM& fsm, RadarInputs& inputs,
    Button& start, Button& stop, Button& reset,
    Light& onLed, Light& alarmLed)
    : fsm(fsm), inputs(inputs),
      startButton(start), stopButton(stop),
      resetButton(reset),
      onLed(onLed), alarmLed(alarmLed),
      blinkTicks(0), alarmLedOn(false) {}

void ControlTask::tick() {

    // read buttons
    inputs.startPressed = startButton.isPressed();
    inputs.stopPressed = stopButton.isPressed();
    inputs.resetPressed = resetButton.isPressed();

    RadarState oldState = fsm.getState();

    // FSM exe
    fsm.step(inputs);

    RadarState state = fsm.getState();

    // Control LED with current state
    switch (state) {

        case RadarState::IDLE:
            onLed.switchOff();
            alarmLed.switchOff();
            blinkTicks = 1;
            alarmLedOn = false;
            break;

        case RadarState::WORKING:
            onLed.switchOn();
            alarmLed.switchOff();
            blinkTicks = 0;
            alarmLedOn = false;
            break;

        case RadarState::PRE_ALARM:
            onLed.switchOn();
            alarmLed.switchOn();
            blinkTicks = 0;
            alarmLedOn = true;
            break;

        case RadarState::ALARM:
            onLed.switchOn();

            if (oldState != RadarState::ALARM) {
                blinkTicks = 0;
                alarmLedOn = true;
                alarmLed.switchOn();
            } else {
                blinkTicks++;

                if (blinkTicks > 5) {
                    blinkTicks = 0;
                    alarmLedOn = !alarmLedOn;

                    if (alarmLedOn)
                        alarmLed.switchOn();
                    else
                        alarmLed.switchOff();
                }
            }
            break;
    }

    inputs = RadarInputs{};
}
