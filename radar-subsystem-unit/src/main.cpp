#include <Arduino.h>
#include "kernel/Scheduler.h"
#include "model/RadarFSM.h"
#include "tasks/ControlTask.h"

Scheduler scheduler;

RadarFSM radarFSM(15.0f, 40.0f);
RadarInputs radarInputs;

ControlTask controlTask(radarFSM, radarInputs);

void setup() {
    Serial.begin(115200);

    scheduler.init(50);
    controlTask.init(50);
    scheduler.addTask(&controlTask);
}

void loop() {
    scheduler.schedule();
}
