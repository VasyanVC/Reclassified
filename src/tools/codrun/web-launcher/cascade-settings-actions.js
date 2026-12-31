const settingsPageKeys = {
  display: /^(?:launcher_display_output|fullscreen|vsync|codbod_frame_rate|codbod_fov_degrees|codbod_display_\w+|codbod_grade_active)$/,
  graphics: /^(?:launcher_renderer|render_scale|codbod_smaa_quality|codbod_shadow_atlas|codbod_texture_lod|codbod_world_grid|codbod_model_lod|codbod_fsr_mode|codbod_fsr_version|codbod_specular|codbod_halo|codbod_bloom|shadow_filter|full_res_world|anisotropy|sharpen|osd|codbod_osd_(?:size|[xy]))$/,
  controls: /^(?:bind_(?!cascade_touch_speed$)\w+|padbind_\w+|input_mode|mouse_\w+|raw_look|touch_cursor_speed|gyro(?:_\w+)?|stick_deadzone|shoulder_buttons|codbod_menu_cursor|codbod_mouse_\w+|codbod_gamepad_(?:rumble(?:_strength)?|look_[xy]))$/,
  sound: /^(?:launcher_audio_output|volume|codbod_audio_\w+|audio_sync_trim_ms)$/,
};
const settingsUndoByProfile = new WeakMap();
let settingsGesture;

function settingsUndoStack(page) {
  const entry=profile();
  if (!settingsUndoByProfile.has(entry)) settingsUndoByProfile.set(entry,new Map());
  const pages=settingsUndoByProfile.get(entry);
  if (!pages.has(page)) pages.set(page,[]);
  return pages.get(page);
}

function desktopSettingsActions(page) {
  const hud=page==='hud';
  if (!hud && !Object.hasOwn(settingsPageKeys,page)) return '';
  return '<div class="settings-page-actions" data-settings-owner="'+page+'" role="group" aria-label="'+hudCopy(['Действия с настройками','Settings actions'])+'">'
    +'<button type="button" data-page-settings="undo" '+(hud||!settingsUndoStack(page).length?'disabled':'')
    +' title="'+hudCopy(['Отменить последнее изменение','Undo the last change'])+'">'+icon('undo')+hudCopy(['Отменить','Undo'])+'</button>'
    +'<button type="button" data-page-settings="save" '+(hud?'disabled':'')+'>'+icon('save')+homeText('calibrationSave')+'</button>'
    +'<button type="button" data-page-settings="reset" '+(hud||!settingsResetPatch(page)?'disabled':'')
    +' title="'+hudCopy(['Сбросить все параметры страницы','Reset all settings on this page'])+'">'+icon('reset')+homeText('calibrationReset')+'</button></div>';
}

function settingsResetPatch(page) {
  const defaults=nativeSnapshot?.settingDefaults;
  if (!defaults || !Object.hasOwn(settingsPageKeys,page)) return null;
  const keys=settingsPageKeys[page];
  const changes=Object.entries(defaults).filter(([key,value])=>keys.test(key) && effectiveSetting(key)!==value);
  const hasChange=changes.some(([key,value])=>{
    const current=effectiveSetting(key);
    if (key==='codbod_grade_active' && current==='-1' && value==='0') return false;
    const shared=key.endsWith('_touch_speed')?'touch_cursor_speed':key.endsWith('_deadzone')?'stick_deadzone':null;
    const inherited=value==='inherit' && shared && effectiveSetting(shared)===defaults[shared];
    const expected=inherited?defaults[shared]:value;
    return !current?.trim() || !expected?.trim() || !Number.isFinite(Number(current)) || Number(current)!==Number(expected);
  });
  return hasChange?Object.fromEntries(changes):null;
}

// The URL can already point home while the outgoing page is still fading out.
function activeSettingsActions(page) {
  if (main.inert || launcher.dataset.leaving || launcher.dataset.page!==page) return null;
  const group=main.querySelector('.settings-page-actions');
  return group?.dataset.settingsOwner===page ? group : null;
}

function syncDesktopSettingsActions() {
  const page=currentPage();
  const group=activeSettingsActions(page);
  if (!group) return;
  const save=group.querySelector('[data-page-settings=save]');
  if (page==='hud') {
    const state=main.querySelector('reclassified-hud-editor')?.actionState;
    group.querySelector('[data-page-settings=undo]').disabled=!state?.canUndo || state.busy;
    save.disabled=!state || state.busy || state.comparing;
    group.querySelector('[data-page-settings=reset]').disabled=!state?.canReset || state.busy || state.comparing;
  } else {
    group.querySelector('[data-page-settings=undo]').disabled=!settingsUndoStack(page).length;
    group.querySelector('[data-page-settings=reset]').disabled=!settingsResetPatch(page);
  }
}

function recordSettingsUndo(patch) {
  const page=currentPage();
  const keys=settingsPageKeys[page];
  if (!keys) return;
  const previous={};
  for (const [key,value] of Object.entries(patch)) {
    const old=effectiveSetting(key);
    if (key==='codbod_fsr_version' && old==='') continue; // Never undo a repair to invalid data.
    const colorChannel=page==='display' && /^codbod_grade_[1-5]_[0-7]$/.test(key);
    // A name is editable history, but must never take part in a factory reset.
    const name=page==='display' && /^codbod_grade_name_[1-5]$/.test(key);
    if ((name || ((keys.test(key)||colorChannel) && old!=null)) && value!=null && old!==String(value))
      previous[key]=old??null;
  }
  if (!Object.keys(previous).length) return;
  const stack=settingsUndoStack(page);
  const gesture=settingsGesture?.page===page && settingsGesture.entry===profile()?settingsGesture:null;
  if (gesture?.record) {
    for (const [key,value] of Object.entries(previous)) if (!Object.hasOwn(gesture.record,key)) gesture.record[key]=value;
  } else {
    if (gesture) gesture.record=previous;
    stack.push(previous);
    if (stack.length>50) stack.shift();
  }
}

// A drag or an edit of the live FOV field is one undoable action.
main.addEventListener('pointerdown',event=>{
  if (event.button===0 && event.target.matches('input[type=range]'))
    settingsGesture={page:currentPage(),entry:profile(),pointer:event.pointerId};
},true);
for (const type of ['pointerup','pointercancel']) window.addEventListener(type,event=>{
  if (settingsGesture?.pointer===event.pointerId) settingsGesture=null;
},true);
main.addEventListener('focusin',({target})=>{
  if (target.matches('[data-fov-exact]')) settingsGesture={page:currentPage(),entry:profile(),field:target};
});
main.addEventListener('focusout',({target})=>{
  if (settingsGesture?.field===target) settingsGesture=null;
});
main.addEventListener('keydown',event=>{
  if (event.key==='Enter' && settingsGesture?.field===event.target)
    settingsGesture={page:currentPage(),entry:profile(),field:event.target};
});

main.addEventListener('click',async event=>{
  const button=event.target.closest('[data-page-settings]:enabled');
  if (!button || desktopBusy || cascadeProfileBusy || finishingPage) return;
  const action=button.dataset.pageSettings;
  const page=currentPage();
  if (!activeSettingsActions(page)?.contains(button)) return;
  if (page==='hud') {
    const editor=main.querySelector('reclassified-hud-editor');
    if (await editor?.actions?.[action]()) {
      if(action==='save')acceptPageChanges();
      notice(action==='undo'?hudCopy(['Последнее изменение отменено','Last change undone']):
        action==='save'?hudCopy(['Настройки сохранены','Settings saved']):hudCopy(['Исходный HUD восстановлен','Original HUD restored']));
    }
    return;
  }
  const focused=document.activeElement;
  if (focused.matches('[data-slider-exact]')) commitSliderExact(focused);
  else if (focused.matches('[data-fov-exact]')) readFovExact(focused,true);
  settingsGesture=null;
  const stack=settingsUndoStack(page);
  await desktopJob(async()=>{
    if (action==='save') {
      acceptPageChanges();
      stack.length=0;
      syncDesktopSettingsActions();
      notice(hudCopy(['Настройки сохранены','Settings saved']));
      return;
    }
    const undo=action==='undo';
    const patch=undo?stack.at(-1):settingsResetPatch(page);
    if (!patch || !Object.keys(patch).length) {
      if (!undo) notice(hudCopy(['Уже установлены заводские значения','Factory settings are already active']));
      return;
    }
    if (undo && needsGradeCheck(page,patch)) {
      await undoNewGrades(patch);
    } else {
      commitRaw(patch,!undo);
      await flushSettings();
      readNativeState(await nativeRequest('state'));
    }
    if (undo) stack.pop();
    if (page==='controls') bindSource=vitaSavedSource(profile());
    render();
    notice(undo?hudCopy(['Последнее изменение отменено','Last change undone']):
      hudCopy(['Восстановлены заводские настройки раздела','Factory settings restored for this page']));
  });
  if (!button.isConnected && page===currentPage()) {
    const next=main.querySelector('[data-page-settings="'+action+'"]:enabled')??main.querySelector('.profile-back');
    next?.focus({preventScroll:true});
  }
});

// Native writes remain live. Keep the pre-edit values independently of the undo stack.
let pageChanges=null, finishingPage=false;
function acceptPageChanges(){
  pageChanges=null;
}
function gradeKeys(slot) {
  return Array.from({length:8},(_,i)=>'codbod_grade_'+slot+'_'+i);
}
// New slots have no old name. Keep their original channels, if any, and
// remember the last edit made here, independently of later native refreshes.
function trackNewGrades(changes,patch) {
  for (const key of Object.keys(patch)) {
    const slot=/^codbod_grade_name_([1-5])$/.exec(key)?.[1];
    if (!slot || effectiveSetting(key)!=null) continue;
    const created=changes.created??=new Map();
    if (!created.has(slot)) created.set(slot,{prior:gradeKeys(slot).map(effectiveSetting),written:{}});
  }
}
function needsGradeCheck(page,patch) {
  return page==='display' && Object.keys(patch).some(key=>key.startsWith('codbod_grade_'));
}
// A rejected edit must not change the expected on-disk values.
function confirmNewGradeWrites(changes,patch) {
  if (changes?.page!=='display' || pageChanges!==changes) return;
  const confirmed=changes.confirmed??=new Map();
  for (const [key,value] of Object.entries(patch))
    if (key.startsWith('codbod_grade_') || key.startsWith('codbod_display_')) confirmed.set(key,String(value));
  for (const [slot,item] of changes.created??[]) {
    for (const key of [...gradeKeys(slot),'codbod_grade_name_'+slot])
      if (patch[key]!=null) item.written[key]=String(patch[key]);
  }
}
// An uncommitted slot cannot be undone by writing an old name. After the
// retry fails, prune its dependent edits only if the disk is still untouched.
function reconcileRejectedGrade(changes,saved,rejected) {
  if (changes!==pageChanges || changes?.owner!==profile() || saved.active!==changes.owner.id) return;
  const stack=settingsUndoStack('display');
  for (const [slot,item] of changes.created??[]) {
    const name='codbod_grade_name_'+slot;
    if (Object.hasOwn(item.written,name) || !gradeUndoConfirmed(saved.settings,slot,item.prior.join(','))) continue;
    const start=stack.findIndex(entry=>entry[name]===null);
    if (start>=0) stack.splice(start);
    else stack.length=0; // The initial creation fell outside the 50-edit limit.
    changes.created.delete(slot);
    for (const key of [name,...gradeKeys(slot)]) changes.before.delete(key);
  }
  // The host may have put the original name back after a failed rename.
  // Skip only rejected edits that have already been restored in full.
  const restored=([key,value])=>Object.hasOwn(rejected,key) && (saved.settings[key]??null)===value;
  while (stack.length && Object.entries(stack.at(-1)).every(restored)) stack.pop();
  for (const pair of changes.before) if (restored(pair)) changes.before.delete(pair[0]);
  if (settingsGesture?.page==='display' && settingsGesture.record && !stack.includes(settingsGesture.record))
    settingsGesture.record=null;
}
function gradeUndoConfirmed(settings,slot,record) {
  if (!settings || Object.hasOwn(settings,'codbod_grade_name_'+slot)) return false;
  const prior=record.split(',',8);
  return gradeKeys(slot).every((key,i)=>(settings[key]??'')===prior[i]);
}
// desktopJob and reviewSettingsPage both drain ordinary writes first.
// Never queue a removal as a setting or put it in the automatic retry buffer.
async function undoNewGrades(patch) {
  const changes=pageChanges;
  const conflict=()=>new Error(setupText('Не удалось отменить изменение. Проверьте профиль и пресет.|Could not undo the change. Check the profile and preset.|Änderung konnte nicht rückgängig gemacht werden. Prüfe das Profil und die Voreinstellung.|Impossible d’annuler la modification. Vérifiez le profil et le préréglage.|No se pudo deshacer el cambio. Comprueba el perfil y el ajuste preestablecido.|Impossibile annullare la modifica. Verifica il profilo e la preimpostazione.|Nie udało się cofnąć zmiany. Sprawdź profil i ustawienie wstępne.|変更を元に戻せませんでした。プロフィールとプリセットを確認してください。'));
  if (changes?.page!=='display' || changes.owner!==profile() || changes.owner.id!==nativeSnapshot.active) throw conflict();
  const restore={...patch}, commands=new Map();
  for (const [name,value] of Object.entries(patch)) {
    if (value!==null) continue;
    const slot=/^codbod_grade_name_([1-5])$/.exec(name)?.[1];
    const item=changes.created?.get(slot);
    if (!item || changes.before.get(name)!==null) throw conflict();
    const keys=[...gradeKeys(slot),name];
    if (!keys.every(key=>Object.hasOwn(item.written,key))) throw conflict();
    // The UTF-8 name comes last, so punctuation in a name is never a delimiter.
    commands.set(slot,[...item.prior,...keys.map(key=>item.written[key])].join(','));
    for (const key of keys) delete restore[key];
  }
  const owner=changes.owner.id;
  const samePlayer=s=>s?.active===owner && s?.profiles?.some(p=>p.id===owner) && s.settings &&
    changes===pageChanges && changes.owner===profile() && nativeSnapshot.active===owner;
  const confirmed=s=>samePlayer(s) &&
    [...commands].every(([slot,record])=>gradeUndoConfirmed(s.settings,slot,record)) &&
    Object.entries(restore).every(([key,v])=>s.settings[key]===v);
  // An earlier attempt may already have committed, even if its status read
  // failed. Recheck before any explicit retry and never repeat a removal.
  let fresh=await nativeRequest('state');
  if (!samePlayer(fresh)) throw conflict();
  const lines=[],guards=[];
  for (const [slot,record] of commands) {
    if (gradeUndoConfirmed(fresh.settings,slot,record)) continue;
    const written=changes.created.get(slot).written;
    if (Object.entries(written).some(([key,value])=>fresh.settings[key]!==value)) throw conflict();
    lines.push('undo-grade-'+slot+'='+record);
  }
  for (const [key,value] of Object.entries(restore)) {
    const actual=fresh.settings[key];
    if (key.startsWith('codbod_grade_') || key.startsWith('codbod_display_')) {
      const last=changes.confirmed?.get(key);
      if (actual==null || (actual!==value && actual!==last)) throw conflict();
      guards.push('expect-grade-'+key+'='+actual);
    }
    if (actual!==value) lines.push(key+'='+value);
  }
  if (lines.length) {
    try {
      await nativeRequest('settings-write',[...guards,...lines].join('\n'),{profileId:owner});
      fresh=await nativeRequest('state');
    } catch (error) {
      fresh=await nativeRequest('state').catch(()=>null);
      if (!confirmed(fresh)) throw error;
    }
  }
  const previous=new Map(Object.keys(restore).map(key=>[key,effectiveSetting(key)]));
  if (!confirmed(fresh) || !readNativeState(fresh)) throw conflict();
  for (const slot of commands.keys()) {
    changes.created.delete(slot);
    for (const key of [...gradeKeys(slot),'codbod_grade_name_'+slot]) {
      changes.before.delete(key);
      changes.confirmed?.delete(key);
    }
  }
  confirmNewGradeWrites(changes,restore);
  trackPageChanges(restore,previous);
}
function trackPageChanges(patch,previous){
  const page=launcher.dataset.page;
  if(!Object.hasOwn(settingsPageKeys,page)&&page!=='hud'&&page!=='cheats')return;
  if(pageChanges?.page!==page||pageChanges.owner!==profile())
    pageChanges={page,owner:profile(),before:new Map()};
  const {before}=pageChanges;
  if (page==='display') trackNewGrades(pageChanges,patch);
  for(const [key,value] of Object.entries(patch)){
    if(value==null||key==='launcher_language'||key==='online_id')continue;
    const old=previous?.get(key)??effectiveSetting(key)??nativeSnapshot.settingDefaults?.[key];
    if((old==null && !/^codbod_grade_name_[1-5]$/.test(key)) || (key==='codbod_fsr_version' && old===''))continue;
    if(!before.has(key))before.set(key,old==null?null:String(old));
    if(before.get(key)===String(value))before.delete(key);
  }
}
function confirmationDial(offset=0){
  // Start at the top center and follow the rounded tile clockwise.
  const edge='M34 2H54A12 12 0 0 1 66 14V54A12 12 0 0 1 54 66H14A12 12 0 0 1 2 54V14A12 12 0 0 1 14 2Z';
  return `<svg class="dial" viewBox="0 0 68 68" aria-hidden="true">
    <path d="${edge}"/><path d="${edge}" pathLength="100" stroke-dashoffset="${offset}"/>
  </svg>`;
}
function settingsDecision(){
  const title=setupText('Сохранить изменения?|Save changes?|Änderungen speichern?|Enregistrer les modifications ?|¿Guardar cambios?|Salvare le modifiche?|Zapisać zmiany?|変更を保存しますか？');
  const message=setupText('При отмене вернутся прежние настройки.|Cancel restores the previous settings.|Abbrechen stellt die bisherigen Einstellungen wieder her.|Annuler rétablit les réglages précédents.|Cancelar restaura los ajustes anteriores.|Annulla ripristina le impostazioni precedenti.|Anulowanie przywróci poprzednie ustawienia.|キャンセルすると以前の設定に戻ります。');
  const cancel=setupText('Отменить|Cancel|Abbrechen|Annuler|Cancelar|Annulla|Anuluj|キャンセル');
  accountDialog.innerHTML=`<form class="account-form timed-confirm page-decision">
    <div class="confirm-message"><div class="confirm-ring" aria-hidden="true">
      ${icon('save')}</div>
      <div><h2 id="timed-confirm-title">${title}</h2><p id="timed-confirm-body">${message}</p></div></div>
    <div class="account-form-actions">
      <button type="button" class="account-secondary">${icon('undo')}${cancel}</button>
      <button type="submit" class="account-accent" autofocus>${icon('save')}${homeText('calibrationSave')}</button>
    </div></form>`;
  accountDialog.setAttribute('aria-labelledby','timed-confirm-title');
  accountDialog.setAttribute('aria-describedby','timed-confirm-body');
  const form=accountDialog.querySelector('form');
  accountDialog.showModal();
  return new Promise(resolve=>{
    let choice='stay';
    function choose(result){
      if(!accountDialog.open||!form.isConnected)return;
      choice=result;
      accountDialog.close();
    }
    function onDecisionClosed(){
      if(accountDialog.open && form.isConnected)return;
      accountDialog.removeEventListener('close',onDecisionClosed);
      if(!accountDialog.open){
        accountDialog.removeAttribute('aria-labelledby');
        accountDialog.removeAttribute('aria-describedby');
      }
      resolve(choice);
    }
    accountDialog.addEventListener('close',onDecisionClosed);
    form.onsubmit=event=>{event.preventDefault();choose('save')};
    form.querySelector('[type=button]').onclick=()=>choose('cancel');
  });
}

async function reviewSettingsPage(){
  await flushCascadeHudPresets();
  await flushSettings();
  const changes=pageChanges;
  if(!changes||changes.owner!==profile()||changes.page!==launcher.dataset.page)return true;
  let discarded=false;
  if(changes.before.size){
    const choice=await settingsDecision();
    if(choice==='stay'||changes.owner!==profile())return false;
    if(choice==='cancel'){
      const patch=Object.fromEntries(changes.before);
      if (needsGradeCheck(changes.page,patch)) await undoNewGrades(patch);
      else {
        await nativeRequest('settings-write',Object.entries(patch).map(([k,v])=>k+'='+v).join('\n'));
        readNativeState(await nativeRequest('state'));
      }
      if(changes.page==='controls')bindSource=vitaSavedSource(profile());
      discarded=true;
    }
  }
  settingsUndoStack(changes.page).length=0;
  acceptPageChanges();
  // The checkpoint may fail and leave the user looking at this same form.
  if(discarded && onboardingStep)render();
  return true;
}

function restoreSettingsFocus(focused,innerFocus){
  if(!focused || accountDialog.open)return;
  // The closing transition can leave focus on a button after the dialog closes.
  const active=document.activeElement;
  if(![document.body,accountTrigger,focused].includes(active) &&
     !accountDialog.querySelector('.page-decision')?.contains(active))return;
  // A rollback or a native refresh may have replaced the entire form.
  let target=focused;
  if(!focused.isConnected){
    const selector=['.intro-next','.intro-back','[data-fov-exact]'].find(s=>focused.matches(s));
    if(selector)target=main.querySelector(selector);
    else if(focused.matches('[data-slider-exact]')){
      const key=focused.closest('.slider')?.querySelector('[data-setting]')?.dataset.setting;
      if(key)target=[...main.querySelectorAll('.slider [data-setting]')].find(el=>el.dataset.setting===key)
        ?.closest('.slider')?.querySelector('[data-slider-exact]');
    }
  }
  if(!target?.isConnected || target.disabled)target=main.querySelector('#settings-page-title');
  target?.focus({preventScroll:true});
  // Focusing the iframe alone leaves Enter directed at the HUD document body.
  if(innerFocus?.isConnected && target===focused && target.contentDocument===innerFocus.ownerDocument){
    innerFocus.focus({preventScroll:true});
  }
}

async function finishSettingsPage(continueStep){
  if(finishingPage||accountDialog.open)return false;
  const page=launcher.dataset.page;
  const owner=nativeSnapshot?.active;
  const lock=main.hasAttribute('data-settings-panel') && !main.inert;
  const focused=lock && main.contains(document.activeElement) ? document.activeElement : null;
  const innerFocus=focused?.matches('reclassified-hud-editor iframe') ? focused.contentDocument?.activeElement : null;
  const shade=byId('launcher-shade');
  const shadeInert=shade.inert;
  finishingPage=true;
  try{
    // The old URL is temporarily restored while the native write finishes.
    // Settle a focused number before preventing a second, overlapping edit.
    if(lock){
      if(focused?.matches('[data-slider-exact]'))commitSliderExact(focused);
      else if(focused?.matches('[data-fov-exact]'))readFovExact(focused,true);
      main.dataset.pendingExit=page;
      shade.inert=true;
      main.inert=true;
    }
    if(!await reviewSettingsPage())return false;
    if(continueStep)await continueStep();
    return true;
  }finally{
    finishingPage=false;
    if(lock){
      delete main.dataset.pendingExit;
      shade.inert=shadeInert;
    }
    if(lock && page===launcher.dataset.page && main.hasAttribute('data-settings-panel') && !launcher.dataset.leaving){
      main.inert=false;
      syncDesktopSettingsActions();
      if(owner===nativeSnapshot?.active)restoreSettingsFocus(focused,innerFocus);
    }
  }
}

async function routeWithSettingsCheck(){
  const old=launcher.dataset.page;
  if(old && main.dataset.pendingExit===old){
    if(old!==currentPage())history.replaceState(null,'',route(old));
    return;
  }
  if(!old||old===currentPage()||!main.hasAttribute('data-settings-panel'))return render(true);
  const target=location.hash;
  history.replaceState(null,'',route(old));
  if(onboardingStep)return onboardingMove(adjacentStep(-1));
  try{
    if(!await finishSettingsPage())return;
    history.replaceState(null,'',target);
    render(true);
  }catch(error){notice(error.message)}
}
