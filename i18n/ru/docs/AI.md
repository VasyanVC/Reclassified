# Использование ИИ

**[<img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский&nbsp;✓](AI.md)** · [<img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English](../../../docs/AI.md) · [<img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch](../../de/docs/AI.md) · [<img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français](../../fr/docs/AI.md) · [<img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español](../../es/docs/AI.md) · [<img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano](../../it/docs/AI.md) · [<img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski](../../pl/docs/AI.md) · [<img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語](../../ja/docs/AI.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#с-чего-начать) › [Все руководства](README.md) › [🧩 О проекте](README.md#о-проекте)</sub>

[<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) разрабатывает <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified с помощью ИИ. <picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLM (<picture><img src="../../../docs/zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZCode) помог заложить техническую основу проекта. Для дальнейшего тестирования и доработки основным инструментом стал <picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek (<picture><img src="../../../docs/opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenCode). Для отдельных задач также применялся <picture><img src="../../../docs/chatgpt-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ChatGPT (<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex). Изменения проверяет разработчик, он же принимает решения о выпуске.

## Инструменты и распределение задач

| Инструмент | Задачи | Разработчик на <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub |
| --- | --- | --- |
| [<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLM](https://docs.z.ai/guides/overview/overview) через [<picture><img src="../../../docs/zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZCode](https://zcode.z.ai/en) | Помощь в проектировании архитектуры, определении связей между модулями и написании основного кода. | [<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Z.ai · @zai-org](https://github.com/zai-org) |
| [<picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek](https://www.deepseek.com/) через [<picture><img src="../../../docs/opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenCode](https://opencode.ai/docs/) | Основная помощь в воспроизведении и исправлении ошибок, тестировании изменений, оптимизации, интеграции функций и доработке интерфейса. | [<picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek · @deepseek-ai](https://github.com/deepseek-ai) |
| <picture><img src="../../../docs/chatgpt-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [ChatGPT](https://chatgpt.com/) (<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [Codex](https://openai.com/codex/)) | Дополнительная помощь в анализе журналов сборки, точечных исправлениях кода, интеграции, замерах производительности и поиске регрессий в интерфейсе. | [Агент <picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex](https://github.com/codex) · [<picture><img src="../../../docs/marks/openai.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenAI](https://github.com/openai) · [Репозиторий <picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex](https://github.com/openai/codex) |

В таблице перечислены инструменты из раздела «Информация» в лаунчере. Точные версии <picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLM и <picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek фиксировались не для каждой задачи. Ссылки ведут к разработчикам инструментов и проекту <picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex. Они не означают партнёрства или одобрения проекта.

## Где найти примеры работы

| Что вас интересует | С чего начать |
| --- | --- |
| Кто внёс конкретное изменение | Откройте [историю коммитов](https://github.com/VasyanVC/Reclassified/commits/main/) и выберите нужное изменение. Там указаны автор и соавторы, если они есть. |
| Кто разработал рекомпилятор | [Подробнее об основе порта см. на странице <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ и в списке участников проекта](Projects.md#участники-project-nativ). |
| Какие инструменты использовались для конкретной правки | В разделе Sources and AI assistance запроса на изменение указаны инструмент, затронутые файлы и выполненные проверки. |

Профиль разработчика инструмента представляет организацию, которая его создала. В коммите указаны авторы конкретной правки. В [полном списке участников](Projects.md#авторы-и-участники) также отмечены исследования и работа над исходными проектами за пределами этого репозитория.

## Что выполняется на вашем ПК

[Инструменты <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](TECHNOLOGY.md) заранее преобразуют инструкции игры. Нативный компилятор создаёт исполняемый файл <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. При запуске <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified выбирает среду выполнения для вашего издания и загружает локальный профиль. Для игры не нужно регистрироваться в сервисах ИИ, скачивать модели, оформлять подписку или получать ключ API.

Лаунчер не отправляет этим сервисам ИИ данные ввода, профили, сохранения или сведения о трофеях. Отдельно описаны [сетевые запросы](TECHNOLOGY.md#локальные-данные-и-доступ-к-сети) для доски благодарностей, загрузки системного ПО, проверки выпусков и внешних руководств по трофеям.

## Как понимать результаты тестов

[📦 Проверка пакетов](Editions.md#как-читать-результаты) · [🎮 Проверенные этапы игры](Community.md#какой-этап-проверки-выбрать) · [📊 Замеры производительности](Performance.md#выберите-проверку)

Предложение модели служит отправной точкой. Для каждого вывода нужны свои результаты проверок.

| Вопрос | Результаты проверок |
| --- | --- |
| Входит ли в пакет нужная среда выполнения? | [Проверка изданий](Editions.md#как-читать-результаты) |
| Удалось ли дойти до миссии? | [Результаты игровых тестов](../CHANGELOG.md#результаты-тестов) |
| Как изменились загрузка процессора и расход памяти? | [Условия и ограничения замеров](Performance.md#нагрузка-от-оверлея) |
| Что ещё предстоит проверить? | [Дорожная карта](ROADMAP.md) |

## Как участвовать в проекте с помощью ИИ

Если ИИ существенно помог вам внести изменения, укажите инструмент, затронутые файлы и проведённые проверки. Назовите источники заимствованных материалов. Не включайте в публичные отчёты и запросы к ИИ файлы игры, прошивку, ключи, частные журналы или личные данные.

Если версия инструмента неизвестна, укажите только название. Если изменения проверены лишь теоретически, сообщите об этом. В [шаблоне запроса на изменение](../../../.github/PULL_REQUEST_TEMPLATE.md) есть место для этих сведений.

[Права и распространение](Rights.md) · [Сведения о разработчиках](Projects.md#авторы-и-участники) · [С чего начать](../README.md#с-чего-начать)

<details open><summary><strong>📝 О разработке из справки лаунчера</strong></summary>

#### Инструменты разработки с ИИ

<p><a href="https://docs.z.ai/guides/overview/overview"><picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLM</a> (<a href="https://zcode.z.ai/en"><picture><img src="../../../docs/zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZCode</a>). С помощью <a href="https://docs.z.ai/guides/overview/overview"><picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLM</a> от <a href="https://z.ai/">Z.ai</a> я спроектировал архитектуру <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> и написал основной код проекта. В <a href="https://zcode.z.ai/en"><picture><img src="../../../docs/zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZCode</a> я определил задачи отдельных модулей, связи между ними и порядок обмена данными.</p>

<p><a href="https://www.deepseek.com/"><picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek</a> (<a href="https://opencode.ai/docs/"><picture><img src="../../../docs/opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenCode</a>). При тестировании и <a href="https://github.com/VasyanVC/Reclassified">доработке проекта</a> я чаще всего использовал <a href="https://www.deepseek.com/"><picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek</a> в <a href="https://opencode.ai/docs/"><picture><img src="../../../docs/opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenCode</a>. С его помощью я воспроизводил ошибки, находил и исправлял их причины, оптимизировал производительность и встраивал новые функции. Я также дорабатывал дизайн лаунчера, навигацию и поведение элементов интерфейса.</p>

<p><a href="https://chatgpt.com/"><picture><img src="../../../docs/chatgpt-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ChatGPT</a> (<a href="https://openai.com/codex/"><picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex</a>). Реже я использовал <a href="https://openai.com/codex/"><picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex</a> от <a href="https://openai.com/"><picture><img src="../../../docs/marks/openai.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenAI</a> для отдельных задач. С его помощью я разбирал журналы сборки, вносил точечные исправления в код и проверял, как новые функции влияют на уже работающие сценарии и интерфейс.</p>

<p>Задачи этих инструментов пересекаются. Здесь я описываю свой процесс работы, не устанавливая авторство отдельных строк кода.</p>

<p><strong>Данные и доступ.</strong> Для игры не нужны модели, ключи API или учётные записи этих сервисов. Лаунчер не направляет им ввод с контроллера, профили, сохранения или статистику. Работа автора с инструментами разработки регулируется условиями поставщиков. Их упоминание не означает участия в выпуске или одобрения проекта.</p>
</details>

---

<sub>[↑ Назад к разделу «🧩 О проекте»](README.md#о-проекте) · [Все руководства](README.md) · [Получить помощь](../SUPPORT.md#найти-решение-по-симптому)</sub>

**[<img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский&nbsp;✓](AI.md)** · [<img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English](../../../docs/AI.md) · [<img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch](../../de/docs/AI.md) · [<img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français](../../fr/docs/AI.md) · [<img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español](../../es/docs/AI.md) · [<img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano](../../it/docs/AI.md) · [<img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski](../../pl/docs/AI.md) · [<img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語](../../ja/docs/AI.md)
