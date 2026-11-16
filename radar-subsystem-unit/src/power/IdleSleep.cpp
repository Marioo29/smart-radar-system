#include "IdleSleep.h"

#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/sleep.h>

static volatile bool startWakeEvent = false;

// Pin Change Interrupt for START button (D2)
ISR(PCINT2_vect) {
    if (PIND & _BV(PD2)) {
        startWakeEvent = true;
    }
}

bool IdleSleep::waitForStart() {
    cli();

    startWakeEvent = false;

    // START already pressed
    if (PIND & _BV(PD2)) {
        sei();
        return true;
    }

    // Enable interrupt on D2 (PCINT18)
    PCMSK2 |= _BV(PCINT18);
    PCIFR = _BV(PCIF2);
    PCICR |= _BV(PCIE2);

    // Deep sleep, as in Lab Activity 03
    set_sleep_mode(SLEEP_MODE_PWR_DOWN);
    sleep_enable();

    // Avoid losing a press just before sleeping
    if (!(PIND & _BV(PD2))) {
        sei();
        sleep_cpu();
        cli();
    }

    sleep_disable();

    bool pressed = startWakeEvent || (PIND & _BV(PD2));

    // Disable wake-up interrupt
    PCMSK2 &= ~_BV(PCINT18);

    if (PCMSK2 == 0) {
        PCICR &= ~_BV(PCIE2);
    }

    sei();

    return pressed;
}
