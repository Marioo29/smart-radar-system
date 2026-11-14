#ifndef RADAR_FSM_H
#define RADAR_FSM_H

#include "RadarState.h"

struct RadarInputs {
    bool startPressed = false;
    bool stopPressed = false;
    bool resetPressed = false;

    bool objectDetected = false;
    float distance = 0;

    bool scanCompleted = false;
    bool nearbyObjectSeen = false;
};

class RadarFSM {
private:
    RadarState state = RadarState::IDLE;

    const float D1;
    const float D2;

public:
    RadarFSM(float d1, float d2);

    RadarState getState() const;
    void step(const RadarInputs& input);
};

#endif
