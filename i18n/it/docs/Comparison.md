# Test delle prestazioni e di regressione

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Comparison.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Comparison.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Comparison.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Comparison.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Comparison.md) **[<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](Comparison.md)** [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Comparison.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Comparison.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#primi-passi) › [Tutte le guide](README.md) › [📊 Test](README.md#test)</sub>

[📊 Scegli un test registrato](Performance.md#scegli-un-test) · [🧮 Calcola su <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](#calcola-su-github) · [🐞 Segnala una regressione](#quando-una-versione-presenta-una-regressione)

## Confronta due prove

Nel test della batteria, solo Mission_01 ha risultati per entrambe le versioni. I retisti plugged-in coprono le missioni 1 e 7. Confrontare le prove della stessa missione utilizzando la stessa fonte di energia. Il test di ripetibilità Mission 7 ha una propria linea di base. · [prova della batteria](Performance.md#test-della-campagna-su-radeon) · [retisti plug-in](Performance.md#nuovi-test-con-alimentazione-da-rete) · [Mission 7 test di ripetibilità](Performance.md#ripetibilità-dei-risultati-della-missione-7)

Utilizzare la stessa [edizione e patch](Editions.md), scena, posizione della fotocamera e sequenza di input. Cambiare una variabile. Per un confronto di versione mantenere le stesse impostazioni grafiche. Per un confronto delle impostazioni mantenere la stessa versione.

| Domanda | Correre | Correre B | Registrazione |
| --- | --- | --- | --- |
| L'apertura dell'overlay aggiunge il carico? | Schermo titolo, pannello chiuso | Stesso schermo, Trofei aperto | CPU, GPU e memoria residente per gli stessi processi |
| La navigazione influisce sul launcher? | Home, visibile | Passare le schede a un ritmo costante | Shell e tutti i processi <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 |
| Una missione si e' fatta meno liscia? | Versione precedente | Versione più recente | Tempo medio FPS, 1% basso e p99 |
| Un input ha smesso di rispondere? | Versione di lavoro | Versione sospetta | Impostazioni del profilo, dispositivo, azione assegnata e risultato osservato |

### Ripeti la verifica

1. Riavviare il profilo prima di cambiare le versioni. Utilizzare un profilo usa e getta per i test che potrebbero cambiare i progressi. Tieni i tuoi rinforzi privati.
2. Scrivere la versione, ID del titolo, versione di gioco, driver, risoluzione, scala, frame cap, VSync e la modalità di potenza. Tieni visibile la finestra.
3. Consentire la preparazione dell'ombrellone per finire. Eseguire il percorso una volta per riscaldarsi. Per un problema di prima corsa, registrare quel primo passaggio separatamente.
4. Alternate A, B, A, B con finestre di campionamento uguali. Per il [test di sovrapposizione](Performance.md#impatto-delloverlay-sulle-prestazioni), saltare i primi quattro secondi dopo ogni toggle e campione circa dodici secondi.
5. Tenere ogni risultato. Se la diffusione tra ripetizioni supera il cambiamento apparente, descrivere la variazione. Evitare un reclamo generale di velocità.

## Calcola su GitHub

Se hai accesso in scrittura e Actions è abilitato, apri Actions → Compare two runs → Run workflow. Il flusso di lavoro deve essere presente nel ramo predefinito. Seleziona un ramo attendibile. Il calcolo usa solo i numeri forniti e non avvia mai il gioco.

1. Inserire una o più coppie. Ogni campo prende A, uno spazio, poi B. Utilizzare fino a otto cifre prima del punto decimale e fino a quattro punti decimali. Unità di omissione e migliaia di separatori. FPS e p99 devono essere positivi. CPU e GPU accettano 0–100, e la memoria accetta zero o più MiB. Lasciare le righe non misurate in bianco. Le persone con accesso al repository possono vedere input e log del flusso di lavoro. Inserisci solo le misure che intendi condividere.
2. Per l'esempio del titolo, immettere <code>13.87 13.93</code> sotto GPU e <code>811.7 813.3</code> sotto memoria residente. · [esempio di schermo del titolo](Performance.md#impatto-delloverlay-sulle-prestazioni)
3. Aprire l'esecuzione completata e leggere Riepilogo. L'esempio dà +0.06 pp e +1.6 MiB dalle figure visualizzate. Nessun problema o commento viene pubblicato automaticamente.
4. Con i propri dati, scegliere Progetto di un confronto o Progetto di una regressione nel sommario. <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub apre un modulo modificabile con le misure nel campo dei risultati. Confermare le unità, aggiungere identificatori di versione e conteggi di ripetizione, quindi rivedere il rapporto prima di presentare. Se il campo è vuoto, copiare la tabella dal sommario. Non sottoporre mai l'esempio come nuova osservazione.

Senza l'accesso alla scrittura, utilizzare il [confronto delle prestazioni](https://github.com/VasyanVC/Reclassified/issues/new?template=comparison.yml) o la [regressione dopo un aggiornamento](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) direttamente. · [Scegli un modulo](../SUPPORT.md#scegli-un-modulo-di-segnalazione) · [Calcolo manuale](#interpretare-i-dati).

## Interpretare i dati

Esempio della [missione 1](Performance.md#test-di-illuminazione-della-missione-1). Con la tracciatura off, la media FPS è passata da 14.32 a 15.24 mentre il tempo della cornice p95 è aumentato da 83.70 a 88.15 ms. Più fotogrammi al secondo in media possono ancora significare attese più lunghe per alcuni frame.

Sottratto A da B. A GPU lettura di 13.87% seguito da 13.93% modifiche di +0.06 punti percentuali. Un maggiore tempo di fotogramma p99 significa cornici più lente vicino alla coda. Un più alto 1% basso di solito indica la consegna più liscia. Con un tappo 60 FPS, confrontare entrambe le metriche anche quando la media rimane vicino a 60.

Utilizzare lo stesso denominatore CPU in tutto. Un processo che utilizza un nucleo logico completo legge il 100% in uno strumento per-core e circa 8.33% di una macchina da 12-thread. Inserire percentuali a livello di macchina per i confronti. Lasciare le metriche mancanti in bianco.

## Quando una versione presenta una regressione

Una regressione è un comportamento che ha funzionato prima e non riesce ora. Registra l'ultima versione di lavoro che hai effettivamente testato e la prima versione fallita che hai testato. Se ci sono versioni non testate in mezzo, dire così. Se hai una sola versione, segnala un bug. · [segnalare un bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml)

**Esempio** — Un input lavorato sulla versione A e fermato sulla versione D. Se B e C non sono mai stati testati, segnala A come l'ultima versione di lavoro che hai provato e D come il primo fallimento che hai osservato. Lascia aperta la causa. Nessun downgrade o ripetizione di un passo rischioso è necessario.

[Ricerca di regressioni aperte](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [Inviare una regressione](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) · [Verificare una correzione segnalata](Reports.md#verificare-una-correzione-segnalata)

| Campo di segnalazione | Includere |
| --- | --- |
| Ambiente | ID del titolo, patch, OS, CPU, GPU, RAM, modalità driver e potenza |
| A e B | Costruire gli identificatori, il singolo cambiamento e qualsiasi gap non testato |
| Passi | Scena, impostazioni, azioni, comportamento atteso e reale |
| Prove | Per un bug funzionale, descrivere il primo cambiamento visibile. Per un benchmark, includere ripetizioni, unità, durata di campionamento e portata di processo. |

Rimuovi i percorsi privati e i nomi degli account. Non allegare mai contenuti di gioco, firmware, chiavi, salvataggi o dump di memoria.

[Misure registrate](Performance.md) · [Cronologia dei test](../CHANGELOG.md) · [Assistenza](../SUPPORT.md)

---

<sub>[↑ Torna ai test](README.md#test) · [Tutte le guide](README.md) · [Ricevere assistenza](../SUPPORT.md#soluzioni-per-sintomo)</sub>
