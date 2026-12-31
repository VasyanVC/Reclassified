/* Desktop profile state belongs to the native profile store. */
function cascadeHydrateProfiles(snapshot) {
  const active = snapshot.profiles?.findIndex(row => row.id === snapshot.active);
  if (!Number.isInteger(active) || active < 0) throw new Error(setupText('Активный профиль недоступен.|The active profile is unavailable.|Das aktive Profil ist nicht verfügbar.|Le profil actif est indisponible.|El perfil activo no está disponible.|Il profilo attivo non è disponibile.|Aktywny profil jest niedostępny.|使用中のプロフィールは利用できません。'));
  const previous = new Map(state.profiles.map(entry => [entry.id, entry]));
  state.profiles = snapshot.profiles.map(record => {
    const entry = previous.get(record.id) || newProfile(record.name);
    const selected = record.id === snapshot.active;
    return Object.assign(entry, {
      id:record.id, name:record.name, avatarType:avatarTypesByCode.get(record.shape)??defaultAvatar,
      playSeconds:selected ? snapshot.playSeconds : null,
      playSessions:selected ? snapshot.playSessions : null,
      firstLaunch:selected ? snapshot.firstLaunch : null,
      lastLaunch:selected ? snapshot.lastLaunch : null,
      gameStats:selected ? cleanGameStats(snapshot.gameStats) : {},
      earnedTrophies:selected ? (snapshot.earnedTrophies || []) : [],
    });
  });
  state.selected = active;
}

let cascadeProfileBusy = false;
async function cascadeProfileOperation(run, onError = error => notice(error.message)) {
  if (cascadeProfileBusy || desktopBusy) return;
  cascadeProfileBusy = true;
  const focus = document.activeElement;
  const surfaces = [launcher, accountDialog, liveDialog, gameSetup, byId('dialog')].filter(surface=>surface && !surface.inert);
  for (const surface of surfaces) surface.inert = true;
  try {
    await flushCascadeHudPresets();
    await flushSettings();
    await run();
    return true;
  } catch (error) {
    onError(error);
    return false;
  } finally {
    for (const surface of surfaces) surface.inert = false;
    cascadeProfileBusy = false;
    if (document.activeElement===document.body && focus?.isConnected && focus.getClientRects().length)
      focus.focus({preventScroll:true});
  }
}

function cascadeSelectProfile(id, openSettings = false) {
  return cascadeProfileOperation(async () => {
    if (profile().id !== id) {
      let next;
      try { next=await nativeRequest('activate',id); }
      catch(error) {
        next=await nativeRequest('state').catch(()=>null);
        if (!next) throw error;
        if (next.active!==id) {
          if (readNativeState(next)) render();
          throw error;
        }
      }
      if (!readNativeState(next)) throw identityChanged();
      render();
      if (next.active!==id) throw identityChanged();
    }
    if (resumeOnboarding()) return;
    if (openSettings) showAccountForm('settings');
    else accountMenu.querySelector('[aria-current=true]')?.focus({preventScroll:true});
  });
}

function cascadeSaveProfile(event) {
  event.preventDefault();
  const session = nickSession;
  if (!session || event.currentTarget !== session.form || cascadeProfileBusy || desktopBusy) return;
  const {form,kind} = session;
  session.touched = true;
  updateLiveEditor();
  const save = form.querySelector('[data-live-save]');
  if (save.disabled) return;
  const name = form.elements.nickname.value;
  if (kind === 'create') return saveIdentity(session,name);
  const avatar = form.querySelector('[name="portrait"]:checked').value;
  const original = profile().id;
  save.disabled = true;
  return cascadeProfileOperation(async () => {
    if (profile().id !== original) throw new Error(setupText('Выбран другой профиль.|Another profile was selected.|Ein anderes Profil wurde ausgewählt.|Un autre profil a été sélectionné.|Se ha seleccionado otro perfil.|È stato selezionato un altro profilo.|Wybrano inny profil.|別のプロフィールが選択されました。'));
    let changed = false;
    try {
      if (kind === 'create' || profile().name !== name) {
        readNativeState(await nativeRequest(kind === 'create' ? 'create' : 'rename', name));
        changed = true;
      }
      if (profile().avatarType !== avatar) {
        readNativeState(await nativeRequest('avatar',String(avatarTypes[avatar][0])+(avatar==='engineer'?'1':'0')));
      }
    } catch (error) {
      if (changed) {
        closeNickEditor(false,true);
        render();
        throw new Error(setupText('Имя сохранено. Не удалось сохранить аватар.|Name saved. Could not save the avatar.|Name gespeichert. Der Avatar konnte nicht gespeichert werden.|Nom enregistré. Impossible d’enregistrer l’avatar.|Nombre guardado. No se pudo guardar el avatar.|Nome salvato. Impossibile salvare l’avatar.|Nazwa zapisana. Nie udało się zapisać awatara.|名前は保存されましたが、アバターを保存できませんでした。'));
      }
      throw error;
    }
    closeNickEditor();
    const card = glassPanel.querySelector('.live-identity-name');
    if (card) { card.textContent = card.title = profileDisplayName(); }
    const photo = glassPanel.querySelector('.live-identity-portrait');
    if (photo) photo.innerHTML = portrait(profile().avatarType);
    renderAccount(currentPage());
    if (kind === 'create') go('profiles');
    notice(profileText(kind === 'create' ? 'Профиль создан' : 'Профиль обновлён'));
  },error => {
    if (form.isConnected && nickSession === session) {
      updateLiveEditor();
      form.querySelector('#nick-error').textContent = error.message;
    } else notice(error.message);
  });
}

function cascadeArchive(action) {
  return cascadeProfileOperation(async () => {
    const known=new Set(state.profiles.map(entry=>entry.id));
    let snapshot, problem;
    try { snapshot=await nativeRequest(action); }
    catch(error) {
      if (action!=='import') throw error;
      // Import creates a new player. Reconcile a lost confirmation without
      // submitting the same archive a second time.
      snapshot=await nativeRequest('state').catch(()=>null);
      if (!snapshot) throw error;
      problem=error;
    }
    if (!snapshot) return;
    if (action === 'import') {
      if (!readNativeState(snapshot)) throw identityChanged();
      closeNickEditor(false,true);
      render();
      if (known.has(snapshot.active) || snapshot.profiles.length!==known.size+1 ||
          snapshot.profiles.some(row=>row.id!==snapshot.active && !known.has(row.id)))
        throw problem??identityChanged();
    }
    notice(profileText(action === 'export' ? 'Профиль экспортирован' : 'Профиль импортирован'));
  });
}

let releasePending = false;
async function cascadeLoadRelease(manual = false) {
  if (releasePending) return;
  releasePending = true;
  releaseState = 'checking';
  window.dispatchEvent(new Event('cascade-release'));
  const started = performance.now();
  try {
    const status = await nativeRequest('release-status');
    if (manual) await new Promise(resolve => setTimeout(resolve, Math.max(0, 650 - (performance.now() - started))));
    cascadeRelease = status;
    installedVersion = status.installed || '—';
    availableVersion = status.available || '';
    releaseState = status.status;
  } catch {
    releaseState = 'offline';
  } finally {
    releasePending = false;
  }
  window.dispatchEvent(new Event('cascade-release'));
}

const cascadeProfileLabels = {
  'Предпросмотр профиля':'Profile preview','Профиль создан':'Profile created','Профиль обновлён':'Profile updated',
  'Профиль экспортирован':'Profile exported','Профиль импортирован':'Profile imported',
  'Профиль удалён':'Profile deleted','Прогресс сброшен':'Progress reset',
  'Создать профиль':'Create profile','Настройки профиля':'Profile settings','Профиль':'Profile',
  'Редактировать':'Edit','Редактировать профиль':'Edit profile','Никнейм':'Nickname',
  'Требования к никнейму':'Nickname requirements','Только английские буквы, цифры и ! ? . _ -':'English letters, digits and ! ? . _ - only',
  'От 10 до 24 символов':'10 to 24 characters','Хотя бы одна цифра':'At least one digit',
  'Хотя бы одна заглавная буква':'At least one uppercase letter','Хотя бы один спецсимвол':'At least one special character',
  '— выполнено':'— met','— ещё не выполнено':'— not met','Этот никнейм уже занят.':'This nickname is already taken.',
  'Выбор аватара':'Avatar selection','Выбрать аватар':'Choose portrait','Изменить аватар':'Change portrait',
  'Закрыть выбор аватара':'Close portrait picker','Предпросмотр':'Preview','Вудс':'Woods','Мейсон':'Mason',
  'Локальные профили':'Local profiles','Создать':'Create','Сохранить':'Save','Отмена':'Cancel','Закрыть':'Close',
  'Перенос':'Transfer','Прогресс':'Progress','Импортировать':'Import','Экспортировать':'Export',
  'Сбросить прогресс':'Reset progress','Удалить профиль':'Delete profile','Сбросить прогресс?':'Reset progress?',
  'Удалить профиль?':'Delete profile?','Сначала создайте другой профиль.':'Create another profile first.',
  'Это действие нельзя отменить.':'This action cannot be undone.','Можно подтвердить':'Ready to confirm',
  'Подтверждение доступно.':'Confirmation is available.','Время в игре':'Time played',
  'Трофеи':'Trophies','Прогресс трофеев':'Trophy progress','Игровая статистика':'Game statistics',
  'Здесь появятся данные после игры.':'Statistics will appear here after you play.','Подробная игровая статистика':'Detailed gameplay statistics','Подробнее о трофеях':'Trophy details',
  'Разделы статистики':'Statistics categories','Эквивалент в сутках':'Equivalent in days','Все трофеи':'All trophies',
  'К выбору профиля':'Back to profiles','Действия с профилем':'Profile actions','Прогресс и профиль':'Progress and profile',
  'Бой':'Combat','Движение':'Movement','Операции':'Operations','Время в бою':'Time in combat',
  'Ликвидации с начала учёта':'Eliminations since tracking began','Машины уничтожены в операциях':'Vehicles destroyed in Operations',
  'Смерти':'Deaths','Убито гранатами':'Grenade eliminations',
  'Убито ножом в операциях':'Melee eliminations in Operations','Выстрелы':'Shots fired','Попадания':'Hits','Точность':'Accuracy',
  'Выстрелы в голову':'Headshots','Перезарядки':'Reloads','Дистанция пешком':'Distance walked',
  'Дистанция бегом':'Distance sprinted','Прыжки':'Jumps','Операции завершены':'Operations completed',
  'Операции на три звезды':'Three-star Operations','Лучшее время операции':'Best Operation time',
  'Испытания на время':'Time trials','Испытания на время пройдены':'Time trials completed',
  'Испытания на три звезды':'Three-star time trials','Противники':'Hostiles',
  'Лучший результат по волнам':'Best waves survived','Арены на три звезды':'Three-star arenas',
  'Язык':'Language','Статус':'Status','Тип трофея':'Trophy type','Открытые':'Earned','Закрытые':'Locked',
  'Все':'All','Все типы':'All types','По этому фильтру трофеев нет':'No trophies match these filters',
  'Бронза':'Bronze','Серебро':'Silver','Золото':'Gold','Платина':'Platinum',
  'Получено и всего по категориям':'Earned and total by tier','← Настройки профиля':'← Profile settings',
};

function profileText(text,locale=launcherLocale) {
  if(locale==='ru')return text;
  const clean = text.trim();
  // A draft's language is local to the dialog until the first step is saved.
  const translate=key=>locale===launcherLocale?translateLauncher(key):launcherTranslations.messages[locale]?.()[key]??key;
  if (Object.hasOwn(cascadeProfileLabels,clean)) return text.replace(clean,()=>translate(cascadeProfileLabels[clean]));
  const tier = clean.match(/^(Платина|Золото|Серебро|Бронза) · (Получен|Закрыт)$/);
  if (tier) return translate(cascadeProfileLabels[tier[1]])+' · '+translate(tier[2]==='Получен'?'Earned':'Locked');
  const count=clean.match(/^(?:(Платина|Золото|Серебро|Бронза): )?(\d+) из (\d+)$/);
  if(count)return (count[1]?translate(cascadeProfileLabels[count[1]])+': ':'')+count[2]+(locale==='en'?' of ':' / ')+count[3];
  if (/^(≈ |< )?[\d\s,]+ (суток|ч|мин|м|км)( \d+ мин)?$/.test(clean))
    return clean.replace(',', '.').replace('суток','days').replace(' ч',' h').replace(' мин',' min').replace(' км',' km').replace(' м',' m');
  if (/^Подтверждение через \d+ с$/.test(clean)) return clean.replace('Подтверждение через ','Confirm in ').replace(' с',' s');
  const deleting=clean.match(/^Профиль «(.+)» вместе с настройками и игровым прогрессом будет удалён\.$/);
  const resetting=clean.match(/^Игровой прогресс, время в игре и трофеи профиля «(.+)» будут сброшены\.$/);
  if(deleting||resetting){
    const template=deleting?'Profile {name}, its settings and game progress will be deleted.':
      'Game progress, playtime and trophies for {name} will be reset.';
    return translate(template).replace('{name}',()=>(deleting||resetting)[1])+' ';
  }
  return text;
}

function cascadeInstallProfileLocale() {
  // Retain original strings on cached menu rows when the language is switched back.
  const source = new WeakMap();
  const skip='.account-row-name,.live-identity-name,[data-draft-name],.account-nickname,.trophy-title,.intro-languages,input[name="portrait"],[data-profile-name]';
  function localizeNode(node,attr,locale){
    const el=attr?node:node.parentElement;
    if(!el||el.closest(skip))return;
    // The creation form writes its own translated title, rules and navigation.
    // Only the shared, live validation and portrait controls need translation here.
    if(el.closest('form[data-identity-locale]')&&!el.closest('.live-preview,.live-choices,#nick-error,[data-nick-rule-status]'))return;
    const raw=attr?node.getAttribute(attr):node.data;
    if(!raw?.trim())return;
    const cache=source.get(node)??{};
    const ru=cache[attr]?.last===raw?cache[attr].ru:raw;
    const next=profileText(ru,locale);
    if(next===ru&&raw===ru)return;
    cache[attr]={ru,last:next};
    source.set(node,cache);
    if(raw===next)return;
    if(attr)node.setAttribute(attr,next);
    else node.data=next;
  }
  function localize(root) {
    if (!root || (root===main && currentPage()!=='trophies')) return;
    const locale=root.dataset.identityLocale??root.querySelector('form[data-identity-locale]')?.dataset.identityLocale??launcherLocale;
    const tree = document.createTreeWalker(root,NodeFilter.SHOW_TEXT);
    while (tree.nextNode()) localizeNode(tree.currentNode,'',locale);
    for(const node of root.querySelectorAll('[aria-label],[title]')){
      for(const attr of ['aria-label','title'])if(node.hasAttribute(attr))localizeNode(node,attr,locale);
    }
  }
  const surfaces=[accountMenu,glassPanel,liveDialog,accountDialog,main];
  for (const root of surfaces) {
    const observer = new MutationObserver(()=>localize(root));
    observer.observe(root,{childList:true,subtree:true,characterData:true,attributes:true,attributeFilter:['aria-label','title','data-identity-locale']});
    localize(root);
  }
  window.addEventListener('launcherlocale',()=>surfaces.forEach(localize));
}

cascadeInstallProfileLocale();
