function startSupporters(){
const host=document.createElement('div')
host.id='supporters-board'
const shadow=host.attachShadow({mode:'open'})
shadow.innerHTML='<style>'+boardStyle+'</style><button class="mini" data-a="all"></button><aside class="card"></aside><div class="mp"></div><dialog class="full"></dialog><dialog class="zoom"><img alt="Boosty"><button></button></dialog>'
const $=s=>shadow.querySelector(s), card=$('.card'),full=$('.full'),zoom=$('.zoom')
const langs=['ru','en','de','fr','es','it','pl','ja']
let lang=0
const table=[
'Спасибо за поддержку Reclassified|Подписки|Разовые донаты|Поддержать проект|Все участники|ПРО МУЛЬТИПЛЕЕР|Возможен запуск на этапе Linux и Android или на этапе macOS.|Пример данных|Профиль|На базе Project Nativ|мес.|Закрыть|Уровни подписки|Вариант|Скрыть панель|Развернуть QR-код|Благодарности',
'Thank you for your support|Subscriptions|One-time donations|Support the project|All supporters|ABOUT MULTIPLAYER|Multiplayer may launch during the Linux and Android phase or the macOS phase.|Sample data|Profile|Built on Project Nativ|mo|Close|Subscription tiers|Design|Hide toolbar|Enlarge QR code|Credits',
'Danke für eure Unterstützung|Abos|Einmalige Spenden|Projekt unterstützen|Alle Unterstützer|MEHRSPIELER|Start eventuell in der Phase für Linux und Android oder in der macOS-Phase.|Beispieldaten|Profil|Basierend auf Project Nativ|Monat|Schließen|Abo-Stufen|Entwurf|Leiste ausblenden|QR-Code vergrößern|Danksagung',
'Merci pour votre soutien |Abonnements|Dons ponctuels|Soutenir le projet|Tous les soutiens|MODE MULTIJOUEUR|Lancement possible durant la phase Linux et Android ou la phase macOS.|Exemples|Profil|Basé sur Project Nativ|mois|Fermer|Niveaux d’abonnement|Modèle|Masquer la barre|Agrandir le code QR|Remerciements',
'Gracias por el apoyo|Suscripciones|Donaciones puntuales|Apoya el proyecto|Ver todos|MODO MULTIJUGADOR|Posible lanzamiento en la fase de Linux y Android o en la de macOS.|Datos de ejemplo|Perfil|Basado en Project Nativ|mes|Cerrar|Niveles de suscripción|Diseño|Ocultar barra|Ampliar código QR|Agradecimientos',
'Grazie per il sostegno|Abbonamenti|Donazioni singole|Sostieni il progetto|Tutti i sostenitori|MODALITÀ MULTIGIOCATORE|Il lancio potrebbe avvenire nella fase Linux e Android o in quella macOS.|Dati di esempio|Profilo|Basato su Project Nativ|mese|Chiudi|Livelli di abbonamento|Modello|Nascondi barra|Ingrandisci codice QR|Ringraziamenti',
'Dziękuję za wsparcie|Subskrypcje|Jednorazowe wpłaty|Wesprzyj projekt|Wszyscy wspierający|TRYB WIELOOSOBOWY|Możliwy start na etapie prac nad wersjami na systemy Linux i Android lub na macOS.|Dane przykładowe|Profil|Na bazie Project Nativ|mies.|Zamknij|Poziomy subskrypcji|Wariant|Ukryj pasek|Powiększ kod QR|Podziękowania',
'ご支援ありがとうございます|月額支援|単発の寄付|プロジェクトを支援|支援者一覧|マルチプレイについて|Linux 版と Android 版の開発中か、macOS への移植中に対応する可能性があります。|サンプルデータ|プロフィール|Project Nativ を使用|月|閉じる|月額プラン|デザイン|バーを隠す|QR コードを拡大|謝辞'
].map(x=>x.split('|'));
const titles=['Рядовой|Сержант|Капитан|Генерал|Маршал','Private|Sergeant|Captain|General|Marshal','Soldat|Feldwebel|Hauptmann|General|Marschall','Soldat|Sergent|Capitaine|Général|Maréchal','Soldado|Sargento|Capitán|General|Mariscal','Soldato|Sergente|Capitano|Generale|Maresciallo','Szeregowy|Sierżant|Kapitan|Generał|Marszałek','二等兵|軍曹|大尉|将軍|元帥'].map(x=>x.split('|'))
const paths={expand:'M3 9V3H9M15 3H21V9M21 15V21H15M9 21H3V15',close:'M5 5L19 19M5 19L19 5'}
const icon=k=>'<svg viewBox="0 0 24 24" fill="'+(k==='play'?'currentColor':'none')+'" stroke="currentColor" stroke-width="1.7" stroke-linejoin="round" stroke-linecap="round" aria-hidden="true"><path d="'+paths[k]+'"/></svg>';
const url="https://boosty.to/vasyanvc"
const t=i=>table[lang][i],r=i=>titles[lang][i],money=n=>n.toLocaleString('ru-RU')+' ₽'
const donateUrl=url+'/donate'
function pay(){
 return '<div class="pay"><img src="'+logo+'" alt="Boosty"><div class="support-links">'+
  '<a target="_blank" rel="noopener noreferrer" href="'+url+'"><span>'+t(3)+'</span><u>boosty.to/vasyanvc ↗</u></a>'+
  '<a data-donate target="_blank" rel="noopener noreferrer" href="'+donateUrl+'">'+t(2)+' ↗</a></div>'+
  '<button data-a="qr" title="'+t(15)+'"><img class="qr" src="'+qr+'" alt="'+t(15)+'"></button></div>'
}
const searchLabel=['Найти ник','Find a name','Name suchen','Chercher un pseudo','Buscar apodo','Cerca un nome','Szukaj pseudonimu','名前を検索']
const none=['Ник не найден','No matches','Keine Treffer','Aucun résultat','Sin resultados','Nessun risultato','Brak wyników','該当なし']
const empty=['Здесь появятся имена тех, кто поддержал проект','Supporters’ names will appear here','Hier erscheinen die Namen der Unterstützer','Les noms des soutiens apparaîtront ici','Aquí aparecerán los nombres de quienes apoyan el proyecto','Qui appariranno i nomi dei sostenitori','Tu pojawią się imiona wspierających','支援者のお名前はここに表示されます']
const unavailable=['Не удалось загрузить список','Could not load the list','Liste nicht verfügbar','Liste indisponible','Lista no disponible','Elenco non disponibile','Lista niedostępna','一覧を読み込めませんでした']
const keys=['private','sergeant','captain','general','marshal']
const loading=['Загружаем список…','Loading supporters…','Liste wird geladen…','Chargement de la liste…','Cargando la lista…','Caricamento dell’elenco…','Wczytywanie listy…','一覧を読み込んでいます…']
const matches=['Найдено','Matches','Treffer','Résultats','Resultados','Risultati','Wyniki','検索結果']
const ids=[4,3,2,1,0]
let dataSet=null,failed=false
function normalize(doc){
 if(doc?.version!==1||!Array.isArray(doc.donations)||!doc.tiers)throw Error('format')
 let total=0
 function name(value){
   if(typeof value!=='string'||!value.trim()||value.length>80||/[\u0000-\u001f\u007f\u202a-\u202e\u2066-\u2069]/u.test(value)||++total>5000)throw Error('name')
   return value.trim()
 }
 const list=keys.map(k=>{
   if(!Array.isArray(doc.tiers[k]))throw Error('tier')
   return doc.tiers[k].map(name).sort(compareNames)
 })
 list.push(doc.donations.map(item=>{
   if(!Number.isSafeInteger(item?.rub)||item.rub<1)throw Error('amount')
   return [name(item.name),item.rub]
 }).sort((a,b)=>compareNames(a[0],b[0])))
 return list
}
function storeList(value,previous){
 // Only retain the display fields, even if a future feed adds more data.
 const clean=JSON.stringify({version:1,tiers:Object.fromEntries(keys.map((k,i)=>[k,value[i]])),
   donations:value[5].map(([name,rub])=>({name,rub}))})
 try{if(clean!==previous)localStorage.setItem(key,clean)}catch{}
}
function escapeName(value){
 return value.replaceAll('&','&amp;').replaceAll('<','&lt;').replaceAll('>','&gt;').replaceAll('"','&quot;')
}
const board=['Доска благодарностей','Supporter board','Ehrentafel','Mur des soutiens','Muro de agradecimientos','Bacheca dei sostenitori','Tablica podziękowań','支援者一覧']
function mark(j){
 const star='M12 3l2.7 5.7 6.3.9-4.5 4.5 1 6.2-5.5-3-5.5 3 1-6.2L3 9.6l6.3-.9Z'
 const paths=['M5 18V7l7-4 7 4v11l-7 3z M9 15l3-2 3 2','M4 10l8-5 8 5M4 15l8-5 8 5M4 20l8-5 8 5','M3 19l9-5 9 5M3 14l9-5 9 5M10 5h4M12 3v4',star,star+' M9.5 11.6l2.5-1.5 2.5 1.5M12 10.1v3.8M2 16l2 4 3 2M22 16l-2 4-3 2','M8 21V3h6a5 5 0 0 1 0 10H5m0 4h10']
 return '<svg class="'+(j===5?'ruble':'rank')+'" aria-hidden="true" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.6" stroke-linecap="round" stroke-linejoin="round"><path d="'+paths[j]+'"/></svg>'
}
const title=j=>j===5?t(2):r(j)
const byName=new Intl.Collator('en',{numeric:true,sensitivity:'base'})
function compareNames(a,b){
 const group=s=>/^[0-9]/.test(s)?0:/^[A-Za-z]/.test(s)?1:2
 return group(a)-group(b)||byName.compare(a,b)
}
function sheet(full){
const groups=[5,...ids].filter(j=>dataSet?.[j].length)
const blank=!groups.length
let sections=groups.map(j=>{
 const gift=j===5,data=dataSet[j]
 return '<section class="'+(gift?'gift':'level')+'" data-tier="'+j+'" style="--stripe:'+['#9aa2af','#81b7cf','#8dcead','#c49ee4','#ffc367','#ff944e'][j]+'"><div class="group">'+mark(j)+'<strong>'+(gift?'<a data-donate target="_blank" rel="noopener noreferrer" href="'+donateUrl+'">'+title(j)+' ↗</a>':title(j))+'</strong><span class="num">'+data.length+'</span></div><div class="members">'+data.map(x=>{let n=escapeName(gift?x[0]:x);return '<div class="line" data-name="'+n+'"><span>'+n+'</span>'+(gift?'<em>'+money(x[1])+'</em>':'')+'</div>'}).join('')+'</div></section>'
}).join('')
const tools=full&&!blank?'<div class="tools"><input type="search" placeholder="'+searchLabel[lang]+'" aria-label="'+searchLabel[lang]+'"><select class="jump" aria-label="'+t(12)+'">'+groups.map(j=>'<option value="'+j+'">'+title(j)+'</option>').join('')+'</select></div>':''
return '<div class="honor"><i>'+'<svg aria-hidden="true" viewBox="0 0 28 24" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linecap="round" stroke-linejoin="round"><path d="M1 7l4-3 5 2h3m8 11 2-3 4-2-4-9-5 2-4-.5-6 6c1 2 3 2 5 .4L15 9l6.5 6.5c1.6 1.7-.5 4-2.2 2.5L16 15m3.3 3c.4 1.9-1.6 2.8-3 1.5l-2.6-2.6m2.6 2.6c-.6 2-2.2 2-3.5.8l-1.7-1.7m2 2c-1 1-2 .9-3.4-.2L4 14l-3-1V7m4-3-4 9m22-10 4 9"/></svg>'+'</i><div><h2>'+board[lang]+'</h2><small>'+t(0)+'</small></div><button '+(blank&&!full?'hidden ':'')+'data-a="'+(full?'close':'all')+'" title="'+t(full?11:4)+'" aria-label="'+t(full?11:4)+'">'+icon(full?'close':'expand')+'</button></div>'+tools+'<div class="stage"><div class="roll" role="region" aria-label="'+t(16)+'" tabindex="0">'+sections+'<p class="empty" '+(blank?'':'hidden')+'>'+(blank?(failed?unavailable[lang]:empty[lang]):none[lang])+'</p></div><div class="track"><div class="thumb"></div></div></div>'+pay()
}
function mount(root,full){
root.innerHTML=sheet(full)
const waiting=dataSet===null&&!failed
root.setAttribute('aria-busy',String(waiting))
if(waiting)root.querySelector('.empty').textContent=loading[lang]
const signature=root.querySelector('.honor small')
const mark=document.querySelector('.nativ-credit .credit-wordmark')
if(mark){
 const image=new Image()
 image.src=mark.src
 image.alt='Reclassified'
 signature.replaceChildren(t(0).replace('Reclassified','').trim(),image)
}
const el=root.querySelector('.roll'),rail=root.querySelector('.track'),thumb=root.querySelector('.thumb'),jump=root.querySelector('.jump')
let dist=0,span=0,grab=0
function sync(){
dist=el.scrollHeight-el.clientHeight;rail.hidden=dist<1
if(dist>0){const size=Math.max(26,rail.clientHeight*el.clientHeight/el.scrollHeight);span=rail.clientHeight-size;thumb.style.height=size+'px';thumb.style.top=(el.scrollTop/dist*span)+'px'}
if(jump){let active=[...el.querySelectorAll('section:not([hidden])')].filter(s=>s.offsetTop<=el.scrollTop+3).pop();if(active)jump.value=active.dataset.tier}
}
function drag(e){if(span>0)el.scrollTop=(e.clientY-rail.getBoundingClientRect().top-grab)/span*dist}
rail.onpointerdown=e=>{sync();rail.setPointerCapture(e.pointerId);grab=e.target===thumb?e.clientY-thumb.getBoundingClientRect().top:thumb.offsetHeight/2;drag(e)}
rail.onpointermove=e=>{if(rail.hasPointerCapture(e.pointerId))drag(e)}
rail.onwheel=e=>{e.preventDefault();el.scrollTop+=e.deltaY}
el.onscroll=sync
if(root.watcher)root.watcher.disconnect()
root.watcher=new ResizeObserver(sync);root.watcher.observe(el);sync()
if(full&&jump){
 const field=root.querySelector('input')
 const status=document.createElement('span')
 status.className='search-status'
 status.setAttribute('role','status')
 status.setAttribute('aria-live','polite')
 field.after(status)
 field.oninput=()=>{
 let n=0,q=field.value.trim().toLowerCase()
 for(let sec of el.querySelectorAll('section')){
 let count=0
 for(let row of sec.querySelectorAll('.line')){row.hidden=!row.dataset.name.toLowerCase().includes(q);if(!row.hidden)count++}
 sec.querySelector('.num').textContent=count;sec.hidden=!count
 jump.querySelector('[value="'+sec.dataset.tier+'"]').disabled=!count;n+=count
 }
 el.querySelector('.empty').hidden=!!n;jump.disabled=!n;el.scrollTop=0;sync()
 status.textContent=n?matches[lang]+' '+n:none[lang]
 }
 jump.onchange=()=>{el.scrollTop=el.querySelector('[data-tier="'+jump.value+'"]').offsetTop;el.focus({preventScroll:true})}
}
}
const corner=document.getElementById('corner-menu')
const popupStyle=document.createElement('style')
popupStyle.textContent='#launcher[data-page="play"] #corner-menu{max-height:min(var(--board-limit,100vh),calc(max(475px,min(660px,100dvh - 138px)) - 83px))}'
document.head.append(popupStyle)
const shortPlan=["Даты пока нет.", "No date set yet.", "Termin noch offen.", "Date à définir.", "Sin fecha por ahora.", "Data da definire.", "Termin nieustalony.", "開始日は未定です。"]
function place(){
 const rail=document.getElementById('primary-menu').getBoundingClientRect()
 const credit=document.querySelector('.nativ-credit')?.getBoundingClientRect()
 const trigger=document.getElementById('footer-quick')
 const open=trigger.dataset.open==='true'
 const controls=trigger.getBoundingClientRect()
 const compact=innerWidth-Math.max(rail.right,credit?.right||0)<346||innerHeight<495
 if(compact!==host.hasAttribute('compact')){
   const focused=shadow.activeElement
   host.toggleAttribute('compact',compact)
   if(compact && card.contains(focused))$('.mini').focus({preventScroll:true})
   else if(!compact && focused===$('.mini'))
     (card.querySelector('[data-a="all"]:not([hidden])')||card.querySelector('.pay a'))?.focus({preventScroll:true})
 }
 const besideCredit=credit && innerWidth-credit.right>=158
 const rightGap=innerWidth-Math.max(rail.right,besideCredit?credit.right:0)
 host.style.setProperty('--mini-width',Math.max(108,Math.min(rightGap-22,264))+'px')
 const miniEdge=besideCredit?credit.bottom:(credit?.top??innerHeight)-8
 host.style.setProperty('--mini-bottom',Math.max(12,innerHeight-miniEdge)+'px')
 if(compact)host.style.setProperty('--mini-step',($('.mini').offsetHeight+9)+'px')
 const player=document.getElementById('menu-music')
 const mp=$('.mp')
 const space=card.getBoundingClientRect().left-(credit?.right||0)
 const centered=!compact&&space>=244
 const aboveCredit=!compact&&!centered&&open&&credit&&credit.top-rail.bottom>=95
 host.toggleAttribute('slim',!compact&&space<320)
 $('.mp span').textContent=compact?shortPlan[lang]:t(6)
 mp.style.cssText=''
 if(centered){
   mp.style.width=Math.min(390,space-16)+'px'
   mp.style.left=((credit?.right||0)+space/2)+'px'
   mp.style.transform='translateX(-50%)'
   mp.style.bottom='3.4vh'
 }else if(aboveCredit){
   mp.style.left=credit.left+'px'
   mp.style.width=Math.min(330,card.getBoundingClientRect().left-credit.left-12)+'px'
   mp.style.bottom=(innerHeight-credit.top+10)+'px'
 }else if(!compact){
   mp.style.right=(innerWidth-card.getBoundingClientRect().right)+'px'
   mp.style.width=card.offsetWidth+'px'
 }
 // Keep the entire notice readable below the account menu and music
 // controls. Text wraps differently by language, especially at high DPI.
 const bottom=innerHeight*.966
 const gap=10
 const reserve=centered||aboveCredit||compact?0:mp.offsetHeight+innerHeight*.016
 const minHeight=card.classList.contains('blank')?card.offsetHeight:
   Math.max(205,card.querySelector('.honor').offsetHeight+card.querySelector('.pay').offsetHeight+68)
 const boundary=compact?mp.getBoundingClientRect().top:bottom-minHeight-reserve
 const playerBelow=player&&!player.hidden&&player.offsetTop>=controls.bottom-1
 const allowance=playerBelow?player.offsetHeight+12:0
 const limit=boundary-controls.top-gap-allowance
 corner.style.setProperty('--board-limit',Math.max(104,Math.floor(limit))+'px')
 const top=Math.max(open?corner.getBoundingClientRect().bottom:0,controls.bottom,player?.getBoundingClientRect().bottom||0)
 host.style.setProperty('--room',Math.max(minHeight,bottom-top-reserve-gap)+'px')
 host.style.setProperty('--card-height',card.offsetHeight+'px')
 if(player && !player.hidden){
   // A narrow window puts the player beneath the account menu. Keep the
   // volume control in the player when it would cover a notice or a name.
   const edge=player.offsetLeft+player.offsetWidth-12
   const spaceBelow=[mp,compact?$('.mini'):card].reduce((limit,el)=>{
     const box=el.getBoundingClientRect()
     return edge>=box.left && edge-42<=box.right ? Math.min(limit,box.top) : limit
   },innerHeight)
   player.style.setProperty('--music-width',player.offsetWidth+'px')
   player.classList.toggle('inline-volume',player.offsetTop+168>spaceBelow)
 }
}
function cardIcon(){return '<svg aria-hidden="true" viewBox="0 0 28 24" fill="none" stroke="currentColor" stroke-width="1.65" stroke-linecap="round" stroke-linejoin="round"><path d="M1 7l4-3 5 2h3m8 11 2-3 4-2-4-9-5 2-4-.5-6 6c1 2 3 2 5 .4L15 9l6.5 6.5c1.6 1.7-.5 4-2.2 2.5L16 15m3.3 3c.4 1.9-1.6 2.8-3 1.5l-2.6-2.6m2.6 2.6c-.6 2-2.2 2-3.5.8l-1.7-1.7m2 2c-1 1-2 .9-3.4-.2L4 14l-3-1V7m4-3-4 9m22-10 4 9"/></svg>'}
const networkGlobe = `<i class="network" aria-hidden="true">
 <svg viewBox="0 0 32 32" fill="none" stroke="currentColor" stroke-width="1.85" stroke-linecap="round" stroke-linejoin="round">
  <path d="M13 27A12.5 12.5 0 1 1 27 12"/>
  <path d="M13 26.8C7 20 7 9 14.5 2Q19 6 19.8 12M2 14.5h15M4.6 7.3Q14 11 24.5 7.3M4.6 22Q9 20 13 20"/>
  <path d="m19.7 21.3 6.1-3.8m-6.1 6 6.1 3.8"/>
  <circle cx="17.5" cy="22.4" r="2.5"/><circle cx="28" cy="16.3" r="2.5"/><circle cx="28" cy="28.4" r="2.5"/>
 </svg>
</i>`
function render(){
 lang=Math.max(0,langs.indexOf(launcherLocale))
 $('.mini').innerHTML=cardIcon()+board[lang]+icon('expand')
 card.classList.toggle('blank',!dataSet?.some(list=>list.length))
 card.setAttribute('aria-label',board[lang])
 full.setAttribute('aria-label',board[lang])
 zoom.setAttribute('aria-label',t(15)+' · Boosty')
 $('.mp').innerHTML=networkGlobe+'<div><b>'+t(5)+'</b><span></span></div>'
 $('.zoom img').src=qr
 $('.zoom button').textContent=t(11)
 mount(card,false)
 place()
}
shadow.addEventListener('click',e=>{
 const action=e.target.closest('[data-a]')?.dataset.a
 if(action==='all'){full.classList.toggle('blank',card.classList.contains('blank'));mount(full,true);full.showModal();full.querySelector('input')?.focus()}
 if(action==='close')full.close()
 if(action==='qr')zoom.showModal()
})
$('.zoom button').onclick=()=>zoom.close()
for(const dialog of [zoom,full]){
 dialog.onclick=e=>{if(e.target===dialog){const b=dialog.getBoundingClientRect();if(e.clientX<b.left||e.clientX>b.right||e.clientY<b.top||e.clientY>b.bottom)dialog.close()}}
 dialog.addEventListener('keydown',e=>e.stopPropagation())
}
// Keep the current list, keyboard focus and search intact during a refresh.
// The next open uses the newest data, even if the zoom dialog was on top.
function supportFocusLink(active){
 if(active.closest('.gift'))return '.gift a[data-donate]'
 return active.hasAttribute('data-donate')?'.pay a[data-donate]':'.pay a'
}
let pendingRender=false
function renderWhenIdle(){
 pendingRender=full.open||zoom.open
 if(!zoom.open && full.open && full.classList.contains('blank')){
   // A first load, outage or previously empty feed has no search state.
   // When the list arrives, show it without requiring a close and reopen.
   const active=shadow.activeElement
   const target=active?.dataset.a?'[data-a="'+active.dataset.a+'"]'
     :active?.matches('a')?supportFocusLink(active):active?.matches('.roll')?'.roll':null
   full.classList.toggle('blank',!dataSet?.some(list=>list.length))
   mount(full,true)
   ;((target && full.querySelector(target))||full.querySelector('input')||full.querySelector('button'))?.focus({preventScroll:true})
 }
 if(!pendingRender){
   const active=shadow.activeElement
   const selector=card.contains(active)?active?.dataset.a?'[data-a="'+active.dataset.a+'"]'
      :active.matches('a')?supportFocusLink(active):active.matches('.roll')?'.roll':null:null
   const top=$('.card .roll')?.scrollTop||0
   render()
   $('.card .roll').scrollTop=top
   if(selector){
     const focus=card.querySelector(selector)
     ;(!focus||focus.hidden?card.querySelector('.pay a'):focus)?.focus({preventScroll:true})
   }
 }
}
function restoreBoardFocus(){
 if(host.hidden||full.open||zoom.open||shadow.activeElement?.getClientRects().length)return
 // Dialog close events are queued. A key press may already have moved
 // focus into the launcher menu since the dialog actually closed.
 const focused=document.activeElement
 if(focused&&focused!==document.body&&focused!==host&&focused.isConnected)return
 const button=host.hasAttribute('compact')?$('.mini'):card.querySelector('[data-a="all"]:not([hidden])')||card.querySelector('.pay a')
 button?.focus({preventScroll:true})
}
full.onclose=()=>{
 if(full.open)return
 full.watcher?.disconnect();full.replaceChildren()
 if(pendingRender)renderWhenIdle()
 restoreBoardFocus()
}
zoom.onclose=()=>{if(pendingRender)renderWhenIdle();restoreBoardFocus()}
const key='reclassified.supporters.v1'
const refreshPeriod=3600000
let last=0,busy=false,refreshTimer,reconnected=false,failures=0
const refreshDelay=()=>failures?Math.min(900000,60000*2**(failures-1)):refreshPeriod
function scheduleRefresh(){
 clearTimeout(refreshTimer)
 if(host.hidden||document.hidden||busy)return
 const remaining=Math.max(0,Math.min(refreshDelay(),last+refreshDelay()-Date.now()))
 refreshTimer=setTimeout(()=>refresh(),remaining)
}
async function refresh(force=false){
 if(force)reconnected=true
 if(host.hidden||document.hidden||busy)return
 force=reconnected
 reconnected=false
 if(!force&&Date.now()>=last&&Date.now()-last<refreshDelay()){scheduleRefresh();return}
 clearTimeout(refreshTimer)
 busy=true
 const controller=new AbortController(),timer=setTimeout(()=>controller.abort(),9000)
 try{
   const response=await fetch(boardFeed,{credentials:'omit',cache:'no-cache',redirect:'error',referrerPolicy:'no-referrer',signal:controller.signal})
   if(!response.ok||Number(response.headers.get('Content-Length'))>524288)throw Error('response')
   const reader=response.body.getReader(),decoder=new TextDecoder('utf-8',{fatal:true})
   let text='',bytes=0
   while(true){
     const {done,value}=await reader.read()
     if(done)break
     if((bytes+=value.length)>524288){controller.abort();throw Error('size')}
     text+=decoder.decode(value,{stream:true})
   }
   text+=decoder.decode()
   const next=normalize(JSON.parse(text))
   const changed=JSON.stringify(next)!==JSON.stringify(dataSet)
   failed=false
   failures=0
   dataSet=next
   if(changed)storeList(next)
   if(changed)renderWhenIdle()
 }catch{
   failures=Math.min(5,failures+1)
   if(!dataSet&&!failed){failed=true;renderWhenIdle()}
 }finally{
   last=Date.now()
   clearTimeout(timer)
   busy=false
   if(reconnected)refresh()
   else scheduleRefresh()
 }
}
function visibility(){
 host.hidden=launcher.dataset.page!=='play'||launcher.hasAttribute('data-launching')||document.body.hasAttribute('data-intro')||document.body.hasAttribute('data-boot')||document.getElementById('primary-menu')?.inert
 clearTimeout(refreshTimer)
 if(host.hidden){zoom.close();full.close();return}
 if(document.hidden)return
 place()
 refresh()
}
try{
 const previous=localStorage.getItem(key)
 if(previous && previous.length<=524288){
   dataSet=normalize(JSON.parse(previous))
   storeList(dataSet,previous)
 }
}catch{}
launcher.append(host)
render()
const watcher=new MutationObserver(visibility)
for(const element of [launcher,document.body,document.getElementById('primary-menu'),document.getElementById('footer-quick')]){
 if(element)watcher.observe(element,{attributes:true,attributeFilter:['data-page','data-launching','inert','data-open','data-boot','data-intro']})
}
const observer=new ResizeObserver(place)
observer.observe(card)
observer.observe(corner)
corner.addEventListener("transitionend",place)
observer.observe(document.getElementById('primary-menu'))
if(document.getElementById('menu-music'))observer.observe(document.getElementById('menu-music'))
window.addEventListener('resize',place)
window.addEventListener('launcherlocale',()=>queueMicrotask(renderWhenIdle))
window.addEventListener('online',()=>refresh(true))
document.addEventListener('visibilitychange',visibility)
visibility()
}
