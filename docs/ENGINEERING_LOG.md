# Engineering Log

**Projekt:** Smart Robot 4WD | **Wersja dokumentu:** 1.6 | **Aktualizacja:** 2026-12-17

Źródło: Plan budowy robota 4WD.txt oraz dotychczasowe ustalenia projektu.

## 2026-12-11 — LOG-001 — Inicjalizacja
- Podwozie z czterema silnikami i enkoderami zmontowane według informacji użytkownika.
- Przyjęto Arduino Nano i dwa DRV8833 zamiast ESC.
- Przygotowano plan i strukturę dokumentacji.
- Nie wykonano lub nie udokumentowano jeszcze pomiarów elektrycznych ani testów firmware.
- Następny krok: identyfikacja modułów i testy laboratoryjne.

## LOG-002 — Sesja laboratoryjna (zapis 2026-12-13)
- HM310T i multimetr; brak dostępu do oscyloskopu i bocznika.
- LAB-01, LAB-02, LAB-03 wykonane: 52 odczyty silników, dodatkowo odczyt sond 0 Ω.
- Usunięto tarcie jednego silnika o obudowę; nie ustalono którego ani czy pomiary powtórzono po poprawce.
- Szczegółowe dane i obliczenia: [LABORATORY_TESTS](LABORATORY_TESTS.md).
- 5 V pozostaje kandydatem; brak potwierdzenia napięcia znamionowego i obciążalności DRV8833.
- Następny krok: LAB-03B, prąd w obu kierunkach i polaryzacja.
- PASS oznacza wykonanie testu, nie certyfikację silnika.

## LOG-003 — Sesja laboratoryjna 2026-12-14
- LAB-03B: pomiary obu kierunków wszystkich kół, ustalona polaryzacja.
- LAB-04: trzy przebiegi FL, ACS712 30 A i Rigol; nominalnie 0.672 A, duża niepewność. Pozostałe koła pominięte edukacyjnie.
- LAB-05: FL 2 V, 0.355 A stall, 0.077 A jałowo; LAB-06 porównanie wykonane.
- LAB-07A: identyfikacja modułu ze zdjęć, wersja układu niepotwierdzona.
- LAB-07B: lutowanie goldpinów, problem braku obrotów usunięty przez poprawienie lutów. Dokładny styk nieustalony. Wszystkie 6 testów funkcjonalnie wykonane.
- Forward 94 mA / 4.71 V; Reverse 87 mA / 4.76 V (moduł). Spadek 0.24–0.29 V otwarty.
- Coast mały opór, Brake średni. Standby: 82 / 0 / 83 mA; test statyczny, nie dynamiczny.
- Szczegółowe wyniki: [LABORATORY_TESTS](LABORATORY_TESTS.md).
- Etap 01: 7/9. Następna sesja: LAB-07 pozostałe kanały, spadek, termika; LAB-08 projekt zasilania. Arduino niepodłączone w ramach udokumentowanych testów; PWM przeniesione do etapu 02.

## LOG-004 — Sesja 2026-12-14 / 2026-12-15
- LAB-07: DRV1 B 83 mA w obu kierunkach, 4.83/4.79 V; DRV2 A/B użytkownik potwierdził bez danych liczbowych. Diagnostyka 5.01/4.82/4.80/4.74 V, 80 mA; większość spadku poza modułem. Termika DRV max 24.2°C, ambient 20°C. LAB-07 zakończony edukacyjnie.
- Zatwierdzono 5 V napędu, Hobbywing UBEC 3 A/max 5 A i MP1584 dla logiki. Inwentaryzacja posiadanych przetwornic; brak potwierdzenia nowych zakupów.
- UBEC: 5.281 V no load, 5.125 V przy 4 TT, 3.72 V przy stall 4 TT; podobny spadek przy bezpośrednim zasilaniu. Ripple 52 mV no load, 6.48 V przy 4 TT, 400 mV po wspólnym 100 nF. Temperatura 24→26°C, przy stall 2 TT <30°C. Transient pominięty na życzenie użytkownika.
- MP1584: 5.062 V dla VIN 5.3–9 V no load; 4.925 V przy VIN 5 V. 4 TT: 4.850 V na zaciskach, 300 mA wejściowo. Ripple 96.8 mV no load, ~300 mV z 4 TT, bez zauważalnej zmiany po 100 nF. Temperatura 29–30°C, przy stall 2 TT ponad minutę ~48°C. Nie powtarzać stall.
- Szczegółowe dane, warunki i ograniczenia: [LABORATORY_TESTS](LABORATORY_TESTS.md). Pełne ratingi, ripple i transient pozostają otwarte. Brak obciążenia elektronicznego i rezystorów mocy.
- Etap 01: 8/9; następny LAB-08E.1 Battery Protection, potem E.2–E.4 i F. Arduino nie rozpoczęto. Użytkownik preferuje swobodny opis wyników.

## LOG-005 — Sesja 2026-12-15/16 — Power Protection & Stage 01 Closure
- Zeee 2S i HX-2S-JH20 V1.0 fizycznie potwierdzone. Pakiet 3.787/3.788 V, łącznie 7.575 V. BMS testy pasywne: 0.01 Ω B+–P+, pozostałe OL; diode test 1.8 V / OL. Aktywne testy odłożone; BMS nie podłączono.
- CAMWAY 3.77/3.80/7.57 V, błędy −17/+12/−5 mV. Alarm OFF/ON/ON/OFF przy 3.4/3.8/3.9/3.4 V. PASS funkcjonalny.
- ADR-016: użytkownik zaakceptował V1 bez dodatkowego BMS. CAMWAY jako alarm, 3.4 V/cell roboczo; brak automatycznego odcięcia. BMS i cutoff V2.
- E.2: model prądu baterii, 5 A kandydat. Standard Blade posiadany, Mini Blade w dostawie; finalny rating i wyłącznik otwarte.
- ADR-017: standard XT60/XT30/JST-XH i 18/20/22/26 AWG zaakceptowany; złącza i przewody posiadane.
- E.4: robocze wartości filtracji, brak potwierdzenia stanu kondensatorów; testy odłożone. Nie wykonywano montażu mobilnego.
- E/F zamknięte projektowo/edukacyjnie; komplet v1.4. Następna sesja Stage 02.01, Nano + DRV1 A + FL, zasilacz laboratoryjny. Firmware nie rozpoczęty.
- Preferencja użytkownika: interaktywne tabele pomiarowe z uwagami. Szczegóły: LABORATORY_TESTS.md.

## LOG-006 — 2026-12-17 — Stage 02 closure (rekonstrukcja)
- Użytkownik potwierdził zakończenie modułu 02; brak pełnego raportu liczbowego v1.5 w dostępnych zapisanych plikach. PlatformIO upload działa, test napędu PWM potwierdzony również w etapie 03.
- Repozytorium https://github.com/pnowak2/Smart-Robot-4WD (main, odczyt 2026-12-17): platformio.ini [env:nanoatmega328], platform atmelavr, board nanoatmega328new, framework arduino, monitor_speed 115200. MotorDriver.h/.cpp: constructor(standByPin,input1Pin,input2Pin), begin(), driveForward(uint8_t), coast(), brake(). begin ustawia STBY i oba wejścia LOW. Reverse i jawny sleep nie występują w aktualnym API; nie deklarować ich zaimplementowania.
- W kodzie laboratoryjnym udostępnionym na początku 03: STBY D4, AIN1 D5, AIN2 D6. To układ tymczasowy, nie docelowy pinout WIRING.md. Do uzgodnienia przed pełną integracją.

## LOG-007 — 2026-12-17 — Stage 03 encoder
- Zatwierdzono nazwy E_FL/E_FR/E_RL/E_RR oraz M_FL/M_FR/M_RL/M_RR (ADR-018).
- Zdjęcia E_FL: WCMCU, trzy piny OUT/VCC/GND, czujnik szczelinowy IR; tarcza na osi wyjściowej przekładni. 03.02A @5 V: OUT odsłonięta 4.96 V, zasłonięta 0 V, LED ON/OFF odpowiednio, 20 mA.
- 03.03A: ręczny obrót daje nieregularny prostokąt 0–5 V. 03.03B: PWM 64/128/192/255 → 0/43/55/62 Hz, Vpp 1.24/5.70/5.56/5.50 V. PWM 64 nie rusza. Odczyty częstotliwości uśrednione orientacyjnie ze względu na fluktuacje.
- 03.03C: PWM 0/64/128/255; min 4.80/4.36/−0.28/−0.28 V, max 5.04/5.16/5.08/5.08 V, Vpp 0.28/0.80/5.32/5.30 V. PASS funkcjonalny, nie pełna kwalifikacja EMI.
- 03.04A: 20 szczelin, 20 impulsów/obrót. 03.05: polling i detekcja rising edge — użytkownik potwierdził 20 zliczeń/obrót. Enkoder zasilany z 5 V Nano USB w teście, D2; motor wyłączony.
- Repo main src/main.cpp (blob a9d3f368b9bb4952373980c3407f2fb5d1d24b4c) zawiera poprawioną inicjalizację previousEncoderValue w setup(), uint32_t pulseCount, polling, Serial 115200, zliczanie LOW→HIGH. To stan kodu na zakończenie sesji.
- 03.06A omówione attachInterrupt, digitalPinToInterrupt, RISING, ISR i volatile — zadanie pozostaje niewykonane. Następna sesja: implementacja ISR, następnie atomowa migawka i pomiar RPM. Uczyć API przed zadaniami (ADR-020).
- Stan 03: 5/10 kroków zakończonych; szczegóły w LABORATORY_TESTS.md.

## Szablon kolejnego wpisu
- Data / ID / etap:
- Cel i hipoteza:
- Konfiguracja sprzętu, wersja firmware:
- Przyrządy, zakresy, warunki:
- Procedura:
- Wyniki (wartości, jednostki, zdjęcia/przebiegi):
- Kryterium i rezultat PASS / FAIL / NOT TESTED:
- Wnioski i ograniczenia:
- Decyzje / otwarte kwestie:
- Następny krok:

Dopisywać wpisy chronologicznie; nie nadpisywać historycznych wyników.

## 2026-12-19 — Handoff from ChatGPT
Local main at 00a90ba uses E_FL, D2 RISING, a volatile counter, an atomic snapshot and actual elapsed milliseconds. The 1000 ms window yields nominal 3 RPM/count. Piotr reported 03.07C results. Next exercise 03.07E is not implemented. Period measurement, EMA and FSM were discussed only.
