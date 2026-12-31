const soundPreviewChannels=['effectsVolume','voiceVolume','musicVolume'];
let soundPreview=null;

function soundSettingsPage() {
  return outputControl('audio')+group('',soundSettings.map(id=>{
    if (id==='latency') return setting(id,settingHint(id),homeText(id));
    const [,initial,range,suffix]=fields[id];
    const label=homeText(id);
    const listen=hudCopy(['Прослушать образец','Listen to sample'])+' · '+label;
    const icon='<svg viewBox="0 0 20 20" fill="none" stroke="currentColor" stroke-width="1.5" aria-hidden="true"><path d="m8.5 4-4 3H2v6h2.5l4 3z"/><path d="M12 7a4 4 0 0 1 0 6m2-8a7 7 0 0 1 0 10" stroke-linecap="round"/></svg>';
    return row(label,'<div class="sound-preview-control">'+
      slider(id,label,profile().settings[id]??initial,range,suffix)+
      '<button class="glass-icon sound-preview-button" type="button" data-sound-preview="'+id+'" aria-pressed="false" aria-label="'+
      escapeHtml(listen)+'" title="'+escapeHtml(listen)+'">'+icon+'</button></div>',settingHint(id));
  }));
}

function stopSoundPreview() {
  const preview=soundPreview;
  if (!preview) return;
  soundPreview=null;
  if(preview.token)nativeRequest('output-stop').catch(()=>{});
  else for (const audio of preview.tracks.values()) audio.pause();
  main.querySelector('[data-sound-preview="'+preview.id+'"]')?.setAttribute('aria-pressed','false');
}

function playSoundPreview(id,toggle=false) {
  if (!main.querySelector('[data-sound-preview="'+id+'"]') || currentPage()!=='sound') return;
  if (soundPreview?.id===id && toggle) {
    stopSoundPreview();
    return;
  }
  if (soundPreview?.id!==id) {
    stopSoundPreview();
    const channels=id==='volume'?soundPreviewChannels:[id];
    const endpoint=outputInventory?.audio?.find(d=>d.id===effectiveSetting('launcher_audio_output'));
    if(endpoint){
      const preview=soundPreview={id,channels,token:++sampleToken};
      const levels=previewLevels(preview);
      const tracks=channels.map((channel,i)=>({
        clip:channel==='voiceVolume'?'voice-'+(homeLanguage==='en'?'en':'ru'):channel,level:levels[i]
      }));
      main.querySelector('[data-sound-preview="'+id+'"]').setAttribute('aria-pressed','true');
      nativeRequest('output-preview',JSON.stringify({name:endpoint.name,tracks,token:preview.token})).catch(error=>previewError(preview,error));
      return;
    }
    const tracks=new Map(channels.map(channel=>{
      const clip=channel==='voiceVolume'?'voice-'+(homeLanguage==='en'?'en':'ru'):channel;
      return [channel,new Audio(desktopSoundPreviews[clip])];
    }));
    const preview={id,tracks};
    soundPreview=preview;
    for (const audio of tracks.values()) {
      audio.addEventListener('ended',()=>{
        if (soundPreview===preview && [...tracks.values()].every(track=>track.ended)) stopSoundPreview();
      },{once:true});
    }
    main.querySelector('[data-sound-preview="'+id+'"]').setAttribute('aria-pressed','true');
    updateSoundPreviewVolume();
    for (const audio of tracks.values())
      audio.play().catch(()=>{if (soundPreview===preview) stopSoundPreview();});
  } else {
    updateSoundPreviewVolume();
  }
}

function updateSoundPreviewVolume() {
  const preview=soundPreview;
  if(preview?.token){
    if(!preview.frame)preview.frame=requestAnimationFrame(()=>{
      preview.frame=0;
      if(preview===soundPreview)nativeRequest('output-levels',JSON.stringify(previewLevels(preview))).catch(error=>previewError(preview,error));
    });
    return;
  }
  const level=id=>Number(main.querySelector('[data-setting="'+id+'"]').value)/100;
  for (const [channel,audio] of soundPreview.tracks)
    audio.volume=level('volume')*level(channel)/soundPreview.tracks.size;
}

main.addEventListener('input',({target})=>{
  if (target.matches('input[type=range]') && soundSettings.includes(target.dataset.setting) && target.dataset.setting!=='latency')
    playSoundPreview(target.dataset.setting);
});
main.addEventListener('pointerdown',event=>{
  const id=event.target.dataset?.setting;
  if (event.button===0 && event.target.matches('input[type=range]') && soundSettings.includes(id) && id!=='latency')
    playSoundPreview(id);
});
main.addEventListener('click',event=>{
  const button=event.target.closest('[data-sound-preview]');
  if (button) playSoundPreview(button.dataset.soundPreview,true);
});
document.addEventListener('visibilitychange',()=>{
  if (document.hidden) stopSoundPreview();
});

function outputKey(kind) {
  return {audio:'launcher_audio_output',graphics:'launcher_renderer',display:'launcher_display_output'}[kind];
}
let outputInventory, outputRequests={}, sampleToken=0;
const outputChanges={audio:0,display:0,graphics:0},outputSeen={};
function displayOutputDevice(){
  const saved=nativeSnapshot?.settings&&effectiveSetting(outputKey('display'));
  const item=saved&&outputInventory?.display?.find(d=>d.id===saved);
  return item?{width:item.width,height:item.height,refreshHz:item.hz}:window.launcherDisplayDevice;
}
function displayOutputName(item,list){
  const index=list.indexOf(item)+1;
  const raw=item.name?.trim()||'';
  const generic=!raw||/^(?:\\\\\.\\DISPLAY\d+|Generic (?:Non-)?PnP Monitor|Универсальный монитор PnP)$/i.test(raw);
  const monitor=translateLauncher(hudCopy(['Монитор','Monitor']));
  const name=generic?monitor+' '+index:list.some(d=>d!==item&&d.name===item.name)?raw+' ('+index+')':raw;
  const size=item.width>0&&item.height>0?item.width+'×'+item.height:'';
  const rate=Number.isFinite(item.hz)&&item.hz>1?item.hz.toLocaleString(launcherLocale,{maximumFractionDigits:2})+hudCopy([' Гц',' Hz']):'';
  const ratio=size?displayDeviceValues(item).ratio.split(' (≈')[0]:'';
  const details=[ratio,size,rate].filter(Boolean).join(' / ');
  return details?name+' ('+details+')':name;
}
function outputControl(kind) {
  queueMicrotask(()=>refreshOutputs(main.querySelector('.output-card[data-output="'+kind+'"]')));
  const title=kind==='display'?hudCopy(['Монитор','Monitor']):
    kind==='audio'?hudCopy(['Устройство вывода','Audio output']):hudCopy(['Устройство рендеринга','Rendering device']);
  const refresh=hudCopy(['Обновить список','Refresh devices']);
  return '<div class="output-card" data-output="'+kind+'"><span class="output-title" id="output-title-'+kind+'">'+icon(kind==='audio'?'sound':'display')+title+'</span>'+
    '<div class="output-picker"><button type="button" class="output-trigger" disabled aria-expanded="false" aria-labelledby="output-title-'+kind+' output-value-'+kind+'" aria-controls="output-list-'+kind+'"><span id="output-value-'+kind+'">'+hudCopy(['Авто','Auto'])+'</span>'+icon('down')+'</button>'+
    '<div class="output-list" id="output-list-'+kind+'" role="group" aria-labelledby="output-title-'+kind+'" hidden></div></div>'+
    '<button type="button" data-output-refresh title="'+refresh+'" aria-label="'+refresh+'">'+icon('sync')+'</button>'+
    '<small hidden></small></div>';
}
function outputVendor(name) {
  if(/nvidia|geforce|quadro|\b[gr]tx\b/i.test(name))return 'nvidia';
  if(/amd|radeon/i.test(name))return 'amd';
  if(/intel|iris\s+xe/i.test(name))return 'intel';
  return '';
}
function audioDeviceKind({name='',formFactor}){
  if(/dualsense|dualshock|gamepad|геймпад|wireless controller|беспроводной контроллер|xbox.*controller/i.test(name))return 'game';
  if(formFactor===5||/гарнитур|headset/i.test(name))return 'headset';
  if(formFactor===3||/науш|headphones?|earphones?|earbuds?|airpods|buds\b/i.test(name))return 'phones';
  if(/телевизор|smart\s*tv|bravia|(?:^|[^a-zа-яё])(?:tv|тв)(?![a-zа-яё])/i.test(name))return 'tv';
  if(/саундбар|sound\s*bar/i.test(name))return 'bar';
  if(formFactor===9||/hdmi|display\s*port|монитор|monitor|display audio|(?:nvidia|amd) high definition audio/i.test(name))return 'display';
  if(formFactor===2||formFactor===8||/s\/?pdif|line out|линейный выход/i.test(name))return 'jack';
  return 'sound';
}
const audioPaths={
  phones:'M3 15v-3a9 9 0 0 1 18 0v3M3 14h4v7H5a2 2 0 0 1-2-2zm18 0h-4v7h2a2 2 0 0 0 2-2z',
  headset:'M3 15v-4a9 9 0 0 1 18 0v5q0 5-6 5h-3M3 12h4v6H5a2 2 0 0 1-2-2zm18 0h-4v6h3',
  tv:'M4 4h16q2 0 2 2v10q0 2-2 2H4q-2 0-2-2V6q0-2 2-2ZM7 18l-2 3m12-3 2 3',
  bar:'M4 8h16q2 0 2 2v4q0 2-2 2H4q-2 0-2-2v-4q0-2 2-2ZM6 12h.2M18 12h.2M10 12h4',
  jack:'M10 10V3a2 2 0 0 1 4 0v7m-4-4h4M8 10h8v6l-2 2h-4l-2-2ZM12 18v4'
};
function outputSymbol(item,audio){
  if(!audio&&!item.id)return icon('bolt');
  const kind=audio?audioDeviceKind(item):null;
  if(audio&&!audioPaths[kind])return icon(kind);
  const path=audio?'<path d="'+audioPaths[kind]+'"/>':
    item.id==='discrete'?'<rect x="3" y="5" width="18" height="13" rx="2"/><circle cx="10" cy="11.5" r="3.5"/><path d="M17 10h1m-1 3h1M7 18v2h9v-2"/>':
    '<rect x="5" y="5" width="14" height="14" rx="2"/><path d="M9 2v3m6-3v3M9 19v3m6-3v3M2 9h3m-3 6h3m14-6h3m-3 6h3"/>'+(item.id==='cpu'?'<rect x="9" y="9" width="6" height="6"/>':'<path d="m8 15 3-4 2 2 3-4"/>');
  return '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true">'+path+'</svg>';
}
function populateOutputs(card) {
  const kind=card.dataset.output, audio=kind==='audio', display=kind==='display', saved=effectiveSetting(outputKey(kind))||'';
  const trigger=card.querySelector('.output-trigger'), panel=card.querySelector('.output-list');
  const data=outputInventory, list=data[kind]??[];
  const auto={id:'',name:display||audio?hudCopy(['Авто (По умолчанию)','Auto (Default)']):
    hudCopy(['Авто (Лучшая производительность)','Auto (best performance)'])};
  const items=[auto,...list], selected=items.find(item=>item.id===saved);
  const host=display&&list.find(d=>d.id===data.defaultDisplayId);
  const defaultName=display?(host?displayOutputName(host,list):data.defaultDisplay):audio?data.defaultAudio:'';
  const title=item=>{
    if(!item.id)return translateLauncher(item.name);
    if(display)return displayOutputName(item,list);
    if(audio)return item.name;
    const type={cpu:'CPU',integrated:hudCopy(['встроенная','integrated']),discrete:hudCopy(['дискретная','discrete'])}[item.id];
    const label=translateLauncher(type);
    return item.name+' ('+label[0].toLocaleUpperCase(launcherLocale)+label.slice(1)+')';
  };
  const symbol=item=>display?icon('display'):outputSymbol(audio&&!item.id?
    {name:data.defaultAudio||'',formFactor:data.defaultFormFactor}:item,audio);
  function face(element,item){
    element.dataset.vendor=kind!=='graphics'||!item.id||item.id==='cpu'?'':outputVendor(item.name);
    element.setAttribute('data-output-name','');
    element.title=title(item)+(!item.id&&defaultName?' · '+defaultName:'');
    element.innerHTML=symbol(item)+'<span>'+escapeHtml(title(item))+'</span>';
  }
  const current=selected||auto;
  face(trigger,current);
  if(audio)card.querySelector('.output-title svg').outerHTML=symbol(current);
  if(display)updateDisplayDevice(host?{width:host.width,height:host.height,refreshHz:host.hz}:window.launcherDisplayDevice);
  trigger.querySelector('span').id='output-value-'+kind;
  trigger.insertAdjacentHTML('beforeend',icon('down'));
  trigger.disabled=false;
  card.dataset.vendor=trigger.dataset.vendor;
  const previous=panel.contains(document.activeElement)?document.activeElement.dataset.outputId:undefined;
  panel.replaceChildren(...items.map(item=>{
    const button=document.createElement('button');
    button.type='button';
    button.dataset.outputId=item.id;
    face(button,item);
    button.setAttribute('aria-pressed',String(item===current));
    if(item===current)button.insertAdjacentHTML('beforeend',icon('check'));
    return button;
  }));
  if(previous!==undefined)([...panel.children].find(b=>b.dataset.outputId===previous)||trigger).focus({preventScroll:true});
  const note=card.querySelector('small');
  note.textContent=!selected?hudCopy(['Устройство недоступно. Включён автоматический выбор.','Device unavailable. Using Auto.']):
    audio&&!saved&&!data.defaultAudio?hudCopy(['Нет активных устройств','No active devices']):
    !audio&&saved==='cpu'?hudCopy(['Программный Vulkan. Скорость может заметно снизиться.','Software Vulkan. Performance may drop significantly.']):
    '';
  note.hidden=!note.textContent;
}
function toggleOutputList(card,open,focus=false){
  const button=card.querySelector('.output-trigger'), list=card.querySelector('.output-list');
  button.setAttribute('aria-expanded',String(open));
  list.hidden=!open;
  if(focus)(open?list.querySelector('[aria-pressed=true]'):button)?.focus({preventScroll:true});
}
async function refreshOutputs(card, force=false) {
  if(!card)return false;
  const kind=card.dataset.output;
  if(!force && outputInventory?.[kind] && outputSeen[kind]===outputChanges[kind]){ populateOutputs(card); return true; }
  if(outputInventory?.[kind])populateOutputs(card);
  // The host queues requests in order. Never reuse an audio-only response
  // for a monitor or renderer card while navigating between pages. Cache each
  // kind for the session; device watchers and the refresh button force a load.
  card.setAttribute('aria-busy','true');
  try {
    do {
      const request=outputRequests[kind]??={revision:outputChanges[kind],promise:nativeRequest('output-list',kind==='graphics'?'':kind)};
      let result;
      try { result=await request.promise; }
      finally { if(outputRequests[kind]===request)delete outputRequests[kind]; }
      if(request.revision!==outputChanges[kind])continue;
      outputInventory={...outputInventory,...result};
      outputSeen[kind]=request.revision;
      if(card.isConnected)populateOutputs(card);
      return true;
    } while(card.isConnected && !document.hidden);
    return false;
  } catch(error) { if(card.isConnected)notice(error.message);return false; }
  finally {card.removeAttribute('aria-busy');}
}
main.addEventListener('click',event=>{
  const button=event.target.closest('.output-card button');
  if(!button)return;
  const card=button.closest('.output-card'),kind=card.dataset.output;
  if(button.matches('.output-trigger')){
    toggleOutputList(card,button.getAttribute('aria-expanded')!=='true',event.detail===0);
    return;
  }
  stopSoundPreview();
  toggleOutputList(card,false,button.hasAttribute('data-output-id'));
  if(button.hasAttribute('data-output-refresh')){refreshOutputs(card,true);return;}
  if(button.hasAttribute('data-output-id')&&button.dataset.outputId!==effectiveSetting(outputKey(kind))){
    commitRaw({[outputKey(kind)]:button.dataset.outputId});
    populateOutputs(card);
  }
});
function dismissOutputList(event){
  const card=main.querySelector('.output-card:has(.output-trigger[aria-expanded=true])');
  if(card&&!card.contains(event.target))toggleOutputList(card,false);
}
document.addEventListener('pointerdown',dismissOutputList,true);
document.addEventListener('focusin',dismissOutputList,true);
document.addEventListener('keydown',event=>{
  const card=event.target.closest?.('.output-card');
  if(!card)return;
  const list=card.querySelector('.output-list');
  if(event.key==='Escape'&&!list.hidden)toggleOutputList(card,false,true);
  else if(['ArrowDown','ArrowUp'].includes(event.key)&&event.target.closest('.output-picker')){
    if(list.hidden)toggleOutputList(card,true,true);
    else{
      const buttons=[...list.children],pos=buttons.indexOf(event.target);
      buttons[(pos+(event.key==='ArrowDown'?1:-1)+buttons.length)%buttons.length]?.focus();
    }
  }else return;
  event.preventDefault();event.stopPropagation();
},true);
// A change of Windows default output or a window moving to a different
// monitor can occur without a device being added or removed.
let outputRefreshTimer;
function outputChanged(kind){
  // Notifications can arrive while a different page is open or a query
  // is pending. Re-enumerate only the affected card on its next visit.
  if(kind)outputChanges[kind]++;
  else {outputChanges.audio++;outputChanges.display++;}
  const card=main.querySelector('.output-card');
  if(document.hidden||!card||card.dataset.output==='graphics'||(kind&&kind!==card.dataset.output))return;
  clearTimeout(outputRefreshTimer);
  outputRefreshTimer=setTimeout(()=>{
    if(!document.hidden&&card.isConnected)refreshOutputs(card);
  },180);
}
navigator.mediaDevices?.addEventListener('devicechange',()=>outputChanged('audio'));
window.chrome.webview.addEventListener('message',({data})=>{
  if(data.playbackChanged)outputChanged('audio');
  if(data.displaysChanged)outputChanged('display');
});
document.addEventListener('visibilitychange',()=>outputChanged());
window.addEventListener('focus',()=>outputChanged());
function previewLevels(preview) {
  const level=id=>Number(main.querySelector('[data-setting="'+id+'"]').value)/100;
  return preview.channels.map(channel=>level('volume')*level(channel)/preview.channels.length);
}
function previewError(preview,error){
  if(soundPreview===preview){stopSoundPreview();notice(error.message);}
}
