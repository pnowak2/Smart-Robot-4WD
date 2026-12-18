# Smart Robot 4WD — Project Status
Updated 2026-12-19 from v1.6, Piotr’s test report and local Git revision 00a90ba.

Stages 01 and 02 completed in educational scope. Stage 03 active. Stages 04–08 pending.
03.06 ISR and atomic snapshot implemented. 03.07C reported 0 → 39 → 96 → 0 RPM. Fixed-window resolution discussed. No independent absolute accuracy check yet.

## Resume at 03.07E — Pulse Period Measurement
Piotr knows the formula and has discussed first pulse, timeout and restart. Start with one exercise: capture successive RISING timestamps on E_FL using micros(), retain pulseCount, print valid intervals in microseconds outside the ISR via a consistent atomic snapshot. First edge only arms timing. Check faster rotation gives shorter intervals. No full solution unless requested.
Later handle stop and restart, validate with the Rigol, compare with pulse counting, then resume 03.08–03.10. No estimator, timeout, filter, FSM or PI rate has been selected.

## Otwarte kwestie
| ID | Kwestia | Status |
|---|---|---|
| O-01 | Rating silników | Nieznany; pomiary edukacyjne wykonane |
| O-02 | DRV8833 rating ciągły i termika pod obciążeniem | 4/4 kanały funkcjonalne, rating nieznany |
| O-03 | PPR i poziomy enkoderów | E_FL 20 PPR / 0–4.96 V statycznie; pozostałe trzy otwarte; EMI do integracji |
| O-04 | UBEC/MP1584 dropout pod obciążeniem, transient, hamowanie | Odłożone do integracji; UBEC 3 A niezweryfikowane |
| O-05 | Rating pakietu, bezpiecznik, wyłącznik, ochrona 2S | V1 CAMWAY; 5 A kandydat; kwalifikacja etap 07; BMS/cutoff V2 |
| O-06 | RC, poziomy i failsafe | Otwarte |
| O-07 | Firmware i PI | ISR and fixed-window RPM implemented. Period measurement and PI pending |
| O-08 | Spadki w przewodach | Zlokalizowano głównie poza DRV; poprawić finalne połączenia |
| O-09 | Silnik z usuniętym tarciem | ID i kolejność pomiarów nieustalone |
| O-10 | Ripple | MP1584 96.8 mVpp no load >50 mV; UBEC pod silnikami >100 mV; sprawdzić docelowe szyny |
| O-11 | USB i zewnętrzne 5 V Nano | Nie łączyć do weryfikacji układu zasilania |
| O-12 | Kondensatory i stabilność filtracji | Inwentaryzacja i testy odłożone |
| O-13 | Adapter Deans–XT60, oprawka, pinout złączy | Do potwierdzenia przed integracją |
| O-14 | Pinout stanowiska Stage 02 vs docelowy | D4/D5/D6 tymczasowe; uzgodnić przed 05 |
| O-15 | Encoder signal integrity | E_FL -0.28 V min, 5.16 V max w 03.03C; ponowna weryfikacja z pełnym napędem |

## Ostatnia decyzja
ADR-016: V1 bez dodatkowego BMS, CAMWAY wizualny/audio, roboczo 3.4 V/cell. ADR-017: standard złączy i przewodów zatwierdzony, posiadane. Filtracja robocza, niezweryfikowana. Użytkownik preferuje interaktywne tabele pomiarowe z uwagami. Stage 01 i 02 zamknięte edukacyjnie; ADR-018 nazewnictwo pozycyjne; ADR-019 PPR/ISR; ADR-020 metodyka nauki. Mobilna integracja niezatwierdzona.

## Wznowienie
Odczytaj ten dokument, [MASTER_PLAN](MASTER_PLAN.md) i ostatnie wpisy [ENGINEERING_LOG](ENGINEERING_LOG.md). Kontynuuj pierwsze nieukończone zadanie. Nie oznaczaj testów jako ukończonych bez wyników.
