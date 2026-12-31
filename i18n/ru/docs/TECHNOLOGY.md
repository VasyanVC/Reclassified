# Как игра с PS Vita работает на Windows

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Выберите язык</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="TECHNOLOGY.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/TECHNOLOGY.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/TECHNOLOGY.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/TECHNOLOGY.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/TECHNOLOGY.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/TECHNOLOGY.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/TECHNOLOGY.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/TECHNOLOGY.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#с-чего-начать"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Все руководства</a> › <a href="README.md#о-проекте">🧩 О проекте</a></sub></p>

📦 [Windows x64 · 0.0.1](https://github.com/VasyanVC/Reclassified/releases) · [src · 0.0.2](https://github.com/VasyanVC/Reclassified/tree/main/src) · [Исходный код и сборка](../../../src/BUILD.txt) · [GPL-3.0-only](../../../LICENSE)

<details>
<summary>🔧 0.0.2 · RecompLauncher Easy Setup · Список файлов и сборка</summary>

В локальных тестах проверены выбор всех четырёх регионов, обработка ошибок, разделение профилей и запуск PCSB00232 с обновлением 1.02. Использовались параметры SDK. Установка через каталог не проверялась.

Исходники лаунчера, рекомпилятора и среды выполнения доступны в src. Для полной сборки нужны отдельные зависимости и локальные файлы. Игра, прошивка и ключи в репозиторий не входят.

Для локальной сборки предварительной версии 0.0.2 нужен и исходный ZIP версии 0.0.1 для Windows. Из него берутся ресурсы и готовые исполняемые модули.

В [RecompLauncher](https://recomplauncher.com/sdk) откройте **Easy Setup** для Reclassified 0.0.2 и выберите папку с основной игрой. По желанию укажите отдельную папку обновления 1.02 того же региона и официальное системное ПО PS Vita 3.74. Подойдёт оригинальный файл PUP или проверенная папка системного ПО.

Во время подготовки RecompLauncher один раз импортирует выбранные файлы. Дождитесь подтверждения и нажмите "**Play**", чтобы открыть Reclassified. Если вы пропустили системное ПО, добавьте его в Reclassified. Подготовьте шейдеры и запустите игру.

Для прямого запуска достаточно открыть Reclassified.exe. Устанавливать RecompLauncher не нужно. При прямом запуске или после выбора "**Skip Easy Setup**" импортируйте файлы вручную в разделе "Подготовка игры". Указывать папку установки RecompLauncher в Reclassified не нужно.

После подтверждения импорта игра сохранена в библиотеке. Для запуска ваша оригинальная копия больше не нужна. Вы можете удалить исходные файлы или образ игры за пределами установки. Оставьте резервную копию для переустановки.

Сохраните всю папку Reclassified. Не удаляйте папку `Data` при прямом запуске или `recompdata` при запуске через [RecompLauncher](https://recomplauncher.com/sdk). Профили между ними автоматически не переносятся.

Проверка в каталоге [RecompLauncher](https://recomplauncher.com/sdk) пока не подтверждена.

Собственный код Reclassified и средства автоматизации документации распространяются под [GPL-3.0-only](../../../LICENSE). У сторонних компонентов свои лицензии. Права на игру, прошивку, иллюстрации и товарные знаки не передаются.

📄 [recomplauncher.json](../../../src/recomplauncher.json) · [src/NOTICE.txt](../../../src/NOTICE.txt)

</details>

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Связанные темы в справке лаунчера</strong></summary>

Откройте "Информацию" в лаунчере и выберите раздел или перейдите сразу к нужной теме по ссылке ниже.

- 📦 **<a href="../../../docs/guide/ru.md#03-подготовка-и-запуск">03 Подготовка и запуск</a>** — <a href="../../../docs/guide/ru.md#как-компилируются-шейдеры">Как компилируются шейдеры</a>
- ⚙️ **<a href="../../../docs/guide/ru.md#08-технологии-и-данные">08 Технологии и данные</a>** — <a href="../../../docs/guide/ru.md#статическая-рекомпиляция-по-шагам">Статическая рекомпиляция по шагам</a> · <a href="../../../docs/guide/ru.md#память-системные-вызовы-и-совместимость">Память, системные вызовы и совместимость</a> · <a href="../../../docs/guide/ru.md#от-команды-отрисовки-до-кадра">От команды отрисовки до кадра</a> · <a href="../../../docs/guide/ru.md#как-работает-reclassified">Как работает <picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a>

</details>

[Языки и инструменты](#языки-и-инструменты) · [Схема запуска](#схема-запуска) · [Словарь](#словарь) · [Оригинальная игра](#оригинальная-игра) · [Участники и связанные проекты](Projects.md#авторы-и-участники)

<sub>Здесь описана сборка для <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows. О других версиях читайте в разделе [планов по переносу на другие платформы](ROADMAP.md#порядок-переноса-на-платформы).</sub>

Лаунчер определяет регион и версию вашей копии и автоматически выбирает готовый исполняемый файл для <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a>. Компилировать код игры на вашем ПК не нужно.

## Языки и инструменты

| Язык или формат | Для чего используется |
| --- | --- |
| <picture><img src="../../../docs/marks/chip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;C | Скомпилированный код игры, игровая среда и рендеринг через <picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. |
| <picture><img src="../../../docs/marks/cplusplus.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;C++ | Связь лаунчера с игровым модулем и оверлей в игре. |
| <picture><img src="../../../docs/marks/csharp.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;C# · <picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET 8 | Оконная оболочка <picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows и взаимодействие с <picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2. |
| <picture><img src="../../../docs/marks/html5.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;HTML · <picture><img src="../../../docs/marks/css3.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;CSS · <picture><img src="../../../docs/marks/javascript.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;JavaScript | Структура, оформление и поведение экранов лаунчера. |
| <picture><img src="../../../docs/marks/gpu.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GLSL | Шейдеры графических эффектов. При сборке их компилируют в SPIR-V. |
| <picture><img src="../../../docs/marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python | Инструменты статической рекомпиляции и встроенные средства импорта файлов и работы с профилями. |
| <picture><img src="../../../docs/marks/powershell.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PowerShell | Сценарии сборки и проверки для разработчика. |
| Markdown · YAML | Текст руководств, настройки <picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Actions, формы обращений и шаблоны обсуждений. |

> ℹ️ Раздел [Languages](https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/customizing-your-repository/about-repository-languages) показывает состав файлов основной ветки. Исходники лаунчера, рекомпилятора и среды выполнения доступны в src. Для полной сборки нужны отдельные зависимости и локальные файлы. Игра, прошивка и ключи в репозиторий не входят. Код внутри ZIP из раздела Releases в эту статистику не входит.

## Схема запуска

Лаунчер определяет нужную сборку по идентификатору и версии игры. [PS Vita 3.74](Installation.md#4-подготовьте-системное-по) · Скачайте системное ПО с сайта <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony или укажите оригинальный PUP. Целевая версия 3.74 или новее. Сейчас поддерживается только 3.74. В 0.0.2 выбирайте "Папка 3.74" только для распакованного ПО из прежней установки. Графические конвейеры лаунчер подготавливает на вашем ПК.

```mermaid
flowchart TD
    subgraph Dev["Сборка разработчика"]
        A["Перевод кода Vita на C"] --> B["Компиляция для Windows x64"]
    end
    subgraph PC["Подготовка на ПК игрока"]
        C["Проверка игры и обновления"] --> D["Подбор среды выполнения"]
        D --> E["PS Vita 3.74 · Sony / PUP / 📂"]
        E --> F["Подготовка графических конвейеров"]
        F --> G["Запуск с локальным профилем"]
    end
    B --> C
```

[Проверьте своё издание](Setup.md) · [Все этапы в таблице](#этапы-запуска) · [Подготовка шейдеров](#подготовка-шейдеров)

## Этапы запуска

**📦 Версия 0.0.1 · <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 · 31 декабря 2026 года**

<a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> 159.0.4402.78 · <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python</a> 3.15.2 · <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> 26.06

В переносимой сборке 0.0.1 используется <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> 159.0.4402.78 из папки <code>App/WebView2</code>. Обновление системной версии не меняет эту копию. Лицензия комплектного <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> 26.06 находится в <code>App/Nativ/7zip/License.txt</code>.

В переносимую сборку входят <a href="https://dotnet.microsoft.com/"><picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> и <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a>. Если окно пустое, проверьте, что папка <code>App</code> на месте, и повторно распакуйте архив в новую папку. Для игры нужен драйвер с поддержкой <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> от производителя видеокарты или компьютера.

📦 [Порядок установки](Installation.md) · 👤 [Перенос профиля](Profiles.md) · 🛟 [Помощь при запуске](../SUPPORT.md)

| Этап | Что происходит | Что проверить |
| --- | --- | --- |
| **Быстрый запуск** | Лаунчер определяет регион и версию вашей копии и автоматически выбирает готовый исполняемый файл для <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a>. Компилировать код игры на вашем ПК не нужно. | [Компоненты сборки](Projects.md#что-использует-reclassified) |
| Выбор издания | Лаунчер определяет нужную сборку по идентификатору и версии игры. | [1.00 · 1.02](Editions.md) |
| Подготовка на ПК | Лаунчер отдельно проверяет файлы игры и системное ПО. | [Импорт и системное ПО](Installation.md) |
| Подготовка графики | От выбранных настроек графики зависит, какие конвейеры требуется подготовить. | [Кэш шейдеров](#подготовка-шейдеров) |
| Игровой процесс | Среда выполнения обрабатывает вызовы игры и передаёт графические команды на отрисовку. | [Время кадра и расход памяти](Performance.md) |

## Что компилируется на моём ПК?

После смены видеокарты или обновления драйвера проверьте готовность шейдеров.

| Вопрос | Ответ |
| --- | --- |
| Что такое статический рекомпилятор? | Это [инструмент <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ), который преобразует инструкции процессора PS <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita в код на C. |
| Что такое <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified? | Лаунчер определяет регион и версию вашей копии и автоматически выбирает готовый исполняемый файл для <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a>. Компилировать код игры на вашем ПК не нужно. |
| Можно ли скомпилировать игру из этого репозитория? | Для локальной сборки предварительной версии 0.0.2 нужен и исходный ZIP версии 0.0.1 для Windows. Из него берутся ресурсы и готовые исполняемые модули. |

<details><summary>🔎 Пример · Что меняется при установке обновления игры?</summary>

Возьмём <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;американское издание PCSE00097. При обновлении меняется версия, а код игры остаётся прежним.

| Ваша копия | Что выбирает лаунчер | Контрольный список |
| --- | --- | --- |
| Только базовая игра | Среду выполнения для PCSE00097 версии 1.00 | [Базовая игра](Setup.md#pcse00097-100) |
| Базовая игра с соответствующим обновлением 1.02 | Среду выполнения для <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;американского издания версии 1.02 | [Игра с обновлением](Setup.md#pcse00097-102) |

Дождитесь окончания импорта. Если лаунчер попросит подготовить шейдеры для вашей видеокарты, сделайте это и нажмите «Играть».

</details>

## Перед игрой

1. **Выбор исходных данных.** Код игры и версия определяют, какой исполняемый файл используется для конкретной проверки.
2. **Статическая трансляция.** Инструменты сборки заранее преобразуют код <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM и Thumb в код на C.
3. **Быстрый запуск** · После смены видеокарты или обновления драйвера проверьте готовность шейдеров.

## Во время игры

[📊 Измерить время кадра](Performance.md#выберите-проверку) · [💡 Сравнить освещение](Performance.md#проверка-освещения-в-миссии-1) · [🎛️ Настройка графики](PLAYER.md#графика-и-производительность)

| Компонент | Назначение |
| --- | --- |
| Среда выполнения | Предоставляет системные службы PS <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita, к которым обращается преобразованная программа |
| Графический слой | Преобразует графические команды <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM в команды для видеокарты ПК через <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU и <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan |
| Лаунчер для ПК | Выбирает профиль и управляет локальными настройками |
| Внутриигровое меню | Позволяет менять настройки во время игры и синхронизирует их с лаунчером |

Каждая проверка отвечает на свой вопрос. Успешная компиляция показывает, что инструменты смогли преобразовать и собрать код. При проверке пакета сверяют состав файлов. [Во время запуска](Editions.md#проверки-запуска) проверяют выбранную среду выполнения, запись сведений о сеансе и возврат в лаунчер. В миссии проверяют управление и отрисовку во время игры.

## Подготовка шейдеров

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ преобразует поддерживаемые программы <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP в <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V. Графический конвейер объединяет шейдеры и параметры отрисовки, необходимые для конкретной команды рисования. Лаунчер проверяет, подготовлены ли нужные варианты для выбранной игры и настроек графики. После смены драйвера или изменения кэша при первом появлении сцены возможны задержки.

## Локальные данные и доступ к сети

| Действие | Поток данных |
| --- | --- |
| Поиск в разделе «Информация» или просмотр профиля | Интерфейс на базе <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 загружает локальные данные. |
| Игра без подключения к сети | Настройки, сохранения и записи активного профиля хранятся на ПК. |
| [Обновление доски благодарностей](Projects.md#доска-благодарностей) | Лаунчер загружает открытый файл JSON с <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub без входа в аккаунт и сохраняет на ПК последний корректный список. |
| Загрузка системного ПО | Для загрузки с сайта <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> нужен интернет. Оригинальный PUP или подготовленную папку 3.74 можно проверить без сети. |
| Проверить обновления | Установленную версию лаунчер определяет на этом ПК. Если указан репозиторий обновлений, лаунчер может найти последний общедоступный выпуск на <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub. Кнопка загрузки открывает страницу выпуска в браузере. При запуске через RecompLauncher данные хранятся в recompdata, обновлениями управляет RecompLauncher. |
| Переход к внешнему руководству | Системный браузер открывает выбранный сайт. |
| Экспорт профиля | Лаунчер сохраняет незашифрованный ZIP-архив в указанном месте. |

Лаунчер проверяет список при первом открытии главного экрана, затем примерно раз в час, пока экран открыт, и при восстановлении подключения к сети. После сбоя первая повторная попытка происходит через минуту. Интервал между последующими попытками увеличивается до 15 минут. Когда главный экран скрыт, проверки приостанавливаются.

[<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Официальный список · GitHub Gist](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae) · Лаунчер читает список только по адресу, который указал автор. Если изменить свою копию, доска у других игроков останется прежней.

В копии на ПК хранятся ники, [уровни подписки](https://boosty.to/vasyanvc) и суммы [разовых пожертвований](https://boosty.to/vasyanvc/donate) в рублях. Пока вы пользуетесь поиском или сканируете QR-код, список на экране не меняется. Чтобы увидеть полученное обновление, закройте увеличенный QR-код и сверните доску.

В запрос не попадают ваш локальный ник, файлы игры, профиль и платёжные данные. Серверу видны сетевой адрес и заголовки запроса. Даже если ответа нет или он некорректен, вы можете играть.

В локальных профилях настройки каждого игрока хранятся отдельно. Другие пользователи <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows могут прочитать эти данные, если у них есть доступ к файлам.

## Участники и границы проекта

В основе <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified лежит [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ). Подробнее о технологиях, используемых на ПК, читайте в материалах [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/) и [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/). В этом репозитории с документацией нет среды выполнения или сторонних игровых материалов.

<details>
<summary>Документация <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ по темам</summary>

| Вопрос | Документация <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ |
| --- | --- |
| Как из кода PS <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita получается программа для ПК? | [Архитектура](https://github.com/TheLostPantheon/nativ/blob/main/docs/architecture.md) |
| Как игра получает доступ к нужным ей службам консоли? | [Среда выполнения](https://github.com/TheLostPantheon/nativ/blob/main/docs/runtime.md) |
| Как компилятор переводит графические программы? | [Компилятор шейдеров](https://github.com/TheLostPantheon/nativ/blob/main/docs/shader-compiler.md) |
| Как <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ проверяет результаты? | [Проверка](https://github.com/TheLostPantheon/nativ/blob/main/docs/verification.md) |

Эти руководства описывают основную ветку <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ. О конкретных сборках и изданиях, которые проверяли в этом проекте, читайте в [истории проверок <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../CHANGELOG.md#результаты-тестов).

</details>

## Словарь

| Термин | Значение в этом проекте |
| --- | --- |
| AOT | Преобразование и компиляция кода игры до её запуска. |
| <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM и Thumb | Наборы инструкций процессора, используемые в исходной игре. |
| ABI | Правила вызова функций, определяющие, как передаются аргументы и возвращаются результаты. |
| HLE | Высокоуровневая эмуляция системной службы, которая нужна преобразованной программе. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM | Графический интерфейс PS <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita для передачи команд отрисовки. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP | Формат программ графического процессора PS <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita, с которым работает транслятор. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V | Промежуточное представление шейдерных программ для работы с <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. |
| Код игры | Код регионального издания, например PCSE00097. Он остаётся прежним при установке обновлений для этого издания. |
| PKG и PUP | PKG — пакет игры или обновления к ней. PUP — файл обновления системного ПО. |

---

[С чего начать](../README.md#с-чего-начать) · [Результаты замеров](Performance.md) · [Сведения о компонентах](../../../docs/NOTICES.txt)

## О Reclassified

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ заранее преобразует инструкции <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM и Thumb игры в код на C. Затем компилятор создаёт исполняемый файл для ПК. При запуске <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified подбирает среду выполнения для выбранного издания, проверяет файлы и загружает профиль. Для локальной игры не нужно устанавливать отдельный эмулятор PS <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita или создавать учётную запись в интернете.

**Что изменилось на ПК.** [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) объединил среду выполнения, лаунчер для ПК и внутриигровой оверлей. На одном ПК могут играть несколько человек. У каждого свои сохранения, управление, HUD и история трофеев. Можно переключаться с мыши на геймпад, перемещать элементы HUD и сравнивать время кадра до и после изменения настроек графики. Вернувшись в лаунчер, вы увидите тот же профиль.

<details open><summary><strong>🖥️ С PS <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita на ПК</strong></summary>

#### Что изменилось по сравнению с PlayStation Vita

<p><strong>Оригинал.</strong> На <picture><img src="../../../docs/marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita для управления нужны два стика, сенсорный экран и задняя сенсорная панель. В версии для ПК сохранены исходные миссии и условия получения трофеев. Мультиплеер пока недоступен. Релиз запланирован на 2027 год.</p>

<p><strong>Лаунчер.</strong> Создайте отдельный профиль для каждого игрока со своими сохранениями и настройками. В лаунчере есть поиск по справке, фоновая музыка и доска благодарностей. Проверка обновлений доступна, если настроен их источник. Выберите один из 27 аватаров и следите за временем в игре. Профиль вместе с настройками и прогрессом можно перенести в ZIP-архиве. Для первого профиля уже настроены экран, графика, звук, управление и HUD.</p>

<p><strong>Подготовка игры.</strong> Импортируйте свои файлы, подберите обновление для своего региона и выберите язык из числа доступных в вашем издании. В разделе "База данных" можно найти файлы игры, сохранения и журналы.</p>

<p><strong>Шейдеры.</strong> Заранее скомпилируйте известные шейдеры для выбранной видеокарты. При первом появлении некоторых эффектов драйверу всё ещё может понадобиться время на их обработку.</p>

<p><strong>Звук.</strong> Выберите доступное в <picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows проводное устройство или <picture><img src="../../../docs/marks/bluetooth.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth-гарнитуру. Проверьте каналы, скорректируйте задержку и настройте общую громкость, а также громкость эффектов, голосов и музыки.</p>

<p><strong>Экран.</strong> Выберите монитор, режим окна, вертикальную синхронизацию и угол обзора. По умолчанию на ПК установлен лимит 60 FPS. Можно выбрать и исходные 30 FPS. Более высокие лимиты пока рассматриваются.</p>

<p><strong>Цвет.</strong> Сравните один и тот же кадр до и после калибровки. Настройте яркость, контрастность, гамму, насыщенность, цветовую температуру и оттенок. Отдельно отрегулируйте тени и светлые участки.</p>

<p><strong>Графика.</strong> Выберите видеокарту и разрешение рендеринга. Настройте тени, фильтрацию текстур, блики на поверхностях, ореолы и свечение. В версии 1.02 можно также менять детализацию моделей и текстур.</p>

<p><strong>Качество изображения.</strong> Используйте <picture><img src="../../../docs/marks/amd.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR для сглаживания или масштабирования без генерации кадров. Отключите FSR, чтобы отдельно настроить сглаживание SMAA и резкость CAS.</p>

<p><strong>Мониторинг.</strong> Следите за FPS, временем кадра, нагрузкой на процессор и воспроизведением звука во время игры. В лаунчере для предварительного просмотра показаны примеры значений.</p>

<p><strong>Управление.</strong> Настройте клавиатуру, мышь или геймпад. Вместо касаний экрана и задней панели назначьте клавиши или кнопки для броска гранаты и задержки дыхания. Подсказки в игре учитывают раскладку и назначения.</p>

<p><strong>Геймпады.</strong> Выберите раскладку для своего геймпада или задайте собственную. Включите автоматическое переключение между мышью и геймпадом. Проверьте стики и настройте мёртвую зону. На совместимых геймпадах доступны прицеливание с гироскопом и вибрация. На геймпадах, которые проверил разработчик, вибрация работает.</p>

<p><strong>Интерфейс и оверлей.</strong> Оцените расположение HUD в разных режимах, перемещайте и скрывайте элементы, меняйте их размер и сохраняйте свои варианты. Назначьте кнопку для вызова оверлея. Игра при этом не останавливается. В версии 1.02 короткая красная вспышка подтверждает убийство противника. Индикатор стойки показывает, когда вы встаёте, приседаете или ложитесь.</p>

<p><strong>Трофеи.</strong> Отфильтруйте 34 трофея оригинала по типу или статусу, проверьте доступные счётчики прогресса и откройте нужное руководство. Трофеи хранятся в профиле и не синхронизируются с <picture><img src="../../../docs/marks/playstation.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Network.</p>

<p><strong>Тренировка и читы.</strong> Пропускайте ролики операций или включите в версии 1.02 любой из восьми боевых модификаторов, например бесконечные патроны. Пропуск роликов сам по себе не включает тренировку. Прогресс и трофеи тренировки не переносятся в основной профиль.</p>

<p><strong>Что сохраняется.</strong> После обычного выхода из тренировки сохраняются настройки автобега и субтитров. Если вручную изменить очки или разблокировать трофеи через читы, изменения останутся в выбранном профиле.</p>

#### До первого запуска

<p>Создайте профиль, проверьте язык меню и откройте раздел «Подготовка игры». Если доступно несколько изданий, перед выбором языка игры сверьте код региона с кодом вашей копии.</p>

<p>Проверьте файлы игры и системное ПО по отдельности. Если проверка не пройдена, выберите нужные файлы в соответствующей карточке и повторите проверку. Затем проверьте готовность шейдеров.</p>
</details>

## Оригинальная игра

[<picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Black Ops Declassified](https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified) вышла на <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita в 2012 году. Короткие миссии рассчитаны на игру в портативном режиме. В разделе **«Операции»** десять миссий, в разделе **«Испытания на время»** — пять заданий на скорость, а в режиме **«Противники»** нужно как можно дольше сдерживать волны врагов. В оригинале был и мультиплеер.

Текущая сборка поддерживает локальную игру. [Релиз мультиплеера запланирован на 2027 год.](ROADMAP.md#мультиплеер) Сейчас проект не подключается к официальным серверам игры, не входит в сетевую учётную запись и не синхронизирует трофеи <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation. Подробнее о [режимах оригинальной игры](https://gamerliving.net/review/a-trial-in-fps-on-the-ps-vita-call-of-duty-black-ops-declassified-review/) и [списке трофеев PS <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita](https://www.truetrophies.com/game/call-of-duty-black-ops-declassified/trophies).

## Справка лаунчера

<details open><summary><strong>⚙️ От инструкций <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM до готового кадра</strong></summary>

#### Статическая рекомпиляция по шагам

<p>Анализатор определяет границы функций и переходы между ними. Процессор <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita поддерживает два формата кодирования команд — <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> и Thumb. Чтобы правильно прочитать инструкцию, нужно знать и адрес, и режим исполнения.</p>

<p>Рекомпилятор описывает действия инструкций на языке C. Например, для условного перехода важны флаги, которые выставила предыдущая операция. Перевод сохраняет эту зависимость. Имена переменных и комментарии авторов из машинного кода так не восстанавливаются.</p>

<p>Компилятор для ПК заранее собирает этот C-код вместе со средой выполнения в программу для x64. Отсюда слово «статическая». При обычном запуске игроку не приходится заново переводить все функции. Подготовка шейдеров решает отдельную задачу.</p>

#### Память, системные вызовы и совместимость

<p>Адрес в памяти <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita имеет смысл внутри адресного пространства игры. Среда выполнения связывает его с областью памяти на ПК. При вызове функции она учитывает, где находятся аргументы и куда записать результат. Эти правила — часть двоичного интерфейса приложений (ABI).</p>

<p>Часть вызовов обслуживают переведённые модули. Для других среда воспроизводит нужную функцию системы на высоком уровне (HLE). Например, при чтении файла игра ожидает данные и код результата в привычном формате.</p>

<p>Такой подход сочетает заранее собранный код с эмуляцией отдельных служб. Набор функций и привязки рассчитаны на конкретную игру. Для другого исполняемого файла могут измениться адреса, переходы и список импортов.</p>

#### От команды отрисовки до кадра

<p>Игровая логика определяет, что показать. Графический слой обрабатывает команды <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM и готовит ресурсы для видеокарты. Шейдеры отвечают за отдельные вычисления, например за преобразование вершин и цвет пикселей.</p>

<p>Кэш позволяет повторно использовать подготовленные результаты. После смены видеокарты или драйвера проверьте готовность шейдеров в лаунчере. Повторная подготовка шейдеров не удаляет сохранения.</p>
</details>

<details open><summary><strong>🎨 Преобразование кода <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM, подготовка шейдеров и кэш</strong></summary>

#### Обратная разработка и статическая рекомпиляция

<p>Реверс-инжиниринг позволяет установить, как программа обменивается данными со средой выполнения. Например, для поддержки геймпада важно знать, когда игра считывает ввод, в каком порядке получает состояния кнопок и как интерпретирует диапазон осей.</p>

<p>При декомпиляции из машинных инструкций получают представление логики на языке высокого уровня. Имена переменных, комментарии и структура исходного проекта студии при этом могут быть утрачены. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified не требует от пользователя исходников разработчика, не редактирует их и не включает их в поставку.</p>

<p>В текущей версии для Windows перевод инструкций <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> в C и сборка для x64 происходят заранее. Полученный код воспроизводит логику игры. Для него отдельно оцениваются права на воспроизведение, переработку и распространение, даже когда в пакете нет исходного проекта студии.</p>

<p>Универсальный эмулятор консоли рассчитан на разные программы для одной платформы. Здесь среда выполнения обслуживает конкретную игру и воспроизводит отдельные системные функции. Лаунчер сверяет содержимое поддерживаемых изданий, подготавливает рабочие файлы и передаёт настройки профиля. Переименование папки другой игры не сделает её совместимой.</p>

#### Как работает Reclassified

<p><a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a><strong>.</strong> Статический рекомпилятор и среда выполнения созданы <a href="https://github.com/TheLostPantheon"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon</a> и участниками <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ.</p>

<p><strong>Рекомпиляция.</strong> На этапе сборки рекомпилятор переводит инструкции <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> в исходный код на C. Компилятор создаёт из него исполняемый файл <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. При запуске игры повторный перевод этих инструкций не требуется.</p>

<p><strong>Подготовка на компьютере.</strong> Лаунчер проверяет и распаковывает выбранные данные, готовит рабочую библиотеку и применяет настройки активного профиля. При этом создаются рабочие файлы, конфигурация и кэш. Для игры по-прежнему нужны ресурсы вашей копии, включая уровни, текстуры и звук.</p>

<p><strong>Во время игры.</strong> Среда выполнения обрабатывает обращения игры к системным функциям, ввод и звук. Для работы на ПК используются <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> и графический API <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. Подготовка шейдеров уменьшает объём работы при отрисовке. Результат зависит от видеокарты, драйвера и выбранного разрешения.</p>

#### Шейдеры, кэш и готовность к запуску

<p>Назначение. Шейдеры задают операции, которые видеокарта выполняет при выводе изображения. Лаунчер заранее обрабатывает известные варианты шейдеров, чтобы уменьшить нагрузку при первом показе сцены. Эта операция выполняется отдельно от перевода кода процессора.</p>

<p><strong>Проверка готовности.</strong> После проверки игры и системного ПО запустите компиляцию шейдеров. Лаунчер проверяет результат подготовки и записывает локальную отметку о завершении. Дождитесь, пока кнопка «Играть» станет доступна. Если прервать подготовку, её может потребоваться запустить заново.</p>

<p><strong>Задержки при первом запуске.</strong> Даже после подготовки драйвер может дополнительно обработать отдельные сцены, особенно после обновления или очистки кэша.</p>

#### Как компилируются шейдеры

<p><strong>Программы графического процессора.</strong> Для поддерживаемых игровых программ <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP графическая часть <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> переводит инструкции в промежуточное представление <a href="https://www.khronos.org/spirv/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V</a>. В <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows его принимает графическая подсистема <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan®</a>. Встроенные программы обработки изображения и шейдеры, полученные из игровых ресурсов, имеют разное происхождение.</p>

<p><strong>Подготовка конвейеров.</strong> Для вывода объекта нужны шейдеры и согласованные настройки отрисовки. Вместе они образуют графический конвейер. Лаунчер заранее создаёт конвейеры для известных сочетаний. Драйвер может повторно использовать результаты при последующих запусках.</p>

<p><strong>Что означает «Шейдеры готовы».</strong> Проверка сопоставляет число известных модулей с числом успешно обработанных и отдельно учитывает варианты, пропущенные для выбранного масштаба. Проверяются результаты подготовки конвейеров, отсутствие ошибок и наличие локальной записи warm.txt. Отметка подтверждает выполнение этой проверки для конкретной конфигурации.</p>

<p><strong>Когда нужна повторная подготовка.</strong> В записи о готовности хранится информация об исполняемых файлах, списке шейдеров и масштабе рендера. Часть локальных записей содержит пути, размеры файлов и время их изменения. Драйвер может удалить данные из кэша. При переносе игры подготовьте шейдеры на новом ПК. Копировать запись о готовности не нужно. Если появляется предупреждение о версии, откройте «Графика» и выберите <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR 3.1.6 или 2.3.4, даже если эффект отключён. Сохраните изменения и снова проверьте готовность.</p>
</details>

<details open><summary><strong>🧰 Инструменты сборки, шрифты и версии компонентов</strong></summary>

#### Происхождение кода и инструменты разработки

<p>Сборка для <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Сценарии <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python</a> и <a href="https://learn.microsoft.com/powershell/"><picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell</a> управляют подготовкой и сборкой. Для компиляции нативного кода используются <a href="https://llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM</a> и <a href="https://clang.llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Clang</a> из комплекта <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a>. Оболочка написана на <a href="https://learn.microsoft.com/en-us/dotnet/csharp/">C#</a> с использованием <a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;.NET 8</a> и <a href="https://learn.microsoft.com/dotnet/desktop/winforms/"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows Forms</a>. <a href="https://developer.microsoft.com/microsoft-edge/webview2/"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> отображает локальные страницы на <a href="https://developer.mozilla.org/en-US/docs/Web/HTML"><picture><img src="../../../docs/marks/html5.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HTML</a>, <a href="https://developer.mozilla.org/en-US/docs/Web/CSS"><picture><img src="../../../docs/marks/css3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CSS</a> и <a href="https://developer.mozilla.org/en-US/docs/Web/JavaScript"><picture><img src="../../../docs/marks/javascript.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;JavaScript</a>.</p>

<p><strong>Графика и мультимедиа.</strong> Проект использует <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> и <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. В основе <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a> лежат опубликованный код шейдеров и таблицы поиска. <a href="PLAYER.md#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR</a> использует данные предыдущих кадров. В текущей сборке поддерживаются FSR 3.1.6 и 2.3.4 без генерации кадров. В списке компонентов <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> также указаны <a href="https://github.com/FFmpeg/FFmpeg"><picture><img src="../../../docs/marks/ffmpeg.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FFmpeg</a> для декодирования мультимедиа, <a href="https://github.com/Thealexbarney/LibAtrac9"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9</a> и коэффициенты <a href="https://github.com/vgmstream/vgmstream"><picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE‑VAG</a> из <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream. Состав пакета зависит от платформы и сборки.</p>

<p><strong>Источники и уведомления.</strong> В перечне <a href="https://github.com/TheLostPantheon/nativ/blob/main/THIRD_PARTY.md"><code>THIRD_PARTY.md</code></a> исходного проекта указаны заимствования из <a href="https://github.com/Vita3K/Vita3K"><picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K</a> и базы идентификаторов <a href="https://github.com/vitasdk"><picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a>, а также происхождение вспомогательных библиотек. Для <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL действует лицензия <a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a>, для <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9 — <a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a>. Точные версии, условия и тексты уведомлений сверяются с файлами соответствующего компонента.</p>

#### Шрифты лаунчера, HUD и кнопок

<p><a href="https://fonts.google.com/specimen/Onest"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest</a><strong>.</strong> Основной интерфейс использует встроенный вариативный шрифт <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest. Он загружается из пакета лаунчера. Для части экранных элементов используется та же гарнитура. Набор символов для подписей клавиш подготовлен заранее из <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest. © 2021 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest Project Authors. Лицензия <a href="https://openfontlicense.org/open-font-license-official-text/"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1</a>.</p>

<p><strong>Системные гарнитуры.</strong> Для кодов изданий и некоторых числовых показателей применяются моноширинные гарнитуры, включая <a href="https://learn.microsoft.com/en-us/typography/font-list/consolas"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Consolas</a> при наличии. Резервный список интерфейса содержит <a href="https://learn.microsoft.com/en-us/typography/font-list/segoe-ui"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Segoe UI</a> и стандартный шрифт без засечек. <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows выбирает доступный шрифт, если основной символ отсутствует. Указание названия системной гарнитуры не предоставляет право передавать её файл.</p>

<p><a href="https://github.com/googlefonts/roboto-3-classic"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed</a> и <a href="https://github.com/Outfitio/Outfit-Fonts"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit</a>. В исходном дереве есть <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed с латиницей и кириллицей для нативного интерфейса и <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit в ресурсах оформления. Наличие файла в проекте не означает его использование в каждом окне. © 2011 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Project Authors. © 2021 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit Project Authors. Для обоих указана <picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1.</p>

<p><strong>Оригинальный интерфейс игры.</strong> При подготовке части образцов HUD сборщик читает контуры и ширину символов из игрового ресурса fonts.gfx с внутренним именем <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Helvetica Medium Condensed. Это отдельный источник. Лицензии открытых шрифтов лаунчера на него не распространяются. Права на использование и публикацию таких образцов подлежат отдельной проверке.</p>

#### Версии компонентов и условия использования

<p><strong>Инструменты сборки.</strong> В комплекте инструментов <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a> находятся <a href="https://llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM</a>/Clang, <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python 3.14</a> и <a href="https://github.com/libffi/libffi"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;libffi</a>. В справке приведены их уведомления из среды разработки, включая лицензию <a href="https://www.apache.org/licenses/LICENSE-2.0"><picture><img src="../../../docs/marks/apache.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apache 2.0</a> с исключениями <picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM. Устанавливать эти инструменты отдельно для запуска готовой программы не требуется.</p>

<p>Оболочка <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. В сборке x64 используются <a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft <picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> 8.0.34 и <a href="https://developer.microsoft.com/microsoft-edge/webview2/">Microsoft Edge <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> SDK 1.0.4370.26. SDK связывает оболочку с интерфейсом. Установленная среда <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution">WebView2 Runtime</a> обновляется отдельно, и её версия может отличаться. Версии компонентов и тексты лицензий приведены в <a href="Notices.md">уведомлениях о компонентах</a>.</p>

<p><a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> © 1999–2026 <a href="https://www.7-zip.org/license.txt">Igor Pavlov</a>. Для справки приведены условия внешнего архиватора <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip 26.05. Большая часть кода распространяется по <a href="https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html"><picture><img src="../../../docs/marks/gnu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GNU LGPL</a>, отдельные части — по <a href="https://opensource.org/license/bsd-3-clause"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;BSD 3-Clause</a>. Для части кода действует ограничение <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;unRAR, в частности на разработку совместимого алгоритма сжатия <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Для другой установленной версии сверяйтесь с её License.txt.</p>

<p><strong>Изображения, сжатие и звук.</strong> Для чтения и записи изображений в дереве проекта есть <a href="https://github.com/nothings/stb"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image</a> и <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image_write с выбором <a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a> или передачи в общественное достояние. Для <a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a> 1.3.1 приведены условия Жан-Лу Гайи и Марка Адлера. Таблица коэффициентов <a href="https://github.com/vgmstream/vgmstream"><picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE-VAG</a> из <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream используется на условиях <a href="https://opensource.org/license/isc"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ISC</a>.</p>
</details>

---

<sub>[↑ Назад к разделу «🧩 О проекте»](README.md#о-проекте) · [Все руководства](README.md) · [Получить помощь](../SUPPORT.md#найти-решение-по-симптому)</sub>
