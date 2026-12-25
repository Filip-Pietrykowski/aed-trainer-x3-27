/*
 * Tytuł Projektu: Szkoleniowy Defibrylator AED
 * Numer Projektu: aed-trainer-x3-27
 * Autor: Filip Pietrykowski
 * Rok: 2027
 * Licencja: CC BY-NC-ND 4.0 (https://creativecommons.org/licenses/by-nc-nd/4.0/)
 */

#include "etapy.h"
#include <DFRobotDFPlayerMini.h>
#include "slajdy.h"
#include "ladowanie.h"
#include "wyladowanie.h"
#include "wywolanie.h"
#include "radio.h"

extern DFRobotDFPlayerMini myDFPlayer;
extern bool instrukcja_RKO_była;


bool czekajZOdbiorem(unsigned long ms) {
  unsigned long start = millis();
  while (millis() - start < ms) {
    radioSprawdzOdbior();
    if (przerwijObecnyEtap) return true; 
    delay(10);
  }
  return false;
}

void etapPrzygotowanie() {
  Serial.println("ETAP PRZYGOTOWANIE (Pętla oczekiwania na decyzję)"); //Info w konsoli


  while (!przerwijObecnyEtap && aktualnyStan == ETAP_PRZYGOTOWANIE_STAN) {
    
    slajdZdejmij_Ubranie();
    myDFPlayer.play(1); // Audio usun ubranie
    if (czekajZOdbiorem(3400) || przerwijObecnyEtap || aktualnyStan != ETAP_PRZYGOTOWANIE_STAN) return;

    slajdWyjmij_Elektrody();
    myDFPlayer.play(2); // Audio wyjmij elektrody
    if (czekajZOdbiorem(2400) || przerwijObecnyEtap || aktualnyStan != ETAP_PRZYGOTOWANIE_STAN) return;

    slajdKlej_Elektrody();
    myDFPlayer.play(3); // Audio przyklej elektrody
    if (czekajZOdbiorem(3400) || przerwijObecnyEtap || aktualnyStan != ETAP_PRZYGOTOWANIE_STAN) return;

    slajdWepnij();
    myDFPlayer.play(4); // Audio wepnij wtyke
    if (czekajZOdbiorem(2400) || przerwijObecnyEtap || aktualnyStan != ETAP_PRZYGOTOWANIE_STAN) return;
    
    unsigned long startPauzy = millis();
    while (millis() - startPauzy < 2000) {
      radioSprawdzOdbior();
      if (przerwijObecnyEtap || aktualnyStan != ETAP_PRZYGOTOWANIE_STAN) return;
      delay(10);
    }
  }
}

////////////////////////////////////////////////////////////////

void etapAnaliza() {
  Serial.println("ETAP ANALIZA (Programowe zapętlenie)"); //Info w konsoli
  
  slajdAnaliza();

  const unsigned long DLUGOSC_AUDIO_ANALIZA_MS = 6000; 

  myDFPlayer.play(5); // Audio analiza
  unsigned long czasOstatniegoOdtworzenia = millis();


  while (!przerwijObecnyEtap && aktualnyStan == ETAP_ANALIZA_STAN) {
    radioSprawdzOdbior();

    // Pętla odtwarzająca dźwięk dla etapu analizy
    if (aktualnyStan == ETAP_ANALIZA_STAN && (millis() - czasOstatniegoOdtworzenia >= DLUGOSC_AUDIO_ANALIZA_MS)) {
      myDFPlayer.play(5); // Audio analiza (dla pętli)
      czasOstatniegoOdtworzenia = millis();
    }

    delay(10);
  }

  myDFPlayer.stop(); // Audio stop
}

//////////////////////////////////////////////////////////////

void etapDefibrylacja_Tak() {
  Serial.println("ETAP DEFIBRYLACJI ZALECANEJ"); //Info w konsoli
  slajdDefib_Zalecany();
  myDFPlayer.play(6); // Audio Defib zalecana
  if (czekajZOdbiorem(3400)) return;

  animacjaLadowania();
  animacjaWyladowanie();

  slajdWykonany();
  myDFPlayer.play(9); // Audio defib wykonana
  if (czekajZOdbiorem(1600)) return;
   wykonanoDefibrylacje = true;
}

bool moznaWywolacAnalize = false;

//////////////////////////////////////////////////////////////////


bool czekajBezpiecznie(unsigned long ms) {
    unsigned long start = millis();
    while (millis() - start < ms) {
        if (czekajZOdbiorem(1) || przerwijObecnyEtap) {
            return true; 
        }
    }
    return false;
}

////////////////////////////////////////////////////////////////////

void etapRKO() {
  Serial.println("ETAP RKO (Sekwencja z radiem w tle)"); //Info w konsoli
  
  moznaWywolacAnalize = false; 

  if (!instrukcja_RKO_była) {
    slajdRKO_Start();
    myDFPlayer.play(11); // Audio rozpocznij RKO
    if (czekajZOdbiorem(3400) || przerwijObecnyEtap) return;

    slajdRKO_Uciski();
    myDFPlayer.play(12); // Audio 30 uciskow
    if (czekajZOdbiorem(2100) || przerwijObecnyEtap) return;

    slajdRKO_Oddechy(); // Audio 2 oddechy
    if (czekajZOdbiorem(7000) || przerwijObecnyEtap) return;

    instrukcja_RKO_była = true;
  } else {
    slajdRKO_Kontynuuj();
    myDFPlayer.play(13); // Audio kontynuuj RKO
    if (czekajZOdbiorem(1800) || przerwijObecnyEtap) return;
  }

  myDFPlayer.play(14); // Metronom Start
  
  
  moznaWywolacAnalize = true;

  
  slajdRKO_Uciski();
  if (czekajZOdbiorem(14500) || przerwijObecnyEtap) { moznaWywolacAnalize = false; myDFPlayer.stop(); return; }
  
  slajdRKO_Oddechy();
  if (czekajZOdbiorem(8000) || przerwijObecnyEtap) { moznaWywolacAnalize = false; myDFPlayer.stop(); return; }
  
  slajdRKO_Uciski();
  if (czekajZOdbiorem(16000) || przerwijObecnyEtap) { moznaWywolacAnalize = false; myDFPlayer.stop(); return; }
  
  slajdRKO_Oddechy();
  if (czekajZOdbiorem(8000) || przerwijObecnyEtap) { moznaWywolacAnalize = false; myDFPlayer.stop(); return; }
  
  slajdRKO_Uciski();
  if (czekajZOdbiorem(16500) || przerwijObecnyEtap) { moznaWywolacAnalize = false; myDFPlayer.stop(); return; }
  
  slajdRKO_Oddechy();
  if (czekajZOdbiorem(8000) || przerwijObecnyEtap) { moznaWywolacAnalize = false; myDFPlayer.stop(); return; }
  
  slajdRKO_Uciski();     
  if (czekajZOdbiorem(16000) || przerwijObecnyEtap) { moznaWywolacAnalize = false; myDFPlayer.stop(); return; }
  
  slajdRKO_Oddechy();
  if (czekajZOdbiorem(8000) || przerwijObecnyEtap) { moznaWywolacAnalize = false; myDFPlayer.stop(); return; }
  
  slajdRKO_Uciski();     
  if (czekajZOdbiorem(16000) || przerwijObecnyEtap) { moznaWywolacAnalize = false; myDFPlayer.stop(); return; }
   
  moznaWywolacAnalize = false; 
  myDFPlayer.stop(); // Metronom Stop
  
  //Powrót do analizy
  aktualnyStan = ETAP_ANALIZA_STAN; 
  etapAnaliza();
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////


void etapDefibrylacja_Nie() {
  slajdDefib_Niezalecany();
  myDFPlayer.play(15); // Audio Defib niezalecana
  if (czekajZOdbiorem(2300)) return;
}

///////////////////////////////////////////////////////////////////////////////////////////////

void etapROSC() {
  Serial.println("ETAP ROSC");
  slajdROSC();
  myDFPlayer.play(16); // Audio ROSC
  if (czekajZOdbiorem(2300)) return;
  
  
  delay(2500);
  myDFPlayer.stop(); // Audio stop
}