/*
 * Tytuł Projektu: Szkoleniowy Defibrylator AED
 * Numer Projektu: aed-trainer-x3-27
 * Autor: Filip Pietrykowski
 * Rok: 2027
 * Licencja: CC BY-NC-ND 4.0 (https://creativecommons.org/licenses/by-nc-nd/4.0/)
 */

#include "wywolanie.h"
#include "radio.h"

extern bool moznaWywolacAnalize;
bool wykonanoDefibrylacje = false;

StanAED aktualnyStan = ETAP_PRZYGOTOWANIE_STAN;
StanAED stanPrzedPauza = ETAP_PRZYGOTOWANIE_STAN;
volatile bool przerwijObecnyEtap = false;

void uruchomEtap(StanAED nowyStan) {
  aktualnyStan = nowyStan;

  
  if (nowyStan != ETAP_PAUZA_STAN) {
    przerwijObecnyEtap = false;
  }

  switch (aktualnyStan) {
    case ETAP_PRZYGOTOWANIE_STAN:
      etapPrzygotowanie();
      if (!przerwijObecnyEtap && aktualnyStan != ETAP_PAUZA_STAN) {
        uruchomEtap(ETAP_ANALIZA_STAN);
      }
      break;

    case ETAP_ANALIZA_STAN:
      etapAnaliza();
      break;

    case ETAP_DEFIB_TAK_STAN:
      etapDefibrylacja_Tak();
      if (!przerwijObecnyEtap && aktualnyStan != ETAP_PAUZA_STAN) {
        uruchomEtap(ETAP_RKO_STAN);
      }
      break;

    case ETAP_DEFIB_NIE_STAN:
      etapDefibrylacja_Nie();
      if (!przerwijObecnyEtap && aktualnyStan != ETAP_PAUZA_STAN) {
        uruchomEtap(ETAP_RKO_STAN);
      }
      break;

    case ETAP_ROSC_STAN:
      etapROSC();
      
      while (!przerwijObecnyEtap) {
        radioSprawdzOdbior();
        delay(10);
      }
      break;

    case ETAP_RKO_STAN:
      etapRKO();
      if (!przerwijObecnyEtap && aktualnyStan != ETAP_PAUZA_STAN) {
        uruchomEtap(ETAP_ANALIZA_STAN);
      }
      break;

    case ETAP_PAUZA_STAN:
      
      myDFPlayer.stop();
      tft.fillScreen(TFT_BLACK);
      tft.setTextColor(TFT_WHITE, TFT_BLACK);
      
      //Informacja na ekranie o pauzie
      tft.setTextDatum(MC_DATUM);
      tft.drawString("PAUZA", 240, 130, 4);

      
      tft.drawString("Nacisnij ponownie pauze aby kontynuowac", 240, 180, 2);
      break;
  }
}

void obslugaKomendyPilota(int komenda) {

  if (aktualnyStan == ETAP_PAUZA_STAN) {
    if (komenda == 0) {
      
      uruchomEtap(stanPrzedPauza);
    }
    return; 
  }

  // Obsługa komend
  switch (komenda) {
    // 0: PAUZA
    case 0:
      stanPrzedPauza = aktualnyStan;
      przerwijObecnyEtap = true; 
      uruchomEtap(ETAP_PAUZA_STAN);
      break;


    // 2: ANALIZA 
    case 2:
      if ((aktualnyStan == ETAP_RKO_STAN && moznaWywolacAnalize) || aktualnyStan == ETAP_PRZYGOTOWANIE_STAN) {
        przerwijObecnyEtap = true;
        uruchomEtap(ETAP_ANALIZA_STAN);
      }
      break;

    // 3: DEFIB_TAK (Działa TYLKO podczas etapu Analizy)
    case 3:
      if (aktualnyStan == ETAP_ANALIZA_STAN) {
        przerwijObecnyEtap = true;
        uruchomEtap(ETAP_DEFIB_TAK_STAN);
      }
      break;

    // 4: DEFIB_NIE (Działa TYLKO podczas etapu Analizy)
    case 4:
      if (aktualnyStan == ETAP_ANALIZA_STAN) {
        przerwijObecnyEtap = true;
        uruchomEtap(ETAP_DEFIB_NIE_STAN);
      }
      break;

   // 5: ROSC (Działa TYLKO podczas etapu Analizy ORAZ jeśli wykonano już defibrylację)
    case 5:
      if (aktualnyStan == ETAP_ANALIZA_STAN && wykonanoDefibrylacje) {
        przerwijObecnyEtap = true;
        uruchomEtap(ETAP_ROSC_STAN);
      }
      break;
  }
}