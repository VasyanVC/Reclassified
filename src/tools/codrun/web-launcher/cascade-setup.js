// Keep the native source pickers, form submission and edition checks in one dialog.
const setupText = words => words.split('|')[['ru','en','de','fr','es','it','pl','ja'].indexOf(launcherLocale)] ?? words.split('|')[1];
const setupForm=byId('game-setup-form'), setupSelect=byId('game-setup-language');
const setupArea=setupForm.querySelector('.game-source-options');
const setupCards=setupForm.querySelector('.game-setup-sources');
const setupFoot=document.createElement('footer');
const setupReadyLabel=()=>shaderStage==='complete'
 ? setupText('Игра готова к запуску|Ready to play|Spiel startbereit|Jeu prêt à démarrer|Juego listo|Gioco pronto|Gra gotowa do uruchomienia|ゲームを開始できます')
 : setupText('Файлы готовы. Скомпилируйте шейдеры.|Files ready. Compile shaders next.|Dateien bereit. Jetzt Shader kompilieren.|Fichiers prêts. Compilez les shaders.|Archivos listos. Compila los shaders.|File pronti. Compila gli shader.|Pliki gotowe. Skompiluj shadery.|ファイルの準備ができました。シェーダーをコンパイルしてください。');
const setupFeedback=document.createElement('div');
setupFeedback.id='setup-feedback';
setupFeedback.setAttribute('role','status');
gameSetup.append(setupFeedback);
function clearSetupFeedback(){
 clearTimeout(feedbackTimers.get(setupFeedback));
 setupFeedback.getAnimations().forEach(animation=>animation.cancel());
 setupFeedback.textContent='';
}
gameSetup.addEventListener('close',clearSetupFeedback);
const setupState=document.createElement('div');
const setupMenu=document.createElement('div');
const setupToggle=document.createElement('button');
const setupNav=document.createElement('nav');
const storageBody=gameSetup.querySelector('.game-setup-storage-body');
const storageStatus=byId('game-storage-status');
const setupSymbol=(path)=>'<svg class="icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="'+path+'"/></svg>';
const setupGlobe=setupSymbol('M2 12a10 10 0 1 0 20 0a10 10 0 1 0-20 0M2 12h20M12 2q-9 10 0 20q9-10 0-20');
const setupFlagCodes={russian:'ru',polish:'pl',english_us:'us',english_gb:'en',english:'en',german:'de',french:'fr',spanish:'es',italian:'it',japanese:'ja'};
function setupLanguageLabel(option){
 const code=setupFlagCodes[option?.value];
 const flag=code==='us'?americanFlag:code?homeFlags(code,false).replace('viewBox="0 0 24 18"','viewBox="0 0 24 18" preserveAspectRatio="none"'):'';
 return '<span class="prep-choice">'+(flag?'<span class="prep-flag" aria-hidden="true">'+flag+'</span>':'')+escapeHtml(option?.text||'')+'</span>';
}
function mountSetup(){
 const grid=document.createElement('div');
 grid.className='prep-grid';
 setupState.className='prep-state';
 setupState.setAttribute('role','status');
 setupArea.prepend(setupState);
 setupCards.prepend(setupCards.querySelector('[data-setup-source=game]'));
 for(const card of setupCards.children){
   const help=document.createElement('p');
   help.className='prep-help';
   card.querySelector('.game-source-actions').before(help);
   const health=card.querySelector('.game-source-health');
   card.querySelector('h3').append(health.firstElementChild);
   for(const button of card.querySelectorAll('.game-source-pick'))button.querySelector('small')?.remove();
 }
 grid.append(setupArea,setupCards);
 setupFoot.append(byId('game-setup-finish'),byId('game-setup-status'));
 setupForm.append(grid,setupForm.querySelector('[data-setup-edition-status]'),setupFoot);
 setupSelect.hidden=true;
 const label=setupSelect.closest('label'),field=document.createElement('div');
 field.className='prep-language';
 field.append(label.firstElementChild,setupSelect,setupToggle,setupMenu);
 label.replaceWith(field);
 setupToggle.type='button';
 setupToggle.setAttribute('aria-haspopup','listbox');
 setupToggle.setAttribute('aria-controls','prep-options');
 setupMenu.id='prep-options';
 setupMenu.role='listbox';
 setupToggle.onclick=()=>languageMenu(setupToggle.getAttribute('aria-expanded')!=='true');
 setupMenu.setAttribute('aria-labelledby','prep-language-title');field.firstElementChild.id='prep-language-title';
 setupToggle.onkeydown=e=>{
  if(['ArrowDown','ArrowUp'].includes(e.key)){e.preventDefault();languageMenu(true)}
 };
 setupMenu.onkeydown=e=>{
  const buttons=[...setupMenu.children],i=buttons.indexOf(document.activeElement);
  const target={ArrowDown:(i+1)%buttons.length,ArrowUp:(i+buttons.length-1)%buttons.length,Home:0,End:buttons.length-1}[e.key];
  if(target!==undefined){e.preventDefault();buttons[target].focus()}
 };
 gameSetup.addEventListener('keydown',e=>{
   if(!setupMenu.hidden&&e.key==='Escape'){e.preventDefault();languageMenu(false);setupToggle.focus()}
 });
 gameSetup.addEventListener('focusin',e=>{if(!field.contains(e.target))languageMenu(false)});
 gameSetup.addEventListener('pointerdown',e=>{if(!field.contains(e.target))languageMenu(false)});
 byId('game-setup-storage').querySelector('header').append(setupNav);
}
let languageFrame=0;
function languageMenu(open){
 const expanded=setupToggle.getAttribute('aria-expanded')==='true';
 if(open===expanded && (open||setupMenu.hidden||languageFrame))return;
 cancelAnimationFrame(languageFrame);
 setupToggle.setAttribute('aria-expanded',String(open));
 const from=setupMenu.hidden?0:setupMenu.getBoundingClientRect().height;
 setupMenu.hidden=false;
 setupMenu.inert=!open;
 // Account for the pinned wizard navigation both when sizing and revealing the list.
 const pinned=getComputedStyle(setupFoot).position==='sticky';
 const footerHeight=pinned?setupFoot.offsetHeight:0;
 const limit=Math.max(68,Math.min(245,gameSetup.clientHeight-footerHeight-setupForm.querySelector('header').offsetHeight-setupToggle.offsetHeight-42));
 if(open)setupMenu.style.height='auto';
 const target=open?Math.min(limit,setupMenu.scrollHeight+2):0;
 const duration=gameSetup.open&&!matchMedia('(prefers-reduced-motion: reduce)').matches?(open?255:235):0;
 const start=performance.now(),alpha=from?Number(getComputedStyle(setupMenu).opacity):0;
 function step(now){
   const t=duration?Math.min(1,Math.max(0,(now-start)/duration)):1;
   const k=t*t*(3-2*t);
   const opacity=alpha+((open?1:0)-alpha)*k;
   setupMenu.style.cssText='margin-top:'+(-8*(1-opacity))+'px;max-height:'+limit+'px;height:'+(from+(target-from)*k)+'px;opacity:'+opacity+';transform:translateY('+(-5*(1-opacity))+'px);overflow:'+(t===1?'auto':'hidden');
   if(open){
     const bottom=gameSetup.getBoundingClientRect().bottom;
     const boundary=pinned?Math.min(bottom,setupFoot.getBoundingClientRect().top):bottom;
     const delta=setupMenu.getBoundingClientRect().bottom-boundary+12;
     if(delta>0)gameSetup.scrollTop+=delta;
   }
   if(t<1){languageFrame=requestAnimationFrame(step);return}
   languageFrame=0;
   setupMenu.hidden=!open;
   if(!open)setupMenu.removeAttribute('style');
   if(open){
     const selected=setupMenu.querySelector('[aria-selected=true]');
     if(document.activeElement===setupToggle||setupMenu.contains(document.activeElement))selected?.focus({preventScroll:true});
     if(selected)setupMenu.scrollTop=Math.max(0,selected.offsetTop-setupMenu.clientHeight+selected.offsetHeight+5);
   }
 }
 step(start);
 if(open)setupMenu.querySelector('[aria-selected=true]')?.focus({preventScroll:true});
}

const setupLocales={...setupFlagCodes,english_us:'en'};
let setupLocaleBefore=null;
function applySetupLocale(locale){
 if(!locale||locale===launcherLocale)return;
 launcherLocale=locale;
 homeLanguage=catalogLang=locale==='ru'?'ru':'en';
 syncHomeLanguage();
 render();
 if(onboardingStep===10)setupFoot.querySelector('.intro-nav')?.replaceWith(onboardingNav());
}
function previewSetupLanguage(){
 const locale=setupLocales[gameSetupLanguage];
 if(!locale||!gameSetupDraft.game)return;
 setupLocaleBefore??=launcherLocale;
 applySetupLocale(locale);
}
gameSetup.addEventListener('close',()=>{
 const previous=setupLocaleBefore;
 setupLocaleBefore=null;
 if(previous&&!gameSetup.open)applySetupLocale(previous);
});
function setupLanguageChange(){
 return Boolean(gameSetupDraft.game && gameSetupLanguage &&
 (gameSetupLanguage!==nativeSnapshot?.settings?.game_language ||
 (setupLocaleBefore!==null && (nativeSnapshot?.inferredEdition || setupLocales[gameSetupLanguage]!==nativeSnapshot?.settings?.launcher_language)) ||
 sourceChanged || gameSetupEdition!==nativeSnapshot?.installation?.edition));
}
function paintSetup(ready){
 const tr=setupText, pending=sourceChanged||setupLanguageChange();
 const signal=kind=>'<i class="prep-signal '+kind+'">'+setupSymbol(kind==='yes'?'M4 12l5 5L20 6':kind==='no'?'M6 6l12 12M6 18L18 6':'M12 5v10M12 19h.1')+'</i>';
 const complete=ready.game&&ready.firmware;
 const headline=pending?tr('Проверьте и примените изменения|Check and apply changes|Änderungen prüfen und anwenden|Vérifiez et appliquez les modifications|Comprueba y aplica los cambios|Verifica e applica le modifiche|Sprawdź i zastosuj zmiany|変更を確認して適用してください'):
 complete?setupReadyLabel():
 ready.game?tr('Добавьте системное ПО|Add system software|Systemsoftware hinzufügen|Ajoutez le logiciel système|Añade el software del sistema|Aggiungi il software di sistema|Dodaj oprogramowanie systemowe|システムソフトウェアを追加'):
 ready.firmware?homeText('setupSelectGame'):homeText('setupMissingFiles');
 const selected=setupSelect.selectedOptions[0];
 setupState.innerHTML=signal(complete&&!pending?'yes':ready.game||ready.firmware||pending?'wait':'no')+'<strong>'+headline+'</strong>'+(gameSetupDraft.game?'<small>'+escapeHtml(gameSetupEdition)+' | '+escapeHtml(translateLauncher(selected?.text||''))+'</small>':'');
 byId('setup-editions-label').innerHTML=setupGlobe+tr('Регион игры|Game region|Spielregion|Région du jeu|Región del juego|Regione di gioco|Region gry|ゲームの地域');
 setupSelect.parentElement.hidden=!gameSetupDraft.game;
 setupSelect.parentElement.firstElementChild.innerHTML=setupGlobe+homeText('setupGameLanguage');
 const previous=setupToggle.dataset.language;
 setupToggle.dataset.language=selected?.value||'';
 if(previous&&previous!==setupToggle.dataset.language&&!matchMedia('(prefers-reduced-motion: reduce)').matches)
   setupToggle.animate([{opacity:.48,transform:'translateY(3px)'},{opacity:1,transform:'none'}],{duration:245,easing:'ease-out'});
 setupToggle.innerHTML=setupLanguageLabel(selected)+icon('down');
 setupToggle.disabled=setupSelect.disabled;
 setupToggle.setAttribute('aria-label',homeText('setupGameLanguage')+' — '+(selected?.text||''));
 languageMenu(false);
 setupMenu.replaceChildren(...Array.from(setupSelect.options,opt=>{
   const b=document.createElement('button');
   b.type='button';b.role='option';b.setAttribute('aria-selected',String(opt.selected));
   b.innerHTML=setupLanguageLabel(opt)+(opt.selected?icon('check'):'');
   b.onclick=()=>{setupSelect.value=opt.value;setupSelect.dispatchEvent(new Event('change',{bubbles:true}));setupToggle.focus()};
   return b;
 }));
 for(const card of setupCards.children){
   const key=card.dataset.setupSource,isGame=key==='game';
   const version=isGame?gameSetupGameVersion:gameSetupFirmwareVersion;
   card.querySelector('output').innerHTML=signal(ready[key]?'yes':'wait');
   card.querySelector('output').ariaLabel=homeText(ready[key]?'done':'setupNotReady');
   const versionLabel=card.querySelector('h3 span:last-child');
   versionLabel.dataset.prefix=version?tr('Версия|Version|Version|Version|Versión|Versione|Wersja|バージョン')+' ':'';
   versionLabel.textContent=version||tr('Не выбрано|Not selected|Nicht ausgewählt|Non sélectionné|Sin seleccionar|Non selezionato|Nie wybrano|未選択');
   card.querySelector('.prep-help').textContent=isGame?
   tr('Папка с игрой, пакет .pkg или архив .zip, .7z, .rar.|Choose a game folder, .pkg package or .zip, .7z or .rar archive.|Spielordner, .pkg-Paket oder .zip-, .7z- bzw. .rar-Archiv wählen.|Choisissez un dossier, un paquet .pkg ou une archive .zip, .7z ou .rar.|Elige la carpeta del juego, un paquete .pkg o un archivo .zip, .7z o .rar.|Scegli una cartella di gioco, un pacchetto .pkg o un archivio .zip, .7z o .rar.|Wybierz folder gry, pakiet .pkg lub archiwum .zip, .7z albo .rar.|ゲームフォルダー、.pkg、または .zip、.7z、.rar アーカイブを選択します。'):
   tr("Скачайте системное ПО или выберите файл .pup.|Download the system software or select a .pup file.|Lade die Systemsoftware herunter oder wähle eine .pup-Datei aus.|Téléchargez le logiciel système ou sélectionnez un fichier .pup.|Descarga el software del sistema o elige un archivo .pup.|Scarica il software di sistema o seleziona un file .pup.|Pobierz oprogramowanie systemowe lub wybierz plik .pup.|システムソフトウェアをダウンロードするか、.pup ファイルを選択してください。");
 }
 for(const [key,text] of Object.entries({folder:'Папка|Folder|Ordner|Dossier|Carpeta|Cartella|Folder|フォルダー',package:'Пакет|Package|Paket|Paquet|Paquete|Pacchetto|Pakiet|パッケージ',firmware:'Файл .pup|.pup file|.pup-Datei|Fichier .pup|Archivo .pup|File .pup|Plik .pup|.pup ファイル'})){
  setupCards.querySelector('[data-pick-source='+key+'] [data-home-copy]').textContent=tr(text);
 }
 byId('game-setup-finish').lastElementChild.textContent=pending?tr('Проверить и применить|Check and apply|Prüfen und anwenden|Vérifier et appliquer|Comprobar y aplicar|Verifica e applica|Sprawdź i zastosuj|確認して適用'):homeText('setupVerify');
}
mountSetup();


// Keys match the native allowlist. Paths come only from the current host snapshot.
const storageHints={
  "gameSource": ".pkg-Paket oder .zip-, .7z-, .rar-Archiv.|Paquet .pkg ou archive .zip, .7z, .rar.|Paquete .pkg o archivo .zip, .7z, .rar.|Pacchetto .pkg o archivio .zip, .7z, .rar.|Pakiet .pkg lub archiwum .zip, .7z, .rar.|元の .pkg、.zip、.7z、.rar ファイル。",
  "folder": "Beim Import gewählter Ordner.|Dossier choisi à l’importation.|Carpeta elegida al importar.|Cartella scelta per l’importazione.|Folder wybrany przy imporcie.|インポート時に選択したフォルダー。",
  "game": "Arbeitsordner der gewählten Edition.|Dossier actif de cette édition.|Carpeta activa de la edición.|Cartella attiva dell’edizione.|Folder roboczy tej edycji.|選択した版の実行フォルダー。",
  "base": "Spieldaten vor dem Update.|Fichiers avant mise à jour.|Datos antes de actualizar.|Dati prima dell’aggiornamento.|Pliki sprzed aktualizacji.|更新前のゲームファイル。",
  "patch": "Ergänzungen zum Hauptarchiv.|Compléments de l’archive principale.|Datos adicionales del juego.|Risorse aggiuntive del gioco.|Dodatki do głównego archiwum.|追加のゲームデータ。",
  "assets": "Hauptarchiv des Spiels.|Archive principale du jeu.|Archivo principal del juego.|Archivio principale del gioco.|Główne archiwum gry.|ゲームのメインアーカイブ。",
  "video": "Filmsequenzen im BIK-Format.|Séquences au format BIK.|Vídeos en formato BIK.|Filmati in formato BIK.|Filmy w formacie BIK.|BIK 形式のゲーム映像。",
  "audio": "Umgebungs- und Ereignisgeräusche.|Sons ambiants et événementiels.|Sonidos ambientales y de eventos.|Suoni ambientali ed eventi.|Dźwięki otoczenia i zdarzeń.|環境音とイベントの効果音。",
  "music": "Musikbank des Spiels.|Banque musicale du jeu.|Banco de música del juego.|Banco musicale del gioco.|Bank muzyki z gry.|ゲーム内の楽曲データ。",
  "vo": "Sprachdateien dieser Edition.|Voix de cette édition.|Voces de esta edición.|Voci di questa edizione.|Głosy w tym wydaniu.|この版の音声データ。",
  "manual": "Handbuchseiten im PNG-Format.|Pages du manuel en PNG.|Páginas del manual en PNG.|Pagine del manuale in PNG.|Strony instrukcji w formacie PNG.|PNG 形式の説明書。",
  "trophy": "Beschreibungen und Symbole der Trophäen.|Descriptions et icônes des trophées.|Descripciones e iconos de trofeos.|Descrizioni e icone dei trofei.|Opisy i ikony trofeów.|トロフィーの説明とアイコン。",
  "meta": "Spielkennung und Version.|Identifiant et version du jeu.|ID y versión del juego.|ID e versione del gioco.|Identyfikator i wersja gry.|ゲームの ID とバージョン。",
  "module": "Mitgelieferte Bibliotheken.|Bibliothèques fournies avec le jeu.|Bibliotecas incluidas en el juego.|Librerie fornite con il gioco.|Biblioteki dostarczone z grą.|ゲームに付属するライブラリー。",
  "softwareSource": "Ursprüngliche .pup-Datei.|Fichier .pup d’origine.|Archivo .pup original.|File .pup originale.|Oryginalny plik .pup.|元の .pup ファイル。",
  "software": "Installierte Systemkomponenten.|Composants système installés.|Componentes instalados.|Componenti installati.|Zainstalowane składniki systemu.|インストール済みのシステムファイル。",
  "os": "Laufzeit- und Grafikbibliotheken.|Bibliothèques graphiques et d’exécution.|Bibliotecas gráficas y de ejecución.|Librerie grafiche e di esecuzione.|Biblioteki wykonawcze i graficzne.|実行環境と描画用のライブラリー。",
  "vs": "Daten der Systemanwendungen.|Données des applications système.|Datos de aplicaciones del sistema.|Dati delle applicazioni di sistema.|Dane aplikacji systemowych.|システムアプリのデータ。",
  "profile": "Daten des aktuellen Spielers.|Données du joueur actuel.|Datos del jugador actual.|Dati del giocatore attuale.|Dane bieżącego gracza.|選択中のプレイヤーのデータ。",
  "saves": "Spielfortschritt und Levelstatus.|Progression et état du niveau.|Progreso y estado del nivel.|Progressi e stato del livello.|Postęp i stan poziomu.|進行状況とステージの状態。",
  "progress": "Ergebnisse und erhaltene Trophäen.|Résultats et trophées obtenus.|Resultados y trofeos obtenidos.|Risultati e trofei ottenuti.|Wyniki i zdobyte trofea.|成績と獲得したトロフィー。",
  "level": "Gespeicherter Levelstatus.|État enregistré du niveau.|Estado guardado del nivel.|Stato salvato del livello.|Zapisany stan poziomu.|保存したステージの状態。",
  "settings": "Anzeige, Grafik, Ton und Steuerung.|Écran, graphismes, son et commandes.|Pantalla, gráficos, sonido y controles.|Schermo, grafica, audio e comandi.|Ekran, grafika, dźwięk i sterowanie.|画面、グラフィック、サウンド、操作。",
  "hud": "Gespeicherte HUD-Layouts.|Dispositions enregistrées.|Diseños guardados.|Disposizioni salvate.|Zapisane układy HUD.|保存したレイアウト。",
  "sessions": "Aufzeichnungen zur Spielzeit.|Relevés du temps de jeu.|Registro del tiempo de juego.|Registro del tempo di gioco.|Rejestr czasu gry.|プレイ時間の記録。",
  "application": "Programmdateien und Ressourcen.|Fichiers et ressources de l’application.|Archivos y recursos de la aplicación.|File e risorse dell’applicazione.|Pliki i zasoby aplikacji.|プログラムと関連ファイル。",
  "web": "Menüs und Vorschaubilder.|Menus et aperçus.|Menús y vistas previas.|Menu e anteprime.|Menu i podglądy.|メニューとプレビュー。",
  "local": "Einstellungen und Protokolle.|Paramètres et journaux.|Ajustes y registros.|Impostazioni e registri.|Ustawienia i dzienniki.|設定とログ。",
  "ini": "Gespeicherte Programmoptionen.|Options enregistrées.|Opciones guardadas.|Opzioni salvate.|Zapisane opcje programu.|保存した設定。",
  "cache": "Lokale Grafikdaten.|Données de rendu locales.|Datos gráficos locales.|Dati grafici locali.|Lokalne dane graficzne.|描画用のローカルデータ。",
  "log": "Startvorgänge und Fehler.|Démarrages et erreurs.|Inicios y errores.|Avvii ed errori.|Uruchomienia i błędy.|起動時のイベントとエラー。",
  "last": "Ausgabe der letzten Aufgabe.|Résultat de la dernière tâche.|Resultado de la última tarea.|Risultato dell’ultima attività.|Wynik ostatniego zadania.|直前の処理結果。"
};
const storageSymbols={
 gameSource:icon('game'),
 video:setupSymbol('M3 5h12v14H3z M15 10l6-4v12l-6-4'),
 manual:setupSymbol('M12 6Q7 3 2 5v14q5-2 10 1 5-3 10-1V5q-5-2-10 1v14'),
 softwareSource:icon('gear'),
 profile:icon('person'),
 application:icon('display'),
 log:setupSymbol('M2 12h5l3-8 4 16 3-8h5')
};
const storageSections=[
 ['storageGameGroup',[
 ['gameSource','Образ или пакет игры|Game image or package|Spielabbild oder Paket|Image ou paquet du jeu|Imagen o paquete|Immagine o pacchetto|Obraz lub pakiet gry|ゲームイメージ・パッケージ','Исходный пакет .pkg или архив .zip, .7z либо .rar.','Original .pkg, .zip, .7z or .rar.'],
 ['game','storageGame','Рабочая папка выбранного издания.','Active game directory.'],
 ['base','Базовая версия|Base game|Grundspiel|Jeu de base|Juego base|Gioco base|Gra podstawowa|基本ゲーム','Файлы игры до применения обновления.','Original game files.'],
 ['patch','Ресурсы обновления|Update resources|Update-Daten|Données de mise à jour|Datos de actualización|Dati aggiornamento|Dane aktualizacji|更新データ','Дополнения к основному архиву игры.','Additional game resources.'],
 ['assets','Основные ресурсы|Game resources|Spielressourcen|Ressources du jeu|Recursos del juego|Risorse di gioco|Zasoby gry|ゲームリソース','Основной архив игровых данных.','Main game archive.']]],
 ['Видео и звук|Video and audio|Video und Audio|Vidéo et audio|Vídeo y sonido|Video e audio|Obraz i dźwięk|映像と音声',[
 ['video','Видеоролики|Cutscenes|Zwischensequenzen|Cinématiques|Cinemáticas|Filmati|Przerywniki filmowe|ムービー','Видеосцены игры в формате BIK.','In-game cinematics in BIK format.'],
 ['audio','Звуковые эффекты|Sound effects|Soundeffekte|Effets sonores|Efectos de sonido|Effetti sonori|Efekty dźwiękowe|効果音','Банки звуков окружения и игровых событий в формате FSB.','Ambient and event sound banks.'],
 ['music','Музыка|Music|Musik|Musique|Música|Musica|Muzyka|音楽','Звуковой банк с музыкой игры.','Game soundtrack bank.'],
 ['vo','Озвучка|Voice tracks|Sprachausgabe|Doublage|Doblaje|Doppiaggio|Dubbing|ボイス','Банки голосовых реплик для языков этого издания.','Voice banks for this edition.']]],
 ['Материалы игры|Game materials|Spielinhalte|Contenu du jeu|Contenido del juego|Contenuti di gioco|Materiały gry|ゲーム資料',[
 ['manual','Руководство|Manual|Handbuch|Manuel|Manual|Manuale|Instrukcja|マニュアル','Страницы оригинального руководства в формате PNG.','Original manual pages in PNG format.'],
 ['trophy','Трофеи игры|Game trophies|Spieltrophäen|Trophées du jeu|Trofeos del juego|Trofei di gioco|Trofea gry|トロフィー','Описания и значки наград. Личный прогресс хранится в профиле.','Trophy descriptions and icons. Progress is stored in your profile.'],
 ['meta','Сведения об издании|Edition details|Editionsdetails|Détails de l’édition|Detalles de edición|Dettagli edizione|Dane wydania|エディション情報','Идентификатор и версия игры.','Game ID and version.'],
 ['module','Модули игры|Game modules|Spielmodule|Modules du jeu|Módulos del juego|Moduli di gioco|Moduły gry|ゲームモジュール','Библиотеки, поставляемые вместе с игрой.','Libraries included with the game.']]],
 ['setupSoftware',[
 ['softwareSource','storageSoftwareSource','Исходный пакет .pup для установки системного ПО.','Original system software package.'],
 ['software','storageSoftware','Установленные компоненты системного ПО.','Installed system components.'],
 ['os','Системные библиотеки|System libraries|Systembibliotheken|Bibliothèques système|Bibliotecas del sistema|Librerie di sistema|Biblioteki systemowe|システムライブラリー','Модули среды выполнения, включая графическую библиотеку.','Runtime and graphics libraries.'],
 ['vs','Системные ресурсы|System resources|Systemressourcen|Ressources système|Recursos del sistema|Risorse di sistema|Zasoby systemowe|システムリソース','Данные системных приложений и оболочки.','System application data.']]],
 ['Профиль и сохранения|Profile and saves|Profil und Spielstände|Profil et sauvegardes|Perfil y partidas|Profilo e salvataggi|Profil i zapisy|プロフィールとセーブデータ',[
 ['profile','Папка профиля|Profile folder|Profilordner|Dossier du profil|Carpeta del perfil|Cartella profilo|Folder profilu|プロフィールフォルダー','Данные выбранного игрока.','Current player data.'],
 ['saves','storageSaves','Файлы игрового прогресса и состояния уровня.','Game progress and level state.'],
 ['progress','Прогресс и трофеи|Progress and trophies|Fortschritt und Trophäen|Progression et trophées|Progreso y trofeos|Progressi e trofei|Postęp i trofea|進行状況とトロフィー','Результаты прохождения и полученные награды.','Results and earned trophies.'],
 ['level','Данные уровня|Level data|Leveldaten|Données du niveau|Datos del nivel|Dati del livello|Dane poziomu|ステージデータ','Состояние уровня, записанное игрой.','Saved level state.'],
 ['settings','Настройки игры|Game settings|Spieleinstellungen|Paramètres du jeu|Ajustes del juego|Impostazioni di gioco|Ustawienia gry|ゲーム設定','Параметры экрана, графики, звука и управления.','Display, graphics, sound and controls.'],
 ['hud','Пресеты HUD|HUD presets|HUD-Vorlagen|Préréglages ATH|Preajustes HUD|Preimpostazioni HUD|Ustawienia HUD|HUD プリセット','Сохранённые варианты расположения элементов интерфейса.','Saved layouts.'],
 ['sessions','История сеансов|Session history|Sitzungsverlauf|Historique des sessions|Historial de sesiones|Cronologia sessioni|Historia sesji|セッション履歴','Записи для подсчёта времени в игре.','Playtime records.']]],
 ['storageApplication',[
 ['application','storageApplication','Исполняемые файлы и ресурсы приложения.','Executables and application resources.'],
 ['web','Интерфейс|Interface|Oberfläche|Interface|Interfaz|Interfaccia|Interfejs|インターフェース','Файлы меню и материалы предпросмотра.','Menus and previews.'],
 ['local','Данные лаунчера|Launcher data|Launcher-Daten|Données du lanceur|Datos del lanzador|Dati del launcher|Dane programu|ランチャーデータ','Параметры и журналы для текущего профиля.','Profile settings and logs.'],
 ['ini','Настройки лаунчера|Launcher settings|Launcher-Einstellungen|Paramètres du lanceur|Ajustes del lanzador|Impostazioni launcher|Ustawienia programu|ランチャー設定','Сохранённые параметры приложения.','Saved application settings.']]],
 ['Диагностика и кэш|Diagnostics and cache|Diagnose und Cache|Diagnostic et cache|Diagnóstico y caché|Diagnostica e cache|Diagnostyka i pamięć podręczna|診断とキャッシュ',[
 ['cache','Кэш шейдеров|Shader cache|Shader-Cache|Cache des shaders|Caché de sombreadores|Cache shader|Pamięć shaderów|シェーダーキャッシュ','Локальные данные подготовки графики.','Local rendering data.'],
 ['log','Журнал лаунчера|Launcher log|Launcher-Protokoll|Journal du lanceur|Registro del lanzador|Registro launcher|Dziennik programu|ランチャーログ','События запуска и сообщения об ошибках.','Startup events and errors.'],
 ['last','Последняя операция|Last operation|Letzter Vorgang|Dernière opération|Última operación|Ultima operazione|Ostatnia operacja|前回の操作','Вывод последней задачи в этом сеансе.','Latest task output in this session.']]]
];
const dbLabels={
 library:'Библиотека данных|Data library|Datenbibliothek|Bibliothèque de données|Biblioteca de datos|Libreria dati|Biblioteka danych|データライブラリー',
 combat:'Журнал боевой статистики|Combat statistics log|Kampfstatistik|Journal des combats|Registro de combate|Registro di combattimento|Dziennik walki|戦闘統計ログ',
 practice:'Данные локальных читов|Local cheat data|Lokale Cheat-Daten|Données des codes locaux|Datos de trucos locales|Dati dei trucchi locali|Dane lokalnych kodów|ローカルチートデータ',
 manifest:'Состав сборки|Build manifest|Build-Manifest|Manifeste de version|Manifiesto de versión|Manifesto della versione|Manifest wersji|ビルド構成',
 previews:'Предпросмотр миссий|Mission previews|Missionsvorschau|Aperçus des missions|Vistas de misiones|Anteprime missioni|Podglądy misji|ミッションのプレビュー',
 receipt:'Проверка шейдеров|Shader verification|Shader-Prüfung|Vérification des shaders|Verificación de sombreadores|Verifica shader|Weryfikacja shaderów|シェーダー検証',
 warm:'Подготовка шейдеров|Shader preparation|Shader-Vorbereitung|Préparation des shaders|Preparación de sombreadores|Preparazione shader|Przygotowanie shaderów|シェーダー準備',
 graphics:'Графика|Graphics|Grafik|Graphismes|Gráficos|Grafica|Grafika|グラフィック',
 cheats:'Читы|Cheats|Cheats|Codes de triche|Trucos|Trucchi|Kody|チート',
 local:'Активный профиль|Active profile|Aktives Profil|Profil actif|Perfil activo|Profilo attivo|Aktywny profil|使用中のプロフィール',
};
const dbText=key=>setupText(dbLabels[key]);
const dbTools=document.createElement('div');
dbTools.className='db-tools';
setupNav.before(dbTools);
function dbHeader(region,ids){
 dbTools.replaceChildren();
 dbTools.hidden=ids.length<2;
 if(dbTools.hidden)return;
 for(const id of ids){
   const b=document.createElement('button');
   b.type='button';b.dataset.copy=id;
   const caption=document.createElement('span');
   caption.textContent='('+translateLauncher(homeText(setupEditions[id]))+')';
   b.append(id,caption);
   b.setAttribute('aria-pressed',String(region===id));
   b.onclick=()=>{if(id!==region){gameSetup.scrollTop=0;refreshGameStorage(id);dbTools.querySelector('[aria-pressed=true]')?.focus({preventScroll:true})}};
   dbTools.append(b);
 }
}
Object.assign(storageSymbols,{previews:icon('display'),practice:icon('bolt'),application:icon('home')});
let storageRevision=0;
let storagePointer=null,storageFrame=0;
// WebView2 drops :focus-visible while the window is inactive. Keep the
// keyboard target across a resize without selecting a different edition.
const storagePane=byId('game-setup-storage');
let storageKey=null;
function rememberStorageKey(button){
 if(storageKey===button)return;
 storageKey?.removeAttribute('data-storage-key');
 storageKey=button;
 storageKey?.setAttribute('data-storage-key','');
}
function storageKeyboard(button){
 return button===document.activeElement && (button===storageKey || button.matches(':focus-visible'));
}
gameSetup.addEventListener('focusin',event=>{
 const target=event.target;
 rememberStorageKey(storagePane.contains(target) && target.matches('button:focus-visible') ? target : null);
},true);
gameSetup.addEventListener('pointerdown',()=>rememberStorageKey(null),true);
gameSetup.addEventListener('close',()=>rememberStorageKey(null));
window.addEventListener('focus',()=>{
 if(!gameSetup.open || storagePane.hidden || !storageKey)return;
 requestAnimationFrame(()=>{
   if(!gameSetup.open || storagePane.hidden || !storageKey || storageKey!==document.activeElement)return;
   if(storageBody.contains(storageKey))revealStorageFocus();
   else revealStorageTab(storageKey);
   scheduleStorageSection();
 });
});
// Sticky controls must not cover the active folder when Tab moves through a long list.
function revealStorageTab(tab){
 if(!tab)return;
 const strip=tab.parentElement;
 if(strip.scrollWidth<=strip.clientWidth)return;
 // A resize must keep keyboard focus visible even if another tab is selected.
 if(strip.contains(document.activeElement)&&storageKeyboard(document.activeElement))tab=document.activeElement;
 const item=tab.getBoundingClientRect(),view=strip.getBoundingClientRect();
 if(item.left<view.left+4)strip.scrollLeft+=item.left-view.left-4;
 else if(item.right>view.right-4)strip.scrollLeft+=item.right-view.right+4;
}
const storageHeader=setupNav.parentElement;
const storageBounds=new ResizeObserver(()=>{
 if(!gameSetup.open||byId('game-setup-storage').hidden)return;
 gameSetup.style.setProperty('--storage-top',Math.ceil(storageHeader.getBoundingClientRect().height)+8+'px');
 gameSetup.style.setProperty('--storage-bottom',Math.ceil(storageStatus.getBoundingClientRect().height)+8+'px');
 revealStorageFocus();
 revealStorageTab(dbTools.querySelector('[aria-pressed=true]'));
 revealStorageTab(setupNav.querySelector('[aria-current]'));
 scheduleStorageSection();
});
storageBounds.observe(storageHeader);
storageBounds.observe(storageStatus);
storageBounds.observe(gameSetup);
function revealStorageFocus(){
 const button=document.activeElement;
 if(!storageBody.contains(button)||!storageKeyboard(button))return;
 const box=button.getBoundingClientRect();
 const top=storageHeader.getBoundingClientRect().bottom+6;
 const bottom=gameSetup.getBoundingClientRect().bottom-storageStatus.getBoundingClientRect().height-8;
 if(box.top<top)gameSetup.scrollTop+=box.top-top;
 else if(box.bottom>bottom)gameSetup.scrollTop+=box.bottom-bottom;
}
storageBody.addEventListener('focusin',event=>{
 if(!storageKeyboard(event.target))return;
 storagePointer=null;
 revealStorageTab(setupNav.querySelector('[aria-current]'));
 revealStorageFocus();
 scheduleStorageSection();
});
for(const strip of [dbTools,setupNav]){
 strip.addEventListener('focusin',event=>revealStorageTab(event.target.closest('button')));
}
function currentStorageSection(){
 storageFrame=0;
 if(!gameSetup.open||byId('game-setup-storage').hidden||!storageBody.childElementCount)return;
 const focused=storageBody.contains(document.activeElement) && storageKeyboard(document.activeElement) ? document.activeElement : null;
 const focusBox=focused?.getBoundingClientRect();
 const focus=focusBox && focusBox.bottom>storageHeader.getBoundingClientRect().bottom && focusBox.top<gameSetup.getBoundingClientRect().bottom ? focused.closest('section') : null;
 const hit=storagePointer?document.elementFromPoint(storagePointer.x,storagePointer.y)?.closest('.game-setup-storage-body > section'):focus;
 const sections=Array.from(storageBody.children);
 let index=sections.indexOf(hit);
 if(index<0){
   const top=setupNav.parentElement.getBoundingClientRect().bottom+12;
   index=sections.findIndex(el=>el.getBoundingClientRect().bottom>top);
   if(index<0||gameSetup.scrollHeight-gameSetup.clientHeight-gameSetup.scrollTop<=1&&gameSetup.scrollTop>0)
     index=sections.length-1;
 }
 const next=setupNav.children[index],previous=setupNav.querySelector('[aria-current]');
 if(previous===next)return;
 previous?.removeAttribute('aria-current');
 next?.setAttribute('aria-current','location');
 revealStorageTab(next);
}
function scheduleStorageSection(){
 if(!storageFrame&&!byId('game-setup-storage').hidden&&gameSetup.open)
   storageFrame=requestAnimationFrame(currentStorageSection);
}
gameSetup.addEventListener('pointermove',event=>{
 if(byId('game-setup-storage').hidden||event.pointerType==='touch')return;
 storagePointer={x:event.clientX,y:event.clientY};
 scheduleStorageSection();
});
gameSetup.addEventListener('pointerleave',()=>{storagePointer=null;scheduleStorageSection()});
gameSetup.addEventListener('scroll',scheduleStorageSection,{passive:true});
window.addEventListener('resize',scheduleStorageSection);
gameSetup.addEventListener('close',()=>{storagePointer=null});
async function refreshGameStorage(requested=gameSetupEdition){
 const ids=Object.keys(setupEditions).filter(setupInstalled);
 const region=ids.includes(requested)||setupSupports(requested)&&gameSetupStaged.game?requested:ids[0]||'';
 const revision=++storageRevision;
 storageStatus.textContent='';
 const label=key=>key.includes('|')?setupText(key):translateLauncher(homeText(key));
 storageBody.replaceChildren();setupNav.replaceChildren();
 const current=()=>revision===storageRevision&&gameSetup.open&&!byId('game-setup-storage').hidden;
 try{
  dbHeader(region,ids);
  const items=await nativeRequest('storage-directory',region);
  if(!current())return;
  const shortcuts=['storageGameGroup',storageSections[1][0],'Материалы|Materials|Material|Contenu|Contenido|Contenuti|Materiały|資料','ПО|System|System|Système|Sistema|Sistema|System|システム','Профиль|Profile|Profil|Profil|Perfil|Profilo|Profil|プロフィール','storageApplication','Диагностика|Diagnostics|Diagnose|Diagnostic|Diagnóstico|Diagnostica|Diagnostyka|診断'];
  const sections=storageSections.map(([name,rows])=>[name,[...rows]]);
  const extra=key=>[key,dbLabels[key],'',''];
  const players=Object.keys(items).filter(key=>key.startsWith('player-'));
  sections[4][1].push(extra('combat'),...players.map(key=>[key,'','','']));
  sections[5][1].push(extra('library'),extra('manifest'));
  sections.splice(5,0,[dbLabels.graphics,[extra('previews'),sections[6][1].shift(),extra('receipt'),extra('warm')]],
      [dbLabels.cheats,[extra('practice')]]);
  shortcuts.splice(5,0,dbLabels.graphics,dbLabels.cheats);
  sections.forEach(([heading,rows],i)=>{
    const section=document.createElement('section'),jump=document.createElement('button');
    const symbol=storageSymbols[rows[0][0]]??icon("storage");
    section.innerHTML='<h3>'+symbol+label(heading)+'</h3>';
    if(i<3&&ids.length>1&&ids.includes(region))section.querySelector('h3').insertAdjacentHTML('beforeend','<small>'+region+'</small>');
    if(i===4){
     const active=document.createElement('small');
     active.dataset.profileName='';
     active.textContent=dbText('local')+' · '+profileDisplayName(nativeSnapshot.profiles.find(p=>p.id===nativeSnapshot.active));
     section.querySelector('h3').append(active);
    }
    for(let [key,name,ru,en] of rows){
      const entry=items[key],last=key==='last';
      if(!entry&&!last&&!['gameSource','game','softwareSource','software','saves'].includes(key))continue;
      if(key==='gameSource'&&entry?.folder){
        name='Исходная папка игры|Source folder|Quellordner|Dossier source|Carpeta de origen|Cartella di origine|Folder źródłowy|元のフォルダー';
        ru='Папка, выбранная при импорте.';en='Folder selected for import.';
      }
      const file=!entry?.folder&&(!['saves','game','software'].includes(key));
      const action=last?setupText('Посмотреть|View|Anzeigen|Voir|Ver|Vedi|Pokaż|表示'):label(file?'storageReveal':'storageOpen');
      const path=entry?.path||label('storageUnavailable');
      const localeKey=key==='gameSource'&&entry?.folder?'folder':key;
      const hint=storageHints[localeKey]?setupText([ru,en,storageHints[localeKey]].join('|')):'';
      const player=key.startsWith('player-');
      const caption=player?escapeHtml(profileDisplayName(entry)):entry?.name?escapeHtml(entry.name):label(name);
      const row=document.createElement('div');
      row.className='dir-row';
      row.innerHTML=icon(last?'storage':file?'setup-file':'setup-folder')+'<div><b>'+caption+'</b>'+(hint?'<small>'+hint+'</small>':'')+(last?'':'<code>'+escapeHtml(path)+'</code>')+'</div>';
      if(player)row.querySelector('b').dataset.profileName='';
      const button=document.createElement('button');
      button.type='button';button.dataset.location=key;
      button.innerHTML=setupSymbol('M14 4h6v6M20 4L10 14M10 5H5v14h14v-5')+action;
      button.disabled=!entry&&!last;
      button.onclick=async()=>{
       if(button.disabled)return;
       button.disabled=true;storageStatus.textContent='';
       try{
         if(last){
           let log=row.querySelector('pre');
           if(log){log.remove();return}
           log=document.createElement('pre');
           log.textContent=await nativeRequest('log')||setupText('В этом сеансе ещё нет записей.|No entries yet.|Noch keine Einträge.|Aucune entrée.|Sin entradas.|Nessuna voce.|Brak wpisów.|記録はありません。');
           row.append(log);log.scrollIntoView({block:'nearest'});
         }else await nativeRequest('open-storage',region+':'+key);
       }catch(error){
         if(current()){await refreshGameStorage(region);storageStatus.textContent=error.message;storageStatus.dataset.ok='false'}
       }finally{button.disabled=false}
      };
      row.append(button);section.append(row);
    }
    if(section.childElementCount===1)return;
    jump.type='button';jump.innerHTML=symbol+label(shortcuts[i]);
    jump.onclick=()=>gameSetup.scrollBy({top:section.getBoundingClientRect().top-setupNav.parentElement.getBoundingClientRect().bottom-10,behavior:matchMedia('(prefers-reduced-motion: reduce)').matches?'instant':'smooth'});
    setupNav.append(jump);storageBody.append(section);
  });
  scheduleStorageSection();
 }catch(error){if(current())storageStatus.textContent=error.message}
}


