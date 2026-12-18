# Master Plan

**Projekt:** Smart Robot 4WD | **Wersja dokumentu:** 1.6 | **Aktualizacja:** 2026-12-17

Źródło: Plan budowy robota 4WD.txt oraz dotychczasowe ustalenia projektu.

## Cel i zakres
Edukacyjny robot 4WD sterowany radiowo, z niezależnym pomiarem i regulacją prędkości czterech kół. Bez dodatkowych czujników w wersji 1.0.

## Architektura
Arduino Nano ATmega328P, 2 × DRV8833, 4 × DC TT, 4 × enkoder optyczny, RadioLink (RC6GS/R7FG według planu; potwierdzić modele), Li-ion 2S 3000 mAh. Dwie gałęzie zasilania: napęd nominalnie 5 V (Hobbywing UBEC 3 A) i logika 5 V (MP1584), wspólna masa. Szczegóły: [WIRING](WIRING.md).

## Etapy i kryteria ukończenia
| Etap | Zadania | Kryterium | Czas orientacyjny |
|---|---|---|---|
| 01 Laboratory Tests | Identyfikacja modułów, napięcie silników, pomiary prądu jałowego i rozruchowego, ocena obciążalności | Udokumentowane parametry i bezpieczne napięcie testowe | 1–2 h |
| 02 First Motor | Jeden DRV8833, jeden silnik, kierunek, PWM, oscyloskop | Poprawna regulacja i zatrzymanie | 1 h |
| 03 Encoder | PPR, przerwania, RPM przez Serial | Powtarzalny pomiar RPM | 1–2 h |
| 04 Speed Control | PI, reakcja na obciążenie, strojenie | Stabilna regulacja w ustalonym zakresie | 2–3 h |
| 05 Full Drive | Drugi DRV8833, cztery silniki i enkodery, cztery regulatory | Niezależne sterowanie każdym kołem | 1–2 h |
| 06 Radio Control | Parowanie, CH1/CH2, mikser, failsafe | Sterowanie i bezpieczna utrata sygnału | 2–3 h |
| 07 Mobile Power | Akumulator, przetwornice, zabezpieczenia, spadki napięcia | Stabilne zasilanie pod obciążeniem | 1–2 h |
| 08 Final Assembly | Mocowanie, przewody, jazda, kalibracja | Udokumentowane testy końcowe | 2–3 h |

Szacunek z planu: 11–18 h, bez gwarancji; nie obejmuje oczekiwania na części.

## Etap 01 — rejestr testów
LAB-01–08 zakończone edukacyjnie/projektowo 2026-12-16. [Dane](LABORATORY_TESTS.md). V1 bez dodatkowego BMS, CAMWAY 3.4 V/cell roboczo, bezpiecznik 5 A kandydat, standard ADR-017. Pełne obciążenie, ripple, transient, filtracja, rating pakietu i hamowanie do kwalifikacji etapu 07. Etap 02 ukończony edukacyjnie 2026-12-17 według użytkownika; etap 03 w toku.

## Etap 02 — First Motor (plan historyczny; ukończony edukacyjnie)
02.01 Hardware Setup; 02.02 Digital H-Bridge Control; 02.03 PWM; 02.04 Oscilloscope; 02.05 Minimum Duty Cycle; 02.06 Drive/Coast vs Drive/Brake; 02.07 Dynamic Sleep; 02.08 Motor class C++. Wcześniejsza propozycja LAB-07C przeniesiona tutaj. Enkodery i PI pozostają w etapach 03/04.

## Firmware
Modularne C++ w PlatformIO: `src/main.cpp`, `src/MotorDriver.h/.cpp` (obecne); planowane `Config.h`, `Encoder`, `PIDController`, `RadioReceiver`, `DriveController`, `SafetyController` (moduły .h/.cpp). Bez blokującego delay() w wersji końcowej.

| Operacja | Wstępna częstotliwość |
|---|---|
| PWM | sprzętowo |
| Enkodery i RC | przerwania |
| Napęd | 50 Hz |
| RPM i PI | 5–10 Hz |
| Safety | 100 Hz |
| Serial | 5 Hz |

Mikser: L = V + S, R = V − S; normalizacja przy przekroczeniu zakresu. RPM = 60 × N / (PPR × Δt), Δt w sekundach. PI przed PID; częstotliwość i nastawy zweryfikować po pomiarach. Jednokanałowy enkoder nie mierzy kierunku niezależnie.

## Bezpieczeństwo
RC failsafe, neutral start, soft start/stop, zatrzymanie przed zmianą kierunku, stall detection, anti-windup, watchdog, CAMWAY jako alarm w V1; automatyczny cutoff i dodatkowy BMS odłożone do V2. Nie uruchamiać mobilnego zasilania przed kwalifikacją etapu 07. Sprawdzić zachowanie przy resecie i utracie sygnału.

## Poza zakresem v1.0
MPU6050, VL53L0X, INA219, OLED — opcjonalna przyszła rozbudowa.

## Utrzymanie dokumentacji
Status aktualizować po sesji, log po pomiarach, decyzje po zmianach architektury. Plan zmieniać świadomie. Maintain the versioned docs directory in this repository.

## Etap 03 — Encoder
| ID | Zadanie | Status |
|---|---|---|
| 03.01 | Encoder Identification | PASS |
| 03.02 | Hardware Setup / static output | PASS |
| 03.03 | Oscilloscope Analysis (A/B/C) | PASS funkcjonalny; odporność EMC do dalszej kwalifikacji |
| 03.04 | PPR Calibration | PASS; E_FL 20 PPR |
| 03.05 | Digital Input / polling / rising edge | PASS; 20 zliczeń/obrót |
| 03.06 | Hardware Interrupts & ISR | Implemented in 00a90ba, used in RPM test |
| 03.07 | RPM Calculation | Fixed window tested, next 03.07E |
| 03.08 | PWM vs RPM | Do wykonania w firmware; pomiary sprzętowe już zebrane w 03.03B |
| 03.09 | Encoder C++ Class | Do zrobienia |
| 03.10 | Integration & Validation | Do zrobienia |

Ścieżka edukacyjna: najpierw wyjaśnij nowe API/składnię i analogię do TypeScript, mały przykład, zadanie użytkownika, code review, test.
