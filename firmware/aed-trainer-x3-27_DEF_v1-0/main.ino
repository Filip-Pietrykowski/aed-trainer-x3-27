/*
 * Tytuł Projektu: Szkoleniowy Defibrylator AED
 * Numer Projektu: aed-trainer-x3-27
 * Autor: Filip Pietrykowski
 * Rok: 2027
 * Licencja: CC BY-NC-ND 4.0 (https://creativecommons.org/licenses/by-nc-nd/4.0/)
 */

/*

            Jeśli uszkodzi ci się karta sd/microsd to odzyskaj system plików przez CMD komendą < chkdsk X: /f /r > gdzie X oznacza literę partycji.
            NIGDY KATEGORYCZNIE NIGDY NIE ODCINAJ ZASILANIA ESP32 GDY POBIERA DANE Z KART SD/MICROSD BO ZNISZCZYSZ SYSTEM PLIKÓW I PLIKI!!!

*/




#include <SPI.h>
#include <SD.h>
#include <TFT_eSPI.h>
#include <TJpg_Decoder.h>
#include <HardwareSerial.h>
#include <DFRobotDFPlayerMini.h>

#include "slajdy.h"
#include "ladowanie.h"
#include "wyladowanie.h"
#include "etapy.h"
#include "wywolanie.h"
#include "radio.h"

SPIClass hspi(HSPI);
#define SD_CS 27
#define PIN_TRANZYSTOR 15
#define PIN_PRZYCISK_SZOK 25

bool instrukcja_RKO_była = false;
#define SoundVolume 30

TFT_eSPI tft = TFT_eSPI();
HardwareSerial audioSerial(2); // Serial pod DFPlayer
HardwareSerial radioSerial(1); // Serial pod HC-12
DFRobotDFPlayerMini myDFPlayer;

bool tft_output(int16_t x, int16_t y, uint16_t w, uint16_t h, uint16_t* bitmap) {
  if (y >= tft.height()) return false;
  tft.pushImage(x, y, w, h, bitmap);
  return true;
}

void setup() {
  Serial.begin(115200);
  audioSerial.begin(9600, SERIAL_8N1, 21, 22);
  
  pinMode(PIN_TRANZYSTOR, OUTPUT);
  digitalWrite(PIN_TRANZYSTOR, LOW);
  pinMode(PIN_PRZYCISK_SZOK, INPUT_PULLUP); 

  hspi.begin(14, 12, 13, SD_CS);
  SD.begin(SD_CS, hspi);

  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  tft.setSwapBytes(true);
  
  TJpgDec.setJpgScale(1);
  TJpgDec.setCallback(tft_output);

  if (myDFPlayer.begin(audioSerial, false, false)) { 
    myDFPlayer.volume(SoundVolume);
    delay(10); 
    Serial.println("Moduł audio aktywny."); //Info w konsoli
  } else {
    Serial.println("Błąd audio, sprawdź kable lub kartę."); //Info w konsoli
  }

  
  radioInit();

  Serial.println("System AED gotowy do akcji!"); //Info w konsoli
  delay(1000);

  // START SYMULACJI
  uruchomEtap(ETAP_PRZYGOTOWANIE_STAN);
}

void loop() {
  
  radioSprawdzOdbior();
}