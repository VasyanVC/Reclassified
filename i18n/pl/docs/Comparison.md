# Testy wydajności i regresji

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Comparison.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Comparison.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Comparison.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Comparison.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Comparison.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Comparison.md) **[<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](Comparison.md)** [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Comparison.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#pierwsze-kroki) › [Wszystkie poradniki](README.md) › [📊 Testy](README.md#testy)</sub>

[📊 Wybrać zarejestrowany test](Performance.md#wybierz-test) · [🧮 Obliczenia na <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHubie](#obliczenia-na-githubie) · [🐞 Zgłoś regresję](#gdy-w-nowej-wersji-wystąpi-regresja)

## Porównaj wyniki dwóch prób

W teście akumulatora tylko Mission_01 ma wyniki dla obu wersji. Podłączony retest obejmuje misje 1 i 7. Porównaj przebieg tej samej misji przy użyciu tego samego źródła zasilania. Test powtarzalności misji 7 ma swój własny punkt odniesienia. · [badanie akumulatora](Performance.md#testy-kampanii-na-karcie-radeon) · [plugged- in retests](Performance.md#powtórne-testy-przy-zasilaniu-sieciowym) · [Badanie powtarzalności misji 7](Performance.md#powtarzalność-wyników-w-misji-7)

Użyj tej samej edycji i patch, sceny, pozycji kamery i sekwencji wejścia. Zmień jedną zmienną. Dla porównania wersji zachować te same ustawienia graficzne. Dla porównania ustawień zachować tę samą wersję. · [wydanie i patch](Editions.md)

| Pytanie | Uruchom A | Uruchom B | Zapis |
| --- | --- | --- | --- |
| Czy otwarcie nakładki zwiększa obciążenie? | Ekran tytułu, panel zamknięty | Ten sam ekran, Trofea otwarte | CPU, GPU i pamięć rezydenta dla tych samych procesów |
| Czy nawigacja wpływa na launcher? | Strona główna, widoczna | Przełączanie zakładek w stałym tempie | Powłoka i wszystkie procesy <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 |
| Czy misja stała się mniej gładka? | Wcześniejsza wersja | Nowsza wersja | Średni czas ramek FPS, 1% niski i p99 |
| Czy dane wejściowe przestały odpowiadać? | Wersja robocza | Podejrzewana wersja | Ustawienia profilu, urządzenie, przypisane działanie i obserwowany wynik |

### Powtórz test

1. Backup swój profil przed przełączeniem wersji. Użyj jednorazowego profilu do testów, które mogą zmienić postęp. Zachowaj swoje kopie zapasowe w tajemnicy.
2. Zapisz wersję, tytuł ID, wersję gry, sterownik, rozdzielczość, skalę, klatkę, tryb VSync i tryb zasilania. Utrzymuj widoczność okna.
3. Pozwolić na przygotowanie shaderów do końca. Przejedź raz trasę, żeby się rozgrzać. Dla pierwszego wydania, nagrać, że pierwszy przejść oddzielnie.
4. Alternatywny A, B, A, B z równymi oknami do pobierania próbek. W przypadku badania nakładki należy pominąć pierwsze cztery sekundy po każdym przełączeniu i pobrać próbkę około dwunastu sekund. · [Badanie nawierzchni](Performance.md#obciążenie-związane-z-nakładką)
5. Zachowaj każdy wynik. Jeżeli rozpiętość między powtórzeniami przekracza widoczną zmianę, należy opisać zmianę. Unikaj ogólnego żądania prędkości.

## Obliczenia na GitHubie

Przy włączonym dostępie do zapisu i działaniach, otwórz działania → Porównaj dwa uruchomienia → Uruchom przepływ pracy. Przepływ pracy musi istnieć w domyślnej gałęzi. Wybierz zaufany oddział. Obliczenie to wykorzystuje tylko dostarczone numery. To nigdy nie prowadzi gry.

1. Wprowadź jedną lub więcej par. Każde pole bierze A, przestrzeń, a następnie B Zużyć do ośmiu cyfr przed punktem dziesiętnym i do czterech miejsc po przecinku. Jednostki i tysiące separatorów. FPS i p99 muszą być dodatnie. CPU i GPU akceptują 0- 100, a pamięć akceptuje zero lub więcej MiB. Pozostawić niezmierzone wiersze puste. Osoby z dostępem do repozytorium mogą widzieć wejścia i logi przepływu pracy. Wprowadź tylko pomiary, które masz zamiar podzielić.
2. Dla przykładu ekranu tylnego wpisz <code>13.87 13.93</code> pod GPU i <code>811.7 813.3</code> pod pamięcią rezydenta. · [Przykład ekranu tyle- screen](Performance.md#obciążenie-związane-z-nakładką)
3. Otwórz zakończony bieg i przeczytaj Streszczenie. Przykład daje + 0.06 pp i + 1.6 MiB z wyświetlanych liczb. Żaden problem ani komentarz nie jest automatycznie publikowany.
4. Z własnych danych, wybierz Draft porównania lub Draft regresji w podsumowaniu. <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub otwiera edytowalną formę z pomiarami w polu wyników. Potwierdź jednostki, dodaj identyfikatory wersji i ilość powtórzeń, a następnie przeglądaj raport przed złożeniem. Jeśli pole jest puste, należy skopiować tabelę z podsumowania. Nigdy nie podawaj przykładu jako nowej obserwacji.

Bez dostępu do zapisu, użyj porównania wydajności lub regresji po aktualizacji bezpośrednio. · [Porównanie wydajności](https://github.com/VasyanVC/Reclassified/issues/new?template=comparison.yml) · [Regresja po aktualizacji](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) · [Wybierz formularz](../SUPPORT.md#wybierz-formularz-zgłoszenia) · Ręczna kalkulacja. · [Obliczanie ręczne](#jak-interpretować-dane-liczbowe)

## Jak interpretować dane liczbowe

Przykład z misji 1. Z odnalezieniem, średnia FPS wzrosła z 14.32 do 15.24, podczas gdy p95 czas ramki wzrosła z 83.70 do 88.15 ms. Przeciętnie więcej klatek na sekundę może oznaczać dłuższe czekanie na klatkę. · [Misja 1](Performance.md#test-oświetlenia-w-misji-1)

Odjąć A od B GPU odczyt 13.87%, po którym następuje zmiana 13.93% o + 0.06 punktów procentowych. Wyższy czas ramki p99 oznacza wolniejsze ramy w pobliżu ogona. Wyższy poziom 1% zazwyczaj wskazuje na łagodniejszą dostawę. Na 60 FPS cap, porównać oba wskaźniki, nawet jeśli średnia pozostaje blisko 60.

Użyj tego samego mianownika CPU w całym. Proces wykorzystujący jeden pełny rdzeń logiczny odczytuje 100% w narzędziu okołorowym i około 8.33% maszyny 12-nitkowej. Wprowadź ogólne wartości procentowe dla porównań. Brak danych pomiarowych pozostaw puste.

## Gdy w nowej wersji wystąpi regresja

Regresja to zachowanie, które działało wcześniej i teraz zawodzi. Nagrać ostatnią wersję roboczą, którą rzeczywiście testowałeś i najwcześniejszą wersję, którą testowałeś. Jeśli są nietestowane wersje pomiędzy, powiedz to. Jeśli masz tylko jedną wersję, zgłoś błąd. · [zgłoszenie błędu](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml)

**Przykład** - Wejście przepracowane na wersji A i zatrzymane na wersji D. Jeśli B i C nigdy nie były testowane, zgłoś A jako ostatnią wersję roboczą, którą próbowałeś, a D jako najwcześniejszą porażkę, którą zaobserwowałeś. Zostaw sprawę otwartą. Nie jest konieczne obniżanie lub powtarzanie ryzykownego kroku.

[Szukaj otwartych regresji](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [Prześlij regresję](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) · [Sprawdź zgłoszoną poprawkę](Reports.md#sprawdź-zgłoszoną-poprawkę)

| Pole sprawozdania | Dołącz |
| --- | --- |
| Środowisko | Tytuł ID, patch, OS, CPU, GPU, RAM, tryb sterujący i tryb zasilania |
| A i B | Zbuduj identyfikatory, jedną zmianę i każdą niesprawdzoną lukę |
| Kroki | Scena, ustawienia, działania, spodziewane i rzeczywiste zachowanie |
| Materiały potwierdzające | W przypadku błędu funkcjonalnego należy opisać pierwszą widoczną zmianę. W przypadku wskaźnika referencyjnego należy podać powtórzenia, jednostki, czas trwania pobierania próbek i zakres procesu. |

Usuwanie prywatnych ścieżek i nazw kont. Nigdy nie załączaj zawartości gry, oprogramowania firmowego, kluczy, zapisów lub wysypisk pamięci.

[Pomiary rejestrowane](Performance.md) · [Historia testów](../CHANGELOG.md) · [Pomoc](../SUPPORT.md)

---

<sub>[↑ Wróć do testów](README.md#testy) · [Wszystkie poradniki](README.md) · [Uzyskaj pomoc](../SUPPORT.md#rozwiązania-według-objawów)</sub>
