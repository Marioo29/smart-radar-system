#ifndef TEMP_SENSOR_TMP36_H
#define TEMP_SENSOR_TMP36_H

#include "TempSensor.h"

class TempSensorTMP36 : public TempSensor {
private:
    int pin;

public:
    explicit TempSensorTMP36(int pin);

    float getTemperature() override;
};

#endif
