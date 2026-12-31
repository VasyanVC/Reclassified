const choices = (key, values) => ({key,values});
const number = (key, multiplier=1, offset=0) => ({key,multiplier,offset});
const flag = key => ({key,flag:true});
const mappedSettings = {
  scale:choices('render_scale',['1','2','3','4']), aa:flag('post_aa'),
  filter:choices('anisotropy',['1','2','4','8','16']), sharp:number('sharpen',100),
  fullworld:flag('full_res_world'), shadows:choices('shadow_filter',['0','1','2']),
  stats:choices('osd',['0','1','2']), fullscreen:flag('fullscreen'),
  vsync:choices('vsync',['off','on']), pictureFit:choices('aspect',['fit','fill','stretch']),
  bright:number('codbod_display_brightness',1,100), contrast:number('codbod_display_contrast',1,100),
  gamma:number('codbod_display_gamma',100), fps:choices('codbod_frame_rate',['30','60']),
  fov:number('codbod_fov_degrees'), language:choices('game_language',['auto','russian','english']),
  input:choices('input_mode',['kbm','pad','auto']), menuCursor:flag('codbod_menu_cursor'),
  mouseLook:flag('mouse_look'), sensitivity:number('mouse_sens',100), invert:flag('mouse_invert'),
  raw:flag('raw_look'), shoulders:choices('shoulder_buttons',['triggers','bumpers']),
  touchSpeed:number('touch_cursor_speed'), gyro:flag('gyro'), gyroPose:choices('gyro_pose',['upright','flat']),
  gyroSpeed:number('gyro_sens'), deadzone:number('stick_deadzone',100), outlines:flag('codbod_hud_slot_lines'),
  kill:flag('codbod_kill_marker'), posture:flag('codbod_qol_posture'), equip:flag('codbod_qol_equip'), weapon:flag('codbod_qol_weapon'),
  volume:number('volume',100), latency:number('audio_sync_trim_ms'), online:flag('online'),
  ...Object.fromEntries(cheats.map(id => [id,flag(`codbod_cheat_${{
    bestTime:'best_time',rank:'account',resetProgress:'reset_progress',resetTrophies:'reset_trophies',
  }[id] ?? id}`)])),
};
fields.sensitivity[2] = [10,500,1];
fields.bright[2] = [50,150,1];
fields.contrast[2] = [65,135,1];
fields.gamma[2] = [65,160,1];
fields.latency[2] = [-100,100,1];
fields.language = ['Язык игры','Авто',['Авто','Русский','English']];

const keyboardBindings = [
  'bind_move_up','bind_move_down','bind_move_left','bind_move_right',
  'codbod_mouse_aim_button','codbod_mouse_fire_button','bind_triangle','bind_square','bind_circle',
  'bind_cross','bind_sprint','bind_l','bind_r',null,'bind_up','bind_left','bind_right','bind_down',
  'bind_select','bind_start',null,null,
];
const padBindings = [null,null,...[
  'l','r','triangle','square','circle','cross','up','left','right','down','select','start','l2','r2','l3','r3',
].map(key=>`padbind_${key}`)];
controlsSource.kbm[11][0]='Прицеливание с клавиатуры';
controlsSource.kbm[12][0]='Выстрел с клавиатуры';
controlsSource.kbm[13]=['Рукопашная','Касание'];
controlsSource.kbm[20][1]='Alt + ЛКМ';
controlsSource.kbm[21][1]='Alt + ПКМ';
controlsSource.pad.push(['Виртуальная кнопка L3','Нажатие левого стика'],['Центровка гироскопа','Нажатие правого стика']);

const padNames = {south:'A',east:'B',west:'X',north:'Y',back:'View',start:'Menu',leftstick:'Левый стик',rightstick:'Правый стик',
  leftshoulder:'LB',rightshoulder:'RB',dpup:'D-pad ↑',dpdown:'D-pad ↓',dpleft:'D-pad ←',dpright:'D-pad →',misc1:'Share',
  touchpad:'Сенсорная панель',lefttrigger:'LT',righttrigger:'RT',none:'—'};
const mouseNames = {left:'ЛКМ',right:'ПКМ',middle:'СКМ',x1:'Кнопка мыши 4',x2:'Кнопка мыши 5',none:'—'};
const padDefaults = ['lefttrigger','righttrigger','north','west','east','south','dpup','dpleft','dpright','dpdown',
  'back','start','leftshoulder','rightshoulder','leftstick','rightstick'];
const kbDefaults = ['W','S','A','D','right','left','E','F','C','Space','Left Shift','Q','R',null,'Up','Left','Right','Down','Tab','Return'];
let nativeSnapshot, pendingSettings = {}, flushTimer, shaderReady = false;

function normalizedSetting(id, raw) {
  const entry=mappedSettings[id];
  if (!entry || raw==null) return fields[id][1];
  if (entry.flag) return raw==='1';
  if (entry.values) {
    const index=entry.values.indexOf(raw);
    return id==='vsync' ? index===1 : fields[id][2][index] ?? fields[id][1];
  }
  const parsed = Number(raw)*entry.multiplier+entry.offset;
  const [lo,hi]=fields[id][2];
  return Number.isFinite(parsed) ? Math.min(hi,Math.max(lo,Number(parsed.toFixed(5)))) : fields[id][1];
}

function commitRaw(patch) {
  Object.assign(nativeSnapshot.settings,patch);
  Object.assign(pendingSettings,patch);
  clearTimeout(flushTimer);
  flushTimer=setTimeout(()=>flushSettings().catch(async error=>{
    notice(error.message);
    readNativeState(await nativeRequest('state'));
    render();
  }),160);
}

async function flushSettings() {
  clearTimeout(flushTimer);
  const patch=pendingSettings;
  pendingSettings={};
  if (Object.keys(patch).length) await nativeRequest('settings-write',Object.entries(patch).map(([key,value])=>`${key}=${value}`).join('\n'));
}

function persistSetting(id) {
  const entry=mappedSettings[id];
  if (!entry) return;
  const value=params()[id];
  let raw;
  if (entry.flag) raw=value?'1':'0';
  else if (entry.values) raw=entry.values[id==='vsync' ? Number(value) : fields[id][2].indexOf(value)];
  else raw=String(Number(((value-entry.offset)/entry.multiplier).toFixed(5)));
  if (raw!==undefined) commitRaw({[entry.key]:raw});
}

function axisPosition(center, width, extent, scale, request) {
  const radius=width*scale/2;
  let min=Math.min(radius,extent-radius), max=Math.max(radius,extent-radius);
  if (width===extent) { min=Math.min(min,center-extent*.25); max=Math.max(max,center+extent*.25); }
  return Math.min(max,Math.max(min,request));
}

function hudCoordinates(item,data) {
  const [left,right,top,bottom]=item.bounds;
  const x=(left+right)/2, y=(top+bottom)/2;
  const scale=data.size/100;
  const px=axisPosition(x,right-left,960,scale,data.x*9.6);
  const py=axisPosition(y,bottom-top,544,scale,data.y*5.44);
  return {x:px/9.6,y:py/5.44,dx:(px-x)/9.6,dy:(py-y)/5.44};
}

function nativeHud(index) {
  const item=nativeSnapshot.hud[index], raw=nativeSnapshot.settings;
  const [left,right,top,bottom]=item.bounds;
  const data={x:(left+right)/19.2+Number(raw[item.key+'_x']||0),y:(top+bottom)/10.88+Number(raw[item.key+'_y']||0),
    size:Math.max(50,Math.min(150,Number(raw[item.key+'_scale'])||100)),visible:raw[item.key]==='1'};
  return {...data,...hudCoordinates(item,data)};
}

function persistHud(index=hudIndex) {
  const item=nativeSnapshot.hud[index], data=hudState(index);
  const at=hudCoordinates(item,data);
  Object.assign(data,{x:at.x,y:at.y});
  commitRaw({[item.key]:data.visible?'1':'0',[item.key+'_scale']:data.size,
    [item.key+'_x']:at.dx.toFixed(4),[item.key+'_y']:at.dy.toFixed(4)});
}

function resetHud(all) {
  const raw={};
  for (const [index,item] of nativeSnapshot.hud.entries()) if (all || index===hudIndex) {
    raw[item.key]=index===7?'0':'1';
    raw[item.key+'_x']=raw[item.key+'_y']='0';
    raw[item.key+'_scale']='100';
    delete profile().hud[index];
  }
  if (all) { raw.codbod_hud_slot_lines='0'; params().outlines=false; }
  commitRaw(raw);
  render();
}

function bindingValue(source,index) {
  const key=(source==='kbm'?keyboardBindings:padBindings)[index];
  if (!key) return controlsSource[source][index][1];
  const raw=nativeSnapshot.settings[key];
  return (key.startsWith('padbind_') ? padNames[raw] : key.startsWith('codbod_mouse_') ? mouseNames[raw] : raw==='none' ? '—' : raw)
    ?? controlsSource[source][index][1];
}

function bindButtonFor(index) {
  const label=`<kbd>${escapeHtml(bindingValue(bindSource,index))}</kbd>`;
  return (bindSource==='kbm'?keyboardBindings:padBindings)[index] ? button(label,'bind:'+index) : label;
}

function captureKey(event) {
  const sides={Shift:'Shift',Control:'Ctrl',Alt:'Alt',Meta:'GUI'};
  if (sides[event.key]) return `${event.code.endsWith('Right')?'Right':'Left'} ${sides[event.key]}`;
  if (event.code.startsWith('Key') || event.code.startsWith('Digit')) return event.code.at(-1);
  const specials={Space:'Space',Enter:'Return',ArrowUp:'Up',ArrowDown:'Down',ArrowLeft:'Left',ArrowRight:'Right',Escape:'Escape'};
  return specials[event.code] ?? event.key;
}

function bindNative(index) {
  const source=bindSource, list=source==='kbm'?keyboardBindings:padBindings, key=list[index];
  if (!key) return;
  const options=key.startsWith('padbind_')?padNames:key.startsWith('codbod_mouse_')?mouseNames:null;
  const data=nativeSnapshot.settings;
  const field=options ? select(binds[index][0],Object.entries(options),data[key],'id="key-name"') :
    `<input id="key-name" class="dialog-input" value="${escapeHtml(data[key])}" aria-label="${escapeHtml(binds[index][0])}" maxlength="28" autofocus>`;
  modal('Назначение кнопки',`<label>${escapeHtml(binds[index][0])}${field}</label>`,'Назначить',async ()=>{
    const value=byId('key-name').value.trim(), patch={[key]:value};
    if (!value) return;
    const comparable=options===mouseNames?Object.keys(data).filter(name=>name.startsWith('codbod_mouse_')):
      list.filter(name=>name?.startsWith(options?'padbind_':'bind_'));
    const occupied=comparable.find(name=>name!==key && data[name]?.toLowerCase()===value.toLowerCase());
    if (occupied && value!=='none') patch[occupied]=options===mouseNames ? data[key] : 'none';
    commitRaw(patch);
    try { await flushSettings(); render(); }
    catch(error) { notice(error.message); readNativeState(await nativeRequest('state')); render(); }
  });
  if (!options) byId('key-name').addEventListener('keydown',event=>{
    if (event.key==='Escape' || event.key==='Tab' || event.key==='Enter') return;
    event.preventDefault();
    byId('key-name').value=captureKey(event);
  });
}

function resetBindings() {
  const raw={};
  if (bindSource==='kbm') keyboardBindings.forEach((key,i)=>{ if (key) raw[key]=kbDefaults[i]; });
  else {
    const values=[...padDefaults];
    if (params().shoulders==='Бамперы') [values[0],values[1],values[12],values[13]]=[values[12],values[13],values[0],values[1]];
    padBindings.slice(2).forEach((key,i)=>{raw[key]=values[i];});
  }
  commitRaw(raw);
  render();
}

async function changeNativePreset(kind,save) {
  const id=kind==='hud'?'preset':'grade';
  const selected=params()[id], slot=fields[id][2].indexOf(selected);
  if (save && slot<(kind==='hud'?2:1)) { notice('Выберите один из пяти пользовательских слотов'); return; }
  await nativeAction(save?'preset-save':'preset-apply',`${kind}:${slot}`,save?'Пресет записан':'Пресет применён');
  params()[id]=selected;
  render();
}

let vitaStatus='', sessionLog='';
async function utilityRequest(action,value) {
  try { await flushSettings(); return await nativeRequest(action,value); }
  catch(error) { notice(error.message); return null; }
}

async function vitaAction(verb) {
  const result=await utilityRequest('vita-'+verb);
  if (result==null) return;
  if (verb==='status') {
    vitaStatus=result.includes('Not paired') ? 'Консоль не подключена' :
      result.split('\n').some(line=>line.startsWith('connected;')) ? 'Консоль подключена' : 'Консоль привязана';
    render();
    return;
  }
  if (verb==='check') {
    modal('Синхронизация консоли',`<pre class="session-log">${escapeHtml(result.trim())}</pre>`,'Закрыть');
    return;
  }
  if (verb==='find') {
    const firstIp=result.trim().split(/\s+/)[0];
    modal('Подключить консоль',`<label>IP-адрес <input id="vita-ip" class="dialog-input" value="${escapeHtml(firstIp)}"></label>
      <label>Код с экрана консоли <input id="vita-code" class="dialog-input" inputmode="numeric" maxlength="6"></label>`, 'Подключить', async()=>{
      const paired=await utilityRequest('vita-pair',`${byId('vita-ip').value.trim()}|${byId('vita-code').value.trim()}`);
      if (paired!==null) await vitaAction('status');
    });
    return;
  }
  notice(verb==='unpair'?'Консоль отвязана':'Сохранения синхронизированы');
  await vitaAction('status');
}
