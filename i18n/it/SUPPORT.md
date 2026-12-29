# Assistenza

[<kbd><img src="../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../SUPPORT.md) [<kbd><img src="../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../ru/SUPPORT.md) [<kbd><img src="../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../de/SUPPORT.md) [<kbd><img src="../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../fr/SUPPORT.md) [<kbd><img src="../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../es/SUPPORT.md) **[<kbd><img src="../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](SUPPORT.md)** [<kbd><img src="../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../pl/SUPPORT.md) [<kbd><img src="../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../ja/SUPPORT.md)

<sub>[<picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](README.md#primi-passi) › [Tutte le guide](docs/README.md) › [🛟 Risoluzione dei problemi](docs/README.md#risoluzione-dei-problemi)</sub>

[Segnalare un errore](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) · [Cerca tra le segnalazioni esistenti](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue) · [Segui le mie segnalazioni](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+author%3A%40me) · [Cosa includere](docs/Reports.md#cosa-includere)

[Limiti noti e test mancanti](docs/Feedback.md#limiti-noti-e-test-mancanti) · [Miglioramenti recenti](docs/Feedback.md#miglioramenti-recenti-da-verificare) · [Proporre un miglioramento](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

[Verificare una correzione segnalata](docs/Reports.md#verificare-una-correzione-segnalata) · [Domande frequenti](#domande-frequenti) · [Discussioni della comunità](docs/Community.md) · [Scegli un modulo di segnalazione](#scegli-un-modulo-di-segnalazione) · [Sicurezza](SECURITY.md)

## Soluzioni per sintomo

| Cos'e' successo? | Primi passi |
| --- | --- |
| Non riesco a selezionare Gioca | [Verifica il motivo del blocco](#perché-il-pulsante-gioca-è-bloccato) · [Errore di importazione o del firmware](#segnalazioni-sulla-configurazione) |
| Il launcher è vuoto o il gioco non si aprirà | [Controlla la prima finestra](#problemi-di-avvio-e-schermate-nere) |
| L'immagine sembra sbagliata | [Sfocatura, contorni luminosi o ritagli](#verifiche-visive) · [Movimento irregolare](docs/PLAYER.md#grafica-e-prestazioni) |
| Un pulsante si comporta inaspettatamente | [Input doppi o indicazioni a schermo che cambiano](#input-doppi-e-indicazioni-a-schermo-che-cambiano) · [Rilevamento del controller](#verifiche-dei-dispositivi-di-input) |
| Il suono manca o fuori dalla sincronizzazione | [Dialoghi, filmati e interruzioni audio](#audio-e-filmati) · [Correzione del ritardo audio](docs/PLAYER.md#correzione-del-ritardo-audio) |
| Il progresso sembra mancare | [Controlla il tuo profilo prima di salvare di nuovo](docs/Profiles.md#progressi-mancanti) |

## Trova una risposta

| Domanda | Guida |
| --- | --- |
| C'è un download? | [Disponibilità e FAQ](#domande-frequenti) |
| Di quale edizione ho bisogno? | [Trova la lingua, l’ID del titolo e la versione](docs/Editions.md#cerca-una-lingua-del-gioco) |
| Perché il launcher e il gioco utilizzano lingue diverse? | [Controllare entrambe le impostazioni della lingua](docs/Editions.md#quale-impostazione-linguistica-dovrei-cambiare) |
| Perché il launcher compila ombrelli? | [Codice del gioco e preparazione grafica](docs/TECHNOLOGY.md#cosa-viene-compilato-sul-mio-pc) |
| Come importare una copia? | [Installazione e software di sistema](docs/Installation.md) |
| Setup si è fermato mentre stavo creando un giocatore | [Riprendi o annulla la configurazione del profilo](docs/Profiles.md#riprendi-la-configurazione-del-profilo) |
| Il mio soprannome è scomparso o un rinominato non è riuscito | [Controllare il nome salvato e gli strumenti del profilo](docs/Profiles.md#riprendi-la-configurazione-del-profilo) · [Segnala un problema con il profilo](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml) |
| Ho bisogno di una nuova versione, patch di gioco o firmware? | [Identifica l’aggiornamento e proteggi i salvataggi](docs/Installation.md#aggiornamenti) |
| Perché l'elenco dei supporter è vuoto o non aggiornato? | [Controlla la bacheca dei sostenitori e la connessione](#bacheca-dei-sostenitori) |
| Posso tenere i passaggi di configurazione offline? | [Ottieni la lista di controllo e un modulo di segnalazione vuoto](docs/Setup.md#crea-ununica-lista-di-controllo) |
| Come posso trasferirmi in un altro PC? | [Trasferire un giocatore](docs/Profiles.md#trasferire-il-profilo-su-un-altro-pc) · [Verifica il file ZIP](docs/Profiles.md#verifica-il-file-zip-prima-dellimportazione) · [Verificare i progressi](docs/Profiles.md#verificare-il-trasferimento) |
| Un reset rimuoverà il mio layout HUD? | [Confronta le opzioni di ripristino](docs/Profiles.md#prima-di-azzerare-i-progressi) |
| Dove sono i miei salvataggi e i miei trofei? | [Profili e backup](docs/Profiles.md) |
| Come faccio a cambiare il legame di sovrapposizione? | [Overlay in gioco](docs/PLAYER.md#overlay-in-gioco) |
| Cosa significano i numeri delle prestazioni? | [Metodologia dei benchmark](docs/Performance.md) |
| Dov'è un ambiente? | [Filtra l'indice delle impostazioni](docs/Settings.csv) |
| Quali sono le caratteristiche previste? | [Piano di sviluppo](docs/ROADMAP.md) |

## Scegli un modulo di segnalazione

Ricerca di problemi per sintomo prima. Aggiungi il ID del titolo e la versione di gioco se li conosci. Selezionare Nuovo problema e scegliere il modulo corrispondente. Se non è possibile accedere a Emissioni, mantenere una bozza locale. Lasciare le informazioni personali.

| Cos'e' successo? | Formulario | Che cosa aiuta la maggior parte |
| --- | --- | --- |
| Manca un salvataggio, un trofeo o un profilo | [Salvataggi e profili](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml) | [Controllare prima di scrivere nuovi dati](docs/Profiles.md#progressi-mancanti) |
| Un incidente, congelare o altro difetto | [Segnalare un errore](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) | [Primi sintomi e segnalazione sicura](docs/Reports.md) |
| Una guida è sbagliata o un link è rotto | [Feedback sulla documentazione](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml) | Pagine, titolo e correzione proposta |
| Importazione, controlli o lancio non possono essere finiti | [Configurazione del gioco e primo avvio](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) | Primo passo e formato sorgente senza successo · [Primo passo senza successo](#segnalazioni-sulla-configurazione) |
| Lingua inglese, traduzione o caratteri mancanti | [Problema di lingua o di testo](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) | [Controlla la lingua e l'edizione](docs/Feedback.md#segnala-un-problema-linguistico) |
| Il suono cade fuori o un film cade fuori dalla sincronizzazione | [Riproduzione di audio e filmati](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) | [Identificare la scena e l'output](#audio-e-filmati) |
| Un dispositivo, vincolante o prompt si comporta in modo errato | [Controlli e report dei dispositivi](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) | Controllare le fasi di ingresso e descrivere la prima differenza · [Verifica le fasi di elaborazione dell’input](#verifiche-dei-dispositivi-di-input) |
| Una scena, un'icona o un menu sembra sbagliato | [Difetto grafico o dell’HUD](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml) | Controlli visivi e scena esatta · [Verifiche visive](#verifiche-visive) |
| Hai misurato due configurazioni | [Confronto delle prestazioni](https://github.com/VasyanVC/Reclassified/issues/new?template=comparison.yml) | [Stessa scena e condizioni di campionamento](docs/Comparison.md) |
| Una funzione ha smesso di funzionare dopo un aggiornamento | [Regressione dopo un aggiornamento](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) | [Ultima versione funzionante e prima versione con il problema](docs/Comparison.md#quando-una-versione-presenta-una-regressione) |
| Stai condividendo un risultato di test strutturato | [Rapporto di prova versione privata](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml) | Passi e comportamento atteso |
| Un compito mancante o difficile | [Richiesta di una funzionalità](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) | [Esigenza del giocatore e risultato verificabile](#richieste-di-funzionalità) |

Se un difetto grafico è anche una regressione, file un rapporto di regressione e includere i controlli visivi. Chiunque abbia accesso al repository può leggere problemi, commenti e allegati. Descrivere il problema senza condividere i file da quella versione. Per le relazioni sensibili, seguire la [politica di sicurezza](SECURITY.md).

## Segnalazioni sulla configurazione

Utilizzare il proprio gioco legalmente acquistato e ufficiale, software di sistema <picture><img src="../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita non modificato. L'obiettivo è 3.74 o più tardi. Questa versione accetta solo 3.74. Se una PUP fallisce la verifica, segnala la versione e se la dimensione del file e <picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 corrispondono. Tenere il file privato. · [software di sistema PS Vita ufficiale, non modificato](docs/Installation.md#4-configura-il-software-di-sistema)

Inizia con la lista di controllo per la tua edizione. Segnala il primo passo che non è riuscito, anche se il sintomo finale è un pulsante Play non disponibile. · [checklist per la tua edizione](docs/Setup.md)

### Perché il pulsante Gioca è bloccato?

La serratura si sgombera quando il launcher riconosce sia il software di gioco e di sistema e termina la preparazione di shader. Controllare le due righe sotto Giocare in ordine.

| Che cosa vedi | Prossimo passo | Se fallisce ancora |
| --- | --- | --- |
| La configurazione del gioco è incompleta | Controllare il gioco di base e il software di patch e sistema opzionale separatamente. Dopo l'aggiunta di file o la scelta di una lingua, selezionare Controllare e applicare. Senza modifiche in sospeso, utilizzare Check. · [gioco base e patch opzionale](docs/Installation.md#3-importa-il-gioco) · [software di sistema](docs/Installation.md#4-configura-il-software-di-sistema) | Per le importazioni, includere il formato, gli ID del titolo e lo spazio libero sulle unità temporanee e librerie. |
| Il launcher non può confermare il risultato | Controllare il profilo attivo e la selezione salvata prima di ripetere l'azione. · [profilo attivo e selezione salvata](docs/Profiles.md#riprendi-la-configurazione-del-profilo) | Se lo stesso passo ti blocca di nuovo, segnala l'ultima azione e il messaggio che hai visto. |
| La cartella del software di sistema esiste ma la configurazione chiede ancora una PUP | [Reinstallare da <picture><img src="../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony o selezionare l'originale 3.74 PUP](docs/Installation.md#4-configura-il-software-di-sistema). Il launcher controlla tre file richiesti all'interno dell'installazione. | Conserva la cartella esistente. Indica la versione del launcher, il metodo usato e il messaggio visualizzato. Ometti i percorsi locali. |
| Il setup è completo e la preparazione del shader è disponibile | Avviare la preparazione dell'ombrellone. Un autista o il cambio di edizione può richiedere un altro passaggio. · [cambio del driver o dell’edizione](docs/Installation.md#aggiornamenti) | Notare lo GPU, il driver e l'ultimo progresso visibile. |
| La preparazione Shader è in esecuzione e il suo pulsante è disabilitato | Il pulsante rimane disattivato mentre il lavoro è in corso. | Se il progresso si ferma, includere quanto tempo il display è rimasto invariato e se il launcher ha risposto. |
| <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows segnala l'errore 183 durante la preparazione | Controllare se è disponibile una libreria spostata di recente o un'unità esterna. Conservare i file esistenti e i link delle cartelle. Un obiettivo mancante per una cartella di cattura opzionale non dovrebbe più bloccare Play. | Segnala il problema di installazione sotto la preparazione di Shader. Includere il codice di errore e l'ultimo passo che ha funzionato. Ridurre i percorsi personali. · [Segnala il problema di configurazione](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| Entrambe le righe sono complete ma la serratura rimane | Controllare l'edizione attiva e la versione prima di cambiare le impostazioni. | Segnala entrambi gli stati di riga e qualsiasi messaggio vicino a Play. |
| Il gioco è sbloccato ma il gioco non appare mai | Si noti se si apre una finestra e se si sente il suono. | [Trova il sintomo di avvio corrispondente](#problemi-di-avvio-e-schermate-nere). |

Utilizzare problemi → Nuovo numero → Configurazione del gioco e primo lancio se i problemi sono disponibili. Se l'importazione si è fermata prima del rilevamento, scegliere Sconosciuto. Non inviare file, percorsi completi, account o registri. Per un errore nella lista di controllo stesso, scegli il feedback della documentazione.

### Problemi di avvio e schermate nere

**Quale finestra hai visto l'ultima volta?** Uno schermo nero da solo non ci dice se il gioco si è schiantato. Usa la partita più vicina qui sotto. Se una versione precedente ha funzionato alle stesse condizioni, [segnalare una regressione](docs/Reports.md#prima-funzionava) invece di aprire due problemi.

| Che cosa hai osservato | Cosa controllare o includere | Dove denunciarlo |
| --- | --- | --- |
| 🪟 Il launcher si apre ma i suoi menu non appaiono mai | Controllare il requisito [<picture><img src="../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2](docs/Installation.md#requisiti). Menzione se i controlli del launcher sono apparsi. | Configurazione → Finestra o menu del launcher · [Installazione](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| 📂 <picture><img src="../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ segnala i file mancanti, o i profili smettere di caricare dopo una mossa | Inizia dall'installazione originale e completa. La cartella di anteprima da sola non può caricare un giocatore. Tenere intatti i profili e i backup. Menzione quale cartella hai spostato, senza condividere un percorso personale. | Configurazione → Finestra o menu del launcher · [Installazione](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| ▶️ Il gioco era disponibile, ma non è apparso nessuna finestra di gioco | Notare l'ultimo messaggio sotto Play e se il launcher è rimasto aperto o restituito. | [Setup](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) → Gioca o prima finestra |
| 🔊 La finestra di gioco rimane nera, ma il feedback del suono o del menu continua | Si noti ciò che si poteva sentire, se avete mai visto un'immagine, e la modalità GPU e visualizzazione in uso. | [Grafica](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml) → Schermo nero con feedback audio o input |
| ⏳ La prima finestra rimane vuota senza alcun chiaro segno di progresso | Date il tempo approssimativo che avete aspettato. Se l'audio è stato disattivato, dire così. | [Setup](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) → Gioca o prima finestra |
| 🚪 La finestra di gioco si è chiusa inaspettatamente | Identificare l'ultima schermata che hai visto e se il launcher è tornato. Includi qualsiasi messaggio di errore breve e reciso. | [Bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) → Crash o uscita inaspettata |

<sub>[Cerca segnalazioni precedenti di schermate nere](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22black+screen%22+sort%3Aupdated-desc) · [Verifica un problema durante un filmato](#audio-e-filmati) · [Salvare un report offline](docs/Community.md#modello-di-segnalazione)</sub>

*Esempio* · “Ho selezionato Play. La finestra di gioco rimase nera per circa 30 secondi. Ho sentito la musica del menu e un suono quando ho spostato la selezione. La finestra è rimasta aperta.”

Non navigare in modo cieco, resettare il profilo o eliminare i salva per riprodurre il problema.

## Verifiche dei dispositivi di input

Utilizzare un profilo di prova separato se è necessario modificare una configurazione di lavoro. Registra la versione e, se noto, il ID del titolo e la versione di gioco. Scegliere Non applicabile se non hai selezionato un gioco o Sconosciuto se il rilevamento non è riuscito. Se il modulo ha un'unica opzione per entrambi, selezionalo e spiega dove ti sei fermato.

| Fase | Cosa controllare | Cosa includere |
| --- | --- | --- |
| Rilevazione | Il launcher vede il dispositivo prima di giocare? | Indica il modello, il tipo di connessione ed eventuali software di rimappatura dei comandi. Ometti gli identificativi dei dispositivi. |
| Assegnazione | L'azione salvata corrisponde al tuo input? | Modalità attiva, azione assegnata e se sopravvive a un riavvio. |
| Prompt | L'azione funziona mentre appare il simbolo sbagliato? | Il layout del simbolo selezionato, la lingua e l'ultimo dispositivo attivo. |
| Overlay | Il suggerimento corrisponde alla scorciatoia assegnata? | Controllare il profilo attivo e utilizzare un pulsante chiave o controller. I pulsanti del mouse e gli assi del bastone non possono attivare l'overlay. |
| Feedback | Un'azione funziona senza la sua risposta fisica prevista? | Descrivi la vibrazione o il movimento separatamente. La rilevazione da sola non conferma né una. |

Per un simbolo sbagliato con un'azione di lavoro, utilizzare Controls e report del dispositivo. Per un'icona correttamente selezionata che viene ritagliata o disegnata nel posto sbagliato, utilizzare Grafica o difetto HUD. Se una versione precedente ha funzionato, utilizzare una Regressione dopo un rapporto di aggiornamento e includere i dettagli di input.

[Impostazioni di controllo](docs/PLAYER.md#comandi) · [Dispositivi verificati](docs/PLAYER.md#comandi-nella-versione-di-prova) · [Indice delle impostazioni](docs/Settings.csv)

### Input doppi e indicazioni a schermo che cambiano

In un menu con diverse righe, toccare una direzione una volta e rilasciarlo. Tenere la finestra a fuoco e lasciare il mouse ancora. Guarda la selezione e i simboli del pulsante separatamente.

| Che cosa vedi | Prossimo controllo |
| --- | --- |
| La selezione si muove due volte | Ripeti con un solo tocco di tastiera nello stesso menu. Si noti quale dispositivo ripete e se accade nel launcher, il gioco o entrambi. |
| Una pressa innesca due azioni diverse | In [Controls](docs/PLAYER.md#comandi), confrontare i due incarichi nel profilo attivo. Se si utilizza un ripetitore, verificare se invia anche una chiave della tastiera. |
| La selezione si muove una volta, ma i simboli commutano | In Auto, prova la tastiera e il controller a sua volta. Si prevede un cambiamento dopo l'accensione dei dispositivi. Notare se i simboli si spostano indietro mentre l'altro dispositivo è inattivo. |
| L'azione funziona ma il simbolo rimane sbagliato | Confrontare il layout del simbolo selezionato con il prompt. Lasciare il legame di lavoro in atto. |

[Cerca segnalazioni sui comandi](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Ainput+sort%3Aupdated-desc) · [Segnala un problema con i comandi](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml)

<details><summary>Copia un breve confronto su un problema o un follow-up</summary>

```text
Build e menu o scena:
Dispositivo, connessione e software di mappatura dei comandi:
Una pressione di un pulsante del controller:
Una pressione di un tasto della tastiera:
Simboli prima e dopo:
```

Se non hai potuto effettuare un confronto, indica "non testato". Ometti i nomi dei profili e gli identificativi dei dispositivi.

</details>

### Verifiche del controller

**Un pulsante, tre osservazioni.** In un menu è possibile utilizzare in modo sicuro, notare il pulsante fisico, l'azione assegnata in [Controls](docs/PLAYER.md#comandi), e ciò che effettivamente è accaduto. Se l'azione è corretta, ma l'icona differisce, registrare il layout del simbolo. Se una singola pressa si muove due volte, controllare i [doppi ingressi](#input-doppi-e-indicazioni-a-schermo-che-cambiano) prima.

**Cerca i rapporti precedenti** · [<picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22DualSense%22+sort%3Aupdated-desc) · [<picture><img src="../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Steam Input](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22Steam+Input%22+sort%3Aupdated-desc) · [<picture><img src="../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22Bluetooth%22+sort%3Aupdated-desc) · [Vibrazione](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22Vibration%22+sort%3Aupdated-desc)

Queste ricerche includono questioni chiuse. Una menzione di un dispositivo in un rapporto non dice nulla sul supporto ufficiale.

<details><summary>Il mio controller viene rilevato ma una funzione non riesce</summary>

Iniziare con un pulsante che si utilizza già. Controllare se risponde nel launcher e durante il gioco. Se solo un prompt sembra sbagliato, registrare il layout del simbolo attivo prima di cambiarlo.

| Sintomo | Un confronto utile |
| --- | --- |
| Una singola pressa si muove due volte | Se si utilizza un ripetitore e può tranquillamente fermarlo, confrontare la stessa azione del menu con un solo percorso di input attivo. Ripristinare la configurazione originale in seguito. |
| Nessuna vibrazione | Con il launcher in messa a fuoco, prova la vibrazione di prova una volta ad una bassa resistenza sopra lo zero. Il pulsante era mancante, disattivato o disponibile? Segnala il tipo di connessione, poi descrivi un evento in-game separatamente. Smettila se l'effetto è scomodo. · [Verifica la vibrazione](docs/PLAYER.md#controller-levette-movimento-e-vibrazione) |
| Il movimento manca. | Segnala il movimento separatamente dai pulsanti ordinari. Un controller può esporre i pulsanti attraverso uno strato di mappatura senza esporre i suoi sensori. |
| Solo una connessione funziona | Se si utilizza già sia USB che <picture><img src="../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth, confrontare la stessa azione sulla stessa versione e profilo. Lascia le connessioni non testate in bianco nelle tue note. |

**Esempio** · “ <picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense sopra USB. Lo stesso pulsante funziona nel launcher e nel gioco. Con la finestra concentrata, l'azione funziona, ma non sento vibrazioni. Non ho testato <picture><img src="../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth.”

</details>

[Segnala un problema con i comandi](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) · [Condividi un test di successo](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml)

## Audio e filmati

Tenere la riproduzione a un livello confortevole. Descrivi il primo cambiamento che hai notato. Non è necessario registrare.

<details><summary>🎧 Il suono è scomparso dopo i dispositivi di commutazione</summary>

Controllare quale uscita <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows selezionato. Notare se altre applicazioni ancora giocare attraverso di esso e se il cambiamento è accaduto prima o dopo Play. Se l'anteprima del launcher e il gioco utilizzano uscite diverse, descrivere ciascuno separatamente.

Dopo aver collegato o staccato le cuffie, aprire Audio nell'overlay. Aggiorna l'elenco con le frecce circolari. Auto segue l'output predefinito durante il gioco. Selezionare un dispositivo per nome per continuare a utilizzarlo. In Volume Mixer, controlla l'output del gioco, il volume e lo stato muto per quel dispositivo. [Ulteriori informazioni sull'output e sui tempi](docs/PLAYER.md#audio-campioni-e-sincronizzazione)

*Esempio* · “Ho passato dai diffusori a un auricolare <picture><img src="../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth durante un film. Altre applicazioni hanno usato l'auricolare. Il film è andato in silenzio, ma il menu successivo aveva il suono.”

[Segnala un problema audio](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) · [Controllare le impostazioni audio](docs/PLAYER.md#audio-e-sincronizzazione)

</details>

| Osservazione | Controllare prima della segnalazione |
| --- | --- |
| Il dialogo è silenzioso ma la musica suona | Controllare i livelli di master e dialogo separatamente. Identificare la lingua di gioco selezionata e il ID del titolo. |
| Un campione di menu differisce da una missione | Il campione vocale è russo nell'interfaccia russa e inglese altrimenti. Il dialogo nel gioco dipende dall'edizione e dalla lingua di gioco selezionata. Per il testo errato, utilizzare il feedback della lingua. · [osservazioni sulla lingua](docs/Feedback.md#segnala-un-problema-linguistico) |
| La musica dello schermo di casa è silenziosa | Controllare il record, l'altoparlante e il volume nel menu. Se il giocatore è nascosto, chiudi il menu del profilo e ingrandisci la finestra. Se un trattino sostituisce la percentuale di volume, selezionare il record per riprovare. · [lettore del menu](docs/PLAYER.md#musica-del-menu) |
| Solo un film suona diverso | Una colonna sonora può essere preimpostata. Nota se l'audio di gioco è normale prima e dopo il film. |
| Il suono è costantemente presto o tardi | Provare la correzione di ritardo audio. Se questo è iniziato dopo l'uscita di commutazione, registrare il tipo di uscita e il valore originale in ms. · [Correzione del ritardo audio](docs/PLAYER.md#correzione-del-ritardo-audio) |
| Un film inizia in sincronia e deriva | Confronta l'inizio e la fine dello stesso film. Notare quando il divario diventa evidente e se persiste quando il gameplay riprende. |
| Spazzole sonore o tagli fuori | Tenere il ritardo invariato. Si noti se il discorso, la musica e gli effetti si rompono insieme. Controllare se l'immagine anche balbetta in quel momento utilizzando il frame pacing vista. · [cornice vista pavimentazione](docs/PLAYER.md#grafica-e-prestazioni) |

[Cerca segnalazioni aperte sulla riproduzione](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aaudio-video+sort%3Aupdated-desc) · [Impostazioni audio](docs/PLAYER.md#audio-e-sincronizzazione) · [Invia una segnalazione sulla riproduzione](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml)

Se una versione precedente ha funzionato, utilizzare il modulo di regressione una volta e includere i dettagli audio lì. · [forma di regressione](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml)

## Verifiche visive

Rivisitare la stessa vista in un profilo di prova. Tenere la fotocamera ancora e cambiare una impostazione alla volta. Registra il valore originale in modo da poterlo ripristinare.

| Che cosa vedi | Un confronto per fare |
| --- | --- |
| La scena sembra morbida ma la sovrapposizione è affilata | Mantenere la dimensione della finestra fissa. Confronta due impostazioni di risoluzione Render adiacenti su un bordo lontano. Si noti se i dettagli cambiano e controllano i tempi della cornice. · [tempi di cornice](docs/PLAYER.md#grafica-e-prestazioni) |
| Profondi luminosi circondano gli oggetti | Disattiva <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR, porta la nitidezza <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS a zero e confronta lo stesso bordo. Lascia invariato l’antialiasing. |
| <picture><img src="../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA o affilatura è bloccata | Spegnere [<picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR](docs/PLAYER.md#amd-fsr) per regolare i controlli. |
| Gli oggetti in movimento lasciano i sentieri | Confrontare lo stesso movimento della fotocamera in Qualità, Native AA e con <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR off. Mantenere la dimensione dell'uscita e il tappo del fotogramma fisso. |
| Il launcher chiede una versione <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR | Scegli 3.1.6 o 2.3.4 in Grafica anche se <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR è disattivato. Salva e verifica che gli shader siano pronti. |
| Un'etichetta HUD esegue lo schermo | Nell'[editor HUD](docs/PLAYER.md#editor-hud), selezionare la modalità e la scena corrispondenti. Confronta l'anteprima con lo stesso evento in gioco. Notare il bordo ritagliato, la lingua e il layout dei simboli. |
| Solo la sovrapposizione è tagliata | Fare doppio clic sul bordo destro dell'overlay per ripristinare la sua larghezza al 100%. Il monitor delle prestazioni ha la sua dimensione impostata. · [bordo destro del sovrapposizione](docs/PLAYER.md#overlay-in-gioco) |
| L'intero quadro è ritagliato | Tenere la risoluzione del render fisso e confrontare le viste finestrate e a schermo intero. Registrare la risoluzione di output e quali bordi sono mancanti in ogni vista. |

Segnala un numero di grafica o HUD con la versione, versione di gioco, GPU, driver e i due valori che hai confrontato. Se un pulsante funziona ma mostra il simbolo sbagliato, seguire i controlli di input. · [Segnala un problema grafico o dell’HUD](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml) · [assegni di ingresso](#verifiche-dei-dispositivi-di-input)

## Bacheca dei sostenitori

Aprire la scheda Supporter sulla schermata iniziale. In una finestra più grande, la scheda è già visibile. Puoi giocare senza un account <picture><img src="../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty o un contributo.

| Che cosa vedi | Cosa fare |
| --- | --- |
| Caricamento dei sostenitori... | Il launcher è ancora in attesa della prima lista. Si può continuare a utilizzarlo. |
| Il consiglio non ha nomi | Una volta visualizzati i nomi, espandere la scheda per cercare o selezionare un livello. |
| La lista non è disponibile | Controllare la connessione e tornare alla schermata iniziale. Il launcher si attiva automaticamente. · [rimbalza automaticamente](docs/TECHNOLOGY.md#dati-locali-e-accesso-alla-rete) |
| Una lista più vecchia è visibile | Chiudere il codice QR ingrandito, quindi chiudere la scheda espansa per vedere qualsiasi aggiornamento in sospeso. Controllare la lista pubblica se è necessario confrontarla. · [elenco pubblico](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae) |
| Un soprannome sembra mancare | Cancellare la ricerca e controllare il gruppo giusto. <picture><img src="../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC aggiunge le voci manualmente. Un pagamento da solo non aggiorna la scheda. |

<sub>[Come si organizza la lista](docs/Projects.md#bacheca-dei-sostenitori) · [Cosa scarica il launcher](docs/TECHNOLOGY.md#dati-locali-e-accesso-alla-rete)</sub>

Mantenere le ricevute, i dettagli di pagamento e le informazioni di contatto personali dai rapporti <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub.

## Richieste di funzionalità

Leggi prima la [roadmap](docs/ROADMAP.md) e i controlli attuali. Spiegare il compito e un modo per controllare il successo. Una richiesta di accessibilità utile può descrivere una barriera senza rivelare informazioni mediche. · [controlli correnti](docs/PLAYER.md#comandi)

Esempio di richiesta — Un giocatore che utilizza un display remoto ha bisogno di testo più grande in un menu. Un test utile è se l'etichetta più lunga rimane visibile dopo aver applicato la nuova scala e riaprire quel menu. Questo esempio non implica una funzione pianificata.

## Scegli un canale

Utilizzare [Discussioni](docs/Community.md#scegli-un-canale) per domande e idee. Per un errore nelle guide, identificare la pagina, la voce e la correzione suggerita. Solo i tester con accesso alla versione denominata devono presentare un rapporto di versione.

Scrivi in inglese. Escludi informazioni private, file di gioco, chiavi e firmware. Seguire la [politica di sicurezza](SECURITY.md) per relazioni sensibili.

[Linee guida per contribuire](CONTRIBUTING.md) · [Torna al README](README.md#primi-passi)

## Domande frequenti

[Account e privacy](#account-privacy-e-dati-locali) · [Aggiornamenti e verifica dei file](#aggiornamenti-firme-e-file-pubblicati)

**Posso scaricarlo o versione da fonte?**
Questo repository contiene documentazione e risorse di progetto. Non include una versione giocabile, un installatore, o il codice sorgente completo. <picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified è un progetto indipendente e non commerciale. Non è stata annunciata nessuna data di rilascio.

<details><summary>📦 Ho un file ZIP. Cosa contiene?</summary>

| Da dove viene | Che cosa contiene | Cosa fare con esso |
| --- | --- | --- |
| **Codice → Scarica ZIP** | Un'istantanea di questo repository | Apri l'indice di guida. Non c'è nessun programma di installazione di gioco. · [indice delle guide](docs/README.md) |
| Artefatto di **Actions** denominato `Reclassified-setup-…` | Una lista di controllo offline, l'indice delle impostazioni, la bozza dei report e il manifesto di checksum | [Verificare i file della lista di controllo](docs/Setup.md#crea-ununica-lista-di-controllo) prima di modificarli. |
| **Esportazione del profilo** nel launcher | Dati personali del giocatore | Mantieni la riservatezza. Scopri [come trasferire un profilo](docs/Profiles.md#trasferire-il-profilo-su-un-altro-pc). |

Nessuno di questi archivi è un rilascio giocabile. Se non è possibile identificare un ZIP, non importarlo come un gioco o un profilo.

</details>

**Posso farlo funzionare sul mio dispositivo?**<br>
La versione interna funziona su <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. I porti previsti iniziano con <picture><img src="../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux e <picture><img src="../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android insieme a mods, seguiti da <picture><img src="../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS con Vita Sync e poi l'originale <picture><img src="../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch. Un porto <picture><img src="../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U rimane tentativo. Vedi la sequenza di sviluppo. Per confrontare il tuo PC con i test registrati, inizia con l'hardware e la modalità di alimentazione. · [porti pianificati](docs/Installation.md#piattaforme) · [Vedere la sequenza di sviluppo](docs/ROADMAP.md#ordine-di-sviluppo-per-piattaforma) · [modalità hardware e di potenza](docs/Installation.md#confronta-il-tuo-pc)

**Posso usare <picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified con un altro gioco <picture><img src="../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita?**<br>
<picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified funziona solo <picture><img src="../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty: Black Ops Declassified. Controlla le [edizioni supportate](docs/Editions.md) per questo gioco. Per altri titoli, vedere [<picture><img src="../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ).

**Ha bisogno di un account o di una connessione costante?**
Il launcher utilizza profili locali. Una volta completata la configurazione, puoi giocare offline senza un account di progetto. La scheda di supporto, i controlli di rilascio configurati, i download di software di sistema e le pagine esterne utilizzano la rete. · [bacheca dei sostenitori](#bacheca-dei-sostenitori)

**Posso cambiare la lingua del menu senza cambiare le voci?**
Si'. L'anteprima della voce utilizza il russo per l'interfaccia russa e l'inglese per le altre sette lingue. L'edizione di gioco selezionata e la lingua di gioco determinano il dialogo che si sente in gioco. L'applicazione di una lingua di gioco nella configurazione di gioco imposta anche il launcher e le lingue di sovrapposizione. È quindi possibile modificare la lingua di lancio e sovrapposizione condivisa nel menu del profilo senza cambiare la lingua di gioco.

**Perché ci sono sei versioni per otto combinazioni?**
Le quattro edizioni 1.00 <picture><img src="../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;usano ciascuna un eseguibile separato. A 1.02 l'edizione US ha il suo eseguibile. Gli altri tre utilizzano un eseguibile condiviso con i rispettivi dati regionali.

**Cambiare la HUD influisce sui miei salvataggi?**
Una preimpostazione cambia il layout. La scelta di un'altra scena nell'editore non inizia una missione o un cambiamento che le missioni vengono sbloccate.

**Due persone possono condividere la stessa installazione?**
Si'. Dare a ciascun giocatore un profilo separato. È possibile esportare un profilo senza esportare il gioco o le impostazioni di un altro giocatore.

**Perche' la mia pratica e' sparita?**

La pratica offline su 1.02 utilizza un salvataggio temporaneo e trofei separati. Uscire dalla sessione, disabilitare tutti i modificatori di combattimento e lanciare di nuovo per tornare al salvataggio principale. Persistono modifiche dirette ai risultati del profilo. Se manca il normale progresso, controlla il profilo attivo e i filtri prima di importare un backup. · [Allenamento offline](docs/Profiles.md#esercitazioni-offline-e-registri-locali) · [controllare il profilo attivo e filtri](docs/Profiles.md#progressi-mancanti)

## Account, privacy e dati locali

[Account](#accesso-a-internet-registrazione-e-abbonamenti) · [Trasferimenti dati](#dati-privacy-e-connessioni-di-rete) · [Accesso locale](#dove-vengono-elaborati-i-dati-e-chi-può-accedervi)

### Accesso a Internet, registrazione e abbonamenti

**Uso locale.** Una volta che il gioco e i componenti richiesti sono impostati, il gameplay single-player e la visualizzazione dei dati locali non richiedono alcuna connessione continua. Scaricare software di sistema, aggiornare la scheda di supporto, controllare per le versioni e visitare le pagine esterne utilizzare la connessione internet. È possibile continuare a utilizzare i file preparati durante le interruzioni del sito.

**Account.** <picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified non richiede registrazione, indirizzo email, verifica telefonica, abbonamento o carta di pagamento. Il launcher non gestisce mailing list e non raccoglie indirizzi email. Ogni giocatore sceglie il nome del proprio profilo locale. Se intendi condividere screenshot, evita di inserire recapiti personali.

### Dati, privacy e connessioni di rete

**Sul tuo PC.** Il launcher legge i file selezionati e le informazioni sui dispositivi. Salva in locale le impostazioni, il soprannome, l’avatar, i progressi, i trofei, il tempo di gioco e i contatori di gioco. Il monitoraggio usa le misurazioni delle prestazioni. I registri diagnostici possono includere percorsi dei file, versioni ed errori.

**Trasferimenti dati.** Il launcher non invia statistiche di gioco, salva o archivi di profilo all'autore. Il gioco locale non richiede alcun caricamento del gioco su un server di progetto. Vedere [Aggiornamenti, download e siti esterni](#aggiornamenti-download-e-siti-esterni) per dettagli su richieste esterne.

**Servizi di gioco.** Multiplayer non è attualmente disponibile. Può essere lanciato durante il lavoro sui porti e mod <picture><img src="../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux e <picture><img src="../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android, o durante la fase <picture><img src="../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS. Non è stata fissata nessuna data. [Piano multigiocatore](docs/ROADMAP.md#multigiocatore)

La versione corrente non si connette ai server di gioco ufficiali, accedi a un account online o sincronizza i trofei <picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation. I trofei dei profili e i risultati riflettono il gioco locale.

Prima di condividere una registrazione, controlla l’intestazione dell’overlay e le notifiche. Potrebbero essere visibili il tuo nome giocatore, il tuo avatar e i tuoi trofei. Per segnalare un errore, ritaglia l’immagine in modo da mostrare solo l’area interessata.

### Dove vengono elaborati i dati e chi può accedervi

**Metadati.** La verifica dei file usa percorsi locali, identificativi delle edizioni, dimensioni dei file, date di modifica e checksum. Il gioco elabora gli input, i dati dei sensori e i tempi per fotogramma sul tuo PC.

**Accesso e conservazione dei dati.** Le autorizzazioni di <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows regolano l’accesso ai file. I profili dei giocatori mantengono separate le impostazioni dell’applicazione, ma non offrono protezione con password né crittografia. I percorsi di rete e le cartelle sincronizzate con il cloud possono trasferire copie tramite i propri servizi, indipendentemente dal launcher.

## Aggiornamenti, firme e file pubblicati

[Richieste di rete](#aggiornamenti-download-e-siti-esterni) · [Verificare un file](#certificati-firme-digitali-e-verifica-dei-file) · [File della versione pubblicata](#versioni-pubblicate-codice-sorgente-e-launcher-di-terze-parti)

### Aggiornamenti, download e siti esterni

**Shell.** [<picture><img src="../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2](https://developer.microsoft.com/microsoft-edge/webview2/) mappa l'indirizzo virtuale riclassificato.local alla directory locale di `LauncherWeb`. L'aiuto di lettura, la visualizzazione dei loghi e la ricerca del testo non richiedono alcun download del sito web. Scansione di un codice QR consente di aprire la corrispondente pagina <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub o <picture><img src="../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty sul dispositivo. · `reclassified.local`

**Sostenitore.** Il launcher controlla un elenco pubblico su <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Gist quando si raggiunge la schermata iniziale. Mentre questa schermata è visibile, il launcher controlla di nuovo circa una volta all'ora e quando la connessione ritorna. Se un assegno fallisce, si ricarica dopo un minuto e gradualmente aumenta il ritardo a 15 minuti. Memorizza l'ultimo elenco valido localmente e non invia nessun profilo, salva o dati di pagamento con la richiesta. Vedi la risoluzione dei problemi del consiglio. · [risoluzione dei problemi della scheda](#bacheca-dei-sostenitori)

**<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Verifica della disponibilità di nuove versioni.** Se il pacchetto indica un repository per le versioni pubblicate, all’avvio il launcher può consultare [`api.github.com`](https://docs.github.com/en/rest) per verificare l’ultima versione disponibile. Il confronto delle versioni avviene in locale. La richiesta non include file del profilo, l’archivio del gioco o statistiche di gioco. Se non è configurato alcun repository, il launcher usa le informazioni sulla versione disponibili in locale.

**Download su richiesta.** Scarica i contatti il sito web di <picture><img src="../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony e il server di aggiornamento. Il launcher controlla la dimensione completa e [<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256](https://csrc.nist.gov/pubs/fips/180-4/upd1/final) dell'aggiornamento scaricato 3.74 prima dell'installazione e rifiuta un errore. È possibile verificare la propria PUP compatibile offline.

**Servizi di terze parti.** Le guide esterne e le pagine del progetto si aprono nel browser su tua richiesta. Il sito può ricevere il tuo indirizzo di rete e le intestazioni tecniche della richiesta. A questo traffico si applicano le regole del sito. Questi dati sono distinti dalle statistiche di combattimento locali.

Il menu del profilo mostra la versione installata. Questa versione non ha sorgente di aggiornamento configurata. Il repository del progetto contiene documentazione e risorse di supporto. Per aprirlo, accedi a un account <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub con accesso a questo repository privato. La sua ZIP non include una versione giocabile. Nelle versioni collegate a [GitHub Releases](https://github.com/VasyanVC/Reclassified/releases), selezionare Controllare gli aggiornamenti accanto alla versione. Se è disponibile un nuovo rilascio, Cosa c'è di nuovo? mostra le sue note e Download apre il rilascio su GitHub. Nulla viene installato automaticamente. · [archivio del progetto](https://github.com/VasyanVC/Reclassified)

### Certificati, firme digitali e verifica dei file

**Firma dell'editore.** `Launcher.exe`, `LauncherShell.exe` e `game_cascade.exe` nella versione ispezionata non avevano firma [<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Authenticode](https://learn.microsoft.com/en-us/windows-hardware/drivers/install/authenticode). <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows può visualizzare un editore sconosciuto. Un nome di file, il logo o la versione da solo non possono stabilire la provenienza.

**Versioni future.** Se una versione futura è firmata, apri le proprietà del file in <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows e controlla il firmatario e la validità della firma nella scheda Firme digitali. Se viene pubblicato un hash [<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256](https://csrc.nist.gov/pubs/fips/180-4/upd1/final), confrontalo con quello del file scaricato per quella stessa versione. Se non coincidono, interrompi l’installazione.

**Sicurezza della connessione.** Il certificato [<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HTTPS](https://developer.mozilla.org/en-US/docs/Glossary/HTTPS) autentica la connessione al sito di download, ma non identifica l’autore del file. Se compare un avviso sul certificato, controlla l’orologio di <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows e l’indirizzo del sito. Il launcher non richiede di installare un certificato personale dell’autore né di disattivare la verifica dei certificati.

### Versioni pubblicate, codice sorgente e launcher di terze parti

**Scegliere un file.** Quando viene pubblicata una versione, controlla il tag, le note e i beni nella pagina di rilascio [<picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](https://github.com/VasyanVC/Reclassified/releases). Gli archivi di origine corrispondono a un tag di repository. Una versione <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows è un download separato se l'autore ne ha fornito uno. Un elenco <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub da solo non stabilisce diritti di provenienza o di ridistribuzione. · [archivi sorgente](https://docs.github.com/en/repositories/releasing-projects-on-github/about-releases)

**Verifica di un download.** Confronta l’hash [<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256](https://csrc.nist.gov/pubs/fips/180-4/upd1/final) del file scaricato con un riferimento attendibile indipendente dal sito mirror, come le note di rilascio dell’autore. Se la versione è immutabile e supporta la verifica dei rilasci di [<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](https://docs.github.com/en/code-security/how-tos/secure-your-supply-chain/secure-your-dependencies/verify-release-integrity), segui la procedura indicata nel link. La corrispondenza degli hash conferma l’identità del file, ma non la sua sicurezza o il suo stato giuridico.

**Cataloghi e launcher.** Un launcher di terze parti può aprire la pagina delle versioni dell’autore. La ridistribuzione dei file è soggetta alle rispettive licenze. Indica chi fornisce gli aggiornamenti e l’assistenza. Descrivi separatamente i componenti aggiuntivi, le richieste di rete e le modalità di trattamento dei dati. Le informazioni sulla privacy di <picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified riguardano l’applicazione stessa.

**Versioni modificate.** Prima di riutilizzare il codice, verifica la licenza del repository e le condizioni dei singoli file. Indica modifiche, date e autori. Per i binari soggetti alla [<picture><img src="../../docs/marks/gnu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GNU GPL v2](https://choosealicense.com/licenses/gpl-2.0/), rispetta la sezione 3 sul codice sorgente corrispondente. Un archivio del progetto originale privo delle tue modifiche potrebbe non essere sufficiente. Non presentare una modifica come una versione pubblicata da [<picture><img src="../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC). · [licenze di repository](https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/customizing-your-repository/licensing-a-repository)
