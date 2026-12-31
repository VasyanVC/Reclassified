# 🧭 Poradniki do Reclassified

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Wybierz język</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/README.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/README.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/README.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/README.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/README.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/README.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="README.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/README.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › 🧭&nbsp;Poradniki</sub></p>

**Wersja 0.0.2 jest w przygotowaniu. Najnowsza dostępna wersja dla Windows x64 to 0.0.1.**<br>
🛠️ [Kod źródłowy i kompilacja](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary>🔧 0.0.2 · RecompLauncher Easy Setup · Pliki i etapy kompilacji</summary>

W folderze src znajduje się kod programu uruchamiającego, rekompilatora i środowiska wykonawczego. Pełna kompilacja wymaga dodatkowych zależności i plików lokalnych. Repozytorium nie zawiera gry, oprogramowania systemowego ani kluczy.

Do zbudowania wersji testowej 0.0.2 potrzebne jest także oryginalne archiwum ZIP wersji 0.0.1 dla Windows. Zawiera ono zasoby i skompilowane pliki wykonywalne.

W programie [RecompLauncher](https://recomplauncher.com/sdk) otwórz **Easy Setup** dla Reclassified 0.0.2 i wybierz folder podstawowej wersji gry. Opcjonalnie wskaż oddzielny folder aktualizacji 1.02 dla tego samego regionu oraz oficjalne oprogramowanie systemu PS Vita 3.74 w postaci oryginalnego pliku PUP lub zweryfikowanego folderu systemowego.

Poczekaj na potwierdzenie importu. RecompLauncher importuje wybrane pliki jednorazowo podczas przygotowania. Wybierz **Play**, aby otworzyć Reclassified. Jeśli pominięto oprogramowanie systemowe, dodaj je w Reclassified. Przygotuj shadery i uruchom grę.

Możesz otworzyć Reclassified.exe bezpośrednio bez instalowania programu RecompLauncher. Po uruchomieniu bezpośrednim lub wybraniu **Skip Easy Setup** zaimportuj pliki ręcznie w ustawieniach instalacji gry. W Reclassified nie trzeba wskazywać folderu instalacyjnego programu RecompLauncher.

Po potwierdzeniu importu gra jest zapisana w bibliotece. Do grania nie potrzebujesz już oryginalnej kopii. Możesz usunąć pliki źródłowe lub obraz gry spoza folderu instalacyjnego. Zachowaj kopię zapasową na wypadek ponownej instalacji.

Zachowaj całą instalację Reclassified wraz z danymi. Przy uruchomieniu bezpośrednim dane trafiają do folderu `Data`, a przez [RecompLauncher](https://recomplauncher.com/sdk) do folderu `recompdata`. Profile nie są automatycznie przenoszone między tymi folderami.

Obecność w katalogu [RecompLauncher](https://recomplauncher.com/sdk) nie została jeszcze potwierdzona.

📄 [recomplauncher.json](../../../src/recomplauncher.json) · [src/NOTICE.txt](../../../src/NOTICE.txt)

</details>

> [!NOTE]
> **31 grudnia 2026 r. ukazała się pierwsza wersja <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> dla systemu <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 (0.0.1).** Profil możesz utworzyć bez gry. Aby zagrać, przygotuj własną kopię gry, oprogramowanie systemowe i shadery. · [Wydania](https://github.com/VasyanVC/Reclassified/releases) · [Pierwsze kroki](Installation.md)<br>Archiwum repozytorium zawiera kod źródłowy i dokumentację. Gotowy program uruchamiający pobierzesz z sekcji [Releases](https://github.com/VasyanVC/Reclassified/releases).

| Od czego zaczynasz? | Następny krok |
| --- | --- |
| 🗺️ Chcę wiedzieć, kiedy będzie można zagrać | [Stan prac nad poszczególnymi platformami](Installation.md#platformy) · [Kolejność prac nad wersjami na inne platformy](ROADMAP.md#kolejność-prac-nad-wersjami-na-poszczególne-platformy) · [Historia testów](../CHANGELOG.md) |
| 🎮 <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 | [Sprawdź wymagania](Installation.md#wymagania) · [Ustal, które wydanie gry posiadasz](Editions.md#znajdź-język-gry) · [Otwórz listę kontrolną](Setup.md#wybierz-swoje-wydanie-gry) |
| 🐞 Mam problem | [Znajdź objaw](../SUPPORT.md#rozwiązania-według-objawów) · [Sprawdź istniejące zgłoszenia](Reports.md#znajdź-istniejące-zgłoszenie) · [Wybierz formularz](../SUPPORT.md#wybierz-formularz-zgłoszenia) |

[📖 Pomoc w launcherze](Information.md) · [🎮 Instalacja](#pierwsze-uruchomienie) · [🎛️ Graj](#ustawienia-gracza) · [🛟 Pomoc](#rozwiązywanie-problemów) · [📊 Testy](#testy) · [🧩 Projekt](#materiały-o-projekcie)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Powiązane tematy w launcherze</strong></summary>

Otwórz informacje w launcherze i wybierz sekcję lub skorzystaj z poniższych linków, by przeczytać te same tematy tutaj.

| Sekcja launchera | Poradniki |
| --- | --- |
| 🚀 <a href="../../../docs/guide/pl.md#01-przegląd-i-pierwsze-kroki">01 Przegląd i pierwsze kroki</a> | <a href="Installation.md">Od własnej kopii gry na <picture><img src="../../../docs/marks/playstationvita.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;PS Vita do pierwszego uruchomienia</a> · <a href="../SUPPORT.md">Pomoc</a> |
| 🖥️ <a href="../../../docs/guide/pl.md#02-zgodność-i-wydajność">02 Zgodność i wydajność</a> | <a href="Performance.md">Wydajność i wykorzystanie zasobów</a> · <a href="ROADMAP.md">Plan rozwoju</a> |
| 📦 <a href="../../../docs/guide/pl.md#03-konfiguracja-i-uruchomienie">03 Konfiguracja i uruchomienie</a> | <a href="Editions.md">Przewodnik po wydaniach</a> · <a href="Setup.md">Pierwsze uruchomienie gry w zależności od wydania</a> |
| 🎮 <a href="../../../docs/guide/pl.md#04-ustawienia-gry-na-pc">04 Ustawienia gry na PC</a> | <a href="PLAYER.md">Poradnik gracza</a> · <a href="Comparison.md">Testy wydajności i regresji</a> |
| 🎛️ <a href="../../../docs/guide/pl.md#05-nakładka-i-ustawienia-w-grze">05 Nakładka i ustawienia w grze</a> | <a href="PLAYER.md">Poradnik gracza</a> · <a href="../SUPPORT.md">Pomoc</a> |
| 👤 <a href="../../../docs/guide/pl.md#06-profil-i-postępy">06 Profil i postępy</a> | <a href="Profiles.md">Profile, zapisy gry i trofea</a> · <a href="Reports.md">Zgłoś problem</a> |
| 🛠️ <a href="../../../docs/guide/pl.md#07-moja-praca-nad-projektem">07 Moja praca nad projektem</a> | <a href="Projects.md">Przewodnik po projekcie</a> · <a href="AI.md">Wykorzystanie AI</a> |
| ⚙️ <a href="../../../docs/guide/pl.md#08-technologia-i-dane">08 Technologia i dane</a> | <a href="TECHNOLOGY.md">Z <picture><img src="../../../docs/marks/playstationvita.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;PS Vita na <picture><img src="../../../docs/windows-mini.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> · <a href="../SECURITY.md">Zasady bezpieczeństwa</a> |
| ⚖️ <a href="../../../docs/guide/pl.md#09-prawa-i-warunki">09 Prawa i warunki</a> | <a href="Rights.md">Prawa i dystrybucja</a> · <a href="../CONTRIBUTING.md">Uwagi do dokumentacji</a> |
| 📜 <a href="../../../docs/guide/pl.md#10-teksty-licencji-i-wymagane-informacje">10 Teksty licencji i wymagane informacje</a> | <a href="Notices.md">Informacje prawne o komponentach</a> · <a href="Rights.md">Prawa i dystrybucja</a> |

</details>

## Pierwsze uruchomienie

**Wersja przenośna 0.0.1** · Rozpakuj całe archiwum do folderu, w którym możesz zapisywać pliki. Uruchom plik <code>Reclassified.exe</code> znajdujący się obok folderu <code>App</code>. Archiwum ZIP z kodem źródłowym na <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub</a>ie nie zawiera launchera.

📦 [Instalacja](Installation.md) · 👤 [Przenoszenie profilu](Profiles.md) · 🛟 [Pomoc przy uruchamianiu](../SUPPORT.md) · [Wymagania](Installation.md#wymagania) · [Opcja „Graj” zablokowana?](../SUPPORT.md#dlaczego-opcja-graj-jest-niedostępna)

| Mam... | Pierwsze kroki | Następnie sprawdź |
| --- | --- | --- |
| **Kopia gry na <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita** | [Wymagania](Installation.md#wymagania) · [Znajdź identyfikator gry](Installation.md#1-ustal-które-wydanie-gry-posiadasz) | [Języki gry](Editions.md#znajdź-język-gry) |
| **Folder, plik PKG lub archiwum** | [Wybierz metodę importu](Setup.md#metody-importu) | [Lista kontrolna według wydania i wersji](Setup.md#wybierz-swoje-wydanie-gry) |
| **Plik aktualizacji** | [Aktualizacja gry czy oprogramowanie systemowe?](Installation.md#aktualizacje) | [Oprogramowanie systemowe](Installation.md#4-skonfiguruj-oprogramowanie-systemowe) |
| **Istniejący profil** | [Przenoszenie profilu na inny komputer](Profiles.md#przenoszenie-profilu-na-inny-komputer) | [Porównaj pliki ZIP](Profiles.md#sprawdź-archiwum-zip-przed-importem) · [Sprawdź postępy](Profiles.md#sprawdź-czy-przeniesienie-profilu-się-powiodło) |

<sub>Pracujesz offline? [Przygotuj własną listę kontrolną](Setup.md#utwórz-listę-kontrolną-dla-swojego-wydania), gdy masz połączenie z internetem. Procedura korzysta z Twoich wyborów i nigdy nie wymaga plików gry.</sub>

## Ustawienia gracza

**Znajdź ustawienie** · [Przeszukaj indeks ustawień](Settings.csv) lub otwórz [poradnik gracza](PLAYER.md). [Szukaj w launcherze](PLAYER.md#wyszukiwanie-w-poradniku-launchera), aby uzyskać pomoc w wybranym języku.

🔎 [Szukaj w launcherze](PLAYER.md#wyszukiwanie-w-poradniku-launchera) · [Ekran](PLAYER.md#ekran-liczba-klatek-na-sekundę-i-pole-widzenia) · [Dźwięk](PLAYER.md#dźwięk-odsłuch-i-synchronizacja) · [Sterowanie](PLAYER.md#sterowanie)

| Obszar | Dostosuj | Jeśli coś wygląda nieprawidłowo |
| --- | --- | --- |
| 🎮 Sterowanie | [Sterowanie](PLAYER.md#sterowanie) · [Skrót nakładki](PLAYER.md#nakładka-w-grze) | [Podwójne reakcje na polecenia lub niewłaściwe symbole](../SUPPORT.md#podwójne-reakcje-na-polecenia-i-zmieniające-się-podpowiedzi) |
| 🖥️ Obraz | [Grafika](PLAYER.md#grafika-i-wydajność) · [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR](PLAYER.md#amd-fsr) · [Edytor HUD](PLAYER.md#edytor-hud) | [Rozmycie lub przycięte krawędzie](../SUPPORT.md#sprawdzanie-obrazu) |
| 🔊 Dźwięk | [Głośność](PLAYER.md#dźwięk-i-synchronizacja) · [Muzyka w menu](PLAYER.md#muzyka-w-menu) · [Korekta opóźnienia](PLAYER.md#korekta-opóźnienia-dźwięku) | [Dialogi, filmy i przerwy w dźwięku](../SUPPORT.md#dźwięk-i-filmy) |
| 🏆 Postępy | [Lokalne trofea](Profiles.md#lokalne-trofea) · [Statystyki](PLAYER.md#dlaczego-brakuje-niektórych-statystyk) | [Brak zapisanych postępów](Profiles.md#brak-zapisanych-postępów) |

## Rozwiązywanie problemów

> [!IMPORTANT]
> **Brakuje zapisu gry?** Zachowaj ostatnią sprawną kopię zapasową bez zmian. [Sprawdź gracza i wydanie](Profiles.md#brak-zapisanych-postępów) przed importem, resetowaniem lub rozpoczęciem nowej gry.

- **Przycisk „Graj” jest nieaktywny** → [Sprawdź oba etapy przygotowania](../SUPPORT.md#dlaczego-opcja-graj-jest-niedostępna).
- **Puste okno launchera lub czarny ekran?** → [Wybierz ostatnie widoczne okno](../SUPPORT.md#uruchamianie-gry-i-czarny-ekran).
- **Coś poszło nie tak** → [Wybierz objaw](../SUPPORT.md#rozwiązania-według-objawów) · [Znane ograniczenia](Feedback.md#znane-ograniczenia-i-obszary-wymagające-testów) · [Znajdź istniejące zgłoszenie](Reports.md#znajdź-istniejące-zgłoszenie).
- **Chcesz zgłosić problem?** → [Wybierz formularz zgłoszenia](../SUPPORT.md#wybierz-formularz-zgłoszenia) · [Sprawdź, czy poprawka działa](Reports.md#sprawdź-zgłoszoną-poprawkę).
- **Masz pytanie lub pomysł?** → [Wybierz dyskusję](Community.md#wybierz-kanał) · [Zaproponuj zmianę](Feedback.md#zaproponuj-ulepszenie).

## Testy

*Weryfikacja pakietów, [testy uruchamiania gry](Editions.md#testy-uruchamiania-gry), krótkie próby w misjach i pełne przejścia gry odpowiadają na różne pytania.*

| Pytanie | Materiały potwierdzające | Sprawdź samodzielnie |
| --- | --- | --- |
| **Które wydania zostały sprawdzone?** | [Wyniki testów zgodności](Compatibility.csv) · [Jak je odczytać?](Editions.md#jak-interpretować-wyniki) | [Udostępnij wynik testu](Community.md#podziel-się-wynikiem-testu-zgodności) |
| **Jak wydajnie działała gra?** | [Wyniki testów według scenariusza](Performance.md#wybierz-test) · [Dane o klatkach](Campaign.csv) · [Wykres czasów klatek](Campaign.svg) | [Porównaj wyniki dwóch prób na <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHubie](Comparison.md#obliczenia-na-githubie) |
| **Co się zmieniło?** | [Historia testów](../CHANGELOG.md) · [Zmiany do weryfikacji](Feedback.md#najnowsze-ulepszenia-do-sprawdzenia) | [Sprawdź, czy wystąpiła regresja](Comparison.md#gdy-w-nowej-wersji-wystąpi-regresja) |

## Materiały o projekcie

- **Rozwój** · [Plan rozwoju](ROADMAP.md) · [Współpraca](../CONTRIBUTING.md) · [Zasady bezpieczeństwa](../SECURITY.md)
- **Technologia** · [Schemat uruchamiania gry](TECHNOLOGY.md#schemat-uruchamiania-gry) · [Środowisko wykonawcze i grafika](TECHNOLOGY.md#podczas-gry) · [Słownik pojęć](TECHNOLOGY.md#słownik-pojęć)
- **Ludzie i narzędzia** · [Twórca](Projects.md#twórca) · [Twórcy](Projects.md#twórcy) · [Tablica podziękowań](Projects.md#tablica-podziękowań) · [Powiązane projekty](Projects.md#jak-inne-projekty-podchodzą-do-problemu) · [Wykorzystanie AI](AI.md)
- **Publikacja** · [Prawa i licencje](Rights.md) · [Informacje prawne o komponentach](Notices.md) · [Dane lokalne i dostęp do sieci](TECHNOLOGY.md#dane-lokalne-i-dostęp-do-sieci)
- **Prywatność i aktualizacje** · [Konta i dane lokalne](../SUPPORT.md#konta-prywatność-i-dane-lokalne) · [Żądania do usług zewnętrznych](../SUPPORT.md#aktualizacje-pobieranie-i-zewnętrzne-strony) · [Sprawdź plik](../SUPPORT.md#certyfikaty-podpisy-cyfrowe-i-weryfikacja-plików)

<sub>[↑ Wróć do pierwszego uruchomienia](#pierwsze-uruchomienie) · [Zgłoś błąd w dokumentacji](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml) · [Przegląd repozytorium](../README.md#pierwsze-kroki)</sub>
