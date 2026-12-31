
/* Keep input, focus and scroll synchronous. Animate only the changed surface. */
function revealLayers(nodes) {
  if (reduceMotion.matches || document.hidden) return;
  let index=0;
  for (const node of nodes) {
    if (index===5) break;
    if (!node || !node.getClientRects().length) continue;
    node.getAnimations().find(effect=>effect.id==='launcher-reveal')?.cancel();
    node.animate([{opacity:.32,translate:'0 6px'},{opacity:1,translate:'0 0'}],
      {id:'launcher-reveal',duration:245,delay:index++*32,fill:'backwards',easing:'cubic-bezier(.18,.78,.26,1)'});
  }
}
// A shared curve and distance keep whole pages and profile transitions in sync.
function animateLauncherSurface(node,closing=false,from=null) {
  const away={opacity:0,transform:'translate(-2px,6px) scale(.978)'};
  const rest={opacity:1,transform:'none'};
  return node.animate([from??(closing?rest:away),closing?away:rest],closing?
    {id:'launcher-exit',duration:235,easing:'cubic-bezier(.36,.04,.48,1)',fill:'forwards'}:
    {id:'launcher-enter',duration:255,easing:motionCurve});
}
function enterLauncherSurface() {
  settingsMotion=animateLauncherSurface(main);
}
// Keep popup overflow available through the exit, even after focus returns to the trigger.
new MutationObserver(records=>{
  for(const {target} of records){
    if(!target.matches('.grade-picker'))continue;
    const panel=target.querySelector('.grade-panel');
    if(!panel || target.dataset.open==='true'||reduceMotion.matches){
      delete target.dataset.folding;
      continue;
    }
    target.dataset.folding='';
    const transitions=panel.getAnimations().map(a=>a.finished);
    Promise.allSettled(transitions).then(()=>{
      if(!panel.getAnimations().length)delete target.dataset.folding;
    });
  }
}).observe(main,{attributes:true,attributeFilter:['data-open'],subtree:true});
document.addEventListener('click',event=>{
  if(reduceMotion.matches || document.hidden)return;
  const target=event.target.closest('button:enabled,summary,[role="switch"]');
  if(!target)return;
  if(target.matches('[data-status-choice],[data-trophy-rank]')){
    requestAnimationFrame(()=>revealLayers(main.querySelectorAll('.tg .items > *')));
  }
  // Fade a press highlight without resizing, changing borders or moving the hit target.
  // A repeated press restarts the highlight without stacking compositor effects.
  target.getAnimations().find(effect=>effect.id==='launcher-press')?.cancel();
  target.animate([{opacity:.78},{opacity:1}],
    {id:'launcher-press',duration:230,easing:'ease-out'});
},true);
reduceMotion.addEventListener('change',()=>{
  if(reduceMotion.matches) for(const effect of document.getAnimations()){
    if(effect.id==='launcher-exit'||effect.id==='launcher-enter')effect.finish();
    if(effect.id==='launcher-reveal'||effect.id==='launcher-press')effect.cancel();
  }
});

function closeLauncherSurface(destination,from) {
  const initialLocale=launcherLocale;
  const exit=animateLauncherSurface(main,true,from);
  settingsMotion=exit;
  exit.onfinish=()=>{
    if(settingsMotion!==exit)return;
    if(main.querySelector('[data-graphics-frame]')) detachGraphicsComparison(destination);
    main.removeAttribute('data-settings-panel');
    main.removeAttribute('aria-labelledby');
    main.replaceChildren();
    launcher.dataset.page=destination;
    delete launcher.dataset.leaving;
    settingsMotion=null;
    exit.cancel();
    // A language choice during the exit can arrive before render accepts the new page.
    if (initialLocale!==launcherLocale && currentPage()===destination) render();
  };
}

// A single dialog hosts both views. Finish fading the old one before
// changing its width, scroll position and keyboard focus.
let setupExit;
function closeStorageSurface(){
  if(setupExit)return;
  const old=byId('game-setup-storage');
  const exit=old.animate([{opacity:1,translate:'0px'},{opacity:0,translate:'7px'}],
    {id:'launcher-exit',duration:155,easing:'ease-in',fill:'forwards'});
  setupExit=exit;
  exit.onfinish=()=>{
    setupExit=null;
    exit.cancel();
    if(!gameSetup.open||old.hidden)return;
    showGameSetupStorage(false,false);
    gameSetup.querySelector('[data-game-storage-open]').focus({preventScroll:true});
  };
}
gameSetup.addEventListener('close',()=>{setupExit?.cancel();setupExit=null});
