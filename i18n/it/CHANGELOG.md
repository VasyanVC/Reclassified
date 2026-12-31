# Cronologia dei test

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Seleziona una lingua</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../ru/CHANGELOG.md"><img src="../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../CHANGELOG.md"><img src="../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../de/CHANGELOG.md"><img src="../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../fr/CHANGELOG.md"><img src="../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../es/CHANGELOG.md"><img src="../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="CHANGELOG.md"><img src="../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../pl/CHANGELOG.md"><img src="../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../ja/CHANGELOG.md"><img src="../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="README.md#primi-passi"><picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="docs/README.md">🧭&nbsp;Tutte le guide</a> › <a href="docs/README.md#test">📊 Test</a></sub></p>

**La versione 0.0.2 è in fase di sviluppo. L’ultima versione disponibile per Windows x64 è la 0.0.1.**<br>
🛠️ [Codice sorgente e compilazione](../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

## 0.0.2 · RecompLauncher · File e istruzioni di compilazione

- 📂 Nella versione 0.0.2 scegli Cartella nella configurazione del gioco e seleziona la cartella che contiene una sola edizione. Il launcher legge i file `sce_sys/param.sfo` nelle sottocartelle per identificare il gioco, l’aggiornamento, la regione e le versioni. Per la versione 1.00 basta il gioco base.
- 📦 Gli archivi ZIP, 7z e RAR possono essere annidati fino a due livelli. Ogni importazione è limitata a 16 archivi, 50.000 voci e 8 GiB di dati estratti in totale.
- 🌐 Il multigiocatore non è ancora disponibile. Il lancio è previsto per il 2027.

I test locali con i parametri dell’SDK hanno riguardato la scelta di tutte e quattro le regioni, i dati non validi, la separazione dei profili e l’avvio di PCSB00232 con l’aggiornamento 1.02. L’installazione dal catalogo non è stata verificata.

In [RecompLauncher](https://recomplauncher.com/sdk) apri **Easy Setup** per Reclassified 0.0.2 e scegli la cartella del gioco base. Puoi anche indicare una cartella separata per l’aggiornamento 1.02 della stessa regione e il software di sistema ufficiale 3.74 per PS Vita, come file PUP originale o cartella di sistema verificata.

Attendi la conferma dell’importazione. RecompLauncher importa i file selezionati una sola volta durante la preparazione. Seleziona **Play** per aprire Reclassified. Se hai saltato il software di sistema, aggiungilo in Reclassified. Prepara gli shader e avvia il gioco.

Puoi aprire Reclassified.exe direttamente senza installare RecompLauncher. Se avvii il programma direttamente o scegli **Skip Easy Setup**, importa i file manualmente nella configurazione del gioco. Non devi selezionare la cartella di installazione di RecompLauncher in Reclassified.

Dopo la conferma dell’importazione, il gioco è salvato nella libreria. La copia originale non serve più per giocare. Puoi eliminare i file di origine o l’immagine del gioco che si trovano fuori dalla cartella di installazione. Conserva un backup per la reinstallazione.

Conserva l’intera installazione di Reclassified, inclusi i dati. L’avvio diretto usa `Data`, mentre l’avvio tramite [RecompLauncher](https://recomplauncher.com/sdk) usa `recompdata`. I profili non vengono trasferiti automaticamente tra le due cartelle.

L’inserimento nel catalogo di [RecompLauncher](https://recomplauncher.com/sdk) è ancora da confermare.

📄 [recomplauncher.json](../../src/recomplauncher.json) · [src/NOTICE.txt](../../src/NOTICE.txt)

## 2026-12-31

**Novità · 0.0.1** · [Versioni](https://github.com/VasyanVC/Reclassified/releases)

<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> 0.0.1, la prima versione per <a href="https://www.microsoft.com/windows/"><picture><img src="../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64, è uscita il 31 dicembre 2026. Crea un profilo con impostazioni predefinite per schermo, grafica, audio, comandi e HUD. Controllale una alla volta o passa direttamente alla preparazione del gioco. Prepara i file e gli shader e gioca offline. Il launcher è disponibile in otto lingue e per impostazione predefinita conserva i profili e i salvataggi nella cartella Data.

**Versione 0.0.1** · [Novità su PC](../../docs/guide/it.md#differenze-tra-la-versione-per-pc-e-loriginale-per-ps-vita) · [Quale ZIP scaricare](../../docs/guide/it.md#versioni-pubblicate-codice-sorgente-e-launcher-di-terze-parti) · [Verifica SHA-256](../../docs/guide/it.md#certificati-firme-digitali-e-verifica-dei-file)

🛠️ **Avvio rapido**

- Il launcher rileva la regione e la versione della tua copia e seleziona automaticamente l’eseguibile di <a href="https://www.microsoft.com/windows/"><picture><img src="../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> già compilato per quell’edizione. Non occorre compilare il codice del gioco sul PC.
- Per installare automaticamente il software di sistema <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../docs/marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PS Vita</a> 3.74 dal sito di <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a>, scegli l’opzione di download. Puoi anche selezionare un file PUP originale o una cartella di sistema 3.74 già preparata. Il launcher verifica le dimensioni e l’hash SHA-256 del PUP oppure i tre file richiesti nella cartella. Le altre versioni non sono ancora supportate.
- Per importare insieme il gioco e l’aggiornamento, seleziona la cartella che contiene <code>app0</code> e <code>patch0</code>. Entrambi devono avere lo stesso ID del titolo. Per la versione 1.00 basta <code>app0</code>. Per l’allenamento serve l’aggiornamento 1.02.
- Attendi la fine dell’importazione. Se richiesto, prepara gli shader per la tua scheda grafica, quindi seleziona «Gioca».

<sub>Risultati di una build precedente. I test di avvio di questa build sono registrati separatamente.</sub>

Sul PC di prova con Windows abbiamo verificato l’estrazione, l’integrità dei file, la creazione del profilo, entrambe le procedure di configurazione e l’avvio offline. Resta da provare un PC con 8 GB di RAM e un’installazione pulita.

<details>
<summary><picture><img src="../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Argomenti correlati nel launcher</strong></summary>

Apri le informazioni nel launcher e scegli una sezione oppure usa i link qui sotto per leggere gli stessi argomenti qui.

- 🖥️ **<a href="../../docs/guide/it.md#02-compatibilità-e-prestazioni">02 Compatibilità e prestazioni</a>** — <a href="../../docs/guide/it.md#prestazioni-e-tempo-per-fotogramma">Prestazioni e tempo per fotogramma</a>
- 📦 **<a href="../../docs/guide/it.md#03-configurazione-e-avvio">03 Configurazione e avvio</a>** — <a href="../../docs/guide/it.md#shader-cache-e-preparazione-allavvio">Shader, cache e preparazione all’avvio</a>
- 🎮 **<a href="../../docs/guide/it.md#04-impostazioni-di-gioco-su-pc">04 Impostazioni di gioco su PC</a>** — <a href="../../docs/guide/it.md#monitoraggio-e-interpretazione-delle-metriche">Monitoraggio e interpretazione delle metriche</a>
- 👤 **<a href="../../docs/guide/it.md#06-profilo-e-progressi">06 Profilo e progressi</a>** — <a href="../../docs/guide/it.md#tempo-di-gioco-e-statistiche">Tempo di gioco e statistiche</a>

</details>

[Compatibilità attuale](README.md#compatibilità) · [Prima di cambiare versione](docs/Installation.md#aggiornamenti) · [Che cosa significa ogni controllo](docs/Editions.md#come-leggere-i-risultati)

[Regressioni aperte](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [Aggiungi un aggiornamento a una segnalazione](docs/Reports.md#copia-un-commento-di-aggiornamento) · [Come verificare le modifiche recenti](docs/Feedback.md#miglioramenti-recenti-da-verificare) · [Cosa resta da testare](docs/Feedback.md#limiti-noti-e-test-mancanti)

## Risultati dei test

> **Verificato dallo sviluppatore** · Lo sviluppatore ha completato tutte le missioni e le ha rigiocate senza riscontrare problemi che impedissero di proseguire. La vibrazione ha funzionato sui controller provati dallo sviluppatore. Il gioco ha funzionato su tutte le configurazioni PC provate dallo sviluppatore. Le prove di gioco dello sviluppatore e le misurazioni delle prestazioni sono state eseguite separatamente.

[Vibrazione](docs/ROADMAP.md#5-verificare-la-vibrazione-di-un-controller-fisico) · [Nuove partite complete per edizione](docs/ROADMAP.md#6-completare-il-gioco-per-ogni-regione)

**Risultati alla data del test** · 29 dicembre 2026 · Launcher per <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows · Build interna 0.0.1

| Ambito | Verifiche locali | Verifiche da completare |
| --- | --- | --- |
| [Avvio del gioco](docs/Editions.md#verifiche-di-avvio) | In tutti e 30 gli avvii delle quattro edizioni, il gioco ha raggiunto il fotogramma 489 ed è tornato al launcher. Ogni prova ha usato i file di dati della versione corrispondente, 1.00 o 1.02. | Missioni giocabili e partite complete per ogni versione |
| [Selezione degli archivi](docs/Installation.md#3-importa-il-gioco) | Gli stessi 40 esempi di metadati hanno dato risultati coerenti nelle cartelle e negli archivi ZIP, <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z e <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Le 44 prove di selezione degli archivi in <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows comprendevano percorsi con caratteri cirillici e giapponesi. | Altri metodi di compressione e programmi di archiviazione |
| [Aggiornamenti del gioco](docs/Installation.md#3-importa-il-gioco) | Il gioco base giapponese è stato installato da archivi ZIP, <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z e <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 a volume singolo. Per ciascun formato è stato applicato l’aggiornamento 1.02 corrispondente nello stesso formato. L’installazione è stata verificata dopo ogni riavvio. | Installazione da altre edizioni e da file PKG separati |
| [Primo avvio dopo un aggiornamento](docs/Editions.md#verifiche-di-avvio) | In una prova separata con un archivio ZIP, il launcher installato ha preparato gli shader, avviato la versione 1.02 dai file aggiornati e registrato una sessione al ritorno. | Una missione completa dopo l’aggiornamento |
| [Profili](docs/Profiles.md#riprendi-la-configurazione-del-profilo) | Il cambio di profilo ha impedito di azzerare i progressi, eliminare il profilo o cambiare edizione usando conferme ormai superate. Dopo il riavvio è ripresa la configurazione interrotta. | Prove di migrazione più estese con profili meno recenti |
| [Preimpostazioni colore](docs/PLAYER.md#preimpostazioni-colore) | Sono stati verificati l’annullamento dell’ultima modifica, l’annullamento di tutte le modifiche, il ripristino e il riutilizzo degli slot dopo il riavvio. Sono state simulate risposte perse e modifiche in conflitto. | Importazione di altri profili da build precedenti |
| [Interfaccia](docs/PLAYER.md) | Le prove hanno riguardato dodici schermate, otto lingue e cinque dimensioni della finestra. In tutte le 120 verifiche i codici QR in Informazioni rimandavano alle destinazioni previste. | Altri schermi e controller fisici, revisione linguistica |
| [Ricerca nella guida](docs/PLAYER.md#cercare-nella-guida-del-launcher) | Sono stati cercati tutti i 113 titoli in otto lingue con due dimensioni della finestra. Sono stati controllati il titolo visibile, le scorciatoie da tastiera e gli argomenti rimasti aperti dopo aver cancellato la ricerca. | Altri metodi di input e lettori di schermo |
| [Bacheca dei sostenitori](docs/Projects.md#bacheca-dei-sostenitori) | È stato verificato l’elenco pubblico. Con voci simulate sono stati provati la ricerca, lo scorrimento e la riconnessione. | Prossimi aggiornamenti effettivi dell’elenco dei sostenitori |
| [Verifica della versione](docs/Installation.md#aggiornamenti) | Dopo la perdita simulata di una risposta, la richiesta successiva è andata a buon fine e il launcher ha mostrato lo stato della versione locale. Le risposte del server erano simulate. Questa build non ha una fonte di aggiornamenti. | Verifica dell’intera procedura di aggiornamento con una versione realmente pubblicata |
| [Risorse](docs/Performance.md#uso-delle-risorse-del-launcher) | Sono stati confrontati l’uso della CPU e la memoria privata sullo stesso PC ed è stata ripetuta la prova di riduzione a icona e ripristino della finestra. | Un PC con 8 GB di RAM e sessioni più lunghe |

Le 30 prove di avvio hanno usato file locali già preparati e profili di prova separati. Per le prove di importazione sono stati usati una copia separata dell’edizione giapponese e componenti di sistema già verificati. Gli archivi ZIP e <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 contenevano file non compressi, quelli <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z file compressi.

- **Verifiche del firmware** · Il launcher [ricontrolla il file selezionato](docs/Installation.md#4-configura-il-software-di-sistema) prima dell’installazione. Per verificare il software di sistema serve un file PUP ufficiale di <picture><img src="../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony non modificato. L’obiettivo è supportare la versione 3.74 e successive. Questa build accetta solo la 3.74.
- Prestazioni su <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon · Le [nuove prove con alimentazione da rete](docs/Performance.md#nuovi-test-con-alimentazione-da-rete) hanno dato risultati contrastanti. In un [test separato della missione 7](docs/Performance.md#ripetibilità-dei-risultati-della-missione-7) la media delle due prove finali è stata di 15,53 FPS. Nessuna delle due ha mantenuto i 60 FPS.

**Risultati alla data del test** · Build di sviluppo privata · <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 · Situazione dei test al 15 dicembre 2026

| Ambito | Osservazioni sulla build di prova | Aspetti da verificare |
| --- | --- | --- |
| Campagna | L’operazione 1 è stata eseguita su PCSB00232 con l’aggiornamento 1.02. In una [prova separata su <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon](docs/Performance.md#test-della-campagna-su-radeon) è stato esaminato l’inizio di dieci missioni. | Completamento dell’intera campagna |
| Edizioni | Verificati i file del pacchetto usati dalle otto combinazioni di edizione e versione | Partite complete con le diverse edizioni regionali |
| Input | Tastiera e mouse durante una missione, rilevamento di <picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense | Vibrazione effettiva, comandi di movimento e partita completa con un controller |
| Impostazioni | Dopo il riavvio, il gioco e il launcher hanno mantenuto le stesse impostazioni di volume, campo visivo e modalità dello schermo | Prove su altri schermi e PC |
| Overlay | Una modifica all’assegnazione dei comandi effettuata durante la partita è comparsa nel launcher | Altri controller fisici e layout personalizzati |
| Prestazioni | Verificato il passaggio tra le cinque viste del monitoraggio e l’opzione Disattivato | Prestazioni su diversi PC |
| Trofei locali | Trofeo di bronzo ottenuto e confermato dopo il riavvio | Tutte le condizioni per ottenere i trofei |
| Audio | Verificata la disattivazione separata di voci, effetti e musica del menu | Qualità dell’audio durante l’intero gioco |

[Confronta le misurazioni](docs/Comparison.md) · [Come interpretare le verifiche del pacchetto](docs/Editions.md#come-leggere-la-tabella)

## 2026-12-29

- [Configura gioco](docs/Installation.md) distingue ora tra gioco mancante, software di sistema mancante, preparazione degli shader e gioco pronto per l’avvio. Se l’installazione del firmware è incompleta, il gioco non risulta più pronto.
- [Selezione dei file](docs/Installation.md#3-importa-il-gioco) verifica ogni gioco base e aggiornamento presente nell’archivio prima di accettare la scelta. Indietro e Avanti restano disponibili anche se si interrompe un passaggio della configurazione guidata.
- Il [recupero di profili e archivi](docs/Profiles.md) mantiene separate le configurazioni incomplete dai profili già configurati. Aggiornando il giocatore attivo si annulla la validità di una conferma precedente per un altro giocatore. Le esportazioni esistenti sono protette dalla sovrascrittura accidentale.
- La [schermata iniziale](docs/Projects.md#bacheca-dei-sostenitori) mantiene visibili la bacheca dei sostenitori e l’avviso sul multigiocatore quando apri il menu dell’account. Ora un messaggio specifico distingue gli errori di aggiornamento da un elenco vuoto.
- Quando l’audio è disattivato, la [musica del menu](docs/PLAYER.md#musica-del-menu) aggiorna l’indicatore di avanzamento meno spesso. Se il caricamento fallisce dopo un periodo di silenzio, un nuovo tentativo mantiene la posizione nel brano. Su uno schermo tattile solo il primo dito controlla l’anteprima. Se annulli il trascinamento, conservi la posizione iniziale.
- Le [impostazioni](docs/PLAYER.md#salva-annulla-e-ripristina) attendono il completamento del salvataggio o dell’annullamento in corso prima di consentire altre modifiche. Se cambi lingua mentre torni al menu, la scelta viene ora salvata.
- In [Schermo](docs/PLAYER.md#preimpostazioni-colore) puoi annullare una modifica al nome senza perdere la regolazione del colore effettuata in precedenza. Se annulli le modifiche all’uscita, si liberano gli slot occupati solo da preimpostazioni non salvate.
- I [nomi personalizzati](docs/Profiles.md#riprendi-la-configurazione-del-profilo) restano come li hai inseriti quando cambi lingua, anche se il soprannome o il nome di una preimpostazione coincide con un comando del menu.
- Se il launcher non riceve la conferma di salvataggio di un [layout dell’HUD](docs/PLAYER.md#editor-dellhud), verifica la presenza della preimpostazione salvata. Anche il test della vibrazione ignora i clic ripetuti in attesa di una risposta.
- [Informazioni](docs/Projects.md#sviluppatore) presenta il profilo dello sviluppatore, gli [strumenti di IA e i rispettivi ruoli](docs/AI.md#strumenti-e-responsabilità), le modalità di sostegno e i limiti attuali delle funzioni in tutte e otto le lingue del launcher. Nei [risultati di ricerca](docs/PLAYER.md#cercare-nella-guida-del-launcher), il titolo selezionato resta visibile quando viene caricata una licenza lunga. Le note di versione mantengono il testo originale.
- Questa build supportava solo il gioco in locale. Consulta il [piano attuale per il multigiocatore](docs/ROADMAP.md#multigiocatore).

## 2026-12-15

### Confronti ripetibili

- [Test della schermata del titolo](docs/Performance.md#impatto-delloverlay-sulle-prestazioni) con due finestre di misurazione per ogni stato e una [verifica separata del passaggio dal launcher al gioco](docs/Performance.md#misurazioni-del-launcher). Per ripetere le verifiche, consulta la [guida al confronto](docs/Comparison.md).

### Misurazioni del launcher e dell’overlay

- Il launcher carica quattro immagini della guida solo quando servono. Le prove con il layout desktop e quello compatto hanno riguardato i testi delle licenze, la navigazione e l’avvio.
- Le [misurazioni prima e dopo la modifica](docs/Performance.md#impatto-delloverlay-sulle-prestazioni) riguardano il consumo di CPU e memoria residente nella schermata del titolo. Il benchmark della scena riportato più in alto nella stessa pagina è stato eseguito con una build diversa.

### Comandi dell’overlay e del profilo

- Il launcher ha recepito la modifica della scorciatoia dell’overlay effettuata durante la partita.
- Le indicazioni per tastiera e controller mostrano la scorciatoia salvata. Nelle nuove configurazioni il volume generale predefinito è ora al 100%. I livelli già impostati esplicitamente restano invariati.
- Nel launcher compatto sono stati verificati l’acquisizione e il ripristino della scorciatoia, la visualizzazione dei trofei e la navigazione. Le prove software degli input hanno verificato 26 posizioni per i pulsanti del controller e i grilletti. Non misurano la vibrazione fisica né il rilevamento del movimento.
- Risultati di una build precedente. I test di avvio di questa build sono registrati separatamente. Tutte e sei le build del runtime corrispondevano alle rispettive copie nel pacchetto. Queste verifiche non estendono ad altre edizioni le prove delle missioni.

## 2026-12-14

- Il launcher determina la build necessaria in base all’ID e alla versione del gioco.
- **Operazione 1** — prova di PCSB00232 1.02 con un profilo isolato. Sono stati verificati tastiera e mouse, la scorciatoia dell’overlay e le modifiche alle impostazioni dello schermo.
- **Persistenza del profilo** — dopo il riavvio sono stati verificati il campo visivo, il volume e la modalità dello schermo nel launcher e nel gioco.
- **Audio** — l’uscita audio di <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows è stata registrata disattivando separatamente i dialoghi, gli effetti e la musica del menu. Manca una valutazione soggettiva della qualità d’ascolto.
- **Monitoraggio** — sono state verificate le opzioni FPS, Dettagliato, Cadenza dei fotogrammi, Sistema, Compatto e Disattivato. L’indicazione della scorciatoia è scomparsa mentre il monitoraggio è rimasto visibile.
- **Trofei** — è stata confermata la presenza dopo il riavvio di un trofeo di bronzo ottenuto giocando offline.
- **Allenamento** — in 14 sessioni automatizzate sono stati riscontrati sette degli otto effetti provati. La protezione degli alleati non è stata confermata.

L’archivio del repository contiene il codice sorgente e la documentazione. Scarica il launcher pronto all’uso da [Releases](https://github.com/VasyanVC/Reclassified/releases). · [Versioni](https://github.com/VasyanVC/Reclassified/releases)
