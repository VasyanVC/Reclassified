# 🧭 Руководства Reclassified

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Выберите язык</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="README.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/README.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/README.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/README.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/README.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/README.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/README.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/README.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › 🧭&nbsp;Руководства</sub></p>

**Версия 0.0.2 находится в разработке. Последняя доступная сборка для Windows x64 — 0.0.1.**<br>
🛠️ [Исходный код и сборка](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary>🔧 0.0.2 · RecompLauncher Easy Setup · Список файлов и сборка</summary>

Исходники лаунчера, рекомпилятора и среды выполнения доступны в src. Для полной сборки нужны отдельные зависимости и локальные файлы. Игра, прошивка и ключи в репозиторий не входят.

Для локальной сборки предварительной версии 0.0.2 нужен и исходный ZIP версии 0.0.1 для Windows. Из него берутся ресурсы и готовые исполняемые модули.

В [RecompLauncher](https://recomplauncher.com/sdk) откройте **Easy Setup** для Reclassified 0.0.2 и выберите папку с основной игрой. По желанию укажите отдельную папку обновления 1.02 того же региона и официальное системное ПО PS Vita 3.74. Подойдёт оригинальный файл PUP или проверенная папка системного ПО.

Во время подготовки RecompLauncher один раз импортирует выбранные файлы. Дождитесь подтверждения и нажмите "**Play**", чтобы открыть Reclassified. Если вы пропустили системное ПО, добавьте его в Reclassified. Подготовьте шейдеры и запустите игру.

Для прямого запуска достаточно открыть Reclassified.exe. Устанавливать RecompLauncher не нужно. При прямом запуске или после выбора "**Skip Easy Setup**" импортируйте файлы вручную в разделе "Подготовка игры". Указывать папку установки RecompLauncher в Reclassified не нужно.

После подтверждения импорта игра сохранена в библиотеке. Для запуска ваша оригинальная копия больше не нужна. Вы можете удалить исходные файлы или образ игры за пределами установки. Оставьте резервную копию для переустановки.

Сохраните всю папку Reclassified. Не удаляйте папку `Data` при прямом запуске или `recompdata` при запуске через [RecompLauncher](https://recomplauncher.com/sdk). Профили между ними автоматически не переносятся.

Проверка в каталоге [RecompLauncher](https://recomplauncher.com/sdk) пока не подтверждена.

📄 [recomplauncher.json](../../../src/recomplauncher.json) · [src/NOTICE.txt](../../../src/NOTICE.txt)

</details>

> [!NOTE]
> **31 декабря 2026 года вышла первая версия <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> для <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 — 0.0.1.** Профиль можно настроить без игры. Кнопка "Играть" станет доступна после подготовки своей копии игры, системного ПО и шейдеров. · [Выпуски](https://github.com/VasyanVC/Reclassified/releases) · [Первый запуск](Installation.md)<br>В архиве репозитория находятся исходники и документация. Готовый лаунчер скачивайте в разделе [Releases](https://github.com/VasyanVC/Reclassified/releases).

| С чего хотите начать? | Следующий шаг |
| --- | --- |
| 🗺️ Узнать, когда можно будет играть | [Статус платформ](Installation.md#платформы) · [Порядок переноса](ROADMAP.md#порядок-переноса-на-платформы) · [История проверок](../CHANGELOG.md) |
| 🎮 <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 | [Проверить требования](Installation.md#требования) · [Определить издание](Editions.md#найти-издание-по-языку-игры) · [Открыть список проверок](Setup.md#выберите-издание) |
| 🐞 Возникла проблема | [Найти симптом](../SUPPORT.md#найти-решение-по-симптому) · [Проверьте существующие обращения](Reports.md#найти-похожее-обращение) · [Выберите форму](../SUPPORT.md#выбрать-форму-обращения) |

[📖 Справка лаунчера](Information.md) · [🎮 Установка](#первый-запуск) · [🎛️ Играть](#настройки-игрока) · [🛟 Справка](#решение-проблем) · [📊 Тестирование](#тестирование) · [🧩 Проект](#о-проекте)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Связанные темы в справке лаунчера</strong></summary>

Откройте "Информацию" в лаунчере и выберите раздел или перейдите сразу к нужной теме по ссылке ниже.

| Раздел в лаунчере | Практические руководства |
| --- | --- |
| 🚀 <a href="../../../docs/guide/ru.md#01-обзор-и-первые-шаги">01 Обзор и первые шаги</a> | <a href="Installation.md">От копии игры для <picture><img src="../../../docs/marks/playstationvita.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;PS Vita до первого запуска</a> · <a href="../SUPPORT.md">Поддержка</a> |
| 🖥️ <a href="../../../docs/guide/ru.md#02-совместимость-и-производительность">02 Совместимость и производительность</a> | <a href="Performance.md">Производительность и потребление ресурсов</a> · <a href="ROADMAP.md">Дорожная карта</a> |
| 📦 <a href="../../../docs/guide/ru.md#03-подготовка-и-запуск">03 Подготовка и запуск</a> | <a href="Editions.md">Выбор издания</a> · <a href="Setup.md">Первый запуск для каждого издания</a> |
| 🎮 <a href="../../../docs/guide/ru.md#04-настройки-игры-на-пк">04 Настройки игры на ПК</a> | <a href="PLAYER.md">Руководство игрока</a> · <a href="Comparison.md">Проверка производительности и поиск регрессий</a> |
| 🎛️ <a href="../../../docs/guide/ru.md#05-оверлей-и-настройки-во-время-игры">05 Оверлей и настройки во время игры</a> | <a href="PLAYER.md">Руководство игрока</a> · <a href="../SUPPORT.md">Поддержка</a> |
| 👤 <a href="../../../docs/guide/ru.md#06-профиль-и-прогресс">06 Профиль и прогресс</a> | <a href="Profiles.md">Профили, сохранения и трофеи</a> · <a href="Reports.md">Сообщить о проблеме</a> |
| 🛠️ <a href="../../../docs/guide/ru.md#07-моя-работа-над-проектом">07 Моя работа над проектом</a> | <a href="Projects.md">Справочник по проекту</a> · <a href="AI.md">Использование ИИ</a> |
| ⚙️ <a href="../../../docs/guide/ru.md#08-технологии-и-данные">08 Технологии и данные</a> | <a href="TECHNOLOGY.md">Как игра с <picture><img src="../../../docs/marks/playstationvita.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;PS Vita работает на <picture><img src="../../../docs/windows-mini.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> · <a href="../SECURITY.md">Политика безопасности</a> |
| ⚖️ <a href="../../../docs/guide/ru.md#09-права-и-условия">09 Права и условия</a> | <a href="Rights.md">Права и распространение</a> · <a href="../CONTRIBUTING.md">Обратная связь по документации</a> |
| 📜 <a href="../../../docs/guide/ru.md#10-тексты-лицензий-и-уведомления">10 Тексты лицензий и уведомления</a> | <a href="Notices.md">Сведения о компонентах</a> · <a href="Rights.md">Права и распространение</a> |

</details>

## Первый запуск

**Переносимая сборка 0.0.1** · Распакуйте архив целиком в папку, доступную для записи. Откройте <code>Reclassified.exe</code> рядом с папкой <code>App</code>. ZIP с исходным кодом на <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub</a> не содержит лаунчер.

📦 [Порядок установки](Installation.md) · 👤 [Перенос профиля](Profiles.md) · 🛟 [Помощь при запуске](../SUPPORT.md) · [Требования](Installation.md#требования) · [Не удаётся запустить игру?](../SUPPORT.md#почему-кнопка-играть-недоступна)

| У меня есть… | С чего начать | Что проверить |
| --- | --- | --- |
| **Копия для <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita** | [Требования](Installation.md#требования) · [Найти код игры](Installation.md#1-определите-своё-издание) | [Языки игры](Editions.md#найти-издание-по-языку-игры) |
| **Папка, пакет PKG или архив** | [Выберите метод импорта](Setup.md#способы-импорта) | [Проверки по изданию и версии](Setup.md#выберите-издание) |
| **Файл обновления** | [Обновление игры или системное ПО?](Installation.md#обновления) | [Системное ПО](Installation.md#4-подготовьте-системное-по) |
| **Готовый профиль** | [Перенос на другой ПК](Profiles.md#перенос-на-другой-пк) | [Сравнить ZIP-архивы](Profiles.md#проверка-zip-архива-перед-импортом) · [Проверить прогресс](Profiles.md#проверка-результата-переноса) |

<sub>Собираетесь работать без интернета? Заранее [подготовьте личный список проверок](Setup.md#составьте-инструкцию-для-своего-издания), пока есть подключение. Для этого нужны только выбранные параметры. Передавать файлы игры не требуется.</sub>

## Настройки игрока

**Найти параметр** · Откройте [указатель настроек](Settings.csv) или [руководство игрока](PLAYER.md). [Поиск в лаунчере](PLAYER.md#поиск-по-справке-лаунчера) покажет справку на выбранном языке.

🔎 [Поиск в лаунчере](PLAYER.md#поиск-по-справке-лаунчера) · [Экран](PLAYER.md#экран-частота-кадров-и-угол-обзора) · [Звук](PLAYER.md#звук-образцы-и-синхронизация) · [Управление](PLAYER.md#управление)

| Область проверки | Что настроить | Если что-то пошло не так |
| --- | --- | --- |
| 🎮 Ввод | [Управление](PLAYER.md#управление) · [Кнопка вызова оверлея](PLAYER.md#игровой-оверлей) | [Двойные нажатия или неверные символы](../SUPPORT.md#двойные-нажатия-и-смена-подсказок) |
| 🖥️ Изображение | [Графика](PLAYER.md#графика-и-производительность) · [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR](PLAYER.md#amd-fsr) · [Редактор HUD](PLAYER.md#редактор-hud) | [Размытие или обрезанные края](../SUPPORT.md#проверка-изображения) |
| 🔊 Звук | [Громкость](PLAYER.md#звук-и-синхронизация) · [Музыка в меню](PLAYER.md#музыка-в-меню) · [Коррекция задержки](PLAYER.md#коррекция-задержки-звука) | [Диалоги, ролики и пропадание звука](../SUPPORT.md#звук-и-видеоролики) |
| 🏆 Прогресс | [Локальные трофеи](Profiles.md#локальные-трофеи) · [Статистика](PLAYER.md#почему-статистика-не-отображается) | [Пропал прогресс](Profiles.md#пропал-прогресс) |

## Решение проблем

> [!IMPORTANT]
> **Пропало сохранение?** Сохраните последнюю рабочую резервную копию. [Проверьте игрока и издание](Profiles.md#пропал-прогресс) перед импортом, сбросом или началом новой игры.

- **Кнопка «Играть» недоступна** → [Проверьте оба этапа подготовки](../SUPPORT.md#почему-кнопка-играть-недоступна).
- **Пустое окно лаунчера или чёрный экран?** → [Выберите последнее видимое окно](../SUPPORT.md#проблемы-при-запуске-и-чёрный-экран).
- **Что-то пошло не так** → [Выберите симптом](../SUPPORT.md#найти-решение-по-симптому) · [Известные ограничения](Feedback.md#известные-ограничения-и-непроверенные-функции) · [Найти похожее обращение](Reports.md#найти-похожее-обращение).
- [Готовы сообщить о проблеме? → Выберите форму обращения](../SUPPORT.md#выбрать-форму-обращения) · [Проверить исправление](Reports.md#проверить-заявленное-исправление).
- **Есть вопрос или идея?** → [Выберите обсуждение](Community.md#куда-обратиться) · [Предложить изменение](Feedback.md#предложить-улучшение).

## Тестирование

*Проверка пакета, [тесты запуска](Editions.md#проверки-запуска), короткие фрагменты миссий и полные прохождения отвечают на разные вопросы.*

| Вопрос | Результаты проверок | Проверить самостоятельно |
| --- | --- | --- |
| **Какие издания проверены?** | [Данные о совместимости](Compatibility.csv) · [Как читать результаты](Editions.md#как-читать-результаты) | [Поделиться результатом проверки](Community.md#поделиться-результатом-проверки-совместимости) |
| **Какова производительность?** | [Результаты по сценариям](Performance.md#выберите-проверку) · [Данные по кадрам](Campaign.csv) · [График времени кадра](Campaign.svg) | [Сравнить два запуска на <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](Comparison.md#рассчитать-на-github) |
| **Что изменилось?** | [История проверок](../CHANGELOG.md) · [Что проверить после изменений](Feedback.md#как-проверить-последние-улучшения) | [Проверить, нет ли регрессии](Comparison.md#если-новая-сборка-работает-хуже) |

## О проекте

- **Разработка** · [Дорожная карта](ROADMAP.md) · [Как помочь проекту](../CONTRIBUTING.md) · [Политика безопасности](../SECURITY.md)
- **Технологии** · [Схема запуска](TECHNOLOGY.md#схема-запуска) · [Среда выполнения и графика](TECHNOLOGY.md#во-время-игры) · [Словарь](TECHNOLOGY.md#словарь)
- **Люди и инструменты** · [Разработчик](Projects.md#разработчик) · [Авторы и участники](Projects.md#авторы-и-участники) · [Доска благодарностей](Projects.md#доска-благодарностей) · [Другие проекты](Projects.md#как-эту-задачу-решают-в-других-проектах) · [Использование ИИ](AI.md)
- **Распространение** · [Права и лицензии](Rights.md) · [Сведения о компонентах](Notices.md) · [Локальные данные и доступ к сети](TECHNOLOGY.md#локальные-данные-и-доступ-к-сети)
- **Конфиденциальность и обновления** · [Учётные записи и локальные данные](../SUPPORT.md#учётные-записи-конфиденциальность-и-локальные-данные) · [Внешние запросы](../SUPPORT.md#обновления-загрузки-и-внешние-сайты) · [Проверить файл](../SUPPORT.md#сертификаты-цифровая-подпись-и-проверка-файлов)

<sub>[↑ Вернуться к первому запуску](#первый-запуск) · [Сообщить об ошибке в документации](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml) · [Главная страница проекта](../README.md#с-чего-начать)</sub>
