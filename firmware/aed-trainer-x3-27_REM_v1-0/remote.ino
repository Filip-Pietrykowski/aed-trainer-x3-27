/*
 * Tytuł Projektu: Szkoleniowy Defibrylator AED
 * Numer Projektu: aed-trainer-x3-27
 * Autor: Filip Pietrykowski
 * Rok: 2027
 * Licencja: CC BY-NC-ND 4.0 (https://creativecommons.org/licenses/by-nc-nd/4.0/)
 */

#include <SoftwareSerial.h>
#define RX 6 
#define TX 5 
SoftwareSerial hc12Serial(RX, TX);

const int PIN_PAUZA     = 7;  
const int PIN_ANALIZA   = 8;  
const int PIN_DEFIB_TAK = 9;  
const int PIN_DEFIB_NIE = 10; 
const int PIN_ROSC      = 11; 

// Zmienne do obsługi bezblokowego opóźnienia (debouncing)
unsigned long ostatniCzasWysylki = 0;
const unsigned long interwalDebounce = 250; // ms

void setup() {
  Serial.begin(115200);
  hc12Serial.begin(9600);

  pinMode(PIN_PAUZA, INPUT_PULLUP);
  pinMode(PIN_ANALIZA, INPUT_PULLUP);
  pinMode(PIN_DEFIB_TAK, INPUT_PULLUP);
  pinMode(PIN_DEFIB_NIE, INPUT_PULLUP);
  pinMode(PIN_ROSC, INPUT_PULLUP);

  Serial.println("PILOT GOTOWY"); //Info w konsoli
}

void wyslijKomende(char komenda) {
  unsigned long teraz = millis();
  
  if (teraz - ostatniCzasWysylki > interwalDebounce) {
    hc12Serial.println(komenda);
    Serial.print("-> Wyslano komende z przycisku: "); //Info w konsoli
    Serial.println(komenda); //Info w konsoli
    ostatniCzasWysylki = teraz;
  }
}

void loop() {
  
  if (digitalRead(PIN_PAUZA) == LOW) {
    wyslijKomende('0');
  } 
  if (digitalRead(PIN_ANALIZA) == LOW) {
    wyslijKomende('2');
  } 
  if (digitalRead(PIN_DEFIB_TAK) == LOW) {
    wyslijKomende('3');
  } 
  if (digitalRead(PIN_DEFIB_NIE) == LOW) {
    wyslijKomende('4');
  } 
  if (digitalRead(PIN_ROSC) == LOW) {
    wyslijKomende('5');
  }

  
  if (Serial.available() > 0) {
    char c = Serial.read();
    if (c >= '0' && c <= '9') {
      wyslijKomende(c);
    }
  }
}