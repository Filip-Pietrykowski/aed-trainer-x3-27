[![Licencja: CC BY-NC-ND 4.0](https://img.shields.io/badge/Licencja-CC%20BY--NC--ND%204.0-lightgrey.svg)](https://creativecommons.org/licenses/by-nc-nd/4.0/)
![Projekt: X3/27](https://img.shields.io/badge/Projekt-X3%2F27-red.svg)
![Copyright: Filip Pietrykowski](https://img.shields.io/badge/Copyright%20%C2%A9-Filip%20Pietrykowski-blue.svg)
# Szkoleniowy Defibrylator AED

## Licencja i prawa autorskie

Projekt **Szkoleniowy Defibrylator AED** (autor: **Filip Pietrykowski**, 2027) – w zakresie autorskiego kodu firmwareu, schematów połączeń, projektów oraz dokumentacji – udostępniany jest na licencji **Creative Commons Uznanie autorstwa – Użycie niekomercyjne – Bez utworów zależnych 4.0 (CC BY-NC-ND 4.0)**.

Pełna treść licencji dostępna jest pod adresem: https://creativecommons.org/licenses/by-nc-nd/4.0/ oraz w pliku `LICENSE` w repozytorium.

* **Zakaz użycia komercyjnego (NC) i utworów zależnych (ND):** pliki i materiały z repozytorium nie mogą być wykorzystywane w celach komercyjnych ani rozpowszechniane w zmodyfikowanej formie bez zgody autora.
* **Sprzęt i zewnętrzne biblioteki:** podzespoły elektroniczne (m.in. ESP32, moduł HC-12, DFPlayer Mini, wyświetlacze) oraz zewnętrzne biblioteki programistyczne nie są objęte tą licencją i podlegają własnym licencjom oraz prawom ich producentów.
* **Materiały wspierane AI:** wybrane grafiki powstały z wykorzystaniem narzędzi AI (m.in. Gemini) na bazie koncepcji i logiki autora. Materiały audio – w tym komunikaty głosowe generowane przy wsparciu AI (m.in. ElevenLabs) – nie są objęte niniejszą licencją projektu i podlegają warunkom odpowiednich platform oraz narzędzi źródłowych.

---

### Struktura repozytorium
* `assets` – pliki dźwiękowe oraz graficzne
* `docs` – pliki PDF schematów i warstw PCB trenażera oraz pilota, dokumentacja oraz instrukcja obsługi
* `firmware` – pliki oprogramowania wewnętrznego trenażera oraz pilota
* `hardware` – pliki CAD (modele 3D obudów), pliki Gerber (pliki produkcyjne PCB)

### Biblioteki Arduino IDE

W projekcie zostały wykorzystane następujące biblioteki:

* `SPI.h` – Arduino / twórcy rdzenia platformy (np. ESP32 Arduino Core)
* `SD.h` – Arduino / twórcy rdzenia platformy (np. ESP32 Arduino Core)
* `TFT_eSPI.h` – Bodmer (oraz opiekunowie repozytorium `TFT_eSPI`)
* `TJpg_Decoder.h` – Bodmer
* `HardwareSerial.h` – Arduino / twórcy rdzenia platformy (np. ESP32 Arduino Core)
* `DFRobotDFPlayerMini.h` – DFRobot (Angelo qiao / DFRobot)
* `User_Setup.h` – plik konfiguracyjny biblioteki `TFT_eSPI` (Bodmer), dostosowany pod ekran i wyprowadzenia projektu
* `Arduino.h` – Arduino / twórcy rdzenia platformy (np. ESP32 Arduino Core)
* `SoftwareSerial.h` – Arduino / twórcy rdzenia platformy (np. `EspSoftwareSerial` – Dirk Kaar / Peter Lerup)

### Kompilacja
Przed podłączeniem mikrokontrolera do komputera należy przycisnąć przycisk `BOOT` w ESP32, następnie podłączyć.

Przed kompilacją w Arduino IDE należy zastosować odpowiednie ustawienia:

* `Board`: `"ESP32 Dev Module"`
* `Port`: właściwy port szeregowy w systemie
* `CPU Frequency`: `"240MHz (WiFi/BT)"`
* `Core Debug Level`: `"None"`
* `Erase All Flash Before Sketch Upload`: `"Disabled"`
* `Events Run On`: `"Core 1"`
* `Flash Frequency`: `"80MHz"`
* `Flash Mode`: `"QIO"`
* `Flash Size`: `"4MB (32Mb)"`
* `JTAG Adapter`: `"Disabled"`
* `Arduino Runs On`: `"Core 1"`
* `Partition Scheme`: `"Default 4MB with spiffs (1.2MB APP/1.5MB SPIFFS)"`
* `PSRAM`: `"Disabled"`
* `Upload Speed`: `"921600"` (w razie problemów z wgrywaniem można obniżyć np. do `115200`)
* `Zigbee Mode`: `"Disabled"`

### Informacje dot. kart pamięci
Karty pamięci przed użyciem należy sformatować do systemu plików `FAT32` bez etykiety.

### Operacja na plikach audio
Każdy z plików audio należy umieszczać z osobna. Wynika to z ich indeksowania, a później odczytu przez DFPlayer Mini.

### Ostrzeżenia
Zabrania się wyciągania kart pamięci podczas działania urządzenia. Może to spowodować uszkodzenie systemu plików.

## Errata / Znane problemy
Płyta główna `aed-trainer-x3-27_DEF_v1-0`, o numerze: `MBA01092026001`: błąd w połączeniu diody LED1.<br>
Płyta główna `aed-trainer-x3-27_REM_v1-0`, o numerze: `RMA01092026001`: błąd w połączeniu diody LED2.

---
Oficjalne wydanie wersji v1.0 nastąpi w roku 2027
