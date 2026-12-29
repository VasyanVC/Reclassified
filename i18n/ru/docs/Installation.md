# От копии игры для PS Vita до первого запуска

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Installation.md) **[<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](Installation.md)** [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Installation.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Installation.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Installation.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Installation.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Installation.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Installation.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#с-чего-начать) › [Все руководства](README.md) › [🎮 Первый запуск](README.md#первый-запуск)</sub>

> [!IMPORTANT]
> Это руководство охватывает внутреннюю лаунчер <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Документация ZIP не содержит установщика. Вам нужна собственная легально приобретенная копия оригинальной игры <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita и официальное системное программное обеспечение. Если вы используете обновление, сопоставьте его Код игры с базовой игрой. · [Официальное программное обеспечение системы](#4-подготовьте-системное-по)

[Получите контрольный список для вашего издания](Setup.md) · [Выберите метод импорта](Setup.md#способы-импорта) · [Сообщить о проблеме установки](../SUPPORT.md#ошибки-при-настройке)

[Требования](#требования) · [Первый запуск](#первый-запуск) · [импорт](#3-импортируйте-игру) · [Программное обеспечение](#4-подготовьте-системное-по) · [Следующий запуск](#повторный-запуск) · [Обновления](#обновления)

[Оффлайн контрольный список и проверка файлов](Setup.md#создание-списка-проверок)

## Требования

Мы планируем протестировать PC с 8 GB системы RAM. Тесты <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows на сегодняшний день использовали 16 GB. Стабильная производительность 8 GB остается непроверенной. Видеопамять бывает раздельной.

| Пункт | Нынешняя разработка |
| --- | --- |
| Система | <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 Руководство по пусковой установке рекомендует современную установку Windows 11. |
| Лаунчер | Время выполнения <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft Edge WebView2 требуется отдельно. Внутренний пакет включает в себя.<picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NET, интерпретатор <picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python и скрипты поддержки. |
| Графика | <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan через <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU. Минимальные GPU и VRAM все еще оцениваются. |
| Играть | Собственная версия <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita на 1.00. Обычная игра работает с базовой игрой. Оффлайн-практика требует официального обновления 1.02 под тем же названием ID. · [Тренировка без сети](Profiles.md#тренировка-без-сети-и-локальные-рекорды) |
| Программное обеспечение | Официальное системное программное обеспечение <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita. Целевой 3.74 или более поздний. Текущая версия 3.74. |
| импорт | Каталог игр или автономная обработка PKG. [<picture><img src="../../../docs/marks/archive.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZIP](https://support.microsoft.com/en-us/windows/zip-and-unzip-files-8d28fa72-f2f9-712f-67df-f80cf89fd4e5), [<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z](https://www.7-zip.org/7z.html) и [<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR](https://www.rarlab.com/) использует локальную установку <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip. |

### Сравнение с вашим ПК

Тестовый ноутбук работает под управлением <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro с <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, 16 GB RAM и двумя графическими процессорами. Проверьте, какой GPU используется в игре, прежде чем сравнивать частоту кадров.

| Ваша установка | Ближайшая ссылка | Что проверить |
| --- | --- | --- |
| 🔋 Интегрированный <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon на аккумуляторе | [Десять входов в миссию](Performance.md#тесты-кампании-на-radeon) | Сравните одну и ту же миссию и режим питания. |
| 🔌 Интегрированный <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon с мощностью AC | [Миссии 1 и 7](Performance.md#повторные-тесты-при-питании-от-сети) | Сравнение работает в одной строке. Тест батареи использовал другую базовую линию. |
| 💻 <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GeForce RTX 4060 Ноутбук GPU · 8 GB VRAM | [Операция 1](Performance.md#операция-1) | В этом историческом тесте использовалась другая версия и окно выборки. |
| 🔎 8 GB Система RAM | [Предстоящий аппаратный тест](ROADMAP.md#4-замерить-производительность-на-пк-с-8-гб-озу) | На испытания запланированы четырехъядерный, восьмипоточный CPU и GPU с 4 GB VRAM. Оценка FPS отсутствует. |

<sub>Сравните два запуска на вашем собственном PC с той же миссией, настройками и режимом питания. · [Сравните два пробега на собственном PC](Comparison.md#сравнить-два-запуска)</sub>

### Платформы

[🗺️ Этапы разработки](ROADMAP.md#порядок-переноса-на-платформы) · [📊 Результаты испытаний <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](Performance.md) · [🛟 Настройка помощи](../SUPPORT.md#ошибки-при-настройке)

| Платформа | Доступность |
| --- | --- |
| <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Windows x64** | Текущая версия разработки. <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 рекомендуется. Windows 10 22H2 является целью совместимости. |
| <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Linux x86‑64** | Планируется наряду с <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android и модами. Первые тесты предназначены для <picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS с <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. <picture><img src="../../../docs/marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine и <picture><img src="../../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Proton остаются непроверенными. |
| <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Android** | Планируемые вместе с [<picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux](ROADMAP.md#11-спланировать-перенос-на-android) и модами. Поддерживаемые устройства и минимальные требования еще предстоит определить. |
| <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**macOS · Apple Silicon** | Планируется, что Vita Sync будет на следующем этапе. Первой мишенью является M1 <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mac с <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal. Маки <picture><img src="../../../docs/marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel выходят за рамки текущего плана. |
| <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Nintendo Switch** | Мы планируем порт на оригинальную консоль после порта <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS. Использование подсказок кнопок <picture><img src="../../../docs/marks/nintendo.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo на PC не требует консольной версии. |
| <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Wii U** | Мы можем исследовать порт после фазы <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch. · [Под вопросом](ROADMAP.md#возможный-порт-на-wii-u) |

<details open><summary><strong>🖥️ Спецификации <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows и время кадра</strong></summary>

#### Платформы и системные требования

<p>Сейчас доступна внутренняя сборка для <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. На каждом этапе мы будем оптимизировать производительность, повышать стабильность и улучшать лаунчер и его интерфейс.</p>

<p>На первом этапе мы планируем работать над версиями для <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux x86‑64 и <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android и параллельно разрабатывать модификации.</p>

<p>Следующий этап объединит порт на <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS и интеграцию с Vita Sync. Затем планируем перенести игру на <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a> первого поколения. После этого, возможно, появится версия для <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U.</p>

<p>Мультиплеер пока недоступен. Его запуск возможен во время разработки модификаций и версий для <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux и <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android или на этапе переноса на <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS. Дата пока не определена.</p>

[Фазы развития](ROADMAP.md#порядок-переноса-на-платформы) · [Мультиплеер](ROADMAP.md#мультиплеер)

<p>Каждая платформа нуждается в совместимой пусковой установке и времени выполнения. Публичная версия не доступна. Если версия опубликована на <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a>, проверьте операционную систему, архитектуру CPU и версию перед ее загрузкой.</p>

<p>Конфигурации для будущих версий — ориентиры для испытаний. Минимальные требования, частота кадров и даты выпуска пока не подтверждены. Не покупайте оборудование только на основании этих оценок.</p>

#### Windows — какой компьютер выбрать

<p>Предпочтительнее <a href="https://www.microsoft.com/windows/windows-11"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11</a> x64. Цель совместимости <a href="https://learn.microsoft.com/en-us/windows/release-health/status-windows-10-22H2">Windows 10 x64</a> — 22H2. Проверьте драйвер <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> и <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft Edge WebView2 Runtime</a>. Достижение домашнего экрана подтверждает, что стартовала программа лаунчера и загружен профиль. Настройка игры и геймплей требуют отдельных проверок.</p>

<p>Текущие измерения <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows используют 16 GB системы RAM. Тестирование на 8 GB еще не завершено. Видеопамять отделена.</p>

<p>Конфигурация тестового ноутбука — <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro, <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Ryzen 5 7535HS, 16 ГБ оперативной памяти и <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NVIDIA GeForce RTX 4060 Laptop GPU с 8 ГБ видеопамяти.</p>

<p>Для проверки более слабого ПК ориентируемся на 4 ядра и 8 потоков, 8 ГБ оперативной памяти и 4 ГБ видеопамяти. Это план испытаний. Стабильные 30 или 60 FPS на таком ПК пока не подтверждены.</p>

<p>На диске учитывайте распакованную игру, обновление, системное ПО, кэш шейдеров и профили. При импорте архив и извлечённые файлы могут одновременно занимать место. Проверьте свободное место до распаковки.</p>

#### Производительность и время кадра

<p>Начните с 30 FPS и невысокого разрешения рендера. На один кадр при 30 FPS отводится около 33,3 мс, при 60 FPS — 16,7 мс. Среднее значение FPS может скрывать редкие задержки.</p>

<p>В «Мониторинге» выберите «Ритм кадров». Пройдите один и тот же участок дважды после подготовки шейдеров. Не меняйте режим питания, разрешение и настройки вертикальной синхронизации между проходами.</p>

<p>При просадках сначала снизьте разрешение рендера на одну ступень. Затем отдельно проверьте сглаживание. Если разницы нет, верните качество и проверьте фоновые задачи и режим питания.</p>
</details>

<details open><summary><strong>🗓️ Планы платформы и возможные будущие порты</strong></summary>

#### Linux — план испытаний

<p>Для первых проверок предлагаем <a href="https://ubuntu.com/about/release-cycle"><picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS</a> x86‑64, 16 ГБ оперативной памяти и видеокарту с драйвером <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. Это ориентир для сравнения с <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Поддержку других дистрибутивов будем проверять отдельно.</p>

<p>Планируем сохранить <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> и <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. Отдельно проверим <a href="https://docs.mesa3d.org/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mesa</a> и драйверы производителя. В программу испытаний входят компиляция шейдеров, звук, ввод и стабильность времени кадра.</p>

<p>Потребуется адаптировать окно лаунчера, пути к профилям и блокировку файлов. Запуск через <picture><img src="../../../docs/marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine и <picture><img src="../../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Proton пока не проверяли.</p>

#### Android

<p>Работа над <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android планируется параллельно с <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux и модами. Пока нет ни одной версии или списка совместимости устройств.</p>

#### macOS и Apple Silicon

<p>Первый ориентир для испытаний — <a href="https://support.apple.com/en-us/111883"><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MacBook Air (M1, 2020)</a> с <a href="https://support.apple.com/en-sg/120282"><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS Sequoia 15</a>. Планируем сравнить модели с 8 и 16 ГБ объединённой памяти. Начать хотим с 16 ГБ. Минимальную версию macOS определим после тестов.</p>

<p>Для нативного запуска на <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apple Silicon нужна сборка <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM64. Планируем использовать <a href="https://developer.apple.com/metal/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal</a> и переводить шейдеры из <a href="https://www.khronos.org/spirv/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V</a> в <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal Shading Language. Не переносите кэш шейдеров из <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.</p>

<p>Центральный и графический процессоры используют общую память. Проверим загрузку текстур, расход памяти и плавность после прогрева ноутбука. Поддержка Mac с процессорами <picture><img src="../../../docs/marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel пока не заявлена.</p>

<p>Одновременно с переносом на <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS планируем добавить синхронизацию через Vita Sync. Сейчас эта функция недоступна.</p>

#### Оригинальная Nintendo Switch

<p>После этапа <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS планируем перенести игру на <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a> первого поколения. Сборка для консоли пока недоступна. Требования к системному ПО, объём свободного места и целевую частоту кадров уточним после испытаний.</p>

<p>Предстоит оценить доступную память, графический интерфейс и ввод, затем сравнить портативный режим и режим ТВ. Совместимость пока не подтверждена.</p>

<p>Раскладка <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console относится к подсказкам на ПК. Если вы подключили <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con или <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Pro Controller к компьютеру, продолжайте пользоваться компьютерной версией.</p>

#### Wii U

<p>Мы можем исследовать порт <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U после этапа <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch. Никаких работ по разработке не запланировано.</p>
</details>

## Первый запуск

**Держите внутреннюю установку вместе.** Старт <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified с ярлыка лаунчера. Папка предварительного просмотра зависит от других частей установки для загрузки профилей и подготовки игры. Если вы переместили только эту папку, [проверьте установку](../SUPPORT.md#проблемы-при-запуске-и-чёрный-экран), прежде чем менять какие-либо данные игрока.

1. **Создайте профиль.** Выберите аватар и язык интерфейса. Ник должен содержать 10–24 символа без пробелов. Допустимы только латинские буквы (A–Z, a–z), цифры (0–9) и знаки `! ? . _ -`. Нужны хотя бы одна заглавная буква, одна цифра и один из этих знаков. Мастер сохраняет пройденные этапы, поэтому прерванную настройку можно продолжить. · [Возобновить прерванную настройку](Profiles.md#продолжить-настройку-профиля)

   Лаунчер использует ваш язык интерфейса для заголовков файлов и папок. <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows поставляет стандартные кнопки, такие как Open и Cancel, поэтому их язык может отличаться.
2. **Выберите дисплей, графику, звук, элементы управления и настройки HUD.** Начните с по умолчанию, если вы хотите сравнить производительность позже.
3. **Открытая настройка игры.** Выберите игровое и системное программное обеспечение в любом порядке. Подтвердите обнаруженный код игры, выберите доступный язык и выберите Проверить и применить. Во время первоначальной настройки Next также применяет ваш выбор.
4. Заканчивайте создание профиля. Выберите Next, просмотрите Cheats and Information, затем выберите Create profile.
5. **Приготовьте шейдеры.** На главном экране выберите Shader Compilation в разделе Play, если вам будет предложено. Обновление драйвера или сброс кэша может потребовать другой компиляции.
6. **Подтвердите активный профиль и издание.** Если Play остается заблокированным, проверьте два ряда подготовки под ним. · [Если игра остается закрытой](../SUPPORT.md#почему-кнопка-играть-недоступна)

### С чего начать подготовку

<details><summary>У меня есть папка, PKG или архив.</summary>

Для нового издания выберите базовую игру и, необязательно, соответствующее региональное обновление. Вы можете выбрать файлы в любом порядке. Если вы включаете PUP, Лаунчер сначала устанавливает системное программное обеспечение. Он устанавливает базовую игру перед соответствующим обновлением. Для этого издания требуется 1.02. Если издание уже установлено, переключайтесь, не импортируя его снова. Для папки выберите каталог, содержащий <code>sce_sys</code>. Один PKG не нуждается в обертке ZIP. Используйте одно издание в архиве. Вы можете упаковать базовую игру, ее соответствующее обновление или и то, и другое. Проверьте планировку и пределы. · [переключаться без повторного ввоза](#5-проверьте-файлы-и-запустите-игру) · [Проверьте макет и пределы](#3-импортируйте-игру)

</details>

<details><summary>У меня есть резервная копия или только обновление</summary>

Сохраните резервную копию контент-менеджера для восстановления. Лаунчер не может импортировать его напрямую. Обновление 1.02 также нуждается в базе 1.00 с тем же названием ID. [Определить издание](Editions.md) · Проанализируйте требования к копии. · [Пересмотреть требования к копии](#2-подготовьте-личную-копию)

</details>

<details><summary>У меня есть игра, но мне все еще нужно программное обеспечение <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita.</summary>

В настройках игры используйте Download или выберите свой собственный PUP. Текущая версия 3.74 PUP проверяется отдельно от обновления игры. [Проверьте размер файла и <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256](#4-подготовьте-системное-по).

</details>

## 1 Определите своё издание

[Сравнение идентификаторов заголовков и языков игр](Editions.md)

Проверьте код игры на карте или в установленных метаданных приложения. Используйте один и тот же ID для обеих папок. Базой является 1.00, а поддерживаемым дополнительным обновлением является 1.02. Один патч не может начать игру. Выберите версию ID, прежде чем выбрать язык. PCSB00213 и PCSB00232 имеют разные языковые наборы, несмотря на то, что оба являются европейскими релизами.

## 2 Подготовьте личную копию

Используйте свою собственную копию игры. Выберите способ экспорта, разрешенный для вашей системы и местоположения. Сохраните отдельную резервную копию.

- **Поддержку консоли.** В системе с уже доступным Content Manager Assistant подключите <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita к PC, откройте Content Manager → Copy Content → <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita System to PC → Applications, выберите игру, если она указана, и скопируйте ее. Проверьте передачу приложения <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony и инструкции по резервному копированию. Это копия восстановления. Резервное копирование Content Manager не является поддерживаемым импортом лаунчера. · [передача заявки](https://manuals.playstation.net/document/en/psvita/cm/app_pc.html) · [Резервные инструкции](https://manuals.playstation.net/document/en/psvita/cm/backup_pc.html)
- **Свалка папок.** Если ваш <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita уже предоставляет авторизованный доступ к читаемым игровым файлам, найдите папку заголовка под `gro0:app` для карты или `ux0:app` для установленной игры. Скопируйте полную папку в новый каталог на PC, сохраняя имена файлов и иерархию. Скопируйте соответствующую папку из `ux0:patch` отдельно, если установлено обновление. Проверьте завершенную передачу перед отключением. См. быстрый запуск <picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K для макета каталога Vita. Его форматы установки отличаются от этой лаунчера. · [Vita3K Быстрый старт](https://vita3k.org/quickstart)
- **Существующий пакет.** Если у вас уже есть совместимый PKG из авторизованного источника, выберите его напрямую. Лаунчер не приобретает игру, обновления или отсутствующие лицензии. Зашифрованные резервные копии, неполные копии и измененные исполняемые файлы могут не пройти проверку. Переименование или помещение их в ZIP не сделает их совместимыми.

В качестве примера можно привести издание <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US. Выберите каждую папку, которая содержит `sce_sys`. Держите свои оригиналы за пределами библиотеки.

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

Создайте локальный профиль. Откройте настройки игры и выберите папку или пакет. Если база и обновление разделены, вы можете выбрать один из них. В объединенном архиве держите два каталога отдельно. Изменение названия ID устраняет предыдущий выбор источника. Лаунчер считывает локальные метаданные и проверяет Код игры и версию перед принятием выбора. Используйте 1.00 для базовой игры и 1.02 для ее дополнительного обновления. Прохождение этой проверки не гарантирует, что исполняемый файл или каждый ресурс будут совпадать.

ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z и <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR требуется [<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip](https://www.7-zip.org/) в стандартной установке <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Включите максимум одну базовую игру и одно соответствующее обновление. Неподдерживаемая версия или вторая игра в том же архиве приводит к тому, что программа-пускник отклоняет весь выбор. Импортер отклоняет дублирующие пути и зашифрованные записи. Извлекайте вложенные архивы отдельно. Автономный PKG не нуждается в архивной обертке.

**Если архив <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR не открывается**, проверьте свой собственный архив в <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip и проверьте Код игры и версию каждого элемента. Лаунчер теперь распознает обычные записи <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 с полями пустых ссылок. Если архив проходит тест, но программа лаунчера по-прежнему отказывается от него, сообщите о проблеме установки. Включает версию <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip и неупакованный размер. Держите имена файлов, пути и игровые данные в секрете. · [Сообщить о проблеме установки](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml)

### Проверка места для распаковки архива

📦 **Перед импортом** · В <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip откройте архив на верхнем уровне и выберите все записи. Используйте общий неупакованный размер в байтах. Колонка Packed Size показывает сжатые данные и может недооценивать необходимое пространство.

| Что проверить | Предел или требование |
| --- | --- |
| Архивное содержание | Не более 50 000 файлов и папок общим объёмом до 8 ГиБ после распаковки (8 589 934 592 байта). Ограничения не зависят от свободного места на диске. |
| Временный привод | Неупакованный размер плюс 256 МиБ. 3 Архив GiB после извлечения 3 328 МиБ временного пространства. |
| Библиотечный привод | Оставьте дополнительное пространство для установленной игры и обновлений. Если оба места имеют один диск, бюджет для обоих сразу. [См. измеренные размеры](Performance.md#локальное-хранилище). |

[Вычислить временное пространство на <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](Setup.md#создание-списка-проверок) · Выберите Archive и введите только количество неупакованных байтов. В примере выше введите `3221225472`. Вычисление не может проверить ваш архив или проверить диск.

## 4 Подготовьте системное ПО

Используйте немодифицированный официальный PUP от <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. В настоящее время <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified принимает только 3.74. Цель - 3.74 или более поздняя. Мы планируем добавить поддержку новых версий по мере их проверки.

| Файлы | Результат |
| --- | --- |
| Оригинальное название: <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony 3.74 PUP | Принято, когда заголовок, размер и <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 совпадают. Лаунчер проверяет локальный файл еще раз перед установкой. |
| Более поздний выпуск <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony | Дождитесь версии лаунчера, которая явно поддерживает его. Более высокий номер версии сам по себе не может подтвердить совместимость. |
| Старый, модифицированный, неполный или неизвестный PUP | Получение исходного файла непосредственно из <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Переименование файла не может изменить его содержимое. |

Откройте строку системного программного обеспечения в настройках игры. Выберите Загрузить запрос обновления со страницы поддержки [<picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation](https://www.playstation.com/en-us/support/hardware/psvita/system-software/) или выберите локальный PUP. Местный чек работает в автономном режиме. Загрузка прошивки не устанавливает игровой патч.

**Если системное программное обеспечение все еще отсутствует**, оставьте существующую папку на месте. Лаунчер проверяет установленную запись версии и два необходимых модуля на один и тот же список файлов, который использует время выполнения. Одно только название папки не может установить, что установка завершена. Выберите исходный PUP снова или используйте Download, затем проверьте системный программный индикатор.

Для официального 3.74 PUP ожидаемый размер составляет 133 834 240 байт. Обе дорожки проверяют <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. Чтобы проверить свой собственный файл в <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell, запустите следующее из каталога, содержащего его, и замените его фактическое имя.

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath .\PSVUPDAT.PUP
```

<picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 · `6EF6DC8DA6DB026F28647713E473486D770087A605C52A8D751BFCA7478386CF`

## 5 Проверьте файлы и запустите игру

[🔒 Игра закрыта](../SUPPORT.md#почему-кнопка-играть-недоступна) · [🪟 Черное окно или черный экран](../SUPPORT.md#проблемы-при-запуске-и-чёрный-экран)

1. Выберите язык игры. Используйте Check и подавайте заявку на сохранение ожидающих изменений или Check для проверки текущей настройки. Вы можете переключаться между установленными версиями, не импортируя их снова.
2. Просмотрите игровые и системные программные индикаторы.Если вы выбрали обновление, подтвердите издание и версию.
3. Вернитесь в главное меню. Если Shader Compilation находится на рассмотрении в Play, выберите его и дождитесь, пока он закончится. Изменение версий или обновление графического драйвера может потребовать нового кэша шейдера.
4. Проверьте активный профиль, затем выберите Play. Если кнопка остается заблокированной, следуйте шагу ожидания прямо под ней.

**Сохранить выбранное издание.** Если единственное установленное издание отличается от сохраненного варианта, программа лаунчера может показать его временно. Чтобы сохранить его, выберите его язык, даже если он уже выделен, затем выберите Проверить и применить. Отмена оставляет сохраненное издание без изменений. Если у вас есть несколько версий, и ни одна из них не выбрана, выберите Код игры.

Держите свою игру, PUP, сохранения и экспорт профиля в секрете. Успешная проверка хеширования устанавливает только идентификатор файла. Прежде чем поделиться скриншотом или отчетом, удалите личные пути и уведомления.

---

[С чего начать](../README.md#с-чего-начать) · [Первый запуск](#первый-запуск) · [Конфигурировать элементы управления](PLAYER.md#управление)

[Настройка игры и первый запуск](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml)

### Повторный запуск

Выберите профиль по имени и аватару. Проверьте издание в разделе «Настройка игры» и используйте Play. Повторное использование подготовленных файлов для других профилей на этом PC. После обновления драйвера или изменения масштаба рендеринга проверьте, запрашивается ли подготовка шейдера снова.

Если Play недоступен, прочитайте ожидающий шаг прямо под ним. Используйте настройку Игры → База данных, чтобы найти исходный пакет или подготовленный каталог. Поиск профилей, шейдеров или HUD для поиска помощи без открытия браузера. · [Настройка игры → База данных](Profiles.md#поиск-файлов-в-базе-данных)

## Обновления

**Какую версию вы рассматриваете?** На панели заголовков и в меню профиля отображается установленная версия <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified. Настройка игры показывает версию игры и проверяет программное обеспечение системы <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita отдельно. Например, просмотр 3.74 вместе с 1.00 является нормальным, если вы играете без дополнительного патча.

| Что изменилось | Что проверить |
| --- | --- |
| Версия <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified | В меню профиля выберите номер версии для чтения установленных примечаний к версии, если таковые имеются. Проверка обновлений не имеет источника обновлений в этой версии. Экспортируйте каждый профиль игрока перед переключением версий. Репозиторий ZIP не может обновлять лаунчер. · [Экспорт каждого профиля игрока](Profiles.md#на-исходном-пк) |
| Базовая игра · 1.00 | Проверьте свое имя ID. Если у вас есть только обновление, сначала импортируйте оригинальную игру. Пакет 1.00 не требует патча. Покрытие геймплея отслеживается отдельно. · [Проверить Код игры](Setup.md#выберите-свою-копию) · [Покрытие игрового поля](Editions.md#как-читать-результаты) |
| Официальный игровой патч · 1.02 | Оставайтесь на базе 1.00. Сопоставьте Код игры на обеих копиях и импортируйте обновление. Загрузка системного программного обеспечения не может обеспечить этот патч. · [импортировать обновление](#3-импортируйте-игру) |
| Программное обеспечение <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita · 3.74 только в этой версии | Используйте Настройка Игры → Системное программное обеспечение. Выберите Загрузить или использовать PUP из поддержки [<picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation](https://www.playstation.com/en-us/support/hardware/psvita/system-software/). Это не обновляет игру. · [Настройка игры System Software](#4-подготовьте-системное-по) |
| Графический драйвер | Проверьте готовность шейдера ниже Play. Если подготовка еще не завершена, дайте ей закончить, прежде чем сравнивать производительность. · [Сравнение результатов](Comparison.md#сравнить-два-запуска) |

<details>
<summary>До и после изменения версии</summary>

**Прежде чем** · Завершите сеанс и вернитесь к программе лаунчера. Держите предыдущий экспорт неповрежденным и сохраните новый под другим именем. ZIP-профили содержат персональные данные и не зашифрованы. Держите их в тайне.

**После** · Подтвердите активный игрок, Код игры и версию игры. Используйте контрольный список профиля, чтобы сравнить знакомый контрольный пункт, предустановленный HUD и заработанный трофейный счет. Если прогресс выглядит неправильно, сделайте паузу, прежде чем писать новый сейв. · [Контрольный список профилей](Profiles.md#проверка-результата-переноса) · [пауза перед написанием нового сейва](Profiles.md#пропал-прогресс)

Скопируйте этот блок в приватную записку, чтобы сравнить два сеанса.

```text
Сборка лаунчера до и после
Код игры и версия до и после
Проверка системного ПО
Версия драйвера и готовность шейдеров
Контрольная точка, пресет HUD и количество трофеев
Первое замеченное отличие
```

</details>

**Что-то перестало работать?** Если то же самое действие работало на предыдущей версии, сообщите о регрессии. Если настройка не завершена, [определите первый заблокированный шаг](../SUPPORT.md#ошибки-при-настройке). Вы можете сообщить о наблюдении без переустановки более старой версии. · [сообщать о регрессии](Reports.md#раньше-это-работало)

## Справка лаунчера

<details open><summary><strong>🎮 Настройка PC, профили и главное меню</strong></summary>

#### Windows 11 и Windows 10, подготовка ПК

<p><strong>Рекомендуемая система.</strong> Используйте официальную лицензированную и активированную <a href="https://www.microsoft.com/windows/windows-11"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11</a> x64 с актуальными обновлениями. Для домашнего ПК подойдёт редакция Home или Pro. Отдельная подписка <a href="https://www.microsoft.com/microsoft-365"><picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft 365</a> для лаунчера не нужна. Программа не запрашивает ключ <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows и не управляет активацией.</p>

<p>Совместимость с <a href="https://support.microsoft.com/en-us/windows/deployment/updates-lifecycle/windows-10-support-has-ended-on-october-14-2025"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10</a>. Стандартная поддержка Windows 10 Home и Pro завершилась 14 октября 2025 года. У выпусков LTSC и программ расширенных обновлений свои сроки. Возможность запуска зависит от сборки ОС, драйверов и системных компонентов. Проверка всех выпусков Windows 10 не проводилась.</p>

<p><strong>Интерфейс и игра.</strong> В комплект поставки <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 входит.<picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NET. Меню требует <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft Edge WebView2 Runtime</a>. Если окно пустое, проверьте время выполнения и отремонтируйте его с помощью установщика Microsoft, если это необходимо. Игровой рендерер нуждается в драйвере <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. Получите обновления драйверов от производителя графики или PC.</p>

#### Первый запуск и персонализация

<p>При первом запуске или при добавлении профиля нажмите на карандаш и выберите один из 27 аватаров. Укажите язык меню. Введите ник длиной 10–24 символа без пробелов. Разрешены только латинские буквы, цифры и знаки <code>! ? . _ -</code>. Нужны хотя бы одна заглавная буква, одна цифра и один из этих знаков.</p>

<p>Девять сегментов внизу показывают этап настройки. После выбора имени по очереди откроются «Экран», «Графика», «Звук», «Управление», «Интерфейс (HUD)», «Подготовка игры», «Читы» и «Информация». Включать читы необязательно.</p>

<p>Настройки сохраняются по мере изменения. Кнопки «Назад» и «Далее» переключают шаги. Если закрыть лаунчер после сохранения имени, при следующем запуске вы продолжите с того же шага. Нажмите «Создать профиль», чтобы открыть главное меню.</p>

<p>Первый профиль обязателен. Чтобы прервать создание дополнительного профиля, нажмите «Отмена» под индикатором прогресса. Через две секунды станет доступна кнопка «Остановить». Она удалит незавершённый профиль. Затем проверьте, какой профиль выбран.</p>

#### Главное меню и порядок запуска

<p>С чего начать. В главном меню выберите профиль. Если «Играть» недоступно, раскройте пункты под кнопкой запуска. Сначала подтвердите установку игры и системного ПО, затем подготовьте шейдеры. Для перехода к настройкам экрана, графики, управления, HUD и звука запускать миссию не требуется.</p>

<p><strong>Сохранение изменений.</strong> В обычных настройках изменения применяются по мере ввода. Нажмите «Сохранить», чтобы оставить их. Если при выходе появится вопрос «Сохранить изменения?», выберите «Сохранить» или «Отменить». Именованные пресеты создаются отдельно.</p>

<p><a href="PLAYER.md#музыка-в-меню">Музыка в меню</a>. На главном экране выберите запись, чтобы приостановить или возобновить воспроизведение. Если трек не загружается, снова выберите запись для повторного использования. Перетащите форму волны с помощью мыши или пальца, чтобы искать. С сфокусированной кнопкой записи нажмите <kbd>Tab</kbd>, чтобы достичь временной шкалы. Нажмите левую или правую клавишу стрелки, чтобы двигаться одну секунду за раз. На контроллере сфокусируйте временную шкалу, нажмите Confirm, затем нажмите влево или вправо на D-pad. Нажмите «Подтвердить» или «Вернуться», чтобы закончить.</p>

<p><strong>Служебные ссылки.</strong> В нижней части домашнего экрана левый код QR открывает <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>. Доска благодарностей ссылается на <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a>. В верхней части информации три кода QR открывают профиль GitHub <a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>, <a href="https://github.com/VasyanVC/Reclassified">Reclassified</a> и <a href="https://boosty.to/vasyanvc">Boosty</a>. Чтобы открыть частный репозиторий Reclassified, войдите в <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub с учетной записью, которая имеет доступ. Репозиторий ZIP содержит документацию и ресурсы поддержки. Он не включает в себя игровую версию. Модификации Native Sync пока не доступны. Native Sync - это текущая метка меню. В дорожной карте в качестве запланированной работы указана интеграция Vita Sync. · <a href="ROADMAP.md#порядок-переноса-на-платформы">дорожная карта</a></p>
</details>

<details open><summary><strong>📦 Пакеты, архивы и временные файлы</strong></summary>

#### Ваша копия игры и системное ПО

<p><strong>Исходные файлы.</strong> В «Подготовке игры» выберите папку или пакет со своей игрой. Если это разрешают применимое право и условия использования, можно подготовить локальный образ (дамп) своего экземпляра. Проверьте регион и версию обновления. Пакеты разных изданий могут быть несовместимы.</p>

<p><strong>Системное ПО.</strong> Для запуска требуется отдельное системное ПО. При его получении и использовании соблюдайте условия поставщика. Порядок работы с файлом PUP описан в разделе установки системного ПО.</p>

<p><strong>Проверка.</strong> Выберите Check, чтобы обновить статус установленных файлов. Готовый указывает на техническую проверку совместимости, которая не может установить происхождение или предоставить права. База данных показывает, где находится источник и подготовленные данные.</p>

<p><strong>Сохранения.</strong> Можно начать с нового профиля или импортировать свой архив. До импорта и сброса прогресса сделайте резервную копию. Сохраняйте оригиналы игры, обновления и личные файлы отдельно от рабочей библиотеки.</p>

#### Подготовка игры и проверка версии

<p><strong>Порядок действий.</strong> Выберите папку или пакет игры и системное программное обеспечение в любом порядке. Версии 1.00 достаточно для обычной игры. Требуется соответствующее обновление 1.02. Выберите язык и выберите Проверить и применить. При первоначальной настройке Next также применяет эти изменения.</p>

<p><strong>Региональные издания.</strong> PCSE00097 (<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US), PCSB00213 (<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Европа), PCSB00232 (Россия и Польша) и PCSG00135 (<picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Япония) используют отдельные папки. Версия 1.00 требует соответствующего регионального времени выполнения. Дополнительное обновление 1.02 должно соответствовать региону вашей игры. Доступные языки варьируются в зависимости от издания. Некоторые улучшения и читы нацелены на 1.02.</p>

<p><strong>Смена региона.</strong> В настройках игры выберите установленное издание и доступный язык. Вы можете переключаться, не импортируя одни и те же файлы. Выберите Check и нанесите, затем проверьте готовность шейдера. Ваш активный профиль запоминает выбор. Используйте отдельные профили, чтобы держать прогресс отдельно.</p>

<p><strong>Папка и пакет.</strong> Выберите каталог игры для извлеченных данных. В комплект поставки входят PKG, ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z и <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Расширение позволяет выбрать файл, но содержимое по-прежнему нуждается в ожидаемом макете. Обновление не может заменить базовую игру. Вы можете выбрать файлы в любом порядке. Если PUP включен, Лаунчер сначала устанавливает его, затем базовую игру, а затем соответствующее обновление.</p>

<p><strong>Если проверка не прошла.</strong> Убедитесь, что папка доступна, что диск имеет свободное пространство и что версия пакета совпадает. Сохранить прогресс, прежде чем импортировать снова. Избегайте смешивания файлов с чужой установкой. <a href="Editions.md#найти-издание-по-языку-игры">Проверьте языки для каждого заголовка ID</a>, прежде чем импортировать другое издание.</p>

#### Импорт ZIP, 7z, RAR и PKG

<p><strong>Через лаунчер.</strong> В настройках игры выберите опцию пакета. Для ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z и <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR эта версия называется установкой <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> по адресу <code>C:\Program Files\7-Zip\7z.exe</code>. Отдельный PKG может быть выбран непосредственно без предварительной установки его в ZIP.</p>

<p><strong>Что можно объединять.</strong> Подготовьте архив одного издания. Внутри допускается одна основная игра и одно обновление либо один из этих компонентов. Лаунчер ищет пакеты PKG и каталоги со служебным файлом sce_sys/param.sfo. Если игра находится во вложенном ZIP-архиве, сначала распакуйте его отдельно.</p>

<p><strong>Если удобнее распаковать вручную.</strong> Откройте собственный архив в <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip, выберите «Извлечь» и укажите отдельную пустую папку. Сохраните структуру подкаталогов. Если получили PKG, выберите этот файл в лаунчере. Для распакованной игры укажите папку, непосредственно содержащую sce_sys. Не объединяйте вручную каталоги разных изданий.</p>

#### Ограничения импорта и временные файлы

<p><strong>До извлечения.</strong> Импортёр проверяет список записей. Архивы с паролем, ссылками, повторяющимися путями или путями, выходящими за пределы папки извлечения, отклоняются. Допускается до 50 000 записей и до 8 ГиБ суммарного распакованного объёма. Эти ограничения относятся к архивному импорту этой версии.</p>

<p><strong>Свободное место.</strong> На диске временной папки требуется место для распакованного содержимого и запас не менее 256 МиБ. Рабочая библиотека дополнительно занимает место на диске назначения. Даже если библиотека находится на другом диске, проверьте свободное место во временной папке <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.</p>

<p><strong>После извлечения.</strong> На распаковку отводится до пяти минут. Затем проверяются пути полученных файлов, тип пакета и издание. При штатном завершении работы с выбранным архивом лаунчер очищает временный каталог. Эти проверки не удостоверяют происхождение материалов. Используйте архивы из доверенного источника.</p>
</details>

<details open><summary><strong>💾 Системное программное обеспечение, языки и хранилище</strong></summary>

#### Загрузка и установка системного ПО

<p><strong>Два способа установки.</strong> Выберите.pup или выберите Download. Оба пути в настоящее время проверяют официальный размер файла <a href="https://www.playstation.com/en-ca/legal/ps-vita-system-software-license-agreement/"><picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita</a> 3.74 и <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a> по известным значениям. Несоответствия отвергаются.</p>

<p><strong>Как работает загрузка.</strong> Лаунчер запрашивает страницу поставщика и находит обновление системы. Доступность зависит от поставщика. Адреса, региональная доступность и условия могут меняться. Если загрузка не удалась, вы можете выбрать совместимый файл, который вы законно получили ранее. Ссылка PSVUPDAT.PUP открывает страницу <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony с информацией об обновлении. Если Лаунчер по-прежнему сообщает об отсутствующих файлах, оставьте папку на месте. Переустановите системное программное обеспечение с помощью Download или оригинального 3.74 PUP. Лаунчер проверяет запись версии и два необходимых модуля. · <a href="#4-подготовьте-системное-по">Переустановить системное программное обеспечение</a></p>

<p><strong>Что устанавливается отдельно.</strong> Обновление системного ПО и обновление самой игры выполняют разные задачи. Установка одного не обновляет другое. Команда загрузки системного ПО не скачивает уровни, сохранения или обновление игры.</p>

#### Язык лаунчера, язык игры и регион

<p><strong>Язык меню.</strong> Применение игрового языка также устанавливает лаунчер и языки оверлея. Затем вы можете изменить язык интерфейса в меню профиля. Этот выбор сохраняется для активного профиля. Это влияет на ярлыки, сообщения, оповещения о пропуске и локальные уведомления о трофеях. В игре текст, диалоги и видео остаются неизменными.</p>

<p><strong>Язык игры.</strong> Лаунчер проверяет выбор по языкам, обнаруженным в установке. Если язык отсутствует, проверьте свою редакцию и файлы. Селектор не загружает переводы или не предоставляет отсутствующие голосовые записи.</p>

<p><strong>Регион и перенос.</strong> Регион помогает отличать выпуски игры. Перед переносом сохранений между изданиями создайте резервную копию. Совпадение языка не гарантирует, что другая версия распознает прогресс или обновление.</p>

#### База данных, рабочие файлы и резервные копии

<p><strong>Расположение файлов.</strong> Открытая настройка игры → База данных. Выберите установленное издание, чтобы найти исходный пакет, извлеченные файлы, носители, активы, системное программное обеспечение, профиль, лаунчер и диагностику. Show выбирает файл. Открытый входит в папку. Записи зависят от имеющихся данных.</p>

<p><strong>Запись на диск.</strong> Импорт, распаковка, подготовка к запуску, изменение параметров и игра создают или обновляют данные на диске. Храните независимую копию исходного образа и системного обновления. Рабочую библиотеку не следует считать неизменяемым архивом.</p>

<p><strong>Перед переносом.</strong> Завершите игру и дождитесь окончания операций с файлами. Экспортируйте нужные профили отдельно. После переноса убедитесь, что лаунчер видит библиотеку, профиль загружается и прогресс доступен. До проверки сохраните прежние копии.</p>
</details>

---

<sub>[↑ Вернуться к разделу 🎮 Первый запуск](README.md#первый-запуск) · [Все руководства](README.md) · [Получить помощь](../SUPPORT.md#найти-решение-по-симптому)</sub>
