# Od własnej kopii gry na PS Vita do pierwszego uruchomienia

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Wybierz język</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Installation.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Installation.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Installation.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Installation.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Installation.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Installation.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Installation.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Installation.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#pierwsze-kroki"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Wszystkie poradniki</a> › <a href="README.md#pierwsze-uruchomienie">🎮 Pierwsze uruchomienie</a></sub></p>

📦 [Windows x64 · 0.0.1](https://github.com/VasyanVC/Reclassified/releases) · [src · 0.0.2](https://github.com/VasyanVC/Reclassified/tree/main/src) · [Kod źródłowy i kompilacja](../../../src/BUILD.txt) · [GPL-3.0-only](../../../LICENSE)

<details>
<summary>🔧 0.0.2 · RecompLauncher Easy Setup · Pliki i etapy kompilacji</summary>

W folderze src znajduje się kod programu uruchamiającego, rekompilatora i środowiska wykonawczego. Pełna kompilacja wymaga dodatkowych zależności i plików lokalnych. Repozytorium nie zawiera gry, oprogramowania systemowego ani kluczy.

Do zbudowania wersji testowej 0.0.2 potrzebne jest także oryginalne archiwum ZIP wersji 0.0.1 dla Windows. Zawiera ono zasoby i skompilowane pliki wykonywalne.

W programie [RecompLauncher](https://recomplauncher.com/sdk) otwórz **Easy Setup** dla Reclassified 0.0.2 i wybierz folder podstawowej wersji gry. Opcjonalnie wskaż oddzielny folder aktualizacji 1.02 dla tego samego regionu oraz oficjalne oprogramowanie systemu PS Vita 3.74 w postaci oryginalnego pliku PUP lub zweryfikowanego folderu systemowego.

Poczekaj na potwierdzenie importu. RecompLauncher importuje wybrane pliki jednorazowo podczas przygotowania. Wybierz **Play**, aby otworzyć Reclassified. Jeśli pominięto oprogramowanie systemowe, dodaj je w Reclassified. Przygotuj shadery i uruchom grę.

Możesz otworzyć Reclassified.exe bezpośrednio bez instalowania programu RecompLauncher. Po uruchomieniu bezpośrednim lub wybraniu **Skip Easy Setup** zaimportuj pliki ręcznie w ustawieniach instalacji gry. W Reclassified nie trzeba wskazywać folderu instalacyjnego programu RecompLauncher.

**Jeśli po wybraniu Play pojawi się komunikat, że gra jest już uruchomiona**, zamknij drugie okno Reclassified i spróbuj ponownie. W nowej bibliotece bez aktualizacji zostanie zainstalowana wersja 1.00. Jeśli aktualizacja 1.02 dla tego regionu jest już zainstalowana, ponowny import samej gry podstawowej jej nie usunie.

Zachowaj całą instalację Reclassified wraz z danymi. Przy uruchomieniu bezpośrednim dane trafiają do folderu `Data`, a przez [RecompLauncher](https://recomplauncher.com/sdk) do folderu `recompdata`. Profile nie są automatycznie przenoszone między tymi folderami.

Obecność w katalogu [RecompLauncher](https://recomplauncher.com/sdk) nie została jeszcze potwierdzona.

📄 [recomplauncher.json](../../../src/recomplauncher.json) · [src/NOTICE.txt](../../../src/NOTICE.txt)

</details>

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Powiązane tematy w launcherze</strong></summary>

Otwórz informacje w launcherze i wybierz sekcję lub skorzystaj z poniższych linków, by przeczytać te same tematy tutaj.

- 🚀 **<a href="../../../docs/guide/pl.md#01-przegląd-i-pierwsze-kroki">01 Przegląd i pierwsze kroki</a>** — <a href="../../../docs/guide/pl.md#przed-pierwszym-uruchomieniem">Przed pierwszym uruchomieniem</a>
- 📦 **<a href="../../../docs/guide/pl.md#03-konfiguracja-i-uruchomienie">03 Konfiguracja i uruchomienie</a>** — <a href="../../../docs/guide/pl.md#pierwsze-uruchomienie-i-personalizacja">Pierwsze uruchomienie i personalizacja</a> · <a href="../../../docs/guide/pl.md#twoja-kopia-gry-i-oprogramowanie-systemowe">Twoja kopia gry i oprogramowanie systemowe</a> · <a href="../../../docs/guide/pl.md#pobieranie-i-instalowanie-oprogramowania-systemowego">Pobieranie i instalowanie oprogramowania systemowego</a> · <a href="../../../docs/guide/pl.md#shadery-pamięć-podręczna-i-gotowość-do-uruchomienia-gry">Shadery, pamięć podręczna i gotowość do uruchomienia gry</a>

</details>

> [!IMPORTANT]
> Ten poradnik dotyczy wersji launchera dla systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Archiwum ZIP z dokumentacją nie zawiera instalatora. Potrzebujesz własnej, legalnie kupionej kopii oryginalnej gry na <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita oraz [oficjalnego oprogramowania systemowego](#4-skonfiguruj-oprogramowanie-systemowe). Jeśli używasz aktualizacji, jej identyfikator musi być zgodny z identyfikatorem podstawowej wersji gry.<br>[Wydania](https://github.com/VasyanVC/Reclassified/releases) · **Reclassified 0.0.1 · Windows x64**

[Otwórz listę kontrolną dla swojego wydania](Setup.md) · [Wybierz metodę importu](Setup.md#metody-importu) · [Zgłoś problem z konfiguracją](../SUPPORT.md#zgłoszenia-dotyczące-konfiguracji)

[Wymagania](#wymagania) · [Pierwsze uruchomienie](#pierwsze-uruchomienie) · [Import](#3-importuj-grę) · [Oprogramowanie systemowe](#4-skonfiguruj-oprogramowanie-systemowe) · [Kolejne uruchomienie](#rozpoczęcie-kolejnej-sesji) · [Aktualizacje](#aktualizacje)

[Lista kontrolna offline i weryfikacja plików](Setup.md#utwórz-listę-kontrolną-dla-swojego-wydania)

## Wymagania

Gra działała na wszystkich konfiguracjach sprzętowych sprawdzonych przez twórcę. Komputer użyty do pomiarów wydajności w systemie <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows miał 16 GB pamięci RAM.

🔎 **[8 GB RAM](ROADMAP.md#4-zmierz-wydajność-na-komputerze-z-8-gb-ram)** · Gra nie była jeszcze testowana na komputerze z 8 GB pamięci RAM. Pamięć karty graficznej jest liczona osobno.

| Pozycja | Obecna konfiguracja testowa |
| --- | --- |
| System | <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. W poradniku launchera zalecamy system <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 z zainstalowanymi aktualizacjami. |
| Launcher | **W zestawie** · <a href="https://dotnet.microsoft.com/"><picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> · <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> · <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python</a> · <picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip |
| Grafika | <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan za pośrednictwem <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU. Nadal ustalamy minimalne wymagania dotyczące GPU i pamięci VRAM. |
| Gra | Własna kopia odpowiedniego wydania gry na <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita w wersji 1.00. Do zwykłej rozgrywki wystarczy podstawowa wersja gry. Tryb [treningowy offline](Profiles.md#trening-offline-i-lokalne-wyniki) wymaga oficjalnej aktualizacji 1.02 z tym samym identyfikatorem gry. |
| Oprogramowanie systemowe | Oficjalne oprogramowanie systemowe <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita. Docelowo wersja 3.74 lub nowsza. Obecna kompilacja obsługuje tylko wersję 3.74. |
| Import | Folder gry lub samodzielny plik PKG. Wersja przenośna zawiera program <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> do obsługi archiwów ZIP, 7z i RAR. |

### Porównaj swój komputer ze sprzętem testowym

Laptop testowy z systemem <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro ma procesor <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, 16 GB pamięci RAM i dwa układy graficzne. Sprawdź, z którego GPU korzystała gra, zanim porównasz liczbę klatek na sekundę.

| Twoja konfiguracja | Najbardziej zbliżony test | Co sprawdzić |
| --- | --- | --- |
| 🔋 Zintegrowany <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon przy zasilaniu bateryjnym | [Początki dziesięciu misji](Performance.md#testy-kampanii-na-karcie-radeon) | Porównuj wyniki z tej samej misji i przy tym samym trybie zasilania. |
| 🔌 Zintegrowany <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon przy zasilaniu sieciowym | [Misje 1 i 7](Performance.md#powtórne-testy-przy-zasilaniu-sieciowym) | Porównuj próby w obrębie tego samego wiersza. W teście z zasilaniem bateryjnym punkt odniesienia był inny. |
| 💻 <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GeForce RTX 4060 Laptop GPU · 8 GB VRAM | [Operacja 1](Performance.md#operacja-1) | W tym wcześniejszym teście użyto innej kompilacji i innego przedziału pomiarowego. |
| 🔎 8 GB pamięci RAM | [Test na tym sprzęcie dopiero przed nami](ROADMAP.md#4-zmierz-wydajność-na-komputerze-z-8-gb-ram) | Planujemy przetestować czterordzeniowy, ośmiowątkowy CPU i GPU z 4 GB pamięci VRAM. Nie ma jeszcze szacunkowych danych o liczbie FPS. |

<sub>Masz inny sprzęt? [Porównaj wyniki dwóch prób na swoim komputerze](Comparison.md#porównaj-wyniki-dwóch-prób). Zachowaj tę samą misję, ustawienia i tryb zasilania.</sub>

### Platformy

[🗺️ Etapy rozwoju](ROADMAP.md#kolejność-prac-nad-wersjami-na-poszczególne-platformy) · [📊 Wyniki testów w systemie <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](Performance.md) · [🛟 Pomoc w konfiguracji](../SUPPORT.md#zgłoszenia-dotyczące-konfiguracji)

| Platforma | Dostępność |
| --- | --- |
| <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Windows x64** | 0.0.1 · Zalecamy <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11. Planujemy zapewnić zgodność z <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10 22H2. |
| <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Linux x86‑64** | Prace planujemy równolegle z wersją na <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Androida i obsługą modów. Pierwsze testy zamierzamy przeprowadzić w <picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS z <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. Nie sprawdziliśmy jeszcze działania pod <picture><img src="../../../docs/marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine ani <picture><img src="../../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Protonem. |
| <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Android** | [Prace planujemy równolegle z wersją na <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux i obsługą modów](ROADMAP.md#11-zaplanuj-przeniesienie-gry-na-system-android). Nie ustaliliśmy jeszcze listy obsługiwanych urządzeń ani minimalnych wymagań. |
| <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**macOS · Apple Silicon** | Wersję na <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS planujemy na kolejny etap razem z Vita Sync. Pierwszym celem jest <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mac z układem M1 i obsługą <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal. Obecny plan nie obejmuje komputerów Mac z procesorami <picture><img src="../../../docs/marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel. |
| <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Nintendo Switch** | Po wersji na <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS planujemy wersję na oryginalną konsolę. Podpowiedzi przycisków <picture><img src="../../../docs/marks/nintendo.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo na PC nie wymagają wersji konsolowej. |
| <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Wii U** | [Wstępna propozycja](ROADMAP.md#możliwość-przeniesienia-gry-na-wii-u). Po etapie prac nad wersją na <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch możemy rozważyć przeniesienie gry na tę konsolę. |

<details open><summary><strong>🖥️ Konfiguracja sprzętu i czasy klatek w systemie <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows</strong></summary>

#### Platformy i wymagania

31 grudnia 2026 r. ukazała się pierwsza wersja <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> dla systemu <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 (0.0.1). Zalecamy <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 11 x64. Zgodność z <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 10 22H2 wymaga potwierdzenia. Potrzebna jest karta graficzna ze sterownikiem <picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. Pozostają testy na świeżej instalacji <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 10 oraz na komputerze z 8 GB pamięci RAM.

<p>W pierwszym etapie planujemy tworzyć modyfikacje równolegle z wersjami na systemy <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux x86‑64 i <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android.</p>

<p>W kolejnym etapie planujemy prace nad wersją na <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS i integracją z Vita Sync. Następnie zamierzamy przenieść grę na pierwszą konsolę <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a>. Później być może powstanie wersja na <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U.</p>

<p>Tryb wieloosobowy nie jest jeszcze dostępny. Jego premierę planujemy na 2027 rok.</p>

[Etapy rozwoju](ROADMAP.md#kolejność-prac-nad-wersjami-na-poszczególne-platformy) · [Tryb wieloosobowy](ROADMAP.md#tryb-wieloosobowy)

Na stronie <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a> w sekcji Assets wybierz <code>Reclassified-0.0.1-Windows-x64.zip</code>. Archiwa Source code nie zawierają gotowego do uruchomienia launchera.

<p>Te konfiguracje są przeznaczone do testów. Minimalne wymagania, liczba klatek na sekundę i daty wydania nie są jeszcze potwierdzone. Nie kupuj sprzętu wyłącznie na podstawie tych szacunków.</p>

<p><strong>Etap 1.</strong> W systemie <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux sprawdzimy kompilację shaderów, dźwięk i sterowanie. Porównamy czasy renderowania klatek z wynikami w systemie <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows w tej samej misji. Na platformie <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android zaczniemy od sprawdzenia uruchamiania gry i stabilności podczas dłuższych sesji. Lista obsługiwanych urządzeń jest jeszcze otwarta.</p>

<p><strong>Etap 2.</strong> W systemie <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS porównamy wydajność <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal na urządzeniach z 8 i 16 GB pamięci zunifikowanej. W przypadku <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita Sync sprawdzimy przenoszenie postępów między urządzeniami oraz obsługę konfliktów między zapisami gry.</p>

<p><strong>Etap 3.</strong> Na pierwszym modelu <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch porównamy tryb przenośny z grą na telewizorze. Sprawdzimy zużycie pamięci, jakość obrazu i reakcję na polecenia. Po tym etapie zdecydujemy, czy przygotować wersję na <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U.</p>

#### Sprzęt dla Windows

<p>Zalecamy <a href="https://www.microsoft.com/windows/windows-11"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 x64</a>. W przypadku <a href="https://learn.microsoft.com/en-us/windows/release-health/status-windows-10-22H2"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10</a> docelową wersją jest 22H2 x64. Samo otwarcie launchera nie sprawdza działania grafiki w grze.</p>

Archiwum ZIP zawiera <picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET, <picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2, <picture><img src="../../../docs/marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python i <picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip. Nie trzeba ich instalować oddzielnie. Wymagane są <picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 i zgodny sterownik <picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. Przetestowano tylko wybrane konfiguracje.

<p>Dotychczasowe pomiary w systemie <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows wykonano na komputerze z 16 GB pamięci RAM. Testy z 8 GB są dopiero w planach. Pamięć karty graficznej jest liczona osobno.</p>

<p>Projekt przetestowaliśmy na laptopie z systemem <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro, procesorem <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Ryzen 5 7535HS, 16 GB RAM i kartą <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NVIDIA GeForce RTX 4060 Laptop GPU z 8 GB VRAM.</p>

<p>Na potrzeby testu słabszego komputera przewidujemy konfigurację z 4 rdzeniami, 8 wątkami, 8 GB RAM i 4 GB VRAM. Nie potwierdziliśmy jeszcze, czy na takim sprzęcie można utrzymać stałe 30 lub 60 FPS.</p>

<p>Zarezerwuj miejsce na rozpakowaną grę, aktualizację, oprogramowanie systemowe, pamięć podręczną shaderów i profile. Podczas importu na dysku mogą jednocześnie znajdować się archiwum i rozpakowane pliki. Przed rozpakowaniem sprawdź ilość wolnego miejsca na dysku.</p>

#### Wydajność i czas klatki

<p>Zacznij od 30 FPS i niskiej rozdzielczości renderowania. Na jedną klatkę przypada około 33,3 ms przy 30 FPS lub 16,7 ms przy 60 FPS. Średnia liczba klatek na sekundę może ukryć chwilowe zacięcia.</p>

<p>W sekcji „Monitorowanie” wybierz „Odstępy między klatkami”. Po przygotowaniu shaderów pokonaj tę samą trasę dwa razy, zachowując tryb zasilania, rozdzielczość i ustawienia VSync.</p>

<p>Jeśli spada liczba klatek na sekundę, zmniejsz rozdzielczość renderowania o jeden stopień. Osobno sprawdź wygładzanie krawędzi. Jeśli to nie pomoże, przywróć poprzednią jakość i sprawdź procesy w tle oraz tryb zasilania.</p>
</details>

<details open><summary><strong>🗓️ Planowane i rozważane wersje na inne platformy</strong></summary>

#### Plan testów na Linuksie

<p>Plan testów obejmuje <a href="https://ubuntu.com/about/release-cycle"><picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS</a> x86‑64, 16 GB RAM i GPU ze sterownikiem <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. Porównamy tę konfigurację z systemem <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, a obsługę innych dystrybucji sprawdzimy osobno.</p>

<p>Planujemy zachować <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> i <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. Osobno przetestujemy sterowniki <a href="https://docs.mesa3d.org/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mesa</a> i sterowniki producentów. Sprawdzimy kompilację shaderów, dźwięk, sterowanie i odstępy między klatkami.</p>

<p>Trzeba dostosować okno launchera, ścieżki profili i blokady plików. Nie sprawdziliśmy jeszcze działania gry w <picture><img src="../../../docs/marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine ani w <picture><img src="../../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Protonie.</p>

#### Android

<p>Prace nad wersją na <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Androida planujemy równolegle z wersją na <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux i obsługą modów. Nie ma jeszcze kompilacji ani listy zgodnych urządzeń.</p>

#### macOS i Apple Silicon

<p>Pierwsze testy planujemy na komputerze <a href="https://support.apple.com/en-us/111883"><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MacBook Air (M1, 2020)</a> z systemem <a href="https://support.apple.com/en-sg/120282"><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS Sequoia 15</a>. Porównamy modele z 8 i 16 GB pamięci zunifikowanej, zaczynając od modelu z 16 GB. Minimalna wersja systemu <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS nie została jeszcze ustalona.</p>

<p>Do natywnego uruchomienia gry na układach <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apple Silicon potrzebna jest kompilacja <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM64. Planujemy użyć <a href="https://developer.apple.com/metal/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal</a> i tłumaczyć shadery z formatu <a href="https://www.khronos.org/spirv/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V</a> na język <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal Shading Language. Nie przenoś pamięci podręcznej shaderów z wersji dla systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.</p>

<p>CPU i GPU współdzielą pamięć. Sprawdzimy przesyłanie tekstur, obciążenie pamięci i regularność wyświetlania klatek po rozgrzaniu sprzętu. Obecny plan nie obejmuje komputerów Mac z procesorami <picture><img src="../../../docs/marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel.</p>

<p>Równolegle z pracami nad wersją na <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS planujemy dodać synchronizację przez Vita Sync. Ta funkcja nie jest jeszcze dostępna.</p>

#### Oryginalna konsola Nintendo Switch

<p>Po etapie prac nad wersją na <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS planujemy przenieść grę na konsolę <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a> pierwszej generacji. Wersja konsolowa nie jest jeszcze dostępna. Po testach określimy wymaganą wersję oprogramowania systemowego, ilość potrzebnego miejsca na dysku i docelową liczbę klatek na sekundę.</p>

<p>Najpierw ocenimy ograniczenia pamięci, grafikę i sterowanie, a potem porównamy działanie gry w trybie przenośnym i trybie TV. Zgodność nie jest jeszcze potwierdzona.</p>

<p>Opcja <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console zmienia symbole przycisków w podpowiedziach na PC. Jeśli podłączasz <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con lub <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Pro Controller do komputera, użyj wersji na PC.</p>

#### Wii U

<p>Po etapie prac nad wersją na <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch możemy rozważyć wersję na <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U. Nie zaplanowano jeszcze prac nad nią.</p>
</details>

## Pierwsze uruchomienie

### 📦 Wersja przenośna 0.0.1

Rozpakuj całe archiwum do folderu, w którym możesz zapisywać pliki. Uruchom plik <code>Reclassified.exe</code> znajdujący się obok folderu <code>App</code>. Archiwum ZIP z kodem źródłowym na <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub</a>ie nie zawiera gotowego do uruchomienia launchera.

Domyślnie folder <code>Data</code> zawiera profile, zapisy gry, ustawienia, bibliotekę i pamięć podręczną shaderów. Przed przeniesieniem danych zamknij grę i launcher. Skopiuj cały folder Reclassified i zachowaj oryginał, dopóki nie sprawdzisz postępów w nowej lokalizacji.

👤 [Przenoszenie profilu](Profiles.md) · 🛟 [Pomoc przy uruchamianiu](../SUPPORT.md) · [Pliki gry](#3-importuj-grę) · [Oprogramowanie systemowe](#4-skonfiguruj-oprogramowanie-systemowe) · [Shadery i uruchamianie gry](#5-sprawdź-pliki-i-rozpocznij-grę)

1. **Utwórz profil.** Wybierz awatar i język interfejsu. Pseudonim musi mieć 10–24 znaki bez spacji. Dozwolone są wyłącznie litery (A–Z, a–z), cyfry (0–9) i symbole (`! ? . _ -`). Użyj co najmniej jednej wielkiej litery, jednej cyfry i jednego z tych symboli. Kreator na bieżąco zapisuje postępy. [Wznów przerwaną konfigurację](Profiles.md#wznów-konfigurację-profilu).

   Launcher wyświetla tytuły okien wyboru plików i folderów w języku interfejsu. Standardowe przyciski, takie jak „Otwórz” i „Anuluj”, pochodzą z systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, więc ich język może być inny.
2. Ekran, grafika, dźwięk, sterowanie i HUD są już skonfigurowane w pierwszym profilu. Pole „<strong>Przejdź do przygotowania gry</strong>” pojawia się tylko przy tworzeniu pierwszego profilu. Domyślnie jest niezaznaczone. Wybierz „Dalej”, aby sprawdzić lub zmienić ustawienia w krokach 2–6. Aby przejść od razu do kroku 7 z tymi samymi ustawieniami, najpierw zaznacz to pole.
3. **Otwórz sekcję „Przygotowanie gry”.** Wybierz grę i oprogramowanie systemowe w dowolnej kolejności. Potwierdź wykryty identyfikator gry, wskaż jeden z dostępnych języków i kliknij „Sprawdź i zastosuj”. Podczas pierwszej konfiguracji przycisk „Dalej” również zatwierdza wybór.
4. **Dokończ tworzenie profilu.** Wybierz „Dalej”, zapoznaj się z sekcjami „Kody” i „Informacje”, a następnie wybierz „Utwórz profil”.
5. **Przygotuj shadery.** Jeśli pojawi się taka prośba, na ekranie głównym wybierz opcję „Kompilacja shaderów” pod przyciskiem „Graj”. Aktualizacja sterownika lub wyczyszczenie pamięci podręcznej może wymagać ponownej kompilacji.
6. **Potwierdź aktywny profil i wydanie.** [Jeśli przycisk „Graj” pozostaje nieaktywny](../SUPPORT.md#dlaczego-opcja-graj-jest-niedostępna), sprawdź dwie pozycje dotyczące przygotowań pod tym przyciskiem.

### Od czego zacząć

<details><summary>Mam folder, plik PKG lub archiwum</summary>

Dla nowego wydania wybierz podstawową wersję gry i opcjonalnie aktualizację dla tego samego regionu. Pliki możesz wskazać w dowolnej kolejności. Jeśli dołączysz plik PUP, launcher najpierw zainstaluje oprogramowanie systemowe. Podstawową wersję gry zainstaluje przed pasującą do niej aktualizacją. Tryb treningowy wymaga wersji 1.02 tego wydania.

Jeśli wydanie jest już zainstalowane, [przełącz się na nie bez ponownego importu](#5-sprawdź-pliki-i-rozpocznij-grę). W przypadku folderu wskaż katalog zawierający <code>sce_sys</code>. Pojedynczego pliku PKG nie trzeba pakować do archiwum ZIP. W jednym archiwum umieść tylko jedno wydanie. Może ono zawierać podstawową wersję gry, odpowiednią aktualizację lub obie te pozycje. [Sprawdź układ plików i ograniczenia](#3-importuj-grę).

Aby zaimportować grę i aktualizację razem, wybierz folder zawierający <code>app0</code> i <code>patch0</code>. Oba muszą mieć ten sam identyfikator gry (Title ID). Ponowny import folderu <code>app0</code> zachowuje aktualizację 1.02 zainstalowaną dla danego identyfikatora gry. Aby uruchomić wersję 1.00 osobno, rozpakuj ZIP do nowego, pustego folderu i zaimportuj tam tylko <code>app0</code>. Przed zmianą wersji zamknij grę i utwórz kopię zapasową folderu [<picture><img src="../../../docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md).

> W wersji 0.0.2 w ustawieniach gry wybierz opcję Folder i wskaż folder nadrzędny jednego wydania. Program odczyta pliki `sce_sys/param.sfo` z podfolderów, aby rozpoznać grę, aktualizację, region i wersje. Do uruchomienia wersji 1.00 wystarczy gra podstawowa. Po potwierdzeniu importu gra jest zapisana w bibliotece. Do grania nie potrzebujesz już oryginalnej kopii. Możesz usunąć pliki źródłowe lub obraz gry spoza folderu instalacyjnego. Zachowaj kopię zapasową na wypadek ponownej instalacji. Zachowaj całą instalację wraz z folderem Data przy uruchomieniu bezpośrednim lub recompdata przy uruchomieniu przez RecompLauncher.
>
> `app/PCSB00232` + `patch/PCSB00232`

</details>

<details><summary>Mam kopię zapasową lub samą aktualizację</summary>

Zachowaj kopię zapasową z programu Content Manager na wypadek konieczności przywrócenia danych. Launcher nie może jej bezpośrednio zaimportować. Aktualizacja 1.02 wymaga też podstawowej wersji 1.00 o tym samym identyfikatorze gry. [Ustal wydanie](Editions.md) · [Sprawdź wymagania dotyczące kopii gry](#2-przygotuj-kopię-na-własny-użytek).

</details>

<details><summary>Mam grę, ale potrzebuję jeszcze oprogramowania systemowego konsoli <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita</summary>

Przy pierwszej instalacji pobierz oprogramowanie systemowe <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PS Vita</a> 3.74 ze strony <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> lub wybierz oryginalny plik PUP. W wersji 0.0.2 użyj opcji "Folder 3.74" tylko wtedy, gdy masz rozpakowane pliki z poprzedniej instalacji. Launcher sprawdza rozmiar i sumę SHA-256 pliku PUP albo plik wersji i dwa moduły w folderze.

</details>

## 1 Ustal, które wydanie gry posiadasz

[Porównaj identyfikatory i języki gry](Editions.md)

Sprawdź identyfikator gry na karcie lub w metadanych zainstalowanej aplikacji. Oba foldery muszą mieć ten sam identyfikator. Podstawowa wersja to 1.00, a obsługiwana opcjonalna aktualizacja to 1.02. Sama aktualizacja nie wystarczy do uruchomienia gry. Najpierw wybierz wydanie według identyfikatora, potem język. PCSB00213 i PCSB00232 zawierają różne zestawy języków, choć oba wydania są europejskie.

## 2 Przygotuj kopię na własny użytek

Użyj własnej kopii gry. Wybierz metodę eksportu dozwoloną w Twoim systemie i miejscu zamieszkania. Zachowaj osobną kopię zapasową zapisów gry.

- **Kopia zapasowa z konsoli.** Podłącz konsolę <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita do komputera PC z zainstalowanym programem Content Manager Assistant. Wybierz Content Manager → Copy Content → <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita System to PC → Applications, zaznacz grę, jeśli jest na liście, i skopiuj ją. Sprawdź instrukcje firmy <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony dotyczące [przenoszenia aplikacji](https://manuals.playstation.net/document/en/psvita/cm/app_pc.html) i [tworzenia kopii zapasowych](https://manuals.playstation.net/document/en/psvita/cm/backup_pc.html). Ta kopia służy do odzyskiwania danych. Launcher nie obsługuje importu kopii z programu Content Manager.
- **Kopia w folderze.** Jeśli masz już autoryzowany dostęp do czytelnych plików gry na konsoli <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita, znajdź folder gry w `gro0:app` dla karty lub w `ux0:app` dla zainstalowanej gry. Skopiuj cały folder do nowego katalogu na komputerze, zachowując nazwy i strukturę plików. Jeśli jest zainstalowana aktualizacja, osobno skopiuj odpowiedni folder z `ux0:patch`. Przed odłączeniem urządzenia sprawdź, czy przesyłanie się zakończyło. Układ katalogów konsoli <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita opisuje [skrócony przewodnik <picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K](https://vita3k.org/quickstart). Instalator Vita3K obsługuje inne formaty niż ten launcher.
- **Istniejący pakiet.** Jeśli masz już zgodny plik PKG z autoryzowanego źródła, wskaż go bezpośrednio. Launcher nie pobiera gry, aktualizacji ani brakujących licencji. Zaszyfrowane kopie zapasowe, niekompletne kopie gry i zmodyfikowane pliki wykonywalne mogą nie przejść weryfikacji. Zmiana nazwy lub spakowanie ich do archiwum ZIP nie zapewni zgodności.

Przykład dla wydania <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;amerykańskiego. Wybierz każdy folder, który bezpośrednio zawiera `sce_sys`. Zachowaj oryginały poza biblioteką, do której launcher zapisuje pliki.

```text
Base/PCSE00097/
  sce_sys/param.sfo
  eboot.bin
  build.psa
  …
Update/PCSE00097/
  sce_sys/param.sfo
  …
```

## 3 Importuj grę

Utwórz profil lokalny. Otwórz sekcję „Przygotowanie gry” i wybierz „Folder” lub „Pakiet”. Jeśli podstawowa wersja gry i aktualizacja są osobno, możesz je wybrać w dowolnej kolejności. We wspólnym archiwum przechowuj je w oddzielnych katalogach. Zmiana identyfikatora gry kasuje poprzedni wybór źródła. Przed zaakceptowaniem wyboru launcher odczytuje lokalne metadane i sprawdza identyfikator oraz wersję gry. Użyj podstawowej wersji 1.00 i opcjonalnie aktualizacji 1.02. Pomyślna weryfikacja na tym etapie nie gwarantuje zgodności pliku wykonywalnego ani wszystkich zasobów.

Wersja przenośna zawiera program <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> do obsługi archiwów ZIP, 7z i RAR. Umieść w archiwum najwyżej jedną podstawową wersję gry i jedną zgodną aktualizację. Jeśli archiwum zawiera nieobsługiwaną wersję lub drugą grę, launcher odrzuci cały wybór. Importer odrzuca zduplikowane ścieżki i zaszyfrowane wpisy. **0.0.1** · Zagnieżdżone archiwa rozpakuj osobno. Samodzielnego pliku PKG nie trzeba pakować do archiwum. **0.0.2** · Archiwa ZIP, 7z i RAR mogą być zagnieżdżone na dwóch poziomach. Jeden import obejmuje maksymalnie 16 archiwów, 50 000 wpisów i łącznie 8 GiB danych po rozpakowaniu.

**Jeśli nie można otworzyć archiwum <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR**, przetestuj je w programie <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip i sprawdź identyfikator oraz wersję każdej pozycji. Launcher rozpoznaje już zwykłe wpisy <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 z pustymi polami odsyłaczy. Jeśli archiwum przejdzie test, a launcher nadal je odrzuca, [zgłoś problem z konfiguracją](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml). Podaj wersję programu <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip oraz rozmiar danych po rozpakowaniu. Nie udostępniaj nazw plików, ścieżek ani danych gry.

### Sprawdzanie ilości miejsca potrzebnego do rozpakowania archiwum

📦 **Przed importem** · Otwórz archiwum w programie <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip i zaznacz wszystkie pozycje na najwyższym poziomie. Odczytaj łączny rozmiar danych po rozpakowaniu w bajtach z kolumny „Rozmiar”. Kolumna „Rozmiar po spakowaniu” podaje wielkość danych po kompresji, więc może zaniżać potrzebną ilość miejsca.

| Co sprawdzić | Ograniczenie lub wymóg |
| --- | --- |
| Zawartość archiwum | Do 50 000 wpisów i 8 GiB po rozpakowaniu (8 589 934 592 bajtów). Większa ilość wolnego miejsca na dysku nie podnosi żadnego z tych limitów. |
| Dysk z folderem tymczasowym | Rozmiar po rozpakowaniu plus 256 MiB. Archiwum o rozmiarze 3 GiB po rozpakowaniu wymaga 3 328 MiB miejsca na pliki tymczasowe. |
| Dysk z biblioteką | Zostaw dodatkowe miejsce na zainstalowaną grę i aktualizacje. Jeśli oba foldery znajdują się na jednym dysku, uwzględnij jednocześnie miejsce potrzebne na oba. [Zobacz wyniki pomiarów](Performance.md#dane-na-dysku-lokalnym). |

[Oblicz miejsce na pliki tymczasowe w serwisie <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](Setup.md#utwórz-listę-kontrolną-dla-swojego-wydania) · Wybierz Archive i wpisz tylko liczbę bajtów po rozpakowaniu. W powyższym przykładzie wpisz `3221225472`. Kalkulator nie ma dostępu do archiwum ani do żadnego z dysków.

## 4 Skonfiguruj oprogramowanie systemowe

Użyj niezmodyfikowanego, oficjalnego pliku PUP firmy <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified obsługuje obecnie tylko wersję 3.74. Docelowo ma to być wersja 3.74 lub nowsza. Planujemy dodawać obsługę kolejnych wersji po ich zweryfikowaniu.

| Plik | Wynik |
| --- | --- |
| Oryginalny plik PUP firmy <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony w wersji 3.74 | Akceptowany, jeśli zgadzają się nagłówek, rozmiar i suma <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. Przed instalacją launcher ponownie sprawdza plik lokalny. |
| 📂 **Folder 3.74** · 0.0.2 | Wskaż rozpakowany folder 3.74 z poprzedniej instalacji. Jeśli masz tylko plik PUP, wybierz go bezpośrednio. `Data/Library/firmware/3.74` · `recompdata/Library/firmware/3.74` |
| Nowsza wersja od <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony | Poczekaj na kompilację launchera z wyraźnie wskazaną obsługą tej wersji. Sam wyższy numer wersji nie potwierdza zgodności. |
| Starszy, zmodyfikowany, niekompletny lub nieznany plik PUP | Odrzucony. Pobierz oryginalny plik bezpośrednio od <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Zmiana nazwy pliku nie zmieni jego zawartości. |

Pobranie pliku ze strony <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> wymaga dostępu do internetu. Oryginalny plik PUP lub przygotowany folder 3.74 możesz sprawdzić offline.

**Jeśli launcher nadal zgłasza brak oprogramowania systemowego**, pozostaw istniejący folder na miejscu. Launcher sprawdza wpis z numerem zainstalowanej wersji i dwa wymagane moduły według tej samej listy plików, której używa środowisko wykonawcze. Sama nazwa folderu nie potwierdza kompletności instalacji. Wskaż ponownie oryginalny plik PUP lub wybierz „Pobierz”, a następnie sprawdź wskaźnik oprogramowania systemowego.

Oficjalny plik PUP w wersji 3.74 powinien mieć 133 834 240 bajtów. Aby sprawdzić własny plik w <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell, przejdź do katalogu z plikiem i wykonaj poniższe polecenie, podstawiając rzeczywistą nazwę pliku.

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath .\PSVUPDAT.PUP
```

<picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 · `6EF6DC8DA6DB026F28647713E473486D770087A605C52A8D751BFCA7478386CF`

## 5 Sprawdź pliki i rozpocznij grę

[🔒 Przycisk „Graj” jest nieaktywny](../SUPPORT.md#dlaczego-opcja-graj-jest-niedostępna) · [🪟 Puste okno lub czarny ekran](../SUPPORT.md#uruchamianie-gry-i-czarny-ekran)

1. Wybierz język gry. Kliknij „Sprawdź i zastosuj”, aby zapisać oczekujące zmiany, lub „Sprawdź”, aby zweryfikować bieżącą konfigurację. Możesz przełączać się między zainstalowanymi wydaniami bez ponownego importowania plików.

   🛠️ **Szybki start** · Launcher rozpoznaje region i wersję twojej kopii gry, a następnie automatycznie wybiera odpowiedni, gotowy plik wykonywalny dla systemu <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a>. Nie musisz kompilować kodu gry na swoim komputerze. Poczekaj na zakończenie importu. Jeśli pojawi się taki komunikat, przygotuj shadery dla swojej karty graficznej, a następnie wybierz „Graj”.
2. Sprawdź wskaźniki gry i oprogramowania systemowego. Jeśli wybrano aktualizację, potwierdź wydanie i wersję.
3. Wróć do menu głównego. Jeśli pod przyciskiem „Graj” czeka zadanie „Kompilacja shaderów”, wybierz je i poczekaj na zakończenie. Zmiana wydania lub aktualizacja sterownika graficznego może wymagać ponownego utworzenia pamięci podręcznej shaderów.
4. Sprawdź aktywny profil, a następnie wybierz „Graj”. Jeśli przycisk nadal jest nieaktywny, wykonaj krok wskazany bezpośrednio pod nim.

**Zapisywanie wybranego wydania.** Jeśli jedyne zainstalowane wydanie różni się od zapisanego, launcher może je tymczasowo wyświetlić. Aby zapisać to wydanie, wybierz jego język, nawet jeśli jest już podświetlony, i kliknij „Sprawdź i zastosuj”. Anulowanie pozostawi zapisane wydanie bez zmian. Jeśli masz kilka wydań i żadne nie jest zaznaczone, najpierw wybierz identyfikator gry.

Nie udostępniaj gry, pliku PUP, zapisów gry ani wyeksportowanych profili. Zgodność sumy kontrolnej potwierdza tylko tożsamość pliku. Przed udostępnieniem zrzutu ekranu lub raportu usuń prywatne ścieżki i powiadomienia.

---

[Pierwsze kroki](../README.md#pierwsze-kroki) · [Pierwsze uruchomienie](#pierwsze-uruchomienie) · [Skonfiguruj sterowanie](PLAYER.md#sterowanie)

[Przygotowanie gry i pierwsze uruchomienie](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml)

### Rozpoczęcie kolejnej sesji

Wybierz profil według nazwy i awatara. Sprawdź wydanie w sekcji „Przygotowanie gry” i wybierz „Graj”. Przygotowanych plików możesz używać też w innych profilach na tym komputerze PC. Po aktualizacji sterownika lub zmianie skali renderowania sprawdź, czy launcher ponownie prosi o przygotowanie shaderów.

**Jeśli przycisk „Graj” jest niedostępny**, przeczytaj wskazówkę bezpośrednio pod nim. W sekcji [Przygotowanie gry → Baza danych](Profiles.md#znajdź-pliki-w-bazie-danych) znajdziesz pakiet źródłowy lub przygotowany katalog. Aby uzyskać pomoc bez otwierania przeglądarki, wyszukaj w sekcji „Informacje” hasła „profile”, „shadery” lub „HUD”.

## Aktualizacje

**Czego dotyczy numer wersji?** Pasek tytułu i menu profilu pokazują zainstalowaną wersję <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified. W sekcji „Przygotowanie gry” widać wersję gry i osobno wynik sprawdzenia oprogramowania systemowego <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita. Jeśli grasz bez opcjonalnej aktualizacji, wyświetlanie wersji 3.74 obok 1.00 jest normalne.

| Co się zmieniło? | Co sprawdzić |
| --- | --- |
| Kompilacja <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified | Uruchomienie bezpośrednie · W menu profilu wybierz numer wersji, aby przeczytać informacje o zainstalowanej kompilacji, jeśli są dostępne. W tej kompilacji opcja „Sprawdź aktualizacje” nie ma skonfigurowanego źródła aktualizacji. [Wyeksportuj każdy profil gracza](Profiles.md#na-komputerze-źródłowym) przed zmianą kompilacji. Archiwum ZIP z repozytorium nie służy do aktualizacji launchera. Przy uruchamianiu przez RecompLauncher dane trafiają do folderu recompdata, a aktualizacjami zarządza RecompLauncher. |
| Podstawowa wersja gry · 1.00 | [Sprawdź identyfikator gry](Setup.md#wybierz-swoje-wydanie-gry). Jeśli masz tylko aktualizację, najpierw zaimportuj oryginalną grę. Pakiet w wersji 1.00 nie wymaga aktualizacji. [Zakres testów rozgrywki](Editions.md#jak-interpretować-wyniki) odnotowujemy osobno. |
| Oficjalna aktualizacja gry · 1.02 | Zachowaj podstawową wersję 1.00. Upewnij się, że obie kopie mają ten sam identyfikator gry, i [zaimportuj aktualizację](#3-importuj-grę). Pobranie oprogramowania systemowego nie dostarczy tej aktualizacji. |
| Oprogramowanie systemowe <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita · W tej kompilacji tylko 3.74 | Pobranie pliku ze strony <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> wymaga dostępu do internetu. Oryginalny plik PUP lub przygotowany folder 3.74 możesz sprawdzić offline. |
| Sterownik graficzny | Sprawdź stan shaderów pod przyciskiem „Graj”. Przed [porównaniem wydajności](Comparison.md#porównaj-wyniki-dwóch-prób) poczekaj na zakończenie przygotowań. |

<details>
<summary>Przed zmianą kompilacji i po niej</summary>

**Przed** · Zakończ sesję i wróć do launchera. Zachowaj poprzedni eksport bez zmian, a nowy zapisz pod inną nazwą. Archiwa ZIP z profilami zawierają dane osobowe i nie są szyfrowane. Nie udostępniaj ich.

**Po** · Potwierdź aktywnego gracza, identyfikator i wersję gry. Skorzystaj z [listy kontrolnej profilu](Profiles.md#sprawdź-czy-przeniesienie-profilu-się-powiodło), aby porównać znany punkt kontrolny, zestaw ustawień HUD i liczbę zdobytych trofeów. Jeśli postępy się nie zgadzają, [wstrzymaj się z tworzeniem nowego zapisu](Profiles.md#brak-zapisanych-postępów).

Skopiuj ten blok do prywatnej notatki, aby porównać dwie sesje.

```text
Kompilacja launchera przed zmianą / po zmianie
Identyfikator gry i wersja gry przed zmianą / po zmianie
Wynik weryfikacji oprogramowania systemowego
Wersja sterownika i stan przygotowania shaderów
Punkt kontrolny, zestaw ustawień HUD i liczba trofeów
Pierwsza zauważona różnica
```

</details>

**Coś przestało działać?** Jeśli ta sama czynność działała w poprzedniej kompilacji, [zgłoś regresję](Reports.md#czy-to-działało-wcześniej). Jeśli konfiguracja nigdy się nie zakończyła, [wskaż pierwszy krok, na którym utknęła](../SUPPORT.md#zgłoszenia-dotyczące-konfiguracji). Możesz zgłosić problem bez ponownej instalacji starszej kompilacji.

## Poradnik dotyczący launchera

<details open><summary><strong>🎮 Konfiguracja komputera, profile i menu główne</strong></summary>

#### Windows 11, Windows 10 i konfiguracja komputera

<p><strong>Zalecany system.</strong> Korzystaj z oficjalnej, licencjonowanej i aktywowanej wersji systemu <a href="https://www.microsoft.com/windows/windows-11"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11</a> x64 z najnowszymi aktualizacjami. Do użytku domowego nadają się edycje Home i Pro. Launcher nie wymaga subskrypcji <a href="https://www.microsoft.com/microsoft-365"><picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft 365</a>, nie prosi o klucz systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows ani nie zarządza aktywacją.</p>

<p>Zgodność z systemem <a href="https://support.microsoft.com/en-us/windows/deployment/updates-lifecycle/windows-10-support-has-ended-on-october-14-2025"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10</a>. Standardowe wsparcie dla systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10 w edycjach Home i Pro zakończyło się 14 października 2025 r. Wydania LTSC i rozszerzone aktualizacje zabezpieczeń mają osobne harmonogramy. Zgodność zależy od kompilacji systemu, sterowników i składników systemowych. Nie wszystkie wydania <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10 zostały przetestowane.</p>

<p>Wersja przenośna zawiera <a href="https://dotnet.microsoft.com/"><picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> i <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a>. Jeśli okno jest puste, sprawdź, czy folder <code>App</code> jest na swoim miejscu, i ponownie rozpakuj archiwum do innego folderu. Gra wymaga sterownika <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> od producenta karty graficznej lub komputera.</p>

#### Pierwsze uruchomienie i personalizacja

<p>Przy pierwszym uruchomieniu lub dodawaniu profilu kliknij ikonę ołówka i wybierz jeden z 27 awatarów. Wybierz język menu. Pseudonim musi mieć 10–24 znaki bez spacji. Dozwolone są wyłącznie litery alfabetu angielskiego, cyfry i symbole (<code>! ? . _ -</code>). Użyj co najmniej jednej wielkiej litery, jednej cyfry i jednego z tych symboli.</p>

<p>Dziewięć segmentów u dołu ekranu pokazuje bieżący etap konfiguracji. Ekran, grafika, dźwięk, sterowanie i HUD są już skonfigurowane w pierwszym profilu. Pole „<strong>Przejdź do przygotowania gry</strong>” pojawia się tylko przy tworzeniu pierwszego profilu. Domyślnie jest niezaznaczone. Wybierz „Dalej”, aby sprawdzić lub zmienić ustawienia w krokach 2–6. Aby przejść od razu do kroku 7 z tymi samymi ustawieniami, najpierw zaznacz to pole.</p>

<p><strong>Ustawienia początkowe</strong> · Gra uruchamia się w trybie pełnoekranowym z synchronizacją pionową, limitem 60 kl./s, polem widzenia 90° i skalą renderowania 2×. Wszystkie cztery poziomy głośności są ustawione na 100%. Urządzenie wejściowe jest wybierane automatycznie. Skala napisów w HUD wynosi 65%.</p>

<p>Zmiany zapisują się automatycznie. Przyciski „Wstecz” i „Dalej” służą do przechodzenia między krokami. Po zapisaniu pseudonimu launcher wznowi konfigurację przy kolejnym uruchomieniu. Przycisk „Utwórz profil” otwiera menu główne.</p>

<p>Pierwszy profil jest wymagany. Aby usunąć tworzony dodatkowy profil, wybierz „Anuluj” pod paskiem postępu, a po dwóch sekundach wybierz „Przerwij”. Następnie sprawdź, który profil jest aktywny.</p>

#### Menu główne i kolejne etapy uruchamiania gry

<p><strong>Pierwsze kroki.</strong> Wybierz profil w menu głównym. Jeśli przycisk „Graj” jest nieaktywny, sprawdź pozycje poniżej. Najpierw zweryfikuj grę i oprogramowanie systemowe, a następnie przygotuj shadery. Ekran, grafikę, sterowanie, HUD i dźwięk możesz skonfigurować przed rozpoczęciem misji.</p>

<p><strong>Zapisywanie zmian.</strong> Standardowe ustawienia są stosowane na bieżąco. Wybierz „Zapisz”, aby je zachować. Jeśli przy wyjściu pojawi się pytanie, wybierz „Zapisz” lub „Anuluj”. Nazwane zestawy ustawień tworzy się osobno.</p>

<p><a href="PLAYER.md#muzyka-w-menu">Muzyka w menu</a>. Na ekranie głównym wybierz płytę, aby wstrzymać lub wznowić odtwarzanie. Jeśli utwór się nie wczyta, ponownie wybierz płytę. Aby przewinąć utwór, przeciągnij wskaźnik myszy lub przesuń palcem po wykresie fali dźwiękowej. Gdy zaznaczony jest przycisk z płytą, naciśnij <kbd>Tab</kbd>, aby przejść do paska odtwarzania. Naciśnij strzałkę w lewo lub w prawo, aby zmienić pozycję o sekundę. Na kontrolerze wybierz pasek, naciśnij przycisk potwierdzenia, a następnie krzyżak w lewo lub w prawo. Aby zakończyć, naciśnij przycisk potwierdzenia lub powrotu.</p>

<p>Odnośniki i dostępność. Lewy kod QR u dołu ekranu głównego prowadzi do <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>. Tablica podziękowań zawiera link do <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a>. Trzy kody QR u góry sekcji „Informacje” otwierają <a href="https://github.com/VasyanVC">profil <picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC w serwisie <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub</a>, <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> i <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a>. Archiwum repozytorium zawiera kod źródłowy i dokumentację. Gotowy program uruchamiający pobierzesz z sekcji Releases. Modyfikacje i Native Sync nie są jeszcze dostępne. Native Sync to obecna nazwa w menu. <a href="ROADMAP.md#kolejność-prac-nad-wersjami-na-poszczególne-platformy">Plan rozwoju</a> przewiduje integrację z Vita Sync.</p>

[<picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Subskrypcja miesięczna ↗](https://boosty.to/vasyanvc) · [₽ Jednorazowa wpłata ↗](https://boosty.to/vasyanvc/donate) · [Jak wesprzeć projekt](Projects.md#jak-wesprzeć-projekt)
</details>

<details open><summary><strong>📦 Pakiety, archiwa i pliki tymczasowe</strong></summary>

#### Twoja kopia gry i oprogramowanie systemowe

<p><strong>Pliki źródłowe.</strong> W sekcji „Przygotowanie gry” wybierz folder lub pakiet z własnego egzemplarza gry. Jeśli pozwalają na to prawo i warunki licencji, możesz utworzyć lokalny obraz swojego egzemplarza. Sprawdź zgodność regionu i wersji aktualizacji. Pakiety z różnych wydań mogą być niezgodne.</p>

<p><strong>Oprogramowanie systemowe.</strong> Oprogramowanie systemowe trzeba uzyskać oddzielnie. Przy pobieraniu i używaniu go przestrzegaj warunków dostawcy. Instrukcję instalacji pliku PUP znajdziesz w sekcji oprogramowania systemowego.</p>

<p><strong>Weryfikacja.</strong> Wybierz „Sprawdź”, aby odświeżyć stan zainstalowanych plików. Stan gotowości oznacza tylko zgodność techniczną. Weryfikacja nie potwierdza pochodzenia plików ani nie nadaje żadnych praw. Baza danych wskazuje położenie danych źródłowych i przygotowanych.</p>

<p><strong>Zapisy gry.</strong> Utwórz nowy profil lub zaimportuj własne archiwum. Przed importem lub resetowaniem wykonaj kopię zapasową postępów. Oryginalne pliki gry, aktualizacje i pliki osobiste przechowuj poza biblioteką roboczą.</p>

#### Przygotowanie gry i sprawdzanie wersji

<p><strong>Pierwsze kroki.</strong> Wskaż folder lub pakiet gry oraz oprogramowanie systemowe w dowolnej kolejności. Do zwykłej gry wystarczy wersja 1.00. Tryb treningowy wymaga zgodnej aktualizacji 1.02. Wybierz język i kliknij „Sprawdź i zastosuj”. Podczas pierwszej konfiguracji przycisk „Dalej” również zatwierdza te zmiany. Aby zaimportować grę i aktualizację razem, wybierz folder zawierający <code>app0</code> i <code>patch0</code>. Oba muszą mieć ten sam identyfikator gry (Title ID).</p>

<p><strong>Wydania regionalne.</strong> Wydania PCSE00097 (<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;USA), PCSB00213 (<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europa), PCSB00232 (<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Rosja i <picture><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Polska) i PCSG00135 (<picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japonia) korzystają z osobnych folderów. Launcher automatycznie wybiera plik wykonywalny dla wersji 1.00. Aktualizacja 1.02 i gra podstawowa muszą mieć ten sam identyfikator gry. Dostępne języki zależą od wydania. Część ulepszeń i kodów opracowano dla wersji 1.02.</p>

<p><strong>Zmiana wydania gry.</strong> W sekcji „Przygotowanie gry” wybierz zainstalowane wydanie i dostępny język. Nie musisz ponownie importować plików. Kliknij „Sprawdź i zastosuj” i sprawdź, czy shadery są gotowe. Wybór zostanie zapisany w aktywnym profilu. Aby zachować osobne postępy, używaj różnych profili.</p>

<p><strong>Foldery i pakiety.</strong> Jeśli pliki są już rozpakowane, wskaż folder gry. W oknie wyboru pakietu dostępne są formaty PKG, ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z i <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Rozszerzenie pozwala wybrać plik, ale jego zawartość musi mieć wymaganą strukturę. Aktualizacja nie zastępuje gry podstawowej. Pliki możesz wskazać w dowolnej kolejności. Jeśli dołączysz plik PUP, launcher najpierw zainstaluje oprogramowanie systemowe, potem podstawową wersję gry i na końcu pasującą aktualizację.</p>

<p><strong>Jeżeli weryfikacja się nie powiedzie.</strong> Sprawdź dostęp do folderu, wolne miejsce na dysku i zgodność wersji pakietu. Przed ponownym importem zrób kopię zapasową postępów. Nie łącz swoich plików z plikami z cudzej instalacji. <a href="Editions.md#znajdź-język-gry">Sprawdź języki dla każdego identyfikatora gry</a> przed importem kolejnego wydania.</p>

#### Import plików ZIP, 7z, RAR i PKG

<p>W sekcji „Przygotowanie gry” wybierz „Pakiet”. Wersja przenośna zawiera program <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> do obsługi archiwów ZIP, 7z i RAR. Plik PKG możesz wybrać bezpośrednio.</p>

<p><strong>Co można umieścić w jednym archiwum.</strong> W jednym archiwum umieść pliki tylko jednego wydania. Może ono zawierać grę podstawową i jedną aktualizację albo tylko jeden z tych elementów. Program szuka plików PKG i folderów zawierających sce_sys/param.sfo. 0.0.1 · Zagnieżdżone archiwa rozpakuj osobno. Samodzielnego pliku PKG nie trzeba pakować do archiwum. 0.0.2 · Archiwa ZIP, 7z i RAR mogą być zagnieżdżone na dwóch poziomach. Jeden import obejmuje maksymalnie 16 archiwów, 50 000 wpisów i łącznie 8 GiB danych po rozpakowaniu.</p>

<p><strong>Ręczne rozpakowanie.</strong> Otwórz własne archiwum w programie <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip, wybierz „Wypakuj” i wskaż osobny, pusty folder. Zachowaj strukturę folderów. Jeśli po rozpakowaniu otrzymasz plik PKG, wskaż go w launcherze. W przypadku rozpakowanej gry wybierz folder, w którym bezpośrednio znajduje się katalog sce_sys. Nie łącz folderów z różnych wydań.</p>

#### Ograniczenia importu i pliki tymczasowe

<p><strong>Przed rozpakowaniem.</strong> Program sprawdza listę pozycji w archiwum. Odrzuca zaszyfrowane pozycje, łącza, powtarzające się ścieżki oraz ścieżki prowadzące poza folder docelowy. Archiwum może zawierać do 50 000 pozycji i maksymalnie 8 GiB danych po rozpakowaniu.</p>

<p><strong>Wolne miejsce na dysku.</strong> Na dysku z folderem tymczasowym launchera zapewnij miejsce na rozpakowane pliki gry i co najmniej 256 MiB zapasu. Uwzględnij też rozmiar biblioteki gier, zwłaszcza jeśli znajduje się na tym samym dysku.</p>

<p><strong>Po rozpakowaniu.</strong> Na rozpakowanie archiwum przewidziano maksymalnie pięć minut. Następnie program sprawdza ścieżki rozpakowanych plików, typy pakietów i wydania gry. Po normalnym zakończeniu operacji usuwa folder tymczasowy. Kontrole te nie potwierdzają autentyczności plików. Korzystaj z archiwów z zaufanych źródeł.</p>
</details>

<details open><summary><strong>💾 Oprogramowanie systemowe, języki i miejsce na dysku</strong></summary>

#### Pobieranie i instalowanie oprogramowania systemowego

<p>Przy pierwszej instalacji pobierz oprogramowanie systemowe <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PS Vita</a> 3.74 ze strony <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> lub wybierz oryginalny plik PUP. W wersji 0.0.2 użyj opcji "Folder 3.74" tylko wtedy, gdy masz rozpakowane pliki z poprzedniej instalacji. Launcher sprawdza rozmiar i sumę SHA-256 pliku PUP albo plik wersji i dwa moduły w folderze.</p>

<p><strong>Jak działa przycisk pobierania.</strong> Launcher łączy się ze stroną dostawcy i wyszukuje aktualizację systemu. Jej dostępność zależy od dostawcy. Adresy, dostępność w poszczególnych regionach i warunki mogą się zmieniać. Jeśli pobieranie się nie powiedzie, możesz wskazać zgodny plik pozyskany wcześniej w legalny sposób. Link PSVUPDAT.PUP otwiera stronę <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony dotyczącą oprogramowania systemowego. Jeśli launcher nadal zgłasza brak plików, pozostaw folder na miejscu. <a href="#4-skonfiguruj-oprogramowanie-systemowe">Ponownie zainstaluj oprogramowanie systemowe</a> za pomocą opcji „Pobierz” lub oryginalnego pliku PUP w wersji 3.74. Launcher sprawdza wpis z numerem wersji i dwa wymagane moduły.</p>

<p><strong>Oddzielne aktualizacje.</strong> Aktualizacja oprogramowania systemowego i aktualizacja gry służą różnym celom. Instalacja jednej nie aktualizuje drugiej. Pobieranie oprogramowania systemowego nie obejmuje poziomów, zapisów ani aktualizacji gry.</p>

#### Język launchera, język gry i region

<p><strong>Język launchera.</strong> Zastosowanie języka gry ustawia również język launchera i nakładki. Następnie możesz zmienić język interfejsu w menu profilu. Wybór zapisuje się w aktywnym profilu. Dotyczy etykiet, komunikatów, podpowiedzi o pomijaniu filmów i lokalnych powiadomień o trofeach. Nie zmienia tekstu, dialogów ani filmów w grze.</p>

<p><strong>Język gry.</strong> Launcher sprawdza, czy wybrany język jest dostępny w instalacji. Jeśli go brakuje, sprawdź wydanie i pliki gry. Wybór języka nie powoduje pobrania tłumaczeń ani uzupełnienia brakujących nagrań głosowych.</p>

<p><strong>Region i przenoszenie danych.</strong> Region pozwala rozróżnić wydania gry. Przed przeniesieniem zapisów między wydaniami wykonaj kopię zapasową. Ten sam język nie gwarantuje zgodności zapisów gry ani aktualizacji z innym wydaniem.</p>

#### Miejsce na dysku, pliki robocze i kopie zapasowe

<p><strong>Lokalizacje plików.</strong> Otwórz „Przygotowanie gry” → „Baza danych” i wybierz zainstalowane wydanie. Zależnie od dostępnych danych zobaczysz, gdzie znajdują się pakiet źródłowy, rozpakowane pliki gry, multimedia, zasoby, oprogramowanie systemowe, profil, launcher i pliki diagnostyczne. „Pokaż” zaznacza plik w Eksploratorze. „Otwórz” otwiera folder.</p>

<p><strong>Zapis na dysku.</strong> Import, rozpakowywanie, przygotowanie gry, zmiany ustawień i sama rozgrywka powodują tworzenie lub aktualizowanie plików lokalnych. Zachowaj oddzielne kopie oryginalnego obrazu gry i aktualizacji systemu. Biblioteka służy do przechowywania plików roboczych.</p>

<p><strong>Przed przenoszeniem plików.</strong> Zamknij grę i poczekaj na zakończenie operacji na plikach. Każdy potrzebny profil wyeksportuj osobno. Po przeniesieniu sprawdź, czy launcher wykrywa bibliotekę i poprawnie wczytuje profil oraz postępy. Zrób to przed ewentualnym usunięciem starych kopii.</p>
</details>

---

<sub>[↑ Wróć do pierwszego uruchomienia](README.md#pierwsze-uruchomienie) · [Wszystkie poradniki](README.md) · [Uzyskaj pomoc](../SUPPORT.md#rozwiązania-według-objawów)</sub>
