#include "RadarTask.h"

RadarTask::RadarTask(ServoMotor& motor, Sonar& sonar,
                     RadarFSM& fsm, RadarInputs& inputs)
    : motor(motor), sonar(sonar), fsm(fsm), inputs(inputs) {
}

void RadarTask::tick() {
    // Radar behaviour will be implemented here
}
