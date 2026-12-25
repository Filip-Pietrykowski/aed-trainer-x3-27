/*
 * Tytuł Projektu: Szkoleniowy Defibrylator AED
 * Numer Projektu: aed-trainer-x3-27
 * Autor: Filip Pietrykowski
 * Rok: 2027
 * Licencja: CC BY-NC-ND 4.0 (https://creativecommons.org/licenses/by-nc-nd/4.0/)
 */

#ifndef WYLADOWANIE_H
#define WYLADOWANIE_H

#include <TFT_eSPI.h>
#include <TJpg_Decoder.h>
#include <DFRobotDFPlayerMini.h>

extern TFT_eSPI tft;
extern DFRobotDFPlayerMini myDFPlayer;

#define PIN_PRZYCISK_SZOK 25 
#define PIN_LED_SZOK 15       // Pin sterujący tranzystorem 2N7000 (LED_przełącznika_defibrylacji)

inline void animacjaWyladowanie() {
  Serial.println("Wyladowanie grafika");
  TJpgDec.drawSdJpg(0, 0, "/deftak/wyl.jpg");

  delay(100);

  // Konfiguracja pinu LED na tranzystor

  pinMode(PIN_LED_SZOK, OUTPUT);
  digitalWrite(PIN_LED_SZOK, LOW);

  Serial.println("Rozkaz audio wyładowania (pętla programowa)");

  //Deklaracja długości pliku audio 0008.mp3(komenda wykonania defibrylacji) w milisekundach

  const unsigned long DLUGOSC_AUDIO_MS = 12000; 

  // Zmienne do migania LED-em (odstęp 250 ms = szybkie błyskanie 2 Hz)

  const unsigned long INTERWAL_LED_MS = 250; 
  unsigned long czasOstatniegoMigania = 0;
  bool stanLED = LOW;

  myDFPlayer.play(8); 
  unsigned long czasOstatniegoOdtworzenia = millis();

  // Pętla defibrylacji (kręci się dopóki nie zostnie wciśnięty przycisk wyładowania)

  while (digitalRead(PIN_PRZYCISK_SZOK) == HIGH) {
    
    // Zapętlanie dźwięku 0008.mp3

    if (millis() - czasOstatniegoOdtworzenia >= DLUGOSC_AUDIO_MS) {
      myDFPlayer.play(8);
      czasOstatniegoOdtworzenia = millis();
    }

    // Miganie diodą LED przycisku

    if (millis() - czasOstatniegoMigania >= INTERWAL_LED_MS) {
      czasOstatniegoMigania = millis();
      stanLED = !stanLED; // Zmiana stanu (HIGH/LOW)
      digitalWrite(PIN_LED_SZOK, stanLED);
    }

    delay(10);
  }

  // Info w konsoli

  Serial.println("Przycisk wstrząsu wciśnięty!");
  
  digitalWrite(PIN_LED_SZOK, LOW);
  myDFPlayer.stop();               
  delay(200);
}

#endif