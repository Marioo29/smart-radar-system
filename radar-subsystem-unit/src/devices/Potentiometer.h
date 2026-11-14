#ifndef POTENTIOMETER_H
#define POTENTIOMETER_H

class Potentiometer {
private:
    int pin;

public:
    explicit Potentiometer(int pin);

    int readValue() const;
};

#endif
