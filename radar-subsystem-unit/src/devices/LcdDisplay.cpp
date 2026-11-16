#include "LcdDisplay.h"

LcdDisplay::LcdDisplay(uint8_t address,
                       uint8_t columns,
                       uint8_t rows)
    : lcd(address, columns, rows),
      columns(columns),
      enabled(false) {
}

void LcdDisplay::begin() {
    lcd.init();
    lcd.backlight();
    lcd.clear();
    enabled = true;
}

void LcdDisplay::setEnabled(bool value) {
    if (enabled == value) {
        return;
    }

    if (value) {
        lcd.display();
        lcd.backlight();
    } else {
        lcd.noBacklight();
        lcd.noDisplay();
    }

    enabled = value;
}

void LcdDisplay::showSector(int sector, float distance) {
    if (!enabled) {
        return;
    }

    lcd.setCursor(0, 0);
    for (int i = 0; i < columns; i++) {
        lcd.print(' ');
    }

    lcd.setCursor(0, 0);
    lcd.print("Sector: ");
    lcd.print(sector);

    lcd.setCursor(0, 1);
    for (int i = 0; i < columns; i++) {
        lcd.print(' ');
    }

    lcd.setCursor(0, 1);

    if (distance < 0) {
        lcd.print("No object");
    } else {
        lcd.print("Dist: ");
        lcd.print(distance * 100.0f, 1);
        lcd.print(" cm");
    }
}
