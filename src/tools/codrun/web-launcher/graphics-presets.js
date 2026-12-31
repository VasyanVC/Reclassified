// Preset identity is derived from the actual settings. Archives, undo and
// manual edits can never leave a stale preset name attached to a profile.
Object.assign(fields,{
  shadowAtlas:['Карта теней','1',['1','2','3']],
  shadowEdge:['Края теней','1',['0','1','2']],
  worldGrid:['Сцена и освещение','1',['1','2','4','5']],
  shadowMask:['Маска теней','1',['0','1']],
  textureLod:['Дальность детализации текстур','1',['1','1.5','2','3','4']],
  modelLod:['Дальность детализации моделей','5',['1','2','3','4','5']],
  fsrMode:['AMD FSR','0',['0','1','2','3','4']],
  fsrVersion:['Версия FSR','3.1.6',['3.1.6','2.3.4']],
  specular:['Блики','1',['0','0.25','0.5','0.75','1']],
  lampHalo:['Ореолы','1',['0','0.25','0.5','0.75','1']],
  lightBloom:['Свечение','0',['0','0.25','0.5','0.75','1']],
});

// FSR is an independent reconstruction choice. Preserve it across presets.
const graphicsPresets=[
  {id:'minimum',scale:'1×',filter:'Выкл.',antiAlias:'Выкл.',shadowAtlas:'1',shadowEdge:'0',shadowMask:'0',worldGrid:'1',textureLod:'1',modelLod:'1',sharp:0},
  {id:'low',scale:'1×',filter:'4×',antiAlias:'SMAA 1',shadowAtlas:'1',shadowEdge:'1',shadowMask:'0',worldGrid:'1',textureLod:'1.5',modelLod:'2',sharp:15},
  {id:'medium',scale:'2×',filter:'8×',antiAlias:'SMAA 2',shadowAtlas:'2',shadowEdge:'1',shadowMask:'0',worldGrid:'2',textureLod:'2',modelLod:'3',sharp:25},
  {id:'high',scale:'3×',filter:'16×',antiAlias:'SMAA 3',shadowAtlas:'3',shadowEdge:'2',shadowMask:'1',worldGrid:'4',textureLod:'3',modelLod:'4',sharp:35},
  {id:'maximum',scale:'4×',filter:'16×',antiAlias:'SMAA 4',shadowAtlas:'3',shadowEdge:'2',shadowMask:'1',worldGrid:'5',textureLod:'4',modelLod:'5',sharp:35},
];

function graphicsPresetValues({id,...settings}) {
  if(nativeSnapshot?.installation?.version==='1.00') {
    delete settings.textureLod;
    delete settings.modelLod;
  }
  return {...settings,specular:'1',lampHalo:'1',lightBloom:'0'};
}

// Keep saved IDs stable. Use the same nearest-even ratios as codbod_fsr_grid.h.
// The 1024-column allocation is not the active 720-column image.
function graphicsMetrics(values=params()) {
  const grid=Number(values.worldGrid),mode=Number(values.fsrMode);
  const divisor=[10,10,15,20,17][mode]||10;
  const axis=n=>2*Math.floor((5*n*grid+Math.floor(divisor/2))/divisor);
  const width=axis(720),height=axis(408);
  const input=width+'×'+height,output=720*grid+'×'+408*grid;
  const reduction=Math.round(100*(1-width*height/(720*408*grid*grid)));
  return {input,output,width,height,reduction,atlas:1024*Number(values.shadowAtlas),
    scene:input+(mode && input!==output?' → '+output:''),lod:values.textureLod+'×'};
}

// Only bloom has legacy intermediate values outside the visible stops.
const compactLevels={lightBloom:['0','0.5','1']};
const shadowBundles=['h1e0m0','h1e1m0','h2e1m0','h3e2m1'];
function shadowCode(p=params()) {
  return 'h'+p.shadowAtlas+'e'+p.shadowEdge+'m'+p.shadowMask;
}
function shadowLabel(code,brief=false) {
  const size=String(1024*code[1]);
  if(brief) return size+'²';
  const level=shadowBundles.indexOf(code);
  const title=level>=0?homeText(['gfx_minimum','gfx_low','gfx_medium','gfx_maximum'][level]):
    homeText(['edgeOriginal','edgeSoft','edgeSofter'][code[3]]);
  return title+' ('+size+'×'+size+')';
}
function shadowSettings(code) {
  return {shadowAtlas:code[1],shadowEdge:code[3],shadowMask:code[5]};
}
// UI order is independent of the persisted IDs.
function fsrChoices() { return [0,1,3,4,2]; }
function graphicsFocus(id) {
  if(['gfxShadows','shadowAtlas','shadowEdge','shadowMask'].includes(id)) return main.querySelector('[data-graphics-menu="gfxShadows"]');
  if(['specular','lampHalo'].includes(id)) return main.querySelector('[data-effect-switch="'+id+'"]');
  return null;
}
async function focusGraphicsControl(control,fromGuide=false) {
  const section=control.closest('details[data-settings-fold]');
  const before=document.activeElement;
  if(section && !section.open) {
    revealSetting(control);
    // Closed details keep their contents inert until the visibility transition starts.
    // Wait for this section only and leave focus alone if the player moved on.
    const deadline=performance.now()+500;
    while(control.checkVisibility?.()===false && performance.now()<deadline) {
      await new Promise(resolve=>requestAnimationFrame(resolve));
      if(!section.open || !control.isConnected || document.activeElement!==before) return;
    }
  }
  if(!control.isConnected) return;
  control.focus({preventScroll:true});
  control.scrollIntoView({block:'center',behavior:fromGuide&&!reduceMotion.matches?'smooth':'instant'});
}
function sharpnessTitle() {
  return 'AMD FidelityFX CAS ('+translateLauncher(homeText('sharp'))+')';
}
function graphicsTitle(key) {
  if(key==='sharp')return sharpnessTitle();
  return homeText(key==='quality'?'gfxQuality':key==='fsrMode'?'gfxMode':key);
}
function pickerText(key,v,labels) {
  const off=homeText('graphicsOff');
  switch(key) {
    case 'stats':return labels[v]?homeText(labels[v]):v;
    case 'gfxShadows':return shadowLabel(v);
    case 'scale':return galleryLabel(key,parseInt(v));
    case 'worldGrid':return galleryLabel(key,Number(v));
    case 'filter':return galleryLabel(key,parseInt(v)||1);
    case 'antiAlias':return galleryLabel(key,parseInt(v.slice(5))||0);
    case 'textureLod':case 'modelLod':case 'fsrMode':return galleryLabel(key,+v);
    case 'lightBloom':return galleryLabel(key,Math.round(Number(v)*100));
    default:return v;
  }
}
function graphicsPicker(id,labels={}) {
  const p=params(),shadow=id==='gfxShadows';
  const title=graphicsTitle(id);
  const repair=id==='fsrVersion' && p[id]==='';
  const current=id==='fsrMode' && !+p.fsrMode?'1':shadow?shadowCode(p):(repair||fields[id][2].includes(p[id]))?p[id]:fields[id][1];
  let options=shadow?shadowBundles:compactLevels[id]??fields[id][2];
  if(id==='stats' && options.length===6) options=[0,1,5,4,2,3].map(i=>options[i]);
  if(id==='fsrMode') options=fsrChoices().slice(1).map(String);
  const name=escapeHtml(repair?'—':pickerText(id,current,labels));
  const panelId='graphics-options-'+id;
  const attr=shadow?'data-shadow-choice':'data-setting="'+id+'"';
  // Show the exact saved value (e.g. legacy 25% bloom) as the current
  // selection until the user actually chooses a different level.
  const pinned=repair||options.includes(current)?'':'<button type="button" class="grade-choice" data-graphics-option '+
    'data-current-only aria-pressed="true" aria-label="'+name+'"><span>'+name+'</span>'+icon('check')+'</button>';
  const buttons=pinned+options.map(value=>{
    const label=escapeHtml(pickerText(id,value,labels));
    return '<button class="grade-choice" type="button" data-graphics-option '+attr+' data-value="'+value+'"'
      +' aria-pressed="'+(value===current)+'" aria-label="'+label+'" title="'+label+'">'
      +'<span>'+label+'</span>'+icon('check')+'</button>';
  }).join('');
  return '<div class="grade-bar graphics-picker-bar"><div class="grade-picker graphics-picker" data-open="false">'
    +'<button class="grade-trigger" type="button" data-graphics-menu="'+id+'" aria-controls="'+panelId+'" aria-expanded="false"'
    +' aria-label="'+escapeHtml(title)+' · '+name+'" title="'+name+'"><span>'+name+'</span>'+icon('down')+'</button>'
    +'<div class="grade-panel" id="'+panelId+'" aria-hidden="true" inert><div class="grade-fold"><div class="grade-content">'
    +'<div class="grade-options" role="group" aria-label="'+escapeHtml(title)+'">'+buttons+'</div></div></div></div></div></div>';
}
function graphicsCompareButton(key) {
  if(!graphicsGallery.length) return '';
  const label=escapeHtml(translateLauncher(homeText('compareGfx'))+' · '+translateLauncher(graphicsTitle(key)));
  return '<button type="button" class="quality-compare" data-example="'+key+'" aria-expanded="false" aria-label="'+label+'" title="'+label+'">'+
    icon(key==='quality'?'previewBelow':'previewShare')+'</button>';
}
function graphicsOption(key,help='',control=graphicsPicker(key)) {
  return row('<span class="quality-title">'+graphicsTitle(key)+'</span>',control+graphicsCompareButton(key),help,'quality-option quality-'+key);
}
function fsrControls() {
  const p=params();
  const field=id=>'<div class="fsr-field"><span>'+graphicsTitle(id)+'</span>'+graphicsPicker(id)+'</div>';
  return row('<span class="quality-title">AMD FSR</span>',
    switchButton('fsrMode','AMD FSR',!!+p.fsrMode,'fsr-switch'),
    '<span data-fsr-version-help>'+(p.fsrVersion===''?homeText('fsrRepair'):'')+'</span>',
    'quality-option fsr-row')+
    '<div class="fsr-options">'+field('fsrVersion')+field('fsrMode')+'</div>';
}
function graphicsControls() {
  return graphicsOption('scale')
    +graphicsOption('worldGrid')
    +graphicsOption('gfxShadows')
    +fsrControls()
    +graphicsOption('antiAlias','<span data-aa-help></span>')
    +graphicsSharpness();
}
function graphicsExtras(mosaic=false) {
  const toggle=(key,help)=>{
    const value=Number(params()[key]);
    const level=value>0&&value<1?Math.round(value*100)+'%':'';
    const caption='<span data-effect-level="'+key+'">'+level+'</span>';
    const label=translateLauncher(homeText(key))+(level?' · '+level:'');
    return graphicsOption(key,homeText(help),caption+switchButton(key,escapeHtml(label),value>0,'effect-switch'));
  };
  const fold=(id,name,body,glyph)=>settingsFold('graphics-'+id,homeText(name),
    '<div class="graphics-options">'+body+'</div>',{glyph,open:mosaic,attrs:' data-graphics-section="'+id+'"'});
  const detail=graphicsOption('filter')+(nativeSnapshot?.installation?.version==='1.00'?''
    :graphicsOption('textureLod')+graphicsOption('modelLod'));
  const effects=toggle('specular','specNote')+toggle('lampHalo','haloNote')+graphicsOption('lightBloom',homeText('bloomNote'));
  return fold('detail','gfxDetail',detail,'gfxModels')+fold('effects','gfxEffects',effects,'gfxLight');
}
Object.assign(iconPaths,{
  gfxPicture:'<rect x="2.5" y="3.5" width="19" height="17" rx="3"/><circle cx="8" cy="9" r="1.7"/><path d="m3 17 4-4 3 3 6-7 5 6"/>',
  gfxPresets:'<path d="m12 2 10 5-10 5L2 7zM2 12l10 5 10-5M2 17l10 5 10-5"/>',
  gfxUpscale:'<path d="M3 9V3h6m6 0h6v6M3 15v6h6m6 0h6v6M10 14 21 3"/><rect x="6" y="12" width="6" height="6" rx="1"/>',
  gfxModels:'<path d="m12 2 9 5v10l-9 5-9-5V7zM3 7l9 5 9-5m-9 5v10"/>',
  gfxLight:'<circle cx="12" cy="12" r="4.5"/><path d="M12 2v3m0 14v3M2 12h3m14 0h3M5 5l2 2m10 10 2 2M5 19l2-2M17 7l2-2"/>',
  gfxCompare:'<rect x="2" y="4" width="20" height="16" rx="2"/><path d="M12 2v20M8 10l-2 2 2 2m8-4 2 2-2 2"/>'
});
iconPaths.previewBelow=iconPaths.display+'<path d="M12 7.5v6m-3-3 3 3 3-3"/>';
iconPaths.previewShare=iconPaths.display+'<path d="M8 12.9Q8.8 10.5 12 10.5H16m-2.4-2.4 2.4 2.4-2.4 2.4"/>';
// Rank insignia: chevrons, shield, command star.
Object.assign(iconPaths,{
  grade1:'<path d="m4 10 8 5 8-5"/>',
  grade2:'<path d="m4 7 8 5 8-5M4 13l8 5 8-5"/>',
  grade3:'<path d="m4 4 8 5 8-5M4 10l8 5 8-5M4 16l8 5 8-5"/>',
  grade4:'<path d="M12 2 3 5v6q0 6 9 11 9-5 9-11V5Z M7 9l5 4 5-4"/>',
  grade5:'<path d="M12 2 3 5v6q0 6 9 11 9-5 9-11V5Z"/><path fill="currentColor" stroke="none" d="m12 5 1.8 4 4.3.4-3.3 2.9 1 4.3-3.8-2.3-3.8 2.3 1-4.3-3.3-2.9 4.3-.4Z"/>'
});
function qualityControls(mosaic=false) {
  const ids=graphicsPresets.map(p=>p.id);
  const buttons=(mosaic?[...ids,'custom']:['custom',...ids]).map(id=>{
    const custom=id==='custom';
    const glyph=mosaic?icon(custom?'sliders':'grade'+(ids.indexOf(id)+1)):'';
    const label=custom && mosaic && homeLanguage==='ru'?'Свои':homeText(custom?'gfxCustom':'gfx_'+id);
    return '<button type="button" data-quality="'+id+'" aria-pressed="false">'+glyph+label+'</button>';
  }).join('');
  const title=mosaic?(homeLanguage==='ru'?'Пресеты графики':'Graphics presets'):homeText('gfxQuality');
  return '<div class="quality-select"><div class="quality-head"><span>'+(mosaic?icon('gfxPresets'):'')+title+
    (mosaic?' <span class="active-preset"></span>':'')+'</span>'+graphicsCompareButton('quality')+'</div><div class="quality-buttons" role="group" aria-label="'+
    title+'">'+buttons+'</div></div>';
}
function graphicsRender() {
  const content=qualityControls()+'<div class="graphics-options">'+graphicsControls()+'</div>';
  return settingsFold('graphics-render',homeText('gfxMain'),'<div class="graphics-render-grid">'+content+'</div>',
    {glyph:'display',attrs:' data-graphics-section="render"'});
}
function mosaicMonitor() {
  const tpl=document.createElement('template');
  tpl.innerHTML=graphicsMonitor();
  const body=tpl.content.querySelector('.graphics-monitor-body');
  body.replaceChildren(body.querySelector('.graphics-monitor-controls'));
  body.insertAdjacentHTML('beforeend','<div class="mosaic-size">'+slider('monitorSize',fields.monitorSize[0],params().monitorSize??100,fields.monitorSize[2],'%')+'</div>');
  const title=tpl.content.querySelector('summary');
  title.querySelector('.display-caret')?.remove();
  return '<section class="display-section" data-graphics-section="monitor"><div class="display-section-title">'+title.innerHTML+'</div>'+body.outerHTML+'</section>';
}
// Historical Operation 01 GPU-ready proxy, not FPS deltas (report/impact18/historical-passes.json).
// Approximate bands by absolute shift: <3.5%, 3.5–10%, >=10%. FSR varies by mode and adapter.
const mosaicTips={
 scale:[1,'Больше пикселей — чётче кадр.','More pixels give a sharper frame.'],
 worldGrid:[2,'Чёткость сцены и освещения.','Scene and lighting detail.'],
 gfxShadows:[1,'Чёткость краёв теней.','Shadow edge definition.'],
 fsr:[2,'Заменяет сглаживание и резкость.','Replaces AA and sharpening.'],
 antiAlias:[1,'Сглаживает края объектов.','Smooths jagged edges.'],
 sharp:[0,'Подчёркивает мелкие детали.','Enhances fine detail.'],
 filter:[1,'Чёткость текстур под углом.','Clarity at oblique angles.'],
 textureLod:[1,'Чёткость текстур вдали.','Distant texture detail.'],
 modelLod:[0,'Детали дальних объектов.','Distant geometry detail.'],
 specular:[0,'Отражения света.','Light reflections.'],
 lampHalo:[0,'Свет вокруг ламп.','Glow around lamps.'],
 lightBloom:[0,'Свечение ярких участков.','Glow around highlights.']
};
function describeMosaic(markup){
  const tpl=document.createElement('template');
  tpl.innerHTML=markup;
  const ru=homeLanguage==='ru';
  const levels=ru?['Лёгкое','Среднее','Сильное']:['Low','Medium','High'];
  const heading=ru?'Влияние на FPS':'FPS impact';
  const note=ru?'Оценка зависит от видеокарты и сцены. FPS может вырасти или снизиться.':'Estimates vary by GPU and scene. FPS may rise or fall.';
  const reticle=(i,boxed=false)=>'<svg viewBox="'+(boxed?'-3 -3 24 24':'0 0 18 18')+'"  aria-hidden="true" fill="none" stroke="currentColor" stroke-width="1.6" stroke-linecap="round">'+
      (boxed?'<rect x="-2.25" y="-2.25" width="22.5" height="22.5" rx="5.25" fill="var(--marker-bg)" stroke-width="1.5"/>':'')+
      '<circle cx="9" cy="9" r="1.8" fill="currentColor" stroke="none"/>'+
      ['<path d="M5 3H3v3m10-3h2v3M3 12v3h2m10-3v3h-2"/>',
       '<circle cx="9" cy="9" r="6"/><path d="M1 9h4m8 0h4"/>',
       '<circle cx="9" cy="9" r="6"/><path d="M1 9h4m8 0h4M9 1v4m0 8v4"/>'][i]+
      '</svg>';
  const marker=i=>'<span class="fps-marker fps-level-'+i+'" role="img" aria-label="'+heading+' · '+levels[i]+'" title="'+translateLauncher(heading)+' · '+translateLauncher(levels[i])+'. '+translateLauncher(note)+'">'+reticle(i,true)+'</span>';
  const describe=(node,key)=>{
    const text=document.createElement('small');
    text.className='gfx-description';
    const [impact,local,en]=mosaicTips[key];
    text.innerHTML=marker(impact);
    text.append(ru?local:en);
    node.after(text);
  };
  const root=tpl.content;
  for(const item of root.querySelectorAll('.quality-option')){
    const key=item.querySelector('[data-example]')?.dataset.example ??
      (item.matches('.fsr-row')?'fsr':Object.keys(mosaicTips).find(k=>item.classList.contains('quality-'+k)));
    if(mosaicTips[key])describe(item.querySelector('.quality-title'),key);
  }
  for(const button of root.querySelectorAll('.mosaic-side:last-child .quality-compare')){
    button.parentElement.prepend(button);
  }
  root.querySelector('.quality-head').insertAdjacentHTML('afterend',
    '<div class="fps-key" title="'+note+'">'+heading+levels.map((label,i)=>
      '<span class="fps-badge fps-level-'+i+'">'+reticle(i)+label+'</span>').join('')+'</div>');
  return tpl.innerHTML;
}
function mosaicPage() {
  const ru=homeLanguage==='ru';
  const picture=settingsFold('graphics-render',ru?'Изображение':homeText('gfxMain'),
    '<div class="graphics-options">'+graphicsOption('scale')+graphicsOption('worldGrid')+graphicsOption('gfxShadows')+'</div>',
    {glyph:'gfxPicture',attrs:' data-graphics-section="render"'});
  const aa=settingsFold('graphics-aa',ru?'AMD FSR и SMAA':'AMD FSR / SMAA',
    '<div class="graphics-options">'+fsrControls()+graphicsOption('antiAlias','<span data-aa-help></span>')+graphicsSharpness()+'</div>',
    {glyph:'gfxUpscale'});
  return outputControl('graphics')+describeMosaic('<div class="graphics-page mosaic"><div class="mosaic-side">'+picture+aa+'</div>'+
    '<div class="mosaic-center">'+qualityControls(true)+'<div class="mosaic-view"></div></div>'+
    '<div class="mosaic-side">'+graphicsExtras(true)+mosaicMonitor()+'</div></div>');
}
function currentGraphicsPreset() {
  const values=params();
  return graphicsPresets.find(p=>Object.entries(graphicsPresetValues(p)).every(([k,v])=>values[k]===v));
}
function syncGraphicsPreset(changedKey) {
  const group=main.querySelector('.quality-select');
  if (!group) return;
  const selected=currentGraphicsPreset(),p=params();
  const active=group.dataset.manual?'custom':selected?.id??'custom';
  for(const button of group.querySelectorAll('[data-quality]'))
    button.setAttribute('aria-pressed',String(button.dataset.quality===active));
  const badge=group.querySelector('.active-preset');
  if(badge){
    const name=group.querySelector('[data-quality][aria-pressed="true"]').textContent.trim();
    if(badge.textContent!==name)badge.textContent=name;
  }
  const locked=!!+p.fsrMode;
  const toggle=main.querySelector('[data-fsr-switch]');
  toggle.setAttribute('aria-checked',String(locked));
  for(const field of main.querySelectorAll('.fsr-field')) {
    const trigger=field.querySelector('[data-graphics-menu]');
    const version=trigger.dataset.graphicsMenu==='fsrVersion';
    const disabled=version?!locked && p.fsrVersion!=='':!locked || p.fsrVersion==='';
    if(disabled && trigger.getAttribute('aria-expanded')==='true')
      setGraphicsPickerOpen(trigger.closest('.graphics-picker'),false);
    if(disabled && field.contains(document.activeElement)) toggle.focus({preventScroll:true});
    trigger.disabled=disabled;
    field.inert=disabled;
    field.classList.toggle('available',!disabled);
  }
  for(const row of main.querySelectorAll('.quality-antiAlias,.quality-sharp')) {
    row.classList.toggle('fsr-locked',locked);
    for(const control of row.querySelectorAll('.setting button:not([data-example]),.setting input'))
      control.disabled=locked || (control.hasAttribute('data-graphics-reset') && graphicsSharpValue()===fields.sharp[1]);
  }
  const update=(selector,value)=>{
    const node=main.querySelector(selector);
    if(node && node.textContent!==value) node.textContent=value;
  };
  update('[data-fsr-version-help]',p.fsrVersion===''?translateLauncher(homeText('fsrRepair')):'');
  update('[data-aa-help]',locked?translateLauncher(homeText('gfxLocked')):'');

  // The main render can restore a mounted viewer after an in-page update.
  // Initialise only on first mount so a deliberate close stays closed.
  if(!group.hasAttribute('data-initialized')) {
    group.setAttribute('data-initialized','');
    if(graphicsGallery.length && !main.querySelector('.quality-proof')) showGraphicProof('quality');
  }
  if(changedKey && graphicsGallery.length && main.querySelector('.mosaic-view') &&
     Object.hasOwn(galleryLevels,changedKey) && proofControl(changedKey)) {
    const current=main.querySelector('.quality-proof');
    if(current?.dataset.proof!==changedKey) {
      if(current) hideGraphicProof(current,false,false);
      showGraphicProof(changedKey);
      return;
    }
    current.sample=undefined;
  }
  refreshGraphicsComparison();
}
main.addEventListener('click',event=>{
  const button=event.target.closest('button');
  if(!button || desktopBusy || !button.closest('.graphics-page')) return;
  if(button.hasAttribute('data-fsr-switch')) {
    const p=params();
    p.fsrMode=+p.fsrMode?'0':'1';
    main.querySelector('[data-graphics-menu=fsrMode]')
      .closest('.graphics-picker-bar').outerHTML=graphicsPicker('fsrMode');
    persist();
    syncGraphicsPreset('fsrMode');
    return;
  }
  if(button.hasAttribute('data-graphics-option') && !button.hasAttribute('data-current-only'))
    button.closest('.graphics-picker').querySelector('[data-current-only]')?.remove();
  if(button.hasAttribute('data-shadow-choice')) {
    if(!shadowBundles.includes(button.dataset.value)) return;
    Object.assign(params(),shadowSettings(button.dataset.value));
    for(const choice of button.parentElement.children) choice.setAttribute('aria-pressed',String(choice===button));
    persist();
    syncGraphicsPreset('gfxShadows');
    return;
  }
  const key=button.dataset.effectSwitch;
  if(key) {
    const enabled=+params()[key]===0;
    params()[key]=enabled?'1':'0';
    button.setAttribute('aria-checked',String(enabled));
    button.setAttribute('aria-label',translateLauncher(homeText(key)));
    button.parentElement.querySelector('[data-effect-level]').textContent='';
    persist();
    syncGraphicsPreset(key);
    return;
  }
  if(!button.dataset.quality) return;
  if(main.querySelector('.mosaic-view')) {
    const old=main.querySelector('.quality-proof');
    if(old && old.dataset.proof!=='quality') hideGraphicProof(old,false,false);
    const proof=main.querySelector('.quality-proof')||showGraphicProof('quality');
    proof.sample=undefined;
    // Preserve a manually pinned left image until explicit synchronization.
    if(proof.reference===undefined) proof.followPrevious=true;
    refreshGraphicFrame(proof);
  }
  if(button.getAttribute('aria-pressed')==='true') return;
  const group=button.closest('.quality-select');
  if(button.dataset.quality==='custom') {
    group.dataset.manual='true';
    syncGraphicsPreset();
    return;
  }
  delete group.dataset.manual;
  const choice=graphicsPresets.find(p=>p.id===button.dataset.quality);
  if(!choice) return;
  Object.assign(params(),graphicsPresetValues(choice));
  persist();
  // Refresh only the controls. Preserve disclosure, photo position and focus.
  for(const picker of main.querySelectorAll('.graphics-options [data-graphics-menu]')) {
    const id=picker.dataset.graphicsMenu;
    picker.closest('.graphics-picker-bar').outerHTML=graphicsPicker(id);
  }
  for(const toggle of main.querySelectorAll('[data-effect-switch]')) {
    toggle.setAttribute('aria-checked',String(+params()[toggle.dataset.effectSwitch]>0));
    toggle.setAttribute('aria-label',translateLauncher(homeText(toggle.dataset.effectSwitch)));
    toggle.parentElement.querySelector('[data-effect-level]').textContent='';
  }
  syncGraphicsSharpness();
  syncSettingsScrollFade();
});
