# Wiring / Electrical Design

**Projekt:** Smart Robot 4WD | **Wersja dokumentu:** 1.6 | **Aktualizacja:** 2026-12-17

Źródło: Plan budowy robota 4WD.txt oraz dotychczasowe ustalenia projektu.

## Status
Schemat funkcjonalny i wstępny pinout z planu. Nie jest zatwierdzonym schematem montażowym; fizyczne wyprowadzenia modułów i poziomy sygnałów wymagają weryfikacji.

## Zasilanie
```text
Li-ion 2S (7.4 V nominal / 8.4 V max)
  + -- Fuse (5 A candidate) -- Main switch --+-- Hobbywing UBEC 5 V/3 A -- VM DRV1, DRV2 -- 4 TT
                             +-- MP1584 5.062 V -------- Nano 5V, RX, 4 encoders
  - ---------------------------- Common GND wszystkich modułów
```
Wybór zatwierdzony warunkowo. UBEC zmierzono 5.281 V no load; MP1584 5.062 V. Nie łączyć dodatnich wyjść. Bez breadboard/Dupont w finalnym torze mocy. Sprawdzić dropout pod obciążeniem, ripple, transient, VM podczas hamowania, rating pakietu i ochronę. Nie łączyć USB i zewnętrznego 5 V Nano przed weryfikacją. Bezpiecznik 5 A kandydat; finalny dobór i wyłącznik DC w etapie 07. CAMWAY na złączu balansera, niezależnie od wyłącznika, roboczo 3.4 V/cell. Bez dodatkowego BMS w V1; brak potwierdzonego automatycznego cutoff. Odłączyć CAMWAY przy przechowywaniu.

## Power Module Interfaces — ADR-017
| Interface | Connector | Wire | Contract |
|---|---|---|---|
| BAT_IN | XT60 | 18 AWG | Li-ion 2S; adapter Deans–XT60 |
| MOTOR_OUT | XT30 | 20 AWG | nominal 5 V; UBEC 3 A continuous declared |
| LOGIC_OUT | JST-XH 2-pin | 22 AWG | 5.062 V no load; 1 A budget |
| Individual motor | TBD | 22 AWG | osobny kanał H-bridge |
| Signals | JST-XH | 26 AWG | pinout TBD |
Złącza i przewody posiadane. Parametry obciążenia warunkowe; sprawdzić polaryzację, styki, rating i mocowania. Nie używać cienkich ścieżek płytki uniwersalnej jako toru mocy. Bezpiecznik blisko dodatniego zacisku pakietu. Nie łączyć szyn dodatnich.

## Pin allocation
| Nano | Cel | Funkcja |
|---|---|---|
| D5 | DRV1 AIN1 | M_FL PWM |
| A0 | DRV1 AIN2 | M_FL direction |
| D6 | DRV1 BIN1 | M_RL PWM |
| D4 | DRV1 BIN2 | M_RL direction |
| D9 | DRV2 AIN1 | M_FR PWM |
| D7 | DRV2 AIN2 | M_FR direction |
| D10 | DRV2 BIN1 | M_RR PWM |
| D8 | DRV2 BIN2 | M_RR direction |
| D2 | E_FL OUT | Encoder interrupt |
| D3 | E_RL OUT | Encoder interrupt |
| A1 | E_FR OUT | Pin change interrupt |
| A2 | E_RR OUT | Pin change interrupt |
| D11 | RX CH1 | RC input |
| D12 | RX CH2 | RC input |
| A3 | DRV1/2 nSLEEP | Enable, warunkowo |
| 5V | MP1584 +5 V | Logic power |
| GND | Common GND | Masa |

DRV1 AOUT1/2 → M_FL lewy przedni; BOUT1/2 → M_RL lewy tylny. DRV2 AOUT1/2 → M_FR prawy przedni; BOUT1/2 → M_RR prawy tylny. Polaryzację silników sprawdzić na stanowisku. A4/A5, D13 wolne; A6/A7 tylko analogowe; D0/D1 Serial.

## Polaryzacja i stanowisko laboratoryjne
| Wheel | Przewód dodatni Forward | Planowane OUT1 / OUT2 |
|---|---|---|
| FL | Black | Black / Red (sprawdzone DRV1 A) |
| RL | Red | Red / Black |
| FR | Black | Black / Red |
| RR | Red | Red / Black |

Wszystkie kanały sprawdzone funkcjonalnie; docelowa polaryzacja każdego koła przy integracji. LAB-07B: HM310T 5 V → VM, wspólna masa, STBY 5 V lub GND, wejścia ręcznie, BIN1/BIN2 GND, FL na AO1/AO2. Nie podłączać NC. Nie zmieniać przewodów pod napięciem. Diagnostyka wykazała 92.6% spadku poza modułem w jednym teście.

Etap 02 (plan): Nano przez USB, osobne VM z HM310T, wspólna masa; nie łączyć dodatniego wyjścia HM310T z 5V Nano. D5→AIN1, A0→AIN2, A3→STBY, warunkowy pull-down 10 kΩ. Najpierw bezpieczna inicjalizacja; BIN1/BIN2 do GND, nieużywane wyjścia i NC niepodłączone. FL: AO1 black, AO2 red. Koła uniesione. Ustawić HM310T 5 V z ograniczeniem prądu (wstępnie 0.5 A dla testu jałowego, zweryfikować rozruch); nie łączyć pod napięciem. Historyczny plan stanowiska przed etapem 02; rzeczywiste piny testowe niżej.

## Truth table
| IN1 | IN2 | Tryb |
|---|---|---|
| 0 | 0 | Coast |
| 1 | 0 | Forward |
| 0 | 1 | Reverse |
| 1 | 1 | Brake |

STBY LOW: oba kanały Hi-Z niezależnie od wejść; statycznie sprawdzone na kanale A.

Przy przyjętym pinoucie jedno wejście ma sprzętowe PWM. Dla polecenia s od −255 do +255: przód IN2=0, PWM=s; tył IN2=1, PWM=255+s; stop oba LOW. Tył używa fazy hamowania zamiast wybiegu — asymetria wymaga testów. Nie zmieniać kierunku bez zatrzymania; kod laboratoryjny z planu nie jest finalnym firmware.

## Filtrowanie
100 nF ceramiczny bezpośrednio na zaciskach każdego silnika (4 szt., proponowane 50 V); 470 µF/16 V i lokalny 100 nF przy każdym DRV, 100 µF/16 V i 100 nF/50 V przy logice (propozycje; sprawdzić istniejące kondensatory, stabilność i inrush). Skręcić pary przewodów silnikowych. Nie łączyć wyjść mostków. Masa sondy wyłącznie do wspólnego GND, nie do wyjścia mostka. Warunkowo 10 kΩ pull-down nSLEEP, po sprawdzeniu płytki. Dobrać napięcia znamionowe kondensatorów i bezpiecznik po weryfikacji.

## Kontrola przed włączeniem
- [ ] Pinout fizyczny i polaryzacja potwierdzone
- [ ] Napięcia ustawione bez obciążenia
- [ ] Wspólna masa, brak zwarć
- [ ] Ograniczenie prądu ustawione odpowiednio do silnika
- [ ] Koła uniesione, napęd wyłączony podczas resetu
- [ ] Poziomy sygnałów RX i enkoderów potwierdzone

## Stage 02/03 — konfiguracja stanowiska i rozbieżność pinów
W udostępnionym w 03 fragmencie firmware napędu: STBY=D4, AIN1=D5, AIN2=D6. To tymczasowy pinout jednego silnika; docelowa tabela powyżej nie ulega zmianie. D4 i D6 są zarezerwowane dla M_RL w docelowym planie, dlatego przed 05 trzeba świadomie uzgodnić i przetestować nowe przypisania. Nie traktować starej i tymczasowej konfiguracji jako równoczesnych połączeń.

## E_FL — Encoder wiring for 03.05/03.06
Test statyczny: HM310T 5 V, limit 50 mA (procedura), OUT do multimetru/CH1, masa sondy wyłącznie GND, motor wyłączony. W teście dynamicznym wspólna masa, nie łączyć dodatnich szyn.
Test cyfrowy: odłącz osobne zasilanie czujnika, Nano z USB; E_FL VCC → Nano 5V, GND → GND, OUT → D2. Motor/DRV wyłączony. E_FL pobór 20 mA nominalnie, poziomy 0/4.96 V statycznie.
Docelowo: E_FL D2, E_RL D3, E_FR A1, E_RR A2; każde VCC z LOGIC_OUT (5 V), GND wspólna, po weryfikacji poziomów. 20 PPR E_FL, pojedyncze zbocze. Pinout złączy sygnałowych pozostaje do weryfikacji; oznaczać przewody pozycyjnie. Przed 05 sprawdzić piny, zakłócenia, pomiar wszystkich kół, obsługę PCINT dla A1/A2.
