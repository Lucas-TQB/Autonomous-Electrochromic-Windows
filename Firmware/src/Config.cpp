#include "Config.h"

// Wi-Fi Credentials
const char* ssid = "YOURWIFI";
const char* password = "YOURWIFIPASSWORD";

// Web Server & Static IP Configuration
IPAddress local_ip(192, 168, 1, 100);
IPAddress gateway(192, 168, 1, 1);
IPAddress subnet(255, 255, 255, 0);
IPAddress primaryDNS(8, 8, 8, 8);

// NTP Server Configuration
const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 3600;     // UTC + 2 (1 * 60 * 60)
const int daylightOffset_sec = 3600; // Winter daylight offset

// Global Date and Time Variables
int annee = 0;
int mois = 0;
int jour = 0;
int heure = 0;
int minute = 0;
int secondes = 0;

// LED Pins
const int blueLED = 21;
const int greenLED = 22;
const int redLED = 23;
const int blinkDelay = 1000;

// MOSFET Actuator Pins
uint8_t vitreHaut = 26;
uint8_t vitreBas = 25;
uint8_t batterie = 13;
uint8_t uselessMosfet = 12;

// Analog Sensor Pins & Constants
const int brocheCapteurCircuit = 35;
const int convertisseurCircuit = 24 - 1.2631578947;
const float correctionErreurCircuit = 0.84049587;

// Threshold Voltages (in Volts)
const int tlumaxEte = 34.5; 
const int tlumaxHiver = 30;