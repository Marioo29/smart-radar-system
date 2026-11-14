#include <Arduino.h>
#include "kernel/Scheduler.h"
#include "model/RadarFSM.h"
#include "tasks/ControlTask.h"
#include "devices/ButtonImpl.h"
#include "devices/Led.h"

#define START_PIN 2
#define STOP_PIN 3
#define RESET_PIN 4
#define ON_LED_PIN 5
#define ALARM_LED_PIN 6


Scheduler scheduler;
RadarFSM radarFSM(15.0f, 40.0f);
RadarInputs radarInputs;

void setup() {
    Serial.begin(115200);

    static ButtonImpl startButton(START_PIN);
    static ButtonImpl stopButton(STOP_PIN);
    static ButtonImpl resetButton(RESET_PIN);

    static Led onLed(ON_LED_PIN);
    static Led alarmLed(ALARM_LED_PIN);

    // Initially: both LEDs are off
    onLed.switchOff();
    alarmLed.switchOff();

    static ControlTask controlTask(
        radarFSM, radarInputs,
        startButton, stopButton, resetButton,
        onLed, alarmLed
    );

    scheduler.init(50);

    controlTask.init(50);
    scheduler.addTask(&controlTask);
}

void loop() {
    scheduler.schedule();
}
