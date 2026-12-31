// The page and the native task runner share one ordered request stream.
let nativeSnapshot;
let desktopRequestId = 0;
let desktopQueue = Promise.resolve();
let pendingSettings = {};
let retrySettingsOwner;
const queuedSettingWrites = new Map();
let flushTimer, writeInFlight = Promise.resolve();
let pendingShaderCheck;
let desktopSessionLog = '';
const desktopReplies = new Map();
let hostGamepadMode;
let lastSavedPatch;

const shaderSetting = /^(?:render_scale|codbod_shadow_atlas|codbod_fsr_mode|codbod_fsr_version|codbod_world_grid|shadow_filter|full_res_world|launcher_renderer|launcher_display_output)=/m;

function nativeRequest(action, value, details) {
  // Cancel writes the previous values directly, outside the debounce queue.
  if (action === 'settings-write' && shaderSetting.test(value))
    pendingShaderCheck = {owner:nativeSnapshot};
  // Other requests may change profile, preset or persisted settings.
  lastSavedPatch = undefined;
  // Capture before the queued callback can observe a different profile.
  if (['settings-write','setup-commit','preset-save','preset-apply','hud-presets-save','arm','reset','delete',
       'discard-setup','apply-local-cheat','create','profile-step','rename','avatar','import','export','prepare','play'].includes(action))
    details={...details,profileId:details?.profileId??nativeSnapshot?.active};
  if (['setup-pick','import-game','move-library','portable-library','import','export'].includes(action))
    details={...details,uiLocale:launcherLocale};
  const operation = desktopQueue.then(async () => {
    try { return await sendDesktopRequest(action,value,details); }
    catch(error) {
      if (!error?.replyMissing || !['rename','avatar','settings-write','hud-presets-save','preset-save','preset-apply'].includes(action)) throw error;
      // Reconcile inside the queue so that a later edit cannot overtake this one.
      // A confirmed change must never be resubmitted just because its reply was lost.
      const state=await sendDesktopRequest('state').catch(()=>null);
      if(!state || state.active!==details.profileId)throw error;
      if (action==='hud-presets-save') {
        // The native serializer can reorder object keys. Preserve array order and exact types.
        const same=(a,b)=>a===b || (a!==null && b!==null && typeof a==='object' && typeof b==='object' &&
          Array.isArray(a)===Array.isArray(b) && Object.keys(a).length===Object.keys(b).length &&
          Object.keys(a).every(k=>Object.hasOwn(b,k) && same(a[k],b[k])));
        const {profileId,...expected}=JSON.parse(value);
        if (state.hudPresets && profileId===state.active && nativeSnapshot?.active===profileId &&
            same(expected,state.hudPresets)) return null;
        throw error;
      }
      if (action==='preset-save' || action==='preset-apply') {
        error.presetState=state;
        throw error;
      }
      const row=state.profiles?.find(p=>p.id===state.active);
      if (action==='rename' && row?.name===value) return state;
      if (action==='avatar' && row?.shape===Number(value.slice(0,-1)) && row.tone===Number(value.slice(-1))) return state;
      if (action==='settings-write' && value.split('\n').every(line=>{
        const eq=line.indexOf('='), key=line.slice(0,eq);
        if (key.startsWith('expect-grade-')) return true; // Precondition, never a setting.
        const undo=/^undo-grade-([1-5])$/.exec(key);
        if (undo) return gradeUndoConfirmed(state.settings,undo[1],line.slice(eq+1));
        return eq>0 && Object.hasOwn(state.settings??{},key) && String(state.settings[key])===line.slice(eq+1);
      }))return null;
      throw error;
    }
  });
  desktopQueue = operation.catch(() => {});
  return operation;
}

function sendDesktopRequest(action,value,details){
  return new Promise((resolve,reject)=>{
    const id = ++desktopRequestId;
    const deviceRequest=['gamepads','gamepad-mode','gamepad-test','gamepad-diagnostics',
      'output-list','output-preview','output-stop','output-levels','display-device'].includes(action);
    const serviceRequest=['release-status','release-open','setup-discard','log','storage-directory','open-storage'].includes(action);
    // Let the owner reconcile a missing reply without repeating the action.
    // A long operation can finish via an explicit signal or a later idle status.
    const expire=()=>{
      if(!desktopReplies.delete(id))return;
      const error=new Error(setupText(serviceRequest || item.finished
        ?'Не удалось подтвердить выполнение операции.|The launcher could not confirm the operation.|Der Launcher konnte den Vorgang nicht bestätigen.|Le lanceur n’a pas pu confirmer l’opération.|El iniciador no pudo confirmar la operación.|Il launcher non ha potuto confermare l’operazione.|Nie udało się potwierdzić wykonania operacji.|ランチャーで操作の結果を確認できませんでした。'
        :deviceRequest
        ?'Не удалось получить ответ от устройства.|The device did not respond.|Das Gerät hat nicht geantwortet.|Le périphérique n’a pas répondu.|El dispositivo no respondió.|Il dispositivo non ha risposto.|Urządzenie nie odpowiedziało.|デバイスから応答がありませんでした。'
        :'Не удалось подтвердить состояние профиля.|Could not confirm the profile status.|Der Profilstatus konnte nicht bestätigt werden.|Impossible de confirmer l’état du profil.|No se pudo confirmar el estado del perfil.|Impossibile confermare lo stato del profilo.|Nie udało się potwierdzić stanu profilu.|プロフィールの状態を確認できませんでした。'));
      error.replyMissing=true;
      error.requestAction=action;
      reject(error);
    };
    const item={resolve,reject,timer:null,expire};
    desktopReplies.set(id,item);
    if(serviceRequest || deviceRequest || ['create','discard-setup','profile-step','activate','state','arm','cancel','delete','reset',
        'rename','avatar','settings-write','hud-presets-save','preset-save','preset-apply'].includes(action)){
      // One dropped probe gets a second chance. A stalled worker may
      // extend this wait up to ten times, never the action itself.
      let waits=0;
      const probe=(retry=false)=>{
        if(!desktopReplies.has(id))return;
        item.timer=setTimeout(retry?expire:()=>probe(true),3000);
        try{chrome.webview.postMessage({id,action:'request-status'})}
        catch{clearTimeout(item.timer);expire()}
      };
      item.renew=()=>{
        if(waits>=10)return expire();
        waits++;
        item.timer=setTimeout(probe,12000);
      };
      item.renew();
    }else if(action!=='close'){
      // If both final messages disappear, query the existing request. A dialog
      // may stay open indefinitely. Missing status replies never trigger a retry
      // of the operation or interrupt work that might still be running.
      item.monitor=true;
      const check=()=>{
        if(item.finished || !desktopReplies.has(id))return;
        item.timer=setTimeout(check,60000);
        try{chrome.webview.postMessage({id,action:'request-status'})}catch{}
      };
      item.timer=setTimeout(check,30000);
    }
    try { chrome.webview.postMessage({id, action, value, ...details}); }
    catch(error){clearTimeout(item.timer);desktopReplies.delete(id);reject(error)}
  });
}

function finishDesktopRequest(id,delay=15000){
  const item=desktopReplies.get(id);
  if(!item?.monitor || item.finished)return;
  clearTimeout(item.timer);
  item.finished=true;
  item.timer=setTimeout(item.expire,delay);
}

function confirmDesktopRequest(id,working){
  const item=desktopReplies.get(id);
  if(item?.monitor){
    if(!working)finishDesktopRequest(id,1000);
    return;
  }
  if(!item?.renew)return;
  clearTimeout(item.timer);
  if(working)item.renew();
  else item.expire();
}

function syncHostGamepadMode(mode) {
  if (!['kbm','pad','auto'].includes(mode) || mode===hostGamepadMode) return;
  hostGamepadMode=mode;
  nativeRequest('gamepad-mode',mode).catch(()=>{
    if (hostGamepadMode===mode) hostGamepadMode=undefined;
  });
}

function readNativeState(snapshot) {
  if (!snapshot?.profiles?.some(entry => entry.id === snapshot.active)) return false;
  const switchingProfile=nativeSnapshot?.active!==snapshot.active;
  lastSavedPatch = undefined;
  if (switchingProfile) {
    clearTimeout(flushTimer);
    pendingSettings={};
    retrySettingsOwner=undefined;
    queuedSettingWrites.clear();
  }
  nativeSnapshot = snapshot;
  pendingShaderCheck = undefined;
  window.launcherDisplayDevice=snapshot.displayDevice;
  cascadeHydrateProfiles(snapshot);
  const entry = profile();
  cascadeSettings.read(snapshot, entry);
  hydrateCascadeControls(snapshot, entry);
  syncCascadeHudPresets(snapshot);
  // Game setup writes both languages. A later menu preference belongs to
  // this profile and must survive the next switch or launcher restart.
  const stored=snapshot.settings.launcher_language;
  const game=snapshot.settings.game_language;
  const explicit=Object.hasOwn(homeLanguageNames,stored);
  const linked=!explicit && switchingProfile && !Number.isInteger(snapshot.setupStep) &&
    setupCatalogLanguages[snapshot.installation?.edition]?.includes(game) ? setupLocales[game] : null;
  const legacyLanguage=snapshot.active==='default' ? legacyLauncherLanguage : null;
  launcherLocale=explicit?stored:(linked||legacyLanguage||'ru');
  homeLanguage=catalogLang=launcherLocale==='ru'?'ru':'en';
  syncHomeLanguage();
  if (!explicit && (linked || legacyLanguage))
    commitRaw({launcher_language:launcherLocale},false);
  syncHostGamepadMode(snapshot.settings.input_mode);
  if (snapshot.installation) {
    previewGameFiles = {game:snapshot.installation.game, firmware:snapshot.installation.firmware};
    shaderStage = isPreviewGameReady() ? (snapshot.installation.prepared === true ? 'complete' : 'idle') : 'waiting';
    entry.shaders = shaderStage === 'complete';
  }
  return true;
}

function commitRaw(patch,recordUndo=true) {
  if (!nativeSnapshot) return;
  trackPageChanges(patch);
  if (recordUndo) recordSettingsUndo(patch);
  for (const [key,value] of Object.entries(patch)) {
    if (value != null) pendingSettings[key] = String(value);
  }
  syncHostGamepadMode(patch.input_mode);
  clearTimeout(flushTimer);
  flushTimer = setTimeout(() => flushSettings().catch(error => notice(error.message)),160);
  syncDesktopSettingsActions();
}

function effectiveSetting(key) {
  return pendingSettings[key] ?? queuedSettingWrites.get(key)?.[key] ?? nativeSnapshot.settings[key];
}

// A failed write can be partial. Keep the last rendering edit unverified
// until its own profile has returned a usable preparation status.
async function refreshShaderStatus(check) {
  const state = await nativeRequest('state');
  if (check !== pendingShaderCheck || check.owner !== nativeSnapshot ||
      state?.active !== check.owner.active || typeof state.installation?.prepared !== 'boolean') return false;
  nativeSnapshot.installation = state.installation;
  shaderStage = isPreviewGameReady() ? (state.installation.prepared ? 'complete' : 'idle') : 'waiting';
  pendingShaderCheck = undefined;
  syncPlayReadiness();
  return true;
}

function flushSettings() {
  clearTimeout(flushTimer);
  const patch = pendingSettings;
  pendingSettings = {};
  if (!Object.keys(patch).length) return writeInFlight;
  const payload = Object.entries(patch).map(([key,value]) => key + '=' + value).join('\n');
  // Only fold consecutive, confirmed duplicates in a short interaction burst.
  if (lastSavedPatch?.owner === nativeSnapshot && lastSavedPatch.payload === payload &&
      performance.now() - lastSavedPatch.at < 1000) return writeInFlight;
  for (const key of Object.keys(patch)) queuedSettingWrites.set(key,patch);
  const priorCheck = pendingShaderCheck;
  const edits = pageChanges;
  const request = nativeRequest('settings-write', payload);
  const tail = desktopQueue;
  const owner = nativeSnapshot;
  const check = pendingShaderCheck !== priorCheck ? pendingShaderCheck : null;
  const previous = writeInFlight;
  const applied = request.then(async () => {
    if (owner !== nativeSnapshot) return;
    if (retrySettingsOwner===owner && !Object.keys(pendingSettings).length) retrySettingsOwner=undefined;
    if (desktopQueue === tail)
      lastSavedPatch = {owner, payload, at:performance.now()};
    Object.assign(nativeSnapshot.settings, patch);
    if (edits?.page==='display') confirmNewGradeWrites(edits,patch);
    // Keep the optimistic codec in sync with edits made while this write was in flight.
    const confirmed = Object.entries(patch).filter(([key]) =>
      queuedSettingWrites.get(key) === patch && !Object.hasOwn(pendingSettings,key));
    cascadeSettings.accept(Object.fromEntries(confirmed));
    const changedCheat=Object.keys(patch).reverse().find(key=>key.startsWith('codbod_cheat_'));
    if (changedCheat && currentPage()==='cheats' && queuedSettingWrites.get(changedCheat)===patch &&
        !(changedCheat in pendingSettings)) notifyCheatChange(patch[changedCheat]==='1');
    if (check && pendingShaderCheck === check) await refreshShaderStatus(check);
  },async error=>{
    // Manual Save and debounce use the same path. Preserve the unsaved
    // values until the next flush, without an automatic write loop.
    // On a persistent failure, recover the native values if no edits
    // arrived meanwhile, so a bad value cannot trap the user on the page.
    if (owner===nativeSnapshot) {
      const saved=await nativeRequest('state').catch(()=>null);
      if (owner===nativeSnapshot) {
        const latest=!Object.keys(pendingSettings).length &&
          [...queuedSettingWrites.values()].every(item=>item===patch);
        if (latest && saved && (retrySettingsOwner===owner || saved.active!==owner.active) && readNativeState(saved)) {
          retrySettingsOwner=undefined;
          if (edits?.page==='display') reconcileRejectedGrade(edits,saved,patch);
          render();
        } else {
          for (const [key,value] of Object.entries(patch)) {
            if (queuedSettingWrites.get(key)!==patch || Object.hasOwn(pendingSettings,key)) continue;
            pendingSettings[key]=value;
            retrySettingsOwner=owner;
          }
        }
      }
    }
    throw error;
  });
  // A second write can finish before the first write's readiness query.
  // Wait for both, even if one failed, then let a later empty flush recover.
  const current = Promise.allSettled([previous, applied]).then(results => {
    const failure = results.find(item => item.status === 'rejected');
    if (failure) throw failure.reason;
  });
  writeInFlight = current;
  current.finally(() => {
    for (const key of Object.keys(patch)) {
      if (queuedSettingWrites.get(key)===patch) queuedSettingWrites.delete(key);
    }
    if (writeInFlight === current) writeInFlight = Promise.resolve();
    syncDesktopSettingsActions();
  }).catch(() => {});
  return current;
}

// Persist layout choices only. Search input, open dialogs and pending actions are transient.
let viewOwner;
function rememberLauncherView() {
  if (!viewOwner || viewOwner!==nativeSnapshot?.active) return;
  try {
    localStorage.setItem('reclassified-view:'+viewOwner,JSON.stringify({
      section:openHomeSection, folds:[...settingsFolds], display:displayDisclosure,
      calibration:calibrationScene, fov:fovScene, ...graphicsPreviewState.frames
    }));
  } catch { /* The game settings still use the native profile store. */ }
}

function restoreLauncherView() {
  if (!nativeSnapshot || viewOwner===nativeSnapshot.active) return;
  viewOwner=nativeSnapshot.active;
  let view;
  try { view=JSON.parse(localStorage.getItem('reclassified-view:'+viewOwner)); } catch {}
  settingsFolds.clear();
  if (Array.isArray(view?.folds)) for (const pair of view.folds) {
    if (Array.isArray(pair) && typeof pair[0]==='string' && pair[0]!=='graphics-monitor' && typeof pair[1]==='boolean')
      settingsFolds.set(pair[0],pair[1]);
  }
  for (const key of Object.keys(displayDisclosure)) displayDisclosure[key]=view?.display?.[key]!==false;
  openHomeSection=Object.hasOwn(homeSections,view?.section)?view.section:undefined;
  const frame=(index,frames)=>Number.isInteger(index) && index>=0 && index<frames.length?index:0;
  calibrationScene=frame(view?.calibration,calibrationFrames);
  fovScene=frame(view?.fov,fovScenes);
  for (const key of Object.keys(graphicsPreviewState.frames)) {
    // The outdoor vista has distant masonry, foliage and diagonal edges.
    // Keep an explicit choice of scene 1 (index zero) on subsequent visits.
    const first=key==='gallery'?graphicsGallery.findIndex(scene=>scene.op===8):0;
    graphicsPreviewState.frames[key]=frame(view?.[key]??first,graphicsGallery);
  }
}

function persist() {
  if (!nativeSnapshot) return;
  const patch = cascadeSettings.patch(profile());
  if (Object.keys(patch).length) commitRaw(patch);
  persistCascadeHud();
}

async function nativeAction(action, value, success) {
  try {
    await flushSettings();
    const result = await nativeRequest(action, value);
    if (result === null) return result;
    if (readNativeState(result)) render();
    if (success) notice(success);
    return result;
  } catch (error) { notice(error.message); return null; }
}

let desktopBusy = false;
async function desktopJob(task) {
  if (desktopBusy) return;
  desktopBusy = true;
  launcher.inert = true;
  try { await flushCascadeHudPresets(); await flushSettings(); await task(); }
  catch (error) {
    if (gameSetup.open && !byId('game-setup-storage').hidden) {
      const status=byId('game-storage-status');
      status.textContent=error.message;
      status.dataset.ok='false';
    } else notice(error.message);
  }
  finally { desktopBusy = false; launcher.inert = false; }
}

function gameLaunch() {
  if (!isPreviewGameReady()) return openGameSetup();
  if (effectiveSetting('codbod_fsr_version')==='') return notice(homeText('fsrRepair'));
  if (shaderStage !== 'complete') return notice(homeText('compileFirst'));
  if (desktopBusy) return;
  const owner=nativeSnapshot;
  return desktopJob(async () => {
    // Flushing the pending renderer or display choice can revoke readiness.
    if (owner!==nativeSnapshot) return;
    if (pendingShaderCheck && !await refreshShaderStatus(pendingShaderCheck)) return;
    if (!isPreviewGameReady()) return openGameSetup();
    if (shaderStage!=='complete') return notice(homeText('compileFirst'));
    launcher.dataset.launching='';
    const fade=fadeMenuMusicForLaunch();
    try {
      rememberLauncherView();
      if (fade) await fade;
      if (readNativeState(await nativeRequest('play'))) render();
    } catch (error) {
      const snapshot = await nativeRequest('state').catch(() => null);
      if (snapshot && readNativeState(snapshot)) render();
      throw error;
    }
  }).finally(()=>delete launcher.dataset.launching);
}

// A late confirmation can hide a completed shader build or profile change.
// Refresh from the same player without starting the operation a second time.
async function requestGameChange(action,value) {
  const owner=nativeSnapshot;
  try {
    const result=await nativeRequest(action,value);
    if (owner!==nativeSnapshot || result?.active!==owner?.active)
      throw new Error(localizedNativeError('Активный профиль изменился.'));
    return result;
  } catch (error) {
    if (error.replyMissing && nativeSnapshot===owner) {
      const current=await nativeRequest('state').catch(()=>null);
      if (current && current.active===owner?.active && nativeSnapshot===owner &&
          !queuedSettingWrites.size && !Object.keys(pendingSettings).length && readNativeState(current))
        render();
    }
    throw error;
  }
}

function compilePreviewShaders() {
  if (!isPreviewGameReady() || shaderStage !== 'idle') return;
  if (effectiveSetting('codbod_fsr_version')==='') return notice(homeText('fsrRepair'));
  const owner=nativeSnapshot;
  return desktopJob(async () => {
    // Reverting a device choice can make the existing pack ready again.
    if (owner!==nativeSnapshot) return;
    if (pendingShaderCheck && !await refreshShaderStatus(pendingShaderCheck)) return;
    if (!isPreviewGameReady() || shaderStage!=='idle') return;
    shaderStage = 'working';
    syncPlayReadiness();
    try {
      const refreshed = await requestGameChange('prepare');
      if (!readNativeState(refreshed) || refreshed.installation?.prepared !== true || shaderStage !== 'complete')
        throw new Error(localizedNativeError('Подготовка шейдеров не завершена. Подробности в журнале сеанса.'));
      notice(homeText('shaderComplete'));
    } finally {
      if (shaderStage === 'working') shaderStage = 'idle';
      render();
    }
  });
}

function run(action) {
  const [verb, value] = action.split(':');
  switch (verb) {
    case 'play': case 'practice': return gameLaunch();
    case 'prepare-game': case 'setup': return openGameSetup();
    case 'shaders': return compilePreviewShaders();
    case 'save': return flushSettings().then(()=>notice(setupText('Настройки сохранены|Settings saved|Einstellungen gespeichert|Paramètres enregistrés|Ajustes guardados|Impostazioni salvate|Ustawienia zapisane|設定を保存しました')),error=>notice(error.message));
    case 'import': return importProfile();
    case 'export': return exportProfile();
    case 'create-profile': return openNickEditor('create',document.activeElement);
    case 'profile': return cascadeSelectProfile(state.profiles[Number(value)].id);
    case 'apply': case 'remember': return changeHudPreset(verb==='remember');
    case 'reset-hud-item': case 'reset-hud': return desktopResetHud(verb==='reset-hud');
    case 'open-storage': {
      const status=byId('game-storage-status');
      status.textContent='';
      return nativeRequest('open-storage',value).catch(error=>{
        if (!gameSetup.open || byId('game-setup-storage').hidden) return;
        status.dataset.ok='false';
        status.textContent=error.message;
      });
    }
    case 'log':
      return desktopJob(async () => {
        if (!logOpen) desktopSessionLog = await nativeRequest('log');
        logOpen = !logOpen; render();
      });
    case 'search':
      return modal(setupText('Найти настройку|Find a setting|Einstellung suchen|Rechercher un paramètre|Buscar un ajuste|Cerca impostazione|Znajdź ustawienie|設定を検索'),
        '<input class="dialog-input" type="search" data-search aria-label="'+setupText('Поиск настроек|Search settings|Einstellungen durchsuchen|Rechercher dans les paramètres|Buscar ajustes|Cerca nelle impostazioni|Wyszukaj ustawienia|設定の検索')+'" autofocus><nav class="result-list in-dialog" data-results>'+findResults('',true)+'</nav>',
        setupText('Закрыть|Close|Schließen|Fermer|Cerrar|Chiudi|Zamknij|閉じる'));
  }
}

let gamepadEditing;
let homeReturnHref;
let gamepadScroll;
const gamepadFocusSelector='button,a[href],input,select,summary,[tabindex]:not([tabindex="-1"]),[role="button"]';

function gamepadNavigationScope(respectMenuFocus=false) {
  const board=byId('supporters-board')?.shadowRoot;
  const boardDialog=board?.querySelector('dialog.zoom[open]')??board?.querySelector('dialog.full[open]');
  if (boardDialog) return boardDialog;
  const modal=[...document.querySelectorAll('dialog[open],#release-journal:not([hidden],[inert])')].at(-1);
  if (modal) return modal.querySelector('.proof-list:not([hidden])')??modal;
  const corner=byId('corner-menu');
  // Hover can open the account flyout without moving keyboard focus.
  // Follow the same focus for movement and confirmation. Back still closes the flyout first.
  if (!corner.inert && !(respectMenuFocus && menu.contains(document.activeElement))) return corner;
  if (accountOpen) return account;
  if (homeLanguageControl.dataset.open==='true') return homeLanguageControl;
  if (currentPage()==='profiles'&&!glassPanel.hidden) return glassPanel;
  const scope=currentPage()==='play'?launcher:main;
  return scope.querySelector('.output-list:not([hidden]),.proof-list:not([hidden]),.grade-picker[data-open="true"],details.hud-picker[open]')??scope;
}

function gamepadTarget(element) {
  return !element.matches(':disabled,[tabindex="-1"],[aria-disabled="true"],input[type="hidden"]') &&
    !element.closest('[inert],[aria-hidden="true"],[hidden]') &&
    element.getClientRects().length>0 && element.checkVisibility({visibilityProperty:true});
}

function moveLauncherHomeFocus(direction) {
  const items=[...menu.querySelectorAll('button,a[href]')].filter(gamepadTarget);
  const current=items.indexOf(document.activeElement);
  const next=current<0 ? (direction>0 ? items[0] : items.at(-1)) : items[current+direction];
  next?.focus();
}

menu.addEventListener('click',event=>{
  const link=event.target.closest('a[href]');
  if (link) homeReturnHref=link.getAttribute('href');
});

function restoreLauncherHomeFocus(previousPage) {
  const href=homeReturnHref ?? route(previousPage);
  homeReturnHref=undefined;
  const item=[...menu.querySelectorAll('a[href]')].find(link=>link.getAttribute('href')===href);
  const target=item && (gamepadTarget(item) ? item : byId(item.closest('.home-branch-panel')?.getAttribute('aria-labelledby')));
  if (!target || !gamepadTarget(target)) return false;
  target.focus({preventScroll:true});
  return true;
}

function gamepadRect(element) {
  const rect=element.getBoundingClientRect();
  const frame=element.ownerDocument.defaultView?.frameElement?.getBoundingClientRect();
  return {x:rect.left+rect.width/2+(frame?.left??0),y:rect.top+rect.height/2+(frame?.top??0)};
}

function gamepadScrollPane(scope, active, direction) {
  const board=byId('supporters-board');
  if(scope===launcher && board?.shadowRoot?.contains(active)) scope=board.shadowRoot.querySelector('.card');
  const focused=[];
  for (let node=active; node; node=node.parentElement??node.ownerDocument.defaultView?.frameElement) {
    if (node.ownerDocument===document&&!scope.contains(node)) break;
    focused.push(node);
    if (node===scope) break;
  }
  const primary=scope.querySelectorAll('.settings-scroll,.profile-scroll,.trophy-scroll-frame > .items,.journal-scroll,.grade-options,.roll');
  return [...focused,...primary,scope].find(element=>
    element.getClientRects().length &&
    /^(auto|scroll|overlay)$/.test(element.ownerDocument.defaultView.getComputedStyle(element).overflowY) &&
    (direction<0?element.scrollTop>0:element.scrollTop+element.clientHeight<element.scrollHeight-1));
}

function gamepadCanNavigate() {
  return nativeSnapshot && !document.body.hasAttribute('data-boot') && !desktopBusy &&
    !cascadeProfileBusy && !vitaCaptureSession && (!finishingPage || accountDialog.open);
}

function gamepadNavigationContext(respectMenuFocus=false) {
  const scope=gamepadNavigationScope(respectMenuFocus);
  const frame=scope.querySelector('reclassified-hud-editor iframe');
  const topFocus=document.activeElement?.shadowRoot?.activeElement??document.activeElement;
  const active=frame&&topFocus===frame?frame.contentDocument?.activeElement:topFocus;
  return {scope,frame,active};
}

function endGamepadScroll() {
  if (!gamepadScroll) return;
  cancelAnimationFrame(gamepadScroll.frame);
  gamepadScroll=null;
}

function advanceGamepadScroll(now) {
  const scroll=gamepadScroll;
  if (!scroll || !gamepadCanNavigate() || document.hidden || now-scroll.sampleAt>150) {
    endGamepadScroll();
    return;
  }
  const elapsed=Math.max(0,Math.min(.035,(now-scroll.lastAt)/1000));
  scroll.lastAt=now;
  const speed=scroll.axis*(240+400*Math.abs(scroll.axis));
  scroll.velocity+=(speed-scroll.velocity)*Math.min(1,elapsed*18);
  const {scope,active}=gamepadNavigationContext();
  const pane=gamepadScrollPane(scope,active,scroll.axis);
  if (pane) {
    if (pane!==scroll.pane || pane.scrollTop!==scroll.observedTop) scroll.top=pane.scrollTop;
    scroll.pane=pane;
    scroll.top=Math.max(0,Math.min(scroll.top+scroll.velocity*elapsed,pane.scrollHeight-pane.clientHeight));
    pane.scrollTo({top:scroll.top,behavior:'instant'});
    scroll.observedTop=pane.scrollTop;
  } else scroll.pane=null;
  scroll.frame=requestAnimationFrame(advanceGamepadScroll);
}

function setGamepadScroll(axis) {
  if (!axis || !gamepadCanNavigate()) {endGamepadScroll();return;}
  const now=performance.now();
  if (!gamepadScroll) {
    gamepadScroll={axis,velocity:0,lastAt:now,sampleAt:now,frame:requestAnimationFrame(advanceGamepadScroll)};
  } else {
    if (Math.sign(axis)!==Math.sign(gamepadScroll.axis)) gamepadScroll.velocity=0;
    gamepadScroll.axis=axis;
    gamepadScroll.sampleAt=now;
  }
}

function endGamepadEdit() {
  gamepadEditing?.removeAttribute('data-pad-adjust');
  gamepadEditing=null;
}

function gamepadBack(scope,active) {
  if (scope.matches('.output-list')) {
    toggleOutputList(scope.closest('.output-card'),false,true);
    return;
  }
  if (scope.matches('.proof-list')) {
    closeProofPicker(scope.closest('.quality-proof'),true);
    return;
  }
  if (scope===liveDialog||scope===homeLanguageControl||scope===byId('corner-menu')||
      (scope===glassPanel&&nickSession)) {
    (active??scope).dispatchEvent(new KeyboardEvent('keydown',{key:'Escape',bubbles:true,cancelable:true}));
    return;
  }
  if (scope.matches('dialog')) {
    if (typeof scope.requestClose==='function') scope.requestClose('cancel');
    else if (scope.dispatchEvent(new Event('cancel',{cancelable:true}))) scope.close('cancel');
    return;
  }
  const popup=active?.closest('.grade-picker[data-open="true"],details.hud-picker[open]');
  if (popup?.tagName==='DETAILS') { popup.open=false; popup.querySelector('summary')?.focus(); return; }
  if (popup) {
    active.dispatchEvent(new KeyboardEvent('keydown',{key:'Escape',bubbles:true,cancelable:true}));
    return;
  }
  if (scope===account) { closeAccount(true); return; }
  if (scope===launcher&&currentPage()==='play') {
    const branch=menu.querySelector('[data-home-section][aria-expanded="true"]');
    if (branch) {branch.click();branch.focus({preventScroll:true});return;}
  }
  const back=scope.querySelector('.profile-back,#journal-back,a[href^="#v"][href$="/play"]');
  if (back&&gamepadTarget(back)) back.click();
  else (active??document.body).dispatchEvent(new KeyboardEvent('keydown',{key:'Escape',bubbles:true,cancelable:true}));
}

function navigateLauncherGamepad(action) {
  if (!gamepadCanNavigate()) { endGamepadScroll();return; }
  const preview=main.querySelector('reclassified-hud-editor iframe')?.contentDocument
    ?.querySelector('#preview-screen[data-expanded]');
  // A confirmation can open while the HUD is still expanded behind it.
  if(preview && !main.inert && !document.querySelector('dialog[open]')) {
    endGamepadScroll();
    if(action==='back'||action==='confirm')preview.querySelector('#preview-exit').click();
    return;
  }
  const scroll=/^scroll:(-?\d{1,4})$/.exec(action);
  if (scroll) {
    setGamepadScroll(Math.max(-1,Math.min(1,Number(scroll[1])/1000)));
    return;
  }
  const {scope,frame,active}=gamepadNavigationContext(action!=='back');
  document.documentElement.dataset.launcherPad='';
  if (gamepadEditing!==active) endGamepadEdit();
  if (gamepadEditing) {
    if (action==='confirm'||action==='back') endGamepadEdit();
    else if (action==='left'||action==='right') {
      const step=action==='right'?1:-1;
      const {value}=active;
      if (active.tagName==='SELECT') {
        for (let i=active.selectedIndex+step;i>=0&&i<active.length;i+=step) {
          if (!active.options[i].disabled) {active.selectedIndex=i;break;}
        }
      } else if (active.matches('input[type="range"],input[type="number"]')&&active.step!=='any') {
        const count=Number(active.dataset.buttonStep)||1;
        if (step>0) active.stepUp(count); else active.stepDown(count);
      } else {
        active.dispatchEvent(new active.ownerDocument.defaultView.KeyboardEvent('keydown',{
          key:step>0?'ArrowRight':'ArrowLeft',bubbles:true,cancelable:true
        }));
      }
      if (active.value!==value) {
        active.dispatchEvent(new Event('input',{bubbles:true}));
        active.dispatchEvent(new Event('change',{bubbles:true}));
      }
    } else endGamepadEdit();
    return;
  }
  if (action==='back') { gamepadBack(scope,active);return; }
  const board=scope===launcher?byId('supporters-board'):null;
  const boardItems=board&&!board.hidden?board.shadowRoot.querySelectorAll(gamepadFocusSelector):[];
  const music=scope===launcher?byId('menu-music'):null;
  const musicItems=music&&!music.hidden?music.querySelectorAll(gamepadFocusSelector):[];
  const candidates=[...scope.querySelectorAll(gamepadFocusSelector),...boardItems,...musicItems,...(frame?.contentDocument?.querySelectorAll(gamepadFocusSelector)??[])]
    .filter(gamepadTarget);
  if (scope===launcher && (action==='up'||action==='down') &&
      (menu.contains(active)||!candidates.includes(active))) {
    moveLauncherHomeFocus(action==='down'?1:-1);
    return;
  }
  if (!candidates.includes(active)) {
    (candidates.includes(menu.querySelector('.home-launch'))?menu.querySelector('.home-launch'):candidates[0])?.focus();
    return;
  }
  if (action==='confirm') {
    if (active.matches('input[type="range"],input[type="number"],select,[role="slider"]')) {
      gamepadEditing=active;
      active.dataset.padAdjust='';
    } else if (active.matches('button,a,summary,input[type="radio"],input[type="checkbox"],[role="button"]')) {
      if (typeof active.click==='function') active.click();
      else active.dispatchEvent(new MouseEvent('click',{bubbles:true,cancelable:true}));
    }
    return;
  }
  const direction={left:[-1,0],right:[1,0],up:[0,-1],down:[0,1]}[action];
  if (!direction) return;
  const [dx,dy]=direction;
  const origin=gamepadRect(active);
  let next,best=Infinity;
  for (const target of candidates) {
    const point=gamepadRect(target);
    const x=point.x-origin.x,y=point.y-origin.y;
    const forward=x*dx+y*dy, sideways=Math.abs(x*dy-y*dx);
    if (forward<=1) continue;
    const score=forward+sideways*3+sideways*sideways/forward;
    if (score<best) {best=score;next=target;}
  }
  if (next) { next.focus({preventScroll:true});next.scrollIntoView({block:'nearest',inline:'nearest'}); }
}

for (const type of ['pointerdown','keydown']) document.addEventListener(type,event=>{
  if (!event.isTrusted) return;
  endGamepadScroll();
  endGamepadEdit();
  delete document.documentElement.dataset.launcherPad;
},true);

window.addEventListener('blur',endGamepadScroll);
document.addEventListener('visibilitychange',()=>{if (document.hidden) endGamepadScroll();});

document.addEventListener('keydown',event=>{
  if (event.defaultPrevented || event.altKey || event.ctrlKey || event.metaKey ||
      (event.key!=='ArrowDown' && event.key!=='ArrowUp') || !nativeSnapshot ||
      document.body.hasAttribute('data-boot') || desktopBusy || vitaCaptureSession ||
      currentPage()!=='play' || menu.inert || gamepadNavigationScope(true)!==launcher) return;
  const active=document.activeElement;
  if (active?.id==='supporters-board' || (!menu.contains(active) && active?.matches(gamepadFocusSelector))) return;
  event.preventDefault();
  moveLauncherHomeFocus(event.key==='ArrowDown'?1:-1);
});

async function startDesktop() {
  const boot = byId('boot-state');
  let windowTransition;
  reduceMotion.addEventListener('change',()=>windowTransition?.cancel());
  const notifyWindow=()=>chrome.webview.postMessage({id:0,action:'window-ready',value:reduceMotion.matches?'reduce':'normal'});
  reduceMotion.addEventListener('change',notifyWindow);
  // Paint the small RE mark while the native profile is being read.
  const logoReady = new Promise(resolve=>{
    requestAnimationFrame(()=>requestAnimationFrame(()=>{
      notifyWindow();
      resolve(performance.now());
    }));
    // A minimized WebView can suspend animation frames.
    setTimeout(()=>resolve(0),450);
  });
  boot.querySelector('button').onclick = () => location.reload();
  chrome.webview.addEventListener('message', ({data}) => {
    if (Number.isInteger(data.requestStatus)) {
      confirmDesktopRequest(data.requestStatus,data.inProgress);
      return;
    }
    if (data.outputEnded) {
      if (soundPreview?.token===data.outputEnded) stopSoundPreview();
      return;
    }
    if (data.windowMotion) {
      windowTransition?.cancel();
      if (reduceMotion.matches) return;
      const leaving = data.windowMotion==='Close';
      const edge = 'translateY(7px) scale(.982)';
      windowTransition = document.documentElement.animate(
        {transform:leaving ? ['none',edge] : [edge,'none']},
        {duration:data.durationMs,easing:leaving?'cubic-bezier(.42,0,.9,.7)':'cubic-bezier(.16,1,.3,1)'});
      return;
    }
    if (Object.hasOwn(data,'gamepads')) { updateNativeGamepads(data);return; }
    if (Object.hasOwn(data,'gamepadDiagnostics')) { updateGamepadDiagnostics(data.gamepadDiagnostics);return; }
    if (Object.hasOwn(data,'gamepadNav')) { navigateLauncherGamepad(data.gamepadNav);return; }
    if (Object.hasOwn(data,'windowMaximized')) {
      document.documentElement.toggleAttribute('data-window-maximized',data.windowMaximized);
      return;
    }
    if (Object.hasOwn(data,'displayDevice')) {
      updateDisplayDevice(data.displayDevice);
      return;
    }
    if (data.closeRequested) {
      if (desktopBusy || cascadeProfileBusy || gameSetup.dataset.busy) return notice(setupText('Дождитесь завершения операции|Wait for the current operation to finish.|Warten Sie, bis der Vorgang abgeschlossen ist.|Attendez la fin de l’opération.|Espera a que termine la operación.|Attendi la fine dell’operazione.|Poczekaj na zakończenie operacji.|処理が完了するまでお待ちください。'));
      const input=document.activeElement;
      if (input?.matches('[data-slider-exact]')) commitSliderExact(input);
      else if (input?.matches('[data-fov-exact]')) readFovExact(input,true);
      if(accountDialog.open)return;
      if(liveDialog.open && nickSession?.kind==='create' && identityReturnId()) {
        confirmStopIdentity(nickSession);
        return;
      }
      finishSettingsPage().then(ok=>ok&&nativeRequest('close')).catch(error=>notice(error.message));
      return;
    }
    if (Number.isInteger(data.requestFinished)) {
      finishDesktopRequest(data.requestFinished);
      return;
    }
    const reply = desktopReplies.get(data.id);
    if (!reply) return;
    desktopReplies.delete(data.id);
    clearTimeout(reply.timer);
    if (data.ok) reply.resolve(data.result);
    else reply.reject(new Error(localizedNativeError(data.error)));
  });
  try {
    if (!readNativeState(await nativeRequest('state'))) throw new Error(setupText('Не удалось прочитать профиль.|Could not read the profile.|Das Profil konnte nicht gelesen werden.|Impossible de lire le profil.|No se ha podido leer el perfil.|Impossibile leggere il profilo.|Nie można odczytać profilu.|プロフィールを読み取れませんでした。'));
    const painted = await logoReady;
    if (!painted) notifyWindow();
    if (painted && !reduceMotion.matches && !document.hidden) {
      const remaining=painted + 260 - performance.now();
      if(remaining>0) await new Promise(resolve=>setTimeout(resolve,remaining));
    }
    startProfilePreview();
    document.body.dataset.boot='painted';
    if (!reduceMotion.matches && !document.hidden) {
      const fade=boot.animate([{opacity:1},{opacity:0}],{duration:155,easing:'ease-out',fill:'forwards'});
      await Promise.race([fade.finished,new Promise(resolve=>setTimeout(resolve,230))]);
      fade.cancel();
    }
    boot.hidden = true;
    resumeOnboarding();
    delete document.body.dataset.boot;
    startMenuMusic();
    queueMicrotask(() => window.startSupporters());
    if (nativeSnapshot?.launchError) notice(localizedNativeError(nativeSnapshot.launchError));
    nativeRequest('gamepads').then(updateNativeGamepads).catch(()=>{});
    cascadeLoadRelease();
  } catch (error) {
    notifyWindow();
    boot.hidden = false;
    boot.querySelector('span').textContent = error.message;
    boot.querySelector('button').hidden = false;
    return;
  }
  gameSetup.addEventListener('change', event => changeGameSetupOption(event.target));
  gameSetup.addEventListener('close', () => {
    nativeRequest('setup-discard').catch(error => notice(error.message));
    if (currentPage()==='play' && gameSetup.returnValue!=='profiles') menu.querySelector('.home-setup-button')?.focus({preventScroll:true});
  });
  // Keep the draft bound to the player who opened it, including across a flush
  // and a delayed response. A changed player must reopen Game setup.
  function checkSetupOwner(snapshot=nativeSnapshot) {
    if (!gameSetupOwner || nativeSnapshot?.active!==gameSetupOwner || snapshot?.active!==gameSetupOwner)
      throw new Error(localizedNativeError('Активный профиль изменился.'));
  }
  async function runGameSetupAction(action, message='') {
    if (gameSetup.dataset.busy) return;
    clearSetupFeedback();
    gameSetup.dataset.busy='true';
    syncPlayReadiness();
    const focused=document.activeElement;
    const buttons=[...gameSetup.querySelectorAll('button')];
    buttons.forEach(button=>button.disabled=true);
    updateGameSetup(message);
    try { checkSetupOwner(); message=await action() ?? ''; return true; }
    catch (error) {
      message=error.message;
      if (error.replyMissing && ['setup-pick','setup-download-firmware','setup-commit'].includes(error.requestAction)) {
        // A picker can replace a staged file before its reply reaches the page.
        // Do not let a later confirmation use a selection the player never saw.
        const cleared=await nativeRequest('setup-discard').then(()=>true,()=>false);
        const current=cleared ? await nativeRequest('state').catch(()=>null) : null;
        if (current && current.active===gameSetupOwner && nativeSnapshot?.active===gameSetupOwner) {
          setupLocaleBefore=null;
          readNativeState(current);
          loadGameSetupDraft();
          render();
        } else {
          gameSetup.close();
          notice(message);
        }
      }
      return false;
    }
    finally {
      delete gameSetup.dataset.busy;
      syncPlayReadiness();
      buttons.forEach(button=>button.disabled=false);
      if (gameSetup.open) {
        updateGameSetup(message?.text ?? message,Boolean(message?.ok));
        if(message?.ready)notice(setupReadyLabel());
        if (gameSetup.contains(focused) && !focused.disabled) focused.focus({preventScroll:true});
      }
    }
  }
  gameSetup.addEventListener('click', async event => {
    if (event.target.closest('[data-setup-firmware-download]')) {
      await runGameSetupAction(async ()=>{
        await flushSettings();
        checkSetupOwner();
        const state=await nativeRequest('setup-download-firmware');
        checkSetupOwner(state);
        readNativeState(state);
        gameSetupDraft.firmware=gameSetupFirmwareVersion=state.installation.firmware;
        gameSetupStaged.firmware=false;
        sourceChanged=gameSetupStaged.game;
        render();
        return homeText('setupFirmwareReady');
      },homeText('setupDownloadingFirmware'));
      return;
    }
    const pick = event.target.closest('[data-pick-source]');
    if (!pick) return;
    await runGameSetupAction(async ()=>{
      const selected = await nativeRequest('setup-pick',pick.dataset.pickSource);
      checkSetupOwner();
      if (!selected) return;
      if (pick.dataset.pickSource==='firmware') {
        gameSetupDraft.firmware=gameSetupFirmwareVersion=selected.version;
        gameSetupStaged.firmware=true;
      } else {
        gameSetupEdition=selected.title;
        gameSetupGameVersion=selected.version;
        gameSetupDraft.game=setupSupports(selected.title)?selected.name:'';
        gameSetupStaged.game=Boolean(gameSetupDraft.game);
        gameSetupLanguages=selected.languages;
        if (!gameSetupLanguages.includes(gameSetupLanguage)) gameSetupLanguage=gameSetupLanguages[0]??'';
        previewSetupLanguage();
      }
      sourceChanged=gameSetupStaged.firmware || gameSetupStaged.game;
    });
  });
  byId('game-setup-form').onsubmit = async event => {
    event.preventDefault();
    if (gameSetup.dataset.busy) return;
    if (gameSetupEdition && !setupSupports(gameSetupEdition)) return;
    const language=setupLanguageChange() ? gameSetupLanguage : '';
    return runGameSetupAction(async ()=>{
      await flushSettings();
      checkSetupOwner();
      const committed=sourceChanged || Boolean(language);
      const saved=await nativeRequest(committed?'setup-commit':'state',committed?language:undefined);
      checkSetupOwner(saved);
      setupLocaleBefore=null;
      readNativeState(saved);
      loadGameSetupDraft();
      render();
      const ready=Boolean(previewGameFiles.game && previewGameFiles.firmware);
      return {ready,text:ready?'':previewGameFiles.firmware?homeText('setupSelectGame'):previewGameFiles.game?setupText('Добавьте системное ПО|Add system software|Systemsoftware hinzufügen|Ajoutez le logiciel système|Añade el software del sistema|Aggiungi il software di sistema|Dodaj oprogramowanie systemowe|システムソフトウェアを追加'):homeText('setupMissingFiles'),ok:ready};
    },homeLanguage==='en'?'Checking game files…':'Проверка файлов…');
  };
}

function notifyCheatChange(enabled) {
  notice(homeLanguage==='en' ? (enabled?'Cheat enabled':'Cheat disabled')
                             : (enabled?'Чит включён':'Чит выключен'));
}

main.addEventListener('click',async event=>{
  const button=event.target.closest('button[data-local-cheat]');
  if (!button || button.disabled) return;
  const local=button.dataset.localCheat;
  const english=homeLanguage==='en';
  const undo=button.getAttribute('aria-checked')==='true';
  const training=local==='tutorial';
  const action=training ? null : (undo?'undo:local:':'local:')+local;
  const label=undo?(english?'Reset':'Сбросить'):(english?'Activate':'Активировать');
  const hasSnapshot=nativeSnapshot?.activeLocalCheats?.includes(local);
  const message=training
    ? (undo ? (english?'Return to the normal training prompt?':'Вернуть обычный порядок показа обучения?')
            : (english?'Offer training every time you enter the menu?':'Предлагать обучение при каждом входе в меню?'))
    : undo
    ? (hasSnapshot
        ? (english?'This restores the values saved before activation.':'Будут восстановлены значения, сохранённые до активации.')
        : (english?'The selected result will be reset to its default.':'Показатель вернётся к исходному значению.'))
    : (english?'The change will be saved to the active profile.':'Изменение сохранится в активном профиле.');
  const title=undo ? setupText('Сбросить изменения?|Reset changes?|Änderungen zurücksetzen?|Réinitialiser les modifications ?|¿Restablecer los cambios?|Ripristinare le modifiche?|Cofnąć zmiany?|変更をリセットしますか？') : setupText('Активировать?|Activate?|Aktivieren?|Activer ?|¿Activar?|Attivare?|Aktywować?|有効にしますか？');
  await confirmAccountAction({action,label,title,message,english,duration:1000,destructive:undo,
    apply:async () => {
      if (training) {
        await flushSettings();
        await nativeRequest('settings-write','codbod_cheat_tutorial='+(undo?'0':'1'));
        readNativeState(await nativeRequest('state'));
      } else {
        readNativeState(await requestGameChange('apply-local-cheat',action));
      }
      notifyCheatChange(!undo);
    },
    restore:()=> main.querySelector('[data-local-cheat="'+local+'"]:not(:disabled)')?.focus({preventScroll:true})
  });
});

// Keep reset feedback on the setting that changed, without fading the whole panel.
const resetMotion = new WeakMap();
document.addEventListener('click',event=>{
  const button=event.target.closest('button:enabled:is([data-preset-reset],[data-fov-reset],[data-graphics-reset],[data-graphics-monitor-reset],[data-vita-option-reset])');
  if(!button||reduceMotion.matches)return;
  const section=button.closest('.vita-option-value,.vita-toolbar,.graphics-monitor-body,.display-section')??main.querySelector('.settings-scroll');
  const page=currentPage();
  requestAnimationFrame(()=>{
    if(page!==currentPage())return;
    const target=section?.isConnected?section:main.querySelector('.settings-scroll');
    if(!target)return;
    resetMotion.get(target)?.cancel();
    resetMotion.set(target,target.animate([{opacity:.72},{opacity:1}],{duration:210,easing:motionCurve}));
  });
},true);
