# Вопросы и сообщения об ошибках

**[<img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский&nbsp;✓](Community.md)** · [<img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English](../../../docs/Community.md) · [<img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch](../../de/docs/Community.md) · [<img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français](../../fr/docs/Community.md) · [<img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español](../../es/docs/Community.md) · [<img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano](../../it/docs/Community.md) · [<img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski](../../pl/docs/Community.md) · [<img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語](../../ja/docs/Community.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#с-чего-начать) › [Все руководства](README.md) › [🛟 Решение проблем](README.md#решение-проблем)</sub>

Сначала загляните в раздел «[Поддержка](../SUPPORT.md#найти-решение-по-симптому)». Вопросы и идеи обсуждайте в [Discussions](https://github.com/VasyanVC/Reclassified/discussions). Для конкретной ошибки или предложения новой функции используйте [Issues](../SUPPORT.md#выбрать-форму-обращения).

## Куда обратиться

| Ваша задача | Куда обратиться | Что указать |
| --- | --- | --- |
| 🗺️ Задать вопрос о будущем порте | [Планы по платформам](ROADMAP.md#порядок-переноса-на-платформы) | Сначала проверьте статус порта. Если предлагаете новую идею, поясните, что хотите делать на этом устройстве. |
| 💬 Получить помощь с установкой или профилем | [Q&A](https://github.com/VasyanVC/Reclassified/discussions/categories/q-a) | Один вопрос, ссылка на использованное руководство и последний успешный шаг |
| 💡 Сравнить варианты улучшения | [Ideas](https://github.com/VasyanVC/Reclassified/discussions/categories/ideas) | Задача игрока, варианты решения и их ограничения |
| 📊 Поделиться макетом HUD, настройками или результатами замера | [Show and tell](https://github.com/VasyanVC/Reclassified/discussions/categories/show-and-tell) | Настройки в виде текста, сцена, результат и ограничения |
| 🐞 Описать сбой или регрессию | [Issues](../SUPPORT.md#выбрать-форму-обращения) | Первый признак сбоя, ожидаемое поведение и номер сборки, если он известен |
| 🛠️ Предложить конкретное изменение | [Предложить функцию](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) | Конкретный результат и способ его проверки |

В Q&A отметьте как ответ сообщение, которое помогло решить проблему. Когда идея оформится в конкретное предложение, создайте одно обращение со ссылкой на обсуждение. Если подозреваете ошибку, по возможности добавьте новые наблюдения к существующему обращению. Для конфиденциальных сообщений см. [политику безопасности](../SECURITY.md).

## Примеры

**Q&A** · «Как сохранить макет HUD при переходе на другой ПК?» Укажите, экспортировали ли вы профиль и выбрали ли то же издание. Перед публикацией [прочитайте руководство по переносу](Profiles.md). Не публикуйте ZIP-архив.

**Ideas** · «Какие изменения стоит выделить при предпросмотре макета?» Опишите задачу и сравните варианты, прежде чем предлагать конкретную реализацию.

**Show and tell** · «Я сравнил компактный режим и режим контроля равномерности вывода кадров в одной сцене». Опишите обе конфигурации, масштаб экрана и то, какие показатели остались читаемыми. Для замеров используйте [методику сравнения](Comparison.md). По короткому тесту на одном ПК нельзя судить обо всех системах.

[Посмотреть открытые предложения](Feedback.md#предложить-улучшение) · [Сообщить об ошибке](Reports.md) · [Сообщить об ошибке перевода](Feedback.md#сообщить-о-проблеме-с-переводом)

## Поделиться результатом проверки совместимости

**[Посмотреть результаты тестов](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+sort%3Aupdated-desc)** · [Узнать, что уже проверено](Setup.md#выберите-издание) · [История проверок](../CHANGELOG.md#результаты-тестов)

В [руководстве по установке](Setup.md#выберите-издание) выберите издание и версию игры. Сначала поищите существующий отчёт. Чтобы сообщить об успешном сеансе или частичной проверке, выберите «Поделиться результатом проверки». Сверьте код и версию игры в форме и дополните предложенный заголовок названием сцены или описанием действия.

### Какой этап проверки выбрать?

Укажите самый поздний этап, который видели лично. Даже короткий тест полезен, если вы сами решили его завершить.

| Что вы подтвердили | Выберите в форме | Отчёты |
| --- | --- | --- |
| Лаунчер открылся или проверил файлы | **Launcher or setup only** | [Поиск](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Launcher+or+setup+only%22+sort%3Aupdated-desc) |
| Появился титульный экран или меню самой игры | **Title screen or menus** | [Поиск](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Title+screen+or+menus%22+sort%3Aupdated-desc) |
| Удалось управлять персонажем в миссии или игровом режиме | **Mission or mode entered** | [Поиск](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Mission+or+mode+entered%22+sort%3Aupdated-desc) |
| Вы прошли одну миссию или завершили игровой режим | **Mission or mode completed** | [Поиск](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Mission+or+mode+completed%22+sort%3Aupdated-desc) |
| Вы прошли всю кампанию в этом издании и этой версии | **Full campaign completed** | [Поиск](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Full+campaign+completed%22+sort%3Aupdated-desc) |
| Вы проверили отдельную функцию, например перенос профиля | **Other check** | [Поиск](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Other+check%22+sort%3Aupdated-desc) |

<sub>Поиск по названию этапа охватывает открытые и закрытые отчёты о совместимости. Чтобы сузить результаты, добавьте код и версию игры (например, <code>PCSB00232 1.02</code>). Если список пуст, подходящих отчётов не найдено.</sub>

*Пример* · «Я начал операцию 1, немного прошёл и поставил игру на паузу. На этом я завершил сеанс». Выберите Mission or mode entered и укажите, где остановились.

Если ошибку уже обсуждают, [ответьте в существующей теме](Reports.md#скопировать-шаблон-комментария). Для нового сбоя используйте [формы сообщений об ошибках](../SUPPORT.md#выбрать-форму-обращения). Наблюдения сообщества не меняют автоматически [таблицу проверенной совместимости](Compatibility.csv).

## Шаблон отчёта

**Выберите подходящий формат.** Запишите наблюдения в этот шаблон. Для сравнения замеров [укажите результаты обоих запусков](Comparison.md#сравнить-два-запуска). По конфиденциальным вопросам следуйте [политике безопасности](../SECURITY.md).

Скопируйте текст, удалите лишние строки и проверьте его перед публикацией.

```text
Сборка, код и версия игры
ОС, процессор, видеокарта, оперативная память и драйвер
Сцена, управление и настройки
Последний достигнутый этап и причина окончания теста
Последние действия или шаги для воспроизведения
Ожидаемый и фактический результат
Количество повторов, FPS и время кадра
```

Не прикладывайте файлы игры, обновления, ключи, прошивку, дампы памяти, преобразованный код, архивы сохранений или личные пути. Проверьте, не попали ли в углы снимков экрана уведомления и имена учётных записей.

---

[С чего начать](../README.md#с-чего-начать) · [Рекомендации для участников](../CONTRIBUTING.md) · [Политика безопасности](../SECURITY.md)

---

<sub>[↑ Назад к разделу «🛟 Решение проблем»](README.md#решение-проблем) · [Все руководства](README.md) · [Получить помощь](../SUPPORT.md#найти-решение-по-симптому)</sub>

**[<img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский&nbsp;✓](Community.md)** · [<img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English](../../../docs/Community.md) · [<img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch](../../de/docs/Community.md) · [<img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français](../../fr/docs/Community.md) · [<img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español](../../es/docs/Community.md) · [<img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano](../../it/docs/Community.md) · [<img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski](../../pl/docs/Community.md) · [<img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語](../../ja/docs/Community.md)
