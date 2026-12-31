# Wydajność i wykorzystanie zasobów

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Wybierz język</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Performance.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Performance.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Performance.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Performance.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Performance.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Performance.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Performance.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Performance.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#pierwsze-kroki"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Wszystkie poradniki</a> › <a href="README.md#testy">📊 Testy</a></sub></p>

**Wersja 0.0.2 jest w przygotowaniu. Najnowsza dostępna wersja dla Windows x64 to 0.0.1.**<br>
🛠️ [Kod źródłowy i kompilacja](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Powiązane tematy w launcherze</strong></summary>

Otwórz informacje w launcherze i wybierz sekcję lub skorzystaj z poniższych linków, by przeczytać te same tematy tutaj.

- 🖥️ **<a href="../../../docs/guide/pl.md#02-zgodność-i-wydajność">02 Zgodność i wydajność</a>** — <a href="../../../docs/guide/pl.md#sprzęt-dla-windows">Sprzęt dla <picture><img src="../../../docs/windows-mini.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> · <a href="../../../docs/guide/pl.md#wydajność-i-czas-klatki">Wydajność i czas klatki</a>
- 🎮 **<a href="../../../docs/guide/pl.md#04-ustawienia-gry-na-pc">04 Ustawienia gry na PC</a>** — <a href="../../../docs/guide/pl.md#wybór-ustawień-obrazu">Wybór ustawień obrazu</a> · <a href="../../../docs/guide/pl.md#monitorowanie-i-interpretacja-wskaźników">Monitorowanie i interpretacja wskaźników</a>

</details>

## Wybierz test

| Test | Co pokazuje | Zakres |
| --- | --- | --- |
| 🪟 [Launcher dla systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](#zużycie-zasobów-przez-launcher) | Obciążenie CPU i prywatna pamięć przed aktualizacją launchera i po niej | Ekran główny, Informacje i zminimalizowane okno |
| 🔋 [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon przy zasilaniu bateryjnym](#testy-kampanii-na-karcie-radeon) | Czasy klatek na początku misji | Dziesięć misji, jeden punkt odniesienia |
| 🔌 [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon przy zasilaniu sieciowym](#powtórne-testy-przy-zasilaniu-sieciowym) | Różnice między próbami | Misje 1 i 7 |
| 🔁 [Powtarzalność](#powtarzalność-wyników-w-misji-7) | Czy mniejsze zużycie pamięci utrzymało się w kolejnej próbie | Misja 7, trzy próby |
| 💡 [Porównanie oświetlenia](#test-oświetlenia-w-misji-1) | Średnia i wyniki dla najwolniejszych klatek po zmianie renderowania | Misja 1, dwie pary prób |
| 💻 [<picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GeForce RTX 4060 Laptop GPU](#operacja-1) | Liczba klatek na sekundę przy dwóch zestawach ustawień | Wcześniejszy test Operacji 1 |

*Zacznij od [znalezienia podobnej konfiguracji sprzętowej](Installation.md#porównaj-swój-komputer-ze-sprzętem-testowym). Wyników z różnych GPU, trybów zasilania i kompilacji nie można porównywać bezpośrednio.*

<sub>[Porównaj wyniki dwóch prób](Comparison.md) · [Nakładka](#obciążenie-związane-z-nakładką) · [Launcher](#pomiary-wydajności-launchera) · [Miejsce na dysku](#dane-na-dysku-lokalnym)</sub>

**Ile pamięci zużywa launcher?** Porównaj [obciążenie CPU i zużycie pamięci prywatnej](#zużycie-zasobów-przez-launcher) przy widocznym i zminimalizowanym launcherze. Gra ma własne wymagania dotyczące pamięci. We wcześniejszym teście procesy przeglądarki zamknęły się na czas gry. Pozostała powłoka zajmowała 24,8–25,9 MiB pamięci rezydentnej, bez gry i jej procesu pomocniczego. [Zobacz wcześniejsze pomiary podczas gry](#co-pozostaje-aktywne-po-wybraniu-opcji-graj).

**Czy nowa wersja zmieniła sposób działania gry?** [Porównaj tę samą scenę dwa razy](Comparison.md) i zanotuj ostatnią prawidłowo działającą kompilację. Warto zbadać nawet pojedynczą wolną klatkę, ale sama w sobie nie świadczy ona o regresji.

## Testy kampanii na karcie Radeon

15 grudnia 2026 r. · PCSB00232 · Laptop z systemem <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows przy zasilaniu bateryjnym · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · zintegrowany układ <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Radeon Graphics · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan · 1920 × 1080

Średnio **15,24 FPS** dla 2 400 klatek · **65,61 ms** na klatkę · **6 klatek** zmieściło się w limicie 16,67 ms.

Po aktualizacji średnia liczba FPS w każdej testowanej misji była niższa niż 60. Pomiary obejmują tylko pierwsze chwile dziesięciu misji. Nie potwierdzają możliwości ukończenia tych misji. [Wcześniejszy test Operacji 1](#operacja-1) przeprowadzono na innym układzie graficznym i w innym przedziale pomiarowym.

![Średnia i 99. percentyl czasu klatki. Średnie odstępy między klatkami wynoszą od 56,7 do 80,6 ms.](Campaign.svg)

[Przejrzyj wszystkie 11 próbek](Campaign.csv) · [Porównaj wyniki własnych testów](Comparison.md#porównaj-wyniki-dwóch-prób)

**Jak czytać wykres.** Każda kropka oznacza średni odstęp między klatkami. Biały znacznik wskazuje p99, czyli czas klatki, którego nie przekroczyło 99% próbek. Identyfikatory poziomów podano w kolejności pomiarów. Im dłuższa linia, tym bardziej wolne klatki odbiegają od średniej.

<details>
<summary>Znajdź misję lub porównaj obie kompilacje</summary>

Otwórz plik CSV w serwisie <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub i ustaw filtr <code>Mission_01</code>. Wybierz numer wiersza, aby udostępnić dany pomiar. Aby wykluczyć wersję bazową, ustaw filtr <code>Zaktualizowana</code>.

W tym teście przy zasilaniu bateryjnym tylko pierwsza misja ma wynik bazowy. Średnia wzrosła z 12,391 do 12,411 FPS, a p99 z 116,735 do 118,321 ms. Pojedyncza próba dla każdej kompilacji przy nieco innych obciążeniach nie wystarcza do potwierdzenia przyspieszenia ani regresji.

</details>

<details>
<summary>Warunki testu i ograniczenia pomiarów</summary>

- Początki sum <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 plików wykonywalnych to <code>2e8afce3</code> (wersja bazowa) i <code>acc91ec3</code> (po aktualizacji). Obie wersje uruchomiono bezpośrednio z odizolowanym profilem, wyciszonym dźwiękiem, pomijaniem filmów i wyłączoną siecią.
- W obu użyto trybu prezentacji FIFO, skali renderowania 2×, <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA na poziomie 2 i filtrowania anizotropowego 16×. <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR i generowanie klatek były wyłączone.
- Każdy wpis obejmuje klatki 2201–2440. Pomiar kończy się przed ekranem ponownej próby, który pojawia się później na pierwszej trasie. Każda nowa klatka gry liczy się raz. Łączną liczbę FPS obliczamy, dzieląc liczbę klatek przez całkowity czas pomiaru.
- Plik CSV zawiera liczbę klatek mieszczących się w limicie czasu, obciążenie silnika 3D GPU i pamięć rezydentną procesu w MiB. Samo obciążenie GPU nie pozwala określić kosztu konkretnego efektu.

</details>

## Powtórne testy przy zasilaniu sieciowym

15 grudnia 2026 r. · PCSB00232 · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · zintegrowany <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon · zasilanie sieciowe · skala renderowania 2× · <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA na poziomie 2 · Okno 1920 × 1080. W każdej próbie zmierzono 240 klatek. Porównuj wyniki w obrębie jednego wiersza. [Pomiary przy zasilaniu bateryjnym](#testy-kampanii-na-karcie-radeon) miały inny punkt odniesienia.

| Misja | FPS w wersji bazowej | FPS po aktualizacji | FPS w powtórnej próbie | Klatki w limicie 16,67 ms łącznie w trzech próbach |
| --- | ---: | ---: | ---: | ---: |
| 1 | 11,98 | 11,84 | 14,93 | 0 z 720 |
| 7 | 14,55 | 17,12 | 17,61 | 3 z 720 |

**Misja 7** działała szybciej w obu próbach po aktualizacji. W misji 1 różniły się przebieg walki i ruch kamery. W pierwszej próbie po aktualizacji czas klatki p95 był gorszy (118,38 ms wobec 100,25 ms). Na żadnej trasie nie udało się utrzymać 60 FPS. Te krótkie testy nie pozwalają przewidzieć wydajności w całej kampanii ani czasu pracy na baterii.

[Porównaj wyniki własnych testów](Comparison.md#porównaj-wyniki-dwóch-prób) · [Zgłoś regresję](Reports.md#czy-to-działało-wcześniej)

### Powtarzalność wyników w misji 7

15 grudnia 2026 r. · Osobny test przy zasilaniu sieciowym · PCSB00232 · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · zintegrowany <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan

W każdej próbie zmierzono 240 kolejnych klatek na początku misji 7. Sterowanie odbywało się za pomocą skryptu, a pamięć podręczna shaderów była już wypełniona. Ten test miał własny punkt odniesienia. Porównuj trzy poniższe kolumny wyłącznie ze sobą, bez uwzględniania wcześniejszych próbek z misji.

| Wskaźnik | Bazowa | Końcowa kompilacja | Powtórzenie na tej samej kompilacji |
| --- | ---: | ---: | ---: |
| 🎞️ Średnia liczba FPS | 15,35 | 15,55 | 15,51 |
| Średni czas klatki | 65,16 ms | 64,31 ms | 64,48 ms |
| 99. percentyl czasu klatki | 71,94 ms | 67,92 ms | 67,42 ms |
| Obciążenie silnika 3D GPU | 99,25% | 99,04% | 98,93% |
| Zestaw roboczy procesu | 2 707 MiB | 2 559 MiB | 2 716 MiB |

**Co się zmieniło?** Łączna średnia z dwóch końcowych prób wyniosła 15,53 FPS. W obu przekroczono limit 16,67 ms na klatkę wymagany do osiągnięcia 60 FPS. Niższe zużycie pamięci z pierwszej próby nie utrzymało się w drugiej. Po powtórzeniu kamera była skierowana pod innym kątem, więc wyniki nie potwierdzają ogólnego przyspieszenia.

[Jak porównywać kompilacje](Comparison.md#porównaj-wyniki-dwóch-prób) · [Wykres testu przy zasilaniu bateryjnym](#testy-kampanii-na-karcie-radeon)

## Test oświetlenia w misji 1

**15 grudnia 2026 r. · <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 · PCSB00232** · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · zintegrowany <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan FIFO · skala renderowania 2× · <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA na poziomie 2

W każdej próbie zmierzono 240 klatek na początku pierwszej misji. Ustawienia grafiki i sekwencja poleceń były takie same. Liczba wywołań rysowania nieznacznie się różniła. W drugiej parze odwrócono kolejność, zaczynając od kompilacji po aktualizacji.

| Śledzenie obiektów synchronizacji GPU (fence) | Średnia liczba FPS | Średni czas klatki | Czas klatki p95 | Czas klatki p99 |
| --- | ---: | ---: | ---: | ---: |
| Wł. | 13,69 → 15,19 | 73,07 → 65,85 ms | 95,61 → 75,58 ms | 108,80 → 93,44 ms |
| Wył. | 14,32 → 15,24 | 69,85 → 65,60 ms | 83,70 → 88,15 ms | 104,59 → 98,40 ms |

**Czytaj każdy wiersz od wersji bazowej do zaktualizowanej.** Krótsze czasy klatek są lepsze. Średnia poprawiła się w obu parach, ale przy wyłączonym śledzeniu 95. percentyl wzrósł o 4,45 ms. W żadnej próbie po aktualizacji ani jedna klatka nie zmieściła się w limicie 16,67 ms wymaganym dla 60 FPS.

<sub>Wynik 15,24 FPS przy wyłączonym śledzeniu i [średnia z dziesięciu misji przy zasilaniu bateryjnym](#testy-kampanii-na-karcie-radeon) po zaokrągleniu są takie same. Pochodzą z dwóch różnych testów.</sub>

## Operacja 1

Wcześniejszy test w systemie <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows z 6 grudnia 2026 r. Kompilacja 40124763, skala renderowania 2×, tryb prezentacji FIFO, cel 60 FPS. Test obejmował 42 próby z 18 kombinacjami ustawień. W każdej próbie zmierzono klatki 2201–2800, łącznie 25 200 klatek. Poniżej porównano dwa skrajne zestawy ustawień. W dokumentacji projektu odnotowano laptop z procesorem <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, kartą <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RTX 4060 Laptop GPU z 8 GB VRAM, 16 GB RAM i systemem <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro.

🔎 **[8 GB RAM](ROADMAP.md#4-zmierz-wydajność-na-komputerze-z-8-gb-ram)** · Nie ma wyników testów na komputerze z 8 GB pamięci systemowej.

Druga kolumna zawiera liczbę prób dla każdego zestawu ustawień. W kolejnych kolumnach podano mediany wyników dla poszczególnych wskaźników z tych prób. Wskaźnik 1% low opisuje wolne klatki. W danej próbie p99 to czas klatki, którego nie przekroczyło 99% próbek. RSS oznacza pamięć rezydentną procesu. Obciążenie CPU w całym systemie obejmuje także inne procesy. Dane dotyczą sceny w grze, bez osobnego pomiaru samego launchera.

| Ustawienia sceny | Liczba prób | FPS | 1% low (FPS) | p99 ms | Obciążenie CPU w systemie | GPU 3D | RSS MiB | Pamięć dedykowana GPU (MiB) |
|:---|---:|---:|---:|---:|---:|---:|---:|---:|
| Najwyższe | 5 | 60,00 | 52,38 | 17,90 | 10,38% | 36,62% | 921,16 | 794,18 |
| Najniższe | 3 | 59,90 | 40,48 | 19,20 | 10,06% | 33,48% | 937,67 | 822,61 |

W pięciu próbach przy najwyższych ustawieniach uzyskano od 57,41 do 60,00 FPS. Najsłabszy wynik 1% low wyniósł 16,02 FPS. Oba zestawy ustawień testowano z limitem klatek, a liczba próbek była różna. Wyniki nie dowodzą, że wyższa jakość zapewnia większą szybkość.

## Obciążenie związane z nakładką

### Wielokrotny test na ekranie tytułowym

15 grudnia 2026 r. · PCSB00232 1.02 · zaktualizowana kompilacja dla systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows · 960 × 544 · FIFO · wyciszony dźwięk · Zasilanie sieciowe. Na laptopie z procesorem <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS tester dwukrotnie przechodził z ekranu tytułowego do panelu „Trofea” i z powrotem. Dla każdego stanu podano średnią z dwóch przedziałów po około 12 sekund. Po każdym przełączeniu pomijano pierwsze cztery sekundy.

| Gra i proces pomocniczy konsoli | CPU | GPU | Zestaw roboczy | Prywatna pamięć zadeklarowana |
| --- | --- | --- | --- | --- |
| Nakładka zamknięta | 2,89% | 13,87% | 811,7 MiB | 1306,9 MiB |
| Otwarty panel trofeów | 3,05% | 13,93% | 813,3 MiB | 1308,2 MiB |

Obciążenie CPU podano jako odsetek całkowitej mocy obliczeniowej procesora. Z wyświetlonych zaokrąglonych wartości wynika, że po otwarciu panelu obciążenie CPU wzrosło o 0,16 punktu procentowego, obciążenie GPU o 0,06 punktu, a zużycie pamięci rezydentnej o 1,6 MiB. Przed zaokrągleniem różnice wynoszą odpowiednio 0,15 punktu, 0,06 punktu i 1,5 MiB. To test statycznego menu. Nie pozwala przewidzieć liczby FPS w misji ani czasu pracy na baterii.

### Wcześniejszy pojedynczy pomiar

15 grudnia 2026 r. · Jedna próba przed zmianą i po niej w rozdzielczości 960×544 z wyciszonym dźwiękiem. Każdy stan mierzono przez pięć sekund. Otwarty panel pokazywał trofea na tym samym ekranie tytułowym. Obciążenie CPU zmierzono dla całego procesu gry, przy czym jeden rdzeń logiczny odpowiada 100%. We wcześniejszym teście sceny podano obciążenie CPU dla całego systemu.

| Stan | CPU przed | CPU po | RSS przed (MiB) | RSS po (MiB) |
| --- | --- | --- | --- | --- |
| Zamknięte | 29,1% | 35,6% | 822,2 | 814,5 |
| Otwarte | 46,9% | 34,4% | 862,0 | 817,7 |
| Ponownie zamknięte | 35,0% | 27,5% | 853,4 | 817,7 |

Przy otwartym panelu zużycie pamięci rezydentnej było niższe w drugiej próbie. Pierwszy odczyt obciążenia CPU przy zamkniętym panelu wzrósł, a ostatni spadł. Ta para krótkich prób nie wystarcza do ustalenia typowego spadku obciążenia CPU, zmiany liczby klatek na sekundę ani oszczędności energii.

## Pomiary wydajności launchera

### Zużycie zasobów przez launcher

29 grudnia 2026 r. · Wewnętrzne kompilacje dla <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. W krótkich testach porównano poprzednią i zaktualizowaną wersję launchera na tym samym laptopie przy zasilaniu sieciowym. <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 korzystał ze zintegrowanego GPU <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Radeon i <picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Direct3D 11. W obu kompilacjach obszar widoku miał 785 × 569 pikseli <picture><img src="../../../docs/marks/css3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CSS przy skali 140%. Każda wartość to mediana z czterech prób. Kolejność wyników to wersja poprzednia → zaktualizowana.

| Stan launchera | CPU (% mocy jednego procesora logicznego) | Prywatna pamięć zadeklarowana (MiB) |
| --- | --- | --- |
| Ekran główny, muzyka włączona | 42,22% → 15,61% | 291,5 → 285,3 |
| Ekran główny, muzyka wyciszona | 16,47% → 9,60% | 283,5 → 282,3 |
| Informacje, 2–10 s | 7,12% → 3,80% | 371,9 → 390,4 |
| Informacje, 12–20 s | 2,73% → 4,39% | 318,2 → 328,9 |
| Okno zminimalizowane po opóźnionym żądaniu | 1,64% → 0,31% | 294,9 → 261,2 |
| Ekran główny, muzyka ponownie włączona | 41,67% → 16,62% | 332,0 → 344,9 |
| Informacje, ponowne otwarcie | 1,48% → 1,48% | 340,7 → 314,1 |
| Ekran główny, muzyka ponownie wyciszona | 18,34% → 9,21% | 321,8 → 311,0 |

Mediana obciążenia CPU spadła w 4 z 4 porównań ekranu głównego. Mediana prywatnej pamięci zadeklarowanej wzrosła w 3 z 8 mierzonych stanów. Zestawienie opiera się na zaokrąglonych medianach z tabeli. Pomiary obejmują pierwsze otwarcie sekcji „Informacje” i powrót do niej w tej samej sesji.

W osobnym teście odtwarzacz w menu zamknął kontekst dźwięku około 15,0 sekund po wyciszeniu. Pozycja odtwarzania nadal się przesuwała. Po przywróceniu dźwięku utwór był blisko oczekiwanej pozycji. Zamknięcie kontekstu dźwięku nie gwarantuje natychmiastowego spadku zużycia pamięci w systemie <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Launcher ponawia próbę wstrzymania przeglądarki, jeśli za pierwszym razem przeszkodziło w tym oczekujące żądanie. Podczas pierwszego cyklu minimalizacji i przywracania okna launcher zarejestrował wstrzymanie <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 w 0 z 4 prób przed zmianą i w 4 z 4 po niej.

<details>
<summary>Zakresy wyników i metoda testu</summary>

| Stan launchera | Wskaźnik | Zakres przed aktualizacją | Zakres po aktualizacji |
| --- | --- | --- | --- |
| Ekran główny, muzyka włączona | CPU (%) | 35,73–43,33 | 14,98–16,69 |
| Ekran główny, muzyka włączona | Prywatna pamięć zadeklarowana (MiB) | 290,4–292,3 | 283,9–286,4 |
| Ekran główny, muzyka wyciszona | CPU (%) | 14,83–17,64 | 9,05–10,45 |
| Ekran główny, muzyka wyciszona | Prywatna pamięć zadeklarowana (MiB) | 281,9–285,8 | 277,7–284,4 |
| Informacje, 2–10 s | CPU (%) | 5,07–8,58 | 2,73–5,46 |
| Informacje, 2–10 s | Prywatna pamięć zadeklarowana (MiB) | 309,8–427,4 | 356,9–423,5 |
| Informacje, 12–20 s | CPU (%) | 1,76–9,17 | 1,76–8,39 |
| Informacje, 12–20 s | Prywatna pamięć zadeklarowana (MiB) | 298,9–342,7 | 301,1–329,6 |
| Okno zminimalizowane po opóźnionym żądaniu | CPU (%) | 0,78–2,50 | 0,16–0,78 |
| Okno zminimalizowane po opóźnionym żądaniu | Prywatna pamięć zadeklarowana (MiB) | 290,1–297,2 | 253,0–269,5 |
| Ekran główny, muzyka ponownie włączona | CPU (%) | 38,39–43,54 | 15,14–20,12 |
| Ekran główny, muzyka ponownie włączona | Prywatna pamięć zadeklarowana (MiB) | 307,4–380,4 | 302,7–394,9 |
| Informacje, ponowne otwarcie | CPU (%) | 1,09–4,53 | 0,78–3,28 |
| Informacje, ponowne otwarcie | Prywatna pamięć zadeklarowana (MiB) | 326,8–391,4 | 312,9–316,9 |
| Ekran główny, muzyka ponownie wyciszona | CPU (%) | 15,29–20,76 | 7,34–10,14 |
| Ekran główny, muzyka ponownie wyciszona | Prywatna pamięć zadeklarowana (MiB) | 313,6–331,4 | 307,5–316,4 |

Przeprowadziliśmy cztery pary prób. Każda kompilacja dwukrotnie była pierwsza. W każdej próbie użyliśmy nowego profilu lokalnego. Każdy stan ekranu głównego i zminimalizowane okno mierzyliśmy przez 10 sekund. Przy pierwszym otwarciu sekcji „Informacje” pobraliśmy dwie próbki po 8 sekund, od 2 do 10 i od 12 do 20 sekund po otwarciu strony. Pierwszy pomiar po wyciszeniu odtwarzacza rozpoczął się po 17 sekundach. Aby sprawdzić ponowienie próby po zminimalizowaniu okna, skrypt zaplanował symulowaną odpowiedź po 5,1 sekundy. Po przywróceniu okna potwierdziliśmy, że symulowane żądanie zakończyło się w mniej niż dziewięć sekund. Pomiar trwający 10 sekund rozpoczął się dziewięć sekund po minimalizacji.

Po drugim cyklu minimalizacji i przywracania okna skrypt mierzył przez kolejne 10 sekund każdy z trzech stanów — odtwarzanie muzyki na ekranie głównym, czytanie sekcji „Informacje” i powrót do ekranu głównego z wyciszoną muzyką. Pomiary rozpoczęły się po co najmniej 95 sekundach od początku sesji. Ostatni pomiar rozpoczął się 18 sekund po wyciszeniu.

Pierwszy pomiar ekranu głównego rozpoczął się po rozgrzewce trwającej 16 sekund. Statystyki obiektu zadania w systemie <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows obejmowały polecenie uruchamiające oraz wszystkie jego procesy potomne, także te uruchomione i zakończone między odczytami. Odjęliśmy czas CPU samego procesu testowego. Aby ustalić prywatną pamięć zadeklarowaną, raz na sekundę sumowaliśmy prywatne bajty procesów uruchomionych przez polecenie oraz ich potomków. Pominęliśmy proces pośredniczący w uruchomieniu polecenia i proces testowy. Najpierw obliczyliśmy medianę dla każdej próby, a następnie medianę tych czterech wyników. Prywatna pamięć zadeklarowana różni się od pamięci rezydentnej. Próbkowanie może pominąć krótkotrwałe procesy i chwilowe szczyty. Zaokrąglony odczyt CPU równy 0,00% nie wyklucza krótkiej aktywności. Wyjście dźwięku było cały czas wyciszone. Przed każdym pomiarem ekranu głównego i po nim sprawdzaliśmy stan odtwarzacza oraz pozycję w utworze, również w obu próbach z wyciszonym odtwarzaczem.

Każdą kompilację uruchamialiśmy z osobnej zweryfikowanej kopii na nieaktywnym pulpicie systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, aby wykluczyć wpływ ruchów wskaźnika. Okno na aktywnym pulpicie może zużywać inne ilości zasobów. Zadania w tle i warunki zasilania mogą wpływać na pomiary, zwłaszcza gdy zakresy się pokrywają. Wyniki nie pozwalają przewidzieć liczby klatek w grze, całkowitego obciążenia CPU w systemie ani czasu pracy na baterii.

</details>


<details>
<summary>Ile pamięci zużywa launcher po przełączaniu stron?</summary>

W osobnym teście obciążeniowym każdą kompilację uruchomiliśmy dwukrotnie i odwiedziliśmy dziewięć stron w każdym języku launchera. Przed powrotem do ekranu głównego rozwinęliśmy wszystkie 113 wpisów w sekcji „Informacje”. W obu kompilacjach użyliśmy tego samego komputera PC i ograniczyliśmy animacje. Nie wymuszaliśmy odśmiecania pamięci.

| Moment pomiaru | Poprzednia wersja launchera (MiB) | Zaktualizowana wersja launchera (MiB) |
| --- | ---: | ---: |
| Po 72 odwiedzinach stron | 1,050,5–1,051,0 | 1,076,2–1,098,5 |
| Po 30 sekundach na ekranie głównym | 539,1–551,9 | 548,8–556,6 |
| Po kolejnych 30 sekundach ze zminimalizowanym oknem | 422,8–431,1 | 402,7–410,9 |
| 10 sekund po przywróceniu okna | 468,1–477,0 | 475,6–481,8 |

Każdy zakres przedstawia dwa pomiary prywatnej pamięci zadeklarowanej przez procesy launchera, w tym <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2. To inna wielkość niż zużycie fizycznej pamięci RAM czy pamięci wideo. Obie kompilacje zwolniły pamięć po powrocie do ekranu głównego. Zaktualizowana kompilacja zużywała więcej pamięci tuż po przełączeniu stron, a mniej po zminimalizowaniu okna. Tak krótkie testy nie pozwalają ustalić szczytowego zużycia ani wykluczyć wycieku pamięci.

</details>

### Co pozostaje aktywne po wybraniu opcji „Graj”

Wcześniejsza kompilacja dla systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. W teście zmierzono pamięć rezydentną. Przy otwartym launcherze uwzględniono procesy przeglądarki, a podczas gry pozostałą powłokę.

| Stan | Uwzględnione procesy | Pamięć rezydentna | CPU | GPU |
| --- | --- | --- | --- | --- |
| Widoczny ekran główny | Powłoka i sześć procesów <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 | 388,5 MiB | 0,36% | 0,07% |
| Animowane przełączanie kart | Te same siedem procesów | 486,0 MiB | 2,54% | 3,56% |
| Okno zminimalizowane po przełączeniu kart | Te same siedem procesów | 206,5 MiB | 0,03% | 0,00% |
| Podczas gry | Sama powłoka, 12 próbek | 24,8–25,9 MiB | — | — |
| Trening offline | Sama powłoka, 11 próbek | 16,4–17,6 MiB | — | — |

Każdy z pierwszych trzech wierszy obejmuje jeden przedział pomiarowy. Test nawigacji polegał na przełączaniu między sekcjami „Dźwięk”, „Trofea”, „Sterowanie” i „Ekran”. W osobnym teście uruchamiania procesy przeglądarki zakończyły działanie przy starcie gry. Dwa ostatnie wiersze pomijają grę i jej proces pomocniczy. Kreska oznacza brak pomiaru. Sumowanie zestawów roboczych może wielokrotnie uwzględniać te same współdzielone strony pamięci. Liczby te nie pozwalają określić minimalnej ilości RAM.

### Treść pomocy

We wcześniejszej kompilacji wczytywanie na żądanie czterech ilustracji pomocy zmniejszyło dokument początkowy launchera z 4 107 148 do 3 489 252 bajtów. W siedmiu odizolowanych próbach <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 przy tym samym ustawieniu języka mediana czasu tworzenia treści pomocy spadła z 25,5 do 10,6 ms. Pomiary pomijają rysowanie obrazu i nie obejmują całego uruchamiania launchera. Nadal można przeszukiwać pełne teksty licencji.

W innej kompilacji usunięto nieużywane klatki demonstracyjne, zmniejszając dokument początkowy do 3 235 749 bajtów. W wersji podglądowej z 29 grudnia dokument ma 3 872 216 bajtów. Zawiera rozszerzony poradnik, zaktualizowane tłumaczenia, profil twórcy i tablicę podziękowań. Wcześniejsze pomiary czasu nie obejmują tych zmian.

## Dane na dysku lokalnym

**Planujesz import?** [Najpierw sprawdź miejsce na pliki tymczasowe](Installation.md#sprawdzanie-ilości-miejsca-potrzebnego-do-rozpakowania-archiwum). Poniższe liczby dotyczą istniejącej biblioteki.

Logiczne rozmiary plików w MiB z jednej biblioteki używanej podczas prac nad projektem, według stanu na 15 grudnia. Wiersze mogą obejmować dane robocze i częściowo te same pliki. Duży katalog roboczy PCSB00232 jest specyficzny dla tej biblioteki. Wartości nie określają rozmiaru pobieranych plików ani minimalnego miejsca na dysku.

| Wydanie | Wersja podstawowa | Aktualizacja | Po przygotowaniu z aktualizacją |
|---|---|---|---|
| PCSB00213 | 2286,6 | 425,1 | 2425,8 |
| PCSB00232 | 3629,1 | 363,4 | 6410,3 |
| PCSE00097 | 2239,6 | 380,2 | 2378,6 |
| PCSG00135 | 2201,8 | 345,8 | 2341,5 |

Wewnętrzna wersja podglądowa z 29 grudnia zawiera 1 141 plików o łącznym rozmiarze logicznym około 2,28 GiB. Obejmuje sześć środowisk wykonawczych gry i około 1,42 GiB zasobów internetowego interfejsu launchera, w większości wczytywanych na żądanie. Oryginalne dane gry i oprogramowanie systemowe <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita musisz dostarczyć osobno. Suma obejmuje tylko folder wersji podglądowej. Do wczytywania profili i przygotowania gry wewnętrzny launcher potrzebuje też plików pomocniczych spoza tego folderu. Zarezerwuj dodatkowe miejsce na oryginalne archiwum, tymczasowe rozpakowanie, oprogramowanie systemowe, pamięć podręczną shaderów i kopie zapasowe. Dowiązania twarde mogą zmniejszyć zajęte miejsce na dysku.

## Połączenia sieciowe i powtarzalność testów

Po przygotowaniu możesz grać lokalnie na komputerze PC bez dedykowanego serwera <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified. Launcher może pobrać oprogramowanie systemowe od <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony i [listę wspierających](TECHNOLOGY.md#dane-lokalne-i-dostęp-do-sieci) z <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Gist. W tej kompilacji nie skonfigurowano repozytorium aktualizacji. Zewnętrzne poradniki otwierają się w przeglądarce. [Tryb wieloosobowy](ROADMAP.md#tryb-wieloosobowy) jest w planach bez potwierdzonej daty uruchomienia. Nie ma pomiarów zużycia zasobów serwera.

Zanotuj identyfikator gry, aktualizację, kompilację, sterownik, rozdzielczość, limit klatek, ustawienie VSync i tryb zasilania. Rozgrzej pamięć podręczną shaderów i pokonaj tę samą trasę dwa razy. Przy 30 FPS na klatkę przypada 33,3 ms, a przy 60 FPS około 16,7 ms. W każdym porównaniu zmieniaj tylko jedno ustawienie. Użyj formularza zgłoszeniowego z poradnika społeczności.

---

[Pierwsze kroki](../README.md#pierwsze-kroki) · [Porównaj ustawienia grafiki](PLAYER.md#grafika-i-wydajność) · [Udostępnij wyniki pomiarów](Community.md)

---

<sub>[↑ Wróć do testów](README.md#testy) · [Wszystkie poradniki](README.md) · [Uzyskaj pomoc](../SUPPORT.md#rozwiązania-według-objawów)</sub>
