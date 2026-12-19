# 3. Encoders

Wyobraź sobie, że na oponie robisz kredą jedną kreskę. Zacznij obserwację, gdy kreska jest na górze. Każdy jej powrót w to miejsce oznacza jeden pełny obrót. Gdyby wracała dwa razy na sekundę, w minutę można by policzyć 120 obrotów. To właśnie **120 RPM**.

Enkoder pozwala zauważyć ruch dużo wcześniej. W naszym E_FL na jeden obrót przypada 20 impulsów. Możemy więc śledzić koło co jedną dwudziestą obrotu.

## 3.0 Fundamental Concepts

Tarcza obraca się razem z kołem. Jej szczeliny na przemian przepuszczają i zasłaniają światło. Czujnik zmienia wtedy stan sygnału między niskim (LOW) a wysokim (HIGH).

~~~text
HIGH       ┌────┐          ┌────┐          ┌────┐
LOW   ─────┘    └──────────┘    └──────────┘    └──→ czas
           ↑               ↑               ↑
           1               2               3
~~~

Strzałki pokazują **RISING**, czyli moment przejścia z LOW do HIGH. Liczymy tylko te przejścia. Gdy sygnał wraca do LOW, nie dodajemy kolejnego impulsu.

| Skrót | English name | Jak to odczytać? |
|---|---|---|
| PPR | Pulses Per Revolution | Ile impulsów przypada na jeden obrót koła? |
| RPS | Revolutions Per Second | Ile obrotów koło wykonuje w sekundę? |
| RPM | Revolutions Per Minute | Ile obrotów koło wykonuje w minutę? |

Przy 20 PPR i równym rozstawie szczelin od jednej strzałki do następnej koło obraca się o $360^\circ/20=18^\circ$. Z jednego kanału nie dowiemy się, w którą stronę się obraca. W przykładach zakładamy ruch w jednym kierunku.

**Spróbujmy zmierzyć te same 120 RPM na dwa sposoby.** Wszystkie przykłady poniżej są obliczeniami. Wyniki z naszego stanowiska znajdziesz w sekcji 3.4.

## 3.1 Method 1 — Pulse Counting

### 3.1.1 Cel i zasada działania

Włącz stoper na sekundę i policz, ile razy czujnik zgłosi RISING. Ten ustalony czas nazywamy **oknem pomiarowym**.

Załóżmy, że w sekundę naliczyliśmy 40 impulsów. Pierwsze 20 odpowiada jednemu obrotowi, kolejne 20 drugiemu. Mamy więc dwa obroty na sekundę.

~~~mermaid
flowchart LR
 A["40 impulsów w 1 s"] -->|"Dzielimy przez 20"| B["2 obroty w 1 s"]
 B -->|"Mnożymy przez 60"| C["120 obrotów w 1 min"]
~~~

### 3.1.2 Definicje i jednostki

| Symbol | English name | Znaczenie | Jednostka |
|---|---|---|---|
| $N_1$, $N_2$ | Pulse Count | Stan licznika na początku i na końcu okna | impulsy |
| $\Delta N$ | Pulse Count Difference | Ile impulsów przybyło | impulsy |
| $n$ | Revolutions | Ile obrotów wykonało koło | obroty |
| $\Delta t$ | Measurement Window | Jak długo liczyliśmy | s |
| $\Delta t_{\mathrm{ms}}$ | Measurement Window | Ten sam czas w milisekundach | ms |

Znak $\Delta$ czytamy „delta”. Oznacza zmianę. Jeśli licznik pokazywał 100, a teraz pokazuje 140, przybyło 40 impulsów.

### 3.1.3 Wyprowadzenie wzoru

**Krok 1 — Ile impulsów przybyło?**

Od końcowego wskazania odejmujemy początkowe. Dzięki temu nie musimy zerować licznika po każdym pomiarze.

$$
\Delta N=N_2-N_1=140-100=40
$$

**Krok 2 — Ile to obrotów?**

Na każdy pełny obrót przypada jedna grupa 20 impulsów. Dzielimy liczbę impulsów przez wielkość takiej grupy.

$$
n=\frac{\Delta N}{\mathrm{PPR}}=\frac{40}{20}=2
$$

**Krok 3 — Ile obrotów przypada na sekundę?**

Dzielimy liczbę obrotów przez czas pomiaru w sekundach.

$$
\mathrm{RPS}=\frac{n}{\Delta t}
$$

W miejsce $n$ wstawiamy wynik z kroku 2.

$$
\mathrm{RPS}=\frac{\Delta N/\mathrm{PPR}}{\Delta t}
=\boxed{\frac{\Delta N}{\mathrm{PPR}\cdot\Delta t}}
$$

W naszym przykładzie wykonaliśmy 2 obroty w 1 s, czyli $2/1=2$ RPS. Gdyby te same 2 obroty zajęły 4 s, mielibyśmy tylko $2/4=0{,}5$ RPS.

**Krok 4 — Ile to obrotów na minutę?**

Minuta ma 60 sekund. Przy stałej prędkości w minutę koło wykona 60 razy tyle obrotów co w sekundę.

$$
\mathrm{RPM}=\mathrm{RPS}\cdot60
$$

$$
\boxed{\mathrm{RPM}=\frac{60\cdot\Delta N}{\mathrm{PPR}\cdot\Delta t}}
$$

> **Wynik dla 40 impulsów w sekundę przy 20 PPR**  
> $2\cdot60=120$ RPM. Koło wykonuje pełny obrót co pół sekundy.

### 3.1.4 Co zrobić, gdy zegar podaje milisekundy?

Jedna sekunda ma 1000 ms. Aby przejść z milisekund na sekundy, dzielimy przez 1000. Dla okna 250 ms otrzymujemy $250/1000=0{,}25$ s.

Załóżmy, że w tym czasie naliczyliśmy 8 impulsów.

1. Obroty koła — $8/20=0{,}4$ obrotu.
2. Obroty na sekundę — $0{,}4/0{,}25=1{,}6$ RPS.
3. Obroty na minutę — $1{,}6\cdot60=96$ RPM.

Możemy też wykonać konwersję wewnątrz wzoru. Dzieląc przez czas wyrażony jako ułamek, mnożymy przez jego odwrotność. Stąd w liczniku pojawia się $60\cdot1000$.

$$
\mathrm{RPM}=\frac{60\cdot\Delta N}{\mathrm{PPR}}\cdot\frac{1000}{\Delta t_{\mathrm{ms}}}
$$

$$
\boxed{\mathrm{RPM}=\frac{60\,000\cdot\Delta N}{\mathrm{PPR}\cdot\Delta t_{\mathrm{ms}}}}
$$

Sprawdźmy wynik krótszą drogą. Otrzymujemy $60\,000\cdot8/(20\cdot250)=480\,000/5000=96$ RPM.

### 3.1.5 Dlaczego wskazanie przeskakuje co 3 RPM?

Przyjrzyjmy się trzem możliwym wynikom z okna trwającego dokładnie sekundę.

| Impulsy | Obroty w 1 s | Wynik |
|---:|---:|---:|
| 12 | 12 / 20 = 0,60 | 36 RPM |
| 13 | 13 / 20 = 0,65 | 39 RPM |
| 14 | 14 / 20 = 0,70 | 42 RPM |

Licznik nie może pokazać 13,5 impulsu. Dlatego nawet jeśli koło obraca się z prędkością 40 RPM, w takim oknie zobaczymy np. 39 lub 42 RPM. Najmniejszy krok wskazania nazywamy **rozdzielczością pomiaru**.

Żeby znaleźć ten krok dla dowolnego okna, wystarczy policzyć, ile RPM wnosi **jeden dodatkowy impuls**. We wzorze podstawiamy 1 zamiast liczby impulsów.

$$
\text{krok w RPM}=\frac{60\cdot1}{\mathrm{PPR}\cdot\Delta t}
$$

Dla E_FL i jednej sekundy to $60/(20\cdot1)=3$ RPM. Co się stanie, gdy zmienimy długość okna?

| Okno | Krok [RPM/imp] | Nowe wyniki na sekundę | Średnia liczba impulsów przy 39 RPM |
|---:|---:|---:|---:|
| 100 ms | 30 | 10 | 1,3 |
| 250 ms | 12 | 4 | 3,25 |
| 500 ms | 6 | 2 | 6,5 |
| 1000 ms | 3 | 1 | 13 |
| 2000 ms | 1,5 | 0,5 | 26 |

**Skąd w tabeli 1,3 impulsu?** Przy 39 RPM przez sekundę przechodzi $39/60\cdot20=13$ impulsów. W 100 ms średnio przypada $13\cdot0{,}1=1{,}3$ impulsu. W konkretnym oknie zobaczymy 1 albo 2, czyli 30 albo 60 RPM, nawet przy idealnie stałym ruchu. Decyduje położenie szczelin względem granic okna. Krok wskazania nie określa dokładności pomiaru.

Dłuższe okno zmniejsza wpływ pojedynczego impulsu, ale zaciera zmiany prędkości. Jeśli przez pierwsze pół sekundy koło stoi, a przez drugie obraca się z prędkością 120 RPM, średnia za sekundę wynosi $(0+120)/2=60$ RPM. Przy końcu okna koło porusza się już dwa razy szybciej niż sugeruje wynik.

### 3.1.6 Co może zmylić podczas pomiaru?

**Czy zero oznacza postój?** Przy bardzo wolnym ruchu koło może jeszcze nie dotrzeć do kolejnej szczeliny. Puste okno mówi tylko, że w tym czasie nie wykryliśmy zbocza.

**Czy okno zawsze trwa dokładnie sekundę?** Jeśli odczyt nastąpił po 1,2 s i naliczyliśmy 20 impulsów, koło wykonało jeden obrót w 1,2 s. To $60/1{,}2=50$ RPM. Przyjęcie z góry jednej sekundy dałoby 60 RPM.

**Co jeśli zgubimy impuls?** Wynik będzie niższy o jeden krok. Dodatkowy impuls wywołany zakłóceniem podniesie go o jeden krok.

## 3.2 Method 2 — Pulse Period Measurement

### 3.2.1 Cel i zasada działania

Tym razem użyj stopera inaczej. **Uruchom go przy jednej szczelinie i zatrzymaj przy następnej.** Wiemy już, jaką część obrotu przebyło koło. Chcemy się dowiedzieć, ile czasu mu to zajęło.

~~~text
Wolniej    ↑                       ↑                       ↑
           |←──────── 50 ms ──────→|

Szybciej   ↑           ↑           ↑           ↑           ↑
           |←─ 25 ms ─→|                                    → czas
~~~

Każda strzałka oznacza RISING. W obu wierszach koło pokonuje między strzałkami te same 18°. W drugim potrzebuje na to połowy czasu, więc obraca się dwa razy szybciej.

### 3.2.2 Definicje i jednostki

| Symbol | English name | Znaczenie | Jednostka |
|---|---|---|---|
| $t_1$ | Previous Pulse Timestamp | Wskazanie zegara przy pierwszym zboczu | s |
| $t_2$ | Current Pulse Timestamp | Wskazanie zegara przy kolejnym zboczu | s |
| $T$ | Pulse Period | Czas między tymi zboczami | s |
| $T_{\mu\mathrm{s}}$ | Pulse Period | Ten sam odstęp w mikrosekundach | µs |
| $f$ | Pulse Frequency | Ile impulsów przypada na sekundę | Hz |

**Timestamp** to odczyt zegara w konkretnej chwili. **Period** to czas, który upłynął między dwoma odczytami. Tak jak godzina rozpoczęcia i zakończenia lekcji pozwalają obliczyć, ile trwała.

### 3.2.3 Wyprowadzenie wzoru

**Krok 1 — Jaką część obrotu pokonuje koło?**

Pełny obrót dzielimy na tyle równych części, ile impulsów przypada na obrót.

$$
n=\frac{1}{\mathrm{PPR}}=\frac{1}{20}=0{,}05
$$

Od pierwszego zbocza do drugiego koło pokonało 5% pełnego obrotu. Dwa zbocza wyznaczają **jeden** odstęp.

**Krok 2 — Ile czasu zajęło pokonanie tej części obrotu?**

Załóżmy, że zegar wskazywał 0,100 s przy pierwszym zboczu i 0,125 s przy drugim.

$$
T=t_2-t_1=0{,}125-0{,}100=0{,}025\ \mathrm{s}
$$

To 25 ms. Mierzymy od początku jednego impulsu do początku następnego. Sam czas trwania HIGH obejmowałby tylko część tej drogi.

**Krok 3 — Ile obrotów przypada na sekundę?**

Tak jak w pierwszej metodzie dzielimy liczbę obrotów przez czas w sekundach.

$$
\mathrm{RPS}=\frac{n}{T}=\frac{0{,}05}{0{,}025}=2
$$

Podstawmy teraz zamiast $n$ ogólny zapis z kroku 1. Dzielenie przez $T$ możemy zapisać jako mnożenie przez $1/T$.

$$
\mathrm{RPS}=\frac{1/\mathrm{PPR}}{T}
=\frac{1}{\mathrm{PPR}}\cdot\frac{1}{T}
=\boxed{\frac{1}{\mathrm{PPR}\cdot T}}
$$

Można to też sprawdzić wprost. Skoro przejście między szczelinami zajmuje 25 ms, to 20 takich odstępów zajmuje $20\cdot25=500$ ms. W sekundzie mieszczą się dwa pełne obroty.

**Krok 4 — Przeliczamy RPS na RPM**

$$
\mathrm{RPM}=\mathrm{RPS}\cdot60=\frac{1}{\mathrm{PPR}\cdot T}\cdot60
$$

$$
\boxed{\mathrm{RPM}=\frac{60}{\mathrm{PPR}\cdot T}}
$$

> **Wynik dla odstępu 25 ms przy 20 PPR**  
> $2\cdot60=120$ RPM. W pierwszej metodzie policzyliśmy 40 impulsów w sekundę. Tutaj wystarczyło zmierzyć czas między dwoma sąsiednimi zboczami.

### 3.2.4 Wariant dla mikrosekund

W ćwiczeniu 03.07E planujemy odczytywać czas za pomocą funkcji **micros()**. Zobaczmy, jak wygląda ten sam przykład na zegarze podającym mikrosekundy.

| Zdarzenie | Wskazanie zegara |
|---|---:|
| Pierwsze RISING | 100 000 µs |
| Drugie RISING | 125 000 µs |
| Różnica | 25 000 µs |

Jedna sekunda zawiera milion mikrosekund. Po podzieleniu przez milion wracamy do znanego wyniku.

$$
T=\frac{25\,000}{1\,000\,000}\ \mathrm{s}=0{,}025\ \mathrm{s}
$$

Jeśli chcemy użyć mikrosekund bezpośrednio, podstawiamy tę samą konwersję do wzoru.

$$
\mathrm{RPM}=\frac{60}{\mathrm{PPR}\cdot\frac{T_{\mu\mathrm{s}}}{1\,000\,000}}
=\frac{60\cdot1\,000\,000}{\mathrm{PPR}\cdot T_{\mu\mathrm{s}}}
$$

$$
\boxed{\mathrm{RPM}=\frac{60\,000\,000}{\mathrm{PPR}\cdot T_{\mu\mathrm{s}}}}
$$

Dla E_FL dzielimy $60\,000\,000$ przez 20. Zostaje prosty skrót.

$$
\boxed{\mathrm{RPM}=\frac{3\,000\,000}{T_{\mu\mathrm{s}}}}
$$

**Tylko dla 20 PPR i czasu w mikrosekundach.** Sprawdzenie daje $3\,000\,000/25\,000=120$ RPM.

### 3.2.5 Co oznacza częstotliwość?

Okres mówi, ile trwa jeden cykl. Częstotliwość mówi, ile takich cykli mieści się w sekundzie. Dzielimy więc jedną sekundę przez czas jednego cyklu.

$$
f=\frac{1}{T}=\frac{1}{0{,}025}=40\ \mathrm{Hz}
$$

Czy 40 Hz oznacza 40 obrotów na sekundę? Czujnik widzi 40 impulsów, a na jeden obrót potrzeba 20. Dlatego $\mathrm{RPS}=f/\mathrm{PPR}=40/20=2$.

| Okres między zboczami | Częstotliwość | Prędkość przy 20 PPR |
|---:|---:|---:|
| 200 ms | 5 Hz | 15 RPM |
| 100 ms | 10 Hz | 30 RPM |
| 50 ms | 20 Hz | 60 RPM |
| 25 ms | 40 Hz | 120 RPM |
| ok. 16,67 ms | 60 Hz | 180 RPM |

### 3.2.6 Jak dokładnie trzeba mierzyć czas?

Wyobraź sobie zegar, którego wskazanie zmienia się co 4 µs. To jego **rozdzielczość**. Przyjmujemy ją tutaj jako przykład obliczeniowy.

- Przy odstępie 50 000 µs jeden krok stanowi $4/50\,000\cdot100\%=0{,}008\%$ mierzonego czasu.
- Przy odstępie 5000 µs ten sam krok stanowi $4/5000\cdot100\%=0{,}08\%$ czasu.

Przy wolniejszym ruchu ten sam krok zegara ma mniejszy wpływ na wynik. Trzeba jednak dłużej czekać na kolejny impuls.

**Dokładność** mówi, jak blisko rzeczywistej prędkości jesteśmy. Nawet precyzyjny zegar nie pomoże, jeśli przegapimy jedno zbocze. Zamiast 25 ms zmierzymy wtedy 50 ms, a wskazanie spadnie ze 120 do 60 RPM.

<details>
<summary>Dla ciekawych — jak jeden krok zegara wpływa na RPM?</summary>

W tym wyprowadzeniu $q$ to krok zegara w sekundach, $P$ oznacza PPR, a $v_m$ oznacza RPM. Znak $\ll$ oznacza „znacznie mniejsze od”.

Zegar o kroku $q$ rozróżnia tylko wielokrotności tego kroku. Jeśli oba znaczniki są zaokrąglane w dół, każdy traci od zera do mniej niż $q$. Przy odejmowaniu znaczników odejmujemy także ich błędy. Sam błąd kwantyzacji okresu ma wtedy wartość bezwzględną mniejszą niż $q$.

Jak zmieni się wynik, gdy zmierzony okres wzrośnie o jeden krok? Odejmujemy wskazania i sprowadzamy ułamki do wspólnego mianownika.

$$
v_m(T)-v_m(T+q)
=\frac{60}{P}\left(\frac{1}{T}-\frac{1}{T+q}\right)
=\frac{60}{P}\frac{(T+q)-T}{T(T+q)}
=\boxed{\frac{60q}{PT(T+q)}}
$$

Dzieląc zmianę przez początkowe wskazanie, dostajemy względną zmianę wyniku.

$$
\frac{60q}{PT(T+q)}\cdot\frac{PT}{60}
=\frac{q}{T+q}\approx\frac{q}{T}\qquad(q\ll T)
$$

Przykład teoretyczny dla zegara o założonym kroku 4 µs i $P=20$. Dla okresu 50 000 µs otrzymujemy $4/50\,004\cdot100\%\approx0{,}008\%$. Dla 5000 µs będzie to $4/5004\cdot100\%\approx0{,}080\%$. Krótszy okres zwiększa względny wpływ tego samego kroku. Są to odstępy między wskazaniami, a nie zmierzona dokładność Nano.

Na dokładność wpływają także błąd częstotliwości zegara, nierówne odstępy szczelin i zmienne opóźnienie rejestracji zboczy. Identyczne opóźnienie obu znaczników znika przy odejmowaniu. Różne opóźnienia zmieniają zmierzony okres. Pominięcie jednego zbocza przy stałym ruchu podwaja okres i obniża wskazanie o połowę. Fałszywe zbocze może utworzyć bardzo krótki okres i zawyżyć wynik. Dwa identyczne znaczniki dają zerowy mianownik. Przy przepełnieniu zegara obowiązuje zasada opisana w rozwijanej sekcji 3.4.

</details>

### 3.2.7 Pierwszy impuls, zatrzymanie i ponowny start

**Problem 1 — Widzimy pierwszy impuls. Czy znamy już prędkość?**

Mamy dopiero chwilę rozpoczęcia pomiaru. Koło mogło stać przez kilka sekund przed pierwszym impulsem. Zapisujemy tę chwilę i czekamy na drugie zbocze. Dopiero wtedy znamy czas przejścia między szczelinami.

**Problem 2 — Koło stanęło. Dlaczego nadal widzimy 120 RPM?**

Ostatni zmierzony okres wynosił 25 ms. Po zatrzymaniu nie pojawi się kolejne zbocze, więc nic nie zastąpi starego wyniku. Potrzebujemy osobnej informacji o tym, jak dawno przyszedł ostatni impuls.

Jedną z możliwości jest **Zero Speed Timeout**. Po ustalonym czasie bez impulsów program może uznać wynik za nieaktualny i przyjąć 0 RPM. To założenie może być błędne, jeśli koło porusza się bardzo wolno lub czujnik przestał działać.

**Jak dobrać czas oczekiwania?** Sprawdźmy przykładowy próg 250 ms. Przy 20 PPR odpowiada on $60/(20\cdot0{,}25)=12$ RPM. Przy 6 RPM impuls pojawia się dopiero po 500 ms. W połowie oczekiwania program zgłosiłby postój, choć koło nadal się obraca. Dłuższy próg pozwala mierzyć wolniejszy ruch, ale później sygnalizuje zatrzymanie.

**Problem 3 — Koło rusza ponownie. Co zrobić ze starym pomiarem?**

Jeśli po postoju wykorzystamy znacznik sprzed zatrzymania, do czasu ruchu doliczymy całą przerwę. Po odrzuceniu starego wyniku pierwsze nowe zbocze rozpoczyna pomiar, a drugie go kończy.

## 3.3 Method Comparison

| Cecha | Pulse Counting | Pulse Period Measurement |
|---|---|---|
| Ustalona wielkość | Czas okna | Odstęp kątowy między zboczami |
| Pierwszy wynik | Po pełnym oknie | Po dwóch poprawnych zboczach |
| Aktualizacja | W rytmie okien | W rytmie ruchu |
| Wolny ruch | Mało impulsów, duży względny skok | Dobra rozdzielczość czasowa względem okresu, długie oczekiwanie |
| Szybki ruch | Wiele impulsów zmniejsza względny wpływ jednego zliczenia | Częste wyniki, większa wrażliwość na błędy czasu |
| Zatrzymanie | Pełne puste okno daje zero | Potrzebna ocena wieku wyniku |
| Zmiana prędkości | Uśrednienie w całym oknie | Uśrednienie na ostatnim odcinku |

**Którą różnicę najłatwiej zauważyć?** Przy 6 RPM impuls przychodzi co 500 ms. Jeśli liczymy impulsy w oknach po 100 ms, cztery okna będą puste, a w jednym zobaczymy 30 RPM. Pomiar okresu pokaże 6 RPM, ale na odświeżenie wyniku poczekamy pół sekundy.

<details>
<summary>Dla ciekawych — dlaczego obie metody dają ten sam wynik przy stałej prędkości?</summary>

Oznaczmy PPR literą $P$. Przy równym ruchu obie metody opisują tę samą częstotliwość. Jeśli okno obejmuje dokładnie $\Delta N$ pełnych okresów, trwa $\Delta t=\Delta N T$. Dla dodatniej liczby okresów podstawienie daje

$$
\frac{60\Delta N}{P\Delta t}
=\frac{60\Delta N}{P\Delta N T}
=\frac{60}{PT}.
$$

W praktyce granice okna mogą przecinać cykle. Podczas przyspieszania ostatni odcinek może też być znacznie szybszy niż średnia z całej sekundy. Różnica wskazań sama w sobie nie dowodzi awarii.

</details>

## 3.4 Application in Smart Robot 4WD

- **Kalibracja.** Dla E_FL potwierdzono 20 impulsów na pełny obrót koła w 03.04A i 20 zliczeń LOW → HIGH w 03.05. Kalibracja pozostałych trzech enkoderów pozostaje otwarta.
- **Implementacja.** W [firmware](../../src/main.cpp) Nano zlicza zbocza RISING na D2 w procedurze obsługi przerwania (ISR). Podczas kopiowania licznika przerwania są chwilowo wyłączone, więc odczyt nie łączy bajtów sprzed i po zmianie. Obliczenia wykorzystują rzeczywisty czas w milisekundach. Nominalne okno 1000 ms daje krok 3 RPM.
- **Obserwacja.** Piotr zgłosił w 03.07C kolejno 0, 39, 96 i 0 RPM przy postoju, wolnym i szybszym ręcznym obracaniu oraz ponownym zatrzymaniu. Test pokazał reakcję na ruch. Brakuje niezależnego pomiaru odniesienia do oceny dokładności.
- **Plan.** Pomiar okresu jest tematem ćwiczenia 03.07E. Brak implementacji i wyników tej metody. Wybór metody docelowej oraz progu timeout pozostaje otwarty.

<details>
<summary>Do ćwiczeń z firmware — na co uważać przy odczytach zegara i licznika?</summary>

- Licznik o skończonym zakresie po wartości maksymalnej wraca do zera. Różnica bez znaku liczona modulo zakres licznika zachowuje poprawny przyrost, jeśli między odczytami przybyło mniej niż pełny zakres zliczeń. Analogiczne ograniczenie dotyczy zegara.

- Dwa identyczne odczyty czasu dają okres równy zero. Taką próbkę trzeba odrzucić, ponieważ przez zero nie można dzielić.

</details>

## 3.5 Summary

| Co zapamiętać dla E_FL? | Pulse Counting | Pulse Period Measurement |
|---|---|---|
| Pytanie | Ile impulsów w sekundę? | Ile czasu między impulsami? |
| Przykład | 40 impulsów w 1 s | 25 000 µs między zboczami |
| Obliczenie dla 20 PPR | 40 × 3 = 120 RPM | 3 000 000 / 25 000 = 120 RPM |
| Gdy koło przyspiesza | W tym samym czasie widzimy więcej impulsów | Na następny impuls czekamy krócej |

**Sprawdź się.** Odstęp wzrósł z 25 do 50 ms. Czy koło przyspieszyło?

<details>
<summary>Sprawdź odpowiedź</summary>

Koło zwolniło o połowę. Na pokonanie tych samych 18° potrzebuje dwa razy więcej czasu. Przy 20 PPR otrzymamy 60 RPM, czyli jeden obrót na sekundę.

</details>

## 3.6 References

- [Laboratory Tests](../LABORATORY_TESTS.md) — kalibracja 03.04A, zliczanie 03.05 i odczyty 03.07C.
- [Decisions](../DECISIONS.md) — ADR-018 i ADR-019 dotyczące oznaczeń oraz sposobu zliczania.
- [Master Plan](../MASTER_PLAN.md) i [Project Status](../PROJECT_STATUS.md) — zakres etapu 03 i stan ćwiczeń.
