# Pierwsze uruchomienie poszczególnych wydań

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Setup.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Setup.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Setup.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Setup.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Setup.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Setup.md) **[<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](Setup.md)** [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Setup.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#pierwsze-kroki) › [Wszystkie poradniki](README.md) › [🎮 Pierwsze uruchomienie](README.md#pierwsze-uruchomienie)</sub>

**Wewnętrzna wersja <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.** Nie jest dostępna żadna public game executible. Użyj własnej legalnie zakupionej gry i niezmodyfikowany <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony PUP. Cel 3.74 lub później. Ta wersja akceptuje tylko 3.74. Zachowaj wszystkie pliki PC.

[📦 Metody importu](#metody-importu) · [📋 Lista kontrolna offline](#utwórz-jedną-listę-kontrolną) · [🛟 Pomoc w konfiguracji](../SUPPORT.md#zgłoszenia-dotyczące-konfiguracji)

## Wybierz swoje wydanie gry

Normalna gra działa na 1.00. Praktyka offline wymaga dopasowania aktualizacji 1.02. Dopasuj swój tytuł ID i wybierz komórkę w wersji gry, aby otworzyć swoją listę kontrolną. Wybierz ID dla języków gry i wymagań plików. · [języki gry](Editions.md#znajdź-język-gry)

| Identyfikator gry | Wydanie | Podstawa 1.00 | Aktualizacja 1.02 |
| --- | --- | --- | --- |
| [PCSB00232](Editions.md#pcsb00232) | Rosja i Polska | [🚀 Uruchom](#pcsb00232-100) | [🎮 Misja](#pcsb00232-102) |
| [PCSE00097](Editions.md#pcse00097) | <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Stany Zjednoczone | [🚀 Uruchom](#pcse00097-100) | [🚀 Uruchom](#pcse00097-102) |
| [PCSB00213](Editions.md#pcsb00213) | <picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europa | [🚀 Uruchom](#pcsb00213-100) | [🚀 Uruchom](#pcsb00213-102) |
| [PCSG00135](Editions.md#pcsg00135) | <picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japonia | [🚀 Uruchom](#pcsg00135-100) | [🚀 Uruchom](#pcsg00135-102) |

🚀 **Uruchom** · Gra rozpoczęła się i wróciła do launchera. Zakres misji jest nieznany.<br>
🎮 **Misja** · Tester dotarł do rozgrywki. Nie sprawdzono jeszcze, czy grę można przejść od początku do końca.

<sub>[Przeglądanie zapisów testowych](Compatibility.csv) · [Przeczytaj dowody.](Editions.md#jak-interpretować-wyniki) · [Podziel się wynikiem](Community.md#podziel-się-wynikiem-testu-zgodności)</sub>

## Metody importu

- **Folder** - Wybierz folder gry, który bezpośrednio zawiera sce _ sys. Zachować jego strukturę. Należy przechowywać plaster w oddzielnym katalogu.
- **PKG** - Wybierz pakiet do importu obsługiwanego pliku PKG. Możesz wybrać bazę i dopasowanie aktualizacji w dowolnej kolejności. Launcher instaluje bazę przed aktualizacją. Nie ma potrzeby zawijania PKG w ZIP.
- **Archiwum** - Dla ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z lub <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR ta wersja wykorzystuje <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip w C: / Pliki programu / 7-Zip / 7z.exe. Każde archiwum musi zawierać jedno wydanie, zawierające nie więcej niż 50 000 wpisów i całkowity nieskompresowany rozmiar do 8 GiB. Zaznacz rozpakowany rozmiar plus 256 MiB na napędzie tymczasowym oprócz przestrzeni bibliotecznej. Ekstrakcja zagnieżdżonych archiwów oddzielnie przed importem. Czas ekstrakcji po pięciu minutach. · `C:/Program Files/7-Zip/7z.exe`

Backup Content Manager jest do odzyskiwania. Samodzielny patch nie może zastąpić gry podstawowej. · [Przegląd obsługiwanych układów](Installation.md#2-przygotuj-kopię-na-własny-użytek)

## Utwórz jedną listę kontrolną

Z dostępem do zapisu, otwórz przygotuj listę ustawień i wybierz Uruchom przepływ pracy w domyślnej gałęzi. Wybierz tytuł ID, wersję i format importu. Poniższe listy kontrolne działają również bez dostępu do działań. · [Przygotuj listę kontrolną konfiguracji](https://github.com/VasyanVC/Reclassified/actions/workflows/setup.yml)

**Tylko archiwum** · Opcjonalnie wprowadzić [nieskompresowany rozmiar w bajtach](Installation.md#sprawdzanie-ilości-miejsca-potrzebnego-do-rozpakowania-archiwum). Wprowadź dodatnią liczbę całkowitą z maksymalnie 19 cyframi, bez wiodących zer i bez separatorów. Na przykład, wprowadź `3221225472` dla 3 GiB. Jeśli rozmiar przekracza 8 GiB, lista kontrolna podsumowująca i offline pokazuje ostrzeżenie zamiast szacunkowego miejsca. Zostaw pole puste dla Foldera i PKG. Wartość jest widoczna podczas biegu. Nigdy nie wchodź na ścieżki ani nie wysyłaj plików.

**Zgłaszanie wyników?** Najpierw przeszukajcie. Poniższe linki sugerują tytuł z edycją i wersją. Potwierdzić zarówno w formie i dodać objaw lub sceny testowej. Zachowaj pliki i dzienniki w tajemnicy. Jak to raportować. · [Jak składać sprawozdania](Reports.md)

<details><summary>Pobieranie i weryfikowanie plików offline</summary>

Gdy run powiedzie się, signed- w czytnikach z dostępem do repozytorium może otworzyć Actions → Przygotuj listę ustawień, wybierz uruchomić dla ich tytuł ID, wersja i format, i pobrać ZIP pod artefakty przed wygaśnięciem. Nazwa artefaktu zawiera wszystkie trzy opcje. Nie ma wersji odtwarzalnej.

Wyciągnij ZIP. Otwórz Checklist.md w edytorze tekstu, wyszukaj Settings.csv dla ustawienia i zachowaj Bug-report.txt dla własnych notatek. Sprawdź pliki przed ich edycją. W <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell, z ekstrahowanego katalogu, uruchom następujące polecenie.

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath .\Checklist.md, .\Bug-report.txt, .\Settings.csv
```

Porównaj każdą wartość z tą samą nazwą pliku w podsumowaniu przebiegu. Skrzynka na listy nie ma znaczenia. Miejscowy SHA256SUMS.txt to wygodna kopia. Tylko integralność pliku sprawdzającego dopasowanie. Jeśli wartości różnią się przed edycją, potwierdzić uruchomić i pobrać ponownie. Nigdy nie wysyłaj plików gier, oprogramowania firmowego, dzienników lub archiwów profili do tego przepływu pracy.

</details>

## PCSB00232 1.00

Rosja i Polska · rosyjski, polski

**Wymagane pliki gry** · Podstawowa wersja gry PCSB00232

**Normalna gra** działa na 1.00. Praktyka offline wymaga dopasowania aktualizacji 1.02.

**Materiały potwierdzające** · Gameplay dla tej kombinacji pozostaje niepotwierdzone.

1. W launchera wewnętrznej <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows należy utworzyć lub wybrać lokalny profil i otworzyć konfigurację gry.
2. Importuj własną legalnie zakupioną grę bazową PCSB00232 1.00. [Wybierz metodę importu](#metody-importu).
3. Aby uruchomić wersję 1.00, nie zaznaczaj aktualizacji.
4. Użyj Pobierz lub wybierz niezmodyfikowany oficjalny <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP z <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Jeśli włączysz PUP, launcher instaluje go najpierw. Projekt ma na celu 3.74 lub później, ale ta wersja akceptuje tylko 3.74.
5. Weryfikacja wykrytego PCSB00232 1.00. Wybierz język gry i wybierz opcję Sprawdź i stosuj. Podczas wstępnej konfiguracji, Dalej stosuje również zmiany. Jeśli nic się nie zmieniło, wybierz opcję Sprawdź. Przygotuj Shadery, jeśli jest to uzasadnione i przeglądaj jakiekolwiek kroki poniżej Play.

Znajdź zgłoszenia · [Ta wersja](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00232%22+%221.00%22) · [Wszystkie wersje](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00232%22+sort%3Aupdated-desc) · [Zgłoś błąd](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSB00232+1.00+%E2%80%94+) · [Podziel się wynikiem testu](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSB00232+1.00+%E2%80%94+)

[Szczegóły wydań](Editions.md#pcsb00232) · [Sprawdź plik PUP](Installation.md#4-skonfiguruj-oprogramowanie-systemowe) · [Zmień wersję](#wybierz-swoje-wydanie-gry) · [Zgłoś problem z konfiguracją](../SUPPORT.md#zgłoszenia-dotyczące-konfiguracji)

<details><summary>Skopiuj zgłoszenie błędu dla tej wersji</summary>

```text
[Bug] PCSB00232 1.00 — krótko opisz problem

Kompilacja lub przybliżona data:
Scena lub menu i ostatnia wykonana czynność:
Oczekiwany wynik:
Rzeczywisty wynik:
Częstotliwość występowania problemu lub liczba prób:
Wersja systemu Windows, urządzenie i sterownik (jeśli mają znaczenie):
Wcześniejsza kompilacja, w której wszystko działało poprawnie (jeśli jest znana):

Wystarczy jedno wystąpienie problemu. Nigdy nie powtarzaj czynności, która może zagrozić zapisom gry.
Pomiń nazwy kont, prywatne ścieżki, profile, dzienniki, pliki gry i oprogramowanie układowe.
Sprawdź notatki przed skopiowaniem ich do formularza zgłoszenia.
```

</details>

## PCSB00232 1.02

Rosja i Polska · rosyjski, polski

**Wymagane pliki gry** · Podstawowa wersja gry PCSB00232 i aktualizacja PCSB00232

**Trening offline** wymaga tej aktualizacji 1.02 dla danego wydania.

**Materiały potwierdzające** · Zweryfikowano pakiet, uruchomienie gry i powrót do launchera. Podczas testu dotarto do Operacji 1. Nie sprawdzono całej kampanii.

1. W launchera wewnętrznej <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows należy utworzyć lub wybrać lokalny profil i otworzyć konfigurację gry.
2. Importuj własną legalnie zakupioną grę bazową PCSB00232 1.00. [Wybierz metodę importu](#metody-importu).
3. Dodaj aktualizację PCSB00232 1.02. Nawet jeśli dwie edycje dzielą się wykonywalnym, użyj aktualizacji, która pasuje do Twojego tytułu ID.
4. Użyj Pobierz lub wybierz niezmodyfikowany oficjalny <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP z <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Jeśli włączysz PUP, launcher instaluje go najpierw. Projekt ma na celu 3.74 lub później, ale ta wersja akceptuje tylko 3.74.
5. Weryfikacja wykrytego PCSB00232 1.02. Wybierz język gry i wybierz opcję Sprawdź i stosuj. Podczas wstępnej konfiguracji, Dalej stosuje również zmiany. Jeśli nic się nie zmieniło, wybierz opcję Sprawdź. Przygotuj Shadery, jeśli jest to uzasadnione i przeglądaj jakiekolwiek kroki poniżej Play.

Znajdź zgłoszenia · [Ta wersja](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00232%22+%221.02%22) · [Wszystkie wersje](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00232%22+sort%3Aupdated-desc) · [Zgłoś błąd](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSB00232+1.02+%E2%80%94+) · [Podziel się wynikiem testu](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSB00232+1.02+%E2%80%94+)

[Szczegóły wydań](Editions.md#pcsb00232) · [Sprawdź plik PUP](Installation.md#4-skonfiguruj-oprogramowanie-systemowe) · [Zmień wersję](#wybierz-swoje-wydanie-gry) · [Zgłoś problem z konfiguracją](../SUPPORT.md#zgłoszenia-dotyczące-konfiguracji)

<details><summary>Skopiuj zgłoszenie błędu dla tej wersji</summary>

```text
[Bug] PCSB00232 1.02 — krótko opisz problem

Kompilacja lub przybliżona data:
Scena lub menu i ostatnia wykonana czynność:
Oczekiwany wynik:
Rzeczywisty wynik:
Częstotliwość występowania problemu lub liczba prób:
Wersja systemu Windows, urządzenie i sterownik (jeśli mają znaczenie):
Wcześniejsza kompilacja, w której wszystko działało poprawnie (jeśli jest znana):

Wystarczy jedno wystąpienie problemu. Nigdy nie powtarzaj czynności, która może zagrozić zapisom gry.
Pomiń nazwy kont, prywatne ścieżki, profile, dzienniki, pliki gry i oprogramowanie układowe.
Sprawdź notatki przed skopiowaniem ich do formularza zgłoszenia.
```

</details>

## PCSE00097 1.00

<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Stany Zjednoczone · Angielski

**Wymagane pliki gry** · Podstawowa wersja gry PCSE00097

**Normalna gra** działa na 1.00. Praktyka offline wymaga dopasowania aktualizacji 1.02.

**Materiały potwierdzające** · Gameplay dla tej kombinacji pozostaje niepotwierdzone.

1. W launchera wewnętrznej <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows należy utworzyć lub wybrać lokalny profil i otworzyć konfigurację gry.
2. Importuj własną legalnie zakupioną grę bazową PCSE00097 1.00. [Wybierz metodę importu](#metody-importu).
3. Aby uruchomić wersję 1.00, nie zaznaczaj aktualizacji.
4. Użyj Pobierz lub wybierz niezmodyfikowany oficjalny <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP z <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Jeśli włączysz PUP, launcher instaluje go najpierw. Projekt ma na celu 3.74 lub później, ale ta wersja akceptuje tylko 3.74.
5. Weryfikacja wykrytego PCSE00097 1.00. Wybierz język gry i wybierz opcję Sprawdź i stosuj. Podczas wstępnej konfiguracji, Dalej stosuje również zmiany. Jeśli nic się nie zmieniło, wybierz opcję Sprawdź. Przygotuj Shadery, jeśli jest to uzasadnione i przeglądaj jakiekolwiek kroki poniżej Play.

Znajdź zgłoszenia · [Ta wersja](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSE00097%22+%221.00%22) · [Wszystkie wersje](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSE00097%22+sort%3Aupdated-desc) · [Zgłoś błąd](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSE00097+1.00+%E2%80%94+) · [Podziel się wynikiem testu](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSE00097+1.00+%E2%80%94+)

[Szczegóły wydań](Editions.md#pcse00097) · [Sprawdź plik PUP](Installation.md#4-skonfiguruj-oprogramowanie-systemowe) · [Zmień wersję](#wybierz-swoje-wydanie-gry) · [Zgłoś problem z konfiguracją](../SUPPORT.md#zgłoszenia-dotyczące-konfiguracji)

<details><summary>Skopiuj zgłoszenie błędu dla tej wersji</summary>

```text
[Bug] PCSE00097 1.00 — krótko opisz problem

Kompilacja lub przybliżona data:
Scena lub menu i ostatnia wykonana czynność:
Oczekiwany wynik:
Rzeczywisty wynik:
Częstotliwość występowania problemu lub liczba prób:
Wersja systemu Windows, urządzenie i sterownik (jeśli mają znaczenie):
Wcześniejsza kompilacja, w której wszystko działało poprawnie (jeśli jest znana):

Wystarczy jedno wystąpienie problemu. Nigdy nie powtarzaj czynności, która może zagrozić zapisom gry.
Pomiń nazwy kont, prywatne ścieżki, profile, dzienniki, pliki gry i oprogramowanie układowe.
Sprawdź notatki przed skopiowaniem ich do formularza zgłoszenia.
```

</details>

## PCSE00097 1.02

<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Stany Zjednoczone · Angielski

**Wymagane pliki gry** · Podstawowa wersja gry PCSE00097 i aktualizacja PCSE00097

**Trening offline** wymaga tej aktualizacji 1.02 dla danego wydania.

**Materiały potwierdzające** · Gameplay dla tej kombinacji pozostaje niepotwierdzone.

1. W launchera wewnętrznej <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows należy utworzyć lub wybrać lokalny profil i otworzyć konfigurację gry.
2. Importuj własną legalnie zakupioną grę bazową PCSE00097 1.00. [Wybierz metodę importu](#metody-importu).
3. Dodaj aktualizację PCSE00097 1.02. Użyj aktualizacji <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US dla tej edycji.
4. Użyj Pobierz lub wybierz niezmodyfikowany oficjalny <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP z <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Jeśli włączysz PUP, launcher instaluje go najpierw. Projekt ma na celu 3.74 lub później, ale ta wersja akceptuje tylko 3.74.
5. Weryfikacja wykrytego PCSE00097 1.02. Wybierz język gry i wybierz opcję Sprawdź i stosuj. Podczas wstępnej konfiguracji, Dalej stosuje również zmiany. Jeśli nic się nie zmieniło, wybierz opcję Sprawdź. Przygotuj Shadery, jeśli jest to uzasadnione i przeglądaj jakiekolwiek kroki poniżej Play.

Znajdź zgłoszenia · [Ta wersja](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSE00097%22+%221.02%22) · [Wszystkie wersje](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSE00097%22+sort%3Aupdated-desc) · [Zgłoś błąd](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSE00097+1.02+%E2%80%94+) · [Podziel się wynikiem testu](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSE00097+1.02+%E2%80%94+)

[Szczegóły wydań](Editions.md#pcse00097) · [Sprawdź plik PUP](Installation.md#4-skonfiguruj-oprogramowanie-systemowe) · [Zmień wersję](#wybierz-swoje-wydanie-gry) · [Zgłoś problem z konfiguracją](../SUPPORT.md#zgłoszenia-dotyczące-konfiguracji)

<details><summary>Skopiuj zgłoszenie błędu dla tej wersji</summary>

```text
[Bug] PCSE00097 1.02 — krótko opisz problem

Kompilacja lub przybliżona data:
Scena lub menu i ostatnia wykonana czynność:
Oczekiwany wynik:
Rzeczywisty wynik:
Częstotliwość występowania problemu lub liczba prób:
Wersja systemu Windows, urządzenie i sterownik (jeśli mają znaczenie):
Wcześniejsza kompilacja, w której wszystko działało poprawnie (jeśli jest znana):

Wystarczy jedno wystąpienie problemu. Nigdy nie powtarzaj czynności, która może zagrozić zapisom gry.
Pomiń nazwy kont, prywatne ścieżki, profile, dzienniki, pliki gry i oprogramowanie układowe.
Sprawdź notatki przed skopiowaniem ich do formularza zgłoszenia.
```

</details>

## PCSB00213 1.00

<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europa · angielski, niemiecki, francuski, włoski, hiszpański

**Wymagane pliki gry** · Podstawowa wersja gry PCSB00213

**Normalna gra** działa na 1.00. Praktyka offline wymaga dopasowania aktualizacji 1.02.

**Materiały potwierdzające** · Gameplay dla tej kombinacji pozostaje niepotwierdzone.

1. W launchera wewnętrznej <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows należy utworzyć lub wybrać lokalny profil i otworzyć konfigurację gry.
2. Importuj własną legalnie zakupioną grę bazową PCSB00213 1.00. [Wybierz metodę importu](#metody-importu).
3. Aby uruchomić wersję 1.00, nie zaznaczaj aktualizacji.
4. Użyj Pobierz lub wybierz niezmodyfikowany oficjalny <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP z <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Jeśli włączysz PUP, launcher instaluje go najpierw. Projekt ma na celu 3.74 lub później, ale ta wersja akceptuje tylko 3.74.
5. Weryfikacja wykrytego PCSB00213 1.00. Wybierz język gry i wybierz opcję Sprawdź i stosuj. Podczas wstępnej konfiguracji, Dalej stosuje również zmiany. Jeśli nic się nie zmieniło, wybierz opcję Sprawdź. Przygotuj Shadery, jeśli jest to uzasadnione i przeglądaj jakiekolwiek kroki poniżej Play.

Znajdź zgłoszenia · [Ta wersja](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00213%22+%221.00%22) · [Wszystkie wersje](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00213%22+sort%3Aupdated-desc) · [Zgłoś błąd](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSB00213+1.00+%E2%80%94+) · [Podziel się wynikiem testu](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSB00213+1.00+%E2%80%94+)

[Szczegóły wydań](Editions.md#pcsb00213) · [Sprawdź plik PUP](Installation.md#4-skonfiguruj-oprogramowanie-systemowe) · [Zmień wersję](#wybierz-swoje-wydanie-gry) · [Zgłoś problem z konfiguracją](../SUPPORT.md#zgłoszenia-dotyczące-konfiguracji)

<details><summary>Skopiuj zgłoszenie błędu dla tej wersji</summary>

```text
[Bug] PCSB00213 1.00 — krótko opisz problem

Kompilacja lub przybliżona data:
Scena lub menu i ostatnia wykonana czynność:
Oczekiwany wynik:
Rzeczywisty wynik:
Częstotliwość występowania problemu lub liczba prób:
Wersja systemu Windows, urządzenie i sterownik (jeśli mają znaczenie):
Wcześniejsza kompilacja, w której wszystko działało poprawnie (jeśli jest znana):

Wystarczy jedno wystąpienie problemu. Nigdy nie powtarzaj czynności, która może zagrozić zapisom gry.
Pomiń nazwy kont, prywatne ścieżki, profile, dzienniki, pliki gry i oprogramowanie układowe.
Sprawdź notatki przed skopiowaniem ich do formularza zgłoszenia.
```

</details>

## PCSB00213 1.02

<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europa · angielski, niemiecki, francuski, włoski, hiszpański

**Wymagane pliki gry** · Podstawowa wersja gry PCSB00213 i aktualizacja PCSB00213

**Trening offline** wymaga tej aktualizacji 1.02 dla danego wydania.

**Materiały potwierdzające** · Gameplay dla tej kombinacji pozostaje niepotwierdzone.

1. W launchera wewnętrznej <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows należy utworzyć lub wybrać lokalny profil i otworzyć konfigurację gry.
2. Importuj własną legalnie zakupioną grę bazową PCSB00213 1.00. [Wybierz metodę importu](#metody-importu).
3. Dodaj aktualizację PCSB00213 1.02. Nawet jeśli dwie edycje dzielą się wykonywalnym, użyj aktualizacji, która pasuje do Twojego tytułu ID.
4. Użyj Pobierz lub wybierz niezmodyfikowany oficjalny <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP z <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Jeśli włączysz PUP, launcher instaluje go najpierw. Projekt ma na celu 3.74 lub później, ale ta wersja akceptuje tylko 3.74.
5. Weryfikacja wykrytego PCSB00213 1.02. Wybierz język gry i wybierz opcję Sprawdź i stosuj. Podczas wstępnej konfiguracji, Dalej stosuje również zmiany. Jeśli nic się nie zmieniło, wybierz opcję Sprawdź. Przygotuj Shadery, jeśli jest to uzasadnione i przeglądaj jakiekolwiek kroki poniżej Play.

Znajdź zgłoszenia · [Ta wersja](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00213%22+%221.02%22) · [Wszystkie wersje](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00213%22+sort%3Aupdated-desc) · [Zgłoś błąd](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSB00213+1.02+%E2%80%94+) · [Podziel się wynikiem testu](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSB00213+1.02+%E2%80%94+)

[Szczegóły wydań](Editions.md#pcsb00213) · [Sprawdź plik PUP](Installation.md#4-skonfiguruj-oprogramowanie-systemowe) · [Zmień wersję](#wybierz-swoje-wydanie-gry) · [Zgłoś problem z konfiguracją](../SUPPORT.md#zgłoszenia-dotyczące-konfiguracji)

<details><summary>Skopiuj zgłoszenie błędu dla tej wersji</summary>

```text
[Bug] PCSB00213 1.02 — krótko opisz problem

Kompilacja lub przybliżona data:
Scena lub menu i ostatnia wykonana czynność:
Oczekiwany wynik:
Rzeczywisty wynik:
Częstotliwość występowania problemu lub liczba prób:
Wersja systemu Windows, urządzenie i sterownik (jeśli mają znaczenie):
Wcześniejsza kompilacja, w której wszystko działało poprawnie (jeśli jest znana):

Wystarczy jedno wystąpienie problemu. Nigdy nie powtarzaj czynności, która może zagrozić zapisom gry.
Pomiń nazwy kont, prywatne ścieżki, profile, dzienniki, pliki gry i oprogramowanie układowe.
Sprawdź notatki przed skopiowaniem ich do formularza zgłoszenia.
```

</details>

## PCSG00135 1.00

<picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japonia · Japoński

**Wymagane pliki gry** · Podstawowa wersja gry PCSG00135

**Normalna gra** działa na 1.00. Praktyka offline wymaga dopasowania aktualizacji 1.02.

**Materiały potwierdzające** · Gameplay dla tej kombinacji pozostaje niepotwierdzone.

1. W launchera wewnętrznej <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows należy utworzyć lub wybrać lokalny profil i otworzyć konfigurację gry.
2. Importuj własną legalnie zakupioną grę bazową PCSG00135 1.00. [Wybierz metodę importu](#metody-importu).
3. Aby uruchomić wersję 1.00, nie zaznaczaj aktualizacji.
4. Użyj Pobierz lub wybierz niezmodyfikowany oficjalny <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP z <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Jeśli włączysz PUP, launcher instaluje go najpierw. Projekt ma na celu 3.74 lub później, ale ta wersja akceptuje tylko 3.74.
5. Weryfikacja wykrytego PCSG00135 1.00. Wybierz język gry i wybierz opcję Sprawdź i stosuj. Podczas wstępnej konfiguracji, Dalej stosuje również zmiany. Jeśli nic się nie zmieniło, wybierz opcję Sprawdź. Przygotuj Shadery, jeśli jest to uzasadnione i przeglądaj jakiekolwiek kroki poniżej Play.

Znajdź zgłoszenia · [Ta wersja](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSG00135%22+%221.00%22) · [Wszystkie wersje](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSG00135%22+sort%3Aupdated-desc) · [Zgłoś błąd](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSG00135+1.00+%E2%80%94+) · [Podziel się wynikiem testu](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSG00135+1.00+%E2%80%94+)

[Szczegóły wydań](Editions.md#pcsg00135) · [Sprawdź plik PUP](Installation.md#4-skonfiguruj-oprogramowanie-systemowe) · [Zmień wersję](#wybierz-swoje-wydanie-gry) · [Zgłoś problem z konfiguracją](../SUPPORT.md#zgłoszenia-dotyczące-konfiguracji)

<details><summary>Skopiuj zgłoszenie błędu dla tej wersji</summary>

```text
[Bug] PCSG00135 1.00 — krótko opisz problem

Kompilacja lub przybliżona data:
Scena lub menu i ostatnia wykonana czynność:
Oczekiwany wynik:
Rzeczywisty wynik:
Częstotliwość występowania problemu lub liczba prób:
Wersja systemu Windows, urządzenie i sterownik (jeśli mają znaczenie):
Wcześniejsza kompilacja, w której wszystko działało poprawnie (jeśli jest znana):

Wystarczy jedno wystąpienie problemu. Nigdy nie powtarzaj czynności, która może zagrozić zapisom gry.
Pomiń nazwy kont, prywatne ścieżki, profile, dzienniki, pliki gry i oprogramowanie układowe.
Sprawdź notatki przed skopiowaniem ich do formularza zgłoszenia.
```

</details>

## PCSG00135 1.02

<picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japonia · Japoński

**Wymagane pliki gry** · Podstawowa wersja gry PCSG00135 i aktualizacja PCSG00135

**Trening offline** wymaga tej aktualizacji 1.02 dla danego wydania.

**Materiały potwierdzające** · Gameplay dla tej kombinacji pozostaje niepotwierdzone.

1. W launchera wewnętrznej <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows należy utworzyć lub wybrać lokalny profil i otworzyć konfigurację gry.
2. Importuj własną legalnie zakupioną grę bazową PCSG00135 1.00. [Wybierz metodę importu](#metody-importu).
3. Dodaj aktualizację PCSG00135 1.02. Nawet jeśli dwie edycje dzielą się wykonywalnym, użyj aktualizacji, która pasuje do Twojego tytułu ID.
4. Użyj Pobierz lub wybierz niezmodyfikowany oficjalny <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP z <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Jeśli włączysz PUP, launcher instaluje go najpierw. Projekt ma na celu 3.74 lub później, ale ta wersja akceptuje tylko 3.74.
5. Weryfikacja wykrytego PCSG00135 1.02. Wybierz język gry i wybierz opcję Sprawdź i stosuj. Podczas wstępnej konfiguracji, Dalej stosuje również zmiany. Jeśli nic się nie zmieniło, wybierz opcję Sprawdź. Przygotuj Shadery, jeśli jest to uzasadnione i przeglądaj jakiekolwiek kroki poniżej Play.

Znajdź zgłoszenia · [Ta wersja](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSG00135%22+%221.02%22) · [Wszystkie wersje](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSG00135%22+sort%3Aupdated-desc) · [Zgłoś błąd](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSG00135+1.02+%E2%80%94+) · [Podziel się wynikiem testu](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSG00135+1.02+%E2%80%94+)

[Szczegóły wydań](Editions.md#pcsg00135) · [Sprawdź plik PUP](Installation.md#4-skonfiguruj-oprogramowanie-systemowe) · [Zmień wersję](#wybierz-swoje-wydanie-gry) · [Zgłoś problem z konfiguracją](../SUPPORT.md#zgłoszenia-dotyczące-konfiguracji)

<details><summary>Skopiuj zgłoszenie błędu dla tej wersji</summary>

```text
[Bug] PCSG00135 1.02 — krótko opisz problem

Kompilacja lub przybliżona data:
Scena lub menu i ostatnia wykonana czynność:
Oczekiwany wynik:
Rzeczywisty wynik:
Częstotliwość występowania problemu lub liczba prób:
Wersja systemu Windows, urządzenie i sterownik (jeśli mają znaczenie):
Wcześniejsza kompilacja, w której wszystko działało poprawnie (jeśli jest znana):

Wystarczy jedno wystąpienie problemu. Nigdy nie powtarzaj czynności, która może zagrozić zapisom gry.
Pomiń nazwy kont, prywatne ścieżki, profile, dzienniki, pliki gry i oprogramowanie układowe.
Sprawdź notatki przed skopiowaniem ich do formularza zgłoszenia.
```

</details>

<sub>[↑ Wróć do wydań](#wybierz-swoje-wydanie-gry) · [Wszystkie poradniki](README.md) · [Uzyskaj pomoc](../SUPPORT.md#rozwiązania-według-objawów)</sub>
