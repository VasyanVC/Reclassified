# Test delle prestazioni e di regressione

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Seleziona una lingua</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Comparison.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Comparison.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Comparison.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Comparison.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Comparison.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Comparison.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Comparison.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Comparison.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#primi-passi"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Tutte le guide</a> › <a href="README.md#test">📊 Test</a></sub></p>

**La versione 0.0.2 è in fase di sviluppo. L’ultima versione disponibile per Windows x64 è la 0.0.1.**<br>
🛠️ [Codice sorgente e compilazione](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Argomenti correlati nel launcher</strong></summary>

Apri le informazioni nel launcher e scegli una sezione oppure usa i link qui sotto per leggere gli stessi argomenti qui.

- 🚀 **<a href="../../../docs/guide/it.md#01-panoramica-e-primi-passi">01 Panoramica e primi passi</a>** — <a href="../../../docs/guide/it.md#verificare-le-modifiche-durante-la-partita">Verificare le modifiche durante la partita</a>
- 🖥️ **<a href="../../../docs/guide/it.md#02-compatibilità-e-prestazioni">02 Compatibilità e prestazioni</a>** — <a href="../../../docs/guide/it.md#prestazioni-e-tempo-per-fotogramma">Prestazioni e tempo per fotogramma</a>
- 🎮 **<a href="../../../docs/guide/it.md#04-impostazioni-di-gioco-su-pc">04 Impostazioni di gioco su PC</a>** — <a href="../../../docs/guide/it.md#monitoraggio-e-interpretazione-delle-metriche">Monitoraggio e interpretazione delle metriche</a>
- 🎛️ **<a href="../../../docs/guide/it.md#05-pannello-e-impostazioni-in-gioco">05 Pannello e impostazioni in gioco</a>** — <a href="../../../docs/guide/it.md#schermo-audio-e-monitoraggio-durante-la-partita">Schermo, audio e monitoraggio durante la partita</a>

</details>

[📊 Scegli un test documentato](Performance.md#scegli-un-test) · [🧮 Calcola su <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](#calcola-su-github) · [🐞 Segnala una regressione](#quando-una-versione-presenta-una-regressione)

## Confronta due prove

Nel [test a batteria](Performance.md#test-della-campagna-su-radeon) solo Mission_01 ha risultati per entrambe le build. Le [nuove prove con alimentazione da rete](Performance.md#nuovi-test-con-alimentazione-da-rete) riguardano le missioni 1 e 7. Confronta prove della stessa missione con la stessa alimentazione. Il [test di ripetibilità della missione 7](Performance.md#ripetibilità-dei-risultati-della-missione-7) ha un proprio riferimento.

Usa la stessa [edizione e patch](Editions.md), la stessa scena, la stessa inquadratura e la stessa sequenza di comandi. Cambia una sola variabile. Per confrontare due build mantieni le stesse impostazioni grafiche. Per confrontare due impostazioni usa la stessa build.

| Domanda | Prova A | Prova B | Dati da annotare |
| --- | --- | --- | --- |
| Aprire l’overlay aumenta il carico? | Schermata del titolo con pannello chiuso | Stessa schermata con la sezione Trofei aperta | CPU, GPU e memoria residente per gli stessi processi |
| La navigazione influisce sul launcher? | Schermata iniziale visibile | Cambia scheda a ritmo costante | Shell e tutti i processi di <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 |
| Una missione è diventata meno fluida? | Build precedente | Build più recente | FPS medi, 1% low e tempo per fotogramma al p99 |
| Un comando ha smesso di rispondere? | Build funzionante | Build in cui sospetti il problema | Impostazioni del profilo, dispositivo, azione assegnata e risultato osservato |

### Ripeti la verifica

1. Prima di cambiare build esegui un backup del profilo. Se il test potrebbe modificare i progressi, usa un profilo di prova temporaneo. Non condividere i backup.
2. Annota build, ID del titolo, versione del gioco, driver, risoluzione, scala, limite FPS, VSync e modalità di alimentazione. Mantieni visibile la finestra.
3. Attendi che termini la preparazione degli shader. Percorri una volta il tragitto prima delle misurazioni. Se il problema riguarda il primo avvio, registra separatamente questo primo passaggio.
4. Alterna A, B, A, B usando intervalli di campionamento di uguale durata. Per il [test dell’overlay](Performance.md#impatto-delloverlay-sulle-prestazioni) ignora i primi quattro secondi dopo ogni apertura o chiusura e raccogli dati per circa dodici secondi.
5. Conserva ogni risultato. Se le differenze tra ripetizioni superano il cambiamento apparente, descrivi la variabilità. Evita conclusioni generali sulla velocità.

## Calcola su GitHub

Se hai accesso in scrittura e Actions è abilitato, apri Actions → Compare two runs → Run workflow. Il flusso di lavoro deve essere presente nel ramo predefinito. Seleziona un ramo attendibile. Il calcolo usa solo i numeri forniti e non avvia mai il gioco.

1. Inserisci una o più coppie. In ogni campo scrivi A, uno spazio e poi B. Usa al massimo otto cifre prima del punto decimale e quattro dopo. Ometti le unità e i separatori delle migliaia. FPS e p99 devono essere positivi. Per CPU e GPU sono ammessi valori da 0 a 100, per la memoria valori in MiB maggiori o uguali a zero. Lascia vuote le righe senza misurazioni. Chi ha accesso al repository potrebbe vedere i dati inseriti e i log del flusso di lavoro. Inserisci solo le misurazioni che vuoi condividere.
2. Per l’[esempio della schermata del titolo](Performance.md#impatto-delloverlay-sulle-prestazioni) inserisci <code>13.87 13.93</code> nel campo della GPU e <code>811.7 813.3</code> in quello della memoria residente.
3. Apri l’esecuzione completata e leggi Summary. Dai valori visualizzati nell’esempio si ottengono +0,06 pp e +1,6 MiB. Non viene pubblicata automaticamente alcuna segnalazione né alcun commento.
4. Per usare i tuoi dati, scegli Draft a comparison o Draft a regression nel riepilogo. <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub apre un modulo modificabile con le misurazioni nel campo dei risultati. Conferma le unità, aggiungi gli identificativi delle build e il numero di ripetizioni, quindi rileggi la segnalazione prima di inviarla. Se il campo è vuoto, copia la tabella dal riepilogo. Non inviare mai l’esempio come se fosse una nuova osservazione.

Se non hai accesso in scrittura, usa direttamente [Performance comparison](https://github.com/VasyanVC/Reclassified/issues/new?template=comparison.yml) o [Regression after an update](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml). [Scegli un modulo](../SUPPORT.md#scegli-un-modulo-di-segnalazione) · [Calcolo manuale](#interpretare-i-dati).

## Interpretare i dati

Esempio dalla [missione 1](Performance.md#test-di-illuminazione-della-missione-1). Con il tracciamento disattivato, gli FPS medi sono saliti da 14,32 a 15,24, mentre il tempo per fotogramma al p95 è aumentato da 83,70 a 88,15 ms. Anche se in media vengono prodotti più fotogrammi al secondo, per alcuni l’attesa può aumentare.

Sottrai A da B. Se l’uso della GPU passa dal 13,87% al 13,93%, la variazione è di +0,06 punti percentuali. Un tempo per fotogramma più alto al p99 indica un rallentamento tra i fotogrammi più lenti. Un valore più alto di 1% low indica in genere una maggiore fluidità. Con un limite di 60 FPS confronta entrambe le metriche anche se la media resta vicina a 60.

Usa sempre lo stesso riferimento per l’utilizzo della CPU. Un processo che occupa per intero un core logico risulta al 100% in uno strumento che misura il singolo core e a circa l’8,33% su un computer con 12 thread. Per i confronti inserisci le percentuali rispetto all’intero sistema. Lascia vuote le metriche mancanti.

## Quando una versione presenta una regressione

Una regressione si verifica quando qualcosa che prima funzionava ora non funziona più. Indica l’ultima build funzionante e la prima con il problema tra quelle che hai effettivamente provato. Se non hai provato alcune versioni intermedie, specificalo. Se hai una sola build, [segnala un bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml).

**Esempio** — un comando funzionava nella build A e ha smesso di funzionare nella D. Se non hai mai provato B e C, indica A come ultima build funzionante provata e D come prima build in cui hai osservato il problema. Non trarre conclusioni sulla causa. Non occorre tornare a una versione precedente né ripetere un’operazione rischiosa.

[Cerca regressioni aperte](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [Segnala una regressione](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) · [Verificare una correzione segnalata](Reports.md#verificare-una-correzione-segnalata)

| Campo della segnalazione | Cosa includere |
| --- | --- |
| Ambiente | ID del titolo, patch, sistema operativo, CPU, GPU, RAM, driver e modalità di alimentazione |
| A e B | Identificativi delle build, unica modifica ed eventuali versioni intermedie non provate |
| Passaggi | Scena, impostazioni, azioni, comportamento atteso e reale |
| Riscontri | Per un errore funzionale descrivi il primo cambiamento visibile. Per un benchmark indica ripetizioni, unità di misura, durata del campionamento e processi inclusi. |

Rimuovi i percorsi privati e i nomi degli account. Non allegare mai contenuti di gioco, firmware, chiavi, salvataggi o dump di memoria.

[Misurazioni registrate](Performance.md) · [Cronologia dei test](../CHANGELOG.md) · [Assistenza](../SUPPORT.md)

---

<sub>[↑ Torna ai test](README.md#test) · [Tutte le guide](README.md) · [Ricevere assistenza](../SUPPORT.md#soluzioni-per-sintomo)</sub>
