# Historia testów

[<kbd><img src="../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../CHANGELOG.md) [<kbd><img src="../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../ru/CHANGELOG.md) [<kbd><img src="../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../de/CHANGELOG.md) [<kbd><img src="../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../fr/CHANGELOG.md) [<kbd><img src="../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../es/CHANGELOG.md) [<kbd><img src="../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../it/CHANGELOG.md) **[<kbd><img src="../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](CHANGELOG.md)** [<kbd><img src="../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../ja/CHANGELOG.md)

<sub>[<picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](README.md#pierwsze-kroki) › [Wszystkie poradniki](docs/README.md) › [📊 Testy](docs/README.md#testy)</sub>

[Obecna zgodność](README.md#zgodność) · [Przed przełączeniem wersji](docs/Installation.md#aktualizacje) · [Co oznacza każda weryfikacja](docs/Editions.md#jak-interpretować-wyniki)

[Nierozwiązane regresje](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [Dodaj informacje do zgłoszenia](docs/Reports.md#skopiuj-komentarz-uzupełniający) · [Jak zweryfikować ostatnie zmiany](docs/Feedback.md#najnowsze-ulepszenia-do-sprawdzenia) · [Co jeszcze wymaga badań](docs/Feedback.md#znane-ograniczenia-i-obszary-wymagające-testów)

## Wyniki testów

29 grudnia 2026 r. · Launcher dla systemu <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows · Wersja wewnętrzna 0.0.1

| Obszar | Zweryfikowane lokalnie | Pozostałe kontrole |
| --- | --- | --- |
| [Uruchom grę](docs/Editions.md#testy-uruchamiania-gry) | We wszystkich 30 próbach uruchomienia obejmujących cztery wydania gra dotarła do klatki 489, po czym nastąpił powrót do launchera. W każdej próbie użyto plików odpowiednich dla wersji 1.00 lub 1.02. | Odtwarzalne misje i pełne osiągnięcia dla każdej wersji |
| [Wybór archiwum](docs/Installation.md#3-importuj-grę) | Te same 40 przykładów metadanych dało spójne wyniki w folderach, ZIP, <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z i <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Do 44 archiwów <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows należały ścieżki cyrylicy i Japonii. | Inne metody kompresji i narzędzia archiwalne |
| [Aktualizacje gier](docs/Installation.md#3-importuj-grę) | Zainstalowano japońską grę bazową ZIP, <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z i single- volume <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5. Zastosował pasującą aktualizację 1.02 w tym samym formacie. Zweryfikowano instalację po każdym ponownym uruchomieniu. | Instalacja z innych edycji i samodzielne pliki PKG |
| [Pierwsze uruchomienie po aktualizacji](docs/Editions.md#testy-uruchamiania-gry) | W oddzielnym teście ZIP zainstalowana Launcher przygotowała Shaders, przepuściła 1.02 z zaktualizowanych plików i nagrała jedną sesję po powrocie. | Kompletna misja po modernizacji |
| [Profile](docs/Profiles.md#wznów-konfigurację-profilu) | Po zmianie profilu zablokowano wcześniej zlecone operacje resetowania, usuwania i zmiany wydania. Po ponownym uruchomieniu wznowiono przerwaną konfigurację. | Szersze testy migracji ze starszymi profilami |
| [Gotowe zestawy ustawień kolorów](docs/PLAYER.md#gotowe-zestawy-ustawień-kolorów) | Sprawdzone cofnięcie, Anuluj, Reset i ponowne użycie slotów po ponownym uruchomieniu. Symulowane nieodebrane odpowiedzi i sprzeczne edycje. | Więcej profili importowanych ze starszych wersji |
| [Interfejs](docs/PLAYER.md) | Dwanaście ekranów w ośmiu językach i pięć rozmiarów okien. Wszystkie 120 kontroli QR w Information pasowały do ich miejsc docelowych. | Dodatkowe wyświetlacze, kontrolery fizyczne i przegląd języka |
| [Wyszukiwanie w poradniku](docs/PLAYER.md#wyszukiwanie-w-poradniku-launchera) | Wyszukany dla wszystkich 113 pozycji w ośmiu językach w dwóch rozmiarach okien. Po wyczyszczeniu wyszukiwania sprawdzono widoczny nagłówek, skróty klawiszowe i otwarte tematy. | Więcej metod wprowadzania danych i czytników ekranów |
| [Tablica wspierających](docs/Projects.md#tablica-wspierających) | Sprawdziła listę publiczną i przetestowała wyszukiwanie, przewijanie i ponownie łączy się z symulowanymi wpisami. | Przyszłe zmiany na żywo listy zwolenników |
| [Kontrola wersji](docs/Installation.md#aktualizacje) | Po symulowanej utraconej odpowiedzi, następna prośba została zakończona, a launcher zgłosiła status lokalnej wersji. Symulowaliśmy zdalne odpowiedzi. Ta wersja nie ma źródła aktualizacji. | Sprawdzanie aktualizacji end- to- end z rzeczywistym wydaniem |
| [Zasoby](docs/Performance.md#zużycie-zasobów-przez-launcher) | W porównaniu z CPU i pamięci prywatnej na tym samym PC i powtórzył test zminimalizować i przywrócić. | 8 GB PC i dłuższe sesje |

W 30 kontrolach startowych wykorzystano przygotowane lokalne pliki i oddzielne profile testowe. Kontrole przywozowe posłużyły za osobną kopię japońskiego wydania i wcześniej zweryfikowanych komponentów systemu. ZIP i <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 zapisywały pliki bez kompresji. Archiwa <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z używały kompresji. Repozytorium zawiera tylko dokumentację i zasoby projektu.

- **Kontrole oprogramowania** · Launcher ponownie sprawdza wybrany plik przed instalacją. [Weryfikacja oprogramowania systemu](docs/Installation.md#4-skonfiguruj-oprogramowanie-systemowe) wymaga niezmodyfikowanego oficjalnego <picture><img src="../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony PUP. Celem jest 3.74 lub później. Ta wersja akceptuje tylko 3.74.
- Wydajność <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon · Wtyczka w retestach wykazała mieszane wyniki. Oddzielny test Misji 7 uśrednił 15.53 FPS w czasie dwóch ostatnich przebiegów. Żaden nie przeżył 60 FPS. · [Powtórne testy przy zasilaniu sieciowym](docs/Performance.md#powtórne-testy-przy-zasilaniu-sieciowym) · [odrębny test misji 7](docs/Performance.md#powtarzalność-wyników-w-misji-7)

Prywatna wersja rozwojowa · <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 · Migawka z 15 grudnia 2026

| Obszar | Zaobserwowane w wersji testowej | Co pozostaje otwarte |
| --- | --- | --- |
| Kampania | Operacja 1 przebiegła na PCSB00232 z aktualizacją 1.02. Oddzielny test <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon pobrano dziesięć wejść misji. · [Badanie Radeon](docs/Performance.md#testy-kampanii-na-karcie-radeon) | Zakończenie pełnej kampanii |
| Wydania | Zweryfikowano pliki pakietów używane przez wszystkie osiem edycji i kombinacji wersji | Pełne osiągnięcia w poszczególnych regionach |
| Sterowanie | Klawiatura i mysz w misji, wykrywanie <picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense | Wibracje fizyczne, wejście ruchu i pełne odtwarzanie kontrolera |
| Ustawienia | Poziom głośności, pole widzenia i tryb wyświetlania utrzymywał się między grą a launcherem po ponownym uruchomieniu | Pokrycie większej liczby wyświetlaczy i komputerów |
| Nakładka | Potwierdzono, że w launcherze pojawiła się zmiana wiązania in- game | Pozostałe sterowniki fizyczne i układy niestandardowe |
| Wydajność | Przełączane między pięcioma widokami monitora i wyłącznikiem | Wydajność w różnych komputerach |
| Trofea lokalne | Zdobył brązowe trofeum i potwierdził go po ponownym uruchomieniu | Każdy stan trofeum |
| Dźwięk | Niezależne nieme sprawdzanie głosów, efektów i muzyki menu | Słuchanie jakości w całej grze |

[Porównaj pomiary](docs/Comparison.md) · [Jak odczytywać kontrole pakietów](docs/Editions.md#jak-czytać-tabelę)

## 2026-12-29

- Ustawienie gry wyróżnia brakującą grę, brakujące oprogramowanie systemowe, przygotowanie cieni i grę gotową do rozpoczęcia. Niekompletna instalacja oprogramowania firmowego nie liczy się jako gotowa. · [Konfiguracja gry](docs/Installation.md)
- [Wybór pliku](docs/Installation.md#3-importuj-grę) sprawdza teraz każdą grę podstawową i aktualizuje w archiwum przed zaakceptowaniem wyboru. Back and Next stay available after an interrupted step in the setup wizard.
- Profil i archiwa odzyskiwania utrzymuje niedokończone ustawienia oddzielone od ukończonych profili. Odświeżanie aktywnego gracza unieważnia poprzednie potwierdzenie dla innego gracza. Istniejący wywóz jest chroniony przed przypadkową wymianą. · [Odzyskiwanie profilu i archiwum](docs/Profiles.md)
- Ekran wewnętrzny utrzymuje tablicę wsparcia i notkę multiplayera widoczną po otwarciu menu konta. Nieudany odświeżanie ma swoją własną wiadomość, oddzielną od pustej listy. · [Ekran główny](docs/Projects.md#tablica-wspierających)
- Menu aktualizuje wskaźnik postępu rzadziej podczas muted. Jeśli załadunek zawiedzie po okresie ciszy, ponowne próby teraz zachowuje swoje miejsce na torze. Kiedy szukasz dotyku, tylko pierwszy palec kontroluje podgląd. Anulowanie przeciągania utrzymuje swoją pierwotną pozycję. · [Muzyka w menu](docs/PLAYER.md#muzyka-w-menu)
- [Ustawienia](docs/PLAYER.md#zapis-anulowanie-i-reset) czekaj na oczekujące zapisanie lub anulowanie zanim będziesz mógł dokonać więcej zmian. Przełączanie języków po powrocie do menu teraz oszczędza swój wybór.
- Wyświetla teraz pozwala cofnąć nazwę bez utraty poprzedniej zmiany koloru. Anulowanie na frees wyjścia szczeliny używane tylko przez niezapisane presety. · [Ekran](docs/PLAYER.md#gotowe-zestawy-ustawień-kolorów)
- Niestandardowe nazwy pozostają takie, jakie wprowadziłeś, gdy zmieniasz języki, nawet jeśli pseudonim lub ustawiona nazwa pasuje do komendy menu. · [Nazwy własne](docs/Profiles.md#wznów-konfigurację-profilu)
- Układy HUD sprawdzają teraz czy zapisany preset nie traci potwierdzenia zapisu. Test wibracyjny blokuje także duplikaty kliknięć, czekając na odpowiedź. · [Układ HUD](docs/PLAYER.md#edytor-hud)
- [Informacje](docs/Projects.md#programista) obejmują profil dewelopera, [narzędzia AI i ich role](docs/AI.md#narzędzia-i-podział-zadań), opcje wsparcia i aktualne ograniczenia funkcji we wszystkich ośmiu językach launchera. [Wyniki wyszukiwania](docs/PLAYER.md#wyszukiwanie-w-poradniku-launchera) utrzymują teraz zaznaczony nagłówek widoczny, gdy ładuje się długie licencje. Notatki do wersji zachowują oryginalne brzmienie.
- Ta wersja obsługiwała tylko lokalną grę. Zobacz [aktualny plan multiplayera](docs/ROADMAP.md#tryb-wieloosobowy).

## 2026-12-15

### Powtarzalne porównania

- Test z ekranem tytułowym z dwoma oknami na stan i oddzielnym odbiorem launchera. Patrz [przewodnik porównawczy](docs/Comparison.md), aby powtórzyć kontrole. · [Test ekranu tytułowego](docs/Performance.md#obciążenie-związane-z-nakładką) · [kontrola przekazania przez launcher](docs/Performance.md#pomiary-wydajności-launchera)

### Pomiary wydajności launchera i nakładki

- Launcher ładuje cztery obrazy pomocy na żądanie. Desktop i kompaktowe kontrole zawierały tekst licencji, nawigację i startup.
- [Przed i po pomiarach](docs/Performance.md#obciążenie-związane-z-nakładką) obejmuje CPU i pamięć rezydenta na ekranie tytułu. Punkt odniesienia dla sceny dalej na tej stronie użył innej wersji.

### Obsługa nakładki i profili

- Launcher odzwierciedlała zmianę wiązania nakładanego w grze.
- Klawiatura i kontroler podpowiedzi odzwierciedlają zapisany skrót. Domyślny poziom głośności master wynosi teraz 100% dla nowych ustawień. Istniejące wyraźne wybory wolumenu są zachowane.
- Kompaktowy test launchera obejmuje przechwytywanie i przywracanie skrótów, wyświetlanie trofeów i nawigację. Testy wejściowe oprogramowania sprawdzały 26 gniazd i wyzwalaczy sterownika. Nie mierzą wibracji fizycznych ani czujników ruchu.
- Wszystkie sześć wersji runtime pasowało do ich zapakowanych odpowiedników. Te kontrole nie rozszerzają zakresu misji na inne wydania.

## 2026-12-14

- Integralność pakietu - sześć wykonań <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows pasowało do odpowiadających im wyjść wersji. Cztery dedykowane obiekty wykonawcze obejmują 1.00. Dwa programy wykonawcze obejmują 1.02 dla wszystkich czterech edycji, jeden dla <picture><img src="../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US i jeden udostępniony przez pozostałe trzy.
- **Operacja 1** - testowane PCSB00232 1.02 z izolowanym profilem. Sprawdzone klawiatury i myszki, skrót nakładki i zmiany wyświetlania.
- **Utrzymywanie profilu** - sprawdzone pole widzenia, głośność i tryb wyświetlania w launcherze i grze po ponownym uruchomieniu.
- **Dźwięk** - przechwytywane wyjście audio <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows podczas mutowania dialogu, efektów i muzyki menu oddzielnie. Subjektywna jakość słuchania pozostaje nieoceniana.
- **Monitoring** - sprawdzone FPS, Szczegółowe, Klatka schodowa, System, Kompaktowy i Wyłączony. Zweryfikowano, że podpowiedź skrótu została wyczyszczona, podczas gdy monitor pozostawał widoczny.
- **Trofea** - potwierdziły, że brązowe trofeum zdobyte podczas gry offline pozostało po ponownym uruchomieniu.
- **Praktyka** - 14 skomponowanych sesji dostarczyło dowodów na siedem z ośmiu sprawdzonych efektów. Nie potwierdzono działania ochronnego.

Ten dziennik rejestruje zmiany w wersjach wewnętrznych. Żadna wersja publiczna nie jest jeszcze dostępna.
