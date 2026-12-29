# Z PS Vita na Windows

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/TECHNOLOGY.md) **[<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](TECHNOLOGY.md)** [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/TECHNOLOGY.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#pierwsze-kroki) › [Wszystkie poradniki](README.md) › [🧩 Materiały o projekcie](README.md#materiały-o-projekcie)</sub>

[Schemat uruchamiania gry](#schemat-uruchamiania-gry) · [Słownik pojęć](#słownik-pojęć) · [Oryginalna gra](#oryginalna-gra) · [Kredyty i powiązane projekty](Projects.md#twórcy)

<sub>Ta strona opisuje wewnętrzną wersję <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows. Dla przyszłych portów, patrz plan działania platformy. · [mapa drogowa platformy](ROADMAP.md#kolejność-prac-nad-wersjami-na-poszczególne-platformy)</sub>

## Schemat uruchamiania gry

Deweloper przekłada kod gry i wersja pliku wykonywalnego <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows przed czasem. Launcher wybiera runtime, który pasuje do Twojego tytułu ID i wersji gry. Celem oprogramowania systemowego jest 3.74 lub później. Każda wersja potrzebuje zweryfikowanego pliku <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Ta wersja akceptuje Sony jest niezmodyfikowany PUP dla wersji 3.74 Tylko. Launcher przygotowuje rurociągi graficzne na Twoim PC. · [docelowy poziom oprogramowania systemowego](Installation.md#4-skonfiguruj-oprogramowanie-systemowe)

```mermaid
flowchart TD
    subgraph Dev["Kompilacja po stronie twórcy"]
        A["Przekształcenie kodu Vita na kod w języku C"] --> B["Kompilacja dla systemu Windows x64"]
    end
    subgraph PC["Konfiguracja po stronie gracza"]
        C["Sprawdzenie gry i aktualizacji"] --> D["Wybór odpowiedniego środowiska wykonawczego"]
        D --> E["Obecna wersja: weryfikacja oficjalnego pliku PUP 3.74"]
        E --> F["Przygotowanie potoków graficznych"]
        F --> G["Uruchomienie gry z lokalnym profilem"]
    end
    B --> C
```

[Sprawdź swoje wydanie](Setup.md) · [Czytaj etapy jako tabela](#prześledź-uruchamianie-gry-krok-po-kroku) · [Przygotowanie shaderów](#przygotowanie-shaderów)

## Prześledź uruchamianie gry krok po kroku

| Etap | Co się dzieje? | Co sprawdzić |
| --- | --- | --- |
| Kompilacja po stronie twórcy | Instrukcje gry są przetłumaczone przed czasem i skompilowane z runtime. | [Elementy konstrukcyjne](Projects.md#z-czego-korzysta-reclassified) |
| Wybór edycji | Launcher łączy tytuł ID i wersję z jednym z sześciu zapakowanych runtimes. | [Osiem zweryfikowanych pakietów](Editions.md) |
| Przygotowanie lokalne | Pliki gier i oprogramowanie systemowe są weryfikowane oddzielnie. | [Import i oprogramowanie firmowe](Installation.md) |
| Przygotowanie graficzne | Wybrane ustawienia graficzne określają, które rurociągi muszą być gotowe. | [Kaseta Shadera](#przygotowanie-shaderów) |
| Gra w gry | Runtime usługi gry wzywa i przedstawia grafiki pracy. | [Czas ramki i pamięć](Performance.md) |

## Co jest kompilowane na moim komputerze?

Launcher przygotowuje rurociągi graficzne dla Twojego GPU. Kod gry został już skompilowany. Jeśli preparat działa ponownie po aktualizacji sterownika, sprawdź gotowość shadera przed importem gry ponownie. · [gotowość cieniowania](Installation.md#aktualizacje)

| Pytanie | Odpowiedź |
| --- | --- |
| Co to jest statyczny rekompilator? | [Narzędzie w <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ), które przekłada instrukcje <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita CPU na C |
| Co to jest <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified? | Port specyficzny dla gry zbudowany przy użyciu statycznej rekompilacji. Launcher wybiera wstępnie wybudowany plik wykonywalny dla Twojej edycji i wersji. · [wydanie i wersja](Setup.md#wybierz-swoje-wydanie-gry) |
| Czy mogę skompilować grę z tego repozytorium? | Repozytorium zawiera tylko dokumentację i zasoby projektu. Nie zawiera ani zestawu wersji wykonywalnej, ani zestawu wersji źródłowej. |

<details><summary>🔎 Przykład roboczy · Co się zmienia podczas instalacji aktualizacji gry?</summary>

Rozważ kopię <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US z tytułem ID PCSE00097. Tytuł ID pozostaje taki sam, gdy zmienia się wersja gry.

| Twoja kopia | Co wybiera launcher | Lista kontrolna |
| --- | --- | --- |
| Tylko gra bazowa | Runtime dla PCSE00097 wersja 1.00 | [Podstawowa wersja gry](Setup.md#pcse00097-100) |
| Gra bazowa z dopasowaną aktualizacją 1.02 | Runtime <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US dla wersji 1.02 | [Aktualizacja gry](Setup.md#pcse00097-102) |

Deweloper już skompilował oba biegi. Jeśli launcher prosi Cię o ponowne przygotowanie cieni, krok ten dotyczy grafiki na Twoim PC. Nie odbudowuje pliku wykonywalnego gry. Zobacz, jak inne edycje dzielą biegi. · [Zobacz, jak inne wydania dzielą się biegami](Editions.md#jak-czytać-tabelę)

</details>

## Przed grą

1. **Wybór wejścia.** Tytuł ID i wersja identyfikują grę wykonywalną używaną do danego testu.
2. Przekład statyczny. Łańcuch narzędzi przekłada kod <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM i Thumb na C przed czasem.
3. **Kompilacja gospodarzy.** Kompilator produkuje natywny kod <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. Kontrole opakowań porównują wynik z wykonywalnym w pakiecie testowym.

## Podczas gry

[📊 Mierz czas ramek](Performance.md#wybierz-test) · [💡 Porównaj wyniki oświetlenia](Performance.md#test-oświetlenia-w-misji-1) · [🎛️ Dostosuj grafikę](PLAYER.md#grafika-i-wydajność)

| Komponent | Odpowiedzialność |
| --- | --- |
| Środowisko wykonawcze | Zapewnia usługi <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita przetłumaczone wywołania programu |
| Warstwa graficzna | Mapy <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM prace graficzne do hosta GPU przez <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU i <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan |
| Launcher pulpitu | Wybór profilu i zarządzanie ustawieniami lokalnymi |
| Menu w grze | Wyświetla ustawienia podczas bieżącej sesji i dzieli je z launcherem |

Udane kompilacja testuje tłumaczenie i łańcuch narzędzi. Kontrola pakietu potwierdza obecność oczekiwanych plików. [Test startowy](Editions.md#testy-uruchamiania-gry) sprawdza wybraną runtime, nagrywanie sesji i wraca do launchera. Sesja misji ćwiczy wejście i renderowanie podczas rozgrywki. Każdy wynik odpowiada na inne pytanie.

## Przygotowanie shaderów

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ przekłada obsługiwane programy <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP na <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V. Gazociąg graficzny łączy cienie ze stanem renderowania potrzebnym do losowania. Launcher sprawdza przygotowane warianty dla wybranej gry i renderowania ustawień. Zmiana sterownika lub pamięci podręcznej może jeszcze zrobić pierwszą wizytę w scenie wolniej.

## Lokalne dane i dostęp do sieci

| Działanie | Przepływ danych |
| --- | --- |
| Szukaj informacji lub przeglądaj swój profil | Interfejs <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 odczytuje zawartość lokalną. |
| Graj w trybie offline | Aktywny profil przechowuje ustawienia, zapisuje i lokalne rekordy na PC. |
| Odśwież tablicę wsparcia · [deska wspierająca](Projects.md#tablica-wspierających) | Launcher odczytuje publiczny plik JSON z <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub bez logowania się. Zachowuje ostatnią ważną listę lokalnie. |
| Oprogramowanie systemu pobierania | Jeśli wybierzesz Download, launcher kontaktuje się z <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony i weryfikuje plik przed jego zainstalowaniem. Możesz również dostarczyć swoje własne oryginalne PUP. |
| Sprawdź aktualizacje | Ta wersja odczytuje zainstalowaną wersję lokalnie. Dzięki skonfigurowanemu repozytorium aktualizacji launcher może sprawdzić, czy <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub jest najnowszym wydaniem publicznym. Przycisk pobierania otwiera wydanie w przeglądarce. |
| Otwórz przewodnik zewnętrzny | Przeglądarka systemowa łączy się z wybraną stroną. |
| Eksportuj profil | Launcher zapisuje niezaszyfrowane ZIP do wybranego miejsca przeznaczenia. |

Launcher sprawdza listę po pierwszym otwarciu ekranu domowego, raz na godzinę, gdy jest ona widoczna i kiedy połączenie powróci. Jeśli czek się nie powiedzie, pierwsza próba odbędzie się minutę później. Dalsze próby są rozłożone na 15 minut. Sprawdza pauzę podczas ukrywania ekranu domowego.

Lokalna kopia zawiera pseudonimy, prenumeratę i jednorazowe kwoty w rublach. Launcher zostawia listę, którą czytasz podczas wyszukiwania lub skanowania kodu QR. Zamknij rozszerzony kod i rozszerzoną tablicę, aby zobaczyć oczekującą aktualizację.

Prośba nie zawiera Twojego lokalnego pseudonimu, plików gier, profilu ani szczegółów płatności. Host może zobaczyć adres sieci i żądać nagłówków. Brak odpowiedzi lub nieprawidłowa odpowiedź nie blokuje gry.

Lokalne profile oddzielają ustawienia każdego gracza. Inni użytkownicy <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows z dostępem do plików podstawowych mogą być w stanie je odczytać.

## Twórcy i zakres projektu

Wersja <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified na [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ). Zob. [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/) i [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) dla technologii hostingowych. Repozytorium dokumentacji nie rozprowadza zawartości gry runtime ani trzeciej strony.

<details>
<summary>Poznaj <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ według tematu</summary>

| Pytanie | Dokumentacja <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ |
| --- | --- |
| Jak kod <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita staje się rodzimym programem? | [Architektura](https://github.com/TheLostPantheon/nativ/blob/main/docs/architecture.md) |
| Co zapewnia usługi gry oczekuje od konsoli? | [Środowisko wykonawcze](https://github.com/TheLostPantheon/nativ/blob/main/docs/runtime.md) |
| Jak kompilator tłumaczy programy graficzne? | [Kompilator Shadera](https://github.com/TheLostPantheon/nativ/blob/main/docs/shader-compiler.md) |
| W jaki sposób <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ sprawdza swoje wyniki? | [Weryfikacja](https://github.com/TheLostPantheon/nativ/blob/main/docs/verification.md) |

Przewodniki te podążają za główną gałęzią <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ. Dla poszczególnych wersji i edycji testowanych tutaj patrz historia testów [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../CHANGELOG.md#wyniki-testów).

</details>

## Słownik pojęć

| Termin | Znaczenie w tym projekcie |
| --- | --- |
| AOT | Ahead-of-time tłumaczenia i kompilacji kodu gry przed uruchomieniem. |
| <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM i Kciuk | Zestawy instrukcji używane przez oryginalny program CPU. |
| ABI | Zasady wywołania, które określają, w jaki sposób funkcje otrzymują argumenty i wyniki zwrotu. |
| HLE | Wysokopoziomowa emulacja usługi systemowej wymaganej przez przetłumaczony program. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM | Interfejs graficzny <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita używany do składania prac renderowania. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP | Format programu <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita GPU obsługiwany ścieżką tłumaczenia. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V | Pośrednia reprezentacja programów cieniowania używanych w <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. |
| Identyfikator gry | Identyfikator regionalny, taki jak PCSE00097. Pozostaje taki sam przy dopasowywaniu aktualizacji gry. |
| PKG i PUP | Pakiet gier lub łatek oraz aktualizacja oprogramowania systemowego, odpowiednio. |

---

[Pierwsze kroki](../README.md#pierwsze-kroki) · [Wyniki odniesienia](Performance.md) · [Informacje prawne o komponentach](../../../docs/NOTICES.txt)

## O Reclassified

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ przekłada instrukcje <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM i Thumb na C z wyprzedzeniem. Native kompilator następnie wersje pliku wykonywalnego PC. Na starcie, <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified pasuje do wybranej edycji, sprawdza pliki i ładuje swój profil. Możesz grać lokalnie bez instalowania oddzielnego emulatora <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita lub tworzenia konta online.

**Co zmienia się na PC.** [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) zintegrowało runtime z launcherem pulpitu i nakładką in- game. Użyj jednej instalacji dla kilku graczy, każdy z ich własnych oszczędności, kontroli, HUD i historii trofeum. Przełącz z myszki na kontroler, przesuń element HUD lub porównaj czas ramki przed i po zmianie grafiki. Możesz sprawdzić ten sam profil po powrocie do launchera.

<details open><summary><strong>🖥️ Od <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita do PC</strong></summary>

#### Co zmieniło się względem wersji na PlayStation Vita

<p>Gra na <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita korzysta z ekranu, przycisków i powierzchni dotykowych. Na PC podpowiedzi zależą od aktywnego urządzenia i przypisanych przycisków.</p>

<p>Profile przechowują ustawienia. Część z nich możesz zmieniać w nakładce podczas gry. Skala HUD, pole widzenia i korekcja kolorów wpływają na obraz. Dostępne misje zależą od wersji gry.</p>

#### Przed pierwszym uruchomieniem

<p>Utwórz profil i sprawdź język menu. Otwórz sekcję „Przygotowanie gry”. Przed wyborem języka gry porównaj kod regionu z kodem swojej kopii.</p>

<p>Sprawdź osobno pliki gry i oprogramowanie systemowe. Jeśli weryfikacja się nie powiedzie, wybierz właściwe pliki na odpowiedniej karcie i powtórz sprawdzanie. Następnie sprawdź, czy shadery są gotowe.</p>
</details>

## Oryginalna gra

[<picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Black Ops Declassified](https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified) został wydany dla <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita w 2012 roku. Krótkie misje zostały zaprojektowane do gry ręcznej. Operacje zawiera dziesięć misji, Trials Time oferuje pięć wyzwań w czasie i wrogowie testują, jak długo można wytrzymać kolejne fale. Oryginał zawiera także multiplayer.

Obecna wersja obsługuje grę lokalną. [Multiplayer](ROADMAP.md#tryb-wieloosobowy) ma dwie możliwe fazy startowe i nie ma potwierdzonej daty. Projekt nie łączy się obecnie z oficjalnymi serwerami gier, nie loguje się na konto online ani nie synchronizuje trofeów <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation. Zobacz oryginalne tryby i listę trofeów <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita. · [tryby oryginalne](https://gamerliving.net/review/a-trial-in-fps-on-the-ps-vita-call-of-duty-black-ops-declassified-review/) · [Lista trofeów Vita](https://www.truetrophies.com/game/call-of-duty-black-ops-declassified/trophies)

## Poradnik dotyczący launchera

<details open><summary><strong>⚙️ Od instrukcji <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM do renderowanej ramki</strong></summary>

#### Rekompilacja statyczna krok po kroku

<p>Analizator ustala granice funkcji i skoki między nimi. Procesor Vity obsługuje dwa sposoby kodowania instrukcji, <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> i Thumb. Do prawidłowego odczytania instrukcji trzeba znać jej adres i tryb wykonywania.</p>

<p>Wygenerowany kod w języku C odwzorowuje rejestry, flagi i rozgałęzienia. Na przykład skok warunkowy może zależeć od flag ustawionych przez poprzednią operację. Przekład zachowuje tę zależność. Nie odtwarza oryginalnych komentarzy ani nazw zmiennych nadanych przez autorów.</p>

<p>Kompilator na PC z wyprzedzeniem tworzy z kodu C i środowiska wykonawczego program dla architektury x64. Stąd nazwa „rekompilacja statyczna”. Przy uruchamianiu gry nie trzeba ponownie tłumaczyć wszystkich funkcji. Przygotowanie shaderów dla GPU to osobne zadanie.</p>

#### Pamięć, wywołania systemowe i zgodność

<p>Środowisko wykonawcze przypisuje adresom w przestrzeni adresowej gry na konsolę PS <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita odpowiednie obszary pamięci na PC. Reguły określające, skąd pobrać argumenty funkcji i gdzie zapisać jej wynik, są częścią interfejsu binarnego aplikacji (ABI).</p>

<p>Część wywołań obsługują przetłumaczone moduły. W pozostałych przypadkach środowisko wykonawcze odtwarza potrzebną funkcję systemową za pomocą emulacji wysokiego poziomu (HLE). Na przykład podczas odczytu pliku gra oczekuje danych i kodu wyniku w znanym jej formacie.</p>

<p>Ta metoda łączy wcześniej skompilowany kod z emulacją wybranych usług systemowych. Zestaw funkcji i ich powiązania są dostosowane do jednej gry. W innym pliku wykonywalnym adresy, rozgałęzienia i importy mogą być inne.</p>

#### Od polecenia rysowania do klatki

<p>Logika gry określa, co wyświetlić. Warstwa graficzna przetwarza polecenia <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM i przygotowuje zasoby dla GPU. Shadery wykonują poszczególne obliczenia, na przykład przekształcają wierzchołki i wyznaczają kolory pikseli.</p>

<p>Pamięć podręczna pozwala ponownie wykorzystać przygotowane wyniki. Po zmianie układu GPU lub sterownika sprawdź stan pamięci podręcznej w launcherze. Samo ponowne przygotowanie shaderów nie oznacza utraty zapisów gry.</p>
</details>

<details open><summary><strong>🎨 Tłumaczenie <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM, przygotowanie shaderów i pamięci podręcznej</strong></summary>

#### Inżynieria wsteczna i rekompilacja statyczna

<p>Inżynieria wsteczna pozwala zbadać, jak program współpracuje ze środowiskiem wykonawczym. Na przykład obsługa kontrolera zależy od tego, kiedy gra odczytuje dane wejściowe, w jakiej kolejności odczytuje stany przycisków i jaki jest zakres wartości poszczególnych osi.</p>

<p>Dekompilacja przedstawia instrukcje maszynowe w języku wyższego poziomu. Oryginalne nazwy, komentarze i struktura projektu mogą przy tym zniknąć. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified nie wymaga oryginalnych plików źródłowych studia, nie modyfikuje ich ani nie dołącza do pakietu.</p>

<p><picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified z wyprzedzeniem tłumaczy instrukcje <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> na język C i kompiluje kod dla architektury x64. Powstały kod realizuje logikę gry. Prawa do powielania, adaptacji i rozpowszechniania należy ocenić oddzielnie, nawet jeśli pakiet nie zawiera oryginalnego projektu źródłowego.</p>

<p>Uniwersalny emulator konsoli jest przeznaczony do obsługi wielu programów. To środowisko wykonawcze odtwarza wybrane usługi systemowe dla jednej gry. Launcher sprawdza, czy wydanie gry jest obsługiwane, przygotowuje pliki lokalne i przekazuje ustawienia profilu. Zmiana nazwy folderu innej gry nie zapewni jej zgodności.</p>

#### Jak działa

<p><a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a><strong>.</strong> <a href="https://github.com/TheLostPantheon"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon</a> i współtwórcy <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ opracowali statyczny rekompilator i środowisko wykonawcze.</p>

<p><strong>Rekompilacja.</strong> Podczas budowania programu rekompilator tłumaczy instrukcje <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> na kod źródłowy w języku C. Kompilator tworzy z niego plik wykonywalny dla systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. Tłumaczenia nie trzeba powtarzać przy każdym uruchomieniu.</p>

<p><strong>Przygotowanie na komputerze.</strong> Launcher sprawdza i rozpakowuje wybrane dane, przygotowuje bibliotekę i stosuje ustawienia aktywnego profilu. Tworzy pliki robocze, konfigurację i pamięć podręczną. Poziomy, tekstury i dźwięk nadal wymagają danych z Twojego egzemplarza gry.</p>

<p><strong>Podczas działania programu.</strong> Środowisko uruchomieniowe obsługuje wywołania systemowe, dane wejściowe i dźwięk. Wersja na PC korzysta z <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> i interfejsu graficznego <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. Wcześniejsze przygotowanie shaderów zmniejsza obciążenie podczas renderowania. Wydajność zależy od układu GPU, sterownika i rozdzielczości.</p>

#### Shadery, pamięć podręczna i gotowość do uruchomienia gry

<p><strong>Cel.</strong> Shadery opisują operacje wykonywane przez GPU podczas renderowania obrazu. Wcześniejsze przygotowanie znanych wariantów ogranicza ilość pracy przy pierwszym wyświetleniu sceny. Jest to proces niezależny od tłumaczenia instrukcji procesora.</p>

<p><strong>Sprawdzanie gotowości.</strong> Po sprawdzeniu gry i oprogramowania systemowego uruchom kompilację shaderów. Launcher sprawdzi wynik przygotowania i lokalnie zapisze informację o zakończeniu operacji. Poczekaj, aż przycisk „Graj” będzie dostępny. W razie przerwania operacji może być konieczne jej powtórzenie.</p>

<p><strong>Opóźnienia przy pierwszym uruchomieniu.</strong> Nawet po przygotowaniu shaderów sterownik może wymagać dodatkowego przetwarzania przy pierwszym wyświetleniu niektórych scen, zwłaszcza po aktualizacji lub wyczyszczeniu pamięci podręcznej.</p>

#### Jak przebiega kompilacja shaderów

<p><strong>Programy GPU.</strong> W przypadku obsługiwanych programów <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> tłumaczy instrukcje graficzne na <a href="https://www.khronos.org/spirv/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V</a>. W systemie <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows tę reprezentację pośrednią obsługuje moduł <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan®</a>. Wbudowane programy przetwarzania obrazu i shadery pochodzące z zasobów gry mają różne źródła.</p>

<p><strong>Przygotowanie potoków graficznych.</strong> Do wyświetlenia obiektu potrzebne są shadery i zgodny z nimi stan renderowania. Razem tworzą potok graficzny. Launcher przygotowuje znane kombinacje z wyprzedzeniem. Przy kolejnych uruchomieniach sterownik może ponownie wykorzystać wyniki wcześniejszej kompilacji.</p>

<p><strong>Co oznacza komunikat „Shadery gotowe”.</strong> Launcher porównuje listę znanych modułów z wynikami udanych kompilacji, osobno uwzględniając warianty pominięte przy wybranej skali. Sprawdza stan tworzenia potoków graficznych, błędy i lokalny plik warm.txt. Gotowość dotyczy tylko sprawdzonej konfiguracji.</p>

<p><strong>Kiedy ponownie przygotować shadery.</strong> Readiness rejestruje informacje na temat wykonań, listy cieni i skali renderowania. Niektóre wpisy lokalne obejmują ścieżki plików, rozmiary i czasy modyfikacji. Sterowniki mogą eksmitować wpisy cached. Przygotuj shadery na docelowym PC zamiast kopiowania rekordu gotowości. Jeśli pojawi się ostrzeżenie wersji, otwórz Grafikę i wybierz <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR 3.1.6 lub 2.3.4, nawet jeśli efekt jest wyłączony. Zapisz swoje zmiany i sprawdź gotowość ponownie.</p>
</details>

<details open><summary><strong>🧰 Narzędzia, czcionki i wersje składowe</strong></summary>

#### Pochodzenie kodu i narzędzia programistyczne

<p>Wersja dla systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Skrypty w językach <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python</a> i <a href="https://learn.microsoft.com/powershell/"><picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell</a> koordynują przygotowanie danych i kompilację. <a href="https://llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM</a> i <a href="https://clang.llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Clang</a> z pakietu <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a> kompilują kod natywny. Powłoka napisana w <a href="https://learn.microsoft.com/en-us/dotnet/csharp/">C#</a> korzysta z .<a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NET 8</a> i <a href="https://learn.microsoft.com/dotnet/desktop/winforms/"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows Forms</a>. <a href="https://developer.microsoft.com/microsoft-edge/webview2/"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> wyświetla lokalny interfejs utworzony w <a href="https://developer.mozilla.org/en-US/docs/Web/HTML"><picture><img src="../../../docs/marks/html5.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HTML</a>, <a href="https://developer.mozilla.org/en-US/docs/Web/CSS"><picture><img src="../../../docs/marks/css3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CSS</a> i <a href="https://developer.mozilla.org/en-US/docs/Web/JavaScript"><picture><img src="../../../docs/marks/javascript.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;JavaScript</a>.</p>

<p><strong>Grafika i media.</strong> Projekt wykorzystuje <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> i <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a> rysuje na opublikowanym kodzie cieniowym i tablicach do przeglądania. <a href="PLAYER.md#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR</a> wykorzystuje informacje z wcześniejszych ram. Obecna wersja obsługuje FSR 3.1.6 i 2.3.4 bez wytwarzania klatek. W spisie <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> znajduje się również wykaz dekodowania mediów <a href="https://github.com/FFmpeg/FFmpeg"><picture><img src="../../../docs/marks/ffmpeg.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FFmpeg</a>, współczynników LibaAtrac9 i HE-VAG z vgmstream. Rzeczywista zawartość pakietu zależy od platformy i wersji. · <a href="https://github.com/Thealexbarney/LibAtrac9"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9</a> · <a href="https://github.com/vgmstream/vgmstream"><picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE‑VAG</a></p>

<p><strong>Źródła i informacje licencyjne.</strong> Plik <a href="https://github.com/TheLostPantheon/nativ/blob/main/THIRD_PARTY.md">THIRD_PARTY.md</a> projektu bazowego wymienia elementy pochodzące z <a href="https://github.com/Vita3K/Vita3K"><picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K</a>, bazy identyfikatorów <a href="https://github.com/vitasdk"><picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a> i bibliotek pomocniczych. <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL jest objęte licencją <a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a>, a <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9 licencją <a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a>. Dla każdego składnika sprawdź właściwą wersję, warunki i treść wymaganych informacji licencyjnych.</p>

#### Kroje pisma w launcherze, na przyciskach i w interfejsie HUD

<p><a href="https://fonts.google.com/specimen/Onest"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest</a><strong>.</strong> Główny interfejs korzysta z osadzonej w launcherze czcionki zmiennej Onest. Z tej samej rodziny korzystają niektóre nakładki. Oznaczenia klawiszy wykorzystują zestaw glifów przygotowany na podstawie Onest. © 2021 The Onest Project Authors. <a href="https://openfontlicense.org/open-font-license-official-text/"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1</a>.</p>

<p><strong>Czcionki systemowe.</strong> Identyfikatory wydań i niektóre wartości liczbowe są wyświetlane czcionką o stałej szerokości znaków, np. <a href="https://learn.microsoft.com/en-us/typography/font-list/consolas"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Consolas</a>, jeśli jest dostępna. Wśród czcionek zastępczych są <a href="https://learn.microsoft.com/en-us/typography/font-list/segoe-ui"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Segoe UI</a> i domyślna czcionka bezszeryfowa. System <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows może uzupełnić brakujące glify. Odwołanie do zainstalowanej rodziny czcionek nie daje prawa do rozpowszechniania jej plików.</p>

<p><a href="https://github.com/googlefonts/roboto-3-classic"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed</a> i <a href="https://github.com/Outfitio/Outfit-Fonts"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit</a>. W drzewie źródeł znajdują się warianty <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed z alfabetem łacińskim i cyrylicą dla interfejsu natywnego oraz krój <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit w materiałach identyfikacji wizualnej. Nie oznacza to, że każdy widok używa tych krojów. © 2011 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Project Authors. © 2021 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit Project Authors. Oba kroje są objęte licencją <picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1.</p>

<p><strong>Oryginalny interfejs gry.</strong> Na potrzeby niektórych podglądów HUD narzędzie do kompilacji odczytuje z zasobu gry fonts.gfx kontury glifów i wartości przesunięcia do następnego znaku zapisane pod wewnętrzną nazwą <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Helvetica Medium Condensed. To odrębne źródło, którego nie obejmują otwarte licencje czcionek launchera. Użycie i publikację tych próbek należy ocenić osobno.</p>

#### Wersje komponentów i warunki ich użycia

<p><strong>Narzędzia do kompilacji.</strong> Zestaw narzędzi <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a> zawiera <a href="https://llvm.org/">LLVM</a>/Clang, <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python 3.14</a> i <a href="https://github.com/libffi/libffi"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;libffi</a>. W tym miejscu podano informacje licencyjne dotyczące pakietów programistycznych, w tym licencji <a href="https://www.apache.org/licenses/LICENSE-2.0"><picture><img src="../../../docs/marks/apache.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apache 2.0</a> z wyjątkami <picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM. Uruchomienie skompilowanej aplikacji nie wymaga osobnego instalowania tych narzędzi.</p>

<p>Powłoka launchera dla systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Wersja x64 wykorzystuje <picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft. NET 8.0.34 i <a href="https://developer.microsoft.com/microsoft-edge/webview2/">Microsoft Edge <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> SDK 1.0.4370.26. SDK łączy powłokę z interfejsem. Zainstalowany <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution">WebView2 Runtime</a> aktualizuje oddzielnie i może mieć inną wersję. Zobacz ogłoszenia dotyczące wersji i tekstów licencyjnych. · <a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows">Microsoft.NET</a> · <a href="Notices.md">informacje prawne o komponentach</a></p>

<p><a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> © 1999–2026 <a href="https://www.7-zip.org/license.txt">Igor Pavlov</a>. Ta informacja dotyczy zewnętrznego archiwizatora 7-Zip 26.05. Większość kodu jest objęta licencją <a href="https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html"><picture><img src="../../../docs/marks/gnu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GNU LGPL</a>, a niektóre części licencją <a href="https://opensource.org/license/bsd-3-clause"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;BSD 3-Clause</a>. Części kodu podlegają ograniczeniom <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;un<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR, w tym ograniczeniu dotyczącemu tworzenia zgodnego kompresora RAR. Jeśli masz inną wersję, sprawdź jej plik License.txt.</p>

<p><strong>Obrazy, kompresja i dźwięk.</strong> Drzewo źródeł zawiera biblioteki <a href="https://github.com/nothings/stb"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image</a> i <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image_write do odczytu i zapisu obrazów, dostępne na licencji <a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a> lub na zasadach domeny publicznej. Informacja licencyjna <a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a> 1.3.1 zawiera warunki określone przez autorów (Jean-loup Gailly i Mark Adler). Współczynniki <a href="https://github.com/vgmstream/vgmstream"><picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE-VAG</a> z projektu <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream są używane na licencji <a href="https://opensource.org/license/isc"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ISC</a>.</p>
</details>

---

<sub>[↑ Wróć do materiałów o projekcie](README.md#materiały-o-projekcie) · [Wszystkie poradniki](README.md) · [Uzyskaj pomoc](../SUPPORT.md#rozwiązania-według-objawów)</sub>
