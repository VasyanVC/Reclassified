# Использование ИИ

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/AI.md) **[<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](AI.md)** [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/AI.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/AI.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/AI.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/AI.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/AI.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/AI.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#с-чего-начать) › [Все руководства](README.md) › [🧩 О проекте](README.md#о-проекте)</sub>

[<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) разрабатывает <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified с помощью AI. <picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLM (<picture><img src="../../../docs/zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZCode) помог создать техническую базу. <picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek (<picture><img src="../../../docs/opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenCode) оказал большую часть последующей помощи в тестировании и усовершенствовании. <picture><img src="../../../docs/chatgpt-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ChatGPT (<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex) также помогает с индивидуальными задачами. Разработчик рассматривает изменения и принимает решения о выпуске.

## Инструменты и распределение задач

| Инструмент | Задачи | Разработчик на <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub |
| --- | --- | --- |
| [<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLM](https://docs.z.ai/guides/overview/overview) через [<picture><img src="../../../docs/zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZCode](https://zcode.z.ai/en) | Помощь в проектировании архитектуры, определении связей между модулями и написании основного кода. | [<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Z.ai · @zai-org](https://github.com/zai-org) |
| [<picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek](https://www.deepseek.com/) через [<picture><img src="../../../docs/opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenCode](https://opencode.ai/docs/) | Основная помощь в воспроизведении и исправлении ошибок, тестировании изменений, оптимизации, интеграции функций и доработке интерфейса. | [<picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek · @deepseek-ai](https://github.com/deepseek-ai) |
| <picture><img src="../../../docs/chatgpt-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [ChatGPT](https://chatgpt.com/) (<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [Codex](https://openai.com/codex/)) | Дополнительная помощь в анализе журналов сборки, точечных исправлениях кода, интеграции, замерах производительности и поиске регрессий в интерфейсе. | [Агент <picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex](https://github.com/codex) · [<picture><img src="../../../docs/marks/openai.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenAI](https://github.com/openai) · [Репозиторий <picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex](https://github.com/openai/codex) |

В таблице перечислены инструменты из раздела «Информация» в лаунчере. Точные версии <picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLM и <picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek фиксировались не для каждой задачи. Ссылки ведут к разработчикам инструментов и проекту <picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex. Они не означают партнёрства или одобрения проекта.

## Где найти примеры работы

| В поисках | С чего начать |
| --- | --- |
| Кто написал конкретное изменение | Откройте историю обязательств и выберите изменение, чтобы увидеть его автора и любых связанных соавторов. · [Совершить историю](https://github.com/VasyanVC/Reclassified/commits/main/) |
| кто разработал рекомпилятор | См. [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](Projects.md#участники-project-nativ) и его вкладчики для работы вверх по течению за портом. |
| Какие инструменты помогли изменить ситуацию | Проверьте раздел «Источники» запроса на вытягивание и раздел помощи AI для инструмента, затронутых файлов и шагов проверки. |

Профиль провайдера идентифицирует организацию, стоящую за инструментом. Аккредитив идентифицирует работу над конкретным изменением. [Полные кредиты](Projects.md#авторы-и-участники) также охватывают исследования и работы, которые происходили за пределами этого хранилища.

## Что выполняется на вашем ПК

Цепочка инструментов [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](TECHNOLOGY.md) заранее переводит игровые инструкции. Нативный компилятор поддерживает исполняемый файл <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. При запуске <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified выбирает время выполнения для вашего издания и загружает ваш локальный профиль. Для игры не требуется учетная запись AI, загрузка модели, подписка или ключ API.

Запускная установка не отправляет ваши входные данные, профили, сохранения или трофейные записи этим поставщикам AI. Список сторонников, загрузка прошивки, проверки релиза и внешние руководства по трофеям имеют отдельное [сетевое поведение](TECHNOLOGY.md#локальные-данные-и-доступ-к-сети).

## Как понимать результаты тестов

[📦 Проверка пакетов](Editions.md#как-читать-результаты) · [🎮 Вехи игрового процесса](Community.md#какой-этап-проверки-выбрать) · [📊 Измеренная эффективность](Performance.md#выберите-проверку)

Предложение модели является отправной точкой для изменения. Проект записывает отдельные доказательства для разных вопросов.

| Вопрос | Доказательства |
| --- | --- |
| Содержит ли пакет предполагаемое время выполнения? | [Редакционная проверка](Editions.md#как-читать-результаты) |
| Выполнила ли игра миссию? | [Записанные тесты геймплея](../CHANGELOG.md#результаты-тестов) |
| Что изменилось в CPU или использовании памяти? | [Условия и ограничения измерения](Performance.md#нагрузка-от-оверлея) |
| Что еще предстоит проверить? | [Дорожная карта](ROADMAP.md) |

## Как участвовать в проекте с помощью ИИ

Если инструмент существенно помог с вкладом, опишите инструмент, затронутые файлы и чеки, которые вы запускали. Идентификация источников восходящего потока для повторно используемых материалов. Храните игровые файлы, прошивку, ключи, частные журналы и личную информацию из публичных отчетов и подсказок.

Когда версия неизвестна, назовите инструмент и оставьте версию неуказанной. Если изменения были рассмотрены только на бумаге, скажите об этом. [Шаблон запроса](../../../.github/PULL_REQUEST_TEMPLATE.md) на вытягивание содержит пространство для этой информации.

[Права и распространение](Rights.md) · [Кредиты разработчика](Projects.md#авторы-и-участники) · [С чего начать](../README.md#с-чего-начать)

<details open><summary><strong>📝 Заметки о разработке из программы лаунчера</strong></summary>

#### Инструменты разработки с ИИ

<p><a href="https://docs.z.ai/guides/overview/overview"><picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLM</a> ( <a href="https://zcode.z.ai/en"><picture><img src="../../../docs/zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZCode</a>). Я использовал <a href="https://docs.z.ai/guides/overview/overview"><picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GLM</a> <a href="https://z.ai/">Z.ai</a> в <a href="https://zcode.z.ai/en"><picture><img src="../../../docs/zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZCode</a> для разработки архитектуры <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> и написания основного кода проекта. Я определил, что делает каждый модуль, как модули взаимодействуют и как потоки данных между ними.</p>

<p><a href="https://www.deepseek.com/"><picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek</a> ( <a href="https://opencode.ai/docs/"><picture><img src="../../../docs/opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenCode</a>). <a href="https://www.deepseek.com/"><picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DeepSeek</a> в <a href="https://opencode.ai/docs/"><picture><img src="../../../docs/opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenCode</a> был моим основным инструментом для тестирования и доработки <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a>. Я использовал его для воспроизведения ошибок, выявления и устранения их причин, повышения производительности и интеграции новых функций. Я также использовал его для уточнения макета программы лаунчера, навигации и управления.</p>

<p><a href="https://chatgpt.com/"><picture><img src="../../../docs/chatgpt-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ChatGPT</a> ( <a href="https://openai.com/codex/"><picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex</a>). Реже я использовал <a href="https://openai.com/codex/">Codex</a> от <a href="https://openai.com/"><picture><img src="../../../docs/marks/openai.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenAI</a> для отдельных задач. С его помощью я разбирал журналы сборки, вносил точечные исправления в код и проверял, как новые функции влияют на уже работающие сценарии и интерфейс.</p>

<p>Эти роли пересекаются. Они описывают мой рабочий процесс и не присваивают авторство отдельных строк кода.</p>

<p><strong>Данные и доступ.</strong> Для игры не нужны модели, ключи API или учётные записи этих сервисов. Лаунчер не направляет им ввод с контроллера, профили, сохранения или статистику. Работа автора с инструментами разработки регулируется условиями поставщиков. Их упоминание не означает участия в выпуске или одобрения проекта.</p>
</details>

---

<sub>[↑ Вернуться к разделу 🧩 О проекте](README.md#о-проекте) · [Все руководства](README.md) · [Получить помощь](../SUPPORT.md#найти-решение-по-симптому)</sub>
