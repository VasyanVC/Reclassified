// Decode only the pair visible in Graphics. Inspection belongs to the viewer
// and deliberately never calls persist() or writes params().
const galleryPath=ref=>'on-demand/graphics-'+ref.replace(/^\+/,'')+'.webp';
const galleryThumbs=graphicsGallery.map(row=>galleryPath(row.thumb));
const galleryLevels={
  quality:graphicsPresets.map(p=>p.id),gfxShadows:shadowBundles,scale:[1,2,3,4],worldGrid:[1,2,4,5],
  fsrMode:fsrChoices(),fsrVersion:fields.fsrVersion[2],antiAlias:[0,1,2,3,4],filter:[1,2,4,8,16],
  textureLod:[1,1.5,2,3,4],modelLod:[1,2,3,4,5],specular:[0,100],
  lampHalo:[0,100],lightBloom:[0,50,100],sharp:[0,35,50,100]
};
function galleryValues() {
  const p=params();
  return {quality:currentGraphicsPreset()?.id,gfxShadows:shadowCode(p),scale:parseInt(p.scale),worldGrid:+p.worldGrid,
    fsrMode:+p.fsrMode,fsrVersion:p.fsrVersion,antiAlias:parseInt(p.antiAlias?.slice(5))||0,filter:parseInt(p.filter)||1,
    textureLod:+p.textureLod,modelLod:+p.modelLod,specular:Math.round(100*p.specular),
    lampHalo:Math.round(100*p.lampHalo),lightBloom:Math.round(100*p.lightBloom),sharp:graphicsSharpValue()};
}
function galleryLabel(key,v,brief=false) {
  const off=homeText('graphicsOff'),size=(x,y)=>x*v+'×'+y*v;
  switch(key) {
    case 'quality': return homeText('gfx_'+v);
    case 'gfxShadows': return shadowLabel(v,brief);
    case 'scale': return size(960,544);
    case 'worldGrid': return brief?v+'×':homeText('gfx_'+({1:'minimum',2:'medium',4:'high',5:'maximum'})[v])+' ('+size(720,408)+')';
    case 'fsrVersion': return 'FSR '+v;
    case 'fsrMode': return [off,'Native AA',homeText('fsrQuality'),homeText('fsrSpeed'),homeText('fsrBalanced')][v];
    case 'antiAlias': return v?'SMAA '+v:off;
    case 'filter':case 'textureLod':case 'modelLod': {
      const levels=key==='filter'?[1,2,4,8,16]:key==='textureLod'?[1,1.5,2,3,4]:[1,2,3,4,5];
      const index=levels.indexOf(Number(v));
      const level=['minimum','low','medium','high','maximum'][index];
      const title=homeLanguage==='ru'?['Минимальная','Низкая','Средняя','Высокая','Максимальная'][index]:homeText('gfx_'+level);
      if(key==='filter' && !index)return off;
      return key==='filter'?title+' ('+v+'×)':title;
    }
    case 'lightBloom':return v===0?off:v===50?homeText('bloomWeak'):v===100?homeText('bloomStrong'):v+'%';
    case 'lampHalo':case 'specular':return v===0?off:v===100?homeText('effectEnabled'):v+'%';
    default: return v+'%';
  }
}
function galleryPair(key,p,v) {
  const selected={...p,[key]:v};
  const {scale,antiAlias,worldGrid,fsrMode}=selected;
  switch(key) {
    case 'quality':return v;
    case 'gfxShadows':return scale>=2 && v[3]!=='0'?v:v.slice(0,-1)+'0';
    case 'scale':case 'antiAlias':return 's'+scale+'a'+antiAlias;
    case 'fsrVersion':case 'fsrMode':case 'worldGrid': {
      // Off shares a single frame. Only the version comparison uses a
      // read-only Native AA sample when no reconstruction is selected.
      const mode=key==='fsrVersion' && !fsrMode?1:fsrMode;
      if(mode && selected.fsrVersion==='') return '';
      return 'g'+worldGrid+(mode && selected.fsrVersion==='2.3.4'?'v2':'')+'f'+mode;
    }
    case 'textureLod':return 't'+v;
    case 'modelLod':return 'm'+v;
    default:return key+v;
  }
}
function galleryContext(key,p,value) {
  const format=id=>galleryLabel(id,p[id]);
  if(key==='quality') return homeText(nativeSnapshot?.installation?.version==='1.00'?'proofLegacyPreset':'proofPreset');
  if(key==='fsrVersion') return (p.fsrMode?format('fsrMode'):translateLauncher(homeText('fsrSample')))+' · '+format('worldGrid');
  if(key==='fsrMode' || key==='worldGrid') {
    if(p.fsrVersion==='') return homeText('fsrRepair');
    const preview=translateLauncher(homeText('fsrPreview')).replace('{version}',p.fsrVersion);
    if(key==='fsrMode') return preview+' · '+homeText('worldGrid')+' · '+galleryLabel('worldGrid',p.worldGrid,true);
    return (p.fsrMode?preview:'FSR')+' · '+format('fsrMode');
  }
  if(key==='gfxShadows') return homeText('shadowHint');
  if(key==='antiAlias') return homeText('scale')+' · '+format('scale');
  if(key==='scale') return p.antiAlias?format('antiAlias'):'SMAA · '+format('antiAlias');
  if(key==='modelLod'||key==='textureLod') return homeText('proofLive');
  return homeText('proofFixed');
}
function comparisonRank(key,value){
  if(key!=='quality')return '';
  const rank=galleryLevels.quality.indexOf(value)+1;
  return rank?icon('grade'+rank,'proof-rank'):'';
}
function setProofLabel(node,key,value,p) {
  const sceneSize=key==='fsrMode' || key==='worldGrid';
  node.textContent=galleryLabel(key,value,sceneSize);
  if(key==='quality')node.insertAdjacentHTML('afterbegin',comparisonRank(key,value));
  if(sceneSize) {
    const sub=document.createElement('span');
    sub.textContent=graphicsMetrics({...p,[key]:value}).scene;
    node.append(sub);
  }
}
function galleryPager(kind) {
  const count=graphicsGallery.length;
  return framePager('data-graphics-step','data-graphics-count',
    graphicsPreviewState.frames[kind],count,galleryThumbs);
}
iconPaths.proofFullscreen='<rect x="1.5" y="3" width="21" height="18" rx="3"/><path d="M5.5 11V7h4m-4 0 5 5m8 1v4h-4m4 0-5-5"/>';
function proofSide(side,selectable) {
  const left=side==='left',id='proof-options-'+side;
  const label='<span '+(left?'data-proof-base':'data-proof-caption')+'></span><b data-proof-'+side+'></b>';
  if(!selectable) return '<div>'+label+'</div>';
  const aria=escapeHtml(translateLauncher(homeText(left?'proofLeft':'proofRight')));
  return '<div class="proof-picker"><button type="button" class="proof-trigger" data-proof-side="'+side+
    '" aria-expanded="false" aria-controls="'+id+'">'+label+icon('down')+'</button>'+
    '<div class="proof-list" id="'+id+'" role="group" aria-label="'+aria+'" hidden></div></div>';
}
function galleryMarkup(key) {
  const kind=key==='sharp'?'sharp':'gallery';
  const position=kind==='sharp'?graphicsPreviewState.split:graphicsPreviewState.gallerySplit;
  const selectable=key!=='sharp' && key!=='fsrVersion';
  const name=escapeHtml(graphicsTitle(key));
  const close=escapeHtml(translateLauncher(homeText('proofClose')));
  return '<div class="quality-proof" role="group" aria-label="'+name+'" data-proof="'+key+'" data-graphics-frame="'+kind+'">'+
    '<div class="proof-labels">'+proofSide('left',selectable)+
    '<button type="button" data-proof-expand aria-label="'+escapeHtml(homeText('proofExpand'))+'">'+icon('proofFullscreen')+'</button>'+
    proofSide('right',selectable)+'</div>'+
    '<div class="graphics-shot quality-split" style="--graphics-split:'+position+'%">'+
      '<div class="proof-plane"></div><div class="proof-plane"></div>'+frameDivider(kind,position)+'</div>'+
    '<div class="proof-tools"><span class="proof-context"><span class="proof-kind">'+name+'</span> · <span data-proof-context></span></span>'+
    '<div class="proof-zoom" role="group" aria-label="'+escapeHtml(homeText('proofZoom'))+'">'+
    [1,2,4].map(z=>'<button type="button" data-proof-zoom="'+z+'" aria-pressed="'+(z===1)+'">'+z+'×</button>').join('')+
    '<button type="button" data-proof-close title="'+close+'" aria-label="'+close+'">'+icon('close')+'</button></div></div>'+
    '<div class="proof-message" role="status" hidden></div>'+
    (key==='quality'?'<details class="proof-mix" hidden><summary></summary><div></div></details>':'')+
    '<div class="proof-navigation">'+galleryPager(kind)+'</div></div>';
}
function graphicsFrame(kind) {
  if(!graphicsGallery.length) return '<div class="panel-hint">'+homeText('proofMissing')+'</div>';
  return '<div class="graphics-frame" data-graphics-frame="monitor">'+
    '<div class="calibration-frame graphics-shot"><img data-graphics-image width="1920" height="1088" alt="">'+
    '<div class="graphics-osd" data-graphics-osd hidden></div></div>'+galleryPager('monitor')+'</div>';
}
function graphicsSharpness() {
  const [,,range,suffix]=fields.sharp;
  const label=homeText('sharp');
  const reset=escapeHtml(translateLauncher(homeText('calibrationReset'))+' · '+translateLauncher(label));
  return graphicsOption('sharp','AMD FidelityFX CAS',slider('sharp',label,graphicsSharpValue(),range,suffix)+
    '<button type="button" class="grade-reset" data-graphics-reset aria-label="'+reset+'" title="'+reset+'">'+icon('reset')+'</button>');
}
function syncGraphicsSharpness(edited=false) {
  const control=main.querySelector('input[data-setting="sharp"]');
  if (!control) return;
  const value=graphicsSharpValue();
  control.valueAsNumber=value;
  syncSliderExact(control);
  main.querySelector('[data-graphics-reset]').disabled=value===fields.sharp[1];
  syncGraphicsPreset(edited?'sharp':undefined);
}
function stepGraphicsScene(frame,direction) {
  const kind=frame.dataset.graphicsFrame, count=graphicsGallery.length;
  if (!count) return;
  const scene=(graphicsPreviewState.frames[kind]+direction+count)%count;
  graphicsPreviewState.frames[kind]=scene;
  if(frame.querySelector('.mosaic-heading'))graphicsPreviewState.frames.gallery=scene;
  syncFramePager(frame.querySelector('[data-graphics-count]'),scene,count);
  refreshGraphicFrame(frame,true);
}

// Keep the game-space monitor coordinates independent from the comparison divider.
function mountMosaic(panel,blank=false) {
  const host=main.querySelector('.mosaic-view');
  if(!host) return false;
  const heading=document.createElement('div');
  heading.className='mosaic-heading';
  heading.innerHTML=icon('gfxCompare')+'<span></span>';
  heading.querySelector('span').textContent=blank?(homeLanguage==='ru'?'Просмотр':homeText('compareGfx')):translateLauncher(graphicsTitle(panel.dataset.proof));
  const expand=panel.querySelector('[data-proof-expand]');
  const close=panel.querySelector('[data-proof-close]');
  const previous=document.createElement('button');
  previous.type='button';
  previous.className='mosaic-sync';
  previous.innerHTML=icon('reset');
  previous.title=homeLanguage==='ru'?'Предыдущий и текущий':'Previous and current';
  previous.setAttribute('aria-label',previous.title);
  previous.onclick=()=>{
    panel.sample=panel.reference=undefined;
    panel.followPrevious=true;
    refreshGraphicFrame(panel);
  };
  expand.replaceWith(previous);
  if(!blank) {
    const sample=document.createElement('small');
    sample.className='proof-example';
    sample.textContent=homeLanguage==='ru'?'Пример':homeText('proofSample');
    const fsr=document.createElement('button');
    fsr.type='button';
    fsr.className='proof-fsr';
    fsr.title=homeLanguage==='ru'?'Сравнить режимы FSR':'Compare FSR modes';
    fsr.onclick=()=>{
      const key=panel.dataset.proof==='fsrMode'?'fsrVersion':'fsrMode';
      const dialog=panel.closest('dialog');
      const switchTo=()=>{
        hideGraphicProof(panel,false,false);
        const next=showGraphicProof(key);
        if(dialog)expandGraphicFrame(next);
        next.querySelector('.proof-fsr').focus({preventScroll:true});
      };
      if(dialog){dialog.addEventListener('close',switchTo,{once:true});dialog.close()}
      else switchTo();
    };
    heading.append(sample,fsr);
  }
  heading.append(expand,close);
  panel.prepend(heading);
  const shot=panel.querySelector('.quality-split');
  if(blank) {
    panel.className='mosaic-blank';
    panel.removeAttribute('data-proof');
    panel.removeAttribute('data-graphics-frame');
    panel.owner=nativeSnapshot?.active;
    panel.querySelector('.proof-labels').replaceChildren();
    panel.querySelector('.proof-tools').replaceChildren();
    panel.querySelector('.proof-mix')?.remove();
    expand.remove();close.remove();
    shot.className='mosaic-grey graphics-shot';
    shot.innerHTML=icon('display')+'<span></span><button type="button" class="mosaic-restore">'+icon('display')+'<span></span></button>';
    shot.querySelector('span').textContent=homeLanguage==='ru'?'Выберите параметр для сравнения':homeText('compareGfx');
    shot.querySelector('button span').textContent=homeLanguage==='ru'?'Показать пресет':homeText('gfxQuality');
    shot.querySelector('button').onclick=()=>showGraphicProof('quality');
    panel.querySelector('.proof-navigation').addEventListener('keydown',event=>{
      const button=event.target.closest('[data-preview-index]');
      if(!button||!['ArrowLeft','ArrowRight','Home','End'].includes(event.key))return;
      event.stopPropagation();event.preventDefault();
      const last=graphicsGallery.length-1;
      const next=event.key==='Home'?0:event.key==='End'?last:(Number(button.dataset.previewIndex)+(event.key==='ArrowRight'?1:last))%(last+1);
      button.parentElement.children[next].click();
      button.parentElement.children[next].focus({preventScroll:true});
    });
    panel.querySelector('.proof-navigation').addEventListener('click',event=>{
      const button=event.target.closest('button');
      if(!button)return;
      event.stopPropagation();
      const index=Number(button.dataset.previewIndex??(graphicsPreviewState.frames.gallery+Number(button.dataset.graphicsStep)));
      graphicsPreviewState.frames.gallery=(index+graphicsGallery.length)%graphicsGallery.length;
      syncFramePager(panel.querySelector('[data-graphics-count]'),graphicsPreviewState.frames.gallery,graphicsGallery.length);
    });
  }
  shot.insertAdjacentHTML('beforeend','<div class="graphics-osd" data-graphics-osd hidden></div>');

  host.replaceChildren(panel);

  syncGraphicsMonitor();
  return true;
}
main.addEventListener('input',event=>{
  if(event.target.matches('.mosaic-size input[type=range]'))
    syncMonitorPosition(main.querySelector('[data-graphics-osd]'),undefined,undefined,+event.target.value);
});
function emptyMosaic() {
  const tpl=document.createElement('template');
  tpl.innerHTML=galleryMarkup('quality');
  mountMosaic(tpl.content.firstElementChild,true);
}
function proofControl(key) {
  if(main.querySelector('.mosaic-view') && ['fsrMode','fsrVersion'].includes(key))
    return main.querySelector('[data-fsr-switch]');
  return main.querySelector('[data-example="'+key+'"]');
}
function attachGraphicProof(panel) {
  const button=proofControl(panel.dataset.proof);
  if (!button) { clearGraphicFrame(panel);return; }
  panel.locale=launcherLocale;
  panel.owner=nativeSnapshot?.active;

  if(button.dataset.example)button.setAttribute('aria-expanded','true');
  if(panel.querySelector('.mosaic-heading')) {
    main.querySelector('.mosaic-view').replaceChildren(panel);
    return;
  }
  if(mountMosaic(panel))return;
  (button.closest('.quality-select') || button.closest('.row')).after(panel);
}
function hideGraphicProof(panel,focus=false,blank=true) {
  const button=proofControl(panel.dataset.proof);
  if(button?.dataset.example) {
    button.setAttribute('aria-expanded','false');
    button.disabled=false;
  }
  if(panel.dataset.proof==='sharp' && main.querySelector('.mosaic-view'))graphicsPreviewState.gallerySplit=graphicsPreviewState.split;
  clearGraphicFrame(panel);
  panel.remove();
  if(blank && main.querySelector('.mosaic-view'))emptyMosaic();
  if(focus) button?.focus({preventScroll:true});
}
function showGraphicProof(key) {
  if(main.querySelector('.mosaic-view')) {
    graphicsPreviewState.frames.sharp=graphicsPreviewState.frames.gallery;
    graphicsPreviewState.split=graphicsPreviewState.gallerySplit;
  }
  const template=document.createElement('template');
  template.innerHTML=galleryMarkup(key);
  const panel=template.content.firstElementChild;
  attachGraphicProof(panel);
  refreshGraphicFrame(panel);
  return panel;
}
function sizeGraphicProof(panel) {
  const scroll=panel.closest('.settings-scroll');
  if(document.body.dataset.intro==='4' && scroll && panel.scrollOwner!==scroll) {
    panel.roomObserver?.disconnect();
    panel.scrollOwner=scroll;
    const bars=Array.from(panel.children).filter(el=>!el.classList.contains('quality-split'));
    const sizePanel=()=>{
      if(!panel.isConnected || panel.scrollOwner!==scroll) return;
      const room=scroll.clientHeight;
      const controls=bars.reduce((height,bar)=>height+(bar.offsetHeight?bar.offsetHeight+5:0),0);
      // Reserve card padding, border, outer margins and a little rounding slack.
      // The image alone adapts to longer translated captions and extra rows.
      const limit=Math.max(230,Math.floor((room-controls-36)*30/17));
      panel.style.setProperty('--gallery-room',room+'px');
      panel.style.setProperty('--gallery-limit',limit+'px');
    };
    sizePanel();
    panel.roomObserver=new ResizeObserver(sizePanel);
    panel.roomObserver.observe(scroll);
    for (const bar of bars) panel.roomObserver.observe(bar);
  }
}
function detachGraphicsComparison(page) {
  const viewer=main.querySelector('.quality-proof');
  for(const panel of main.querySelectorAll('[data-graphics-frame]')) {
    if(panel!==viewer) clearGraphicFrame(panel);
  }
  if(!viewer) return null;
  closeProofPicker(viewer);
  if(page==='graphics' && viewer.locale===launcherLocale && viewer.owner===nativeSnapshot?.active &&
     !viewer.closest('dialog')) return viewer;
  clearGraphicFrame(viewer);
  return null;
}
function proofImage(ref) {
  const image=new Image();
  image.decoding='async';
  image.alt='';
  image.src=galleryPath(ref);
  return image.decode().then(()=>{
    if(!image.naturalWidth || image.naturalWidth*17!==image.naturalHeight*30) throw Error('gallery size');
    return image;
  });
}
function photoCanvas(source) {
  const c=document.createElement('canvas');
  c.width=source.naturalWidth;
  c.height=source.naturalHeight;
  return c;
}
async function proofPhoto(scene,key,ref,load,active) {
  if(!ref) throw Error('no frame');
  const delta=ref.startsWith('+');
  const base=delta?scene.frames[key==='textureLod'||key==='modelLod'?'m1':'s2a2']:ref;
  const [source,patch]=await Promise.all([load(base),delta?load(ref):null]);
  if(active && !active()) return null;
  if(patch && (source.naturalWidth!==patch.naturalWidth || source.naturalHeight!==patch.naturalHeight))
    throw Error('mismatched patch');
  // Compose once at native resolution. CPU-backed static planes avoid retaining
  // large per-image GPU surfaces across operations. The split uses CSS alone.
  const c=photoCanvas(source), ctx=c.getContext('2d',{alpha:false,willReadFrequently:true});
  ctx.drawImage(source,0,0);
  if(patch) ctx.drawImage(patch,0,0);
  return c;
}


// Continuous CAS values use the engine's own shader on the ungraded AA output.
// No animation loop, no context until a non-captured strength is requested.
function createPhotoCas(source) {
  const canvas=photoCanvas(source);
  const gl=canvas.getContext('webgl2',{alpha:false,antialias:false,depth:false,stencil:false,
    powerPreference:'low-power',preserveDrawingBuffer:true});
  if(!gl) return null;
  const program=gl.createProgram();
  function attach(type,text) {
    const shader=gl.createShader(type);
    gl.shaderSource(shader,text);
    gl.compileShader(shader);
    if(!gl.getShaderParameter(shader,gl.COMPILE_STATUS)) throw Error(gl.getShaderInfoLog(shader));
    gl.attachShader(program,shader);
    gl.deleteShader(shader);
  }
  const release=()=>gl.getExtension('WEBGL_lose_context')?.loseContext();
  try {
    attach(gl.VERTEX_SHADER,'#version 300 es\nvoid main(){ vec2 p=vec2((gl_VertexID<<1)&2,gl_VertexID&2); gl_Position=vec4(p*2.-1.,0.,1.); }');
    attach(gl.FRAGMENT_SHADER,graphicsCasSource);
    gl.linkProgram(program);
    if(!gl.getProgramParameter(program,gl.LINK_STATUS)) throw Error(gl.getProgramInfoLog(program));
    gl.useProgram(program);
    gl.disable(gl.DITHER);
    const texture=gl.createTexture();
    gl.bindTexture(gl.TEXTURE_2D,texture);
    gl.pixelStorei(gl.UNPACK_FLIP_Y_WEBGL,true);
    gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_S,gl.CLAMP_TO_EDGE);
    gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_T,gl.CLAMP_TO_EDGE);
    gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MIN_FILTER,gl.NEAREST);
    gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MAG_FILTER,gl.NEAREST);
    const uniform=name=>gl.getUniformLocation(program,'u.'+name);
    gl.uniform4f(uniform('color'),1,1,1,1);
    let loaded='';
    return {release,apply(image,strength,trim) {
      if(gl.isContextLost()) throw Error('context lost');
      if(loaded!==image.src) {
        gl.texImage2D(gl.TEXTURE_2D,0,gl.RGBA,gl.RGBA,gl.UNSIGNED_BYTE,image);
        gl.viewport(0,0,canvas.width,canvas.height);
        gl.uniform2f(uniform('rcp'),1/canvas.width,1/canvas.height);
        loaded=image.src;
      }
      const mid=1-trim;
      gl.uniform4f(uniform('k'),strength,1+mid/254+trim*3/252,-mid/254-trim*2/252,mid*.875+trim*.75);
      gl.uniform4f(uniform('grade'),1,1,1-.005*mid,1);
      gl.drawArrays(gl.TRIANGLES,0,3);
      if(gl.getError()!==gl.NO_ERROR) throw Error('shader unavailable');
      canvas.dataset.cas='shader';
      return canvas;
    }};
  } catch {
    release();
    return null;
  }
}

// The same 3 by 3 taps and reference-level curve, for WebView without acceleration.
// Yield between row batches and stop obsolete work immediately on a new selection.
async function cpuPhotoCas(image,strength,trim,active) {
  const canvas=photoCanvas(image);
  const w=canvas.width,h=canvas.height,row=w*4;
  const ctx=canvas.getContext('2d',{alpha:false,willReadFrequently:true});
  ctx.drawImage(image,0,0);
  const src=ctx.getImageData(0,0,w,h), out=ctx.createImageData(w,h);
  const a=src.data, dest=out.data;
  const mid=1-trim, gain=1+mid/254+trim*3/252,offset=-255*(mid/254+trim*2/252);
  const toe=mid*.875+trim*.75, exponent=1-.005*mid, amount=-1/(8-3*strength);
  const lut=new Uint8ClampedArray(255*256+1);
  for(let i=0;i<lut.length;i++) {
    const z=i/256;
    lut[i]=255*Math.pow(Math.min(1,Math.max(z*gain+offset,z*toe)/255),exponent);
  }
  let start=performance.now();
  for(let y=0;y<h;y++) {
    if(y%16===0 && performance.now()-start>9) {
      await new Promise(resolve=>requestAnimationFrame(resolve));
      if(!active()) return null;
      start=performance.now();
    }
    const up=y?row:0, down=y+1<h?row:0;
    for(let x=0;x<w;x++) {
      const px=y*row+x*4,l=x?4:0,r=x+1<w?4:0;
      dest[px+3]=255;
      for(let j=px;j<px+3;j++) {
        const c=a[j],n=a[j-up],s=a[j+down],e=a[j+r],v=a[j-l];
        const mn=Math.min(c,n,s,e,v),mx=Math.max(c,n,s,e,v);
        const tl=a[j-up-l],tr=a[j-up+r],bl=a[j+down-l],br=a[j+down+r];
        const min2=mn+Math.min(mn,tl,tr,bl,br),max2=mx+Math.max(mx,tl,tr,bl,br);
        const z=amount*Math.sqrt(Math.min(1,Math.min(min2,510-max2)/Math.max(.00255,max2)));
        const sample=(c+z*(n+s+e+v))/(1+4*z);
        dest[j]=lut[Math.round(Math.max(0,Math.min(255,sample))*256)];
      }
    }
  }
  ctx.putImageData(out,0,0);
  canvas.dataset.cas='cpu';
  return canvas;
}
function releasePhotoCas(panel) {
  if(panel.cas) panel.cas.release();
  panel.cas=null;
  panel.casImage=null;
}
async function sharpPhoto(panel,scene,value,active) {
  const ref=scene.frames.source;
  if(panel.casImage?.ref!==ref) panel.casImage={ref,promise:proofImage(ref)};
  const source=await panel.casImage.promise;
  if(!active()) return null;
  if(panel.cas==null) panel.cas=createPhotoCas(source)||false;
  if(panel.cas) {
    try { return panel.cas.apply(source,value/100,scene.trim); }
    catch { panel.cas.release(); panel.cas=false; }
  }
  return cpuPhotoCas(source,value/100,scene.trim,active);
}


function replaceProofPhoto(plane,next) {
  const old=plane.firstElementChild;
  if(old===next) return;
  // Drop the detached backing store immediately. An active CAS canvas is
  // owned by the sharpness control and reused during the drag.
  if(old?.tagName==='CANVAS' && old.dataset.cas!=='shader') old.width=old.height=1;
  if(next) plane.replaceChildren(next);
  else plane.replaceChildren();
}

// Keep the divider, zoom and operation stable when changing a setting. Reject
// late decodes instead of showing the preceding operation under a new label.
function clearGraphicFrame(panel) {
  closeProofPicker(panel);
  panel.roomObserver?.disconnect();
  panel.roomObserver=panel.scrollOwner=null;
  panel.requestId=(panel.requestId||0)+1;
  cancelAnimationFrame(panel.paintRequest);
  clearTimeout(panel.debounce);
  panel.lastPair='';
  delete panel.dataset.loaded;
  delete panel.dataset.updating;
  releasePhotoCas(panel);
  for(const plane of panel.querySelectorAll('.proof-plane')) replaceProofPhoto(plane);
  panel.querySelector('img[data-graphics-image]')?.removeAttribute('src');
}
function refreshGraphicsComparison() {
  for(const frame of main.querySelectorAll('[data-graphics-frame]')) refreshGraphicFrame(frame);
}
// The same two selectors work in the page and the enlarged view. Samples
// are camera-matched references, never applied settings.
function closeProofPicker(panel,focus=false) {
  const trigger=panel.querySelector('[data-proof-side][aria-expanded=true]');
  if(!trigger) return;
  trigger.setAttribute('aria-expanded','false');
  trigger.nextElementSibling.hidden=true;
  if(focus) trigger.focus({preventScroll:true});
}
function toggleProofPicker(trigger) {
  const panel=trigger.closest('.quality-proof'),list=trigger.nextElementSibling;
  const opening=list.hidden;
  closeProofPicker(panel);
  if(!opening) return;
  trigger.setAttribute('aria-expanded','true');
  list.hidden=false;
  (list.querySelector('[aria-pressed=true]:enabled')||list.querySelector('button:enabled'))?.focus({preventScroll:true});
  // Keep the entire list visible on short displays, including in the dialog.
  list.scrollIntoView({block:'nearest',behavior:'instant'});
}
function dismissOutsideProofPicker(event) {
  const active=main.querySelector('[data-proof-side][aria-expanded=true]');
  if(active && !active.parentElement.contains(event.target)) closeProofPicker(active.closest('.quality-proof'));
}
document.addEventListener('pointerdown',dismissOutsideProofPicker,true);
main.addEventListener('focusin',dismissOutsideProofPicker);
main.addEventListener('toggle',event=>{
  const list=event.target;
  if(list.open && list.matches('.proof-mix')) requestAnimationFrame(()=>{
    if(list.isConnected && list.open) list.scrollIntoView({block:'nearest',behavior:reduceMotion.matches?'instant':'smooth'});
  });
},true);
main.addEventListener('keydown',event=>{
  const trigger=event.target.closest('.proof-picker')?.querySelector('[data-proof-side]');
  if(!trigger) return;
  const list=trigger.nextElementSibling;
  if(event.key==='Escape' && !list.hidden) {
    event.stopPropagation();
    event.preventDefault();
    closeProofPicker(trigger.closest('.quality-proof'),true);
  } else if(['ArrowUp','ArrowDown','Home','End'].includes(event.key)) {
    event.stopPropagation();
    event.preventDefault();
    if(list.hidden) {toggleProofPicker(trigger);return;}
    const choices=Array.from(list.querySelectorAll('button:enabled'));
    const at=choices.indexOf(document.activeElement);
    const step=event.key==='Home'?0:event.key==='End'?choices.length-1:
      (at+choices.length+(event.key==='ArrowDown'?1:-1))%choices.length;
    choices[step]?.focus();
  }
},true);
function galleryInspectionLevels(panel,key,p) {
  let levels=galleryLevels[key];
  if(key==='sharp' || key==='fsrVersion') return levels;
  if(compactLevels[key]) levels=compactLevels[key].map(v=>key==='antiAlias'?parseInt(v.slice(5))||0:
    key==='filter'?parseInt(v)||1:key==='lightBloom'?100*v:Number(v));
  // An old intermediate value can be the user's explicit reference even
  // after changing the setting. Keep it in this viewer only.
  for(const item of [p[key],panel.reference]) {
    if(item!==undefined && !levels.includes(item))
      levels=[...levels,item].sort((a,b)=>key==='gfxShadows'?a.localeCompare(b):a-b);
  }
  const signature=key+':'+levels.join();
  if(panel.levels!==signature) {
    closeProofPicker(panel);
    panel.levels=signature;
    for(const trigger of panel.querySelectorAll('[data-proof-side]')) {
      const left=trigger.dataset.proofSide==='left';
      const attr=left?'data-proof-reference':'data-proof-value';
      const opt=(action,label,value)=>'<button type="button" '+action+'><span>'+comparisonRank(key,value)+escapeHtml(label)+'</span>'+icon('check')+'</button>';
      const extra=left ? (levels.length>2?opt('data-proof-previous',homeText('proofPrevious')):'') :
        opt('data-proof-current',homeText('proofFollow'));
      trigger.nextElementSibling.innerHTML=extra+levels.map(v=>opt(attr+'="'+v+'"',galleryLabel(key,v),v)).join('');
    }
  }
  return levels;
}
// LOD and complete presets were captured before playback. No combination
// of their finished images represents an arbitrary edited profile.
function presetDifferences(preset) {
  const {shadowAtlas,shadowEdge,shadowMask,...values}=graphicsPresetValues(preset);
  const target=params();
  const keys=Object.keys(values).filter(key=>target[key]!==values[key]);
  if(shadowCode(target)!==shadowCode(preset)) keys.push('gfxShadows');

  return keys;
}
function presetExample() {
  // Prefer a matching frame size, then the actual scene grid and remaining
  // controls. This is a labelled example even if just one setting differs.
  const p=params(),scale=parseInt(p.scale,10);
  const rank=item=>[Math.abs(parseInt(item.scale,10)-scale),Math.abs(+item.worldGrid- +p.worldGrid),presetDifferences(item).length];
  return graphicsPresets.map(item=>({id:item.id,key:rank(item)}))
    .sort((a,b)=>a.key[0]-b.key[0] || a.key[1]-b.key[1] || a.key[2]-b.key[2])[0].id;
}
function refreshPresetExample(panel,p,sample) {
  const mix=panel.querySelector('.proof-mix');
  if(!mix) return;
  const text=key=>translateLauncher(homeText(key));
  if(p.quality!==undefined && !p.fsrMode) {
    mix.hidden=true;
    return;
  }
  const keys=presetDifferences(graphicsPresets.find(item=>item.id===sample));
  mix.hidden=!keys.length;
  if(mix.hidden) return;
  const signature=JSON.stringify([sample,keys.map(key=>[key,p[key]]),p.fsrVersion]);
  if(mix.dataset.settings===signature) return;
  mix.dataset.settings=signature;
  mix.querySelector('summary').textContent=text('proofDifference')+' · '+keys.length;
  const cards=keys.map(key=>{
    const value=translateLauncher(galleryLabel(key,p[key]));
    return '<button type="button" data-proof-inspect="'+key+'">'+icon('display')+
      '<span>'+escapeHtml(translateLauncher(graphicsTitle(key)))+'</span><em>'+escapeHtml(value)+'</em></button>';
  });
  mix.querySelector('div').innerHTML=cards.join('');
}
function updateProofPickers(panel,key,original,value,levels,canStep,following) {
  const signature=JSON.stringify([original,value,panel.sample,panel.reference,panel.levels,canStep,following]);
  if(panel.pickerState===signature) return;
  panel.pickerState=signature;
  for(const trigger of panel.querySelectorAll('[data-proof-side]')) {
    const left=trigger.dataset.proofSide==='left';
    const list=trigger.nextElementSibling;
    const caption=translateLauncher(homeText(left?'proofLeft':'proofRight'));
    trigger.setAttribute('aria-label',caption+' · '+translateLauncher(galleryLabel(key,left?original:value)));
    for(const item of list.children) {
      let chosen;
      if(item.hasAttribute('data-proof-previous')) {
        item.disabled=!canStep;
        chosen=following;
      } else if(item.hasAttribute('data-proof-current')) chosen=panel.sample===undefined;
      else {
        const match=(left?item.dataset.proofReference:item.dataset.proofValue)===String(left?original:value);
        item.toggleAttribute('data-shown',match);
        chosen=match && (left ? !following : panel.sample!==undefined);
      }
      item.setAttribute('aria-pressed',String(chosen));
    }
  }
}
function focusGraphicComparison(panel) {
  const z=Number(panel.dataset.zoom);
  if(!panel.comparisonFocus) return;
  // Keep the most changed neighborhood near the divider without exposing
  // empty borders. Unrelated comparisons retain their original anchors.
  const [x,y]=panel.centerFocus && z>1 ?
    panel.comparisonFocus.map(v=>Math.max(0,Math.min(100,(v*z-50)/(z-1)))) :
    panel.comparisonFocus;
  panel.style.setProperty('--focus',x+'% '+y+'%');
}
function refreshGraphicFrame(panel,changeScene=false) {
  if(!panel?.isConnected || !graphicsGallery.length || launcher.dataset.leaving || panel.closest('details:not([open])')) return;
  const kind=panel.dataset.graphicsFrame, scene=graphicsGallery[graphicsPreviewState.frames[kind]];
  if(!scene) return;
  if(kind!=='monitor' && document.body.dataset.intro==='4') sizeGraphicProof(panel);
  if(kind==='monitor') {
    const image=panel.querySelector('[data-graphics-image]');
    const path=galleryPath(scene.frames.s2a2);
    if(image.getAttribute('src')!==path) image.src=path;
    return;
  }
  const key=panel.dataset.proof,p=galleryValues();
  const values=galleryInspectionLevels(panel,key,p);
  const selected=p[key];
  const selection=JSON.stringify([selected,
    galleryPair(key,p,values[0]),galleryPair(key,p,values.at(-1))]);
  if(panel.selection!==selection || !values.includes(panel.sample)) {
    panel.selection=selection;
    panel.sample=undefined;
  }
  if(!values.includes(panel.reference)) panel.reference=undefined;
  const preset=key==='quality',compareVersions=key==='fsrVersion';
  const value=compareVersions?(selected||values[1]):panel.sample??selected??(preset?presetExample():values[0]);
  const step=values.indexOf(value);
  // A custom mix has no predecessor. Its labelled example can still be
  // compared with any explicit reference. Individual controls start at
  // their base level and can opt into following the previous visible stop.
  const canStep=step>0 && values.length>2 && (!preset || selected!==undefined || panel.sample!==undefined);
  const following=canStep && panel.reference===undefined && (preset || panel.followPrevious===true);
  // When the chosen level is the lowest, compare it with a distinct sample.
  const baseline=following?values[step-1]:values[step===0 && values.length>1?1:0];
  const original=panel.reference??baseline;
  const left=galleryPair(key,p,original),right=galleryPair(key,p,value);
  const a=scene.frames[left], b=scene.frames[right];
  const context=galleryContext(key,p,value);
  const samplePreset=preset && (nativeSnapshot?.installation?.version==='1.00'||p.fsrMode!==0||!selected);
  const fsrLink=panel.querySelector('.proof-fsr');
  if(fsrLink) {
    const comparesFSR=key==='worldGrid'||key==='fsrMode'||compareVersions;
    const example=panel.querySelector('.proof-example');
    example.hidden=!(samplePreset || (p.fsrMode&&!comparesFSR) || panel.sample!==undefined);
    example.title=translateLauncher(homeText('proofSample'));
    fsrLink.hidden=(!p.fsrMode && !compareVersions && key!=='fsrMode')||!p.fsrVersion;
    fsrLink.textContent=key==='fsrMode'?'FSR '+p.fsrVersion:'FSR';
    if(key==='fsrMode')fsrLink.title=translateLauncher(homeText('fsrVersion'));
    if(!fsrLink.hidden && !comparesFSR){
      example.textContent=homeLanguage==='ru'?'Без FSR':'FSR off';
      example.title=homeLanguage==='ru'?'Пример без FSR. Нажмите FSR для сравнения режимов.':'Sample without FSR. Select FSR to compare modes.';
    }else {
      example.hidden=!(samplePreset || panel.sample!==undefined);
      example.textContent=homeLanguage==='ru'?'Пример':homeText('proofSample');
    }
    if(compareVersions && !p.fsrMode){example.hidden=false;example.textContent='Native AA'}
    // These archived captures predate the final-pass FSR bypass.
    if(comparesFSR && [left,right].some(id=>/f[1-4]$/.test(id))){
      example.hidden=false;
      example.textContent=homeLanguage==='ru'?'Архив · SMAA':'Archive · SMAA';
      example.title=homeLanguage==='ru'?'Кадры записаны с дополнительным SMAA и резкостью. В игре после FSR они отключены.':'Captured with extra SMAA and sharpening. The game now skips both after FSR.';
    }
  }
  const onLeft=compareVersions && !!p.fsrMode && original===selected;
  const base=panel.querySelector('[data-proof-base]');
  const label=panel.querySelector('[data-proof-caption]');
  const reference=homeText(compareVersions?(onLeft?'proofSelected':'proofSample'):
    key==='sharp'?'proofBase':'proofLeft');
  const caption=homeText(value===selected && !samplePreset && (!compareVersions || p.fsrMode)?'proofSelected':'proofSample');
  base.hidden=preset;
  label.hidden=preset;
  if(base.textContent!==reference) base.textContent=reference;
  if(label.textContent!==caption) label.textContent=caption;
  panel.toggleAttribute('data-selected-left',onLeft);
  if(preset && !panel.querySelector('.mosaic-heading')) refreshPresetExample(panel,p,value);
  updateProofPickers(panel,key,original,value,values,canStep,following);
  const identity=JSON.stringify([scene.op,key,original,value,left,right,selection,context]);
  if(!changeScene && panel.lastPair===identity) return;
  panel.lastPair=identity;
  const id=panel.requestId=(panel.requestId||0)+1;
  const active=()=>panel.isConnected && panel.requestId===id;
  cancelAnimationFrame(panel.paintRequest);
  clearTimeout(panel.debounce);
  setProofLabel(panel.querySelector('[data-proof-left]'),key,original,p);
  setProofLabel(panel.querySelector('[data-proof-right]'),key,value,p);
  const separate=key==='quality'||key==='textureLod'||key==='modelLod';
  panel.querySelector('[data-proof-context]').textContent=context+
    (separate && scene.op===5?' · '+homeText('proofWeather'):'');
  const pairFocus=scene.pairFocus?.[left+'/'+right]||scene.pairFocus?.[right+'/'+left];
  panel.comparisonFocus=pairFocus||scene.focus[key==='gfxShadows'?'shadowAtlas':key];
  panel.centerFocus=!!pairFocus;
  // Keep the user's zoom point while switching levels on the same operation.
  if(panel.dataset.op!==String(scene.op) || panel.focusKey!==key) {
    panel.focusKey=key;
    focusGraphicComparison(panel);
  }
  const message=panel.querySelector('.proof-message');
  const suggestion=scene.hints[left+'/'+right]??scene.hints[right+'/'+left];
  message.textContent=selected===undefined?(panel.closest('.mosaic')?'':homeText('proofCustom')):
    a===b ? homeText(original===value?'proofSame':'proofNoDelta'):suggestion!==undefined?homeText('proofSubtle'):'';
  if(suggestion) {
    const link=document.createElement('button');
    link.type='button';
    link.dataset.proofSuggest=String(suggestion);
    link.textContent=homeText('proofSuggest')+' '+String(suggestion).padStart(2,'0');
    message.append(' ',link);
  }
  message.hidden=!message.textContent;
  panel.toggleAttribute('data-updating',panel.dataset.loaded===String(scene.op) && key==='sharp');
  panel.setAttribute('aria-busy','true');
  panel.dataset.op=String(scene.op);
  panel.dataset.selected=selected??'custom';
  panel.dataset.shown=String(value);
  const planes=panel.querySelectorAll('.proof-plane');
  const draw=async()=>{
    if(!active()) return;
    try {
      const loaded=new Map();
      const load=ref=>{
        if(!loaded.has(ref)) loaded.set(ref,proofImage(ref));
        return loaded.get(ref);
      };
      const sameScene=panel.dataset.loaded===String(scene.op);
      const sameLeft=sameScene && panel.dataset.left===left;
      const leftImage=sameLeft && planes[0].firstElementChild ?
        Promise.resolve(planes[0].firstElementChild):proofPhoto(scene,key,a,load,active);
      const sameRight=sameScene && panel.dataset.right===right && planes[1].firstElementChild;
      const rightImage=key==='sharp' && !b ? sharpPhoto(panel,scene,value,active) :
        a===b?leftImage:sameRight||proofPhoto(scene,key,b,load,active);
      const [before,after]=await Promise.all([leftImage,rightImage]);
      if(!active()) return;
      replaceProofPhoto(planes[0],before);
      replaceProofPhoto(planes[1],before===after?null:after);
      panel.dataset.left=left;
      panel.dataset.right=right;
      panel.dataset.loaded=String(scene.op);
      panel.removeAttribute('data-failed');
      if(key==='sharp' && b && panel.casImage) {
        // A fast drag can cross several pre-rendered strengths. Keep the shader
        // warm for the drag only, and free the source on a settled static value.
        panel.debounce=setTimeout(()=>releasePhotoCas(panel),700);
      }
    } catch {
      if(!active()) return;
      panel.lastPair='';
      for(const plane of planes) replaceProofPhoto(plane);
      panel.setAttribute('data-failed','');
      message.textContent=homeText('proofMissing');
      message.hidden=false;
    } finally {
      if(active()) {
        delete panel.dataset.updating;
        panel.setAttribute('aria-busy','false');
      }
    }
  };
  // Only decode the final pair requested before the next paint.
  if(key==='sharp' && !b) panel.debounce=setTimeout(draw,48);
  else panel.paintRequest=requestAnimationFrame(draw);
}

function expandGraphicFrame(panel) {
  closeProofPicker(panel);
  const prior=panel.closest('dialog');
  if(prior) { prior.close(); return; }
  const dialog=document.createElement('dialog');
  const marker=document.createComment('comparison');
  dialog.className='proof-dialog';
  dialog.setAttribute('aria-label',homeText('compareGfx'));
  const button=panel.querySelector('[data-proof-expand]');
  panel.before(marker);
  main.querySelector('.graphics-page').append(dialog);
  dialog.append(panel);
  button.setAttribute('aria-label',homeText('proofCollapse'));
  button.innerHTML=icon('back');
  dialog.onclose=()=>{
    closeProofPicker(panel);
    if(marker.isConnected) marker.replaceWith(panel);
    button.innerHTML=icon('proofFullscreen');
    button.setAttribute('aria-label',homeText('proofExpand'));
    dialog.remove();
    button.focus({preventScroll:true});
  };
  dialog.addEventListener('keydown',e=>{
    if(e.key==='Escape') {
      e.stopPropagation();
      e.preventDefault();
      dialog.close();
    }
  },true);
  dialog.onclick=e=>{if(e.target===dialog)dialog.close()};
  dialog.showModal();
  button.focus({preventScroll:true});
}
main.addEventListener('click',event=>{
  const button=event.target.closest('button');
  if(!button) return;
  if(button.dataset.example) {
    const key=button.dataset.example;
    const current=main.querySelector('.quality-proof');
    if(current) {
      hideGraphicProof(current,false,current.dataset.proof===key);
      if(current.dataset.proof===key) {syncSettingsScrollFade();return;}
    }
    const panel=showGraphicProof(key);
    if(key==='quality') panel.querySelector('[data-proof-side]')?.focus({preventScroll:true});
    if(!reduceMotion.matches) panel.animate([{opacity:.25,transform:'translateY(-4px)'},{opacity:1,transform:'none'}],
        {duration:185,easing:motionCurve});
    const scroll=panel.closest('.settings-scroll');
    const oversized=scroll && panel.offsetHeight+16>scroll.clientHeight;
    const wide=getComputedStyle(panel).position==='sticky';
    const reveal=wide?button.closest('.row,.quality-select'):panel;
    if(!panel.closest('.mosaic-view')||scroll?.clientWidth<=640) reveal.scrollIntoView({block:wide?'nearest':oversized?'start':'nearest',behavior:reduceMotion.matches?'instant':'smooth'});
    syncSettingsScrollFade();
    return;
  }
  const panel=button.closest('.quality-proof');
  if(!panel) return;
  if(button.dataset.proofSide) {
    toggleProofPicker(button);
    return;
  }
  if(button.closest('.proof-list')) {
    const reference=button.dataset.proofReference!==undefined || button.hasAttribute('data-proof-previous');
    const raw=reference?button.dataset.proofReference:button.dataset.proofValue;
    const next=raw===undefined||['quality','gfxShadows'].includes(panel.dataset.proof)?raw:Number(raw);
    if(reference) panel.followPrevious=button.hasAttribute('data-proof-previous');
    panel[reference?'reference':'sample']=next;
    closeProofPicker(panel,true);
    refreshGraphicFrame(panel);
    return;
  }
  if(button.hasAttribute('data-proof-close')) {
    const dialog=panel.closest('dialog');
    if(dialog) {
      dialog.addEventListener('close',()=>{hideGraphicProof(panel,true);syncSettingsScrollFade();},{once:true});
      dialog.close();
    }
    else {hideGraphicProof(panel,true);syncSettingsScrollFade();}
    return;
  }
  if(button.dataset.proofInspect) {
    const target=main.querySelector('[data-example="'+button.dataset.proofInspect+'"]');
    if(!target) return;
    const move=()=>{
      if(!target.isConnected) return;
      revealSetting(target);
      target.click();
      target.focus({preventScroll:true});
    };
    const dialog=panel.closest('dialog');
    if(dialog) {dialog.addEventListener('close',move,{once:true});dialog.close();}
    else move();
    return;
  }
  if(button.hasAttribute('data-proof-expand')) expandGraphicFrame(panel);
  if(button.dataset.proofSuggest) {
    const target=Number(button.dataset.proofSuggest)-1;
    stepGraphicsScene(panel,target-graphicsPreviewState.frames[panel.dataset.graphicsFrame]);
    panel.querySelector('[data-frame-divider]').focus({preventScroll:true});
  }
  if(button.dataset.proofZoom) {
    panel.dataset.zoom=button.dataset.proofZoom;
    panel.querySelector('.quality-split').onmousemove=Number(panel.dataset.zoom)>1?moveGraphicsZoom:null;
    panel.style.setProperty('--magnification',panel.dataset.zoom);
    for(const z of panel.querySelectorAll('[data-proof-zoom]'))
      z.setAttribute('aria-pressed',String(z===button));
    focusGraphicComparison(panel);
  }
});
main.addEventListener('toggle',event=>{
  const section=event.target;
  if(!section.dataset?.graphicsSection || !section.isConnected) return;
  for(const frame of section.querySelectorAll('[data-graphics-frame]')) {
    if(section.open) refreshGraphicFrame(frame);
    else clearGraphicFrame(frame);
  }
},true);
main.addEventListener('pointerdown',event=>{
  const frame=event.target.closest('.quality-split');
  if(!frame || event.target.closest('[data-graphics-osd]') || event.button!==0 || event.target.closest('[data-frame-divider]')) return;
  const rect=frame.getBoundingClientRect();
  const divider=frame.querySelector('[data-frame-divider]');
  const id=event.pointerId;
  frame.setPointerCapture(id);
  const move=e=>{
    if(e.pointerId===id) setFrameDivider(divider,(e.clientX-rect.left)*100/rect.width);
  };
  frame.onpointermove=move;
  frame.onlostpointercapture=()=>{frame.onpointermove=null;};
  move(event);
  divider.focus({preventScroll:true});
  event.preventDefault();
});
function moveGraphicsZoom(event) {
  if(event.buttons || event.target.closest('[data-frame-divider]')) return;
  const frame=event.currentTarget;
  const panel=frame.closest('.quality-proof');
  const r=frame.getBoundingClientRect();
  panel.style.setProperty('--focus',(event.clientX-r.left)*100/r.width+'% '+(event.clientY-r.top)*100/r.height+'%');
}


