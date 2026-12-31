# Guida del giocatore

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Seleziona una lingua</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/PLAYER.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/PLAYER.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/PLAYER.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/PLAYER.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/PLAYER.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="PLAYER.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/PLAYER.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/PLAYER.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#primi-passi"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Tutte le guide</a> › <a href="README.md#impostazioni-del-giocatore">🎛️ Impostazioni del giocatore</a></sub></p>

**La versione 0.0.2 è in fase di sviluppo. L’ultima versione disponibile per Windows x64 è la 0.0.1.**<br>
🛠️ [Codice sorgente e compilazione](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Argomenti correlati nel launcher</strong></summary>

Apri le informazioni nel launcher e scegli una sezione oppure usa i link qui sotto per leggere gli stessi argomenti qui.

- 🎮 **<a href="../../../docs/guide/it.md#04-impostazioni-di-gioco-su-pc">04 Impostazioni di gioco su PC</a>** — <a href="../../../docs/guide/it.md#impostazioni-di-gioco-su-pc">Impostazioni di gioco su PC</a> · <a href="../../../docs/guide/it.md#tastiera-mouse-e-indicazioni-a-schermo">Tastiera, mouse e indicazioni a schermo</a> · <a href="../../../docs/guide/it.md#controller-levette-movimento-e-vibrazione">Controller, levette, movimento e vibrazione</a> · <a href="../../../docs/guide/it.md#editor-dellhud-preferiti-e-preimpostazioni">Editor dell’HUD, preferiti e preimpostazioni</a>
- 🎛️ **<a href="../../../docs/guide/it.md#05-pannello-e-impostazioni-in-gioco">05 Pannello e impostazioni in gioco</a>** — <a href="../../../docs/guide/it.md#aprire-e-ridimensionare-loverlay">Aprire e ridimensionare l’overlay</a>

</details>

<sub>Queste impostazioni si applicano alla build per <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows. [Controlla la disponibilità per piattaforma](Installation.md#piattaforme) o [cerca un’impostazione per parola chiave](Settings.csv).</sub>

[Overlay](#overlay-in-gioco) · [Grafica](#grafica-e-prestazioni) · [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR](#amd-fsr) · [HUD](#editor-dellhud) · [Audio](#audio-e-sincronizzazione) · [Musica del menu](#musica-del-menu) · [Comandi](#comandi) · [Profili e trofei](Profiles.md)

| Obiettivo | Dove andare |
| --- | --- |
| 🎛️ Impostazioni iniziali | Il gioco si avvia a schermo intero con sincronizzazione verticale attiva, un limite di 60 FPS, un campo visivo di 90° e una scala di rendering di 2×. I quattro livelli del volume sono al 100%. Il dispositivo di input viene selezionato automaticamente. La scala dei sottotitoli dell’HUD è impostata al 65%.<br>[Primo avvio e personalizzazione](Installation.md#primo-avvio-e-personalizzazione) |
| 🎛️ Cambiare la scorciatoia dell’overlay | **Comandi → Pulsante per mostrare o nascondere l’overlay → Apri / chiudi** · [Verifica l’assegnazione](#se-la-scorciatoia-smette-di-funzionare) |
| 📈 Mostrare i tempi per fotogramma | **Grafica → Monitoraggio** nel launcher o Schermo → Monitoraggio nell’overlay · Seleziona Cadenza dei fotogrammi. |
| 🖥️ Confrontare due preimpostazioni dell’immagine | **Grafica** · Scegli una scena e trascina il divisore. Aumenta lo zoom per esaminare lo stesso dettaglio da entrambi i lati. |
| 🧩 Spostare un elemento dell’HUD | [Editor dell’HUD](#editor-dellhud) · Seleziona la modalità e la scena prima di modificare il layout. |
| ⌨️ Spostarsi nel menu principale | Usa Su o Giù per selezionare una voce del menu. Se passi il puntatore sul profilo si apre il pannello dell’account. Il pulsante di conferma del controller continua ad aprire la voce selezionata. Per spostarti nel pannello, porta il focus al suo interno. |
| 🌐 Cambiare la lingua del launcher | Apri il menu del profilo nella schermata iniziale. Scegli una lingua o usa la freccia per visualizzarle tutte e otto. La scelta vale per il profilo attivo. [Cambia la lingua del gioco separatamente](Editions.md#quale-impostazione-della-lingua-devo-cambiare). |

## Cercare nella guida del launcher

Apri Informazioni nella schermata iniziale. La guida contiene 88 argomenti di assistenza e 25 avvisi sui componenti. [Sfogliali nell’ordine del launcher](Information.md). Puoi cercarli offline. Per aprire il link a un sito web serve una connessione a Internet.

🔎 [Schermo](#schermo-frequenza-dei-fotogrammi-e-campo-visivo) · [Audio](#audio-campioni-e-sincronizzazione) · [Comandi](#comandi) · [Gioca è bloccato?](../SUPPORT.md#perché-il-pulsante-gioca-è-bloccato)

| Per… | Nella casella di ricerca |
| --- | --- |
| Cercare un’impostazione | Inserisci alcune parole del titolo o della descrizione. Ogni risultato contiene tutte le parole in qualsiasi ordine. Nell’interfaccia inglese prova `audio delay`. |
| Scorrere più risultati | Premi <kbd>Enter</kbd> per il risultato successivo o <kbd>Shift</kbd> + <kbd>Enter</kbd> per quello precedente. Puoi anche usare le frecce a schermo. L’elenco si scorre in ciclo in entrambe le direzioni. |
| Torna agli argomenti che hai aperto | Svuota la casella di ricerca o scegli Indice. La guida ripristina le sezioni che erano aperte prima della ricerca. |

La ricerca usa la lingua selezionata nel launcher. I [testi delle licenze](Notices.md) restano nelle lingue originali. Se un termine tradotto non dà risultati in un avviso, prova il nome del componente, ad esempio `zlib`.

## Impostazioni del gioco

### Overlay in gioco

**L’overlay non mette in pausa la partita.** Se necessario, mettila in pausa prima. Trascina il bordo destro per regolare le dimensioni del pannello dal 70% al 140%. Fai doppio clic sul bordo per tornare al 100%. La scala dell’HUD rimane indipendente.

**Comandi → Pulsante per mostrare o nascondere l’overlay → Apri / chiudi**

Scegli un tasto o un pulsante del controller per aprire e chiudere l’overlay. Le assegnazioni per tastiera, controller standard e controller personalizzato vengono salvate separatamente per ogni profilo.

I pulsanti del mouse, la rotellina e gli assi delle levette non possono aprire o chiudere l’overlay. Le modifiche effettuate nell’overlay vengono salvate subito nel profilo attivo. Quando esci dal pannello delle impostazioni del launcher, scegli Salva per conservare le modifiche o Annulla per scartare tutte le modifiche in sospeso.

| Comandi dell’overlay | Gioco 1.00 | Gioco 1.02 |
| --- | :---: | :---: |
| Schermo e uscita audio, colore, volume generale e ritardo audio | ✓ | ✓ |
| Campo visivo e livelli audio individuali | — | ✓ |

Scegli nel launcher la GPU per il rendering prima di avviare il gioco.

| Vista di monitoraggio | Quando usarla |
| --- | --- |
| FPS | Mantieni visibile un piccolo contatore durante la partita. |
| Compatto | Controlla la regolarità dei fotogrammi senza coprire gran parte dell’HUD. |
| Cadenza dei fotogrammi | Cerca eventuali picchi quando il movimento sembra irregolare. |
| Sistema | Confronta l’uso delle risorse mentre modifichi le impostazioni grafiche. |
| Dettagliato | Esamina insieme tempi e prestazioni in una scena ripetibile. |

Seleziona Disattivato per nascondere il monitoraggio. Posizione e scala del pannello vengono salvate nel profilo.

### Grafica e prestazioni

| Se cambi… | Mantieni invariati | Osserva… |
| --- | --- | --- |
| 🖥️ Dimensioni della finestra | Scala di rendering | Menu tagliati o spostamenti dell’HUD rispetto ai bordi |
| 🔍 Risoluzione di rendering | Dimensioni della finestra e inquadratura | Livello di dettaglio della scena 3D e variazioni del tempo per fotogramma |
| 🎛️ Larghezza dell’overlay | Dimensioni della finestra e scala di rendering | A capo del testo nell’overlay |

In una [segnalazione grafica](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml) indica sia le dimensioni dell’immagine in uscita in pixel sia la scala di rendering. Le sole dimensioni di una schermata non rivelano la risoluzione di rendering interna.

[Verificare una scena sfocata o un HUD tagliato](../SUPPORT.md#verifiche-visive) · [Confronta due prove](Comparison.md#confronta-due-prove)

Regola le [preimpostazioni colore](#preimpostazioni-colore) in Schermo. Usa Grafica per confrontare la qualità del rendering e monitorare i tempi per fotogramma.

Regola le dimensioni dell’indicatore delle prestazioni tra il 75% e il 150%. Questa impostazione è indipendente dalla larghezza dell’overlay. Per confrontare i tempi per fotogramma, ripeti due volte un percorso dopo aver preparato gli shader, mantenendo invariati la modalità di alimentazione e VSync. Riduci la risoluzione di rendering di un livello e ripeti la prova prima di modificare l’antialiasing.

Usa una scena come riferimento. Imposta prima la frequenza dei fotogrammi desiderata e la modalità della finestra. Modifica risoluzione, filtraggio e antialiasing uno alla volta. A 30 FPS hai circa 33,3 ms per fotogramma, a 60 FPS circa 16,7 ms. Il launcher mostra valori di esempio per posizionare l’indicatore. Misura le prestazioni effettive in una missione.

**Grafica** offre cinque preimpostazioni di qualità e la modalità Personalizzato. Il contorno e il titolo identificano la preimpostazione attiva. Scegli una scena e due opzioni sopra l’immagine, poi trascina il divisore sullo stesso dettaglio con uno zoom di 2× o 4×. L’anteprima non modifica le impostazioni attive. Salva quelle che vuoi usare in gioco.

| Impostazione | Cosa cercare |
| --- | --- |
| Dispositivo di rendering | La modalità automatica privilegia la GPU più potente. Puoi anche scegliere la GPU integrata o dedicata. Se disponibile, usa <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SwiftShader per la diagnostica del rendering su CPU. Scegli il monitor separatamente in «Schermo». |
| Ombre | **Minimo** e Basso usano mappe delle ombre da 1024 × 1024. Basso ammorbidisce i bordi. Medio usa 2048 × 2048 e Massimo 3072 × 3072. |
| Texture e modelli | La versione 1.02 aggiunge cinque livelli di dettaglio per ciascuna voce. Questi comandi non sono disponibili nella 1.00. |
| Filtraggio anisotropico | Confronta le superfici del pavimento in lontananza dalla stessa angolazione. Il filtraggio arriva fino a 16× e si può regolare indipendentemente da <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA e <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS | Con <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR disattivato, confronta i livelli <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA da 1 a 4 sui bordi sottili. Riduci la nitidezza <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS se compaiono aloni luminosi. Portala a zero per disattivarla. |

**Un confronto pratico.** Scegli una scena salvata con angoli bui e cielo luminoso. Sposta il divisore di confronto mentre regoli gamma, ombre e alte luci. Poi esamina i bordi sottili con <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA e aumenta la nitidezza solo quanto basta. Controlla il movimento in una missione con VSync e la vista dei tempi per fotogramma. L’anteprima aiuta a valutare colore e composizione, mentre il pannello in gioco mostra i tempi effettivi.

### Preimpostazioni colore

In Schermo usa Originale come riferimento. Ogni profilo può memorizzare fino a cinque preimpostazioni con nome. Quando cambi la lingua del launcher, i nomi restano come li hai inseriti. Un nome può occupare fino a 64 byte in UTF-8. Le lettere accentate e alcuni altri caratteri richiedono più di un byte.

| Per… | Scegli… |
| --- | --- |
| Conservare una nuova preimpostazione o una modifica a una esistente | **Salva** nella barra degli strumenti o nella [finestra di conferma all’uscita](#salva-annulla-e-ripristina). |
| Annullare il cambio di nome mantenendo la regolazione della tinta appena effettuata | **Annulla** una volta. Se selezioni di nuovo Annulla, ripristini anche la tinta precedente. |
| Uscire senza conservare una nuova preimpostazione | **Annulla** nella finestra di conferma all’uscita. Uno slot usato solo dalla preimpostazione scartata torna disponibile. |
| Ripristinare le impostazioni predefinite dello schermo | **Ripristina** nella barra degli strumenti. Le preimpostazioni già salvate restano disponibili. |

Se il launcher non riesce ad annullare una modifica, controlla il profilo attivo e riapri Schermo prima di apportare altre modifiche. Confronta il nome e i colori memorizzati con quelli previsti. Una modifica più recente potrebbe aver interessato la stessa preimpostazione.

### AMD FSR

**Grafica → <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR** è inizialmente disattivato. Attivandolo si seleziona Native AA. Scegli [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR 3.1.6](https://gpuopen.com/fidelityfx-super-resolution-3/) o [FSR 2.3.4](https://gpuopen.com/fidelityfx-superresolution-2/). Entrambi usano i fotogrammi precedenti per ricostruire l’immagine. Questa build non genera fotogrammi intermedi.

| Modalità | Percentuale approssimativa di pixel della scena renderizzati prima della ricostruzione |
| --- | ---: |
| Native AA | 100% |
| Qualità | 44% |
| Bilanciato | 35% |
| Prestazioni | 25% |

Le dimensioni dell’immagine in uscita non cambiano. Le percentuali si riferiscono al numero di pixel. I tempi per fotogramma dipendono da scena, CPU e GPU. Se gli oggetti in movimento lasciano scie, prova Qualità o Native AA oppure disattiva <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR.

- Per regolare separatamente <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA e <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS devi disattivare <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR. Il filtraggio anisotropico rimane disponibile in entrambi i casi. Cambiando preimpostazione grafica mantieni le impostazioni di <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR.
- Se il launcher richiede una versione di <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR, scegline una anche se l’effetto è disattivato. Salva e verifica che gli shader siano pronti.
- Dopo aver cambiato monitor o dispositivo di rendering, verifica lo stato degli shader e ripeti la preparazione solo se richiesto. Cambiare soltanto l’uscita audio non richiede la preparazione degli shader.

[Verifica un problema grafico](../SUPPORT.md#verifiche-visive) · [Avvisi sui componenti](Notices.md#interfaccia-audio-input-e-rendering)

### Editor dell’HUD

Scegli Operazioni, Prove a tempo oppure Ostili, poi seleziona una scena. Trascina un elemento sull’anteprima e usa la griglia per posizionarlo con precisione. Confronta entrambi i layout prima di salvare una preimpostazione. Cambiare anteprima non sblocca una missione.

La stella aggiunge un elemento ai preferiti. L’occhio ne controlla la visibilità. Un’indicazione abilitata compare solo se si verifica l’evento di gioco corrispondente. Lascia spazio per le etichette più lunghe e le icone dei comandi quando cambi lingua o dispositivo. Il launcher traduce i nomi delle preimpostazioni integrate. I nomi delle tue preimpostazioni dell’HUD restano come li hai inseriti.

### Audio e sincronizzazione

Usa il volume generale per l’intero mix. Regola separatamente dialoghi, effetti e musica. Nei nuovi profili il volume generale parte dal 100%. Il launcher mantiene il valore salvato nei profili esistenti. Se l’audio cambia solo in una scena, controlla se si tratta di un filmato con una traccia audio già mixata.

Il launcher riproduce un esempio vocale in russo nell’interfaccia russa e in inglese nelle altre sette lingue. Il gioco usa i dialoghi disponibili per l’edizione e la lingua del gioco selezionate.

#### Musica del menu

La schermata iniziale ha un lettore separato per Black Standard di <picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC. Il suo volume è indipendente da quello della musica del gioco. Se il lettore scompare, torna alla schermata iniziale, chiudi il menu del profilo e ingrandisci la finestra. La riproduzione può continuare anche quando i comandi sono nascosti.

| Comando | Azione |
| --- | --- |
| Disco | Metti in pausa o riprendi la riproduzione. Se il caricamento fallisce, seleziona di nuovo il disco per riprovare dall’ultima posizione. |
| Forma d'onda | Fai clic o trascina per spostarti nel brano. Su uno schermo tattile trascina con un dito e sollevalo per terminare. Un secondo tocco dovrebbe lasciare ferma l’anteprima. |
| Tastiera o controller | Dal pulsante del disco premi <kbd>Tab</kbd> per selezionare la forma d’onda. Usa ← o → per spostarti di un secondo alla volta. Con il controller, seleziona la forma d’onda e premi Conferma. Premi sinistra o destra sulla croce direzionale per spostarti nel brano, poi Conferma o Indietro per terminare. |
| Altoparlante | Disattiva o riattiva l’audio. La traccia continua ad avanzare anche quando l’audio è disattivato. |
| Volume | Trascina il cursore o usa la rotellina sul comando. |

La musica del menu sfuma quando apri Audio, riduci a icona il launcher o avvii il gioco. Se il launcher è silenzioso ma senti l’audio in missione, controlla prima il lettore e il mixer volume di <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Per problemi con i dialoghi o i filmati consulta [Audio e filmati](../SUPPORT.md#audio-e-filmati).

#### Correzione ritardo audio

Se lo sfasamento è costante, usa Audio → Correzione ritardo audio. Il launcher offre valori da −100 a +100 ms a intervalli di 1 ms. Anche a 0 ms il gioco regola automaticamente la sincronizzazione.

| Cosa noti | Cosa provare |
| --- | --- |
| Senti il suono prima del movimento corrispondente | Aumenta il valore per ritardare il suono. |
| Vedi il movimento prima di sentire il suono | Riduci il valore per diminuire il ritardo aggiunto. |
| Lo sfasamento aumenta o l’audio si interrompe | Lascia il valore invariato e [controlla se l’audio si sfasa progressivamente o si interrompe](../SUPPORT.md#audio-e-filmati). |

Annota il valore originale. Apporta una piccola modifica, seleziona Salva nel launcher e riprova lo stesso punto con la stessa uscita. Se non migliora, ripristina il valore originale. Controlla di nuovo quando passi dagli altoparlanti alle cuffie o viceversa.

[Verifica audio e sincronizzazione](../SUPPORT.md#audio-e-filmati) · [Segnala un problema di riproduzione](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml)

## Comandi

[Verifica rilevamento, assegnazioni e indicazioni a schermo](../SUPPORT.md#verifiche-dei-dispositivi-di-input) · [Input doppi o indicazioni a schermo che cambiano](../SUPPORT.md#input-doppi-e-indicazioni-a-schermo-che-cambiano) · [Che cosa è stato testato](#comandi-nella-versione-001)

| Input | Comportamento |
| --- | --- |
| Tastiera e mouse | Assegna le azioni ai tasti, ai pulsanti del mouse o alla rotazione della rotellina. Entrambi i sensi di scorrimento usano la stessa assegnazione. Il clic centrale è un comando separato. |
| Controller | Scegli i simboli <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station, <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box o <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console. Verifica il dispositivo rilevato prima di regolare le levette o la vibrazione. |
| Auto | Le indicazioni seguono il dispositivo attivo. I movimenti da tastiera e controller non si sommano. |

I nomi dei layout descrivono le indicazioni a schermo. Non possono aggiungere sensori o vibrazione a un dispositivo. Per saltare un filmato tieni premuto il pulsante indicato finché l’anello si riempie. Se lo rilasci prima, il conto alla rovescia si annulla.

## Comandi nella versione 0.0.1

| Input | Comportamento osservato |
| --- | --- |
| Tastiera e mouse | Usati durante la sessione dell’operazione 1 |
| <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense | Rilevato in una prova su <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. [Verifica un problema con i comandi](../SUPPORT.md#verifiche-del-controller) |

> ✅ **Verificato dallo sviluppatore** · La vibrazione ha funzionato sui controller provati dallo sviluppatore. La risposta può variare in base al produttore, al modello e alla revisione del controller, al driver e al tipo di connessione.

<details><summary>Quali funzioni di <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense sono state testate?</summary>

In una prova in modalità finestra il 12 dicembre 2026, <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL ha segnalato il supporto per touchpad, giroscopio e vibrazione su un controller <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense collegato. Il gioco ha usato eventi programmati in modalità controller.

| Segnale | Riscontri | Cosa non è stato verificato in questa prova |
| --- | --- | --- |
| Connessione | <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows ha identificato un <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense Wireless Controller | Il nome da solo non distingue una connessione USB da una <picture><img src="../../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth |
| Vibrazione | <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL ha accettato dieci comandi di output | Sensazione percepita dal giocatore, intensità e tempi di risposta |
| Sensori | <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL ha segnalato un giroscopio e un touchpad | Precisione del rilevamento dei movimenti e gesti sul touchpad durante la partita |

Per un aggiornamento utile indica la connessione usata e la risposta osservata. [Controlla le segnalazioni esistenti](../SUPPORT.md#verifiche-del-controller).

</details>

Questi comandi si riferiscono alla build e potrebbero cambiare. Il risultato della prova con il controller non dimostra l’equivalenza di tutte le funzioni.

## Profili e audio

I test hanno usato un profilo locale separato. Campo visivo, volume e impostazioni dello schermo sono stati modificati in gioco e verificati nel launcher. I nuovi valori impostati nel launcher sono stati poi controllati dopo il riavvio. Le registrazioni audio hanno permesso di verificare separatamente musica del menu, effetti e dialoghi.

## Se la scorciatoia smette di funzionare

1. Controlla l’avatar e il nome del profilo attivo nel launcher.
2. In Comandi scegli il tasto o il pulsante del controller che apre e chiude l’overlay.
3. Avvia il gioco e controlla l’indicazione a schermo. L’indicazione scompare automaticamente. Il contatore degli FPS può restare visibile anche dopo la sua scomparsa.
4. Se l’indicazione è errata, confronta il layout dei pulsanti selezionato con il dispositivo rilevato. Il layout cambia i simboli, l’assegnazione cambia il comando da usare.

## Guida di riferimento del launcher

<details open><summary><strong>🎛️ Usare l'overlay in una missione</strong></summary>

#### Aprire e ridimensionare l’overlay

<p>All’avvio del gioco cerca l’indicazione dell’overlay. Mostra il tasto o il pulsante assegnato al dispositivo di input attuale. Usalo per aprire l’overlay e premilo di nuovo per chiuderlo. Le cinque schede sono Trofei, Schermo, Audio, Comandi e Trucchi.</p>

<p>Il gioco continua mentre il pannello è aperto. Se necessario, metti prima il gioco in pausa. L’intestazione mostra l’avatar, il nome giocatore, la lingua e il dispositivo di input attivo.</p>

<p>Trascina il bordo destro per regolare la scala del pannello dal 70% al 140%. Fai doppio clic sullo stesso bordo per tornare al 100%. Le dimensioni dell’HUD restano invariate.</p>

<p>In finestra e Schermo intero cambiano la modalità di visualizzazione. Esci dal gioco richiede una conferma. Potresti perdere i progressi non salvati. Usa la rotellina sul contenuto della scheda per scorrere. Fai clic su un titolo con una freccia per espandere o comprimere la sezione. Prova Schermo → Monitoraggio.</p>

#### Schermo, audio e monitoraggio durante la partita

<p>Le modifiche nell’overlay si applicano subito e vengono salvate nel profilo attivo. Dopo l’uscita, apri lo stesso profilo nel launcher. Non occorre salvare separatamente.</p>

<p>Nell’overlay usa Schermo per la calibrazione e il monitoraggio. Nella versione 1.02 puoi regolare qui anche il campo visivo. Nel launcher trovi Monitoraggio in Grafica. Scegli la GPU per il rendering nel launcher prima di avviare il gioco.</p>

<p>Nell’overlay, Audio regola l’uscita, il volume generale e il ritardo. La versione 1.02 aggiunge i livelli dei singoli canali. Nel launcher apri Audio e seleziona l’altoparlante per provare un canale. Ripristina agisce solo su quella impostazione. Il volume generale predefinito è al 100%. Se fatichi a sentire le voci, abbassa prima la musica o gli effetti.</p>

<p><strong>Hai collegato un monitor o le cuffie durante la partita?</strong> Apri Schermo o Audio e seleziona le frecce circolari accanto all’elenco dei dispositivi. Passa il puntatore su una riga per vedere il nome completo, poi seleziona il dispositivo. La scelta viene salvata nel profilo usato per avviare il gioco.</p>

#### Verificare le modifiche durante la partita

<p>Scegli un punto sicuro. Il gioco continua mentre il pannello è aperto. Modifica un solo valore, chiudi il pannello con il comando assegnato e confronta il risultato nella stessa scena.</p>

<p>Per provare l’audio scegli una scena con dialoghi e musica. Controlla il volume generale prima di regolare i singoli canali. Confronta i dettagli nelle ombre e nelle alte luci senza cambiare il campo visivo.</p>

<p>Torna allo stesso profilo nel launcher. Se i valori non corrispondono, verifica se hai salvato le modifiche nel menu e se il ripristino di un backup ha riportato le impostazioni ai valori precedenti.</p>

#### Salva, annulla e ripristina

<p>Nella barra degli strumenti del launcher, «Annulla» agisce solo sull’ultima modifica. «Ripristina» riporta l’intera sezione ai valori predefiniti. Per ripristinare un solo valore, usa l’icona di ripristino accanto a quel valore, se presente.</p>

<p>La finestra «Salvare le modifiche?» non ha limiti di tempo. Scegli Salva per mantenere le modifiche o Annulla per ripristinare le impostazioni precedenti e lasciare la pagina. Premi <kbd>Esc</kbd> o usa Indietro sul controller per restare nella pagina. Se stavi inserendo un numero, il cursore torna nel campo per permetterti di continuare.</p>

<p>In Trucchi distingui gli interruttori degli effetti dalle modifiche ai progressi. Prima di modificare un risultato, verifica il profilo attivo e attendi che il pulsante di conferma sia disponibile. Esporta il profilo prima di fare esperimenti.</p>
</details>

<details open><summary><strong>🖥️ Schermo, grafica e tempi per fotogramma</strong></summary>

#### Schermo, frequenza dei fotogrammi e campo visivo

<p><strong>Finestra di gioco.</strong> La modalità a schermo intero cambia il modo in cui viene visualizzato il gioco. Auto segue lo schermo principale di <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows durante la partita. Seleziona un monitor per nome per continuare a usarlo. L’elenco mostra proporzioni, risoluzione e frequenza di aggiornamento. La frequenza in Hz indica quante volte si aggiorna lo schermo, mentre gli fps misurano i fotogrammi prodotti dal gioco al secondo. Un monitor a 144 Hz non aumenta automaticamente un limite di 60 fps.</p>

<p><strong>Frequenza dei fotogrammi e sincronizzazione.</strong> L’obiettivo originale era di 30 fps. A 60 fps il sistema deve preparare i fotogrammi più spesso. La sincronizzazione verticale coordina la presentazione dei fotogrammi con la frequenza di aggiornamento dello schermo e può influire sulla latenza dei comandi.</p>

<p><strong>Campo visivo.</strong> Confronta l’angolo di visuale originale con quello scelto nella stessa scena. Un campo visivo più ampio mostra una parte maggiore dell’ambiente e fa sembrare più piccolo l’oggetto al centro. Prova sia al chiuso sia all’aperto.</p>

<p><strong>Calibrazione.</strong> Scegli un fotogramma con ombre e luci. Sposta il divisore per vedere dove si perdono i dettagli. L’anteprima aiuta a regolare l’immagine, ma non misura le caratteristiche dello schermo.</p>

#### Grafica, filtraggio e nitidezza

<p>Scegli il <a href="#grafica-e-prestazioni">dispositivo di rendering e la preimpostazione di qualità</a> separatamente dallo schermo. Inizia con Auto. La versione 1.02 aggiunge cinque livelli di dettaglio per le texture e altrettanti per i modelli. Per la ricostruzione temporale consulta <a href="#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR</a>.</p>

<p><strong>Risoluzione interna.</strong> Il gioco esegue il rendering della scena alla risoluzione selezionata e mostra il risultato nella finestra. Aumentare la risoluzione può migliorare i dettagli più fini e aumentare il carico sulla GPU. Se cambi la scala, potrebbe essere necessario preparare di nuovo gli shader.</p>

<p><strong>Filtraggio e antialiasing.</strong> Per valutare il filtro anisotropico, osserva le texture del terreno in lontananza. Il livello di <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a> regola il trattamento dei bordi ad alto contrasto nell’immagine renderizzata. Controlla le linee sottili e le diagonali. Il livello di <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA non è un moltiplicatore della risoluzione.</p>

<p><a href="https://gpuopen.com/fidelityfx-cas/"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX</a> (Nitidezza). Il filtro usa l’algoritmo <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS, che regola la nitidezza in base al contrasto. Confronta le due metà dello stesso fotogramma. Se compaiono aloni luminosi o rumore, riduci il valore. La nitidezza accentua i bordi esistenti e non può recuperare dettagli mancanti nelle texture.</p>

<p>Puoi disattivare il filtraggio o impostarlo su 2×, 4×, 8× o 16×. Con <a href="#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR</a> disattivato, scegli un livello <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA da 1 a 4 oppure disattivalo. Una nitidezza dello 0% disattiva <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS. La qualità delle ombre si regola separatamente.</p>

#### Scelta delle impostazioni dell'immagine

<p><strong>Ordine consigliato.</strong> Controlla prima le impostazioni della finestra e gli FPS desiderati. Misura il tempo per fotogramma nella stessa scena. Regola separatamente risoluzione interna, filtraggio e <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a>, poi la nitidezza. Così distinguerai le variazioni di dettaglio da quelle del contrasto dei bordi.</p>

<p><strong>Come funziona <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA.</strong> L’algoritmo rileva i bordi dalle differenze di luminanza, poi usa i bordi vicini e le tabelle di consultazione per calcolare i pesi di miscelazione. Il passaggio finale combina i pixel vicini secondo questi pesi. Un forte aumento della nitidezza applicato in seguito può accentuare di nuovo i bordi.</p>

<p><strong>Limiti di confronto.</strong> L’anteprima permette di esaminare i dettagli di un’immagine fissa. Avvia un livello per valutare il movimento, la latenza e gli eventuali rallentamenti. I valori nell’anteprima sono esempi e non misurano le prestazioni del tuo PC.</p>

#### Monitoraggio e interpretazione delle metriche

<p><strong>Scegliere una vista.</strong> Usa «Solo FPS» per tenere il contatore sempre visibile. La vista compatta mostra anche la regolarità dei fotogrammi. Le viste di sistema e di dettaglio consentono di confrontare il carico e i tempi di elaborazione. Il grafico «Cadenza dei fotogrammi» mostra come varia il tempo per fotogramma.</p>

<p><strong>Interpretazione dei valori.</strong> A 60 FPS costanti ogni fotogramma dura circa 16,7 ms, a 30 FPS circa 33,3 ms. I picchi indicano fotogrammi che richiedono più tempo. Il valore 1% low aiuta a individuare cali occasionali che la media può nascondere.</p>

<p><strong>Anteprima e misurazione.</strong> Il launcher mostra valori di esempio per aiutarti a regolare posizione e dimensioni. Le misurazioni effettive compaiono durante la partita. Confronta la stessa scena in condizioni simili e modifica un’impostazione alla volta.</p>

<p>Se il contatore copre la minimappa, apri «Schermo» nell’overlay. In «Monitoraggio» regola la posizione orizzontale e verticale o imposta la dimensione tra il 75% e il 150%. Seleziona «Disattivato» per nasconderlo.</p>
</details>

<details open><summary><strong>🔊 Canali e impostazioni audio per profilo</strong></summary>

#### Audio, campioni e sincronizzazione

<p><strong>Uscita.</strong> Auto segue l’uscita predefinita di <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows durante il gioco. Se collegando le cuffie cambia l’uscita predefinita, l’audio passa alle cuffie senza riavvio. L’icona mostra il tipo di dispositivo. Per continuare a usare un’uscita specifica, sceglila per nome. Usa le frecce per aggiornare l’elenco.</p>

<p><strong>Livelli di volume.</strong> Il volume generale regola il livello complessivo. Effetti, voci e musica hanno comandi separati. Alzare il volume di una categoria non ripristina l’audio se il volume generale è a zero. Dopo aver scollegato le cuffie, controlla nel Mixer volume quale uscita usa il gioco e se l’audio è disattivato. Lo stato può essere diverso per ogni uscita.</p>

<p><strong>Anteprima.</strong> Usa i pulsanti con l’altoparlante per confrontare le categorie. L’interfaccia russa usa un esempio vocale in russo. Tutte le altre lingue dell’interfaccia usano quello inglese. L’anteprima audio non cambia la lingua del gioco. La traccia audio di un filmato può già contenere voci, musica ed effetti mixati insieme.</p>

<p><strong>Sincronizzazione.</strong> La correzione sposta l’audio rispetto al video di un intervallo espresso in millisecondi. Apporta piccole modifiche e confronta lo stesso evento. Ripeti la verifica dopo aver cambiato il dispositivo di uscita. La <a href="#musica-del-menu">musica del menu</a> ha un volume indipendente. Anche se disattivi l’audio del lettore, il brano continua ad avanzare.</p>

#### Impostazioni di gioco su PC

<p>In <strong>Schermo</strong> scegli il monitor per la finestra. Il dispositivo di rendering genera i fotogrammi. La risoluzione di rendering determina le dimensioni dell’immagine prima che raggiunga lo schermo.</p>

<p><strong>Schermo e grafica.</strong> In Schermo puoi regolare modalità finestra, frequenza dei fotogrammi, campo visivo e colore. In Grafica puoi impostare risoluzione di rendering, filtraggio delle texture, antialiasing e nitidezza.</p>

<p><strong>Comandi.</strong> Assegna le azioni ai tasti della tastiera, ai pulsanti e alla rotellina del mouse. Scegli la disposizione dei pulsanti del controller e regola le levette e la vibrazione. Le indicazioni a schermo rispecchiano il dispositivo selezionato e le assegnazioni attuali. La vibrazione dipende dall’hardware e dal tipo di connessione.</p>

<p><strong>Editor dell’HUD.</strong> Scegli una modalità e una scena. Trascina gli elementi nell’anteprima, ridimensionali o modificane la visibilità. Contrassegna con una stella quelli che usi spesso e confronta la tua disposizione con quella originale.</p>

<p><strong>Audio e monitoraggio.</strong> Regola il volume generale e quello di ogni categoria audio. Scegli un semplice contatore di FPS o una vista dettagliata dei tempi per fotogramma. Nell’anteprima puoi spostare e ridimensionare il pannello.</p>

<p><strong>Profili.</strong> Ogni giocatore ha impostazioni, salvataggi, trofei locali e statistiche separati. Per trasferire il profilo, esportalo. I modificatori di gioco possono influire sui progressi, quindi fai prima una copia di sicurezza del profilo.</p>
</details>

<details open><summary><strong>🎮 Assegnazioni e indicazioni per i dispositivi</strong></summary>

#### Scorciatoia dell’overlay e dispositivo di input

<p>In «Comandi», scegli il dispositivo, espandi «Pulsante per mostrare o nascondere l’overlay» e seleziona «Apri / chiudi». Premi il nuovo tasto o pulsante del controller.</p>

<p>Non puoi aprire o chiudere l’overlay con gli assi delle levette, la rotellina o i pulsanti del mouse. Scegli un pulsante libero per evitare di aprire l’overlay per errore durante la partita.</p>

<p>Se la scorciatoia non funziona, controlla il dispositivo di input. Tastiera, controller e dispositivo personalizzato hanno assegnazioni distinte. L’icona di ripristino accanto al comando ripristina l’assegnazione predefinita.</p>

#### Azioni, assegnazioni e icone

<p>Cerca l’azione per nome in «Comandi». Tastiera e mouse, controller e dispositivo personalizzato possono avere assegnazioni diverse. Per seguire una guida, fai riferimento al nome dell’azione.</p>

<p>Per «Pausa» osserva l’icona accanto all’azione per il dispositivo selezionato. Cambiare il gruppo di icone modifica le indicazioni a schermo. Seleziona l’azione per cambiarne l’assegnazione.</p>

<p>Se un’indicazione non corrisponde, controlla il profilo e l’ultimo dispositivo usato in modalità «Auto». Confronta «Comandi» con l’HUD. L’overlay ha un’azione «Apri / chiudi» separata.</p>
</details>

<details open><summary><strong>🧩 Dispositivi di input, HUD e indicazioni sui pulsanti</strong></summary>

#### Tastiera, mouse e indicazioni a schermo

<p><strong>Riassegnazione dei comandi.</strong> Scegli un dispositivo di input e un’azione, poi premi il tasto o il pulsante desiderato. Ruota la rotellina per assegnare lo scorrimento. Entrambe le direzioni condividono la stessa assegnazione. Il clic centrale è un comando separato. Verifica che le azioni correlate restino accessibili dopo le modifiche.</p>

<p><strong>Contesto dell’azione.</strong> Una pressione breve o prolungata può attivare azioni diverse, come ricaricare o interagire. Sulla tastiera puoi assegnare un tasto specifico per sdraiarti.</p>

<p><strong>Etichette.</strong> Le indicazioni a schermo seguono la disposizione attiva. Se vedi un simbolo inatteso, controlla il profilo, il dispositivo di input e le modifiche salvate. Le dimensioni delle icone dell’HUD si regolano indipendentemente dall’assegnazione delle azioni.</p>

<p>«Auto» passa al dispositivo in uso. Premi un tasto o muovi il mouse, poi premi un pulsante del controller o sposta una levetta. Osserva come cambiano le indicazioni. I movimenti di dispositivi diversi non si sommano. Per un dispositivo non standard scegli «Dispositivo personalizzato» e assegna i pulsanti ed entrambe le direzioni di ogni asse.</p>

<p>Nell’overlay espandi la vista anteriore o posteriore della console e fai clic su un’area evidenziata per raggiungere il gruppo di azioni corrispondente. Per ripristinare una sola assegnazione, fai clic con il pulsante destro sulla riga modificata e scegli Ripristina assegnazione.</p>

#### Controller, levette, movimento e vibrazione

<p><strong>Disposizione.</strong> <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station, <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box e <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console cambiano i simboli dei pulsanti. Gli indicatori della connessione e delle funzioni disponibili usano il colore dello schema selezionato. Quando premi un pulsante, si evidenziano le azioni assegnate. Il diagramma mostra il movimento delle levette.</p>

| Famiglia di simboli | Esempi |
| --- | --- |
| <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station | <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualShock 3, DualShock 4, DualSense |
| <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box | <picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360, Xbox One, Xbox Series |
| <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console | <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Switch Pro, Joy-Con (L/R), <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U Pro Controller |

<p><strong>Informazioni sul dispositivo.</strong> Per selezionare il controller attivo, il launcher usa <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL</a> per leggerne l’ID, la famiglia e il tipo di connessione e verificare il supporto per la vibrazione e il giroscopio. La diagnostica usa i valori degli assi e lo stato dei pulsanti. Il test del giroscopio misura la velocità angolare su tre assi. Questi dati vengono elaborati sul PC del giocatore.</p>

<p><strong>Test di input.</strong> In Comandi seleziona il controller collegato. Usa Prova levette con le levette a riposo, poi muovile per tutta la loro escursione. Se Prova giroscopio è disponibile, controlla i valori con il controller fermo, poi inclinalo. Cambiare il layout dei pulsanti non può attivare un sensore assente.</p>

<p><strong>Vibrazione.</strong> Mantieni attiva la finestra del launcher. Abilita la vibrazione, scegli un’intensità bassa ma superiore a zero e seleziona Prova vibrazione una volta. Attendi che il pulsante torni disponibile. Se scompare quando cambi connessione, controlla se la nuova connessione segnala il supporto per la vibrazione. Confronta il test con un evento specifico in gioco e <a href="../SUPPORT.md#verifiche-del-controller">riporta i due risultati separatamente</a>. L’intensità si applica agli eventi di gioco locali. Il supporto per motori ed effetti dipende dal controller e dalla connessione.</p>

<p>I nomi indicano il tipo di disposizione dei pulsanti. Gli assi, i pulsanti e i sensori disponibili dipendono da ciò che rilevano <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows e <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL. Per usare il <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U Pro Controller serve un driver o un adattatore compatibile. Un solo <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con</a> non ha una seconda levetta. Usa una coppia di Joy-Con riconosciuta come un unico controller.</p>

#### Editor dell’HUD, preferiti e preimpostazioni

<p><strong>Selezione delle scene.</strong> Seleziona Operazioni, Prove a tempo o Ostili. Scegli una miniatura o usa le frecce. Il confronto mostra il fotogramma originale accanto alla tua configurazione. Cambiare l’anteprima non avvia la missione né la sblocca nel profilo.</p>

<p><strong>Catalogo.</strong> Cerca un elemento per nome. Usa la stella per aggiungerlo ai preferiti o rimuoverlo e l’occhio per regolarne la visibilità in gioco. Se lo rimuovi dai preferiti, resta nel catalogo completo e la sua visibilità non cambia.</p>

<p>Puoi attivare o disattivare separatamente l’indicatore di eliminazione. Sposta l’elemento «Indicatore colpo» per posizionare entrambi gli indicatori. Puoi regolare a parte la posizione e le dimensioni dell’indicatore di postura.</p>

<p><strong>Modifica sul fotogramma.</strong> Seleziona un elemento, spostalo e ridimensionalo. Usa la griglia e la vista a schermo intero per posizionarlo con precisione. Se il pannello mobile copre l’area che stai modificando, comprimilo o trascinalo dalla barra del titolo.</p>

<p><strong>Indicazioni e pulsanti.</strong> Controlla le dimensioni e l’opacità dei pulsanti, i messaggi di interazione e l’indicazione per saltare le scene. Confronta le etichette brevi con quelle lunghe. Anche con la visibilità attivata, alcuni avvisi compaiono solo quando si verifica l’evento corrispondente.</p>

<p><strong>Salvare un layout.</strong> Assegna un nome al layout, poi riapri l’editor dell’HUD nello stesso profilo. Controlla il nome della preimpostazione, i preferiti e la posizione del pannello mobile. Se il launcher non riesce a confermare il salvataggio, verifica il profilo selezionato prima di riprovare. Mantieni la preimpostazione precedente finché non sai quale layout è attivo. Prima di un ripristino, verifica quale preimpostazione è selezionata.</p>

#### Eventi dell’HUD e come saltare i filmati

<p><strong>Indicazioni a schermo.</strong> L’icona di ogni azione rispecchia l’assegnazione attuale. Per posizionarla usa il gruppo corrispondente dell’HUD. Quando modifichi la scala, lascia spazio per nomi lunghi, numeri e simboli dei tasti. Verifica la disposizione nelle varie modalità di gioco.</p>

<p><strong>Elementi transitori.</strong> I cambi di equipaggiamento, gli avvisi e le interazioni dipendono dagli eventi di gioco. Un elemento abilitato può apparire quando si verifica l’evento corrispondente. L’editor può tenere visibile un esempio per permetterti di posizionarlo.</p>

<p>Nella versione 1.02, il mirino o l’indicatore di colpo diventa rosso per un istante quando il gioco ti attribuisce l’eliminazione di un nemico. Se lo colpisci senza eliminarlo, il lampo rosso non compare.</p>

<p>Quando cambi postura, per circa un secondo compaiono una sagoma e l’icona del pulsante assegnato. La sagoma mostra la nuova postura e può variare in base al personaggio.</p>

<p>Quando cambi arma, entrambi gli slot delle armi compaiono per circa due secondi. L’arma attiva è evidenziata.</p>

<p><strong>Video.</strong> Per saltare la sequenza attuale tieni premuto il pulsante indicato finché l’anello si riempie. Se lo rilasci prima, il conto alla rovescia si annulla. Tenendolo premuto di nuovo fai ricomparire un’indicazione nascosta.</p>
</details>

## Capire le statistiche mancanti

Un trattino può indicare che non è stato registrato alcun valore. Un vecchio salvataggio può essere precedente all’introduzione di un contatore. Una data mancante non viene sostituita con quella di importazione. Non sommare i valori di dettaglio al totale che descrivono.

[Informazioni sui dati e sull’uso della rete](TECHNOLOGY.md#dati-locali-e-accesso-alla-rete) · [Segnala un errore nella documentazione](../CONTRIBUTING.md)

---

[Primi passi](../README.md#primi-passi) · [Gestisci i profili](Profiles.md) · [Segui i progressi dei trofei](Profiles.md#trofei-locali)

[Segnalazione su comandi e dispositivi](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml)

---

<sub>[↑ Torna a 🎛️ Impostazioni del giocatore](README.md#impostazioni-del-giocatore) · [Tutte le guide](README.md) · [Ricevere assistenza](../SUPPORT.md#soluzioni-per-sintomo)</sub>
