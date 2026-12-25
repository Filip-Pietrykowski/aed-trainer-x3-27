/*
 * Tytuł Projektu: Szkoleniowy Defibrylator AED
 * Numer Projektu: aed-trainer-x3-27
 * Autor: Filip Pietrykowski
 * Rok: 2027
 * Licencja: CC BY-NC-ND 4.0 (https://creativecommons.org/licenses/by-nc-nd/4.0/)
 */

#ifndef RADIO_H
#define RADIO_H

#include <HardwareSerial.h>
#include "wywolanie.h"

#define RX_PIN 33  // 33 jest pinem w ESP32, który jest połączony z pinem TX radia!
#define TX_PIN 32  // 32 jest pinem w ESP32, który jest połączony z pinem RX radia!

extern HardwareSerial radioSerial;

inline void radioInit() {
  radioSerial.begin(9600, SERIAL_8N1, RX_PIN, TX_PIN);
  Serial.println("Odbiornik radio HC-12 gotowy.");
}

inline void radioSprawdzOdbior() {
  if (radioSerial.available() > 0) {
    String odebrane = radioSerial.readStringUntil('\n');
    odebrane.trim();


    if (odebrane.length() > 0) {

      char c = odebrane.charAt(0);
      
      if (c >= '0' && c <= '9') {
        int komenda = c - '0'; 
        
        Serial.print("[RADIO ODEBRANO]: ");
        Serial.println(komenda);
        
        obslugaKomendyPilota(komenda);
      }
    }

    while (radioSerial.available() > 0) {
      radioSerial.read();
    }
  }
}

#endif