  const refresh=byId('release-refresh'), more=byId('release-more'), banner=byId('release-banner');
  const indicator=byId('release-indicator'), offline=byId('release-offline');
  offline.append(byId('offline-art').content.cloneNode(true));
  let expandedRelease=null;
  const releaseWords={
    ru:['Версия','Актуальная версия','Обновление','Скачать','Что нового?','Проверить обновления','Нет описания выпуска.','Для этой сборки не указан репозиторий обновлений.','Открыть выпуск на GitHub','Не удалось проверить обновления'],
    en:['Version','Up to date','Update','Download','What’s new?','Check for updates','No release notes available.','No update repository configured for this build.','Open release on GitHub','Unable to check for updates'],
    de:['Version','Aktuelle Version','Update','Download','Was ist neu?','Nach Updates suchen','Keine Versionshinweise.','Keine Updatequelle eingerichtet.','Release auf GitHub öffnen','Suche fehlgeschlagen'],
    fr:['Version','Version à jour','Mise à jour','Télécharger','Nouveautés','Rechercher des mises à jour','Aucune note de version.','Aucune source de mise à jour configurée.','Ouvrir sur GitHub','Vérification impossible'],
    es:['Versión','Versión al día','Actualización','Descargar','Novedades','Buscar actualizaciones','Sin notas de versión.','No se ha configurado un repositorio.','Abrir en GitHub','No se pudo comprobar'],
    it:['Versione','Versione attuale','Aggiornamento','Scarica','Novità','Cerca aggiornamenti','Nessuna nota di rilascio.','Repository non configurato.','Apri su GitHub','Verifica non riuscita'],
    pl:['Wersja','Aktualna wersja','Aktualizacja','Pobierz','Co nowego?','Sprawdź aktualizacje','Brak opisu wydania.','Nie skonfigurowano repozytorium.','Otwórz na GitHubie','Nie udało się sprawdzić aktualizacji'],
    ja:['バージョン','最新版','更新','ダウンロード','更新内容','更新を確認','リリースノートはありません。','更新元が設定されていません。','GitHubで開く','更新を確認できませんでした']
  };
  const words=()=>releaseWords[launcherLocale]||releaseWords.en;
  function toggleNotes(button) {
    expandedRelease=expandedRelease===button ? null : button;
    for(const node of [openLog,more]){
      const visible=node===expandedRelease;
      node.setAttribute('aria-expanded',String(visible));
      byId(node.getAttribute('aria-controls')).hidden=!visible;
    }
    if(expandedRelease){
      pinned=true;
      renderDetails();
      byId(button.getAttribute('aria-controls')).scrollIntoView({block:'nearest'});
    }
  }
  function renderDetails(){
    if(!expandedRelease)return;
    const latest=expandedRelease===more;
    const details=byId(expandedRelease.getAttribute('aria-controls'));
    const heading=document.createElement('strong');
    heading.textContent='Reclassified '+(latest?availableVersion:installedVersion);
    const body=document.createElement('p');
    body.textContent=(latest?cascadeRelease.notes:cascadeRelease.installedNotes)||words()[6];
    details.replaceChildren(heading,body);
  }
  function renderRelease(){
    const labels=words(), checking=releaseState==='checking', failed=releaseState==='offline';
    if(expandedRelease===more&&!hasUpdate())toggleNotes(null);
    installed.textContent=installedVersion;
    byId('release-label').textContent=labels[releaseState==='current'?1:0];
    byId('corner-update-target').hidden=!hasUpdate();
    byId('corner-available').textContent=availableVersion;
    banner.hidden=!hasUpdate();
    refresh.title=labels[5];
    refresh.setAttribute('aria-label',labels[5]);
    refresh.setAttribute('aria-busy',String(checking));
    byId('release-progress').hidden=!checking;
    byId('release-heading').textContent=labels[2];
    install.textContent=labels[3];
    install.title=labels[8];
    more.querySelector('span').textContent=labels[4];
    offline.hidden=!failed;
    offline.title=labels[9];
    indicator.hidden=!(hasUpdate()||checking||failed);
    indicator.title=failed?labels[9]:checking?labels[5]:labels[2];
    indicator.replaceChildren((failed?offline:checking?refresh:banner).querySelector('svg').cloneNode(true));
    renderDetails();
  }
  refresh.addEventListener('click',async ()=>{
    if(releasePending)return;
    await cascadeLoadRelease(true);
    if(releaseState==='local')notice(words()[7]);
  });
  install.addEventListener('click',async ()=>{
    if (!hasUpdate() || install.disabled) return;
    install.disabled=true;
    try { await nativeRequest('release-open'); } catch(error) { notice(error.message); }
    finally { install.disabled=false; }
  });
  more.addEventListener('click',()=>toggleNotes(more));
  openLog.addEventListener('click',()=>toggleNotes(openLog));
  window.addEventListener('cascade-release',paintAccount);