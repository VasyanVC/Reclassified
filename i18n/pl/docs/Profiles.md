# Profile, zapisy gry i trofea

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Profiles.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Profiles.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Profiles.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Profiles.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Profiles.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Profiles.md) **[<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](Profiles.md)** [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Profiles.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#pierwsze-kroki) › [Wszystkie poradniki](README.md) › [🎛️ Ustawienia gracza](README.md#ustawienia-gracza)</sub>

<sub>Te kroki obejmują transfery profilu <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows. [Przyszłe plany platform](ROADMAP.md#kolejność-prac-nad-wersjami-na-poszczególne-platformy) nie oznaczają, że oszczędza będzie transfer między platformami.</sub>

> [!WARNING]
> **Brakuje postępów?** Sprawdź wybranego gracza i tytuł ID przed resetowaniem, usunięciem lub importowaniem czegokolwiek. Trzymaj swój ostatni pracujący zapas osobno. Nigdy nie nadpisz, żeby odtworzyć pluskwę.

[Wznów konfigurację](#wznów-konfigurację-profilu) · [Wersje przełączników](Installation.md#aktualizacje) · [Przenoszenie profilu na inny komputer](#przenoszenie-profilu-na-inny-komputer) · [Sprawdź transfer](#sprawdź-czy-przeniesienie-profilu-się-powiodło) · [Porównaj opcje resetowania](#przed-zresetowaniem-profilu) · [Zgłoś brak postępów](#brak-zapisanych-postępów)

[Trening offline](#trening-offline-i-lokalne-wyniki) · [Trofea lokalne](#trofea-lokalne) · [Statystyki](PLAYER.md#dlaczego-brakuje-niektórych-statystyk)

## Wznów konfigurację profilu

Podczas pierwszego uruchomienia, wprowadź pseudonim i wybierz Dalej. Po tym jak launcher zapisuje nazwę, może wznowić konfigurację z ostatniego zapisanego kroku. Przed kontynuowaniem należy sprawdzić, który profil jest aktywny. · [pierwsze uruchomienie](Installation.md#pierwsze-uruchomienie)

**Widzieć nazwę profilu?** Starszy gracz mógł zapisać postęp bez pseudonimu. Launcher pokazuje istniejący online ID, jeśli jeden jest dostępny. W przeciwnym razie wyświetla profil w wybranym języku. Zmiana języka lub portretu pozostawia zapisaną nazwę w spokoju. Przed wybraniem pseudonimu należy sprawdzić czas gry i trofea.

| Sytuacja | Co zrobić |
| --- | --- |
| Tworzenie pierwszego gracza | Zakończ kroki dla tego profilu. Nie ma poprzedniego gracza do powrotu. |
| Tworzenie innego gracza | Wpisywanie tylko nazwy nie tworzy profilu. Wybierz obok, aby go zapisać. Aby opuścić konfigurację, wybierz Anuluj. Kontynuuj zabiera cię z powrotem do ustawienia. Po dwóch sekundach, Stop staje się dostępny. To odrzuca niedokończony profil. Sprawdź, który gracz jest aktywny po powrocie. |
| Powrót do HUD z konfiguracji gry | Najpierw zamknij listę języków lub bazę danych. Gdy krok jest gotowy, wybierz opcję Powrót, aby powrócić do HUD. Jeśli zmiana jest nadal zapisywana, czekać na wynik przed powrotem. |
| Nie jesteś pewien, czy import został zakończony | Sprawdź wybranego gracza i listę profili przed ponownym importem. Importowanie tego samego ZIP dwa razy może utworzyć drugą kopię. |
| Launcher nie mogła potwierdzić wyboru pliku | Trzymaj się tego samego kroku. Sprawdź [wydanie, język i status](Installation.md#5-sprawdź-pliki-i-rozpocznij-grę) po ustawieniu odświeża. Jeśli brakuje plików, ponownie podłącz dysk lub wybierz je ponownie. Jeśli odpowiednie ustawienia już tam są, kontynuuj. |
| Ustawienie nie zapisało | Zaznacz wybrany profil, spróbuj zapisać ponownie i zweryfikuj wartość po ponownym otwarciu launchera. Jeśli błąd powróci, zgłoś go bez dołączania profilu. · [Zgłoś to.](../SUPPORT.md#rozwiązania-według-objawów) |
| Moja ksywka nie uratowała | Zachowaj obecny profil. Jeśli edytor pokaże błąd, należy sprawdzić wybrany odtwarzacz i nazwę wyświetlaną po ponownym otwarciu launchera. Jeśli inne zmiany profilu również nie powiodą się, sprawdź, czy wewnętrzna instalacja zawiera interpreter <picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python i skrypty wsparcia. Nie resetuj profilu, aby naprawić nieudaną zmianę nazwy. · [instalacja wewnętrzna](Installation.md#pierwsze-uruchomienie) |

## Jakich plików potrzebuję?

| Pozycja | Jak go przenieść | Czego się spodziewać? |
| --- | --- | --- |
| Lokalny gracz | Eksportuj wybrany profil jako prywatny ZIP | Eksport może obejmować oszczędności, ustawienia, presety HUD, czas gry, statystyki i trofea lokalne. |
| Gra i opcjonalna aktualizacja | Przygotuj wydanie oddzielnie · [Twoje wydanie](Setup.md) | Dopasuj tytuł ID i wersję użytą na oryginalnym PC. Gra ZIP i profil ZIP mają różne cele. |
| Oprogramowanie systemowe <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita | Użyj konfiguracji gry na miejscu docelowym · [Konfiguracja gry](Installation.md#4-skonfiguruj-oprogramowanie-systemowe) | Profil nie zawiera instalatora oprogramowania firmowego. |
| Przygotowanie graficzne | Sprawdź gotowość shadera na miejscu PC | Zmieniony sterownik graficzny lub edycja może wymagać odświeżania pamięci podręcznej. |

<details><summary>💾 Czy importowanie profilu będzie kontynuowane w momencie, w którym go wyeksportowałem?</summary>

Profil ZIP to kopia zapasowa zapisanych danych. To nie przechwytuje gry biegania. Porównaj ostatni zapisany punkt kontrolny z punktem kontrolnym docelowym PC. Ostatnia scena, którą widziałeś, mogła być później.

| Co pamiętasz? | Co porównać |
| --- | --- |
| Scena, którą osiągnąłeś | Ostatni punkt kontrolny został zapisany. |
| Powiadomienie o trofeum | Wpis na lokalnej liście trofeów tego samego gracza · [Lokalna lista trofeów](#trofea-lokalne) |
| Zmiana HUD | Zapisane ustawienia dla tego samego trybu i sceny |

Jeśli brakuje wcześniej zapisanego punktu kontrolnego, przed kontynuowaniem należy [chronić oryginalny profil](#brak-zapisanych-postępów). Nie należy powtarzać misji, aby udowodnić stratę.

</details>

## Przenoszenie profilu na inny komputer

**To, co testowaliśmy.** Na jednym PC, launcher eksportował profil testowy, odmówił nadpisania ZIP, zaimportował go jako oddzielnego gracza i utrzymał ten gracz wybrany po ponownym uruchomieniu. Podczas przechodzenia do innego PC, porównać swoje oszczędności i trofea przed usunięciem oryginalnego profilu. · [porównuj swoje oszczędności i trofea](#sprawdź-czy-przeniesienie-profilu-się-powiodło)

### Na komputerze źródłowym

1. Zakończ bieżącą sesję i wróć do launchera. Potwierdź wybrany gracz, tytuł ID i wersję gry.
2. Zauważcie jeden zapis, który możecie rozpoznać, jeden preset HUD i zdobyte liczby trofeów.
3. Eksportuj aktywny profil do nowego ZIP. Launcher sugeruje skróconą nazwę pliku. Jeśli nazwa pliku jest już w użyciu, wybierz inny. Wywóz każdego gracza jest oddzielony. Należy przechowywać jedną kopię z dala od biblioteki docelowej.
4. Potraktuj archiwum jako dane osobowe. Jest niekodowany i może zawierać nazwę gracza. Przenieś to prywatnie. Nie wysyłaj go do <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Issues, Dyskusji lub Działań.

### Na komputerze docelowym

1. Potwierdź wymagania [<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](Installation.md#wymagania). Przygotuj pasujące wydanie gry, patch, jeśli używane i oprogramowanie systemowe. Jeśli cel ma już postęp, najpierw wykonać kopię zapasową tych profili.
2. Sprawdź przeniesiony ZIP, jeśli masz oryginał. Importuj swój niezmodyfikowany profil ZIP poprzez sterowanie profilem. Konfiguracja gry obsługuje pakiety gier oddzielnie. · [Sprawdź przesyłany ZIP](#sprawdź-archiwum-zip-przed-importem)
3. Sprawdź, czy importowany profil jest zaznaczony. Potwierdź wydanie przed naciśnięciem Odtwarzaj i ukończ wszelkie oczekujące przygotowania.

**Numer po nazwie jest normalny.** Import tworzyć oddzielny gracz. Na przykład, starszy profil bez zapisanego pseudonimu jest wymieniony jako Domyślny w archiwum i może pojawić się jako Domyślny (2) po imporcie. Twój oryginalny profil zachowuje swoją nazwę i postęp. · `Default`

### Sprawdź archiwum ZIP przed importem

<details>
<summary>Czy plik zmienił się pomiędzy komputerami? Porównaj te dwie kopie bez ich otwierania.</summary>

Porównaj pierwotny wywóz z kopią, którą przeniosłeś. Dwa oddzielne eksport może się różnić, nawet jeśli gracz nie dokonał postępu.

1. Na oryginalnym PC otwórz <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell w folderze zawierającym eksport. Zastąp `Profile.zip` faktyczną nazwą pliku.
2. Uruchom to samo polecenie na docelowym PC w folderze zawierającym przesyłaną kopię.
3. Porównaj wszystkie wyniki prywatnie. Polecenie odczytuje plik bez wyciągania go lub wysyłania gdziekolwiek.

```powershell
(Get-FileHash -LiteralPath '.\Profile.zip' -Algorithm SHA256 -ErrorAction Stop).Hash
```

| Wynik | Następny krok |
| --- | --- |
| Obie wartości pasują | Zawartość pliku pasuje. Potwierdź wybór odpowiedniego eksportu gracza, a następnie zweryfikuj zaimportowany postęp. · [weryfikują postęp przywozu](#sprawdź-czy-przeniesienie-profilu-się-powiodło) |
| Wartości różnią się | Zatrzymaj przed importem. Zatrzymaj oryginał i skopiuj go ponownie pod nową nazwą. Porównaj nową kopię z oryginałem. |
| Brak rezultatu lub błędu | Sprawdź nazwę pliku i folder i czekaj na zakończenie transferu. Brak wyniku nie mówi nic o integralności pliku. |

Mecz nie może powiedzieć, czy oryginalny eksport był kompletny, czy pochodzi z zaufanego źródła. Jeśli launcher odrzuca pasującą kopię, sprawdź wymagania archiwum. W raporcie, akcje tylko dopasowane, zróżnicowane lub nie sprawdzone. Zachowaj ZIP, nazwy plików, ścieżki i hashy w tajemnicy. · [sprawdzić wymagania archiwum](#jeśli-archiwum-zostanie-odrzucone)

</details>

## Sprawdź, czy przeniesienie profilu się powiodło

Używać oryginalnego PC jako referencji. Trzymać go w nienaruszonym stanie do czasu, aż wszystkie odpowiednie kontrole przejdą.

| Sprawdź | Porównaj | Jeśli coś się różni |
| --- | --- | --- |
| Tożsamość | Aktywny gracz i tytuł ID | Wybierz oczekiwany profil przed zmianą plików. |
| Postępy | Znany punkt zapisu lub kontroli | Zatrzymaj przed utworzeniem zamiennika. Sprawdź oryginalną edycję i wersję. |
| Układ | Twój zapisany preset HUD w tym samym trybie | Porównaj ten sam tryb i scenę w edytorze HUD. · [Edytor HUD](PLAYER.md#edytor-hud) |
| Trofea | Zasłużona liczba i jeden znany wpis | Sprawdź filtry klasy i stanu. Lokalne rekordy należą do wybranego gracza. |
| Ustawienia | Objętość, tryb wyświetlania i jedno połączenie wejściowe | Sprawdź wybrane urządzenie i czy zmiana została zapisana. |

### Jeśli archiwum zostanie odrzucone

W manifeście zapisuje się format wersji, tytuł ID, nazwę profilu, rozmiary i hashy <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. Importer sprawdza wymagane pliki i odrzuca duplikaty lub nieoczekiwane wpisy. Sumy kontrolne nie mogą ustalić, kto stworzył archiwum.

Odrzucony egzemplarz należy przechowywać oddzielnie. [Porównaj go z oryginałem ZIP](#sprawdź-archiwum-zip-przed-importem) przed ponownym wywozem. Jeśli zarówno kopie dopasować i oryginalny gracz nadal ma oczekiwany postęp, dokonać nowego eksportu pod inną nazwą. Pozostawić manifest nietknięty. Zapis pierwszego błędu we własnych słowach, jeśli porażka utrzymuje się.

## Przed zresetowaniem profilu

| Działanie | Zakres | Co robić najpierw? |
| --- | --- | --- |
| Przywróć ustawienia | Wybrany panel ustawień | Użyj tego do grafiki, zmian audio lub wejściowych. Zapisz bieżącą wartość. |
| Resetuj postęp | Oszczędności, trofea lokalne, czas zabawy, liczniki i migawki modyfikatorów | Najpierw eksportuj aktywnego gracza. Preferencje Launcher i układy HUD pozostają osobne. |
| Usuń profil | Cały wybrany lokalny gracz | Weryfikacja niezależnej kopii zapasowej. Launcher wymaga kolejnego profilu przed usunięciem ostatniego. |

Wcześniejszy eksport to oddzielne pliki. Reset postępu nie będzie ich aktualizował.

## Brak zapisanych postępów

**Wstrzymaj się przed następnym napisaniem.** Jeśli gra nadal oszczędza, pozwól jej skończyć. Oryginalny PC i wcześniejszy wywóz pozostają nienaruszone. Pomiń każdy czek, który może zastąpić dane.

| Co wygląda źle? | Zaznacz bez zapisu nowego zapisu |
| --- | --- |
| Punkt kontrolny wygląda na starszy. | Porównaj wybrany gracz, tytuł ID i wersję gry z ostatnią sesją. Unikaj rozpoczynania nowej gry w tym miejscu. |
| Przeniesienie zatrzymane | Odrzucone ZIP należy przechowywać w niezmienionej postaci. Zauważ, czy awaria nastąpiła przed czy po wybraniu gracza. Przejrzyj listę kontrolną transferu. · [Przegląd listy kontrolnej transferu](#sprawdź-czy-przeniesienie-profilu-się-powiodło) |
| Liczba trofeów jest różna | Wyczyść filtry klasy i stanu. Porównaj całość zdobytych z liczbą widoczną na liście. Sprawdź lokalne trofea. · [Przegląd lokalnych trofeów](#trofea-lokalne) |
| Zmieniony układ HUD | Sprawdź profil, nazwany ustawiony i tryb gry. Jeśli zapis został przerwany, należy ponownie otworzyć edytor i sprawdzić ustawioną nazwę, ulubione i lokalizację panelu przed nadpisaniem czegokolwiek. · [Nazwa preset](PLAYER.md#edytor-hud-ulubione-i-ustawienia-wstępne) |

[Przeszukaj otwarte zgłoszenia](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aprogress+sort%3Aupdated-desc) · [Zgłoś problem z zapisem gry lub profilem](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml)

<details><summary>Przykład raportu, który nie wymaga załączników</summary>

> Po zaimportowaniu profilu na drugim PC, ten sam punkt kontrolny pojawia się na obu maszynach. Oryginalny pokazuje 12 zdobytych trofeów, a importowany gracz pokazuje 9 z obu filtrów oczyszczone. Zatrzymałem się przed rozpoczęciem kolejnej sesji. Oryginalny eksport jest nietknięty.

Wpisz tylko to, co już zaobserwowałeś. Raport nie może przywrócić zapisu.

</details>

Pusty znacznik czasu może oznaczać, że nie zarejestrowano czasu. Starsze oszczędności mogą poprzedzić licznik. [Przeczytaj o brakujących statystykach](PLAYER.md#dlaczego-brakuje-niektórych-statystyk) przed stwierdzeniem, że rekord zniknął.

W celu uzyskania odpowiedzi należy stosować [Q&A](https://github.com/VasyanVC/Reclassified/discussions/categories/q-a), jeśli jest dostępny.

Włączyć wersję launchera, tytuł ID, wersję gry, ostatni udany krok i rodzaj rekordu dotknięty. Pozostaw nazwy graczy, prywatne ścieżki, eksport, oszczędności, klucze i kompletne dzienniki.

[Wytyczne Wspólnoty](Community.md) · [Poradnik zgłaszania problemów](Reports.md) · [Wróć do README](../README.md#pierwsze-kroki)

## Znajdź pliki w bazie danych

Otwórz konfigurację gry → Baza danych do zlokalizowania plików dla zainstalowanej edycji. Wybierz Pokaż plik lub Otwórz dla folderu.

W małym oknie przyciski edycyjne i sekcje łączą każde przewijanie poziomo. Użyj pasków przewijania lub naciśnij Tab i Shift + Tab, aby przejść między kontrolami. Podświetlona sekcja jest zgodna z folderem lub plikiem.

## Postępy i trofea

### Trening offline i lokalne wyniki

**Praktyka wymaga aktualizacji gry 1.02.** W Cheats, włączyć co najmniej jeden modyfikator walki i wybierz Play. Praktyka wykorzystuje tymczasowe zapisywanie i oddzielne rekordy trofeum. Wyłącz każdy modyfikator walki przed powrotem do normalnej gry. Samo pomijanie cięć pozostawia normalną grę aktywną.

Bezpośrednie edycje do poziomu, dostęp do misji, gwiazdy, wyniki, czasy lub trofea utrzymują się w wybranym profilu. Eksportuj swój profil przed edycją rekordów. Miejscowe trofeum odzwierciedla obecny profil i nie stwierdza, że playthrough nie został zmodyfikowany.

### Trofea lokalne

Karta trofeum 3 / 5 potrzebuje jeszcze dwóch kroków. Sprawdź zamek, aby sprawdzić, czy został zarobiony. Platyna śledzi pozostałe 33 trofea. Strzałka pod zablokowanym trofeum otwiera swój przewodnik.

Launcher czyta katalog trofeum dla edycji pokazanej w konfiguracji gry. Postęp należy do aktywnego profilu. Jeśli lista wygląda źle, [potwierdzić wydanie i język](Installation.md#5-sprawdź-pliki-i-rozpocznij-grę) i sprawdzić profil przed zgłoszeniem brakującego trofeum.

[<picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege](https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies) · [<picture><img src="../../../docs/marks/trophy.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStationTrofea](https://www.playstationtrophies.org/game/call-of-duty-black-ops-declassified/guide/)

W 34 trofeach <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita znajduje się 18 brązu, 11 srebra, cztery złoto i jedna platyna. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified posiada osobny rekord dla każdego lokalnego gracza. Otwórz Trofea, filtrować według klasy lub zdobyty status, a następnie wybierz wpis dla jego wymagań. Powiadomienie pojawia się w języku interfejsu. Jeśli jest dostępny znacznik czasu, launcher wyświetla go w strefie czasowej <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.

Aby sprawdzić postęp po transferze, przełącz na zaimportowany profil i wyczyść oba filtry. Zaginiona data pozostaje pusta. Ręcznie edytowane rekordy mogą wpływać na listę. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified nie przekazuje tych zapisów <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Network.

## Poradnik dotyczący launchera

<details open><summary><strong>🏆 Czytanie postępów trofeum i porównywanie sesji</strong></summary>

#### Postępy w zdobywaniu trofeów i poradniki

<p>W sekcji „Trofea” znajdziesz 34 trofea. Otwórz licznik, aby wybrać rangę. Filtry stanu pozwalają wyświetlić zablokowane lub zdobyte trofea bez usuwania wpisów.</p>

<p>Karta pokazuje postęp w realizacji celu. Na przykład 3 / 5 oznacza, że pozostały dwa kroki. Kłódka wskazuje, czy trofeum jest już odblokowane. Do zdobycia platyny liczą się pozostałe 33 trofea.</p>

<p>Strzałka pod pucharem otwiera poradnik dotyczący zablokowanego trofeum. Po zdobyciu trofeum strzałka znika. Wybierz „Poradniki”, aby otworzyć pełną listę. Nakładka korzysta z serwisu <a href="https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies"><picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege</a>.</p>

<p><strong>Brakowało nagrody?</strong> Przewiń karty. Hover over the grade counter and select the first row to show all grade. Kliknij filtr statusu aktywnego ponownie, aby go wyczyścić. Zmiana filtra zwraca listę do góry.</p>

#### Gdy wyniki się różnią

<p>Brakuje przypisań lub trofeów? Sprawdź profil, region i układ. Przed importem lub resetem wykonaj kopię zapasową. Reset może zmienić dane potrzebne do ustalenia przyczyny problemu.</p>

<p>Jeśli gra się jąka, powtórz tę samą scenę po przygotowaniu shaders. Zwróć uwagę na rozdzielczość, czapka FPS i kiedy następuje jąkanie. Sprawdź, czy zdarza się to tylko za pierwszym razem, czy za każdym razem. Jeśli jest bezpiecznie, sprawdź, czy problem pojawia się ponownie po ponownym uruchomieniu. W raporcie o błędzie należy podać wersję launchera, tytuł ID, wersję gry, kroki, oczekiwany wynik i to, co się stało. Pozostawić oszczędności, archiwa profili i pliki gier. · <a href="Reports.md#co-należy-uwzględnić">zgłoszenie błędu</a></p>
</details>

<details open><summary><strong>💾 Wywóz, resety i statystyki</strong></summary>

#### Profile, archiwa i resetowanie postępów

<p><strong>Aktywny profil.</strong> Wybierz spośród 27 awatarów. Sprawdź nazwę gracza i portret w launcherze i nakładaj. Wyjście z gry przed zmianą profilu. Sterowanie, obraz, audio, układy HUD, wyniki i oszczędności należą do wybranego profilu. Profile na tym samym PC mogą korzystać ze współtworzonych plików gier.</p>

<p><a href="#wznów-konfigurację-profilu">Wznowić konfigurację</a>. Przy dodawaniu innego profilu, wybierz Dalej, aby zapisać nazwę. Jeśli konfiguracja zostanie przerwana, launcher wznawia się na ostatnim zapisanym etapie. Wybierz Anuluj, a następnie wybierz Kontynuuj wznawianie konfiguracji lub Zatrzymaj się, aby usunąć niedokończony profil. Po zaimportowaniu profilu, sprawdź listę graczy przed ponownym otwarciem tego samego archiwum.</p>

<p><strong>Eksport i import.</strong> Eksport tworzy profil ZIP. Wybierz nową nazwę pliku. Istniejące archiwa pozostają nietknięte. Może zawierać osobiste preferencje, nazwę i postęp. Zachowaj to jako prywatne wsparcie. Zweryfikuj źródło archiwum przed importem i sprawdź, czy Twoje oszczędności i ustawienia są nadal dostępne.</p>

<p><strong>Resetowanie i usuwanie.</strong> Resetowanie postępów dotyczy wyników gry i trofeów. Poszczególne ustawienia przywrócisz w ich menu. Usunięcie profilu obejmuje wszystkie jego dane. Przed usunięciem ostatniego profilu utwórz nowy.</p>

#### Zawartość archiwum profilu

<p><strong>Wybór plików.</strong> Eksport obejmuje pliki przeznaczone do przenoszenia zgodnie z formatem profilu. Mogą to być zapisy gry, lokalne trofea, ustawienia, zestawy ustawień HUD i statystyki. Archiwum profilu nie zawiera biblioteki gier ani instalatora oprogramowania systemowego.</p>

<p><strong>Weryfikacja podczas importu.</strong> Archiwum ZIP zawiera manifest z wersją formatu, identyfikatorem gry, nazwą profilu, rozmiarami plików i sumami kontrolnymi <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a>. Podczas importu sprawdzane są struktura archiwum, obecność wymaganych wpisów i zgodność z manifestem. Powtarzające się i nieoczekiwane wpisy są odrzucane.</p>

<p><strong>Prywatność danych w archiwum.</strong> Sumy kontrolne pozwalają wykryć rozbieżności względem manifestu. Nie potwierdzają tożsamości autora ani nie ukrywają zawartości. Wyeksportowane archiwum ZIP nie jest zaszyfrowane. Przed przeniesieniem profilu sprawdź, kto ma dostęp do miejsca docelowego i jego kopii zapasowych.</p>

#### Skutki zresetowania postępów

<p><strong>Dane objęte zmianą.</strong> Reset wpływa na oszczędności, rekordy trofeum, lokalne migawki oszustwo, czas gry i liczniki walki dla aktywnego profilu. Potwierdź najpierw wybranego gracza.</p>

<p><strong>Zachowane dane.</strong> Resetowanie postępów nie obejmuje konfiguracji launchera ani plików układu HUD. Grafikę, dźwięk i sterowanie możesz przywrócić w odpowiednich panelach ustawień.</p>

<p><strong>Pozostałe dane.</strong> Podczas resetowania wcześniejsze dane mogą trafić do wewnętrznego folderu kopii zapasowych profilu. Resetowanie nie służy do bezpiecznego wymazywania danych z dysku. Wyeksportowane osobno archiwa pozostają w wybranych lokalizacjach.</p>

#### Czas gry i statystyki

<p><strong>Historia uruchomień.</strong> Launcher pokazuje łączny czas gry oraz pierwsze i ostatnie zarejestrowane uruchomienie. Zestawienie może nie obejmować czasu gry na innym urządzeniu lub przed rozpoczęciem pomiarów.</p>

<p><strong>Łączne wyniki.</strong> Statystyki walki obejmują zdarzenia z różnych trybów, m.in. eliminacje, trafienia w głowę, użycie wyposażenia i ruch. Te same zdarzenia mogą być ujęte w zestawieniu szczegółowym i w sumie. Nie dodawaj tych wartości do siebie.</p>

<p><strong>Ograniczenia.</strong> Niektóre wartości pojawiają się dopiero po kolejnych zdarzeniach w grze. Starsze zapisy mogą nie zawierać liczników potrzebnych do odtworzenia pełnej historii. Resetowanie postępów i edycja wyników mogą wpływać na porównania.</p>
</details>

<details open><summary><strong>📅 Daty trofeum i poradniki zewnętrzne</strong></summary>

#### Kolekcja trofeów i stan ich odblokowania

<p>Powiadomienie pokazuje bieżący skrót nakładki po prawej stronie. Użyj go do otwarcia panelu, a następnie wybierz Trofea do przeglądu nagrody.</p>

<p><strong>Kolekcja.</strong> Otwórz sekcję „Trofea” aktywnego profilu. Wyniki możesz filtrować według stanu i rangi trofeum. Jeśli brakuje wpisu, sprawdź najpierw filtry i wybrany profil.</p>

<p><strong>Dane zapisane lokalnie.</strong> Stan odblokowania trofeów i daty ich zdobycia dotyczą bieżącego profilu. Użycie kodów może zmienić listę. Lokalne trofeum nie dowodzi ukończenia gry bez modyfikacji i nie jest synchronizowane z oficjalnym kontem.</p>

<p>W profilu rozwiń sekcję „Trofea” i wybierz „Wszystkie trofea” pod listą rang. Pomarańczowa liczba po prawej to cel. Gdy go osiągniesz, liczba po lewej również zmieni kolor na pomarańczowy.</p>

#### Jak odczytywać daty zdobycia trofeów i czas gry

<p><strong>Kiedy zasłużyłeś na trofeum.</strong> Daty i czasy używają strefy czasowej <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows oraz języka wybranego w launcherze. Jeśli zmienisz strefy czasowe, trofeum zdobyte koło północy może wskazywać inną datę.</p>

<p><strong>Brakujące daty.</strong> Jeśli brakuje znacznika czasu lub jest on nieprawidłowy, pole daty pozostaje puste. Launcher nie wstawia w to miejsce bieżącej daty, daty importu profilu ani daty publikacji poradnika. Trofeum może być oznaczone jako zdobyte mimo braku dokładnej daty.</p>

<p><strong>Czas trwania.</strong> Poniżej minuty licznik pokazuje sekundy, a następnie minuty i sekundy. Od godziny wyświetla godziny i pełne minuty. Kreska oznacza brak prawidłowej wartości. Czas między pierwszym a ostatnim uruchomieniem obejmuje przerwy i nie jest miarą czasu gry.</p>

<p><strong>Korzystanie z poradnika.</strong> Porównaj nazwę trofeum i warunek jego zdobycia z wpisem w launcherze. Jeśli korzystasz z poradnika dla konsoli, ustal, o jaką czynność chodzi, i sprawdź jej aktualne przypisanie w sekcji „Sterowanie”. Niedziałający link nie zmienia lokalnego statusu trofeum.</p>

#### Odnośniki do trofeów i zewnętrzne poradniki

<p><strong>Przewodniki troficzne.</strong> W launcherze rosyjskie linki otwierają <a href="https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies"><picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege</a>. Pozostałe siedem języków otwiera angielski przewodnik na <a href="https://www.playstationtrophies.org/game/call-of-duty-black-ops-declassified/guide/"><picture><img src="../../../docs/marks/trophy.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStationTrofea</a>. Jeśli przewodnik otwiera się na górze, szukaj angielskiej nazwy trofeum. In- game nakładanie linków do <picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege we wszystkich językach.</p>

<p><strong>Zasady zamieszczania odnośników.</strong> Linki podano w celach informacyjnych. <a href="https://github.com/VasyanVC">Autor <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> nie zawarł z tymi witrynami umów promocyjnych, nie pobiera prowizji za polecenia ani nie reprezentuje ich operatorów.</p>

<p><strong>Co zawiera link.</strong> Launcher otwiera adres w domyślnej przeglądarce tylko na Twoje żądanie. Link może wskazywać konkretne osiągnięcie. Nie zawiera pseudonimu, stanu odblokowania, znacznika czasu, zapisów gry ani statystyk gracza. Lokalne przeglądanie trofeów nie wymaga odwiedzania strony z poradnikiem.</p>

<p><strong>Zasady obowiązujące w serwisach zewnętrznych.</strong> Po otwarciu linku przeglądarka łączy się z wybraną witryną. Jej operator określa warunki korzystania ze strony, obsługi żądań i używania plików cookie. Autorzy poradników i inni uprawnieni zachowują prawa do swoich materiałów. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified nie ma wpływu na publikacje, reklamy, dostępność strony ani poprawność porad.</p>
</details>

<details open><summary><strong>🎯 Praktyka, postęp i planowane mody</strong></summary>

#### Kody, trening i zmiany w postępach gry

<p><strong>Rozgrywka.</strong> Na 1.02, włączyć modyfikator walki w Cheats i wybierz Play, aby rozpocząć praktykę z tymczasowym zapisać i oddzielne trofea. Postęp z tej sesji nie przenosi się do głównego zapisu. Samo pomijanie cięć nie rozpoczyna sesji treningowej.</p>

<p><strong>Wyniki.</strong> Poziom, odblokowane misje, gwiazdki, wyniki, czasy i trofea są zapisywane w wybranym profilu. Przed zatwierdzeniem zmian sprawdź, który profil jest aktywny. Do eksperymentów używaj osobnego profilu.</p>

<p><strong>Resetowanie wyniku.</strong> Jeśli poprzednie wartości zapisano przed włączeniem opcji, resetowanie je przywróci. Bez migawki wybrany wynik może wrócić do wartości domyślnej. Przywrócenie migawki może zastąpić nowszy wynik. Najpierw wyeksportuj kopię zapasową.</p>

<p><strong>Trening.</strong> Po włączeniu opcji „Zawsze proponuj trening” propozycja treningu pojawi się przy każdym otwarciu odpowiedniego menu. Wyłączenie tej opcji przywraca zwykłe działanie gry. Aby powtórzyć trening, nie musisz usuwać danych profilu.</p>

#### Jak stosowane są lokalne modyfikatory

<p>W praktyce offline, użyj nakładki do przełączania odchylenia i rozprzestrzeniania się na ogień biodrowy i celowanie w dół widoków.</p>

<p><strong>Operacje.</strong> Opcja „Niezniszczalni sojusznicy” ma chronić sojuszników przed zwykłymi obrażeniami. Jej działanie w walce wymaga jeszcze weryfikacji. Zdarzenia sterowane skryptami mogą usuwać postacie. Opcja „Pomiń filmy” dotyczy dziesięciu filmów w trybie Operacje. Sceny rozgrywane w grze i wyniki misji pozostają widoczne.</p>

<p><strong>Przełączniki.</strong> Launcher zapisuje wartości modyfikatorów rozgrywki w ustawieniach profilu. Przy uruchomieniu środowisko wykonawcze stosuje te ustawienia, by zmienić zachowanie gry. Efekt może zależeć od trybu oraz od tego, czy w danej scenie występuje odpowiednia mechanika.</p>

<p>Powrót do normalnej gry. Zakończ ćwiczenia i wyłącz wszystkie modyfikatory walki, w tym opcję „Niezniszczalni sojusznicy”, zanim ponownie wybierzesz „Graj”. Zmiany wprowadzone bezpośrednio w danych profilu pozostają w mocy. Sprawdź wyniki i w razie potrzeby przywróć poszczególne wpisy lub skorzystaj z wcześniejszego eksportu. Operacje na profilu nie służą do zmiany danych w oficjalnych usługach sieciowych.</p>

#### Modyfikacje i optymalizacja

<p><strong>Obecnie dostępne funkcje.</strong> Ustawienia grafiki, edytor HUD i wbudowane modyfikatory rozgrywki działają niezależnie od planowanego menu modyfikacji. Wybierz profil i otwórz odpowiedni panel ustawień. W tym menu nie można jeszcze instalować dodatków innych twórców.</p>

<p><strong>Na co wpływają ustawienia.</strong> Ustawienia profilu określają sposób przetwarzania klatek i rozmieszczenie elementów HUD w środowisku wykonawczym. Podczas przygotowywania shaderów powstaje lokalna pamięć podręczna. Zmiana współczynnika gamma, skali HUD lub wygładzania krawędzi nie wymaga nadpisania przez launcher dostarczonych plików gry.</p>

<p><strong>Plany autora dotyczące własnych modyfikacji.</strong> Planuję udostępniać swoje mody bezpłatnie, bez wymogu wpłaty. Dodatki mają być przechowywane oddzielnie, a zmiany stosowane przy uruchomieniu, z zachowaniem oryginalnych plików użytkownika. Przed wydaniem opiszę formaty pakietów, sposób włączania dodatków i zgodne wersje gry.</p>

<p>Pomysły dla modów obejmują nowe tryby kampanii i ulepszone cięcia. Ostateczny wybór jest nadal otwarty. Planujemy rozwijać mody wzdłuż portów <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux i <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android. <a href="ROADMAP.md#kolejność-prac-nad-wersjami-na-poszczególne-platformy">Etapy rozwoju</a></p>

<p><strong>Zgodność i postępy w grze.</strong> Wzrost wydajności zależy od sceny, sprzętu i sterownika. Przed eksperymentami wykonaj kopię zapasową profilu. Wyłączenie opcji nie cofa zapisanych wyników, zmian w zapisach gry ani przyznanych trofeów.</p>

<p>Udział w tworzeniu projektu i testach jest dobrowolny. W przypadku moich dodatków nie planuję sprzedaży, płatnej aktywacji, abonamentów ani przywilejów dla darczyńców. Opublikowanie dodatku innego twórcy w imieniu projektu wymaga osobnej zgody autora projektu.</p>
</details>

---

<sub>[↑ Wróć do ustawień gracza](README.md#ustawienia-gracza) · [Wszystkie poradniki](README.md) · [Uzyskaj pomoc](../SUPPORT.md#rozwiązania-według-objawów)</sub>
