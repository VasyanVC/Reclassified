# От копии игры для PS Vita до первого запуска

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Выберите язык</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="Installation.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Installation.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Installation.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Installation.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Installation.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Installation.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Installation.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Installation.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#с-чего-начать"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Все руководства</a> › <a href="README.md#первый-запуск">🎮 Первый запуск</a></sub></p>

📦 [Windows x64 · 0.0.1](https://github.com/VasyanVC/Reclassified/releases) · [src · 0.0.2](https://github.com/VasyanVC/Reclassified/tree/main/src) · [Исходный код и сборка](../../../src/BUILD.txt) · [GPL-3.0-only](../../../LICENSE)

<details>
<summary>🔧 0.0.2 · RecompLauncher Easy Setup · Список файлов и сборка</summary>

Исходники лаунчера, рекомпилятора и среды выполнения доступны в src. Для полной сборки нужны отдельные зависимости и локальные файлы. Игра, прошивка и ключи в репозиторий не входят.

Для локальной сборки предварительной версии 0.0.2 нужен и исходный ZIP версии 0.0.1 для Windows. Из него берутся ресурсы и готовые исполняемые модули.

В [RecompLauncher](https://recomplauncher.com/sdk) откройте **Easy Setup** для Reclassified 0.0.2 и выберите папку с основной игрой. По желанию укажите отдельную папку обновления 1.02 того же региона и официальное системное ПО PS Vita 3.74. Подойдёт оригинальный файл PUP или проверенная папка системного ПО.

Во время подготовки RecompLauncher один раз импортирует выбранные файлы. Дождитесь подтверждения и нажмите "**Play**", чтобы открыть Reclassified. Если вы пропустили системное ПО, добавьте его в Reclassified. Подготовьте шейдеры и запустите игру.

Для прямого запуска достаточно открыть Reclassified.exe. Устанавливать RecompLauncher не нужно. При прямом запуске или после выбора "**Skip Easy Setup**" импортируйте файлы вручную в разделе "Подготовка игры". Указывать папку установки RecompLauncher в Reclassified не нужно.

**Если Play сообщает, что игра уже запущена**, закройте другое окно Reclassified и повторите попытку. В новой библиотеке без обновления будет установлена версия 1.00. Если для этого региона уже установлено обновление 1.02, повторный импорт только основной игры его сохранит.

Сохраните всю папку Reclassified. Не удаляйте папку `Data` при прямом запуске или `recompdata` при запуске через [RecompLauncher](https://recomplauncher.com/sdk). Профили между ними автоматически не переносятся.

Проверка в каталоге [RecompLauncher](https://recomplauncher.com/sdk) пока не подтверждена.

📄 [recomplauncher.json](../../../src/recomplauncher.json) · [src/NOTICE.txt](../../../src/NOTICE.txt)

</details>

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Связанные темы в справке лаунчера</strong></summary>

Откройте "Информацию" в лаунчере и выберите раздел или перейдите сразу к нужной теме по ссылке ниже.

- 🚀 **<a href="../../../docs/guide/ru.md#01-обзор-и-первые-шаги">01 Обзор и первые шаги</a>** — <a href="../../../docs/guide/ru.md#до-первого-запуска">До первого запуска</a>
- 📦 **<a href="../../../docs/guide/ru.md#03-подготовка-и-запуск">03 Подготовка и запуск</a>** — <a href="../../../docs/guide/ru.md#первый-запуск-и-персонализация">Первый запуск и персонализация</a> · <a href="../../../docs/guide/ru.md#ваша-копия-игры-и-системное-по">Ваша копия игры и системное ПО</a> · <a href="../../../docs/guide/ru.md#загрузка-и-установка-системного-по">Загрузка и установка системного ПО</a> · <a href="../../../docs/guide/ru.md#шейдеры-кэш-и-готовность-к-запуску">Шейдеры, кэш и готовность к запуску</a>

</details>

> [!IMPORTANT]
> Руководство относится к сборке лаунчера для <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. В ZIP-архиве документации нет установщика. Нужны ваша законно приобретённая копия оригинальной игры для <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita и [официальное системное ПО](#4-подготовьте-системное-по). Если устанавливаете обновление, сверьте код игры с кодом базового издания.<br>[Выпуски](https://github.com/VasyanVC/Reclassified/releases) · **Reclassified 0.0.1 · Windows x64**

[Получите контрольный список для вашего издания](Setup.md) · [Выберите метод импорта](Setup.md#способы-импорта) · [Сообщить о проблеме с установкой](../SUPPORT.md#ошибки-при-настройке)

[Требования](#требования) · [Первый запуск](#первый-запуск) · [Импорт](#3-импортируйте-игру) · [Системное ПО](#4-подготовьте-системное-по) · [Следующий запуск](#повторный-запуск) · [Обновления](#обновления)

[Автономный контрольный список и проверка файлов](Setup.md#составьте-инструкцию-для-своего-издания)

## Требования

Разработчик проверил игру на нескольких конфигурациях ПК. На всех она работала. Контрольные замеры для <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows проводились на ПК с 16 ГБ оперативной памяти.

🔎 **[8 ГБ ОЗУ](ROADMAP.md#4-замерить-производительность-на-пк-с-8-гб-озу)** · Проверка на ПК с 8 ГБ оперативной памяти ещё не проводилась. Объём видеопамяти учитывается отдельно.

| Пункт | Условия для текущей сборки |
| --- | --- |
| Система | <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. В справке лаунчера рекомендуется <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 с последними обновлениями. |
| Лаунчер | **В комплекте** · <a href="https://dotnet.microsoft.com/"><picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> · <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> · <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python</a> · <picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip |
| Графика | <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan через <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU. Минимальные требования к видеокарте и объёму видеопамяти ещё уточняются. |
| Игра | Ваша копия поддерживаемого издания для <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita версии 1.00. Для обычной игры достаточно базовой версии. Для [тренировки без сети](Profiles.md#тренировка-без-сети-и-локальные-рекорды) нужно официальное обновление 1.02 с тем же кодом игры. |
| Системное ПО | Официальное системное ПО <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita. Планируется поддержка версии 3.74 и новее. Текущая сборка принимает только 3.74. |
| Импорт | Папка с игрой или отдельный файл PKG. Для архивов ZIP, 7z и RAR в переносимую сборку включён <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a>. |

### Сравнение с вашим ПК

Тестовый ноутбук работает под управлением <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro. В нём установлены <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, 16 ГБ ОЗУ и два графических процессора. Перед сравнением частоты кадров проверьте, какой из них использовала игра.

| Ваша конфигурация | Ближайшие условия теста | Что проверить |
| --- | --- | --- |
| 🔋 Встроенная графика <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon, питание от батареи | [Начало десяти миссий](Performance.md#тесты-кампании-на-radeon) | Сравнивайте одну миссию при одинаковом режиме питания. |
| 🔌 Встроенная графика <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon, питание от сети | [Миссии 1 и 7](Performance.md#повторные-тесты-при-питании-от-сети) | Сравнивайте запуски в пределах одной строки. В тесте от батареи за основу взяли другой результат. |
| 💻 <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GeForce RTX 4060 Laptop GPU · 8 GB VRAM | [Операция 1](Performance.md#операция-1) | В этом более раннем тесте использовались другая сборка и другой интервал замера. |
| 🔎 8 ГБ ОЗУ | [Проверка на оборудовании ещё впереди](ROADMAP.md#4-замерить-производительность-на-пк-с-8-гб-озу) | Планируется тест на четырёхъядерном процессоре с восемью потоками и видеокарте с 4 ГБ видеопамяти. Оценки FPS пока нет. |

<sub>Другая конфигурация? [Сравните два запуска на своём ПК](Comparison.md#сравнить-два-запуска) в одной миссии с одинаковыми настройками и режимом питания.</sub>

### Платформы

[🗺️ Этапы разработки](ROADMAP.md#порядок-переноса-на-платформы) · [📊 Результаты тестов в <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](Performance.md) · [🛟 Помощь с установкой](../SUPPORT.md#ошибки-при-настройке)

| Платформа | Доступность |
| --- | --- |
| <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Windows x64** | 0.0.1 · Рекомендуется <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11. Планируется обеспечить совместимость с <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10 22H2. |
| <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Linux x86‑64** | Эту версию планируем разрабатывать одновременно с портом на <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android и модификациями. Первые тесты планируем провести в <picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS с <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. Работа через <picture><img src="../../../docs/marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine и <picture><img src="../../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Proton не проверена. |
| <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Android** | [Эту версию планируем разрабатывать одновременно с портом на <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux и модификациями](ROADMAP.md#11-спланировать-перенос-на-android). Поддерживаемые устройства и минимальные требования пока не определены. |
| <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**macOS · Apple Silicon** | На следующем этапе планируется порт с интеграцией Vita Sync. Начнём с <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mac на M1 с <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal. Версии для Mac с процессорами <picture><img src="../../../docs/marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel в текущих планах нет. |
| <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Nintendo Switch** | После <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS планируется порт на оригинальную консоль. Для отображения подсказок с кнопками <picture><img src="../../../docs/marks/nintendo.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo на ПК консольная сборка не нужна. |
| <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Wii U** | [Под вопросом](ROADMAP.md#возможный-порт-на-wii-u). Возможность переноса рассмотрим после этапа <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch. |

<details open><summary><strong>🖥️ Конфигурация <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows и время кадра</strong></summary>

#### Платформы и системные требования

31 декабря 2026 года вышла первая версия <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> для <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 — 0.0.1. Рекомендуется <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 11 x64. Совместимость с <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 10 22H2 пока не подтверждена. Нужна видеокарта с драйвером <picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. Проверки на чистой <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 10 и на ПК с 8 ГБ ОЗУ ещё предстоят.

<p>На первом этапе мы планируем работать над версиями для <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux x86‑64 и <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android и параллельно разрабатывать модификации.</p>

<p>На следующем этапе планируем перенести игру на <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS и добавить интеграцию с Vita Sync. Затем планируем перенести игру на <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a> первого поколения. После этого, возможно, появится версия для <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U.</p>

<p>Мультиплеер пока недоступен. Релиз запланирован на 2027 год.</p>

[Этапы разработки](ROADMAP.md#порядок-переноса-на-платформы) · [Мультиплеер](ROADMAP.md#мультиплеер)

В разделе Assets на странице <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a> выберите <code>Reclassified-0.0.1-Windows-x64.zip</code>. В архивах Source code нет готового к запуску лаунчера.

<p>Конфигурации для будущих версий — ориентиры для испытаний. Минимальные требования, частота кадров и даты выпуска пока не подтверждены. Не покупайте оборудование только на основании этих оценок.</p>

<p><strong>Этап 1.</strong> На <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux проверим сборку шейдеров, звук и управление, а время кадра сравним с <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows в одной и той же миссии. На <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android начнём с проверки запуска и стабильности в длительной игре. Список поддерживаемых устройств пока не определён.</p>

<p><strong>Этап 2.</strong> На <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS сравним работу <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal на устройствах с 8 и 16 ГБ объединённой памяти. Для <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita Sync предстоит проверить перенос прогресса между устройствами и поведение при конфликте сохранений.</p>

<p><strong>Этап 3.</strong> На первой <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch сравним портативный режим и игру на телевизоре. Проверим расход памяти, качество изображения и отклик управления. Решение о версии для <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U примем после этого этапа.</p>

#### Windows — какой компьютер выбрать

<p>Рекомендуем <a href="https://www.microsoft.com/windows/windows-11"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 x64</a>. Целевая версия <a href="https://learn.microsoft.com/en-us/windows/release-health/status-windows-10-22H2"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10</a> — 22H2 x64. Открытие меню ещё не проверяет вывод изображения в игре.</p>

В архив включены <picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET, <picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2, <picture><img src="../../../docs/marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python и <picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip. Отдельно устанавливать их не нужно. Нужны <picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 и совместимый драйвер <picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. Проверены только отдельные конфигурации.

<p>Текущие замеры в <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows выполнены на ПК с 16 ГБ ОЗУ. Проверка с 8 ГБ ещё впереди. Видеопамять учитывается отдельно.</p>

<p>Конфигурация тестового ноутбука — <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro, <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Ryzen 5 7535HS, 16 ГБ оперативной памяти и <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NVIDIA GeForce RTX 4060 Laptop GPU с 8 ГБ видеопамяти.</p>

<p>Для проверки более слабого ПК ориентируемся на 4 ядра и 8 потоков, 8 ГБ оперативной памяти и 4 ГБ видеопамяти. Стабильные 30 или 60 FPS на таком ПК пока не подтверждены.</p>

<p>На диске учитывайте распакованную игру, обновление, системное ПО, кэш шейдеров и профили. При импорте архив и извлечённые файлы могут одновременно занимать место. Проверьте свободное место до распаковки.</p>

#### Производительность и время кадра

<p>Начните с 30 FPS и невысокого разрешения рендера. На один кадр при 30 FPS отводится около 33,3 мс, при 60 FPS — 16,7 мс. Среднее значение FPS может скрывать редкие задержки.</p>

<p>В «Мониторинге» выберите «Ритм кадров». Пройдите один и тот же участок дважды после подготовки шейдеров. Не меняйте режим питания, разрешение и настройки вертикальной синхронизации между проходами.</p>

<p>Если частота кадров падает, сначала снизьте разрешение рендера на одну ступень. Затем отдельно проверьте сглаживание. Если разницы нет, верните качество и проверьте фоновые задачи и режим питания.</p>
</details>

<details open><summary><strong>🗓️ Планы по платформам и возможные порты</strong></summary>

#### Linux — план испытаний

<p>Для первых проверок предлагаем <a href="https://ubuntu.com/about/release-cycle"><picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS</a> x86‑64, 16 ГБ оперативной памяти и видеокарту с драйвером <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. Это ориентир для сравнения с <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Поддержку других дистрибутивов будем проверять отдельно.</p>

<p>Планируем сохранить <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> и <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. Отдельно проверим <a href="https://docs.mesa3d.org/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mesa</a> и драйверы производителя. В программу испытаний входят компиляция шейдеров, звук, ввод и стабильность времени кадра.</p>

<p>Потребуется адаптировать окно лаунчера, пути к профилям и блокировку файлов. Запуск через <picture><img src="../../../docs/marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine и <picture><img src="../../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Proton пока не проверяли.</p>

#### Android

<p>Работа над <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android запланирована параллельно с <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux и модификациями. Пока нет ни сборки, ни списка совместимых устройств.</p>

#### macOS и Apple Silicon

<p>Первый ориентир для испытаний — <a href="https://support.apple.com/en-us/111883"><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MacBook Air (M1, 2020)</a> с <a href="https://support.apple.com/en-sg/120282"><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS Sequoia 15</a>. Планируем сравнить модели с 8 и 16 ГБ объединённой памяти. Начать хотим с 16 ГБ. Минимальную версию <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS определим после тестов.</p>

<p>Для нативного запуска на <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apple Silicon нужна сборка <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM64. Планируем использовать <a href="https://developer.apple.com/metal/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal</a> и переводить шейдеры из <a href="https://www.khronos.org/spirv/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V</a> в <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal Shading Language. Не переносите кэш шейдеров из <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.</p>

<p>Центральный и графический процессоры используют общую память. Проверим загрузку текстур, расход памяти и плавность после прогрева ноутбука. Поддержка Mac с процессорами <picture><img src="../../../docs/marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel пока не заявлена.</p>

<p>Одновременно с переносом на <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS планируем добавить синхронизацию через Vita Sync. Сейчас эта функция недоступна.</p>

#### Оригинальная Nintendo Switch

<p>После этапа <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS планируем перенести игру на <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a> первого поколения. Сборка для консоли пока недоступна. Требования к системному ПО, объём свободного места и целевую частоту кадров уточним после испытаний.</p>

<p>Предстоит оценить доступную память, возможности графической подсистемы и устройств ввода, затем сравнить портативный режим и режим ТВ. Совместимость пока не подтверждена.</p>

<p>Раскладка <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console относится к подсказкам на ПК. Если вы подключили <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con или <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Pro Controller к компьютеру, продолжайте пользоваться компьютерной версией.</p>

#### Wii U

<p>Возможность переноса на <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U можем рассмотреть после этапа <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch. Работы пока не запланированы.</p>
</details>

## Первый запуск

### 📦 Переносимая сборка 0.0.1

Распакуйте архив целиком в папку, доступную для записи. Откройте <code>Reclassified.exe</code> рядом с папкой <code>App</code>. ZIP с исходным кодом на <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub</a> не содержит готовый к запуску лаунчер.

Профили, сохранения, настройки, библиотека и кэш шейдеров по умолчанию находятся в папке <code>Data</code>. Перед переносом закройте игру и лаунчер. Скопируйте всю папку Reclassified и сохраните исходную копию, пока не проверите прогресс на новом месте.

👤 [Перенос профиля](Profiles.md) · 🛟 [Помощь при запуске](../SUPPORT.md) · [Файлы игры](#3-импортируйте-игру) · [Системное ПО](#4-подготовьте-системное-по) · [Шейдеры и запуск](#5-проверьте-файлы-и-запустите-игру)

1. **Создайте профиль.** Выберите аватар и язык интерфейса. Ник должен содержать 10–24 символа без пробелов. Допустимы только латинские буквы (A–Z, a–z), цифры (0–9) и знаки `! ? . _ -`. Нужны хотя бы одна заглавная буква, одна цифра и один из этих знаков. Мастер сохраняет пройденные этапы, поэтому [прерванную настройку можно продолжить](Profiles.md#продолжить-настройку-профиля).

   Заголовки окон выбора файлов и папок соответствуют языку лаунчера. Стандартные кнопки, например «Открыть» и «Отмена», отображаются на языке <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, который может отличаться.
2. Для первого профиля уже настроены экран, графика, звук, управление и HUD. У первого профиля есть флажок "<strong>Сразу к подготовке игры</strong>". По умолчанию он снят. Нажмите "Далее", чтобы просмотреть и при желании изменить готовые настройки на шагах 2–6. Чтобы перейти к шагу 7 с теми же настройками, сначала поставьте галочку.
3. **Откройте раздел «Подготовка игры».** Выберите игру и системное ПО в любом порядке. Сверьте распознанный код игры, выберите доступный язык и нажмите «Проверить и применить». При начальной настройке кнопка «Далее» тоже применяет выбранные параметры.
4. **Завершите создание профиля.** Нажмите «Далее», просмотрите разделы «Читы» и «Информация», затем нажмите «Создать профиль».
5. **Подготовьте шейдеры.** Если на главном экране под кнопкой «Играть» появится соответствующий запрос, выберите «Компиляция шейдеров». После обновления драйвера или сброса кэша компиляцию может потребоваться повторить.
6. **Проверьте активный профиль и издание.** [Если кнопка «Играть» недоступна](../SUPPORT.md#почему-кнопка-играть-недоступна), проверьте обе строки подготовки под ней.

### С чего начать подготовку

<details><summary>У меня есть папка, PKG или архив</summary>

Для нового издания выберите базовую игру и при желании соответствующее региональное обновление. Файлы можно выбирать в любом порядке. Если выбран PUP, лаунчер сначала установит системное ПО. Базовая игра устанавливается до обновления. Для тренировки нужна версия 1.02 того же издания.

Если оно уже установлено, [переключитесь на него без повторного импорта](#5-проверьте-файлы-и-запустите-игру). Для папки выберите каталог, в котором находится <code>sce_sys</code>. Отдельный PKG не нужно упаковывать в ZIP. В одном архиве допустимо только одно издание — базовая игра, её обновление или оба компонента. [Проверьте структуру и ограничения](#3-импортируйте-игру).

Чтобы импортировать игру и обновление вместе, выберите папку с <code>app0</code> и <code>patch0</code>. Идентификаторы игры (Title ID) должны совпадать. Если для этого издания уже установлено обновление 1.02, повторный импорт <code>app0</code> его сохранит. Чтобы отдельно запустить 1.00, распакуйте ZIP в новую пустую папку и импортируйте туда только <code>app0</code>. Он должен совпадать. Перед сменой версии закройте игру и сохраните резервную копию рабочей папки [<picture><img src="../../../docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md).

> В версии 0.0.2 нажмите «Папка» в разделе «Подготовка игры». Выберите общую папку одного издания. Лаунчер определит игру, обновление, регион и версии по файлам `sce_sys/param.sfo` во вложенных папках. Для версии 1.00 достаточно базовой игры. После подтверждения импорта игра сохранена в библиотеке. Для запуска ваша оригинальная копия больше не нужна. Вы можете удалить исходные файлы или образ игры за пределами установки. Оставьте резервную копию для переустановки. Сохраните всю папку Reclassified. Не удаляйте папку Data при прямом запуске или recompdata при запуске через RecompLauncher.
>
> `app/PCSB00232` + `patch/PCSB00232`

</details>

<details><summary>У меня есть резервная копия или только обновление</summary>

Сохраните резервную копию Content Manager для восстановления. Лаунчер не может импортировать её напрямую. Для обновления 1.02 нужна базовая игра 1.00 с тем же кодом. [Определите издание](Editions.md) · [Проверьте требования к копии игры](#2-подготовьте-личную-копию).

</details>

<details><summary>Игра у меня есть, но нужно системное ПО <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita</summary>

При первой установке скачайте системное ПО <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PS Vita</a> 3.74 с сайта <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> или выберите оригинальный файл PUP. В 0.0.2 кнопка "Папка 3.74" нужна, только если у вас уже есть распакованное ПО из прежней установки. Лаунчер проверяет размер и SHA-256 файла PUP или файл версии и два модуля в папке.

</details>

## 1 Определите своё издание

[Сравнить коды игр и доступные языки](Editions.md)

Найдите код игры на картридже или в метаданных установленного приложения. В обеих папках код должен совпадать. Базовая версия — 1.00, поддерживаемое необязательное обновление — 1.02. Одного обновления для запуска недостаточно. Сначала выберите издание по коду, затем язык. Хотя PCSB00213 и PCSB00232 выпущены в Европе, наборы языков у них разные.

## 2 Подготовьте личную копию

Используйте собственную копию игры. Выберите способ экспорта, разрешённый для вашей системы в вашем регионе. Отдельно сделайте резервную копию сохранений.

- **Резервная копия с консоли.** Если на ПК уже есть Content Manager Assistant, подключите <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita к ПК. Откройте Content Manager → Copy Content → <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita System to PC → Applications, выберите игру, если она есть в списке, и скопируйте её. См. инструкции <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony по [переносу приложений](https://manuals.playstation.net/document/en/psvita/cm/app_pc.html) и [резервному копированию](https://manuals.playstation.net/document/en/psvita/cm/backup_pc.html). Такая копия нужна для восстановления. Лаунчер не поддерживает импорт резервных копий Content Manager.
- **Копия в виде папки.** Если у вас уже есть разрешённый доступ к читаемым файлам игры на <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita, найдите папку игры в `gro0:app` для картриджа или в `ux0:app` для установленной игры. Скопируйте её целиком в новую папку на ПК, сохранив имена и структуру файлов. Если установлено обновление, отдельно скопируйте соответствующую папку из `ux0:patch`. Перед отключением устройства проверьте, что копирование завершено. Структура каталогов <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita описана в [кратком руководстве <picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K](https://vita3k.org/quickstart). Установщик Vita3K и этот лаунчер принимают разные форматы.
- **Готовый пакет.** Если у вас есть совместимый PKG из разрешённого источника, выберите его напрямую. Лаунчер не получает игру, обновления или недостающие лицензии. Зашифрованные резервные копии, неполные копии и изменённые исполняемые файлы могут не пройти проверку. Переименование или упаковка в ZIP не сделает их совместимыми.

Пример для издания <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;США. Выберите каждую папку, непосредственно содержащую `sce_sys`. Храните оригиналы вне библиотеки, в которую лаунчер записывает файлы.

```text
Base/PCSE00097/
  sce_sys/param.sfo
  eboot.bin
  build.psa
  …
Update/PCSE00097/
  sce_sys/param.sfo
  …
```

## 3 Импортируйте игру

Создайте локальный профиль. Откройте «Подготовка игры» и выберите «Папка» или «Пакет». Если базовая игра и обновление хранятся отдельно, начните с любого из них. В общем архиве держите их в разных папках. При смене кода игры предыдущий выбор источника сбрасывается. Лаунчер читает локальные метаданные и проверяет код и версию игры до подтверждения выбора. Базовая версия — 1.00, необязательное обновление — 1.02. Эта проверка не гарантирует соответствия исполняемого файла и всех ресурсов.

Для архивов ZIP, 7z и RAR в переносимую сборку включён <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a>. Допускаются не более одной базовой игры и одного обновления к ней. Если в архиве есть неподдерживаемая версия или вторая игра, лаунчер отклонит весь набор. Модуль импорта отклоняет повторяющиеся пути и зашифрованные записи. **0.0.1** · Вложенные архивы распакуйте отдельно. Самостоятельный файл PKG упаковывать не нужно. **0.0.2** · Поддерживаются два уровня вложенных архивов ZIP, 7z и RAR. Общие ограничения на весь импорт — 16 архивов, 50 000 записей и 8 ГиБ после распаковки.

**Если архив <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR не открывается**, проверьте его в <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip и сверьте код и версию каждого компонента. Теперь лаунчер распознаёт обычные записи <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 с пустыми полями ссылок. Если архив исправен, но лаунчер его отклоняет, [сообщите о проблеме с установкой](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml). Укажите версию <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip и размер после распаковки. Не публикуйте имена файлов, пути или данные игры.

### Проверка места для распаковки архива

📦 **Перед импортом** · В <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip откройте корневой уровень архива и выделите всё содержимое. Используйте суммарное значение в байтах из столбца «Размер». В столбце «Сжат» показан объём сжатых данных, которого может не хватить для распаковки.

| Что проверить | Предел или требование |
| --- | --- |
| Содержимое архива | Не более 50 000 файлов и папок общим объёмом до 8 ГиБ после распаковки (8 589 934 592 байта). Ограничения не зависят от свободного места на диске. |
| Диск для временных файлов | Нужен объём распакованных данных плюс 256 МиБ. Если после распаковки архив занимает 3 ГиБ, потребуется 3 328 МиБ для временных файлов. |
| Диск с библиотекой | Оставьте дополнительное место для установки игры и обновлений. Если обе папки на одном диске, места должно хватить одновременно для временных файлов и установки. [См. результаты замеров](Performance.md#локальное-хранилище). |

[Рассчитать место для временных файлов на <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](Setup.md#составьте-инструкцию-для-своего-издания) · Выберите Archive и введите только размер распакованных данных в байтах. Для примера выше это `3221225472`. Расчёт не проверяет сам архив и не обращается к вашим дискам.

## 4 Подготовьте системное ПО

Используйте оригинальный файл PUP с сайта <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony без изменений. Сейчас <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified принимает только версию 3.74. Цель проекта — поддержка версии 3.74 и новее. Новые версии планируется добавлять по мере проверки.

| Файл | Результат |
| --- | --- |
| Оригинальный файл PUP версии 3.74 от <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony | Принимается при совпадении заголовка, размера и контрольной суммы <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. Перед установкой лаунчер ещё раз проверяет локальный файл. |
| 📂 **Папка 3.74** · 0.0.2 | Укажите папку 3.74 с распакованным ПО из прежней установки. Если у вас только PUP, выберите сам файл. `Data/Library/firmware/3.74` · `recompdata/Library/firmware/3.74` |
| Более поздний выпуск <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony | Дождитесь сборки лаунчера с явно указанной поддержкой этой версии. Более высокий номер сам по себе не подтверждает совместимость. |
| Старый, модифицированный, неполный или неизвестный PUP | Файл отклоняется. Загрузите оригинал непосредственно с сайта <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Переименование не изменит содержимое файла. |

Для загрузки с сайта <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> нужен интернет. Оригинальный PUP или подготовленную папку 3.74 можно проверить без сети.

**Если лаунчер по-прежнему не находит системное ПО**, не трогайте существующую папку. Лаунчер сверяет запись об установленной версии и два обязательных модуля с тем же списком файлов, который использует среда выполнения. Одного имени папки недостаточно для подтверждения установки. Снова выберите оригинальный PUP или нажмите «Скачать», затем проверьте индикатор системного ПО.

Размер оригинального PUP версии 3.74 — 133 834 240 байт. Для самостоятельной проверки откройте <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell в папке с файлом и выполните следующие команды, подставив фактическое имя файла.

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath .\PSVUPDAT.PUP
```

<picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 · `6EF6DC8DA6DB026F28647713E473486D770087A605C52A8D751BFCA7478386CF`

## 5 Проверьте файлы и запустите игру

[🔒 Кнопка «Играть» заблокирована](../SUPPORT.md#почему-кнопка-играть-недоступна) · [🪟 Пустое окно или чёрный экран](../SUPPORT.md#проблемы-при-запуске-и-чёрный-экран)

1. Выберите язык игры. Нажмите «Проверить и применить», чтобы сохранить изменения, или «Проверить», чтобы проверить текущую установку. Переключаться между установленными изданиями можно без повторного импорта.

   🛠️ **Быстрый запуск** · Лаунчер определяет регион и версию вашей копии и автоматически выбирает готовый исполняемый файл для <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a>. Компилировать код игры на вашем ПК не нужно. Дождитесь окончания импорта. Если лаунчер попросит подготовить шейдеры для вашей видеокарты, сделайте это и нажмите «Играть».
2. Проверьте индикаторы игры и системного ПО. Если выбрали обновление, сверьте издание и версию.
3. Вернитесь в главное меню. Если под кнопкой «Играть» ожидает выполнения «Компиляция шейдеров», запустите её и дождитесь завершения. При смене издания или обновлении видеодрайвера может потребоваться новый кэш шейдеров.
4. Проверьте активный профиль и нажмите «Играть». Если кнопка заблокирована, выполните незавершённый шаг под ней.

**Как сохранить выбор издания.** Если единственное установленное издание отличается от сохранённого, лаунчер может временно показать его. Чтобы закрепить выбор, выберите язык этого издания, даже если он уже выделен, и нажмите «Проверить и применить». При отмене сохранённый выбор не изменится. Если изданий несколько, но ни одно не выбрано, сначала укажите код игры.

Не передавайте другим игру, PUP, сохранения и экспортированные профили. Совпадение контрольных сумм подтверждает только идентичность файлов. Перед отправкой снимка экрана или отчёта скройте личные пути и уведомления.

---

[С чего начать](../README.md#с-чего-начать) · [Первый запуск](#первый-запуск) · [Настроить управление](PLAYER.md#управление)

[Подготовка игры и первый запуск](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml)

### Повторный запуск

Выберите профиль по имени и аватару. Проверьте издание в разделе «Подготовка игры» и нажмите «Играть». Подготовленные файлы можно использовать и для других профилей на этом ПК. После обновления драйвера или смены масштаба рендеринга проверьте, не требуется ли повторная подготовка шейдеров.

**Если кнопка «Играть» недоступна**, прочитайте указание под ней. Чтобы найти исходный пакет или папку с подготовленными файлами, откройте «[Подготовка игры → База данных](Profiles.md#поиск-файлов-в-базе-данных)». В разделе «Информация» можно найти справку по словам «профили», «шейдеры» или «HUD» без запуска браузера.

## Обновления

**Где посмотреть версию?** В заголовке окна и меню профиля указана версия установленной сборки <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified. В разделе «Подготовка игры» показана версия игры и отдельно проверяется системное ПО <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita. Например, если вы играете без необязательного обновления, рядом могут отображаться 3.74 и 1.00.

| Что изменилось | Что проверить |
| --- | --- |
| Сборка <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified | Прямой запуск · Нажмите номер версии в меню профиля, чтобы прочитать примечания к установленной сборке, если они есть. В этой сборке источник для функции «Проверить обновления» не настроен. Перед сменой сборки [экспортируйте каждый профиль игрока](Profiles.md#на-исходном-пк). Через ZIP-архив репозитория обновить лаунчер нельзя. При запуске через RecompLauncher данные хранятся в recompdata, обновлениями управляет RecompLauncher. |
| Базовая игра · 1.00 | [Проверьте код игры](Setup.md#выберите-издание). Если у вас только обновление, сначала импортируйте оригинальную игру. Версия 1.00 не требует обновления. [Проверки игрового процесса](Editions.md#как-читать-результаты) учитываются отдельно. |
| Официальный игровой патч · 1.02 | Сохраните базовую версию 1.00. Сверьте коды игры у обоих пакетов и [импортируйте обновление](#3-импортируйте-игру). Загрузка системного ПО не заменяет обновление игры. |
| Системное ПО <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita · В этой сборке только 3.74 | Для загрузки с сайта <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> нужен интернет. Оригинальный PUP или подготовленную папку 3.74 можно проверить без сети. |
| Графический драйвер | Проверьте готовность шейдеров под кнопкой «Играть». Если требуется подготовка, дождитесь её завершения перед [сравнением производительности](Comparison.md#сравнить-два-запуска). |

<details>
<summary>До и после смены сборки</summary>

**До смены** · Завершите сеанс и вернитесь в лаунчер. Не меняйте предыдущий архив. Экспортируйте новый под другим именем. ZIP-архивы профилей содержат личные данные и не зашифрованы. Не передавайте их другим людям.

**После** · Сверьте активный профиль, код и версию игры. По [контрольному списку профиля](Profiles.md#проверка-результата-переноса) проверьте знакомую контрольную точку, макет HUD и количество полученных трофеев. Если прогресс отличается от ожидаемого, [не записывайте новое сохранение до выяснения причины](Profiles.md#пропал-прогресс).

Скопируйте этот блок в личную заметку, чтобы сравнить два сеанса.

```text
Сборка лаунчера до и после
Код игры и версия до и после
Проверка системного ПО
Версия драйвера и готовность шейдеров
Контрольная точка, пресет HUD и количество трофеев
Первое замеченное отличие
```

</details>

**Что-то перестало работать?** Если то же действие работало в предыдущей сборке, [сообщите о регрессии](Reports.md#раньше-это-работало). Если подготовка так и не завершилась, [укажите, на каком шаге впервые возникла проблема](../SUPPORT.md#ошибки-при-настройке). Устанавливать предыдущую сборку для отправки отчёта не нужно.

## Справка лаунчера

<details open><summary><strong>🎮 Настройка ПК, профили и главное меню</strong></summary>

#### Windows 11 и Windows 10, подготовка ПК

<p><strong>Рекомендуемая система.</strong> Используйте официальную лицензированную и активированную <a href="https://www.microsoft.com/windows/windows-11"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11</a> x64 с актуальными обновлениями. Для домашнего ПК подойдёт редакция Home или Pro. Отдельная подписка <a href="https://www.microsoft.com/microsoft-365"><picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft 365</a> для лаунчера не нужна. Программа не запрашивает ключ <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows и не управляет активацией.</p>

<p>Совместимость с <a href="https://support.microsoft.com/en-us/windows/deployment/updates-lifecycle/windows-10-support-has-ended-on-october-14-2025"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10</a>. Стандартная поддержка <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10 Home и Pro завершилась 14 октября 2025 года. У выпусков LTSC и программ расширенных обновлений свои сроки. Возможность запуска зависит от сборки ОС, драйверов и системных компонентов. Проверка всех выпусков <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10 не проводилась.</p>

<p>В переносимую сборку входят <a href="https://dotnet.microsoft.com/"><picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> и <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a>. Если окно пустое, проверьте, что папка <code>App</code> на месте, и повторно распакуйте архив в новую папку. Для игры нужен драйвер с поддержкой <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> от производителя видеокарты или компьютера.</p>

#### Первый запуск и персонализация

<p>При первом запуске или при добавлении профиля нажмите на карандаш и выберите один из 27 аватаров. Укажите язык меню. Введите ник длиной 10–24 символа без пробелов. Разрешены только латинские буквы, цифры и знаки <code>! ? . _ -</code>. Нужны хотя бы одна заглавная буква, одна цифра и один из этих знаков.</p>

<p>Девять сегментов внизу показывают этап настройки. Для первого профиля уже настроены экран, графика, звук, управление и HUD. У первого профиля есть флажок "<strong>Сразу к подготовке игры</strong>". По умолчанию он снят. Нажмите "Далее", чтобы просмотреть и при желании изменить готовые настройки на шагах 2–6. Чтобы перейти к шагу 7 с теми же настройками, сначала поставьте галочку.</p>

<p><strong>Стартовые настройки</strong> · Полноэкранный режим, вертикальная синхронизация, лимит 60 кадров/с, угол обзора 90° и масштаб рендеринга 2×. Все четыре уровня громкости выставлены на 100 %. Выбор устройства ввода автоматический. Масштаб субтитров в HUD — 65 %.</p>

<p>Настройки сохраняются по мере изменения. Кнопки «Назад» и «Далее» переключают шаги. Если закрыть лаунчер после сохранения имени, при следующем запуске вы продолжите с того же шага. Нажмите «Создать профиль», чтобы открыть главное меню.</p>

<p>Первый профиль обязателен. Чтобы прервать создание дополнительного профиля, нажмите «Отмена» под индикатором прогресса. Через две секунды станет доступна кнопка «Остановить». Она удалит незавершённый профиль. Затем проверьте, какой профиль выбран.</p>

#### Главное меню и порядок запуска

<p>С чего начать. В главном меню выберите профиль. Если кнопка «Играть» недоступна, раскройте пункты под кнопкой запуска. Сначала подтвердите установку игры и системного ПО, затем подготовьте шейдеры. Для перехода к настройкам экрана, графики, управления, HUD и звука запускать миссию не требуется.</p>

<p><strong>Сохранение изменений.</strong> В обычных настройках изменения применяются по мере ввода. Нажмите «Сохранить», чтобы оставить их. Если при выходе появится вопрос «Сохранить изменения?», выберите «Сохранить» или «Отменить». Именованные пресеты создаются отдельно.</p>

<p><a href="PLAYER.md#музыка-в-меню">Музыка в меню</a>. Нажмите пластинку на главном экране, чтобы поставить трек на паузу или продолжить воспроизведение. Если трек не загрузился, нажмите ещё раз. Для перемотки проведите мышью или пальцем по звуковой волне. Когда фокус на пластинке, нажмите <kbd>Tab</kbd> для перехода к шкале времени. Стрелки вправо и влево перематывают трек на одну секунду. На геймпаде выберите шкалу, нажмите кнопку подтверждения, затем вправо или влево на крестовине. Для завершения нажмите кнопку подтверждения или возврата.</p>

<p>Ссылки и доступность. Внизу главного экрана левый QR-код ведёт на страницу <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>. На доске благодарностей есть ссылка на <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a>. Три QR-кода в начале раздела «Информация» открывают <a href="https://github.com/VasyanVC">профиль <picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC на <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub</a>, <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> и <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a>. В архиве репозитория находятся исходники и документация. Готовый лаунчер скачивайте в разделе Releases. Модификации и Native Sync пока недоступны. Пункт меню сейчас называется Native Sync. В <a href="ROADMAP.md#порядок-переноса-на-платформы">дорожной карте</a> запланирована интеграция Vita Sync.</p>

[<picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Подписка на месяц ↗](https://boosty.to/vasyanvc) · [₽ Разовый донат ↗](https://boosty.to/vasyanvc/donate) · [Как выбрать способ поддержки](Projects.md#как-выбрать-способ-поддержки)
</details>

<details open><summary><strong>📦 Пакеты, архивы и временные файлы</strong></summary>

#### Ваша копия игры и системное ПО

<p><strong>Исходные файлы.</strong> В «Подготовке игры» выберите папку или пакет со своей игрой. Если это разрешают применимое право и условия использования, можно подготовить локальный образ (дамп) своего экземпляра. Проверьте регион и версию обновления. Пакеты разных изданий могут быть несовместимы.</p>

<p><strong>Системное ПО.</strong> Для запуска требуется отдельное системное ПО. При его получении и использовании соблюдайте условия поставщика. Порядок работы с файлом PUP описан в разделе установки системного ПО.</p>

<p><strong>Проверка.</strong> Нажмите «Проверить», чтобы обновить состояние установленных файлов. Статус готовности отражает техническую совместимость. Он не подтверждает происхождение файлов и не даёт прав на их использование. В базе данных можно найти исходные и подготовленные файлы.</p>

<p><strong>Сохранения.</strong> Можно начать с нового профиля или импортировать свой архив. Перед импортом или сбросом прогресса сделайте резервную копию. Сохраняйте оригиналы игры, обновления и личные файлы отдельно от рабочей библиотеки.</p>

#### Подготовка игры и проверка версии

<p>Первые шаги. Выберите папку или пакет игры и системное ПО в любом порядке. Для обычной игры достаточно версии 1.00. Для тренировки нужно соответствующее обновление 1.02. Выберите язык и нажмите «Проверить и применить». При начальной настройке кнопка «Далее» тоже применяет изменения. Чтобы импортировать игру и обновление вместе, выберите папку с <code>app0</code> и <code>patch0</code>. Идентификаторы игры (Title ID) должны совпадать.</p>

<p><strong>Региональные издания.</strong> Для PCSE00097 (<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;США), PCSB00213 (<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Европа), PCSB00232 (<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Россия и <picture><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Польша) и PCSG00135 (<picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Япония) используются отдельные папки. Для версии 1.00 лаунчер сам выбирает нужный исполняемый файл. Обновление 1.02 и игра должны иметь одинаковый код издания (Title ID). Набор языков зависит от издания. Отдельные улучшения и читы рассчитаны на 1.02.</p>

<p>Смена издания. В разделе «Подготовка игры» выберите установленное издание и доступный язык. Повторно импортировать те же файлы не нужно. Нажмите «Проверить и применить» и проверьте готовность шейдеров. Выбор запоминается в активном профиле. Для раздельного прогресса используйте разные профили.</p>

<p>Папки и пакеты. Для уже распакованных данных выберите папку игры. В окне выбора пакета доступны PKG, ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z и <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Расширение позволяет выбрать файл, но его внутренняя структура тоже должна соответствовать требованиям. Обновление не заменяет базовую игру. Файлы можно выбирать в любом порядке. Если выбран PUP, лаунчер сначала устанавливает его, затем базовую игру и соответствующее обновление.</p>

<p>Если проверка не удалась. Проверьте доступность папки, свободное место на диске и версию пакета. Перед повторным импортом сделайте резервную копию прогресса. Не добавляйте файлы из чужой установки. Перед импортом другого издания <a href="Editions.md#найти-издание-по-языку-игры">проверьте языки для каждого кода игры</a>.</p>

#### Импорт ZIP, 7z, RAR и PKG

<p>В разделе «Подготовка игры» нажмите «Пакет». Для архивов ZIP, 7z и RAR в переносимую сборку включён <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a>. Файл PKG можно выбрать напрямую.</p>

<p><strong>Что можно объединять.</strong> Подготовьте архив одного издания. Внутри допускается одна основная игра и одно обновление либо один из этих компонентов. Лаунчер ищет пакеты PKG и каталоги со служебным файлом sce_sys/param.sfo. 0.0.1 · Вложенные архивы распакуйте отдельно. Самостоятельный файл PKG упаковывать не нужно. 0.0.2 · Поддерживаются два уровня вложенных архивов ZIP, 7z и RAR. Общие ограничения на весь импорт — 16 архивов, 50 000 записей и 8 ГиБ после распаковки.</p>

<p><strong>Если удобнее распаковать вручную.</strong> Откройте собственный архив в <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip, выберите «Извлечь» и укажите отдельную пустую папку. Сохраните структуру подкаталогов. Если получили PKG, выберите этот файл в лаунчере. Для распакованной игры укажите папку, непосредственно содержащую sce_sys. Не объединяйте вручную каталоги разных изданий.</p>

#### Ограничения импорта и временные файлы

<p><strong>До извлечения.</strong> Импортёр проверяет список записей. Архивы с паролем, ссылками, повторяющимися путями или путями, выходящими за пределы папки извлечения, отклоняются. Допускается до 50 000 записей и до 8 ГиБ суммарного распакованного объёма. Эти ограничения относятся к архивному импорту этой версии.</p>

<p><strong>Свободное место.</strong> Для распаковки архива с игрой нужно место на диске с временной папкой лаунчера. Оставьте место для всех распакованных файлов и ещё не менее 256 МиБ. Учтите и размер библиотеки игр, особенно если она на том же диске.</p>

<p><strong>После извлечения.</strong> На распаковку отводится до пяти минут. Затем проверяются пути полученных файлов, тип пакета и издание. При штатном завершении работы с выбранным архивом лаунчер очищает временный каталог. Эти проверки не удостоверяют происхождение материалов. Используйте архивы из доверенного источника.</p>
</details>

<details open><summary><strong>💾 Системное ПО, языки и место на диске</strong></summary>

#### Загрузка и установка системного ПО

<p>При первой установке скачайте системное ПО <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PS Vita</a> 3.74 с сайта <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> или выберите оригинальный файл PUP. В 0.0.2 кнопка "Папка 3.74" нужна, только если у вас уже есть распакованное ПО из прежней установки. Лаунчер проверяет размер и SHA-256 файла PUP или файл версии и два модуля в папке.</p>

<p><strong>Как работает загрузка.</strong> Лаунчер обращается к странице производителя и находит обновление системы. Доступность зависит от производителя. Адреса, региональные ограничения и условия могут меняться. Если загрузить файл не удалось, выберите совместимый файл, ранее полученный законным способом. Ссылка PSVUPDAT.PUP открывает страницу системного ПО <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Если лаунчер по-прежнему сообщает о нехватке файлов, не трогайте папку. <a href="#4-подготовьте-системное-по">Переустановите системное ПО</a> через «Скачать» или из оригинального PUP версии 3.74. Лаунчер проверит запись о версии и два обязательных модуля.</p>

<p><strong>Что устанавливается отдельно.</strong> Обновление системного ПО и обновление самой игры выполняют разные задачи. Обновление системного ПО не меняет версию игры, и наоборот. При загрузке системного ПО лаунчер не скачивает уровни, сохранения или обновление игры.</p>

#### Язык лаунчера, язык игры и регион

<p>Язык лаунчера. При применении языка игры он устанавливается также для лаунчера и оверлея. Затем язык интерфейса можно сменить в меню профиля. Выбор сохраняется для активного профиля и влияет на надписи, сообщения, подсказку о пропуске и уведомления о локальных трофеях. Текст, диалоги и видео в игре останутся прежними.</p>

<p><strong>Язык игры.</strong> Лаунчер сверяет выбор с языками, обнаруженными в установленной игре. Если языка нет, проверьте издание и файлы. При выборе языка переводы и недостающая озвучка не загружаются.</p>

<p><strong>Регион и перенос.</strong> Регион помогает отличать выпуски игры. Перед переносом сохранений между изданиями создайте резервную копию. Совпадение языка не гарантирует, что другая версия распознает прогресс или обновление.</p>

#### База данных, рабочие файлы и резервные копии

<p><strong>Расположение файлов.</strong> Откройте «Подготовка игры → База данных». Выберите установленное издание, чтобы найти исходный пакет, распакованные файлы, медиафайлы, ресурсы, системное ПО, профиль, лаунчер и диагностику. Команда «Показать» выделяет файл, «Открыть» переходит в папку. Список зависит от доступных данных.</p>

<p><strong>Запись на диск.</strong> Импорт, распаковка, подготовка к запуску, изменение параметров и игра создают или обновляют данные на диске. Храните независимую копию исходного образа и системного обновления. Содержимое рабочей библиотеки может меняться.</p>

<p><strong>Перед переносом.</strong> Завершите игру и дождитесь окончания операций с файлами. Экспортируйте нужные профили отдельно. После переноса убедитесь, что лаунчер видит библиотеку, профиль загружается и прогресс доступен. До проверки сохраните прежние копии.</p>
</details>

---

<sub>[↑ Назад к разделу «🎮 Первый запуск»](README.md#первый-запуск) · [Все руководства](README.md) · [Получить помощь](../SUPPORT.md#найти-решение-по-симптому)</sub>
