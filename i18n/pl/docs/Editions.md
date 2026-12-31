# Przewodnik po wydaniach

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Wybierz język</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Editions.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Editions.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Editions.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Editions.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Editions.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Editions.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Editions.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Editions.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#pierwsze-kroki"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Wszystkie poradniki</a> › <a href="README.md#pierwsze-uruchomienie">🎮 Pierwsze uruchomienie</a></sub></p>

**Wersja 0.0.2 jest w przygotowaniu. Najnowsza dostępna wersja dla Windows x64 to 0.0.1.**<br>
🛠️ [Kod źródłowy i kompilacja](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Powiązane tematy w launcherze</strong></summary>

Otwórz informacje w launcherze i wybierz sekcję lub skorzystaj z poniższych linków, by przeczytać te same tematy tutaj.

- 📦 **<a href="../../../docs/guide/pl.md#03-konfiguracja-i-uruchomienie">03 Konfiguracja i uruchomienie</a>** — <a href="../../../docs/guide/pl.md#twoja-kopia-gry-i-oprogramowanie-systemowe">Twoja kopia gry i oprogramowanie systemowe</a> · <a href="../../../docs/guide/pl.md#przygotowanie-gry-i-sprawdzanie-wersji">Przygotowanie gry i sprawdzanie wersji</a> · <a href="../../../docs/guide/pl.md#język-launchera-język-gry-i-region">Język launchera, język gry i region</a>

</details>

Znajdź identyfikator gry na karcie z grą lub w metadanych aplikacji. Zacznij od własnej, legalnie kupionej kopii oryginalnej gry w wersji 1.00. Aby grać w wersję 1.02, dodaj aktualizację z tym samym identyfikatorem. Tryb [treningowy offline](Profiles.md#trening-offline-i-lokalne-wyniki) wymaga tej aktualizacji. Obie wersje wymagają [oficjalnego, niezmodyfikowanego oprogramowania systemowego <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita](Installation.md#4-skonfiguruj-oprogramowanie-systemowe). Docelowo obsługiwane będą wersje 3.74 i nowsze. Ta kompilacja akceptuje tylko wersję 3.74.

> 💡 **Masz już wersję 1.02?** Ponowny import folderu `app0` zachowuje aktualizację dla danego identyfikatora gry. Aby osobno sprawdzić wersję 1.00, rozpakuj archiwum ZIP do nowego, pustego folderu i zaimportuj tam tylko `app0`. Nie zmieniaj zawartości dotychczasowej biblioteki.

> 📂 W wersji 0.0.2 w ustawieniach gry wybierz opcję Folder i wskaż folder nadrzędny jednego wydania. Program odczyta pliki `sce_sys/param.sfo` z podfolderów, aby rozpoznać grę, aktualizację, region i wersje. Do uruchomienia wersji 1.00 wystarczy gra podstawowa.

[PCSB00232](#pcsb00232) · [PCSE00097](#pcse00097) · [PCSB00213](#pcsb00213) · [PCSG00135](#pcsg00135)

[Zacznij od listy kontrolnej dla swojej wersji](Setup.md) · [Dlaczego zmienia się środowisko wykonawcze](TECHNOLOGY.md#schemat-uruchamiania-gry)

## Znajdź język gry

Wybierz język, sprawdź identyfikator na swojej kopii gry i otwórz listę kontrolną dla swojej wersji. Aktualizacja musi pasować do podstawowej wersji gry, nawet jeśli dwa wydania obsługują ten sam język.

| Języki gry | Identyfikator gry | Przygotowanie gry według wersji |
| --- | --- | --- |
| <kbd><picture><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Angielski</kbd> <kbd><picture><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Francuski</kbd> <kbd><picture><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Niemiecki</kbd> <kbd><picture><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Włoski</kbd> <kbd><picture><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Hiszpański</kbd> | [PCSB00213](#pcsb00213) | [1.00](Setup.md#pcsb00213-100) · [1.02](Setup.md#pcsb00213-102) |
| <kbd><picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Angielski</kbd> | [PCSE00097](#pcse00097) | [1.00](Setup.md#pcse00097-100) · [1.02](Setup.md#pcse00097-102) |
| <kbd><picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japoński</kbd> | [PCSG00135](#pcsg00135) | [1.00](Setup.md#pcsg00135-100) · [1.02](Setup.md#pcsg00135-102) |
| <kbd><picture><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Polski</kbd> <kbd><picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Rosyjski</kbd> | [PCSB00232](#pcsb00232) | [1.00](Setup.md#pcsb00232-100) · [1.02](Setup.md#pcsb00232-102) |

### Które ustawienie języka zmienić?

| Co chcesz zmienić? | Gdzie szukać? | Czego się spodziewać? |
| --- | --- | --- |
| 🌐 Menu i komunikaty launchera | Wybór języka w menu profilu | To ustawienie określa język podpowiedzi o pomijaniu filmów i lokalnych powiadomień o trofeach. Jeśli wybierzesz rosyjski interfejs, [próbka głosu](PLAYER.md#dźwięk-i-synchronizacja) będzie po rosyjsku. W pozostałych przypadkach usłyszysz ją po angielsku. |
| 🎮 Menu gry, dialogi lub filmy | **Przygotowanie gry** → wydanie i język gry → Sprawdź i zastosuj | Dostępne języki zależą od plików w Twojej kopii gry. Zastosowanie języka gry ustawia również język launchera i nakładki. Język interfejsu możesz później zmienić. |

<details><summary>🌐 Moja kopia gry zawiera język angielski. Której aktualizacji potrzebuję?</summary>

Dobierz aktualizację według identyfikatora swojej kopii gry. Zarówno [PCSE00097](#pcse00097), jak i [PCSB00213](#pcsb00213) zawierają język angielski, ale ich aktualizacji nie można stosować zamiennie. Przed zmianą wydania [utwórz kopię zapasową profilu](Profiles.md#na-komputerze-źródłowym).

*Przykład* · W sekcji „Przygotowanie gry” wybierz wydanie <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;amerykańskie, zastosuj język angielski, a następnie przełącz launcher na niemiecki. Menu wyświetli się po niemiecku. Próbkę głosu i dialogi w misji usłyszysz po angielsku. Jeśli nie słychać dialogów, [sprawdź ustawienia dźwięku](../SUPPORT.md#dźwięk-i-filmy).

</details>

**Języki launchera** · Angielski, rosyjski, niemiecki, francuski, hiszpański, włoski, polski i japoński.

[Zgłoś problem z językiem gry](Feedback.md#zgłoś-problem-z-językiem-gry) · [Zaproponuj dodanie innego języka](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

## Przeszukaj wyniki testów

Otwórz [Compatibility.csv](Compatibility.csv). Wyszukaj „angielski”, aby znaleźć oba wydania z językiem angielskim, „1.02”, aby znaleźć wydania po aktualizacji, lub „Operacja 1”, aby znaleźć misję z odnotowanym wynikiem. Grupa środowisk wykonawczych wskazuje plik wykonywalny używany przez pakiet. Wydania oznaczone jako „Wspólna aktualizacja” nadal wymagają aktualizacji dla swojego regionu. Launcher automatycznie wybiera gotowy plik wykonywalny na podstawie identyfikatora tytułu i wersji gry.

Na [liście kontrolnej wydania](Setup.md#wybierz-swoje-wydanie-gry) wybierz wersję, aby uzyskać linki do zgłoszeń dotyczących Twojej kopii gry. Jeśli chcesz wskazać wiersz tabeli, wybierz jego numer w serwisie <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub i skopiuj adres. Podaj też identyfikator i wersję gry, ponieważ kolejność wierszy może się zmienić.

## Jak interpretować wyniki

✅ **Twórca potwierdza, że we wszystkich czterech wydaniach można przejść kampanię zarówno w wersji 1.00, jak i 1.02.** Twórca ukończył wszystkie misje i przeszedł je ponownie. Nie napotkał błędów uniemożliwiających dalszą grę.

Wyniki dotyczą kompilacji dla systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Identyfikator gry określa jej wydanie i nie świadczy o obsłudze konkretnej platformy. [Sprawdź status platformy](Installation.md#platformy).

[Porównaj wszystkie wydania i wersje](Setup.md#wybierz-swoje-wydanie-gry) · [Znajdź zgłoszenia według etapu testu](Community.md#który-etap-testu-wybrać)

| Zapis w tabeli | Co potwierdzono w teście |
| --- | --- |
| 📦 **Pakiet zweryfikowany** | Pakiet zawierał oczekiwany plik wykonywalny dla danego identyfikatora i wersji gry. |
| 🚀 **Sprawdzono uruchomienie i powrót** | Launcher uruchomił oczekiwane środowisko wykonawcze, zarejestrował sesję i powrócił do tego samego profilu testowego. |
| 🎮 **Dotarcie do operacji 1** | W oddzielnym teście tego wydania udało się rozpocząć rozgrywkę w pierwszej operacji. |

### Testy uruchamiania gry

<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Windows x64** · 29 grudnia 2026 r. W 30 sesjach potwierdzono uruchomienie gry i powrót do tego samego profilu gracza.

- **18** sesji z ręcznie wybranym językiem. Sprawdzono każdy wymieniony język w wersjach 1.00 i 1.02
- **8** sesji z początkowym wyborem języka, po jednej dla każdej kombinacji wydania i wersji
- **4** sesje w trybie treningowym offline w wersji 1.02, po jednej dla każdego wydania

| Identyfikator gry | Języki gry wybrane w wersjach 1.00 i 1.02 | Początkowy wybór języka | Tryb treningowy w wersji 1.02 | Liczba uruchomień |
| --- | --- | --- | --- | ---: |
| PCSB00232 | <kbd><picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Rosyjski</kbd> <kbd><picture><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Polski</kbd> | Obie wersje | <kbd><picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Rosyjski</kbd> | 7 |
| PCSE00097 | <kbd><picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Angielski (USA)</kbd> | Obie wersje | <kbd><picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Angielski (USA)</kbd> | 5 |
| PCSB00213 | <kbd><picture><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Angielski (Wielka Brytania)</kbd> <kbd><picture><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Niemiecki</kbd> <kbd><picture><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Francuski</kbd> <kbd><picture><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Włoski</kbd> <kbd><picture><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Hiszpański</kbd> | Obie wersje | <kbd><picture><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Angielski (Wielka Brytania)</kbd> | 13 |
| PCSG00135 | <kbd><picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japoński</kbd> | Obie wersje | <kbd><picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japoński</kbd> | 5 |

<details>
<summary>🔍 Jak sprawdzaliśmy każde uruchomienie</summary>

<sub>Wyniki wcześniejszej kompilacji. Testy uruchamiania tej wersji są dokumentowane osobno.</sub>

W każdym teście użyliśmy tymczasowego profilu gracza, przygotowanej kopii wybranego wydania i oficjalnego oprogramowania systemowego <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita 3.74. Launcher wykrył identyfikator gry, wczytał odpowiedni katalog trofeów, przygotował shadery i załadował się ponownie przed wybraniem opcji „Graj”. Sprawdziliśmy, czy oczekiwane środowisko wykonawcze zamontowało właściwe wydanie, dotarło do klatki 489 i zarejestrowało jedną nową sesję. Launcher powrócił do tego samego profilu bez ponownej prośby o przygotowanie shaderów.

W każdej próbie użyliśmy osobnego folderu roboczego, klawiatury i myszy. Dźwięk był wyciszony, a okno gry ukryte. Sprawdziliśmy język wybrany w launcherze i to, czy gra się uruchomiła. Testy nie potwierdzają języka słyszanych dialogów, poprawności napisów, jakości obrazu, postępów w misji ani ukończenia kampanii. We wszystkich ośmiu kombinacjach użyliśmy wcześniej przygotowanych plików, więc wyniki nie obejmują wszystkich formatów importu.

</details>

[Jak zgłosić wynik testu rozgrywki](Community.md#który-etap-testu-wybrać)

[Przetestuj inną kompilację tego wydania](Comparison.md) · [Zobacz historię przeprowadzonych testów](../CHANGELOG.md)

## PCSB00232

<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Rosja i <picture><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Polska · rosyjski, polski

| Wersja gry | Wymagane pliki gry | Zakres testów |
| --- | --- | --- |
| 1.00 | Podstawowa wersja gry PCSB00232 | Zweryfikowano pakiet, uruchomienie gry i powrót do launchera |
| 1.02 | Podstawowa wersja gry PCSB00232 i aktualizacja PCSB00232 | Zweryfikowano pakiet, uruchomienie gry i powrót do launchera. Podczas testu dotarto do Operacji 1 |

Wybierz to wydanie, aby grać po rosyjsku lub po polsku. [Wynik testu Operacji 1](../CHANGELOG.md#wyniki-testów) dotyczy wersji 1.02.

[Przygotuj tę kopię gry](Installation.md) · [Zajęte miejsce na dysku](Performance.md#dane-na-dysku-lokalnym) · [Zgłoś wynik testu](Community.md#szablon-zgłoszenia)

## PCSE00097

Stany Zjednoczone · Angielski

| Wersja gry | Wymagane pliki gry | Zakres testów |
| --- | --- | --- |
| 1.00 | Podstawowa wersja gry PCSE00097 | Zweryfikowano pakiet, uruchomienie gry i powrót do launchera |
| 1.02 | Podstawowa wersja gry PCSE00097 i aktualizacja PCSE00097 | Zweryfikowano pakiet, uruchomienie gry i powrót do launchera |

Aktualizacja wydania <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;amerykańskiego ma własne środowisko wykonawcze. Nie można jej zastąpić aktualizacją wydania europejskiego.

[Przygotuj tę kopię gry](Installation.md) · [Zajęte miejsce na dysku](Performance.md#dane-na-dysku-lokalnym) · [Zgłoś wynik testu](Community.md#szablon-zgłoszenia)

## PCSB00213

<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europa · angielski, niemiecki, francuski, włoski, hiszpański

| Wersja gry | Wymagane pliki gry | Zakres testów |
| --- | --- | --- |
| 1.00 | Podstawowa wersja gry PCSB00213 | Zweryfikowano pakiet, uruchomienie gry i powrót do launchera |
| 1.02 | Podstawowa wersja gry PCSB00213 i aktualizacja PCSB00213 | Zweryfikowano pakiet, uruchomienie gry i powrót do launchera |

Drugie wydanie europejskie, [PCSB00232](#pcsb00232), korzysta z innych plików językowych. Zainstaluj oba wydania w osobnych folderach.

[Przygotuj tę kopię gry](Installation.md) · [Zajęte miejsce na dysku](Performance.md#dane-na-dysku-lokalnym) · [Zgłoś wynik testu](Community.md#szablon-zgłoszenia)

## PCSG00135

Japonia · Japoński

| Wersja gry | Wymagane pliki gry | Zakres testów |
| --- | --- | --- |
| 1.00 | Podstawowa wersja gry PCSG00135 | Zweryfikowano pakiet, uruchomienie gry i powrót do launchera |
| 1.02 | Podstawowa wersja gry PCSG00135 i aktualizacja PCSG00135 | Zweryfikowano pakiet, uruchomienie gry i powrót do launchera |

Launcher może wyświetlać menu po angielsku, a gra pozostać w języku japońskim. Zmiana języka interfejsu nie zmienia języka dialogów ani filmów.

[Przygotuj tę kopię gry](Installation.md) · [Zajęte miejsce na dysku](Performance.md#dane-na-dysku-lokalnym) · [Zgłoś wynik testu](Community.md#szablon-zgłoszenia)

## Przełączanie między wydaniami

> [!TIP]
> Przed zmianą wydania [utwórz kopię zapasową aktywnego profilu](Profiles.md#na-komputerze-źródłowym). Nawet jeśli wydania obsługują ten sam język, ich aktualizacji nie można stosować zamiennie.

Przed zmianą wydania utwórz kopię zapasową aktywnego profilu. Wybierz nowy identyfikator gry, zweryfikuj pliki i sprawdź, czy shadery są gotowe. Aby zachować niezależne zapisy gry, użyj osobnych profili. Nie udostępniaj pakietów źródłowych ani kopii zapasowych profili.

[Pierwsze kroki](../README.md#pierwsze-kroki) · [Po co sześć plików wykonywalnych](#jak-czytać-tabelę)

## Jak czytać tabelę

Launcher rozpoznaje region i wersję twojej kopii gry, a następnie automatycznie wybiera odpowiedni, gotowy plik wykonywalny dla systemu <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a>. Nie musisz kompilować kodu gry na swoim komputerze.

**Dlaczego sześć plików wykonywalnych wystarcza do obsługi ośmiu kombinacji?** Każde wydanie w wersji 1.00 ma osobną kompilację. W wersji 1.02 wydanie <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;amerykańskie korzysta z jednego pliku wykonywalnego, a trzy pozostałe ze wspólnego drugiego pliku oraz plików właściwych dla danego regionu. Pakiety obu wersji przeszły weryfikację dla wszystkich czterech identyfikatorów gry. Użyj aktualizacji zgodnej z identyfikatorem swojej gry. Po wymianie karty graficznej lub aktualizacji sterownika sprawdź, czy shadery są gotowe.

[Zobacz przykład wyboru środowiska wykonawczego](TECHNOLOGY.md#co-jest-kompilowane-na-moim-komputerze) · [Wróć do informacji o zgodności](../README.md#zgodność)

---

<sub>[↑ Wróć do pierwszego uruchomienia](README.md#pierwsze-uruchomienie) · [Wszystkie poradniki](README.md) · [Uzyskaj pomoc](../SUPPORT.md#rozwiązania-według-objawów)</sub>
