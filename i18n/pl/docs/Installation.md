# Od własnej kopii gry na PS Vita do pierwszego uruchomienia

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Installation.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Installation.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Installation.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Installation.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Installation.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Installation.md) **[<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](Installation.md)** [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Installation.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#pierwsze-kroki) › [Wszystkie poradniki](README.md) › [🎮 Pierwsze uruchomienie](README.md#pierwsze-uruchomienie)</sub>

> [!IMPORTANT]
> Ten przewodnik obejmuje launcher wewnętrzną <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Dokumentacja ZIP nie zawiera instalatora. Potrzebujesz własnej legalnie zakupionej kopii oryginalnej gry <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita i oficjalnego oprogramowania systemowego. Jeśli używasz aktualizacji, dopasuj jej tytuł ID do gry podstawowej. · [oficjalne oprogramowanie systemowe](#4-skonfiguruj-oprogramowanie-systemowe)

[Pobierz listę kontrolną dla swojej edycji](Setup.md) · [Wybierz metodę importu](Setup.md#metody-importu) · [Zgłoś problem z konfiguracją](../SUPPORT.md#zgłoszenia-dotyczące-konfiguracji)

[Wymagania](#wymagania) · [Pierwsze uruchomienie](#pierwsze-uruchomienie) · [Import](#3-importuj-grę) · [Oprogramowanie systemowe](#4-skonfiguruj-oprogramowanie-systemowe) · [Kolejne uruchomienie](#rozpoczęcie-kolejnej-sesji) · [Aktualizacje](#aktualizacje)

[Lista kontrolna offline i weryfikacja pliku](Setup.md#utwórz-jedną-listę-kontrolną)

## Wymagania

Planujemy przetestować PC z 8 GB systemu RAM. Dotychczasowe testy <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows używały 16 GB. Stabilna wydajność przy 8 GB pozostaje niezweryfikowana. Pamięć wideo jest oddzielona.

| Pozycja | Aktualna konfiguracja projektu |
| --- | --- |
| System | <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. Przewodnik po launchera poleca instalację Windows 11. |
| Launcher | <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft Edge WebView2 Czas trwania jest wymagany oddzielnie. Pakiet wewnętrzny zawiera.<picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NET, interpreter <picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python i skrypty wsparcia. |
| Grafika | <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan do <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU. Minimalne GPU i VRAM są nadal oceniane. |
| Gra | Twoje własne pasujące wydanie <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita w 1.00. Normalna gra działa z gry podstawowej. Praktyka offline wymaga oficjalnej aktualizacji 1.02 dla tego samego tytułu ID. · [Trening offline](Profiles.md#trening-offline-i-lokalne-wyniki) |
| Oprogramowanie systemowe | Oficjalne oprogramowanie systemowe <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita. Target 3.74 lub nowszy. Aktualna wersja tylko 3.74. |
| Import | Katalog gier lub standalone PKG. [<picture><img src="../../../docs/marks/archive.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZIP](https://support.microsoft.com/en-us/windows/zip-and-unzip-files-8d28fa72-f2f9-712f-67df-f80cf89fd4e5), [<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z](https://www.7-zip.org/7z.html) i [<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR](https://www.rarlab.com/) obsługi wykorzystuje lokalną instalację <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip. |

### Porównaj swój komputer ze sprzętem testowym

Laptop testowy obsługuje <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro za pomocą <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, 16 GB z RAM i dwóch procesorów graficznych. Sprawdź, którego GPU gra użyta przed porównaniem stawek frame.

| Twoja konfiguracja | Najbliższe odniesienie | Co sprawdzić |
| --- | --- | --- |
| 🔋 Zintegrowany <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon na baterii | [Dziesięć wejść do misji](Performance.md#testy-kampanii-na-karcie-radeon) | Porównaj tę samą misję i tryb zasilania. |
| 🔌 Zintegrowany <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon na mocy AC | [Misje 1 i 7](Performance.md#powtórne-testy-przy-zasilaniu-sieciowym) | Porównaj przebieg w tym samym wierszu. Test bateryjny posłużył się innym punktem odniesienia. |
| 💻 <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GeForce RTX 4060 Laptop GPU · 8 GB VRAM | [Operacja 1](Performance.md#operacja-1) | W tym historycznym badaniu zastosowano inną wersję i okno do pobierania próbek. |
| 🔎 8 GB system RAM | [W oczekiwaniu na badanie sprzętowe](ROADMAP.md#4-zmierz-wydajność-na-komputerze-z-8-gb-ram) | Do badań zaplanowano czterordzeniowy, ośmioniowartościowy CPU oraz GPU z 4 GB VRAM. Nie ma dostępnych oszacowań FPS. |

<sub>Różne sprzęty? Porównaj dwa uruchomienia na własnym PC z tą samą misją, ustawieniami i trybem zasilania. · [Porównaj wyniki dwóch prób na swoim komputerze](Comparison.md#porównaj-wyniki-dwóch-prób)</sub>

### Platformy

[🗺️ Etapy rozwoju](ROADMAP.md#kolejność-prac-nad-wersjami-na-poszczególne-platformy) · [📊 Wyniki badań <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](Performance.md) · [🛟 Pomoc w konfiguracji](../SUPPORT.md#zgłoszenia-dotyczące-konfiguracji)

| Platforma | Dostępność |
| --- | --- |
| <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Windows x64** | Aktualna wersja deweloperska. Zalecane jest <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11. Windows 10 22H2 jest celem kompatybilności. |
| <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Linux x86‑64** | Planowane obok <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android i mods. Pierwsze badania są przeznaczone dla <picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS z <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. <picture><img src="../../../docs/marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine i <picture><img src="../../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Proton pozostają niezweryfikowane. |
| <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Android** | Zaprojektowane obok [<picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux](ROADMAP.md#11-zaplanuj-przeniesienie-gry-na-android) i modów. Obsługa urządzeń i minimalne wymagania nie zostały jeszcze określone. |
| <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**macOS · Apple Silicon** | Zaplanowany z Vita Sync w następnej fazie. Pierwszym celem jest M1 <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mac z <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal. <picture><img src="../../../docs/marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Macs są poza aktualnym planem. |
| <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Nintendo Switch** | Planujemy port do oryginalnej konsoli po porcie <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS. Korzystanie z podpowiedzi <picture><img src="../../../docs/marks/nintendo.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo na PC nie wymaga wersji konsoli. |
| <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Wii U** | Możemy zbadać port po fazie <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch. · [Do rozważenia](ROADMAP.md#możliwość-przeniesienia-gry-na-wii-u) |

<details open><summary><strong>🖥️ Specyfikacje <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows i czasy ramki</strong></summary>

#### Platformy i wymagania

<p>Obecna wersja wewnętrzna działa w systemie <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. Na każdym etapie będziemy poprawiać wydajność i stabilność oraz udoskonalać program uruchamiający i jego interfejs.</p>

<p>W pierwszym etapie planujemy tworzyć modyfikacje równolegle z wersjami na systemy <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux x86‑64 i <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android.</p>

<p>W kolejnym etapie planujemy prace nad wersją na <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS i integracją z Vita Sync. Następnie zamierzamy przenieść grę na pierwszą konsolę <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a>. Później być może powstanie wersja na <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U.</p>

<p>Tryb wieloosobowy nie jest jeszcze dostępny. Może się pojawić w trakcie prac nad wersjami na systemy <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux i <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android oraz modyfikacjami albo na etapie prac nad wersją na <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS. Termin nie został ustalony.</p>

[Etapy rozwoju](ROADMAP.md#kolejność-prac-nad-wersjami-na-poszczególne-platformy) · [Tryb wieloosobowy](ROADMAP.md#tryb-wieloosobowy)

<p>Każda platforma potrzebuje kompatybilnej launchera i czasu startowego. Wersja publiczna nie jest dostępna. Jeśli wersja jest opublikowana na <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a>, sprawdź system operacyjny, architekturę CPU i wersję przed pobraniem.</p>

<p>Te konfiguracje są przeznaczone do testów. Minimalne wymagania, liczba klatek na sekundę i daty wydania nie są jeszcze potwierdzone. Nie kupuj sprzętu wyłącznie na podstawie tych szacunków.</p>

#### Sprzęt dla Windows

<p>Prefer <a href="https://www.microsoft.com/windows/windows-11"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11</a> x64. Celem zgodności <a href="https://learn.microsoft.com/en-us/windows/release-health/status-windows-10-22H2">Windows 10 x64</a> jest 22H2. Sprawdź driver <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> i <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft Edge WebView2 Runtime</a>. Osiągnięcie ekranu głównego potwierdza, że program startowy rozpoczął się i załadował profil. Ustawienie gry i gra wymagają oddzielnych kontroli.</p>

<p>Bieżące pomiary <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows wykorzystują 16 GB systemu RAM. Próba 8 GB jest nadal w toku. Pamięć wideo jest oddzielona.</p>

<p>Laptop testowy z systemem <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro, procesorem <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Ryzen 5 7535HS, 16 GB RAM i kartą <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NVIDIA GeForce RTX 4060 Laptop GPU z 8 GB VRAM.</p>

<p>Planowany test na 4 rdzeniach, 8 wątkach, 8 GB RAM i 4 GB VRAM. Stabilne 30 lub 60 FPS do potwierdzenia.</p>

<p>Zarezerwuj miejsce na rozpakowaną grę, aktualizację, oprogramowanie systemowe, pamięć podręczną shaderów i profile. Podczas importu na dysku mogą jednocześnie znajdować się archiwum i rozpakowane pliki. Przed rozpakowaniem sprawdź ilość wolnego miejsca na dysku.</p>

#### Wydajność i czas klatki

<p>Zacznij od 30 FPS i niskiej rozdzielczości renderowania. Na jedną klatkę przypada około 33,3 ms przy 30 FPS lub 16,7 ms przy 60 FPS. Średnia liczba klatek na sekundę może ukryć chwilowe zacięcia.</p>

<p>W sekcji „Monitorowanie” wybierz „Odstępy między klatkami”. Po przygotowaniu shaderów pokonaj tę samą trasę dwa razy, zachowując tryb zasilania, rozdzielczość i ustawienia VSync.</p>

<p>Jeśli spada liczba klatek na sekundę, zmniejsz rozdzielczość renderowania o jeden stopień. Osobno sprawdź wygładzanie krawędzi. Jeśli to nie pomoże, przywróć poprzednią jakość i sprawdź procesy w tle oraz tryb zasilania.</p>
</details>

<details open><summary><strong>🗓️ Plany platformy i ewentualne przyszłe porty</strong></summary>

#### Plan testów na Linuksie

<p>Plan testów obejmuje <a href="https://ubuntu.com/about/release-cycle"><picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS</a> x86‑64, 16 GB RAM i GPU ze sterownikiem <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. Porównamy tę konfigurację z systemem <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, a obsługę innych dystrybucji sprawdzimy osobno.</p>

<p>Planujemy zachować <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> i <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. Osobno przetestujemy sterowniki <a href="https://docs.mesa3d.org/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mesa</a> i sterowniki producentów, sprawdzając shadery, dźwięk, sterowanie i odstępy między klatkami.</p>

<p>Trzeba dostosować okno launchera, ścieżki profili i blokady plików. Nie sprawdziliśmy jeszcze działania gry w <picture><img src="../../../docs/marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine ani w <picture><img src="../../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Protonie.</p>

#### Android

<p>Praca na <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android jest planowana wraz z <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux i modami. Nie ma jeszcze wersji ani listy kompatybilności urządzeń.</p>

#### macOS i Apple Silicon

<p>Pierwsze testy planujemy na komputerze <a href="https://support.apple.com/en-us/111883"><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MacBook Air (M1, 2020)</a> z systemem <a href="https://support.apple.com/en-sg/120282"><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS Sequoia 15</a>. Porównamy modele z 8 i 16 GB pamięci zunifikowanej, zaczynając od modelu z 16 GB. Minimalna wersja systemu macOS nie została jeszcze ustalona.</p>

<p>Procesory <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apple wymagają wersji <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM64. Planujemy użyć <a href="https://developer.apple.com/metal/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal</a> i tłumaczyć shadery z formatu <a href="https://www.khronos.org/spirv/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V</a> na język <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal Shading Language. Nie przenoś pamięci podręcznej shaderów z wersji dla systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.</p>

<p>CPU i GPU współdzielą pamięć. Sprawdzimy przesyłanie tekstur, obciążenie pamięci i regularność wyświetlania klatek po rozgrzaniu sprzętu. Obecny plan nie obejmuje komputerów Mac z procesorami <picture><img src="../../../docs/marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel.</p>

<p>Równolegle z pracami nad wersją na <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS planujemy dodać synchronizację przez Vita Sync. Ta funkcja nie jest jeszcze dostępna.</p>

#### Oryginalna Nintendo Switch

<p>Po etapie prac nad wersją na <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS planujemy przenieść grę na konsolę <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a> pierwszej generacji. Wersja konsolowa nie jest jeszcze dostępna. Wymagania dotyczące oprogramowania systemowego, miejsca na dysku i docelową liczbę klatek na sekundę określimy po testach.</p>

<p>Najpierw ocenimy ograniczenia pamięci, grafikę i sterowanie, a potem sprawdzimy tryb przenośny i tryb TV. Zgodność nie jest jeszcze potwierdzona.</p>

<p><picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console zmienia ikony na PC. Podłączając <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con lub <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Pro Controller do komputera, używaj wersji PC.</p>

#### Wii U

<p>Możemy zbadać port <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U po fazie <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch. Nie planujemy prac rozwojowych.</p>
</details>

## Pierwsze uruchomienie

**Utrzymuj wewnętrzną instalację razem.** Uruchom <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified ze skrótu launchera. Folder podglądu zależy od innych części instalacji, aby załadować profile i przygotować grę. Jeśli przeniosłeś tylko ten folder, sprawdź instalację przed zmianą danych gracza. · [sprawdzić instalację](../SUPPORT.md#uruchamianie-gry-i-czarny-ekran)

1. **Utwórz profil.** Wybierz awatar i język interfejsu. Pseudonim musi mieć 10–24 znaki bez spacji. Dozwolone są wyłącznie litery (A–Z, a–z), cyfry (0–9) i symbole (`! ? . _ -`). Użyj co najmniej jednej wielkiej litery, jednej cyfry i jednego z tych symboli. Kreator na bieżąco zapisuje postępy. Wznów przerwaną konfigurację. · [Wznowienie przerwanej konfiguracji](Profiles.md#wznów-konfigurację-profilu)

   Launcher używa Twojego języka interfejsu dla tytułów pickerów plików i folderów. <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows dostarcza standardowe przyciski, takie jak Open i Anuluj, więc ich język może się różnić.
2. Wybierz ekran, grafikę, dźwięk, sterowanie i ustawienia HUD. Zacznij od domyślnych, jeśli chcesz porównać wydajność później.
3. **Otwórz konfigurację gry.** Wybierz grę i oprogramowanie systemowe w dowolnej kolejności. Potwierdź wykryty tytuł ID, wybierz dostępny język i wybierz Check i zastosować. Podczas wstępnej konfiguracji, Next stosuje również swoje wybory.
4. Zakończ tworzenie profilu. Wybierz Dalej, przeglądaj Cheats i Informacje, a następnie wybierz Utwórz profil.
5. **Przygotować cienie.** Na ekranie głównym wybierz Kompilację Shadera pod odtwarzaniem, jeśli jest to uzasadnione. Aktualizacja sterownika lub reset pamięci podręcznej może wymagać innej kompilacji.
6. **Potwierdź aktywny profil i wydanie.** Jeśli Play pozostaje zablokowany, sprawdź dwa rzędy przygotowania pod nim. · [Jeśli gra pozostaje zablokowana](../SUPPORT.md#dlaczego-opcja-graj-jest-niedostępna)

### Od czego zacząć

<details><summary>Mam folder, PKG lub archiwum</summary>

Dla nowej edycji wybierz grę bazową i opcjonalnie dopasowanie aktualizacji regionalnej. Możesz wybrać pliki w dowolnej kolejności. Jeśli zawiera się PUP, launcher instaluje najpierw oprogramowanie systemowe. Instaluje grę bazową przed dopasowaniem aktualizacji. Praktyka wymaga 1.02 do tego wydania. Jeśli edycja jest już zainstalowana, przełącz bez importowania ponownie. Dla folderu wybierz katalog zawierający sce _ sys. Pojedyncze opakowanie PKG nie wymaga opakowania ZIP. Użyj jednej edycji na archiwum. Możesz zapakować grę bazową, jej dopasowanie aktualizacji lub obu. Sprawdź układ i granice. · [przełączanie bez importowania go ponownie](#5-sprawdź-pliki-i-rozpocznij-grę) · [Sprawdzić układ i ograniczenia](#3-importuj-grę)

</details>

<details><summary>Mam kopię zapasową albo tylko aktualizację.</summary>

Zachowaj kopię zapasową Content Manager do odzyskania. Launcher nie może importować go bezpośrednio. Aktualizacja 1.02 wymaga również bazy 1.00 o tym samym tytule ID. [Identyfikacja wydania](Editions.md) · [Przegląd wymogów dotyczących kopii](#2-przygotuj-kopię-na-własny-użytek).

</details>

<details><summary>Mam grę, ale nadal potrzebuję oprogramowania systemowego <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita</summary>

W konfiguracji gry użyj Pobierz lub wybierz własny PUP. Obecna wersja sprawdza 3.74 PUP oddzielnie od aktualizacji gry. [Sprawdź rozmiar pliku i <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256](#4-skonfiguruj-oprogramowanie-systemowe).

</details>

## 1 Ustal, które wydanie gry posiadasz

[Porównaj identyfikatory tytułów i języki gier](Editions.md)

Zaznacz tytuł ID na karcie lub w zainstalowanych metadanych aplikacji. Użyj tego samego ID dla obu folderów. Podstawą jest 1.00, a wspieraną opcjonalną aktualizacją jest 1.02. Sam plaster nie może rozpocząć gry. Wybierz wydanie przez ID przed wybraniem języka. PCSB00213 i PCSB00232 mają różne zestawy językowe, mimo że oba są wydaniami europejskimi.

## 2 Przygotuj kopię na własny użytek

Użyj własnej kopii gry. Wybierz metodę eksportu dozwoloną dla systemu i lokalizacji. Zachowaj oddzielną kopię zapasową.

- **Konsola zapasowa.** W systemie z Content Manager Assistant już dostępne, podłącz <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita do PC, Open Content Manager → Kopiuj Content → <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita System do PC → Aplikacje, wybrać grę, jeśli jest na liście i skopiować go. Sprawdź instrukcje transferu aplikacji i kopii zapasowej <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. To kopia do odzyskania. Backup Content Manager nie jest obsługiwanym importem launchera. · [Przeniesienie wniosku](https://manuals.playstation.net/document/en/psvita/cm/app_pc.html) · [instrukcje tworzenia kopii zapasowych](https://manuals.playstation.net/document/en/psvita/cm/backup_pc.html)
- **Kopia w folderze.** Jeśli masz już autoryzowany dostęp do czytelnych plików gry na konsoli <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita, znajdź folder gry w `gro0:app` dla karty lub w `ux0:app` dla zainstalowanej gry. Skopiuj cały folder do nowego katalogu na komputerze, zachowując nazwy i strukturę plików. Jeśli jest zainstalowana aktualizacja, osobno skopiuj odpowiedni folder z `ux0:patch`. Przed odłączeniem urządzenia sprawdź, czy przesyłanie się zakończyło. Układ katalogów konsoli Vita opisuje [skrócony przewodnik <picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K](https://vita3k.org/quickstart). Instalator Vita3K obsługuje inne formaty niż ten launcher.
- **Istniejący pakiet.** Jeśli posiadasz już kompatybilny PKG z autoryzowanego źródła, wybierz go bezpośrednio. Launcher nie nabywa gry, aktualizacji ani brakujących licencji. Zaszyfrowane kopie zapasowe, niekompletne kopie i zmodyfikowane urządzenia wykonujące mogą nie zostać zweryfikowane. Zmiana nazwy lub umieszczenie ich w ZIP nie sprawi, że będą kompatybilne.

Przykład dla wydania <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US. Wybierz każdy folder, który bezpośrednio zawiera `sce_sys`. Zachowaj oryginały poza biblioteką, do której launcher zapisuje pliki.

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

Utwórz lokalny profil. Otwórz konfigurację gry i wybierz folder lub pakiet. Jeśli baza i aktualizacja są oddzielne, można wybrać jeden z nich pierwszy. W połączonym archiwum należy oddzielić te dwa katalogi. Zmiana tytułu ID usuwa poprzedni wybór źródła. Launcher odczytuje lokalne metadane i sprawdza tytuł ID i wersję przed zaakceptowaniem wyboru. Użyj 1.00 do gry podstawowej i 1.02 do jego opcjonalnej aktualizacji. Przekazanie tego sprawdzenia nie gwarantuje, że wykonywalny lub każdy zasób będzie pasował.

ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z i <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR potrzebują [<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip](https://www.7-zip.org/) w standardowej instalacji <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Dołącz do jednej gry bazowej i jednej aktualizacji dopasowania. Niewspierana wersja lub druga gra w tym samym archiwum powoduje, że launcher odrzuca cały wybór. Importer odrzuca duplikaty ścieżek i zaszyfrowane wpisy. Ekstrakcja zagnieżdżonych archiwów oddzielnie. Samotny PKG nie potrzebuje opakowania archiwalnego.

**Jeśli archiwum <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR nie zostanie otwarte**, sprawdź własne archiwum w <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip i sprawdź tytuł ID i wersję każdego elementu. Launcher rozpoznaje teraz zwykłe wpisy <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 z pustymi polami linków. Jeśli archiwum przejdzie test, ale launcher nadal go odmawia, zgłoś problem konfiguracji. Włączyć wersję <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip i rozpakowany rozmiar. Zachowaj nazwy plików, ścieżki i dane gry prywatne. · [zgłoszenie problemu konfiguracji](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml)

### Sprawdzanie ilości miejsca potrzebnego do rozpakowania archiwum

📦 **Przed przywozem** · W <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip otwórz archiwum na najwyższym poziomie i wybierz wszystkie wpisy. Użyj całkowitej rozpakowanej wielkości w bajtach. Kolumna Packed Size pokazuje skompresowane dane i może nie doceniać potrzebnej przestrzeni.

| Co sprawdzić | Ograniczenie lub wymóg |
| --- | --- |
| Zawartość archiwum | Do 50 000 wpisów i 8 rozpakowanych GiB (8 589,934,592 bajtów). Więcej miejsca na dysku nie może podnieść ani limitu. |
| Napęd czasowy | Rozpakowany rozmiar plus 256 MiB. Archiwum 3 GiB po ekstrakcji wymaga 3,328 MiB tymczasowej przestrzeni. |
| Napęd biblioteki | Zostaw dodatkowe miejsce na zainstalowaną grę i aktualizacje. Jeśli obie lokalizacje dzielą jeden napęd, budżet na oba naraz. [Patrz: zmierzone rozmiary](Performance.md#dane-na-dysku-lokalnym). |

[Oblicz przestrzeń czasową na <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](Setup.md#utwórz-jedną-listę-kontrolną) · Wybierz Archiwum i wprowadź tylko rozpakowaną liczbę bajtów. Na przykład powyżej, wpisz `3221225472`. Obliczenia nie mogą sprawdzać Twojego archiwum ani sprawdzać każdego dysku.

## 4 Skonfiguruj oprogramowanie systemowe

Użyj niezmodyfikowanego oficjalnego PUP z <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified akceptuje tylko 3.74. Celem jest 3.74 lub później. Planujemy dodać wsparcie dla nowszych wersji, jak je weryfikujemy.

| Plik | Wynik |
| --- | --- |
| <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony 3.74 PUP | Akceptowane, gdy nagłówek, rozmiar i mecz <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. Launcher sprawdza plik lokalny ponownie przed instalacją. |
| Późniejsze wydanie <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony | Czekaj na wersję launchera, która wyraźnie ją obsługuje. Sam wyższy numer wersji nie może potwierdzić kompatybilności. |
| Starszy, zmodyfikowany, niekompletny lub nieznany PUP | Odrzucony. Uzyskaj oryginalny plik bezpośrednio z <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Zmiana nazwy pliku nie może zmienić jego zawartości. |

Otwórz wiersz oprogramowania systemowego w konfiguracji gry. Wybierz Pobierz, aby poprosić o aktualizację ze strony wsparcia [<picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation](https://www.playstation.com/en-us/support/hardware/psvita/system-software/) lub wybierz lokalne PUP. Lokalny czek działa offline. Pobieranie oprogramowania firmowego nie instaluje gry patch.

**Jeśli oprogramowanie systemowe nadal wydaje się brakować**, zostaw istniejący folder na miejscu. Launcher sprawdza zainstalowany rekord wersji i dwa wymagane moduły na tej samej liście plików, z której korzysta runtime. Sama nazwa folderu nie może potwierdzić, że instalacja jest kompletna. Wybierz ponownie oryginalny PUP lub skorzystaj z Download, a następnie sprawdź wskaźnik oprogramowania systemowego.

Dla oficjalnego 3.74 PUP spodziewany rozmiar wynosi 133,834,240 bajtów. Obie ścieżki sprawdzają <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. Aby sprawdzić swój własny plik w <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell, uruchom następujący katalog zawierający go i podmień jego rzeczywistą nazwę.

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath .\PSVUPDAT.PUP
```

<picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 · `6EF6DC8DA6DB026F28647713E473486D770087A605C52A8D751BFCA7478386CF`

## 5 Sprawdź pliki i rozpocznij grę

[🔒 Gra jest zablokowana](../SUPPORT.md#dlaczego-opcja-graj-jest-niedostępna) · [🪟 Puste okno lub czarny ekran](../SUPPORT.md#uruchamianie-gry-i-czarny-ekran)

1. Wybierz język gry. Użyj Zaznacz i zastosuj, aby zapisać oczekujące zmiany lub Sprawdź, aby zweryfikować aktualną konfigurację. Można przełączać między zainstalowanymi edycjami bez ich importowania ponownie.
2. Przegląd wskaźników gry i oprogramowania systemowego. Jeśli wybrałeś aktualizację, potwierdź wydanie i wersję.
3. Wróć do głównego menu. Jeśli Kompilacja Shadera jest w toku w ramach gry, wybierz ją i czekać na jej zakończenie. Zmiana edycji lub aktualizacja sterownika graficznego może wymagać nowego pamięci podręcznej Shadera.
4. Zaznacz aktywny profil, a następnie wybierz Odtwórz. Jeśli przycisk pozostaje zablokowany, wykonaj oczekiwany krok bezpośrednio pod nim.

**Utrzymanie wybranej edycji.** Jeśli tylko zainstalowana edycja różni się od zapisanego wyboru, launcher może pokazać go tymczasowo. Aby ją zachować, wybierz jej język, nawet jeśli jest już podświetlony, a następnie wybierz Sprawdź i zastosować. Anulowanie pozostawia zapisane wydanie bez zmian. Jeśli masz kilka edycji i żaden nie jest wybrany, wybierz najpierw tytuł ID.

Zachowaj swoją grę, PUP, oszczędza i eksportu profilu prywatny. Udane sprawdzanie haszu ustanawia tylko tożsamość pliku. Przed udostępnieniem zrzutu ekranu lub raportu usunąć ścieżki osobiste i powiadomienia.

---

[Pierwsze kroki](../README.md#pierwsze-kroki) · [Pierwsze uruchomienie](#pierwsze-uruchomienie) · [Konfiguracja kontroli](PLAYER.md#sterowanie)

[Przygotowanie gry i pierwsze uruchomienie](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml)

### Rozpoczęcie kolejnej sesji

Wybierz profil po nazwie i awatarze. Sprawdź edycję pod konfiguracją gry i użyj gry Play. Ponowne wykorzystanie przygotowanych plików do innych profili na tym PC. Po aktualizacji sterownika lub zmianie skali rendering- scale, sprawdź, czy ponownie wymagane jest przygotowanie Shadera.

Jeśli Play jest niedostępny, przeczytaj oczekiwany krok bezpośrednio pod nim. Użyj konfiguracji gry → Baza danych do zlokalizowania pakietu źródłowego lub przygotowanego katalogu. W informacji wyszukaj profile, cienie lub HUD, aby znaleźć pomoc bez otwierania przeglądarki. · [Przygotowanie gry → Baza danych](Profiles.md#znajdź-pliki-w-bazie-danych)

## Aktualizacje

**Na którą wersję się patrzysz?** Pasek tytułowy i menu profilu pokazują zainstalowaną wersję <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified. Konfiguracja gry pokazuje wersję gry i sprawdza oprogramowanie systemowe <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita oddzielnie. Na przykład, oglądanie 3.74 obok 1.00 jest normalne, jeśli grasz bez opcjonalnego systemu transdermalnego.

| Co się zmieniło? | Co sprawdzić |
| --- | --- |
| Wersja <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified | W menu profilu wybierz numer wersji, aby przeczytać zainstalowane notatki, jeśli są dostępne. Sprawdź aktualizacje nie ma źródła aktualizacji w tej wersji. [Eksportuj każdy profil gracza](Profiles.md#na-komputerze-źródłowym) przed zmianą wersji. Repozytorium ZIP nie może zaktualizować launchera. |
| Podstawowa wersja gry · 1.00 | Sprawdź swój tytuł ID. Jeśli masz tylko aktualizację, najpierw zaimportuj oryginalną grę. Opakowanie leku 1.00 nie wymaga plastra. [Zasięg gry](Editions.md#jak-interpretować-wyniki) jest śledzony oddzielnie. · [Sprawdź identyfikator gry](Setup.md#wybierz-swoje-wydanie-gry) |
| Oficjalny system transdermalny · 1.02 | Zatrzymaj bazę 1.00. Dopasuj tytuł ID na obu kopiach i za[importuj aktualizację](#3-importuj-grę). Pobieranie oprogramowania systemowego nie może dostarczyć tego systemu. |
| Oprogramowanie systemowe <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita · 3.74 tylko w tej wersji | Użyj konfiguracji gry → Oprogramowanie systemowe. Wybierz Pobierz lub użyj PUP z [<picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation](https://www.playstation.com/en-us/support/hardware/psvita/system-software/) Wsparcie. To nie aktualizuje gry. · [Ustawienia gry → Oprogramowanie systemowe](#4-skonfiguruj-oprogramowanie-systemowe) |
| Sterownik graficzny | Sprawdź gotowość cieniowania poniżej Play. Jeśli przygotowanie jest w toku, pozwól mu zakończyć przed porównaniem wydajności. · [porównywanie wyników](Comparison.md#porównaj-wyniki-dwóch-prób) |

<details>
<summary>Przed i po zmianie wersji</summary>

**Przed** · Zakończ sesję i wróć do launchera. Przechowywać poprzedni wywóz nienaruszony i zapisać nowy pod inną nazwą. Profile ZIP zawierają dane osobowe i nie są zaszyfrowane. Zachowaj je dla siebie.

**Po** · Potwierdź aktywny gracz, tytuł ID i wersję gry. Użyj listy kontrolnej profilu do porównania znanego punktu kontrolnego, preset HUD i zdobytej liczby trofeów. Jeśli postęp wygląda źle, wstrzymaj się przed napisaniem nowego zapisu. · [lista kontrolna profilu](Profiles.md#sprawdź-czy-przeniesienie-profilu-się-powiodło) · [przerwa przed zapisaniem nowego zapisu](Profiles.md#brak-zapisanych-postępów)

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

**Coś przestało działać?** Jeśli to samo działanie działało na poprzedniej wersji, [zgłosić regresję](Reports.md#czy-to-działało-wcześniej). Jeżeli konfiguracja nie została ukończona, należy [zidentyfikować pierwszy zablokowany krok](../SUPPORT.md#zgłoszenia-dotyczące-konfiguracji). Możesz zgłosić obserwację bez ponownego zainstalowania starszej wersji.

## Poradnik dotyczący launchera

<details open><summary><strong>🎮 Konfiguracja PC, profile i menu główne</strong></summary>

#### Windows 11, Windows 10 i konfiguracja komputera

<p><strong>Zalecany system.</strong> Korzystaj z oficjalnej, licencjonowanej i aktywowanej wersji systemu <a href="https://www.microsoft.com/windows/windows-11"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11</a> x64 z najnowszymi aktualizacjami. Do użytku domowego nadają się edycje Home i Pro. Launcher nie wymaga subskrypcji <a href="https://www.microsoft.com/microsoft-365"><picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft 365</a>, nie prosi o klucz systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows ani nie zarządza aktywacją.</p>

<p>Zgodność z systemem <a href="https://support.microsoft.com/en-us/windows/deployment/updates-lifecycle/windows-10-support-has-ended-on-october-14-2025"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10</a>. Standardowe wsparcie dla systemu Windows 10 w edycjach Home i Pro zakończyło się 14 października 2025 r. Wydania LTSC i rozszerzone aktualizacje zabezpieczeń mają osobne harmonogramy. Zgodność zależy od kompilacji systemu, sterowników i składników systemowych. Nie wszystkie wydania Windows 10 zostały przetestowane.</p>

<p><strong>Interfejs i gra.</strong> Pakiet <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 zawiera.<picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NET. Menu wymaga <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft Edge WebView2 Runtime</a>. Jeśli okno jest puste, sprawdź czas uruchomienia i napraw go za pomocą instalatora Microsoft w razie potrzeby. Gra renderer potrzebuje sterownika <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. Uzyskaj aktualizacje sterowników od producenta grafiki lub PC.</p>

#### Pierwsze uruchomienie i personalizacja

<p>Przy pierwszym uruchomieniu lub dodawaniu profilu kliknij ikonę ołówka i wybierz jeden z 27 awatarów. Wybierz język menu. Pseudonim musi mieć 10–24 znaki bez spacji. Dozwolone są wyłącznie litery alfabetu angielskiego, cyfry i symbole (<code>! ? . _ -</code>). Użyj co najmniej jednej wielkiej litery, jednej cyfry i jednego z tych symboli.</p>

<p>Dziewięć segmentów u dołu ekranu pokazuje bieżący etap konfiguracji. Po wpisaniu pseudonimu otworzą się kolejno sekcje „Ekran”, „Grafika”, „Dźwięk”, „Sterowanie”, „Interfejs (HUD)”, „Przygotowanie gry”, „Kody” i „Informacje”. Nie musisz włączać kodów.</p>

<p>Zmiany zapisują się automatycznie. Przyciski „Wstecz” i „Dalej” służą do przechodzenia między krokami. Po zapisaniu pseudonimu launcher wznowi konfigurację przy kolejnym uruchomieniu. Przycisk „Utwórz profil” otwiera menu główne.</p>

<p>Pierwszy profil jest wymagany. Aby usunąć tworzony dodatkowy profil, wybierz „Anuluj” pod paskiem postępu, a po dwóch sekundach wybierz „Przerwij”. Następnie sprawdź, który profil jest aktywny.</p>

#### Menu główne i kolejne etapy uruchamiania gry

<p><strong>Pierwsze kroki.</strong> Wybierz profil w menu głównym. Jeśli przycisk „Graj” jest nieaktywny, sprawdź pozycje poniżej. Najpierw zweryfikuj grę i oprogramowanie systemowe, a następnie przygotuj shadery. Ekran, grafikę, sterowanie, HUD i dźwięk możesz skonfigurować przed rozpoczęciem misji.</p>

<p><strong>Zapisywanie zmian.</strong> Standardowe ustawienia są stosowane na bieżąco. Wybierz „Zapisz”, aby je zachować. Jeśli przy wyjściu pojawi się pytanie, wybierz „Zapisz” lub „Anuluj”. Nazwane zestawy ustawień tworzy się osobno.</p>

<p><a href="PLAYER.md#muzyka-w-menu">Muzyka menu</a>. Na ekranie głównym wybierz rekord, aby zatrzymać lub wznowić odtwarzanie. Jeśli utwór nie zostanie wczytany, wybierz ponownie rekord, aby ponownie spróbować. Przeciągnij przez formę fali za pomocą myszy lub palca szukać. Naciśnij <kbd>Tab</kbd>, aby osiągnąć linię czasową. Naciśnij lewy lub prawy klawisz strzałki, aby przesunąć jedną sekundę na raz. Na sterowniku skoncentruj oś czasu, naciśnij przycisk Potwierdź, a następnie naciśnij w lewo lub w prawo na D- pad. Naciśnij przycisk Potwierdź lub Wróć do końca.</p>

<p><strong>Odnośniki i dostępność funkcji.</strong> Na dole ekranu domowego, lewy kod QR otwiera <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>. Płyta wspierająca łączy się z <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a>. Na górze informacji trzy kody QR otwierają <a href="https://github.com/VasyanVC">profil <picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub</a> <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> i <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a>. Aby otworzyć prywatne repozytorium <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified, zaloguj się na <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub z kontem, które ma dostęp. Repozytorium ZIP zawiera zasoby dokumentacji i wsparcia. Nie zawiera wersji odtwarzalnej. Zmiany i Native Sync nie są jeszcze dostępne. Native Sync jest bieżącą etykietą menu. Plan działania wymienia integrację Vita Sync jako planowane prace. · <a href="ROADMAP.md#kolejność-prac-nad-wersjami-na-poszczególne-platformy">plan rozwoju</a></p>
</details>

<details open><summary><strong>📦 Pakiety, archiwa i pliki tymczasowe</strong></summary>

#### Twoja kopia gry i oprogramowanie systemowe

<p><strong>Pliki źródłowe.</strong> W sekcji „Przygotowanie gry” wybierz folder lub pakiet z własnego egzemplarza gry. Jeśli pozwalają na to prawo i warunki licencji, możesz utworzyć lokalny obraz swojego egzemplarza. Sprawdź zgodność regionu i wersji aktualizacji. Pakiety z różnych wydań mogą być niezgodne.</p>

<p><strong>Oprogramowanie systemowe.</strong> Oprogramowanie systemowe trzeba uzyskać oddzielnie. Przy pobieraniu i używaniu go przestrzegaj warunków dostawcy. Instrukcję instalacji pliku PUP znajdziesz w sekcji oprogramowania systemowego.</p>

<p><strong>Weryfikacja.</strong> Wybierz Zaznacz, aby odświeżyć status zainstalowanych plików. Ready wskazuje kontrole zgodności technicznej, które nie mogą ustalić pochodzenia lub praw do dotacji. Baza danych pokazuje, gdzie znajduje się źródło i przygotowane dane.</p>

<p><strong>Zapisy gry.</strong> Utwórz nowy profil lub zaimportuj własne archiwum. Przed importem lub resetowaniem wykonaj kopię zapasową postępów. Oryginalne pliki gry, aktualizacje i pliki osobiste przechowuj poza biblioteką roboczą.</p>

#### Przygotowanie gry i sprawdzanie wersji

<p><strong>Pierwsze kroki.</strong> Wybierz folder gier lub oprogramowanie pakietowe i systemowe w dowolnej kolejności. Wersja 1.00 wystarczy do normalnej gry. Praktyka wymaga dopasowania aktualizacji 1.02. Wybierz język i wybierz opcję Sprawdź i stosuj. Podczas wstępnej konfiguracji, Dalej stosuje również te zmiany.</p>

<p><strong>Wydania regionalne.</strong> PCSE00097 (<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US), PCSB00213 (<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europa), PCSB00232 (Rosja i Polska) i PCSG00135 (Japonia) używają oddzielnych folderów. Wersja 1.00 wymaga dopasowania regionalnych <picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;runtime. Opcjonalna aktualizacja 1.02 musi pasować do regionu gry. Dostępne języki różnią się w zależności od wydania. Kilka ulepszeń i oszustów cel 1.02.</p>

<p><strong>Zmiana wydania gry.</strong> W konfiguracji gry wybierz zainstalowaną edycję i dostępny język. Możesz się przełączyć bez importowania tych samych plików ponownie. Wybierz opcję Sprawdź i zastosuj, a następnie sprawdź gotowość cieniowania. Twój aktywny profil pamięta wybór. Użyj oddzielnych profili, aby oddzielić postęp od siebie.</p>

<p><strong>Foldery i pakiety.</strong> Wybierz katalog gier dla pobranych danych. Na opakowaniu widnieje lista PKG, ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z i <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Rozszerzenie pozwala wybrać plik, ale zawartość nadal potrzebuje oczekiwanego układu. Aktualizacja nie może zastąpić gry podstawowej. Możesz wybrać pliki w dowolnej kolejności. Jeśli wliczone jest PUP, launcher instaluje go najpierw, a następnie gra bazowa, a następnie dopasowanie aktualizacji.</p>

<p><strong>Jeżeli weryfikacja się nie powiedzie.</strong> Sprawdź, czy folder jest dostępny, czy dysk ma wolną przestrzeń i czy wersja pakietu pasuje. Skopiuj postęp przed ponownym importem. Unikaj mieszania plików z czyjejś instalacji. <a href="Editions.md#znajdź-język-gry">Sprawdź języki dla każdego tytułu ID</a> przed importem innej edycji.</p>

#### Import plików ZIP, 7z, RAR i PKG

<p><strong>Korzystanie z launchera.</strong> W konfiguracji gry wybierz opcję pakietu. Dla ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z i <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR wersja ta wywołuje instalację <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> w C:\ Pliki programu\ 7-Zip\ 7z.exe. Pojedynczy PKG może być wybrany bezpośrednio bez wcześniejszego umieszczania go w ZIP. · <code>C:\Program Files\7-Zip\7z.exe</code></p>

<p><strong>Co można umieścić w jednym archiwum.</strong> W jednym archiwum umieść pliki tylko jednego wydania. Może ono zawierać grę podstawową i jedną aktualizację albo tylko jeden z tych elementów. Program szuka plików PKG i folderów zawierających sce_sys/param.sfo. Jeśli gra znajduje się w zagnieżdżonym archiwum ZIP, najpierw rozpakuj je osobno.</p>

<p><strong>Ręczne rozpakowanie.</strong> Otwórz własne archiwum w programie <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip, wybierz „Wypakuj” i wskaż osobny, pusty folder. Zachowaj strukturę folderów. Jeśli po rozpakowaniu otrzymasz plik PKG, wskaż go w launcherze. W przypadku rozpakowanej gry wybierz folder, w którym bezpośrednio znajduje się katalog sce_sys. Nie łącz folderów z różnych wydań.</p>

#### Ograniczenia importu i pliki tymczasowe

<p><strong>Przed rozpakowaniem.</strong> Program sprawdza listę pozycji w archiwum. Odrzuca zaszyfrowane pozycje, łącza, powtarzające się ścieżki oraz ścieżki prowadzące poza folder docelowy. Archiwum może zawierać do 50 000 pozycji i maksymalnie 8 GiB danych po rozpakowaniu.</p>

<p><strong>Wolne miejsce na dysku.</strong> Na dysku z folderem tymczasowym musi być miejsce na rozpakowane dane i co najmniej 256 MiB zapasu. Biblioteka robocza zajmuje dodatkowe miejsce na dysku docelowym. Nawet jeśli biblioteka znajduje się na innym dysku, sprawdź wolne miejsce na dysku z folderem tymczasowym systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.</p>

<p><strong>Po rozpakowaniu.</strong> Na rozpakowanie archiwum przewidziano maksymalnie pięć minut. Następnie program sprawdza ścieżki rozpakowanych plików, typy pakietów i wydania gry. Po normalnym zakończeniu operacji usuwa folder tymczasowy. Kontrole te nie potwierdzają autentyczności plików. Korzystaj z archiwów z zaufanych źródeł.</p>
</details>

<details open><summary><strong>💾 Oprogramowanie systemowe, języki i przechowywanie</strong></summary>

#### Pobieranie i instalowanie oprogramowania systemowego

<p><strong>Dwie metody instalacji.</strong> Wybierz lokalny.pup lub wybierz Pobierz. Obie ścieżki obecnie weryfikują oficjalny rozmiar pliku <a href="https://www.playstation.com/en-ca/legal/ps-vita-system-software-license-agreement/"><picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita</a> 3.74 i <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a> w stosunku do znanych wartości. Rozbieżności są odrzucane.</p>

<p><strong>Jak działa przycisk pobierania.</strong> Launcher żąda strony sprzedawcy i lokalizuje aktualizację systemu. Dostępność zależy od sprzedawcy. Adresy, dostępność regionalna i warunki mogą ulec zmianie. Jeśli pobranie nie powiodło się, możesz wybrać kompatybilny plik, który uzyskałeś zgodnie z prawem wcześniej. Link PSVUPDAT.PUP otwiera stronę <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony z informacjami o oprogramowaniu systemowym. Jeśli launcher nadal zgłasza brakujące pliki, zostaw folder na miejscu. <a href="#4-skonfiguruj-oprogramowanie-systemowe">Ponownie zainstaluj oprogramowanie systemowe</a> za pomocą Pobierania lub oryginalnego 3.74 PUP. Launcher sprawdza rekord wersji i dwa wymagane moduły.</p>

<p><strong>Oddzielne aktualizacje.</strong> Aktualizacja oprogramowania systemowego i aktualizacja gry służą różnym celom. Instalacja jednej nie aktualizuje drugiej. Pobieranie oprogramowania systemowego nie obejmuje poziomów, zapisów ani aktualizacji gry.</p>

#### Język launchera, język gry i region

<p><strong>Język launchera.</strong> Korzystanie z języka gry również ustawia launcher i nakłada języki. Następnie można zmienić język interfejsu w menu profilu. Wybór ten jest zapisany dla aktywnego profilu. Ma to wpływ na etykiety, komunikaty, informacje o poślizgu i lokalne powiadomienia o trofeach. Pozostawia tekst w grze, dialog i filmy bez zmian.</p>

<p><strong>Język gry.</strong> Launcher sprawdza wybór z językami wykrytymi w instalacji. Jeśli brakuje języka, sprawdź swoje wydanie i pliki. Selektor nie pobiera tłumaczeń ani nie dostarcza brakujących nagrań głosowych.</p>

<p><strong>Region i przenoszenie danych.</strong> Region pozwala rozróżnić wydania gry. Przed przeniesieniem zapisów między wydaniami wykonaj kopię zapasową. Ten sam język nie gwarantuje zgodności zapisów gry ani aktualizacji z innym wydaniem.</p>

#### Miejsce na dysku, pliki robocze i kopie zapasowe

<p><strong>Lokalizacje plików.</strong> Otwórz konfigurację gry → Baza danych. Wybierz zainstalowaną edycję, aby zlokalizować pakiet źródłowy, wyodrębnione pliki, media, aktywa, oprogramowanie systemowe, profil, Launcher i diagnostyka. Pokaż wybór pliku. Open wchodzi do folderu. Wpisy zależą od dostępnych danych.</p>

<p><strong>Zapis na dysku.</strong> Import, rozpakowywanie, przygotowanie gry, zmiany ustawień i sama rozgrywka powodują tworzenie lub aktualizowanie plików lokalnych. Zachowaj oddzielne kopie oryginalnego obrazu gry i aktualizacji systemu. Biblioteka służy do przechowywania plików roboczych.</p>

<p><strong>Przed przenoszeniem plików.</strong> Zamknij grę i poczekaj na zakończenie operacji na plikach. Każdy potrzebny profil wyeksportuj osobno. Po przeniesieniu sprawdź, czy launcher wykrywa bibliotekę i poprawnie wczytuje profil oraz postępy. Dopiero wtedy usuń stare kopie.</p>
</details>

---

<sub>[↑ Wróć do pierwszego uruchomienia](README.md#pierwsze-uruchomienie) · [Wszystkie poradniki](README.md) · [Uzyskaj pomoc](../SUPPORT.md#rozwiązania-według-objawów)</sub>
