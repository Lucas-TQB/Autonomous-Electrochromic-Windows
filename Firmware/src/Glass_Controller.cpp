#include "GlassController.h"
#include "Config.h"

// Initialize States
bool VitreHautStatus = LOW;
bool VitreBasStatus = LOW;
bool BatterieStatus = LOW;
bool modeAutoStatus = HIGH;

String etatBatterie = "OFF";
String etatVitreHaut = "OFF";
String etatVitreBas = "OFF";

void initGlassController() {
  pinMode(blueLED, OUTPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(vitreHaut, OUTPUT);
  pinMode(vitreBas, OUTPUT);
  pinMode(batterie, OUTPUT);
  pinMode(uselessMosfet, OUTPUT);

  digitalWrite(blueLED, LOW);
  digitalWrite(greenLED, HIGH);
  digitalWrite(redLED, LOW);
  digitalWrite(vitreHaut, LOW);
  digitalWrite(vitreBas, LOW);
  digitalWrite(batterie, LOW);
  digitalWrite(uselessMosfet, HIGH);
}

void handle_redBlinkOn() {
  digitalWrite(redLED, HIGH);
  delay(blinkDelay);
  digitalWrite(redLED, LOW);
  delay(blinkDelay);
}

void handle_redBlinkOff() {
  digitalWrite(redLED, LOW);
}

void handle_blueBlinkOn() {
  digitalWrite(blueLED, HIGH);
  delay(blinkDelay);
  digitalWrite(blueLED, LOW);
  delay(blinkDelay);
}

void handle_blueBlinkOff() {
  digitalWrite(blueLED, LOW);
}

void Afficher_etatBatterie() {
  if (BatterieStatus == HIGH) {
    etatBatterie = "ON";
    Serial.println("Charge Batterie: ON");
    Serial.println(BatterieStatus);
  } else {
    etatBatterie = "OFF";
    Serial.println("Charge Batterie: OFF");
  }
}

void Afficher_etatVitreHaut() {
  if (VitreHautStatus == HIGH) {
    etatVitreHaut = "ON";
    Serial.println("Vitre Haut Status: ON");
    Serial.println(VitreHautStatus);
  } else {
    etatVitreHaut = "OFF";
    Serial.println("Vitre Haut Status: OFF");
  }
}

void Afficher_etatVitreBas() {
  if (VitreBasStatus == HIGH) {
    etatVitreBas = "ON";
    Serial.println("Vitre Bas Status: ON");
  } else {
    etatVitreBas = "OFF";
    Serial.println("Vitre Bas Status: OFF");
  }
}

void updateGlassAutomation(float tensionCircuit) {
  // Mode Auto
  if (modeAutoStatus == HIGH) {
    if (mois > 3 && mois < 10) { // Between April (4) and October (10)
      if (tensionCircuit > tlumaxEte) {
        if (heure < 16) {
          digitalWrite(vitreHaut, HIGH);
          VitreHautStatus = HIGH;
          Afficher_etatVitreHaut();
          handle_redBlinkOn();

          digitalWrite(vitreBas, HIGH);
          VitreBasStatus = HIGH;
          Afficher_etatVitreBas();
          handle_blueBlinkOn();

          digitalWrite(batterie, LOW);
          BatterieStatus = LOW;
          Afficher_etatBatterie();
        } else {
          digitalWrite(vitreHaut, LOW);
          VitreHautStatus = LOW;
          Afficher_etatVitreHaut();
          handle_redBlinkOff();

          digitalWrite(vitreBas, LOW);
          VitreBasStatus = LOW;
          Afficher_etatVitreBas();
          handle_blueBlinkOff();

          digitalWrite(batterie, HIGH);
          BatterieStatus = HIGH;
          Afficher_etatBatterie();
        }
      } else {
        digitalWrite(vitreHaut, LOW);
        VitreHautStatus = LOW;
        Afficher_etatVitreHaut();
        handle_redBlinkOff();

        digitalWrite(vitreBas, LOW);
        VitreBasStatus = LOW;
        Afficher_etatVitreBas();
        handle_blueBlinkOff();

        digitalWrite(batterie, HIGH);
        BatterieStatus = HIGH;
        Afficher_etatBatterie();
      }
    } else { // Winter months
      if (tensionCircuit > tlumaxHiver) {
        if (heure < 16) {
          digitalWrite(vitreHaut, HIGH);
          VitreHautStatus = HIGH;
          Afficher_etatVitreHaut();
          handle_redBlinkOn();

          digitalWrite(vitreBas, LOW);
          VitreBasStatus = LOW;
          Afficher_etatVitreBas();
          handle_blueBlinkOff();

          digitalWrite(batterie, HIGH);
          BatterieStatus = HIGH;
          Afficher_etatBatterie();
        } else {
          digitalWrite(vitreHaut, LOW);
          VitreHautStatus = LOW;
          Afficher_etatVitreHaut();
          handle_redBlinkOff();

          digitalWrite(vitreBas, LOW);
          VitreBasStatus = LOW;
          Afficher_etatVitreBas();
          handle_blueBlinkOff();

          digitalWrite(batterie, HIGH);
          BatterieStatus = HIGH;
          Afficher_etatBatterie();
        }
      } else {
        digitalWrite(vitreHaut, LOW);
        VitreHautStatus = LOW;
        Afficher_etatVitreHaut();
        handle_redBlinkOff();

        digitalWrite(vitreBas, LOW);
        VitreBasStatus = LOW;
        Afficher_etatVitreBas();
        handle_blueBlinkOff();

        digitalWrite(batterie, HIGH);
        BatterieStatus = HIGH;
        Afficher_etatBatterie();
      }
    }
  } 
  // Mode Manuel
  else if (modeAutoStatus == LOW) {
    if (VitreHautStatus) {
      digitalWrite(vitreHaut, HIGH);
      Afficher_etatVitreHaut();
      handle_redBlinkOn();
    } else {
      digitalWrite(vitreHaut, LOW);
      Afficher_etatVitreHaut();
      handle_redBlinkOff();
    }

    if (VitreBasStatus) {
      digitalWrite(vitreBas, HIGH);
      Afficher_etatVitreBas();
      handle_blueBlinkOn();
    } else {
      digitalWrite(vitreBas, LOW);
      Afficher_etatVitreBas();
      handle_blueBlinkOff();
    }

    if (VitreHautStatus && VitreBasStatus) {
      digitalWrite(batterie, LOW);
      BatterieStatus = LOW;
      Afficher_etatBatterie();
    } else {
      digitalWrite(batterie, HIGH);
      BatterieStatus = HIGH;
      Afficher_etatBatterie();
    }
  }
}