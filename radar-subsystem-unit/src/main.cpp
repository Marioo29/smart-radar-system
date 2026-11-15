#include <Arduino.h>
#include "kernel/Scheduler.h"
#include "model/RadarFSM.h"
#include "tasks/ControlTask.h"
#include "devices/ButtonImpl.h"
#include "devices/Led.h"
#include "tasks/RadarTask.h"
#include "devices/ServoMotorImpl.h"
#include "devices/Sonar.h"
#include "devices/Potentiometer.h"
#include "devices/TempSensorTMP36.h"
#include "devices/LcdDisplay.h"

#define START_PIN 2
#define STOP_PIN 3
#define RESET_PIN 4
#define ON_LED_PIN 5
#define ALARM_LED_PIN 6
#define SONAR_ECHO_PIN 7
#define SONAR_TRIG_PIN 8
#define SERVO_PIN 9

Scheduler scheduler;
RadarFSM radarFSM(15.0f, 40.0f);
RadarInputs radarInputs;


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

    // Radar hw
    static ServoMotorImpl motor(SERVO_PIN);
    static Sonar sonar(
        SONAR_ECHO_PIN,
        SONAR_TRIG_PIN,
        25000L
    );

    static Potentiometer potentiometer(A0);
    static TempSensorTMP36 tempSensor(A1);

    static LcdDisplay lcd(0x27, 16, 2);
    lcd.begin();

    // tasks
    static ControlTask controlTask(
        radarFSM, radarInputs,
        startButton, stopButton, resetButton,
        onLed, alarmLed
    );

    static RadarTask radarTask(
        motor, sonar, potentiometer, tempSensor,
        lcd, radarFSM, radarInputs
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
}
