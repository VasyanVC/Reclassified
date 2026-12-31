# Dalla tua copia per PS Vita al primo avvio

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Seleziona una lingua</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Installation.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Installation.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Installation.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Installation.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Installation.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Installation.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Installation.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Installation.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#primi-passi"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Tutte le guide</a> › <a href="README.md#primo-avvio">🎮 Primo avvio</a></sub></p>

📦 [Windows x64 · 0.0.1](https://github.com/VasyanVC/Reclassified/releases) · [src · 0.0.2](https://github.com/VasyanVC/Reclassified/tree/main/src) · [Codice sorgente e compilazione](../../../src/BUILD.txt) · [GPL-3.0-only](../../../LICENSE)

<details>
<summary>🔧 0.0.2 · RecompLauncher Easy Setup · File e istruzioni di compilazione</summary>

La cartella src contiene i sorgenti del launcher, del ricompilatore e dell’ambiente di esecuzione. Per una compilazione completa servono altre dipendenze e file locali. Il repository non include il gioco, il firmware né le chiavi.

Per compilare la versione preliminare 0.0.2 serve anche lo ZIP originale per Windows della versione 0.0.1, che fornisce risorse ed eseguibili precompilati.

In [RecompLauncher](https://recomplauncher.com/sdk) apri **Easy Setup** per Reclassified 0.0.2 e scegli la cartella del gioco base. Puoi anche indicare una cartella separata per l’aggiornamento 1.02 della stessa regione e il software di sistema ufficiale 3.74 per PS Vita, come file PUP originale o cartella di sistema verificata.

Attendi la conferma dell’importazione. RecompLauncher importa i file selezionati una sola volta durante la preparazione. Seleziona **Play** per aprire Reclassified. Se hai saltato il software di sistema, aggiungilo in Reclassified. Prepara gli shader e avvia il gioco.

Puoi aprire Reclassified.exe direttamente senza installare RecompLauncher. Se avvii il programma direttamente o scegli **Skip Easy Setup**, importa i file manualmente nella configurazione del gioco. Non devi selezionare la cartella di installazione di RecompLauncher in Reclassified.

**Se quando selezioni Play compare un messaggio che indica che il gioco è già in esecuzione**, chiudi l’altra finestra di Reclassified e riprova. In una nuova libreria, senza aggiornamenti, viene installata la versione 1.00. Se hai già installato l’aggiornamento 1.02 per questa regione, verrà mantenuto anche se importi di nuovo solo il gioco base.

Conserva l’intera installazione di Reclassified, inclusi i dati. L’avvio diretto usa `Data`, mentre l’avvio tramite [RecompLauncher](https://recomplauncher.com/sdk) usa `recompdata`. I profili non vengono trasferiti automaticamente tra le due cartelle.

L’inserimento nel catalogo di [RecompLauncher](https://recomplauncher.com/sdk) è ancora da confermare.

📄 [recomplauncher.json](../../../src/recomplauncher.json) · [src/NOTICE.txt](../../../src/NOTICE.txt)

</details>

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Argomenti correlati nel launcher</strong></summary>

Apri le informazioni nel launcher e scegli una sezione oppure usa i link qui sotto per leggere gli stessi argomenti qui.

- 🚀 **<a href="../../../docs/guide/it.md#01-panoramica-e-primi-passi">01 Panoramica e primi passi</a>** — <a href="../../../docs/guide/it.md#prima-di-avviare-il-gioco">Prima di avviare il gioco</a>
- 📦 **<a href="../../../docs/guide/it.md#03-configurazione-e-avvio">03 Configurazione e avvio</a>** — <a href="../../../docs/guide/it.md#primo-avvio-e-personalizzazione">Primo avvio e personalizzazione</a> · <a href="../../../docs/guide/it.md#la-tua-copia-del-gioco-e-il-software-di-sistema">La tua copia del gioco e il software di sistema</a> · <a href="../../../docs/guide/it.md#download-e-installazione-del-software-di-sistema">Download e installazione del software di sistema</a> · <a href="../../../docs/guide/it.md#shader-cache-e-preparazione-allavvio">Shader, cache e preparazione all’avvio</a>

</details>

> [!IMPORTANT]
> Questa guida riguarda la versione del launcher per <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Lo ZIP della documentazione non contiene un programma di installazione. Servono la tua copia del gioco originale per <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita acquistata legalmente e il [software di sistema ufficiale](#4-configura-il-software-di-sistema). Se usi un aggiornamento, verifica che l’ID del titolo corrisponda a quello del gioco base.<br>[Versioni](https://github.com/VasyanVC/Reclassified/releases) · **Reclassified 0.0.1 · Windows x64**

[Ottieni una lista di controllo per la tua edizione](Setup.md) · [Scegli un metodo di importazione](Setup.md#metodi-di-importazione) · [Segnala un problema di configurazione iniziale](../SUPPORT.md#segnalazioni-sulla-configurazione)

[Requisiti](#requisiti) · [Primo avvio](#primo-avvio) · [Importa](#3-importa-il-gioco) · [Software di sistema](#4-configura-il-software-di-sistema) · [Avvio successivo](#avviare-una-seconda-sessione) · [Aggiornamenti](#aggiornamenti)

[Lista di controllo offline e verifica dei file](Setup.md#crea-ununica-lista-di-controllo)

## Requisiti

Il gioco ha funzionato su tutte le configurazioni PC provate dallo sviluppatore. Il PC usato per le misurazioni su <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows aveva 16 GB di RAM.

🔎 **[8 GB di RAM](ROADMAP.md#4-misurare-le-prestazioni-su-un-pc-con-8-gb-di-ram)** · Il gioco non è ancora stato provato su un PC con 8 GB di RAM. La memoria video si conteggia a parte.

| Voce | Configurazione di sviluppo attuale |
| --- | --- |
| Sistema | <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. La guida del launcher consiglia un’installazione aggiornata di <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11. |
| Launcher | **Inclusi** · <a href="https://dotnet.microsoft.com/"><picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> · <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> · <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python</a> · <picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip |
| Grafica | <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan tramite <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU. I requisiti minimi per GPU e VRAM sono ancora in fase di valutazione. |
| Gioco | La tua copia dell’edizione corrispondente per <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita, versione 1.00. Il gioco base è sufficiente per giocare normalmente. L’[allenamento offline](Profiles.md#esercitazioni-offline-e-registri-locali) richiede l’aggiornamento ufficiale 1.02 con lo stesso ID del titolo. |
| Software di sistema | Software di sistema ufficiale di <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita. L’obiettivo è la versione 3.74 o successive. La build attuale accetta solo la 3.74. |
| Importa | Una cartella di gioco o un file PKG separato. La versione portatile include <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> per gli archivi ZIP, 7z e RAR. |

### Confronta il tuo PC

Il portatile di prova usa <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro e dispone di un <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, 16 GB di RAM e due processori grafici. Controlla quale GPU ha usato il gioco prima di confrontare le frequenze dei fotogrammi.

| La tua configurazione | Riferimento più vicino | Cosa controllare |
| --- | --- | --- |
| 🔋 <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon integrata con alimentazione a batteria | [Inizio di dieci missioni](Performance.md#test-della-campagna-su-radeon) | Confronta la stessa missione con la stessa modalità di alimentazione. |
| 🔌 <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon integrata con alimentazione da rete | [Missioni 1 e 7](Performance.md#nuovi-test-con-alimentazione-da-rete) | Confronta le prove sulla stessa riga. Il test a batteria ha usato un riferimento diverso. |
| 💻 <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GeForce RTX 4060 Laptop GPU · 8 GB VRAM | [Operazione 1](Performance.md#operazione-1) | Questa prova precedente ha usato una build e un intervallo di campionamento diversi. |
| 🔎 8 GB di RAM di sistema | [Test hardware da effettuare](ROADMAP.md#4-misurare-le-prestazioni-su-un-pc-con-8-gb-di-ram) | Sono previste prove con una CPU a quattro core e otto thread e una GPU con 4 GB di VRAM. Non sono disponibili stime degli FPS. |

<sub>Hai un hardware diverso? [Confronta due prove sul tuo PC](Comparison.md#confronta-due-prove) con la stessa missione, le stesse impostazioni e la stessa modalità di alimentazione.</sub>

### Piattaforme

[🗺️ Fasi di sviluppo](ROADMAP.md#ordine-di-sviluppo-per-piattaforma) · [📊 Risultati dei test su <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](Performance.md) · [🛟 Guida alla configurazione](../SUPPORT.md#segnalazioni-sulla-configurazione)

| Piattaforma | Disponibilità |
| --- | --- |
| <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Windows x64** | 0.0.1 · Si consiglia <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11. La compatibilità con <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10 22H2 è un obiettivo. |
| <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Linux x86‑64** | Sviluppo previsto in parallelo con <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android e le mod. I primi test sono previsti su <picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS con <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. La compatibilità con <picture><img src="../../../docs/marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine e <picture><img src="../../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Proton resta da verificare. |
| <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Android** | [Sviluppo previsto in parallelo con <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux e le mod](ROADMAP.md#11-pianificare-il-porting-per-android). I dispositivi compatibili e i requisiti minimi sono ancora da definire. |
| <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**macOS · Apple Silicon** | Previsto nella fase successiva insieme a Vita Sync. Il primo obiettivo è un <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mac con chip M1 e <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal. I Mac con processore <picture><img src="../../../docs/marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel non rientrano nel piano attuale. |
| <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Nintendo Switch** | Prevediamo un porting sulla console originale dopo quello per <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS. Per visualizzare i simboli dei pulsanti <picture><img src="../../../docs/marks/nintendo.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo su PC non serve una build per console. |
| <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Wii U** | [Da valutare](ROADMAP.md#possibile-porting-per-wii-u). Potremmo esaminare la fattibilità di un porting dopo la fase dedicata a <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch. |

<details open><summary><strong>🖥️ Specifiche per <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows e tempi per fotogramma</strong></summary>

#### Piattaforme e requisiti

<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> 0.0.1, la prima versione per <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64, è uscita il 31 dicembre 2026. Si consiglia <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 11 x64. La compatibilità con <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 10 22H2 è ancora da confermare. Serve una GPU con driver <picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. Restano da eseguire le prove su un’installazione pulita di <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> 10 e su un PC con 8 GB di RAM.

<p>Nella prima fase prevediamo di sviluppare le mod in parallelo con le versioni per <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux x86‑64 e <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android.</p>

<p>Nella fase successiva prevediamo di lavorare alla versione per <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS e all’integrazione di Vita Sync. Poi intendiamo portare il gioco sulla prima <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a>. In seguito potremmo valutare una versione per <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U.</p>

<p>Il multigiocatore non è ancora disponibile. Il lancio è previsto per il 2027.</p>

[Fasi di sviluppo](ROADMAP.md#ordine-di-sviluppo-per-piattaforma) · [Multigiocatore](ROADMAP.md#multigiocatore)

In <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a>, scegli <code>Reclassified-0.0.1-Windows-x64.zip</code> nella sezione Assets. Gli archivi Source code non contengono il launcher pronto all’uso.

<p>Le configurazioni indicate per le versioni future sono proposte per i test. I requisiti minimi, gli FPS e le date di uscita restano da confermare. Evita di acquistare hardware basandoti solo su queste stime.</p>

<p><strong>Fase 1.</strong> Su <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux proveremo la compilazione degli shader, l’audio e i comandi. Confronteremo i tempi di rendering dei fotogrammi con quelli di <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows nella stessa missione. Su <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android inizieremo verificando l’avvio e la stabilità durante sessioni prolungate. I dispositivi compatibili sono ancora da definire.</p>

<p><strong>Fase 2.</strong> Su <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS confronteremo le prestazioni di <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal con 8 e 16 GB di memoria unificata. Per <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita Sync dovremo verificare il trasferimento dei progressi tra dispositivi e la gestione dei conflitti tra salvataggi.</p>

<p><strong>Fase 3.</strong> Sulla <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch originale confronteremo la modalità portatile e la modalità TV. Verificheremo l’uso della memoria, la qualità dell’immagine e la risposta dei comandi. Solo in seguito decideremo se sviluppare una versione per <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U.</p>

#### Guida all’hardware per Windows

<p>Consigliamo <a href="https://www.microsoft.com/windows/windows-11"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 x64</a>. Per <a href="https://learn.microsoft.com/en-us/windows/release-health/status-windows-10-22H2"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10</a>, la versione di riferimento è la 22H2 x64. Aprire il launcher non basta per verificare il rendering del gioco.</p>

Lo ZIP contiene <picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET, <picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2, <picture><img src="../../../docs/marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python e <picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip. Non serve installarli separatamente. Sono necessari <picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 e un driver <picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan compatibile. Sono state provate solo alcune configurazioni.

<p>Le misurazioni attuali su <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows sono state eseguite con 16 GB di RAM di sistema. I test con 8 GB sono ancora da effettuare. La memoria video è distinta.</p>

<p>Il portatile usato per i test del progetto ha <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro, un <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Ryzen 5 7535HS, 16 GB di RAM e una <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NVIDIA GeForce RTX 4060 Laptop GPU con 8 GB di VRAM.</p>

<p>Sono previsti test anche su un sistema meno potente con 4 core, 8 thread, 8 GB di RAM e 4 GB di VRAM. Resta da verificare se possa mantenere 30 o 60 FPS stabili.</p>

<p>Prevedi spazio per il gioco estratto, l’aggiornamento, il software di sistema, la cache degli shader e i profili. Durante l’importazione l’archivio e i file estratti possono occupare spazio contemporaneamente. Controlla lo spazio libero prima di estrarre i file.</p>

#### Prestazioni e tempo per fotogramma

<p>Parti da 30 FPS con una risoluzione di rendering moderata. Il tempo disponibile per ogni fotogramma è di circa 33,3 ms a 30 FPS o 16,7 ms a 60 FPS. La media degli FPS può nascondere gli scatti.</p>

<p>In «Monitoraggio» scegli «Cadenza dei fotogrammi». Dopo aver preparato gli shader, ripeti due volte lo stesso percorso mantenendo invariati la modalità di alimentazione, la risoluzione e il VSync.</p>

<p>Se gli FPS calano, abbassa la risoluzione di rendering di un livello. Prova l’antialiasing separatamente. Se nessuna delle due modifiche aiuta, ripristina la qualità precedente e controlla i processi in background e la modalità di alimentazione.</p>
</details>

<details open><summary><strong>🗓️ Piani per le piattaforme e possibili porting futuri</strong></summary>

#### Piano di test per Linux

<p>Per i primi test si propone <a href="https://ubuntu.com/about/release-cycle"><picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS</a> x86‑64 con 16 GB di RAM e una GPU con un driver compatibile con <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. Le altre distribuzioni richiedono test separati. Questa configurazione servirà da riferimento per il confronto con <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.</p>

<p>Prevediamo di mantenere <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> e <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. Proveremo separatamente <a href="https://docs.mesa3d.org/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mesa</a> e i driver del produttore per verificare la compilazione degli shader, l’audio, i comandi e la cadenza dei fotogrammi.</p>

<p>Occorre adattare la finestra del launcher, i percorsi dei profili e il blocco dei file. Il funzionamento con <picture><img src="../../../docs/marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine e <picture><img src="../../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Proton è ancora da verificare.</p>

#### Android

<p>Lo sviluppo per <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android è previsto in parallelo con <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux e le mod. Non sono ancora disponibili una build o un elenco dei dispositivi compatibili.</p>

#### macOS e Apple Silicon

<p>I primi test sono previsti su <a href="https://support.apple.com/en-us/111883"><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MacBook Air (M1, 2020)</a> con <a href="https://support.apple.com/en-sg/120282"><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS Sequoia 15</a>. Confronteremo 16 e 8 GB di memoria unificata, partendo da 16 GB. La versione minima di <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS è ancora da definire.</p>

<p>Per eseguire il gioco in modo nativo su <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apple Silicon è necessaria una build <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM64. Prevediamo di usare <a href="https://developer.apple.com/metal/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal</a> e tradurre gli shader da <a href="https://www.khronos.org/spirv/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V</a> a <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal Shading Language. Non copiare la cache degli shader di <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.</p>

<p>CPU e GPU condividono la memoria. I test riguarderanno il caricamento delle texture, la pressione sulla memoria e la regolarità dei fotogrammi nelle sessioni prolungate. I Mac con processori <picture><img src="../../../docs/marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel non rientrano nei piani attuali.</p>

<p>Prevediamo di aggiungere la sincronizzazione tramite Vita Sync in parallelo con lo sviluppo della versione per <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS. Questa funzione non è ancora disponibile.</p>

#### Nintendo Switch originale

<p>Dopo la fase dedicata a <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS, intendiamo portare il gioco sulla prima <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a>. Non è ancora disponibile una build per la console. Dopo i test si definiranno i requisiti per il software di sistema e lo spazio di archiviazione, oltre all’obiettivo in termini di FPS.</p>

<p>Prima occorre valutare i limiti di memoria, la grafica e i comandi. Poi si proveranno le modalità portatile e TV. Non è ancora chiaro se il gioco sarà compatibile.</p>

<p>«<picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console» permette di scegliere i simboli dei pulsanti visualizzati su PC. Se colleghi i <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con o un <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Pro Controller al PC, usa la versione per PC.</p>

#### Wii U

<p>Potremmo valutare un porting su <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U dopo la fase dedicata a <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch. Non è in programma alcuna attività di sviluppo per Wii U.</p>
</details>

## Primo avvio

### 📦 Versione portatile 0.0.1

Estrai l’intero archivio in una cartella con permessi di scrittura. Avvia <code>Reclassified.exe</code> accanto alla cartella <code>App</code>. Il file ZIP del codice sorgente su <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub</a> non contiene il launcher pronto all’uso.

Per impostazione predefinita, la cartella <code>Data</code> contiene profili, salvataggi, impostazioni, libreria e cache degli shader. Chiudi il gioco e il launcher prima del trasferimento. Copia l’intera cartella Reclassified e conserva l’originale finché non hai verificato i progressi nella nuova posizione.

👤 [Trasferire un profilo](Profiles.md) · 🛟 [Aiuto per l’avvio](../SUPPORT.md) · [File di gioco](#3-importa-il-gioco) · [Software di sistema](#4-configura-il-software-di-sistema) · [Shader e avvio](#5-verifica-e-gioca)

1. **Crea un profilo.** Scegli un avatar e la lingua dell’interfaccia. Il soprannome deve contenere 10–24 caratteri senza spazi. Usa solo lettere (A–Z, a–z), cifre (0–9) e i simboli `! ? . _ -`. Includi almeno una maiuscola, una cifra e uno di questi simboli. La procedura guidata salva i progressi man mano che avanzi. [Riprendi la configurazione se si interrompe](Profiles.md#riprendi-la-configurazione-del-profilo).

   Il launcher usa la lingua dell’interfaccia per i titoli delle finestre di selezione di file e cartelle. I pulsanti standard come Apri e Annulla sono forniti da <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows e potrebbero essere in una lingua diversa.
2. Per il primo profilo, schermo, grafica, audio, comandi e HUD sono già configurati. La casella «<strong>Vai alla preparazione del gioco</strong>» compare solo per il primo profilo e inizialmente è deselezionata. Scegli «Avanti» per controllare o modificare le impostazioni nei passaggi da 2 a 6. Per passare direttamente al punto 7 con le stesse impostazioni, seleziona prima la casella.
3. **Apri Configura gioco.** Seleziona il gioco e il software di sistema nell’ordine che preferisci. Conferma l’ID del titolo rilevato, seleziona una delle lingue disponibili e scegli Verifica e applica. Durante la configurazione iniziale anche Avanti applica le scelte.
4. **Completa la creazione del profilo.** Seleziona Avanti, consulta Trucchi e Informazioni, poi seleziona Crea profilo.
5. **Prepara gli shader.** Nella schermata iniziale scegli Compila shader sotto Gioca se richiesto. Un aggiornamento del driver o l’azzeramento della cache può richiedere una nuova compilazione.
6. **Conferma il profilo attivo e l’edizione.** [Se Gioca resta bloccato](../SUPPORT.md#perché-il-pulsante-gioca-è-bloccato), controlla le due righe di preparazione sotto il pulsante.

### Scegli il tuo punto di partenza

<details><summary>Ho una cartella, un PKG o un archivio</summary>

Per una nuova edizione seleziona il gioco base e, se vuoi, l’aggiornamento regionale corrispondente. Puoi selezionare i file in qualsiasi ordine. Se includi un PUP, il launcher installa prima il software di sistema. Installa il gioco base prima del relativo aggiornamento. L’allenamento richiede la versione 1.02 di quell’edizione.

Se l’edizione è già installata, [selezionala senza importarla di nuovo](#5-verifica-e-gioca). Per una cartella, scegli quella che contiene direttamente <code>sce_sys</code>. Un singolo PKG non va inserito in uno ZIP. Usa una sola edizione per archivio. Puoi includere il gioco base, il relativo aggiornamento o entrambi. [Controlla la struttura e i limiti](#3-importa-il-gioco).

Per importare insieme il gioco e l’aggiornamento, seleziona la cartella che contiene <code>app0</code> e <code>patch0</code>. Entrambi devono avere lo stesso ID del titolo. Se importi di nuovo <code>app0</code>, l’aggiornamento 1.02 già installato per lo stesso ID del titolo rimane attivo. Per avviare la versione 1.00 separatamente, estrai lo ZIP in una nuova cartella vuota e importa solo <code>app0</code> in quella cartella. Prima di cambiare versione, chiudi il gioco e crea una copia di sicurezza della cartella [<picture><img src="../../../docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md).

> Nella versione 0.0.2 scegli Cartella nella configurazione del gioco e seleziona la cartella che contiene una sola edizione. Il launcher legge i file `sce_sys/param.sfo` nelle sottocartelle per identificare il gioco, l’aggiornamento, la regione e le versioni. Per la versione 1.00 basta il gioco base. Dopo la conferma dell’importazione, il gioco è salvato nella libreria. La copia originale non serve più per giocare. Puoi eliminare i file di origine o l’immagine del gioco che si trovano fuori dalla cartella di installazione. Conserva un backup per la reinstallazione. Conserva l’intera installazione, inclusa la cartella Data per l’avvio diretto o recompdata con RecompLauncher.
>
> `app/PCSB00232` + `patch/PCSB00232`

</details>

<details><summary>Ho un backup o solo un aggiornamento</summary>

Conserva un backup di Gestione contenuto per il ripristino. Il launcher non può importarlo direttamente. Per un aggiornamento 1.02 serve anche il gioco base 1.00 con lo stesso ID del titolo. [Identifica l’edizione](Editions.md) · [Consulta i requisiti della copia](#2-crea-una-copia-privata).

</details>

<details><summary>Ho il gioco, ma mi serve ancora il software di sistema di <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita</summary>

Alla prima installazione, scarica il software di sistema <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PS Vita</a> 3.74 dal sito di <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> o seleziona il file PUP originale. Nella versione 0.0.2, usa "Cartella 3.74" solo per riutilizzare i file già estratti da una precedente installazione. Il launcher verifica le dimensioni e l’hash SHA-256 del PUP oppure il file della versione e due moduli nella cartella.

</details>

## 1 Identifica la tua copia

[Confronta gli ID dei titoli e le lingue del gioco](Editions.md)

Controlla l’ID del titolo sulla scheda o nei metadati dell’applicazione installata. Usa lo stesso ID per entrambe le cartelle. La versione base è la 1.00 e l’aggiornamento facoltativo supportato è la 1.02. La sola patch non basta per avviare il gioco. Scegli l’edizione in base all’ID prima di scegliere la lingua. Pur essendo entrambe europee, PCSB00213 e PCSB00232 includono lingue diverse.

## 2 Crea una copia privata

Usa la tua copia del gioco. Scegli un metodo di esportazione consentito per il tuo sistema e nella tua zona. Conserva un backup separato dei salvataggi.

- **Backup della console.** Su un PC che dispone già di Assistente gestione contenuto, collega <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita, apri Gestione contenuto → Copia contenuto → Sistema <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita a PC → Applicazioni, seleziona il gioco se è nell’elenco e copialo. Consulta le istruzioni di <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony sul [trasferimento delle applicazioni](https://manuals.playstation.net/document/en/psvita/cm/app_pc.html) e [sul backup](https://manuals.playstation.net/document/en/psvita/cm/backup_pc.html). Questa copia serve al ripristino. Il launcher non supporta l’importazione di un backup di Gestione contenuto.
- **Copia della cartella.** Se hai già accesso autorizzato ai file di gioco leggibili sulla tua <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita, cerca la cartella del titolo in `gro0:app` per una scheda o in `ux0:app` per un gioco installato. Copia l’intera cartella in una nuova directory del PC mantenendo i nomi dei file e la gerarchia. Se è installato l’aggiornamento, copia separatamente la cartella corrispondente da `ux0:patch`. Prima di scollegare la console verifica che il trasferimento sia terminato. Per la struttura delle cartelle di <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita consulta la [guida rapida di <picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K](https://vita3k.org/quickstart). I formati di installazione differiscono da quelli di questo launcher.
- **Pacchetto esistente.** Se disponi già di un PKG compatibile proveniente da una fonte autorizzata, selezionalo direttamente. Il launcher non procura il gioco, gli aggiornamenti o le licenze mancanti. I backup cifrati, le copie incomplete e gli eseguibili modificati potrebbero non superare la verifica. Rinominarli o inserirli in uno ZIP non li rende compatibili.

Esempio per l’edizione <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;statunitense. Seleziona ogni cartella che contiene direttamente `sce_sys`. Conserva gli originali fuori dalla libreria scrivibile.

```text
Base/PCSE00097/
  sce_sys/param.sfo
  eboot.bin
  build.psa
  …
Update/PCSE00097/
  sce_sys/param.sfo
  …
```

## 3 Importa il gioco

Crea un profilo locale. Apri Configura gioco e scegli Cartella o Pacchetto. Se il gioco base e l’aggiornamento sono separati, puoi selezionarli in qualsiasi ordine. In un archivio unico mantieni separate le due cartelle. Cambiando l’ID del titolo si annulla la selezione precedente dell’origine. Prima di accettare la scelta, il launcher legge i metadati locali e verifica l’ID del titolo e la versione. Usa la 1.00 per il gioco base e la 1.02 per l’aggiornamento facoltativo. Superare questa verifica non garantisce che l’eseguibile o tutte le risorse corrispondano a quelli previsti.

La versione portatile include <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> per gli archivi ZIP, 7z e RAR. Includi al massimo un gioco base e un aggiornamento corrispondente. Una versione non supportata o un secondo gioco nello stesso archivio comportano il rifiuto dell’intera selezione. Lo strumento di importazione rifiuta i percorsi duplicati e le voci cifrate. **0.0.1** · Estrai separatamente gli archivi annidati. Un PKG singolo non richiede un archivio. **0.0.2** · Gli archivi ZIP, 7z e RAR possono essere annidati fino a due livelli. Ogni importazione è limitata a 16 archivi, 50.000 voci e 8 GiB di dati estratti in totale.

**Se un archivio <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR non si apre**, verificalo in <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip e controlla l’ID del titolo e la versione di ogni elemento. Ora il launcher riconosce le normali voci <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 con i campi dei collegamenti vuoti. Se l’archivio supera il test ma il launcher continua a rifiutarlo, [segnala il problema di configurazione](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml). Indica la versione di <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip e la dimensione dei dati decompressi. Ometti nomi dei file, percorsi e dati di gioco.

### Verifica dello spazio necessario per l’archivio

📦 **Prima di importare** · In <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip apri la cartella principale dell’archivio e seleziona tutte le voci. Usa la dimensione totale dei dati decompressi in byte, indicata in Dimensione. La colonna Dimensione compressa mostra i dati compressi e può far sottostimare lo spazio necessario.

| Cosa controllare | Limite o requisito |
| --- | --- |
| Contenuto dell'archivio | Fino a 50 000 voci e 8 GiB dopo la decompressione (8 589 934 592 byte). Avere più spazio su disco non aumenta nessuno dei due limiti. |
| Unità dei file temporanei | Dimensione dei dati decompressi più 256 MiB. Se dopo l’estrazione i dati occupano 3 GiB, servono 3.328 MiB di spazio temporaneo. |
| Unità della libreria | Lascia spazio aggiuntivo per il gioco installato e gli aggiornamenti. Se entrambe le posizioni si trovano sulla stessa unità, considera la somma dei due requisiti. [Consulta le dimensioni misurate](Performance.md#archiviazione-locale). |

[Calcolare lo spazio temporaneo su <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](Setup.md#crea-ununica-lista-di-controllo) · Scegli Archive e inserisci solo il numero di byte dei dati decompressi. Per l’esempio precedente inserisci `3221225472`. Il calcolo non esamina l’archivio né verifica lo spazio sulle due unità.

## 4 Configura il software di sistema

Usa un PUP ufficiale di <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony senza modifiche. Al momento <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified accetta solo la versione 3.74. L’obiettivo è supportare la 3.74 e successive. Prevediamo di aggiungere il supporto per le versioni più recenti man mano che le verifichiamo.

| File | Risultato |
| --- | --- |
| PUP originale di <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony per la versione 3.74 | Accettato se intestazione, dimensioni e valore <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 corrispondono. Il launcher ricontrolla il file locale prima dell’installazione. |
| 📂 **Cartella 3.74** · 0.0.2 | Scegli la cartella 3.74 estratta durante una precedente installazione. Se hai solo il PUP, seleziona direttamente il file. `Data/Library/firmware/3.74` · `recompdata/Library/firmware/3.74` |
| Una versione successiva di <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony | Attendi una build del launcher che la supporti esplicitamente. Un numero di versione più alto da solo non conferma la compatibilità. |
| PUP precedente, modificato, incompleto o sconosciuto | Rifiutato. Procurati il file originale direttamente da <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Rinominare un file non ne cambia il contenuto. |

Per scaricare dal sito di <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> serve una connessione a Internet. Puoi verificare un PUP originale o una cartella 3.74 già preparata anche offline.

**Se il software di sistema risulta ancora mancante**, lascia al suo posto la cartella esistente. Il launcher controlla i dati della versione installata e due moduli necessari usando lo stesso elenco di file del runtime. Il nome della cartella da solo non prova che l’installazione sia completa. Seleziona di nuovo il PUP originale o usa Scarica, poi verifica l’indicatore del software di sistema.

La dimensione prevista per il PUP ufficiale della versione 3.74 è di 133.834.240 byte. Per esaminare il tuo file in <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell, esegui il comando seguente dalla cartella che lo contiene, sostituendo il nome indicato con quello effettivo.

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath .\PSVUPDAT.PUP
```

<picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 · `6EF6DC8DA6DB026F28647713E473486D770087A605C52A8D751BFCA7478386CF`

## 5 Verifica e gioca

[🔒 Il pulsante Gioca è bloccato](../SUPPORT.md#perché-il-pulsante-gioca-è-bloccato) · [🪟 Finestra vuota o schermo nero](../SUPPORT.md#problemi-di-avvio-e-schermate-nere)

1. Seleziona la lingua del gioco. Usa Verifica e applica per salvare le modifiche in sospeso o Verifica per controllare la configurazione attuale. Puoi passare da un’edizione installata all’altra senza importarle di nuovo.

   🛠️ **Avvio rapido** · Il launcher rileva la regione e la versione della tua copia e seleziona automaticamente l’eseguibile di <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> già compilato per quell’edizione. Non occorre compilare il codice del gioco sul PC. Attendi la fine dell’importazione. Se richiesto, prepara gli shader per la tua scheda grafica, quindi seleziona «Gioca».
2. Controlla gli indicatori del gioco e del software di sistema. Se hai selezionato un aggiornamento, conferma l’edizione e la versione.
3. Torna al menu principale. Se sotto Gioca compare Compila shader, selezionalo e attendi il completamento. Il cambio di edizione o l’aggiornamento del driver grafico può richiedere una nuova cache degli shader.
4. Controlla il profilo attivo, poi seleziona Gioca. Se il pulsante resta bloccato, completa il passaggio indicato subito sotto.

**Mantenere selezionata un’edizione.** Se l’unica edizione installata è diversa dalla scelta salvata, il launcher può mostrarla temporaneamente. Per mantenerla, selezionane la lingua anche se è già evidenziata e scegli Verifica e applica. Se annulli, l’edizione salvata resta invariata. Se hai più edizioni e nessuna è selezionata, scegli prima l’ID del titolo.

Non condividere gioco, PUP, salvataggi o profili esportati. Una verifica dell’hash riuscita conferma solo l’identità del file. Prima di condividere una schermata o una segnalazione, rimuovi i percorsi personali e le notifiche.

---

[Primi passi](../README.md#primi-passi) · [Primo avvio](#primo-avvio) · [Configurare i comandi](PLAYER.md#comandi)

[Configurazione del gioco e primo avvio](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml)

### Avviare una seconda sessione

Seleziona il profilo in base al nome e all’avatar. Controlla l’edizione in Configura gioco e seleziona Gioca. Puoi riutilizzare i file preparati per altri profili su questo PC. Dopo aver aggiornato il driver o modificato la scala di rendering, controlla se è richiesta una nuova preparazione degli shader.

**Se Gioca non è disponibile**, leggi il passaggio in sospeso subito sotto il pulsante. Usa [Configura gioco → Banca dati](Profiles.md#trovare-i-file-nella-banca-dati) per trovare il pacchetto di origine o la cartella preparata. In Informazioni cerca profili, shader o HUD per trovare aiuto senza aprire un browser.

## Aggiornamenti

**Quale versione stai consultando?** La barra del titolo e il menu del profilo mostrano la versione installata di <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified. Configura gioco mostra la versione del gioco e verifica separatamente il software di sistema di <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita. Ad esempio, è normale vedere 3.74 accanto a 1.00 se giochi senza la patch facoltativa.

| Che cosa è cambiato | Cosa controllare |
| --- | --- |
| Build di <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified | Avvio diretto · Nel menu del profilo seleziona il numero di versione per leggere le note della build installata, se disponibili. In questa build Cerca aggiornamenti non ha una fonte configurata. [Esporta il profilo di ogni giocatore](Profiles.md#sul-pc-di-origine) prima di cambiare build. Lo ZIP del repository non può aggiornare il launcher. Con l’avvio tramite RecompLauncher i dati sono in recompdata e gli aggiornamenti sono gestiti da RecompLauncher. |
| Gioco base · 1.00 | [Verifica l’ID del titolo](Setup.md#scegli-la-tua-copia). Se hai solo l’aggiornamento, importa prima il gioco originale. Il pacchetto 1.00 non richiede una patch. I [test in gioco](Editions.md#come-leggere-i-risultati) sono documentati separatamente. |
| Patch ufficiale del gioco · 1.02 | Mantieni la versione base 1.00. Verifica che l’ID del titolo coincida su entrambe le copie e [importa l’aggiornamento](#3-importa-il-gioco). Il download del software di sistema non fornisce questa patch. |
| Software di sistema di <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita · Solo la versione 3.74 in questa build | Per scaricare dal sito di <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> serve una connessione a Internet. Puoi verificare un PUP originale o una cartella 3.74 già preparata anche offline. |
| Driver grafico | Controlla lo stato degli shader sotto Gioca. Se la preparazione non è terminata, attendi il completamento prima di [confrontare le prestazioni](Comparison.md#confronta-due-prove). |

<details>
<summary>Prima e dopo il cambio di build</summary>

**Prima** · Termina la sessione e torna al launcher. Lascia intatta l’esportazione precedente e salva la nuova con un nome diverso. Gli ZIP dei profili contengono dati personali e non sono cifrati. Non condividerli.

**Dopo** · Conferma il giocatore attivo, l’ID del titolo e la versione del gioco. Usa la [lista di controllo del profilo](Profiles.md#verificare-il-trasferimento) per confrontare un checkpoint noto, una preimpostazione dell’HUD e il numero di trofei ottenuti. Se i progressi non tornano, [fermati prima di creare un nuovo salvataggio](Profiles.md#progressi-mancanti).

Copia questo blocco in una nota privata per confrontare due sessioni.

```text
Build del launcher prima / dopo
ID del titolo e versione del gioco prima / dopo
Verifica del software di sistema
Versione del driver e stato di preparazione degli shader
Checkpoint, preimpostazione dell’HUD e numero di trofei
Prima differenza rilevata
```

</details>

**Qualcosa ha smesso di funzionare?** Se la stessa azione funzionava in una build precedente, [segnala una regressione](Reports.md#prima-funzionava). Se la configurazione non è mai terminata, [individua il primo passaggio bloccato](../SUPPORT.md#segnalazioni-sulla-configurazione). Puoi segnalare ciò che hai osservato senza reinstallare una build precedente.

## Guida di riferimento del launcher

<details open><summary><strong>🎮 Configurazione del PC, profili e menu principale</strong></summary>

#### Configurazione del PC con Windows 11 o Windows 10

<p><strong>Sistema consigliato.</strong> Usa un’installazione ufficiale di <a href="https://www.microsoft.com/windows/windows-11"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11</a> x64 con licenza, attivata e aggiornata. Per un PC personale vanno bene le edizioni Home e Pro. Il launcher non richiede un abbonamento a <a href="https://www.microsoft.com/microsoft-365"><picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft 365</a>, non chiede il codice Product Key di <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows e non gestisce l’attivazione.</p>

<p>Compatibilità con <a href="https://support.microsoft.com/en-us/windows/deployment/updates-lifecycle/windows-10-support-has-ended-on-october-14-2025"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10</a>. Il supporto standard per <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10 Home e Pro è terminato il 14 ottobre 2025. Le versioni LTSC e gli aggiornamenti di sicurezza estesi seguono calendari distinti. La compatibilità dipende dalla build del sistema operativo, dai driver e dai componenti di sistema. Non tutte le versioni di <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10 sono state provate.</p>

<p>La versione portatile include <a href="https://dotnet.microsoft.com/"><picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> e <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a>. Se la finestra rimane vuota, verifica che sia presente la cartella <code>App</code> ed estrai di nuovo l’archivio in un’altra cartella. Per il gioco serve un driver <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> fornito dal produttore della scheda video o del PC.</p>

#### Primo avvio e personalizzazione

<p>Al primo utilizzo o quando aggiungi un profilo, usa l’icona della matita per scegliere tra 27 avatar. Scegli la lingua del menu. Usa 10–24 caratteri senza spazi. Sono ammessi solo lettere dell’alfabeto inglese, cifre e i simboli <code>! ? . _ -</code>. Includi almeno una maiuscola, una cifra e uno di questi simboli.</p>

<p>Nove segmenti indicano l’avanzamento. Per il primo profilo, schermo, grafica, audio, comandi e HUD sono già configurati. La casella «<strong>Vai alla preparazione del gioco</strong>» compare solo per il primo profilo e inizialmente è deselezionata. Scegli «Avanti» per controllare o modificare le impostazioni nei passaggi da 2 a 6. Per passare direttamente al punto 7 con le stesse impostazioni, seleziona prima la casella.</p>

<p><strong>Impostazioni iniziali</strong> · Il gioco si avvia a schermo intero con sincronizzazione verticale attiva, un limite di 60 FPS, un campo visivo di 90° e una scala di rendering di 2×. I quattro livelli del volume sono al 100%. Il dispositivo di input viene selezionato automaticamente. La scala dei sottotitoli dell’HUD è impostata al 65%.</p>

<p>Le modifiche si salvano automaticamente. Usa «Indietro» e «Avanti» per passare da una fase all’altra. Una volta salvato il nome, la configurazione riprende alla riapertura del launcher. «Crea profilo» apre il menu principale.</p>

<p>Il primo profilo è obbligatorio. Per scartare un profilo aggiuntivo che stai ancora configurando, seleziona «Annulla» sotto la barra di avanzamento. Attendi due secondi e seleziona «Interrompi». Verifica quale profilo è attivo.</p>

#### Menu principale e procedura di avvio

<p><strong>Primi passi.</strong> Seleziona un profilo nel menu principale. Se «Gioca» non è disponibile, controlla le voci sotto il pulsante. Verifica prima il gioco e il software di sistema, poi prepara gli shader. Prima di iniziare una missione puoi configurare schermo, grafica, comandi, HUD e audio.</p>

<p><strong>Salvataggio delle modifiche.</strong> Le impostazioni standard si applicano appena le modifichi. Scegli «Salva» per conservarle. Se compare una richiesta all’uscita, scegli «Salva» o «Annulla». Le preimpostazioni con nome si creano separatamente.</p>

<p><a href="PLAYER.md#musica-del-menu">Musica del menu</a>. Nella schermata iniziale seleziona il disco per mettere in pausa o riprendere la riproduzione. Se il brano non si carica, seleziona di nuovo il disco per riprovare. Trascina il mouse o il dito sulla forma d’onda per spostarti nel brano. Con il pulsante del disco attivo, premi <kbd>Tab</kbd> per raggiungere la barra temporale. Usa le frecce sinistra e destra per spostarti di un secondo alla volta. Con il controller, seleziona la barra temporale, premi Conferma, poi sinistra o destra sulla croce direzionale. Premi Conferma o Indietro per terminare.</p>

<p><strong>Link e disponibilità.</strong> In fondo alla schermata iniziale, il codice QR a sinistra apre <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>. La bacheca dei sostenitori rimanda a <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a>. In alto in Informazioni, i tre codici QR aprono il <a href="https://github.com/VasyanVC">profilo <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub di <picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>, <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> e <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a>. L’archivio del repository contiene il codice sorgente e la documentazione. Scarica il launcher pronto all’uso da Releases. Modifiche e Native Sync non sono ancora disponibili. Native Sync è la dicitura attuale nel menu. Il <a href="ROADMAP.md#ordine-di-sviluppo-per-piattaforma">piano di sviluppo</a> prevede l’integrazione di Vita Sync.</p>

[<picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Abbonamento mensile ↗](https://boosty.to/vasyanvc) · [₽ Donazione una tantum ↗](https://boosty.to/vasyanvc/donate) · [Come sostenere il progetto](Projects.md#come-sostenere-il-progetto)
</details>

<details open><summary><strong>📦 Pacchetti, archivi e file temporanei</strong></summary>

#### La tua copia del gioco e il software di sistema

<p><strong>File di origine.</strong> In «Configura gioco» scegli una cartella o un pacchetto della tua copia. Se la legge e la licenza lo consentono, puoi creare un’immagine locale della tua copia (dump). Verifica la corrispondenza della regione e della versione dell’aggiornamento. I pacchetti di edizioni diverse possono essere incompatibili.</p>

<p><strong>Software di sistema.</strong> Devi procurarti il software di sistema separatamente. Rispetta le condizioni del fornitore quando lo scarichi e lo utilizzi. Per le istruzioni di installazione del file PUP consulta la sezione sul software di sistema.</p>

<p><strong>Verifica.</strong> Seleziona "Check" per aggiornare lo stato dei file installati. Lo stato "Ready" indica che i controlli di compatibilità tecnica sono stati superati. Questi controlli non attestano la provenienza dei file né conferiscono diritti. Il database indica dove si trovano i dati di origine e quelli preparati.</p>

<p><strong>Salvataggi.</strong> Crea un profilo o importa il tuo archivio del profilo. Fai una copia di sicurezza dei progressi prima di importarli o azzerarli. Conserva il gioco originale, gli aggiornamenti e i file personali separatamente dalla libreria di lavoro.</p>

#### Preparazione del gioco e verifica delle versioni

<p><strong>Primi passi.</strong> Scegli la cartella o il pacchetto del gioco e il software di sistema nell’ordine che preferisci. La versione 1.00 basta per giocare normalmente. L’allenamento richiede il corrispondente aggiornamento 1.02. Seleziona una lingua e scegli Verifica e applica. Durante la configurazione iniziale anche Avanti applica queste modifiche. Per importare insieme il gioco e l’aggiornamento, seleziona la cartella che contiene <code>app0</code> e <code>patch0</code>. Entrambi devono avere lo stesso ID del titolo.</p>

<p><strong>Edizioni regionali.</strong> PCSE00097 (<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Stati Uniti), PCSB00213 (<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europa), PCSB00232 (<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russia e <picture><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Polonia) e PCSG00135 (<picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Giappone) usano cartelle separate. Il launcher seleziona automaticamente l’eseguibile della versione 1.00. L’aggiornamento 1.02 e il gioco base devono avere lo stesso ID del titolo. Le lingue disponibili variano in base all’edizione. Alcune migliorie e alcuni trucchi sono pensati per la versione 1.02.</p>

<p><strong>Passaggio a un’altra edizione.</strong> In Configura gioco seleziona un’edizione installata e una lingua disponibile. Puoi cambiare edizione senza importare di nuovo gli stessi file. Scegli Verifica e applica, poi controlla che gli shader siano pronti. Il profilo attivo conserva la scelta. Usa profili separati per mantenere indipendenti i progressi.</p>

<p><strong>Cartelle e pacchetti.</strong> Per i dati estratti seleziona la cartella del gioco. La finestra di selezione dei pacchetti elenca PKG, ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z e <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. L’estensione consente di selezionare un file, ma il contenuto deve comunque avere la struttura prevista. Un aggiornamento non sostituisce il gioco base. Puoi selezionare i file in qualsiasi ordine. Se includi un PUP, il launcher installa prima quello, poi il gioco base e infine l’aggiornamento corrispondente.</p>

<p>Se la verifica non riesce. Controlla che la cartella sia accessibile, che ci sia spazio libero sull’unità e che la versione del pacchetto corrisponda. Esegui un backup dei progressi prima di ripetere l’importazione. Evita di mescolare i tuoi file con quelli dell’installazione di un’altra persona. Prima di importare un’altra edizione, <a href="Editions.md#cerca-una-lingua-del-gioco">verifica le lingue disponibili per ciascun ID del titolo</a>.</p>

#### Importazione di ZIP, 7z, RAR e PKG

<p>In «Configura gioco» scegli l’opzione per i pacchetti. La versione portatile include <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> per gli archivi ZIP, 7z e RAR. Puoi selezionare direttamente un file PKG.</p>

<p><strong>Cosa puoi importare insieme.</strong> Usa una sola edizione per archivio. Puoi includere il gioco base con un aggiornamento, solo il gioco base o solo l’aggiornamento. Il sistema di importazione cerca file PKG e cartelle contenenti sce_sys/param.sfo. 0.0.1 · Estrai separatamente gli archivi annidati. Un PKG singolo non richiede un archivio. 0.0.2 · Gli archivi ZIP, 7z e RAR possono essere annidati fino a due livelli. Ogni importazione è limitata a 16 archivi, 50.000 voci e 8 GiB di dati estratti in totale.</p>

<p><strong>Estrazione manuale.</strong> Apri il tuo archivio in <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip, scegli «Estrai» e seleziona una cartella vuota separata. Mantieni la struttura delle cartelle. Se ottieni un file PKG, selezionalo nel launcher. Se il gioco è già estratto, scegli la cartella che contiene direttamente sce_sys. Evita di unire cartelle di edizioni diverse.</p>

#### Limiti di importazione e file temporanei

<p><strong>Prima dell'estrazione.</strong> Il sistema di importazione controlla l’elenco delle voci dell’archivio. Rifiuta le voci cifrate, i collegamenti, i percorsi duplicati e quelli che puntano all’esterno della cartella di estrazione. Accetta al massimo 50.000 voci e un totale di 8 GiB di dati non compressi.</p>

<p><strong>Spazio libero.</strong> Sull’unità che contiene la cartella temporanea del launcher serve spazio per i file di gioco estratti e almeno altri 256 MiB. Prevedi spazio anche per la libreria, soprattutto se si trova sulla stessa unità.</p>

<p><strong>Dopo l'estrazione.</strong> L’estrazione ha un limite di cinque minuti. Al termine vengono verificati i percorsi dei file estratti, i tipi di pacchetto e le edizioni. La normale procedura di pulizia rimuove la cartella temporanea di preparazione. Questi controlli non garantiscono l’autenticità dei contenuti. Usa archivi di provenienza affidabile.</p>
</details>

<details open><summary><strong>💾 Software di sistema, lingue e spazio di archiviazione</strong></summary>

#### Download e installazione del software di sistema

<p>Alla prima installazione, scarica il software di sistema <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PS Vita</a> 3.74 dal sito di <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> o seleziona il file PUP originale. Nella versione 0.0.2, usa "Cartella 3.74" solo per riutilizzare i file già estratti da una precedente installazione. Il launcher verifica le dimensioni e l’hash SHA-256 del PUP oppure il file della versione e due moduli nella cartella.</p>

<p><strong>Come funziona il pulsante «Scarica».</strong> Il launcher consulta la pagina del fornitore e individua l’aggiornamento di sistema. La disponibilità dipende dal fornitore. Indirizzi, disponibilità regionale e condizioni possono cambiare. Se il download fallisce, puoi selezionare un file compatibile ottenuto legalmente in precedenza. Il link PSVUPDAT.PUP apre la pagina del software di sistema di <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Se il launcher continua a segnalare file mancanti, lascia la cartella al suo posto. <a href="#4-configura-il-software-di-sistema">Reinstalla il software di sistema</a> usando Scarica o il PUP originale della versione 3.74. Il launcher verifica i dati della versione e due moduli necessari.</p>

<p><strong>Aggiornamenti separati.</strong> L’aggiornamento del software di sistema e quello del gioco hanno funzioni diverse. Installando l’uno non si installa l’altro. Il download del software di sistema non include livelli, salvataggi o l’aggiornamento del gioco.</p>

#### Lingua del launcher, lingua del gioco e regione

<p><strong>Lingua del launcher.</strong> Quando applichi una lingua al gioco, imposti anche quella del launcher e dell’overlay. In seguito puoi cambiare la lingua dell’interfaccia nel menu del profilo. La scelta viene salvata per il profilo attivo. Influisce su etichette, messaggi, indicazione per saltare i filmati e notifiche dei trofei locali. Non cambia testi, dialoghi e filmati del gioco.</p>

<p><strong>Lingua del gioco.</strong> Il launcher confronta la scelta con le lingue rilevate nell’installazione. Se manca una lingua, controlla l’edizione e i file. Il selettore non scarica traduzioni né fornisce le registrazioni vocali mancanti.</p>

<p><strong>Regione e trasferimenti.</strong> Le edizioni si distinguono per regione. Fai una copia di sicurezza prima di trasferire i salvataggi da un’edizione all’altra. Se due versioni hanno una lingua in comune, non è detto che una accetti i progressi o l’aggiornamento dell’altra.</p>

#### Archiviazione, file di lavoro e backup

<p><strong>Percorsi dei file.</strong> Apri Configura gioco → Banca dati. Scegli un’edizione installata per trovare il pacchetto di origine, i file estratti, i contenuti multimediali, le risorse, il software di sistema, il profilo, il launcher e la diagnostica. Mostra seleziona un file. Apri entra in una cartella. Le voci dipendono dai dati disponibili.</p>

<p><strong>Scrittura su disco.</strong> L’importazione, l’estrazione, la preparazione, le modifiche alle impostazioni e le sessioni di gioco creano o aggiornano file locali. Conserva copie separate dell’immagine originale e dell’aggiornamento di sistema. Non considerare la libreria di lavoro un archivio immutabile.</p>

<p><strong>Prima di spostare i file.</strong> Esci dal gioco e attendi la fine delle operazioni sui file. Esporta separatamente i profili che ti servono. Dopo lo spostamento, prima di eliminare le vecchie copie, verifica che la libreria venga riconosciuta, i profili si carichino e i progressi siano intatti.</p>
</details>

---

<sub>[↑ Torna al primo avvio](README.md#primo-avvio) · [Tutte le guide](README.md) · [Ricevere assistenza](../SUPPORT.md#soluzioni-per-sintomo)</sub>
