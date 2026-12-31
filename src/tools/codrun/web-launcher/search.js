function findResults(query, compact = false) {
  const local = pair => translateLauncher(hudCopy(pair));
  const labels = {
    play:setupText('Главная|Home|Startseite|Accueil|Inicio|Home|Strona główna|ホーム'),
    profiles:local(['Настройки профиля','Profile settings']),
    about:translateLauncher(homeText('info'))
  };
  const sections=['play', ...homeSections.settings, 'profiles','trophies','cheats','about'];
  const items=sections.map(id=>[id,labels[id]??translateLauncher(homeText(id)),'']);
  const norm=s=>s.normalize('NFKC').toLocaleLowerCase(launcherLocale).replaceAll('ё','е').trim();
  const term=norm(query);
  if(term){
    const add=(id,key,label)=>{
      const section=items.find(r=>r[0]===id)[1];
      items.push([id,translateLauncher(label),section,key]);
    };
    for(const key of ['scale','worldGrid','gfxShadows','fsrMode','fsrVersion','antiAlias','sharp','filter','textureLod','modelLod','lightBloom','stats'])
      add('graphics',key,graphicsTitle(key));
    for(const key of soundSettings)add('sound',key,homeText(key));
    for(const key of calibrationIds)add('display',key,homeText(key));
    add('display','fps',homeText('displayFps'));
    add('display','fov',homeText('displayFov'));
    add('display','vsync',hudCopy([fields.vsync[0],'Vertical sync']));
    add('display','fullscreen',hudCopy([fields.fullscreen[0],'Fullscreen']));
    for(const key of [...vitaOptions.kbm,'deadzone',...(vitaShowsGyro()?['gyro','gyroSpeed']:[])])
      if(fields[key]&&vitaOptionEnglish[key])add('controls',key,hudCopy([fields[key][0],vitaOptionEnglish[key]]));
    add('hud','preset',hudCopy(['Пресет HUD','HUD preset']));
    add('hud','outlines',hudCopy(['Линии слотов','Slot outlines']));
    // Index the same actions and captions as the current cheats panel.
    const fragment=document.createElement('template');
    fragment.innerHTML=cheatPage();
    for(const row of fragment.content.querySelectorAll('.row')){
      const button=row.querySelector('[data-setting],[data-local-cheat]');
      const name=row.querySelector('.row-label')?.firstChild?.textContent?.trim();
      if(button&&name)add('cheats',button.dataset.setting||button.dataset.localCheat,name);
    }
  }
  const matches=items.filter(([,label,hint])=>norm(label+' '+hint).includes(term));
  if(!matches.length)return '<p class="note">'+setupText('Подходящих разделов нет.|No matching sections.|Keine passenden Bereiche.|Aucune section correspondante.|No hay secciones coincidentes.|Nessuna sezione corrispondente.|Brak pasujących sekcji.|該当する項目はありません。')+'</p>';
  return matches.slice(0,compact?10:24).map(([id,label,hint,key])=>
    '<a class="result" href="'+route(id)+(key?'?focus='+encodeURIComponent(key):'')+'">'+icon(pages[id][1])+'<span>'+escapeHtml(label)+(hint?'<small>'+escapeHtml(hint)+'</small>':'')+'</span>'+arrow()+'</a>').join('');
}
