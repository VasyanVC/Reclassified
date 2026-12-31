/* Bridge the Cascade control editor to the same settings consumed by the SDL runtime. */
const cascadeKeyboardActions=['lyneg','lypos','lxneg','lxpos','l','r','triangle','square','circle','cross','sprint',
  'tactical','lethal','knife','up','left','right',null,'select','start',null,null,'streak','throwback','interact','breath','prone'];
const cascadePadActions=[null,null,'l','r','triangle','square','circle','cross','up','left','right','down','select','start',
  null,null,'lethal','tactical','knife','streak',null,'lyneg','lxneg','lxpos','lypos','ryneg','rxneg','rxpos','rypos',null,null,'interact','breath'];
const cascadeContextBindings={kbm:{24:7,25:10},pad:{31:5},custom:{31:5}};
const cascadeStandard=['south','east','west','north','leftshoulder','rightshoulder','lefttrigger','righttrigger','back','start',
  'leftstick','rightstick','dpup','dpdown','dpleft','dpright',null,'touchpad',null,null,'misc1'];
const cascadeMouse=['left','middle','right','x1','x2'];
const cascadeNativeKb=['bind_move_up','bind_move_down','bind_move_left','bind_move_right','bind_l','bind_r',
  'bind_triangle','bind_square','bind_circle','bind_cross','bind_sprint',null,null,null,'bind_up','bind_left','bind_right',
  null,'bind_select','bind_start'];
const cascadeKeyNames={'↑':'Up','↓':'Down','←':'Left','→':'Right','LSHIFT':'Left Shift','RSHIFT':'Right Shift',
  'LCTRL':'Left Ctrl','RCTRL':'Right Ctrl','LALT':'Left Alt','RALT':'Right Alt','LMETA':'Left GUI','RMETA':'Right GUI',
  'Левый Shift':'Left Shift','Enter':'Return','PageUp':'PageUp','PageDown':'PageDown','CapsLock':'CapsLock',
  'ContextMenu':'Application','NUMENT':'Keypad Enter','NUM.':'Keypad .','NUM+':'Keypad +','NUM-':'Keypad -','NUM*':'Keypad *','NUM/':'Keypad /'};
const cascadeDirections=['axis1-','axis0-','axis0+','axis1+','axis3-','axis2-','axis2+','axis3+'];
const cascadeHudCache=new WeakMap();
const cascadeReservedKey=value=>/^F(?:1|2|4|5|6|7|8|9|10|12)$/.test(value);
const cascadeKeyFace=value=>({'LSHIFT':'LSHFT','RSHIFT':'RSHFT','RETURN':'ENT','ENTER':'ENT',
  'LMETA':'LWIN','RMETA':'RWIN','CAPSLOCK':'CAPS','NUMLOCK':'NUM','DELETE':'DEL'}[value]??value);
const cascadeKeyMarkup=label=>'<kbd class="cascade-keycap'+(/^F([1-9]|1[0-9]|2[0-4])$/.test(label)?' function-key':'')+'">'+escapeHtml(cascadeKeyFace(label))+'</kbd>';

fields.sensitivity[2]=[10,500,1];
controlsSource.kbm[11][1]=controlsSource.kbm[12][1]=controlsSource.kbm[13][1]='—';
controlsSource.kbm[7][0]=controlsSource.pad[5][0]=controlsSource.custom[5][0]='Перезарядка (нажатие)';
vitaActionsEnglish.kbm[7]=vitaActionsEnglish.pad[5]='Reload (tap)';
for (const [mode,interact,breath] of [['kbm',24,25],['pad',31,32]]) {
  const gamepad=mode==='pad';
  for (const [index,part,ru,en] of [
    [interact,'square','Взаимодействие (удержание)','Interact (hold)'],
    [breath,'rear',gamepad?'Задержка дыхания (нажатие в прицеле)':'Задержка дыхания (удержание в прицеле)',
      gamepad?'Hold breath (press while scoped)':'Hold breath (hold while scoped)']
  ]) {
    const fallback=gamepad&&index===breath?'R3':'—';
    controlsSource[mode][index]=[ru,fallback];
    if (gamepad) controlsSource.custom[index]=[ru,fallback];
    vitaActionsEnglish[mode][index]=en;
    vitaBindingParts[mode][index]=part;
  }
  vitaRails[mode].right.find(group=>group[0]==='face').splice(3,0,interact);
}
controlsSource.kbm[26]=['Лечь / встать','Z'];
vitaActionsEnglish.kbm[26]='Go prone / stand up';
vitaBindingParts.kbm[26]='circle';
const stanceRail=vitaRails.kbm.right.find(group=>group[0]==='face');
stanceRail.splice(stanceRail.indexOf(8)+1,0,26);
// Keep the overlay shortcut outside the guest action table.
vitaGroupCopy.overlayGroup=['Кнопка закрытия и открытия оверлея','Overlay toggle button'];
for (const mode of ['kbm','pad']) {
  const keys=mode==='kbm'?cascadeKeyboardActions:cascadePadActions;
  const index=keys.push('overlay')-1;
  controlsSource[mode][index]=['Открыть / закрыть',mode==='kbm'?'F10':'Home'];
  if(mode==='pad') controlsSource.custom[index]=[...controlsSource.pad[index]];
  vitaActionsEnglish[mode][index]='Open / close';
  vitaBindingParts[mode][index]='start';
  vitaRails[mode].right.push(['overlayGroup',index]);
}
function cascadeInputRaw(value,source) {
  if(source!=='kbm' && value==='Home') return 'guide';
  if(source!=='kbm' && /^(P[1-4]|M[2-6])$/.test(value)) return (value[0]==='P'?'paddle':'misc')+value[1];
  if (!value || value==='—' || value.startsWith('Alt + ')) return 'none';
  if (source==='kbm') {
    if (value==='Wheel') return 'wheel';
    const mouse=vitaMouseInputs.findIndex(([ru,en])=>value===ru||value===en);
    return mouse>=0?'mouse'+(mouse+1):cascadeKeyNames[value]??(/^(NUM\d)$/.test(value)?'Keypad '+value.at(-1):value);
  }
  if (/^button:\d+$/.test(value)) return value.replace(':','');
  if (/^(axis|rawaxis):\d+:[+-]$/.test(value)) return value.replaceAll(':','');
  const index=vitaPadInputs.findIndex(([stored])=>stored===value);
  return cascadeStandard[index]??null;
}
function cascadeInputLabel(value,source) {
  if(source!=='kbm' && value==='guide') return 'Home';
  if (!value || value==='none' || value==='disabled') return '—';
  if (source==='kbm') {
    if (value==='wheel') return 'Wheel';
    if (/^mouse[1-5]$/.test(value)) return vitaMouseInputs[Number(value.at(-1))-1][0];
    const pair=Object.entries(cascadeKeyNames).find(([key,name])=>name===value);
    return pair?.[0]??value;
  }
  if (/^paddle[1-4]$/.test(value)) return 'P'+value.at(-1);
  if (/^misc[2-6]$/.test(value)) return 'M'+value.at(-1);
  const i=cascadeStandard.indexOf(({a:'south',b:'east',x:'west',y:'north'})[value]??value);
  if (i>=0) return vitaPadInputs[i][0];
  const m=/^(axis|rawaxis|button)(\d+)([+-]?)$/.exec(value);
  return m?m[1]+':'+m[2]+(m[3]?':'+m[3]:''):'—';
}
function cascadeLoadBindings(target,raw) {
  target.binds={};
  for (const [source,actions] of [['kbm',cascadeKeyboardActions],['pad',cascadePadActions],['custom',cascadePadActions]]) {
    actions.forEach((action,index)=>{
      if (!action) return;
      const prefix=source==='kbm'?'bind_cascade_':source==='pad'?'padbind_cascade_':'padbind_cascade_custom_';
      let v=raw[prefix+action];
      if (!v || v==='none') {
        if (action==='prone') {
          target.binds['kbm:26']='Z';
          return;
        }
        if (action==='interact' || action==='breath') return;
        if (source==='kbm') {
          const mouseKey=['codbod_mouse_aim_button','codbod_mouse_fire_button'][index-4];
          const mouse=mouseKey?cascadeMouse.indexOf(raw[mouseKey]):-1;
          v=mouse>=0?'mouse'+(mouse+1):raw[cascadeNativeKb[index]];
        } else if (source==='pad') {
          if (index>=21 && index<=28) return;
          v=raw['padbind_'+action];
        }
      }
      target.binds[source+':'+index]=cascadeInputLabel(v,source);
    });
  }
}
let nativeGamepadSnapshot;
let gamepadTest;

function controllersAllowed() {
  return profile().settings.input!==homeCopy[vitaSources.kbm][0];
}

function detectedGamepad() {
  return nativeGamepadSnapshot?.gamepads.find(pad=>pad.id===nativeGamepadSnapshot.activeGamepad)
    ?? nativeGamepadSnapshot?.gamepads[0];
}

function vitaControllerDevice() {
  return (bindSource==='custom'?nativeGamepadSnapshot?.customGamepad:null)??detectedGamepad();
}

function detectedGamepadLayout() {
  const device=detectedGamepad();
  if (device) return vitaLayouts.some(([id])=>id===device.family)?device.family:null;
  return readVitaGamepads('pad').map(vitaControllerFamily).find(Boolean) ?? null;
}

function fixedGamepadLayout() {
  return controllersAllowed() && detectedGamepad() ? detectedGamepadLayout() : null;
}

function gamepadDeviceName() {
  if (!controllersAllowed() || !vitaControllerDevice()) return '';
  const label=vitaLayouts.find(([id])=>id===vitaPadLayout())?.[1];
  return label?label+' Controller':'Controller';
}

function gamepadCapabilities() {
  const pad=vitaControllerDevice();
  if (!pad) return '';
  const connection=pad.connection==='wired'||pad.connection==='wireless'?pad.connection:'unknown';
  const connectionLabels={
    wired:['Проводное подключение','Wired connection'],
    wireless:['Беспроводное подключение','Wireless connection'],
    unknown:['Тип подключения неизвестен','Connection type unknown']
  };
  const badge=(kind,shape,copy,state)=>{
    const label=escapeHtml(hudCopy(copy));
    return '<span class="vita-capability" data-capability="'+kind+'" data-state="'+state+
      '" role="img" aria-label="'+label+'" title="'+label+'">'+icon(shape)+
      (state==='unavailable'?'<span class="vita-capability-slash" aria-hidden="true"></span>':'')+'</span>';
  };
  return badge('connection','pad-'+connection,connectionLabels[connection],connection)+
    badge('vibration','pad-rumble',pad.rumble?['Вибрация','Vibration']:['Без вибрации','No vibration'],
      pad.rumble?'available':'unavailable')+
    badge('gyroscope','pad-gyro',pad.gyro?['Гироскоп','Gyroscope']:['Без гироскопа','No gyroscope'],
      pad.gyro?'available':'unavailable');
}

function gamepadDeviceMarkup(name) {
  return '<span data-gamepad-name>'+escapeHtml(name)+'</span> '+
    '<span class="vita-capabilities" data-gamepad-capabilities>'+gamepadCapabilities()+'</span>';
}

// Device updates can replace the entire settings row while the host is replying.
let rumbleTestPending=false;

function syncRumbleTestButton() {
  const test=main.querySelector('[data-gamepad-test]');
  if (test) test.disabled=rumbleTestPending || !vitaControllerDevice()?.rumble;
}

function gamepadRumbleTestButton() {
  const available=!rumbleTestPending && vitaControllerDevice()?.rumble;
  return '<button type="button" class="secondary vita-test-trigger" data-gamepad-test'+(available?'':' disabled')+'>'+
    hudCopy(['Проверить вибрацию','Test vibration'])+'</button>';
}

main.addEventListener('click',async event=>{
  const control=event.target.closest('[data-gamepad-test]');
  const pad=vitaControllerDevice();
  if (!control||control.disabled||rumbleTestPending||!controllersAllowed()||!pad?.rumble||!profile().settings.padRumble) return;
  rumbleTestPending=true;
  control.disabled=true;
  const stillSelected=()=>{
    const active=vitaControllerDevice();
    return currentPage()==='controls' && controllersAllowed() && profile().settings.padRumble &&
      active?.id===pad.id && active.rumble;
  };
  try {
    const strength=profile().settings.padRumbleStrength??fields.padRumbleStrength[1];
    const ok=await nativeRequest('gamepad-test',pad.id,{strength});
    if (ok===false && stillSelected()) notice(hudCopy(['Проверка вибрации не удалась','The vibration test failed']));
  } catch(error) { if (stillSelected()) notice(error.message); }
  finally {
    rumbleTestPending=false;
    syncRumbleTestButton();
  }
});

function gamepadTestButton(kind) {
  if (!controllersAllowed()) return '';
  const label=kind==='gyro'?hudCopy(['Проверить гироскоп','Test gyroscope']):hudCopy(['Проверить стики','Test sticks']);
  const pad=vitaControllerDevice();
  const available=pad && (kind!=='gyro' || pad.gyro);
  return '<button class="secondary vita-test-trigger" type="button" data-gamepad-test-kind="'+kind+
    '" aria-controls="vita-'+kind+'-diagnostics" aria-expanded="'+(gamepadTest?.kind===kind)+'"'+
    (available?'':' disabled')+'>'+label+'</button>';
}

function gamepadTestContents(kind) {
  const label=kind==='sticks'?hudCopy(['Проверка стиков','Stick test']):hudCopy(['Проверка гироскопа','Gyroscope test']);
  const value=(id,suffix)=>'<strong data-pad-test-value="'+id+'">—'+suffix+'</strong>';
  const dot=id=>'<span data-pad-test-dot="'+id+'"></span>';
  const stick=(id,title)=>'<div class="vita-test-stick"><h4>'+icon(id==="left"?"move":"camera","category-symbol")+title+'</h4>'+
    '<div class="vita-test-plane" aria-hidden="true"><span class="vita-test-zone"></span>'+
    dot(id+'-raw')+dot(id+'-filtered')+'</div><dl><div><dt>'+hudCopy(['Ввод','Input'])+'</dt><dd>'+
    value(id+'-raw','%')+'</dd></div><div><dt>'+hudCopy(['После мёртвой зоны','After deadzone'])+'</dt><dd>'+
    value(id+'-filtered','%')+'</dd></div></dl></div>';
  const response=(axis,gain)=>'<div class="vita-test-response-axis" data-look-axis="'+axis+'">'+
    '<span class="vita-test-response-label">'+axis.toUpperCase()+' <small data-look-gain>'+gain+'×</small></span>'+
    value('look-'+axis,'%')+
    '<span class="vita-test-meter" aria-hidden="true"></span></div>';
  const axis=(id,title)=>'<div><dt>'+title+'</dt><dd>'+value(id,'°')+' <small>'+value(id+'-rate','°/s')+
    '</small></dd></div>';
  const body=kind==='sticks'
    ?'<canvas class="vita-stick-scene" data-stick-scene width="640" height="360" role="img" aria-label="'+
      hudCopy(['Сцена для проверки движения и камеры','Movement and camera preview'])+'"></canvas>'+
      '<div class="vita-test-grid">'+stick('left',hudCopy(['Левый стик · Движение','Left stick · Movement']))+
      stick('right',hudCopy(['Правый стик · Камера','Right stick · Camera']))+'</div>'+
      '<div class="vita-test-response"><h4>'+icon("padTest","category-symbol")+hudCopy(['Оценка отклика камеры','Estimated camera response'])+'</h4>'+
      response('x',profile().settings.gamepadLookX??1)+response('y',profile().settings.gamepadLookY??1)+
      '<div class="vita-test-meter-scale" aria-hidden="true"><span>100%</span><span>200%</span><span>300%</span></div></div>'
    :'<div class="vita-test-gyro"><div class="vita-test-plane" aria-hidden="true">'+dot('aim')+'</div>'+
      '<dl>'+axis('yaw',hudCopy(['Поворот','Yaw']))+axis('pitch',hudCopy(['Наклон','Pitch']))+'</dl></div>';
  return '<div class="vita-device-group-heading vita-test-heading"><h3 id="vita-test-title">'+icon(kind==="sticks"?"sticks":"gyro","category-symbol")+label+'</h3><div class="vita-test-tools">'+
    '<button type="button" class="secondary vita-test-trigger" data-pad-test-reset>'+
    (kind==='sticks'?hudCopy(['В начало','Recenter']):hudCopy(['По центру','Center']))+'</button>'+
    '<button type="button" class="secondary vita-test-trigger" data-pad-test-close>'+hudCopy(['Закрыть','Close'])+'</button></div></div>'+
    '<div class="vita-test-body"><p data-pad-test-status>'+
    hudCopy(['Ожидание данных…','Waiting for data…'])+'</p>'+body+'</div>';
}

function gamepadDiagnosticsMarkup(kind) {
  if (!controllersAllowed()) return '';
  const open=gamepadTest?.kind===kind;
  return '<div id="vita-'+kind+'-diagnostics" class="display-section vita-diagnostics" role="region" data-kind="'+kind+'"'+
    (open?' aria-labelledby="vita-test-title">'+gamepadTestContents(kind):' hidden>')+'</div>';
}

function syncGamepadTest() {
  const kind=gamepadTest?.kind;
  for (const panel of main.querySelectorAll('.vita-diagnostics')) {
    const open=panel.dataset.kind===kind;
    panel.hidden=!open;
    panel.inert=!open;
    if(open)panel.innerHTML=gamepadTestContents(kind);
    else if(panel.hasChildNodes()){
      panel.querySelector('#vita-test-title')?.removeAttribute('id');
      Promise.allSettled(panel.getAnimations().map(a=>a.finished)).then(()=>{
        if(panel.hidden)panel.replaceChildren();
      });
    }
    if (open) panel.setAttribute('aria-labelledby','vita-test-title');
    else panel.removeAttribute('aria-labelledby');
  }
  for (const button of main.querySelectorAll('[data-gamepad-test-kind]'))
    button.setAttribute('aria-expanded',String(button.dataset.gamepadTestKind===kind));
  if (kind==='sticks') drawStickView(gamepadTest,main.querySelector('[data-stick-scene]'));
}

function stopGamepadTest(restoreFocus=false) {
  if (!gamepadTest) return;
  const {kind}=gamepadTest;
  cancelAnimationFrame(gamepadTest.frame);
  gamepadTest=null;
  syncGamepadTest();
  syncControllerPreview(true);
  if (restoreFocus) main.querySelector('[data-gamepad-test-kind="'+kind+'"]')?.focus();
}

const newStickView=()=>({x:0,z:0,yaw:0,pitch:0});

function drawStickView(test,canvas) {
  if (!canvas) return;
  paintStickPreview(canvas,test.view);
  test.canvas=canvas;
}

function runStickPreview(test) {
  // Sleep between inputs. A fresh sample restarts animation without time jumps.
  if (test.frame || !test.stickVectors.some(stick=>stick.some(Boolean))) return;
  test.lastFrame=performance.now();
  function frame(now) {
    test.frame=0;
    if (gamepadTest!==test || now-test.sampleAt>180 ||
        !test.stickVectors.some(stick=>stick.some(Boolean))) return;
    const canvas=main.querySelector('[data-stick-scene]');
    if (!canvas) return;
    const dt=Math.max(0,Math.min(.05,(now-test.lastFrame)/1000));
    test.lastFrame=now;
    const {gamepadLookX=1,gamepadLookY=1}=profile().settings;
    advanceStickPreview(test.view,...test.stickVectors,gamepadLookX,gamepadLookY,dt);
    drawStickView(test,canvas);
    test.frame=requestAnimationFrame(frame);
  }
  test.frame=requestAnimationFrame(frame);
}

function gamepadStickResponse(x,y,deadzone) {
  const magnitude=Math.hypot(x,y);
  const scale=magnitude<=deadzone ? 0 : (magnitude-deadzone)/(1-deadzone)/magnitude;
  const roundAwayFromZero=value=>Math.sign(value)*Math.round(Math.abs(value));
  const axis=value=>{
    const sample=Math.max(-32768,Math.min(32767,roundAwayFromZero(value*scale*32768)));
    const delta=Math.floor(sample/256);
    return delta/(delta<0?128:127);
  };
  return [axis(x),axis(y)];
}

function gamepadDiagnosticAxes(sample) {
  const mapped=[sample.axes.lx,sample.axes.ly,sample.axes.rx,sample.axes.ry];
  if (bindSource!=='custom') return mapped;
  const {binds}=vitaSavedControls(profile(),'custom');
  const read=index=>{
    const binding=vitaEffectiveBinding(binds,'custom',index);
    const raw=/^rawaxis:(\d+):([+-])$/.exec(binding);
    if (raw) return Math.max(0,(sample.rawAxes?.[Number(raw[1])]??0)*(raw[2]==='-'?-1:1));
    const button=/^button:(\d+)$/.exec(binding);
    if (button) return Number(Boolean(sample.rawButtons?.[Number(button[1])]));
    const axis=/^axis:([0-3]):([+-])$/.exec(binding);
    return axis?Math.max(0,mapped[Number(axis[1])]*(axis[2]==='-'?-1:1)):0;
  };
  return [read(23)-read(22),read(24)-read(21),read(27)-read(26),read(28)-read(25)];
}

// Subscribe only while the controls diagram is mounted. Explicit tests own the stream.
let previewMode='off', previewDevice=null, previewBoard=null;
function syncControllerPreview(force=false) {
  const board=main.querySelector('.vita-board');
  const device=board && bindSource!=='kbm' && controllersAllowed() && !document.hidden
    ?vitaControllerDevice():null;
  const mode=device?(bindSource==='custom'?'custom-preview':'preview'):'off';
  if (previewBoard!==board || previewDevice!==device?.id || mode!==previewMode) {
    clearControllerPreview();
    previewBoard=board;
    previewDevice=device?.id;
  }
  if (gamepadTest || (!force && mode===previewMode)) return;
  previewMode=mode;
  nativeRequest('gamepad-diagnostics',mode).catch(()=>{if (previewMode===mode) previewMode='off';});
}

function clearControllerPreview() {
  for (const node of previewBoard?.querySelectorAll('[data-pad-live]')??[]) {
    node.removeAttribute('data-pad-live');
    node.style.removeProperty('--stick-offset');
  }
}

function paintControllerPreview(sample) {
  const board=previewBoard;
  if (!board?.isConnected || !sample?.axes || !previewDevice || sample.id!==previewDevice ||
      document.hidden || bindSource==='kbm') { clearControllerPreview(); return; }
  const axes=gamepadDiagnosticAxes(sample);
  const key=bindSource==='custom'?'customDeadzone':'deadzone';
  const deadzone=Math.max(.04,Math.min(.5,Number(profile().settings[key]??fields[key][1])/100));
  const parts=new Set();
  for (const row of board.querySelectorAll('.vita-bind[data-vita-index]')) {
    const index=Number(row.dataset.vitaIndex);
    const binding=vitaBinding(index)[1];
    const axis=/^(rawaxis|axis):(\d+):([+-])$/.exec(binding);
    const button=/^button:(\d+)$/.exec(binding);
    let active=false;
    if (axis) {
      const values=axis[1]==='rawaxis'?sample.rawAxes:axes;
      active=(values?.[axis[2]]??0)*(axis[3]==='-'?-1:1)>deadzone;
    } else if (button) active=!!sample.rawButtons?.[button[1]];
    else {
      const name=binding.toLowerCase();
      const input=vitaPadInputs.findIndex(([stored,,alias])=>stored.toLowerCase()===name || alias?.toLowerCase()===name);
      const bit=input<0?vitaPadAliases[name]:input;
      active=bit!=null && !!(sample.pressed & (1<<bit));
    }
    row.toggleAttribute('data-pad-live',active);
    if (active) parts.add(row.dataset.vitaBindPart);
  }
  for (const shape of board.querySelectorAll('.vita-hotspot')) {
    const part=shape.dataset.vitaPart;
    const start=part==='leftstick'?0:part==='rightstick'?2:-1;
    if (start>=0) {
      const x=axes[start],y=axes[start+1],length=Math.hypot(x,y);
      if (length>deadzone) {
        const scale=7/Math.max(1,length);
        shape.style.setProperty('--stick-offset','translate('+(x*scale).toFixed(2)+'px,'+(y*scale).toFixed(2)+'px)');
        parts.add(part);
      } else shape.style.removeProperty('--stick-offset');
    }
    shape.toggleAttribute('data-pad-live',parts.has(part));
  }
}
new MutationObserver(()=>syncControllerPreview()).observe(main,{childList:true});
document.addEventListener('visibilitychange',()=>syncControllerPreview());
window.addEventListener('blur',clearControllerPreview);
window.addEventListener('focus',()=>syncControllerPreview(true));

function updateGamepadDiagnostics(sample,fresh=true) {
  if (fresh) paintControllerPreview(sample);
  if (sample?.kind==='preview') return;
  const test=gamepadTest;
  const panel=main.querySelector('.vita-diagnostics:not([hidden])');
  if (!test || !panel || !controllersAllowed() || sample?.kind!==test.kind || sample.id!==test.id) return;
  const status=panel.querySelector('[data-pad-test-status]');
  const show=(node,text)=>{if(node.textContent!==text)node.textContent=text;};
  const value=(id,text)=>show(panel.querySelector('[data-pad-test-value="'+id+'"]'),text);
  const dot=(id,x,y)=>{
    const marker=panel.querySelector('[data-pad-test-dot="'+id+'"]');
    marker.style.left=(50+44*Math.max(-1,Math.min(1,x)))+'%';
    marker.style.top=(50+44*Math.max(-1,Math.min(1,y)))+'%';
  };
  if (test.kind==='sticks' && sample.axes) {
    test.stickSample=sample;
    if (fresh) test.sampleAt=performance.now();
    const key=bindSource==='custom'?'customDeadzone':'deadzone';
    const deadzone=Math.max(0,Math.min(.5,Number(profile().settings[key]??fields[key][1])/100));
    const {gamepadLookX=1,gamepadLookY=1}=profile().settings;
    show(status,hudCopy(['Мёртвая зона обоих стиков','Deadzone for both sticks'])+' '+Math.round(deadzone*100)+'%');
    for (const ring of panel.querySelectorAll('.vita-test-zone')) ring.style.width=(88*deadzone)+'%';
    const [lx,ly,rx,ry]=gamepadDiagnosticAxes(sample);
    test.stickVectors=[];
    for (const [id,x,y] of [['left',lx,ly],['right',rx,ry]]) {
      const [filteredX,filteredY]=gamepadStickResponse(x,y,deadzone);
      test.stickVectors.push([filteredX,filteredY]);
      dot(id+'-raw',x,y);
      dot(id+'-filtered',filteredX,filteredY);
      value(id+'-raw',Math.round(Math.hypot(x,y)*100)+'%');
      value(id+'-filtered',Math.round(Math.hypot(filteredX,filteredY)*100)+'%');
      if (id==='right') {
        for (const [axis,filtered,gain] of [['x',filteredX,gamepadLookX],['y',filteredY,gamepadLookY]]) {
          const output=Math.round(filtered*gain*100);
          const magnitude=Math.abs(output);
          const meter=panel.querySelector('[data-look-axis="'+axis+'"]');
          show(meter.querySelector('[data-look-gain]'),gain+'×');
          meter.style.setProperty('--look-fill',magnitude/3+'%');
          meter.dataset.level=magnitude===0?'idle':magnitude<=100?'normal':magnitude<=200?'fast':'maximum';
          value('look-'+axis,output+'%');
        }
      }
    }
    runStickPreview(test);
  } else if (test.kind==='gyro') {
    if (!sample.gyro) {
      test.time=0;
      show(status,hudCopy(['Нет данных гироскопа','No gyroscope data']));
      return;
    }
    const time=performance.now();
    const elapsed=test.time?(time-test.time)/1000:0;
    test.time=time;
    const sensitivity=Number(profile().settings.gyroSpeed??fields.gyroSpeed[1]);
    // The gameplay gyro subtracts 0.022 radians/s from the magnitude of each axis.
    const deadzone=.022*180/Math.PI;
    show(status,hudCopy(['Чувствительность','Sensitivity'])+' '+sensitivity+'×');
    for (const axis of ['yaw','pitch']) {
      const rate=sample.gyro[axis];
      if (elapsed<=.15)
        test[axis]+=Math.sign(rate)*Math.max(Math.abs(rate)-deadzone,0)*sensitivity*elapsed;
      value(axis,test[axis].toFixed(1)+'°');
      value(axis+'-rate',rate.toFixed(1)+hudCopy(['°/с','°/s']));
    }
    dot('aim',-test.yaw/45,-test.pitch/45);
  }
}

main.addEventListener('click',async event=>{
  const trigger=event.target.closest('[data-gamepad-test-kind]');
  if (event.target.closest('[data-pad-test-close]')) stopGamepadTest(true);
  else if (event.target.closest('[data-pad-test-reset]') && gamepadTest) {
    if (gamepadTest.kind==='sticks') {
      gamepadTest.view=newStickView();
      drawStickView(gamepadTest,main.querySelector('[data-stick-scene]'));
    }
    else gamepadTest.yaw=gamepadTest.pitch=gamepadTest.time=0;
  } else if (event.target.closest('[data-vita-input]')) stopGamepadTest();
  else if (trigger && !trigger.disabled && controllersAllowed()) {
    const kind=trigger.dataset.gamepadTestKind;
    if (gamepadTest?.kind===kind) {stopGamepadTest(true);return;}
    const device=vitaControllerDevice();
    if (!device) return;
    cancelAnimationFrame(gamepadTest?.frame);
    const test={kind,id:device.id,yaw:0,pitch:0,time:0,view:newStickView()};
    gamepadTest=test;
    syncGamepadTest();
    const panel=main.querySelector('.vita-diagnostics:not([hidden])');
    const preview=panel?.querySelector('.vita-stick-scene,.vita-test-gyro');
    if (preview) {
      preview.scrollIntoView({block:'nearest'});
      if (!reduceMotion.matches) panel.animate([{opacity:.55},{opacity:1}],{duration:160,easing:motionCurve});
    }
    try {
      if (await nativeRequest('gamepad-diagnostics',kind==='sticks' && bindSource==='custom'?'custom-sticks':kind)===false)
        throw new Error(hudCopy(['Не удалось запустить тест','Could not start the test']));
    } catch(error) {
      if (gamepadTest===test) {stopGamepadTest();notice(error.message);}
    }
  }
});

window.addEventListener('hashchange',()=>{if (currentPage()!=='controls') stopGamepadTest();});
document.addEventListener('visibilitychange',()=>{if (document.hidden) stopGamepadTest();});

function updateNativeGamepads(snapshot) {
  if (!Array.isArray(snapshot?.gamepads)) return;
  const previousCapabilities=gamepadCapabilities();
  nativeGamepadSnapshot=snapshot;
  const pad=vitaControllerDevice();
  if (gamepadTest && (!controllersAllowed() || gamepadTest.id!==pad?.id || (gamepadTest.kind==='gyro' && !pad.gyro)))
    stopGamepadTest();
  for (const button of main.querySelectorAll('[data-gamepad-test-kind]'))
    button.disabled=!pad || (button.dataset.gamepadTestKind==='gyro' && !pad.gyro);
  const capabilities=main.querySelector('[data-gamepad-capabilities]');
  if (capabilities) {
    const markup=gamepadCapabilities();
    if (markup!==previousCapabilities) capabilities.innerHTML=markup;
  }
  syncRumbleTestButton();
  vitaDevicesDirty=true;
  if (nativeSnapshot) refreshVitaDevices();
  syncControllerPreview();
}

function hydrateCascadeControls(snapshot,target) {
  const raw=snapshot.settings;
  const custom=raw.padbind_cascade_device==='custom';
  const automaticLayout=!raw.padbind_cascade_layout||raw.padbind_cascade_layout==='auto';
  const perDevice=(key,shared)=>raw[key]==null || raw[key]==='inherit'?Number(raw[shared]):Number(raw[key]);
  Object.assign(target.settings,{
    input:raw.input_mode==='auto'?'Авто':homeCopy[vitaSources[raw.input_mode==='pad'?(custom?'custom':'pad'):'kbm']][0],
    sensitivity:Number(raw.mouse_sens)*100,
    deadzone:perDevice('padbind_cascade_deadzone','stick_deadzone')*100,padTouchSpeed:perDevice('padbind_cascade_touch_speed','touch_cursor_speed'),gyro:raw.gyro==='1',
    gyroSpeed:Number(raw.gyro_sens),customTouchSpeed:perDevice('padbind_cascade_custom_touch_speed','touch_cursor_speed'),customDeadzone:perDevice('padbind_cascade_custom_deadzone','stick_deadzone')*100,
    gamepadLookX:Number(raw.codbod_gamepad_look_x??1),gamepadLookY:Number(raw.codbod_gamepad_look_y??1),
    padRumble:(raw.codbod_gamepad_rumble??'1')==='1',
    padRumbleStrength:Number(raw.codbod_gamepad_rumble_strength??fields.padRumbleStrength[1]),
    padLayout:automaticLayout?fields.padLayout[1]:raw.padbind_cascade_layout,padLayoutAuto:automaticLayout,
    customPadLayout:vitaLayouts.some(([id])=>id===raw.padbind_cascade_custom_layout)?
      raw.padbind_cascade_custom_layout:fields.customPadLayout[1],
    outlines:raw.codbod_hud_slot_lines==='1'
  });
  cascadeLoadBindings(target,raw);
  target.hud={};
  for (const [i,item] of snapshot.hud.entries()) {
    const base=hudDefaults(i), k=item.key;
    const dx=Number(raw[k+'_x'])||0,dy=Number(raw[k+'_y'])||0,size=Number(raw[k+'_scale'])||base.size;
    const visible=raw[k]!=='0';
    if (dx||dy||size!==100||visible!==base.visible) {
      target.hud[i]={x:base.x+dx,y:base.y+dy,size,visible};
    }
  }
  cascadeHudCache.set(target,{hud:structuredClone(target.hud),outlines:target.settings.outlines});
}
function cascadeBindingPatch(source,controls,part) {
  const patch={};
  if(part!=='bindings') {
    const automatic=profile().settings.input==='Авто';
    patch.input_mode=automatic?'auto':source==='kbm'?'kbm':'pad';
    if (!automatic) patch.padbind_cascade_device=source==='custom'?'custom':'standard';
    const s=controls.settings;
    Object.assign(patch,{codbod_gamepad_rumble:s.padRumble?'1':'0',
      codbod_gamepad_rumble_strength:String(s.padRumbleStrength)});
    if (source==='kbm') Object.assign(patch,{mouse_sens:String(s.sensitivity/100),
      raw_look:'1',mouse_look:'1',codbod_menu_cursor:'1'});
    else {
      patch.stick_deadzone=String((source==='pad'?s.deadzone:s.customDeadzone)/100);
      patch.touch_cursor_speed=String(source==='pad'?s.padTouchSpeed:s.customTouchSpeed);
      Object.assign(patch,{gyro:s.gyro?'1':'0',gyro_sens:String(s.gyroSpeed)});
      patch.codbod_gamepad_look_x=String(s.gamepadLookX);
      patch.codbod_gamepad_look_y=String(s.gamepadLookY);
      if (source==='pad') patch.padbind_cascade_layout=s.padLayoutAuto?'auto':s.padLayout;
      if (source==='custom') patch.padbind_cascade_custom_layout=s.customPadLayout;
      // Snapshot both gamepads' inherited values while applying one device's settings.
      for (const [prefix,mode,speed,zone] of [['padbind_cascade_','pad','padTouchSpeed','deadzone'],
        ['padbind_cascade_custom_','custom','customTouchSpeed','customDeadzone']]) {
        const saved=mode===source?s:profile().settings;
        patch[prefix+'touch_speed']=String(saved[speed]);
        patch[prefix+'deadzone']=String(saved[zone]/100);
      }
    }
  }
  const actions=part==='settings'?[]:source==='kbm'?cascadeKeyboardActions:cascadePadActions;
  const prefix=source==='kbm'?'bind_cascade_':source==='custom'?'padbind_cascade_custom_':'padbind_cascade_';
  actions.forEach((action,i)=>{
    if (!action) return;
    const value=cascadeInputRaw(vitaEffectiveBinding(controls.binds,source,i),source);
    if (value==null) throw Error(hudCopy(['Эта кнопка зарезервирована системой','This button is reserved by the system']));
    const key=prefix+action;
    if (action==='prone') { patch[key]=value==='none'?'disabled':value; return; }
    if (action==='interact' || action==='breath') {
      const base=cascadeContextBindings[source][i];
      const inherited=base==null?'none':cascadeInputRaw(vitaEffectiveBinding(controls.binds,source,base),source);
      patch[key]=value===inherited?'none':value==='none'?'disabled':value;
      return;
    }
    const nativeKey=source==='kbm'?cascadeNativeKb[i]:source==='pad' && i<14?'padbind_'+action:null;
    const mouse=/^mouse[1-5]$/.test(value);
    if (source==='kbm' && (i===4 || i===5)) {
      const mouseKey=i===4?'codbod_mouse_aim_button':'codbod_mouse_fire_button';
      patch[mouseKey]=mouse?cascadeMouse[Number(value.at(-1))-1]:'none';
      if (!mouse || Object.values(controls.binds).some(v=>cascadeInputRaw(v,source)===effectiveSetting(nativeKey)))
        patch[nativeKey]=mouse?'none':value;
      patch[key]='none';
    } else if (nativeKey && (source==='kbm'?(!mouse&&value!=='wheel'):cascadeStandard.includes(value)||value==='none')) {
      patch[nativeKey]=value; patch[key]='none';
    } else {
      if (nativeKey) patch[nativeKey]='none';
      if (source==='pad' && cascadeDirections[i-21]) {
        patch[key]=value==='none'?'disabled':cascadeDirections[i-21]===value?'none':value;
      } else patch[key]=value;
    }
  });
  return Object.fromEntries(Object.entries(patch).filter(([key,value])=>effectiveSetting(key)!==value));
}
function persistVitaControls(source,controls,part) {
  try {
    const patch=cascadeBindingPatch(source,controls,part);
    if (Object.keys(patch).length) commitRaw(patch);
  } catch(e) { notice(e.message); }
}

/* The runtime stores offsets from the original widget centre in native 960 x 544 coordinates. */
function hudBounds(index) {
  return nativeSnapshot?.hud[index]?.bounds??catalogue.hud[index][3];
}
function hudDefaults(index) {
  const [l,r,t,b]=hudBounds(index);
  return {x:(l+r)/19.2,y:(t+b)/10.88,size:index===16?70:100,visible:index!==7};
}
function hudRead(index) {
  return {...hudDefaults(index),...profile().hud[index]};
}
function cascadeClampHud(data,i) {
  const bounds=hudBounds(i);
  for (const [attr,lo,hi,extent] of [['x',bounds[0],bounds[1],960],['y',bounds[2],bounds[3],544]]) {
    const radius=(hi-lo)*data.size/200;
    let min=Math.min(radius,extent-radius),max=Math.max(radius,extent-radius);
    if (lo===0 && hi===extent) { min=Math.min(min,.25*extent);max=Math.max(max,.75*extent); }
    data[attr]=Math.max(min*100/extent,Math.min(max*100/extent,data[attr]));
  }
}
function setHudValues(values) {
  const data=hudState(hudIndex);
  for(const [key,value] of Object.entries(values)) data[key]=hudNumber(key,value,data[key]);
  cascadeClampHud(data,hudIndex);
  for (const input of main.querySelectorAll('[data-hud],[data-hud-number]')) {
    const v=Math.round(data[input.dataset.hud||input.dataset.hudNumber]);
    if (input.valueAsNumber!==v) input.value=v;
  }
  updateHud(); persist();
}
function persistCascadeHud() {
  if (!nativeSnapshot || !state.profiles[state.selected]) return;
  const target=profile(),last=cascadeHudCache.get(target);
  if (!last) return;
  const patch={};
  for (const itemIndex of new Set([...Object.keys(last.hud),...Object.keys(target.hud)])) {
    const i=Number(itemIndex),k=nativeSnapshot.hud[i]?.key;
    if (!k || JSON.stringify(last.hud[i])===JSON.stringify(target.hud[i])) continue;
    const base=hudDefaults(i),data=target.hud[i]??base,prev=last.hud[i]??base;
    if (prev.visible!==data.visible) patch[k]=data.visible?'1':'0';
    if (prev.size!==data.size) patch[k+'_scale']=String(data.size);
    for(const axis of ['x','y']) if(prev[axis]!==data[axis]) patch[k+'_'+axis]=String(Number((data[axis]-base[axis]).toFixed(5)));
  }
  if(last.outlines!==target.settings.outlines) patch.codbod_hud_slot_lines=target.settings.outlines?'1':'0';
  if(Object.keys(patch).length) commitRaw(patch);
  last.hud=structuredClone(target.hud); last.outlines=target.settings.outlines;
}
async function changeHudPreset(save) {
  const selected=params().preset,slot=fields.preset[2].indexOf(selected);
  if (save && slot<2) { notice(hudText('pickSlot')); return; }
  const owner=nativeSnapshot;
  try {
    await flushSettings();
    if (nativeSnapshot!==owner) return;
    const state=await nativeRequest(save?'preset-save':'preset-apply','hud:'+slot);
    if (owner!==nativeSnapshot || state?.active!==owner.active || !readNativeState(state)) return;
    params().preset=selected; render(); notice(hudText(save?'saved':'applied'));
  } catch(e) {
    if (nativeSnapshot!==owner) return;
    // A readback can refresh the settings, but cannot prove a slot was saved.
    if (e.presetState?.active===owner.active && !queuedSettingWrites.size &&
        !Object.keys(pendingSettings).length && readNativeState(e.presetState)) render();
    notice(e.message);
  }
}
const cascadeHudActions=['circle','tactical','lethal','knife','streak','throwback','right','left','triangle','breath'];
function cascadeHudAction(index) {
  if(index===16)return 'interact';
  if(index===25)return 'square';
  return cascadeHudActions[index-31];
}
function cascadeHudSource(raw) {
  if (raw.input_mode==='auto') return detectedGamepad()?'pad':'kbm';
  return raw.input_mode!=='pad'?'kbm':raw.padbind_cascade_device==='custom'?'custom':'pad';
}
function cascadeHudPrompts(raw) {
  const source=cascadeHudSource(raw);
  const prefix=source==='kbm'?'bind_cascade_':source==='pad'?'padbind_cascade_':'padbind_cascade_custom_';
  const layout=source==='custom'?raw.padbind_cascade_custom_layout??fields.customPadLayout[1]:
    fixedGamepadLayout()??((!raw.padbind_cascade_layout||raw.padbind_cascade_layout==='auto')?
      detectedGamepadLayout()??fields.padLayout[1]:raw.padbind_cascade_layout);
  const assigned=value=>{
    const standard=cascadeStandard.includes(value);
    const label=cascadeInputLabel(value,source);
    if(label==='—')return null;
    const [glyph,name]=source==='kbm'?vitaAssignedGlyph(label,source):
      standard?vitaPadGlyph(label,layout):vitaAssignedGlyph(label,source);
    const rawIndex=/^(rawaxis|button)(\d+)([+-]?)$/.exec(value);
    const axis=/^axis([0-3])([+-])$/.exec(value);
    const text=rawIndex?(rawIndex[1]==='button'?'B':'AX')+(Number(rawIndex[2])+1)+rawIndex[3]:
      axis?['LX','LY','RX','RY'][Number(axis[1])]+axis[2]:name;
    const cap=glyph.startsWith('key:')?cascadeKeyFace(glyph.slice(4)):'';
    return {src:cap?'':vitaHudGlyphs[glyph]??'',label:text,cap,glyph,pad:source!=='kbm'};
  };
  const get=action=>{
    if(!action)return null;
    if (raw[prefix+action]==='disabled') return null;
    const direct=assigned(raw[prefix+action]);
    if (action==='interact') return direct??get('square');
    if (action==='breath' && source==='kbm') return direct??get('sprint');
    if (source!=='kbm' && action==='breath') return direct??assigned('rightstick');
    if(direct||source==='custom')return direct;
    return assigned(raw[(source==='kbm'?'bind_':'padbind_')+action]);
  };
  return index=>{
    if (index===42) {
      const key=get('triangle');
      return key?[key]:[];
    }
    const slotAction=cascadeHudAction(index);
    const action=source!=='kbm' && slotAction==='throwback'?'lethal':slotAction;
    if (raw[prefix+action]==='disabled') return [];
    const control=get(action)??get({throwback:'lethal',streak:'right'}[action]);
    if(control)return [control];
    if(!['tactical','lethal','knife','streak','throwback','breath'].includes(action))return [];
    const panel=index===40?'r2':'l2';
    if(source==='kbm') {
      if(panel==='r2')return [];
      const touch=assigned('mouse1');
      return raw.mouse_look==='0'?[touch]:[assigned('Left Alt'),touch];
    }
    const gesture=[get(panel),get('cross')];
    return gesture.every(Boolean)?gesture:[];
  };
}
function hudEditor() {
  return '<reclassified-hud-editor></reclassified-hud-editor>';
}

const cascadeHudPresetWork=new Set();
const migratingHudPresets=new Set();

function trackCascadeHudPresetWork(task) {
  cascadeHudPresetWork.add(task);
  task.finally(()=>cascadeHudPresetWork.delete(task)).catch(()=>{});
  return task;
}

async function flushCascadeHudPresets() {
  while (cascadeHudPresetWork.size) await Promise.all([...cascadeHudPresetWork]);
}

function cleanCascadeHudPresets(data) {
  const validId=/^(?:modern|[0-9a-f]{8}-(?:[0-9a-f]{4}-){3}[0-9a-f]{12})$/;
  const ids=new Set();
  const presets=[];
  const number=(value,fallback,min,max)=>Number.isFinite(value)?Math.min(max,Math.max(min,value)):fallback;
  for (const entry of (Array.isArray(data?.presets)?data.presets:[])) {
    const name=typeof entry?.name==='string'?entry.name.trim().slice(0,40):'';
    if (!name || /[\u0000-\u001f\u007f-\u009f]/.test(name) || !validId.test(entry.id) ||
        ids.has(entry.id) || !Array.isArray(entry.layers?.operations)) continue;
    const layout=desktopHudKeys.map((_,index)=>{
      const defaults=hudDefaults(index),item=entry.layers.operations[index];
      return {
        x:number(item?.x,defaults.x,-100,200),
        y:number(item?.y,defaults.y,-100,200),
        size:number(item?.size,defaults.size,50,150),
        visible:typeof item?.visible==='boolean'?item.visible:defaults.visible
      };
    });
    presets.push({id:entry.id,name,base:entry.base==='modern'?'modern':'original',layers:{operations:layout},
      slotLines:entry.slotLines!==false,qol:Array.from({length:4},(_,index)=>entry.qol?.[index]!==false)});
    ids.add(entry.id);
    if (presets.length===40) break;
  }
  return {presets,activePreset:data?.activePreset==='nohud'||ids.has(data?.activePreset)?data.activePreset:'modern'};
}

function legacyCascadeHudPresets(id) {
  try {
    const data=JSON.parse(localStorage.getItem('reclassified-hud-presets:'+id));
    const cleaned=cleanCascadeHudPresets(data);
    return cleaned.presets.length?cleaned:null;
  } catch { return null; }
}

function writeCascadeHudPresets(id,data) {
  if (nativeSnapshot.active!==id) throw Error(hudCopy(['Активный профиль изменился','The active profile changed']));
  return nativeRequest('hud-presets-save',JSON.stringify({profileId:id,...data})).then(()=>{
    if (nativeSnapshot.active===id) nativeSnapshot.hudPresets=data;
    try { localStorage.removeItem('reclassified-hud-presets:'+id); } catch {}
  });
}

function syncCascadeHudPresets(snapshot) {
  const id=snapshot.active;
  if (snapshot.hudPresets || migratingHudPresets.has(id)) return;
  const legacy=legacyCascadeHudPresets(id);
  if (!legacy) return;
  migratingHudPresets.add(id);
  trackCascadeHudPresetWork(writeCascadeHudPresets(id,legacy))
    .catch(error=>notice(error.message)).finally(()=>migratingHudPresets.delete(id));
}

customElements.define('reclassified-hud-editor',class extends HTMLElement {
  connectedCallback(){
    if(this.firstChild)return;
    const frame=document.createElement('iframe');
    const snapshot=nativeSnapshot;
    const active=snapshot.active;
    const raw=Object.fromEntries(Object.keys(snapshot.settings).map(key=>[key,effectiveSetting(key)]));
    const hudPrompt=cascadeHudPrompts(raw);
    const keys=desktopHudKeys.map(key=>'codbod_hud_'+key);
    const qolKeys=['codbod_kill_marker','codbod_qol_posture','codbod_qol_equip','codbod_qol_weapon'];
    const qolDefaults=qolKeys.map(()=>'1');
    frame.title=hudCopy(['Редактор HUD','HUD editor']);
    frame.allowFullscreen=true;
    frame.style.cssText='display:block;width:100%;height:760px;border:0';
    let editor=snapshot.hudPresets?.editor;
    frame.hudBridge={
      presetCaption:translateLauncher(hudCopy(['Пресет HUD','HUD preset'])),
      editorError:message=>notice(message),
      presets:snapshot.hudPresets??legacyCascadeHudPresets(active),
      trackPresetWork:trackCascadeHudPresetWork,
      writePresets:async data=>{
        const next=data.editor??editor;
        await writeCascadeHudPresets(active,{...cleanCascadeHudPresets(data),editor:next});
        editor=next;
      },
      actionIcons:{undo:icon('undo'),save:icon('save'),reset:icon('reset')},
      attachActions:actions=>{this.actions=actions;},
      updateActions:state=>{
        this.actionState=state;
        if(this.isConnected)syncDesktopSettingsActions();
      },
      prompt:index=>hudPrompt(index),
      qol:qolKeys.map((key,index)=>(raw[key]??qolDefaults[index])==='1'),
      read:()=>keys.map((key,index)=>{
        const base=hudDefaults(index);
        return {
          x:base.x+Number(raw[key+'_x']??0),
          y:base.y+Number(raw[key+'_y']??0),
          size:Number(raw[key+'_scale']??base.size),
          visible:(raw[key]??(key==='codbod_hud_rail'?'0':'1'))==='1'
        };
      }),
      slotLines:raw.codbod_hud_slot_lines==='1',
      promptDefaults:{codbod_prompt_size:85,codbod_prompt_alpha:95,codbod_skip_size:85},
      promptValues:raw,
      save:async (items,slotLines,qol,style)=>{
        if(nativeSnapshot.active!==active)throw Error(hudCopy(['Активный профиль изменился','The active profile changed']));
        const patch={};
        for(const [key,fallback] of Object.entries(frame.hudBridge.promptDefaults)){
          if(Number(effectiveSetting(key)??fallback)!==style[key])patch[key]=String(style[key]);
        }
        for(const [index,key] of qolKeys.entries()){
          const value=qol[index]?'1':'0';
          if((effectiveSetting(key)??qolDefaults[index])!==value)patch[key]=value;
        }
        const outlines=slotLines?'1':'0';
        if((effectiveSetting('codbod_hud_slot_lines')??'0')!==outlines)patch.codbod_hud_slot_lines=outlines;
        for(const [index,key] of keys.entries()){
          const base=hudDefaults(index);
          const data=items[index];
          const next={
            [key]:data.visible?'1':'0',
            [key+'_x']:String(Number((data.x-base.x).toFixed(5))),
            [key+'_y']:String(Number((data.y-base.y).toFixed(5))),
            [key+'_scale']:String(data.size)
          };
          const defaults={[key]:key==='codbod_hud_rail'?'0':'1',[key+'_x']:'0',[key+'_y']:'0',[key+'_scale']:String(base.size)};
          // Persist the secondary draw explicitly when its legacy parent is edited.
          // The snapshot includes fallback values even for fields absent from disk.
          const parent=key==='codbod_hud_compass'?'codbod_hud_minimap':
            key==='codbod_hud_weapon_name'?'codbod_hud_ammo':
            key==='codbod_hud_stars'?'codbod_hud_status':null;
          const changed=(setting,value)=>Number(effectiveSetting(setting)??defaults[setting])!==Number(value);
          const detach=(parent&&['','_x','_y','_scale'].some(suffix=>Object.hasOwn(patch,parent+suffix)))||
            (key==='codbod_hud_stars'&&Object.entries(next).some(([setting,value])=>changed(setting,value)));
          for(const [setting,value] of Object.entries(next)){
            if(detach||changed(setting,value))patch[setting]=value;
          }
        }
        if(Object.keys(patch).length)commitRaw(patch);
        await flushSettings();
        if(nativeSnapshot.active===active)hydrateCascadeControls(nativeSnapshot,profile());
      },
      constrain:cascadeClampHud,
      setPreviewFallback:open=>{
        if(open){
          this.style.minHeight=frame.offsetHeight+'px';
          frame.setAttribute('popover','manual');
          frame.showPopover();
        }else{
          frame.hidePopover();
          frame.removeAttribute('popover');
          this.style.removeProperty('min-height');
        }
      },
      resize:height=>{frame.style.height=Math.ceil(height+2)+'px';}
    };
    frame.addEventListener('load',()=>{
      const doc=frame.contentDocument;
      if(!doc || !this.isConnected)return;
      try {
        localizeHudDocument(doc);
      } finally {
        frame.classList.add('hud-ready');
      }
    },{once:true});
    frame.src=homeLanguage==='en'?'on-demand/hud-en.html':'on-demand/hud-ru.html';
    this.append(frame);
  }
});
function desktopResetHud(all) {
  if (all) { profile().hud={};params().outlines=false; }
  else delete profile().hud[hudIndex];
  persist(); replaceHudEditor('[data-action="'+(all?'reset-hud':'reset-hud-item')+'"]');
}
function cascadeCaptureValue(value,session,controls) {
  if (!value) return true;
  const list=session.source==='kbm'?cascadeKeyboardActions:cascadePadActions;
  if(list[Number(session.row.dataset.vitaIndex)]==='overlay') {
    const input=cascadeInputRaw(value,session.source);
    if(input && !/^(?:mouse[1-5]|wheel|none|axis|rawaxis)/.test(input)) return true;
    notice(hudCopy(['Нажмите клавишу или кнопку геймпада','Press a key or a gamepad button']));
    return false;
  }
  if ((session.source==='kbm' && cascadeReservedKey(value)) || (session.source!=='kbm' && value==='Home')
      || cascadeInputRaw(value,session.source)==null) {
    notice(hudCopy(['Эта кнопка зарезервирована системой','This button is reserved by the system'])); return false;
  }
  const i=Number(session.row.dataset.vitaIndex);
  const gamepad=session.source!=='kbm';
  const actions=gamepad?cascadePadActions:cascadeKeyboardActions;
  const raw=cascadeInputRaw(value,session.source);
  let refresh=false;
  for(const [index,action] of actions.entries()) {
    if (!action || action==='overlay' || index===i || raw==='none') continue;
    const linked=cascadeContextBindings[session.source];
    if (linked[i]===index || linked[index]===i) continue;
    // The scope owns this shared press. Neither binding inherits the other.
    if (gamepad && ((action==='knife' && actions[i]==='breath') ||
                    (action==='breath' && actions[i]==='knife'))) continue;
    if(cascadeInputRaw(vitaEffectiveBinding(controls.binds,session.source,index),session.source)!==raw) continue;
    controls.binds[session.source+':'+index]='—';
    refresh=true;
  }
  if(refresh) queueMicrotask(()=>{if(currentPage()==='controls') render();});
  return true;
}

/* Canvas hit testing uses the smallest visible authored widget under the pointer. */
main.addEventListener('pointerdown',event=>{
  const scene=event.target.closest('.hud-scene[data-hud-context]');
  if (!scene || event.button!==0 || event.target.closest('[data-frame-divider],[data-hud-grab]')) return;
  const area=scene.getBoundingClientRect();
  if (event.clientX<area.left+area.width*hudUI.visibilitySplit/100) return;
  const candidates=[...scene.querySelectorAll('.hud-after [data-hud-mark]:not([hidden])')].map(mark=>{
    const rect=mark.getBoundingClientRect();
    return {i:Number(mark.dataset.hudMark),rect,size:rect.width*rect.height};
  }).filter(({rect})=>event.clientX>=rect.left && event.clientX<=rect.right &&
    event.clientY>=rect.top && event.clientY<=rect.bottom).sort((a,b)=>a.size-b.size);
  if (!candidates.length) return;
  event.preventDefault();
  selectHudItem(candidates[0].i,null);
  const target=main.querySelector('[data-hud-grab]');
  if (!target || target.hidden) return;
  target.focus({preventScroll:true});
  target.dispatchEvent(new PointerEvent('pointerdown',{bubbles:true,button:0,buttons:1,
    pointerId:event.pointerId,pointerType:event.pointerType,clientX:event.clientX,clientY:event.clientY}));
},true);
