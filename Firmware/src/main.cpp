#include <Arduino.h>
#include <WiFi.h>
#include "Config.h"
#include "GlassController.h"
#include "PowerMonitor.h"
#include "WebServerManager.h"
#include "OTA_Manager.h"

void setup() {
  Serial.begin(115200);

  initGlassController();
  initPowerMonitor();

  // Connecting to Wi-Fi
  WiFi.mode(WIFI_STA);
  if (!WiFi.config(local_ip, gateway, subnet, primaryDNS)) {
    Serial.println("STA Failed to configure");
  }
  
  Serial.print("Connecting to: ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
    Serial.print(".");
    Serial.print(".");
  }

  Serial.println("\nWiFi connected.");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  
  // Initializing Web Server
  initWebServer();
  
  // Initializing OTA
  initOTA();

  // Connecting to NTP server
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  printLocalTime();
}

void loop() {
  // Processing HTTP requests
  handleWebServer();

  // Updating OTA
  handleOTA();

  // Updating NTP date & time structure
  updateDateTime();

  // Reading voltage sensors
  float voltage = readCircuitVoltage();

  // Running automatic threshold switching
  updateGlassAutomation(voltage);
}