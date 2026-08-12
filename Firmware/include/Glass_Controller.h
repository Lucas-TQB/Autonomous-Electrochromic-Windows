#ifndef GLASS_CONTROLLER_H
#define GLASS_CONTROLLER_H

#include <Arduino.h>

// Global System States
extern bool VitreHautStatus;
extern bool VitreBasStatus;
extern bool BatterieStatus;
extern bool modeAutoStatus;

extern String etatBatterie;
extern String etatVitreHaut;
extern String etatVitreBas;

// Function Declarations
void initGlassController();
void updateGlassAutomation(float tensionCircuit);

// LED Helper Handlers
void handle_redBlinkOn(); 
void handle_redBlinkOff(); 
void handle_blueBlinkOn(); 
void handle_blueBlinkOff();

// State Sync Handlers
void Afficher_etatBatterie(); 
void Afficher_etatVitreHaut();  
void Afficher_etatVitreBas(); 

#endif // GLASS_CONTROLLER_H