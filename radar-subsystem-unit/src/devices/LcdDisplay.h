#ifndef LCD_DISPLAY_H
#define LCD_DISPLAY_H

#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

class LcdDisplay {
private:
    LiquidCrystal_I2C lcd;
    uint8_t columns;
    bool enabled;

public:
    LcdDisplay(uint8_t address, uint8_t columns,
               uint8_t rows);

    void begin();
    void setEnabled(bool enabled);
    void showSector(int sector, float distance);
};

#endif
