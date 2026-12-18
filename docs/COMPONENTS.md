# Components / Bill of Materials

**Projekt:** Smart Robot 4WD | **Wersja dokumentu:** 1.6 | **Aktualizacja:** 2026-12-17

Źródło: Plan budowy robota 4WD.txt oraz dotychczasowe ustalenia projektu.

## Lista części
Statusy: posiadane — potwierdzone przez użytkownika; planowane — przewidziane w architekturze; do potwierdzenia — brak pewnej informacji o dostępności lub dokładnej wersji. Zamówione — potwierdzone oczekiwanie na dostawę.

| ID | Element | Ilość | Status | Parametry / uwagi |
|---|---|---:|---|---|
| CHASSIS | Podwozie 4WD | 1 | Posiadane | Zmontowane |
| M_FL / M_FR / M_RL / M_RR | DC TT | 4 | Posiadane | 3–6 V założenie; R 5,0–5,6 Ω; prąd jałowy @ 5 V 86–114 mA; stall @ 5 V szac. 0,89–1,00 A; [pomiary](LABORATORY_TESTS.md) |
| E_FL / E_FR / E_RL / E_RR | Enkoder optyczny | 4 | Posiadane | WCMCU, 3 piny OUT/VCC/GND; E_FL potwierdzony @ 5 V, 20 mA, 20 PPR; pozostałe do kalibracji |
| MCU | Arduino Nano ATmega328P | 1 | Posiadane | Logika 5 V; Nano ATmega328P, PlatformIO nanoatmega328new |
| DRV1 | DRV8833 | 1 | Posiadane | Kanały A/B PASS funkcjonalny; wersja nieznana |
| DRV2 | DRV8833 | 1 | Posiadane | A/B PASS według użytkownika, brak liczb |
| TX/RX | RadioLink RC6GS/R7FG | 1 zestaw | Do potwierdzenia | RadioLink posiadany; dokładne modele sprawdzić |
| BAT | Zeee Li-ion 2S | 1 | Posiadane | 7,4 V, 3000 mAh, 22,2 Wh; Deans T-plug; balanser; rating i wewnętrzny BMS nieznane |
| REG1 | Hobbywing UBEC | 1 | Posiadane, wybrane | 5 V/3 A, max 5 A; 5.281 V no load; kwalifikacja otwarta |
| REG2 | MP1584 | 1 | Posiadane, wybrane | 5.062 V; ripple i obciążenie docelowe do weryfikacji |
| C1–4 | Kondensator ceramiczny | 4 | Planowane | 100 nF/50 V przy silnikach; stan niepotwierdzony |
| C5–6 | Kondensator filtrujący | 2 | Planowane | 470 µF/16 V przy DRV; stan niepotwierdzony |
| C7 | Kondensator filtrujący | 1 | Planowane | 100 µF/16 V przy logice; stan niepotwierdzony |
| R1 | Pull-down nSLEEP | 1 | Planowane warunkowo | 10 kΩ, zależnie od modułu |
| C8–10 | Ceramiczne local decoupling | 3 | Planowane | 100 nF/50 V, 2 przy DRV, 1 przy logice |
| F1 | Standard Blade | wg potrzeb | Posiadane | Wartości niepotwierdzone |
| F2 | Mini Blade | wg potrzeb | Zamówione | 5 A kandydat, dostępność tej wartości niepotwierdzona |
| SW1 / holder | Wyłącznik DC / oprawka | po 1 | Do potwierdzenia | Rating do weryfikacji |
| UV | CAMWAY 1S–8S | 1 | Posiadane | PASS funkcjonalny; 3.4 V/cell roboczo |
| BMS | HX-2S-JH20 V1.0 | 1 | Posiadane, odłożone V2 | Testy pasywne; rating nieznany |
| W | XT60, XT30, JST-XH; 18/20/22/26 AWG | wg potrzeb | Posiadane | Standard ADR-017; mocowania do ustalenia |
| ADAPTER | Deans–XT60 | 1 | Do potwierdzenia | Polaryzacja i rating do sprawdzenia |

## Wyniki dodatkowe
FL stall 0.355 A @ 2 V; inrush nominalnie 0.672 A @ 5 V (duża niepewność). Prąd jałowy obu kierunków 87–127 mA @ 5 V. Breadboard, goldpiny i przewody użyte w LAB-07B.

## DRV8833 — ograniczenia
Plan podaje do 1,5 A RMS i 2 A szczytowo na kanał; zależne od obudowy układu, PCB i chłodzenia. Nie traktować jako gwarantowanej obciążalności modułu. Zweryfikować prąd obu kanałów jednocześnie, ograniczenie prądowe i termikę.

## Przyrządy
Zasilacz laboratoryjny z ograniczeniem prądu, multimetr, oscyloskop. HM310T, multimetr (UNI-T UT61E+ według informacji użytkownika; model użyty do każdego odczytu niepotwierdzony), Rigol DS1104Z Plus i ACS712 30 A dostępne. Bocznik nieużywany. Thermal Master P3 dostępna; brak rezystorów mocy i elektronicznego obciążenia.

## Aktualizacja BOM
Dla każdej części dopisać model, producenta, datasheet, ilość, status, datę zakupu i wynik weryfikacji, gdy będą znane.

## Pozostałe posiadane przetwornice (poza wybraną konfiguracją)
Drugi Hobbywing 3 A/max 5 A; Henge 4 A/max 6 A i 6 A/max 8 A (deklarowane VIN 7–25.5 V); Matek UBEC Duo (VIN 7–26 V); żółty UBEC 8 A/max 16 A (VIN 6–36 V, opcja 5.2 V); XL4015 CV. Parametry z oznaczeń/rozmowy, nie kwalifikowane. Koszyki LM2596, XL6009, XL4015 CC/CV, Henge 8 A i inne propozycje nie są potwierdzonymi zakupami.

## Encoder qualification — 2026-12-17
E_FL: jednokanałowy optyczny czujnik szczelinowy IR, PCB WCMCU; specyfikacja podobnego modułu 3.3–5 V (https://www.nznelectronics.co.nz/products/slot-type-photoelectric-interrupter-sensor-module), dokładny układ scalony nieczytelny. Złącze OUT/VCC/GND. Pomiar 5 V: HIGH 4.96 V (wiązka odsłonięta, LED ON), LOW 0 V (zasłonięta, LED OFF), pobór 20 mA. Tarcza 20 szczelin na osi wyjściowej przekładni; 20 PPR potwierdzono mechanicznie i programowo. 18°/zliczenie jednego zbocza. E_FR/E_RL/E_RR do indywidualnej weryfikacji w etapie 05; 80 mA to szacunek dla czterech.
