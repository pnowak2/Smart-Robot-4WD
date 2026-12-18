# Architecture Decision Records

**Projekt:** Smart Robot 4WD | **Wersja dokumentu:** 1.6 | **Aktualizacja:** 2026-12-17

Źródło: Plan budowy robota 4WD.txt oraz dotychczasowe ustalenia projektu.

## ADR-001 — Arduino Nano
**Status:** przyjęta. **Data:** 2026-12-11.
ATmega328P jako centralny kontroler. Cel: edukacja, bezpośrednia kontrola napędu, modularne C++. Ograniczenie: liczba pinów, timerów i zasobów; zweryfikować przy integracji.

## ADR-002 — DRV8833 zamiast ESC
**Status:** przyjęta architektura, dobór elektryczny warunkowy.
Dwa podwójne mostki H zamiast czterech RUIZHI ESC. Każdy silnik ma własny kanał. Korzyści: bezpośrednie PWM, kontrola kierunku i hamowania. Ryzyko: prąd i termika; wymaga pomiarów.

## ADR-003 — Niezależna regulacja kół
**Status:** przyjęta.
Cztery enkodery i cztery regulatory; PI jako pierwszy wariant, PID później w razie potrzeby. PPR i okres pomiaru do weryfikacji. Jednokanałowe enkodery nie potwierdzają kierunku ruchu.

## ADR-004 — Zasilanie 2S
**Status:** przyjęte źródło, realizacja wstępna.
Li-ion 2S 3000 mAh zamiast czterech AA. Osobne gałęzie zasilania napędu i logiki, wspólna masa. Szczegóły zastąpione przez ADR-013. Parametry i ochrona akumulatora wymagają potwierdzenia.

## ADR-005 — Sterowanie radiowe
**Status:** przyjęta koncepcja.
RadioLink, dwa kanały i mikser różnicowy. Dokładne modele i konfiguracja failsafe do potwierdzenia.

## ADR-006 — Firmware i pinout
**Status:** propozycja techniczna do testów.
Cztery sprzętowe PWM, cztery wyjścia cyfrowe, przerwania dla enkoderów i RC, nieblokujący harmonogram. Pinout w WIRING.md. Asymetryczne tryby PWM przód/tył wymagają testów; zachować bezpieczną zmianę kierunku.

## ADR-007 — Zakres v1.0
**Status:** przyjęta.
Napęd, enkodery i RC bez dodatkowych gadżetów. Czujniki i wyświetlacz odłożone na przyszłość.

## ADR-008 — Dokumentacja
**Status:** przyjęta struktura na podstawie prośby użytkownika.
Pierwotnie sześć plików Markdown; od v1.1 siedem (dodano LABORATORY_TESTS.md). Aktualizacja statusu po sesji, log po pomiarach, ADR po decyzjach. Wersjonowanie i zapis w źródłach ręczny; repozytorium GitHub pozostaje opcją.

## ADR-009 — Nazewnictwo kół
**Status:** przyjęta przez użytkownika. Historyczne M1/E1 itd. zastąpiono standardem pozycyjnym (ADR-018). Bez zmiany docelowego przypisania pinów i sterowników.

## ADR-010 — Zakres eksperymentów edukacyjnych
**Status:** przyjęta. **Data:** 2026-12-14. Zjawiska inrush, stall i hamowanie badamy na reprezentatywnym FL. Wszystkie koła/kanały sprawdzamy, gdy potrzebne do kalibracji, sterowania lub bezpieczeństwa. Nie modyfikujemy ACS712; ograniczenia pomiarowe zapisujemy.

## ADR-011 — Granica etapu laboratoryjnego
**Status:** przyjęta. **Data:** 2026-12-14. Arduino i PWM przeniesione z proponowanego LAB-07C do etapu 02. Etap 01 kończy się weryfikacją DRV i projektem zasilania. Architektura i pinout bez zmian.

## ADR-012 — Tryby mostka H
**Status:** propozycja do testów. Forward, Reverse, Coast, Brake, Sleep jako stany Motor. Strategia PWM, hamowania i failsafe niezatwierdzona; zweryfikować dynamicznie. Sleep dotyczy obu kanałów danego DRV, nie jest niezależnym stanem jednego silnika; nie hamuje aktywnie; Brake nie utrzymuje nieruchomej osi.

## ADR-013 — Motor and Logic Power Supplies
**Status:** zatwierdzona konfiguracja, kwalifikacja warunkowa. **Data:** 2026-12-14. Użytkownik wybrał nominalne 5 V i posiadany Hobbywing UBEC 3 A/max 5 A dla obu DRV oraz MP1584 dla logiki. Wcześniejsza propozycja buck 5–6 A zastąpiona. Nie zakładać obsługi jednoczesnego stall; wymienić REG1 jeśli testy integracyjne wykażą potrzebę. MP1584 pozostawiono na 5.062 V jako ustawienie w tolerancji (decyzja techniczna asystenta).

## ADR-014 — Deferred Qualification
**Status:** przyjęte odłożenie transient przez użytkownika; pozostałe ograniczenia techniczne jawne. Brak obciążenia elektronicznego, prowizoryczne przewody; pełne 3 A, ripple docelowej logiki, dropout pod obciążeniem i zachowanie podczas hamowania do integracji. Nie powtarzać długiego stall. Historycznie preferowano swobodny opis; od sesji 15–16.12 użytkownik prosi o interaktywne tabele pomiarowe z uwagami.

## ADR-015 — Noise Suppression
**Status:** konfiguracja początkowa do integracji; wartości robocze, nie kwalifikowane. Jeden wspólny 100 nF w teście UBEC obniżył obserwowane Vpp, w MP1584 brak istotnej zmiany. Docelowo osobny 100 nF na każdy silnik, skręcone pary i lokalne filtrowanie DRV. Wartości bulk i stabilność wymagają sprawdzenia.

## ADR-016 — Battery Protection Architecture V1
**Status:** zaakceptowana przez użytkownika. **Data:** 2026-12-16. Bez dodatkowego BMS; CAMWAY alarm wizualny i audio, roboczo 3.4 V/cell. Brak potwierdzonego automatycznego odcięcia. BMS HX-2S-JH20 i programowy cutoff odłożone do V2. Bezpiecznik i wyłącznik wymagane; użycie pod nadzorem po kwalifikacji etapu 07. Alarm nie zastępuje BMS. Wewnętrzna ochrona pakietu nieznana.

## ADR-017 — Power Distribution & Connector Standard
**Status:** zaakceptowana przez użytkownika. **Data:** 2026-12-16. XT60/18 AWG BAT_IN, XT30/20 AWG MOTOR_OUT, JST-XH/22 AWG LOGIC_OUT, 22 AWG individual motors, JST-XH/26 AWG signals. Złącza i przewody posiadane. Wspólna masa, osobne dodatnie szyny. Adapter Deans–XT60 i pinout do weryfikacji. Bezpiecznik 5 A kandydat, nie finalna wartość.

## Stage 01 closure — 2026-12-16
Zamknięcie edukacyjne na prośbę użytkownika o dokumentację v1.4. Filtracja: 7 × 100 nF, 2 × 470 µF, 1 × 100 µF jako robocza propozycja techniczna; brak potwierdzenia inwentaryzacji i testów. Nie zmieniono pinoutu ani architektury napędu.

## Szablon ADR
ID / tytuł / data / status / kontekst / rozważane opcje / decyzja / uzasadnienie / konsekwencje / kryterium ponownego rozpatrzenia.

Nie usuwać poprzednich decyzji; oznaczać jako zastąpione i wskazywać nowy ADR.

## ADR-018 — Position-based component identifiers
**Status:** przyjęta przez użytkownika 2026-12-17. Wyłącznie M_FL/M_FR/M_RL/M_RR i E_FL/E_FR/E_RL/E_RR w bieżącej dokumentacji i diagnostyce; w kodzie np. motorFL, encoderFL. Oznaczenia numeryczne wycofane. Docelowe piny enkoderów i architektura bez zmian.

## ADR-019 — Encoder sampling and calibration
**Status:** przyjęte roboczo / E_FL zweryfikowany. Jedno zbocze RISING na otwór: E_FL 20 PPR, 18° na zliczenie; kierunku nie można niezależnie odczytać z jednego kanału. D2 (INT0) i D3 (INT1) dla FL/RL; A1/A2 dla FR/RR planowane pin-change interrupts w integracji. Polling był ćwiczeniem, ISR następny krok. Nie umieszczać Serial ani delay w ISR; volatile nie zapewnia atomowości, 32-bitowy licznik wymaga bezpiecznej migawki na AVR. Nie zmieniono filtracji po testach, zakłócenia do ponownej weryfikacji.

## ADR-020 — Educational firmware workflow
**Status:** zaakceptowane przez użytkownika 2026-12-17. VS Code + PlatformIO, język C++ z angielskimi nazwami. Każde nowe API i mechanizm C++ wyjaśnić przed zadaniem: koncepcja, składnia, przykład, analogia do TypeScript gdy użyteczna, samodzielna implementacja, code review i pomiar. Nie zakładać wcześniejszej znajomości Arduino.
