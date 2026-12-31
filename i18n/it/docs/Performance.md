# Prestazioni e utilizzo delle risorse

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Seleziona una lingua</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Performance.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Performance.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Performance.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Performance.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Performance.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Performance.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Performance.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Performance.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#primi-passi"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Tutte le guide</a> › <a href="README.md#test">📊 Test</a></sub></p>

**La versione 0.0.2 è in fase di sviluppo. L’ultima versione disponibile per Windows x64 è la 0.0.1.**<br>
🛠️ [Codice sorgente e compilazione](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Argomenti correlati nel launcher</strong></summary>

Apri le informazioni nel launcher e scegli una sezione oppure usa i link qui sotto per leggere gli stessi argomenti qui.

- 🖥️ **<a href="../../../docs/guide/it.md#02-compatibilità-e-prestazioni">02 Compatibilità e prestazioni</a>** — <a href="../../../docs/guide/it.md#guida-allhardware-per-windows">Guida all’hardware per <picture><img src="../../../docs/windows-mini.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> · <a href="../../../docs/guide/it.md#prestazioni-e-tempo-per-fotogramma">Prestazioni e tempo per fotogramma</a>
- 🎮 **<a href="../../../docs/guide/it.md#04-impostazioni-di-gioco-su-pc">04 Impostazioni di gioco su PC</a>** — <a href="../../../docs/guide/it.md#scelta-delle-impostazioni-dellimmagine">Scelta delle impostazioni dell'immagine</a> · <a href="../../../docs/guide/it.md#monitoraggio-e-interpretazione-delle-metriche">Monitoraggio e interpretazione delle metriche</a>

</details>

## Scegli un test

| Test | Che cosa mostra | Ambito |
| --- | --- | --- |
| 🪟 [Launcher per <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](#uso-delle-risorse-del-launcher) | CPU e memoria privata prima e dopo l’aggiornamento del launcher | Schermata iniziale, Informazioni e finestra ridotta a icona |
| 🔋 [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon a batteria](#test-della-campagna-su-radeon) | Tempi per fotogramma all’inizio delle missioni | Dieci missioni e un solo riferimento |
| 🔌 [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon con alimentazione da rete](#nuovi-test-con-alimentazione-da-rete) | Variazione tra le prove | Missioni 1 e 7 |
| 🔁 [Ripetibilità](#ripetibilità-dei-risultati-della-missione-7) | Persistenza della riduzione del consumo di memoria | Missione 7, tre prove |
| 💡 [Confronto dell'illuminazione](#test-di-illuminazione-della-missione-1) | Media e fotogrammi più lenti dopo una modifica al rendering | Missione 1, due coppie di prove |
| 💻 [<picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GeForce RTX 4060 Laptop GPU](#operazione-1) | Frequenze dei fotogrammi con due preimpostazioni | Test precedente dell’operazione 1 |

*Inizia dal [confronto con il tuo hardware](Installation.md#confronta-il-tuo-pc). I risultati di GPU, modalità di alimentazione e build diverse non sono direttamente confrontabili.*

<sub>[Confronta due prove](Comparison.md) · [Overlay](#impatto-delloverlay-sulle-prestazioni) · [Launcher](#misurazioni-del-launcher) · [Archiviazione](#archiviazione-locale)</sub>

**Quanta memoria usa il launcher?** Confronta [CPU e memoria privata](#uso-delle-risorse-del-launcher) con il launcher visibile o ridotto a icona. Il gioco ha requisiti di memoria propri. In un test precedente i processi del browser si sono chiusi durante la partita. La shell rimasta attiva ha usato 24,8–25,9 MiB di memoria residente, escludendo il gioco e il relativo processo ausiliario. [Consulta le misurazioni precedenti in gioco](#cosa-resta-attivo-dopo-aver-premuto-gioca).

**Una nuova build ha cambiato il comportamento del gioco?** [Confronta due prove della stessa scena](Comparison.md) e annota l’ultima build funzionante. Vale la pena approfondire un singolo fotogramma lento, ma da solo non identifica una regressione.

## Test della campagna su Radeon

15 dicembre 2026 · PCSB00232 · Portatile <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows a batteria · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · GPU integrata <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Radeon Graphics · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan · 1920 × 1080

**15,24 FPS** su 2.400 fotogrammi · **65,61 ms** per fotogramma · **6 fotogrammi** entro l’obiettivo di 16,67 ms.

La build aggiornata ha registrato una media inferiore a 60 FPS in ogni missione provata. Le misurazioni riguardano solo i primi istanti di dieci missioni. Non dimostrano che sia possibile completarle. Il [test precedente dell’operazione 1](#operazione-1) ha usato un altro processore grafico e un intervallo di campionamento diverso.

![Tempo medio per fotogramma e 99º percentile. Gli intervalli medi vanno da 56,7 a 80,6 ms.](Campaign.svg)

[Esplora tutti gli 11 campioni](Campaign.csv) · [Confronta le tue prove](Comparison.md#confronta-due-prove)

**Come leggere il grafico.** Ogni punto mostra l’intervallo medio. Il segno bianco indica il p99, il tempo per fotogramma che il 99% dei campioni non ha superato. Gli ID dei livelli seguono l’ordine di acquisizione. Una linea più lunga indica che i fotogrammi più lenti si discostano maggiormente dalla media.

<details>
<summary>Trova una missione o confronta le due build</summary>

Apri il CSV su <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub e filtra per <code>Mission_01</code>. Seleziona il numero di una riga per condividere quella misurazione. Filtra per <code>Aggiornata</code> per escludere la versione di riferimento.

In questo test a batteria solo la prima missione ha una misurazione di riferimento. La media è passata da 12,391 a 12,411 FPS e il p99 da 116,735 a 118,321 ms. Una sola prova per build con carichi di lavoro leggermente diversi non basta a dimostrare un aumento di velocità o una regressione.

</details>

<details>
<summary>Condizioni di prova e limiti delle misurazioni</summary>

- I prefissi <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 degli eseguibili sono <code>2e8afce3</code> per la build di riferimento e <code>acc91ec3</code> per quella aggiornata. Entrambi sono stati avviati direttamente con un profilo isolato, audio disattivato, filmati saltati e rete disabilitata.
- Entrambi hanno usato presentazione FIFO, scala di rendering 2×, <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA di livello 2 e filtraggio anisotropico 16×. <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR e generazione dei fotogrammi erano disattivati.
- Ogni voce copre i fotogrammi 2201–2440. Nel primo percorso il campionamento termina prima della successiva schermata per riprovare. Ogni nuovo fotogramma del gioco viene contato una volta. Gli FPS complessivi si ottengono dividendo il numero di fotogrammi per il tempo totale trascorso.
- Il CSV include il numero di fotogrammi entro il tempo previsto, l’utilizzo del motore 3D della GPU e la memoria residente del processo in MiB. Il solo utilizzo della GPU non permette di determinare il costo di un singolo effetto.

</details>

## Nuovi test con alimentazione da rete

15 dicembre 2026 · PCSB00232 · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon integrata · Alimentazione da rete · scala di rendering 2× · <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA di livello 2 · Finestra da 1920 × 1080. Ogni prova ha campionato 240 fotogrammi. Confronta i valori sulla stessa riga. I [campioni a batteria](#test-della-campagna-su-radeon) usavano un riferimento diverso.

| Missione | FPS di riferimento | FPS della build aggiornata | FPS alla ripetizione | Entro 16,67 ms nelle tre prove |
| --- | ---: | ---: | ---: | ---: |
| 1 | 11,98 | 11,84 | 14,93 | 0 su 720 |
| 7 | 14,55 | 17,12 | 17,61 | 3 su 720 |

La **missione 7** è risultata più veloce in entrambe le prove della build aggiornata. Nella missione 1 il combattimento e i movimenti della visuale erano diversi. Nella prima prova della build aggiornata il tempo per fotogramma al p95 è peggiorato (118,38 ms rispetto a 100,25 ms). Nessuno dei due percorsi ha mantenuto i 60 FPS. Questi brevi test non permettono di prevedere le prestazioni nell’intera campagna o la durata della batteria.

[Confronta le tue prove](Comparison.md#confronta-due-prove) · [Segnala una regressione](Reports.md#prima-funzionava)

### Ripetibilità dei risultati della missione 7

15 dicembre 2026 · Test separato con alimentazione da rete · PCSB00232 · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon integrata · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan

Ogni prova ha campionato 240 fotogrammi consecutivi all’inizio della missione 7 con una sequenza di comandi automatizzata e la cache degli shader già popolata. Queste prove usano un riferimento separato. Confronta tra loro le tre colonne seguenti, senza usare i campioni precedenti delle missioni.

| Metrica | Iniziale | Build finale | Stessa build, seconda prova |
| --- | ---: | ---: | ---: |
| 🎞️ FPS medi | 15,35 | 15,55 | 15,51 |
| Tempo medio per fotogramma | 65,16 ms | 64,31 ms | 64,48 ms |
| Tempo per fotogramma al 99º percentile | 71,94 ms | 67,92 ms | 67,42 ms |
| Utilizzo del motore 3D della GPU | 99,25% | 99,04% | 98,93% |
| Working set del processo | 2.707 MiB | 2.559 MiB | 2.716 MiB |

**Cosa è cambiato?** Le due prove finali hanno registrato una media complessiva di 15,53 FPS. Entrambe hanno superato il limite di 16,67 ms per fotogramma necessario per i 60 FPS. Il minor consumo di memoria della prima prova non si è ripetuto nella seconda. L’inquadratura finale della seconda prova era diversa, quindi questi risultati non dimostrano un aumento generale della velocità.

[Come confrontare le build](Comparison.md#confronta-due-prove) · [Grafico del test a batteria](#test-della-campagna-su-radeon)

## Test di illuminazione della missione 1

**15 dicembre 2026 · <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 · PCSB00232** · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon integrata · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan FIFO · scala di rendering 2× · <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA di livello 2

Ogni prova ha campionato 240 fotogrammi all’inizio della prima missione. Le impostazioni grafiche e la sequenza dei comandi erano identiche. Il numero di chiamate di disegno variava leggermente. Nella seconda coppia l’ordine è stato invertito, eseguendo prima la build aggiornata.

| Tracciamento delle fence della GPU | FPS medi | Tempo medio per fotogramma | Tempo per fotogramma al p95 | Tempo per fotogramma al p99 |
| --- | ---: | ---: | ---: | ---: |
| Attivato | 13,69 → 15,19 | 73,07 → 65,85 ms | 95,61 → 75,58 ms | 108,80 → 93,44 ms |
| Disattivato | 14,32 → 15,24 | 69,85 → 65,60 ms | 83,70 → 88,15 ms | 104,59 → 98,40 ms |

**Leggi ogni riga dalla build di riferimento a quella aggiornata.** Tempi per fotogramma inferiori sono migliori. La media è migliorata in entrambe le coppie, ma con il tracciamento disattivato il 95º percentile è aumentato di 4,45 ms. In nessuna delle due prove della build aggiornata è stato prodotto un fotogramma entro i 16,67 ms necessari per i 60 FPS.

<sub>Il risultato di 15,24 FPS con il tracciamento disattivato e la [media delle dieci missioni a batteria](#test-della-campagna-su-radeon) coincidono dopo l’arrotondamento. Provengono da test diversi.</sub>

## Operazione 1

Test precedente su <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, 6 dicembre 2026. Build 40124763, scala di rendering 2×, presentazione FIFO, obiettivo di 60 FPS. Il test comprendeva 42 prove con 18 combinazioni di impostazioni. Ogni prova ha misurato i fotogrammi 2201–2800, per un totale di 25.200 fotogrammi. Il confronto seguente considera i due estremi. Il portatile documentato per il progetto dispone di <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RTX 4060 Laptop GPU con 8 GB di VRAM, 16 GB di RAM e <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro.

🔎 **[8 GB di RAM](ROADMAP.md#4-misurare-le-prestazioni-su-un-pc-con-8-gb-di-ram)** · Non sono disponibili benchmark di un sistema con 8 GB di RAM.

La seconda colonna indica il numero di prove per ciascuna configurazione. Le colonne successive riportano la mediana dei valori misurati nelle varie prove per ciascun parametro. Il valore 1% low riflette i fotogrammi lenti. In una prova, il p99 è il tempo per fotogramma che il 99% dei campioni non ha superato. RSS misura la memoria residente del processo. L’uso della CPU di sistema include gli altri processi. Questi dati riguardano la scena di gioco, non il launcher eseguito da solo.

| Impostazioni della scena | Prove | FPS | 1% low (FPS) | p99 ms | CPU di sistema | GPU 3D | RSS MiB | Memoria GPU dedicata (MiB) |
|:---|---:|---:|---:|---:|---:|---:|---:|---:|
| Massima | 5 | 60,00 | 52,38 | 17,90 | 10,38% | 36,62% | 921,16 | 794,18 |
| Minima | 3 | 59,90 | 40,48 | 19,20 | 10,06% | 33,48% | 937,67 | 822,61 |

Nelle cinque prove alla qualità massima la frequenza è variata da 57,41 a 60,00 FPS. Il peggior valore di 1% low è stato di 16,02 FPS. Le due preimpostazioni avevano numeri di campioni diversi ed entrambe erano soggette a un limite FPS. I dati non dimostrano che una qualità superiore sia più veloce.

## Impatto dell’overlay sulle prestazioni

### Test ripetuto nella schermata del titolo

15 dicembre 2026 · PCSB00232 1.02 · build aggiornata per <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows · 960 × 544 · FIFO · audio disattivato · Alimentazione da rete. Sul portatile con <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, chi ha eseguito il test ha alternato due volte la schermata del titolo e il pannello Trofei. Per ogni stato è stata calcolata la media di due intervalli di circa 12 secondi. Il campionamento ha escluso i primi quattro secondi dopo ogni passaggio.

| Gioco e processo ausiliario della console | CPU | GPU | Working set | Memoria privata impegnata |
| --- | --- | --- | --- | --- |
| Overlay chiuso | 2,89% | 13,87% | 811,7 MiB | 1306,9 MiB |
| Pannello Trofei aperto | 3,05% | 13,93% | 813,3 MiB | 1308,2 MiB |

Qui l’uso della CPU è una percentuale della capacità totale del computer. In base ai valori arrotondati visualizzati, l’apertura del pannello ha aggiunto 0,16 punti percentuali di CPU, 0,06 punti di GPU e 1,6 MiB di memoria residente. Le misurazioni originali prima dell’arrotondamento danno rispettivamente 0,15 punti, 0,06 punti e 1,5 MiB. È un test su un menu statico. Non permette di prevedere gli FPS in missione o la durata della batteria.

### Test precedente con una sola esecuzione

15 dicembre 2026 · Una prova prima e una dopo a 960×544 con audio disattivato. Ogni stato è stato campionato per cinque secondi. Il pannello aperto mostrava i trofei sulla stessa schermata del titolo. L’uso della CPU è misurato per l’intero processo del gioco, con un core logico pari al 100%. Il precedente benchmark della scena usa la CPU dell’intero sistema.

| Stato | CPU prima | CPU dopo | RSS prima (MiB) | RSS dopo (MiB) |
| --- | --- | --- | --- | --- |
| Chiuso | 29,1% | 35,6% | 822,2 | 814,5 |
| Aperto | 46,9% | 34,4% | 862,0 | 817,7 |
| Chiuso di nuovo | 35,0% | 27,5% | 853,4 | 817,7 |

A pannello aperto il consumo di memoria residente è stato inferiore nella seconda prova. A pannello chiuso la prima lettura della CPU è aumentata e l’ultima è diminuita. Queste due brevi prove non bastano a stabilire un risparmio tipico di CPU, un cambiamento degli FPS o un beneficio per l’autonomia.

## Misurazioni del launcher

### Uso delle risorse del launcher

29 dicembre 2026 · Build interne per <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. Questi brevi test confrontano il launcher precedente e quello aggiornato sullo stesso portatile alimentato da rete. <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 ha usato la GPU <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Radeon integrata con <picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Direct3D 11. Entrambe le build hanno usato un’area visibile di 785 × 569 pixel <picture><img src="../../../docs/marks/css3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CSS con scala al 140%. Ogni valore è la mediana di quattro prove, nell’ordine precedente → aggiornata.

| Stato del launcher | CPU (% di un processore logico) | Memoria privata impegnata (MiB) |
| --- | --- | --- |
| Schermata iniziale, musica in riproduzione | 42,22% → 15,61% | 291,5 → 285,3 |
| Schermata iniziale, musica disattivata | 16,47% → 9,60% | 283,5 → 282,3 |
| Informazioni, 2–10 s | 7,12% → 3,80% | 371,9 → 390,4 |
| Informazioni, 12–20 s | 2,73% → 4,39% | 318,2 → 328,9 |
| Finestra ridotta a icona dopo una richiesta ritardata | 1,64% → 0,31% | 294,9 → 261,2 |
| Schermata iniziale, musica di nuovo in riproduzione | 41,67% → 16,62% | 332,0 → 344,9 |
| Informazioni, seconda visita | 1,48% → 1,48% | 340,7 → 314,1 |
| Schermata iniziale, musica nuovamente disattivata | 18,34% → 9,21% | 321,8 → 311,0 |

La mediana di utilizzo della CPU è diminuita in 4 confronti su 4 nella schermata iniziale. La mediana della memoria privata impegnata è aumentata in 3 stati su 8. I conteggi usano le mediane arrotondate della tabella. Le misurazioni includono il primo accesso a Informazioni e un secondo accesso durante la stessa sessione.

In un test separato, il lettore del menu ha chiuso il contesto audio circa 15,0 secondi dopo la disattivazione dell’audio. La posizione di riproduzione ha continuato ad avanzare. Alla riattivazione dell’audio la musica è ripresa vicino alla posizione prevista. La chiusura del contesto audio non garantisce un calo immediato dell’uso di memoria in <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Se una richiesta in sospeso impedisce il primo tentativo, il launcher riprova a sospendere il browser. Nel primo ciclo di riduzione a icona e ripristino, il launcher ha registrato la sospensione di <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 in 0 test su 4 prima della modifica e in 4 su 4 dopo.

<details>
<summary>Intervalli dei campioni e metodo di prova</summary>

| Stato del launcher | Metrica | Intervallo precedente | Intervallo aggiornato |
| --- | --- | --- | --- |
| Schermata iniziale, musica in riproduzione | CPU (%) | 35,73–43,33 | 14,98–16,69 |
| Schermata iniziale, musica in riproduzione | Memoria privata impegnata (MiB) | 290,4–292,3 | 283,9–286,4 |
| Schermata iniziale, musica disattivata | CPU (%) | 14,83–17,64 | 9,05–10,45 |
| Schermata iniziale, musica disattivata | Memoria privata impegnata (MiB) | 281,9–285,8 | 277,7–284,4 |
| Informazioni, 2–10 s | CPU (%) | 5,07–8,58 | 2,73–5,46 |
| Informazioni, 2–10 s | Memoria privata impegnata (MiB) | 309,8–427,4 | 356,9–423,5 |
| Informazioni, 12–20 s | CPU (%) | 1,76–9,17 | 1,76–8,39 |
| Informazioni, 12–20 s | Memoria privata impegnata (MiB) | 298,9–342,7 | 301,1–329,6 |
| Finestra ridotta a icona dopo una richiesta ritardata | CPU (%) | 0,78–2,50 | 0,16–0,78 |
| Finestra ridotta a icona dopo una richiesta ritardata | Memoria privata impegnata (MiB) | 290,1–297,2 | 253,0–269,5 |
| Schermata iniziale, musica di nuovo in riproduzione | CPU (%) | 38,39–43,54 | 15,14–20,12 |
| Schermata iniziale, musica di nuovo in riproduzione | Memoria privata impegnata (MiB) | 307,4–380,4 | 302,7–394,9 |
| Informazioni, seconda visita | CPU (%) | 1,09–4,53 | 0,78–3,28 |
| Informazioni, seconda visita | Memoria privata impegnata (MiB) | 326,8–391,4 | 312,9–316,9 |
| Schermata iniziale, musica nuovamente disattivata | CPU (%) | 15,29–20,76 | 7,34–10,14 |
| Schermata iniziale, musica nuovamente disattivata | Memoria privata impegnata (MiB) | 313,6–331,4 | 307,5–316,4 |

Il test ha usato quattro coppie di prove, con ciascuna build eseguita per prima due volte. Ogni prova ha usato un nuovo profilo locale. Abbiamo misurato per 10 secondi ciascuno stato della schermata iniziale e la finestra ridotta a icona. Al primo accesso a Informazioni abbiamo raccolto due campioni di 8 secondi ciascuno, da 2 a 10 secondi e da 12 a 20 secondi dopo l’apertura della pagina. Il primo campione con musica disattivata è iniziato 17 secondi dopo aver disattivato l’audio del lettore. Per verificare il nuovo tentativo dopo la riduzione a icona, lo script ha programmato una risposta simulata dopo 5,1 secondi. Al ripristino della finestra abbiamo confermato che la richiesta simulata si era conclusa in meno di nove secondi. Il campionamento di 10 secondi è iniziato nove secondi dopo la riduzione a icona.

Dopo un secondo ciclo di riduzione a icona e ripristino, lo script ha misurato altri 10 secondi per ciascuno stato, prima nella schermata iniziale con musica in riproduzione, poi durante la lettura di Informazioni e infine al ritorno alla schermata iniziale con musica disattivata. Le misurazioni sono iniziate ad almeno 95 secondi dall’inizio della sessione. L’ultimo campione è iniziato 18 secondi dopo aver disattivato la musica.

Il primo campionamento nella schermata iniziale è iniziato dopo 16 secondi di riscaldamento. Le statistiche del job di <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows hanno incluso il comando di avvio e i processi discendenti, anche quelli avviati e terminati tra due verifiche. Abbiamo sottratto il tempo di CPU del processo di test. Per la memoria privata impegnata abbiamo sommato ogni secondo i byte privati dei processi figli del comando di avvio e dei loro discendenti, escludendo il processo che eseguiva il comando e quello di test. Abbiamo calcolato la mediana di ogni prova, poi la mediana dei quattro risultati. La memoria privata impegnata è diversa dalla memoria residente. Il campionamento può non rilevare i picchi e i processi di breve durata. Una lettura della CPU arrotondata allo 0,00% non esclude brevi attività. L’uscita audio è rimasta disattivata per tutto il test. Abbiamo controllato lo stato del lettore e la posizione nel brano prima e dopo ogni misurazione nella schermata iniziale, inclusi entrambi i campioni con musica disattivata.

Abbiamo eseguito ciascuna build da una copia separata e verificata su un desktop <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows inattivo per isolare gli input del puntatore. Una finestra sul desktop attivo potrebbe usare le risorse in modo diverso. Le attività in background e l’alimentazione possono influenzare le misurazioni, soprattutto quando gli intervalli si sovrappongono. Questi risultati non permettono di prevedere gli FPS in gioco, l’uso complessivo della CPU o la durata della batteria.

</details>


<details>
<summary>Quanta memoria usa il launcher dopo il passaggio da una pagina all’altra?</summary>

In una prova di carico separata abbiamo avviato ogni build due volte e visitato nove pagine in ciascuna lingua del launcher. Abbiamo espanso tutte le 113 voci di Informazioni prima di tornare alla schermata iniziale. Abbiamo usato lo stesso PC e ridotto le animazioni in entrambe le build. Non abbiamo forzato la garbage collection.

| Momento del campionamento | Launcher precedente (MiB) | Launcher aggiornato (MiB) |
| --- | ---: | ---: |
| Dopo 72 visite alle pagine | 1,050,5–1,051,0 | 1,076,2–1,098,5 |
| Dopo 30 secondi nella schermata iniziale | 539,1–551,9 | 548,8–556,6 |
| Dopo altri 30 secondi con la finestra ridotta a icona | 422,8–431,1 | 402,7–410,9 |
| 10 secondi dopo aver ripristinato la finestra | 468,1–477,0 | 475,6–481,8 |

Ogni intervallo riporta due osservazioni della memoria privata impegnata dai processi del launcher, incluso <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2. Questa misura è diversa sia dall’uso della RAM fisica sia da quello della memoria video. Entrambe le build hanno liberato memoria al ritorno alla schermata iniziale. La build aggiornata ne ha usata di più subito dopo la navigazione e di meno con la finestra ridotta a icona. Questi controlli brevi non permettono di stabilire il consumo di picco o di escludere una perdita di memoria.

</details>

### Cosa resta attivo dopo aver premuto Gioca

Build precedente per <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Questo test ha misurato la memoria residente. Ha incluso i processi del browser con il launcher aperto e la sola shell rimasta attiva durante la partita.

| Stato | Processi inclusi | Memoria residente | CPU | GPU |
| --- | --- | --- | --- | --- |
| Schermata iniziale visibile | Shell e sei processi <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 | 388,5 MiB | 0,36% | 0,07% |
| Passaggi animati tra schede | Stessi sette processi | 486,0 MiB | 2,54% | 3,56% |
| Finestra ridotta a icona dopo la navigazione | Stessi sette processi | 206,5 MiB | 0,03% | 0,00% |
| In gioco | Solo shell, 12 campioni | 24,8–25,9 MiB | — | — |
| Allenamento offline | Solo shell, 11 campioni | 16,4–17,6 MiB | — | — |

Ciascuna delle prime tre righe copre un intervallo di campionamento. Il test di navigazione ha alternato Audio, Trofei, Comandi e Schermo. In una prova di avvio separata i processi del browser sono terminati all’avvio del gioco. Le ultime due righe escludono il gioco e il processo ausiliario. Un trattino indica che non è stato registrato alcun valore. Sommando i working set si possono contare più volte le pagine condivise. Questi valori non permettono di stabilire un requisito minimo di RAM.

### Contenuti della guida

In una build precedente il caricamento su richiesta di quattro immagini della guida ha ridotto il documento iniziale del launcher da 4.107.148 a 3.489.252 byte. In sette campioni isolati di <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 con la stessa lingua, la mediana del tempo di creazione dei contenuti della guida è passata da 25,5 a 10,6 ms. Queste misurazioni escludono il disegno a schermo e non misurano il tempo di avvio complessivo del launcher. I testi integrali delle licenze restano consultabili tramite la ricerca.

Un’altra build ha ridotto il documento iniziale a 3.235.749 byte eliminando fotogrammi dimostrativi inutilizzati. Nell’anteprima del 29 dicembre occupa 3.872.216 byte. Include la guida ampliata, le traduzioni aggiornate, il profilo dello sviluppatore e la bacheca dei sostenitori. Le precedenti misurazioni dei tempi non coprono queste modifiche.

## Archiviazione locale

**Vuoi importare il gioco?** [Controlla prima lo spazio temporaneo](Installation.md#verifica-dello-spazio-necessario-per-larchivio). I valori seguenti descrivono una libreria esistente.

Dimensioni logiche dei file in MiB, rilevate il 15 dicembre in una libreria di sviluppo. Le righe possono includere dati di lavoro e contenuti sovrapposti. La grande cartella di lavoro di PCSB00232 è specifica di questa libreria. I valori non indicano le dimensioni del download né i requisiti minimi di spazio su disco.

| Edizione | Base | Patch | Gioco preparato con aggiornamento |
|---|---|---|---|
| PCSB00213 | 2286,6 | 425,1 | 2425,8 |
| PCSB00232 | 3629,1 | 363,4 | 6410,3 |
| PCSE00097 | 2239,6 | 380,2 | 2378,6 |
| PCSG00135 | 2201,8 | 345,8 | 2341,5 |

L’anteprima interna del 29 dicembre contiene 1.141 file per una dimensione logica complessiva di circa 2,28 GiB. Comprende sei runtime del gioco e circa 1,42 GiB di risorse web del launcher, per la maggior parte caricate su richiesta. Devi fornire separatamente i dati originali del gioco e il software di sistema di <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita. Il totale riguarda solo la cartella di anteprima. Per caricare i profili e preparare il gioco, il launcher interno richiede anche file di supporto esterni a quella cartella. Prevedi spazio aggiuntivo per l’archivio originale, l’estrazione temporanea, il firmware, le cache degli shader e i backup. I collegamenti fisici possono ridurre lo spazio occupato su disco.

## Rete e test ripetibili

Una volta preparato, il gioco viene eseguito in locale sul tuo PC senza un server dedicato di <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified. Il launcher può scaricare il software di sistema da <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony e recuperare l’[elenco dei sostenitori](TECHNOLOGY.md#dati-locali-e-accesso-alla-rete) da <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Gist. Questa build non ha un repository di aggiornamenti configurato. Le guide esterne si aprono nel browser. Il [multigiocatore](ROADMAP.md#multigiocatore) è previsto, ma non ha una data di uscita confermata. Non sono disponibili misurazioni delle risorse dei server.

Annota ID del titolo, patch, build, driver, risoluzione, limite FPS, VSync e modalità di alimentazione. Prepara la cache degli shader ed esegui due volte lo stesso percorso. A 30 FPS hai 33,3 ms per fotogramma, a 60 FPS circa 16,7 ms. Cambia una sola impostazione per confronto. Usa il modulo di segnalazione nella guida della comunità.

---

[Primi passi](../README.md#primi-passi) · [Confronta le impostazioni grafiche](PLAYER.md#grafica-e-prestazioni) · [Condividi le misurazioni](Community.md)

---

<sub>[↑ Torna ai test](README.md#test) · [Tutte le guide](README.md) · [Ricevere assistenza](../SUPPORT.md#soluzioni-per-sintomo)</sub>
