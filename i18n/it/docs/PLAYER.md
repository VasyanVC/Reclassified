# Guida del giocatore

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/PLAYER.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/PLAYER.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/PLAYER.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/PLAYER.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/PLAYER.md) **[<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](PLAYER.md)** [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/PLAYER.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/PLAYER.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#primi-passi) › [Tutte le guide](README.md) › [🎛️ Impostazioni del giocatore](README.md#impostazioni-del-giocatore)</sub>

<sub>Queste impostazioni si applicano alla versione <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows interna. Controllare la disponibilità della piattaforma o [trovare un'impostazione per parola chiave](Settings.csv). · [Controlla la disponibilità della piattaforma](Installation.md#piattaforme)</sub>

[Overlay](#overlay-in-gioco) · [Grafica](#grafica-e-prestazioni) · [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR](#amd-fsr) · [HUD](#editor-hud) · [Audio](#audio-e-sincronizzazione) · [Musica del menu](#musica-del-menu) · [Comandi](#comandi) · [Profili e trofei](Profiles.md)

| Obiettivo | Dove andare |
| --- | --- |
| 🎛️ Cambiare la scorciatoia overlay | **Controlli → Pulsante overlay toggle → Apri / chiudi** · [Controllare la legatura](#se-la-scorciatoia-smette-di-funzionare) |
| 📈 Mostra i tempi della cornice | **Grafica → Monitoraggio** nel launcher o Display → Monitoraggio nell'overlay · Selezionare Pacing Frame. |
| 🖥️ Confronta due preset immagine | **Grafica** · Scegli una scena e trascina il divisore. Zoom per ispezionare lo stesso dettaglio su entrambi i lati. |
| 🧩 Spostare un elemento HUD | [Editor HUD](#editor-hud) · Selezionare la modalità e la scena prima di cambiare il layout. |
| ⌨️ Navigare il menu a casa | Utilizzare Up o Down per selezionare una voce di menu. Hovering sul tuo profilo apre il pannello dell'account. Il pulsante di conferma del controller apre ancora l'elemento selezionato. Per navigare nel pannello, spostare la concentrazione in esso. |
| 🌐 Cambiare la lingua dell'interfaccia | Aprire il menu del profilo sulla schermata iniziale. Scegliere una lingua o utilizzare la freccia per vedere tutte le otto. La scelta appartiene al profilo attivo. [Cambiare la lingua di gioco separatamente](Editions.md#quale-impostazione-linguistica-dovrei-cambiare). |

## Cercare nella guida del launcher

Aprire le informazioni sulla schermata iniziale. La guida contiene 88 argomenti di aiuto e 25 avvisi componenti. [Sfogliali in ordine launcher](Information.md). Puoi cercarli offline. Seguendo un link a un sito web richiede una connessione internet.

| A... | Nella casella di ricerca |
| --- | --- |
| Cercare un’impostazione | Inserisci alcune parole del titolo o della descrizione. Ogni risultato contiene tutte le parole in qualsiasi ordine. Nell’interfaccia inglese prova `audio delay`. |
| Recensione di diversi match | Premere Invio per il prossimo risultato o <kbd>Shift</kbd> + Invio per quello precedente. È inoltre possibile utilizzare le frecce sullo schermo. La lista si avvolge in entrambe le direzioni. · <kbd>Enter</kbd> · <kbd>Enter</kbd> |
| Torna agli argomenti che hai aperto | Cancellare la casella di ricerca o scegliere Contenuto. La guida ripristina le sezioni che sono state aperte prima di aver cercato. |

La ricerca utilizza la lingua del launcher selezionata. I [testi di licenza](Notices.md) rimangono nelle loro lingue originali. Se un termine tradotto non trova nulla in un avviso, provare il nome del componente, come `zlib`.

## Impostazioni del gioco

### Overlay in gioco

**L'overlay non mette in pausa il gameplay.** Pausa prima se necessario. Trascinare il bordo destro per ridimensionare il pannello dal 70% al 140%. Fare doppio clic sul bordo per ripristinare il 100%. La HUD mantiene la propria scala.

**Controlli → Pulsante overlay toggle → Apri / chiudi**

Scegliere un pulsante chiave o controller per aprire e chiudere l'overlay. Tastiera, controller standard e binding controller personalizzati vengono salvati separatamente per ogni profilo.

I pulsanti del mouse, la ruota di scorrimento e gli assi del bastone non possono attivarlo. Le modifiche di sovrapposizione salvano immediatamente il profilo attivo. Nel launcher, utilizzare Salva per mantenere le impostazioni ordinarie o Annulla per ripristinare le modifiche in sospeso.

| Controlli di sovrapposizione | Gioco 1.00 | Gioco 1.02 |
| --- | :---: | :---: |
| Visualizzazione e uscita audio, colore, volume master e ritardo audio | ✓ | ✓ |
| Campo di vista e livelli audio individuali | — | ✓ |

Scegliere il rendering GPU nel launcher prima di iniziare il gioco.

| Monitorare la vista | Quando usarlo |
| --- | --- |
| FPS | Tenere un piccolo contatore visibile durante il gioco. |
| Compatto | Controllare la pavimentazione senza coprire una gran parte della HUD. |
| Pavimentazione del fotogramma | Cercare picchi quando il movimento si sente irregolare. |
| Sistema | Confronta l'uso delle risorse durante la modifica delle impostazioni grafiche. |
| Dettagli dettagli | Ispezionare tempi e prestazioni insieme in una scena ripetibile. |

Selezionare Off per nascondere il monitor. La posizione del pannello e la scala appartengono al profilo.

### Grafica e prestazioni

| Se cambiate... | Tienilo fermo. | Guarda per... |
| --- | --- | --- |
| 🖥️ Dimensione della finestra | Bilancia del rifornimento | Menù ritagliati o HUD che si muove rispetto ai bordi |
| 🔍 Risoluzione dei rifiuti | Dimensioni della finestra e posizione della fotocamera | Dettaglio nella scena 3D e cambiamenti nel tempo della cornice |
| 🎛️ Larghezza di sovrapposizione | Dimensione della finestra e scala di rendering | Rivestimento del testo all'interno dell'overlay |

Per un report grafico, dare sia la dimensione di uscita in pixel che la scala di render. Le dimensioni di uno screenshot non possono dirci la risoluzione di rendering interno. · [relazione grafica](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml)

[Controllare una scena sfocata o clip HUD](../SUPPORT.md#verifiche-visive) · [Confronta due prove](Comparison.md#confronta-due-prove)

Regolare le [preset di colore](#preimpostazioni-di-colore) sotto Display. Utilizzare Grafica per confrontare la qualità di rendering e monitorare i tempi di cornice.

Impostare la dimensione della performance di lettura fino al 75–150%. Questa impostazione è indipendente dalla larghezza di sovrapposizione. Per confrontare i tempi per fotogramma, ripetere un percorso due volte dopo la preparazione del shader con la stessa modalità di potenza e VSync. Ridurre la risoluzione di rendering un passo e ripetere prima di cambiare anti-aliasing.

Usa una scena come riferimento. Impostare l'obiettivo della cornice e la modalità finestra prima. Cambiare la risoluzione, filtrare e anti-aliasing uno alla volta. A 30 FPS una cornice ha circa 33.3 ms. A 60 FPS il budget è di circa 16.7 ms. Il launcher mostra i numeri di campione per organizzare il monitor. Misurare le prestazioni effettive in una missione.

**Grafica** offre cinque preset di qualità e personalizzato. Il profilo e la voce identificano il preset attivo. Scegli una scena e due opzioni sopra l'immagine, quindi trascina il divisore sopra lo stesso dettaglio a 2× o 4× zoom. L'anteprima lascia invariate le impostazioni attive. Salvare le impostazioni che si desidera utilizzare in gioco.

| Impostazione | Cosa cercare |
| --- | --- |
| Dispositivo di rendering | Inizia con Auto. Se necessario, scegliere un GPU integrato o discreto. <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SwiftShader rende lo CPU per la diagnostica. Scegli il monitor separatamente sotto Display. |
| Ombre | **Minimo** e basso uso 1024 × 1024 mappe ombra. Basso ammorbidisce i bordi. Media utilizza 2048 × 2048 e usi massimi 3072 × 3072. |
| Texture e modelli | La versione 1.02 aggiunge cinque livelli di dettaglio per ciascuno. Questi controlli non sono disponibili in 1.00. |
| Filtraggio anisotropico | Confrontare i piani distanti con lo stesso angolo della fotocamera. Il filtraggio sale fino a 16× e può essere regolato indipendentemente da <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA e <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS | Con <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR off, confrontare i livelli <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA 1-4 sui bordi sottili. Ridurre l'affilatura <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS se compaiono i contorni luminosi. Impostarlo a zero per disabilitare l'affilatura. |

**Un confronto pratico.** Scegli una scena salvata con angoli scuri e un cielo luminoso. Spostare il divisore di confronto durante la regolazione gamma, ombre e punti salienti. Successivamente, ispezionare bordi sottili con <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA e affilare solo se necessario. Controllare il movimento in una missione con VSync e la vista frame-time. L'anteprima aiuta con il colore e la composizione, mentre il pannello in tensione mostra la tempistica effettiva.

### Preimpostazioni di colore

In Display, utilizzare Original come riferimento. Ogni profilo può memorizzare fino a cinque preset nominati. I nomi rimangono come digitati quando si cambia la lingua dell'interfaccia. Un nome può usare fino a 64 byte in UTF-8. Lettere accentate e alcuni altri personaggi usano più di un byte.

| A... | Scegli... |
| --- | --- |
| Mantenere un nuovo preset o una modifica a uno esistente | **Salva** nella barra degli strumenti o nella finestra di dialogo di uscita. · [finestra di dialogo uscita](#salva-annulla-e-ripristina) |
| Annullare un rinominamento mantenendo la regolazione della tinta precedente | **Undo** una volta. Un altro invertisce la regolazione della tinta. |
| Lasciare senza tenere una nuova preimpostazione | **Cancel**lare nella finestra di dialogo di uscita. Una slot utilizzata solo dal preset scartato diventa nuovamente disponibile. |
| Restituisce le impostazioni di visualizzazione alle loro impostazioni predefinite | Ripristina nella barra degli strumenti. Preimpostazioni salvate in precedenza rimangono disponibili. |

Se il launcher non può annullare una modifica, controllare il profilo attivo e riaprire Display prima di modificare di nuovo. Confronta il nome e i colori memorizzati con quello che ti aspettavi. Una nuova modifica potrebbe aver cambiato la stessa preimpostazione.

### AMD FSR

**Grafica → <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR** inizia. Permette di selezionare Native AA. Scegliere [FSR 3.1.6](https://gpuopen.com/fidelityfx-super-resolution-3/) o [FSR 2.3.4](https://gpuopen.com/fidelityfx-superresolution-2/). Entrambi utilizzano cornici precedenti per ricostruire l'immagine. Questa versione non genera frame intermedi.

| Modalità | Quota approssimativa di pixel di scena resi prima della ricostruzione |
| --- | ---: |
| Nativo AA | 100% |
| Qualità | 44% |
| Equilibrio | 35% |
| Prestazioni | 25% |

La dimensione di uscita rimane la stessa. Queste percentuali descrivono i conteggi dei pixel. I tempi per fotogramma dipendono dalla scena, CPU e GPU. Se gli oggetti in movimento lasciano i sentieri, prova Quality, Native AA o disattiva <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR.

- <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR deve essere spento per regolare i controlli separati <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA e <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS. Il filtraggio anisotropico rimane disponibile in entrambi i casi. Impostazioni grafiche di commutazione mantiene le impostazioni <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR.
- Se il launcher ti chiede di scegliere una versione <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR, selezionarne una anche se l'effetto è spento.
- Dopo aver cambiato il monitor o il dispositivo di rendering, controllare la disponibilità di shader e ripetere la preparazione solo se richiesto. Cambiare l'uscita audio da solo non richiede alcuna preparazione shader.

[Verifica un problema grafico](../SUPPORT.md#verifiche-visive) · [Avvisi sui componenti](Notices.md#interfaccia-audio-input-e-rendering)

### Editor HUD

Scegliere Operazioni, Time Trials o Ostili, quindi selezionare una scena. Trascinare un elemento sull'anteprima e utilizzare la griglia per affinare il posizionamento. Confrontare entrambi i layout prima di salvare una preimpostazione. Cambiare un'anteprima non sblocca una missione.

La stella aggiunge un favorito. L'occhio controlla la visibilità. Un prompt abilitato ha ancora bisogno di un evento di gameplay corrispondente. Lascia spazio per etichette più lunghe e icone di input quando si passano lingue o dispositivi. Il launcher traduce i nomi preimpostati incorporati. I tuoi nomi preimpostati HUD rimangono come li hai inseriti.

### Audio e sincronizzazione

Utilizzare il livello master per l'intera miscela. Regolare il dialogo, gli effetti e la musica in modo indipendente. Nuovi profili iniziano al 100% master volume. Il launcher conserva il valore salvato di un profilo esistente. Se solo una scena suona diversa, controlla se si tratta di un film con una colonna sonora prescelta.

Il launcher gioca un campione vocale russo nell'interfaccia russa e un campione inglese nelle altre sette lingue. Il gioco utilizza il dialogo disponibile per la tua edizione e la lingua di gioco selezionata.

#### Musica del menu

La schermata iniziale ha un giocatore separato per Black Standard da <picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC. Il suo volume è indipendente dall'impostazione musicale del gioco. Se il giocatore scompare, torna alla schermata iniziale, chiudi il menu del profilo e ingrandisci la finestra. La riproduzione può continuare mentre i controlli sono nascosti.

| Controllo | Azione |
| --- | --- |
| Registrazione | Pausa o riprendere la riproduzione. Se il caricamento non riesce, selezionare nuovamente il record per riprovare dall'ultima posizione. |
| Forma d'onda | Fare clic o trascinare per cercare. Su un touchscreen, trascina con un dito e sollevalo per finire. Un secondo tocco dovrebbe lasciare l'anteprima in posizione. |
| Tastiera o controller | Dal pulsante di registrazione, premere <kbd>Tab</kbd> per concentrare la forma d'onda. Utilizzare ← o → per spostare un secondo alla volta. Su un controller, concentrare la forma d'onda e premere Confirm. Premere a sinistra o a destra sul D-pad per cercare, quindi premere Conferma o Indietro per terminare. |
| Relatore: | Disattiva o riattiva l’audio. La traccia continua ad avanzare anche quando l’audio è disattivato. |
| Volume | Trascinare il cursore o scorrere il controllo. |

La musica del menu sbiadisce quando si apre il suono, ridurre al minimo il launcher o avviare il gioco. Se il launcher è tranquillo, ma si sente l'audio in una missione, prima controllare il lettore e il mixer volume <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Per problemi di dialogo o di film, vedere Suoni e film. · [Audio e filmati](../SUPPORT.md#audio-e-filmati)

#### Correzione del ritardo audio

Utilizzare Sound → Correzione di ritardo audio per un gap di temporizzazione coerente. Il launcher offre da −100 a +100 ms in passi 1 ms. A 0 ms il gioco ancora regola la tempistica automaticamente.

| Che cosa si nota | Cosa provare |
| --- | --- |
| Si sente il suono prima del movimento corrispondente | Aumentare il valore per ritardare il suono. |
| Vedi il movimento prima di sentire il suono | Diminuire il valore per ridurre il ritardo aggiunto. |
| Il divario cresce, o il suono si rompe | Lasciare il valore invariato e controllare la deriva o i dropout. · [controllare per la deriva o dropouts](../SUPPORT.md#audio-e-filmati) |

Notare il valore originale. Prova un piccolo cambiamento, seleziona Salva nel programma del launcher e ripeti lo stesso momento sullo stesso output. Ripristinare il valore originale se non aiuta. Controllare di nuovo dopo aver scambiato tra altoparlanti e cuffie.

[Controllare il suono e la tempistica](../SUPPORT.md#audio-e-filmati) · [Segnala un problema di riproduzione](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml)

## Comandi

[Controllare il rilevamento, i binding e i prompt](../SUPPORT.md#verifiche-dei-dispositivi-di-input) · [Input doppi o indicazioni a schermo che cambiano](../SUPPORT.md#input-doppi-e-indicazioni-a-schermo-che-cambiano) · [Che cosa è stato testato](#comandi-nella-versione-di-prova)

| Input | Comportamento |
| --- | --- |
| Tastiera e mouse | Assegnare azioni a chiavi, pulsanti del mouse o rotazione della ruota. Scrolling in entrambe le direzioni utilizza lo stesso binding. Middle-click è un ingresso separato. |
| Controller | Scegliere i simboli <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station, <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box o <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console. Controllare il dispositivo rilevato prima di sintonizzare i bastoncini o le vibrazioni. |
| Automobilistica | Prompts seguono l'ingresso attivo. Keyboard e il movimento controller non aggiungono insieme. |

I nomi dei layout descrivono i suggerimenti. Non possono aggiungere sensori o vibrazioni a un dispositivo. Per il prompt dei salti, tenere premuto il pulsante fino a quando l'anello non si riempie. Releasing cancella presto il conto alla rovescia.

## Comandi nella versione di prova

| Input | Comportamento osservato |
| --- | --- |
| Tastiera e mouse | Utilizzato durante la sessione di Operazione 1 |
| <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense | Detetto in un test <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. [Controllare un problema di input](../SUPPORT.md#verifiche-del-controller) |

<details><summary>Quali caratteristiche <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense sono stati testati?</summary>

Durante un test in modalità finestrato il 12 dicembre 2026, <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL ha riferito il supporto per il touchpad, il giroscopio e le vibrazioni su un controller <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense collegato. Il gioco ha usato gli eventi scritti in modalità controller.

| Segnale | Prove | Ancora unverified da questo run |
| --- | --- | --- |
| Connessione | <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows ha segnalato un controller wireless <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense | Il nome da solo non può identificare USB o <picture><img src="../../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth |
| Vibrazione | <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL ha accettato dieci comandi di output | Ciò che il giocatore sentiva, intensità e tempismo |
| Sensori | <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL ha segnalato un gyro e touchpad | Precisione del movimento e gesti di tocco durante il gioco |

Per un utile follow-up, includere la connessione che hai usato e la risposta che hai osservato. · [Controlla le segnalazioni esistenti](../SUPPORT.md#verifiche-del-controller)

</details>

Questi controlli descrivono la versione interna e possono cambiare. Il risultato del controller non stabilisce la parità delle caratteristiche.

## Profili e audio

I test hanno usato un profilo locale separato. Campo di visualizzazione, volume e impostazioni di visualizzazione sono stati modificati nel gioco e controllati nel launcher. I nuovi valori del launcher sono stati poi controllati dopo il riavvio. Registrazioni audio testato menu musica, effetti e dialogo in modo indipendente.

## Se la scorciatoia smette di funzionare

1. Controllare l'avatar e il nome del profilo attivo nel programma launcher.
2. In Controls, scegliere il pulsante chiave o controller che apre e chiude l'overlay.
3. Avviare il gioco e controllare il suggerimento. Il suggerimento scompare automaticamente. Un contatore FPS visibile può rimanere sullo schermo dopo che va via.
4. Se il prompt sembra sbagliato, confrontare il layout del pulsante selezionato con il dispositivo rilevato. Un layout cambia simboli, mentre il binding cambia l'ingresso.

## Guida di riferimento del launcher

<details open><summary><strong>🎛️ Usare l'overlay in una missione</strong></summary>

#### Aprire e ridimensionare l’overlay

<p>Quando il gioco inizia, cercare il suggerimento di sovrapposizione. Mostra la chiave o il pulsante assegnato al dispositivo di ingresso corrente. Utilizzare quel controllo per aprire l'overlay e premere di nuovo per chiuderlo. Le cinque schede sono Trofei, Display, Audio, Controlli e Trucchi.</p>

<p>Il gioco continua mentre il pannello è aperto. Se necessario, metti prima il gioco in pausa. L’intestazione mostra l’avatar, il nome giocatore, la lingua e il dispositivo di input attivo.</p>

<p>Trascina il bordo destro per regolare la scala del pannello dal 70% al 140%. Fai doppio clic sullo stesso bordo per tornare al 100%. Le dimensioni dell’HUD restano invariate.</p>

<p>Modalità di visualizzazione a schermo intero e finestrato. Exit game chiede la conferma. I progressi non salvati possono essere persi. Scorrere con la ruota sul contenuto della scheda. Fare clic su una voce con una freccia per espanderla o collassarla. Prova Display → Monitoraggio.</p>

#### Schermo, audio e monitoraggio durante la partita

<p>Le modifiche di sovrapposizione si applicano immediatamente e vengono salvate al profilo attivo. Dopo l'uscita, apri quel profilo nel programma del launcher. Non è necessario alcun salvataggio separato.</p>

<p>Utilizzare Display in sovrapposizione per la calibrazione e il monitoraggio. La versione 1.02 permette anche di regolare il campo di vista qui. Nel programma del launcher, il monitoraggio è sotto la grafica. Scegliere il rendering GPU nel launcher prima di iniziare il gioco.</p>

<p>Nell'overlay, Audio controlla l'output, il volume master e il ritardo. La versione 1.02 aggiunge livelli di canale individuali. Nel programma launcher, aprire Sound e selezionare l'altoparlante per testare un canale. Reset colpisce solo quella impostazione. Il livello master predefinito è 100%. Se il discorso è difficile da sentire, abbassare la musica o gli effetti prima.</p>

<p><strong>Collegato un monitor o cuffie durante il gioco?</strong> Aprire Display o Audio e selezionare le frecce circolari accanto all'elenco dei dispositivi. Passare su una riga per vedere il nome completo, quindi selezionare il dispositivo. La scelta viene salvata al profilo con cui hai lanciato.</p>

#### Verificare le modifiche durante la partita

<p>Scegli un punto sicuro. Il gioco continua mentre il pannello è aperto. Modifica un solo valore, chiudi il pannello con il comando assegnato e confronta il risultato nella stessa scena.</p>

<p>Per provare l’audio scegli una scena con dialoghi e musica. Controlla il volume generale prima di regolare i singoli canali. Confronta i dettagli nelle ombre e nelle alte luci senza cambiare il campo visivo.</p>

<p>Torna allo stesso profilo nel launcher. Se i valori non corrispondono, verifica se hai salvato le modifiche nel menu e se il ripristino di un backup ha riportato le impostazioni ai valori precedenti.</p>

#### Salva, annulla e ripristina

<p>Nella barra degli strumenti del launcher, «Annulla» elimina l’ultima modifica e «Ripristina» riporta la sezione ai valori predefiniti. Per ripristinare un solo valore, usa l’icona accanto al valore, se presente.</p>

<p>La finestra di dialogo Salva modifiche non ha limiti di tempo. Scegliere Salva per mantenere le modifiche o Annulla per ripristinare le impostazioni precedenti e lasciare la pagina. Premere <kbd>Esc</kbd> o utilizzare l'azione Back del controller per rimanere sulla pagina. Se stavi digitando in un campo di numero, la messa a fuoco torna a quel campo in modo da poter continuare a modificare.</p>

<p>In Cheats, l'effetto di distinzione passa dai cambiamenti di progresso. Prima di cambiare un record, controlla il profilo attivo e aspetta che il pulsante di conferma diventi disponibile. Esporta il tuo profilo prima di sperimentare.</p>
</details>

<details open><summary><strong>🖥️ Visualizzazione, grafica e tempistica della cornice</strong></summary>

#### Schermo, frequenza dei fotogrammi e campo visivo

<p><strong>Finestra di gioco.</strong> Lo schermo intero cambia come viene presentato il gioco. Auto segue il display <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows primario durante il gioco. Selezionare un display per nome per continuare a utilizzarlo. L'elenco mostra rapporto aspetto, risoluzione e frequenza di aggiornamento. Monitor di aggiornamento in Hz descrive gli aggiornamenti del display, mentre fps misura cornici prodotte dal gioco. Un display 144 Hz non solleva automaticamente un limite di 60 fps.</p>

<p><strong>Frequenza dei fotogrammi e sincronizzazione.</strong> L’obiettivo originale era di 30 fps. A 60 fps il sistema deve preparare i fotogrammi più spesso. La sincronizzazione verticale coordina la presentazione dei fotogrammi con la frequenza di aggiornamento dello schermo e può influire sulla latenza dei comandi.</p>

<p><strong>Campo visivo.</strong> Confronta l’angolo di visuale originale con quello scelto nella stessa scena. Un campo visivo più ampio mostra una parte maggiore dell’ambiente e fa sembrare più piccolo l’oggetto al centro. Prova sia al chiuso sia all’aperto.</p>

<p><strong>Calibrazione.</strong> Scegli un fotogramma con ombre e luci. Sposta il divisore per vedere dove si perdono i dettagli. L’anteprima aiuta a regolare l’immagine, ma non misura le caratteristiche dello schermo.</p>

#### Grafica, filtraggio e nitidezza

<p>Scegli il dispositivo di rendering e la preimpostazione di qualità separatamente dal display. Inizia con Auto. La versione 1.02 aggiunge cinque livelli di dettaglio ciascuno per texture e modelli. Per la ricostruzione temporale, vedere <a href="#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR</a>. · <a href="#grafica-e-prestazioni">dispositivo di rendering e preimpostazione di qualità</a></p>

<p><strong>Risoluzione interna.</strong> Il gioco esegue il rendering della scena alla risoluzione selezionata e mostra il risultato nella finestra. Aumentare la risoluzione può migliorare i dettagli più fini e aumentare il carico sulla GPU. Se cambi la scala, potrebbe essere necessario preparare di nuovo gli shader.</p>

<p><strong>Filtraggio e antialiasing.</strong> Per valutare il filtro anisotropico, osserva le texture del terreno in lontananza. Il livello di <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a> regola il trattamento dei bordi ad alto contrasto nell’immagine renderizzata. Controlla le linee sottili e le diagonali. Il livello di SMAA non è un moltiplicatore della risoluzione.</p>

<p><a href="https://gpuopen.com/fidelityfx-cas/"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX</a> <strong>(Sharpness).</strong> Il filtro utilizza l'algoritmo di affilare il contrasto-adaptive (<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS). Confrontare entrambe le metà di una singola cornice. Se si manifestano grandi rumori o rumori, ridurre il valore. Affilatura sottolinea i bordi esistenti e non riesce a recuperare i dettagli della texture mancanti.</p>

<p>Filtraggio può essere spento o impostato a 2×, 4×, 8× o 16×. Con <a href="#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR</a> off, scegliere un livello <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA da 1 a 4 o spegnerlo. Un livello di nitidezza di 0% disabilita <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS. La qualità dell'ombra può essere impostata in modo indipendente.</p>

#### Scelta delle impostazioni dell'immagine

<p><strong>Ordine consigliato.</strong> Controlla prima le impostazioni della finestra e gli FPS desiderati. Misura il tempo per fotogramma nella stessa scena. Regola separatamente risoluzione interna, filtraggio e <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a>, poi la nitidezza. Così distinguerai le variazioni di dettaglio da quelle del contrasto dei bordi.</p>

<p><strong>Come funziona <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA.</strong> L'algoritmo rileva i bordi dalle differenze di luminanza, quindi utilizza bordi vicini e tabelle di ricerca per calcolare i pesi di miscelazione. Il passaggio finale fonde i pixel vicini con quei pesi. Applicare forte affilare in seguito può accentuare i bordi di nuovo.</p>

<p><strong>Limiti di confronto.</strong> L’anteprima permette di esaminare i dettagli di un’immagine fissa. Avvia un livello per valutare il movimento, la latenza e gli eventuali rallentamenti. I valori nell’anteprima sono esempi e non misurano le prestazioni del tuo PC.</p>

#### Monitoraggio e interpretazione delle metriche

<p><strong>Scegliere una vista.</strong> Usa «Solo FPS» per tenere il contatore sempre visibile. La vista compatta mostra anche la regolarità dei fotogrammi. Le viste di sistema e di dettaglio consentono di confrontare il carico e i tempi di elaborazione. Il grafico «Cadenza dei fotogrammi» mostra come varia il tempo per fotogramma.</p>

<p><strong>Interpretazione dei valori.</strong> A 60 FPS costanti ogni fotogramma dura circa 16,7 ms, a 30 FPS circa 33,3 ms. I picchi indicano fotogrammi che richiedono più tempo. Il valore 1% low aiuta a individuare cali occasionali che la media può nascondere.</p>

<p><strong>Anteprima e misurazione.</strong> Il launcher mostra valori di esempio per aiutarti a regolare posizione e dimensioni. Le misurazioni effettive compaiono durante la partita. Confronta la stessa scena in condizioni simili e modifica un’impostazione alla volta.</p>

<p>Se il contatore copre la minimappa, apri «Schermo» nell’overlay. In «Monitoraggio» regola la posizione orizzontale e verticale o imposta la dimensione tra il 75% e il 150%. Seleziona «Disattivato» per nasconderlo.</p>
</details>

<details open><summary><strong>🔊 Canali e impostazioni audio per profilo</strong></summary>

#### Audio, campioni e sincronizzazione

<p><strong>Uscita.</strong> Auto segue l'output <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows predefinito durante il gioco. Se la connessione delle cuffie cambia in modo predefinito, il suono cambia senza riavviare. L'icona mostra il tipo di dispositivo. Per continuare a usare un output, sceglilo per nome. Utilizzare le frecce per aggiornare la lista.</p>

<p><strong>Livelli di volume.</strong> Il volume master controlla il livello complessivo. Effetti, voci e musica hanno controlli separati. Aumentare una categoria non può ripristinare il suono mentre il livello master è zero. Dopo aver scollegato le cuffie, controlla l'output del gioco e l'impostazione mute in Volume Mixer. Ogni uscita può avere uno stato muto diverso.</p>

<p><strong>Anteprima.</strong> Utilizzare i pulsanti di altoparlante per confrontare le categorie. L'interfaccia russa utilizza un campione vocale russo. Tutte le altre lingue di interfaccia utilizzano il campione inglese. L'anteprima audio lascia invariata la lingua di gioco. Una colonna sonora del film può già mescolare il discorso, la musica e gli effetti insieme.</p>

<p><strong>Sincronizzazione.</strong> L'offset sposta l'audio rispetto al video in millisecondi. Fare piccoli aggiustamenti e confrontare lo stesso evento. Controllare di nuovo dopo aver cambiato il dispositivo di uscita. La <a href="#musica-del-menu">musica del menu</a> ha un proprio volume. Muting il giocatore mantiene la pista in esecuzione.</p>

#### Impostazioni di gioco su PC

<p>Visualizza seleziona lo <strong>schermo</strong> per la finestra. Il dispositivo di rendering disegna le cornici. La risoluzione del mittente imposta la dimensione dell'immagine prima che raggiunga il display.</p>

<p><strong>Schermo e grafica.</strong> In Schermo puoi regolare modalità finestra, frequenza dei fotogrammi, campo visivo e colore. In Grafica puoi impostare risoluzione di rendering, filtraggio delle texture, antialiasing e nitidezza.</p>

<p><strong>Comandi.</strong> Assegna le azioni ai tasti della tastiera, ai pulsanti e alla rotellina del mouse. Scegli la disposizione dei pulsanti del controller e regola le levette e la vibrazione. Le indicazioni a schermo rispecchiano il dispositivo selezionato e le assegnazioni attuali. La vibrazione dipende dall’hardware e dal tipo di connessione.</p>

<p><strong>Editor dell’HUD.</strong> Scegli una modalità e una scena. Trascina gli elementi nell’anteprima, ridimensionali o modificane la visibilità. Contrassegna con una stella quelli che usi spesso e confronta la tua disposizione con quella originale.</p>

<p><strong>Audio e monitoraggio.</strong> Regola il volume generale e quello di ogni categoria audio. Scegli un semplice contatore di FPS o una vista dettagliata dei tempi per fotogramma. Nell’anteprima puoi spostare e ridimensionare il pannello.</p>

<p><strong>Profili.</strong> Ogni giocatore ha impostazioni, salvataggi, trofei locali e statistiche separati. Per trasferire il profilo, esportalo. I modificatori di gioco possono influire sui progressi, quindi fai prima una copia di sicurezza del profilo.</p>
</details>

<details open><summary><strong>🎮 Bilance e prompt dei dispositivi</strong></summary>

#### Scorciatoia dell’overlay e dispositivo di input

<p>In «Comandi», scegli il dispositivo, espandi «Pulsante per mostrare o nascondere l’overlay» e seleziona «Apri / chiudi». Premi il nuovo tasto o pulsante del controller.</p>

<p>Non puoi aprire o chiudere l’overlay con gli assi delle levette, la rotellina o i pulsanti del mouse. Scegli un pulsante libero per evitare di aprirlo per errore durante la partita.</p>

<p>Se la scorciatoia non funziona, controlla il dispositivo di input. Tastiera, controller e dispositivo personalizzato hanno assegnazioni distinte. L’icona di ripristino accanto al comando ripristina l’assegnazione predefinita.</p>

#### Azioni, assegnazioni e icone

<p>Cerca l’azione per nome in «Comandi». Tastiera e mouse, controller e dispositivo personalizzato possono avere assegnazioni diverse. Per seguire una guida, fai riferimento al nome dell’azione.</p>

<p>Per «Pausa» osserva l’icona accanto all’azione per il dispositivo selezionato. Cambiare il gruppo di icone modifica le indicazioni a schermo. Seleziona l’azione per cambiarne l’assegnazione.</p>

<p>Se un’indicazione non corrisponde, controlla il profilo e l’ultimo dispositivo usato in modalità «Auto». Confronta «Comandi» con l’HUD. L’overlay ha un’azione «Apri / chiudi» separata.</p>
</details>

<details open><summary><strong>🧩 Dispositivi di ingresso, HUD e prompt dei pulsanti</strong></summary>

#### Tastiera, mouse e indicazioni a schermo

<p><strong>Riassegnazione dei comandi.</strong> Scegliere un dispositivo di input e azione, quindi premere il tasto desiderato o pulsante. Ruotare la ruota per legare lo scorrimento. Entrambe le direzioni condividono un legame. Middle-click è un ingresso separato. Controllare che le azioni correlate rimangano accessibili dopo le modifiche.</p>

<p><strong>Contesto dell’azione.</strong> Una pressione breve o prolungata può attivare azioni diverse, come ricaricare o interagire. Sulla tastiera puoi assegnare un tasto specifico per sdraiarti.</p>

<p><strong>Etichette.</strong> Le indicazioni a schermo seguono la disposizione attiva. Se vedi un simbolo inatteso, controlla il profilo, il dispositivo di input e le modifiche salvate. Le dimensioni delle icone dell’HUD si regolano indipendentemente dall’assegnazione delle azioni.</p>

<p>«Auto» passa al dispositivo in uso. Premi un tasto o muovi il mouse, poi premi un pulsante del controller o sposta una levetta. Osserva come cambiano le indicazioni. I movimenti di dispositivi diversi non si sommano. Per un dispositivo non standard scegli «Dispositivo personalizzato» e assegna i pulsanti ed entrambe le direzioni di ogni asse.</p>

<p>Nella sovrapposizione, espandere la vista della console anteriore o posteriore e fare clic su un'area evidenziata per saltare al suo gruppo di azione. Per ripristinare un solo binding, fare clic con il pulsante destro del mouse sulla riga modificata e selezionare Reset binding.</p>

#### Controller, levette, movimento e vibrazione

<p><strong>Disposizione.</strong> <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station, <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box e <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console cambiano i simboli dei pulsanti. Il colore selezionato indica la connessione e le funzioni disponibili. Quando premi un pulsante, si evidenziano le azioni assegnate. Il diagramma mostra il movimento delle levette.</p>

| Famiglia simbolica | Esempi |
| --- | --- |
| <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stazione di gioco | <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualShock 3, DualShock 4, DualSense |
| <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Scatola di gioco | <picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360, Xbox One, Xbox Series |
| <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Console portatile | <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Switch Pro, Joy-Con (L/R), <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U Pro Controller |

<p><strong>Informazioni sul dispositivo.</strong> Per selezionare il controller attivo, il launcher usa <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL</a> per leggerne l’ID, la famiglia e il tipo di connessione e verificare il supporto per la vibrazione e il giroscopio. La diagnostica usa i valori degli assi e lo stato dei pulsanti. Il test del giroscopio misura la velocità angolare su tre assi. Questi dati vengono elaborati sul PC del giocatore.</p>

<p><strong>Test di input.</strong> In Controls, selezionare il controller collegato. Utilizzare i bastoncini di prova con i bastoncini a riposo, quindi spostarli attraverso la loro gamma completa. Se il giroscopio di prova è disponibile, controlla le letture mentre il controller è ancora, quindi inclinalo. Cambiare il layout del pulsante non può abilitare un sensore mancante.</p>

<p><strong>Vibrazione.</strong> Mantenere il launcher incentrato. Abilitare le vibrazioni, scegliere una bassa forza sopra lo zero e selezionare Test vibrazione una volta. Attendere che il pulsante venga nuovamente disponibile. Se scompare quando si passano le connessioni, verificare se la nuova connessione segnala il supporto alle vibrazioni. Confrontare il test con uno specifico evento in-game e <a href="../SUPPORT.md#verifiche-del-controller">segnalare i due risultati separatamente</a>. La forza si applica agli eventi di gioco locali. Il supporto motore ed effetto dipende dal controllore e dalla connessione.</p>

<p>I nomi indicano il tipo di disposizione dei pulsanti. Gli assi, i pulsanti e i sensori disponibili dipendono da ciò che rilevano <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows e <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL. <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U richiede un driver o un adattatore compatibile. Un solo <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con</a> non ha una seconda levetta. Usa una coppia di Joy-Con riconosciuta come un unico controller.</p>

#### Editor dell’HUD, preferiti e preimpostazioni

<p><strong>Selezione delle scene.</strong> Seleziona Operazioni, Prove a tempo o Ostili. Scegli una miniatura o usa le frecce. Il confronto mostra il fotogramma originale accanto alla tua configurazione. Cambiare l’anteprima non avvia la missione né la sblocca nel profilo.</p>

<p><strong>Catalogo.</strong> Cerca un elemento per nome. Usa la stella per aggiungerlo ai preferiti o rimuoverlo e l’occhio per regolarne la visibilità in gioco. Se lo rimuovi dai preferiti, resta nel catalogo completo e la sua visibilità non cambia.</p>

<p><strong>Modifica sul fotogramma.</strong> Seleziona un elemento, spostalo e ridimensionalo. Usa la griglia e la vista a schermo intero per posizionarlo con precisione. Se il pannello mobile copre l’area che stai modificando, comprimilo o trascinalo dalla barra del titolo.</p>

<p><strong>Indicazioni e pulsanti.</strong> Controlla le dimensioni e l’opacità dei pulsanti, i messaggi di interazione e l’indicazione per saltare le scene. Confronta le etichette brevi con quelle lunghe. Anche con la visibilità attivata, alcuni avvisi compaiono solo quando si verifica l’evento corrispondente.</p>

<p><strong>Salvare un layout.</strong> Dare al layout un nome, quindi riaprire l'editor HUD nello stesso profilo. Controllare il nome preimpostato, i preferiti e la posizione del pannello galleggiante. Se il launcher non può confermare un salvataggio, controllare il profilo selezionato prima di provare di nuovo. Tenere la preimpostazione precedente fino a sapere quale layout è attivo. Prima di reset, confermare quale preimpostazione è selezionata.</p>

#### Eventi dell’HUD e come saltare i filmati

<p><strong>Indicazioni a schermo.</strong> L’icona di ogni azione rispecchia l’assegnazione attuale. Per posizionarla usa il gruppo corrispondente dell’HUD. Quando modifichi la scala, lascia spazio per nomi lunghi, numeri e simboli dei tasti. Verifica la disposizione nelle varie modalità di gioco.</p>

<p><strong>Elementi transitori.</strong> I cambi di equipaggiamento, gli avvisi e le interazioni dipendono dagli eventi di gioco. Un elemento abilitato può apparire quando si verifica l’evento corrispondente. L’editor può tenere visibile un esempio per permetterti di posizionarlo.</p>

<p><strong>Video.</strong> Tenere premuto il pulsante indicato fino a quando l'anello non si riempie per saltare la sequenza corrente. Releasing cancella presto il conto alla rovescia. Tenerlo di nuovo porta un prompt nascosto indietro in vista.</p>
</details>

## Capire le statistiche mancanti

Un trattino può significare che non c'è valore registrato. Un vecchio salvataggio può predire un contatore. Un timestamp mancante non viene sostituito con la data di importazione. Non aggiungere una ripartizione al totale che descrive.

[Leggi i dati e la rete](TECHNOLOGY.md#dati-locali-e-accesso-alla-rete) · [Segnala un errore nella documentazione](../CONTRIBUTING.md)

---

[Primi passi](../README.md#primi-passi) · [Gestione dei profili](Profiles.md) · [Traccia i trofei](Profiles.md#trofei-locali)

[Controlli e report dei dispositivi](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml)

---

<sub>[↑ Torna alle impostazioni del giocatore](README.md#impostazioni-del-giocatore) · [Tutte le guide](README.md) · [Ricevere assistenza](../SUPPORT.md#soluzioni-per-sintomo)</sub>
