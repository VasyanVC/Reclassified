# Testy wydajności i regresji

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Wybierz język</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Comparison.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Comparison.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Comparison.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Comparison.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Comparison.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Comparison.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Comparison.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Comparison.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#pierwsze-kroki"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Wszystkie poradniki</a> › <a href="README.md#testy">📊 Testy</a></sub></p>

**Wersja 0.0.2 jest w przygotowaniu. Najnowsza dostępna wersja dla Windows x64 to 0.0.1.**<br>
🛠️ [Kod źródłowy i kompilacja](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Powiązane tematy w launcherze</strong></summary>

Otwórz informacje w launcherze i wybierz sekcję lub skorzystaj z poniższych linków, by przeczytać te same tematy tutaj.

- 🚀 **<a href="../../../docs/guide/pl.md#01-przegląd-i-pierwsze-kroki">01 Przegląd i pierwsze kroki</a>** — <a href="../../../docs/guide/pl.md#sprawdzanie-zmian-w-grze">Sprawdzanie zmian w grze</a>
- 🖥️ **<a href="../../../docs/guide/pl.md#02-zgodność-i-wydajność">02 Zgodność i wydajność</a>** — <a href="../../../docs/guide/pl.md#wydajność-i-czas-klatki">Wydajność i czas klatki</a>
- 🎮 **<a href="../../../docs/guide/pl.md#04-ustawienia-gry-na-pc">04 Ustawienia gry na PC</a>** — <a href="../../../docs/guide/pl.md#monitorowanie-i-interpretacja-wskaźników">Monitorowanie i interpretacja wskaźników</a>
- 🎛️ **<a href="../../../docs/guide/pl.md#05-nakładka-i-ustawienia-w-grze">05 Nakładka i ustawienia w grze</a>** — <a href="../../../docs/guide/pl.md#ekran-dźwięk-i-monitorowanie-w-grze">Ekran, dźwięk i monitorowanie w grze</a>

</details>

[📊 Wybierz udokumentowany test](Performance.md#wybierz-test) · [🧮 Obliczenia na <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHubie](#obliczenia-na-githubie) · [🐞 Zgłoś regresję](#gdy-w-nowej-wersji-wystąpi-regresja)

## Porównaj wyniki dwóch prób

W [teście na baterii](Performance.md#testy-kampanii-na-karcie-radeon) tylko Mission_01 ma wyniki dla obu kompilacji. [Powtórne testy przy zasilaniu sieciowym](Performance.md#powtórne-testy-przy-zasilaniu-sieciowym) obejmują misje 1 i 7. Porównuj próby z tej samej misji przy tym samym źródle zasilania. [Test powtarzalności wyników misji 7](Performance.md#powtarzalność-wyników-w-misji-7) ma własny punkt odniesienia.

Zachowaj [to samo wydanie, tę samą aktualizację](Editions.md), scenę, pozycję kamery i kolejność poleceń. Zmieniaj tylko jeden czynnik. Porównując kompilacje, zachowaj te same ustawienia grafiki. Porównując ustawienia, używaj tej samej kompilacji.

| Pytanie | Próba A | Próba B | Co zanotować |
| --- | --- | --- | --- |
| Czy otwarcie nakładki zwiększa obciążenie? | Ekran tytułowy, panel zamknięty | Ten sam ekran z otwartym panelem trofeów | Obciążenie CPU i GPU oraz pamięć rezydentna tych samych procesów |
| Czy przełączanie kart wpływa na wydajność launchera? | Widoczna strona główna | Przełączanie kart w stałym tempie | Powłoka i wszystkie procesy <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 |
| Czy gra w misji straciła na płynności? | Wcześniejsza kompilacja | Nowsza kompilacja | Średnia liczba FPS, 1% low i czas klatki p99 |
| Czy gra przestała reagować na polecenie? | Kompilacja, w której sterowanie działa | Kompilacja, w której podejrzewasz błąd | Ustawienia profilu, urządzenie, przypisana czynność i zaobserwowany efekt |

### Powtórz test

1. Przed zmianą kompilacji utwórz kopię zapasową profilu. Jeśli test może zmienić postępy w grze, użyj tymczasowego profilu. Nie udostępniaj kopii zapasowych.
2. Zanotuj numer kompilacji, identyfikator gry, wersję gry i sterownika, rozdzielczość, skalę, limit klatek, ustawienie VSync i tryb zasilania. Okno powinno być widoczne przez cały czas.
3. Poczekaj na zakończenie przygotowywania shaderów. Przejdź trasę raz na rozgrzewkę. Jeśli problem występuje przy pierwszym uruchomieniu, zapisz wyniki pierwszego przejścia osobno.
4. Testuj warianty na przemian w kolejności A, B, A, B. Za każdym razem mierz przez taki sam czas. Jeśli wykonujesz [test nakładki](Performance.md#obciążenie-związane-z-nakładką), po każdej zmianie pomiń pierwsze cztery sekundy, a następnie zbieraj dane przez około dwanaście sekund.
5. Zachowaj każdy wynik. Jeśli rozrzut wyników kolejnych prób jest większy niż zaobserwowana zmiana, opisz te wahania. Unikaj ogólnych wniosków o szybkości działania.

## Obliczenia na GitHubie

Jeśli masz uprawnienia do zapisu, a funkcja Actions jest włączona, wybierz Actions → Compare two runs → Run workflow. Procedura musi być dostępna w domyślnej gałęzi repozytorium. Wybierz zaufaną gałąź. Procedura wykonuje obliczenia wyłącznie na podstawie podanych liczb. Nigdy nie uruchamia gry.

1. Wprowadź co najmniej jedną parę wyników. W każdym polu wpisz wartość A, spację i wartość B. Możesz podać do ośmiu cyfr przed kropką dziesiętną i do czterech po niej. Pomiń jednostki i separatory tysięcy. Wartości FPS i p99 muszą być dodatnie. Dla CPU i GPU dopuszczalny zakres to 0–100, a dla pamięci dowolna nieujemna liczba MiB. Pola bez pomiarów pozostaw puste. Osoby z dostępem do repozytorium mogą widzieć wprowadzone dane i dzienniki procedury. Podawaj tylko te wyniki, które chcesz udostępnić.
2. Aby odtworzyć [przykład z ekranu tytułowego](Performance.md#obciążenie-związane-z-nakładką), w polu GPU wpisz <code>13.87 13.93</code>, a w polu pamięci rezydentnej <code>811.7 813.3</code>.
3. Otwórz wyniki zakończonej procedury i przejdź do sekcji Summary. W tym przykładzie różnice obliczone na podstawie wyświetlonych wartości wynoszą +0,06 pp i +1,6 MiB. Procedura nie publikuje automatycznie zgłoszeń ani komentarzy.
4. Jeśli używasz własnych danych, wybierz w podsumowaniu Draft a comparison lub Draft a regression. <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub otworzy edytowalny formularz z pomiarami w polu wyników. Sprawdź jednostki, dodaj identyfikatory kompilacji i liczbę powtórzeń, a następnie przejrzyj zgłoszenie przed wysłaniem. Jeśli pole jest puste, skopiuj tabelę z podsumowania. Nigdy nie przedstawiaj przykładu jako nowej obserwacji.

Jeśli nie masz uprawnień do zapisu, skorzystaj bezpośrednio z formularza [Performance comparison](https://github.com/VasyanVC/Reclassified/issues/new?template=comparison.yml) lub [Regression after an update](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml). [Wybierz formularz](../SUPPORT.md#wybierz-formularz-zgłoszenia) · [Obliczenia ręczne](#jak-interpretować-dane-liczbowe).

## Jak interpretować dane liczbowe

Przykład z [misji 1](Performance.md#test-oświetlenia-w-misji-1). Po wyłączeniu śledzenia średnia liczba FPS wzrosła z 14,32 do 15,24, a czas klatki p95 z 83,70 do 88,15 ms. Nawet przy wyższej średniej liczbie klatek na sekundę na niektóre klatki można czekać dłużej.

Odejmij A od B. Wzrost obciążenia GPU z 13,87% do 13,93% oznacza zmianę o +0,06 punktu procentowego. Wyższy czas klatki p99 oznacza, że na najwolniejsze klatki trzeba czekać dłużej. Wyższa wartość 1% low zwykle oznacza płynniejszy obraz. Przy limicie 60 FPS porównuj oba wskaźniki, nawet jeśli średnia utrzymuje się blisko 60.

Zawsze obliczaj obciążenie CPU względem tej samej wartości odniesienia. Proces zajmujący w pełni jeden rdzeń logiczny pokaże 100% w narzędziu mierzącym obciążenie pojedynczego rdzenia i około 8,33% w skali całego komputera z 12 wątkami. Do porównań podawaj wartości procentowe dla całego komputera. Pola bez pomiarów pozostaw puste.

## Gdy w nowej wersji wystąpi regresja

Regresja występuje wtedy, gdy coś wcześniej działało poprawnie, a teraz przestało. Spośród faktycznie sprawdzonych kompilacji podaj ostatnią działającą prawidłowo oraz najwcześniejszą, w której wystąpił błąd. Wspomnij o ewentualnych niesprawdzonych wersjach pomiędzy nimi. Jeśli masz tylko jedną kompilację, [zgłoś błąd](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml).

**Przykład** — Gra reagowała na polecenie w kompilacji A, a w D przestała. Jeśli kompilacje B i C nie były testowane, podaj A jako ostatnią sprawdzoną kompilację, w której sterowanie działało, a D jako pierwszą sprawdzoną z błędem. Nie przesądzaj o przyczynie. Nie musisz wracać do starszej wersji ani powtarzać ryzykownej czynności.

[Wyszukaj otwarte zgłoszenia regresji](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [Zgłoś regresję](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) · [Sprawdź zgłoszoną poprawkę](Reports.md#sprawdź-zgłoszoną-poprawkę)

| Pole zgłoszenia | Co podać |
| --- | --- |
| Środowisko | Identyfikator gry, aktualizacja, system operacyjny, CPU, GPU, RAM, sterownik i tryb zasilania |
| A i B | Identyfikatory kompilacji, jedna różnica między wariantami i ewentualne niesprawdzone wersje pośrednie |
| Kroki | Scena, ustawienia, czynności oraz oczekiwane i rzeczywiste zachowanie |
| Materiały potwierdzające | W przypadku błędu działania opisz pierwszą widoczną zmianę. W przypadku testu wydajności podaj liczbę powtórzeń, jednostki, czas pomiaru i uwzględnione procesy. |

Usuń prywatne ścieżki i nazwy kont. Nigdy nie załączaj zawartości gry, oprogramowania systemowego, kluczy, zapisów gry ani zrzutów pamięci.

[Wyniki pomiarów](Performance.md) · [Historia testów](../CHANGELOG.md) · [Pomoc](../SUPPORT.md)

---

<sub>[↑ Wróć do testów](README.md#testy) · [Wszystkie poradniki](README.md) · [Uzyskaj pomoc](../SUPPORT.md#rozwiązania-według-objawów)</sub>
