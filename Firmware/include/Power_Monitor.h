#ifndef POWER_MONITOR_H
#define POWER_MONITOR_H

#include <Arduino.h>
#include "time.h"

extern float valeurCapteurCircuit;
extern float tensionCircuit;

void initPowerMonitor();
float readCircuitVoltage();
void printLocalTime();
void updateDateTime();

#endif // POWER_MONITOR_H