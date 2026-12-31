// Reuse the live page renderer and native per-profile writes for each step.
// Keep stored checkpoint IDs compatible with the earlier split display and graphics pages.
const onboardingSteps=[0,1,4,7,8,9,10,11,12];
const onboardingPages=['play','display','graphics','sound','controls','hud','setup','cheats','about'];
const onboardingChapter=()=>onboardingSteps.indexOf(onboardingStep);
const adjacentStep=delta=>onboardingSteps[onboardingChapter()+delta]??13;
const onboardingLabels=[
'Создание профиля|Create profile|Profil erstellen|Créer un profil|Crear perfil|Crea profilo|Utwórz profil|プロフィール作成',
'Экран|Display|Bildschirm|Écran|Pantalla|Schermo|Ekran|画面',
'Графика|Graphics|Grafik|Graphismes|Gráficos|Grafica|Grafika|グラフィック',
'Звук|Sound|Ton|Son|Sonido|Audio|Dźwięk|サウンド',
'Управление|Controls|Steuerung|Commandes|Controles|Comandi|Sterowanie|操作',
'Интерфейс (HUD)|Interface (HUD)|Oberfläche (HUD)|Interface (HUD)|Interfaz (HUD)|Interfaccia (HUD)|Interfejs (HUD)|インターフェース (HUD)',
'Подготовка игры|Game setup|Spiel einrichten|Préparer le jeu|Preparar juego|Configura gioco|Przygotowanie gry|ゲームの準備',
'Читы|Cheats|Cheats|Triches|Trucos|Trucchi|Kody|チート',
'Информация|Information|Informationen|Informations|Información|Informazioni|Informacje|情報',

];
const nextLabel=()=>setupText('Далее|Next|Weiter|Suivant|Siguiente|Avanti|Dalej|次へ');
const createLabel=()=>setupText('Создать профиль|Create profile|Profil erstellen|Créer le profil|Crear perfil|Crea profilo|Utwórz profil|作成');
const backLabel=()=>setupText('Назад|Back|Zurück|Retour|Atrás|Indietro|Wstecz|戻る');
let onboardingStep=null, onboardingId=null, onboardingBusy=false;
async function onboardingSave(step){
  const owner=onboardingId;
  try{
    await nativeRequest('profile-step',owner+':'+step,{profileId:owner});
  }catch(error){
    const current=await nativeRequest('state').catch(()=>null);
    if(current?.active!==owner || owner!==onboardingId ||
       (step===13 ? Number.isInteger(current.setupStep) : current.setupStep!==step))throw error;
  }
}
const identityChanged=()=>new Error(setupText('Профиль изменился.|The profile changed.|Das Profil wurde geändert.|Le profil a changé.|El perfil ha cambiado.|Il profilo è cambiato.|Profil się zmienił.|プロフィールが変更されました。'));
// A first installation has a native placeholder, so the profile count alone is insufficient.
let onboardingReturnId=null;
const returnKey=id=>'reclassified-setup-return:'+id;
function rememberSetupReturn(id,previous){
  onboardingReturnId=previous;
  try{
    if(previous)localStorage.setItem(returnKey(id),previous);
    else localStorage.removeItem(returnKey(id));
  }catch{}
}
function identityReturnId(){
  if(!onboardingId)return Number.isInteger(nativeSnapshot.setupStep)?null:profile().id;
  return state.profiles.some(p=>p.id===onboardingReturnId && p.id!==onboardingId)?onboardingReturnId:null;
}
// Nested native dialogs may share a close request. Dismiss only the confirmation.
accountDialog.addEventListener('keydown',event=>{
  if(event.key!=='Escape'||!liveDialog.open||nickSession?.kind!=='create')return;
  event.preventDefault();
  if(!cascadeProfileBusy)accountDialog.close();
},true);
function confirmStopIdentity(session=null){
  const previous=identityReturnId();
  if(!previous||onboardingBusy||accountDialog.open||gameSetup.dataset.busy||
     (session?!liveDialog.open:!onboardingStep))return;
  const draft=onboardingId;
  const text=words=>words.split('|')[['ru','en','de','fr','es','it','pl','ja'].indexOf(session?.language??launcherLocale)]??setupText(words);
  // The new profile can use a different locale from the one underneath it.
  if(session){
    accountDialog.dataset.identityLocale=session.language;
    accountDialog.lang=session.language;
  }
  const clearLocale=()=>{
    delete accountDialog.dataset.identityLocale;
    accountDialog.removeAttribute('lang');
  };
  return confirmAccountAction({
    action:draft?"discard-setup":undefined,duration:2000,
    title:text('Остановить настройку?|Stop setup?|Einrichtung beenden?|Interrompre la configuration ?|¿Detener la configuración?|Interrompere la configurazione?|Przerwać konfigurację?|設定を中断しますか？'),
    message:onboardingId?
      text('Незавершённый профиль и его настройки будут удалены. Вы вернётесь к прежнему профилю.|The unfinished profile and its settings will be deleted. You’ll return to your previous profile.|Das neue Profil und seine Einstellungen werden gelöscht. Du kehrst zum vorherigen Profil zurück.|Le profil inachevé et ses réglages seront supprimés. Vous retrouverez le profil précédent.|Se eliminarán el perfil sin terminar y sus ajustes. Volverás al perfil anterior.|Il profilo incompleto e le sue impostazioni verranno eliminati. Tornerai al profilo precedente.|Niedokończony profil i jego ustawienia zostaną usunięte. Wrócisz do poprzedniego profilu.|作成中のプロフィールと設定を削除し、以前のプロフィールに戻ります。'):
      text('Новый профиль не будет создан. Введённые данные не сохранятся.|No profile will be created. Your entries will be discarded.|Es wird kein Profil erstellt. Deine Eingaben gehen verloren.|Aucun profil ne sera créé. Les données saisies seront perdues.|No se creará el perfil. Se perderán los datos introducidos.|Il profilo non verrà creato. I dati inseriti andranno persi.|Profil nie zostanie utworzony. Wprowadzone dane zostaną utracone.|プロフィールは作成されず、入力内容は保存されません。'),
    cancelLabel:text('Продолжить|Continue|Fortfahren|Continuer|Continuar|Continua|Kontynuuj|続ける'),
    label:text('Остановить|Stop|Beenden|Interrompre|Detener|Interrompi|Przerwij|中断'),
    apply:async()=>{
      if((session&&nickSession!==session)||draft!==onboardingId||previous!==identityReturnId())throw identityChanged();
      if(draft){
        if(profile().id!==draft)throw identityChanged();
        let next;
        try {
          next=await nativeRequest('discard-setup',draft,{profileId:draft});
        } catch(error) {
          // A lost response must not leave the editor attached to a deleted draft.
          next=await nativeRequest('state').catch(()=>null);
          if(!next?.profiles||next.profiles.some(p=>p.id===draft))throw error;
        }
        // Older profiles only stored their return ID in this WebView.
        if(next.active!==previous && next.profiles.some(p=>p.id===previous)){
          try{next=await nativeRequest('activate',previous)}
          catch{next=await nativeRequest('state').catch(()=>null)??next}
        }
        if(!next?.profiles || next.profiles.some(p=>p.id===draft) || !readNativeState(next))throw identityChanged();
        acceptPageChanges();
        rememberSetupReturn(draft,null);
        if(session)closeNickEditor(false,true);
        if(!resumeOnboarding())showOnboarding(13);
        if(next.active!==previous)notice(setupText('Прежний профиль недоступен. Проверьте, какой профиль выбран.|Your previous profile is unavailable. Check which profile is selected.|Das vorherige Profil ist nicht verfügbar. Prüfe, welches Profil ausgewählt ist.|Votre profil précédent est indisponible. Vérifiez le profil sélectionné.|Tu perfil anterior no está disponible. Comprueba qué perfil está seleccionado.|Il profilo precedente non è disponibile. Controlla quale profilo è selezionato.|Poprzedni profil jest niedostępny. Sprawdź, który profil jest wybrany.|以前のプロフィールは利用できません。選択中のプロフィールを確認してください。'));
      }else closeNickEditor(true,true);
    },
    restore:()=>{if(session&&nickSession===session)session.form.querySelector('[data-live-cancel]').focus({preventScroll:true})}
  }).finally(()=>{
    if(!session)return;
    if(accountDialog.open)accountDialog.addEventListener('close',clearLocale,{once:true});
    else clearLocale();
  });
}
function resumeOnboarding(){
  if(!Number.isInteger(nativeSnapshot.setupStep))return false;
  onboardingId=profile().id;
  onboardingReturnId=nativeSnapshot.setupReturn??null;
  if(onboardingId!=='default' && !identityReturnId()){
    try{onboardingReturnId=localStorage.getItem(returnKey(onboardingId))}catch{onboardingReturnId=null}
    if(!identityReturnId())onboardingReturnId=nativeSnapshot.setupFallback??null;
  }
  showOnboarding(onboardingSteps.findLast(id=>id<=nativeSnapshot.setupStep));
  return true;
}
function setupIdentity(session){
  const form=session.form;
  form.querySelector('.nick-editor-actions').insertAdjacentHTML('afterbegin',onboardingProgress(0));
  if(onboardingId && profile().id===onboardingId && ruleResults(profile().name).every(r=>r.passed)){
    form.elements.nickname.value=profile().name;
    form.elements.portrait.value=profile().avatarType;
  }
  form.elements.nickname.maxLength=24;

  const identityCopy=[
'Никнейм|Nickname|Spitzname|Pseudo|Apodo|Nome giocatore|Pseudonim|ニックネーム',
'Аватар|Avatar|Avatar|Avatar|Avatar|Avatar|Awatar|アバター',
'Язык лаунчера|Launcher language|Launcher-Sprache|Langue du lanceur|Idioma del lanzador|Lingua del launcher|Język programu|ランチャーの言語',
'Латинские буквы, цифры и ! ? . _ -|English letters, digits and ! ? . _ -|A–Z, a–z, 0–9 und ! ? . _ -|A–Z, a–z, 0–9 et ! ? . _ -|A–Z, a–z, 0–9 y ! ? . _ -|A–Z, a–z, 0–9 e ! ? . _ -|A–Z, a–z, 0–9 i ! ? . _ -|半角英数字と ! ? . _ -',
'От 10 до 24 символов|10–24 characters|10–24 Zeichen|10 à 24 caractères|10–24 caracteres|10–24 caratteri|10–24 znaki|10〜24文字',
'Хотя бы одна цифра|At least one digit|Eine Ziffer|Un chiffre|Un número|Una cifra|Jedna cyfra|数字を1つ以上',
'Хотя бы одна заглавная буква|At least one uppercase letter|Ein Großbuchstabe|Une majuscule|Una mayúscula|Una maiuscola|Jedna wielka litera|大文字を1つ以上',
'Хотя бы один спецсимвол|At least one special character|Ein Sonderzeichen|Un caractère spécial|Un carácter especial|Un carattere speciale|Jeden znak specjalny|記号を1つ以上',
  ];
  const languages=document.createElement('div');
  languages.className='intro-languages';
  languages.append(document.createElement('span'));
  // The default player already owns the five editable settings pages.
  // This shortcut only advances the wizard. Never reapply values on Back.
  const quick=onboardingId==='default' ? document.createElement('label') : null;
  if(quick){
    quick.className='intro-starter';
    quick.innerHTML='<input type="checkbox" name="skipSettings"><span><strong></strong><small></small></span>';
  }
  for(const [code,label] of Object.entries(homeLanguageNames)){
    const b=document.createElement('button');
    b.type='button';
    b.innerHTML=homeFlags(code,false)+'<span>'+label+'</span>';
    b.setAttribute('aria-pressed',String(code===launcherLocale));
    b.onclick=()=>{
      languages.querySelector('[aria-pressed=true]').setAttribute('aria-pressed','false');
      b.setAttribute('aria-pressed','true');
      session.language=code;
      form.dataset.identityLocale=code;
      form.lang=code;
      const langIndex=['ru','en','de','fr','es','it','pl','ja'].indexOf(code);
      const text=words=>words.split('|')[langIndex];
      form.querySelector('#nick-editor-title').lastChild.textContent=text(onboardingLabels[0]);
      form.querySelector('.intro-progress').setAttribute('aria-label',text(onboardingLabels[0]));
      for(const radio of form.querySelectorAll('input[name="portrait"]')){
        const [,ru,en]=avatarTypes[radio.value];
        radio.setAttribute('aria-label',code==='ru'?ru:(launcherTranslations.messages[code]?.()[en]??en));
      }
      form.querySelector('.nick-field>span').textContent=text(identityCopy[0]);
      form.querySelector('.live-preview-label').textContent=text(identityCopy[1]);
      languages.firstElementChild.textContent=text(identityCopy[2]);
      if(quick){
        quick.querySelector('strong').textContent=text('Сразу к подготовке игры|Go straight to game setup|Direkt zur Spieleinrichtung|Passer à la préparation du jeu|Ir a la preparación del juego|Vai alla preparazione del gioco|Przejdź do przygotowania gry|ゲームの準備に進む');
        quick.querySelector('small').textContent=text('Звук, экран, графика, управление и HUD уже настроены. Их можно изменить позже.|Sound, display, graphics, controls and HUD are ready. You can change them later.|Ton, Anzeige, Grafik, Steuerung und HUD sind eingerichtet. Du kannst sie später anpassen.|Le son, l’affichage, les graphismes, les commandes et le HUD sont déjà configurés. Vous pourrez les modifier plus tard.|El sonido, la pantalla, los gráficos, los controles y el HUD ya están configurados. Podrás ajustarlos más adelante.|Audio, schermo, grafica, comandi e HUD sono già configurati. Potrai modificarli in seguito.|Dźwięk, ekran, grafika, sterowanie i HUD są już skonfigurowane. Możesz je zmienić później.|サウンド、画面、グラフィック、操作、HUD は設定済みです。後から変更できます。');
      }
      form.querySelector('.nick-rule-head>span').textContent=text('Требования к никнейму|Nickname requirements|Anforderungen|Règles du pseudo|Requisitos|Requisiti|Wymagania|ニックネームの条件');
      form.querySelectorAll('.nick-rules li').forEach((row,i)=>row.children[1].textContent=text(identityCopy[3+i]));
      form.querySelector('[data-live-save]').textContent=text('Далее|Next|Weiter|Suivant|Siguiente|Avanti|Dalej|次へ');
      form.querySelector('[data-live-cancel]').textContent=text('Отмена|Cancel|Abbrechen|Annuler|Cancelar|Annulla|Anuluj|キャンセル');
      updateLiveEditor();
    };
    languages.append(b);
  }
  form.querySelector('.live-editor-content').append(languages);
  if(quick)languages.after(quick);
  languages.querySelector('[aria-pressed=true]').click();
  const cancel=form.querySelector('[data-live-cancel]');
  attachSetupCancel(form,cancel);
}
function attachSetupCancel(root,cancel){
  cancel.hidden=false;
  cancel.disabled=!identityReturnId();
  const stack=document.createElement('div');
  stack.className='intro-stop';
  const progress=root.querySelector('.intro-progress');
  progress.before(stack);
  stack.append(progress,cancel);
}
async function saveIdentity(session,name){
  if(onboardingBusy)return;
  const {form,language}=session;
  const avatar=form.elements.portrait.value;
  const nextStep=onboardingId==='default' && form.elements.skipSettings?.checked ? 10 : 1;
  onboardingBusy=true;
  try{
    await cascadeProfileOperation(async()=>{
      if(nickSession!==session || (onboardingId && profile().id!==onboardingId))throw identityChanged();
      if(!onboardingId){
        const previous=profile().id;
        const existing=new Set(state.profiles.map(p=>p.id));
        const fresh=s=>s?.setupStep===0 && s.setupReturn===previous && !existing.has(s.active) &&
          s.profiles?.some(p=>p.id===s.active && p.name===name);
        let next;
        try {
          next=await nativeRequest('create',name,{profileId:previous});
          if(!fresh(next))throw identityChanged();
        } catch(error) {
          // A profile may have been created before the snapshot failed.
          // Only adopt a newly selected, exact match. Never replay create.
          next=await nativeRequest('state').catch(()=>null);
          if(!fresh(next))throw error;
        }
        if(!readNativeState(next))throw identityChanged();
        rememberSetupReturn(profile().id,previous);
        onboardingId=profile().id;
        onboardingStep=0;
      }else if(profile().name!==name){
        adoptDraft(await nativeRequest('rename',name,{profileId:onboardingId}));
      }
      function adoptDraft(snapshot){
        if(snapshot?.active!==onboardingId || !Number.isInteger(snapshot.setupStep) || !readNativeState(snapshot))
          throw identityChanged();
      }
      if(profile().avatarType!==avatar)
        adoptDraft(await nativeRequest('avatar',String(avatarTypes[avatar][0])+(avatar==='engineer'?'1':'0'),{profileId:onboardingId}));
      await nativeRequest('settings-write','launcher_language='+language,{profileId:onboardingId});
      adoptDraft(await nativeRequest('state'));
      await onboardingSave(nextStep);
      await transitionOnboarding(nextStep);
    },error=>{updateLiveEditor();form.querySelector('#nick-error').textContent=error.message});
  }finally{onboardingBusy=false}
}
// The identity and setup dialogs use the top layer. Keep the footer fixed
// between regular steps, and fade the entire surface at dialog boundaries.
async function transitionOnboarding(next){
  const previous=onboardingStep;
  const direction=next>previous?1:-1;
  const surface=step=>step===0?liveDialog:step===10?gameSetup:main;
  const whole=surface(previous)!==surface(next)||next===13;
  const layers=step=>{
    if(step===13)return [menu,byId('footer-quick')];
    if(whole)return [surface(step)];
    return [...main.children].filter(node=>!node.matches('.intro-nav'));
  };
  async function phase(step,enter){
    if(reduceMotion.matches||document.hidden)return;
    const distance=direction*(enter?1:-1)*(whole?10:17);
    const rest={opacity:1,translate:'0px 0px'};
    const away={opacity:0,translate:distance+'px 0px'};
    const effects=layers(step).filter(node=>node.getClientRects().length).map(node=>
      node.animate(enter?[away,rest]:[rest,away],{
        id:enter?'wizard-enter':'wizard-exit',duration:enter?255:165,
        easing:enter?'cubic-bezier(.16,.76,.26,1)':'cubic-bezier(.42,0,.8,.55)'
      }));
    if(enter && step!==13){
      const segment=surface(step).querySelectorAll('.intro-progress i')[Math.max(onboardingSteps.indexOf(previous),onboardingSteps.indexOf(next))];
      if(segment){
        const frames=[{backgroundColor:'#414247'},{backgroundColor:'#f98932'}];
        effects.push(segment.animate(direction>0?frames:frames.reverse(),{id:'wizard-progress',duration:245,easing:'ease-in-out'}));
      }
    }
    const finish=()=>effects.forEach(effect=>effect.finish());
    document.addEventListener('visibilitychange',finish);
    reduceMotion.addEventListener('change',finish);
    try{await Promise.allSettled(effects.map(effect=>effect.finished))}
    finally{
      document.removeEventListener('visibilitychange',finish);
      reduceMotion.removeEventListener('change',finish);
    }
  }
  document.body.dataset.introMotion=direction>0?'next':'back';
  try{
    await phase(previous,false);
    if(previous===0)closeNickEditor(false,true);
    showOnboarding(next);
    await phase(next,true);
  }finally{delete document.body.dataset.introMotion}
}
function showOnboarding(step){
  if(step!==onboardingStep){
    clearTimeout(feedbackTimers.get(introFeedback));
    introFeedback.getAnimations().forEach(animation=>animation.cancel());
    introFeedback.textContent='';
  }
  if(gameSetup.open)gameSetup.close();
  onboardingStep=step===13?null:step;
  nativeSnapshot.setupStep=onboardingStep;
  const page=onboardingPages[onboardingChapter()]??'play';
  const surface=page==='setup'?'play':page;
  if(onboardingStep===null){
    openHomeSection=undefined;
    rememberLauncherView();
    onboardingId=null;
    delete document.body.dataset.intro;
  }else{
    document.body.dataset.intro=String(step);
  }
  history.replaceState(null,'',route(surface));
  closeAccount();
  render(true);
  if(step===0)openNickEditor('create',null);
  if(page==='setup'){
    openGameSetup();
    setupFoot.append(onboardingNav());
  }
  window.dispatchEvent(new Event('resize'));
}
let interruptedSetupOwner=null;
async function onboardingMove(next){
  if(onboardingBusy||desktopBusy||gameSetup.dataset.busy||!onboardingId)return;
  if(profile().id!==onboardingId)return notice(identityChanged().message);
  onboardingBusy=true;
  try{
    await finishSettingsPage(async()=>{
      if(gameSetup.open && next>onboardingStep && (sourceChanged||setupLanguageChange())){
        // Clearing an unconfirmed draft is not proof that the save succeeded.
        const applied=await setupForm.onsubmit(new Event('submit',{cancelable:true}));
        if(!applied||sourceChanged||setupLanguageChange())return;
      }
      await onboardingSave(next);
      if(next===13)rememberSetupReturn(onboardingId,null);
      await transitionOnboarding(next);
    });
  }catch(error){notice(error.message)}
  finally{
    onboardingBusy=false;
    // A forced close during a transition must not race the checkpoint write.
    const owner=interruptedSetupOwner;
    interruptedSetupOwner=null;
    if(owner!==null)restoreSetupStep(owner);
  }
}
function onboardingProgress(chapter){
  const count=onboardingSteps.length;
  return '<span class="intro-progress" role="progressbar" aria-label="'+setupText(onboardingLabels[chapter])+
    '" aria-valuemin="1" aria-valuemax="'+count+'" aria-valuenow="'+(chapter+1)+'">'+
    onboardingSteps.map((_,i)=>'<i class="'+(i<=chapter?'reached':'')+'"></i>').join('')+'</span>';
}
// Reuse the status node across same-step renders, including confirmed profile changes.
const introFeedback=document.createElement('span');
introFeedback.className='intro-feedback';
introFeedback.setAttribute('role','status');
function onboardingNav(){
  const nav=document.createElement('div');
  nav.className='intro-nav';
  nav.innerHTML=onboardingProgress(onboardingChapter())+
    '<button type="button" class="intro-back">'+backLabel()+'</button><button type="button" class="intro-next">'+(onboardingStep===12?createLabel():nextLabel())+'</button>';
  const cancel=document.createElement('button');
  cancel.type='button';
  cancel.textContent=setupText('Отмена|Cancel|Abbrechen|Annuler|Cancelar|Annulla|Anuluj|キャンセル');
  cancel.onclick=()=>confirmStopIdentity();
  attachSetupCancel(nav,cancel);
  if(onboardingStep!==10)nav.querySelector('.intro-back').before(introFeedback);
  nav.querySelector('.intro-back').onclick=()=>onboardingMove(adjacentStep(-1));
  nav.querySelector('.intro-next').onclick=()=>onboardingMove(adjacentStep(1));
  return nav;
}
function restoreSetupStep(owner){
  if(onboardingStep!==10||onboardingBusy||gameSetup.open||owner!==onboardingId)return;
  const message=byId('feedback')?.textContent;
  openGameSetup();
  if(!setupFoot.querySelector('.intro-nav'))setupFoot.append(onboardingNav());
  if(message)notice(message);
}
gameSetup.addEventListener('cancel',event=>{
  if(onboardingStep===10&&onboardingBusy)event.preventDefault();
});
gameSetup.addEventListener('close',async ()=>{
  if(gameSetup.open)return;
  setupFoot.querySelector('.intro-nav')?.remove();
  if(onboardingStep!==10)return;
  const owner=onboardingId;
  if(onboardingBusy){
    interruptedSetupOwner=owner;
    return;
  }
  await onboardingMove(9);
  // A failed return leaves Game setup as the last confirmed step.
  restoreSetupStep(owner);
});
function mountOnboarding(page){
  if(!onboardingStep||onboardingPages[onboardingChapter()]!==page)return;
  // All page content, controls, disclosures and event handlers belong to settingsPanel.
  main.append(onboardingNav());
}
