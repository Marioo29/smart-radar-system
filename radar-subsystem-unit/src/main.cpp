
#include <Arduino.h>

#include "kernel/Scheduler.h"
#include "model/RadarFSM.h"

#include "tasks/ControlTask.h"
#include "tasks/RadarTask.h"

#include "devices/ButtonImpl.h"
#include "devices/Led.h"
#include "devices/ServoMotorImpl.h"
#include "devices/Sonar.h"
#include "devices/Potentiometer.h"
#include "devices/TempSensorTMP36.h"
#include "devices/LcdDisplay.h"

#include "communication/SerialReporter.h"
#include "power/IdleSleep.h"

// Pin configuration
#define START_PIN 2
#define STOP_PIN 3
#define RESET_PIN 4

#define ON_LED_PIN 5
#define ALARM_LED_PIN 6

#define SONAR_ECHO_PIN 7
#define SONAR_TRIG_PIN 8
#define SERVO_PIN 9

// Shared components
Scheduler scheduler;
RadarFSM radarFSM(0.15f, 0.40f);
RadarInputs radarInputs;
IdleSleep idleSleep;

void setup() {
    Serial.begin(115200);

    // Buttons
    static ButtonImpl startButton(START_PIN);
    static ButtonImpl stopButton(STOP_PIN);
    static ButtonImpl resetButton(RESET_PIN);

    // LEDs
    static Led onLed(ON_LED_PIN);
    static Led alarmLed(ALARM_LED_PIN);

    onLed.switchOff();
    alarmLed.switchOff();

    // Radar hardware
    static ServoMotorImpl motor(SERVO_PIN);

    static Sonar sonar(
        SONAR_ECHO_PIN,
        SONAR_TRIG_PIN,
        25000L
    );

    // Analog devices
    static Potentiometer potentiometer(A0);
    static TempSensorTMP36 tempSensor(A1);

    // LCD
    static LcdDisplay lcd(0x27, 16, 2);
    lcd.begin();

    // Serial communication
    static SerialReporter reporter;

    // Tasks
    static ControlTask controlTask(
        radarFSM, radarInputs,
        startButton, stopButton, resetButton,
        onLed, alarmLed,
        reporter
    );

    static RadarTask radarTask(
        motor, sonar, potentiometer, tempSensor,
        lcd, reporter, radarFSM, radarInputs
    );

    // Scheduler
    scheduler.init(50);

    controlTask.init(50);
    radarTask.init(50);

    scheduler.addTask(&controlTask);
    scheduler.addTask(&radarTask);
}

void loop() {
    scheduler.schedule();

    if (radarFSM.getState() == RadarState::IDLE) {
        // Complete pending serial transmissions before sleeping
        Serial.flush();

        // Sleep until START wakes the microcontroller
        if (idleSleep.waitForStart()) {
            radarInputs.startPressed = true;
        }
    }
}
