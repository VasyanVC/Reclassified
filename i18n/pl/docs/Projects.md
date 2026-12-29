# Przewodnik po projekcie

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Projects.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Projects.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Projects.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Projects.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Projects.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Projects.md) **[<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](Projects.md)** [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Projects.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#pierwsze-kroki) › [Wszystkie poradniki](README.md) › [🧩 Materiały o projekcie](README.md#materiały-o-projekcie)</sub>

[🧩 Informacje prawne o komponentach](Notices.md) · [📜 Licencjonowanie](Rights.md) · [👥 Twórcy](#twórcy) · [Wsparcie AI](AI.md)

## Z czego korzysta Reclassified

| Projekt | Rola |
| --- | --- |
| [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) | Statyczne tłumaczenie i runtime, który zapewnia usługi <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita wykorzystywane w tej grze. |
| [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM](https://github.com/llvm/llvm-project) i llvm- mingw · [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw](https://github.com/mstorsjo/llvm-mingw) | Kompiluj wygenerowany czas pracy C i hosta dla <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. |
| [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK) | Rekonstrukcja <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR i ostrzenie <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS w menu graficznym. · [Rekonstrukcja obrazu z użyciem FSR](PLAYER.md#amd-fsr) |
| [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://github.com/libsdl-org/SDL) i [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) | Integracja okna, urządzenia i grafiki na bieżącym celu PC. |

Szczegółowe informacje dotyczące licencji znajdują się w ogłoszeniach dotyczących komponentu. Projekt jest niezależnie prowadzony przez [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC). · [informacje prawne o komponentach](../../../docs/NOTICES.txt)

## Jak inne projekty podchodzą do problemu

Te odniesienia opisują inne implementacje. Wyszczególnienie projektu tutaj nie oznacza wspólnego kodu, kompatybilności, aprobaty czy przynależności.

| Pytanie | Dalsze czytanie |
| --- | --- |
| W jaki sposób rekompilator statyczny obsługuje przepływ sterowania? | [<picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp](https://github.com/N64Recomp/N64Recomp) i [<picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenonRecomp](https://github.com/hedge-dev/XenonRecomp) tłumaczenie dokumentów dla różnych przetwórców. |
| W jaki sposób porty gier korzystają z tych narzędzi? | [<picture><img src="../../../docs/marks/zelda64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Zelda64Recomp](https://github.com/Zelda64Recomp/Zelda64Recomp) wykorzystuje <picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp. NocturneRexp używa ReXGlue SDK. · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NocturneRecomp](https://github.com/birabittoh/NocturneRecomp) |
| Dlaczego przetłumaczony program potrzebuje czasu pracy? | [<picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64ModernRuntime](https://github.com/N64Recomp/N64ModernRuntime) i [<picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK](https://github.com/rexglue/rexglue-sdk) ilustrują integrację runtime i platformy. |
| Dlaczego oddzielnie obsługują programy GPU? | XenosRequip dokumentuje narzędzie do tłumaczenia graficznego dla Xbox 360. Reclassified wykorzystuje ścieżkę graficzną Vita. · [<picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenosRecomp](https://github.com/hedge-dev/XenosRecomp) |
| Jaki jest specyficzny dla danej gry dokument projektu <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita? | [<picture><img src="../../../docs/marks/ssdelta.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SS-delta](https://github.com/vita-recomps/ss-delta), [<picture><img src="../../../docs/marks/vita-recomps.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Utakata](https://github.com/vita-recomps/utakata) i [<picture><img src="../../../docs/marks/psnova.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Phantasy Star Nova Recomp](https://github.com/aggc01/phantasy-star-nova-recomp) opisują swoje własne konfiguracje, sterowanie i status. Postępuj zgodnie z przewodnikiem instalacyjnym [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](Installation.md) dla tej gry. |
| Jak wielotytułowy emulator raportuje kompatybilność? | [<picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K](https://github.com/Vita3K/Vita3K), [<picture><img src="../../../docs/marks/pcsx2.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PCSX2](https://github.com/PCSX2/pcsx2) i [<picture><img src="../../../docs/marks/rpcs3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RPCS3](https://github.com/RPCS3/rpcs3) zorganizować wsparcie wokół różnych gier i systemów. |
| Gdzie mogę zbadać narzędzia analityczne i projekty konserwacyjne? | [<picture><img src="../../../docs/marks/ghidra.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ghidra](https://github.com/NationalSecurityAgency/ghidra) zapewnia narzędzia do inżynierii wstecznej. [<picture><img src="../../../docs/marks/awesome.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/awesome.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Awesome Game Decompilations](https://github.com/CharlotteCross1998/awesome-game-decompilations) i [Awesome Decomp Games](https://github.com/SubmitGame/awesome-decomp-games) index niezależnych projektów. |

## Porównanie metod

Statyczna rekompilacja przekłada instrukcje maszyny przed grą. Decompilation odzyskuje reprezentację wyższego poziomu do analizy. Emulacja zapewnia zachowanie oczekiwane z oryginalnego sprzętu lub środowiska oprogramowania. Projekt może łączyć te techniki. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified wykonuje przetłumaczone logikę gry obok implementacji usług systemowych, które gra wykorzystuje.

[Wróć do README](../README.md#pierwsze-kroki) · [Przeczytaj przewodnik techniczny](TECHNOLOGY.md)

<details open><summary><strong>🔎 Inne projekty badane w trakcie rozwoju</strong></summary>

#### Porównanie analizowanych projektów

<p><strong>Statyczna rekompilacja.</strong> Dokumentacja projektów <a href="https://github.com/N64Recomp/N64Recomp"><picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp</a>, <a href="https://github.com/hedge-dev/XenonRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenonRecomp</a>, <a href="https://github.com/hedge-dev/XenosRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenosRecomp</a>, <a href="https://github.com/rexglue/rexglue-sdk"><picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue</a> i <a href="https://github.com/andrewrk/jamulator"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;jamulator</a> przedstawia różne sposoby tłumaczenia kodu maszynowego, przetwarzania shaderów i uruchamiania programów na różnych platformach z uwzględnieniem różnych formatów danych.</p>

<p><strong>Dane dostarczone przez użytkownika.</strong> Projekty <a href="https://github.com/Zelda64Recomp/Zelda64Recomp"><picture><img src="../../../docs/marks/zelda64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Zelda64Recomp</a>, <a href="https://github.com/hedge-dev/UnleashedRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;UnleashedRecomp</a> i <a href="https://github.com/HarbourMasters/Shipwright"><picture><img src="../../../docs/marks/harbourmasters.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ship of Harkinian</a> wyjaśniają, dlaczego potrzebna jest zgodna kopia gry. <a href="https://github.com/OpenMW/openmw"><picture><img src="../../../docs/marks/openmw.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenMW</a> i <a href="https://github.com/scummvm/scummvm"><picture><img src="../../../docs/marks/scummvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ScummVM</a> opisują sposób dostarczania danych gry przez użytkownika. To przydatne przykłady instrukcji konfiguracji. Każdy pakiet wymaga osobnego wykazu zawartości.</p>

<p><strong>Znaczenie tych odniesień.</strong> Zapoznanie się z dokumentacją nie oznacza wykorzystania kodu, nawiązania współpracy ani objęcia <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified licencją innego projektu. Faktycznie używane zależności wymieniono osobno. Informacje o materiałach wyłączonych z pakietu danego projektu dotyczą wyłącznie tego pakietu.</p>

#### Przeanalizowane rekompilatory i SDK

<p><a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> i <a href="https://github.com/sp00nznet/vitarecomp"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaRecomp</a>. Ta wersja opiera się na <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ. Osobny projekt <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;sp00nznet/vitarecomp opisuje analizę plików binarnych, tłumaczenie kodu <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> na C i biblioteki środowiska wykonawczego. Podobne nazwy narzędzi w różnych repozytoriach nie świadczą o pochodzeniu plików. Autorstwo wskazujemy zgodnie z faktycznie użytym źródłem.</p>

<p><a href="https://github.com/rexglue/rexglue-sdk"><picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK</a> i <a href="https://github.com/zonehammer/conan-recomp"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Conan Recompiled</a>. Dokumentacja <picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue opisuje narzędzia i środowisko uruchomieniowe dla projektów <a href="https://www.xbox.com/"><picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360</a> oraz wymienia projekt <a href="https://github.com/xenia-project/xenia"><picture><img src="../../../docs/marks/xenia-project.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xenia</a>. <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Conan Recompiled opisuje tłumaczenie kodu <picture><img src="../../../docs/marks/chip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerPC na C++ dla <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 i odróżnia licencję własnego kodu od licencji zależności. Oba projekty posłużyły jako przykłady architektury i sposobu podawania autorstwa.</p>

<p><a href="https://github.com/vitasdk"><picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a> i biblioteki pomocnicze. Pliki nagłówkowe, identyfikatory funkcji i przykładowe programy mają różne zastosowania. <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ wskazuje bazę identyfikatorów <picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK jako źródło powiązań numerów z nazwami. Nie daje to praw do implementacji oprogramowania systemowego producenta.</p>
</details>

## Programista

Jestem [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC), niezależny deweloper. Ja żyję w rosyjski Federacja / Republika Krymu / <picture><img src="../../../docs/marks/crimea.svg" width="20" height="23" align="absmiddle" alt="Coat of arms of Crimea"/></picture>&nbsp;Hero Miasto Sewastopol. Mam od 20 do 35 lat. Trenowałem jako ekonomista i specjalista finansowy. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified to mój pierwszy projekt. Chcę, żeby ludzie mogli grać w gry, które kochają, niezależnie od oryginalnej platformy. Dlatego popieram otwarty rozwój, który pomaga utrzymać dostęp do gier. Pracuję nad portem <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, projektuję launcher i przeglądam zmiany przed każdą wersją.

Szanuję [prawa autorskie](Rights.md#udostępnianie-i-podawanie-autorstwa). Dla mnie oznacza to wykorzystanie materiałów zgodnie z prawem, uznanie twórców i przestrzeganie warunków licencji. Ułatwienie dostępu do gier nigdy nie usprawiedliwia naruszania praw ich twórców.

Prowadzę ten niekomercyjny projekt niezależnie. Używam narzędzi AI, ustalam cele, przeglądam wyniki i decyduję, które zmiany należy uwzględnić. Planuję opublikować wersje na <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub, kiedy będą gotowe do dystrybucji. Wsparcie dla <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty jest opcjonalne. · [Narzędzia AI](AI.md#narzędzia-ai-używane-przy-tworzeniu-projektu)

[Moja strona na <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty](https://boosty.to/vasyanvc) · [Tablica wspierających](#tablica-wspierających) · [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified na <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHubie](https://github.com/VasyanVC/Reclassified)

## Twórcy

| Projekt lub narzędzie | Rola w <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified | Profile <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub |
| --- | --- | --- |
| [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md) | Kierunek projektu, adaptacja gier, Launcher, interfejs i testowanie | [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) |
| [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) | Rekompilator statyczny i runtime | [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon](https://github.com/TheLostPantheon) · [Współtwórcy](#współtwórcy-project-nativ) |
| [<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLM](https://docs.z.ai/guides/overview/overview) przez [<picture><img src="../../../docs/zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZCode](https://zcode.z.ai/en) | Podstawowa realizacja, architektura i granice modułów | [<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Z.ai](https://github.com/zai-org) |
| [<picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek](https://www.deepseek.com/) przez [<picture><img src="../../../docs/opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenCode](https://opencode.ai/docs/) | Podstawowa pomoc w testach, poprawkach błędów, wydajności, integracji funkcji i projektowania interfejsu | <picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [DeepSeek](https://github.com/deepseek-ai) |
| <picture><img src="../../../docs/chatgpt-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [ChatGPT](https://chatgpt.com/) (<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [Codex](https://openai.com/codex/)) | Dodatkowa pomoc w przeglądaniu dzienników wersji, dokonywaniu ukierunkowanych poprawek i sprawdzaniu wydajności, przepływach pracy i interfejsu dla regresji | [<picture><img src="../../../docs/marks/openai.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenAI](https://github.com/openai) · [Repozytorium <picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex](https://github.com/openai/codex) |

<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC utrzymuje <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified i podejmuje decyzje o zwolnieniu. Ostatnie trzy wpisy to narzędzia rozwoju. Gra nie wymaga konta AI ani klucza API. Jak stosować AI · [Jak wykorzystano AI](AI.md#narzędzia-i-podział-zadań)

<details><summary>Poznaj pracę za tymi kredytami</summary>

| Co się zmieniło? | Historia <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub |
| --- | --- |
| Przegląd projektu i jego status | [Historia zmian w README](https://github.com/VasyanVC/Reclassified/commits/main/README.md) |
| Zmierzone wyniki | [Zmiany w przewodniku skuteczności działania](https://github.com/VasyanVC/Reclassified/commits/main/docs/Performance.md) |
| Autoryzacja i potwierdzenia | [Historia zmian na liście twórców](https://github.com/VasyanVC/Reclassified/commits/main/docs/Projects.md) |
| Rekompilator strumieniowy i runtime | [Commity w projekcie <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ](https://github.com/TheLostPantheon/nativ/commits/main/) |

Pierwsze trzy linki śledzą dokumentację tego repozytorium. Zmiana w górę może zająć trochę czasu, aby uzyskać wersję <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified.

</details>

### Współtwórcy Project Nativ

LostPanteon rozwija Nativ. Jego lista uczestników również przypisuje następujące osoby do kodu, badań lub pomysłów używanych w górę rzeki. · [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon](https://github.com/TheLostPantheon) · [lista współtwórców](https://github.com/TheLostPantheon/nativ/blob/main/CONTRIBUTORS.md)

- [Tzeentchnet](https://github.com/Tzeentchnet) - raportowanie oprogramowania firmowego <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, dokumentacja wersji i analiza graficzna.
- [Luufen](https://github.com/Luufen) - wersja runtime caching, dekodowanie audio i obsługi instrukcji.
- Ecstatic- Magik - wsparcie dla tekstur paletyzowanych. · [Ecstatic-Magician](https://github.com/Ecstatic-Magician)
- [nckstwrt](https://github.com/nckstwrt) - fix dla kolejki odczytuje po dekompresji.

[Wersja kodu źródłowego](https://github.com/TheLostPantheon/nativ/blob/b8364cdc9f6a404264634172a8a268f2abb6da9e/CONTRIBUTORS.md) · [Informacja o licencji <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ](../../../docs/NOTICES.txt#L30) · [Zasugeruj korektę kredytową](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml)

### Historia projektu

<details open><summary><strong>👥 Role rozwojowe we własnych słowach autora</strong></summary>

<p><a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a></p>

<p><strong>Project Creator</strong> — Określam wizję projektu i decyduję, które oryginalne funkcje zachować na PC.</p>

<p><strong>Game Producer</strong> — Planuję kolejne etapy projektu, ustalam priorytety na podstawie opinii graczy i decyduję, które zmiany trafią do każdej aktualizacji.</p>

<p><strong>Visual Designer</strong> — Projektuję identyfikację wizualną, logo, typografię i animacje okien.</p>

<p><strong>UI/UX Designer</strong> — Projektuję nawigację, wyszukiwarkę i układy ustawień dostosowujące się do wielkości okna.</p>

<p><strong>UI Programmer</strong> — Wdrażam przejścia między panelami, nawigację kontrolerem i zapisywanie ustawień między sesjami.</p>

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

<p><strong>Gameplay Programmer</strong> — Wdrażam sterowanie postawą postaci, opcje treningowe i wbudowane modyfikatory rozgrywki.</p>

<p><strong>Systems Designer</strong> — Określam, jak ustawienia treningu wpływają na postępy i które wyniki są zapisywane w profilu gracza.</p>

<p><strong>Audio Programmer</strong> — Wdrażam osobną regulację głośności dialogów, muzyki i efektów oraz dodaję do menu możliwość odsłuchu.</p>

<p><strong>Localization Specialist</strong> — Tłumaczę teksty launchera i sprawdzam, czy mieszczą się w menu i podpowiedziach.</p>

<p><strong>Technical Writer</strong> — Piszę poradniki dotyczące konfiguracji i odzyskiwania profili, opisy ustawień oraz informacje o licencjach.</p>

<p><strong>QA Tester</strong> — Testuję tryby „Operacje”, „Próby czasowe” i „Wrogowie”. Odtwarzam zgłoszone problemy i sprawdzam poprawki.</p>

<p><strong>QA Automation Engineer</strong> — Automatyzuję testy launchera w różnych językach i rozmiarach okna. W testach regresji odtwarzam zarejestrowane klatki.</p>

<p><strong>Build Engineer</strong> — Kompiluję środowisko wykonawcze i launcher dla systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64, a następnie sprawdzam zawartość pakietu i sumy kontrolne plików.</p>

<p>Zespół <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> opracował podstawową technologię rekompilacji statycznej. Zobacz <a href="Rights.md#twórcy-prawa-i-licencje">Prawa i warunki</a> dla oryginalnej gry i kredytów majątkowych.</p>
</details>

<picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty: Black Ops Declassified dla <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita © 2012 <picture><img src="../../../docs/marks/activision.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Activision Publishing, Inc.

### Biblioteki i materiały graficzne

- [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/), [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) i [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM](https://llvm.org/) - grafika hosta, technologia platformy i kompilatora.

[<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Monocypher](https://github.com/LoupVaillant/Monocypher) · [<picture><img src="../../../docs/marks/kenney.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Kenney](https://kenney.nl/assets/input-prompts) · [<picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK](https://vitasdk.org/) · [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL Gamepad](https://wiki.libsdl.org/SDL3/SDL_GamepadType)

Drogi ImGui (orzech akornut) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Dear ImGui](https://github.com/ocornut/imgui) · [ocornut](https://github.com/ocornut) · llvm- mingw ([mstorsjo](https://github.com/mstorsjo)) · [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw](https://github.com/mstorsjo/llvm-mingw) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9](https://github.com/Thealexbarney/LibAtrac9) ([Thealexbarney](https://github.com/Thealexbarney)) · [<picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA](https://github.com/iryoku/smaa) ([iryoku](https://github.com/iryoku)) · stb _ image ([nothings](https://github.com/nothings)) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image](https://github.com/nothings/stb)

[Teksty licencji i powiadomienia o składnikach](../../../docs/NOTICES.txt)

<details open><summary><strong>🧭 Cele projektu, utrzymanie i dobrowolne wsparcie</strong></summary>

#### Cele i dystrybucja projektu

<p><strong>Cel.</strong> W launcherze przygotuj pliki, wybierz profil i uruchom grę z zapisanymi ustawieniami. Jeśli kilka osób korzysta z tego samego komputera, utwórz dla każdej z nich osobny profil, aby rozdzielić zapisy gry i ustawienia sterowania.</p>

<p><strong>Warunki dystrybucji.</strong> Zasady korzystania z każdego komponentu, jego modyfikowania i rozpowszechniania określa jego licencja. Decyzja o bezpłatnej dystrybucji <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified nie ogranicza dodatkowo praw wynikających z tych licencji.</p>

<p>Ta wersja uruchamia tylko <a href="https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified"><picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty®: Black Ops Declassified</a>. Launcher dobiera środowisko wykonawcze do wydania i wersji gry. Środowisko porównuje sumy <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a> wymaganych plików ze znanymi wartościami. Zmiana nazwy innej gry nie zmienia tych sum. Niezgodność blokuje start.</p>

#### Utrzymanie projektu i jego aktualizacje

<p><strong>Rola autora.</strong> <a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a> odpowiada za dostosowanie projektu do gry, interfejs launchera i integrację ustawień systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified bazuje na <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>. Każdy zespół niezależnie decyduje o publikacji swoich wydań.</p>

<p><strong>Różnice między wersjami.</strong> Sterowanie, układ HUD, opcje grafiki i sposób przygotowania danych mogą się różnić od oryginalnej gry i innych wersji opartych na <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ. Instrukcje dotyczące innych wersji mogą wskazywać inne foldery, polecenia lub formaty konfiguracji.</p>

<p><strong>Proces wydawania nowych wersji.</strong> Autor <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified wybiera zmiany, sprawdza zgodność i decyduje, kiedy opublikować. Zmiany upstream nie są automatycznie włączane. Przed aktualizacją sprawdź zainstalowaną wersję w menu profilu, przeczytaj notatki z wydania i wyeksportuj swój profil. Aktualizacje Launcher i poprawki do gier są rozprowadzane oddzielnie.</p>

#### Dobrowolne wsparcie autora

<p>Wsparcie jest opcjonalne. Odwiedź <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> w przeglądarce, aby subskrybować lub złożyć jednorazowy wkład. Można również użyć odnośnika lub kodu QR na ekranie głównym launchera lub w informacji. Przed wniesieniem wkładu, sprawdź czy twórcą jest <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>.</p>

<p><strong>Równy dostęp.</strong> Dostęp do aplikacji, funkcji i aktualizacji nie zależy od wpłat. Wsparcie nie daje praw do gry ani pierwszeństwa w obsłudze i nie gwarantuje wprowadzenia konkretnej funkcji.</p>

<p><strong>Płatności.</strong> Launcher nie przyjmuje płatności ani nie prosi o dane do płatności. Przed przekazaniem środków sprawdź odbiorcę, opłaty, zasady zwrotów i politykę prywatności operatora płatności. Nie ma gwarancji, że wpłata zostanie uznana za darowiznę na cele charytatywne lub uprawni do ulgi podatkowej. Ocena zależy od okoliczności i obowiązującego prawa.</p>
</details>


## Tablica wspierających

Ekran domowy pokazuje podgląd. Kiedy nazwy są dostępne, powiększ listę, aby wyszukać pseudonim lub przejść do grupy. W kompaktowym oknie, otwarta deska wsparcia. Możesz powiększyć kod <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty QR. Jeśli aktualizacja jest w toku, zamknij rozszerzony kod i rozszerzoną tablicę, aby ją zobaczyć.

| Sekcja | Co się pojawia |
| --- | --- |
| ₽ **Datki w ciągu jednego roku** | Nazwy i kwoty w rublach. Lista jest zamawiana przez pseudonim, niezależnie od kwoty. |
| 🎖️ **Subskrypcje** | Szeryf, generał, kapitan, sierżant i szeregowy, w tej kolejności. Każda grupa wymienia pseudonimy bez opłat abonamentowych. Puste grupy pozostają w ukryciu. |

Nazwy zaczynające się od 0- 9 pojawiają się najpierw, a następnie nazwy zaczynające się na A- Z lub a- z, a następnie wszystkie inne nazwy. W obrębie każdej grupy, liczby sortują się naturalnie, więc 2Fox jest przed 12Fox.

Ręcznie aktualizuję listę zwolenników. Płatność nie dodaje automatycznie nazwy. Launcher sprawdza listę na ekranie domowym i może wyświetlić kopię buforowaną w trybie offline. Aby uzyskać więcej informacji, zobacz [dostęp do sieci](TECHNOLOGY.md#lokalne-dane-i-dostęp-do-sieci) i [rozwiązywanie problemów](../SUPPORT.md#tablica-wspierających). Utrzymuj szczegóły płatności i paragony w sprawozdaniach publicznych. · [publiczna lista wspierających](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae)

[Pełny znak słowny](../../../docs/reclassified-wordmark.svg) · [Znak skrócony](../../../docs/reclassified-app-icon.svg) · [Wróć do początku](../README.md#pierwsze-kroki)

---

<sub>[↑ Wróć do materiałów o projekcie](README.md#materiały-o-projekcie) · [Wszystkie poradniki](README.md) · [Uzyskaj pomoc](../SUPPORT.md#rozwiązania-według-objawów)</sub>
