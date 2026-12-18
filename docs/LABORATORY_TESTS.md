# Laboratory Tests — Smart Robot 4WD

**Wersja:** 1.6 | **Aktualizacja:** 2026-12-17

Zapis sesji: 2026-12-13. HM310T, multimetr (model i dokładność niepotwierdzone), koła bez zewnętrznego obciążenia. Brak bocznika i dostępu do oscyloskopu. 52 odczyty silników + odczyt sond.

## LAB-01 — Motor Resistance — wykonany
Sondy zwarte: wskazanie 0 Ω. Silniki odłączone; trzy odczyty na silnik. Rzeczywista dokładność i położenia wirnika niepotwierdzone.

| Wheel | R1 [Ω] | R2 [Ω] | R3 [Ω] | Stall @ 5 V [A], szac. | Stall @ 6 V [A], szac. |
|---|---:|---:|---:|---:|---:|
| FL | 5 | 5 | 5 | 1.000 | 1.200 |
| FR | 5.3 | 5.3 | 5.3 | 0.943 | 1.132 |
| RL | 5.6 | 5.6 | 5.6 | 0.893 | 1.071 |
| RR | 5.3 | 5.3 | 5.3 | 0.943 | 1.132 |

Średnia R = 5.30 Ω; rozstęp 0.60 Ω. I_stall ≈ U/R; suma 3.780 A @ 5 V i 4.536 A @ 6 V. Nie są to pomiary prądu stall ani inrush.

## LAB-02 — No-load Current — wykonany
Bezpośrednie zasilanie DC, pojedynczy silnik, odczyt ustalony. Kierunek i rzeczywiste ustawienie limitu prądowego niepotwierdzone.

| Wheel | 3 V [mA] | 4 V [mA] | 5 V [mA] | 6 V [mA] |
|---|---:|---:|---:|---:|
| FL | 80 | 87 | 86 | 100 |
| FR | 94 | 102 | 114 | 123 |
| RL | 97 | 104 | 108 | 112 |
| RR | 83 | 89 | 102 | 116 |
| Sum | 354 | 382 | 410 | 451 |

Moc sumaryczna: 1.062 / 1.528 / 2.050 / 2.706 W. Podobna kultura pracy; usunięto tarcie o obudowę jednego silnika (ID nieznane). Powtórzyć jego pomiary, jeśli wykonane przed poprawką. Test 6 V nie potwierdza napięcia znamionowego.

## LAB-03 — Starting / Running Voltage — wykonany
Zalecana procedura: wzrost od 0 V co 0.1 V do ciągłych obrotów; następnie osobne próby zmniejszania od 3 V do ostatniego napięcia ciągłych obrotów. Trzy próby każdego typu; rzeczywiste ustawienie limitu niepotwierdzone.

| Wheel | Start [V], 3 próby | Run [V], 3 próby | Start mean [V] | Run mean [V] | Delta [V] |
|---|---|---|---:|---:|---:|
| FL | 1.5 / 1.5 / 1.5 | 0.6 / 0.6 / 0.6 | 1.50 | 0.60 | 0.90 |
| FR | 1.7 / 1.7 / 1.8 | 0.8 / 0.8 / 0.8 | 1.73 | 0.80 | 0.93 |
| RL | 1.6 / 1.7 / 1.6 | 0.7 / 0.7 / 0.7 | 1.63 | 0.70 | 0.93 |
| RR | 1.4 / 1.7 / 1.5 | 0.7 / 0.7 / 0.7 | 1.53 | 0.70 | 0.83 |

Średnie globalne: start 1.60 V, run 0.70 V, delta 0.90 V. Najwyższy próg 1.8 V (FR). Przy 5 V idealne przeliczenie na PWM daje 36%, ale rzeczywisty próg wymaga testu mostka H. RR ma największy rozstęp start (0.3 V).

## LAB-03B — Bidirectional Motor Characteristics — wykonany
5 V DC, bez obciążenia zewnętrznego.

| Wheel | Forward [A] | Reverse [A] | Przewód dodatni dla Forward |
|---|---:|---:|---|
| FL | 0.087 | 0.090 | Black |
| FR | 0.122 | 0.127 | Black |
| RL | 0.110 | 0.117 | Red |
| RR | 0.105 | 0.104 | Red |

## LAB-04 — Inrush Current — wykonany edukacyjnie (FL)
HM310T 5 V, ACS712 30 A (nominalnie 66 mV/A), Rigol DS1104Z Plus. CH1 AC coupling, 1X, BW 20 MHz, 20 mV/div, 20 ms/div, rising edge, Single; zgłoszony próg trigger ok. 45.2 mV. Offset DC ok. 2.5 V; szum ok. 28–33 mVpp w normalnej akwizycji. High Resolution zmniejszał szum. Bez modyfikacji czujnika.

| Próba | Vmax [mV] | Time to peak [ms] | Settling [ms] |
|---|---:|---:|---:|
| 1 | 44.8 | 14 | 92 |
| 2 | 44.0 | 12.8 | 90 |
| 3 | 44.2 | 13 | 94 |
| Mean | 44.33 | 13.27 | 92 |

Nominalne przeliczenie amplitudy: ok. 0.672 A. Nie jest to wiarygodna granica maksymalnego prądu: szum, AC coupling, odpowiedź zasilacza i brak kalibracji ograniczają dokładność. LAB-04D (pozostałe koła) pominięty świadomie.

## LAB-05 — Stall Current — wykonany edukacyjnie (FL)
2 V, limit 0.5 A, krótkie zatrzymanie koła do ok. 1 s, zasilacz CV. Prąd jałowy 0.077 A, stall 0.355 A. U/R z LAB-01 = 0.400 A; różnica −11.25%; efektywne R = 5.63 Ω. Stosunek prądów 4.61; szacowane I²R przy R=5 Ω: 0.030 W i 0.630 W (21.3 razy). Ekstrapolacja 0.888 A @ 5 V nie jest pomiarem. Do budżetu przyjąć wstępnie 1 A dla FL z LAB-01; nie traktować jako gwarantowanej granicy. Nie powtarzać stall na pozostałych kołach bez potrzeby.

## LAB-06 — Motor Comparison — wykonany w zakresie laboratoryjnym
Porównanie LAB-01–03B: R 5–5.6 Ω, start 1.4–1.8 V, run 0.6–0.8 V, prąd jałowy @ 5 V 86–114 mA (LAB-02). Różnice uzasadniają indywidualną kalibrację i PI. RPM, moment i obciążenie niezmierzone; dalsza charakterystyka w etapach 02–05.

## LAB-07 — DRV8833 Verification — w toku
### LAB-07A — Identification — wstępnie wykonany
Zdjęcia IMG_2211.webp / IMG_2212.webp. Moduł czerwony, 16 pinów, oznaczenia VM, GND, AO1/2, BO1/2, AIN1/2, BIN1/2, STBY, NC. STBY funkcjonalnie odpowiada nSLEEP. Dokładna wersja układu i obudowy niepotwierdzona; nie zakładać 1.5 A RMS dla modułu. Referencja katalogowa oryginału: https://www.ti.com/lit/ds/symlink/drv8833.pdf .

### LAB-07B — Manual H-Bridge Control — wykonany funkcjonalnie
DRV1 kanał A, FL, HM310T 5 V, breadboard, AO1 Black, AO2 Red, BIN1/BIN2 LOW. Goldpiny przylutowane. Limit podczas diagnostyki 0.5 A; wcześniej proponowano 1.1 A, nie jest to potwierdzony limit bezpieczny modułu.

| Test | Wynik | Obserwacja |
|---|---|---|
| 07B.1 Idle | PASS | 00, silnik stoi, wskazanie 0 A |
| 07B.2 Forward | PASS | 10, obrót po poprawieniu lutów |
| 07B.3 Reverse | PASS | 01, obrót po poprawieniu lutów |
| 07B.4 Electrical | PASS funkcjonalny | spadek napięcia do wyjaśnienia |
| 07B.5 Coast/Brake | PASS jakościowy | Coast mały opór, Brake średni, wyraźna różnica |
| 07B.6 Standby | PASS statyczny | Active / Sleep / Reactivation |

Diagnostyka przed poprawką lutów: VM=5 V, STBY=5 V, AIN1=5 V, AIN2=0 V; z silnikiem AO1=AO2=5 V, I=0 A. Bez silnika Forward AO1=5 V, AO2=0 V; Reverse oba 0 V. Po poprawieniu lutów oba kierunki działają. Dokładne wadliwe połączenie nieustalone.

| Kierunek | I zasilacza [A] | abs(U silnika) [V] | Spadek względem 5 V [V] | P wejściowa szac. [mW] |
|---|---:|---:|---:|---:|
| Forward | 0.094 | 4.71 | 0.29 | 470 |
| Reverse | 0.087 | 4.76 | 0.24 | 435 |

Reverse zapisano jako moduł napięcia (założenie). Iloraz spadku i prądu zasilacza 3.09 / 2.76 Ω to jedynie wskaźnik całego toru, nie Rds(on). Prąd zasilacza obejmuje sterownik; nie zmierzono VM bezpośrednio na module pod obciążeniem ani osobnego prądu silnika. Nie potwierdzono rzeczywistych strat/sprawności. Spadek wymaga diagnostyki.

| Standby test | STBY [V] | Silnik | I zasilacza [A] |
|---|---:|---|---:|
| Active | 5 | running | 0.082 |
| Sleep | 0 | stopped | 0 (wskazanie) |
| Reactivation | 5 | running | 0.083 |

VM wyłączano między zmianami STBY. Nie potwierdzono przełączania dynamicznego ani rzeczywistego prądu uśpienia. Brake nie jest hamulcem postojowym; Sleep oznacza wybieg.

### LAB-07 — pozostałe kanały (2026-12-14)
DRV1 B: Idle, Forward, Reverse PASS. Forward 0.083 A / 4.83 V; Reverse 0.083 A / 4.79 V (moduły napięcia). DRV2 A/B: użytkownik potwierdził testy i prawie identyczne wyniki; brak liczb. 4/4 kanały funkcjonalnie sprawdzone, nie kwalifikowane prądowo.

### LAB-07C — Voltage Drop Diagnostics
DRV1 A, FL Forward: zasilacz 5.01 V, VM–GND 4.82 V, AO1–AO2 4.80 V, zaciski silnika 4.74 V, I wejściowy 0.080 A. Spadki kolejno 190, 20, 60 mV; razem 270 mV. 92.6% poza modułem. Ilorazy U/I: 2.375, 0.25, 0.75 Ω, orientacyjne (prąd wejściowy, pomiary sekwencyjne). Nie ustalono wadliwego styku. Finalnie bez breadboard/Dupont w torze mocy.

### LAB-07D — Thermal Verification
DRV1 A, FL bez obciążenia, 5 V, limit 0.5 A; Thermal Master P3. Ambient 20°C; T0 23.8, T30s 24.0, T1min 24.1, T3min 24.2, T5min 24.1°C. PASS jałowo; nie potwierdza ratingu.

### LAB-07E — Current Rating Assessment
Przy orientacyjnym R=0.25 Ω straty I²R: 1.6 mW @ 0.08 A, 62.5 mW @ 0.5 A, 250 mW @ 1 A na kanał; dwa kanały @ 1 A: 0.5 W. Model uproszczony, nie kwalifikacja. Wersja obudowy i rating ciągły nieustalone. LAB-07 ukończony edukacyjnie.

## LAB-08 — Power Supply Design (w toku)
### LAB-08A/B — Motor Voltage / Current Budget — wykonane
Użytkownik zatwierdził nominalne 5 V napędu. 4/5/6 V: suma prądów jałowych 0.382/0.410/0.451 A, szac. stall 3.02/3.78/4.54 A. Logika szac. Nano 30–50 mA, enkodery 40–100 mA, RX 30–100 mA, razem 100–250 mA (nie pomiar). Budżet logiczny 1 A, planowany test 0.5 A. Pakiet nominalnie 22.2 Wh. Początkowa propozycja buck 5 A zastąpiona wyborem posiadanych modułów: Hobbywing 5 V/3 A (max 5 A, czas nieznany) dla obu DRV; MP1584 dla logiki. Stall 3.78 A przekracza rating ciągły UBEC; nie zakładać bezpieczeństwa stall. Wybór warunkowy.

### LAB-08C — Hobbywing UBEC
C.1 Line Regulation, bez obciążenia, HM310T:

| VIN [V] | VOUT [V] |
|---:|---:|
| 8.4 | 5.281 |
| 8.0 | 5.281 |
| 7.4 | 5.281 |
| 7.0 | 5.281 |
| 6.8 | 5.281 |
| 6.6 | 5.281 |
| 6.4 | 5.281 |
| 6.2 | 5.280 |
| 6.0 | 5.159 |

CONDITIONAL PASS: plateau +5.62% vs 5 V, przekracza kryterium 5.25 V o 31 mV. Dropout prawdopodobny poniżej 6.2 V bez obciążenia; nie jest to próg odcięcia baterii. Stall szac. przy 5.281 V ~3.99 A.

C.2 Load Regulation: VIN 7.4 V, limit 4 A, CV; 4 TT równolegle bez DRV. Swobodnie 5.125 V, IIN 0.290 A; wszystkie zablokowane 3.72 V, IIN 2.2 A. Bezpośrednio z HM310T 5.1 V CV podobny spadek (bez liczby), skręcone przewody/WAGO. Wskazuje na udział okablowania, nie dowodzi braku problemu UBEC. CONDITIONAL PASS jałowo; stall nie spełnia kryterium; diagnostykę odłożono na życzenie użytkownika. Nie powtarzać stall.

C.3 Output Ripple: VIN 7.4 V, Rigol AC, 10X, BW20 MHz. Bez obciążenia Vpp zmienne 29–100 mV; zapis 52 mV @ 5 µs/div, 20 mV/div. Cztery silniki bez dodatkowego C: 6.48 Vpp @ 5 ms/div, 2 V/div; po jednym wspólnym 100 nF w punkcie skręcenia przewodów wszystkich czterech silników: 400 mVpp @ 5 ms/div, 100 mV/div. Obserwowana redukcja 93.8%, nie kontrolowana charakterystyka filtra; możliwe artefakty sondy i przewodów. Kryterium 100 mVpp pod obciążeniem przekroczone. COMPLETED edukacyjnie.

C.4 Thermal: T0 24°C, po kilku minutach 26°C przy 4 silnikach swobodnie; po zablokowaniu dwóch <30°C, czas nieznany. PASS edukacyjny, brak temperatury otoczenia i pełnego obciążenia 3 A.

C.5 Transient Response: SKIPPED na życzenie użytkownika (brak odpowiedniego stanowiska), koncepcja omówiona; odłożyć do integracji. C.6 Full Load 3 A: DEFERRED, brak obciążenia elektronicznego/rezystorów mocy. LAB-08C zakończony edukacyjnie, kwalifikacja otwarta.

### LAB-08D — MP1584 Logic Power Supply
D.1/D.2: bez obciążenia VOUT 5.062 V w zakresie VIN 5.3–9 V według obserwacji użytkownika; VIN 5 V → 4.925 V. Napięcie przed regulacją niepodane. Ustawienie 5.062 V pozostawiono; +1.24%, kryterium 4.85–5.15 V spełnione bez obciążenia. Headroom 0.238 V przy VIN 5.3 V; pod obciążeniem nieznany. PASS no load.

D.3: VIN 7.4 V (ustawienie procedury), 4 TT swobodnie, 4.850 V na zaciskach silników, IIN 0.300 A, PIN 2.22 W. Różnica vs no load 212 mV (4.19%), obejmuje przewody. CONDITIONAL PASS; testy 1/2 silników i VIN 6 V pod obciążeniem niewykonane. Nie wyznaczono prądu wyjściowego ani sprawności.

D.4: VIN 7.4 V, bez silników i dodatkowego C: 96.8 mVpp, AC, 10X, BW20 MHz, 20 mV/div, 1 ms/div, 500 MSa/s. Regularny przebieg piłokształtny, okres rzędu 1 ms; pulse skipping hipoteza, nie potwierdzona. Cztery silniki bez C: ~300 mVpp; po dodaniu wspólnego 100 nF praktycznie bez zmiany (nie osobny dokładny odczyt). Test jednego silnika pominięty. COMPLETED — kryterium 50 mVpp przekroczone; pomiar z docelową logiką wymagany.

D.5: 4 TT swobodnie 29–30°C; po stall dwóch silników ponad minutę ~48°C. Temperatura początkowa/ambient i prąd stall niepodane. PASS edukacyjny przy swobodnej pracy, nie kwalifikacja termiczna. Długi stall grozi uszkodzeniem silników; nie powtarzać. LAB-08D zakończony edukacyjnie.

### LAB-08E — Power Protection & Distribution — zakończony projektowo

#### E.1A — Battery Identification
Zeee Li-ion 2S, 7.4 V, 3000 mAh, 22.2 Wh, Deans T-plug i trzyżyłowe złącze balansera (JST-XH wizualnie). Posiadany. Rating rozładowania i obecność wewnętrznego BMS niepotwierdzone. Posiadany zewnętrzny HX-2S-JH20 V1.0; rating, progi i balansowanie niezweryfikowane.

#### E.1B — Individual Cell Voltage Measurement
UNI-T UT61E+, DC, pakiet bez obciążenia, BMS odłączony.
| Measurement | Voltage [V] |
|---|---:|
| Cell 1 (black–white) | 3.787 |
| Cell 2 (white–red) | 3.788 |
| Total (black–red) | 7.575 |
Delta 1 mV; suma zgodna z odczytem. PASS zgodności wskazań, nie test pojemności ani zdrowia ogniw.

#### E.1C — BMS Passive Verification
BMS bez zasilania: B+–P+ 0.01 Ω; B−–P− OL; B+–B− OL; P+–P− OL. Diode test: red B− / black P− 1.8 V; odwrotnie OL. Zgodne z hipotezą przełączania po stronie ujemnej, nie dowód topologii ani działania zabezpieczeń. C.3 aktywne testy odłożone do V2; tylko jeden zasilacz, brak symulatora dwóch ogniw. Nie podłączano BMS do pakietu.

#### E.1D — CAMWAY Battery Alarm Verification
Posiadany CAMWAY 1S–8S. Test bez obciążenia, odniesienie do wcześniejszych wskazań multimetru (założenie niezmienionego napięcia).
| Measurement | UNI-T [V] | CAMWAY [V] | Error [mV] |
|---|---:|---:|---:|
| Cell 1 | 3.787 | 3.77 | -17 |
| Cell 2 | 3.788 | 3.80 | +12 |
| Total | 7.575 | 7.57 | -5 |
PASS według roboczego kryterium ±20 mV w jednym punkcie. Delta wskazań CAMWAY 30 mV vs UNI-T 1 mV; nie kwalifikacja dokładności całego zakresu.
| Threshold [V/cell] | Expected | Actual |
|---|---|---|
| 3.4 | OFF | OFF |
| 3.8 | ON | ON |
| 3.9 | ON | ON |
| 3.4 recovery | OFF | OFF |
Próg początkowy niezmierzony; brak dodatkowych obserwacji. PASS 4/4; czas reakcji i histereza niezmierzone.

#### E.1E — Protection Architecture
Użytkownik zatwierdził V1 bez dodatkowego BMS, CAMWAY jako wizualny i dźwiękowy alarm. Roboczy próg 3.4 V/cell; po alarmie zatrzymać i wyłączyć robota. Nie jest to automatyczne odcięcie. BMS i programowy cutoff odłożone do V2. Użycie pakietu wyłącznie pod nadzorem po kwalifikacji etapu 07; odłączać alarm przy przechowywaniu. Ładować właściwą ładowarką 2S z balanserem, poza robotem. Nie testować zabezpieczeń przez zwarcie ani nadmierne rozładowanie rzeczywistych ogniw.

#### E.2 — Main Fuse & Switch
Kandydat 5 A na dodatnim przewodzie blisko baterii, następnie wyłącznik DC. Standard Blade posiadany (wartości niepotwierdzone), Mini Blade w dostawie. Oprawka i wyłącznik do potwierdzenia. Model: Pout = 5 × 3.779 + 5.062 × 0.2 = 19.9074 W; przy założeniu 85% sprawności Iin = 23.42/Vbat: 2.79 A @8.4 V, 3.16 A @7.4 V, 3.44 A @6.8 V, 3.66 A @6.4 V. To hipotetyczny stall przy utrzymaniu napięcia, nie pomiar ani dopuszczalny stan pracy UBEC. 3 A rozważono, preferowany kandydat 5 A; finalny dobór po ratingu pakietu, przewodów, złączy, wyłącznika, charakterystyce bezpiecznika i pomiarach. Bezpiecznik nie chroni indywidualnie silników ani nie gwarantuje ochrony UBEC. Design complete, qualification pending.

#### E.3 — Power Distribution
Zatwierdzono XT60 BAT_IN / 18 AWG, XT30 MOTOR_OUT / 20 AWG, JST-XH LOGIC_OUT / 22 AWG, silniki 22 AWG, sygnały JST-XH / 26 AWG. Użytkownik potwierdził posiadanie złączy i przewodów. Złącze pojedynczego silnika i pinout interfejsów do ustalenia. Adapter Deans–XT60 wymagany, dostępność niepotwierdzona. Osobne dodatnie szyny, wspólna masa, bez breadboard/Dupont w finalnym torze mocy. Design complete.

#### E.4 — Decoupling & Filtering
Konfiguracja początkowa: 4 × 100 nF/50 V ceramiczne bezpośrednio na zaciskach silników, 2 × 470 µF/16 V i 2 × 100 nF/50 V przy DRV (VM–GND), 100 µF/16 V i 100 nF/50 V przy logice. Razem 10 szt. Dostępność niepotwierdzona; inwentaryzacja i montaż odłożone. Wartości robocze, sprawdzić istniejące C, stabilność, inrush, ripple i regeneracyjne przepięcia VM. Skręcać pary silnikowe. Nie łączyć wyjść mostków. Design complete, not tested.

### LAB-08F — Laboratory Closure — COMPLETED (2026-12-16)
Przegląd wyników, decyzje i aktualizacja dokumentacji v1.4. Użytkownik zaakceptował przejście dalej i poprosił o komplet dokumentacji przed następną sesją. Stage 01 zakończony edukacyjnie; nie jest to kwalifikacja do jazdy akumulatorowej. Integracja baterii pozostaje w etapie 07.

## Granica etapu 01
LAB-01–08 zakończone w zakresie edukacyjnym/projektowym. Był to stan na zakończenie etapu 01; późniejsze testy poniżej. Preferowane interaktywne tabele pomiarowe z uwagami; nie wymagać powtarzania reprezentatywnych eksperymentów na wszystkich kołach bez potrzeby kalibracji lub bezpieczeństwa.

## Stage 02 — First Motor & DRV8833 (2026-12-17)
Zakończenie edukacyjne potwierdzone przez użytkownika. Szczegółowe dane liczbowe nie były dostępne w zachowanym pakiecie v1.4; nie rekonstruowano ich z domysłów. Działanie PWM silnika FL potwierdza dodatkowo 03.03B. Stan firmware i ograniczenia: ENGINEERING_LOG.md.

## Stage 03 — Encoder E_FL (2026-12-17)

### 03.01 — Identification — PASS
Zdjęcia: WCMCU, czujnik szczelinowy IR, OUT/VCC/GND, jeden kanał, tarcza na osi koła. Identyczny wizualnie moduł deklaruje 3.3–5 V; dokładna wersja IC niepotwierdzona.

### 03.02A — Static Output — PASS
| Parametr | Wynik |
|---|---:|
| Zasilanie nominalne | 5.00 V |
| Limit prądu (procedura) | 50 mA |
| OUT przy odsłoniętej wiązce | 4.96 V |
| OUT przy zasłoniętej wiązce | 0 V |
| Pobór | 20 mA |
| LED odsłonięta | ON |
| LED zasłonięta | OFF |
Poziomy zgodne z 5 V logiką; LED działa odwrotnie od opisu podobnego modułu.

### 03.03A — Manual Rotation — PASS
Rigol: prostokąt 0–5 V, nieregularny okres zależny od ruchu ręcznego.

### 03.03B — Motor Driven Signal — PASS funkcjonalny
| PWM | Duty [%] | f [Hz] | Vpp [V] | RPM (20 PPR) |
|---:|---:|---:|---:|---:|
| 64 | 25 | 0 | 1.24 | 0 |
| 128 | 50 | 43 | 5.70 | 129 |
| 192 | 75 | 55 | 5.56 | 165 |
| 255 | 100 | 62 | 5.50 | 186 |
PWM 64 nie rusza od spoczynku. Odczyty f orientacyjnie uśrednione, fluktuowały; koło bez zewnętrznego obciążenia. RPM wyliczone z f × 60/20 po kalibracji, nie niezależny pomiar RPM.

### 03.03C — Signal Integrity — PASS warunkowy
| PWM | Vmin [V] | Vmax [V] | Vpp [V] |
|---:|---:|---:|---:|
| 0 | 4.80 | 5.04 | 0.28 |
| 64 (krótko, zatrzymany) | 4.36 | 5.16 | 0.80 |
| 128 | -0.28 | 5.08 | 5.32 |
| 255 | -0.28 | 5.08 | 5.30 |
Odczyty wpisano bez korygowania różnic Vpp vs Vmax−Vmin (możliwa odmienna akwizycja). Min/max w absolutnych granicach ATmega328P przy VCC=5 V: -0.5 do VCC+0.5 V (datasheet Microchip DS40002061A); granice nie są zalecanym zakresem pracy. Krótkie zakłócenia, napięcia i wspólna masa wymagają ponownego sprawdzenia przy pełnej integracji. Brak dowodu odporności na wszystkie przepięcia; nie zmieniono filtracji.

### 03.04A — PPR Calibration — PASS
20 fizycznych szczelin, 20 impulsów na pełny obrót koła. 18° przy pojedynczym zboczu; jeden kanał, brak niezależnej informacji o kierunku.

### 03.05 — Digital Input / Polling — PASS
E_FL → D2, Nano przez USB, 5 V z Nano (bez dodatkowego zasilania enkodera), silnik wyłączony. Serial 115200. Odczyt digitalRead, wykrycie zmiany, następnie LOW→HIGH. Użytkownik potwierdził 20 zliczeń po pełnym obrocie. W repo poprawiono odczyt początkowy w setup() po pinMode; test tej konkretnej poprawki nie zgłoszony osobno.
### 03.06 — Hardware Interrupts — W TOKU
Teoria i zadanie 03.06A omówione. Brak implementacji ISR i testu. Kolejny krok: attachInterrupt, callback zlicza volatile uint32_t, loop pusty; następnie nauczyć atomowej migawki i wydruku poza ISR.

## 03.07C — RPM Validation
Reported by Piotr on 2026-12-18. E_FL, 20 PPR, nominal 1000 ms sample. Stationary 0 RPM, slow manual rotation 39 RPM, faster 96 RPM, stopped again 0 RPM. Functional response observed. No calibrated reference or period measurement recorded.
