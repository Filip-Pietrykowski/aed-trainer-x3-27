/*
 * Tytuł Projektu: Szkoleniowy Defibrylator AED
 * Numer Projektu: aed-trainer-x3-27
 * Autor: Filip Pietrykowski
 * Rok: 2027
 * Licencja: CC BY-NC-ND 4.0 (https://creativecommons.org/licenses/by-nc-nd/4.0/)
 */

#ifndef WYWOLANIE_H
#define WYWOLANIE_H

#include <Arduino.h>
#include <TFT_eSPI.h>
#include <DFRobotDFPlayerMini.h>

#include "etapy.h"

extern TFT_eSPI tft;
extern DFRobotDFPlayerMini myDFPlayer;

enum StanAED {
  ETAP_PAUZA_STAN,
  ETAP_PRZYGOTOWANIE_STAN,
  ETAP_ANALIZA_STAN,
  ETAP_DEFIB_TAK_STAN,
  ETAP_DEFIB_NIE_STAN,
  ETAP_ROSC_STAN,
  ETAP_RKO_STAN
};

extern StanAED aktualnyStan;
extern StanAED stanPrzedPauza;
extern volatile bool przerwijObecnyEtap;

void uruchomEtap(StanAED nowyStan);
void obslugaKomendyPilota(int komenda);

#endif