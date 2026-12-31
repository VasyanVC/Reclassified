// The original settings panels use homeCopy. These are the remaining labels
// from the native utility pages, which share the same RU / EN selector.
const desktopUtilityLabels = {
  '← На главную':'← Home', '← Настройки профиля':'← Profile settings',
  'Информация':'Information', 'Версия для Windows':'Windows edition',
  'Обслуживание':'Maintenance', 'Общие настройки':'General settings',
  'Первичная настройка':'Game setup', 'Журнал сеанса':'Session log',
  'Показать':'Show', 'Скрыть':'Hide', 'Открыть':'Open', 'Закрыть':'Close',
  'Удобства':'Quality of life', 'Подсказки в игре':'In-game indicators',
  'Маркер убийства':'Elimination marker', 'Индикатор стойки':'Stance indicator',
  'Подсказки кнопок снаряжения':'Equipment button prompts', 'Подсказка смены оружия':'Switch weapon prompt',
  'Игра':'Gameplay', 'Камера и частота кадров':'Camera and frame rate',
  'Горизонтальный угол обзора':'Horizontal field of view', 'Оригинальный угол':'Original field of view',
  'Дополнительные параметры':'Additional settings', 'Частота кадров':'Frame rate',
  'Офлайн-читы':'Offline cheats', 'Изменения предназначены для одного сеанса.':'Changes apply to the practice session.',
  'Игровой процесс':'Gameplay', 'Результаты миссий':'Mission results', 'Локальный профиль':'Local profile',
  'Неуязвимость':'Invincibility', 'Бесконечные патроны для оружия и модулей':'Infinite ammo for weapons and attachments',
  'Убийство с одного попадания':'One-hit eliminations', 'Бесконечные гранаты':'Unlimited grenades',
  'Бесконечное тактическое снаряжение':'Unlimited tactical equipment',
  'Разблокировать миссии и спецоперации':'Unlock missions and special operations',
  'Три звезды во всех миссиях':'Three stars on all missions', 'Максимальные очки':'Maximum score',
  'Лучшее время 00:01.0':'Best time of 00:01.0', 'Максимальный уровень аккаунта':'Maximum account level',
  'Сброс прогресса на сеанс':'Reset progress for this session', 'Сброс трофеев на сеанс':'Reset trophies for this session',
  'Хранилище':'Storage', 'Файлы игры':'Game files', 'Игровые файлы':'Game files',
  'Импорт':'Import', 'Сборка':'Build', 'Собрать':'Build', 'Каталог сохранений':'Save folder',
  'Расположение библиотеки':'Library location', 'Перенести':'Move', 'Переносимые данные':'Portable data',
  'Настроить':'Configure', 'Данные профиля':'Profile data', 'Архив и перенос':'Backup and transfer', 'Профили':'Profiles',
  'Синхронизация консоли':'Console sync', 'Подключение консоли':'Console connection',
  'Найти консоль':'Find console', 'Отвязать':'Unpair', 'Состояние':'Status', 'Проверить':'Check',
  'Консоль не привязана':'No console paired', 'Консоль подключена':'Console connected',
  'Сохранения':'Save data', 'Сравнить':'Compare', 'Копирование':'Copy saves',
  'С консоли на ПК':'Console to PC', 'С ПК на консоль':'PC to console', 'Подключить консоль':'Pair a console',
  'IP-адрес':'IP address', 'Код с экрана консоли':'Code shown on your console', 'Подключить':'Pair',
  'Удалить привязку консоли?':'Unpair this console?', 'Заменить сохранение на устройстве-получателе?':'Replace the save on the receiving device?',
  'Подтвердить':'Confirm', 'Отмена':'Cancel', 'Журнал сеанса пуст.':'The session log is empty.'
};

function localizeDesktopUtility(root) {
  if (homeLanguage !== 'en') return;
  const translate = value => {
    const key = value.trim();
    return Object.hasOwn(desktopUtilityLabels,key) ? value.replace(key,desktopUtilityLabels[key]) : value;
  };
  const nodes = document.createTreeWalker(root, NodeFilter.SHOW_TEXT);
  while (nodes.nextNode()) {
    const node = nodes.currentNode;
    if (node.parentElement.closest('input,textarea,pre,.trophy-title')) continue;
    const text = translate(node.textContent);
    if (node.textContent !== text) node.textContent = text;
  }
  for (const element of root.querySelectorAll('[aria-label]')) {
    element.setAttribute('aria-label',translate(element.getAttribute('aria-label')));
  }
}
