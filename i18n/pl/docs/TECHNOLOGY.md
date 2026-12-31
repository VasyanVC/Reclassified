# Z PS Vita na Windows

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Wybierz język</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/TECHNOLOGY.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/TECHNOLOGY.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/TECHNOLOGY.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/TECHNOLOGY.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/TECHNOLOGY.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/TECHNOLOGY.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="TECHNOLOGY.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/TECHNOLOGY.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#pierwsze-kroki"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Wszystkie poradniki</a> › <a href="README.md#materiały-o-projekcie">🧩 Materiały o projekcie</a></sub></p>

📦 [Windows x64 · 0.0.1](https://github.com/VasyanVC/Reclassified/releases) · [src · 0.0.2](https://github.com/VasyanVC/Reclassified/tree/main/src) · [Kod źródłowy i kompilacja](../../../src/BUILD.txt) · [GPL-3.0-only](../../../LICENSE)

<details>
<summary>🔧 0.0.2 · RecompLauncher Easy Setup · Pliki i etapy kompilacji</summary>

W testach lokalnych z parametrami SDK sprawdzono wybór wszystkich czterech regionów, obsługę błędnych danych, rozdzielenie profili i uruchomienie PCSB00232 z aktualizacją 1.02. Nie sprawdzono instalacji z katalogu.

W folderze src znajduje się kod programu uruchamiającego, rekompilatora i środowiska wykonawczego. Pełna kompilacja wymaga dodatkowych zależności i plików lokalnych. Repozytorium nie zawiera gry, oprogramowania systemowego ani kluczy.

Do zbudowania wersji testowej 0.0.2 potrzebne jest także oryginalne archiwum ZIP wersji 0.0.1 dla Windows. Zawiera ono zasoby i skompilowane pliki wykonywalne.

W programie [RecompLauncher](https://recomplauncher.com/sdk) otwórz **Easy Setup** dla Reclassified 0.0.2 i wybierz folder podstawowej wersji gry. Opcjonalnie wskaż oddzielny folder aktualizacji 1.02 dla tego samego regionu oraz oficjalne oprogramowanie systemu PS Vita 3.74 w postaci oryginalnego pliku PUP lub zweryfikowanego folderu systemowego.

Poczekaj na potwierdzenie importu. RecompLauncher importuje wybrane pliki jednorazowo podczas przygotowania. Wybierz **Play**, aby otworzyć Reclassified. Jeśli pominięto oprogramowanie systemowe, dodaj je w Reclassified. Przygotuj shadery i uruchom grę.

Możesz otworzyć Reclassified.exe bezpośrednio bez instalowania programu RecompLauncher. Po uruchomieniu bezpośrednim lub wybraniu **Skip Easy Setup** zaimportuj pliki ręcznie w ustawieniach instalacji gry. W Reclassified nie trzeba wskazywać folderu instalacyjnego programu RecompLauncher.

Po potwierdzeniu importu gra jest zapisana w bibliotece. Do grania nie potrzebujesz już oryginalnej kopii. Możesz usunąć pliki źródłowe lub obraz gry spoza folderu instalacyjnego. Zachowaj kopię zapasową na wypadek ponownej instalacji.

Zachowaj całą instalację Reclassified wraz z danymi. Przy uruchomieniu bezpośrednim dane trafiają do folderu `Data`, a przez [RecompLauncher](https://recomplauncher.com/sdk) do folderu `recompdata`. Profile nie są automatycznie przenoszone między tymi folderami.

Obecność w katalogu [RecompLauncher](https://recomplauncher.com/sdk) nie została jeszcze potwierdzona.

Autorski kod Reclassified i narzędzia automatyzujące pracę nad dokumentacją są udostępniane na licencji [GPL-3.0-only](../../../LICENSE). Składniki innych autorów zachowują własne licencje. Nie są przyznawane prawa do gry, oprogramowania systemowego, ilustracji ani znaków towarowych.

📄 [recomplauncher.json](../../../src/recomplauncher.json) · [src/NOTICE.txt](../../../src/NOTICE.txt)

</details>

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Powiązane tematy w launcherze</strong></summary>

Otwórz informacje w launcherze i wybierz sekcję lub skorzystaj z poniższych linków, by przeczytać te same tematy tutaj.

- 📦 **<a href="../../../docs/guide/pl.md#03-konfiguracja-i-uruchomienie">03 Konfiguracja i uruchomienie</a>** — <a href="../../../docs/guide/pl.md#jak-przebiega-kompilacja-shaderów">Jak przebiega kompilacja shaderów</a>
- ⚙️ **<a href="../../../docs/guide/pl.md#08-technologia-i-dane">08 Technologia i dane</a>** — <a href="../../../docs/guide/pl.md#rekompilacja-statyczna-krok-po-kroku">Rekompilacja statyczna krok po kroku</a> · <a href="../../../docs/guide/pl.md#pamięć-wywołania-systemowe-i-zgodność">Pamięć, wywołania systemowe i zgodność</a> · <a href="../../../docs/guide/pl.md#od-polecenia-rysowania-do-klatki">Od polecenia rysowania do klatki</a> · <a href="../../../docs/guide/pl.md#jak-działa-reclassified">Jak działa <picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a>

</details>

[Języki i narzędzia](#języki-i-narzędzia) · [Schemat uruchamiania gry](#schemat-uruchamiania-gry) · [Słownik pojęć](#słownik-pojęć) · [Oryginalna gra](#oryginalna-gra) · [Twórcy i powiązane projekty](Projects.md#twórcy)

<sub>Ta strona opisuje wewnętrzną kompilację dla systemu <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows. Informacje o kolejnych portach znajdziesz w [planie rozwoju projektu](ROADMAP.md#kolejność-prac-nad-wersjami-na-poszczególne-platformy).</sub>

Launcher rozpoznaje region i wersję twojej kopii gry, a następnie automatycznie wybiera odpowiedni, gotowy plik wykonywalny dla systemu <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a>. Nie musisz kompilować kodu gry na swoim komputerze.

## Języki i narzędzia

| Język lub format | Zastosowanie |
| --- | --- |
| <picture><img src="../../../docs/marks/chip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;C | Przekompilowany kod gry, natywne środowisko uruchomieniowe i renderowanie za pomocą interfejsu <picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. |
| <picture><img src="../../../docs/marks/cplusplus.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;C++ | Komunikacja launchera z grą oraz nakładka w grze. |
| <picture><img src="../../../docs/marks/csharp.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;C# · <picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET 8 | Aplikacja dla systemu <picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows i integracja z <picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2. |
| <picture><img src="../../../docs/marks/html5.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;HTML · <picture><img src="../../../docs/marks/css3.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;CSS · <picture><img src="../../../docs/marks/javascript.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;JavaScript | Układ, wygląd i działanie ekranów launchera. |
| <picture><img src="../../../docs/marks/gpu.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GLSL | Shadery efektów graficznych kompilowane do formatu SPIR-V podczas tworzenia wersji. |
| <picture><img src="../../../docs/marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python | Narzędzia do rekompilacji statycznej oraz dołączone narzędzia do importowania plików i zarządzania profilami. |
| <picture><img src="../../../docs/marks/powershell.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PowerShell | Skrypty do kompilacji i testów używane podczas prac nad projektem. |
| Markdown · YAML | Poradniki, przepływy pracy <picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Actions, formularze zgłoszeń i szablony dyskusji. |

> ℹ️ Sekcja [Languages](https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/customizing-your-repository/about-repository-languages) uwzględnia pliki z gałęzi domyślnej. W folderze src znajduje się kod programu uruchamiającego, rekompilatora i środowiska wykonawczego. Pełna kompilacja wymaga dodatkowych zależności i plików lokalnych. Repozytorium nie zawiera gry, oprogramowania systemowego ani kluczy. Kod z archiwum ZIP dołączonego do wydania nie wlicza się do tych statystyk.

## Schemat uruchamiania gry

Launcher automatycznie wybiera gotowy plik wykonywalny na podstawie identyfikatora tytułu i wersji gry. [PS Vita 3.74](Installation.md#4-skonfiguruj-oprogramowanie-systemowe) · Pobierz oprogramowanie systemowe ze strony <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony lub wskaż oryginalny plik PUP. Docelowo program ma obsługiwać wersję 3.74 i nowsze. Obecnie obsługuje tylko 3.74. W wersji 0.0.2 wybierz "Folder 3.74" tylko dla rozpakowanych plików z poprzedniej instalacji. Potoki graficzne launcher przygotowuje na twoim komputerze.

```mermaid
flowchart TD
    subgraph Dev["Kompilacja po stronie twórcy"]
        A["Przekształcenie kodu Vita na kod w języku C"] --> B["Kompilacja dla systemu Windows x64"]
    end
    subgraph PC["Konfiguracja po stronie gracza"]
        C["Sprawdzenie gry i aktualizacji"] --> D["Wybór odpowiedniego środowiska wykonawczego"]
        D --> E["PS Vita 3.74 · Sony / PUP / 📂"]
        E --> F["Przygotowanie potoków graficznych"]
        F --> G["Uruchomienie gry z lokalnym profilem"]
    end
    B --> C
```

[Sprawdź swoje wydanie](Setup.md) · [Zobacz etapy w tabeli](#prześledź-uruchamianie-gry-krok-po-kroku) · [Przygotowanie shaderów](#przygotowanie-shaderów)

## Prześledź uruchamianie gry krok po kroku

**📦 Wersja 0.0.1 · <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 · 31 grudnia 2026 r.**

<a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> 159.0.4402.78 · <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python</a> 3.15.2 · <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> 26.06

Wersja przenośna 0.0.1 korzysta z <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> 159.0.4402.78 w folderze <code>App/WebView2</code>. Aktualizacja systemowego środowiska uruchomieniowego nie zmienia tej kopii. Licencję dołączonego programu <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> 26.06 znajdziesz w pliku <code>App/Nativ/7zip/License.txt</code>.

Wersja przenośna zawiera <a href="https://dotnet.microsoft.com/"><picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> i <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a>. Jeśli okno jest puste, sprawdź, czy folder <code>App</code> jest na swoim miejscu, i ponownie rozpakuj archiwum do innego folderu. Gra wymaga sterownika <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> od producenta karty graficznej lub komputera.

📦 [Instalacja](Installation.md) · 👤 [Przenoszenie profilu](Profiles.md) · 🛟 [Pomoc przy uruchamianiu](../SUPPORT.md)

| Etap | Co się dzieje | Co sprawdzić |
| --- | --- | --- |
| **Szybki start** | Launcher rozpoznaje region i wersję twojej kopii gry, a następnie automatycznie wybiera odpowiedni, gotowy plik wykonywalny dla systemu <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a>. Nie musisz kompilować kodu gry na swoim komputerze. | [Składniki kompilacji](Projects.md#z-czego-korzysta-reclassified) |
| Wybór wydania | Launcher automatycznie wybiera gotowy plik wykonywalny na podstawie identyfikatora tytułu i wersji gry. | [1.00 · 1.02](Editions.md) |
| Przygotowanie na komputerze gracza | Pliki gry i oprogramowanie systemowe są sprawdzane oddzielnie. | [Import i oprogramowanie systemowe](Installation.md) |
| Przygotowanie grafiki | Od ustawień grafiki zależy, które potoki trzeba przygotować. | [Pamięć podręczna shaderów](#przygotowanie-shaderów) |
| Rozgrywka | Środowisko wykonawcze obsługuje wywołania gry i przekazuje polecenia renderowania do procesora graficznego. | [Czas renderowania klatek i zużycie pamięci](Performance.md) |

## Co jest kompilowane na moim komputerze?

Po wymianie karty graficznej lub aktualizacji sterownika sprawdź, czy shadery są gotowe.

| Pytanie | Odpowiedź |
| --- | --- |
| Czym jest rekompilator statyczny? | To [narzędzie <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ), które przekształca instrukcje procesora PS <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita w kod w języku C. |
| Czym jest <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified? | Launcher rozpoznaje region i wersję twojej kopii gry, a następnie automatycznie wybiera odpowiedni, gotowy plik wykonywalny dla systemu <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a>. Nie musisz kompilować kodu gry na swoim komputerze. |
| Czy mogę skompilować grę z plików w tym repozytorium? | Do zbudowania wersji testowej 0.0.2 potrzebne jest także oryginalne archiwum ZIP wersji 0.0.1 dla Windows. Zawiera ono zasoby i skompilowane pliki wykonywalne. |

<details><summary>🔎 Przykład · Co się zmienia po zainstalowaniu aktualizacji gry?</summary>

Weźmy <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;amerykańskie wydanie o identyfikatorze PCSE00097. Po aktualizacji zmienia się wersja gry, ale jej identyfikator pozostaje ten sam.

| Twoja kopia | Co wybiera launcher | Lista kontrolna |
| --- | --- | --- |
| Tylko gra podstawowa | Środowisko wykonawcze dla PCSE00097 w wersji 1.00 | [Podstawowa wersja gry](Setup.md#pcse00097-100) |
| Gra podstawowa z odpowiednią aktualizacją 1.02 | Środowisko wykonawcze dla <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;amerykańskiego wydania w wersji 1.02 | [Gra po aktualizacji](Setup.md#pcse00097-102) |

Poczekaj na zakończenie importu. Jeśli pojawi się taki komunikat, przygotuj shadery dla swojej karty graficznej, a następnie wybierz „Graj”.

</details>

## Przed rozpoczęciem gry

1. **Wybór danych wejściowych.** Identyfikator i wersja gry określają, którego pliku wykonywalnego używa się w danym teście.
2. **Translacja statyczna.** Narzędzia kompilacji z wyprzedzeniem przekształcają kod <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM i Thumb w kod w języku C.
3. **Szybki start** · Po wymianie karty graficznej lub aktualizacji sterownika sprawdź, czy shadery są gotowe.

## Podczas gry

[📊 Zmierz czas renderowania klatek](Performance.md#wybierz-test) · [💡 Porównaj oświetlenie](Performance.md#test-oświetlenia-w-misji-1) · [🎛️ Dostosuj grafikę](PLAYER.md#grafika-i-wydajność)

| Składnik | Zadanie |
| --- | --- |
| Środowisko wykonawcze | Udostępnia usługi systemowe PS <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita, które wywołuje przetłumaczony program |
| Warstwa graficzna | Przekłada polecenia graficzne <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM na polecenia dla karty graficznej komputera za pośrednictwem <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU i <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan |
| Launcher na PC | Wybiera profil i zarządza ustawieniami lokalnymi |
| Menu w grze | Pozwala zmieniać ustawienia podczas gry i synchronizuje je z launcherem |

Każdy test odpowiada na inne pytanie. Udana kompilacja potwierdza, że narzędzia potrafią przekształcić i skompilować kod. Weryfikacja pakietu potwierdza obecność wymaganych plików. [Test uruchomienia](Editions.md#testy-uruchamiania-gry) sprawdza wybór środowiska wykonawczego, zapis danych sesji i powrót do launchera. Podczas misji można sprawdzić sterowanie i renderowanie w trakcie rozgrywki.

## Przygotowanie shaderów

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ przekształca obsługiwane programy <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP w <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V. Potok graficzny łączy shadery ze stanem renderowania wymaganym do wykonania polecenia rysowania. Launcher sprawdza, czy warianty potrzebne do wybranej gry i ustawień grafiki są gotowe. Po zmianie sterownika lub zawartości pamięci podręcznej pierwsze wyświetlenie sceny może potrwać dłużej.

## Dane lokalne i dostęp do sieci

| Działanie | Przepływ danych |
| --- | --- |
| Wyszukiwanie w sekcji „Informacje” lub wyświetlenie profilu | Interfejs <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 odczytuje dane lokalne. |
| Gra offline | Ustawienia, zapisy gry i statystyki aktywnego profilu są przechowywane na komputerze. |
| [Odświeżanie tablicy podziękowań](Projects.md#tablica-podziękowań) | Launcher pobiera publiczny plik JSON z <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub bez logowania. Na komputerze zachowuje ostatnią prawidłową listę. |
| Pobieranie oprogramowania systemowego | Pobranie pliku ze strony <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> wymaga dostępu do internetu. Oryginalny plik PUP lub przygotowany folder 3.74 możesz sprawdzić offline. |
| Sprawdź aktualizacje | W tej kompilacji launcher odczytuje numer zainstalowanej wersji lokalnie. Jeśli skonfigurowano repozytorium aktualizacji, może sprawdzić najnowsze publiczne wydanie w serwisie <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub. Przycisk pobierania otwiera stronę wydania w przeglądarce. Przy uruchamianiu przez RecompLauncher dane trafiają do folderu recompdata, a aktualizacjami zarządza RecompLauncher. |
| Otwarcie zewnętrznego poradnika | Domyślna przeglądarka systemu łączy się z wybraną witryną. |
| Eksport profilu | Launcher zapisuje niezaszyfrowane archiwum ZIP we wskazanym miejscu. |

Launcher sprawdza listę przy pierwszym wyświetleniu ekranu głównego, później mniej więcej co godzinę, gdy ekran jest widoczny, oraz po odzyskaniu połączenia. Jeśli sprawdzenie się nie powiedzie, launcher ponawia próbę po minucie. Odstępy między kolejnymi próbami rosną do 15 minut. Gdy ekran główny jest ukryty, sprawdzanie zostaje wstrzymane.

[<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Oficjalna lista · GitHub Gist](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae) · Launcher pobiera listę tylko z adresu wskazanego przez twórcę. Zmiany w lokalnej kopii nie wpływają na to, co widzą inni gracze.

Lokalna kopia zawiera pseudonimy, [poziomy subskrypcji](https://boosty.to/vasyanvc) i kwoty [jednorazowych wpłat](https://boosty.to/vasyanvc/donate) w rublach. Gdy wyszukujesz osobę lub skanujesz kod QR, widoczna lista pozostaje bez zmian. Aby zobaczyć oczekującą aktualizację, zamknij powiększony kod QR i zwiń tablicę.

Żądanie nie zawiera lokalnego pseudonimu, plików gry, profilu ani danych płatniczych. Serwer widzi adres sieciowy i nagłówki żądania. Brak odpowiedzi lub nieprawidłowa odpowiedź nie uniemożliwiają gry.

Profile lokalne przechowują ustawienia każdego gracza oddzielnie. Inni użytkownicy systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows mogą je odczytać, jeśli mają dostęp do odpowiednich plików.

## Twórcy i zakres projektu

<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified powstał na bazie [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ). Więcej informacji o technologiach używanych na komputerze znajdziesz w materiałach dotyczących [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/) i [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/). To repozytorium zawiera dokumentację. Nie udostępnia środowiska wykonawczego ani elementów gry należących do innych podmiotów.

<details>
<summary>Dokumentacja <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ według tematów</summary>

| Pytanie | Dokumentacja <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ |
| --- | --- |
| Jak kod z PS <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita staje się programem działającym natywnie na komputerze? | [Architektura](https://github.com/TheLostPantheon/nativ/blob/main/docs/architecture.md) |
| Co udostępnia usługi, których gra oczekuje od konsoli? | [Środowisko wykonawcze](https://github.com/TheLostPantheon/nativ/blob/main/docs/runtime.md) |
| Jak kompilator przekształca programy graficzne? | [Kompilator shaderów](https://github.com/TheLostPantheon/nativ/blob/main/docs/shader-compiler.md) |
| Jak <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ sprawdza wyniki? | [Weryfikacja](https://github.com/TheLostPantheon/nativ/blob/main/docs/verification.md) |

Te poradniki opisują główną gałąź <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ. Informacje o konkretnych kompilacjach i wydaniach znajdziesz w [historii testów <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../CHANGELOG.md#wyniki-testów).

</details>

## Słownik pojęć

| Termin | Znaczenie w tym projekcie |
| --- | --- |
| AOT | Przekształcenie i skompilowanie kodu gry przed jej uruchomieniem. |
| <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM i Thumb | Zestawy instrukcji procesora wykorzystywane przez oryginalny program. |
| ABI | Reguły wywoływania funkcji określające sposób przekazywania argumentów i zwracania wyników. |
| HLE | Emulacja wysokiego poziomu usługi systemowej potrzebnej przekształconemu programowi. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM | Interfejs graficzny PS <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita służący do przekazywania poleceń renderowania. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP | Format programów procesora graficznego PS <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita obsługiwany przez translator. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V | Reprezentacja pośrednia programów shaderów używana z <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. |
| Identyfikator gry | Identyfikator wydania regionalnego, np. PCSE00097. Pozostaje ten sam po zainstalowaniu aktualizacji dla danego wydania. |
| PKG i PUP | PKG to pakiet gry lub aktualizacji, a PUP to plik aktualizacji oprogramowania systemowego. |

---

[Pierwsze kroki](../README.md#pierwsze-kroki) · [Wyniki testów wydajności](Performance.md) · [Informacje prawne o komponentach](../../../docs/NOTICES.txt)

## O projekcie Reclassified

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ z wyprzedzeniem tłumaczy instrukcje <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM i Thumb gry na kod w języku C. Następnie kompilator tworzy plik wykonywalny dla komputera. Podczas uruchamiania <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified dobiera środowisko wykonawcze do wybranego wydania, sprawdza pliki i wczytuje profil. Do gry lokalnej nie musisz instalować osobnego emulatora PS <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita ani zakładać konta w sieci.

**Co zmieniło się na PC.** [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) połączył środowisko wykonawcze z launcherem na PC i nakładką w grze. Z jednej instalacji może korzystać kilka osób. Każda ma własne zapisy gry, ustawienia sterowania, układ HUD i historię trofeów. Możesz przejść z myszy na kontroler, przesunąć element HUD lub porównać czas renderowania klatki przed zmianą ustawień grafiki i po niej. Po powrocie do launchera możesz sprawdzić ten sam profil.

<details open><summary><strong>🖥️ Z PS <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita na PC</strong></summary>

#### Co zmieniło się względem wersji na PlayStation Vita

<p><strong>Oryginał.</strong> Na <picture><img src="../../../docs/marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita sterujesz za pomocą dwóch drążków, ekranu dotykowego i tylnego panelu dotykowego. Wersja na PC zachowuje oryginalne misje i warunki zdobywania trofeów. Tryb wieloosobowy nie jest jeszcze dostępny. Jego premierę planujemy na 2027 rok.</p>

<p><strong>Launcher.</strong> Twórz profile z osobnymi zapisami gry i ustawieniami. Przeszukuj poradnik, steruj muzyką w tle i przeglądaj tablicę wspierających. Sprawdzanie aktualizacji wymaga skonfigurowania ich źródła. Wybierz jeden z 27 awatarów i śledź czas gry. Profil wraz z ustawieniami i postępami możesz przenieść w pliku ZIP. Ekran, grafika, dźwięk, sterowanie i HUD są już skonfigurowane w pierwszym profilu.</p>

<p><strong>Przygotowanie gry.</strong> Zaimportuj własne pliki, dobierz aktualizację do wydania i wybierz język dostępny w danym regionie. W sekcji „Baza danych” znajdziesz lokalizacje plików gry, zapisów i dzienników.</p>

<p><strong>Shadery.</strong> Przed uruchomieniem gry przygotuj znane shadery dla swojej karty graficznej. Niektóre efekty sterownik może nadal przetwarzać przy pierwszym wyświetleniu.</p>

<p><strong>Dźwięk.</strong> Wybierz przewodowe urządzenie wyjściowe lub urządzenie <picture><img src="../../../docs/marks/bluetooth.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth rozpoznane przez system <picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows. Przetestuj kanały, dostosuj opóźnienie dźwięku i ustaw osobno głośność ogólną, efektów, głosów i muzyki.</p>

<p><strong>Ekran.</strong> Wybierz monitor, tryb okna, synchronizację pionową i pole widzenia. Na PC domyślny limit wynosi 60 FPS. Możesz wybrać pierwotny limit 30 FPS. Rozważamy też wyższe limity.</p>

<p><strong>Kolory.</strong> Porównaj tę samą klatkę przed kalibracją i po niej. Dostosuj jasność, kontrast, gammę, nasycenie, temperaturę barwową, odcień, cienie i światła.</p>

<p><strong>Grafika.</strong> Wybierz kartę graficzną i rozdzielczość renderowania. Dostosuj cienie, filtrowanie tekstur, odblaski na powierzchniach, obwódki świetlne i poświatę. W wersji 1.02 możesz też zmienić szczegółowość tekstur i modeli.</p>

<p><strong>Jakość obrazu.</strong> Użyj <picture><img src="../../../docs/marks/amd.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR do wygładzania krawędzi lub skalowania obrazu do wyższej rozdzielczości bez generowania klatek. Wyłącz FSR, aby osobno dostosować wygładzanie SMAA i wyostrzanie CAS.</p>

<p><strong>Monitorowanie.</strong> Podczas gry śledź FPS, czas renderowania klatki, obciążenie CPU i odtwarzanie dźwięku. Podgląd w launcherze korzysta z przykładowych danych.</p>

<p><strong>Sterowanie.</strong> Dostosuj klawiaturę, mysz i kontroler. Zamiast gestów dotykowych używaj klawiszy lub przycisków do rzucania granatów i wstrzymywania oddechu. Podpowiedzi uwzględniają wybrany układ i przypisania.</p>

<p><strong>Kontrolery.</strong> Wybierz układ przycisków kontrolera lub skonfiguruj własny. Włącz automatyczne przełączanie między myszą a kontrolerem. Przetestuj drążki i ustaw martwą strefę. Na zgodnych kontrolerach możesz korzystać z celowania żyroskopem i wibracji. Wibracje działały na kontrolerach przetestowanych przez twórcę.</p>

<p><strong>HUD i nakładka.</strong> Sprawdź układ HUD w różnych trybach gry. Przesuwaj, skaluj lub ukrywaj elementy i zapisuj zestawy ustawień. Przypisz skrót do nakładki, by zmieniać ustawienia bez wstrzymywania gry. W wersji 1.02 krótki czerwony błysk potwierdza eliminację przeciwnika. Wskaźnik postawy pokazuje, czy stoisz, kucasz, czy leżysz.</p>

<p><strong>Trofea.</strong> Filtruj 34 trofea z oryginalnej gry według rangi lub stanu. Sprawdzaj postępy tam, gdzie jest dostępny licznik, i korzystaj z poradników. Zdobyte trofea pozostają w profilu i nie są synchronizowane z <picture><img src="../../../docs/marks/playstation.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Network.</p>

<p><strong>Trening i kody.</strong> Pomiń filmy z operacji lub wypróbuj jeden z ośmiu modyfikatorów walki dostępnych w wersji 1.02, na przykład nieskończoną amunicję. Samo pomijanie filmów nie uruchamia treningu. Postępy i trofea z treningu nie trafiają do głównego profilu.</p>

<p><strong>Co się zapisuje.</strong> Po prawidłowym zakończeniu treningu zachowasz ustawienia automatycznego biegu i napisów. Wyniki zmienione i trofea odblokowane bezpośrednio za pomocą kodów są zapisywane w wybranym profilu.</p>

#### Przed pierwszym uruchomieniem

<p>Utwórz profil, sprawdź język menu i otwórz sekcję „Przygotowanie gry”. Jeśli masz do wyboru kilka wydań, przed wyborem języka gry porównaj kod regionu z kodem swojej kopii.</p>

<p>Sprawdź osobno pliki gry i oprogramowanie systemowe. Jeśli weryfikacja się nie powiedzie, wybierz właściwe pliki na odpowiedniej karcie i powtórz sprawdzanie. Następnie sprawdź, czy shadery są gotowe.</p>
</details>

## Oryginalna gra

Gra [<picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Black Ops Declassified](https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified) ukazała się na <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita w 2012 roku. Krótkie misje zaprojektowano z myślą o konsoli przenośnej. Tryb **Operacje** zawiera dziesięć misji, **Próby czasowe** oferują pięć wyzwań na czas, a w trybie **Wrogowie** trzeba jak najdłużej odpierać kolejne fale przeciwników. Oryginał oferował też tryb wieloosobowy.

Obecna kompilacja obsługuje grę lokalną. [Premiera trybu wieloosobowego jest planowana na 2027 rok.](ROADMAP.md#tryb-wieloosobowy) Projekt obecnie nie łączy się z oficjalnymi serwerami gry, nie loguje się na konto sieciowe ani nie synchronizuje trofeów <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation. Zobacz [tryby oryginalnej gry](https://gamerliving.net/review/a-trial-in-fps-on-the-ps-vita-call-of-duty-black-ops-declassified-review/) i [listę trofeów na PS <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita](https://www.truetrophies.com/game/call-of-duty-black-ops-declassified/trophies).

## Poradnik dotyczący launchera

<details open><summary><strong>⚙️ Od instrukcji <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM do gotowej klatki</strong></summary>

#### Rekompilacja statyczna krok po kroku

<p>Analizator ustala granice funkcji i skoki między nimi. Procesor konsoli PS Vita obsługuje dwa sposoby kodowania instrukcji, <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> i Thumb. Do prawidłowego odczytania instrukcji trzeba znać jej adres i tryb wykonywania.</p>

<p>Rekompilator odwzorowuje działanie każdej instrukcji w języku C. Na przykład skok warunkowy może zależeć od flag ustawionych przez wcześniejszą operację. Przekład zachowuje tę zależność. Nie odtwarza oryginalnych komentarzy ani nazw zmiennych nadanych przez autorów.</p>

<p>Kompilator na PC z wyprzedzeniem tworzy z kodu C i środowiska wykonawczego program dla architektury x64. Stąd nazwa „rekompilacja statyczna”. Przy uruchamianiu gry nie trzeba ponownie tłumaczyć wszystkich funkcji. Przygotowanie shaderów dla GPU to osobne zadanie.</p>

#### Pamięć, wywołania systemowe i zgodność

<p>Środowisko wykonawcze przypisuje adresom w przestrzeni adresowej gry na konsolę PS <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita odpowiednie obszary pamięci na PC. Przy wywołaniu funkcji stosuje reguły określające, skąd pobrać argumenty i gdzie zapisać wynik. Reguły te są częścią interfejsu binarnego aplikacji (ABI).</p>

<p>Część wywołań obsługują przetłumaczone moduły. W pozostałych przypadkach środowisko wykonawcze odtwarza potrzebną funkcję systemową za pomocą emulacji wysokiego poziomu (HLE). Na przykład podczas odczytu pliku gra oczekuje danych i kodu wyniku w znanym jej formacie.</p>

<p>Ta metoda łączy wcześniej skompilowany kod z emulacją wybranych usług systemowych. Zestaw funkcji i ich powiązania są dostosowane do jednej gry. W innym pliku wykonywalnym adresy, rozgałęzienia i importy mogą być inne.</p>

#### Od polecenia rysowania do klatki

<p>Logika gry określa, co wyświetlić. Warstwa graficzna przetwarza polecenia <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM i przygotowuje zasoby dla GPU. Shadery wykonują poszczególne obliczenia, na przykład przekształcają wierzchołki i wyznaczają kolory pikseli.</p>

<p>Pamięć podręczna pozwala ponownie wykorzystać przygotowane dane. Po zmianie układu GPU lub sterownika sprawdź w launcherze, czy shadery są gotowe. Ponowne przygotowanie shaderów nie usuwa zapisów gry.</p>
</details>

<details open><summary><strong>🎨 Translacja kodu <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM, przygotowanie shaderów i pamięć podręczna</strong></summary>

#### Inżynieria wsteczna i rekompilacja statyczna

<p>Inżynieria wsteczna pozwala zbadać, jak program współpracuje ze środowiskiem wykonawczym. Na przykład obsługa kontrolera zależy od tego, kiedy gra odczytuje dane wejściowe, w jakiej kolejności odczytuje stany przycisków i jaki jest zakres wartości poszczególnych osi.</p>

<p>Dekompilacja przedstawia instrukcje maszynowe w języku wyższego poziomu. Oryginalne nazwy, komentarze i struktura projektu mogą przy tym zniknąć. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified nie wymaga oryginalnych plików źródłowych studia, nie modyfikuje ich ani nie dołącza do pakietu.</p>

<p><picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified z wyprzedzeniem tłumaczy instrukcje <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> na język C i kompiluje kod dla architektury x64. Powstały kod realizuje logikę gry. Prawa do powielania, adaptacji i rozpowszechniania należy ocenić oddzielnie, nawet jeśli pakiet nie zawiera oryginalnego projektu źródłowego.</p>

<p>Uniwersalny emulator konsoli jest przeznaczony do obsługi wielu programów. To środowisko wykonawcze odtwarza wybrane usługi systemowe dla jednej gry. Launcher sprawdza, czy wydanie gry jest obsługiwane, przygotowuje pliki lokalne i przekazuje ustawienia profilu. Zmiana nazwy folderu innej gry nie zapewni jej zgodności.</p>

#### Jak działa

<p><a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a><strong>.</strong> <a href="https://github.com/TheLostPantheon"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon</a> i współtwórcy <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ opracowali statyczny rekompilator i środowisko wykonawcze.</p>

<p><strong>Rekompilacja.</strong> Podczas budowania programu rekompilator tłumaczy instrukcje <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> na kod źródłowy w języku C. Kompilator tworzy z niego plik wykonywalny dla systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. Tłumaczenia nie trzeba powtarzać przy każdym uruchomieniu.</p>

<p><strong>Przygotowanie na komputerze.</strong> Launcher sprawdza i rozpakowuje wybrane dane, przygotowuje bibliotekę i stosuje ustawienia aktywnego profilu. Tworzy pliki robocze, konfigurację i pamięć podręczną. Poziomy, tekstury i dźwięk nadal wymagają danych z Twojego egzemplarza gry.</p>

<p><strong>Podczas działania programu.</strong> Środowisko wykonawcze obsługuje wywołania systemowe, dane wejściowe i dźwięk. Wersja na PC korzysta z <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> i interfejsu <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> API. Wcześniejsze przygotowanie shaderów zmniejsza obciążenie podczas renderowania. Wydajność zależy od układu GPU, sterownika i rozdzielczości.</p>

#### Shadery, pamięć podręczna i gotowość do uruchomienia gry

<p><strong>Cel.</strong> Shadery opisują operacje wykonywane przez GPU podczas renderowania obrazu. Wcześniejsze przygotowanie znanych wariantów ogranicza ilość pracy przy pierwszym wyświetleniu sceny. Jest to proces niezależny od tłumaczenia instrukcji procesora.</p>

<p><strong>Sprawdzanie gotowości.</strong> Po sprawdzeniu gry i oprogramowania systemowego uruchom kompilację shaderów. Launcher sprawdzi wynik przygotowania i lokalnie zapisze informację o zakończeniu operacji. Poczekaj, aż przycisk „Graj” będzie dostępny. W razie przerwania operacji może być konieczne jej powtórzenie.</p>

<p><strong>Opóźnienia przy pierwszym uruchomieniu.</strong> Nawet po przygotowaniu shaderów sterownik może wymagać dodatkowego przetwarzania przy pierwszym wyświetleniu niektórych scen, zwłaszcza po aktualizacji lub wyczyszczeniu pamięci podręcznej.</p>

#### Jak przebiega kompilacja shaderów

<p><strong>Programy GPU.</strong> W przypadku obsługiwanych programów <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> tłumaczy instrukcje graficzne na <a href="https://www.khronos.org/spirv/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V</a>. W systemie <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows tę reprezentację pośrednią obsługuje moduł <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan®</a>. Wbudowane programy przetwarzania obrazu i shadery pochodzące z zasobów gry mają różne źródła.</p>

<p><strong>Przygotowanie potoków graficznych.</strong> Do wyświetlenia obiektu potrzebne są shadery i zgodny z nimi stan renderowania. Razem tworzą potok graficzny. Launcher przygotowuje znane kombinacje z wyprzedzeniem. Przy kolejnych uruchomieniach sterownik może ponownie wykorzystać wyniki wcześniejszej kompilacji.</p>

<p><strong>Co oznacza komunikat „Shadery gotowe”.</strong> Launcher porównuje listę znanych modułów z wynikami udanych kompilacji, osobno uwzględniając warianty pominięte przy wybranej skali. Sprawdza stan tworzenia potoków graficznych, błędy i lokalny plik warm.txt. Gotowość dotyczy tylko sprawdzonej konfiguracji.</p>

<p>Kiedy powtórzyć przygotowanie. Launcher zapisuje informacje o plikach wykonywalnych, liście shaderów i skali renderowania. Niektóre wpisy lokalne zawierają też ścieżki, rozmiary i daty modyfikacji plików. Sterownik może usuwać wpisy z pamięci podręcznej. Zamiast kopiować zapis stanu gotowości, przygotuj shadery na komputerze docelowym. Jeśli pojawi się ostrzeżenie o wersji, otwórz sekcję „Grafika” i wybierz <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR 3.1.6 lub 2.3.4, nawet jeśli efekt jest wyłączony. Zapisz zmiany i ponownie sprawdź gotowość shaderów.</p>
</details>

<details open><summary><strong>🧰 Narzędzia do kompilacji, czcionki i wersje składników</strong></summary>

#### Pochodzenie kodu i narzędzia programistyczne

<p>Wersja dla systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Skrypty w językach <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python</a> i <a href="https://learn.microsoft.com/powershell/"><picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell</a> koordynują przygotowanie danych i kompilację. <a href="https://llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM</a> i <a href="https://clang.llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Clang</a> z pakietu <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a> kompilują kod natywny. Powłoka napisana w <a href="https://learn.microsoft.com/en-us/dotnet/csharp/">C#</a> korzysta z <a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;.NET 8</a> i <a href="https://learn.microsoft.com/dotnet/desktop/winforms/"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows Forms</a>. <a href="https://developer.microsoft.com/microsoft-edge/webview2/"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> wyświetla lokalny interfejs utworzony w <a href="https://developer.mozilla.org/en-US/docs/Web/HTML"><picture><img src="../../../docs/marks/html5.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HTML</a>, <a href="https://developer.mozilla.org/en-US/docs/Web/CSS"><picture><img src="../../../docs/marks/css3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CSS</a> i <a href="https://developer.mozilla.org/en-US/docs/Web/JavaScript"><picture><img src="../../../docs/marks/javascript.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;JavaScript</a>.</p>

<p>Grafika i multimedia. Projekt korzysta z <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> i <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a> wykorzystuje opublikowany kod shaderów i tablice wyszukiwania. <a href="PLAYER.md#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR</a> korzysta z danych z wcześniejszych klatek. Obecna kompilacja obsługuje FSR 3.1.6 i 2.3.4 bez generowania dodatkowych klatek. W wykazie składników <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> wymieniono też dekodowanie multimediów za pomocą <a href="https://github.com/FFmpeg/FFmpeg"><picture><img src="../../../docs/marks/ffmpeg.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FFmpeg</a>, bibliotekę <a href="https://github.com/Thealexbarney/LibAtrac9"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9</a> i współczynniki <a href="https://github.com/vgmstream/vgmstream"><picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE‑VAG</a> z <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream. Zawartość pakietu zależy od platformy i kompilacji.</p>

<p><strong>Źródła i informacje licencyjne.</strong> Plik <a href="https://github.com/TheLostPantheon/nativ/blob/main/THIRD_PARTY.md"><code>THIRD_PARTY.md</code></a> projektu bazowego wymienia elementy pochodzące z <a href="https://github.com/Vita3K/Vita3K"><picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K</a>, bazy identyfikatorów <a href="https://github.com/vitasdk"><picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a> i bibliotek pomocniczych. <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL jest objęte licencją <a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a>, a <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9 licencją <a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a>. Dla każdego składnika sprawdź właściwą wersję, warunki i treść wymaganych informacji licencyjnych.</p>

#### Kroje pisma w launcherze, na przyciskach i w interfejsie HUD

<p><a href="https://fonts.google.com/specimen/Onest"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest</a><strong>.</strong> Główny interfejs korzysta z osadzonej w launcherze czcionki zmiennej <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest. Z tej samej rodziny korzystają niektóre nakładki. Oznaczenia klawiszy wykorzystują zestaw glifów przygotowany na podstawie <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest. © 2021 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest Project Authors. <a href="https://openfontlicense.org/open-font-license-official-text/"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1</a>.</p>

<p><strong>Czcionki systemowe.</strong> Identyfikatory wydań i niektóre wartości liczbowe są wyświetlane czcionką o stałej szerokości znaków, np. <a href="https://learn.microsoft.com/en-us/typography/font-list/consolas"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Consolas</a>, jeśli jest dostępna. Wśród czcionek zastępczych są <a href="https://learn.microsoft.com/en-us/typography/font-list/segoe-ui"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Segoe UI</a> i domyślna czcionka bezszeryfowa. System <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows może uzupełnić brakujące glify. Odwołanie do zainstalowanej rodziny czcionek nie daje prawa do rozpowszechniania jej plików.</p>

<p><a href="https://github.com/googlefonts/roboto-3-classic"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed</a> i <a href="https://github.com/Outfitio/Outfit-Fonts"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit</a>. W drzewie źródeł znajdują się warianty <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed z alfabetem łacińskim i cyrylicą dla interfejsu natywnego oraz krój <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit w materiałach identyfikacji wizualnej. Nie oznacza to, że każdy widok używa tych krojów. © 2011 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Project Authors. © 2021 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit Project Authors. Oba kroje są objęte licencją <picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1.</p>

<p><strong>Oryginalny interfejs gry.</strong> Na potrzeby niektórych podglądów HUD narzędzie do kompilacji odczytuje z zasobu gry fonts.gfx kontury glifów i wartości przesunięcia do następnego znaku zapisane pod wewnętrzną nazwą <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Helvetica Medium Condensed. To odrębne źródło, którego nie obejmują otwarte licencje czcionek launchera. Użycie i publikację tych próbek należy ocenić osobno.</p>

#### Wersje komponentów i warunki ich użycia

<p><strong>Narzędzia do kompilacji.</strong> Zestaw narzędzi <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a> zawiera <a href="https://llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM</a>/Clang, <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python 3.14</a> i <a href="https://github.com/libffi/libffi"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;libffi</a>. W tym miejscu podano informacje licencyjne dotyczące pakietów programistycznych, w tym licencji <a href="https://www.apache.org/licenses/LICENSE-2.0"><picture><img src="../../../docs/marks/apache.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apache 2.0</a> z wyjątkami <picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM. Uruchomienie skompilowanej aplikacji nie wymaga osobnego instalowania tych narzędzi.</p>

<p>Powłoka dla systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Kompilacja x64 korzysta z <a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft <picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> 8.0.34 i <a href="https://developer.microsoft.com/microsoft-edge/webview2/">Microsoft Edge <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> SDK 1.0.4370.26. SDK łączy powłokę z interfejsem. Zainstalowane środowisko <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution">WebView2 Runtime</a> aktualizuje się osobno i może mieć inną wersję. Wersje składników i treść licencji znajdziesz w <a href="Notices.md">informacjach o składnikach</a>.</p>

<p><a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> © 1999–2026 <a href="https://www.7-zip.org/license.txt">Igor Pavlov</a>. Ta informacja dotyczy zewnętrznego archiwizatora <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip 26.05. Większość kodu jest objęta licencją <a href="https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html"><picture><img src="../../../docs/marks/gnu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GNU LGPL</a>, a niektóre części licencją <a href="https://opensource.org/license/bsd-3-clause"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;BSD 3-Clause</a>. Części kodu podlegają ograniczeniom <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;unRAR, w tym ograniczeniu dotyczącemu tworzenia zgodnego kompresora <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Jeśli masz inną wersję, sprawdź jej plik License.txt.</p>

<p><strong>Obrazy, kompresja i dźwięk.</strong> Drzewo źródeł zawiera biblioteki <a href="https://github.com/nothings/stb"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image</a> i <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image_write do odczytu i zapisu obrazów, dostępne na licencji <a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a> lub na zasadach domeny publicznej. Informacja licencyjna <a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a> 1.3.1 zawiera warunki określone przez autorów (Jean-loup Gailly i Mark Adler). Współczynniki <a href="https://github.com/vgmstream/vgmstream"><picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE-VAG</a> z projektu <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream są używane na licencji <a href="https://opensource.org/license/isc"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ISC</a>.</p>
</details>

---

<sub>[↑ Wróć do materiałów o projekcie](README.md#materiały-o-projekcie) · [Wszystkie poradniki](README.md) · [Uzyskaj pomoc](../SUPPORT.md#rozwiązania-według-objawów)</sub>
