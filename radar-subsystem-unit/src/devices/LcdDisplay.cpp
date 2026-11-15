#include "LcdDisplay.h"

LcdDisplay::LcdDisplay(uint8_t address,
                       uint8_t columns,
                       uint8_t rows)
    : lcd(address, columns, rows),
      columns(columns) {
}

void LcdDisplay::begin() {
    lcd.init();
    lcd.backlight();
    lcd.clear();
}

void LcdDisplay::showSector(int sector, float distance) {
    // First row: sector number
    lcd.setCursor(0, 0);
    for (int i = 0; i < columns; i++) {
        lcd.print(' ');
    }

    lcd.setCursor(0, 0);
    lcd.print("Sector: ");
    lcd.print(sector);

    // Second row: object detection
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
