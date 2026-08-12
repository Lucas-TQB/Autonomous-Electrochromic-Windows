#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>
#include <WiFi.h>

// Wi-Fi Credentials
extern const char* ssid;
extern const char* password;

// Web Server & Static IP Configuration
extern IPAddress local_ip;
extern IPAddress gateway;
extern IPAddress subnet;
extern IPAddress primaryDNS;

// NTP Server Configuration
extern const char* ntpServer;
extern const long gmtOffset_sec;
extern const int daylightOffset_sec;

// Global Date and Time Variables
extern int annee;
extern int mois;
extern int jour;
extern int heure;
extern int minute;
extern int secondes;

// LED Pins
extern const int blueLED;
extern const int greenLED;
extern const int redLED;
extern const int blinkDelay;

// MOSFET Actuator Pins
extern uint8_t vitreHaut;
extern uint8_t vitreBas;
extern uint8_t batterie;
extern uint8_t uselessMosfet;

// Analog Sensor Pins & Constants
extern const int brocheCapteurCircuit;
extern const int convertisseurCircuit;
extern const float correctionErreurCircuit;

// Threshold Voltages
extern const int tlumaxEte; 
extern const int tlumaxHiver;

#endif // CONFIG_H