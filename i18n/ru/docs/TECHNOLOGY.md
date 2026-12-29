# От PS Vita до Windows

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/TECHNOLOGY.md) **[<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](TECHNOLOGY.md)** [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/TECHNOLOGY.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#с-чего-начать) › [Все руководства](README.md) › [🧩 О проекте](README.md#о-проекте)</sub>

[Схема запуска](#схема-запуска) · [Словарь](#словарь) · [Оригинальная игра](#оригинальная-игра) · [Кредиты и связанные с ними проекты](Projects.md#авторы-и-участники)

<sub>На этой странице описана внутренняя версия <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows. Для будущих портов см. дорожную карту платформы. · [Дорожная карта платформы](ROADMAP.md#порядок-переноса-на-платформы)</sub>

## Схема запуска

Разработчик заранее переводит код игры и версии исполняемого файла <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Лаунчер выбирает время выполнения, которое соответствует вашему названию ID и версии игры. Целевым программным обеспечением является 3.74 или более поздняя версия. Для каждого выпуска требуется верифицированный исходный файл <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Эта версия принимает немодифицированный PUP Sony только для версии 3.74. Лаунчер готовит графические конвейеры на вашем PC. · [Целевая цель программного обеспечения](Installation.md#4-подготовьте-системное-по)

```mermaid
flowchart TD
    subgraph Dev["Сборка разработчика"]
        A["Перевод кода Vita на C"] --> B["Компиляция для Windows x64"]
    end
    subgraph PC["Настройка у игрока"]
        C["Проверка игры и обновления"] --> D["Подбор среды выполнения"]
        D --> E["Проверка официального PUP 3.74 в текущей сборке"]
        E --> F["Подготовка графических конвейеров"]
        F --> G["Запуск с локальным профилем"]
    end
    B --> C
```

[Проверьте свое издание](Setup.md) · [Прочитайте этапы как таблицу](#этапы-запуска) · [Подготовка шейдеров](#подготовка-шейдеров)

## Этапы запуска

| этап | Что происходит | Что проверить |
| --- | --- | --- |
| Сборка разработчика | Инструкции к игре переводятся заранее и компилируются со временем выполнения. | [Строить компоненты](Projects.md#что-использует-reclassified) |
| Выбор издания | Лаунчер сочетает в себе Код игры и версию с одной из шести упакованных версий. | [Восемь проверенных пакетов](Editions.md) |
| Местная подготовка | Игровые файлы и системное программное обеспечение проверяются отдельно. | [Импорт и прошивка](Installation.md) |
| Графическая подготовка | Выбранные графические параметры определяют, какие трубопроводы должны быть готовы. | [Шадер кэш](#подготовка-шейдеров) |
| Геймплей | Службы выполнения игры звонят и отправляют графическую работу. | [Время кадра и память](Performance.md) |

## Что компилируется на моём ПК?

Лаунчер готовит графические конвейеры для вашего GPU. Код игры уже составлен. Если подготовка возобновляется после обновления драйвера, проверьте готовность шейдера перед импортом игры снова. · [готовность шейдеров](Installation.md#обновления)

| Вопрос | Ответить |
| --- | --- |
| Что такое статический рекомпилятор? | [Инструмент в <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ), который переводит инструкции <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita CPU в C. |
| Что такое <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified? | Игровой порт, построенный с использованием статической рекомпиляции. Лаунчер выбирает готовый исполняемый файл для вашего издания и версии. · [издание и версия](Setup.md#выберите-свою-копию) |
| Могу ли я создать игру из этого репозитория? | Репозиторий содержит только документацию и ресурсы проекта. Он не включает в себя ни исполняемый, ни исходный набор версий. |

<details><summary>🔎 Работающий пример · Что меняется при установке обновления игры?</summary>

Рассмотрим копию <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US с названием ID PCSE00097. Код игры остается прежним при изменении версии игры.

| Ваша копия | Что выбирает Лаунчер | Контрольный список |
| --- | --- | --- |
| Только базовая игра | Время выполнения для версии PCSE00097 1.00 | [Базовая игра](Setup.md#pcse00097-100) |
| Базовая игра с соответствующим обновлением 1.02 | Срок выполнения <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US для версии 1.02 | [Обновленная игра](Setup.md#pcse00097-102) |

Разработчик уже составил обе среды выполнения. Если Лаунчер просит вас снова подготовить шейдеры, этот шаг касается графики на вашем PC. Он не восстанавливает исполняемый файл игры. [Посмотрите, как другие издания делятся временем выполнения](Editions.md#обозначения-в-таблице).

</details>

## Перед игрой

1. Код игры и версия идентифицируют исполняемый файл игры, используемый для конкретного теста.
2. Сеть инструментов переводит код <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM и Thumb на C заранее.
3. **Компиляция хостов.** Компилятор создает собственный код <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. Проверки упаковки сравнивают результат с выполняемым в тестовом пакете.

## Во время игры

[📊 Время выполнения замера](Performance.md#выберите-проверку) · [💡 Сравнение результатов освещения](Performance.md#проверка-освещения-в-миссии-1) · [🎛️ Настройка графики](PLAYER.md#графика-и-производительность)

| Компонент | Ответственность |
| --- | --- |
| Время выполнения | Предоставляет услуги <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita для переводных вызовов программ |
| Графический слой | Карты <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM работают с хостом GPU через <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU и <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan |
| Десктопная лаунчер | Выбирает профиль и управляет локальными настройками |
| Внутриигровое меню | Выставляет настройки в запущенной сессии и делится ими с программой лаунчера |

Успешный компилятор тестирует перевод и инструментальную цепочку. Проверка пакета подтверждает наличие ожидаемых файлов. Испытание запуска проверяет выбранное время выполнения, запись сеанса и возвращение к программе лаунчера. Сессия миссии осуществляет ввод и рендеринг во время игрового процесса. Каждый результат отвечает на разные вопросы. · [Испытание на запуск](Editions.md#проверки-запуска)

## Подготовка шейдеров

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ переводит поддерживаемые программы <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP на <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V. Графический конвейер сочетает в себе шейдеры с состоянием рендеринга, необходимым для ничьей. Лаунчер проверяет подготовленные варианты для выбранной игры и настройки рендеринга. Изменение драйвера или кэша все еще может замедлить первое посещение сцены.

## Локальные данные и доступ к сети

| Меры | Поток данных |
| --- | --- |
| Поисковая информация или просмотр вашего профиля | Интерфейс <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 считывает локальный контент. |
| Играть offline | Активный профиль сохраняет настройки, сохраняет и локальные записи на PC. |
| Обновить [Доска благодарностей](Projects.md#доска-благодарностей) | Лаунчер считывает общедоступный файл JSON от <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub без входа. Она сохраняет последний действительный список локально. |
| Скачать программное обеспечение System | Если вы выбираете Download, Лаунчер связывается с <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony и проверяет файл перед его установкой. Также вы можете приобрести оригинальный PUP. |
| Проверьте наличие обновлений | Эта версия читает установленную версию локально. С настроенным хранилищем обновлений Лаунчер может проверить <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub на последний публичный релиз. Кнопка загрузки открывает релиз в вашем браузере. |
| Откройте внешний гид | Браузер системы подключается к выбранному сайту. |
| Экспортный профиль | Лаунчер записывает незашифрованный ZIP в выбранный пункт назначения. |

Лаунчер проверяет список при первом открытии домашнего экрана, примерно раз в час, когда он виден и когда ваше соединение возвращается. Если проверка не удалась, первое повторение происходит через минуту. Дальнейшие попытки проходят с интервалом до 15 минут. Проверяет паузу, пока домашний экран скрыт.

Местная копия содержит никнеймы, подписные ярусы и разовые суммы в рублях. Лаунчер оставляет список, который вы читаете, на месте во время поиска или сканирования кода QR. Закройте расширенный код и расширенную доску, чтобы увидеть ожидающее обновление.

Запрос не включает ваше местное ник, игровые файлы, профиль или платежные реквизиты. Хост может видеть сетевой адрес и запрашивать заголовки. Отсутствующий или недействительный ответ не блокирует игру.

Локальные профили сохраняют настройки каждого игрока отдельно. Другие пользователи <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, имеющие доступ к базовым файлам, могут считывать их.

## Участники и границы проекта

Версии <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified на [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ). См. [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/) и [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) для технологий хоста. Этот репозиторий документации не распространяет ни время выполнения, ни сторонний игровой контент.

<details>
<summary>Изучите <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ по теме</summary>

| Вопрос | Документация <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ |
| --- | --- |
| Как код <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita становится родной программой? | [Архитектура](https://github.com/TheLostPantheon/nativ/blob/main/docs/architecture.md) |
| Что обеспечивает сервисы, которые ожидает игра от консоли? | [Время выполнения](https://github.com/TheLostPantheon/nativ/blob/main/docs/runtime.md) |
| Как компилятор переводит графические программы? | [Компилятор Shader](https://github.com/TheLostPantheon/nativ/blob/main/docs/shader-compiler.md) |
| Как <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ проверяет результаты? | [проверка](https://github.com/TheLostPantheon/nativ/blob/main/docs/verification.md) |

Эти руководства следуют за основной ветвью <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ. Для конкретных версий и изданий, протестированных здесь, см. историю испытаний [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../CHANGELOG.md#результаты-тестов).

</details>

## Словарь

| срок | Значение в этом проекте |
| --- | --- |
| AOT | Предварительный перевод и компиляция игрового кода перед запуском. |
| <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM и большой палец | Наборы инструкций, используемые в оригинальной программе CPU. |
| ABI | Правила вызова, определяющие, как функции получают аргументы и возвращают результаты. |
| HLE | Высокоуровневая эмуляция системного сервиса, необходимого для перевода программы. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM | Графический интерфейс <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita используется для представления работы рендеринга. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP | Формат программы <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita GPU обрабатывается путем перевода. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V | Промежуточное представление для шейдерных программ, используемых с <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. |
| Код игры | Региональный идентификатор, такой как PCSE00097, остается неизменным в обновлениях соответствующих игр. |
| PKG и PUP | Пакет игр или патчей и обновление системного программного обеспечения соответственно. |

---

[С чего начать](../README.md#с-чего-начать) · [Результаты по бенчмаркам](Performance.md) · [Сведения о компонентах](../../../docs/NOTICES.txt)

## О Reclassified

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ переводит инструкции <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM и Thumb на C заранее. Затем нативный компилятор воспроизводит исполняемый файл PC. При запуске <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified сопоставляет выбранное издание со временем выполнения, проверяет файлы и загружает ваш профиль. Играть локально можно без установки отдельного эмулятора <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita или создания онлайн-аккаунта.

**Что изменилось в PC** [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) интегрировал время выполнения с настольной пусковой установкой и внутриигровым наложением. Используйте одну установку для нескольких игроков, каждый со своими сбережениями, элементами управления, HUD и историей трофеев. Переключитесь с мыши на контроллер, переместите элемент HUD или сравните время кадра до и после изменения графики. Вы можете проверить тот же профиль, когда вернетесь к программе лаунчера.

<details open><summary><strong>🖥️ От <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita до PC</strong></summary>

#### Что изменилось по сравнению с PlayStation Vita

<p>В оригинале игра использует экран, кнопки и сенсорные поверхности <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita. На ПК подсказки зависят от активного устройства и назначенных клавиш или кнопок.</p>

<p>Настройки сохраняются в профиле. Часть из них можно менять прямо в игре через оверлей. Масштаб HUD, угол обзора и цветокоррекция влияют на изображение. Набор заданий зависит от версии игры.</p>

#### До первого запуска

<p>Создайте профиль, проверьте язык меню и откройте «Подготовка игры». Если доступно несколько изданий, перед выбором языка игры сверьте код региона с кодом вашей копии.</p>

<p>Проверьте файлы игры и системное ПО по отдельности. Если проверка не пройдена, выберите нужные файлы в соответствующей карточке и повторите проверку. Затем проверьте готовность шейдеров.</p>
</details>

## Оригинальная игра

[<picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Black Ops Declassified](https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified) был выпущен для <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita в 2012 году. Его короткие миссии были разработаны для ручной игры. Операции включают в себя десять миссий, Time Trials предлагает пять задач, а Hostiles тестирует, как долго вы можете противостоять последовательным волнам. Оригинал также включал в себя мультиплеер.

Текущая версия поддерживает локальную игру. У [мультиплеер](ROADMAP.md#мультиплеер)а есть два возможных этапа запуска и нет подтвержденной даты. В настоящее время проект не подключается к официальным игровым серверам, не входит в онлайн-аккаунт и не синхронизирует трофеи <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation. См. [оригинальные режимы](https://gamerliving.net/review/a-trial-in-fps-on-the-ps-vita-call-of-duty-black-ops-declassified-review/) и [список трофеев <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita](https://www.truetrophies.com/game/call-of-duty-black-ops-declassified/trophies).

## Справка лаунчера

<details open><summary><strong>⚙️ От инструкций <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM к рендерируемому кадру</strong></summary>

#### Статическая рекомпиляция по шагам

<p>Анализатор определяет границы функций и переходы между ними. Процессор <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita поддерживает два набора кодировок команд, <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> и Thumb. Чтобы правильно прочитать инструкцию, нужно знать и адрес, и режим исполнения.</p>

<p>Рекомпилятор описывает действия инструкций на языке C. Например, для условного перехода важны флаги, которые выставила предыдущая операция. Перевод сохраняет эту зависимость. Имена переменных и комментарии авторов из машинного кода так не восстанавливаются.</p>

<p>Компилятор для ПК заранее собирает этот C-код вместе со средой выполнения в программу для x64. Отсюда слово «статическая». При обычном запуске игроку не приходится заново переводить все функции. Подготовка шейдеров решает отдельную задачу.</p>

#### Память, системные вызовы и совместимость

<p>Адрес в памяти <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita имеет смысл внутри адресного пространства игры. Среда выполнения связывает его с областью памяти на ПК. При вызове функции она учитывает, где находятся аргументы и куда записать результат. Эти правила — часть двоичного интерфейса приложений (ABI).</p>

<p>Часть вызовов обслуживают переведённые модули. Для других среда воспроизводит нужную функцию системы на высоком уровне (HLE). Например, при чтении файла игра ожидает данные и код результата в привычном формате.</p>

<p>Такой подход сочетает заранее собранный код с эмуляцией отдельных служб. Набор функций и привязки рассчитаны на конкретную игру. Для другого исполняемого файла могут измениться адреса, переходы и список импортов.</p>

#### От команды отрисовки до кадра

<p>Игровая логика определяет, что показать. Графический слой обрабатывает команды <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM и готовит ресурсы для видеокарты. Шейдеры отвечают за отдельные вычисления, например за преобразование вершин и цвет пикселей.</p>

<p>Кэш позволяет повторно использовать подготовленные результаты. После смены видеокарты или драйвера проверьте статус в лаунчере. Повторная подготовка графики сама по себе не означает потери сохранений.</p>
</details>

<details open><summary><strong>🎨 Перевод <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM, подготовка шейдера и кэш</strong></summary>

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

<p><strong>Проверка готовности.</strong> После проверки игры и системного ПО запустите компиляцию шейдеров. Лаунчер проверяет результат подготовки и записывает локальную отметку о завершении. Дождитесь доступности кнопки «Играть». Прерывание операции может потребовать повторного запуска подготовки.</p>

<p><strong>Задержки при первом запуске.</strong> Даже после подготовки драйвер может дополнительно обработать отдельные сцены, особенно после обновления или очистки кэша.</p>

#### Как компилируются шейдеры

<p><strong>Программы графического процессора.</strong> Для поддерживаемых игровых программ <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP графическая часть <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> переводит инструкции в промежуточное представление <a href="https://www.khronos.org/spirv/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V</a>. В <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows его принимает графическая подсистема <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan®</a>. Встроенные программы обработки изображения и шейдеры, полученные из игровых ресурсов, имеют разное происхождение.</p>

<p><strong>Подготовка конвейеров.</strong> Для вывода объекта нужны шейдеры и согласованные настройки отрисовки. Вместе они образуют графический конвейер. Лаунчер запускает предварительное создание известных сочетаний. Драйвер может повторно использовать результаты при последующих запусках.</p>

<p><strong>Что означает «Шейдеры готовы».</strong> Проверка сопоставляет число известных модулей с числом успешно обработанных и отдельно учитывает варианты, пропущенные для выбранного масштаба. Проверяются результаты подготовки конвейеров, отсутствие ошибок и наличие локальной записи warm.txt. Отметка подтверждает выполнение этой проверки для конкретной конфигурации.</p>

<p><strong>Когда нужна повторная подготовка.</strong> Готовность записывает информацию об исполняемых файлах, списке шейдеров и шкале рендеринга. Некоторые локальные записи включают в себя пути файлов, размеры и время модификации. Водители могут выселять кэшированные записи. Подготовьте шейдеры в пункте назначения PC вместо копирования записи о готовности. Если появляется предупреждение о версии, откройте Графику и выберите <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR 3.1.6 или 2.3.4, даже если эффект отключен. Сохраните свои изменения и проверьте готовность снова.</p>
</details>

<details open><summary><strong>🧰 Создание инструментов, шрифтов и версий компонентов</strong></summary>

#### Происхождение кода и инструменты разработки

<p>Сборка для <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Сценарии <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python</a> и <a href="https://learn.microsoft.com/powershell/"><picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell</a> управляют подготовкой и сборкой. Для компиляции нативного кода используются <a href="https://llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM</a> и <a href="https://clang.llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Clang</a> из комплекта <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a>. Оболочка написана на <a href="https://learn.microsoft.com/en-us/dotnet/csharp/">C#</a> с использованием .<a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NET 8</a> и <a href="https://learn.microsoft.com/dotnet/desktop/winforms/"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows Forms</a>. <a href="https://developer.microsoft.com/microsoft-edge/webview2/"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> отображает локальные страницы на <a href="https://developer.mozilla.org/en-US/docs/Web/HTML"><picture><img src="../../../docs/marks/html5.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HTML</a>, <a href="https://developer.mozilla.org/en-US/docs/Web/CSS"><picture><img src="../../../docs/marks/css3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CSS</a> и <a href="https://developer.mozilla.org/en-US/docs/Web/JavaScript"><picture><img src="../../../docs/marks/javascript.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;JavaScript</a>.</p>

<p><strong>Графика и мультимедиа.</strong> В проекте используются <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> и <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a> опирается на опубликованный код шейдера и таблицы поиска. <a href="PLAYER.md#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR</a> использует информацию из более ранних кадров. Текущая версия поддерживает FSR 3.1.6 и 2.3.4 без рамочной генерации. В инвентаре <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> также перечислены декодирование носителей <a href="https://github.com/FFmpeg/FFmpeg"><picture><img src="../../../docs/marks/ffmpeg.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FFmpeg</a>, коэффициенты <a href="https://github.com/Thealexbarney/LibAtrac9"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9</a> и <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE-VAG от <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream. Фактическое содержание пакета зависит от платформы и версии. · <a href="https://github.com/vgmstream/vgmstream">HE‑VAG</a></p>

<p><strong>Источники и уведомления.</strong> В перечне <a href="https://github.com/TheLostPantheon/nativ/blob/main/THIRD_PARTY.md">THIRD_PARTY.md</a> исходного проекта указаны заимствования из <a href="https://github.com/Vita3K/Vita3K"><picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K</a> и базы идентификаторов <a href="https://github.com/vitasdk"><picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a>, а также происхождение вспомогательных библиотек. Для <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL действует лицензия <a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a>, для <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9 — <a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a>. Точные версии, условия и тексты уведомлений сверяются с файлами соответствующего компонента.</p>

#### Шрифты лаунчера, HUD и кнопок

<p><a href="https://fonts.google.com/specimen/Onest"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest</a><strong>.</strong> Основной интерфейс использует встроенный вариативный шрифт Onest. Он загружается из пакета лаунчера. Для части экранных элементов используется та же гарнитура. Набор символов для подписей клавиш подготовлен заранее из Onest. © 2021 The Onest Project Authors. Лицензия <a href="https://openfontlicense.org/open-font-license-official-text/"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1</a>.</p>

<p><strong>Системные гарнитуры.</strong> Для небольших кодов изданий и числовых значений применяются моноширинные гарнитуры, включая <a href="https://learn.microsoft.com/en-us/typography/font-list/consolas"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Consolas</a> при наличии. Резервный список интерфейса содержит <a href="https://learn.microsoft.com/en-us/typography/font-list/segoe-ui"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Segoe UI</a> и стандартный шрифт без засечек. <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows выбирает доступный шрифт, если основной символ отсутствует. Указание названия системной гарнитуры не предоставляет право передавать её файл.</p>

<p><a href="https://github.com/googlefonts/roboto-3-classic"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed</a> и <a href="https://github.com/Outfitio/Outfit-Fonts"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit</a>. В исходном дереве есть <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed с латиницей и кириллицей для нативного интерфейса и <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit в ресурсах оформления. Наличие файла в проекте не означает его использование в каждом окне. © 2011 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Project Authors. © 2021 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit Project Authors. Для обоих указана <picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1.</p>

<p><strong>Оригинальный интерфейс игры.</strong> При подготовке части образцов HUD сборщик читает контуры и ширину символов из игрового ресурса fonts.gfx с внутренним именем <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Helvetica Medium Condensed. Это отдельный источник. Лицензии открытых шрифтов лаунчера на него не распространяются. Права на использование и публикацию таких образцов подлежат отдельной проверке.</p>

#### Версии компонентов и условия использования

<p><strong>Инструменты сборки.</strong> В комплекте инструментов <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a> находятся <a href="https://llvm.org/">LLVM</a>/Clang, <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python 3.14</a> и <a href="https://github.com/libffi/libffi"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;libffi</a>. В справке приведены их уведомления из среды разработки, включая лицензию <a href="https://www.apache.org/licenses/LICENSE-2.0"><picture><img src="../../../docs/marks/apache.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apache 2.0</a> с исключениями <picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM. Устанавливать эти инструменты отдельно для запуска готовой программы не требуется.</p>

<p>Оболочка <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. В версии x64 используются <a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft.NET</a> 8.0.34 и <a href="https://developer.microsoft.com/microsoft-edge/webview2/">Microsoft Edge <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> SDK 1.0.4370.26. SDK соединяет оболочку с интерфейсом. Установленный <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution">WebView2 Runtime</a> обновляется отдельно и может иметь другую версию. См. уведомления о компонентах для версий и текстов лицензий. · <a href="Notices.md">Компонентные уведомления</a></p>

<p><a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> © 1999–2026 <a href="https://www.7-zip.org/license.txt">Igor Pavlov</a>. Для справки приведены условия внешнего архиватора 7-Zip 26.05. Большая часть кода распространяется по <a href="https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html"><picture><img src="../../../docs/marks/gnu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GNU LGPL</a>, отдельные части — по <a href="https://opensource.org/license/bsd-3-clause"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;BSD 3-Clause</a>. Для части кода действует ограничение <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;un<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR, в частности на разработку совместимого алгоритма сжатия RAR. Для другой установленной версии сверяйтесь с её License.txt.</p>

<p><strong>Изображения, сжатие и звук.</strong> Для чтения и записи изображений в дереве проекта есть <a href="https://github.com/nothings/stb"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image</a> и <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image_write с выбором <a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a> или передачи в общественное достояние. Для <a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a> 1.3.1 приведены условия Жан-Лу Гайи и Марка Адлера. Таблица коэффициентов <a href="https://github.com/vgmstream/vgmstream"><picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE-VAG</a> из <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream используется на условиях <a href="https://opensource.org/license/isc"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ISC</a>.</p>
</details>

---

<sub>[↑ Вернуться к разделу 🧩 О проекте](README.md#о-проекте) · [Все руководства](README.md) · [Получить помощь](../SUPPORT.md#найти-решение-по-симптому)</sub>
