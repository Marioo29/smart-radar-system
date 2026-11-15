#ifndef SERIAL_REPORTER_H
#define SERIAL_REPORTER_H

#include "model/RadarState.h"

class SerialReporter {
public:
    void sendState(RadarState state);
    void sendSector(int sector, float distance);
};

#endif
