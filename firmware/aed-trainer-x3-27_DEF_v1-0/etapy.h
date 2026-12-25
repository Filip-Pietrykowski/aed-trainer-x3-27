/*
 * Tytuł Projektu: Szkoleniowy Defibrylator AED
 * Numer Projektu: aed-trainer-x3-27
 * Autor: Filip Pietrykowski
 * Rok: 2027
 * Licencja: CC BY-NC-ND 4.0 (https://creativecommons.org/licenses/by-nc-nd/4.0/)
 */

#ifndef ETAPY_H
#define ETAPY_H

#include <Arduino.h>

// Deklaracje etapów
void etapPrzygotowanie();
void etapAnaliza();
void etapDefibrylacja_Tak();
void etapRKO();
void etapDefibrylacja_Nie();
void etapROSC();
extern bool moznaWywolacAnalize;
extern bool wykonanoDefibrylacje;
#endif
