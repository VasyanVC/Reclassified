// Keep the editor inside its own scope, sharing the existing HUD layout and save queue.
(()=>{
const EN=document.documentElement.lang==='en',tr=(ru,en)=>EN?en:ru;
const db=structuredClone(desktop.presets?.editor??{});
function saveEditorPreferences(){
 const editor=structuredClone(db);
 queuePresetTask(()=>desktop.writePresets({activePreset:appliedPreset,presets:userPresets,editor}))
   .catch(error=>desktop.editorError(error.message));
}
const by=id=>document.getElementById(id);
const labIcon=d=>'<svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="'+d+'"/></svg>';
const el=(p,tag='div',cls='',txt='')=>{let n=document.createElement(tag);n.className=cls;n.textContent=txt;p.append(n);return n};
const button=(p,txt,fn,on,cls='')=>{let b=el(p,'button',cls,txt);b.type='button';b.onclick=fn;if(on!==undefined)b.setAttribute('aria-pressed',String(on));return b};
const icon=labIcon,eye=icon('M2 12Q12 -3 22 12Q12 27 2 12ZM15 12A3 3 0 1 1 9 12A3 3 0 1 1 15 12'),blind=icon('M3 3L21 21M2 12Q4 8 7 7M10 5Q17 4 22 12L19 16M3 13Q9 21 16 18');
const symbolFor=path=>icon(path).replace('<svg ','<svg aria-hidden="true" class="hud-symbol" ');
const modeArt={
 operations:'M5 21V4Q9 1 13 4T21 4V15Q17 18 13 15T5 15',
 trials:'M10 2h4M12 2v3M18 7l2-2M12 9v5l3 1M20 13a8 8 0 1 1-16 0 8 8 0 1 1 16 0',
 hostiles:'M15 8a3.5 3.5 0 1 1-7 0 3.5 3.5 0 1 1 7 0M5 21v-2a6.5 5 0 0 1 13 0v2M18 5q5 3 0 6M20 15q3 1 2 5M5 5q-5 3 0 6M3 15q-3 1-2 5'
};
for(const tab of document.querySelectorAll('[data-hud-mode]')){
 const path=modeArt[tab.dataset.hudMode];
 if(path)tab.insertAdjacentHTML('afterbegin',symbolFor(path));
}
const groupArt=i=>symbolFor([
'M22 12a10 10 0 1 1-20 0 10 10 0 1 1 20 0ZM16 8l-2.5 5.5L8 16l2.5-5.5Z',
'M5 3h14q3 0 3 3v9q0 3-3 3h-9l-6 4v-4q-2 0-2-3V6q0-3 3-3ZM7 8h10M7 13h6',
'M9 5V3h6v2M4 20V11a6 6 0 0 1 6-6h4a6 6 0 0 1 6 6v9q0 2-2 2H6q-2 0-2-2ZM8 22v-8h8v8M10 10h4',
'M20 12a8 8 0 1 1-16 0 8 8 0 1 1 16 0ZM12 1v6m0 10v6M1 12h6m10 0h6M12 12h.01',
'M5 22V4q4-3 8-1t7 0v11q-3 2-7 0t-8 1',
'M2 12h5l3-9 4 18 3-9h5'
][i]||'M2 7l10-5 10 5-10 5ZM2 12l10 5 10-5M2 17l10 5 10-5');

const starD='M12 2l3.1 6.4 7 1-5.05 4.95 1.2 7L12 18l-6.25 3.35 1.2-7L1.9 9.4l7-1Z',
basicHud=[0,3,22,16,25,5,4,6,19,20,...groups[3][1],31,9,10,11,21];
function toggleFav(ids){
 const remove=ids.every(i=>favorites.has(i));
 for(const id of ids)remove?favorites.delete(id):favorites.add(id);
 db.favs=[...favorites];saveEditorPreferences();renderList()
}
function favButton(root,id,cls='fav'){
 const on=favorites.has(id),label=on?tr('Убрать из избранного','Remove from favorites'):tr('В избранное','Add to favorites');
 const b=button(root,'',e=>{e.stopPropagation();toggleFav([id]);requestAnimationFrame(()=>{const next=document.querySelector('[data-fid="'+id+'"]')||dataBar.firstChild;(next?.offsetWidth?next:dataBar.firstChild)?.focus({preventScroll:true})})},on,cls);
 b.dataset.fid=id;b.title=label+' · '+title(id);b.setAttribute('aria-label',b.title);
 b.innerHTML=symbolFor(starD);
 return b
}
function favBar(){
 dataBar.replaceChildren();foot.replaceChildren();
 const saved=[...favorites].filter(inMode);
 for(const k of ['all','fav']){
 let b=button(dataBar,'',()=>{filter=k;search.value="";folds.clear();base.scrollTop=0;renderList()},(search.value.trim()?'all':filter)===k);
 b.innerHTML=k==='all'?groupArt(-1):symbolFor(starD);
 el(b,'span','',k==='all'?tr('Все','All'):tr('Избранное','Favorites'));if(k==='fav')el(b,'b','',saved.length)
 }
}
function favTile(r,id){favButton(r,id)}
const cleanNote=document.createElement('p');
cleanNote.id='clean-note';
cleanNote.textContent=tr('Интерфейс скрыт во всех игровых режимах. Чтобы вернуть его, выберите другой пресет.','The HUD is hidden in all game modes. Select another preset to restore it.');
$('.catalog').append(cleanNote);
const catalog=$('.catalog'),base=by('hud-base'),items=by('items'),dataBar=el(catalog),foot=el(catalog);
dataBar.id='bar';foot.id='foot';base.before(dataBar);
const tools=el($('.frame-tools')),rail=el($('.scene-panel')),floatPanel=el(previewScreen);tools.id='tools';rail.id='rail';floatPanel.id='float';
const header=el(floatPanel,'div','line heading'),caption=el(header,'strong');
let exact=false,filter='all',folds=new Set(),last=-1,oldMode='',lastScene='',favorites=new Set(db.favs??basicHud);
const groupOf=i=>groups.findIndex(g=>g[1].includes(i)),two=i=>String(i).padStart(2,'0');
floatPanel.classList.toggle('folded',db.inspectorFolded===true);
const folded=button(header,'−',()=>{db.inspectorFolded=floatPanel.classList.toggle('folded');positionPanel();saveEditorPreferences()},undefined,'mini');
floatPanel.append(inspector);$('.inspector-panel').remove();
const nudges=el(floatPanel,'div','line nudge');
for(let [dir,k,inc] of [['←','x',-1],['↑','y',-1],['↓','y',1],['→','x',1]]){
 let b=button(nudges,dir,()=>{change(selected,k,edited[selected][k]+inc/(k==='x'?9.6:5.44));saveHud(false);positionPanel()});b.title=tr('Сдвиг на 1 пиксель','Move one pixel')+' '+dir}
const more=el(floatPanel,'div','line more');
const precision=button(more,'',()=>{exact=!exact;positionPanel()}),reset=button(more,tr('Сбросить','Reset'),()=>inspector.querySelector('[data-action=reset-one]').click(),undefined,'reset');
reset.title=tr('Сбросить выбранный элемент','Reset selected element');
const note=el(floatPanel,'p','tip');
let panelAnchor=db.anchor, moving=null;
header.insertAdjacentHTML('afterbegin',symbolFor('M8 5h.1M8 12h.1M8 19h.1M15 5h.1M15 12h.1M15 19h.1'));
header.title=tr('Перетащите за название. Двойной щелчок вернёт автоматическое положение.','Drag by the title. Double-click to restore automatic placement.');
function placePanel(){
 if(!panelAnchor || !floatPanel.offsetWidth)return;
 const roomX=Math.max(0,previewScreen.clientWidth-floatPanel.offsetWidth-8);
 const roomY=Math.max(0,previewScreen.clientHeight-floatPanel.offsetHeight-8);
 Object.assign(floatPanel.style,{right:'auto',left:4+Math.round(panelAnchor.x*roomX)+'px',top:4+Math.round(panelAnchor.y*roomY)+'px'})
}
header.onpointerdown=e=>{
 if(e.button!==0||!e.isPrimary||e.target.closest('button'))return;
 const rect=floatPanel.getBoundingClientRect();
 moving={id:e.pointerId,x:e.clientX-rect.left,y:e.clientY-rect.top};
 header.setPointerCapture(e.pointerId);e.preventDefault();e.stopPropagation()
};
header.onpointermove=e=>{
 if(moving?.id!==e.pointerId)return;
 let rect=previewScreen.getBoundingClientRect();
 panelAnchor={x:clamp((e.clientX-rect.left-previewScreen.clientLeft-moving.x-4)/Math.max(1,previewScreen.clientWidth-floatPanel.offsetWidth-8),0,1),y:clamp((e.clientY-rect.top-previewScreen.clientTop-moving.y-4)/Math.max(1,previewScreen.clientHeight-floatPanel.offsetHeight-8),0,1)};
 placePanel()
};
header.onlostpointercapture=e=>{if(moving?.id===e.pointerId){moving=null;db.anchor=panelAnchor;saveEditorPreferences()}};
header.ondblclick=e=>{if(e.target.closest('button'))return;panelAnchor=null;delete db.anchor;saveEditorPreferences();for(const k of ['left','right','top'])floatPanel.style.removeProperty(k);positionPanel()};
const panelResize=new ResizeObserver(placePanel);panelResize.observe(previewScreen);panelResize.observe(floatPanel);
folded.innerHTML=symbolFor('M5 9l7 7 7-7');

function positionPanel(){
 let d=edited[selected];
 floatPanel.classList.toggle('left',d.x>=52);

 floatPanel.classList.toggle('exact',exact);
 const open=!floatPanel.classList.contains('folded');
 folded.setAttribute('aria-expanded',String(open));
 folded.title=open?tr('Свернуть','Collapse'):tr('Развернуть','Expand');
 folded.setAttribute('aria-label',folded.title);
 caption.textContent=title(selected);
 precision.textContent=exact?tr('Свернуть X / Y','Hide X / Y'):tr('Координаты','Position');
 precision.setAttribute('aria-pressed',String(exact));
 note.textContent=isVisible(selected)
   ? (exact?tr('X — по горизонтали, Y — по вертикали.','X moves horizontally, Y vertically.'):tr('Перетащите элемент в кадре. Стрелки сдвигают его на 1 пиксель.','Drag the item in the preview. Arrows move it one pixel.'))
   : tr('Скрыто. Нажмите на глаз в каталоге.','Hidden. Use the eye in the catalog.');
 placePanel();
 reset.disabled=!!inspector.querySelector('[data-action=reset-one]')?.disabled;
}
new MutationObserver(positionPanel).observe(inspector,{subtree:true,attributes:true,attributeFilter:['disabled']});
let cmp=button(tools,tr('Сравнить','Compare'),()=>{setSplit(split===100?50:100);positionTools()});
tools.append(by('grid'),by('preview-expand'));
cmp.insertAdjacentHTML('afterbegin',symbolFor('M12 2v20M9 5H3v14h6m6 0h6V5h-6M6 10l2 2-2 2m12-4-2 2 2 2'));
by('grid').insertAdjacentHTML('afterbegin',symbolFor('M3 3h18v18H3ZM9 3v18M15 3v18M3 9h18M3 15h18'));
document.querySelector('#hints summary')?.insertAdjacentHTML('afterbegin',symbolFor('M2 5h20v14H2ZM6 9h.1M10 9h.1M14 9h.1M18 9h.1M6 12h.1M10 12h.1M14 12h.1M18 12h.1M8 15h8'));
function positionTools(){cmp.setAttribute('aria-pressed',String(split!==100));floatPanel.hidden=split!==100;stage.classList.toggle('fullEdit',split===100)}
divider.addEventListener('pointerup',()=>requestAnimationFrame(positionTools));divider.addEventListener('keyup',positionTools);
function resize(){catalog.style.setProperty('--frameheight',$('.scene-panel').offsetHeight+'px')}
new ResizeObserver(resize).observe($('.scene-panel'));
function go(){
 filter='fav';
 search.value='';setSplit(100);renderList();base.scrollTop=0;positionTools();positionPanel()
}
function visible(i){return i===7?slotLines&&edited[7].visible:isVisible(i)}
function rowId(r){return r.classList.contains('frame-item')?7:Number(r.querySelector('[data-visible]').dataset.visible)}
function drawCatalog(){
 const changed=last!==selected||oldMode!==mode;
 if(changed){
  last=selected;oldMode=mode;
  folds.delete(groupOf(selected));
  if(!drag&&split!==100)setSplit(100)
 }
 favBar();
 let total=0;
 for(let section of items.children){
 let rows=section.lastElementChild,i=+rows.dataset.catalogRows,h=section.firstElementChild,found=0;h.insertAdjacentHTML('afterbegin',groupArt(i));
 for(let r of rows.children){
 let id=rowId(r),shown=visible(id),eyeBtn=r.querySelector('[data-visible]');
 if(eyeBtn){eyeBtn.innerHTML=shown?eye:blind;eyeBtn.title=eyeBtn.getAttribute('aria-label')}
 favTile(r,id);
 r.hidden=!search.value.trim()&&filter==='fav'&&!favorites.has(id);
 if(!r.hidden)found++
 }
 section.hidden=!found;
 if(!section.hidden)total+=found;
 let shut=!search.value.trim()&&folds.has(i);
 section.classList.toggle('shut',shut);h.tabIndex=0;h.setAttribute('role','button');h.setAttribute('aria-expanded',String(!shut));el(h,'span','group-count').dataset.count=found;
 h.onclick=()=>{{section.dataset.interacted='';if(folds.has(i))folds.delete(i);else folds.add(i);section.classList.toggle('shut',folds.has(i));h.setAttribute('aria-expanded',String(!folds.has(i)))}};
 h.onkeydown=e=>{if(e.key==='Enter'||e.key===' '){e.preventDefault();h.click()}};
 }
 if(!total&&!search.value.trim())el(foot,'span','',filter==='fav'?tr('Выберите элементы на вкладке «Все»','Choose items under All'):tr('Нет таких элементов','No matching items'));
 if(changed){let a=items.querySelector('.item[data-active]');if(a&&!a.hidden){let bb=base.getBoundingClientRect(),ab=a.getBoundingClientRect();if(ab.top<bb.top||ab.bottom>bb.bottom)base.scrollTop+=ab.top-bb.top-40}}
 if(lastScene!==mode+sceneIndex){
 lastScene=mode+sceneIndex;rail.replaceChildren();
 content.scenes[mode].forEach((src,i)=>{let b=button(rail,'',()=>setMode(mode,i),sceneIndex===i);b.style.backgroundImage='url("'+src+'")';el(b,'span','',two(i+1))});
 }
 positionPanel();positionTools();resize()
}
new MutationObserver(drawCatalog).observe(items,{childList:true});
stage.addEventListener('pointerup',()=>requestAnimationFrame(positionPanel));
document.addEventListener('change',()=>requestAnimationFrame(positionPanel));
items.addEventListener('click',e=>{if(e.target.closest('[data-select],[data-linked-hit]')){setSplit(100);positionTools();positionPanel()}});
document.addEventListener('keydown',e=>{if(e.target.matches('input,select,textarea'))return;if(e.key==='/'){e.preventDefault();search.focus()}});
go();
const lens=el(base);lens.id='lens';lens.inert=true;lens.hidden=true;
function zoomDetail(){
 let available=base.clientHeight-items.offsetHeight-(hints.hidden?0:hints.offsetHeight+6)-14;
 lens.hidden=available<102||!isVisible(selected)||innerWidth<790||editedLayer.children[selected]?.hidden||base.hidden;
 if(lens.hidden)return;
 lens.style.height=available+'px';lens.replaceChildren();
 let d=placedMark(selected,edited[selected]),width=stage.clientWidth;
 const scale=Math.max(1.25,Math.min(2.5,lens.clientWidth*90/(width*d.bounds.w),available*90/(stage.clientHeight*d.bounds.h)));
 
 let back=el(lens,'div','magnified stage');back.dataset.view='edited';back.style.setProperty('--split','100%');
 let w=width*scale,h=stage.clientHeight*scale;
 Object.assign(back.style,{width:w+'px',height:h+'px',left:clamp(lens.clientWidth/2-d.data.x*w/100,lens.clientWidth-w,0)+'px',top:clamp(available/2-d.data.y*h/100,available-h,0)+'px',backgroundImage:stage.style.backgroundImage});
 let layer=el(back,'div','hud-layer edited');
 for(let i of [selected,hintByOwner[selected]])if(editedLayer.children[i]){
  let node=editedLayer.children[i].cloneNode(true);node.removeAttribute('data-mark');node.removeAttribute('aria-pressed');node.removeAttribute('id');layer.append(node)
 }
 lens.dataset.caption=title(selected)+'  ·  '+scale.toFixed(1)+'×';
}
let zoomFrame=0;
function planZoom(){cancelAnimationFrame(zoomFrame);zoomFrame=requestAnimationFrame(zoomDetail)}
new ResizeObserver(planZoom).observe(base);
new ResizeObserver(planZoom).observe(items);
new MutationObserver(planZoom).observe(items,{childList:true});
hints.addEventListener('toggle',planZoom);document.addEventListener('input',planZoom);
stage.addEventListener('pointerup',planZoom);


})();
