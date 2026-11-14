
#include "RadarTask.h"

RadarTask::RadarTask(ServoMotor& motor, Sonar& sonar,
                     RadarFSM& fsm, RadarInputs& inputs)
    : motor(motor), sonar(sonar), fsm(fsm), inputs(inputs),
      positioned(false) {
}

void RadarTask::tick() {
    RadarState state = fsm.getState();

    if (state == RadarState::IDLE) {
        if (motor.isOn()) {
            motor.off();
        }
        positioned = false;
        return;
    }

    if (state == RadarState::ALARM) {
        // tbc..
        positioned = false;
        return;
    }

    // WORKING or PRE_ALARM
    if (!positioned) {
        if (!motor.isOn()) {
            motor.on();
        }

        motor.setPosition(10);
        positioned = true;
    }
}
