#include "RadarFSM.h"

RadarFSM::RadarFSM(float d1, float d2)
    : D1(d1), D2(d2) {}

RadarState RadarFSM::getState() const {
    return state;
}

void RadarFSM::step(const RadarInputs& input) {
    switch (state) {

        case RadarState::IDLE:
            if (input.startPressed) {
                state = RadarState::WORKING;
            }
            break;

        case RadarState::WORKING:
            if (input.stopPressed) {
                state = RadarState::IDLE;
            }
            else if (input.objectDetected) {
                if (input.distance < D1) {
                    state = RadarState::ALARM;
                }
                else if (input.distance <= D2) {
                    state = RadarState::PRE_ALARM;
                }
            }
            break;

        case RadarState::PRE_ALARM:
            if (input.stopPressed) {
                state = RadarState::IDLE;
            }
            else if (input.objectDetected &&
                     input.distance < D1) {
                state = RadarState::ALARM;
            }
            else if (input.scanCompleted &&
                     !input.nearbyObjectSeen) {
                state = RadarState::WORKING;
            }
            break;

        case RadarState::ALARM:
            if (input.resetPressed) {
                state = RadarState::WORKING;
            }
            break;
    }
}
