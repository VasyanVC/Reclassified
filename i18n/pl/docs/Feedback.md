# Błędy i ulepszenia

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Feedback.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Feedback.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Feedback.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Feedback.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Feedback.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Feedback.md) **[<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](Feedback.md)** [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Feedback.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#pierwsze-kroki) › [Wszystkie poradniki](README.md) › [🛟 Rozwiązywanie problemów](README.md#rozwiązywanie-problemów)</sub>

Zgłoś pluskwę. · [Zgłoś błąd](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) · [Sprawdź nierozwiązane błędy](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug) · [Znajdź formularz specjalistyczny](../SUPPORT.md#wybierz-formularz-zgłoszenia)

Coś może lepiej działać? Sugeruje poprawę · [Zaproponuj ulepszenie](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) · [Otwarte propozycje](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement) · [Najczęściej omawiane propozycje](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement+sort%3Acomments-desc)

## Znane ograniczenia i obszary wymagające testów

[Kompatybilność oprogramowania systemowego](Installation.md#4-skonfiguruj-oprogramowanie-systemowe) · Użyj niezmodyfikowanego oficjalnego <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony PUP. Celem jest 3.74 lub później. Ta wersja akceptuje tylko 3.74.

Tabela ta obejmuje obecne ograniczenia, planowane funkcje oraz luki w testach. Historia testów wyróżnia 15 grudnia wyniki rozgrywki z 29 grudnia kontroli launchera. Niektóre wpisy nie mają odpowiedniego wydania. Zobacz nadajnik dla raportów. · [historia testu](../CHANGELOG.md#wyniki-testów) · [system śledzenia zgłoszeń](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue)

| Obszar | Co jest znane | Co by pomogło? |
| --- | --- | --- |
| 🖥️ Dostępność platformy | Tylko <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 jest w testach wewnętrznych. Planowane porty nie mają daty wydania. <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U jest niepewna. · [Planowane wersje na inne platformy](ROADMAP.md#kolejność-prac-nad-wersjami-na-poszczególne-platformy) | Dla sugestii platformy, opisać swój przypadek użycia. · [opis przypadku użycia](#zaproponuj-ulepszenie) |
| 📊 Wskaźnik ramki | Zintegrowany <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon opuścił 60 FPS cel w misji 7 retest i misji 1 test oświetlenia. · [Misja 7 ponownie przetestować](Performance.md#powtarzalność-wyników-w-misji-7) · [Test oświetlenia w misji 1](Performance.md#test-oświetlenia-w-misji-1) | Wpisz GPU, źródło zasilania, skalę renderowania i scenę w porównaniu. · [porównanie](Comparison.md) |
| Języki gry | Twoja edycja określa, które języki i filmy są dostępne. Wybrany język gry wpływa również na dialog. Język launchera steruje własnym interfejsem, powiadomieniami o trofeach i poleceniem skip. | Sprawdź swój tytuł ID. [Zgłoś nieprawidłowy tekst](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml), jeśli wspierany wybór wyświetla niewłaściwy język. · [Sprawdź identyfikator gry](Editions.md) |
| Skrót nakładki | Przełącznik akceptuje klawisz klawiatury lub przycisk kontrolera. Przyciski myszy i osie przycisków nie mogą go przełączać. | Zgłoś powiązanie, które nie spełnia lub żąda innego typu wejścia. · [Zgłoś niedziałające przypisanie](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) · [żądania innego typu wejścia](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) |
| Statystyki | Brak znacznika czasu lub starego zapisu bez zapisanego licznika może pozostawić pustą wartość. | Przeglądaj brakujące statystyki. Jeśli wcześniej rejestrowana wartość znika, zachowaj oryginalny zapis. · [Przegląd brakujących statystyk](PLAYER.md#dlaczego-brakuje-niektórych-statystyk) |
| Kampania | Wszystkie osiem kombinacji przeszło kontrolę startu i powrotu. Oddzielny rekord gry obejmuje Operację 1 na PCSB00232 1.02. · [testy uruchamiania gry i powrotu do launchera](Editions.md#testy-uruchamiania-gry) | [Podziel się wynikiem testu](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml) z edycją, misją i ostatnim osiągniętym punktem kontrolnym. |
| Tryb wieloosobowy | Dwie możliwe fazy startowe. | Zobacz mapę drogową. Obecna wersja wspiera grę lokalną. · [plan rozwoju](ROADMAP.md#tryb-wieloosobowy) |
| Sterowniki fizyczne | Wykrycie <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense zostało zweryfikowane. Testy wejściowe oprogramowania nie zapewniają wsparcia drgań lub ruchu na urządzeniu fizycznym. | [Opisz urządzenie](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml), połączenie i działanie, które powinno generować informacje zwrotne. |
| Trening offline | Siedem z ośmiu zbadanych efektów miało obserwacje podtrzymujące. | Zapis miejsca i zaobserwowany wynik w sprawozdaniu z badań. · [raport z testu](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml) |
| Wydajność | Opublikowane wyniki laptopa wykorzystują 16 GB RAM. Nie rejestruje się równoważnych 8 GB pomiarów. | Porównaj dwie trasy z tą samą trasą, kierowcą, skalą i kapslem. · [Porównaj wyniki dwóch prób](Comparison.md) |

### Dwie rzeczy, na które warto zwrócić uwagę

Każdy wystąpił raz podczas badań wewnętrznych i nie powtarzał się w kolejnych kontrolach. Możesz zgłosić jeden nawet jeśli nie możesz go odtworzyć.

| Co zauważyłeś? | Co należy uwzględnić |
| --- | --- |
| Kontur ostrości znika po naciśnięciu Tab w konfiguracji gry → Baza danych. · [Przygotowanie gry → Baza danych](Profiles.md#znajdź-pliki-w-bazie-danych) | Niemiecki test osiągnął zamierzoną edycję, ale przeglądarka nie wskazała ostrości klawiatury. [Zgłoś ostatni widoczny przycisk](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml), język interfejsu, skalę wyświetlania i czy po prostu zmieniono rozmiar okna lub podmieniono aplikacje. |
| Menu pozycji muzycznej skacze lub stragany podczas muted. · [muzyka menu](PLAYER.md#muzyka-w-menu) | Jeden sprawdzian czasowy wypadł poza tolerancję 160 ms przed jakimkolwiek wejściem dotykowym. Nie mogliśmy powiedzieć dlaczego. [Zgłoś wyświetlane czasy](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml), czy okno było widoczne i czy tor właśnie się zapętlił. |

## Najnowsze ulepszenia do sprawdzenia

Już śledzenie konkretnego problemu? [Porównaj wynik z pierwotnym raportem](Reports.md#sprawdź-zgłoszoną-poprawkę).

| Zmiany wewnętrzne | Jak to sprawdzić | Jeśli się różni |
| --- | --- | --- |
| Wskazówki wejściowe następują po nowym wiązaniu nakładki | Przypisz inny klucz w nakładce. Ponownie otwórz launcher i sprawdź ten sam profil. | [Zgłoszenie dotyczące sterowania](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) |
| Nowe profile zaczynają się przy pełnej głośności master | Z odtwarzaczem muted, sprawdź suwak na świeżym profilu. Przełącz z powrotem i zweryfikuj zapisaną wartość na swoim oryginalnym profilu. | [Zgłoszenie dotyczące dźwięku](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| [Odtwarzacz menu](PLAYER.md#muzyka-w-menu) zachowuje czas podczas muted | Uruchomić tor, wyciszyć go na 20 sekund, a następnie sprawdzić pozycję przed i po unmutacji. Ścieżka pęka, więc użyj punktu blisko początku. | [Zgłoś problem z odtwarzaniem](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| Szukanie dotyku w odtwarzaczu menu · [odtwarzacz menu](PLAYER.md#muzyka-w-menu) | Zatrzymaj tor. Przeciągnij formę fali jednym palcem i trzymaj ją nieruchomo. Dotknij innego punktu drugim palcem. Podgląd powinien pozostać pod pierwszym palcem. Jeśli gest zostanie odwołany, poprzednia pozycja powinna zostać przywrócona. | [Zgłoś wyświetlane urządzenie, rozmiar okna i czas](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| Launcher uwalnia procesy przeglądarki podczas gry | Porównaj widoczną launcher z bieżącą sesją. Policz grę i launcher oddzielnie. | [Zakres procesu i pomiary](Performance.md#pomiary-wydajności-launchera) |
| Wybór archiwum gry | Wybierz jedną obsługiwaną edycję w folderze ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z lub <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Sprawdź wykryty tytuł ID i wersję przed zastosowaniem czegokolwiek. Anuluj i weryfikuj, czy zainstalowana gra się nie zmieniła. | [Wymagania dotyczące archiwów](Installation.md#3-importuj-grę) · [Zgłoszenie dotyczące konfiguracji](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| Profil może wznowić konfigurację po ponownym uruchomieniu | Na nowym profilu testowym, wykonać jeden krok, zamknąć launcher i ponownie otworzyć. Czarodziej powinien powrócić do ostatniego zapisanego kroku. Jeśli wybranie pliku nie powiodło się, sprawdź, czy asystent utrzymuje ten krok otwarty. | [Odzyskiwanie profilu](Profiles.md#wznów-konfigurację-profilu) |
| Nazwy po zmianie języka | Na profilu testowym, nazwa ustawionego koloru wyświetlacza. Zmieniaj języki. Etykieta menu powinna się zmieniać, podczas gdy ustawiona nazwa pozostaje taka sama. Sprawdź też listę profilu i bazę danych. · [lista profilu](Profiles.md#wznów-konfigurację-profilu) · [Baza danych](Profiles.md#znajdź-pliki-w-bazie-danych) · `Display` | [Błąd interfejsu lub profilu](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) |
| Cofnij wstępnie ustawioną zmianę | Zapisz preset w profilu testowym. Zmień odcień, zmień nazwę i wybierz Cofnij. Poprzednia nazwa powinna powrócić z nowym odcieniem. Wybierz Anuluj po wyjściu. Ponownie otwórz ekran w tym samym profilu i sprawdź, czy oryginalna zapisana odcień powróciła. | [Gotowe zestawy ustawień kolorów](PLAYER.md#gotowe-zestawy-ustawień-kolorów) · [Zgłoś problem](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) |
| Zmiana języka po powrocie do ekranu domowego | Zostaw Grafikę i natychmiast przełącz języki w menu profilu. Menu i ten sam profil powinny używać tego języka po ponownym uruchomieniu. | [Zgłoś problem z językiem](#zgłoś-problem-z-językiem-gry) |
| Znalezienie licencji w małym oknie | W informacji, szukaj `zlib`, a następnie `vgmstream`. Sprawdź, czy wybrany nagłówek pozostaje poniżej paska wyszukiwania. Wyczyść zapytanie i sprawdź, czy wcześniej otwarte tematy są nadal otwarte. | [Wyszukiwarka przewodników i skróty](PLAYER.md#wyszukiwanie-w-poradniku-launchera) |
| Powrót do pola opóźniania dźwięku | Na profilu testowym wpisz nowe opóźnienie audio w Sound. Podczas gdy kursor jest nadal w polu, spróbuj zamknąć launcher. Naciśnij przycisk Esc na zapisach. Powinieneś być w stanie edytować tę samą wartość nie klikając ponownie w pole. Zamknij launcher i wybierz Anuluj przy następnym wywołaniu. Wznawiaj i sprawdź oryginalne opóźnienie i głośność. | [Zapis, anulowanie i reset](PLAYER.md#zapis-anulowanie-i-reset) |
| Powrót podczas ustawiania | Podczas tworzenia profilu, naciśnij Esc jako konfiguracja gry otwiera. Jeśli wylądujesz ponownie na Interface (HUD), wybierz opcję Next again. Gdy konfiguracja gry jest otwarta, sprawdź, czy Back i Next są widoczne, a Back zwraca Cię do HUD. | [Wznów konfigurację](Profiles.md#wznów-konfigurację-profilu) |
| Potwierdzony język gry pozostaje z profilu | W konfiguracji gry wybierz podświetlony język i zastosuj go. Uruchom launcher z drugą wersją dostępną. Zapisane wydanie powinno pozostać zaznaczone. · [zapisana edycja](Installation.md#5-sprawdź-pliki-i-rozpocznij-grę) | [Zgłoszenie dotyczące konfiguracji](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| Preset HUD przetrwa restart | Na profilu testowym, zapisać nazwany układ, zaznaczyć ulubiony i przenieść pływający panel. Ponownie otworzyć launcher i sprawdzić wszystkie trzy w tym samym profilu. | [Sprawdź zapisany układ](PLAYER.md#edytor-hud-ulubione-i-ustawienia-wstępne) |
| Kontrola plików i przygotowanie shaderów są oddzielne | Z gry i oprogramowania systemowego gotowe i shaders nadal oczekujących, sprawdź wiadomość w konfiguracji gry. Powinno to wskazywać na cieniutką kompilację. Odblokowywanie odblokowywania po zakończeniu przygotowania. | [Sprawdź gotowość do uruchomienia](Installation.md#5-sprawdź-pliki-i-rozpocznij-grę) |
| Nawigacja bazy danych pozostaje widoczna w krótkim oknie | W konfiguracji gry → Baza danych, naciśnij Tab, aby skupić ostatni link sekcji. Zawęzić okno i przejść przez foldery. Wybrany link powinien pozostać w widoku, a nagłówek nigdy nie powinien obejmować skupionego wiersza. | [Nawigacja bazy danych](Profiles.md#znajdź-pliki-w-bazie-danych) |
| Kontroler otwiera wybrany element menu | Na ekranie domowym, ustawia ostrość Ustawienia z podmenu zamknięte i unoszą się nad profilem bez klikania. Naciśnij w dół, aby wybrać Trofea. Potwierdź za pomocą kontrolera, a potem wróć. Nadal należy wybierać trofea. | [Menu domowe i sterowniki](PLAYER.md) |
| Rada wspierająca odzyskuje siły po przerwie. | Z deską otwartą, ponownie połączyć. Jeśli ostatnia ważna lista była pusta, pierwsze dostępne nazwy powinny pojawić się bez ponownego otwierania planszy. Lista buforowana może pozostać widoczna w czasie nieobecności. | [Rozwiązywanie problemów planszowych](../SUPPORT.md#tablica-wspierających) |
| Zmiany urządzenia dotrzeć do strony Dźwięk | Podłącz zestaw słuchawkowy, gdy inna strona jest otwarta. Wróć do Dźwięku i sprawdź listę wyjściową. | [Zgłoś problem z dźwiękiem](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| Kontroler ponownie łączy się podczas badania | W Controls, spróbuj raz Test wibracji. Jeśli połączenie się zmieni, sprawdź, czy test jest dostępny dla bieżącego urządzenia. Nagrać wynik testu oddzielnie od wszelkich informacji zwrotnych w grze. | [Sprawdzanie kontrolera](../SUPPORT.md#sprawdzanie-kontrolera) |
| Native picker tytuły postępują zgodnie z językiem interfejsu | Wybierz inny język interfejsu, otwórz grę lub wybrać profil i anulować. Sprawdź tytuł, oddzielnie od standardowych przycisków <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. | [Zgłoś tłumaczenie](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) |

Zmiana widoczna w wersji deweloperskiej może nie istnieć w wersji, którą posiadasz. Jeśli wcześniej działające zachowanie zawodzi, [zgłosić regresję](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml). Włączyć oba identyfikatory, jeśli są znane.

## Zaproponuj ulepszenie

1. Sprawdź [indeks ustawień](Settings.csv), mapę drogową i poprzednie propozycje. Ustawienie może już istnieć pod inną nazwą. · [plan rozwoju](ROADMAP.md) · [poprzednie wnioski](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aenhancement)
2. Jeżeli istnieje wniosek o dopasowanie, należy dodać reakcję lub wyjaśnić przypadek zastosowania, którego nitka nie objęła. Zaprenumeruj aktualizacje. Komentarz liczy środki dyskusji, a nie priorytet.
3. W przeciwnym razie, otwórz jedno żądanie funkcji. Opisz zadanie, gdzie staje się trudne i jeden sposób, aby zweryfikować rozwiązanie. Nie jest potrzebna historia medyczna ani dane osobowe. · [zgłoś jedną propozycję nowej funkcji](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

<details><summary>♿ Propozycja poprawy dostępności</summary>

Opisz zadanie pod względem tego, co gracz musi zobaczyć, usłyszeć lub zrobić. Możesz pominąć szczegóły osobiste lub medyczne.

| Zamiast... | Podaj przykład testable |
| --- | --- |
| "Dodaj większy tekst". | "Pozwól mi powiększyć napisy dialogowe bez skalowania minimapa". |
| "Ulepsz naciśnięcie przycisku". | "Pokaż przypisany przycisk obok wskaźnika przytrzymaj, nawet gdy przełączam sterowniki". |

Publiczny przykład z innego projektu jest opcjonalny. Link bezpośrednio do odpowiedniej sekcji, wyjaśnić, które zachowanie pomaga, i powiedzieć, co powinno pozostać bez zmian. Nie są potrzebne zrzuty ekranu ani skopiowane aktywa.

Wybierz dostępność w polu Obszar. Formularz zapisuje ten wybór w organie wydającym. Opiekun może również dodać etykietę dostępności.

[Prośby o wyszukiwanie według obszaru](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aenhancement+in%3Abody+%22Accessibility%22+sort%3Aupdated-desc) · [Przeglądaj zgłoszenia z etykietami](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aaccessibility+sort%3Aupdated-desc) · [Zaproponuj zmianę](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

</details>

Przykład wniosku · Podgląd dłuższych etykiet HUD przed zapisaniem

- **Zadanie** - Zorganizuj układ HUD, który działa w dwóch językach interfejsu.
- **Bariera** - krótka etykieta pasuje. Sprawdzanie dłuższej wersji wymaga zmiany języka i ponownego odwiedzenia tego samego układu.
- **Kontrola sukcesu** - Gracz może przeglądać dłuższą etykietę i anulować bez zmiany zapisanego układu lub aktywnego języka.

Przykład ten ilustruje wniosek, a nie zobowiązanie do realizacji planu działania.

## Zgłoś problem z językiem gry

🌐 Najpierw sprawdź obie selekcje. Porównaj launchery i języki gier · [Porównaj język launchera z językiem gry](Editions.md#które-ustawienie-języka-zmienić) · [Znajdź wcześniejsze zgłoszenia dotyczące języka](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Alanguage+sort%3Aupdated-desc)

Używaj języka lub tekstu do nieprawidłowego sformułowania, nieoczekiwanego zwrotu lub brakujących znaków. Napisz raport w języku angielskim. Wystarczy krótki opis danego działania. Nigdy nie wklejaj dialogów, nie wysyłaj plików językowych ani nie załączaj profilu. · [Problem z językiem lub tekstem](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml)

- Prawidłowe sformułowanie, ale zaznaczony tekst - Użyj grafiki z rozdzielczością, skalą UI i ekranem dotkniętym. · [Formularz graficzny](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml)
- **Język nieobecny w wydaniu gry** - Przejrzyj tabelę językową przed zgłoszeniem wady. · [tabela językowa](Editions.md#znajdź-język-gry)
- Nowa prośba o język - Użyj prośby o funkcję i określić launcher, nakładkę lub zawartość gry. · [Propozycja nowej funkcji](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

[Śledź moje zgłoszenia](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+author%3A%40me) · [Poradnik zgłaszania błędów](Reports.md) · [Zasady bezpieczeństwa](../SECURITY.md)

---

<sub>[↑ Wróć do rozwiązywania problemów](README.md#rozwiązywanie-problemów) · [Wszystkie poradniki](README.md) · [Uzyskaj pomoc](../SUPPORT.md#rozwiązania-według-objawów)</sub>
