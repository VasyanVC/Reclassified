# Cronologia dei test

[<kbd><img src="../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../CHANGELOG.md) [<kbd><img src="../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../ru/CHANGELOG.md) [<kbd><img src="../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../de/CHANGELOG.md) [<kbd><img src="../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../fr/CHANGELOG.md) [<kbd><img src="../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../es/CHANGELOG.md) **[<kbd><img src="../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](CHANGELOG.md)** [<kbd><img src="../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../pl/CHANGELOG.md) [<kbd><img src="../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../ja/CHANGELOG.md)

<sub>[<picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](README.md#primi-passi) › [Tutte le guide](docs/README.md) › [📊 Test](docs/README.md#test)</sub>

[Compatibilità attuale](README.md#compatibilità) · [Prima di cambiare versione](docs/Installation.md#aggiornamenti) · [Che cosa significa ogni controllo](docs/Editions.md#come-leggere-i-risultati)

[Regressioni aperte](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [Aggiungi un aggiornamento a una segnalazione](docs/Reports.md#copia-un-commento-di-aggiornamento) · [Come verificare le recenti modifiche](docs/Feedback.md#miglioramenti-recenti-da-verificare) · [Cosa resta da testare](docs/Feedback.md#limiti-noti-e-test-mancanti)

## Risultati dei test

29 dicembre 2026 · Launcher per <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows · Versione interna 0.0.1

| Area geografica | Verificato localmente | Rimangono i controlli |
| --- | --- | --- |
| [Avvio del gioco](docs/Editions.md#verifiche-di-avvio) | Tutti i 30 lanciati in quattro edizioni raggiunsero il frame 489 e tornarono al launcher. Ogni esecuzione ha usato i file di dati corrispondenti per 1.00 o 1.02. | Missioni riproducibili e playthrough completi per ogni versione |
| [Selezione archivio](docs/Installation.md#3-importa-il-gioco) | Gli stessi 40 esempi di metadati hanno dato risultati costanti nelle cartelle, ZIP, <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z e <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Le 44 selezioni di archivio <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows includevano percorsi cirillici e giapponesi. | Altri metodi di compressione e strumenti di archivio |
| [Aggiornamenti del gioco](docs/Installation.md#3-importa-il-gioco) | Installato il gioco base giapponese da ZIP, <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z e <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 monovolume. Applicare l'aggiornamento 1.02 corrispondente nello stesso formato. Verificato l'installazione dopo ogni riavvio. | Installazione da altre edizioni e standalone PKG file |
| [Primo avvio dopo un aggiornamento](docs/Editions.md#verifiche-di-avvio) | In un test ZIP separato, il launcher installato ha preparato shader, ha eseguito 1.02 dai file aggiornati e ha registrato una sessione in cambio. | Una missione completa dopo l'aggiornamento |
| [Profili](docs/Profiles.md#riprendi-la-configurazione-del-profilo) | Un interruttore del profilo ha bloccato il ripristino della stala, la cancellazione e le modifiche dell'edizione. | Test di migrazione più ampio con profili più vecchi |
| [Preimpostazioni di colore](docs/PLAYER.md#preimpostazioni-di-colore) | Controllato Annulla, Ripristino, Ripristino e riutilizzo di slot dopo il riavvio. Simulato risposte mancate e modifiche contrastanti. | Altri profili importati dalle versioni precedenti |
| [Interfaccia](docs/PLAYER.md) | Dodici schermi in otto lingue e cinque dimensioni delle finestre. Tutti i 120 QR controlli in Informazioni corrispondono alle loro destinazioni. | Ulteriori display, controller fisici e recensione della lingua |
| [Ricerca nella guida](docs/PLAYER.md#cercare-nella-guida-del-launcher) | Ho cercato tutte le 113 voci in otto lingue a due dimensioni della finestra. Controllato l'intestazione visibile, le scorciatoie da tastiera e gli argomenti aperti dopo aver cancellato la ricerca. | Altri metodi di input e lettori di schermo |
| [Bacheca dei sostenitori](docs/Projects.md#bacheca-dei-sostenitori) | Controllato l'elenco pubblico e testato di ricerca, scorrimento e ricollegamento con voci simulate. | Cambiamenti dal vivo futuri all'elenco dei supporter |
| [Verifica della versione](docs/Installation.md#aggiornamenti) | Dopo una risposta perduta simulata, la prossima richiesta è stata completata e il launcher ha riferito lo stato della versione locale. Abbiamo simulato le risposte remote. Questa versione non ha sorgente di aggiornamento. | Controllo dell'aggiornamento end-to-end contro una versione reale |
| [Risorse](docs/Performance.md#uso-delle-risorse-del-launcher) | Rispetto a CPU e la memoria privata sullo stesso PC e ha ripetuto il test di minimizzazione e ripristino. | Un 8 GB PC e sessioni più lunghe |

I 30 controlli di avvio utilizzati file locali preparati e profili di prova separati. I controlli di importazione hanno usato una copia separata dell'edizione giapponese e componenti di sistema verificati in precedenza. ZIP e <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 hanno memorizzato i file senza compressione. Gli archivi <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z usavano la compressione. Il repository contiene solo la documentazione e le risorse di progetto.

- **Controlli firmware** · Il launcher ricontrolla un file selezionato prima dell'installazione. La verifica del software di sistema richiede un <picture><img src="../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony PUP ufficiale non modificato. L'obiettivo è 3.74 o più tardi. Questa versione accetta solo 3.74. · [Verifica software del sistema](docs/Installation.md#4-configura-il-software-di-sistema)
- <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Radeon performance** · I ripetitori Plugged-in hanno mostrato risultati misti. Una missione separata 7 test ha mediato 15.53 FPS attraverso le due finali. Né sostenuto 60 FPS. · [Nuovi test con alimentazione da rete](docs/Performance.md#nuovi-test-con-alimentazione-da-rete) · [test separato della missione 7](docs/Performance.md#ripetibilità-dei-risultati-della-missione-7)

Versione di sviluppo privato · <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 · Test snapshot del 15 dicembre 2026

| Area geografica | Osservato nella versione di prova | Cosa rimane aperto |
| --- | --- | --- |
| Campagna | L'operazione 1 ha eseguito su PCSB00232 con l'aggiornamento 1.02. Un test separato <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon ha campionato dieci ingressi di missione. · [Test Radeon](docs/Performance.md#test-della-campagna-su-radeon) | Completamento della campagna completa |
| Edizioni | Verificato i file di pacchetto utilizzati da tutte le combinazioni di otto edizioni e versioni | Promuovere integralmente le regioni |
| Input | Tastiera e mouse in una missione, rilevamento <picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense | Vibrazione fisica, ingresso di movimento e gioco completo del controller |
| Impostazioni | Volume, campo di vista e modalità di visualizzazione persistito tra il gioco e il launcher dopo il riavvio | Copertura su più schermi e PC |
| Overlay | Confermato che un cambiamento di vincolo in-game è apparso nel programma launcher | Altri controller fisici e layout personalizzati |
| Prestazioni | Passato tra cinque viste del monitor e Off | Prestazioni su diversi PC |
| Trofei locali | Guadagnato un trofeo di bronzo e confermato dopo il riavvio | Ogni condizione di trofeo |
| Audio | Controlli muti indipendenti per voci, effetti e musica da menu | Ascoltare la qualità durante il gioco |

[Confronta le misurazioni](docs/Comparison.md) · [Come interpretare le verifiche del pacchetto](docs/Editions.md#come-leggere-la-tabella)

## 2026-12-29

- La [configurazione del gioco](docs/Installation.md) ora distingue un gioco mancante, software di sistema mancante, preparazione del shader e un gioco pronto per iniziare. Un'installazione firmware incompleta non conta più come pronto.
- La selezione dei file ora controlla ogni gioco di base e aggiorna in un archivio prima di accettare la selezione. Indietro e Prossimo soggiorno disponibile dopo un passo interrotto nella procedura guidata di configurazione. · [Selezione file](docs/Installation.md#3-importa-il-gioco)
- Il recupero del profilo e dell'archivio mantiene la configurazione incompiuta separata dai profili completati. Rifiutare il giocatore attivo invalida una conferma precedente per un altro giocatore. Le esportazioni esistenti sono protette da sostituzione accidentale. · [Recupero di profili e archivi](docs/Profiles.md)
- La [schermata iniziale](docs/Projects.md#bacheca-dei-sostenitori) mantiene la scheda di supporto e l'avviso multigiocatore visibile quando il menu dell'account si apre. Un aggiornamento fallito ha il suo messaggio, separato da una lista vuota.
- La [musica del menu](docs/PLAYER.md#musica-del-menu) aggiorna l'indicatore di progresso meno spesso mentre si disattiva. Se il caricamento fallisce dopo un periodo di silenzio, riprova ora conserva il vostro posto in pista. Quando si cerca per contatto, solo il primo dito controlla l'anteprima. Cancellare un trascinamento mantiene la posizione originale.
- [Impostazioni](docs/PLAYER.md#salva-annulla-e-ripristina) attendere per un salvataggio o cancellazione in sospeso prima di poter effettuare ulteriori modifiche. Cambiare le lingue mentre si torna al menu ora salva la scelta.
- [Display](docs/PLAYER.md#preimpostazioni-di-colore) ora consente di annullare un rinominare senza perdere una precedente regolazione del colore. Cancellazione su uscita libera slot utilizzati solo da preset non salvati.
- I [nomi personalizzati](docs/Profiles.md#riprendi-la-configurazione-del-profilo) rimangono come li hai inseriti quando si modificano le lingue, anche se un nome soprannome o un nome preimpostato corrisponde a un comando del menu.
- I layout HUD ora controllano la preimpostazione salvata se il launcher perde la conferma di salvataggio. Il test di vibrazione blocca anche i clic duplicati mentre aspetta una risposta. · [Layout dell’HUD](docs/PLAYER.md#editor-hud)
- Le [informazioni](docs/Projects.md#sviluppatore) includono il profilo dello sviluppatore, gli strumenti AI e i loro ruoli, le opzioni di supporto e le limitazioni attuali delle funzionalità in tutte le otto lingue del launcher. I [risultati di ricerca](docs/PLAYER.md#cercare-nella-guida-del-launcher) ora mantengono la voce selezionata visibile quando una lunga licenza carica. Le note di versione conservano la loro formulazione originale. · [Strumenti AI e loro ruoli](docs/AI.md#strumenti-e-responsabilità)
- Questa versione supportava solo il gioco locale. · [attuale piano multigiocatore](docs/ROADMAP.md#multigiocatore)

## 2026-12-15

### Confronti ripetibili

- Test a schermo titolo con due finestre per stato e un controllo separato del decollo del launcher. Vedere la [guida di confronto](docs/Comparison.md) per ripetere i controlli. · [Test della schermata del titolo](docs/Performance.md#impatto-delloverlay-sulle-prestazioni) · [verifica del passaggio dal launcher al gioco](docs/Performance.md#misurazioni-del-launcher)

### Misurazioni del launcher e dell’overlay

- Il launcher carica quattro immagini di aiuto su richiesta. I controlli desktop e compatti inclusi testo di licenza, navigazione e avvio.
- [Prima e dopo le misurazioni](docs/Performance.md#impatto-delloverlay-sulle-prestazioni) coprono CPU e la memoria residente sulla schermata del titolo. Il punto di riferimento della scena ulteriormente su quella pagina ha usato una versione diversa.

### Comandi dell’overlay e del profilo

- Il launcher ha riflettuto un cambiamento del legame di sovrapposizione fatto in gioco.
- I prompt dei tasti e dei controller riflettono la scorciatoia salvata. Il volume master predefinito è ora 100% per nuove impostazioni. Sono conservate le scelte esplicite del volume.
- Il test di lancio compatto ha coperto la cattura e il ripristino della scorciatoia, il display del trofeo e la navigazione. I test di ingresso del software hanno controllato 26 slot e trigger del controller. Non misurano le vibrazioni fisiche o il rilevamento del movimento.
- Tutte e sei le versioni runtime corrispondono alle loro controparti confezionate, che non ampliano la copertura della missione ad altre edizioni.

## 2026-12-14

- **integrità del pacchetto** — sei eseguibili <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows corrispondono alle loro <picture><img src="../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;uscite di versione corrispondenti. Quattro eseguibili dedicati coprono 1.00. Due eseguibili coprono 1.02 per tutte e quattro le edizioni, una per la US e una condivisa dai restanti tre.
- **Operazione 1** — testato PCSB00232 1.02 con un profilo isolato. Tastiera e mouse controllati, la scorciatoia overlay e le modifiche del display.
- **Persistenza del profilo** — campo di vista verificato, il volume e la modalità di visualizzazione attraverso il launcher e il gioco dopo un riavvio.
- Suono — ha catturato l'uscita **audio** <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows durante il dialogo muting, gli effetti e la musica di menu separatamente. La qualità dell'ascolto soggettiva rimane inesplorata.
- **Monitoraggio** — controllato FPS, dettagliato, pacing fotogramma, sistema, compatto e spento. Verificò che l'accenno di scorciatoia sgomberò mentre il monitor rimase visibile.
- **Trofei** — ha confermato che un trofeo di bronzo guadagnato durante il gioco offline è rimasto dopo il riavvio.
- **Pratica** — 14 sessioni scritte hanno prodotto prove per sette di otto effetti testati. L'effetto di protezione alleata non è stato confermato.

Questo registro registra modifiche alle versioni interne. Nessuna versione pubblica è ancora disponibile.
