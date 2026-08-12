#include "PowerMonitor.h"
#include "Config.h"

float valeurCapteurCircuit = 0;
float tensionCircuit = 0;

void initPowerMonitor() {
  pinMode(brocheCapteurCircuit, INPUT);
  analogReadResolution(10);
}

float readCircuitVoltage() {
  valeurCapteurCircuit = analogRead(brocheCapteurCircuit);
  tensionCircuit = (valeurCapteurCircuit / 1023.0) * 3.3 * convertisseurCircuit * correctionErreurCircuit;
  Serial.print("tension Circuit: ");
  Serial.println(tensionCircuit);
  return tensionCircuit;
}

void printLocalTime() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    Serial.println("Failed to obtain time");
    return;
  }
  Serial.println(&timeinfo, "%A, %B %d %Y %H:%M:%S");
}

void updateDateTime() {
  time_t t = time(NULL);
  tm* timePtr = localtime(&t);
  
  printLocalTime();
  
  annee = timePtr->tm_year + 1900;
  mois = timePtr->tm_mon + 1;
  jour = timePtr->tm_mday;
  heure = timePtr->tm_hour;
  minute = timePtr->tm_min;
  secondes = timePtr->tm_sec;

  Serial.println(annee);
  Serial.println(mois);
  Serial.println(jour);
  Serial.println(heure);
  Serial.println(minute);
  Serial.println(secondes);
  Serial.println(t);
}