#ifndef WEB_SERVER_HANDLER_H
#define WEB_SERVER_HANDLER_H

#include <WebServer.h>

extern WebServer server;

void initWebServer();
void handleWebServer();

// HTTP Handler Declarations
void handle_OnConnect();
void handle_vitreHautOn(); 
void handle_vitreHautOff(); 
void handle_vitreBasOn(); 
void handle_vitreBasOff(); 
void handle_modeAutoOn();
void handle_modeAutoOff();  
void handle_NotFound();
void handle_getTensionCircuit();
void handle_displayDateAndTime();

// Endpoint JSON Status Handlers
void handle_getEtatBatterie();
void handle_getEtatVitreHaut();
void handle_getEtatVitreBas();

String SendHTML(uint8_t mos1stat, uint8_t mos2stat, uint8_t modeAuto);

#endif // WEB_SERVER_HANDLER_H