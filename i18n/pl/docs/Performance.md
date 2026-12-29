# Wydajność i wykorzystanie zasobów

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Performance.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Performance.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Performance.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Performance.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Performance.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Performance.md) **[<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](Performance.md)** [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Performance.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#pierwsze-kroki) › [Wszystkie poradniki](README.md) › [📊 Testy](README.md#testy)</sub>

## Wybierz test

| Badanie | Co to pokazuje? | Zakres |
| --- | --- | --- |
| 🪟 [Launcher dla systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](#zużycie-zasobów-przez-launcher) | CPU i pamięć prywatna przed i po aktualizacji launchera | Strona główna, Informacje i zminimalizowane okno |
| 🔋 [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon na akumulatorze](#testy-kampanii-na-karcie-radeon) | Ramka czasu przy wejściu na misję | Dziesięć misji, jeden punkt odniesienia |
| 🔌 [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon na mocy AC](#powtórne-testy-przy-zasilaniu-sieciowym) | Różnica między biegami | Misje 1 i 7 |
| 🔁 [Powtarzalność](#powtarzalność-wyników-w-misji-7) | Czy niższe wykorzystanie pamięci utrzymuje się | Misja 7, trzy biegi |
| 💡 [Porównanie oświetlenia](#test-oświetlenia-w-misji-1) | Średnie i wolne ramki po zmianie renderowania | Misja 1, dwie pary |
| 💻 [<picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GeForce RTX 4060 Laptop GPU](#operacja-1) | Szybkość ramki w dwóch ustawieniach | Historyczny test operacji 1 |

*Zacznij od dopasowania sprzętu. Wyniki z różnych GPU, trybów zasilania i wersji nie są bezpośrednio porównywalne.* · [dopasowanie sprzętu](Installation.md#porównaj-swój-komputer-ze-sprzętem-testowym)

<sub>[Porównaj wyniki dwóch prób](Comparison.md) · [Nakładka](#obciążenie-związane-z-nakładką) · [Launcher](#pomiary-wydajności-launchera) · [Przechowywanie](#dane-na-dysku-lokalnym)</sub>

**Ile pamięci używa launcher?** Porównaj CPU i pamięć prywatną, podczas gdy launcher jest widoczny lub minimalizowany. Gra ma własne wymagania pamięci. We wcześniejszym teście, procesy przeglądarki zamknięto podczas rozgrywki. Pozostałe powłoki używane 24.8-25.9 MiB pamięci rezydenta, z wyłączeniem gry i jej pomocnika. [Zobacz wcześniejsze pomiary rozgrywki](#co-pozostaje-aktywne-po-wybraniu-opcji-graj). · [CPU i pamięć prywatna](#zużycie-zasobów-przez-launcher)

**Czy nowa wersja zmieniła sposób działania gry?** [Porównaj tę samą scenę dwa razy](Comparison.md) i nagrywaj ostatnią wersję, która działa. Jedna wolna klatka jest warta zbadania, ale nie identyfikuje regresji.

## Testy kampanii na karcie Radeon

15 grudnia 2026 r. · PCSB00232 · Laptop <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows na baterii · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Radeon Grafika · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan · 1920 × 1080

**15.24 FPS** we wszystkich 2,400 klatkach · **65.61 ms** na ramę · **6 klatek** w obrębie celu 16.67 ms.

Zaktualizowana wersja wynosiła średnio mniej niż 60 FPS w każdej testowanej misji. Pomiary obejmują tylko kilka pierwszych momentów z dziesięciu misji. Nie ustalają one, że misje mogą zostać zakończone. W poprzednim teście operacji 1 zastosowano inny procesor graficzny i okno do pobierania próbek. · [wcześniejszy test operacji 1](#operacja-1)

![Średnia i 99. percentyl czasu klatki. Średnie odstępy między klatkami wynoszą od 56,7 do 80,6 ms.](Campaign.svg)

[Zbadaj wszystkie 11 próbek](Campaign.csv) · [Porównaj wyniki własnych testów](Comparison.md#porównaj-wyniki-dwóch-prób)

**Czytam kartę.** Każda kropka pokazuje średni odstęp. Biały znak pokazuje p99, czas ramki na lub poniżej, które 99% próbek spadł. Identyfikatory poziomu są zgodne z rozkazem przechwycenia. Dłuższa linia oznacza wolniejsze ramy wyróżniają się bardziej od średniej.

<details>
<summary>Znajdź jedną misję lub porównaj dwie wersje</summary>

Otwórz CSV na <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub i filtr dla <code>Mission_01</code>. Wybierz numer wiersza, aby podzielić się tym pomiarem. Filtr do aktualizacji, aby wykluczyć punkt odniesienia. · <code>Updated</code>

Tylko pierwsza misja ma punkt odniesienia w tym teście akumulatora. Przeciętna zmiana z 12.391 do 12.411 FPS podczas gdy p99 wzrosła z 116.735 do 118.321 ms. Jedna runda na wersję z nieco różnymi obciążeniami roboczymi nie może ustalić przyspieszenia lub regresji.

</details>

<details>
<summary>Warunki badania i wartości graniczne pomiarów</summary>

- Przedrostkami wykonywalnymi <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 są <code>2e8afce3</code> (bazowy) i <code>acc91ec3</code> (zaktualizowany). Oba przebiegały bezpośrednio z izolowanym profilem, wyciszone audio, pominięte filmy i networking wyłączone.
- Obie używane metody to: wygląd FIFO, skala renderowania 2 ×, poziom 2 <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA i filtrowanie anizotropowe 16 ×. <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR i generacja ramek były wyłączone.
- Każdy wpis obejmuje ramki 2201- 2440. Okno kończy się przed ponownym wypróbowaniem ekranu na pierwszej trasie. Każda nowa rama gry liczy się raz. Ogólnie FPS dzieli liczbę klatek na całkowity czas, jaki upłynął.
- CSV zawiera liczbę klatek w ramach budżetu, wykorzystanie GPU 3D i pamięć rezydenta procesu w MiB. GPU samo wykorzystanie nie może określić kosztu określonego efektu.

</details>

## Powtórne testy przy zasilaniu sieciowym

15 grudnia 2026 r. · PCSB00232 · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon zintegrowany · Moc AC · 2 × skala renderowania · Poziom <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA 2 · 1920 × 1080 okno. Każda próba próbkowana 240 klatek. Porównaj przez rząd. [Próbki baterii](#testy-kampanii-na-karcie-radeon) używały oddzielnego punktu odniesienia.

| Misja | Początkowe wartości FPS | Aktualizacja FPS | Powtórz FPS | W ramach 16.67 ms przez wszystkie trzy biegi |
| --- | ---: | ---: | ---: | ---: |
| 1 | 11.98 | 11.84 | 14.93 | 0 z 720 |
| 7 | 14.55 | 17.12 | 17.61 | 3 z 720 |

**Misja 7** przebiegała szybciej w obu zaktualizowanych próbkach. Misja 1 miała różne ruchy bojowe i kamery. Jego pierwszy zaktualizowany przebieg miał gorszy czas ramki p95 (118.38 ms versus 100.25 ms). Żadna z dróg nie wytrzymała 60 FPS. Te krótkie testy nie mogą przewidywać wydajności w całej kampanii lub żywotności baterii.

[Porównaj wyniki własnych testów](Comparison.md#porównaj-wyniki-dwóch-prób) · [Zgłoś regresję](Reports.md#czy-to-działało-wcześniej)

### Powtarzalność wyników w misji 7

15 grudnia 2026 r. · Oddzielny test mocy AC · PCSB00232 · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon zintegrowany · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan

Na początku misji nr 7 pobrano próbki 240 kolejnych klatek ze skryptem wejściowym i ciepłym cieniem. Przebieg ten posłużył się oddzielnym punktem odniesienia. Porównaj trzy kolumny poniżej ze sobą, a nie z wcześniejszymi próbkami misji.

| Metric | Bazowa | Wersja ostateczna | Ta sama wersja, powtórzona |
| --- | ---: | ---: | ---: |
| 🎞️ Średnia FPS | 15.35 | 15.55 | 15.51 |
| Średni czas ramki | 65.16 ms | 64.31 ms | 64.48 ms |
| 99th percentylowy czas ramki | 71.94 ms | 67.92 ms | 67.42 ms |
| GPU Wykorzystanie 3D | 99.25% | 99.04% | 98.93% |
| Zestaw roboczy procesu | 2,707 MiB | 2,559 MiB | 2,716 MiB |

**Co się zmieniło?** Dwa ostatnie biegi uśredniły 15.53 FPS razem. Obydwaj przeoczyli budżet na ramy 16.67 ms na 60 FPS. Niższe użycie pamięci podczas pierwszego biegu nie przeniosło się do powtórki. Aparat zakończył się pod innym kątem na powtórzeniu, więc wyniki te nie określają ogólnego przyspieszenia.

[Jak porównywać wersje](Comparison.md#porównaj-wyniki-dwóch-prób) · [Schemat badania akumulatora](#testy-kampanii-na-karcie-radeon)

## Test oświetlenia w misji 1

15 grudnia 2026 r. · <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 · PCSB00232** · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon zintegrowany · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan FIFO · 2 × skala renderowania · Poziom <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA 2

Na początku pierwszej misji pobrano próbki 240 klatek. Ustawienia graficzne i sekwencja wejściowa pozostały takie same. Liczba wywołań losowania nieznacznie się różniła. Druga para biegła w odwrotnej kolejności, z uaktualnioną wersją najpierw.

| Śledzenie ogrodzenia GPU | Średnia FPS | Średni czas ramki | Czas ramki p95 | Czas ramki p99 |
| --- | ---: | ---: | ---: | ---: |
| On | 13.69 → 15.19 | 73.07 → 65.85 ms | 95.61 → 75.58 ms | 108.80 → 93.44 ms |
| Wyłączony | 14.32 → 15.24 | 69.85 → 65.60 ms | 83.70 → 88.15 ms | 104.59 → 98.40 ms |

**Przeczytaj każdy wiersz od wersji bazowej do zaktualizowanej.** Niższe czasy ramek są lepsze. Średnia poprawiła się w obu parach, ale z odnalezieniem, percentyl 95th wzrósł o 4.45 ms. Żadna z zaktualizowanych operacji nie stworzyła ram w ramach budżetu 16.67 ms na 60 FPS.

<sub>Rezultat 15.24 FPS z odnalezieniem i tenmission bateria średnia runda do tej samej wartości. Pochodzą z różnych testów. · [średnia bateria 10-misji](#testy-kampanii-na-karcie-radeon)</sub>

## Operacja 1

Historyczny test <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, 6 grudnia 2026. Zbuduj 40124763, 2 × skalę renderowania, prezentację FIFO, 60 cel FPS. Test obejmował 42 przebiegi w 18 kombinacjach ustawień. Każda run zmierzona ramki 2201- 2800, dając 25,200 ramki ogólnie. Poniższe porównanie wybiera dwa punkty końcowe. Zapisany laptop projektu ma <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RTX 4060 Laptop GPU z 8 GB VRAM, 16 GB RAM i <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro. Brak 8 punktów odniesienia dla systemu GB.

Każda komórka jest medianą poszczególnych wyników. Niska wartość 1% odzwierciedla powolne ramy. W trakcie biegu, p99 jest czas ramki na lub poniżej, które 99% próbek spadł. RSS mierzy pamięć procesową rezydenta. System CPU obejmuje inne procesy. Te dane są dla sceny gry, a nie samotnej launchera.

| Ustawienia sceny | Biegi | FPS | 1% niski | p99 ms | System CPU | GPU 3D | RSS MiB | Dedykowane GPU MiB |
|---|---|---|---|---|---|---|---|---|
| Najwyższa | 5 | 60.00 | 52.38 | 17.90 | 10.38% | 36.62% | 921.16 | 794.18 |
| Najniższy | 3 | 59.90 | 40.48 | 19.20 | 10.06% | 33.48% | 937.67 | 822.61 |

Najwyższe ustawienie wahało się od 57.41 do 60.00 FPS przez pięć przebiegów. Najsłabszym 1% niskim był 16.02 FPS. Te dwa presety miały różne liczby próbek i były ograniczone. Nie pokazuje to, że wyższa jakość jest szybsza.

## Obciążenie związane z nakładką

### Wielokrotny test na ekranie tytułowym

15 grudnia 2026 r. · PCSB00232 1.02 · zaktualizowana wersja <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows · 960 × 544 · FIFO · tłumiony dźwięk · Moc AC. Na laptopie <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS tester dwukrotnie przełączył się między ekranem tytularnym a panelem trofeów. Każdy stan wynosi średnio dwa okna po około 12 sekund. Pobieranie próbek pominięto cztery sekundy po każdym przełączeniu.

| Helper gry i konsoli | CPU | GPU | Zestaw roboczy | Prywatne zaangażowanie |
| --- | --- | --- | --- | --- |
| Nakładka zamknięta | 2.89% | 13.87% | 811.7 MiB | 1306.9 MiB |
| Trofea otwarte | 3.05% | 13.93% | 813.3 MiB | 1308.2 MiB |

CPU tutaj jest częścią całkowitej pojemności maszyny. Korzystając z wyświetlanych zaokrąglonych wartości, otwierając panel dodano punkty procentowe 0.16 CPU, 0.06 GPU i 1.6 MiB pamięci rezydenta. Oryginalne pomiary przed zaokrągleniem dają odpowiednio punkty 0.15, 0.06 i 1.5 MiB. To jest statyczny test menu. Nie może przewidzieć misji FPS ani żywotności baterii.

### Wcześniejszy pojedynczy pomiar

15 grudnia 2026 r. · Jeden przed i po uruchomieniu na 960 × 544 z audio muted. Każdy stan był pobierany przez pięć sekund. Otwarty panel wyświetlał trofea na tym samym ekranie tytułu. CPU mierzy się dla całego procesu gry, z jednym logicznym rdzeniem równym 100%. Wcześniejszy punkt odniesienia dla sceny wykorzystuje cały system CPU.

| Stan | CPU przed | CPU po | RSS przed (MiB) | RSS po (MiB) |
| --- | --- | --- | --- | --- |
| Zamknięte | 29.1% | 35.6% | 822.2 | 814.5 |
| Otwarte | 46.9% | 34.4% | 862.0 | 817.7 |
| Ponownie zamknięte | 35.0% | 27.5% | 853.4 | 817.7 |

Próbka openpanelowa używała mniej pamięci rezydenta w drugim biegu. Pierwszy zamykany panel CPU poszedł w górę, podczas gdy ostatni poszedł w dół. Ta krótka para nie może ustalić typowego oszczędzania CPU, zmiany frame- rate lub korzyści baterii.

## Pomiary wydajności launchera

### Zużycie zasobów przez launcher

29 grudnia 2026 r. · Wewnętrzne wersje <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. Te krótkie testy porównują poprzednią launcher z uaktualnioną na tym samym laptopie, podłączoną do zasilania AC. <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 używał zintegrowanego <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Radeon GPU z <picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Direct3D 11. W obu wersjach użyto pikseli 785 × 569 <picture><img src="../../../docs/marks/css3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CSS w skali 140%. Każda wartość jest medianą czterech rund, pokazane jako poprzedni → zaktualizowane.

| Stan launchera | CPU (% jednego logicznego procesora) | Prywatna pamięć zadeklarowana (MiB) |
| --- | --- | --- |
| Ekran główny, muzyka włączona | 42.22% → 15.61% | 291.5 → 285.3 |
| Ekran główny, muzyka wyciszona | 16.47% → 9.60% | 283.5 → 282.3 |
| Informacje, 2–10 s | 7.12% → 3.80% | 371.9 → 390.4 |
| Informacje, 12–20 s | 2.73% → 4.39% | 318.2 → 328.9 |
| Okno zminimalizowane po opóźnionym żądaniu | 1.64% → 0.31% | 294.9 → 261.2 |
| Ekran główny, muzyka ponownie włączona | 41.67% → 16.62% | 332.0 → 344.9 |
| Informacje, ponowne otwarcie | 1.48% → 1.48% | 340.7 → 314.1 |
| Ekran główny, muzyka ponownie wyciszona | 18.34% → 9.21% | 321.8 → 311.0 |

Mediana zastosowania CPU spadła w 4 z 4 porównań ekranu domowego. Mediana prywatnych commit wzrosła w 3 z 8 zmierzonych stanów. Liczby te wykorzystują zaokrąglone mediany w tabeli. Pomiary obejmują pierwszą wizytę w Information i wizytę powrotną później na tej samej sesji.

W oddzielnym teście, odtwarzacz menu zamknął swój kontekst audio o 15.0 sekund po tym jak go stłumiliśmy. Położenie odtwarzacza wciąż się przesuwało. Unmutting wznowił odtwarzanie w pobliżu oczekiwanej pozycji. Zamknięcie kontekstu audio nie gwarantuje natychmiastowego zmniejszenia wykorzystania pamięci <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Launcher ponownie sprawdza zawieszenie przeglądarki, jeśli oczekujące żądanie uniemożliwiło pierwszą próbę. Podczas pierwszego cyklu minimalizacji i przywracania, launcher zalogował zawieszenie <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 w 0 z 4 działa przed zmianą i 4 z 4 później.

<details>
<summary>Zakres próby i metoda badania</summary>

| Stan launchera | Metric | Poprzedni zakres | Zaktualizowany zakres |
| --- | --- | --- | --- |
| Ekran główny, muzyka włączona | CPU (%) | 35.73–43.33 | 14.98–16.69 |
| Ekran główny, muzyka włączona | Prywatna pamięć zadeklarowana (MiB) | 290.4–292.3 | 283.9–286.4 |
| Ekran główny, muzyka wyciszona | CPU (%) | 14.83–17.64 | 9.05–10.45 |
| Ekran główny, muzyka wyciszona | Prywatna pamięć zadeklarowana (MiB) | 281.9–285.8 | 277.7–284.4 |
| Informacje, 2–10 s | CPU (%) | 5.07–8.58 | 2.73–5.46 |
| Informacje, 2–10 s | Prywatna pamięć zadeklarowana (MiB) | 309.8–427.4 | 356.9–423.5 |
| Informacje, 12–20 s | CPU (%) | 1.76–9.17 | 1.76–8.39 |
| Informacje, 12–20 s | Prywatna pamięć zadeklarowana (MiB) | 298.9–342.7 | 301.1–329.6 |
| Okno zminimalizowane po opóźnionym żądaniu | CPU (%) | 0.78–2.50 | 0.16–0.78 |
| Okno zminimalizowane po opóźnionym żądaniu | Prywatna pamięć zadeklarowana (MiB) | 290.1–297.2 | 253.0–269.5 |
| Ekran główny, muzyka ponownie włączona | CPU (%) | 38.39–43.54 | 15.14–20.12 |
| Ekran główny, muzyka ponownie włączona | Prywatna pamięć zadeklarowana (MiB) | 307.4–380.4 | 302.7–394.9 |
| Informacje, ponowne otwarcie | CPU (%) | 1.09–4.53 | 0.78–3.28 |
| Informacje, ponowne otwarcie | Prywatna pamięć zadeklarowana (MiB) | 326.8–391.4 | 312.9–316.9 |
| Ekran główny, muzyka ponownie wyciszona | CPU (%) | 15.29–20.76 | 7.34–10.14 |
| Ekran główny, muzyka ponownie wyciszona | Prywatna pamięć zadeklarowana (MiB) | 313.6–331.4 | 307.5–316.4 |

W teście wykorzystano cztery pary biegów, przy czym każda wersja była pierwsza dwa razy. Każdy bieg używał nowego profilu lokalnego. Mierzyliśmy każdy stan domu i zminimalizowane okno przez 10 sekund. Podczas pierwszej wizyty w Information pobraliśmy dwie próbki po 8 sekund każda, od 2 do 10 sekund i od 12 do 20 sekund po otwarciu strony. Pierwsza mutowana próbka rozpoczęła się 17 sekund po zmutowaniu gracza. Aby przetestować powtórkę po zminimalizowaniu okna, skrypt zaplanował symulowaną odpowiedź na 5.1 sekund później. Po przywracaniu okna potwierdziliśmy, że symulowana prośba została zakończona w mniej niż 9 sekund. 10-sekundowa próbka rozpoczęła się dziewięć sekund po minimalizacji.

Po drugie zminimalizować i przywrócić cykl, skrypt mierzył kolejne 10 sekund w każdym stanie podczas odtwarzania muzyki w domu, czytania informacji i powrót do domu z muted muzyki. Pomiary te rozpoczęły się co najmniej 95 sekund po zakończeniu sesji. Ostatnia próbka rozpoczęła się 18 sekund po mutacji.

Pierwsza próbka ekranu domowego rozpoczęła się po 16-sekundowym ogrzaniu. Księgowość pracy <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows obejmowała komendę startową i jej potomków, w tym procesy krótkotrwałe, które rozpoczęły się i zakończyły między kontrolami. Odliczyliśmy czas testu CPU. Dla prywatnych zobowiązań, podsumowaliśmy prywatne bajty procesów dziecka komendy startowej i ich potomków raz na sekundę. Wyklucza to zawijanie poleceń i proces testowy. Wzięliśmy medianę dla każdego przejazdu, a następnie medianę tych czterech wyników. Prywatne commit różni się od pamięci rezydenta. Próbki te mogą ominąć krótkotrwałe procesy i szczyty. Zaokrąglony odczyt CPU z 0.00% nie wyklucza krótkiej aktywności. Wyjście audio było tłumione przez cały czas. Sprawdziliśmy stan gracza i pozycję na torze przed i po każdym pomiarze Home, w tym obie próbki mutowane.

Przeprowadziliśmy każdą wersję z osobnej, zweryfikowanej kopii na nieaktywnym pulpicie <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, aby wyodrębnić wejście wskaźnika. Okno na aktywnym pulpicie może używać różnych zasobów. Zadania podstawowe i warunki zasilania mogą mieć wpływ na pomiary, szczególnie w przypadku pokrywania się zakresów. Wyniki te nie są w stanie przewidzieć szybkości frame gry, całkowitego wykorzystania systemu CPU lub żywotności baterii.

</details>


<details>
<summary>Ile pamięci używa launcher po zmianie strony?</summary>

W oddzielnym teście warunków skrajnych, uruchomiliśmy każdą wersję dwa razy i odwiedziliśmy dziewięć stron w każdym języku launchera. Rozszerzyliśmy wszystkie 113 wpisów w Informacjach przed powrotem do domu. W obu wersjach użyliśmy tego samego PC i zredukowaliśmy ruch. Nie wymusiliśmy zbiórki śmieci.

| Kiedy pobraliśmy próbkę | Poprzednia Launcher (MiB) | Aktualizacja launchera (MiB) |
| --- | ---: | ---: |
| Po 72 wizytach stron | 1,050.5–1,051.0 | 1,076.2–1,098.5 |
| Po 30 sekundach w domu | 539.1–551.9 | 548.8–556.6 |
| Po kolejnych 30 sekundach zminimalizowanych | 422.8–431.1 | 402.7–410.9 |
| 10 sekund po przywróceniu okna | 468.1–477.0 | 475.6–481.8 |

Każdy zakres pokazuje dwie obserwacje prywatnych zobowiązań w całym procesie launchera, w tym <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2. Prywatne commit różni się zarówno od fizycznego wykorzystania RAM jak i wykorzystania pamięci wideo. Obie wersje uwolniły pamięć po powrocie do domu. Zaktualizowana wersja używała więcej zaraz po nawigacji i mniej przy minimalizowaniu. Te krótkie kontrole nie mogą ustalić maksymalnego wykorzystania lub wykluczyć wycieku pamięci.

</details>

### Co pozostaje aktywne po wybraniu opcji „Graj”

Wcześniejsza wersja <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Ten test mierzył pamięć rezydenta. Policzył procesy przeglądarki, podczas gdy launcher był otwarty, a pozostała powłoka podczas rozgrywki.

| Stan | Policzone procesy | Pamięć rezydenta | CPU | GPU |
| --- | --- | --- | --- | --- |
| Widok domu | Skorupa i sześć procesów <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 | 388.5 MiB | 0.36% | 0.07% |
| Animowane zmiany w karcie | Te same siedem procesów | 486.0 MiB | 2.54% | 3.56% |
| Zminimalizowane po nawigacji | Te same siedem procesów | 206.5 MiB | 0.03% | 0.00% |
| Gra | Sama skorupa, 12 próbek | 24.8- 25.9 MiB | — | — |
| Trening offline | Sama skorupa, 11 próbek | 16.4- 17.6 MiB | — | — |

Pierwsze trzy rzędy obejmują jedno okno do pobierania próbek. Test nawigacyjny przełączył się między dźwiękami, trofeami, kontrolami i wyświetlaczami. W oddzielnym teście startowym, przeglądarka przechodzi proces po rozpoczęciu gry. Ostatnie dwa rzędy wykluczają grę i jej pomocnika. Deska rozdzielcza oznacza, że nie zarejestrowano żadnej wartości. Dodawanie zestawów roboczych może liczyć strony współdzielone więcej niż raz. Liczby te nie mogą ustalić minimalnego wymogu RAM.

### Treść pomocy

We wcześniejszej wersji, wczytanie czterech obrazów pomocy na żądanie zmniejszyło wpis launchera z 4.107.148 do 3.489.252 bajtów. W siedmiu odizolowanych próbkach <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 przy użyciu tej samej lokalizacji, mediana czasu do skonstruowania zawartości pomocy wzrosła z 25.5 do 10.6 ms. Pomiary te wykluczają malarstwo i nie mierzą całkowitego uruchomienia launchera. Pełny tekst licencji pozostaje do przeszukania.

Inna wersja zmniejszyła dokument wejścia do 3,235,749 bajtów usuwając niewykorzystane ramki demo. Podgląd 29 grudnia używa 3 872,216 bajtów. Zawiera rozszerzony przewodnik, zaktualizowane tłumaczenia, profil dewelopera i tablicę wsparcia. Wcześniejsze pomiary czasu nie obejmują tych zmian.

## Dane na dysku lokalnym

Planowanie importu? Najpierw sprawdź przestrzeń tymczasową. Poniższe liczby opisują istniejącą bibliotekę. · [Najpierw sprawdź przestrzeń czasową.](Installation.md#sprawdzanie-ilości-miejsca-potrzebnego-do-rozpakowania-archiwum)

Logiczne rozmiary plików w MiB, z jednej biblioteki development 15 grudnia. Wiersze mogą obejmować dane robocze i nakładające się na siebie treści. Duże drzewo robocze PCSB00232 jest specyficzne dla tej biblioteki. Wartości te nie są wielkościami pobierania ani minimalnymi wymaganiami dotyczącymi dysku.

| Wydanie | Podstawa | Łata | Przygotowany z aktualizacją |
|---|---|---|---|
| PCSB00213 | 2286.6 | 425.1 | 2425.8 |
| PCSB00232 | 3629.1 | 363.4 | 6410.3 |
| PCSE00097 | 2239.6 | 380.2 | 2378.6 |
| PCSG00135 | 2201.8 | 345.8 | 2341.5 |

Wewnętrzny podgląd 29 grudnia zawiera 1,141 plików o wielkości logicznej 2.28 GiB. Obejmuje to sześć runtimes gry i mniej więcej 1.42 GiB zasobów internetowych launchera, z których większość obciążenia na żądanie. Musisz dostarczyć oryginalne dane gry i oprogramowanie systemowe <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita oddzielnie. Całość obejmuje tylko folder podglądu. Wewnętrzny Launcher potrzebuje również plików wsparcia poza tym folderem, aby załadować profile i przygotować grę. Zezwalaj na dodatkowe miejsce na oryginalne archiwum, tymczasowe ekstrakcje, oprogramowanie firmowe, aparaty cieniowe i kopie zapasowe. Hard links może zmniejszyć przestrzeń użytą na dysku.

## Połączenia sieciowe i powtarzalność testów

Przygotowana gra lokalna działa na Twoim PC bez dedykowanego serwera <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified. Launcher może pobrać oprogramowanie systemowe z <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony i pobrać listę kibiców z <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Gist. Ta wersja nie ma skonfigurowanego repozytorium aktualizacji. Zewnętrzne przewodniki otwarte w przeglądarce. [Multiplayer](ROADMAP.md#tryb-wieloosobowy) jest planowany, bez potwierdzonej daty uruchomienia. Nie są dostępne żadne pomiary zasobów serwera. · [lista zwolenników](TECHNOLOGY.md#lokalne-dane-i-dostęp-do-sieci)

Tytuł zapisu ID, patch, wersja, sterownik, rozdzielczość, cap, VSync i tryb zasilania. Ogrzej cienie i powtórz jedną trasę dwa razy. Na 30 FPS rama ma 33.3 ms, na 60 FPS około 16.7 ms. Zmień tylko jedno ustawienie dla porównania. Użyj formularza zgłoszeniowego w przewodniku dla społeczności.

---

[Pierwsze kroki](../README.md#pierwsze-kroki) · [Porównaj ustawienia graficzne](PLAYER.md#grafika-i-wydajność) · [Pomiary udziału](Community.md)

---

<sub>[↑ Wróć do testów](README.md#testy) · [Wszystkie poradniki](README.md) · [Uzyskaj pomoc](../SUPPORT.md#rozwiązania-według-objawów)</sub>
