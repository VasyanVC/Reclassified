# Przewodnik po projekcie

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Wybierz język</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Projects.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Projects.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Projects.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Projects.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Projects.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Projects.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Projects.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Projects.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#pierwsze-kroki"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Wszystkie poradniki</a> › <a href="README.md#materiały-o-projekcie">🧩 Materiały o projekcie</a></sub></p>

📦 [Windows x64 · 0.0.1](https://github.com/VasyanVC/Reclassified/releases) · [src · 0.0.2](https://github.com/VasyanVC/Reclassified/tree/main/src) · [Kod źródłowy i kompilacja](../../../src/BUILD.txt) · [GPL-3.0-only](../../../LICENSE)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Powiązane tematy w launcherze</strong></summary>

Otwórz informacje w launcherze i wybierz sekcję lub skorzystaj z poniższych linków, by przeczytać te same tematy tutaj.

- 📦 **<a href="../../../docs/guide/pl.md#03-konfiguracja-i-uruchomienie">03 Konfiguracja i uruchomienie</a>** — <a href="../../../docs/guide/pl.md#dobrowolne-wsparcie-autora">Dobrowolne wsparcie autora</a>
- 🛠️ **<a href="../../../docs/guide/pl.md#07-moja-praca-nad-projektem">07 Moja praca nad projektem</a>** — <a href="../../../docs/guide/pl.md#moja-praca-nad-projektem">Moja praca nad projektem</a>
- ⚙️ **<a href="../../../docs/guide/pl.md#08-technologia-i-dane">08 Technologia i dane</a>** — <a href="../../../docs/guide/pl.md#porównanie-analizowanych-projektów">Porównanie analizowanych projektów</a> · <a href="../../../docs/guide/pl.md#przeanalizowane-rekompilatory-i-sdk">Przeanalizowane rekompilatory i SDK</a>

</details>

[🧩 Informacje prawne o komponentach](Notices.md) · [📜 Licencje](Rights.md) · [👥 Twórcy](#twórcy) · [Wsparcie AI](AI.md)

## Z czego korzysta Reclassified

| Projekt | Rola |
| --- | --- |
| [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) | Statyczna translacja kodu i środowisko wykonawcze zapewniające usługi konsoli <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita używane przez tę grę. |
| [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM](https://github.com/llvm/llvm-project) i [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw](https://github.com/mstorsjo/llvm-mingw) | Kompilacja wygenerowanego kodu C i środowiska wykonawczego dla systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. |
| [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK) | [Rekonstrukcja obrazu <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR i wyostrzanie <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS w menu grafiki](PLAYER.md#amd-fsr). |
| [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://github.com/libsdl-org/SDL) i [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) | Obsługa okna, urządzeń i grafiki w obecnej wersji na PC. |

Szczegóły licencji zawierają [informacje prawne o komponentach](../../../docs/NOTICES.txt). [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) samodzielnie prowadzi projekt.

## Jak inne projekty podchodzą do problemu

Te materiały opisują inne implementacje. Wymienienie projektu nie oznacza wspólnego kodu, zgodności, poparcia ani powiązań między projektami.

| Pytanie | Dodatkowe materiały |
| --- | --- |
| W jaki sposób rekompilator statyczny obsługuje przepływ sterowania? | Dokumentacja [<picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp](https://github.com/N64Recomp/N64Recomp) i [<picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenonRecomp](https://github.com/hedge-dev/XenonRecomp) opisuje translację kodu różnych procesorów. |
| Jak twórcy wersji gier na inne platformy korzystają z tych narzędzi? | [<picture><img src="../../../docs/marks/zelda64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Zelda64Recomp](https://github.com/Zelda64Recomp/Zelda64Recomp) korzysta z <picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp, a [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NocturneRecomp](https://github.com/birabittoh/NocturneRecomp) z <picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK. |
| Dlaczego program po translacji potrzebuje środowiska wykonawczego? | [<picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64ModernRuntime](https://github.com/N64Recomp/N64ModernRuntime) i [<picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK](https://github.com/rexglue/rexglue-sdk) pokazują, jak zintegrować środowisko wykonawcze z platformą. |
| Dlaczego programy GPU wymagają osobnej obsługi? | Dokumentacja [<picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenosRecomp](https://github.com/hedge-dev/XenosRecomp) opisuje narzędzie do translacji kodu graficznego dla konsoli <picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified korzysta z mechanizmów graficznych konsoli <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita. |
| Co opisuje dokumentacja projektu poświęconego jednej grze na konsolę <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita? | Projekty [<picture><img src="../../../docs/marks/ssdelta.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ss-delta](https://github.com/vita-recomps/ss-delta), [<picture><img src="../../../docs/marks/vita-recomps.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;utakata](https://github.com/vita-recomps/utakata) i [<picture><img src="../../../docs/marks/psnova.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Phantasy Star Nova Recomp](https://github.com/aggc01/phantasy-star-nova-recomp) opisują własne konfiguracje, sterowanie i stan prac. W przypadku tej gry skorzystaj z [poradnika instalacji <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](Installation.md). |
| Jak emulator obsługujący wiele gier przedstawia ich zgodność? | [<picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K](https://github.com/Vita3K/Vita3K), [<picture><img src="../../../docs/marks/pcsx2.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PCSX2](https://github.com/PCSX2/pcsx2) i [<picture><img src="../../../docs/marks/rpcs3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RPCS3](https://github.com/RPCS3/rpcs3) opisują obsługę poszczególnych gier i systemów. |
| Gdzie znaleźć narzędzia do analizy oraz projekty dotyczące zachowania gier? | [<picture><img src="../../../docs/marks/ghidra.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ghidra](https://github.com/NationalSecurityAgency/ghidra) udostępnia narzędzia do inżynierii wstecznej. [<picture><img src="../../../docs/marks/awesome.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Awesome Game Decompilations](https://github.com/CharlotteCross1998/awesome-game-decompilations) i [<picture><img src="../../../docs/marks/awesome.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Awesome Decomp Games](https://github.com/SubmitGame/awesome-decomp-games) zawierają wykazy niezależnych projektów. |

## Porównanie metod

**Rekompilacja statyczna** tłumaczy instrukcje maszynowe przed rozpoczęciem gry. Dekompilacja odtwarza reprezentację wyższego poziomu na potrzeby analizy. Emulacja odwzorowuje zachowanie oryginalnego sprzętu lub środowiska programowego. Projekt może łączyć te techniki. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified wykonuje przetłumaczoną logikę gry wraz z implementacjami używanych przez nią usług systemowych.

[Wróć do README](../README.md#pierwsze-kroki) · [Przeczytaj przewodnik techniczny](TECHNOLOGY.md)

<details open><summary><strong>🔎 Inne projekty przeanalizowane podczas prac</strong></summary>

#### Porównanie analizowanych projektów

<p><strong>Statyczna rekompilacja.</strong> Dokumentacja projektów <a href="https://github.com/N64Recomp/N64Recomp"><picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp</a>, <a href="https://github.com/hedge-dev/XenonRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenonRecomp</a>, <a href="https://github.com/hedge-dev/XenosRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenosRecomp</a>, <a href="https://github.com/rexglue/rexglue-sdk"><picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue</a> i <a href="https://github.com/andrewrk/jamulator"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;jamulator</a> przedstawia różne sposoby tłumaczenia kodu maszynowego, przetwarzania shaderów i uruchamiania programów na różnych platformach z uwzględnieniem różnych formatów danych.</p>

<p><strong>Dane dostarczone przez użytkownika.</strong> Projekty <a href="https://github.com/Zelda64Recomp/Zelda64Recomp"><picture><img src="../../../docs/marks/zelda64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Zelda64Recomp</a>, <a href="https://github.com/hedge-dev/UnleashedRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;UnleashedRecomp</a> i <a href="https://github.com/HarbourMasters/Shipwright"><picture><img src="../../../docs/marks/harbourmasters.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ship of Harkinian</a> wyjaśniają, dlaczego potrzebna jest zgodna kopia gry. <a href="https://github.com/OpenMW/openmw"><picture><img src="../../../docs/marks/openmw.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenMW</a> i <a href="https://github.com/scummvm/scummvm"><picture><img src="../../../docs/marks/scummvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ScummVM</a> opisują sposób dostarczania danych gry przez użytkownika. To przydatne przykłady instrukcji konfiguracji. Każdy pakiet wymaga osobnego wykazu zawartości.</p>

<p><strong>Znaczenie tych odniesień.</strong> Zapoznanie się z dokumentacją nie oznacza wykorzystania kodu, nawiązania współpracy ani objęcia <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified licencją innego projektu. Faktycznie używane zależności i ich źródła wymieniono osobno. Informacje o materiałach wyłączonych z pakietu danego projektu dotyczą wyłącznie tego pakietu.</p>

#### Przeanalizowane rekompilatory i SDK

<p><a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> i <a href="https://github.com/sp00nznet/vitarecomp"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaRecomp</a>. Ta wersja opiera się na <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ. Osobny projekt <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;sp00nznet/vitarecomp opisuje analizę plików binarnych, tłumaczenie kodu <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> na C i biblioteki środowiska wykonawczego. Podobne nazwy narzędzi w różnych repozytoriach nie świadczą o pochodzeniu plików. Autorstwo wskazujemy zgodnie z faktycznie użytym źródłem.</p>

<p><a href="https://github.com/rexglue/rexglue-sdk"><picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK</a> i <a href="https://github.com/zonehammer/conan-recomp"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Conan Recompiled</a>. Dokumentacja <picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue opisuje narzędzia i środowisko wykonawcze dla projektów <a href="https://www.xbox.com/"><picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360</a> oraz wymienia projekt <a href="https://github.com/xenia-project/xenia"><picture><img src="../../../docs/marks/xenia-project.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xenia</a>. <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Conan Recompiled opisuje tłumaczenie kodu <picture><img src="../../../docs/marks/chip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerPC na C++ dla <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 i odróżnia licencję własnego kodu od licencji zależności. Oba projekty posłużyły jako przykłady architektury i sposobu podawania autorstwa.</p>

<p><a href="https://github.com/vitasdk"><picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a> i biblioteki pomocnicze. Pliki nagłówkowe, identyfikatory funkcji i przykładowe programy mają różne zastosowania. <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ wskazuje bazę identyfikatorów <picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK jako źródło powiązań numerów z nazwami. Nie daje to praw do implementacji oprogramowania systemowego producenta.</p>
</details>

## Twórca

Jestem [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC), niezależnym programistą. Moje miejsce zamieszkania to Federacja Rosyjska&nbsp;<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture> / Republika Krymu&nbsp;<picture><img src="../../../docs/marks/crimea.svg" width="20" height="23" align="absmiddle" alt=""/></picture> / Miasto-bohater Sewastopol&nbsp;<picture><img src="../../../docs/marks/sevastopol.svg" width="19" height="23" align="absmiddle" alt=""/></picture>. Mam od 20 do 35 lat. Z wykształcenia jestem ekonomistą i specjalistą w dziedzinie finansów. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified to mój pierwszy projekt. Chcę, by ludzie mogli grać w ulubione gry niezależnie od platformy, na której pierwotnie się ukazały. Dlatego wspieram otwarty rozwój oprogramowania, który pomaga zachować dostęp do gier. Pracuję nad wersją na <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, projektuję launcher i sprawdzam zmiany przed każdą kompilacją.

Szanuję [prawa autorskie](Rights.md#udostępnianie-i-podawanie-autorstwa). Oznacza to dla mnie korzystanie z materiałów zgodnie z prawem, podawanie autorów i przestrzeganie warunków licencji. Ułatwianie dostępu do gier nigdy nie usprawiedliwia naruszania praw ich twórców.

Samodzielnie prowadzę ten niekomercyjny projekt. Korzystam z [narzędzi AI](AI.md#narzędzia-ai-używane-przy-tworzeniu-projektu), wyznaczam cele, sprawdzam wyniki i decyduję, które zmiany uwzględnić. Kolejne wersje i opisy zmian publikuję w sekcji <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a>. Wsparcie na <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> jest dobrowolne.

[Moja strona na <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty](https://boosty.to/vasyanvc) · [Tablica podziękowań](#tablica-podziękowań) · [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified na <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHubie](https://github.com/VasyanVC/Reclassified)

## Twórcy

| Projekt lub narzędzie | Rola w <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified | Profile w serwisie <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub |
| --- | --- | --- |
| [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md) | Kierunek rozwoju projektu, adaptacja gry, launcher, interfejs i testy | [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) |
| [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) | Rekompilator statyczny i środowisko wykonawcze | [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon](https://github.com/TheLostPantheon) · [Współtwórcy](#współtwórcy-project-nativ) |
| [<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLM](https://docs.z.ai/guides/overview/overview) przez [<picture><img src="../../../docs/zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZCode](https://zcode.z.ai/en) | Implementacja głównych funkcji, architektura i podział na moduły | [<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Z.ai](https://github.com/zai-org) |
| [<picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek](https://www.deepseek.com/) przez [<picture><img src="../../../docs/opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenCode](https://opencode.ai/docs/) | Główna pomoc w testach, usuwaniu błędów, poprawie wydajności, integracji funkcji i projektowaniu interfejsu | <picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [DeepSeek](https://github.com/deepseek-ai) |
| <picture><img src="../../../docs/chatgpt-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [ChatGPT](https://chatgpt.com/) (<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [Codex](https://openai.com/codex/)) | Dodatkowa pomoc w analizie dzienników kompilacji, wprowadzaniu konkretnych poprawek i sprawdzaniu regresji w wydajności, przebiegu operacji i interfejsie | [<picture><img src="../../../docs/marks/openai.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenAI](https://github.com/openai) · [Repozytorium projektu <picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex](https://github.com/openai/codex) |

<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC rozwija <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified i decyduje o wydaniach. Ostatnie trzy pozycje to narzędzia używane podczas prac nad projektem. Do gry nie potrzeba konta w usłudze AI ani klucza API. [Jak wykorzystano AI](AI.md#narzędzia-i-podział-zadań)

<details><summary>Prześledź prace wymienionych twórców</summary>

| Co się zmieniło? | Historia w serwisie <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub |
| --- | --- |
| Opis projektu i stan prac | [Historia zmian w README](https://github.com/VasyanVC/Reclassified/commits/main/README.md) |
| Wyniki pomiarów | [Historia zmian w poradniku dotyczącym wydajności](https://github.com/VasyanVC/Reclassified/commits/main/docs/Performance.md) |
| Autorstwo i podziękowania | [Historia zmian na liście twórców](https://github.com/VasyanVC/Reclassified/commits/main/docs/Projects.md) |
| Rekompilator i środowisko wykonawcze projektu źródłowego | [Commity w projekcie <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ](https://github.com/TheLostPantheon/nativ/commits/main/) |

Pierwsze trzy linki prowadzą do historii dokumentacji w tym repozytorium. Zmiany w projekcie źródłowym mogą trafiać do kompilacji <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified z opóźnieniem.

</details>

### Współtwórcy Project Nativ

[<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon](https://github.com/TheLostPantheon) rozwija <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ. Na [liście współtwórców](https://github.com/TheLostPantheon/nativ/blob/main/CONTRIBUTORS.md) projektu wymieniono również poniższe osoby za kod, badania lub pomysły wykorzystane w Nativ.

- [Tzeentchnet](https://github.com/Tzeentchnet) — raportowanie informacji o oprogramowaniu systemowym w <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, dokumentacja kompilacji i analiza grafiki.
- [Luufen](https://github.com/Luufen) — buforowanie wyników kompilacji środowiska wykonawczego, dekodowanie dźwięku i obsługa instrukcji.
- [Ecstatic-Magician](https://github.com/Ecstatic-Magician) — obsługa tekstur z paletą kolorów.
- [nckstwrt](https://github.com/nckstwrt) — poprawka dotycząca odczytów z kolejki po dekompresji.

[Wersja kodu źródłowego](https://github.com/TheLostPantheon/nativ/blob/b8364cdc9f6a404264634172a8a268f2abb6da9e/CONTRIBUTORS.md) · [Informacja o licencji <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ](../../../docs/NOTICES.txt#L30) · [Zaproponuj poprawkę na liście twórców](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml)

### Historia projektu

<details open><summary><strong>👥 Role w projekcie opisane przez autora</strong></summary>

<p><a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a></p>

<p><strong>Project Creator</strong> — Określam wizję projektu i decyduję, które oryginalne funkcje zachować na PC.</p>

<p><strong>Game Producer</strong> — Planuję kolejne etapy projektu, ustalam priorytety na podstawie opinii graczy i decyduję, które zmiany trafią do każdej aktualizacji.</p>

<p><strong>Visual Designer</strong> — Projektuję identyfikację wizualną, logo, typografię i animacje okien.</p>

<p><strong>UI/UX Designer</strong> — Projektuję nawigację, wyszukiwarkę i układy ustawień dostosowujące się do wielkości okna.</p>

<p><strong>UI Programmer</strong> — Wdrażam przejścia między panelami, przenoszenie zaznaczenia między elementami za pomocą kontrolera i zapisywanie ustawień między sesjami.</p>

<p><strong>Launcher Developer</strong> — Tworzę mechanizmy wstępnej konfiguracji, weryfikacji wydań i migracji profili oraz bazę danych.</p>

<p><strong>Tools Engineer</strong> — Tworzę narzędzia do porównywania klatek, sprawdzania zasobów i diagnozowania problemów z kompilacjami.</p>

<p><strong>HUD Programmer</strong> — Tworzę edytor HUD i dostosowuję skalę, punkty zakotwiczenia oraz wyrównanie liczników, podpowiedzi i ikon przycisków.</p>

<p><strong>PC Port Engineer</strong> — Integruję środowisko wykonawcze <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ z launcherem i dostosowuję uruchamianie gry do systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64.</p>

<p><strong>Graphics Programmer</strong> — Wdrażam ustawienia rozdzielczości renderowania i pola widzenia oraz podgląd obrazu przed zmianą i po niej.</p>

<p><strong>Rendering Engineer</strong> — Sprawdzam klatki renderowane za pomocą interfejsu <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan, wygląd cieni i sposób nakładania elementów HUD w różnych rozdzielczościach.</p>

<p><strong>Technical Artist</strong> — Porównuję oświetlenie, kolory i jasność z nagraniami oryginalnej gry oraz dostosowuję gammę i szczegółowość cieni.</p>

<p><strong>Shader Programmer</strong> — Dostosowuję przetwarzanie obrazu w shaderach i sprawdzam w ruchu efekty wygładzania krawędzi, wyostrzania oraz korekcji kolorów.</p>

<p><strong>Performance Engineer</strong> — Analizuję czasy renderowania klatek, optymalizuję przygotowanie shaderów i konfiguruję monitorowanie wydajności.</p>

<p><strong>Input Programmer</strong> — Wdrażam obsługę myszy, klawiatury i kontrolera, zmianę przypisań oraz wibracje.</p>

<p><strong>Gameplay Programmer</strong> — Wdrażam obsługę zmiany postawy postaci, opcje treningowe i wbudowane modyfikatory rozgrywki.</p>

<p><strong>Systems Designer</strong> — Określam, jak ustawienia treningu wpływają na postępy i które wyniki są zapisywane w profilu gracza.</p>

<p><strong>Audio Programmer</strong> — Wdrażam osobną regulację głośności dialogów, muzyki i efektów oraz dodaję do menu możliwość odsłuchu.</p>

<p><strong>Localization Specialist</strong> — Tłumaczę teksty launchera i sprawdzam, czy mieszczą się w menu i podpowiedziach.</p>

<p><strong>Technical Writer</strong> — Piszę poradniki dotyczące konfiguracji i odzyskiwania profili, opisy ustawień oraz informacje o licencjach.</p>

<p><strong>QA Tester</strong> — Testuję tryby „Operacje”, „Próby czasowe” i „Wrogowie”. Odtwarzam zgłoszone problemy i sprawdzam poprawki.</p>

<p><strong>QA Automation Engineer</strong> — Automatyzuję testy launchera w różnych językach i rozmiarach okna. W testach regresji odtwarzam zarejestrowane klatki.</p>

<p><strong>Build Engineer</strong> — Kompiluję środowisko wykonawcze i launcher dla systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64, a następnie sprawdzam zawartość pakietu i sumy kontrolne plików.</p>

<p>Zespół <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> opracował technologię rekompilacji statycznej, na której opiera się projekt. Informacje o twórcach oryginalnej gry i jej zasobów znajdziesz w sekcji „<a href="Rights.md#twórcy-prawa-i-licencje">Prawa i warunki</a>”.</p>
</details>

<picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty: Black Ops Declassified na <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita © 2012 <picture><img src="../../../docs/marks/activision.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Activision Publishing, Inc.

### Biblioteki i materiały graficzne

- [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/), [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) i [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM](https://llvm.org/) — technologie graficzne, obsługa platformy docelowej i narzędzia kompilatora.

[<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Monocypher](https://github.com/LoupVaillant/Monocypher) · [<picture><img src="../../../docs/marks/kenney.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Kenney](https://kenney.nl/assets/input-prompts) · [<picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK](https://vitasdk.org/) · [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL Gamepad](https://wiki.libsdl.org/SDL3/SDL_GamepadType)

[<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Dear ImGui](https://github.com/ocornut/imgui) ([ocornut](https://github.com/ocornut)) · [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw](https://github.com/mstorsjo/llvm-mingw) ([mstorsjo](https://github.com/mstorsjo)) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9](https://github.com/Thealexbarney/LibAtrac9) ([Thealexbarney](https://github.com/Thealexbarney)) · [<picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA](https://github.com/iryoku/smaa) ([iryoku](https://github.com/iryoku)) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image](https://github.com/nothings/stb) ([nothings](https://github.com/nothings))

[Teksty licencji i informacje prawne o komponentach](../../../docs/NOTICES.txt)

<details open><summary><strong>🧭 Cele projektu, jego rozwój i dobrowolne wsparcie</strong></summary>

#### Cele i dystrybucja projektu

<p><strong>Cel.</strong> W launcherze przygotuj pliki, wybierz profil i uruchom grę z zapisanymi ustawieniami. Jeśli kilka osób korzysta z tego samego komputera, utwórz dla każdej z nich osobny profil, aby rozdzielić zapisy gry i ustawienia sterowania.</p>

<p><strong>Warunki dystrybucji.</strong> Zasady korzystania z każdego komponentu, jego modyfikowania i rozpowszechniania określa jego licencja. Decyzja o bezpłatnej dystrybucji <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified nie ogranicza dodatkowo praw wynikających z tych licencji.</p>

<p>Ta wersja uruchamia tylko <a href="https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified"><picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty®: Black Ops Declassified</a>. Launcher dobiera środowisko wykonawcze do wydania i wersji gry. Środowisko porównuje sumy <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a> wymaganych plików ze znanymi wartościami. Zmiana nazwy innej gry nie zmienia tych sum. Niezgodność blokuje start.</p>

#### Utrzymanie projektu i jego aktualizacje

<p><strong>Rola autora.</strong> <a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a> odpowiada za dostosowanie projektu do gry, interfejs launchera i integrację ustawień systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified bazuje na <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>. Decyzje o wydaniu nowych wersji obu projektów zapadają niezależnie.</p>

<p><strong>Różnice między wersjami.</strong> Sterowanie, układ HUD, opcje grafiki i sposób przygotowania danych mogą się różnić od oryginalnej gry i innych wersji opartych na <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ. Instrukcje dotyczące innych wersji mogą wskazywać inne foldery, polecenia lub formaty konfiguracji.</p>

<p><strong>Proces wydawania nowych wersji.</strong> Autor <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified wybiera zmiany, sprawdza zgodność i decyduje o terminie publikacji. Zmiany w projekcie źródłowym nie trafiają do Reclassified automatycznie. Przed aktualizacją sprawdź zainstalowaną wersję w menu profilu, przeczytaj informacje o wydaniu i wyeksportuj profil. Aktualizacje launchera i gry są rozpowszechniane osobno.</p>

#### Dobrowolne wsparcie autora

<p>Wsparcie jest dobrowolne. Otwórz <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> w przeglądarce, aby <a href="https://boosty.to/vasyanvc">wykupić subskrypcję</a> lub <a href="https://boosty.to/vasyanvc/donate">dokonać jednorazowej wpłaty</a>. Możesz też użyć linku lub kodu QR na ekranie głównym launchera albo w sekcji „Informacje”. Przed wpłatą sprawdź, czy twórcą jest <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>.</p>

<p><strong>Równy dostęp.</strong> Dostęp do aplikacji, funkcji i aktualizacji nie zależy od wpłat. Wsparcie nie daje praw do gry ani pierwszeństwa w obsłudze i nie gwarantuje wprowadzenia konkretnej funkcji.</p>

<p><strong>Płatności.</strong> Launcher nie przyjmuje płatności ani nie prosi o dane do płatności. Przed przekazaniem środków sprawdź odbiorcę, opłaty, zasady zwrotów i politykę prywatności operatora płatności. Nie ma gwarancji, że wpłata zostanie uznana za darowiznę na cele charytatywne lub uprawni do ulgi podatkowej. Ocena zależy od okoliczności i obowiązującego prawa.</p>
</details>

## Tablica podziękowań

Na ekranie głównym widać podgląd. Gdy pojawią się pseudonimy, rozwiń listę, aby wyszukać pseudonim lub przejść do grupy. W małym oknie otwórz „Tablicę podziękowań”. Kod QR prowadzący do <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty możesz powiększyć. Aby zobaczyć oczekującą aktualizację, zamknij powiększony kod i rozwiniętą tablicę. Link i kod QR na dole tablicy wspierających prowadzą do profilu twórcy w serwisie Boosty. Osobny link do jednorazowej wpłaty znajdziesz w sekcji "Informacje".

### Wsparcie w serwisie Boosty

<p align="center"><a href="https://boosty.to/vasyanvc"><picture><source media="(max-width: 700px)" srcset="support-card-mobile.svg"><img src="support-card.svg" width="100%" alt="Wesprzyj Reclassified · Miesięczna subskrypcja lub jednorazowa wpłata · Twój pseudonim na tablicy podziękowań w launcherze · boosty.to/vasyanvc"></picture></a></p>

#### Jak wesprzeć projekt

- **[<picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Subskrypcja miesięczna ↗](https://boosty.to/vasyanvc)** — Zeskanuj kod QR, aby otworzyć stronę twórcy i wybrać poziom subskrypcji.
- **[₽ Jednorazowa wpłata ↗](https://boosty.to/vasyanvc/donate)** — Ten link otwiera formularz jednorazowej wpłaty. Nie musisz wykupywać subskrypcji.

[Bezpieczeństwo płatności](../SECURITY.md#bezpieczeństwo-płatności) · [<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](https://github.com/VasyanVC/Reclassified)

Wsparcie jest dobrowolne. [Subskrypcje](https://boosty.to/vasyanvc) i [jednorazowe wpłaty](https://boosty.to/vasyanvc/donate) nie wpływają na dostęp do funkcji, aktualizacji ani kompilacji.

<p align="center"><strong>Miesięczne ceny subskrypcji na 30 grudnia 2026 r.</strong></p>

<table align="center"><thead><tr><th align="center" width="248">Ranga w launcherze</th><th align="center" width="124"><picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;RUB</th><th align="center" width="124"><picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;USD</th><th align="center" width="124"><picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;EUR</th></tr></thead><tbody>
<tr><td align="center"><strong>Marszałek</strong></td><td align="center">5 000</td><td align="center">65,00</td><td align="center">61,00</td></tr>
<tr><td align="center"><strong>Generał</strong></td><td align="center">2 500</td><td align="center">33,00</td><td align="center">31,00</td></tr>
<tr><td align="center"><strong>Kapitan</strong></td><td align="center">1 000</td><td align="center">13,00</td><td align="center">12,20</td></tr>
<tr><td align="center"><strong>Sierżant</strong></td><td align="center">500</td><td align="center">6,50</td><td align="center">6,10</td></tr>
<tr><td align="center"><strong>Szeregowy</strong></td><td align="center">250</td><td align="center">3,30</td><td align="center">3,10</td></tr>
</tbody></table>

<p align="center">Przed płatnością sprawdź kwotę i walutę w serwisie <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty.</p>

Lista jest publiczna. Wybierz pseudonim, który chcesz udostępnić. Nie publikuj potwierdzeń wpłat ani danych płatniczych. Aktualne ceny znajdziesz na <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty.

| Sekcja | Co się pojawia |
| --- | --- |
| ₽ **[Jednorazowe wpłaty](https://boosty.to/vasyanvc/donate)** | Pseudonimy i kwoty w rublach. Lista jest uporządkowana według pseudonimów niezależnie od wysokości wpłaty. |
| 🎖️ **[Subskrypcje](https://boosty.to/vasyanvc)** | Kolejno marszałek, generał, kapitan, sierżant i szeregowy. Każda grupa zawiera pseudonimy bez cen subskrypcji. Puste grupy są ukryte. |

Najpierw pojawiają się pseudonimy zaczynające się od cyfr 0–9, następnie od liter A–Z lub a–z, a potem wszystkie pozostałe. W każdej grupie liczby są sortowane według wartości, więc 2Fox poprzedza 12Fox.

Ręcznie aktualizuję [publiczną listę wspierających](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae). Wpłata nie dodaje pseudonimu automatycznie. Launcher sprawdza listę na ekranie głównym i może wyświetlić kopię z pamięci podręcznej offline. Szczegóły opisują sekcje „[Dostęp do sieci](TECHNOLOGY.md#dane-lokalne-i-dostęp-do-sieci)” i „[Rozwiązywanie problemów](../SUPPORT.md#tablica-podziękowań)”. Nie podawaj danych płatności ani nie załączaj potwierdzeń wpłat w publicznych zgłoszeniach.

### Kto aktualizuje listę

🔐 **VasyanVC** · Każdy może wyświetlić i pobrać listę. Tylko właściciel konta twórcy może zmienić oryginał.

Launcher pobiera listę tylko z adresu wskazanego przez twórcę. Zmiany w lokalnej kopii nie wpływają na to, co widzą inni gracze. [<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Oficjalna lista · GitHub Gist](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae)

[Pełny logotyp](../../../docs/reclassified-wordmark.svg) · [Skrócony znak](../../../docs/reclassified-app-icon.svg) · [Wróć do początku](../README.md#pierwsze-kroki)

---

<sub>[↑ Wróć do materiałów o projekcie](README.md#materiały-o-projekcie) · [Wszystkie poradniki](README.md) · [Uzyskaj pomoc](../SUPPORT.md#rozwiązania-według-objawów)</sub>
