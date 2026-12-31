let fadeMenuMusicForLaunch=()=>{};
// One source per launcher document. The buffer loops inside the audio engine.
function startMenuMusic() {
  if (document.getElementById('menu-music')) return;
  const panel=document.createElement('section');
  panel.id='menu-music';
  panel.innerHTML=`
    <button class="transport" type="button">
      <span class="record" aria-hidden="true"><svg viewBox="0 0 40 40" fill="none" stroke="currentColor" stroke-width="1.55" stroke-linecap="round">
        <circle cx="20" cy="20" r="17"/>
        <circle cx="20" cy="20" r="6" fill="currentColor" fill-opacity=".16"/>
        <circle cx="20" cy="20" r="1.65" fill="currentColor" stroke="none"/>
        <path d="M7 20a13 13 0 0 1 13-13M33 20a13 13 0 0 1-13 13"/>
        <path opacity=".65" d="M10.5 20a9.5 9.5 0 0 1 9.5-9.5M29.5 20a9.5 9.5 0 0 1-9.5 9.5"/>
        <path d="m27.5 10 1.8-2.4" stroke-width="2.1"/>
      </svg></span>
      <svg class="action" viewBox="0 0 24 24" aria-hidden="true"><path class="pause" d="M6 4h4v16H6zm8 0h4v16h-4z"/><path class="play" d="M6 3l14 9-14 9z"/></svg>
    </button>
    <div class="music-info">
      <div class="music-title">Black Standard <span>(by VasyanVC)</span></div>
      <div class="wave">
        <svg viewBox="0 0 200 24" preserveAspectRatio="none" aria-hidden="true">
          <defs><linearGradient id="track-fill"><stop stop-color="#ff801c"/><stop stop-color="#82848a"/></linearGradient></defs>
          <path stroke="url(#track-fill)" stroke-width="2.6" stroke-linecap="round"/>
        </svg>
        <span class="cue" aria-hidden="true"><span></span></span>
        <input class="timeline" type="range" min="0" max="60" step=".01" data-button-step="100" value="0">
      </div>
    </div>
    <div class="volume">
        <div class="volume-pop"><input type="range" min="0" max="100" step="1" value="65">
        </div><output></output>
        <button type="button" class="music-mute">
          <svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true">
            <path d="M3 9h4l5-4v14l-5-4H3z"/>
            <path class="waves" d="M16 8a6 6 0 0 1 0 8m3-11a10 10 0 0 1 0 14"/>
            <path class="cross" d="m16 9 6 6m0-6-6 6"/>
          </svg>
        </button>
    </div>`;
  // RMS of 50 equal windows from black-standard.wav, normalized to 4–21 units.
  const heights=[7,10,10,10,11,11,12,13,17,15,16,15,14,17,15,14,15,19,14,15,12,12,7,4,8,8,11,10,16,18,18,20,16,20,19,20,17,18,21,19,21,18,20,14,14,14,10,11,7,9];
  const bars=panel.querySelector('.wave path');
  const record=panel.querySelector('.record svg');
  const reduced=matchMedia('(prefers-reduced-motion: reduce)');
  let envelope;
  const pulses=new Float64Array(heights.length/2);
  // Normalize 20 ms RMS windows against the surrounding music before output gain.
  function measure(audio) {
    const samples=audio.getChannelData(0);
    const step=Math.round(audio.sampleRate/50);
    const levels=new Float32Array(Math.ceil(samples.length/step));
    for (let i=0;i<levels.length;i++) {
      let sum=0;
      const end=Math.min(samples.length,(i+1)*step);
      for (let j=i*step;j<end;j++) sum+=samples[j]*samples[j];
      levels[i]=Math.sqrt(sum/step);
    }
    return levels.map((v,i)=>{
      let mean=0;
      for(let j=-20;j<=20;j++) mean+=levels[(i+j+levels.length)%levels.length];
      return Math.max(-1,Math.min(1,(v/(mean/41+.00001)-1)*1.8));
    });
  }
  function drawWave(t) {
    const n=envelope?.length;
    const frame=n ? t*n/Number(timeline.max) : 0;
    const animated=n && !reduced.matches;
    // Each mirrored pair uses the same sample but retains its own base height.
    if(animated) {
      for(let i=0;i<pulses.length;i++) {
        const pos=frame+n-(pulses.length-.5-i)*.8;
        const j=Math.floor(pos), mix=pos-j;
        const a=envelope[j%n], b=envelope[(j+1)%n];
        pulses[i]=(envelope[(j-1)%n]+2*a+b+mix*(b+envelope[(j+2)%n]-a-envelope[(j-1)%n]))/4;
      }
    }
    let path='';
    for(let i=0;i<heights.length;i++) {
      let h=heights[i];
      if(animated) {
        const pulse=pulses[Math.min(i,heights.length-1-i)];
        h=Math.round(Math.max(3,Math.min(21,h*.88+6*pulse))*10)/10;
      }
      path+='M'+(2+i*4)+' '+(12-h/2)+'v'+h;
    }
    bars.setAttribute('d',path);
  }
  drawWave(0);
  const stops=panel.querySelectorAll('.wave stop');
  document.body.append(panel);
  const slider=panel.querySelector('.volume input'), button=panel.querySelector('.music-mute');
  const volumeBox=panel.querySelector('.volume');
  const hoverDelay=350;
  let volumeTimer;
  function cancelReveal() {
    clearTimeout(volumeTimer);
    volumeBox.classList.remove('revealed');
  }
  volumeBox.onpointerenter=event=>{
    clearTimeout(volumeTimer);
    if (volumeBox.classList.contains('revealed')) return;
    if (event.pointerType==='touch') {
      volumeBox.classList.add('revealed');
      return;
    }
    volumeTimer=setTimeout(()=>{
      if (!panel.hidden && !document.hidden && volumeBox.matches(':hover'))
        volumeBox.classList.add('revealed');
    },hoverDelay);
  };
  volumeBox.onpointercancel=cancelReveal;
  function deferDismiss() {
    clearTimeout(volumeTimer);
    // Keep an already open panel interactive during a brief pointer excursion.
    if (!volumeBox.matches('.revealed,:focus-within')) return;
    volumeBox.classList.add('revealed');
    volumeTimer=setTimeout(cancelReveal,hoverDelay);
  }
  volumeBox.onpointerleave=event=>{
    deferDismiss();
    if (!event.buttons && volumeBox.contains(document.activeElement)) document.activeElement.blur();
  };
  const mark=document.querySelector('.brand-wordmark'), corner=byId('footer-quick');
  const popup=byId('corner-menu'), rail=byId('primary-menu');
  const key='reclassified.menuMusic.v1';
  const transport=panel.querySelector('.transport'), timeline=panel.querySelector('.timeline');

  let dragging=null, previewTime=0;
  let paused=false, offset=0, started=0, buffer, tick, silentSince=null;
  let muted=false, previous=65, context, gain, source, releaseTimer, releaseDue=0, disposed=false;
  try {
    const saved=JSON.parse(localStorage.getItem(key));
    if (Number.isInteger(saved?.volume) && saved.volume>=0 && saved.volume<=100) {
      slider.value=saved.volume;
      muted=saved.muted===true;
      paused=saved.paused===true;
      if (paused && Number.isFinite(saved.offset) && saved.offset>=0 && saved.offset<60) offset=saved.offset;
      previous=Number(slider.value)||(Number.isInteger(saved.previous) && saved.previous>0 && saved.previous<=100 ? saved.previous : 65);
    }
  } catch {}
  function place() {
    const logo=mark.getBoundingClientRect(), tools=corner.getBoundingClientRect();
    const navigation=rail.getBoundingClientRect();
    const open=corner.dataset.open==='true';
    const bounds=popup.getBoundingClientRect();
    const right=open?Math.min(tools.left,bounds.left):tools.left;
    let x=Math.ceil(logo.right+18), y=Math.max(8,Math.round(logo.top+logo.height/2-27));
    // At some zoom levels Play is wider than the logo above it.
    if(y+62>navigation.top)x=Math.max(x,Math.ceil(navigation.right+12));
    let width=Math.min(302,Math.floor(right-14-x));
    if (width>=245) {
      x+=Math.min(80,Math.floor(right-14-x-width));
    } else {
      const room=innerWidth-navigation.right-25;
      width=Math.min(260,Math.floor(room));
      x=Math.floor(innerWidth-width-12);
      y=Math.ceil(Math.max(logo.bottom,tools.bottom,open?bounds.bottom:0)+12);
    }
    panel.hidden=launcher.dataset.page!=='play' || width<146 || y+70>innerHeight;
    if (panel.hidden) cancelReveal();
    panel.classList.toggle('mini',width<294);
    panel.classList.toggle('tiny',width<217);
    panel.classList.toggle('micro',width<165);
    Object.assign(panel.style,{left:x+'px',top:y+'px',width:width+'px'});
  }
  function reposition() {
    const hidden=panel.hidden;
    place();
    // Resizing the SVG does not change the playhead or the audio envelope.
    if (hidden!==panel.hidden) progress();
  }
  let target=0, opening=true;
  const fadeOutMs=540;
  fadeMenuMusicForLaunch=()=>{
    if (!source || context.state!=='running' || !target) return;
    target=0;
    opening=true;
    gain.gain.setTargetAtTime(0,context.currentTime,fadeOutMs/6000);
    return new Promise(resolve=>setTimeout(resolve,fadeOutMs));
  };
  function position() {
    if (silentSince!==null)
      return (offset+(performance.now()-silentSince)/1000)%Number(timeline.max);
    return source ? (offset+context.currentTime-started)%buffer.duration : offset;
  }
  function progress() {
    clearTimeout(tick);
    const t=dragging===null ? position() : Number(timeline.value);
    timeline.value=t;
    for (const stop of stops) stop.setAttribute('offset',t/Number(timeline.max));
    if (dragging!==null || (!source && silentSince===null) || disposed || document.hidden || panel.hidden || launcher.hasAttribute('data-launching')) return;
    if (!reduced.matches && (silentSince!==null || context?.state==='running')) {
      // Until the first decode, only the progress gradient changes.
      if (envelope) drawWave(t);
      // Reuse waveform frames instead of compositing a second animation at
      // the display refresh rate. The record still makes one turn per 5 s.
      if(panel.classList.contains('playing')) record.style.transform='rotate('+(t%5)*72+'deg)';
    }
    // Sample the absolute clock even when the compositor skips frames. Keep
    // just one wakeup, independent of the monitor refresh rate.
    const quiet=reduced.matches || muted || !Number(slider.value);
    tick=setTimeout(progress,quiet ? 96 : 32);
  }
  function move(to) {
    source?.stop();
    source=null;
    offset=to;
    silentSince=!paused && !buffer && (silentSince!==null || panel.dataset.duration) ? performance.now() : null;
    if (buffer && !paused) {
      source=context.createBufferSource();
      source.buffer=buffer;
      source.loop=true;
      source.connect(gain);
      started=context.currentTime;
      source.start(0,offset);
    }
    progress();
  }
  function seek(to) {
    move(Math.min(Number(timeline.max)-.01,Math.max(0,to)));
    if (paused) save();
  }
  const cue=panel.querySelector('.cue');
  const wave=timeline.parentElement;
  function preview(event) {
    if (timeline.disabled || (dragging!==null && dragging!==event.pointerId)) return;
    const rect=timeline.getBoundingClientRect();
    if (!rect.width) return;
    const x=Math.max(0,Math.min(rect.width,event.clientX-rect.left));
    const time=Number(timeline.max)*x/rect.width;
    const seconds=Math.round(time);
    cue.style.left=x+'px';
    cue.firstElementChild.style.left=(Math.max(20,Math.min(rect.width-20,x))-x)+'px';
    cue.firstElementChild.textContent=Math.floor(seconds/60)+':'+String(seconds%60).padStart(2,'0');
    if (dragging!==null) {
      previewTime=time;
      timeline.value=time;
      progress();
    }
    return time;
  }
  timeline.onpointerenter=timeline.onpointermove=preview;
  // WebView2 also moves a native range on touch, even with pointer capture.
  // Only the captured pointer should preview a seek and commit it on release.
  timeline.addEventListener('touchstart',event=>{
    if (event.cancelable) event.preventDefault();
  },{passive:false});
  timeline.onpointerdown=event=>{
    if (timeline.disabled || event.button!==0) return;
    event.preventDefault();
    if (dragging!==null) return;
    dragging=event.pointerId;
    timeline.setPointerCapture(dragging);
    wave.classList.add('scrubbing');
    preview(event);
  };
  timeline.onpointerup=event=>{
    if (dragging!==event.pointerId) return;
    const time=preview(event);
    dragging=null;
    wave.classList.remove('scrubbing');
    if (Number.isFinite(time)) seek(time);
    else progress();
  };
  timeline.onpointercancel=timeline.onlostpointercapture=event=>{
    if (dragging!==event.pointerId) return;
    dragging=null;
    wave.classList.remove('scrubbing');
    progress();
  };
  timeline.oninput=()=>{
    if (dragging===null) seek(Number(timeline.value));
    else timeline.value=previewTime;
  };
  // Keep the pointer precise but let a key or a pad press seek one second.
  timeline.onkeydown=event=>{
    if (event.ctrlKey || event.metaKey || event.altKey || dragging!==null) return;
    const direction={ArrowLeft:-1,ArrowRight:1,ArrowUp:1,ArrowDown:-1}[event.key];
    if (!direction) return;
    event.preventDefault();
    const before=timeline.value;
    timeline.stepUp(direction*Number(timeline.dataset.buttonStep));
    if (timeline.value!==before) {
      seek(Number(timeline.value));
      timeline.dispatchEvent(new Event('change',{bubbles:true}));
    }
  };
  // Keep the playhead and the small envelope, not a minute of stereo PCM.
  function releaseAudio(advanceSilently=false) {
    clearTimeout(releaseTimer);
    releaseTimer=undefined;
    // Keep the silent clock's current position if loading fails before Retry.
    if (advanceSilently || silentSince!==null) offset=position();
    silentSince=advanceSilently ? performance.now() : null;
    source?.stop();
    source=null;
    buffer=gain=null;
    if(disposed)envelope=null;
    target=0;
    if (context) {
      context.onstatechange=null;
      context.close().catch(()=>{});
      context=null;
    }
  }
  transport.onclick=()=>{
    if (panel.dataset.error) {
      delete panel.dataset.error;
      update();
      return;
    }
    paused=!paused;
    move(position());
    save();
  };
  function update() {
    const volume=Number(slider.value), silent=muted||!volume;
    const label=setupText("Музыка меню|Menu music|Menümusik|Musique du menu|Música del menú|Musica del menu|Muzyka w menu|メニューの音楽");
    panel.setAttribute('aria-label',label);
    slider.setAttribute('aria-label',label);
    slider.style.setProperty('--level',volume+'%');
    const failed=Boolean(panel.dataset.error);
    panel.querySelector('output').textContent=failed?'—':volume+'%';
    button.disabled=slider.disabled=timeline.disabled=failed;
    const action=silent
      ?setupText("Включить музыку меню|Unmute menu music|Menümusik einschalten|Rétablir la musique du menu|Activar la música del menú|Riattiva la musica del menu|Włącz muzykę w menu|メニューの音楽のミュートを解除")
      :setupText("Выключить музыку меню|Mute menu music|Menümusik stummschalten|Couper la musique du menu|Silenciar la música del menú|Disattiva la musica del menu|Wycisz muzykę w menu|メニューの音楽をミュート");
    button.setAttribute('aria-label',action);
    button.setAttribute('aria-pressed',String(silent));
    for (const [el,name] of [
      [timeline,setupText("Позиция в треке|Track position|Wiedergabeposition|Position de lecture|Posición de reproducción|Posizione di riproduzione|Pozycja odtwarzania|再生位置")],
      [transport,paused?setupText("Продолжить|Resume|Fortsetzen|Reprendre|Reanudar|Riprendi|Wznów|再生を再開"):setupText("Пауза|Pause|Pause|Pause|Pausar|Pausa|Wstrzymaj|一時停止")],
    ]) {if(el!==timeline) el.title=name;el.setAttribute('aria-label',name);}
    if (failed) {
      const retry=setupText("Не удалось загрузить музыку. Повторить|Music unavailable. Retry|Musik nicht verfügbar. Erneut versuchen|Musique indisponible. Réessayer|Música no disponible. Reintentar|Musica non disponibile. Riprova|Muzyka jest niedostępna. Spróbuj ponownie|音楽を読み込めませんでした。再試行");
      transport.title=retry;
      transport.setAttribute('aria-label',retry);
    }
    panel.classList.toggle('paused',paused || failed);
    const ready=!paused && !document.hidden && !launcher.hasAttribute('data-launching')
      && launcher.dataset.page!=='sound' && !document.body.hasAttribute('data-intro');
    const active=ready && !silent;
    // A cold start with saved mute or zero volume has no decoded buffer.
    // Keep the track position live without fetching or decoding silent audio.
    if(ready && silent && !failed && !disposed && !context && silentSince===null)
      silentSince=performance.now();
    progress();
    const next=active?volume/100:0;
    if (gain && context.state==='running' && (source || !next) && next!==target) {
      target=next;
      gain.gain.setTargetAtTime(target,context.currentTime,opening && active ? .36 : .028);
      if (active) opening=false;
    }
    panel.classList.toggle('playing',Boolean(active && source && context.state==='running'));
    // The sound-test page fades the soundtrack to silence as well. If it
    // stays open, free the decoded audio but preserve the musical position.
    const releaseDelay=document.hidden?1200:15000;
    if (active) {
      clearTimeout(releaseTimer);
      releaseTimer=undefined;
    } else if (context && !disposed && (!releaseTimer || releaseDue>performance.now()+releaseDelay)) {
      // A minimized WebView can suspend before the normal mute timeout.
      clearTimeout(releaseTimer);
      releaseDue=performance.now()+releaseDelay;
      releaseTimer=setTimeout(()=>{
        releaseTimer=undefined;
        if (context && (paused || muted || !Number(slider.value) || document.hidden ||
            launcher.dataset.page==='sound' || launcher.hasAttribute('data-launching') ||
            document.body.hasAttribute('data-intro'))) {
          releaseAudio(!paused && !!panel.dataset.duration);
          progress();
        }
      },releaseDelay);
    }
    if (active && !context && !disposed && !panel.dataset.error) load();
  }
  async function load() {
    let owner;
    try {
      owner=context=new AudioContext({sampleRate:44100});
      context.onstatechange=update;
      gain=context.createGain();
      gain.gain.value=0;
      gain.connect(context.destination);
      const response=await fetch('on-demand/black-standard.wav');
      if(!response.ok) throw new Error('Missing soundtrack');
      const bytes=await response.arrayBuffer();
      if (owner!==context) return;
      const decoded=await owner.decodeAudioData(bytes);
      if (owner!==context) return;
      buffer=decoded;
      envelope??=measure(buffer);
      timeline.max=buffer.duration;
      move(position());
      panel.dataset.duration=String(buffer.duration);
      update();
    } catch {
      if (disposed || (owner && owner!==context)) return;
      releaseAudio();
      panel.dataset.error='audio';
      dragging=null;
      wave.classList.remove('scrubbing');
      update();
    }
  }
  function save() {
    opening=false;
    try {localStorage.setItem(key,JSON.stringify({volume:Number(slider.value),muted,previous,paused,offset:paused?offset:0}));} catch {}
    update();
  }
  slider.onlostpointercapture=()=>{
    if (!volumeBox.matches(':hover')) {
      deferDismiss();
      slider.blur();
    }
  };
  function applyVolume() {
    muted=false;
    previous=Number(slider.value)||previous;
    save();
  }
  slider.oninput=applyVolume;
  let wheelDelta=0, lastWheel=-Infinity;
  volumeBox.addEventListener('wheel',event=>{
    const mode=event.deltaMode, dy=event.deltaY;
    if (slider.disabled || !dy || event.ctrlKey || event.metaKey || event.shiftKey ||
        event.altKey || Math.abs(event.deltaX)>Math.abs(dy)) return;
    event.preventDefault();
    event.stopPropagation();
    // Accumulate small trackpad events, but cap a single accelerated tick.
    if (event.timeStamp-lastWheel>200 || wheelDelta*dy<0) wheelDelta=0;
    lastWheel=event.timeStamp;
    wheelDelta+=mode===0 ? Math.sign(dy)*Math.min(40,Math.abs(dy)) : Math.sign(dy)*40;
    if (Math.abs(wheelDelta)<40) return;
    const step=Math.sign(wheelDelta);
    wheelDelta-=step*40;
    const level=Number(slider.value);
    const next=Math.max(0,Math.min(100,level-step*2));
    if (next===level) return;
    slider.value=next;
    applyVolume();
  },{passive:false});
  button.onclick=()=>{
    wheelDelta=0;
    if(!Number(slider.value)) {slider.value=previous;muted=false;}
    else muted=!muted;
    save();
  };
  function resume() {
    if (context?.state==='suspended') context.resume().catch(()=>{});
  }
  document.addEventListener('pointerdown',resume,true);
  document.addEventListener('keydown',resume,true);
  document.addEventListener('visibilitychange',update);
  window.addEventListener('pagehide',()=>{
    disposed=true;
    cancelReveal();
    clearTimeout(tick);
    releaseAudio();
  },{once:true});
  const watch=new MutationObserver(changes=>{
    if (!changes.some(change=>change.oldValue!==change.target.getAttribute(change.attributeName))) return;
    place();
    update();
  });
  for(const node of [launcher,document.body,corner,document.documentElement])
    watch.observe(node,{attributes:true,attributeOldValue:true,attributeFilter:['data-page','data-launching','data-open','data-intro','lang']});
  const sizes=new ResizeObserver(reposition);
  for(const node of [mark,corner,popup,rail])sizes.observe(node);
  window.addEventListener('resize',reposition);
  popup.addEventListener('transitionend',reposition);
  place();update();
}

