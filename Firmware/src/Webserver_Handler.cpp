#include "WebServer_Handler.h"
#include "Config.h"
#include "GlassController.h"
#include "PowerMonitor.h"

WebServer server(80);

void initWebServer() {
  server.on("/", handle_OnConnect);
  server.on("/mos1on", handle_vitreHautOn);
  server.on("/mos1off", handle_vitreHautOff);
  server.on("/mos2on", handle_vitreBasOn);
  server.on("/mos2off", handle_vitreBasOff);
  server.on("/getEtatBatterie", handle_getEtatBatterie);
  server.on("/getEtatVitreHaut", handle_getEtatVitreHaut);
  server.on("/getEtatVitreBas", handle_getEtatVitreBas);
  server.on("/modeAutoon", handle_modeAutoOn);
  server.on("/modeAutooff", handle_modeAutoOff);
  server.on("/gettensioncircuit", handle_getTensionCircuit);
  server.on("/getdateetheure", handle_displayDateAndTime);

  server.onNotFound(handle_NotFound);
  server.begin();
  Serial.println("HTTP server started");
}

void handleWebServer() {
  server.handleClient();
}

void handle_OnConnect() {
  VitreHautStatus = LOW;
  VitreBasStatus = LOW;
  BatterieStatus = LOW;
  modeAutoStatus = HIGH;
  tensionCircuit = 0;
  Serial.println("Vitre Haut Status: OFF | Vitre Bas Status: OFF | Charge Batterie: OFF | Mode Auto: ON");
  server.send(200, "text/html", SendHTML(VitreHautStatus, VitreBasStatus, modeAutoStatus)); 
}

void handle_NotFound() {
  server.send(404, "text/plain", "Not found");
}

void handle_modeAutoOn() {
  modeAutoStatus = HIGH;
  Serial.println("Mode Auto: ON");
  server.send(200, "text/html", SendHTML(VitreHautStatus, VitreBasStatus, true));
} 

void handle_modeAutoOff() {
  modeAutoStatus = LOW;
  Serial.print(modeAutoStatus);
  Serial.println("Mode Auto: OFF");
  server.send(200, "text/html", SendHTML(VitreHautStatus, VitreBasStatus, false));
}

void handle_vitreHautOn() {
  VitreHautStatus = HIGH;
  Serial.println("Vitre Haut Status: ON");
  server.send(200, "text/html", SendHTML(true, VitreBasStatus, modeAutoStatus)); 
}

void handle_vitreHautOff() {
  VitreHautStatus = LOW;
  Serial.println("Vitre Haut Status: OFF");
  server.send(200, "text/html", SendHTML(false, VitreBasStatus, modeAutoStatus)); 
}

void handle_vitreBasOn() {
  VitreBasStatus = HIGH;
  Serial.println("Vitre Bas Status: ON");
  server.send(200, "text/html", SendHTML(VitreHautStatus, true, modeAutoStatus)); 
}

void handle_vitreBasOff() {
  VitreBasStatus = LOW;
  Serial.println("Vitre Bas Status: OFF");
  server.send(200, "text/html", SendHTML(VitreHautStatus, false, modeAutoStatus)); 
}

void handle_getEtatBatterie() {
  Afficher_etatBatterie();
  String json = "{\"etatBatterie\": \"" + etatBatterie + "\"}";
  server.send(200, "application/json", json); 
}

void handle_getEtatVitreHaut() {
  Afficher_etatVitreHaut();
  String json = "{\"etatVitreHaut\": \"" + etatVitreHaut + "\"}";
  server.send(200, "application/json", json);
}

void handle_getEtatVitreBas() {
  Afficher_etatVitreBas();
  String json = "{\"etatVitreBas\": \"" + etatVitreBas + "\"}";
  server.send(200, "application/json", json);
}

void handle_getTensionCircuit() {
  String json = "{\"tensionCircuit\": " + String(tensionCircuit) + "}";
  server.send(200, "application/json", json);
}

void handle_displayDateAndTime() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    Serial.println("Failed to obtain time");
    return;
  }
  String json = "{\"Date\": \"" + String(timeinfo.tm_mday) + "/" + String(timeinfo.tm_mon + 1) + "/" + String(timeinfo.tm_year + 1900) + 
                "\", \"Heure\": \"" + String(timeinfo.tm_hour) + "h : " + String(timeinfo.tm_min) + "m : " + String(timeinfo.tm_sec) + "s\"}";
  server.send(200, "application/json", json);
}

String SendHTML(uint8_t mos1stat, uint8_t mos2stat, uint8_t modeAuto) {
  String ptr = "<!DOCTYPE html> <html>\n";
  ptr += "<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0, user-scalable=no\">\n";
  ptr += "<title>LED Control</title>\n";
  ptr += "<style>html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;}\n";
  ptr += "body{background-color: #C7C7C7;margin-top: 50px;} h1 {color: #F00E0E;margin: 50px auto 30px;} h3 {color: #444444;margin-bottom: 50px;} h5 {color: #F00E0E;margin-bottom: 20px;}\n";
  ptr += ".button {display: block;width: 80px;background-color: #1C1818;border: none;color: red;padding: 13px 30px;text-decoration: none;font-size: 25px;margin: 0px auto 35px;cursor: pointer;border-radius: 4px;}\n";
  ptr += ".button-on {background-color: #1C1818;}\n";
  ptr += ".button-on:active {background-color: #1C1818;}\n";
  ptr += ".button-off {background-color: #595858;}\n";
  ptr += ".button-off:active {background-color: #595858;}\n";
  ptr += "p {font-size: 14px;color: #444444;margin-bottom: 10px;}\n";
  ptr += "</style>\n";
  ptr += "<script>\n";
  ptr += "setInterval(function() {\n";
  ptr += "  fetch('/gettensioncircuit')\n";
  ptr += "    .then(response => response.json())\n";
  ptr += "    .then(data => {\n";
  ptr += "      document.getElementById('tensionCircuit').innerText = data.tensionCircuit.toFixed(2) + ' V';\n";
  ptr += "    });\n";
  ptr += "  fetch('/getdateetheure')\n";
  ptr += "    .then(response => response.json())\n";
  ptr += "    .then(data => {\n";
  ptr += "      document.getElementById('Date').innerText = data.Date;\n";
  ptr += "      document.getElementById('Heure').innerText = data.Heure;\n";
  ptr += "    });\n";
  ptr += "  fetch('/getEtatBatterie')\n";
  ptr += "    .then(response => response.json())\n";
  ptr += "    .then(data => {\n";
  ptr += "      document.getElementById('etatBatterie').innerText = data.etatBatterie;\n"; // Fixed JSON field bug
  ptr += "    });\n";
  ptr += "  fetch('/getEtatVitreHaut')\n";
  ptr += "    .then(response => response.json())\n";
  ptr += "    .then(data => {\n";
  ptr += "      document.getElementById('etatVitreHaut').innerText = data.etatVitreHaut;\n"; // Fixed JSON field bug
  ptr += "    });\n";
  ptr += "  fetch('/getEtatVitreBas')\n";
  ptr += "    .then(response => response.json())\n";
  ptr += "    .then(data => {\n";
  ptr += "      document.getElementById('etatVitreBas').innerText = data.etatVitreBas;\n"; // Fixed JSON field bug
  ptr += "    });\n";
  ptr += "}, 1000);\n";
  ptr += "</script>\n";
  ptr += "</head>\n";
  ptr += "<body>\n";
  ptr += "<h1>Phlox Web Server</h1>\n";
  ptr += "<h3>Controle Vitres</h3>\n";
  ptr += "<h5>Date: <span id=\"Date\">" + String(jour) + "/" + String(mois) + "/" + String(annee) + "</span></h5>";
  ptr += "<h5>Heure: <span id=\"Heure\">" + String(heure) + "h : " + String(minute) + "m : " + String(secondes) + "s</span></h5>\n";
  ptr += "<h5>Tension Circuit: <span id=\"tensionCircuit\">" + String(tensionCircuit, 2) + " V</span></h5>\n";

  if (modeAuto) {
    ptr += "<p>Mode Auto: ON</p><a class=\"button button-off\" href=\"/modeAutooff\">OFF</a>\n";
  } else {
    ptr += "<p>Mode Auto: OFF</p><a class=\"button button-on\" href=\"/modeAutoon\">ON</a>\n";
  }

  ptr += "<p>Vitre Haut Status: <span id=\"etatVitreHaut\">" + etatVitreHaut + "</span><p>";
  ptr += "<p>Vitre Bas Status: <span id=\"etatVitreBas\">" + etatVitreBas + "</span><p>";
  ptr += "<p>Charge Batterie: <span id=\"etatBatterie\">" + etatBatterie + "</span><p>";

  ptr += "<h5>Mode Manuel</h5>\n";

  if (mos1stat) {
    ptr += "<p>Vitre Haut Status: ON</p><a class=\"button button-off\" href=\"/mos1off\">OFF</a>\n";
  } else {
    ptr += "<p>Vitre Haut Status: OFF</p><a class=\"button button-on\" href=\"/mos1on\">ON</a>\n";
  }

  if (mos2stat) {
    ptr += "<p>Vitre Bas Status: ON</p><a class=\"button button-off\" href=\"/mos2off\">OFF</a>\n";
  } else {
    ptr += "<p>Vitre Bas Status: OFF</p><a class=\"button button-on\" href=\"/mos2on\">ON</a>\n";
  }

  ptr += "</body>\n";
  ptr += "</html>\n";
  return ptr;
}