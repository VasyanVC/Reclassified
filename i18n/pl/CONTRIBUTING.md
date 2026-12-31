# Współtworzenie Reclassified

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Wybierz język</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../ru/CONTRIBUTING.md"><img src="../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../CONTRIBUTING.md"><img src="../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../de/CONTRIBUTING.md"><img src="../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../fr/CONTRIBUTING.md"><img src="../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../es/CONTRIBUTING.md"><img src="../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../it/CONTRIBUTING.md"><img src="../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="CONTRIBUTING.md"><img src="../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../ja/CONTRIBUTING.md"><img src="../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="README.md#pierwsze-kroki"><picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="docs/README.md">🧭&nbsp;Wszystkie poradniki</a> › <a href="docs/README.md#materiały-o-projekcie">🛠️ Współpraca</a></sub></p>

**Wersja 0.0.2 jest w przygotowaniu. Najnowsza dostępna wersja dla Windows x64 to 0.0.1.**<br>
🛠️ [Kod źródłowy i kompilacja](../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

## 0.0.2 · RecompLauncher · Pliki i etapy kompilacji

W testach lokalnych z parametrami SDK sprawdzono wybór wszystkich czterech regionów, obsługę błędnych danych, rozdzielenie profili i uruchomienie PCSB00232 z aktualizacją 1.02. Nie sprawdzono instalacji z katalogu.

Opisz zmianę, wersję, kroki potrzebne do odtworzenia problemu oraz wyniki testów. Nie dołączaj wygenerowanych plików, profili, danych logowania ani plików gry.

W folderze src znajduje się kod programu uruchamiającego, rekompilatora i środowiska wykonawczego. Pełna kompilacja wymaga dodatkowych zależności i plików lokalnych. Repozytorium nie zawiera gry, oprogramowania systemowego ani kluczy.

Do zbudowania wersji testowej 0.0.2 potrzebne jest także oryginalne archiwum ZIP wersji 0.0.1 dla Windows. Zawiera ono zasoby i skompilowane pliki wykonywalne.

W programie [RecompLauncher](https://recomplauncher.com/sdk) otwórz **Easy Setup** dla Reclassified 0.0.2 i wybierz folder podstawowej wersji gry. Opcjonalnie wskaż oddzielny folder aktualizacji 1.02 dla tego samego regionu oraz oficjalne oprogramowanie systemu PS Vita 3.74 w postaci oryginalnego pliku PUP lub zweryfikowanego folderu systemowego.

Poczekaj na potwierdzenie importu. RecompLauncher importuje wybrane pliki jednorazowo podczas przygotowania. Wybierz **Play**, aby otworzyć Reclassified. Jeśli pominięto oprogramowanie systemowe, dodaj je w Reclassified. Przygotuj shadery i uruchom grę.

Możesz otworzyć Reclassified.exe bezpośrednio bez instalowania programu RecompLauncher. Po uruchomieniu bezpośrednim lub wybraniu **Skip Easy Setup** zaimportuj pliki ręcznie w ustawieniach instalacji gry. W Reclassified nie trzeba wskazywać folderu instalacyjnego programu RecompLauncher.

Po potwierdzeniu importu gra jest zapisana w bibliotece. Do grania nie potrzebujesz już oryginalnej kopii. Możesz usunąć pliki źródłowe lub obraz gry spoza folderu instalacyjnego. Zachowaj kopię zapasową na wypadek ponownej instalacji.

Zachowaj całą instalację Reclassified wraz z danymi. Przy uruchomieniu bezpośrednim dane trafiają do folderu `Data`, a przez [RecompLauncher](https://recomplauncher.com/sdk) do folderu `recompdata`. Profile nie są automatycznie przenoszone między tymi folderami.

**Tylko dla programistów testujących lokalną wersję.** W programie RecompLauncher włącz Developer tools w sekcji Settings → Developers. Za pomocą Add a build wskaż folder wynikowy zawierający Reclassified.exe i recomplauncher.json.

Obecność w katalogu [RecompLauncher](https://recomplauncher.com/sdk) nie została jeszcze potwierdzona.

Autorski kod Reclassified i narzędzia automatyzujące pracę nad dokumentacją są udostępniane na licencji [GPL-3.0-only](../../LICENSE). Składniki innych autorów zachowują własne licencje. Nie są przyznawane prawa do gry, oprogramowania systemowego, ilustracji ani znaków towarowych.

📄 [recomplauncher.json](../../src/recomplauncher.json) · [src/NOTICE.txt](../../src/NOTICE.txt)

<details>
<summary><picture><img src="../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Powiązane tematy w launcherze</strong></summary>

Otwórz informacje w launcherze i wybierz sekcję lub skorzystaj z poniższych linków, by przeczytać te same tematy tutaj.

- 🚀 **<a href="../../docs/guide/pl.md#01-przegląd-i-pierwsze-kroki">01 Przegląd i pierwsze kroki</a>** — <a href="../../docs/guide/pl.md#diagnozowanie-i-zgłaszanie-błędów">Diagnozowanie i zgłaszanie błędów</a>
- ⚖️ **<a href="../../docs/guide/pl.md#09-prawa-i-warunki">09 Prawa i warunki</a>** — <a href="../../docs/guide/pl.md#dobrowolne-wsparcie">Dobrowolne wsparcie</a> · <a href="../../docs/guide/pl.md#zgłoszenia-filmy-i-dodatki">Zgłoszenia, filmy i dodatki</a>

</details>

[Przegląd](README.md) · [Historia testów](CHANGELOG.md)

## Jak pomóc

📝 [Uwagi do dokumentacji](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml) · 🔒 [Zasady bezpieczeństwa](SECURITY.md) · 🗺️ [Plan rozwoju](docs/ROADMAP.md)

Jeśli brakuje wyjaśnienia, wpis o zgodności zawiera błąd lub link nie działa, wybierz „Issues → New issue”. Pisz po angielsku. Najpierw przeszukaj istniejące zgłoszenia.

> [!CAUTION]
> 🔒 Jeśli wykryjesz lukę w zabezpieczeniach, najpierw poproś autora o prywatny kanał kontaktu. Nie ujawniaj poufnych szczegółów w publicznych zgłoszeniach ani dyskusjach. [Bezpieczeństwo płatności](SECURITY.md#bezpieczeństwo-płatności)

Podaj link do odpowiedniej sekcji, wyjaśnij problem i zaproponuj poprawkę. Przy pytaniach o zgodność podaj tylko identyfikator gry i wersję. Nie przesyłaj plików gry, kluczy, oprogramowania systemowego, profili, zrzutów ekranu z danymi osobowymi ani logów bez usunięcia poufnych informacji.

W pull requeście dotyczącym dokumentacji używaj linków względnych, zadbaj o zgodność podsumowania z planem rozwoju i sprawdź README na telefonie oraz komputerze. Oddziel wyniki testów od planów obsługi kolejnych funkcji i platform.

## Jak potwierdzić błąd bez pisania kodu

**Wersja przenośna 0.0.1 · 31 grudnia 2026 r.** · Porównaj pierwsze uruchomienie w nowym folderze z kolejnym uruchomieniem na tym samym profilu. Po przeniesieniu folderu sprawdź, czy zachowały się język, awatar i postępy w grze.

📦 [Instalacja](docs/Installation.md) · 🛟 [Pomoc przy uruchamianiu](SUPPORT.md)

Zacznij od [nierozwiązanych błędów](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug). Jeśli masz uprawnienia do korzystania z danej wersji, sprawdź w pierwotnym zgłoszeniu dokładne wydanie, wersję i scenę. Pomiń każdy krok, który grozi utratą danych. W tym samym wątku podaj jeden z poniższych wyników.

| Wynik | Co dodać |
| --- | --- |
| Problem wystąpił | Numer kompilacji, identyfikator gry, wersja gry, liczba prób i pierwsza widoczna różnica |
| Problem nie wystąpił | Te same informacje oraz ewentualne różnice w ustawieniach lub sprzęcie |
| Nie można przetestować | Opisz przeszkodę tylko wtedy, gdy pomoże to doprecyzować zgłoszenie |

Jedna nieudana próba odtworzenia błędu nie potwierdza jego usunięcia. W pull requeście dotyczącym zmian w dokumentacji lub przyszłej poprawki podaj numer zgłoszenia. [Poradnik zgłaszania problemów](docs/Reports.md).

## Ocena i klasyfikacja zgłoszeń i propozycji

Oznaczaj nieoczekiwane zachowanie etykietą „bug”, nowe możliwości etykietą „enhancement”, a poradniki etykietą „documentation”. Przejrzyj [wszystkie zgłoszenia](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue) przed połączeniem duplikatów. Duża liczba komentarzy nie oznacza, że propozycja trafiła do planu prac. Po wprowadzeniu poprawki zapisz w [historii testów](CHANGELOG.md) numer kompilacji i warunki testu.

Podczas generowania informacji o wydaniu <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub grupuje scalone pull requesty według ich własnych etykiet. Zastosuj odpowiednią etykietę zarówno do pull requestu, jak i do zgłoszenia. Jeśli zmiana dotyczy kilku kategorii, wybierz tę, która najlepiej opisuje jej główny wpływ na użytkownika. Oddzielaj wyniki testów wewnętrznych od informacji o publicznych wydaniach.

## Przygotowanie filtrów zgłoszeń

<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub przypisuje tylko istniejące etykiety. Opiekun repozytorium może na domyślnej gałęzi wybrać „Actions → Prepare issue labels → Run workflow” i pozostawić zaznaczoną opcję „Preview”. Podsumowanie zawiera listę istniejących i brakujących etykiet. Tryb „Preview” ma wyłącznie dostęp do odczytu.

Aby dodać brakujące etykiety, uruchom zadanie ponownie ręcznie i wybierz „Create missing”. Ten tryb wymaga uprawnień do zapisu zgłoszeń. Nie zmienia nazw ani kolorów istniejących etykiet, nie usuwa ich i nie modyfikuje wcześniejszych zgłoszeń. Jeśli zadanie zostanie przerwane, przed kolejną próbą ponownie wyświetl podgląd. Wysłanie zgłoszenia przez gracza nie uruchamia żadnego zadania.

Jeżeli nie masz dostępu do Actions, utwórz brakujące etykiety ręcznie na podstawie [listy etykiet](../../.github/labels.py). Bez nich gracze wciąż mogą przeszukiwać [zgłoszenia według tytułu lub objawu](docs/Reports.md#znajdź-istniejące-zgłoszenie).

## Sprawdź zmiany w dokumentacji

| Co otworzyć w serwisie <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub | Co sprawdzić |
| --- | --- |
| 📝 **Files changed** | Sprawdź treść i zakres zmian. W przypadku wygenerowanej listy kontrolnej sprawdź zarówno [generator](../../.github/setup_cards.py), jak i wynik jego pracy. |
| 👁️ **Podgląd pliku Markdown** | Otwórz plik w gałęzi z proponowanymi zmianami. Rozwiń każdą zmienioną sekcję i sprawdź, czy tabele, listy i bloki kodu kończą się we właściwych miejscach. |
| 🔗 **Nawigacja po poradnikach** | Zacznij od strony „[Wszystkie poradniki](docs/README.md)”, przejdź pod zmieniony link i wróć przez link u góry strony. W formularzu zgłoszenia sprawdź link do poradnika i dokładne nazwy opcji. |
| 🌐 **Tłumaczenia launchera** | Znajdź odpowiedni [temat w sekcji „Informacje”](docs/Information.md#sekcje) na podstawie jego kategorii i przeznaczenia. Porównaj wymagania, ostrzeżenia, numery wersji i kolejność kroków we wszystkich ośmiu językach. Zaktualizuj wszystkie osiem poradników, używając nazw widocznych w menu danego języka. |

Jeżeli poprawka zależy od widoku, podaj sprawdzoną stronę, sekcję i szerokość ekranu. Nie dołączaj prywatnych zrzutów ekranu.

Otwórz kartę „Checks” w pull requeście i sprawdź wynik zadania „Documentation checks”. Zadanie sprawdza ścieżki względne, nagłówki i cele odsyłaczy do informacji licencyjnych o składnikach. Weryfikuje też podane wymagania dotyczące oprogramowania systemowego, linki do formularzy zgłoszeń i wszystkie 24 zestawy do konfiguracji offline wraz z wykazami sum <picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. Opiekunowie repozytorium mogą je również uruchomić z poziomu Actions na domyślnej gałęzi. Pomyślny wynik nie potwierdza działania gry ani zewnętrznych witryn i nie rozstrzyga kwestii licencyjnych.

## Aktualizowanie tabel z funkcją wyszukiwania

W pliku [Compatibility.csv](docs/Compatibility.csv) zachowaj kolejność wydań z README. Wersję podstawową każdego wydania umieść jako pierwszą. Przy każdej zmianie wyników zaktualizuj też [poradnik dotyczący wydań](docs/Editions.md). Wypełniaj niezależnie kolumny „Pakiet”, „Test launchera” i „Potwierdzony etap rozgrywki”. Odnotuj uruchomienie dopiero po sprawdzeniu wybranego pliku wykonywalnego, sesji gry i powrotu do tego samego profilu. Misję wpisz dopiero po zaobserwowaniu rozgrywki. Zadanie sprawdzające dokumentację porównuje osiem wierszy z poradnikami i weryfikuje sześć grup środowisk wykonawczych.

W pliku [Settings.csv](docs/Settings.csv) przeznacz jeden wiersz na każde zadanie. Podaj słowa, których gracz może szukać, nazwę menu i jedną konkretną czynność. Pola zawierające przecinki ujmij w cudzysłów. Weryfikacja odrzuca zduplikowane klucze, niepełne wiersze i pola zaczynające się od znaków rozpoczynających formułę arkusza kalkulacyjnego. Przed zmianą opisu sprawdź dane ustawienie w launcherze.

## Zadbaj o spójność instrukcji konfiguracji

[Osiem list kontrolnych](docs/Setup.md) powstaje na podstawie tabeli zgodności i [generatora list kontrolnych](../../.github/setup_cards.py). Po sprawdzeniu zmian w danych źródłowych wykonaj poniższe polecenie w katalogu głównym repozytorium i dołącz zaktualizowany poradnik do tego samego pull requestu.

```sh
python3 -I .github/setup_cards.py --write
python3 -I .github/setup_cards.py --check
```

Zadanie sprawdzające dokumentację odrzuca nieaktualny poradnik. [Ręcznie uruchamiane zadanie](../../.github/workflows/setup.yml) przyjmuje identyfikator gry, wersję i format importu. W przypadku archiwum możesz podać rozmiar po rozpakowaniu w bajtach. Wtedy podsumowanie i lista kontrolna zawierają też [szacunkowe zapotrzebowanie na miejsce na pliki tymczasowe](docs/Installation.md#sprawdzanie-ilości-miejsca-potrzebnego-do-rozpakowania-archiwum). Limit 8 GiB i rezerwa 256 MiB muszą odpowiadać ustawieniom importera. Artefakt zawiera dokładnie cztery pliki. Zadanie ustawia wnioskowany okres przechowywania na siedem dni. Sumy <picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 dotyczą niezmienionych plików w archiwum ZIP. Żadne z tych zadań nie wymaga gry, oprogramowania systemowego ani profilu użytkownika.

## Formularze dyskusji

[Poradnik dla społeczności](docs/Community.md) zawiera linki do trzech kategorii <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Discussions. Aby uruchomić formularze, włącz Discussions, wybierz dla „Q&A” format pytań i odpowiedzi, a dla „Ideas” i „Show and tell” format otwartej dyskusji. Identyfikatory kategorii w adresach URL muszą odpowiadać nazwom plików szablonów na domyślnej gałęzi. Szablony nie tworzą kategorii.

Po zmianie nazwy repozytorium lub identyfikatorów kategorii w adresach zaktualizuj jednocześnie linki i ekran wyboru zgłoszenia. Test dokumentacji sprawdza lokalne cele linków. Po publikacji sprawdź działanie formularzy w serwisie <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub.

## Społeczność

[Formaty zgłoszeń](docs/Community.md) · [Metodyka testów wydajności](docs/Performance.md)

Najpierw poszukaj podobnych zgłoszeń w <a href="https://github.com/VasyanVC/Reclassified/issues"><picture><img src="../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Issues</a>. Podaj wersje programu i gry, identyfikator tytułu, kroki pozwalające odtworzyć problem oraz oczekiwany i rzeczywisty wynik. Nie dołączaj zapisów gry, danych osobowych, kluczy ani plików gry.

### Wsparcie w serwisie Boosty

Wsparcie jest dobrowolne. [Subskrypcje](https://boosty.to/vasyanvc) i [jednorazowe wpłaty](https://boosty.to/vasyanvc/donate) nie wpływają na dostęp do funkcji, aktualizacji ani kompilacji. Lista jest publiczna. Wybierz pseudonim, który chcesz udostępnić. Nie publikuj potwierdzeń wpłat ani danych płatniczych. Aktualne ceny znajdziesz na <picture><img src="../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty.

🔐 **Kto aktualizuje listę** · Każdy może wyświetlić i pobrać listę. Tylko właściciel konta twórcy może zmienić oryginał. [<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Oficjalna lista · GitHub Gist](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae)

[Tablica podziękowań](docs/Projects.md#tablica-podziękowań) · [<picture><img src="../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Subskrypcja miesięczna ↗](https://boosty.to/vasyanvc) · [₽ Jednorazowa wpłata ↗](https://boosty.to/vasyanvc/donate) · [Bezpieczeństwo płatności](SECURITY.md#bezpieczeństwo-płatności)

## Źródła i pomoc AI

Wskaż autorów wykorzystanych materiałów oraz podaj linki do źródeł i warunków użycia. Jeśli korzystasz z pomocy AI, podaj nazwę narzędzia, wymień pliki, których dotyczyła pomoc, i opisz, co udało Ci się samodzielnie sprawdzić. Wymień też pominięte testy. Nie dołączaj prywatnych poleceń, danych logowania ani danych gry. Zobacz [zasady współpracy](docs/AI.md#jak-wspierać-projekt-z-pomocą-ai).
