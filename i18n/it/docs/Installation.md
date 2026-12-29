# Dalla tua copia per PS Vita al primo avvio

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Installation.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Installation.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Installation.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Installation.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Installation.md) **[<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](Installation.md)** [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Installation.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Installation.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#primi-passi) › [Tutte le guide](README.md) › [🎮 Primo avvio](README.md#primo-avvio)</sub>

> [!IMPORTANT]
> Questa guida copre il launcher <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows interno. La documentazione ZIP non contiene alcun programma di installazione. Hai bisogno della tua copia legalmente acquistata del gioco <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita originale e del [software di sistema ufficiale](#4-configura-il-software-di-sistema). Se si utilizza un aggiornamento, abbinare il suo ID del titolo al gioco di base.

[Ottieni una lista di controllo per la tua edizione](Setup.md) · [Scegli un metodo di importazione](Setup.md#metodi-di-importazione) · [Segnala un problema di configurazione iniziale](../SUPPORT.md#segnalazioni-sulla-configurazione)

[Requisiti](#requisiti) · [Primo avvio](#primo-avvio) · [Importazioni](#3-importa-il-gioco) · [Software di sistema](#4-configura-il-software-di-sistema) · [Avvio successivo](#avviare-una-seconda-sessione) · [Aggiornamenti](#aggiornamenti)

[Elenco di controllo e verifica dei file](Setup.md#crea-ununica-lista-di-controllo)

## Requisiti

Abbiamo intenzione di testare un PC con 8 GB del sistema RAM. I test <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows finora utilizzati 16 GB. Prestazioni stabili a 8 GB rimangono non verificate. La memoria video è separata.

| Articolo | Configurazione dello sviluppo attuale |
| --- | --- |
| Sistema | <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. La guida del launcher raccomanda un'installazione aggiornata Windows 11. |
| Launcher | <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft Edge WebView2 Runtime è richiesto separatamente. Il pacchetto interno comprende.<picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NET, l'interprete <picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python e gli script di supporto. |
| Grafica | <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan attraverso <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU. GPU minimo e VRAM sono ancora in fase di valutazione. |
| Gioco | La tua edizione <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita corrispondente a 1.00. Il gioco normale funziona con il gioco base. La pratica offline richiede l'aggiornamento ufficiale 1.02 per lo stesso ID del titolo. · [Allenamento offline](Profiles.md#esercitazioni-offline-e-registri-locali) |
| Software di sistema | Software ufficiale di sistema <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita. Target 3.74 o versioni successive. Versione attuale 3.74 solo. |
| Importazioni | Una directory di gioco o standalone PKG. [<picture><img src="../../../docs/marks/archive.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZIP](https://support.microsoft.com/en-us/windows/zip-and-unzip-files-8d28fa72-f2f9-712f-67df-f80cf89fd4e5), [<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z](https://www.7-zip.org/7z.html) e [<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR](https://www.rarlab.com/) di gestione utilizza un'installazione locale di <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip. |

### Confronta il tuo PC

Il computer portatile di prova funziona <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro con un <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, 16 GB di RAM e due processori grafici. Controllare quale GPU il gioco utilizzato prima di confrontare i tassi di frame.

| La tua configurazione | Riferimento più vicino | Cosa controllare |
| --- | --- | --- |
| 🔋 <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon integrato a batteria | [Dieci ingressi della missione](Performance.md#test-della-campagna-su-radeon) | Confronta la stessa missione e la stessa modalità di potenza. |
| 🔌 Integrato <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon sulla potenza AC | [Missioni 1 e 7](Performance.md#nuovi-test-con-alimentazione-da-rete) | Confronta le prove nella stessa riga. Il test della batteria ha usato una linea di base diversa. |
| 💻 <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GeForce RTX 4060 Laptop GPU · 8 GB VRAM | [Operazione 1](Performance.md#operazione-1) | Questo test storico ha usato una versione diversa e una finestra di campionamento. |
| 🔎 8 Sistema GB RAM | [Test di hardware in attesa](ROADMAP.md#4-misurare-le-prestazioni-su-un-pc-con-8-gb-di-ram) | Un quattro-core, otto-thread CPU e una GPU con 4 GB di VRAM sono previsti per i test. No FPS la stima è disponibile. |

<sub>[Confronta due rune sul tuo PC](Comparison.md#confronta-due-prove) con la stessa missione, impostazioni e modalità di alimentazione.</sub>

### Piattaforme

[🗺️ Fasi di sviluppo](ROADMAP.md#ordine-di-sviluppo-per-piattaforma) · [📊 Risultati del test <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](Performance.md) · [🛟 Guida alla configurazione](../SUPPORT.md#segnalazioni-sulla-configurazione)

| Piattaforma | Disponibilità |
| --- | --- |
| <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Windows x64** | <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 è consigliato. Windows 10 22H2 è un obiettivo di compatibilità. |
| <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Linux x86‑64** | Pianificato accanto a <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android e mods. I primi test sono destinati a <picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS con <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. <picture><img src="../../../docs/marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine e <picture><img src="../../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Proton rimangono non verificati. |
| <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Android** | Pianificato accanto a [<picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux](ROADMAP.md#11-pianificare-il-porting-per-android) e mod. I dispositivi supportati e i requisiti minimi devono ancora essere determinati. |
| <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**macOS · Apple Silicon** | Pianificato con Vita Sync nella fase successiva. Il primo obiettivo è un <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mac M1 con <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal. I Mac <picture><img src="../../../docs/marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel sono al di fuori del piano corrente. |
| <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Nintendo Switch** | Pianifichiamo una porta alla console originale dopo la porta <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS. Utilizzando i prompt dei pulsanti <picture><img src="../../../docs/marks/nintendo.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo su PC non è necessario una versione della console. |
| <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Wii U** | Tentativo. Possiamo esplorare un porto dopo la fase <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch. · [Da valutare](ROADMAP.md#possibile-porting-per-wii-u) |

<details open><summary><strong>🖥️ <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows specifiche e tempi di cornice</strong></summary>

#### Piattaforme e requisiti

<p>La build interna attuale funziona su <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. In ogni fase continueremo a migliorare le prestazioni, la stabilità, il launcher e la sua interfaccia.</p>

<p>Nella prima fase prevediamo di sviluppare le mod in parallelo con le versioni per <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux x86‑64 e <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android.</p>

<p>Nella fase successiva prevediamo di lavorare alla versione per <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS e all’integrazione di Vita Sync. Poi intendiamo portare il gioco sulla prima <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a>. In seguito potremmo valutare una versione per <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U.</p>

<p>Il multigiocatore non è ancora disponibile. Potrebbe arrivare durante lo sviluppo delle versioni per <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux e <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android e delle mod oppure nella fase dedicata a <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS. Non è stata fissata una data.</p>

[Fasi di sviluppo](ROADMAP.md#ordine-di-sviluppo-per-piattaforma) · [Multigiocatore](ROADMAP.md#multigiocatore)

<p>Ogni piattaforma ha bisogno di un launcher compatibile e runtime. Non è disponibile nessuna versione pubblica. Se una versione è pubblicata su <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a>, controlla il sistema operativo, l'architettura CPU e la versione prima di scaricarlo.</p>

<p>Le configurazioni indicate per le versioni future sono proposte per i test. I requisiti minimi, gli FPS e le date di uscita restano da confermare. Evita di acquistare hardware basandoti solo su queste stime.</p>

#### Guida all’hardware per Windows

<p>Preferisci <a href="https://www.microsoft.com/windows/windows-11"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11</a> x64. L'obiettivo di compatibilità <a href="https://learn.microsoft.com/en-us/windows/release-health/status-windows-10-22H2">Windows 10 x64</a> è 22H2. Controllare il driver <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> e <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft Edge WebView2 Runtime</a>. Raggiungere la schermata iniziale conferma che il programma del launcher ha iniziato e caricato un profilo. Configurazione del gioco e gameplay richiedono controlli separati.</p>

<p>Le attuali misure <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows utilizzano 16 GB del sistema RAM. La prova a 8 GB è ancora in sospeso.</p>

<p>Il portatile usato per i test del progetto ha <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro, un <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Ryzen 5 7535HS, 16 GB di RAM e una <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NVIDIA GeForce RTX 4060 Laptop GPU con 8 GB di VRAM.</p>

<p>Sono previsti test anche su un sistema meno potente con 4 core, 8 thread, 8 GB di RAM e 4 GB di VRAM. Resta da verificare se possa mantenere 30 o 60 FPS stabili.</p>

<p>Prevedi spazio per il gioco estratto, l’aggiornamento, il software di sistema, la cache degli shader e i profili. Durante l’importazione l’archivio e i file estratti possono occupare spazio contemporaneamente. Controlla lo spazio libero prima di estrarre i file.</p>

#### Prestazioni e tempo per fotogramma

<p>Parti da 30 FPS con una risoluzione di rendering moderata. Il tempo disponibile per ogni fotogramma è di circa 33,3 ms a 30 FPS o 16,7 ms a 60 FPS. La media degli FPS può nascondere gli scatti.</p>

<p>In «Monitoraggio» scegli «Cadenza dei fotogrammi». Dopo aver preparato gli shader, ripeti due volte lo stesso percorso mantenendo invariati la modalità di alimentazione, la risoluzione e il VSync.</p>

<p>Se gli FPS calano, abbassa la risoluzione di rendering di un livello. Prova l’antialiasing separatamente. Se nessuna delle due modifiche aiuta, ripristina la qualità precedente e controlla i processi in background e la modalità di alimentazione.</p>
</details>

<details open><summary><strong>🗓️ Piani di piattaforma e possibili porte future</strong></summary>

#### Piano di test per Linux

<p>Per i primi test si propone <a href="https://ubuntu.com/about/release-cycle"><picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS</a> x86‑64 con 16 GB di RAM e una GPU con un driver compatibile con <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. Le altre distribuzioni richiedono test separati. Questa configurazione servirà da riferimento per il confronto con <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.</p>

<p>Prevediamo di mantenere <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> e <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. Proveremo separatamente <a href="https://docs.mesa3d.org/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mesa</a> e i driver del produttore per verificare la compilazione degli shader, l’audio, i comandi e la cadenza dei fotogrammi.</p>

<p>Occorre adattare la finestra del launcher, i percorsi dei profili e il blocco dei file. Il funzionamento con <picture><img src="../../../docs/marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine e <picture><img src="../../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Proton è ancora da verificare.</p>

#### Android

<p>Il lavoro su <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android è pianificato accanto a <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux e mods. Non è ancora disponibile nessuna lista di compatibilità della versione o del dispositivo.</p>

#### macOS e Apple Silicon

<p>I primi test sono previsti su <a href="https://support.apple.com/en-us/111883"><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MacBook Air (M1, 2020)</a> con <a href="https://support.apple.com/en-sg/120282"><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS Sequoia 15</a>. Confronteremo 16 e 8 GB di memoria unificata, partendo da 16 GB. La versione minima di macOS è ancora da definire.</p>

<p>Per eseguire il gioco in modo nativo su <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apple Silicon è necessaria una build <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM64. Prevediamo di usare <a href="https://developer.apple.com/metal/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal</a> e tradurre gli shader da <a href="https://www.khronos.org/spirv/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V</a> a <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal Shading Language. Non copiare la cache degli shader di <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.</p>

<p>CPU e GPU condividono la memoria. I test riguarderanno il caricamento delle texture, la pressione sulla memoria e la regolarità dei fotogrammi nelle sessioni prolungate. I Mac con processori <picture><img src="../../../docs/marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel non rientrano nei piani attuali.</p>

<p>Prevediamo di aggiungere la sincronizzazione tramite Vita Sync in parallelo con lo sviluppo della versione per <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS. Questa funzione non è ancora disponibile.</p>

#### Nintendo Switch originale

<p>Dopo la fase dedicata a <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS, intendiamo portare il gioco sulla prima <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a>. Non è ancora disponibile una build per la console. Dopo i test si definiranno gli obiettivi per il software di sistema, lo spazio di archiviazione e gli FPS.</p>

<p>Prima occorre valutare i limiti di memoria, la grafica e i comandi. Poi si proveranno le modalità portatile e TV. Non è ancora chiaro se il gioco sarà compatibile.</p>

<p>«<picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console» permette di scegliere i simboli dei pulsanti visualizzati su PC. Se colleghi i <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con o un <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Pro Controller al PC, usa la versione per PC.</p>

#### Wii U

<p>Possiamo esplorare un porto <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U dopo la fase <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch. Nessun lavoro di sviluppo è programmato.</p>
</details>

## Primo avvio

**Mantenere l'installazione interna insieme.** Avviare <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified dalla sua scorciatoia del launcher. La cartella di anteprima dipende da altre parti dell'installazione per caricare i profili e preparare il gioco. Se hai spostato solo quella cartella, controlla l'installazione prima di modificare i dati del giocatore. · [controllare l'installazione](../SUPPORT.md#problemi-di-avvio-e-schermate-nere)

1. **Crea un profilo.** Scegli un avatar e la lingua dell’interfaccia. Il soprannome deve contenere 10–24 caratteri senza spazi. Usa solo lettere (A–Z, a–z), cifre (0–9) e i simboli `! ? . _ -`. Includi almeno una maiuscola, una cifra e uno di questi simboli. La procedura guidata salva i progressi man mano che avanzi. Riprendi la configurazione se si interrompe. · [Riprendi una configurazione interrotta](Profiles.md#riprendi-la-configurazione-del-profilo)

   Il launcher utilizza la lingua dell'interfaccia per i titoli di file e di raccoglitore di cartelle. <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows fornisce pulsanti standard come Apri e Annulla, quindi la loro lingua può differire.
2. Scegliere visualizzazione, grafica, suono, controlli e impostazioni HUD. Inizia con i valori predefiniti se si desidera confrontare le prestazioni in seguito.
3. **Aprire la configurazione del gioco.** Seleziona il tuo software di gioco e di sistema in entrambi gli ordini. Confermare il titolo rilevato ID, selezionare una lingua disponibile e scegliere Controllare e applicare. Durante la configurazione iniziale, Next applica anche le tue scelte.
4. Terminare la creazione del profilo. Selezionare Avanti, rivedere Trucchi e Informazioni, quindi selezionare Crea profilo.
5. **Preparate gli ombrelli.** Nella schermata iniziale, scegliere Shader Compilation sotto Giocare se richiesto. Un aggiornamento del driver o il ripristino della cache può richiedere un'altra compilazione.
6. Confermare il profilo attivo e l'edizione. [Se Play rimane bloccato](../SUPPORT.md#perché-il-pulsante-gioca-è-bloccato), controllare le due righe di preparazione sotto di esso.

### Scegli il tuo punto di partenza

<details><summary>Ho una cartella, una PKG o un archivio</summary>

Per una nuova edizione, selezionare il gioco base e, facoltativamente, l'aggiornamento regionale corrispondente. È possibile selezionare i file in qualsiasi ordine. Se si include un PUP, il launcher installa prima il software di sistema. Installa il gioco di base prima dell'aggiornamento corrispondente. La pratica richiede 1.02 per quell'edizione. Se l'edizione è già installata, passare senza importarlo di nuovo. Per una cartella, scegliere la directory contenente <code>sce_sys</code>. Un singolo PKG non ha bisogno di un wrapper ZIP. Utilizzare un'edizione per archivio. È possibile imballare il gioco di base, il suo aggiornamento corrispondente o entrambi. [Controllare il layout e i limiti](#3-importa-il-gioco). · [commutare senza importarlo di nuovo](#5-verifica-e-gioca)

</details>

<details><summary>Ho un backup o solo un aggiornamento</summary>

Mantenere un backup Content Manager per il recupero. Il launcher non può importarlo direttamente. Un aggiornamento 1.02 ha anche bisogno di una base 1.00 con lo stesso ID del titolo. [Identificare l'edizione](Editions.md) · Rivedere i requisiti di copia. · [Verificare i requisiti di copia](#2-crea-una-copia-privata)

</details>

<details><summary>Ho il gioco ma ho ancora bisogno di software di sistema <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita</summary>

Nella configurazione del gioco, utilizzare Download o selezionare il proprio PUP. La versione corrente controlla la 3.74 PUP separatamente dall'aggiornamento del gioco. [Controllare la dimensione del file e <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256](#4-configura-il-software-di-sistema).

</details>

## 1 Identifica la tua copia

[Confronta ID titolo e lingue di gioco](Editions.md)

Controllare il ID del titolo sulla scheda o nei metadati applicativi installati. Utilizzare lo stesso ID per entrambe le cartelle. La base è 1.00 e l'aggiornamento opzionale supportato è 1.02. Una patch da sola non può iniziare il gioco. Scegli l'edizione di ID prima di scegliere una lingua. PCSB00213 e PCSB00232 hanno diversi gruppi linguistici nonostante siano stati rilasciati in Europa.

## 2 Crea una copia privata

Utilizzare la propria copia del gioco. Scegliere un metodo di esportazione consentito per il sistema e la posizione.

- **Console di backup.** Su un sistema con Content Manager Assistant già disponibile, collegare il tuo <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita al PC, aprire Content Manager → Copia contenuti → <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita Sistema a PC → Applicazioni, selezionare il gioco se elencato e copiarlo. Controllare le istruzioni di trasferimento e backup dell'applicazione di <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Questa e' una copia di recupero. Un backup Content Manager non è un'importazione di launcher supportata. · [trasferimento di applicazione](https://manuals.playstation.net/document/en/psvita/cm/app_pc.html) · [istruzioni di backup](https://manuals.playstation.net/document/en/psvita/cm/backup_pc.html)
- **Cartella di scarico.** Se il tuo <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita già fornisce l'accesso autorizzato ai file di gioco leggibili, individuare la cartella del titolo sotto `gro0:app` per una scheda o `ux0:app` per un gioco installato. Copia la cartella completa in una nuova directory sulla PC, conservando i nomi dei file e la gerarchia. Copiare la cartella corrispondente da `ux0:patch` separatamente se l'aggiornamento è installato. Controllare il trasferimento completato prima di scollegare. Per il layout della directory <picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K si veda il Quickstart Vita. I suoi formati di installazione differiscono da questo launcher. · [Vita3K avviamento rapido](https://vita3k.org/quickstart)
- **Pacchetto esistente.** Se hai già un PKG compatibile da una fonte autorizzata, sceglilo direttamente. Il launcher non acquisisce il gioco, gli aggiornamenti o le licenze mancanti. I backup crittografati, le copie incomplete e gli eseguibili modificati possono fallire la verifica. Rinominarli o metterli in uno ZIP non li renderanno compatibili.

Esempio per l'edizione <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US. Seleziona ogni cartella che contiene direttamente `sce_sys`. Tieni i tuoi originali fuori dalla libreria.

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

Crea un profilo locale. Aprire la configurazione del gioco e scegliere Cartella o pacchetto. Se la base e l'aggiornamento sono separati, è possibile selezionare uno prima. In un archivio combinato, tenere le due directory separate. Cambiare il ID del titolo cancella la selezione precedente. Il launcher legge i metadati locali e controlla il ID del titolo e la versione prima di accettare una selezione. Utilizzare 1.00 per il gioco di base e 1.02 per il suo aggiornamento opzionale. Passare questo controllo non garantisce che l'eseguibile o ogni risorsa corrisponda.

ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z e <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR hanno bisogno di [<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip](https://www.7-zip.org/) nella sua installazione standard <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Includere alla maggior parte un gioco di base e un aggiornamento corrispondente. Una versione non supportata o un secondo gioco nello stesso archivio causa il launcher per rifiutare l'intera selezione. L'importatore rifiuta percorsi duplicati e voci crittografate. Estrarre gli archivi nidificati separatamente. Uno standalone PKG non ha bisogno di un wrapper di archivio.

**Se un archivio <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR non riesce ad aprire**, testare il proprio archivio in <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip e controllare il ID del titolo e la versione di ogni articolo. Il launcher riconosce ora le normali voci <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 con i campi di collegamento vuoti. Se l'archivio supera il test, ma il launcher lo rifiuta ancora, [segnalare il problema di configurazione](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml). Includere la versione <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip e la dimensione non imballata. Mantenere i nomi dei file, i percorsi e i dati di gioco privati.

### Verifica dello spazio necessario per l’archivio

📦 **Prima di importare** · In <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip, aprire l'archivio al suo livello superiore e selezionare tutte le voci. Utilizzare il formato totale non imballato in byte. La colonna Packed Size mostra i dati compressi e può sottovalutare lo spazio necessario.

| Cosa controllare | Limite o requisito |
| --- | --- |
| Contenuto dell'archivio | Fino a 50 000 voci e 8 GiB dopo la decompressione (8 589 934 592 byte). Avere più spazio su disco non aumenta nessuno dei due limiti. |
| Azionamento temporaneo | Dimensioni non imballate più 256 MiB. Un archivio 3 GiB dopo l'estrazione ha bisogno di 3,328 MiB di spazio temporaneo. |
| Libreria azionamento | Lasciare spazio aggiuntivo per il gioco installato e gli aggiornamenti. Se entrambe le posizioni condividono un'unità, il budget per entrambi in una sola volta. Vedere dimensioni misurate. · [Vedi le dimensioni misurate](Performance.md#archiviazione-locale) |

[Calcolare lo spazio temporaneo su <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](Setup.md#crea-ununica-lista-di-controllo) · Scegliere Archivio e inserire solo il conteggio byte non imballato. Per l'esempio sopra, immettere `3221225472`. Il calcolo non può ispezionare l'archivio o controllare l'unità.

## 4 Configura il software di sistema

Utilizzare un PUP ufficiale non modificato da <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified attualmente accetta solo 3.74. L'obiettivo è 3.74 o più tardi. Abbiamo intenzione di aggiungere il supporto per le versioni più recenti come li verifichiamo.

| File | Risultato |
| --- | --- |
| originale <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony 3.74 PUP | Accettato quando l'intestazione, la dimensione e la corrispondenza <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. Il launcher controlla nuovamente il file locale prima dell'installazione. |
| Un successivo rilascio <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony | Attendere una versione launcher che lo supporta esplicitamente. Un numero di versione superiore da solo non può confermare la compatibilità. |
| Più vecchio, modificato, incompleto o sconosciuto PUP | Rejected. Ottenere il file originale direttamente da <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Rinominare un file non può cambiare il suo contenuto. |

Aprire la riga del software di sistema nella configurazione del gioco. Scegliere Scarica per richiedere l'aggiornamento dalla [pagina di supporto <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation](https://www.playstation.com/en-us/support/hardware/psvita/system-software/) o selezionare una PUP locale. Il controllo locale funziona offline. Un download del firmware non installa una patch di gioco.

**Se il software di sistema sembra ancora mancare**, lasciare la cartella esistente in posizione. Il launcher controlla il record di versione installato e due moduli richiesti contro lo stesso elenco di file che utilizza il runtime. Un nome di cartella da solo non può stabilire che l'installazione è completa. Selezionare l'originale PUP di nuovo o utilizzare Download, quindi controllare l'indicatore del software di sistema.

Per la 3.74 PUP ufficiale la dimensione prevista è 133,834,240 byte. Entrambi i percorsi controllano <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. Per ispezionare il proprio file in <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell, eseguire il seguente dalla directory che lo contiene e sostituire il suo nome reale.

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath .\PSVUPDAT.PUP
```

<picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 · `6EF6DC8DA6DB026F28647713E473486D770087A605C52A8D751BFCA7478386CF`

## 5 Verifica e gioca

[🔒 Il pulsante Gioca è bloccato](../SUPPORT.md#perché-il-pulsante-gioca-è-bloccato) · [🪟 Finestra vuota o schermo nero](../SUPPORT.md#problemi-di-avvio-e-schermate-nere)

1. Selezionare la lingua di gioco. Utilizzare Check e applicare per salvare le modifiche in sospeso o Check per verificare la configurazione corrente. È possibile passare tra le edizioni installate senza importarle di nuovo.
2. Controlla gli indicatori del gioco e del software di sistema. Se hai selezionato un aggiornamento, conferma l’edizione e la versione.
3. Torna al menu principale. Se Shader Compilation è in attesa sotto Giocare, selezionarlo e aspettare che finisca. Cambiare le edizioni o aggiornare il driver grafico può richiedere una nuova cache di shader.
4. Controllare il profilo attivo, quindi selezionare Riproduci. Se il pulsante rimane bloccato, seguire il passo in sospeso direttamente sotto di esso.

**Mantenere un'edizione selezionata.** Se l'unica edizione installata differisce dalla vostra scelta salvata, il launcher può mostrarlo temporaneamente. Per tenerlo, selezionare la lingua anche se è già evidenziata, quindi scegliere Controllare e applicare. L'annullamento lascia invariata l'edizione salvata. Se hai diverse edizioni e nessuna è selezionata, scegli il ID del titolo prima.

Mantenere il vostro gioco, PUP, salva e le esportazioni di profili privati. Un controllo di hash di successo stabilisce l'identità di file solo. Prima di condividere uno screenshot o segnalare, rimuovere i percorsi personali e le notifiche.

---

[Primi passi](../README.md#primi-passi) · [Primo avvio](#primo-avvio) · [Configurare i controlli](PLAYER.md#comandi)

[Configurazione del gioco e primo avvio](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml)

### Avviare una seconda sessione

Selezionare il profilo per nome e avatar. Controllare l'edizione in Impostazione gioco e utilizzare Play. Riutilizzare i file preparati per altri profili su questo PC. Dopo un aggiornamento del driver o una modifica su scala di rendering, verificare se la preparazione del paralume è richiesta di nuovo.

**Se Play non è disponibile**, leggere il passaggio in sospeso direttamente sotto di esso. Utilizzare la [configurazione del gioco → Database](Profiles.md#trovare-i-file-nel-database) per individuare il pacchetto sorgente o la directory preparata. In Informazioni, cerca profili, shader o HUD per trovare aiuto senza aprire un browser.

## Aggiornamenti

**Quale versione stai guardando?** La barra del titolo e il menu del profilo mostrano la versione <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified installata. La configurazione del gioco mostra la versione del gioco e controlla il software di sistema <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita separatamente. Ad esempio, vedere 3.74 accanto a 1.00 è normale se si gioca senza la patch opzionale.

| Che cosa è cambiato | Cosa controllare |
| --- | --- |
| Versione <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified | Nel menu del profilo, selezionare il numero di versione per leggere le note di versione installate, se disponibili. Controllare gli aggiornamenti non ha fonte di aggiornamento in questa versione. [Esporta ogni profilo del giocatore](Profiles.md#sul-pc-di-origine) prima di cambiare le versioni. Il repository ZIP non può aggiornare il launcher. |
| Gioco di base · 1.00 | Controlla il tuo ID del titolo. Se avete solo l'aggiornamento, importare il gioco originale prima. Il pacchetto 1.00 non richiede una patch. La [copertura di gioco](Editions.md#come-leggere-i-risultati) è tracciata separatamente. · [Verifica l’ID del titolo](Setup.md#scegli-la-tua-copia) |
| patch di gioco ufficiale · 1.02 | Tenere la base 1.00. Abbina il ID del titolo su entrambe le copie e importa l'aggiornamento. Il download del software di sistema non può fornire questa patch. · [importare l'aggiornamento](#3-importa-il-gioco) |
| Software di sistema <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita · 3.74 solo in questa versione | Utilizzare la [configurazione del gioco → Software di sistema](#4-configura-il-software-di-sistema). Scegliere Scaricare o utilizzare un PUP dal [supporto <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation](https://www.playstation.com/en-us/support/hardware/psvita/system-software/). Questo non aggiorna il gioco. |
| Driver grafico | Controllare la disponibilità di shader sotto Play. Se la preparazione è in attesa, lasciare che finisca prima di confrontare le prestazioni. · [comparazione delle prestazioni](Comparison.md#confronta-due-prove) |

<details>
<summary>Prima e dopo aver cambiato una versione</summary>

**Prima di prima** · Terminare la sessione e tornare al programma launcher. Tenere l'esportazione precedente intatta e salvare il nuovo sotto un nome diverso. Gli ZIP del profilo contengono dati personali e non sono crittografati. Tienili privati.

**Dopo** · Confermare il giocatore attivo, il ID del titolo e la versione di gioco. Utilizzare la [lista di controllo del profilo](Profiles.md#verificare-il-trasferimento) per confrontare un checkpoint familiare, un preset HUD e il conteggio trofeo guadagnato. Se il progresso sembra sbagliato, fermarsi prima di scrivere un nuovo salvataggio. · [pausa prima di scrivere un nuovo salvataggio](Profiles.md#progressi-mancanti)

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

**Qualcosa non funziona?** Se la stessa azione ha funzionato su una versione precedente, [segnalare una regressione](Reports.md#prima-funzionava). Se la configurazione non è mai finita, [identificare il primo passo bloccato](../SUPPORT.md#segnalazioni-sulla-configurazione). È possibile segnalare un'osservazione senza reinstallare una versione precedente.

## Guida di riferimento del launcher

<details open><summary><strong>🎮 Configurazione PC, profili e menu principale</strong></summary>

#### Configurazione del PC con Windows 11 o Windows 10

<p><strong>Sistema consigliato.</strong> Usa un’installazione ufficiale di <a href="https://www.microsoft.com/windows/windows-11"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11</a> x64 con licenza, attivata e aggiornata. Per un PC personale vanno bene le edizioni Home e Pro. Il launcher non richiede un abbonamento a <a href="https://www.microsoft.com/microsoft-365"><picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft 365</a>, non chiede il codice Product Key di <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows e non gestisce l’attivazione.</p>

<p>Compatibilità con <a href="https://support.microsoft.com/en-us/windows/deployment/updates-lifecycle/windows-10-support-has-ended-on-october-14-2025"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10</a>. Il supporto standard per Windows 10 Home e Pro è terminato il 14 ottobre 2025. Le versioni LTSC e gli aggiornamenti di sicurezza estesi seguono calendari distinti. La compatibilità dipende dalla build del sistema operativo, dai driver e dai componenti di sistema. Non tutte le versioni di Windows 10 sono state provate.</p>

<p><strong>Interfaccia e gioco.</strong> Il pacchetto <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 include.<picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NET. I menu richiedono <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft Edge WebView2 Runtime</a>. Se la finestra è vuota, controllare il runtime e ripararlo utilizzando l'installatore di Microsoft se necessario. Il rendering del gioco ha bisogno di un driver <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. Ottenere aggiornamenti driver dalla grafica o produttore PC.</p>

#### Primo avvio e personalizzazione

<p>Al primo utilizzo o quando aggiungi un profilo, usa l’icona della matita per scegliere tra 27 avatar. Scegli la lingua del menu. Usa 10–24 caratteri senza spazi. Sono ammessi solo lettere dell’alfabeto inglese, cifre e i simboli <code>! ? . _ -</code>. Includi almeno una maiuscola, una cifra e uno di questi simboli.</p>

<p>Nove segmenti indicano l’avanzamento. Dopo aver scelto il nome, configura lo schermo, la grafica, l’audio, i comandi e l’HUD. Poi controlla i file di gioco, i trucchi facoltativi e le informazioni.</p>

<p>Le modifiche si salvano automaticamente. Usa «Indietro» e «Avanti» per passare da una fase all’altra. Una volta salvato il nome, la configurazione riprende alla riapertura del launcher. «Crea profilo» apre il menu principale.</p>

<p>Il primo profilo è obbligatorio. Per scartare un profilo aggiuntivo che stai ancora configurando, seleziona «Annulla» sotto la barra di avanzamento. Attendi due secondi e seleziona «Interrompi». Verifica quale profilo è attivo.</p>

#### Menu principale e procedura di avvio

<p><strong>Primi passi.</strong> Seleziona un profilo nel menu principale. Se «Gioca» non è disponibile, controlla le voci sotto il pulsante. Verifica prima il gioco e il software di sistema, poi prepara gli shader. Prima di iniziare una missione puoi configurare schermo, grafica, comandi, HUD e audio.</p>

<p><strong>Salvataggio delle modifiche.</strong> Le impostazioni standard si applicano appena le modifichi. Scegli «Salva» per conservarle. Se compare una richiesta all’uscita, scegli «Salva» o «Annulla». Le preimpostazioni con nome si creano separatamente.</p>

<p><a href="PLAYER.md#musica-del-menu">Musica da menu</a>. Nella schermata iniziale, selezionare il record per mettere in pausa o riprendere la riproduzione. Se la traccia non riesce a caricare, selezionare nuovamente il record per riprovare. Trascina attraverso la forma d'onda con il mouse o il dito per cercare. Con il tasto di registrazione focalizzato, premere <kbd>Tab</kbd> per raggiungere la linea temporale. Premere il tasto freccia destra o sinistra per spostare un secondo alla volta. Su un controller, focalizzare la timeline, premere Confirm, quindi premere a sinistra o a destra sul D-pad. Premere Conferma o Indietro per terminare.</p>

<p><strong>Link e disponibilità.</strong> Nella parte inferiore della schermata iniziale, il codice QR sinistro apre <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>. La scheda di supporto collega a <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a>. Nella parte superiore dell'Informazione, i tre codici QR aprono il profilo GitHub di <a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>, <a href="https://github.com/VasyanVC/Reclassified">Reclassified</a> e <a href="https://boosty.to/vasyanvc">Boosty</a>. Per aprire il repository Reclassified privato, accedi a <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub con un account che ha accesso. Il repository ZIP contiene documentazione e risorse di supporto. Non include una versione giocabile. Le modifiche e Native Sync non sono ancora disponibili. Native Sync è l'etichetta del menu corrente. La <a href="ROADMAP.md#ordine-di-sviluppo-per-piattaforma">roadmap</a> elenca l'integrazione Vita Sync come lavoro pianificato.</p>
</details>

<details open><summary><strong>📦 Pacchetti, archivi e file temporanei</strong></summary>

#### La tua copia del gioco e il software di sistema

<p><strong>File di origine.</strong> In «Configura gioco» scegli una cartella o un pacchetto della tua copia. Se la legge e la licenza lo consentono, puoi creare un’immagine locale della tua copia (dump). Verifica la corrispondenza della regione e della versione dell’aggiornamento. I pacchetti di edizioni diverse possono essere incompatibili.</p>

<p><strong>Software di sistema.</strong> Devi procurarti il software di sistema separatamente. Rispetta le condizioni del fornitore quando lo scarichi e lo utilizzi. Per le istruzioni di installazione del file PUP consulta la sezione sul software di sistema.</p>

<p><strong>Verifica.</strong> Seleziona "Check" per aggiornare lo stato dei file installati. Lo stato "Ready" indica che i controlli di compatibilità tecnica sono stati superati. Questi controlli non attestano la provenienza dei file né conferiscono diritti. Il database indica dove si trovano i dati di origine e quelli preparati.</p>

<p><strong>Salvataggi.</strong> Crea un profilo o importa il tuo archivio. Fai una copia di sicurezza dei progressi prima di importarli o azzerarli. Conserva il gioco originale, gli aggiornamenti e i file personali separatamente dalla libreria di lavoro.</p>

#### Preparazione del gioco e verifica delle versioni

<p><strong>Primi passi.</strong> Scegliere la cartella di gioco o il pacchetto e il software di sistema in entrambi gli ordini. La versione 1.00 è abbastanza per il gioco normale. La pratica richiede l'aggiornamento 1.02 corrispondente. Selezionare una lingua e scegliere Controllare e applicare. Durante la configurazione iniziale, Next applica anche queste modifiche.</p>

<p><strong>Edizioni regionali.</strong> PCSE00097 (<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US), PCSB00213 (<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europa), PCSB00232 (<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russia e Polonia) e PCSG00135 ( <picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Giappone) utilizzano cartelle separate. La versione 1.00 richiede un runtime regionale corrispondente. Aggiornamento opzionale 1.02 deve corrispondere alla regione del tuo gioco. Le lingue disponibili variano a seconda dell'edizione. Alcuni miglioramenti e trucchi bersaglio 1.02.</p>

<p><strong>Passaggio a un’altra edizione.</strong> Nella configurazione del gioco, selezionare un'edizione installata e una lingua disponibile. È possibile passare senza importare gli stessi file di nuovo. Scegli Verifica e applica, quindi controlla la disponibilità dell'ombrellone. Il tuo profilo attivo ricorda la scelta. Utilizzare profili separati per mantenere il progresso a parte.</p>

<p><strong>Cartelle e pacchetti.</strong> Selezionare la directory di gioco per i dati estratti. Il raccoglitore di pacchetti elenca PKG, ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z e <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Un'estensione consente di selezionare un file, ma il contenuto ha ancora bisogno del layout previsto. Un aggiornamento non può sostituire il gioco base. È possibile selezionare i file in qualsiasi ordine. Se un PUP è incluso, il launcher lo installa prima, seguito dal gioco di base e poi l'aggiornamento corrispondente.</p>

<p>Se la verifica non riesce. Controlla che la cartella sia accessibile, che ci sia spazio libero sull’unità e che la versione del pacchetto corrisponda. Esegui un backup dei progressi prima di ripetere l’importazione. Evita di mescolare i tuoi file con quelli dell’installazione di un’altra persona. Prima di importare un’altra edizione, verifica le lingue disponibili per ciascun ID del titolo. · <a href="Editions.md#cerca-una-lingua-del-gioco">Controllare le lingue per ogni ID del titolo</a></p>

#### Importazione di ZIP, 7z, RAR e PKG

<p><strong>Dal launcher.</strong> In Impostazione gioco, scegliere l'opzione pacchetto. Per ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z e <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR questa versione chiama l'installazione <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows di <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> a <code>C:\Program Files\7-Zip\7z.exe</code>. Una PKG standalone può essere selezionata direttamente senza prima metterlo in una ZIP.</p>

<p><strong>Cosa puoi importare insieme.</strong> Usa una sola edizione per archivio. Puoi includere il gioco base con un aggiornamento, solo il gioco base o solo l’aggiornamento. Il sistema di importazione cerca file PKG e cartelle contenenti sce_sys/param.sfo. Se il gioco si trova in uno ZIP interno, estrai prima quello ZIP separatamente.</p>

<p><strong>Estrazione manuale.</strong> Apri il tuo archivio in <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip, scegli «Estrai» e seleziona una cartella vuota separata. Mantieni la struttura delle cartelle. Se ottieni un file PKG, selezionalo nel launcher. Se il gioco è già estratto, scegli la cartella che contiene direttamente sce_sys. Evita di unire cartelle di edizioni diverse.</p>

#### Limiti di importazione e file temporanei

<p><strong>Prima dell'estrazione.</strong> Il sistema di importazione controlla l’elenco delle voci dell’archivio. Rifiuta le voci cifrate, i collegamenti, i percorsi duplicati e quelli che puntano all’esterno della cartella di estrazione. Accetta al massimo 50.000 voci e un totale di 8 GiB di dati non compressi.</p>

<p><strong>Spazio libero.</strong> Sull’unità dei file temporanei serve spazio per i dati decompressi più almeno 256 MiB. Anche la libreria di lavoro occupa spazio nell’unità di destinazione. Controlla l’unità dei file temporanei di <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows anche se la libreria si trova su un altro disco.</p>

<p><strong>Dopo l'estrazione.</strong> L’estrazione ha un limite di cinque minuti. Al termine vengono verificati i percorsi dei file estratti, i tipi di pacchetto e le edizioni. La normale procedura di pulizia rimuove la cartella temporanea di preparazione. Questi controlli non garantiscono l’autenticità dei contenuti. Usa archivi di provenienza affidabile.</p>
</details>

<details open><summary><strong>💾 Software di sistema, lingue e storage</strong></summary>

#### Download e installazione del software di sistema

<p><strong>Due metodi di installazione.</strong> Seleziona un.pup locale o scegli Download. Entrambi i percorsi attualmente verificano la dimensione ufficiale del file <a href="https://www.playstation.com/en-ca/legal/ps-vita-system-software-license-agreement/"><picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita</a> 3.74 e <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a> contro i valori conosciuti. Gli errori sono respinti.</p>

<p><strong>Come funziona il pulsante «Scarica».</strong> Il launcher richiede la pagina del fornitore e individua l'aggiornamento del sistema. La disponibilità dipende dal venditore. Indirizzi, disponibilità regionale e termini possono cambiare. Se il download fallisce, è possibile selezionare un file compatibile che hai legalmente ottenuto prima. Il link PSVUPDAT.PUP apre la pagina di <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony dedicata al software di sistema. Se il programma del launcher segnala ancora i file mancanti, lasciare la cartella in posizione. <a href="#4-configura-il-software-di-sistema">Reinstallare il software di sistema</a> utilizzando Download o l'originale 3.74 PUP. Il launcher controlla il record di versione e due moduli richiesti.</p>

<p><strong>Aggiornamenti separati.</strong> Il software di sistema e gli aggiornamenti del gioco hanno funzioni diverse. Installare l’uno non aggiorna l’altro. Il download del software di sistema non include livelli, salvataggi o l’aggiornamento del gioco.</p>

#### Lingua del launcher, lingua del gioco e regione

<p><strong>Lingua del launcher.</strong> L'applicazione di una lingua di gioco imposta anche il launcher e le lingue di sovrapposizione. È quindi possibile modificare la lingua dell'interfaccia nel menu del profilo. Questa scelta è salvata per il profilo attivo. Colpisce le etichette, i messaggi, il prompt skip e le notifiche locali del trofeo. Lascia in gioco testo, dialogo e video invariati.</p>

<p><strong>Lingua del gioco.</strong> Il launcher controlla la selezione contro le lingue rilevate nell'installazione. Se manca una lingua, controlla la tua edizione e i file. Il selettore non scarica traduzioni o fornisce registrazioni vocali mancanti.</p>

<p><strong>Regione e trasferimenti.</strong> Le edizioni si distinguono per regione. Fai una copia di sicurezza prima di trasferire i salvataggi da un’edizione all’altra. Se due versioni hanno una lingua in comune, non è detto che una accetti i progressi o l’aggiornamento dell’altra.</p>

#### Archiviazione, file di lavoro e backup

<p><strong>Percorsi dei file.</strong> Configurazione di gioco aperta → Database. Scegli un'edizione installata per individuare il pacchetto sorgente, i file estratti, i media, i beni, il software di sistema, il profilo, il launcher e la diagnostica. Mostra seleziona un file. Aprire entra in una cartella. Le voci dipendono dai dati disponibili.</p>

<p><strong>Scrittura su disco.</strong> L’importazione, l’estrazione, la preparazione, le modifiche alle impostazioni e le sessioni di gioco creano o aggiornano file locali. Conserva copie separate dell’immagine originale e dell’aggiornamento di sistema. Non considerare la libreria di lavoro un archivio immutabile.</p>

<p><strong>Prima di spostare i file.</strong> Esci dal gioco e attendi la fine delle operazioni sui file. Esporta separatamente i profili che ti servono. Dopo lo spostamento, prima di eliminare le vecchie copie, verifica che la libreria venga riconosciuta, i profili si carichino e i progressi siano intatti.</p>
</details>

---

<sub>[↑ Torna al primo avvio](README.md#primo-avvio) · [Tutte le guide](README.md) · [Ricevere assistenza](../SUPPORT.md#soluzioni-per-sintomo)</sub>
