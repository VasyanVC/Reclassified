# Uwagi do dokumentacji

[<kbd><img src="../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../CONTRIBUTING.md) [<kbd><img src="../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../ru/CONTRIBUTING.md) [<kbd><img src="../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../de/CONTRIBUTING.md) [<kbd><img src="../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../fr/CONTRIBUTING.md) [<kbd><img src="../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../es/CONTRIBUTING.md) [<kbd><img src="../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../it/CONTRIBUTING.md) **[<kbd><img src="../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](CONTRIBUTING.md)** [<kbd><img src="../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../ja/CONTRIBUTING.md)

<sub>[<picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](README.md#pierwsze-kroki) › [Wszystkie poradniki](docs/README.md) › [🛠️ Współpraca](docs/README.md#materiały-o-projekcie)</sub>

[Przegląd](README.md) · [Historia testów](CHANGELOG.md)

Use Issues → Nowy problem brakującego wyjaśnienia, nieprawidłowy wpis kompatybilności lub uszkodzony link. Proszę pisać po angielsku. Najpierw przeszukaj istniejące raporty.

Link do dotkniętej sekcji, wyjaśnić problem i zasugerować korektę. W przypadku pytań dotyczących zgodności należy podać tylko tytuł ID i jego wersję. Nie wysyłaj plików gier, kluczy, oprogramowania firmowego, profili, zrzutów ekranu zawierających dane osobowe lub niezredagowanych dzienników.

Dla dokumentacji wyciągnąć wniosek, korzystać z relatywnych linków, zachować streszczenie i mapę drogową w synchronizacji i sprawdzić README na telefonie i pulpicie. Obserwowane wyniki należy przechowywać oddzielnie od zaplanowanego wsparcia.

## Jak potwierdzić błąd bez pisania kodu

Zacznij od otwartych robaków. Jeśli masz autoryzowany dostęp do wersji, sprawdź oryginalny raport dla dokładnej edycji, wersji i sceny. Pomiń każdy krok, który zagraża utracie danych. Odpowiedź na oryginalny wątek z jednym z tych wyników. · [nierozwiązane błędy](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug)

| Wynik | Co dodać |
| --- | --- |
| Obserwowane | Zbuduj, tytuł ID, wersja gry, próby i pierwsza widoczna różnica |
| Nieobserwowane | Te same szczegóły oraz wszelkie różnice w ustawieniach lub sprzęcie |
| Nie można przetestować | Wyznacz bloker tylko wtedy, gdy możesz wyjaśnić raport |

Jedna nieudana próba nie ustali rozwiązania. W przypadku zmian w dokumentacji lub przyszłym systemie transdermalnym należy podać numer wydania w żądaniu ciągnięcia. Przewodnik po raportach. · [Poradnik zgłaszania problemów](docs/Reports.md)

## Ocena i klasyfikacja zgłoszeń i propozycji

Użyj błędu do nieoczekiwanego zachowania, wzmocnienia dla nowych możliwości i dokumentacji dla przewodników. Sprawdź wszystkie problemy przed połączeniem duplikatów. Propozycja zawierająca wiele uwag nie jest automatycznie planowana. Gdy fix ląduje, rejestrować dotkniętą wersję i warunki testowe w historii badania. · [wszystkie zgłoszenia](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue) · [historia testu](CHANGELOG.md)

Grupy <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub połączyły żądania ciągnięcia za pomocą własnych etykiet dla wygenerowanych notatek do wydania. Zastosuj odpowiednią etykietę do wniosku o odciągnięcie oraz do wydania. Jeżeli zmiana obejmuje kategorie, użyj podstawowego wpływu użytkownika. Utrzymanie prywatnych wyników testów odrębnych od roszczeń o publikację.

## Przygotowanie filtrów zgłoszeń

<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub stosuje tylko etykiety, które już istnieją. W domyślnej gałęzi, opiekun może otworzyć Działania → Przygotowanie etykiet wydania → Uruchom przepływ pracy i zostaw Preview wybrany. Podsumowanie zawiera listę istniejących i brakujących etykiet. Podgląd ma tylko dostęp do odczytu.

Wybierz opcję Utwórz brakujące w oddzielnym uruchomieniu podręcznika, aby dodać brakujące etykiety. Tryb ten wymaga zgody na pisanie problemów. Nigdy nie zmienia nazwy, ponownie nie usuwa istniejących etykiet i nie zmienia starszych problemów. Jeśli bieg zatrzymuje się po części, podgląd ponownie przed ponowną próbą. Brak przepływu pracy na składaniu gracza.

Jeśli działania są niedostępne, należy ręcznie utworzyć brakujące nazwy z listy etykiet. Bez tych etykiet, gracze mogą nadal przeszukiwać tracker przez tytuł lub symptom. · [wykaz etykiet](../../.github/labels.py) · [tracker według tytułu lub objawów](docs/Reports.md#znajdź-istniejące-zgłoszenie)

## Sprawdź zmiany w dokumentacji

| Przegląd w <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub | Co sprawdzić |
| --- | --- |
| 📝 **Zmieniono pliki** | Sprawdź brzmienie i zakres. Dla wygenerowanej listy kontrolnej, przeglądaj [generator](../../.github/setup_cards.py) obok wyjścia. |
| 👁️ **Rendered Markdown** | Otwórz plik proponowanej gałęzi. Rozszerz każdą edytowaną sekcję i sprawdź, czy tabele, listy i bloki kodu kończą się tam, gdzie jest to zamierzone. |
| 🔗 **Nawigacja czytnika** | Uruchom wszystkie przewodniki, podążaj za edytowanym linkiem, a następnie wróć używając strony stopki. Dla formularza wydania, zweryfikuj powiązany przewodnik i dokładne nazwy opcji. · [Wszystkie poradniki](docs/README.md) |
| 🌐 **Tłumaczenia dla launcherów** | Dopasuj [temat informacyjny](docs/Information.md#sekcje) według jego sekcji i celu. Sprawdź wszystkie osiem języków na te same warunki wstępne, ostrzeżenia, numery wersji i kroki. Aktualizuj wszystkie osiem przewodników i używaj etykiet menu pokazanych w każdym języku. |

Dla poprawki, która zależy od określonego widoku, należy opisać stronę, sekcję i szerokość ekranu, które zostały zaznaczone. Unikać w tym prywatne screenshots.

Otwórz kartę kontrolną wniosku o odciągnięcie i sprawdź dokumentację. Praca sprawdza względne ścieżki, nagłówki i cele w zakresie powiadomień o składnikach. Sprawdza również podane wymagania oprogramowania firmowego, drukuje linki i wszystkie 24 zestawy konfiguracji offline z ich manifestami <picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. Posiadacze mogą również uruchamiać go z Akcji w domyślnej gałęzi. Kontrola przejazdu nie może potwierdzić rozgrywki, zewnętrznych stron internetowych lub warunków licencji.

## Aktualizowanie tabel z funkcją wyszukiwania

Zachowaj [Compatibility.csv](docs/Compatibility.csv) w porządku edycyjnym README z wersją bazową najpierw. Aktualizuj przewodnik edycyjny obok każdej zmiany dowodów. Utrzymuj niezależną kolumnę Pakiet, Test Launcher i Dowody Gameplay. Nagrać uruchomienie tylko po sprawdzeniu wybranego wykonywalnego, sesji gry i powrotu do tego samego profilu. Nagrać misję dopiero po obserwowaniu rozgrywki. Przepływ pracy dokumentacji porównuje osiem wierszy z przewodnikami i sprawdza sześć grup runtime. · [poradnik dotyczący wydań](docs/Editions.md)

Dla [Settings.csv](docs/Settings.csv), należy użyć jednego zadania w rzędzie. Dołącz do warunków, których może szukać gracz, menu i jedną konkretną akcję. Cytuj pola zawierające przecinki. Strumień pracy odrzuca duplikaty kluczy, niekompletne wiersze i przedrostki formuły arkusza kalkulacyjnego. Weryfikacja rzeczywistego ustawienia w launcherze przed zmianą opisu.

## Zadbaj o spójność instrukcji konfiguracji

[Osiem list kontrolnych](docs/Setup.md) pochodzi z tabeli kompatybilności i generatora listy kontrolnej. Po przejrzeniu zmiany w rekordach źródłowych, uruchom następujące czynności z głównego repozytorium i zamieść zaktualizowany przewodnik w tym samym żądaniu ciągnięcia. · [generator listy kontrolnej](../../.github/setup_cards.py)

```sh
python3 -I .github/setup_cards.py --write
python3 -I .github/setup_cards.py --check
```

Praca dokumentacji odrzuca przestarzały przewodnik. [Ręczny przepływ pracy](../../.github/workflows/setup.yml) ma tytuł ID, wersja i format importu. W przypadku archiwów opcjonalna liczba rozpakowanych bajtów dodaje tymczasowe szacunki przestrzeni do podsumowania i listy kontrolnej. Utrzymać limit 8 GiB i 256 MiB rezerwy w synchronizacji z importerem. Artefakt zawiera dokładnie cztery pliki i żąda siedmiu dni retencji. Jego wartości <picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 odnoszą się do nieedytowanych plików wewnątrz ZIP. Żadna praca nie potrzebuje gry, oprogramowania firmowego ani profilu użytkownika. · [tymczasowe oszacowanie przestrzeni](docs/Installation.md#sprawdzanie-ilości-miejsca-potrzebnego-do-rozpakowania-archiwum)

## Formularze dyskusji

Przewodnik społeczności łączy się z trzema kategoriami <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Discussions. Aby aktywować formularze, włącz Dyskusje z Q&A w formacie pytania i odpowiedzi oraz Pomysły i Pokaż i powiedzieć jako otwarte dyskusje. Ich ślimaki URL muszą dopasować nazwy plików szablonu w domyślnej gałęzi. Szablony nie tworzą kategorii. · [Przewodnik po społeczności](docs/Community.md)

Jeśli nazwa repozytorium lub kategoria ślimaków się zmieni, uaktualnij linki i numer wyboru razem. Kontrola dokumentacji weryfikuje lokalne cele. Potwierdzenie formularzy na żywo w <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub po publikacji.

## Społeczność

[Formaty zgłoszeń](docs/Community.md) · [Metodyka testów wydajności](docs/Performance.md)

Użyj formularza dokumentacji dla zmian tekstowych i linków. Formularz testowy jest przeznaczony do powtarzalnych obserwacji testerów z dostępem do wymienionej wersji. Publiczne binaria są niedostępne. Utrzymuj wszystkie dane osobowe i gry z dala od raportów.

## Źródła i pomoc AI

Skorzystaj z wszelkich materiałów, które ponownie użyłeś i połącz się z ich źródłem i warunkami. Jeśli AI pomógł, nazwę narzędzia, zidentyfikować dotknięte pliki i opisać, co sprawdzić siebie. Włączyć nieprzetestowane kroki. Opuść prywatne podpowiedzi, referencje i dane o grze. Zob. [wytyczne dotyczące wkładu](docs/AI.md#jak-wspierać-projekt-z-pomocą-ai).
