# Historia testów

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Wybierz język</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../ru/CHANGELOG.md"><img src="../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../CHANGELOG.md"><img src="../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../de/CHANGELOG.md"><img src="../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../fr/CHANGELOG.md"><img src="../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../es/CHANGELOG.md"><img src="../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../it/CHANGELOG.md"><img src="../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="CHANGELOG.md"><img src="../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../ja/CHANGELOG.md"><img src="../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="README.md#pierwsze-kroki"><picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="docs/README.md">🧭&nbsp;Wszystkie poradniki</a> › <a href="docs/README.md#testy">📊 Testy</a></sub></p>

**Wersja 0.0.2 jest w przygotowaniu. Najnowsza dostępna wersja dla Windows x64 to 0.0.1.**<br>
🛠️ [Kod źródłowy i kompilacja](../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

## 0.0.2 · RecompLauncher · Pliki i etapy kompilacji

- 📂 W wersji 0.0.2 w ustawieniach gry wybierz opcję Folder i wskaż folder nadrzędny jednego wydania. Program odczyta pliki `sce_sys/param.sfo` z podfolderów, aby rozpoznać grę, aktualizację, region i wersje. Do uruchomienia wersji 1.00 wystarczy gra podstawowa.
- 📦 Archiwa ZIP, 7z i RAR mogą być zagnieżdżone na dwóch poziomach. Jeden import obejmuje maksymalnie 16 archiwów, 50 000 wpisów i łącznie 8 GiB danych po rozpakowaniu.
- 🌐 Tryb wieloosobowy nie jest jeszcze dostępny. Jego premierę planujemy na 2027 rok.

W testach lokalnych z parametrami SDK sprawdzono wybór wszystkich czterech regionów, obsługę błędnych danych, rozdzielenie profili i uruchomienie PCSB00232 z aktualizacją 1.02. Nie sprawdzono instalacji z katalogu.

W programie [RecompLauncher](https://recomplauncher.com/sdk) otwórz **Easy Setup** dla Reclassified 0.0.2 i wybierz folder podstawowej wersji gry. Opcjonalnie wskaż oddzielny folder aktualizacji 1.02 dla tego samego regionu oraz oficjalne oprogramowanie systemu PS Vita 3.74 w postaci oryginalnego pliku PUP lub zweryfikowanego folderu systemowego.

Poczekaj na potwierdzenie importu. RecompLauncher importuje wybrane pliki jednorazowo podczas przygotowania. Wybierz **Play**, aby otworzyć Reclassified. Jeśli pominięto oprogramowanie systemowe, dodaj je w Reclassified. Przygotuj shadery i uruchom grę.

Możesz otworzyć Reclassified.exe bezpośrednio bez instalowania programu RecompLauncher. Po uruchomieniu bezpośrednim lub wybraniu **Skip Easy Setup** zaimportuj pliki ręcznie w ustawieniach instalacji gry. W Reclassified nie trzeba wskazywać folderu instalacyjnego programu RecompLauncher.

Po potwierdzeniu importu gra jest zapisana w bibliotece. Do grania nie potrzebujesz już oryginalnej kopii. Możesz usunąć pliki źródłowe lub obraz gry spoza folderu instalacyjnego. Zachowaj kopię zapasową na wypadek ponownej instalacji.

Zachowaj całą instalację Reclassified wraz z danymi. Przy uruchomieniu bezpośrednim dane trafiają do folderu `Data`, a przez [RecompLauncher](https://recomplauncher.com/sdk) do folderu `recompdata`. Profile nie są automatycznie przenoszone między tymi folderami.

Obecność w katalogu [RecompLauncher](https://recomplauncher.com/sdk) nie została jeszcze potwierdzona.

📄 [recomplauncher.json](../../src/recomplauncher.json) · [src/NOTICE.txt](../../src/NOTICE.txt)

## 2026-12-31

**Co nowego · 0.0.1** · [Wydania](https://github.com/VasyanVC/Reclassified/releases)

31 grudnia 2026 r. ukazała się pierwsza wersja <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> dla systemu <a href="https://www.microsoft.com/windows/"><picture><img src="../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 (0.0.1). Utwórz profil z gotowymi ustawieniami ekranu, grafiki, dźwięku, sterowania i interfejsu HUD. Przejrzyj je po kolei lub przejdź od razu do przygotowania gry. Przygotuj pliki i shadery, a następnie graj offline. Launcher obsługuje osiem języków i domyślnie przechowuje profile oraz zapisy gry w folderze Data.

**Wersja 0.0.1** · [Nowości na PC](../../docs/guide/pl.md#czym-wersja-na-pc-różni-się-od-oryginału-na-ps-vita) · [Który ZIP pobrać](../../docs/guide/pl.md#wydania-kod-źródłowy-i-launchery-innych-producentów) · [Sprawdź SHA-256](../../docs/guide/pl.md#certyfikaty-podpisy-cyfrowe-i-weryfikacja-plików)

🛠️ **Szybki start**

- Launcher rozpoznaje region i wersję twojej kopii gry, a następnie automatycznie wybiera odpowiedni, gotowy plik wykonywalny dla systemu <a href="https://www.microsoft.com/windows/"><picture><img src="../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a>. Nie musisz kompilować kodu gry na swoim komputerze.
- Aby automatycznie zainstalować oprogramowanie <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../docs/marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PS Vita</a> 3.74 ze strony <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a>, wybierz opcję pobierania. Możesz też wskazać oryginalny plik PUP lub przygotowany folder systemowy 3.74. Program sprawdza rozmiar i sumę SHA-256 pliku PUP albo trzy wymagane pliki w folderze. Inne wersje nie są jeszcze obsługiwane.
- Aby zaimportować grę i aktualizację razem, wybierz folder zawierający <code>app0</code> i <code>patch0</code>. Oba muszą mieć ten sam identyfikator gry (Title ID). Do wersji 1.00 wystarczy <code>app0</code>. Trening wymaga aktualizacji 1.02.
- Poczekaj na zakończenie importu. Jeśli pojawi się taki komunikat, przygotuj shadery dla swojej karty graficznej, a następnie wybierz „Graj”.

<sub>Wyniki wcześniejszej kompilacji. Testy uruchamiania tej wersji są dokumentowane osobno.</sub>

Na komputerze testowym z systemem Windows sprawdziliśmy rozpakowanie, integralność plików, tworzenie profilu, oba warianty konfiguracji i uruchamianie gry offline. Pozostaje test na komputerze z 8 GB pamięci RAM i świeżą instalacją systemu.

<details>
<summary><picture><img src="../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Powiązane tematy w launcherze</strong></summary>

Otwórz informacje w launcherze i wybierz sekcję lub skorzystaj z poniższych linków, by przeczytać te same tematy tutaj.

- 🖥️ **<a href="../../docs/guide/pl.md#02-zgodność-i-wydajność">02 Zgodność i wydajność</a>** — <a href="../../docs/guide/pl.md#wydajność-i-czas-klatki">Wydajność i czas klatki</a>
- 📦 **<a href="../../docs/guide/pl.md#03-konfiguracja-i-uruchomienie">03 Konfiguracja i uruchomienie</a>** — <a href="../../docs/guide/pl.md#shadery-pamięć-podręczna-i-gotowość-do-uruchomienia-gry">Shadery, pamięć podręczna i gotowość do uruchomienia gry</a>
- 🎮 **<a href="../../docs/guide/pl.md#04-ustawienia-gry-na-pc">04 Ustawienia gry na PC</a>** — <a href="../../docs/guide/pl.md#monitorowanie-i-interpretacja-wskaźników">Monitorowanie i interpretacja wskaźników</a>
- 👤 **<a href="../../docs/guide/pl.md#06-profil-i-postępy">06 Profil i postępy</a>** — <a href="../../docs/guide/pl.md#czas-gry-i-statystyki">Czas gry i statystyki</a>

</details>

[Obecna zgodność](README.md#zgodność) · [Przed zmianą wersji](docs/Installation.md#aktualizacje) · [Co oznacza każda weryfikacja](docs/Editions.md#jak-interpretować-wyniki)

[Nierozwiązane regresje](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [Dodaj informacje do zgłoszenia](docs/Reports.md#skopiuj-komentarz-uzupełniający) · [Jak zweryfikować ostatnie zmiany](docs/Feedback.md#najnowsze-ulepszenia-do-sprawdzenia) · [Co jeszcze wymaga testów](docs/Feedback.md#znane-ograniczenia-i-obszary-wymagające-testów)

## Wyniki testów

> **Potwierdzone przez twórcę** · Twórca ukończył wszystkie misje i przeszedł je ponownie. Nie napotkał błędów uniemożliwiających dalszą grę. Wibracje działały na kontrolerach przetestowanych przez twórcę. Gra działała na wszystkich konfiguracjach sprzętowych sprawdzonych przez twórcę. Testy rozgrywki przeprowadzone przez twórcę i pomiary wydajności wykonano osobno.

[Wibracje](docs/ROADMAP.md#5-sprawdź-wibracje-na-fizycznym-kontrolerze) · [Ponowne przejścia każdej edycji](docs/ROADMAP.md#6-przejdź-grę-od-początku-do-końca-w-każdej-wersji-regionalnej)

**Wyniki w dniu testu** · 29 grudnia 2026 r. · Launcher dla systemu <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows · Wersja wewnętrzna 0.0.1

| Obszar | Sprawdzono lokalnie | Co jeszcze trzeba sprawdzić |
| --- | --- | --- |
| [Uruchamianie gry](docs/Editions.md#testy-uruchamiania-gry) | We wszystkich 30 próbach uruchomienia obejmujących cztery wydania gra dotarła do klatki 489, po czym nastąpił powrót do launchera. W każdej próbie użyto plików odpowiednich dla wersji 1.00 lub 1.02. | Dostępność misji i możliwość ukończenia całej gry w każdej wersji |
| [Wybór archiwum](docs/Installation.md#3-importuj-grę) | Te same 40 zestawów metadanych dało spójne wyniki w folderach i archiwach ZIP, <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z oraz <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Wśród 44 prób wyboru archiwum w systemie <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows były też ścieżki z cyrylicą i znakami japońskimi. | Inne metody kompresji i narzędzia do obsługi archiwów |
| [Aktualizacje gry](docs/Installation.md#3-importuj-grę) | Zainstalowano japońskie wydanie podstawowe z archiwów ZIP, <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z i jednoczęściowego <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5. Za każdym razem zastosowano odpowiednią aktualizację 1.02 w tym samym formacie i sprawdzono instalację po ponownym uruchomieniu. | Instalacja pozostałych wydań i instalacja z samodzielnych plików PKG |
| [Pierwsze uruchomienie po aktualizacji](docs/Editions.md#testy-uruchamiania-gry) | W osobnym teście archiwum ZIP zainstalowany launcher przygotował shadery, uruchomił wersję 1.02 ze zaktualizowanych plików i odnotował jedną sesję po powrocie z gry. | Ukończenie całej misji po aktualizacji |
| [Profile](docs/Profiles.md#wznów-konfigurację-profilu) | Po zmianie profilu zablokowano wcześniej zlecone operacje resetowania, usuwania i zmiany wydania. Po ponownym uruchomieniu wznowiono przerwaną konfigurację. | Szersze testy migracji ze starszymi profilami |
| [Zestawy ustawień kolorów](docs/PLAYER.md#zestawy-ustawień-kolorów) | Sprawdzono działanie opcji „Cofnij”, „Anuluj” i „Resetuj” oraz ponowne wykorzystanie miejsc na zestawy po restarcie. Zasymulowano brak odpowiedzi i konflikty między zmianami. | Import kolejnych profili ze starszych wersji |
| [Interfejs](docs/PLAYER.md) | Sprawdzono dwanaście ekranów w ośmiu językach i pięciu rozmiarach okna. We wszystkich 120 próbach kody QR w sekcji „Informacje” prowadziły pod właściwe adresy. | Dodatkowe monitory, rzeczywiste kontrolery i weryfikacja tłumaczeń |
| [Wyszukiwanie w poradniku](docs/PLAYER.md#wyszukiwanie-w-poradniku-launchera) | Wyszukano wszystkie 113 nagłówków w ośmiu językach przy dwóch rozmiarach okna. Sprawdzono widoczność nagłówka, skróty klawiaturowe i stan otwartych tematów po wyczyszczeniu pola wyszukiwania. | Inne metody wprowadzania danych i czytniki ekranu |
| [Tablica podziękowań](docs/Projects.md#tablica-podziękowań) | Sprawdzono publiczną listę. Na przykładowych wpisach przetestowano wyszukiwanie, przewijanie i ponowne nawiązywanie połączenia. | Przyszłe zmiany na rzeczywistej liście wspierających |
| [Sprawdzanie wersji](docs/Installation.md#aktualizacje) | Po zasymulowaniu utraty odpowiedzi kolejne żądanie zakończyło się pomyślnie, a launcher wyświetlił stan lokalnej wersji. Odpowiedzi serwera były symulowane. W tej wersji nie skonfigurowano źródła aktualizacji. | Sprawdzenie całego procesu wyszukiwania aktualizacji po opublikowaniu wydania |
| [Zasoby](docs/Performance.md#zużycie-zasobów-przez-launcher) | Porównano użycie CPU i pamięci prywatnej na tym samym komputerze oraz powtórzono test minimalizowania i przywracania okna. | Komputer z 8 GB RAM i dłuższe sesje |

W 30 próbach uruchomienia użyto przygotowanych plików lokalnych i osobnych profili testowych. Do sprawdzenia importu posłużyły oddzielna kopia japońskiego wydania oraz zweryfikowane wcześniej składniki systemowe. W archiwach ZIP i <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 pliki zapisano bez kompresji, a w <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z je skompresowano.

- **Weryfikacja oprogramowania systemowego** · Launcher ponownie sprawdza wybrany plik przed instalacją. [Weryfikacja oprogramowania systemowego](docs/Installation.md#4-skonfiguruj-oprogramowanie-systemowe) wymaga oryginalnego, niezmodyfikowanego pliku PUP firmy <picture><img src="../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Docelowo planujemy obsługę wersji 3.74 i nowszych. Ta kompilacja przyjmuje tylko wersję 3.74.
- Wydajność układu <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon · [Powtórne testy przy zasilaniu sieciowym](docs/Performance.md#powtórne-testy-przy-zasilaniu-sieciowym) dały niejednoznaczne wyniki. W [osobnym teście misji 7](docs/Performance.md#powtarzalność-wyników-w-misji-7) średnia z dwóch ostatnich prób wyniosła 15,53 FPS. W żadnej z nich nie udało się utrzymać 60 FPS.

**Wyniki w dniu testu** · Prywatna wersja rozwojowa · <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 · Stan testów na 15 grudnia 2026 r.

| Obszar | Co zaobserwowano w wersji testowej | Co pozostaje do sprawdzenia |
| --- | --- | --- |
| Kampania | Uruchomiono operację 1 w wydaniu PCSB00232 z aktualizacją 1.02. W [osobnym teście na układzie <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon](docs/Performance.md#testy-kampanii-na-karcie-radeon) zmierzono wydajność na początku dziesięciu misji. | Ukończenie całej kampanii |
| Wydania | Zweryfikowano pliki pakietów dla wszystkich ośmiu kombinacji wydania i wersji | Przejście całej gry w wydaniach z różnych regionów |
| Sterowanie | Obsługa klawiatury i myszy w misji oraz wykrywanie kontrolera <picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense | Odczuwalne wibracje, sterowanie ruchem i przejście całej gry na kontrolerze |
| Ustawienia | Po ponownym uruchomieniu gra i launcher zachowały te same ustawienia głośności, pola widzenia i trybu wyświetlania | Testy na innych monitorach i komputerach |
| Nakładka | Potwierdzono, że po zmianie skrótu nakładki w grze nowe przypisanie było widoczne w launcherze | Inne kontrolery fizyczne i własne układy przycisków |
| Wydajność | Sprawdzono przełączanie między pięcioma widokami monitorowania i opcją „Wył.” | Wydajność na różnych komputerach |
| Lokalne trofea | Zdobyto brązowe trofeum i potwierdzono je po ponownym uruchomieniu | Warunki zdobycia wszystkich trofeów |
| Dźwięk | Oddzielne testy wyciszania głosów, efektów i muzyki w menu | Jakość dźwięku w całej grze oceniona na słuch |

[Porównaj pomiary](docs/Comparison.md) · [Jak interpretować wyniki weryfikacji pakietów](docs/Editions.md#jak-czytać-tabelę)

## 2026-12-29

- Sekcja „[Przygotowanie gry](docs/Installation.md)” rozróżnia teraz brak gry, brak oprogramowania systemowego, przygotowywanie shaderów i gotowość do uruchomienia. Niepełna instalacja oprogramowania systemowego nie jest już uznawana za gotową.
- Przed zatwierdzeniem [wyboru pliku](docs/Installation.md#3-importuj-grę) launcher sprawdza każdą grę podstawową i aktualizację w archiwum. Po przerwaniu kroku w kreatorze konfiguracji przyciski „Wstecz” i „Dalej” pozostają dostępne.
- Podczas [odzyskiwania profili i archiwów](docs/Profiles.md) niedokończona konfiguracja jest oddzielona od gotowych profili. Odświeżenie aktywnego gracza unieważnia wcześniejsze potwierdzenie dotyczące innego gracza. Istniejące pliki eksportu są chronione przed przypadkowym nadpisaniem.
- Po otwarciu menu konta na [ekranie głównym](docs/Projects.md#tablica-podziękowań) nadal widać tablicę podziękowań i komunikat o grze wieloosobowej. Nieudane odświeżenie i pusta lista mają teraz osobne komunikaty.
- Po wyciszeniu [muzyki w menu](docs/PLAYER.md#muzyka-w-menu) wskaźnik postępu odświeża się rzadziej. Jeśli po okresie ciszy wczytanie utworu się nie powiedzie, ponowna próba zachowa pozycję odtwarzania. Podczas przewijania dotykiem tylko pierwszy palec steruje podglądem. Anulowanie przeciągania zachowuje pierwotną pozycję.
- Kolejną zmianę [ustawień](docs/PLAYER.md#zapis-anulowanie-i-reset) można wprowadzić po zakończeniu bieżącego zapisywania lub anulowania. Jeśli zmienisz język podczas powrotu do menu, launcher zapamięta wybór.
- W sekcji „[Ekran](docs/PLAYER.md#zestawy-ustawień-kolorów)” można teraz cofnąć zmianę nazwy bez utraty wcześniejszej korekty koloru. Anulowanie zmian przy wyjściu zwalnia miejsca zajęte wyłącznie przez niezapisane zestawy.
- Po zmianie języka [nazwy własne](docs/Profiles.md#wznów-konfigurację-profilu) zachowują wpisane brzmienie, nawet gdy pseudonim lub nazwa zestawu są identyczne z nazwą polecenia w menu.
- Jeśli do launchera nie dotrze potwierdzenie zapisu [układu HUD](docs/PLAYER.md#edytor-hud), program sprawdzi, czy zestaw został zapisany. Podczas oczekiwania na odpowiedź test wibracji blokuje kolejne kliknięcia.
- Sekcja „[Informacje](docs/Projects.md#twórca)” zawiera opis autora, [narzędzia AI i ich role](docs/AI.md#narzędzia-i-podział-zadań), formy wsparcia oraz obecne ograniczenia funkcji we wszystkich ośmiu językach launchera. W [wynikach wyszukiwania](docs/PLAYER.md#wyszukiwanie-w-poradniku-launchera) wybrany nagłówek pozostaje widoczny podczas wczytywania długiej licencji. Opisy zmian w poszczególnych wersjach zachowują oryginalne brzmienie.
- Ta wersja obsługiwała wyłącznie grę lokalną. Zobacz [aktualne plany dotyczące gry wieloosobowej](docs/ROADMAP.md#tryb-wieloosobowy).

## 2026-12-15

### Powtarzalne porównania

- [Test na ekranie tytułowym](docs/Performance.md#obciążenie-związane-z-nakładką) obejmował dwa przedziały pomiarowe dla każdego stanu. Osobno sprawdzono [przejście z launchera do gry](docs/Performance.md#pomiary-wydajności-launchera). Aby powtórzyć testy, skorzystaj z [poradnika porównywania wyników](docs/Comparison.md).

### Pomiary wydajności launchera i nakładki

- Launcher wczytuje cztery ilustracje pomocy na żądanie. W zwykłym i kompaktowym oknie sprawdzono tekst licencji, nawigację oraz uruchamianie.
- [Pomiary przed zmianą i po niej](docs/Performance.md#obciążenie-związane-z-nakładką) objęły użycie CPU i pamięci rezydentnej na ekranie tytułowym. Test wydajności sceny opisany wyżej na tej stronie przeprowadzono w innej wersji.

### Obsługa nakładki i profili

- Zmiana przypisania skrótu nakładki w grze była widoczna w launcherze.
- Podpowiedzi dla klawiatury i kontrolera odpowiadają zapisanemu skrótowi. W nowych ustawieniach domyślna głośność główna wynosi teraz 100%. Wcześniej wybrane wartości pozostają bez zmian.
- W kompaktowym oknie launchera sprawdzono przypisywanie i przywracanie skrótu, wyświetlanie trofeów oraz nawigację. Testy programowe objęły 26 pozycji przycisków kontrolera oraz spusty. Nie mierzono rzeczywistych wibracji ani wykrywania ruchu.
- Wyniki wcześniejszej kompilacji. Testy uruchamiania tej wersji są dokumentowane osobno. Wszystkie sześć kompilacji środowiska wykonawczego odpowiadało plikom w pakiecie. Testy te nie potwierdzają działania misji w kolejnych wydaniach.

## 2026-12-14

- Launcher automatycznie wybiera gotowy plik wykonywalny na podstawie identyfikatora tytułu i wersji gry.
- **Operacja 1** — przetestowano PCSB00232 1.02 na oddzielnym profilu. Sprawdzono klawiaturę i mysz, skrót nakładki i zmiany ustawień ekranu.
- **Trwałość ustawień profilu** — po ponownym uruchomieniu sprawdzono pole widzenia, głośność i tryb wyświetlania w grze i launcherze.
- **Dźwięk** — nagrano sygnał audio z systemu <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, wyciszając osobno dialogi, efekty i muzykę w menu. Nie oceniano subiektywnej jakości odsłuchu.
- **Monitorowanie** — sprawdzono widoki „Tylko FPS”, „Szczegółowy”, „Odstępy między klatkami”, „System”, „Kompaktowy” i opcję „Wył.”. Potwierdzono, że podpowiedź skrótu zniknęła, a panel monitorowania pozostał widoczny.
- **Trofea** — potwierdzono, że brązowe trofeum zdobyte podczas gry offline pozostało zapisane po ponownym uruchomieniu.
- **Tryb treningowy** — w 14 sesjach ze skryptami potwierdzono działanie siedmiu z ośmiu testowanych efektów. Nie potwierdzono ochrony sojuszników.

Archiwum repozytorium zawiera kod źródłowy i dokumentację. Gotowy program uruchamiający pobierzesz z sekcji [Releases](https://github.com/VasyanVC/Reclassified/releases). · [Wydania](https://github.com/VasyanVC/Reclassified/releases)
