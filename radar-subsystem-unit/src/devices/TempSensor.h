#ifndef TEMP_SENSOR_H
#define TEMP_SENSOR_H

class TempSensor {
public:
    virtual float getTemperature() = 0;
    virtual ~TempSensor() = default;
};

#endif
