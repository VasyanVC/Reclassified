"""Bind the approved profile/journal markup to the desktop profile store."""
def transform(html):
    def replace(before, after):
        nonlocal html
        if html.count(before) != 1:
            raise ValueError(f"Profile template changed near {before[:90]}")
        html = html.replace(before, after, 1)

    def between(begin, end, replacement):
        first = html.index(begin)
        last = html.index(end, first + len(begin))
        replace(html[first:last], replacement.rstrip() + "\n")

    # Apply the locale fallback only to rendered names. Preserve the raw editor value.
    # The first account paint runs in the template script, before the dictionaries load.
    replace("const launchName = () => escapeHtml(profile().name);", """function profileCaption() {
  return typeof profileText === 'function' ? profileText('Профиль') : 'Профиль';
}
function profileDisplayName(entry = profile()) {
  return entry?.name || profileCaption();
}
const launchName = () => escapeHtml(profileDisplayName());""")
    replace("[String(i),entry.name]", "[String(i),profileDisplayName(entry)]")
    replace("if (name.textContent!==entry.name) name.textContent=entry.name;",
            "const displayName=profileDisplayName(entry);\n"
            "    if (name.textContent!==displayName) name.textContent=displayName;")
    replace("accountTrigger.setAttribute('aria-label','Профиль '+profile().name);",
            "accountTrigger.setAttribute('aria-label',profileCaption()+(profile().name?' '+profile().name:''));")
    replace("if (name.textContent!==profile().name) {", "if (name.textContent!==profileDisplayName()) {")
    replace("name.textContent=profile().name;", "name.textContent=profileDisplayName();")
    replace("trigger.querySelector('.footer-nickname').textContent=profile().name;",
            "trigger.querySelector('.footer-nickname').textContent=profileDisplayName();")
    replace("trigger.setAttribute('aria-label',`${t('account')} · ${profile().name} · ${homeLanguageNames[launcherLocale]} · ${status.label}`);",
            """const translateLabel=typeof translateLauncher==='function' ? translateLauncher : value=>value;
    trigger.setAttribute('aria-label',[translateLabel(t('account')),profileDisplayName(),
      homeLanguageNames[launcherLocale],translateLabel(status.label)].join(' · '));""")
    replace("display.textContent=value || 'Никнейм';",
            "display.textContent=value || profileText('Никнейм',form.dataset.identityLocale||launcherLocale);")
    replace('<div class="account-id-text"><strong>${launchName()}</strong>',
            '<div class="account-id-text"><strong data-profile-name>${launchName()}</strong>')

    # Keep the selected portrait in view without scrolling the outer editor.
    replace("slot.querySelector(':checked')?.focus({preventScroll:true});",
            """const selected=slot.querySelector(':checked');
    selected?.focus({preventScroll:true});
    const grid=slot.querySelector('.live-choice-grid');
    if (selected && grid) {
      const row=selected.closest('.live-option').getBoundingClientRect();
      grid.scrollTop+=row.top-grid.getBoundingClientRect().top+(row.height-grid.clientHeight)/2;
    }""")
    replace('<h3 class="profile-section-label">Профиль</h3>',
            """<h3 class="profile-section-label">${icon('person')}Профиль</h3>""")
    replace("form.querySelector('.nick-count').textContent=`${value.length} / 24`;",
            """const count=form.querySelector('.nick-count');
  count.dataset.full=String(value.length===24);
  count.innerHTML=`<span>${value.length}</span> / <span>24</span>`;""")
    replace("form.querySelector('.nick-rule-total').textContent=`${passed} / ${results.length}`;",
            """const total=form.querySelector('.nick-rule-total');
  total.dataset.full=String(passed===results.length);
  total.innerHTML=`<span>${passed}</span> / ${results.length}`;""")
    between("function archivePayload()", "const glassPanel =",
            """function exportProfile() { return cascadeArchive('export'); }
function importProfile() { return cascadeArchive('import'); }""")
    between("function saveLiveEditor(event)", "function startProfilePreview()",
            "function saveLiveEditor(event) { return cascadeSaveProfile(event); }")
    replace("  if (action === 'settings' || action === 'create') showAccountForm(action);",
            """  if (action === 'settings' && control.closest('.corner-profile-entry')) {
      const row = control.closest('.corner-profile-entry').querySelector('[data-account-action^="switch:"]');
      const entry = state.profiles[Number(row.dataset.accountAction.split(':')[1])];
      if (entry) cascadeSelectProfile(entry.id,true);
    } else if (action === 'settings' || action === 'create') showAccountForm(action);""")
    replace("""      state.selected = Number(value);
      persist();
      render();
      accountMenu.querySelector('[aria-current="true"]')?.focus({preventScroll:true});""",
            "      cascadeSelectProfile(state.profiles[Number(value)].id);")
    between("function confirmProfileChange(action) {", "const detailSpecs", """
let cascadeConfirmationBusy = false, cascadeConfirmationGeneration=0;
async function confirmAccountAction({action,label,message,title=label+"?",blocked=false,english=false,
    duration=5000,destructive=true,apply,restore,cancelLabel}) {
  if (accountDialog.open || cascadeProfileBusy || desktopBusy || cascadeConfirmationBusy) return;
  cascadeConfirmationBusy = true;
  const generation=++cascadeConfirmationGeneration;
  try {
    const owner=profile().id;
    if (!blocked && action && !await cascadeProfileOperation(() => nativeRequest('arm',action,{profileId:owner}))) return;
    const actionIcon = action==='delete' || action==='discard-setup'
      ? '<svg class="icon" aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M3 6h18M9 6V3h6v3M5 6l1 15h12l1-15M10 10v7m4-7v7"/></svg>'
      : icon(destructive?'reset':'check');
    accountDialog.innerHTML = `<form class="account-form profile-delete-form timed-confirm${!destructive && !blocked ? ' activation-confirm' : ''}">
      <div class="confirm-message">
        <div class="confirm-ring" aria-hidden="true">
          ${blocked ? icon('info','confirm-symbol') : confirmationDial(100) + actionIcon}
        </div>
        <div><h2 id="timed-confirm-title">${escapeHtml(title)}</h2><p id="timed-confirm-body">${message}</p></div>
      </div>
      ${blocked ? '' : `<progress max="${duration}" value="0" hidden aria-hidden="true"></progress><span class="sr-only" role="status"></span>`}
      <div class="account-form-actions">
        <button type="button" class="account-secondary" data-account-action="cancel" autofocus>${icon(blocked?'check':'undo')}${cancelLabel?escapeHtml(cancelLabel):blocked?(english?'Close':'Закрыть'):(english?'Cancel':'Отмена')}</button>
        ${blocked ? '' : `<button type="submit" class="account-accent${destructive?' profile-delete-confirm':''}" disabled>${actionIcon}${label}</button>`}
      </div>
    </form>`;
    accountDialog.setAttribute('aria-labelledby','timed-confirm-title');
    accountDialog.setAttribute('aria-describedby','timed-confirm-body');
    accountDialog.showModal();
    const form = accountDialog.querySelector('form');
    const button = form.querySelector('[type=submit]');
    const deadline = performance.now() + duration;
    let timer, applied = false;
    function onConfirmationClosed() {
      // A queued close from the previous form can arrive after showModal().
      if (accountDialog.open && form.isConnected) return;
      accountDialog.removeEventListener('close',onConfirmationClosed);
      clearTimeout(timer);
      if (generation !== cascadeConfirmationGeneration || accountDialog.open) return;
      if (!blocked && action && !applied) nativeRequest('cancel').catch(() => {});
      accountDialog.removeAttribute('aria-labelledby');
      accountDialog.removeAttribute('aria-describedby');
      restore?.();
    }
    accountDialog.addEventListener('close',onConfirmationClosed);
    if (!button) return;
    const arc = form.querySelector('.dial [pathLength]');
    const progress = form.querySelector('progress');
    function update() {
      if (!accountDialog.open || !form.isConnected) return;
      const remaining = Math.max(0,deadline-performance.now());
      arc.setAttribute("stroke-dashoffset",100*remaining/duration);
      progress.value = duration-remaining;
      button.disabled = remaining>0;
      if (remaining) timer = setTimeout(update,Math.min(20,remaining));
      else form.querySelector('[role=status]').textContent = english?'Ready to confirm':'Можно подтвердить';
    }
    update();
    form.addEventListener('submit',async event => {
      event.preventDefault();
      if (!accountDialog.open || !form.isConnected || performance.now()<deadline || button.disabled) return;
      button.disabled = true;
      await cascadeProfileOperation(async () => {
        await apply(owner);
        applied = true;
        accountDialog.close();
        render();
        restore?.();
      },error => {
        // The native guard consumes an armed action even when its write fails.
        // A retry must start a new confirmation for the current player.
        if (action) accountDialog.close();
        else button.disabled=false;
        notice(error.message);
      });
    });
  } finally { cascadeConfirmationBusy = false; }
}

function confirmProfileChange(action) {
  const deleting = action==='delete';
  const blocked = deleting && state.profiles.length===1;
  const label = deleting ? 'Удалить профиль' : 'Сбросить прогресс';
  const subject = `«${launchName()}»`;
  const message = deleting ? `Профиль ${subject} вместе с настройками и игровым прогрессом будет удалён.`
    : `Игровой прогресс, время в игре и трофеи профиля ${subject} будут сброшены.`;
  pendingProfileAction = action;
  return confirmAccountAction({action,label,blocked,
    message:blocked?'Сначала создайте другой профиль.':message+' <strong>Это действие нельзя отменить.</strong>',
    apply:async owner => {
      try {
        readNativeState(await nativeRequest(action,undefined,{profileId:owner}));
      } catch (error) {
        // A successful write can be followed by a failed snapshot. Never
        // replay the command, and refresh the selection if it is available.
        try {
          const current=await nativeRequest('state');
          if(readNativeState(current))render();
        } catch { /* The host still checks the displayed owner before a retry. */ }
        throw error;
      }
      notice(deleting?'Профиль удалён':'Прогресс сброшен');
    },
    restore:() => focusGlass('[data-glass=edit-profile]')
  });
}
""")
    # Older, valid local profiles can keep their display name when changing only their portrait.
    replace("  field.setAttribute('aria-invalid',String(touched && (passed<results.length || duplicate)));",
            """  const sameName = kind==='edit' && value===nickSession.name;
  field.setAttribute('aria-invalid',String(!sameName && touched && (passed<results.length || duplicate)));""")
    replace("  form.querySelector('[data-live-save]').disabled=duplicate || passed!==results.length;",
            "  form.querySelector('[data-live-save]').disabled=!sameName && (duplicate || passed!==results.length);")
    between("function playtime(entry) {", "function exportProfile()", """function playtime(entry) {
  const total = entry.playSeconds;
  if (!Number.isSafeInteger(total) || total < 0) return '—';
  const english = homeLanguage==='en';
  const h = Math.floor(total/3600), m = Math.floor(total%3600/60), s = total%60;
  if (h) return english ? `${h}h ${m}m` : `${h} ч ${m} мин`;
  if (m) return english ? `${m}m ${s}s` : `${m} мин ${s} с`;
  return english ? `${s}s` : `${s} с`;
}
""")
    between("const statGroups = {", "function cleanGameStats(input) {", """const combatItems = [
  ['ABCDEF','Штурмовые винтовки','Assault rifles',['Commando','Galil','M16','M14','AK-47','FAMAS']],
  ['GHIJTW','Пистолеты-пулемёты','Submachine guns',['MP5K','Uzi','AK-74u','PP90','Skorpion','MAC-11']],
  ['KLM','Дробовики','Shotguns',['Stakeout','SPAS-12','Striker']],
  ['NOP','Пулемёты','Machine guns',['RPK','M60','Stoner 63']],
  ['QR','Снайперские винтовки','Sniper rifles',['Dragunov','L96A1']],
  ['SUV','Пистолеты','Pistols',['ASP','Python','CZ75']],
  ['XYZ','Пусковые установки','Launchers',['Strela-3','China Lake','RPG']],
  ['k','Баллистический нож','Ballistic knife',[]],
  ['m','Мина','Mine',[]],
  ['t','Мини-турель','Sentry',[]],
  ['h','Вертолёт','Helicopter',[]],
  ['p','Миномёт','Mortar',[]],
  ['x','Томагавк','Tomahawk',[]],
  ['a','Нож','Knife',['Knife']],
  ['b','Арбалет','Crossbow',['Crossbow']],
];
const combatFields = [
  ['killsTracked','Ликвидации противников','Enemy eliminations'],
  ['headshots','Ликвидации в голову','Headshot eliminations'],
  ['blinded','Ослеплено противников','Enemies blinded'],
  ['stunned','Оглушено противников','Enemies stunned'],
  ['cars','Уничтожено машин','Vehicles destroyed'],
  ['barrelBlasts','Взорвано бочек','Barrels exploded'],
  ['deaths','Количество смертей','Deaths'],
  ['defeats','Проиграно миссий','Missions lost'],
  ['shots','Израсходовано патронов','Rounds spent'],
  ['reloads','Перезарядки','Reloads'],
  ['sentries','Установлено мини-турелей','Sentries placed'],
  ['steps','Сделано шагов','Steps taken'],
  ['distance','Пройдено всего','Distance travelled'],
  ['sprintDistance','Из них бегом','Sprint distance'],
  ['sprints','Переходы на бег','Sprints'],
  ['jumps','Количество прыжков','Jumps'],
];
const statGroups = {combat:['Бой',[
  ...combatFields,['grenadeKills'],['unknownKills'],
  ...combatItems.flatMap(([codes])=>Array.from(codes,code=>['item_'+code])),
]]};""")
    between("function statDisplay(stats, id) {", "function detailButton(kind) {", """function statDisplay(stats, id) {
  const value = stats[id];
  if (value == null) return '—';
  const format = new Intl.NumberFormat(homeLanguage==='en'?'en':'ru');
  if (id==='distance' || id==='sprintDistance') {
    const km=value>=1000, en=homeLanguage==='en';
    return format.format(km?value/1000:value)+' '+(km?(en?'km':'км'):(en?'m':'м'));
  }
  return format.format(value);
}
""")
    between("function daysPlayed(entry) {", "function trophiesSummary(trophies)", """function statsSummary() {
  const entry = profile();
  const english = homeLanguage==='en';
  const title = english ? 'Playtime' : 'Время в игре';
  const scope = english ? 'Time with the game running from the launcher, including menus and offline practice.'
    : 'Время работы игры при запуске из лаунчера, включая меню и офлайн-тренировку.';
  return `<section class="page-block stat-summary grid-card" data-card="time" aria-label="${title}">
    <div class="summary-label"><h3>${icon('clock')}${title}</h3>${detailButton('stats')}</div>
    <div class="time-metric"><strong class="stat-value" data-playtime title="${scope}">${playtime(entry)}</strong>
    </div>
  </section>`;
}
""")
    between("function statsDetails(style) {", "function trophiesDetails(trophies, style)", """Object.assign(iconPaths, {
  statChart:'<path d="M4 3v17h17M9 15v-4m5 4V5m5 10V8"/>',
  statCombat:'<circle cx="12" cy="12" r="7.5"/><path d="M12 2v5m0 10v5M2 12h5m10 0h5"/><circle cx="12" cy="12" r="1"/>',
  statTotals:'<path d="m3 6 1.5 1.5L7 4.5M10 6h11M3 12l1.5 1.5 2.5-3M10 12h11M3 18l1.5 1.5 2.5-3M10 18h11"/>',
  statTypes:'<rect x="3" y="3" width="7" height="7" rx="1"/><rect x="14" y="3" width="7" height="7" rx="1"/><rect x="3" y="14" width="7" height="7" rx="1"/><rect x="14" y="14" width="7" height="7" rx="1"/>',
  statModels:'<path d="m12 3 10 5-10 5L2 8zM2 12l10 5 10-5M2 16l10 5 10-5"/>'
});
function statsDetails() {
  const entry=profile();
  const stats=cleanGameStats(entry.gameStats);
  const english=homeLanguage==='en';
  const t=(ru,en)=>english?en:ru;
  const dates=new Intl.DateTimeFormat(launcherLocale==='en'?'en-US':launcherLocale,{
    day:'2-digit',month:'2-digit',year:'numeric',hour:'2-digit',minute:'2-digit',hourCycle:'h23'
  });
  const stamp=seconds=>Number.isSafeInteger(seconds) && seconds>0 && seconds<=8640000000000
    ? dates.format(new Date(seconds*1000)) : '—';
  const sessions=[
    ['first',t('Первый запуск','First launch'),entry.firstLaunch],
    ['last',t('Последний запуск','Last launch'),entry.lastLaunch],
  ];
  const translated=fields=>fields.map(([id,ru,en])=>[id,t(ru,en)]);
  const results=translated(combatFields);
  const categories=[];
  const items=[];
  let detailed=stats.grenadeKills??0;
  for (const [codes,ru,en,names] of combatItems) {
    const id='class_'+codes;
    const keys=Array.from(codes,code=>'item_'+code);
    if (keys.every(key=>stats[key]!=null)) {
      stats[id]=keys.reduce((sum,key)=>sum+stats[key],0);
      detailed+=stats[id];
    }
    categories.push([id,t(ru,en)]);
    if (codes.length>1) keys.forEach((key,i)=>items.push([key,names[i]]));
  }
  categories.push(['grenadeKills',t('Гранаты','Grenades')]);
  if (stats.killsTracked>detailed) {
    stats.unclassified=stats.killsTracked-detailed;
    categories.push(['unclassified',t('Без разбивки','Unclassified')]);
  }
  const symbols={summary:'statTotals',classes:'statTypes',items:'statModels'};
  const symbol=key=>icon(key,'stat-symbol');
  const block=(id,title,fields)=>`<section class="combat-block" data-combat-block="${id}">
    <h5>${title}${symbol(symbols[id])}</h5>${renderMetrics(fields,stats)}</section>`;
  return `<section id="details-stats" class="page-block detail-card stats-detail profile-activity"
    aria-labelledby="stats-detail-title"${openDetails.stats?'':' hidden'}>
    <header class="detail-title"><h3 id="stats-detail-title">${t('Игровая статистика','Game statistics')}${symbol('statChart')}</h3></header>
    <dl class="session-metrics">${sessions.map(([id,label,time])=>`<div data-session-metric="${id}">
      <dt>${label}</dt><dd>${stamp(time)}</dd></div>`).join('')}</dl>
    <section class="metric-group" data-metric-group="combat">
      <header class="detail-title"><h4>${t('Бой','Combat')}${symbol('statCombat')}</h4><span>${t('ВСЕ РЕЖИМЫ','ALL MODES')}</span></header>
      <div class="combat-columns">
        ${block('summary',t('Итоги','Totals'),results)}
        ${block('classes',t('Ликвидации по типу','Eliminations by type'),categories)}
      </div>
      ${block('items',t('По моделям оружия','By weapon model'),items.sort((a,b)=>(stats[b[0]]??0)-(stats[a[0]]??0)))}
    </section>
  </section>`;
}
""")
    replace(" : 'Подробнее о трофеях';", " : (homeLanguage==='en' ? translateLauncher('Trophy progress') : 'Прогресс трофеев');")
    between('    <header class="detail-title"><h3 id="trophy-detail-title">', '    <ul class="trophy-medals"',
            "")
    replace('data-trophy-count>${trophies.length} <small>/ ${trophyTotal}</small>',
            'data-trophy-count data-complete="${trophyTotal>0 && trophies.length===trophyTotal}">${trophies.length} <small>/ <span>${trophyTotal}</span></small>')
    replace('${ranksHtml}</ul>', """${ranksHtml}</ul>
    <a class="to-trophies" id="trophy-detail-title" href="${route('trophies')}?from=profile">
      ${icon('trophy')}<span>Все трофеи</span>${icon('down','trophy-forward')}
    </a>""")
    between("function selectStatGroup(id) {", "function renderGlass(open)", "")
    replace("let visibleStatGroup = 'combat';\n", "")
    replace("    visibleStatGroup = 'combat';\n", "")
    replace("    case 'stat-group': selectStatGroup(button.dataset.statGroup); break;\n", "")
    replace("const [layout,metricStyle,rankStyle] = detailSpecs[active];", "const [layout,,rankStyle] = detailSpecs[active];")
    replace("const stats = statsDetails(metricStyle);", "const stats = statsDetails();")
    replace(".stats-detail .detail-title :is(h3,span) { color:#ff8b45; }", """
.stats-detail .detail-title h3 { color:#ff9959; font-size:14px; }
.profile-activity .session-metrics, .profile-activity .combat-columns {
  display:grid; grid-template-columns:repeat(2,minmax(0,1fr)); gap:10px; margin:0 0 10px;
}
.profile-activity .combat-block h5 { margin:8px 0 3px; color:#ffb17a; font-size:12px; font-weight:550; }
.profile-activity .combat-columns + .combat-block { margin-top:12px; }
.profile-activity [data-combat-block=items] .metric-list { grid-template-columns:repeat(2,minmax(0,1fr)); column-gap:18px; }
.profile-activity .combat-columns { column-gap:18px; }
.profile-activity .metric-group .detail-title { margin-bottom:2px; }
.profile-activity .metric-group .detail-title h4 { margin:0; color:#ff9959; font-size:14px; }
.profile-activity [data-metric=killsTracked] dd { color:#ffad7d; }
.profile-activity .combat-columns > * { min-width:0; }
@media (max-width:520px) {
  .profile-activity .combat-columns { grid-template-columns:1fr; row-gap:12px; }
  .profile-activity .session-metrics dd { font-size:12px; }
}
.profile-activity :is(.session-metrics > div,.metric-group) {
  min-width:0; border:1px solid #ffffff20; border-radius:8px; padding:9px;
  background:#16171a70;
}
.profile-activity .session-metrics dt { color:#d5d5da; font-size:11px; }
.profile-activity .session-metrics dd {
  margin:5px 0 0; color:#ffaf7e; font-size:clamp(12px,2vw,15px); font-weight:650; font-variant-numeric:tabular-nums;
}
.profile-activity .metric-group h4 { font-size:12px; }
.profile-activity .metric-list > div { padding-block:6px; }
.profile-activity .metric-list dd { white-space:normal; text-align:right; }
""")
    replace("const homeLanguageKey = 'reclassified-home-preview-language';",
            "const homeLanguageKey = 'reclassified.launcher.language';")
    replace('.footer-quick[data-release="offline"] {', '.footer-quick[data-release="local"],.footer-quick[data-release="offline"] {')
    replace("syncHomeLanguage();\n\nstartProfilePreview();", "catalogLang=homeLanguage;\nsyncHomeLanguage();\n\nstartProfilePreview();")

    from pathlib import Path
    root = Path(__file__).parent
    between("#corner-journal { grid-column:3;", ".journal-icon:focus-visible,#corner-install:focus-visible,", "")
    replace('<span class="footer-led"></span>', '<span id="release-indicator"></span>')
    replace('<div id="corner-profiles" class="corner-profiles">', '<div class="account-surface"><div id="corner-profiles" class="corner-profiles">')
    between('      <section class="corner-option" id="corner-version-row">', '  </section>\n</div>\n    <div class="cover-art"', (root / 'release-panel.html').read_text(encoding='utf8'))
    replace('</head>', '<style>' + (root / 'release-panel.css').read_text(encoding='utf8') + '</style></head>')
    between("const installedVersion = '0.10';", "</script>", """let installedVersion='—', availableVersion='', releaseState='checking';
let cascadeRelease={status:'checking'};
const reduced=matchMedia('(prefers-reduced-motion: reduce)');
const updateEase='cubic-bezier(.2,.8,.24,1)';
const states={checking:{label:'Проверка обновлений'},update:{label:'Доступно обновление'},
  offline:{label:'Проверка недоступна'},local:{label:'Локальная сборка'},current:{label:'Актуальная версия'}};
const updateEnglish={checking:{label:'Checking for updates'},update:{label:'Update available'},
  offline:{label:'Unable to check for updates'},local:{label:'Local build'},current:{label:'Up to date'}};
""")
    html = html.replace("  showPanel(false);\n", "").replace("  renderUpdate();\n", "")
    replace("  let previewInstalled=installedVersion;\n  let installTimer;", "")
    replace("  const hasUpdate=()=>releaseState==='update' && previewInstalled!==availableVersion;",
            "  const hasUpdate=()=>releaseState==='update';")
    replace("  const sampleState=()=>releaseState==='update' && !hasUpdate() ? 'current' : releaseState;",
            "  const sampleState=()=>releaseState;")
    between("    installed.textContent=previewInstalled;", "  function syncShade()", """    renderRelease();
  }
""")
    between("  function showJournal()", "  quick.addEventListener('pointerenter'", (root / 'release-panel.js').read_text(encoding='utf8'))
    between("  install.addEventListener('click',()=>{", "  const overlayObserver=", "")
    replace("    if (page!=='play' && !journal.hidden) hideJournal(false,true);", "")
    replace("page!=='play' ? 'section' : !journal.hidden ? 'release' : '';", "page!=='play' ? 'section' : '';")
    replace("    if (!journal.hidden) hideJournal();\n    else if (currentPage()==='profiles')", "    if (currentPage()==='profiles')")
    between("    if (!journal.hidden && event.key==='Escape')", "      event.preventDefault();\n      showAccount(false,false,true);", """    if (!panel.inert && event.key==='Escape') {
      if (expandedRelease) {
        event.preventDefault();
        expandedRelease.focus();
        toggleNotes(null);
        return;
      }""")
    replace("  const journal=byId('release-journal'), title=byId('journal-title'), back=byId('journal-back'), scroll=byId('journal-scroll');", "")
    replace("  let journalMotion;", "")
    replace("    pinned=open&&pin;", "    if (!open && expandedRelease) toggleNotes(null);\n    pinned=open&&pin;")
    return html
