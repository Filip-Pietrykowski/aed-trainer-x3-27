/*
 * Tytuł Projektu: Szkoleniowy Defibrylator AED
 * Numer Projektu: aed-trainer-x3-27
 * Autor: Filip Pietrykowski
 * Rok: 2027
 * Licencja: CC BY-NC-ND 4.0 (https://creativecommons.org/licenses/by-nc-nd/4.0/)
 */

#ifndef LADOWANIE_H
#define LADOWANIE_H

#include <TFT_eSPI.h>
#include <DFRobotDFPlayerMini.h>


extern TFT_eSPI tft;
extern DFRobotDFPlayerMini myDFPlayer;


inline void animacjaLadowania() {


  float czasLadowaniaSekund = 4.5;
  int szerokoscPaska = 400;
  int wysokoscPaska = 30;
  int posX = (480 - szerokoscPaska) / 2; 
  int posY = 220;                       


  tft.drawRoundRect(posX, posY, szerokoscPaska, wysokoscPaska, 6, TFT_WHITE);
  tft.drawRoundRect(posX - 1, posY - 1, szerokoscPaska + 2, wysokoscPaska + 4, 6, TFT_WHITE);


  tft.setTextDatum(MC_DATUM); 
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);

        myDFPlayer.play(7); //Dźwięk ładowania do strzału
        int krokDelay = (czasLadowaniaSekund * 1000) / 51;
  
  for (int i = 0; i <= 100; i += 2) {
    int zapelnienie = map(i, 0, 100, 0, szerokoscPaska - 6);
    tft.fillRoundRect(posX + 3, posY + 3, zapelnienie, wysokoscPaska - 6, 4, TFT_RED);

    String tekst = "LADOWANIE: " + String(i) + "%";
    tft.drawString(tekst, 240, posY - 25, 4); 

    delay(krokDelay); 
  }

 
  tft.fillRect(posX, posY - 40, szerokoscPaska, 30, TFT_BLACK);


  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.drawString("GOTOWE!", 240, posY - 25, 4);
}

#endif