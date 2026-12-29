# Prestazioni e utilizzo delle risorse

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Performance.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Performance.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Performance.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Performance.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Performance.md) **[<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](Performance.md)** [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Performance.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Performance.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#primi-passi) › [Tutte le guide](README.md) › [📊 Test](README.md#test)</sub>

## Scegli un test

| Test di prova | Che cosa mostra | Ambito |
| --- | --- | --- |
| 🪟 [Launcher per <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](#uso-delle-risorse-del-launcher) | CPU e memoria privata prima e dopo l'aggiornamento del launcher | Home, Informazioni e finestra ridotta |
| 🔋 [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon a batteria](#test-della-campagna-su-radeon) | Tempi di cornice all'ingresso della missione | Dieci missioni, una linea di base |
| 🔌 [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon sulla potenza AC](#nuovi-test-con-alimentazione-da-rete) | Variazione tra le prove | Missioni 1 e 7 |
| 🔁 [Ripetibilità](#ripetibilità-dei-risultati-della-missione-7) | Se l'uso della memoria inferiore persiste | Missione 7, tre prove |
| 💡 [Confronto dell'illuminazione](#test-di-illuminazione-della-missione-1) | Cornici medi e lenti dopo un cambio di rendering | Mission 1, due coppie |
| 💻 [<picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GeForce RTX 4060 Laptop GPU](#operazione-1) | Tassi di cornice a due impostazioni preimpostate | Operazione storica 1 test |

*I risultati di diverse GPU, modalità di potenza e versioni non sono direttamente comparabili.* · [abbinare il tuo hardware](Installation.md#confronta-il-tuo-pc)

<sub>[Confronta due prove](Comparison.md) · [Overlay](#impatto-delloverlay-sulle-prestazioni) · [Launcher](#misurazioni-del-launcher) · [Stoccaggio](#archiviazione-locale)</sub>

**Quanta memoria utilizza il programma launcher?** Confronta [CPU e memoria privata](#uso-delle-risorse-del-launcher) mentre il launcher è visibile o minimizzato. Il gioco ha i propri requisiti di memoria. In un test precedente, i processi del browser si sono chiusi durante il gameplay. Il guscio rimanente utilizzato 24.8–25.9 MiB di memoria residente, escludendo il gioco e il suo aiutante. Vedere le precedenti misurazioni di gameplay. · [Vedere le misure di gioco precedenti](#cosa-resta-attivo-dopo-aver-premuto-gioca)

**Una nuova versione ha cambiato come funziona il gioco?** [Confrontare la stessa scena due volte](Comparison.md) e registrare l'ultima versione che ha funzionato. Una singola cornice lenta vale la pena indagare, ma non identifica una regressione.

## Test della campagna su Radeon

15 dicembre 2026 · PCSB00232 · <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows portatile a batteria · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · grafica integrata <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Radeon · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan · 1920 × 1080

**15.24 FPS** su 2.400 cornici · **65.61 ms** per cornice · **6 cornici** all'interno dell'obiettivo 16.67 ms.

La versione aggiornata mediava meno di 60 FPS in ogni missione testata. Le misurazioni coprono solo i primi momenti di dieci missioni. Non stabiliscono che le missioni possono essere completate. Il precedente test Operativo 1 ha utilizzato un processore grafico diverso e una finestra di campionamento. · [prima prova dell'operazione 1](#operazione-1)

![Tempo medio per fotogramma e 99º percentile. Gli intervalli medi vanno da 56.7 a 80.6 ms.](Campaign.svg)

[Esplora tutti gli 11 campioni](Campaign.csv) · [Confronta le tue corse](Comparison.md#confronta-due-prove)

**Leggendo il grafico.** Ogni punto mostra l'intervallo medio. Il segno bianco mostra p99, il tempo della cornice a o sotto il quale è caduto il 99% dei campioni. Gli ID di livello seguono l'ordine di cattura. Una linea più lunga significa cornici più lente si distinguono più dalla media.

<details>
<summary>Trova una missione o confronta le due versioni</summary>

Aprire la CSV su <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub e filtrare per <code>Mission_01</code>. Selezionare un numero di riga per condividere tale misura. Filtro per Aggiornato per escludere la linea di base. · <code>Updated</code>

Solo la prima missione ha una linea di base in questo test della batteria. La sua media è passata da 12.391 a 12.411 FPS mentre p99 è passata da 116.735 a 118.321 ms. Una corsa per versione con carichi di lavoro leggermente diversi non può stabilire un speedup o una regressione.

</details>

<details>
<summary>Condizioni di prova e limiti di misura</summary>

- I prefissi eseguibili <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 sono <code>2e8afce3</code> (baseline) e <code>acc91ec3</code> (updated). Entrambi correvano direttamente con un profilo isolato, audio muto, film saltati e disabilitati in rete.
- Entrambi hanno usato la presentazione FIFO, la scala di rendering 2×, il livello <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA 2 e il filtraggio anisotropico 16×. <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR e la generazione di fotogrammi erano spente.
- Ogni voce copre cornici 2201-2440. La finestra termina prima di una successiva schermata di riprovazione sul primo percorso. Ogni nuova cornice di gioco conta una volta. Nel complesso FPS divide il conteggio del fotogramma per tempo totale trascorso.
- La CSV include il conteggio frame all'interno del budget, l'utilizzo 3D GPU e la memoria residente di processo in MiB. GPU utilizzazione da sola non può identificare il costo di un effetto specifico.

</details>

## Nuovi test con alimentazione da rete

15 dicembre 2026 · PCSB00232 · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · integrato <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon · Potenza AC · 2 × scala di rendering · <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA livello 2 · 1920 × 1080 finestra. Ogni corsa campione 240 cornici. Confrontare attraverso una riga. I campioni della batteria hanno usato una linea di base separata. · [campioni di batteria](#test-della-campagna-su-radeon)

| Missione | Baseline FPS | Aggiornato FPS | Ripetere FPS | Entro 16.67 ms su tutte e tre le prove |
| --- | ---: | ---: | ---: | ---: |
| 1 | 11.98 | 11.84 | 14.93 | 0 di 720 |
| 7 | 14.55 | 17.12 | 17.61 | 3 di 720 |

La **missione 7** è corsa più veloce in entrambi i campioni aggiornati. La missione 1 aveva diversi movimenti di combattimento e di fotocamera. Il suo primo aggiornamento ha avuto un tempo di fotogramma p95 peggiore (118.38 ms contro 100.25 ms). Né il percorso ha sostenuto 60 FPS. Questi test brevi non possono prevedere le prestazioni attraverso la campagna o la durata della batteria.

[Confronta le tue corse](Comparison.md#confronta-due-prove) · [Segnala una regressione](Reports.md#prima-funzionava)

### Ripetibilità dei risultati della missione 7

15 dicembre 2026 · Prova di potenza AC separata · PCSB00232 · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · integrato <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan

Ogni esecuzione ha campionato 240 frame consecutivi all'inizio della missione 7 con input scripted e una cache di ombreggiatura calda. Queste prove hanno usato una linea di base separata. Confrontare le tre colonne qui sotto con l'altro, non con i precedenti campioni di missione.

| Metrico | Iniziale | Versione finale | Stessa versione, ripetuta |
| --- | ---: | ---: | ---: |
| 🎞️ Media FPS | 15.35 | 15.55 | 15.51 |
| Tempo medio della struttura | 65.16 ms | 64.31 ms | 64.48 ms |
| 99th tempo di fotogramma per centoile | 71.94 ms | 67.92 ms | 67.42 ms |
| Utilizzazione GPU 3D | 99.25% | 99.04% | 98.93% |
| Set di lavoro di processo | 2,707 MiB | 2.559 MiB | 2,716 MiB |

**Cos'e' cambiato?** Le due prove finali hanno raggiunto la media di 15.53 FPS insieme. Entrambi hanno mancato il budget della cornice di 16.67 ms per 60 FPS. L'uso di memoria inferiore nella prima corsa non ha portato alla ripetizione. La fotocamera si è conclusa a un angolo diverso sulla ripetizione, in modo che questi risultati non stabiliscono un speedup generale.

[Come confrontare le versioni](Comparison.md#confronta-due-prove) · [Grafico della prova della batteria](#test-della-campagna-su-radeon)

## Test di illuminazione della missione 1

15 dicembre 2026 · <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 · PCSB00232** · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · integrato <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan FIFO · 2 × scala di rendering · <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA livello 2

Ogni corsa ha campionato 240 cornici all'inizio della prima missione. Le impostazioni grafiche e la sequenza di input sono state le stesse. Il numero di chiamate varia leggermente. La seconda coppia ha eseguito in ordine inverso, con la versione aggiornata prima.

| GPU recinzione tracciamento | Media FPS | Tempo medio della struttura | Tempo di fotogramma p95 | Tempo di fotogramma p99 |
| --- | ---: | ---: | ---: | ---: |
| Su | 13.69 → 15.19 | 73.07 → 65.85 m | 95.61 → 75.58 m | 108.80 → 93.44 m |
| Fuori! | 14.32 → 15.24 | 69.85 → 65.60 m | 83.70 → 88.15 m | 104.59 → 98.40 m |

**Leggi ogni riga dalla base alla versione aggiornata.** I tempi di fotogramma più bassi sono migliori. La media è migliorata in entrambe le coppie, ma con il distacco, la rosa per centoile 95th di 4.45 ms. Né l'esecuzione aggiornata ha prodotto una cornice all'interno del budget 16.67 ms per 60 FPS.

<sub>Il risultato 15.24 FPS con il tracing off e la batteria a dieci emissioni tondo medio allo stesso valore. Vengono da diversi test. · [media delle prove a batteria su dieci missioni](#test-della-campagna-su-radeon)</sub>

## Operazione 1

Storico test <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, 6 dicembre 2026. Costruisci 40124763, scala di rendering 2×, presentazione FIFO, obiettivo 60 FPS. Il test coperto 42 corre attraverso 18 combinazioni di impostazioni. Ogni corsa misurata frame 2201–2800, dando 25.200 frame complessivi. Il confronto qui sotto seleziona i due endpoint. Il computer portatile del progetto registrato ha un <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RTX 4060 Laptop GPU con 8 GB VRAM, 16 GB RAM e <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro. No 8 GB benchmark di sistema è disponibile.

Ogni cella è la mediana dei risultati di esecuzione individuali. Il basso dell'1% riflette i frame lenti. All'interno di una corsa, p99 è il tempo della cornice a o sotto il quale il 99% dei campioni è caduto. RSS misura la memoria di processo residente. Il sistema CPU include altri processi. Queste figure sono per la scena del gioco, non il launcher standalone.

| Impostazioni delle scene | Corse | FPS | 1% basso | p99 ms | Sistema CPU | GPU 3D | RSS MiB | Dedicato GPU MiB |
|---|---|---|---|---|---|---|---|---|
| Più alto | 5 | 60.00 | 52.38 | 17.90 | 10.38% | 36.62% | 921.16 | 794.18 |
| Più basso | 3 | 59.90 | 40.48 | 19.20 | 10.06% | 33.48% | 937.67 | 822.61 |

L'impostazione più alta variava da 57.41 a 60.00 FPS su cinque prove. Il suo più debole 1% basso era 16.02 FPS. I due preset avevano diversi conteggi di campione e sono stati bloccati. Questo non mostra che la qualità superiore è più veloce.

## Impatto dell’overlay sulle prestazioni

### Test ripetuto nella schermata del titolo

15 dicembre 2026 · PCSB00232 1.02 · versione aggiornata <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows · 960 × 544 · FIFO · audio mutevole · Potenza AC. Sul computer portatile <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, il tester si alternava due volte tra lo schermo del titolo e il pannello Trophies. Ogni stato media due finestre di circa 12 secondi. Sampling ha saltato quattro secondi dopo ogni gioco.

| Gioco e console helper | CPU | GPU | Set di lavoro | Impegno privato |
| --- | --- | --- | --- | --- |
| Overlay chiuso | 2.89% | 13.87% | 811.7 MiB | 1306.9 MiB |
| Trofei aperti | 3.05% | 13.93% | 813.3 MiB | 1308.2 MiB |

CPU qui è una parte della capacità totale della macchina. Utilizzando i valori arrotondati visualizzati, l'apertura del pannello ha aggiunto 0.16 CPU punti percentuali, 0.06 GPU punti e 1.6 MiB di memoria residente. Le misure originali prima di arrotondare danno punti 0.15, punti 0.06 e 1.5 MiB rispettivamente. Questo è un test di menu statico. Non può prevedere la missione FPS o la durata della batteria.

### Test precedente con una sola esecuzione

15 dicembre 2026 · Uno prima e dopo eseguito a 960×544 con audio muto. Ogni stato è stato campionato per cinque secondi. Il pannello aperto ha mostrato trofei sulla stessa schermata del titolo. CPU è misurato per l'intero processo di gioco, con un nucleo logico pari al 100%. Il punto di riferimento della scena precedente utilizza l'intero sistema CPU.

| Stato | CPU prima | CPU dopo | RSS prima (MiB) | RSS dopo (MiB) |
| --- | --- | --- | --- | --- |
| Chiuso | 29.1% | 35.6% | 822.2 | 814.5 |
| Aperto | 46.9% | 34.4% | 862.0 | 817.7 |
| Chiuso ancora | 35.0% | 27.5% | 853.4 | 817.7 |

Il campione open-panel ha usato meno memoria residente nel secondo run. La prima lettura CPU chiusa è salita mentre quella finale è scesa. Questa coppia corta non può stabilire un tipico risparmio CPU, cambio frame-rate o beneficio batteria.

## Misurazioni del launcher

### Uso delle risorse del launcher

29 dicembre 2026 · Versioni interne <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. Questi test brevi confrontano il launcher precedente con quello aggiornato sullo stesso computer portatile, collegato all'alimentazione AC. <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 ha usato la <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Radeon GPU integrata con <picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Direct3D 11. Entrambe le versioni hanno usato un 785 × 569 <picture><img src="../../../docs/marks/css3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CSS pixel viewport a 140% scala. Ogni valore è la mediana di quattro prove, mostrate come precedente → aggiornato.

| Stato del launcher | CPU (% di un processore logico) | Private commit (MiB) |
| --- | --- | --- |
| Home, musica che suona | 42.22% → 15.61% | 291.5 → 285.3 |
| Home, musica muted | 16.47% → 9.60% | 283.5 → 282.3 |
| Informazioni, 2-10 s | 7.12% → 3.80% | 371.9 → 390.4 |
| Informazioni, 12–20 s | 2.73% → 4.39% | 318.2 → 328.9 |
| Minimizzata dopo una richiesta ritardata | 1.64% → 0.31% | 294.9 → 261.2 |
| Home, musica che suona di nuovo | 41.67% → 16.62% | 332.0 → 344.9 |
| Informazioni, seconda visita | 1.48% → 1.48% | 340.7 → 314.1 |
| Casa, muto di nuovo | 18.34% → 9.21% | 321.8 → 311.0 |

Median CPU l'uso è caduto in 4 di 4 confronti dello schermo domestico. Median commit privato è aumentato in 3 di 8 stati misurati. Questi conti usano i mediani arrotondati nella tabella. Le misurazioni includono la prima visita all'Informazione e una visita di ritorno più tardi nella stessa sessione.

In un test separato, il lettore del menu ha chiuso il contesto audio circa 15.0 secondi dopo la disattivazione dell’audio. La posizione di riproduzione ha continuato ad avanzare. Alla riattivazione dell’audio la musica è ripresa vicino alla posizione prevista. La chiusura del contesto audio non garantisce un calo immediato dell’uso di memoria in <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Se una richiesta in sospeso impedisce il primo tentativo, il launcher riprova a sospendere il browser. Nel primo ciclo di riduzione a icona e ripristino, il launcher ha registrato la sospensione di <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 in 0 test su 4 prima della modifica e in 4 su 4 dopo.

<details>
<summary>Campioni di campionamento e metodo di prova</summary>

| Stato del launcher | Metrico | Gamma precedente | Gamma aggiornata |
| --- | --- | --- | --- |
| Home, musica che suona | CPU (%) | 35.73–43.33 | 14.98–16.69 |
| Home, musica che suona | Private commit (MiB) | 290.4–292.3 | 283.9–286.4 |
| Home, musica muted | CPU (%) | 14.83–17.64 | 9.05–10.45 |
| Home, musica muted | Private commit (MiB) | 281.9–285.8 | 277.7–284.4 |
| Informazioni, 2-10 s | CPU (%) | 5.07–8.58 | 2.73–5.46 |
| Informazioni, 2-10 s | Private commit (MiB) | 309.8–427.4 | 356.9–423.5 |
| Informazioni, 12–20 s | CPU (%) | 1.76–9.17 | 1.76–8.39 |
| Informazioni, 12–20 s | Private commit (MiB) | 298.9–342.7 | 301.1–329.6 |
| Minimizzata dopo una richiesta ritardata | CPU (%) | 0.78–2.50 | 0.16–0.78 |
| Minimizzata dopo una richiesta ritardata | Private commit (MiB) | 290.1–297.2 | 253.0–269.5 |
| Home, musica che suona di nuovo | CPU (%) | 38.39–43.54 | 15.14–20.12 |
| Home, musica che suona di nuovo | Private commit (MiB) | 307.4–380.4 | 302.7–394.9 |
| Informazioni, seconda visita | CPU (%) | 1.09–4.53 | 0.78–3.28 |
| Informazioni, seconda visita | Private commit (MiB) | 326.8–391.4 | 312.9–316.9 |
| Casa, muto di nuovo | CPU (%) | 15.29–20.76 | 7.34–10.14 |
| Casa, muto di nuovo | Private commit (MiB) | 313.6–331.4 | 307.5–316.4 |

Il test ha usato quattro coppie di run, con ogni versione che va il primo due volte. Ogni run ha usato un nuovo profilo locale. Abbiamo misurato ogni stato di casa e la finestra minimizzata per 10 secondi. Nella prima visita alle Informazioni, abbiamo preso due campioni di 8 secondi ciascuno, da 2 a 10 secondi e da 12 a 20 secondi dopo l'apertura della pagina. Il primo campione muto ha iniziato 17 secondi dopo aver muto il giocatore. Per testare la riprova dopo aver minimizzato la finestra, lo script ha programmato una risposta simulata per 5.1 secondi dopo. Dopo aver ripristinato la finestra, abbiamo confermato che la richiesta simulata era stata completata in meno di nove secondi. Il campione di 10 secondi ha iniziato nove secondi dopo la minimizzazione.

Dopo un secondo ridurre al minimo e ripristinare il ciclo, lo script misurava altri 10 secondi in ogni stato mentre suonava musica a casa, leggendo Informazioni e tornando a casa con la musica disattivata. Queste misurazioni sono iniziate almeno 95 secondi nella sessione. L'ultimo campione ha cominciato 18 secondi dopo la muting.

Il primo campione della schermata iniziale è iniziato dopo un riscaldamento di 16 secondi. La contabilità di lavoro <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows ha coperto il comando di lancio e i suoi discendenti, compresi i processi di breve durata che hanno iniziato e uscito tra i controlli. Abbiamo sottratto il tempo CPU del processo di prova. Per commit privato, abbiamo riassunto i byte privati dei processi dei figli del comando di lancio e dei loro discendenti una volta al secondo. Ciò escludeva l'involucro di comando e il processo di test. Abbiamo preso la mediana per ogni corsa, poi la mediana di quei quattro risultati. L'impegno privato differisce dalla memoria residente. Questi campioni possono mancare processi e picchi di breve durata. Una lettura arrotondata CPU di 0.00% non esclude la breve attività. L'uscita audio è stata disattivata in tutto. Abbiamo controllato lo stato del giocatore e la posizione in pista prima e dopo ogni misurazione Home, compresi entrambi i campioni disattivati.

Abbiamo eseguito ogni versione da una copia separata e verificata su un desktop <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows inattivo per isolare l'ingresso puntatore. Una finestra sul desktop attivo può utilizzare diverse risorse. Le attività di sfondo e le condizioni di potenza possono influenzare le misurazioni, soprattutto quando gli intervalli si sovrappongono. Questi risultati non possono prevedere i tassi del fotogramma del gioco, l'uso totale del sistema CPU o la durata della batteria.

</details>


<details>
<summary>Quanta memoria utilizza il programma del launcher dopo aver scambiato le pagine?</summary>

In un test di stress separato, abbiamo iniziato ogni versione due volte e visitato nove pagine in ogni lingua del launcher. Abbiamo ampliato tutte le 113 voci in Informazioni prima di tornare a casa. Abbiamo usato lo stesso PC e il movimento ridotto in entrambe le versioni. Non abbiamo forzato la raccolta dei rifiuti.

| Quando abbiamo preso il campione | Avvio precedente (MiB) | Avviatore aggiornato (MiB) |
| --- | ---: | ---: |
| Dopo 72 visite di pagina | 1,050.5–1,051.0 | 1,076.2–1,098.5 |
| Dopo 30 secondi su Home | 539.1–551.9 | 548.8–556.6 |
| Dopo altri 30 secondi minimizzati | 422.8–431.1 | 402.7–410.9 |
| 10 secondi dopo aver ripristinato la finestra | 468.1–477.0 | 475.6–481.8 |

Ogni gamma mostra due osservazioni di commit privato attraverso i processi del launcher, tra cui <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2. Il commit privato differisce sia dall'uso fisico RAM che dall'uso della memoria video. Entrambe le versioni hanno rilasciato la memoria dopo il ritorno a Home. La versione aggiornata utilizzata più solo dopo la navigazione e meno mentre minimizzata. Questi brevi controlli non possono stabilire l'uso di picco o escludere una perdita di memoria.

</details>

### Cosa resta attivo dopo aver premuto Gioca

Prima versione <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Questo test misurava la memoria residente. Ha contato i processi del browser mentre il launcher era aperto e la shell rimanente durante il gameplay.

| Stato | Processi contati | Memoria residente | CPU | GPU |
| --- | --- | --- | --- | --- |
| Visibile casa | Shell e sei processi <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 | 388.5 MiB | 0.36% | 0.07% |
| Cambiamenti di scheda animati | Stessi sette processi | 486.0 MiB | 2.54% | 3.56% |
| Minimizzata dopo la navigazione | Stessi sette processi | 206.5 MiB | 0.03% | 0.00% |
| Giocare | Conchiglia da solo, 12 campioni | 24.8–25.9 MiB | — | — |
| Allenamento offline | Conchiglia da solo, 11 campioni | 16.4–17.6 MiB | — | — |

Le prime tre righe ciascuna coprono una finestra di campionamento. Il test di navigazione è passato tra Sound, Trophies, Controls e Display. In un test di lancio separato, i processi del browser sono usciti quando il gioco è iniziato. Le ultime due righe escludono il gioco e il suo aiutante. Un trattino significa che non è stato registrato alcun valore. L'aggiunta di gruppi di lavoro può contare pagine condivise più di una volta. Questi numeri non possono stabilire un requisito minimo RAM.

### Contenuti della guida

In una versione precedente, il caricamento di quattro immagini di aiuto su richiesta ha ridotto il documento di ingresso del launcher da 4,107,148 a 3,489,252 byte. In sette campioni <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 isolati utilizzando lo stesso locale, il tempo mediano per costruire il contenuto di aiuto è passato da 25.5 a 10.6 ms. Queste misure escludono la pittura e non misurano l'avvio totale del launcher. I testi completi di licenza rimangono ricercabili.

Un'altra versione ha ridotto il documento di ingresso a 3.235.749 byte rimuovendo i frame demo non utilizzati. L'anteprima del 29 dicembre utilizza 3.872,216 byte. Include la guida ampliata, le traduzioni aggiornate, il profilo dello sviluppatore e la scheda di supporto. Le misure di temporizzazione precedenti non coprono queste modifiche.

## Archiviazione locale

Pianificare un'importazione? Controllare prima lo spazio temporaneo. Le cifre qui sotto descrivono una libreria esistente. · [Controllare lo spazio temporaneo prima](Installation.md#verifica-dello-spazio-necessario-per-larchivio)

Dimensioni file logici in MiB, da una libreria di sviluppo il 15 dicembre. Le righe possono includere dati di lavoro e contenuti sovrapposti. Il grande albero di lavoro PCSB00232 è specifico per questa libreria. Questi valori non sono dimensioni di download o requisiti minimi del disco.

| Edizione | Base | Patch | Preparato con aggiornamento |
|---|---|---|---|
| PCSB00213 | 2286.6 | 425.1 | 2425.8 |
| PCSB00232 | 3629.1 | 363.4 | 6410.3 |
| PCSE00097 | 2239.6 | 380.2 | 2378.6 |
| PCSG00135 | 2201.8 | 345.8 | 2341.5 |

L'anteprima interna del 29 dicembre contiene 1,141 file che totalizzano circa 2.28 GiB per dimensione logica. Questo include sei runtime di gioco e circa 1.42 GiB di risorse web launcher, la maggior parte dei quali carico su richiesta. È necessario fornire i dati di gioco originali e il software di sistema <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita separatamente. Il totale copre solo la cartella di anteprima. Il launcher interno ha anche bisogno di file di supporto al di fuori di quella cartella per caricare i profili e preparare il gioco. Consentire spazio extra per l'archivio originale, l'estrazione temporanea, il firmware, le cache di shader e i backup. I collegamenti rigidi possono ridurre lo spazio utilizzato sul disco.

## Rete e test ripetibili

Il gioco locale preparato viene eseguito sul tuo PC senza un server <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified dedicato. Il launcher può scaricare il software di sistema da <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony e prendere l'elenco di supporto da <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Gist. Questa versione non ha configurato nessun repository di aggiornamento. Guide esterne aperte nel tuo browser. [Multigiocatore](ROADMAP.md#multigiocatore) è pianificato, senza data di lancio confermata. Non sono disponibili misurazioni delle risorse del server. · [elenco supporter](TECHNOLOGY.md#dati-locali-e-accesso-alla-rete)

Titolo record ID, patch, versione, driver, risoluzione, cap, VSync e modalità di alimentazione. Scaldare gli ombrelli e ripetere un percorso due volte. A 30 FPS una cornice ha 33.3 ms, a 60 FPS circa 16.7 ms. Cambiare una sola impostazione per confronto. Utilizzare il modulo di segnalazione nella guida comunitaria.

---

[Primi passi](../README.md#primi-passi) · [Confronta le impostazioni grafiche](PLAYER.md#grafica-e-prestazioni) · [Dividere le misure](Community.md)

---

<sub>[↑ Torna ai test](README.md#test) · [Tutte le guide](README.md) · [Ricevere assistenza](../SUPPORT.md#soluzioni-per-sintomo)</sub>
