/*
 * Tytuł Projektu: Szkoleniowy Defibrylator AED
 * Numer Projektu: aed-trainer-x3-27
 * Autor: Filip Pietrykowski
 * Rok: 2027
 * Licencja: CC BY-NC-ND 4.0 (https://creativecommons.org/licenses/by-nc-nd/4.0/)
 */

#ifndef SLAJDY_H
#define SLAJDY_H

#include <TFT_eSPI.h>
#include <TJpg_Decoder.h>


extern TFT_eSPI tft;

// =======================================================
// FUNKCJE RENDEROWANIA POJEDYNCZYCH SLAJDÓW
// =======================================================

//  Slajdy przygotowywania ///////////////////////////////////////////

inline void slajdZdejmij_Ubranie() {
  //tft.fillScreen(TFT_BLACK);
  TJpgDec.drawSdJpg(0, 0, "/przyg/usun.jpg");
}

inline void slajdWyjmij_Elektrody() {
  //tft.fillScreen(TFT_BLACK);
  TJpgDec.drawSdJpg(0, 0, "/przyg/wyjm.jpg");
}

inline void slajdKlej_Elektrody() {
  //tft.fillScreen(TFT_BLACK);
  TJpgDec.drawSdJpg(0, 0, "/przyg/klej.jpg");
}

inline void slajdWepnij() {
  //tft.fillScreen(TFT_BLACK);
  TJpgDec.drawSdJpg(0, 0, "/przyg/wep.jpg");
}

//  Slajdy Analizy /////////////////////////////////////////

inline void slajdAnaliza() {
  //tft.fillScreen(TFT_BLACK);
  TJpgDec.drawSdJpg(0, 0, "/ana/anlz.jpg");
}

//  Slajdy Defibrylacji Zalecanej /////////////////////////////

inline void slajdDefib_Zalecany() {
  //tft.fillScreen(TFT_BLACK);
  TJpgDec.drawSdJpg(0, 0, "/deftak/tak.jpg");
}

// Slajd wyładowania przeniesiony do pliku wyladowanie.h ///////

inline void slajdWykonany() {
  //tft.fillScreen(TFT_BLACK);
  TJpgDec.drawSdJpg(0, 0, "/deftak/wyk.jpg");
}

inline void slajdBezpiecznie() {
  //tft.fillScreen(TFT_BLACK);
  TJpgDec.drawSdJpg(0, 0, "/deftak/bezp.jpg");
}

//  Slajdy Defibrylacji Niezalecanej //////////////////////////

inline void slajdDefib_Niezalecany() {
  //tft.fillScreen(TFT_BLACK);
  TJpgDec.drawSdJpg(0, 0, "/defnie/nie.jpg");
}

// Slajdy RKO //////////////////////////////////


inline void slajdRKO_Start() {
  //tft.fillScreen(TFT_BLACK);
  TJpgDec.drawSdJpg(0, 0, "/rko/start.jpg");
}

inline void slajdRKO_Kontynuuj() {
  //tft.fillScreen(TFT_BLACK);
  TJpgDec.drawSdJpg(0, 0, "/rko/konty.jpg");
}


inline void slajdRKO_Uciski() {
  //tft.fillScreen(TFT_BLACK);
  TJpgDec.drawSdJpg(0, 0, "/rko/uci.jpg");
}

inline void slajdRKO_Oddechy() {
  //tft.fillScreen(TFT_BLACK);
  TJpgDec.drawSdJpg(0, 0, "/rko/odd.jpg");
}



// Slajdy ROSC //////////////////////////////////////////

inline void slajdROSC() {
  //tft.fillScreen(TFT_BLACK);
  TJpgDec.drawSdJpg(0, 0, "/rosc/zyje.jpg");
}

#endif