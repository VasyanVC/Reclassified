# Poradnik gracza

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Wybierz język</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/PLAYER.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/PLAYER.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/PLAYER.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/PLAYER.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/PLAYER.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/PLAYER.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="PLAYER.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/PLAYER.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#pierwsze-kroki"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Wszystkie poradniki</a> › <a href="README.md#ustawienia-gracza">🎛️ Ustawienia gracza</a></sub></p>

**Wersja 0.0.2 jest w przygotowaniu. Najnowsza dostępna wersja dla Windows x64 to 0.0.1.**<br>
🛠️ [Kod źródłowy i kompilacja](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Powiązane tematy w launcherze</strong></summary>

Otwórz informacje w launcherze i wybierz sekcję lub skorzystaj z poniższych linków, by przeczytać te same tematy tutaj.

- 🎮 **<a href="../../../docs/guide/pl.md#04-ustawienia-gry-na-pc">04 Ustawienia gry na PC</a>** — <a href="../../../docs/guide/pl.md#ustawienia-gry-na-pc">Ustawienia gry na PC</a> · <a href="../../../docs/guide/pl.md#klawiatura-mysz-i-podpowiedzi">Klawiatura, mysz i podpowiedzi</a> · <a href="../../../docs/guide/pl.md#kontroler-drążki-sterowanie-ruchem-i-wibracje">Kontroler, drążki, sterowanie ruchem i wibracje</a> · <a href="../../../docs/guide/pl.md#edytor-hud-ulubione-i-ustawienia-wstępne">Edytor HUD, ulubione i ustawienia wstępne</a>
- 🎛️ **<a href="../../../docs/guide/pl.md#05-nakładka-i-ustawienia-w-grze">05 Nakładka i ustawienia w grze</a>** — <a href="../../../docs/guide/pl.md#otwieranie-i-zmiana-rozmiaru-nakładki">Otwieranie i zmiana rozmiaru nakładki</a>

</details>

<sub>Te ustawienia dotyczą kompilacji dla systemu <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows. [Sprawdź dostępność na poszczególnych platformach](Installation.md#platformy) lub [znajdź ustawienie według słowa kluczowego](Settings.csv).</sub>

[Nakładka](#nakładka-w-grze) · [Grafika](#grafika-i-wydajność) · [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR](#amd-fsr) · [HUD](#edytor-hud) · [Dźwięk](#dźwięk-i-synchronizacja) · [Muzyka w menu](#muzyka-w-menu) · [Sterowanie](#sterowanie) · [Profile i trofea](Profiles.md)

| Cel | Gdzie się zgłosić |
| --- | --- |
| 🎛️ Ustawienia początkowe | Gra uruchamia się w trybie pełnoekranowym z synchronizacją pionową, limitem 60 kl./s, polem widzenia 90° i skalą renderowania 2×. Wszystkie cztery poziomy głośności są ustawione na 100%. Urządzenie wejściowe jest wybierane automatycznie. Skala napisów w HUD wynosi 65%.<br>[Pierwsze uruchomienie i personalizacja](Installation.md#pierwsze-uruchomienie-i-personalizacja) |
| 🎛️ Zmień skrót nakładki | **Sterowanie → Przycisk otwierania i zamykania nakładki → Otwórz / zamknij** · [Sprawdź przypisanie](#jeśli-skrót-przestanie-działać) |
| 📈 Pokaż czasy klatek | **Grafika → Monitorowanie** w launcherze lub Ekran → Monitorowanie w nakładce · Wybierz „Odstępy między klatkami”. |
| 🖥️ Porównaj dwa zestawy ustawień obrazu | **Grafika** · Wybierz scenę i przeciągnij linię podziału. Powiększ obraz, aby porównać ten sam szczegół po obu stronach. |
| 🧩 Przesuń element HUD | [Edytor HUD](#edytor-hud) · Wybierz tryb i scenę przed zmianą układu. |
| ⌨️ Poruszaj się po menu głównym | Wybierz pozycję menu przyciskiem „W górę” lub „W dół”. Najechanie kursorem na profil otwiera panel konta. Przycisk potwierdzenia na kontrolerze nadal otwiera zaznaczoną pozycję. Aby poruszać się po panelu, przenieś do niego zaznaczenie. |
| 🌐 Zmień język launchera | Na ekranie głównym otwórz menu profilu. Wybierz język lub użyj strzałki, aby zobaczyć wszystkie osiem. Wybór zostanie zapisany w aktywnym profilu. [Język gry zmień osobno](Editions.md#które-ustawienie-języka-zmienić). |

## Wyszukiwanie w poradniku launchera

Na ekranie głównym otwórz „Informacje”. Poradnik zawiera 88 tematów pomocy i 25 informacji licencyjnych o komponentach. [Przeglądaj je w kolejności z launchera](Information.md). Możesz je przeszukiwać offline. Do otwarcia strony internetowej potrzebne jest połączenie z internetem.

🔎 [Ekran](#ekran-liczba-klatek-na-sekundę-i-pole-widzenia) · [Dźwięk](#dźwięk-odsłuch-i-synchronizacja) · [Sterowanie](#sterowanie) · [Opcja „Graj” zablokowana?](../SUPPORT.md#dlaczego-opcja-graj-jest-niedostępna)

| Cel | W polu wyszukiwania |
| --- | --- |
| Znajdź ustawienie | Wpisz kilka słów z tytułu lub opisu. Każdy wynik zawiera wszystkie słowa w dowolnej kolejności. W angielskim interfejsie spróbuj wyszukać `audio delay`. |
| Przejrzyj kilka wyników | Naciśnij <kbd>Enter</kbd>, aby przejść do następnego wyniku, lub <kbd>Shift</kbd> + <kbd>Enter</kbd>, aby wrócić do poprzedniego. Możesz też użyć strzałek na ekranie. Po dojściu do końca listy wrócisz na początek i odwrotnie. |
| Wróć do wcześniej otwartych tematów | Wyczyść pole wyszukiwania lub wybierz „Spis treści”. Poradnik przywróci sekcje otwarte przed wyszukiwaniem. |

Wyszukiwanie działa w wybranym języku launchera. [Teksty licencji](Notices.md) pozostają w językach oryginalnych. Jeśli wyszukiwanie przetłumaczonego terminu nie daje wyników w informacjach licencyjnych, spróbuj nazwy komponentu, np. `zlib`.

## Ustawienia gry

### Nakładka w grze

**Nakładka nie wstrzymuje gry.** W razie potrzeby najpierw włącz pauzę. Przeciągnij prawą krawędź, aby zmienić rozmiar panelu w zakresie od 70% do 140%. Kliknij krawędź dwukrotnie, aby przywrócić 100%. Skala HUD pozostanie bez zmian.

**Sterowanie → Przycisk otwierania i zamykania nakładki → Otwórz / zamknij**

Wybierz klawisz lub przycisk kontrolera do otwierania i zamykania nakładki. W każdym profilu przypisania dla klawiatury, standardowego kontrolera i kontrolera niestandardowego są zapisywane oddzielnie.

Do przełączania nakładki nie można użyć przycisków ani kółka myszy ani osi drążków. Zmiany w nakładce od razu zapisują się w aktywnym profilu. W launcherze wybierz „Zapisz”, aby zachować zwykłe ustawienia, lub „Anuluj”, aby odrzucić oczekujące zmiany.

| Ustawienia w nakładce | Gra 1.00 | Gra 1.02 |
| --- | :---: | :---: |
| Ekran i wyjście dźwięku, kolory, głośność główna i opóźnienie dźwięku | ✓ | ✓ |
| Pole widzenia i poziomy głośności poszczególnych źródeł | — | ✓ |

Przed uruchomieniem gry wybierz w launcherze GPU do renderowania obrazu.

| Widok monitorowania | Kiedy go używać |
| --- | --- |
| FPS | Gdy chcesz stale widzieć mały licznik podczas gry. |
| Kompaktowy | Gdy chcesz sprawdzić płynność bez zasłaniania dużej części HUD. |
| Odstępy między klatkami | Gdy ruch jest nierówny, sprawdź, czy czas klatki gwałtownie rośnie. |
| System | Porównaj wykorzystanie zasobów przy zmianie ustawień graficznych. |
| Szczegółowy | Gdy chcesz jednocześnie sprawdzić czasy klatek i wydajność w powtarzalnej scenie. |

Aby ukryć licznik, wybierz „Wył.”. Położenie i skala panelu zapisują się w profilu.

### Grafika i wydajność

| Zmieniany parametr | Co pozostawić bez zmian | Na co zwrócić uwagę |
| --- | --- | --- |
| 🖥️ Rozmiar okna | Skala renderowania | Ucięte menu lub przesunięcie HUD względem krawędzi |
| 🔍 Rozdzielczość renderowania | Rozmiar okna i położenie kamery | Szczegóły sceny 3D i zmiany czasu klatki |
| 🎛️ Szerokość nakładki | Rozmiar okna i skala renderowania | Zawijanie tekstu w nakładce |

W [zgłoszeniu dotyczącym grafiki](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml) podaj zarówno rozmiar obrazu wyjściowego w pikselach, jak i skalę renderowania. Z samych wymiarów zrzutu ekranu nie da się ustalić wewnętrznej rozdzielczości renderowania.

[Sprawdź przyczyny rozmycia obrazu lub przycięcia HUD](../SUPPORT.md#sprawdzanie-obrazu) · [Porównaj wyniki dwóch prób](Comparison.md#porównaj-wyniki-dwóch-prób)

W sekcji „Ekran” dostosuj [zestawy ustawień kolorów](#zestawy-ustawień-kolorów). W sekcji „Grafika” porównaj jakość renderowania i monitoruj czasy klatek.

Ustaw rozmiar wskaźnika wydajności w zakresie 75–150%. To ustawienie jest niezależne od szerokości nakładki. Aby porównać czasy klatek, po przygotowaniu shaderów pokonaj tę samą trasę dwa razy przy tym samym trybie zasilania i ustawieniu VSync. Zmniejsz rozdzielczość renderowania o jeden stopień i powtórz próbę przed zmianą wygładzania krawędzi.

Wybierz jedną scenę jako punkt odniesienia. Najpierw ustaw docelową liczbę klatek i tryb okna. Zmieniaj pojedynczo rozdzielczość, filtrowanie i wygładzanie krawędzi. Przy 30 FPS na klatkę przypada około 33,3 ms, a przy 60 FPS około 16,7 ms. Launcher pokazuje przykładowe liczby ułatwiające rozmieszczenie wskaźników. Rzeczywistą wydajność zmierz w misji.

W sekcji „**Grafika**” masz do wyboru pięć zestawów jakości i opcję „Własny”. Ramka i nagłówek wskazują aktywny zestaw. Wybierz scenę i dwie opcje nad obrazem, a następnie przeciągnij linię podziału przez ten sam szczegół przy powiększeniu 2× lub 4×. Podgląd nie zmienia aktywnych ustawień. Zapisz te, których chcesz używać w grze.

| Ustawienie | Czego szukać |
| --- | --- |
| Urządzenie renderujące | Tryb automatyczny preferuje wydajniejszą kartę graficzną. Możesz też wybrać kartę zintegrowaną lub dedykowaną. Jeśli opcja <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SwiftShader jest dostępna, możesz użyć jej do diagnostyki renderowania na procesorze. Monitor wybierz osobno w sekcji „Ekran”. |
| Cienie | Poziomy „**Minimalny**” i „Niski” korzystają z map cieni 1024 × 1024. Na poziomie „Niski” krawędzie są łagodniejsze. Poziom „Średni” wykorzystuje mapy 2048 × 2048, a „Maksymalny” mapy 3072 × 3072. |
| Tekstury i modele | Wersja 1.02 dodaje po pięć poziomów szczegółowości tekstur i modeli. W wersji 1.00 te opcje są niedostępne. |
| Filtrowanie anizotropowe | Porównaj odległe fragmenty podłoża pod tym samym kątem kamery. Filtrowanie można ustawić do 16× niezależnie od <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA i <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS | Przy wyłączonym <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR porównaj poziomy <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA 1–4 na drobnych krawędziach. Jeśli pojawią się jasne obwódki, zmniejsz wyostrzanie <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS. Wartość zero wyłącza wyostrzanie. |

**Praktyczne porównanie.** Wybierz zapisaną scenę z ciemnymi zakamarkami i jasnym niebem. Przesuwaj linię podziału, dostosowując gammę, cienie i światła. Następnie sprawdź drobne krawędzie z <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA i wyostrz obraz tylko w razie potrzeby. Oceń płynność ruchu w misji z włączonym VSync i widokiem czasów klatek. Podgląd pomaga ocenić kolory i kompozycję, a panel w grze pokazuje rzeczywiste czasy klatek.

### Zestawy ustawień kolorów

W sekcji „Ekran” użyj opcji „Oryginał” jako punktu odniesienia. W każdym profilu możesz zapisać maksymalnie pięć nazwanych zestawów ustawień. Po zmianie języka launchera własne nazwy pozostaną bez zmian. Nazwa może zajmować do 64 bajtów w kodowaniu UTF-8. Litery ze znakami diakrytycznymi i niektóre inne znaki zajmują więcej niż jeden bajt.

| Cel | Wybierz... |
| --- | --- |
| Zachować nowy zestaw ustawień lub zmiany w istniejącym | „**Zapisz**” na pasku narzędzi lub w [oknie wyświetlanym przy wyjściu](#zapis-anulowanie-i-reset). |
| Cofnąć zmianę nazwy, zachowując wcześniejszą korektę odcienia | Wybierz raz „**Cofnij**”. Ponowne wybranie „Cofnij” cofnie korektę odcienia. |
| Wyjść bez zapisywania nowego zestawu | „**Anuluj**” w oknie wyświetlanym przy wyjściu. Miejsce zajmowane tylko przez odrzucony zestaw znów będzie dostępne. |
| Przywrócić domyślne ustawienia ekranu | „**Resetuj**” na pasku narzędzi. Wcześniej zapisane zestawy pozostaną dostępne. |

Jeśli launcher nie może cofnąć zmiany, przed dalszą edycją sprawdź aktywny profil i ponownie otwórz sekcję „Ekran”. Porównaj zapisaną nazwę i kolory z oczekiwanymi. Późniejsza edycja mogła zmienić ten sam zestaw ustawień.

### AMD FSR

Opcja **Grafika → <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR** jest domyślnie wyłączona. Po jej włączeniu zostaje wybrany tryb Native AA. Wybierz [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR 3.1.6](https://gpuopen.com/fidelityfx-super-resolution-3/) lub [FSR 2.3.4](https://gpuopen.com/fidelityfx-superresolution-2/). Obie wersje wykorzystują wcześniejsze klatki do rekonstrukcji obrazu. Ta kompilacja nie generuje klatek pośrednich.

| Tryb | Przybliżony odsetek pikseli sceny renderowanych przed rekonstrukcją |
| --- | ---: |
| Native AA | 100% |
| Jakość | 44% |
| Zbalansowany | 35% |
| Wydajność | 25% |

Rozmiar obrazu wyjściowego pozostaje bez zmian. Procenty dotyczą liczby pikseli. Czasy klatek zależą od sceny, CPU i GPU. Jeśli za ruchomymi obiektami widać smugi, wypróbuj tryb „Jakość” lub Native AA albo wyłącz <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR.

- Aby oddzielnie ustawić <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA i <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS, wyłącz <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR. Filtrowanie anizotropowe pozostaje dostępne w obu przypadkach. Zmiana zestawu ustawień grafiki nie zmienia ustawień <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR.
- Jeśli launcher prosi o wybór wersji <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR, wybierz ją nawet wtedy, gdy efekt jest wyłączony. Zapisz zmiany i sprawdź, czy shadery są gotowe.
- Po zmianie monitora lub urządzenia renderującego sprawdź gotowość shaderów. Przygotuj je ponownie tylko na prośbę launchera. Sama zmiana wyjścia dźwięku nie wymaga przygotowania shaderów.

[Sprawdź problem z grafiką](../SUPPORT.md#sprawdzanie-obrazu) · [Informacje prawne o komponentach](Notices.md#interfejs-dźwięk-obsługa-urządzeń-wejściowych-i-renderowanie)

### Edytor HUD

Wybierz „Operacje”, „Próby czasowe” lub „Wrogowie”, a następnie scenę. Przeciągnij element w podglądzie i użyj siatki, aby precyzyjnie go ustawić. Przed zapisaniem zestawu porównaj oba układy. Zmiana podglądu nie odblokowuje misji.

Gwiazdka dodaje element do ulubionych. Ikona oka zmienia widoczność. Nawet włączona podpowiedź wymaga odpowiedniego zdarzenia w grze. Przy zmianie języka lub urządzenia zostaw miejsce na dłuższe etykiety i ikony przycisków. Launcher tłumaczy nazwy wbudowanych zestawów ustawień. Własne nazwy zestawów HUD pozostają bez zmian.

### Dźwięk i synchronizacja

Głośność główna wpływa na wszystkie dźwięki. Głośność dialogów, efektów i muzyki ustaw osobno. W nowych profilach głośność główna wynosi 100%. W istniejącym profilu launcher zachowuje zapisaną wartość. Jeśli tylko jedna scena brzmi inaczej, sprawdź, czy to film z gotową, zmiksowaną ścieżką dźwiękową.

W rosyjskim interfejsie launcher odtwarza próbkę głosu po rosyjsku, a w pozostałych siedmiu językach po angielsku. Gra korzysta z dialogów dostępnych dla danego wydania i wybranego języka gry.

#### Muzyka w menu

Na ekranie głównym jest osobny odtwarzacz utworu Black Standard autorstwa <picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC. Jego głośność jest niezależna od ustawień muzyki w grze. Jeśli odtwarzacz zniknie, wróć do ekranu głównego, zamknij menu profilu i powiększ okno. Odtwarzanie może trwać, gdy elementy sterujące są ukryte.

| Element sterujący | Działanie |
| --- | --- |
| Płyta | Wstrzymaj lub wznów odtwarzanie. Jeśli wczytywanie się nie powiedzie, wybierz płytę ponownie, aby spróbować od ostatniej pozycji. |
| Wykres fali dźwiękowej | Kliknij lub przeciągnij, aby przewinąć utwór. Na ekranie dotykowym przeciągnij jednym palcem i unieś go, aby zakończyć. Dotknięcie drugim palcem nie powinno przesunąć podglądu. |
| Klawiatura lub kontroler | Gdy zaznaczony jest przycisk z płytą, naciśnij <kbd>Tab</kbd>, aby przejść do wykresu fali dźwiękowej. Strzałkami ← lub → przesuwaj pozycję o sekundę. Na kontrolerze zaznacz wykres i naciśnij „Potwierdź”. Naciśnij krzyżak w lewo lub w prawo, aby przewinąć utwór. Na koniec naciśnij „Potwierdź” lub „Wstecz”. |
| Głośnik | Wycisz lub przywróć dźwięk. Po wyciszeniu odtwarzanie utworu trwa nadal. |
| Głośność | Przeciągnij suwak lub najedź na niego i obróć kółko myszy. |

Muzyka w menu stopniowo cichnie po otwarciu sekcji „Dźwięk”, zminimalizowaniu launchera lub uruchomieniu gry. Jeśli w launcherze jest cicho, ale w misji słychać dźwięk, sprawdź najpierw odtwarzacz i mikser głośności systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Problemy z dialogami lub filmami opisano w sekcji „[Dźwięk i filmy](../SUPPORT.md#dźwięk-i-filmy)”.

#### Korekta opóźnienia dźwięku

Przy stałym przesunięciu dźwięku względem obrazu wybierz Dźwięk → Korekta opóźnienia dźwięku. Launcher pozwala na korektę od −100 do +100 ms co 1 ms. Przy 0 ms gra nadal automatycznie dostosowuje synchronizację.

| Objaw | Co wypróbować |
| --- | --- |
| Słychać dźwięk przed odpowiadającym mu ruchem | Zwiększ wartość, aby opóźnić dźwięk. |
| Widać ruch, zanim słychać dźwięk | Zmniejsz wartość, aby skrócić dodatkowe opóźnienie. |
| Rozbieżność narasta lub dźwięk się urywa | Nie zmieniaj wartości i [sprawdź, czy narasta przesunięcie lub występują przerwy w dźwięku](../SUPPORT.md#dźwięk-i-filmy). |

Zanotuj pierwotną wartość. Wprowadź niewielką zmianę, wybierz „Zapisz” w launcherze i powtórz ten sam fragment na tym samym wyjściu dźwięku. Jeśli to nie pomoże, przywróć poprzednią wartość. Sprawdź ponownie po przełączeniu między głośnikami a słuchawkami.

[Sprawdź dźwięk i synchronizację](../SUPPORT.md#dźwięk-i-filmy) · [Zgłoś problem z odtwarzaniem](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml)

## Sterowanie

[Sprawdź wykrywanie urządzeń, przypisania i podpowiedzi](../SUPPORT.md#sprawdzanie-sterowania) · [Podwójne reakcje na polecenia lub zmieniające się podpowiedzi](../SUPPORT.md#podwójne-reakcje-na-polecenia-i-zmieniające-się-podpowiedzi) · [Co przetestowano](#sterowanie-w-wersji-001)

| Sterowanie | Zachowanie |
| --- | --- |
| Klawiatura i mysz | Przypisuj czynności do klawiszy, przycisków myszy lub obrotu kółka. Oba kierunki przewijania mają wspólne przypisanie. Kliknięcie kółkiem jest osobnym poleceniem. |
| Kontroler | Wybierz symbole <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station, <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box lub <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console. Przed ustawieniem drążków lub wibracji sprawdź wykryte urządzenie. |
| Auto | Podpowiedzi zależą od aktywnego urządzenia. Ruch zadany klawiaturą i kontrolerem nie sumuje się. |

Nazwy układów określają wygląd podpowiedzi. Nie dodają urządzeniu czujników ani wibracji. Aby pominąć film, przytrzymaj wskazany przycisk do wypełnienia pierścienia. Wcześniejsze zwolnienie przycisku anuluje odliczanie.

## Sterowanie w wersji 0.0.1

| Sterowanie | Obserwowane zachowanie |
| --- | --- |
| Klawiatura i mysz | Używane podczas sesji w Operacji 1 |
| <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense | Wykryto w teście w systemie <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. [Sprawdź problem ze sterowaniem](../SUPPORT.md#sprawdzanie-kontrolera) |

> ✅ **Potwierdzone przez twórcę** · Wibracje działały na kontrolerach przetestowanych przez twórcę. Działanie wibracji może się różnić w zależności od producenta, modelu i wersji kontrolera, sterownika oraz sposobu połączenia.

<details><summary>Które funkcje <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense zostały przetestowane?</summary>

Podczas testu w trybie okienkowym 12 grudnia 2026 r. biblioteka <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL zgłosiła obsługę panelu dotykowego, żyroskopu i wibracji w podłączonym kontrolerze <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense. W trybie kontrolera gra otrzymywała zdarzenia ze skryptu.

| Sygnał | Materiały potwierdzające | Czego ta próba nie potwierdziła |
| --- | --- | --- |
| Połączenie | System <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows wykrył urządzenie <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense Wireless Controller | Sama nazwa nie pozwala ustalić, czy użyto USB, czy <picture><img src="../../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth |
| Wibracje | Biblioteka <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL przyjęła dziesięć poleceń wyjściowych | Odczucia gracza, siła i moment wystąpienia wibracji |
| Czujniki | Biblioteka <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL zgłosiła żyroskop i panel dotykowy | Dokładność wykrywania ruchu i obsługa gestów dotykowych w grze |

Aby ułatwić dalsze testy, podaj sposób połączenia i opisz zaobserwowaną reakcję. [Sprawdź istniejące zgłoszenia](../SUPPORT.md#sprawdzanie-kontrolera).

</details>

Opis sterowania dotyczy kompilacji i może się zmienić. Wynik testu kontrolera nie potwierdza pełnej zgodności funkcji.

## Profile i dźwięk

W testach użyto osobnego profilu lokalnego. W grze zmieniono pole widzenia, głośność i ustawienia ekranu, a następnie sprawdzono je w launcherze. Nowe wartości ustawione w launcherze sprawdzono po ponownym uruchomieniu. Na podstawie nagrań dźwięku osobno przetestowano muzykę w menu, efekty i dialogi.

## Jeśli skrót przestanie działać

1. Sprawdź awatar i nazwę aktywnego profilu w launcherze.
2. W sekcji „Sterowanie” wybierz klawisz lub przycisk kontrolera do otwierania i zamykania nakładki.
3. Uruchom grę i sprawdź podpowiedź. Zniknie ona automatycznie. Widoczny licznik FPS może pozostać na ekranie po jej zniknięciu.
4. Jeśli podpowiedź wygląda nieprawidłowo, porównaj wybrany układ przycisków z wykrytym urządzeniem. Układ zmienia wyświetlane symbole, a przypisanie określa, którego przycisku użyć.

## Poradnik dotyczący launchera

<details open><summary><strong>🎛️ Korzystanie z nakładki w misji</strong></summary>

#### Otwieranie i zmiana rozmiaru nakładki

<p>Po uruchomieniu gry odszukaj podpowiedź dotyczącą nakładki. Pokazuje klawisz lub przycisk przypisany do aktywnego urządzenia. Naciśnij go, aby otworzyć nakładkę, a następnie ponownie, aby ją zamknąć. Nakładka ma pięć kart — Trofea, Ekran, Dźwięk, Sterowanie i Kody.</p>

<p>Gra trwa nadal, gdy nakładka jest otwarta. W razie potrzeby najpierw wstrzymaj grę. W nagłówku widać awatar, pseudonim, język i aktywne urządzenie wejściowe.</p>

<p>Przeciągnij prawą krawędź nakładki, aby ustawić skalę od 70% do 140%. Kliknij dwukrotnie tę krawędź, aby przywrócić 100%. Rozmiar HUD pozostanie bez zmian.</p>

<p>Opcje „W oknie” i „Pełny ekran” zmieniają tryb wyświetlania. Po wybraniu „Wyjdź z gry” pojawi się prośba o potwierdzenie. Możesz utracić niezapisane postępy. Umieść kursor nad zawartością karty i przewijaj kółkiem myszy. Kliknij nagłówek ze strzałką, aby rozwinąć lub zwinąć sekcję. Wypróbuj to w sekcji Ekran → Monitorowanie.</p>

#### Ekran, dźwięk i monitorowanie w grze

<p>Zmiany w nakładce od razu wchodzą w życie i zapisują się w aktywnym profilu. Po zakończeniu gry otwórz ten profil w launcherze. Nie trzeba zapisywać zmian osobno.</p>

<p>Karta „Ekran” w nakładce służy do kalibracji i monitorowania. W wersji 1.02 możesz tu również dostosować pole widzenia. W launcherze sekcja „Monitorowanie” znajduje się na stronie „Grafika”. GPU do renderowania wybierz w launcherze przed uruchomieniem gry.</p>

<p>Na karcie „Dźwięk” w nakładce wybierasz wyjście dźwięku i ustawiasz głośność główną oraz opóźnienie. Wersja 1.02 dodaje regulację poziomów poszczególnych kanałów. W launcherze otwórz „Dźwięk” i wybierz głośnik, aby przetestować kanał. Resetowanie dotyczy tylko danego ustawienia. Domyślna głośność główna wynosi 100%. Jeśli trudno usłyszeć mowę, najpierw ścisz muzykę lub efekty.</p>

<p><strong>Monitor lub słuchawki podłączono podczas gry?</strong> Otwórz kartę „Ekran” lub „Dźwięk” i wybierz ikonę okrężnych strzałek obok listy urządzeń. Najedź na wiersz, aby zobaczyć pełną nazwę, a następnie wybierz urządzenie. Wybór zostanie zapisany w profilu użytym przy uruchomieniu gry.</p>

#### Sprawdzanie zmian w grze

<p>Wybierz spokojny fragment gry. Nakładka nie wstrzymuje rozgrywki. Zmień jeden parametr, zamknij nakładkę przypisanym klawiszem lub przyciskiem i porównaj wynik w tej samej scenie.</p>

<p>Do testu dźwięku wybierz scenę z dialogiem i muzyką. Najpierw sprawdź głośność ogólną, a potem zmieniaj głośność poszczególnych kanałów. Porównaj szczegóły w cieniach i jasnych partiach obrazu bez zmiany pola widzenia.</p>

<p>Po powrocie do launchera otwórz ten sam profil. Jeśli wartości się różnią, sprawdź, czy zmiany zostały zapisane w menu launchera i czy nie przywrócono wcześniejszych ustawień z archiwum.</p>

#### Zapis, anulowanie i reset

<p>Na pasku narzędzi launchera wybierz „Cofnij”, aby cofnąć ostatnią zmianę, lub „Resetuj”, aby przywrócić domyślne ustawienia sekcji. Jeśli obok wartości widnieje ikona resetowania, możesz jej użyć, aby przywrócić tylko tę wartość.</p>

<p>Okno „Zapisać zmiany?” nie ma limitu czasu. Wybierz „Zapisz”, aby zachować zmiany, lub „Anuluj”, aby przywrócić poprzednie ustawienia i opuścić stronę. Naciśnij <kbd>Esc</kbd> lub przycisk powrotu na kontrolerze, aby pozostać na stronie. Jeśli trwała edycja pola liczbowego, kursor powróci do tego pola i będzie można kontynuować wpisywanie.</p>

<p>W sekcji „Kody” odróżniaj przełączniki efektów od opcji zmieniających postępy. Przed zmianą wyniku sprawdź aktywny profil i poczekaj, aż przycisk potwierdzenia będzie dostępny. Przed eksperymentami wyeksportuj profil.</p>
</details>

<details open><summary><strong>🖥️ Ekran, grafika i czasy klatek</strong></summary>

#### Ekran, liczba klatek na sekundę i pole widzenia

<p><strong>Okno gry.</strong> Tryb pełnoekranowy zmienia sposób wyświetlania gry. Przy ustawieniu „Auto” gra korzysta z głównego ekranu systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Aby stale korzystać z jednego monitora, wybierz go według nazwy. Lista zawiera proporcje obrazu, rozdzielczość i częstotliwość odświeżania. Częstotliwość w Hz określa, jak często monitor odświeża obraz, a fps oznacza liczbę klatek generowanych przez grę na sekundę. Monitor 144 Hz nie podnosi automatycznie limitu 60 fps.</p>

<p><strong>Liczba klatek na sekundę i synchronizacja.</strong> Oryginalna gra miała działać w 30 kl./s. Przy 60 kl./s system musi częściej przygotowywać kolejne klatki. Synchronizacja pionowa dopasowuje wyświetlanie klatek do odświeżania ekranu i może wpływać na opóźnienie reakcji na sterowanie.</p>

<p><strong>Pole widzenia.</strong> Porównaj domyślny i wybrany kąt widzenia w tej samej scenie. Szersze pole widzenia pokazuje więcej otoczenia, ale obiekt w centrum wydaje się mniejszy. Sprawdź efekt w pomieszczeniu i na otwartej przestrzeni.</p>

<p><strong>Kalibracja.</strong> Wybierz klatkę z ciemnymi i jasnymi obszarami. Przesuwaj linię podziału, aby sprawdzić, gdzie zanikają szczegóły. Podgląd pomaga dostosować obraz, ale nie mierzy parametrów monitora.</p>

#### Grafika, filtrowanie i ostrość

<p>Wybierz <a href="#grafika-i-wydajność">urządzenie renderujące i zestaw ustawień jakości</a> niezależnie od monitora. Zacznij od opcji „Auto”. Wersja 1.02 dodaje po pięć poziomów szczegółowości tekstur i modeli. Rekonstrukcję obrazu z wykorzystaniem wcześniejszych klatek opisano w sekcji <a href="#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR</a>.</p>

<p><strong>Rozdzielczość wewnętrzna.</strong> Gra renderuje scenę w wybranej rozdzielczości i wyświetla ją w oknie. Wyższa rozdzielczość może poprawić widoczność drobnych szczegółów, ale zwiększa obciążenie GPU. Po zmianie skali może być konieczne ponowne przygotowanie shaderów.</p>

<p><strong>Filtrowanie i antyaliasing.</strong> Aby ocenić filtrowanie anizotropowe, przyjrzyj się odległym wzorom na podłożu. Poziom <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a> wpływa na wygładzanie kontrastowych krawędzi w wyrenderowanym obrazie. Sprawdź cienkie i ukośne linie. Poziom <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA nie jest mnożnikiem rozdzielczości.</p>

<p><a href="https://gpuopen.com/fidelityfx-cas/"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX</a> <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS (Ostrość). Filtr wykorzystuje wyostrzanie adaptacyjne zależne od kontrastu (CAS). Porównaj obie połowy tej samej klatki. Jeśli pojawią się jasne obwódki lub szum, zmniejsz wartość. Wyostrzanie uwydatnia istniejące krawędzie, ale nie odtwarza brakujących szczegółów tekstur.</p>

<p>Filtrowanie możesz wyłączyć lub ustawić na 2×, 4×, 8× albo 16×. Przy wyłączonym <a href="#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR</a> wybierz poziom <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA od 1 do 4 lub wyłącz tę funkcję. Ostrość 0% wyłącza <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS. Jakość cieni można ustawić niezależnie.</p>

#### Wybór ustawień obrazu

<p><strong>Zalecana kolejność.</strong> Najpierw sprawdź ustawienia okna i docelową liczbę klatek na sekundę. Zmierz czas renderowania klatki w jednej scenie. Zmieniaj osobno rozdzielczość wewnętrzną, filtrowanie i <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a>. Na końcu dostosuj ostrość. Ułatwi to odróżnienie zmian szczegółowości od zmian kontrastu krawędzi.</p>

<p><strong>Jak działa <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA.</strong> Algorytm wykrywa krawędzie na podstawie różnic luminancji. Następnie na podstawie sąsiednich krawędzi i tablic wyszukiwania wylicza wagi mieszania. W ostatnim przebiegu zgodnie z tymi wagami miesza kolory sąsiednich pikseli. Zbyt silne wyostrzanie może ponownie uwydatnić krawędzie.</p>

<p><strong>Ograniczenia porównania.</strong> Na klatce podglądu można ocenić nieruchome szczegóły. Aby sprawdzić płynność ruchu, opóźnienie i sporadyczne spadki wydajności, uruchom poziom. Liczby widoczne na podglądzie nie są wynikami pomiarów Twojego komputera.</p>

#### Monitorowanie i interpretacja wskaźników

<p><strong>Wybór widoku.</strong> Tryb „Tylko FPS” przydaje się, gdy licznik ma być stale widoczny. Widok kompaktowy pokazuje też równomierność wyświetlania klatek. Widok systemowy i szczegółowy ułatwiają porównywanie obciążenia i czasów przetwarzania. Wykres „Odstępy między klatkami” pokazuje zmiany czasu wyświetlania kolejnych klatek.</p>

<p><strong>Interpretacja wartości.</strong> Przy stałych 60 kl./s na jedną klatkę przypada około 16,7 ms, a przy 30 kl./s około 33,3 ms. Skoki na wykresie oznaczają dłuższy czas klatki. Wskaźnik 1% low pomaga zauważyć sporadyczne spadki płynności niewidoczne w średniej.</p>

<p><strong>Podgląd i pomiar.</strong> Launcher wyświetla przykładowe wartości, aby ułatwić ustawienie położenia i rozmiaru. Rzeczywiste wyniki pomiarów pojawiają się podczas gry. Porównuj tę samą scenę w podobnych warunkach i zmieniaj tylko jedno ustawienie naraz.</p>

<p>Jeśli licznik zasłania minimapę, w nakładce otwórz „Ekran”. W sekcji „Monitorowanie” przesuń licznik w poziomie lub w pionie albo zmień jego rozmiar (75–150%). Aby ukryć licznik, wybierz „Wył.”.</p>
</details>

<details open><summary><strong>🔊 Kanały dźwięku i ustawienia poszczególnych profili</strong></summary>

#### Dźwięk, odsłuch i synchronizacja

<p><strong>Wyjście.</strong> W trybie „Auto” gra korzysta z domyślnego wyjścia dźwięku systemu <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Jeśli po podłączeniu słuchawek zmieni się urządzenie domyślne, dźwięk przełączy się bez ponownego uruchamiania gry. Ikona oznacza typ urządzenia. Aby na stałe wybrać wyjście, wskaż jego nazwę. Strzałki odświeżają listę.</p>

<p><strong>Poziomy głośności.</strong> Głośność ogólna wpływa na wszystkie dźwięki. Efekty, dialogi i muzykę możesz regulować osobno. Jeśli głośność ogólna wynosi zero, zwiększenie głośności jednej kategorii nie przywróci dźwięku. Po odłączeniu słuchawek sprawdź wyjście dźwięku gry i ustawienie wyciszenia w mikserze głośności. Stan wyciszenia może być inny dla każdego wyjścia.</p>

<p><strong>Podgląd.</strong> Użyj przycisków z ikoną głośnika, aby porównać kategorie. W rosyjskim interfejsie próbka głosu jest po rosyjsku. We wszystkich pozostałych językach interfejsu usłyszysz próbkę po angielsku. Odsłuch nie zmienia języka gry. Ścieżka dźwiękowa filmu może już zawierać zmiksowane dialogi, muzykę i efekty.</p>

<p><strong>Synchronizacja.</strong> Przesunięcie określa różnicę w czasie między dźwiękiem a obrazem w milisekundach. Wprowadzaj niewielkie zmiany i porównuj to samo zdarzenie. Sprawdź synchronizację ponownie po zmianie urządzenia wyjściowego. <a href="#muzyka-w-menu">Muzyka w menu</a> ma osobną regulację głośności. Wyciszenie odtwarzacza nie zatrzymuje utworu.</p>

#### Ustawienia gry na PC

<p>W sekcji „<strong>Ekran</strong>” wybierasz monitor, na którym pojawi się okno gry. Urządzenie renderujące tworzy klatki. Rozdzielczość renderowania określa ich rozmiar przed wyświetleniem.</p>

<p><strong>Ekran i grafika.</strong> W sekcji „Ekran” ustawisz tryb okna, liczbę klatek na sekundę, pole widzenia i kolory. W sekcji „Grafika” dostosujesz rozdzielczość renderowania, filtrowanie tekstur, wygładzanie krawędzi i wyostrzanie.</p>

<p><strong>Sterowanie.</strong> Przypisz akcje do klawiszy, przycisków myszy i obrotów kółka. Wybierz układ kontrolera i dostosuj drążki oraz wibracje. Podpowiedzi odpowiadają wybranemu urządzeniu i przypisaniom. Wibracje zależą od sprzętu i rodzaju połączenia.</p>

<p><strong>Edytor HUD.</strong> Wybierz tryb i scenę. W podglądzie możesz przeciągać elementy, zmieniać ich rozmiar oraz je pokazywać lub ukrywać. Oznacz gwiazdką często używane elementy i porównaj swój układ z oryginalnym.</p>

<p><strong>Dźwięk i monitorowanie wydajności.</strong> Ustaw głośność ogólną i poziomy poszczególnych kategorii dźwięku. Wybierz prosty licznik FPS lub szczegółowe dane o czasie renderowania klatek. W podglądzie możesz przesunąć panel i zmienić jego rozmiar.</p>

<p><strong>Profile.</strong> Każdy gracz ma własne ustawienia, zapisy gry, lokalne trofea i statystyki. Aby je przenieść, wyeksportuj profil. Modyfikatory rozgrywki mogą wpływać na postępy, więc najpierw wykonaj kopię zapasową profilu.</p>
</details>

<details open><summary><strong>🎮 Przypisania i podpowiedzi dla urządzeń</strong></summary>

#### Skrót nakładki i urządzenie wejściowe

<p>W sekcji „Sterowanie” wybierz urządzenie, rozwiń sekcję „Przycisk otwierania i zamykania nakładki” i wybierz „Otwórz / zamknij”. Naciśnij nowy klawisz lub przycisk kontrolera.</p>

<p>Do otwierania i zamykania nakładki nie można przypisać osi drążków, kółka ani przycisków myszy. Wybierz wolny przycisk, aby nie otworzyć nakładki przypadkiem podczas gry.</p>

<p>Jeśli skrót nie działa, sprawdź źródło sygnału wejściowego. Klawiatura, pad i urządzenie niestandardowe mają osobne przypisania. Ikona obok skrótu przywraca domyślne przypisanie.</p>

#### Akcje, przypisania i ikony

<p>W sekcji „Sterowanie” wyszukaj akcję po nazwie. Klawiatura i mysz, pad oraz urządzenie niestandardowe mogą mieć różne przypisania. Korzystając z poradnika, kieruj się nazwą akcji.</p>

<p>Ikona obok akcji „Pauza” pokazuje przypisanie dla wybranego źródła. Zmiana zestawu ikon wpływa na wygląd podpowiedzi. Wybierz akcję, aby zmienić przypisanie.</p>

<p>Jeśli podpowiedź się różni, sprawdź profil i ostatnie urządzenie używane w trybie „Auto”. Porównaj przypisanie w sekcji „Sterowanie” z podpowiedzią w HUD. Nakładka ma osobną akcję „Otwórz / zamknij”.</p>
</details>

<details open><summary><strong>🧩 Urządzenia wejściowe, HUD i podpowiedzi przycisków</strong></summary>

#### Klawiatura, mysz i podpowiedzi

<p><strong>Zmiana przypisań.</strong> Wybierz urządzenie wejściowe i czynność, a następnie naciśnij wybrany klawisz lub przycisk. Aby przypisać przewijanie, obróć kółko myszy. Oba kierunki mają wspólne przypisanie. Kliknięcie kółkiem jest osobnym poleceniem. Po zmianach sprawdź, czy powiązane czynności nadal są dostępne.</p>

<p><strong>Działanie w zależności od sytuacji.</strong> Krótkie naciśnięcie i przytrzymanie przycisku mogą wywołać różne akcje. Na przykład czas naciśnięcia decyduje o przeładowaniu broni lub interakcji. Na klawiaturze możesz przypisać osobny klawisz do przyjęcia pozycji leżącej.</p>

<p><strong>Etykiety.</strong> Podpowiedzi odpowiadają aktywnemu układowi. Jeśli widzisz inny symbol niż oczekiwany, sprawdź profil, urządzenie wejściowe i zapisane zmiany. Rozmiar ikon HUD nie wpływa na przypisania akcji.</p>

<p>Tryb „Auto” przełącza sterowanie na aktywne urządzenie. Naciśnij klawisz lub porusz myszą, a potem naciśnij przycisk pada lub porusz drążkiem. Obserwuj podpowiedzi. Ruchy z różnych urządzeń się nie sumują. W przypadku nietypowego kontrolera wybierz „Urządzenie niestandardowe” i przypisz przyciski oraz oba kierunki każdej osi.</p>

<p>W nakładce rozwiń widok konsoli z przodu lub z tyłu. Kliknij podświetlony obszar, aby przejść do grupy czynności. Aby przywrócić pojedyncze zmienione przypisanie, kliknij jego wiersz prawym przyciskiem myszy i wybierz „Resetuj przypisanie”.</p>

#### Kontroler, drążki, sterowanie ruchem i wibracje

<p><strong>Układ.</strong> Ustawienia <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station, <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box i <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console zmieniają symbole przycisków. Wybrany kolor wskazuje stan połączenia i dostępne funkcje. Naciśnięcie przycisku podświetla przypisane do niego akcje, a schemat pokazuje ruch drążków.</p>

| Zestaw symboli | Przykłady |
| --- | --- |
| <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station | <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualShock 3, DualShock 4, DualSense |
| <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box | <picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360, Xbox One, Xbox Series |
| <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console | <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Switch Pro, Joy-Con (L/R), <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U Pro Controller |

<p><strong>Informacje o urządzeniu.</strong> Aby wybrać aktywny kontroler, launcher korzysta z biblioteki <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL</a>. Odczytuje identyfikator i rodzinę urządzenia, typ połączenia oraz informacje o obsłudze wibracji i żyroskopu. Diagnostyka wykorzystuje wartości osi i stany przycisków. Test żyroskopu mierzy prędkość kątową wokół trzech osi. Odczyty są przetwarzane na komputerze gracza.</p>

<p><strong>Testy urządzeń wejściowych.</strong> W sekcji „Sterowanie” wybierz podłączony kontroler. Wybierz „Przetestuj drążki”, gdy drążki są w położeniu spoczynkowym, a następnie poruszaj nimi w pełnym zakresie. Jeśli dostępna jest opcja „Przetestuj żyroskop”, sprawdź odczyty przy nieruchomym kontrolerze, a następnie go przechyl. Zmiana układu przycisków nie doda brakującego czujnika.</p>

<p><strong>Wibracje.</strong> Pozostaw okno launchera aktywne. Włącz wibracje, wybierz niewielką siłę większą od zera i raz uruchom „Przetestuj wibracje”. Poczekaj, aż przycisk będzie ponownie dostępny. Jeśli zniknie po zmianie połączenia, sprawdź, czy nowe połączenie zgłasza obsługę wibracji. Porównaj test z konkretnym zdarzeniem w grze i <a href="../SUPPORT.md#sprawdzanie-kontrolera">zgłoś oba wyniki osobno</a>. Ustawienie siły dotyczy lokalnych zdarzeń w grze. Obsługa silników i efektów zależy od kontrolera i sposobu połączenia.</p>

<p>Nazwy oznaczają rodziny układów. Dostępność osi, przycisków i czujników zależy od wykrywania urządzeń przez <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows i <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL. <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U Pro Controller wymaga zgodnego sterownika lub adaptera. Pojedynczy <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con</a> ma tylko jeden drążek. Użyj pary wykrywanej jako jeden pad.</p>

#### Edytor HUD, ulubione i ustawienia wstępne

<p><strong>Wybór sceny.</strong> Wybierz tryb „Operacje”, „Próby czasowe” lub „Wrogowie”. Kliknij miniaturę lub użyj strzałek. W widoku porównania obok Twojego układu widać oryginalną klatkę. Zmiana podglądu nie uruchamia misji ani nie odblokowuje jej w profilu.</p>

<p><strong>Katalog.</strong> Wyszukaj element po nazwie. Gwiazdka oznacza ulubione, a ikona oka steruje widocznością w grze. Po usunięciu z ulubionych element pozostaje w pełnym katalogu i zachowuje ustawienie widoczności.</p>

<p>Znacznik eliminacji możesz włączać i wyłączać niezależnie. Aby przesunąć oba znaczniki, przesuń element „Znacznik trafienia”. Położenie i skalę wskaźnika postawy możesz ustawić osobno.</p>

<p><strong>Edycja na podglądzie.</strong> Wybierz element, przesuń go i dostosuj jego rozmiar. Siatka i widok pełnoekranowy ułatwiają precyzyjne rozmieszczenie. Zwiń panel narzędzi lub przeciągnij go za nagłówek poza edytowany obszar.</p>

<p><strong>Podpowiedzi i przyciski.</strong> Sprawdź rozmiar i krycie przycisków, komunikaty o interakcjach i podpowiedź pomijania filmu. Porównaj krótkie i długie etykiety. Niektóre komunikaty pojawiają się tylko podczas określonych zdarzeń, nawet jeśli ich widoczność jest włączona.</p>

<p><strong>Zapisywanie układu.</strong> Nadaj układowi nazwę i ponownie otwórz edytor HUD w tym samym profilu. Sprawdź nazwę zestawu, ulubione elementy i położenie pływającego panelu. Jeśli launcher nie może potwierdzić zapisu, przed ponowną próbą sprawdź wybrany profil. Zachowaj poprzedni zestaw, dopóki nie ustalisz, który układ jest aktywny. Przed resetowaniem sprawdź, który zestaw jest wybrany.</p>

#### Zdarzenia HUD i pomijanie filmów

<p><strong>Podpowiedzi.</strong> Ikona akcji odpowiada przypisaniu w bieżącym układzie sterowania. Zmień jej położenie w odpowiedniej grupie HUD. Przy zmianie skali zostaw miejsce na długie nazwy, liczby i symbole klawiszy. Sprawdź układ w różnych trybach gry.</p>

<p><strong>Elementy wyświetlane tymczasowo.</strong> Informacje o zmianach wyposażenia, ostrzeżenia i podpowiedzi dotyczące interakcji pojawiają się w odpowiednich momentach gry. Włączenie elementu pozwala go wyświetlić po wystąpieniu danego zdarzenia. W edytorze przykład może być stale widoczny, aby ułatwić ustawienie pozycji.</p>

<p>W wersji 1.02 celownik lub znacznik trafienia na chwilę zmienia kolor na czerwony, gdy gra zaliczy ci eliminację przeciwnika. Samo trafienie nie wywołuje tego błysku.</p>

<p>Po zmianie postawy przez około sekundę widać sylwetkę postaci i ikonę przypisanego przycisku. Sylwetka przedstawia nową postawę i może wyglądać inaczej u różnych postaci.</p>

<p>Po zmianie broni przez około dwie sekundy widać oba pola broni. Aktualnie używana broń jest podświetlona.</p>

<p><strong>Filmy.</strong> Aby pominąć bieżącą sekwencję, przytrzymaj wskazany przycisk do wypełnienia pierścienia. Wcześniejsze zwolnienie przycisku anuluje odliczanie. Ponowne przytrzymanie przywraca ukrytą podpowiedź.</p>
</details>

## Dlaczego brakuje niektórych statystyk

Kreska może oznaczać brak zapisanej wartości. Starszy zapis gry mógł powstać przed dodaniem licznika. Data importu nie zastępuje brakującego znacznika czasu. Nie dodawaj wartości składowych do sumy, którą opisują.

[Przeczytaj o danych i połączeniach sieciowych](TECHNOLOGY.md#dane-lokalne-i-dostęp-do-sieci) · [Zgłoś błąd w dokumentacji](../CONTRIBUTING.md)

---

[Pierwsze kroki](../README.md#pierwsze-kroki) · [Zarządzaj profilami](Profiles.md) · [Śledź trofea](Profiles.md#lokalne-trofea)

[Zgłoszenie dotyczące sterowania i urządzeń](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml)

---

<sub>[↑ Wróć do ustawień gracza](README.md#ustawienia-gracza) · [Wszystkie poradniki](README.md) · [Uzyskaj pomoc](../SUPPORT.md#rozwiązania-według-objawów)</sub>
