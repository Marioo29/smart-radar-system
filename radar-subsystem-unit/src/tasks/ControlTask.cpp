
#include "ControlTask.h"

ControlTask::ControlTask(
    RadarFSM& fsm,
    RadarInputs& inputs,
    Button& startButton,
    Button& stopButton,
    Button& resetButton,
    Light& onLed,
    Light& alarmLed,
    SerialReporter& reporter
)
    : fsm(fsm),
      inputs(inputs),
      startButton(startButton),
      stopButton(stopButton),
      resetButton(resetButton),
      onLed(onLed),
      alarmLed(alarmLed),
      blinkTicks(0),
      alarmLedOn(false),
      reporter(reporter),
      lastReportedState(RadarState::IDLE),
      stateReported(false) {
}

void ControlTask::tick() {
    // Read buttons
    inputs.startPressed =
        inputs.startPressed || startButton.isPressed();
    inputs.stopPressed = stopButton.isPressed();
    inputs.resetPressed = resetButton.isPressed();

    // Update the FSM
    fsm.step(inputs);

    RadarState currentState = fsm.getState();

    // Report initial state and subsequent transitions
    if (!stateReported ||
        currentState != lastReportedState) {

        reporter.sendState(currentState);

        lastReportedState = currentState;
        stateReported = true;
    }

    // Update LEDs according to the current state
    switch (currentState) {

        case RadarState::IDLE:
            onLed.switchOff();
            alarmLed.switchOff();

            blinkTicks = 0;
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
            alarmLedOn = false;
            break;

        case RadarState::ALARM:
            onLed.switchOn();

            // Blink red LED at 2 Hz
            // Task period: 50 ms
            // Toggle every 5 ticks = 250 ms
            blinkTicks++;

            if (blinkTicks >= 5) {
                blinkTicks = 0;
                alarmLedOn = !alarmLedOn;
            }

            if (alarmLedOn) {
                alarmLed.switchOn();
            } else {
                alarmLed.switchOff();
            }
            break;
    }

    // Clear events after processing
    inputs = RadarInputs{};
}
