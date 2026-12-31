# Profile, zapisy gry i trofea

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Wybierz język</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Profiles.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Profiles.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Profiles.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Profiles.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Profiles.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Profiles.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Profiles.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Profiles.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#pierwsze-kroki"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Wszystkie poradniki</a> › <a href="README.md#ustawienia-gracza">🎛️ Ustawienia gracza</a></sub></p>

**Wersja 0.0.2 jest w przygotowaniu. Najnowsza dostępna wersja dla Windows x64 to 0.0.1.**<br>
🛠️ [Kod źródłowy i kompilacja](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

Zachowaj całą instalację Reclassified wraz z danymi. Przy uruchomieniu bezpośrednim dane trafiają do folderu `Data`, a przez [RecompLauncher](https://recomplauncher.com/sdk) do folderu `recompdata`. Profile nie są automatycznie przenoszone między tymi folderami.

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Powiązane tematy w launcherze</strong></summary>

Otwórz informacje w launcherze i wybierz sekcję lub skorzystaj z poniższych linków, by przeczytać te same tematy tutaj.

- 👤 **<a href="../../../docs/guide/pl.md#06-profil-i-postępy">06 Profil i postępy</a>** — <a href="../../../docs/guide/pl.md#profile-archiwa-i-resetowanie-postępów">Profile, archiwa i resetowanie postępów</a> · <a href="../../../docs/guide/pl.md#zawartość-archiwum-profilu">Zawartość archiwum profilu</a> · <a href="../../../docs/guide/pl.md#skutki-zresetowania-postępów">Skutki zresetowania postępów</a> · <a href="../../../docs/guide/pl.md#kolekcja-trofeów-i-stan-ich-odblokowania">Kolekcja trofeów i stan ich odblokowania</a> · <a href="../../../docs/guide/pl.md#kody-trening-i-zmiany-w-postępach-gry">Kody, trening i zmiany w postępach gry</a>

</details>

<sub>Te instrukcje dotyczą przenoszenia profili w systemie <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows. [Plany dotyczące innych platform](ROADMAP.md#kolejność-prac-nad-wersjami-na-poszczególne-platformy) nie oznaczają, że będzie można przenosić zapisy gry między nimi.</sub>

> [!WARNING]
> **Brakuje postępów?** Zanim cokolwiek zresetujesz, usuniesz lub zaimportujesz, sprawdź wybranego gracza i identyfikator gry. Ostatnią sprawną kopię zapasową przechowuj osobno. Nigdy nie nadpisuj jej w celu odtworzenia błędu.

[Wznów konfigurację](#wznów-konfigurację-profilu) · [Zmień kompilację](Installation.md#aktualizacje) · [Przenoszenie profilu na inny komputer](#przenoszenie-profilu-na-inny-komputer) · [Sprawdź wynik przenoszenia](#sprawdź-czy-przeniesienie-profilu-się-powiodło) · [Porównaj opcje resetowania](#przed-zresetowaniem-profilu) · [Zgłoś brak postępów](#brak-zapisanych-postępów)

[Trening offline](#trening-offline-i-lokalne-wyniki) · [Lokalne trofea](#lokalne-trofea) · [Statystyki](PLAYER.md#dlaczego-brakuje-niektórych-statystyk)

## Wznów konfigurację profilu

Przy [pierwszym uruchomieniu](Installation.md#pierwsze-uruchomienie) wpisz pseudonim i wybierz „Dalej”. Po zapisaniu nazwy launcher może wznowić konfigurację od ostatniego zapisanego kroku. Przed kontynuowaniem sprawdź aktywny profil.

**Widzisz domyślną nazwę profilu?** Starszy profil może zawierać zapisane postępy bez pseudonimu. Jeśli istnieje identyfikator online, launcher go wyświetla. W przeciwnym razie pokazuje słowo „Profil” w wybranym języku. Zmiana języka lub awatara nie zmienia zapisanej nazwy. Przed wyborem pseudonimu sprawdź czas gry i trofea.

| Sytuacja | Co zrobić |
| --- | --- |
| Tworzenie pierwszego profilu gracza | Dokończ konfigurację tego profilu. Nie ma jeszcze poprzedniego profilu, do którego można wrócić. Ekran, grafika, dźwięk, sterowanie i HUD są już skonfigurowane w pierwszym profilu. Pole „<strong>Przejdź do przygotowania gry</strong>” pojawia się tylko przy tworzeniu pierwszego profilu. Domyślnie jest niezaznaczone. Wybierz „Dalej”, aby sprawdzić lub zmienić ustawienia w krokach 2–6. Aby przejść od razu do kroku 7 z tymi samymi ustawieniami, najpierw zaznacz to pole. |
| Tworzenie kolejnego profilu gracza | Samo wpisanie nazwy nie tworzy profilu. Wybierz „Dalej”, aby ją zapisać. Aby opuścić konfigurację, wybierz „Anuluj”. Opcja „Kontynuuj” przywraca konfigurację. Po dwóch sekundach dostępny staje się przycisk „Przerwij”, który usuwa niedokończony profil. Po powrocie sprawdź, który gracz jest aktywny. |
| Powrót do HUD z sekcji „Przygotowanie gry” | Najpierw zamknij listę języków lub sekcję „Baza danych”. Gdy krok będzie gotowy, wybierz „Wstecz”, aby wrócić do ustawień HUD. Jeśli trwa zapisywanie zmiany, przed powrotem poczekaj na wynik. |
| Nie wiadomo, czy import się zakończył | Przed ponownym importem sprawdź wybranego gracza i listę profili. Dwukrotny import tego samego archiwum ZIP może utworzyć drugą kopię. |
| Launcher nie mógł potwierdzić wyboru pliku | Pozostań na tym samym kroku. Po odświeżeniu konfiguracji sprawdź [wydanie, język i status](Installation.md#5-sprawdź-pliki-i-rozpocznij-grę). Jeśli brakuje plików, podłącz ponownie dysk lub jeszcze raz wskaż pliki. Jeśli ustawienia są już prawidłowe, kontynuuj. |
| Ustawienie się nie zapisało | Sprawdź wybrany profil, ponownie kliknij „Zapisz” i sprawdź wartość po ponownym otwarciu launchera. Jeśli błąd powróci, [zgłoś go](../SUPPORT.md#rozwiązania-według-objawów) bez załączania profilu. |
| Mój pseudonim się nie zapisał | Zachowaj bieżący profil. Jeśli edytor zgłosi błąd, sprawdź wybranego gracza i nazwę wyświetlaną po ponownym otwarciu launchera. Jeśli nie udają się też inne zmiany profilu, sprawdź, czy [wewnętrzna instalacja](Installation.md#pierwsze-uruchomienie) zawiera interpreter języka <picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python i skrypty pomocnicze. Nie resetuj profilu z powodu nieudanej zmiany nazwy. |

## Jakich plików potrzebuję?

| Pozycja | Jak przenieść dane | Czego się spodziewać? |
| --- | --- | --- |
| Gracz lokalny | Wyeksportuj wybrany profil do prywatnego archiwum ZIP | Eksport może obejmować zapisy gry, ustawienia, zestawy HUD, czas gry, statystyki i lokalne trofea. |
| Gra i opcjonalna aktualizacja | Przygotuj [swoje wydanie](Setup.md) osobno | Wybierz ten sam identyfikator i wersję gry co na źródłowym komputerze PC. Archiwum ZIP z grą i archiwum ZIP z profilem mają różne zastosowania. |
| Oprogramowanie systemowe <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita | Na komputerze docelowym otwórz „[Przygotowanie gry](Installation.md#4-skonfiguruj-oprogramowanie-systemowe)” | Profil nie zawiera instalatora oprogramowania systemowego. |
| Przygotowanie grafiki | Sprawdź gotowość shaderów na docelowym komputerze PC | Zmiana sterownika graficznego lub wydania gry może wymagać odświeżenia pamięci podręcznej. |

<details><summary>💾 Czy po imporcie profilu gra wznowi się dokładnie w momencie eksportu?</summary>

Archiwum ZIP profilu to kopia zapasowa zapisanych danych. Nie przechowuje stanu uruchomionej gry. Porównaj ostatni zapisany punkt kontrolny z punktem na docelowym komputerze PC. Ostatnia widziana scena mogła nastąpić później.

| Co pamiętasz? | Co porównać |
| --- | --- |
| Scena, do której udało się dotrzeć | Ostatni punkt kontrolny, o którym wiesz, że został zapisany |
| Powiadomienie o trofeum | Wpis na [lokalnej liście trofeów](#lokalne-trofea) tego samego gracza |
| Zmiana w HUD | Zapisany zestaw ustawień dla tego samego trybu i tej samej sceny |

Jeśli brakuje zapisanego wcześniej punktu kontrolnego, [zabezpiecz oryginalny profil](#brak-zapisanych-postępów) przed kontynuowaniem. Nie powtarzaj misji, aby udowodnić utratę postępów.

</details>

## Przenoszenie profilu na inny komputer

**Wersja przenośna 0.0.1 · 31 grudnia 2026 r.** · Domyślnie folder <code>Data</code> zawiera profile, zapisy gry, ustawienia, bibliotekę i pamięć podręczną shaderów. Przed przeniesieniem danych zamknij grę i launcher. Skopiuj cały folder Reclassified i zachowaj oryginał, dopóki nie sprawdzisz postępów w nowej lokalizacji.

📦 [Instalacja](Installation.md) · 🛟 [Pomoc przy uruchamianiu](../SUPPORT.md)

**Co sprawdziliśmy.** Na jednym komputerze PC launcher wyeksportował profil testowy, odmówił nadpisania archiwum ZIP, zaimportował je jako osobnego gracza i zachował wybór tego gracza po ponownym uruchomieniu. Przy przenoszeniu na inny komputer PC [porównaj zapisy gry i trofea](#sprawdź-czy-przeniesienie-profilu-się-powiodło) przed usunięciem oryginalnego profilu.

### Na komputerze źródłowym

1. Zakończ bieżącą sesję i wróć do launchera. Potwierdź wybranego gracza, identyfikator i wersję gry.
2. Zanotuj jeden łatwo rozpoznawalny zapis gry, jeden zestaw ustawień HUD i liczbę zdobytych trofeów. Nie udostępniaj notatek.
3. Wyeksportuj aktywny profil do nowego archiwum ZIP. Launcher zaproponuje nazwę pliku z datą i godziną. Jeśli nazwa jest już zajęta, wybierz inną. Przechowuj eksporty każdego gracza osobno. Jedną kopię zachowaj poza biblioteką docelową.
4. Traktuj archiwum jak dane osobowe. Jest niezaszyfrowane i może zawierać nazwę gracza. Prześlij je prywatnie. Nie przesyłaj go do <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Issues, Discussions ani Actions.

### Na komputerze docelowym

1. Sprawdź [wymagania dla systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](Installation.md#wymagania). Przygotuj odpowiednie wydanie gry, używaną aktualizację i oprogramowanie systemowe. Jeśli na komputerze docelowym są już zapisane postępy, najpierw utwórz kopie zapasowe tych profili.
2. [Sprawdź przeniesione archiwum ZIP](#sprawdź-archiwum-zip-przed-importem), jeśli masz oryginał. Zaimportuj własne, niezmodyfikowane archiwum ZIP profilu za pomocą opcji zarządzania profilami. Pakiety gry są obsługiwane oddzielnie w sekcji „Przygotowanie gry”.
3. Sprawdź, czy wybrano zaimportowany profil. Przed kliknięciem „Graj” potwierdź wydanie i dokończ wszystkie przygotowania.

**Liczba po nazwie jest normalna.** Import tworzy osobnego gracza. Starszy profil bez zapisanego pseudonimu widnieje w archiwum jako `Default` i po imporcie może się pojawić jako `Default (2)`. Oryginalny profil zachowuje nazwę i postępy.

### Sprawdź archiwum ZIP przed importem

<details>
<summary>Czy plik zmienił się podczas przenoszenia między komputerami PC? Porównaj obie kopie bez ich otwierania.</summary>

Porównaj pierwotny eksport z przeniesioną kopią. Dwa osobne eksporty mogą się różnić, nawet jeśli gracz nie poczynił żadnych postępów.

1. Na źródłowym komputerze PC otwórz <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell w folderze z eksportem. Zastąp `Profile.zip` rzeczywistą nazwą pliku.
2. Na docelowym komputerze PC uruchom to samo polecenie w folderze z przeniesioną kopią.
3. Porównaj pełne wyniki bez ich udostępniania. Polecenie odczytuje plik bez rozpakowywania go ani wysyłania gdziekolwiek.

```powershell
(Get-FileHash -LiteralPath '.\Profile.zip' -Algorithm SHA256 -ErrorAction Stop).Hash
```

| Wynik | Następny krok |
| --- | --- |
| Wartości są identyczne | Zawartość plików jest zgodna. Upewnij się, że wybrano eksport właściwego gracza, a następnie [sprawdź zaimportowane postępy](#sprawdź-czy-przeniesienie-profilu-się-powiodło). |
| Wartości różnią się | Wstrzymaj import. Zachowaj oryginał i ponownie go skopiuj pod nową nazwą. Porównaj nową kopię z oryginałem. |
| Brak wyniku lub błąd | Sprawdź nazwę pliku i folder, a następnie poczekaj na zakończenie przesyłania. Brak wyniku nic nie mówi o integralności pliku. |

Zgodność nie potwierdza kompletności oryginalnego eksportu ani wiarygodności jego źródła. Jeśli launcher odrzuca zgodną kopię, [sprawdź wymagania dotyczące archiwum](#jeśli-archiwum-zostanie-odrzucone). W zgłoszeniu podaj tylko „zgodne”, „różne” lub „nie sprawdzono”. Nie udostępniaj archiwum ZIP, nazw plików, ścieżek ani sum kontrolnych.

</details>

## Sprawdź, czy przeniesienie profilu się powiodło

Za punkt odniesienia przyjmij źródłowy komputer PC. Pozostaw go bez zmian do pomyślnego zakończenia wszystkich potrzebnych kontroli.

| Sprawdź | Porównaj | Jeśli coś się różni |
| --- | --- | --- |
| Tożsamość | Aktywny gracz i identyfikator gry | Przed zmianą plików wybierz właściwy profil. |
| Postępy | Znajomy zapis gry lub punkt kontrolny | Nie zastępuj dotychczasowego zapisu nowym. Sprawdź pierwotne wydanie i wersję gry. |
| Układ | Zapisany zestaw ustawień HUD w tym samym trybie | [Porównaj ten sam tryb i scenę w edytorze HUD](PLAYER.md#edytor-hud). |
| Trofea | Liczba zdobytych trofeów i jeden znany wpis | Sprawdź filtry rangi i stanu. Lokalne wyniki należą do wybranego gracza. |
| Ustawienia | Głośność, tryb wyświetlania i jedno przypisanie sterowania | Sprawdź wybrane urządzenie i upewnij się, że zmiana została zapisana. |

### Jeśli archiwum zostanie odrzucone

Manifest zawiera wersję formatu, identyfikator gry, nazwę profilu, rozmiary i sumy <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. Importer sprawdza wymagane pliki i odrzuca powtórzone lub nieoczekiwane wpisy. Sumy kontrolne nie wskazują autora archiwum.

Zachowaj odrzuconą kopię osobno. [Porównaj ją z oryginalnym archiwum ZIP](#sprawdź-archiwum-zip-przed-importem) przed ponownym eksportem. Jeśli kopie są zgodne, a oryginalny profil nadal zawiera oczekiwane postępy, wykonaj nowy eksport pod inną nazwą. Nie modyfikuj manifestu. Jeśli problem nie ustąpi, opisz pierwszy błąd własnymi słowami.

## Przed zresetowaniem profilu

| Działanie | Zakres | Co zrobić najpierw |
| --- | --- | --- |
| Przywróć ustawienie | Wybrany panel ustawień | Użyj tej opcji przy zmianach grafiki, dźwięku lub sterowania. Zapisz bieżącą wartość. |
| Zresetuj postępy | Zapisy gry, lokalne trofea, czas gry, liczniki i migawki stanu modyfikatorów | Najpierw wyeksportuj aktywny profil gracza. Ustawienia launchera i układy HUD są przechowywane oddzielnie. |
| Usuń profil | Cały wybrany profil lokalnego gracza | Sprawdź niezależną kopię zapasową. Launcher pozwala usunąć ostatni profil dopiero po utworzeniu kolejnego. |

Wcześniejsze eksporty są osobnymi plikami. Resetowanie postępów ich nie zmienia. Zachowaj kopię wykonaną przed resetowaniem.

## Brak zapisanych postępów

**Wstrzymaj się z kolejnym zapisem.** Jeśli trwa zapisywanie gry, poczekaj na zakończenie. Zachowaj bez zmian dane na źródłowym komputerze PC i wszystkie wcześniejsze eksporty. Pomiń każdą czynność, która mogłaby nadpisać dane.

| Objaw | Co sprawdzić bez tworzenia nowego zapisu |
| --- | --- |
| Punkt kontrolny wydaje się starszy | Porównaj wybranego gracza, identyfikator i wersję gry z ostatnią sesją. Nie rozpoczynaj nowej gry w tym samym miejscu zapisu. |
| Przenoszenie zostało przerwane | Zachowaj odrzucone archiwum ZIP bez zmian. Zanotuj, czy błąd wystąpił przed wyborem gracza, czy po nim. [Sprawdź listę kontrolną przenoszenia profilu](#sprawdź-czy-przeniesienie-profilu-się-powiodło). |
| Liczba trofeów jest różna | Wyczyść filtry rangi i stanu. Porównaj łączną liczbę zdobytych trofeów z liczbą widoczną na liście. [Sprawdź lokalne trofea](#lokalne-trofea). |
| Układ HUD się zmienił | Sprawdź profil, [nazwę zestawu ustawień](PLAYER.md#edytor-hud-ulubione-i-ustawienia-wstępne) i tryb gry. Jeśli zapis został przerwany, ponownie otwórz edytor i sprawdź nazwę zestawu, ulubione elementy oraz położenie panelu, zanim cokolwiek nadpiszesz. |

[Przeszukaj otwarte zgłoszenia](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aprogress+sort%3Aupdated-desc) · [Zgłoś problem z zapisem gry lub profilem](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml)

<details><summary>Przykład zgłoszenia bez załączników</summary>

> Po zaimportowaniu profilu na drugi komputer PC na obu komputerach widzę ten sam punkt kontrolny. Po wyczyszczeniu obu filtrów oryginalny profil pokazuje 12 zdobytych trofeów, a zaimportowany 9. Na tym kończę test bez rozpoczynania kolejnej sesji. Oryginalny eksport pozostał bez zmian.

Opisz tylko dotychczasowe obserwacje. Zgłoszenie nie przywróci zapisu gry.

</details>

Puste pole daty może oznaczać, że nie zarejestrowano czasu. Starsze zapisy gry mogą pochodzić sprzed dodania licznika. [Przeczytaj o brakujących statystykach](PLAYER.md#dlaczego-brakuje-niektórych-statystyk), zanim uznasz, że wpis zniknął.

Jeśli masz pytanie, użyj sekcji [Q&A](https://github.com/VasyanVC/Reclassified/discussions/categories/q-a), o ile jest dostępna.

Podaj numer kompilacji launchera, identyfikator i wersję gry, ostatni udany krok oraz rodzaj danych, których dotyczy problem. Pomiń nazwy graczy, prywatne ścieżki, eksporty, zapisy gry, klucze i pełne dzienniki.

[Poradnik społeczności](Community.md) · [Poradnik zgłaszania problemów](Reports.md) · [Wróć do README](../README.md#pierwsze-kroki)

## Znajdź pliki w bazie danych

Otwórz Przygotowanie gry → Baza danych, aby znaleźć pliki zainstalowanego wydania. Dla pliku wybierz „Pokaż”, a dla folderu „Otwórz”.

W małym oknie przyciski wydań i linki do sekcji można przewijać poziomo, każde z osobna. Użyj pasków przewijania lub klawiszy Tab i Shift+Tab, aby przechodzić między elementami. Podświetlenie wskazuje sekcję wybranego folderu lub pliku.

## Postępy i trofea

### Trening offline i lokalne wyniki

**Trening wymaga aktualizacji gry 1.02.** W sekcji „Kody” włącz co najmniej jeden modyfikator walki i wybierz „Graj”. Trening korzysta z tymczasowego zapisu gry i osobnych danych o trofeach. Przed powrotem do zwykłej gry wyłącz wszystkie modyfikatory walki. Samo pomijanie przerywników filmowych pozostawia aktywny zwykły tryb gry.

Bezpośrednie zmiany poziomu, dostępu do misji, gwiazdek, wyników, czasów lub trofeów pozostają zapisane w wybranym profilu. Przed edycją wyników wyeksportuj profil. Lokalne trofeum odzwierciedla stan bieżącego profilu i nie dowodzi przejścia gry bez modyfikacji.

### Lokalne trofea

Jeśli karta trofeum pokazuje 3 / 5, brakuje jeszcze dwóch kroków. Sprawdź ikonę kłódki, aby ustalić, czy trofeum jest już zdobyte. Postęp platynowego trofeum zależy od pozostałych 33 trofeów. Strzałka pod zablokowanym trofeum otwiera poradnik.

Launcher odczytuje katalog trofeów wydania widocznego w sekcji „Przygotowanie gry”. Postępy należą do aktywnego profilu. Jeśli lista wygląda nieprawidłowo, [potwierdź wydanie i język](Installation.md#5-sprawdź-pliki-i-rozpocznij-grę) oraz sprawdź profil przed zgłoszeniem braku trofeum.

[<picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege](https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies) · [<picture><img src="../../../docs/marks/trophy.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStationTrophies](https://www.playstationtrophies.org/game/call-of-duty-black-ops-declassified/guide/)

Na 34 trofea na konsoli <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita składa się 18 brązowych, 11 srebrnych, cztery złote i jedno platynowe. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified prowadzi osobny rejestr dla każdego lokalnego gracza. Otwórz „Trofea”, ustaw filtr rangi lub stanu zdobycia i wybierz wpis, aby sprawdzić wymagania. Powiadomienia pojawiają się w języku launchera. Jeśli znacznik czasu jest dostępny, launcher wyświetla go w strefie czasowej systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.

Aby sprawdzić postępy po przeniesieniu danych, wybierz zaimportowany profil i wyczyść oba filtry. Jeśli brakuje daty, pole pozostaje puste. Ręczna edycja wyników może wpływać na listę. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified nie przesyła tych danych do <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Network.

## Poradnik dotyczący launchera

<details open><summary><strong>🏆 Sprawdzanie postępów w zdobywaniu trofeów i porównywanie sesji</strong></summary>

#### Postępy w zdobywaniu trofeów i poradniki

<p>W sekcji „Trofea” znajdziesz 34 trofea. Otwórz licznik, aby wybrać rangę. Filtry stanu pozwalają wyświetlić zablokowane lub zdobyte trofea bez usuwania wpisów.</p>

<p>Karta pokazuje postęp w realizacji celu. Na przykład 3 / 5 oznacza, że pozostały dwa kroki. Kłódka wskazuje, czy trofeum jest już odblokowane. Do zdobycia platyny liczą się pozostałe 33 trofea.</p>

<p>Strzałka pod pucharem otwiera poradnik dotyczący zablokowanego trofeum. Po zdobyciu trofeum strzałka znika. Aby otworzyć pełną listę, wybierz „Poradniki” w launcherze lub „Przewodniki” w nakładce. W nakładce lista otwiera się w serwisie <a href="https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies"><picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege</a>.</p>

<p><strong>Brakuje trofeum?</strong> Przewijaj listę kółkiem myszy nad kartami. Najedź na licznik rang i wybierz pierwszy wiersz, aby wyświetlić wszystkie rangi. Kliknij ponownie aktywny filtr stanu, aby go wyłączyć. Po zmianie filtra lista wraca na początek.</p>

#### Gdy wyniki się różnią

<p>Brakuje przypisań lub trofeów? Sprawdź pseudonim, region gry i aktywny układ sterowania. Przed importem lub resetowaniem utwórz kopię zapasową profilu. Resetowanie może zmienić dane potrzebne do ustalenia przyczyny problemu.</p>

<p>Jeśli gra się przycina, po przygotowaniu shaderów powtórz tę samą scenę. Zanotuj rozdzielczość, limit FPS i moment wystąpienia przycięcia. Sprawdź, czy zdarza się to tylko za pierwszym razem, czy przy każdym przejściu. Jeśli jest to bezpieczne, sprawdź też, czy problem powraca po ponownym uruchomieniu. Przygotuj <a href="Reports.md#co-należy-uwzględnić">zgłoszenie błędu</a> i podaj wersję launchera, identyfikator i wersję gry, wykonane kroki, oczekiwany rezultat i rzeczywisty wynik. Nie dołączaj zapisów gry, archiwów profili ani plików gry.</p>
</details>

<details open><summary><strong>💾 Eksport, resetowanie i statystyki</strong></summary>

#### Profile, archiwa i resetowanie postępów

<p><strong>Aktywny profil.</strong> Wybierz jeden z 27 awatarów. Sprawdź nazwę i awatar gracza w launcherze i nakładce. Przed zmianą profilu wyjdź z gry. Ustawienia sterowania, obrazu i dźwięku, układy HUD, wyniki i zapisy gry należą do wybranego profilu. Profile na tym samym komputerze PC mogą korzystać ze wspólnych, wcześniej przygotowanych plików gry. Ustawienia początkowe są stosowane tylko przy tworzeniu pierwszego profilu. Zapisane zmiany pozostają po ponownym uruchomieniu. Dodatkowe i zaimportowane profile zachowują własne ustawienia.</p>

<p>Kliknij ikonę koła zębatego obok profilu, aby otworzyć jego ustawienia. Wybierz „Edytuj”, zmień pseudonim lub awatar i zapisz zmiany. Tutaj możesz też sprawdzić czas gry i statystyki.</p>

<p><a href="#wznów-konfigurację-profilu">Wznawianie konfiguracji</a>. Podczas dodawania profilu wybierz „Dalej”, aby zapisać nazwę. Jeśli konfiguracja zostanie później przerwana, launcher wróci do ostatniego zapisanego kroku. Wybierz „Anuluj”, a następnie „Kontynuuj”, aby wrócić do konfiguracji, lub „Przerwij”, aby usunąć niedokończony profil. Po imporcie profilu sprawdź listę graczy, zanim ponownie otworzysz to samo archiwum.</p>

<p><strong>Eksport i import.</strong> Eksport tworzy archiwum ZIP profilu. Wybierz nową nazwę pliku. Istniejące archiwa pozostają bez zmian. Archiwum może zawierać osobiste ustawienia, nazwę i postępy. Zachowaj je jako prywatną kopię zapasową. Przed importem sprawdź źródło archiwum, a po imporcie upewnij się, że zapisy gry i zestawy ustawień nadal są dostępne.</p>

<p>Po zaimportowaniu pliku ZIP w sekcji „Przenoszenie” launcher tworzy osobny profil i ustawia go jako aktywny. Jeśli pseudonim jest zajęty, dodaje do niego numer. Ustawienia istniejących profili pozostają bez zmian.</p>

<p><strong>Resetowanie i usuwanie.</strong> Resetowanie postępów dotyczy wyników gry i trofeów. Poszczególne ustawienia przywrócisz w ich menu. Usunięcie profilu obejmuje wszystkie jego dane. Przed usunięciem ostatniego profilu utwórz nowy.</p>

#### Zawartość archiwum profilu

<p><strong>Wybór plików.</strong> Eksport obejmuje pliki przeznaczone do przenoszenia zgodnie z formatem profilu. Mogą to być zapisy gry, lokalne trofea, ustawienia, zestawy ustawień HUD i statystyki. Archiwum profilu nie zawiera biblioteki gier ani instalatora oprogramowania systemowego.</p>

<p>Plik ZIP zawiera też informacje o wybranym awatarze, przypisaniach przycisków, zapisanych zestawach ustawień grafiki i czasie gry, o ile są dostępne. Po imporcie sprawdź, który monitor, urządzenie wyjściowe dźwięku i kontroler są wybrane.</p>

<p><strong>Weryfikacja podczas importu.</strong> Archiwum ZIP zawiera manifest z wersją formatu, identyfikatorem gry, nazwą profilu, rozmiarami plików i sumami kontrolnymi <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a>. Podczas importu sprawdzane są struktura archiwum, obecność wymaganych wpisów i zgodność z manifestem. Powtarzające się i nieoczekiwane wpisy są odrzucane.</p>

<p><strong>Prywatność danych w archiwum.</strong> Sumy kontrolne pozwalają wykryć rozbieżności względem manifestu. Nie potwierdzają tożsamości autora ani nie ukrywają zawartości. Wyeksportowane archiwum ZIP nie jest zaszyfrowane. Przed przeniesieniem profilu sprawdź, kto ma dostęp do miejsca docelowego i jego kopii zapasowych.</p>

#### Skutki zresetowania postępów

<p><strong>Dane objęte zmianą.</strong> Resetowanie obejmuje zapisy gry, dane o trofeach, lokalne migawki stanu kodów, czas gry i statystyki walki aktywnego profilu. Najpierw sprawdź, który gracz jest wybrany.</p>

<p><strong>Zachowane dane.</strong> Resetowanie postępów nie obejmuje konfiguracji launchera ani plików układu HUD. Domyślne ustawienia grafiki, dźwięku i sterowania możesz przywrócić w odpowiednich panelach.</p>

<p><strong>Pozostałe dane.</strong> Podczas resetowania wcześniejsze dane mogą trafić do wewnętrznego folderu kopii zapasowych profilu. Resetowanie nie służy do bezpiecznego wymazywania danych z dysku. Wyeksportowane osobno archiwa pozostają w wybranych lokalizacjach.</p>

#### Czas gry i statystyki

<p><strong>Historia uruchomień.</strong> Launcher pokazuje łączny czas gry oraz pierwsze i ostatnie zarejestrowane uruchomienie. Zestawienie może nie obejmować czasu gry na innym urządzeniu lub przed rozpoczęciem pomiarów.</p>

<p><strong>Łączne wyniki.</strong> Statystyki walki obejmują zdarzenia z różnych trybów, m.in. eliminacje, trafienia w głowę, użycie wyposażenia i ruch. Te same zdarzenia mogą być ujęte w zestawieniu szczegółowym i w sumie. Nie dodawaj tych wartości do siebie.</p>

<p><strong>Ograniczenia.</strong> Niektóre wartości pojawiają się dopiero po kolejnych zdarzeniach w grze. Starsze zapisy mogą nie zawierać liczników potrzebnych do odtworzenia pełnej historii. Resetowanie postępów i edycja wyników mogą wpływać na porównania.</p>
</details>

<details open><summary><strong>📅 Daty zdobycia trofeów i zewnętrzne poradniki</strong></summary>

#### Kolekcja trofeów i stan ich odblokowania

<p>Po prawej stronie powiadomienia widać aktualny skrót nakładki. Otwórz nim panel i wybierz „Trofea”, aby obejrzeć zdobytą nagrodę.</p>

<p><strong>Kolekcja.</strong> Otwórz sekcję „Trofea” aktywnego profilu. Wyniki możesz filtrować według stanu i rangi trofeum. Jeśli brakuje wpisu, sprawdź najpierw filtry i wybrany profil.</p>

<p><strong>Dane zapisane lokalnie.</strong> Stan odblokowania trofeów i daty ich zdobycia dotyczą bieżącego profilu. Użycie kodów może zmienić listę. Lokalne trofeum nie dowodzi ukończenia gry bez modyfikacji i nie jest synchronizowane z oficjalnym kontem.</p>

<p>W profilu rozwiń sekcję „Trofea” i wybierz „Wszystkie trofea” pod listą rang. Pomarańczowa liczba po prawej to cel. Gdy go osiągniesz, liczba po lewej również zmieni kolor na pomarańczowy.</p>

#### Jak odczytywać daty zdobycia trofeów i czas gry

<p><strong>Data zdobycia trofeum.</strong> Data i godzina zdobycia trofeum są wyświetlane w strefie czasowej ustawionej w systemie <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Ich format zależy od języka launchera. Po zmianie strefy czasowej data trofeum zdobytego w okolicach północy może przesunąć się o jeden dzień.</p>

<p><strong>Brakujące daty.</strong> Jeśli brakuje znacznika czasu lub jest on nieprawidłowy, pole daty pozostaje puste. Launcher nie wstawia w to miejsce bieżącej daty, daty importu profilu ani daty publikacji poradnika. Trofeum może być oznaczone jako zdobyte mimo braku dokładnej daty.</p>

<p><strong>Czas trwania.</strong> Przez pierwszą minutę licznik pokazuje sekundy, a następnie minuty i sekundy. Po upływie godziny pokazuje godziny i pełne minuty. Kreska oznacza brak prawidłowej wartości. Czas między pierwszym a ostatnim uruchomieniem obejmuje przerwy i nie jest miarą czasu gry.</p>

<p><strong>Korzystanie z poradnika.</strong> Porównaj nazwę trofeum i warunek jego zdobycia z wpisem w launcherze. Jeśli korzystasz z poradnika dla konsoli, ustal, o jaką czynność chodzi, i sprawdź jej aktualne przypisanie w sekcji „Sterowanie”. Niedziałający link nie zmienia lokalnego statusu trofeum.</p>

#### Odnośniki do trofeów i zewnętrzne poradniki

<p><strong>Poradniki do trofeów.</strong> W rosyjskiej wersji launchera linki prowadzą do <a href="https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies"><picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege</a>. W pozostałych siedmiu językach otwierają angielski poradnik w serwisie <a href="https://www.playstationtrophies.org/game/call-of-duty-black-ops-declassified/guide/"><picture><img src="../../../docs/marks/trophy.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStationTrophies</a>. Jeśli poradnik otworzy się na początku strony, wyszukaj angielską nazwę trofeum. Nakładka w grze we wszystkich językach prowadzi do <picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege.</p>

<p><strong>Zasady zamieszczania odnośników.</strong> Linki podano w celach informacyjnych. <a href="https://github.com/VasyanVC">Autor <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> nie zawarł z tymi witrynami umów promocyjnych, nie pobiera prowizji za polecenia ani nie reprezentuje ich operatorów.</p>

<p><strong>Co zawiera link.</strong> Launcher otwiera adres w domyślnej przeglądarce tylko na Twoje żądanie. Link może wskazywać konkretne osiągnięcie. Nie zawiera pseudonimu, stanu odblokowania, znacznika czasu, zapisów gry ani statystyk gracza. Lokalne przeglądanie trofeów nie wymaga odwiedzania strony z poradnikiem.</p>

<p><strong>Zasady obowiązujące w serwisach zewnętrznych.</strong> Po otwarciu linku przeglądarka łączy się z wybraną witryną. Jej operator określa warunki korzystania ze strony, obsługi żądań i używania plików cookie. Autorzy poradników i inni uprawnieni zachowują prawa do swoich materiałów. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified nie ma wpływu na publikacje, reklamy, dostępność strony ani poprawność porad.</p>
</details>

<details open><summary><strong>🎯 Trening, postępy i planowane mody</strong></summary>

#### Kody, trening i zmiany w postępach gry

<p><strong>Rozgrywka.</strong> W wersji 1.02 włącz modyfikator walki w sekcji „Kody” i wybierz „Graj”, aby rozpocząć trening z tymczasowym zapisem i osobnymi trofeami. Postępy z takiej sesji nie przechodzą do głównego zapisu. Samo pomijanie przerywników filmowych nie rozpoczyna sesji treningowej.</p>

<p><strong>Wyniki.</strong> Poziom, odblokowane misje, gwiazdki, wyniki, czasy i trofea są zapisywane w wybranym profilu. Przed zatwierdzeniem zmian sprawdź, który profil jest aktywny. Do eksperymentów używaj osobnego profilu.</p>

<p><strong>Resetowanie wyniku.</strong> Jeśli poprzednie wartości zapisano przed włączeniem opcji, resetowanie je przywróci. Bez migawki wybrany wynik może wrócić do wartości domyślnej. Przywrócenie migawki może zastąpić nowszy wynik. Najpierw wyeksportuj kopię zapasową.</p>

<p><strong>Samouczek.</strong> Jeśli włączysz opcję „Zawsze proponuj trening”, przy każdym otwarciu odpowiedniego menu gra zaproponuje przejście samouczka. Wyłączenie tej opcji przywraca zwykłe działanie gry. Aby powtórzyć samouczek, nie musisz usuwać danych profilu.</p>

#### Jak stosowane są lokalne modyfikatory

<p><strong>Bez odrzutu i rozrzutu.</strong> Podczas treningu offline możesz w nakładce włączać i wyłączać odrzut i rozrzut zarówno przy strzelaniu z biodra, jak i przez celownik.</p>

<p><strong>Operacje.</strong> Opcja „Nietykalni sojusznicy” ma chronić sojuszników przed zwykłymi obrażeniami. Jej działanie w walce wymaga jeszcze potwierdzenia. W wyniku zdarzeń przewidzianych w scenariuszu postacie mogą zniknąć z gry. Opcja „Pomiń filmy” dotyczy dziesięciu filmów w trybie „Operacje”. Sceny generowane przez silnik gry i wyniki misji pozostają widoczne.</p>

<p><strong>Przełączniki.</strong> Launcher zapisuje wartości modyfikatorów rozgrywki w ustawieniach profilu. Przy uruchomieniu środowisko wykonawcze stosuje te ustawienia, by zmienić zachowanie gry. Efekt może zależeć od trybu oraz od tego, czy w danej scenie występuje odpowiednia mechanika.</p>

<p><strong>Powrót do zwykłej gry.</strong> Zakończ trening i wyłącz wszystkie modyfikatory walki, w tym opcję „Nietykalni sojusznicy”, zanim ponownie wybierzesz „Graj”. Bezpośrednie zmiany danych profilu pozostają zapisane. Sprawdź wyniki i w razie potrzeby przywróć poszczególne wpisy lub skorzystaj z wcześniejszego eksportu. Operacje na profilu nie służą do zmiany danych w oficjalnych usługach sieciowych.</p>

#### Modyfikacje i optymalizacja

<p><strong>Obecnie dostępne funkcje.</strong> Ustawienia grafiki, edytor HUD i wbudowane modyfikatory rozgrywki działają niezależnie od planowanego menu „Modyfikacje”. Wybierz profil i otwórz odpowiedni panel ustawień. W tym menu nie można jeszcze instalować dodatków innych twórców.</p>

<p><strong>Na co wpływają ustawienia.</strong> Ustawienia profilu określają sposób przetwarzania klatek i rozmieszczenie elementów HUD w środowisku wykonawczym. Podczas przygotowywania shaderów powstaje lokalna pamięć podręczna. Zmiana współczynnika gamma, skali HUD lub wygładzania krawędzi nie wymaga nadpisania przez launcher dostarczonych plików gry.</p>

<p><strong>Plany autora dotyczące własnych modyfikacji.</strong> Planuję udostępniać swoje mody bezpłatnie, bez wymogu wpłaty. Dodatki mają być przechowywane oddzielnie, a zmiany stosowane przy uruchomieniu, z zachowaniem oryginalnych plików użytkownika. Przed wydaniem opiszę formaty pakietów, sposób włączania dodatków i zgodne wersje gry.</p>

<p>Wśród pomysłów na modyfikacje są nowe tryby rozgrywki w kampanii i ulepszone przerywniki filmowe. Lista nie jest jeszcze ostateczna. Modyfikacje mają powstawać równolegle z wersjami na systemy <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux i <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android. <a href="ROADMAP.md#kolejność-prac-nad-wersjami-na-poszczególne-platformy">Etapy rozwoju</a></p>

<p><strong>Kampania.</strong> Jednym z pomysłów jest powtarzanie misji na czas lub z ograniczonym wyborem broni. Przed wyborem trybu musimy sprawdzić cele misji, punkty kontrolne i zapis wyników w każdym profilu.</p>

<p><strong>Przerywniki filmowe.</strong> Filmy w wyższej jakości powinny zachować synchronizację dialogów i napisów. Gracze powinni nadal móc pomijać sceny i wracać do oryginalnych filmów. Oba pomysły są jeszcze rozważane.</p>

<p><strong>Zgodność i postępy w grze.</strong> Wzrost wydajności zależy od sceny, sprzętu i sterownika. Przed eksperymentami wykonaj kopię zapasową profilu. Wyłączenie opcji nie cofa zapisanych wyników, zmian w zapisach gry ani przyznanych trofeów.</p>

<p>Udział w tworzeniu i testowaniu moich dodatków jest dobrowolny. W przypadku moich dodatków nie planuję sprzedaży, płatnej aktywacji, abonamentów ani przywilejów dla darczyńców. Opublikowanie dodatku innego twórcy w imieniu projektu wymaga osobnej zgody autora projektu.</p>
</details>

---

<sub>[↑ Wróć do ustawień gracza](README.md#ustawienia-gracza) · [Wszystkie poradniki](README.md) · [Uzyskaj pomoc](../SUPPORT.md#rozwiązania-według-objawów)</sub>
