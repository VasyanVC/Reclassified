// English is the source language for the six additional UI dictionaries.
// Game content keeps its own region and language selection.
for (const item of catalogue.trophies) {
  for (const [locale, entries] of Object.entries(launcherTranslations.trophies)) {
    if (entries[item.id]) item[locale]=entries[item.id];
  }
}

// Match complete error messages only. Paths and free-form diagnostics are never rewritten.
function localizedNativeError(value) {
  if(launcherLocale==='ru'||typeof value!=='string'||!Object.hasOwn(nativeErrorEnglish,value))return value;
  const dict=launcherTranslations.messages[launcherLocale]?.();
  return dict?.[value]??translateLauncher(nativeErrorEnglish[value]);
}
const launcherAria = {
  'Лаунчер Reclassified':'Лаунчер Reclassified|Reclassified launcher|Reclassified-Launcher|Lanceur Reclassified|Lanzador de Reclassified|Launcher Reclassified|Program uruchamiający Reclassified|Reclassified ランチャー',
  'Главное меню':'Главное меню|Main menu|Hauptmenü|Menu principal|Menú principal|Menu principale|Menu główne|メインメニュー',
  'Меню профиля':'Меню профиля|Profile menu|Profilmenü|Menu du profil|Menú del perfil|Menu profilo|Menu profilu|プロフィールメニュー',
  'Размер статистики':'Размер статистики|Statistics size|Statistikgröße|Taille des statistiques|Tamaño de las estadísticas|Dimensioni statistiche|Rozmiar statystyk|統計の表示サイズ',
  'Назад':'Назад|Back|Zurück|Retour|Atrás|Indietro|Wstecz|戻る'
};
function localizedAccessibleName(source) {
  const part=source.split(' · ')[0];
  if(Object.hasOwn(launcherAria,part))
    return [setupText(launcherAria[part]),...source.split(' · ').slice(1).map(translateLauncher)].join(' · ');
  if(!launcherTranslations.messages[launcherLocale])return translateLauncher(source);
  const binding=source.match(/^(.+) · Original (.+) · Input (.+)$/);
  if(binding)return [translateLauncher(binding[1]),setupText('Исходная кнопка|Original|Originaltaste|Touche d’origine|Botón original|Tasto originale|Oryginalny przycisk|元のボタン')+' '+translateLauncher(binding[2]),setupText('Назначено|Input|Eingabe|Entrée|Entrada|Comando|Przypisanie|入力')+' '+translateLauncher(binding[3])].join(' · ');
  const exact=source.match(/^(.+) · exact value (\(ms\))$/);
  if(exact)return translateLauncher(exact[1])+' · '+translateLauncher('exact value')+' '+exact[2];
  return translateLauncher(source);
}
function translateLauncher(value) {
  const dict=launcherTranslations.messages[launcherLocale]?.();
  if (!dict || typeof value!=='string') return value;
  const key=value.trim().replace(/\s+/g,' ');
  if (!key || /https?:\/\//.test(key)) return value;
  if(Object.hasOwn(dict,key))return value.replace(value.trim(),()=>dict[key]);
  if(key.endsWith(' ↗'))return value.replace(value.trim(),()=>translateLauncher(key.slice(0,-2))+' ↗');
  if(!/[a-zA-Z]/.test(key))return value;
  const lookup=s=>Object.hasOwn(dict,s)?dict[s]:s;
  let result=lookup(key);
  if (result===key) {
    const suffix=key.match(/^([\d x×]+ )\((.+)\)$/);
    if (suffix) return suffix[1]+'('+lookup(suffix[2])+')';
    result=key.split(/( · | — |: |\n)/).map(part=>{
      if(Object.hasOwn(dict,part))return dict[part];
      const measured=part.match(/^(.+?)( \([\d.,%×x ]+\))$/);
      if(measured) return lookup(measured[1])+measured[2];
      const match=part.match(/^([(\s]*)(.*?)(\s*[):…]|\s+\d+(?:\s*\/\s*\d+)?)?$/);
      return match?match[1]+lookup(match[2])+(match[3]||''):part;
    }).join('');
  }
  return result===key?value:value.replace(value.trim(),()=>result);
}

function localizeHudDocument(doc) {
  const stored=new WeakMap();
  // Release notes are author-supplied text. Only the surrounding controls use UI translations.
  const skip='style,script,textarea,code,pre,.release-details p,[data-info=license],.project-info a,.project-info [translate=no],.project-credits strong[lang=en],[contenteditable=true],[data-home-language],.home-language-name,.trophy-copy,.account-row-name,.live-identity-name,[data-draft-name],.account-nickname,.footer-nickname,[data-profile-name],[data-preset-name],[data-output-name],[data-identity-locale]';
  const attributes=['title','aria-label','placeholder','alt'];
  function apply(node,attr,raw) {
    if (!raw?.trim()) return;
    // Both triggers localize their own label around the user's exact nickname.
    if (attr==='aria-label' && (node.id==='footer-trigger'||node.id==='account-trigger')) return;
    const cache=stored.get(node)||{};
    const source=cache[attr]?.last===raw?cache[attr].source:raw;
    const last=attr==='aria-label'?localizedAccessibleName(source):translateLauncher(source);
    if (source===last && raw===last) return;
    cache[attr]={source,last};
    stored.set(node,cache);
    if (last!==raw) {
      if (attr) node.setAttribute(attr,last);
      else node.data=last;
    }
  }
  function visit(node) {
    if (node.nodeType===3) {
      if (!node.parentElement?.closest(skip)) apply(node,'',node.data);
    } else if (node.nodeType===1 && !node.closest(skip)) {
      for (const attr of attributes) if (node.hasAttribute(attr)) apply(node,attr,node.getAttribute(attr));
      for (const child of node.childNodes) visit(child);
    }
  }
  const refresh=()=>visit(doc.body);
  let observing=false;
  const observer=new MutationObserver(records=>{
    if (launcherLocale==='ru') return;
    for (const record of records) {
      if (record.type==='childList') {
        for (const child of record.addedNodes) if (child.isConnected) visit(child);
      } else if (record.type==='attributes') {
        const el=record.target,key=record.attributeName;
        if (!el.closest(skip)) apply(el,key,el.getAttribute(key));
      } else visit(record.target);
    }
  });
  function syncLocale(){
    const enabled=launcherLocale!=='ru';
    if(!enabled&&!observing)return;
    observer.disconnect();
    refresh();
    observing=enabled;
    if(enabled)observer.observe(doc.body,{childList:true,subtree:true,characterData:true,attributes:true,attributeFilter:attributes});
  }
  if(doc===document)window.addEventListener('launcherlocale',()=>queueMicrotask(syncLocale));
  else doc.documentElement.lang=launcherLocale;
  syncLocale();
}

(function installLanguages(){
  const style=document.createElement('style');
  style.textContent=`
    #corner-menu #home-language-options{grid-template-columns:repeat(2,minmax(0,1fr));row-gap:0}
    #corner-menu #home-language-options button{min-width:0;padding:5px 7px;gap:4px;justify-content:space-between}
    #corner-menu .home-language-flags svg{width:20px;height:14px;border-radius:2px}
    #locale-pair{display:flex;align-items:stretch;min-width:0;border:1px solid #ffffff26;border-radius:6px;transition:background .16s,border-color .16s}
    #locale-pair:has([aria-pressed=true]):not(:has([aria-expanded=true])){border-color:var(--selection-border);background:#ffffff14}
    #corner-menu #home-language-options:has(#locale-expand[aria-expanded=true]) [data-home-language][aria-pressed=true]{color:#ece8e6;border-color:#ffffff26;background:transparent}
    #corner-menu #home-language-options #locale-pair button{border:0;background:transparent;border-radius:5px 0 0 5px}
    #corner-menu #home-language-options #locale-pair button:hover{background:#ffffff12}
    #corner-menu #home-language-options #locale-expand{width:28px;flex:none;padding:0;justify-content:center;border-radius:0 5px 5px 0}
    #corner-menu #home-language-options #locale-pair #locale-expand:is(:hover,[aria-expanded=true]){background:var(--accent-tint-hover);box-shadow:inset 0 0 0 1px var(--brand-re);color:var(--selection-color)}
    #corner-menu #home-language-options #locale-soon{justify-content:center;flex-wrap:wrap;gap:0 4px;margin-top:4px;background:#ffffff06;border:1px solid #ffffff20;color:#ddd;cursor:default;opacity:1;--delay:110ms}
    #locale-soon span{color:#a7a7ad}
    #locale-expand svg{transition:transform .22s;width:16px;height:16px}
    #locale-expand[aria-expanded=true] svg{transform:rotate(180deg);color:var(--selection-color)}
    #locale-list{grid-column:1/-1;display:grid;grid-template-rows:0fr;opacity:0;transform-origin:top right;transform:translate(5px,-4px) scale(.97);transition:grid-template-rows .26s cubic-bezier(.2,.8,.24,1),opacity .18s,transform .26s}
    #locale-list:not([inert]){grid-template-rows:1fr;opacity:1;transform:none}
    #locale-list>div{min-height:0;overflow:hidden}
    #locale-list .locale-grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:4px;padding-top:4px}
    #locale-list button{transform:translateX(10px);opacity:0;transition:opacity .15s,transform .2s}
    #locale-list:not([inert]) button{transform:none;opacity:1;transition-delay:var(--delay)}
    #home-language-options button:focus-visible{outline:2px solid #ffc198;outline-offset:-2px}
    html[lang=ja] body{line-break:strict}
    @media(prefers-reduced-motion:reduce){#locale-list,#locale-list button,#locale-expand svg,#locale-pair{transition:none!important}}
  `;
  document.head.append(style);
  const pair=document.createElement('div'),arrow=document.createElement('button'),list=document.createElement('div');
  pair.id='locale-pair';
  arrow.type='button';
  arrow.id='locale-expand';
  arrow.innerHTML=icon('down','small');
  list.id='locale-list';
  list.innerHTML='<div><div class="locale-grid"></div></div>';
  const grid=list.querySelector('.locale-grid');
  const soon=document.createElement('button');
  soon.type='button';
  soon.id='locale-soon';
  soon.disabled=true;
  grid.after(soon);
  arrow.setAttribute('aria-controls',list.id);
  const choices=new Map();
  for(const [code,name] of Object.entries(homeLanguageNames)){
    if (code==='ru') continue;
    const button=homeLanguageOptions.querySelector('[data-home-language="'+code+'"]')||document.createElement('button');
    button.type='button';
    button.dataset.homeLanguage=button.lang=code;
    button.innerHTML='<span>'+name+'</span><span class="home-language-flags" data-home-flag="'+code+'" aria-hidden="true">'+homeFlags(code,false)+'</span>';
    choices.set(code,button);
  }
  pair.append(arrow);
  homeLanguageOptions.append(pair,list);
  function expand(open) {
    arrow.setAttribute('aria-expanded',String(open));
    list.inert=!open;
  }
  function showPartner(code) {
    const button=choices.get(code);
    if(pair.firstElementChild===button) return;
    const replacing=pair.firstElementChild!==arrow;
    pair.prepend(button);
    let index=0;
    for(const choice of choices.values()) {
      if(choice===button) continue;
      choice.style.setProperty('--delay',(Math.floor(index/2)*30+(index%2?0:30))+'ms');
      grid.append(choice);
      index++;
    }
    if(replacing && !matchMedia('(prefers-reduced-motion: reduce)').matches)
      button.animate([{opacity:0,transform:'translateY(5px)'},{opacity:1,transform:'none'}],{duration:220,easing:'ease-out'});
  }
  showPartner('en');
  expand(false);
  arrow.addEventListener('click',()=>{
    expand(list.inert);
    arrow.focus({preventScroll:true});
  });
  homeLanguageOptions.addEventListener('keydown',e=>{
    if (e.key==='Escape'&&!list.inert) {
      e.stopPropagation();expand(false);arrow.focus();
    } else if (!list.inert && pair.contains(e.target) && e.key==='ArrowDown') {
      e.preventDefault();grid.firstElementChild.focus({preventScroll:true});
    }
  });
  const quick=byId('footer-quick');
  new MutationObserver(()=>{if(quick.dataset.open!=='true') expand(false)})
    .observe(quick,{attributes:true,attributeFilter:['data-open']});
  window.addEventListener('launcherlocale',()=>{
    const key='reclassified-secondary-language:'+profile().id;
    let code=launcherLocale;
    try {
      if(code==='ru') code=localStorage.getItem(key);
      else if(setupLocaleBefore===null) localStorage.setItem(key,code);
    } catch {}
    showPartner(choices.has(code)?code:'en');
    expand(false);
    const note=document.createElement('span');
    note.textContent='('+(launcherLocale==='ru'?'Скоро':translateLauncher('Coming Soon'))+')';
    soon.replaceChildren(launcherLocale==='ru'?'Другие языки':translateLauncher('More languages'),note);
    arrow.setAttribute('aria-label',translateLauncher(homeText('language')));
    const skip=document.querySelector('a.skip');
    if (skip) skip.textContent=homeLanguage==='ru'?'Перейти к содержимому':'Skip to content';
  });
  localizeHudDocument(document);
})();

