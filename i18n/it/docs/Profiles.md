# Profili, salvataggi e trofei

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Seleziona una lingua</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Profiles.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Profiles.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Profiles.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Profiles.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Profiles.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Profiles.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Profiles.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Profiles.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#primi-passi"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Tutte le guide</a> › <a href="README.md#impostazioni-del-giocatore">🎛️ Impostazioni del giocatore</a></sub></p>

**La versione 0.0.2 è in fase di sviluppo. L’ultima versione disponibile per Windows x64 è la 0.0.1.**<br>
🛠️ [Codice sorgente e compilazione](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

Conserva l’intera installazione di Reclassified, inclusi i dati. L’avvio diretto usa `Data`, mentre l’avvio tramite [RecompLauncher](https://recomplauncher.com/sdk) usa `recompdata`. I profili non vengono trasferiti automaticamente tra le due cartelle.

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Argomenti correlati nel launcher</strong></summary>

Apri le informazioni nel launcher e scegli una sezione oppure usa i link qui sotto per leggere gli stessi argomenti qui.

- 👤 **<a href="../../../docs/guide/it.md#06-profilo-e-progressi">06 Profilo e progressi</a>** — <a href="../../../docs/guide/it.md#profili-archivi-e-ripristino">Profili, archivi e ripristino</a> · <a href="../../../docs/guide/it.md#contenuto-di-un-archivio-del-profilo">Contenuto di un archivio del profilo</a> · <a href="../../../docs/guide/it.md#cosa-succede-quando-azzeri-i-progressi">Cosa succede quando azzeri i progressi</a> · <a href="../../../docs/guide/it.md#raccolta-e-stato-dei-trofei">Raccolta e stato dei trofei</a> · <a href="../../../docs/guide/it.md#trucchi-allenamento-e-modifiche-ai-progressi">Trucchi, allenamento e modifiche ai progressi</a>

</details>

<sub>Questi passaggi riguardano il trasferimento di profili su <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows. I [piani per le piattaforme future](ROADMAP.md#ordine-di-sviluppo-per-piattaforma) non garantiscono la possibilità di trasferire i salvataggi da una piattaforma all’altra.</sub>

> [!WARNING]
> **Mancano dei progressi?** Controlla il giocatore selezionato e l’ID del titolo prima di azzerare, eliminare o importare qualsiasi dato. Conserva separatamente l’ultimo backup funzionante. Non sovrascriverlo mai per riprodurre un bug.

[Riprendi la configurazione](#riprendi-la-configurazione-del-profilo) · [Cambiare build](Installation.md#aggiornamenti) · [Trasferire il profilo su un altro PC](#trasferire-il-profilo-su-un-altro-pc) · [Verifica un trasferimento](#verificare-il-trasferimento) · [Confronta le opzioni di ripristino](#prima-di-azzerare-i-progressi) · [Segnala i progressi mancanti](#progressi-mancanti)

[Allenamento offline](#esercitazioni-offline-e-registri-locali) · [Trofei locali](#trofei-locali) · [Statistiche](PLAYER.md#capire-le-statistiche-mancanti)

## Riprendi la configurazione del profilo

Al [primo avvio](Installation.md#primo-avvio) inserisci un soprannome e seleziona Avanti. Dopo aver salvato il nome, il launcher può riprendere la configurazione dall’ultimo passaggio salvato. Controlla quale profilo è attivo prima di continuare.

**Vedi un nome di profilo generico?** Un giocatore creato in passato può avere progressi salvati senza un soprannome. Se esiste già un ID online, il launcher lo mostra. Altrimenti mostra Profilo nella lingua selezionata. Cambiare lingua o avatar non modifica il nome salvato. Controlla le ore di gioco e i trofei prima di scegliere un soprannome.

| Situazione | Cosa fare |
| --- | --- |
| Creazione del primo giocatore | Completa i passaggi per questo profilo. Non c’è un giocatore precedente a cui tornare. Per il primo profilo, schermo, grafica, audio, comandi e HUD sono già configurati. La casella «<strong>Vai alla preparazione del gioco</strong>» compare solo per il primo profilo e inizialmente è deselezionata. Scegli «Avanti» per controllare o modificare le impostazioni nei passaggi da 2 a 6. Per passare direttamente al punto 7 con le stesse impostazioni, seleziona prima la casella. |
| Creazione di un altro giocatore | Digitare un nome non basta per creare un profilo. Seleziona Avanti per salvarlo. Per uscire dalla configurazione scegli Annulla. Continua ti riporta alla configurazione. Dopo due secondi diventa disponibile Interrompi, che elimina il profilo incompleto. Al ritorno controlla quale giocatore è attivo. |
| Ritorno all’HUD da Configura gioco | Chiudi prima l’elenco delle lingue o la Banca dati. Quando il passaggio è pronto, seleziona Indietro per tornare all’HUD. Se è in corso il salvataggio di una modifica, attendi l’esito prima di tornare indietro. |
| Non sai se l’importazione è terminata | Controlla il giocatore selezionato e l’elenco dei profili prima di ripetere l’importazione. Importare due volte lo stesso ZIP può creare una seconda copia. |
| Il launcher non ha potuto confermare la selezione di un file | Resta nello stesso passaggio. Quando la configurazione si aggiorna, verifica [edizione, lingua e stato](Installation.md#5-verifica-e-gioca). Se mancano file, ricollega l’unità o selezionali di nuovo. Se le impostazioni sono già corrette, prosegui. |
| Un’impostazione non è stata salvata | Controlla il profilo selezionato, riprova con Salva e verifica il valore dopo aver riaperto il launcher. Se l’errore si ripresenta, [segnalalo](../SUPPORT.md#soluzioni-per-sintomo) senza allegare il profilo. |
| Il mio soprannome non è stato salvato | Mantieni il profilo attuale. Se l’editor mostra un errore, riapri il launcher e controlla il giocatore selezionato e il nome visualizzato. Se non riesci a modificare nemmeno altri dati del profilo, verifica che l’[installazione interna](Installation.md#primo-avvio) includa l’interprete <picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python e gli script di supporto. Non azzerare il profilo per risolvere un problema di cambio del nome. |

## Di quali file ho bisogno?

| Voce | Come trasferirlo | Cosa aspettarsi |
| --- | --- | --- |
| Giocatore locale | Esporta il profilo selezionato in uno ZIP da tenere privato | L’esportazione può includere salvataggi, impostazioni, preimpostazioni dell’HUD, tempo di gioco, statistiche e trofei locali. |
| Gioco e aggiornamento facoltativo | Prepara [la tua edizione](Setup.md) separatamente | Usa lo stesso ID del titolo e la stessa versione del PC originale. Uno ZIP del gioco e uno ZIP del profilo hanno scopi diversi. |
| Software di sistema di <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita | Usa [Configura gioco](Installation.md#4-configura-il-software-di-sistema) sul PC di destinazione | Il profilo non include il programma di installazione del firmware. |
| Preparazione grafica | Verifica che gli shader siano pronti sul PC di destinazione | Un cambio di driver grafico o di edizione può richiedere l’aggiornamento della cache. |

<details><summary>💾 Se importo un profilo, la partita riprende dal punto esatto in cui l’ho esportato?</summary>

Lo ZIP di un profilo è un backup dei dati memorizzati. Non registra lo stato della partita in corso. Confronta l’ultimo checkpoint salvato con quello sul PC di destinazione. L’ultima scena che hai visto potrebbe essere successiva.

| Cosa ricordi | Cosa confrontare |
| --- | --- |
| Una scena che hai raggiunto | L’ultimo checkpoint che sai di aver salvato |
| La notifica di un trofeo | La voce nell’[elenco dei trofei locali](#trofei-locali) dello stesso giocatore |
| Una modifica all’HUD | La preimpostazione salvata per la stessa modalità e scena |

Se manca un checkpoint salvato in precedenza, [proteggi il profilo originale](#progressi-mancanti) prima di proseguire. Non rigiocare una missione per dimostrare la perdita dei progressi.

</details>

## Trasferire il profilo su un altro PC

**Versione portatile 0.0.1 · 31 dicembre 2026** · Per impostazione predefinita, la cartella <code>Data</code> contiene profili, salvataggi, impostazioni, libreria e cache degli shader. Chiudi il gioco e il launcher prima del trasferimento. Copia l’intera cartella Reclassified e conserva l’originale finché non hai verificato i progressi nella nuova posizione.

📦 [Installazione](Installation.md) · 🛟 [Aiuto per l’avvio](../SUPPORT.md)

**Cosa abbiamo verificato.** Su un solo PC il launcher ha esportato un profilo di prova, rifiutato di sovrascrivere lo ZIP, importato il profilo come giocatore separato e mantenuto quel giocatore selezionato dopo il riavvio. Quando passi a un altro PC, [confronta salvataggi e trofei](#verificare-il-trasferimento) prima di eliminare il profilo originale.

### Sul PC di origine

1. Termina la sessione in corso e torna al launcher. Conferma il giocatore selezionato, l’ID del titolo e la versione del gioco.
2. Annota un salvataggio riconoscibile, una preimpostazione dell’HUD e il numero di trofei ottenuti. Non condividere le note.
3. Esporta il profilo attivo in un nuovo ZIP. Il launcher propone un nome di file con data e ora. Se è già in uso, scegline un altro. Tieni separate le esportazioni di ciascun giocatore. Conserva una copia fuori dalla libreria di destinazione.
4. Tratta l’archivio come un insieme di dati personali. Non è cifrato e può contenere il nome del giocatore. Trasferiscilo in modo riservato. Non caricarlo su <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Issues, Discussions o Actions.

### Sul PC di destinazione

1. Verifica i [requisiti per <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](Installation.md#requisiti). Prepara l’edizione corrispondente del gioco, la patch se la usi e il software di sistema. Se sul PC di destinazione ci sono già progressi, esegui prima un backup di quei profili.
2. [Verifica lo ZIP trasferito](#verifica-il-file-zip-prima-dellimportazione) se hai l’originale. Importa lo ZIP non modificato del tuo profilo usando i comandi del profilo. Configura gioco gestisce separatamente i pacchetti del gioco.
3. Controlla che il profilo importato sia selezionato. Conferma l’edizione prima di premere Gioca e completa gli eventuali passaggi di preparazione in sospeso.

**È normale vedere un numero dopo il nome.** L’importazione crea un giocatore separato. Per esempio, un vecchio profilo senza soprannome salvato compare come `Default` nell’archivio e può apparire come `Default (2)` dopo l’importazione. Il profilo originale mantiene nome e progressi.

### Verifica il file ZIP prima dell’importazione

<details>
<summary>Il file è cambiato durante il trasferimento tra i PC? Confronta le due copie senza aprirle.</summary>

Confronta l’esportazione originale con la copia trasferita. Due esportazioni separate possono essere diverse anche se il giocatore non ha fatto progressi.

1. Sul PC originale apri <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell nella cartella che contiene l’esportazione. Sostituisci `Profile.zip` con il nome effettivo del file.
2. Sul PC di destinazione esegui lo stesso comando nella cartella che contiene la copia trasferita.
3. Confronta i risultati completi in privato. Il comando legge il file senza estrarlo né inviarlo altrove.

```powershell
(Get-FileHash -LiteralPath '.\Profile.zip' -Algorithm SHA256 -ErrorAction Stop).Hash
```

| Risultato | Passaggio successivo |
| --- | --- |
| Entrambi i valori corrispondono | I contenuti dei file coincidono. Assicurati di aver scelto l’esportazione del giocatore giusto, poi [verifica i progressi importati](#verificare-il-trasferimento). |
| I valori differiscono | Fermati prima di importare. Conserva l’originale e copialo di nuovo con un nome diverso. Confronta la nuova copia con l’originale. |
| Nessun risultato o messaggio di errore | Controlla il nome del file e la cartella e attendi la fine del trasferimento. L’assenza di un risultato non dà indicazioni sull’integrità del file. |

Una corrispondenza non indica se l’esportazione originale fosse completa o provenisse da una fonte attendibile. Se il launcher rifiuta una copia identica, [verifica i requisiti dell’archivio](#se-larchivio-viene-rifiutato). Nella segnalazione indica solo se i valori coincidono, differiscono o non sono stati verificati. Non condividere lo ZIP, i nomi dei file, i percorsi o gli hash.

</details>

## Verificare il trasferimento

Usa il PC originale come riferimento. Lascialo intatto finché tutte le verifiche pertinenti non sono andate a buon fine.

| Verifica | Confronta | Se qualcosa differisce |
| --- | --- | --- |
| Identità | Giocatore attivo e ID del titolo | Seleziona il profilo previsto prima di modificare i file. |
| Progressi | Un salvataggio o un checkpoint riconoscibile | Fermati prima di creare un salvataggio sostitutivo. Controlla l’edizione e la versione originali. |
| Layout | La preimpostazione dell’HUD salvata nella stessa modalità | Confronta la stessa modalità e la stessa scena nell’[editor dell’HUD](PLAYER.md#editor-dellhud). |
| Trofei | Numero di trofei ottenuti e una voce nota | Controlla i filtri per grado e stato. I dati locali appartengono al giocatore selezionato. |
| Preferenze | Volume, modalità dello schermo e assegnazione di un comando | Controlla il dispositivo selezionato e verifica se la modifica è stata salvata. |

### Se l’archivio viene rifiutato

Il manifesto riporta la versione del formato, l’ID del titolo, il nome del profilo, le dimensioni e gli hash <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. Lo strumento di importazione verifica i file necessari e rifiuta voci duplicate o impreviste. Le somme di controllo non identificano l’autore di un archivio.

Tieni separata la copia rifiutata. [Confrontala con lo ZIP originale](#verifica-il-file-zip-prima-dellimportazione) prima di esportare di nuovo. Se le copie coincidono e il giocatore originale ha ancora i progressi previsti, crea una nuova esportazione con un altro nome. Lascia intatto il manifesto. Se il problema persiste, descrivi il primo errore con parole tue.

## Prima di azzerare i progressi

| Azione | Ambito | Cosa fare prima |
| --- | --- | --- |
| Ripristinare un'impostazione | Il pannello delle impostazioni selezionato | Usa questa opzione per modifiche alla grafica, all’audio o ai comandi. Annota il valore attuale. |
| Azzera progressi | Salvataggi, trofei locali, tempo di gioco, contatori e istantanee dei modificatori | Esporta prima il giocatore attivo. Le preferenze del launcher e i layout dell’HUD restano separati. |
| Eliminare un profilo | Tutti i dati del giocatore locale selezionato | Verifica un backup indipendente. Per rimuovere l’ultimo profilo, il launcher richiede prima la creazione di un altro profilo. |

Le esportazioni precedenti sono file separati. Azzerare i progressi non le modifica. Conserva la copia creata prima dell’azzeramento.

## Progressi mancanti

**Fermati prima di scrivere altri dati.** Se il gioco sta salvando, attendi il completamento. Lascia intatti il PC originale e le esportazioni precedenti. Salta le verifiche che potrebbero sovrascrivere dati.

| Cosa non torna | Controlli senza creare un nuovo salvataggio |
| --- | --- |
| Un checkpoint sembra più vecchio | Confronta il giocatore selezionato, l’ID del titolo e la versione del gioco con quelli dell’ultima sessione. Evita di iniziare una nuova partita in quello slot. |
| Il trasferimento si è interrotto | Lascia invariato lo ZIP rifiutato. Nota se l’errore si è verificato prima o dopo la selezione del giocatore. [Consulta la lista di controllo del trasferimento](#verificare-il-trasferimento). |
| Il numero di trofei non corrisponde | Rimuovi i filtri per grado e stato. Confronta il totale dei trofei ottenuti con il numero visibile nell’elenco. [Controlla i trofei locali](#trofei-locali). |
| È cambiato un layout dell’HUD | Controlla il profilo, il [nome della preimpostazione](PLAYER.md#editor-dellhud-preferiti-e-preimpostazioni) e la modalità di gioco. Se un salvataggio si è interrotto, riapri l’editor e verifica il nome della preimpostazione, i preferiti e la posizione del pannello prima di sovrascrivere qualsiasi dato. |

[Cerca tra le segnalazioni aperte](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aprogress+sort%3Aupdated-desc) · [Segnala un problema con un salvataggio o un profilo](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml)

<details><summary>Esempio di segnalazione senza allegati</summary>

> Dopo aver importato un profilo su un secondo PC, vedo lo stesso checkpoint su entrambi i computer. Il giocatore originale mostra 12 trofei ottenuti e quello importato 9, con entrambi i filtri rimossi. Mi sono fermato prima di avviare un’altra sessione. L’esportazione originale è intatta.

Includi solo ciò che hai già osservato. Una segnalazione non può ripristinare un salvataggio.

</details>

Una data vuota può indicare che non è stato registrato l’orario. I vecchi salvataggi possono precedere l’introduzione di un contatore. [Consulta le informazioni sulle statistiche mancanti](PLAYER.md#capire-le-statistiche-mancanti) prima di concludere che un dato sia scomparso.

Per una domanda usa [Q&A](https://github.com/VasyanVC/Reclassified/discussions/categories/q-a), se disponibile.

Indica build del launcher, ID del titolo, versione del gioco, ultimo passaggio riuscito e tipo di dato interessato. Ometti nomi dei giocatori, percorsi privati, esportazioni, salvataggi, chiavi e registri completi.

[Guida della comunità](Community.md) · [Guida alle segnalazioni](Reports.md) · [Torna al README](../README.md#primi-passi)

## Trovare i file nella Banca dati

Apri Configura gioco → Banca dati per trovare i file di un’edizione installata. Scegli Mostra per un file o Apri per una cartella.

In una finestra piccola, i pulsanti delle edizioni e i link alle sezioni scorrono orizzontalmente in modo indipendente. Usa le barre di scorrimento oppure Tab e Shift+Tab per passare da un comando all’altro. La sezione evidenziata segue la cartella o il file attivo.

## Progressi e trofei

### Esercitazioni offline e registri locali

**L’allenamento richiede l’aggiornamento 1.02 del gioco.** In Trucchi attiva almeno un modificatore di combattimento e seleziona Gioca. L’allenamento usa un salvataggio temporaneo e dati dei trofei separati. Disattiva tutti i modificatori di combattimento prima di tornare al gioco normale. Saltare soltanto i filmati mantiene attivo il gioco normale.

Le modifiche dirette a livello, accesso alle missioni, stelle, punteggi, tempi o trofei restano nel profilo selezionato. Esporta il profilo prima di modificare i risultati. Un trofeo locale riflette lo stato attuale del profilo e non dimostra che la partita sia stata completata senza modifiche.

### Trofei locali

Se la scheda di un trofeo mostra 3 / 5, mancano due passaggi. Controlla il lucchetto per vedere se il trofeo è stato ottenuto. Il platino tiene conto degli altri 33 trofei. La freccia sotto un trofeo bloccato apre la relativa guida.

Il launcher legge il catalogo dei trofei dell’edizione mostrata in Configura gioco. I progressi appartengono al profilo attivo. Se l’elenco non sembra corretto, [conferma l’edizione e la lingua](Installation.md#5-verifica-e-gioca) e controlla il profilo prima di segnalare un trofeo mancante.

[<picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege](https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies) · [<picture><img src="../../../docs/marks/trophy.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStationTrophies](https://www.playstationtrophies.org/game/call-of-duty-black-ops-declassified/guide/)

I 34 trofei di <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita comprendono 18 bronzi, 11 argenti, quattro ori e un platino. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified mantiene dati separati per ciascun giocatore locale. Apri Trofei, filtra per grado o stato di ottenimento e seleziona una voce per leggerne i requisiti. La notifica appare nella lingua del launcher. Se sono disponibili data e ora, il launcher le mostra nel fuso orario di <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.

Per verificare i progressi dopo un trasferimento, passa al profilo importato e rimuovi entrambi i filtri. Se manca una data, il campo resta vuoto. Le modifiche manuali ai risultati possono influire sull’elenco. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified non invia questi dati a <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Network.

## Guida di riferimento del launcher

<details open><summary><strong>🏆 Leggere i progressi dei trofei e confrontare le sessioni</strong></summary>

#### Progressi e guide ai trofei

<p>«Trofei» elenca i 34 trofei. Apri il contatore per scegliere un grado. I filtri per i trofei bloccati e ottenuti modificano l’elenco senza cancellare i dati.</p>

<p>La scheda mostra i progressi verso l’obiettivo. Ad esempio, 3 / 5 significa che mancano due passaggi. Il lucchetto indica se hai ottenuto il trofeo. Per il platino contano gli altri 33 trofei.</p>

<p>La freccia sotto la coppa apre la guida per il trofeo bloccato e scompare quando lo sblocchi. «Guide» apre l’elenco completo. L’overlay usa le guide di <a href="https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies"><picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege</a>.</p>

<p><strong>Manca un trofeo?</strong> Scorri le schede con la rotellina. Passa il puntatore sul contatore dei gradi e seleziona la prima riga per mostrarli tutti. Fai di nuovo clic sul filtro di stato attivo per rimuoverlo. Quando cambi filtro torni all’inizio dell’elenco.</p>

#### Quando i risultati differiscono

<p>Mancano assegnazioni o trofei? Controlla il nome giocatore del profilo, la regione del gioco e lo schema dei comandi attivo. Esegui un backup del profilo prima di importare o reimpostare i dati. Il ripristino potrebbe modificare dati utili per la diagnosi.</p>

<p>Se il gioco va a scatti, riprova la stessa scena dopo aver preparato gli shader. Annota la risoluzione, il limite FPS e il momento in cui compaiono gli scatti. Controlla se il problema si presenta solo la prima volta o a ogni passaggio. Se puoi farlo senza rischi, verifica se si ripresenta dopo un riavvio. Nella <a href="Reports.md#cosa-includere">segnalazione del bug</a> indica versione del launcher, ID del titolo, versione del gioco, passaggi, risultato previsto e risultato osservato. Ometti salvataggi, archivi dei profili e file di gioco.</p>
</details>

<details open><summary><strong>💾 Esportazioni, azzeramenti e statistiche</strong></summary>

#### Profili, archivi e ripristino

<p><strong>Profilo attivo.</strong> Scegli tra 27 avatar. Controlla il nome e l’avatar del giocatore nel launcher e nell’overlay. Esci dal gioco prima di cambiare profilo. Comandi, immagine, audio, layout dell’HUD, risultati e salvataggi appartengono al profilo selezionato. I profili sullo stesso PC possono condividere i file di gioco già preparati. Le impostazioni iniziali vengono applicate solo alla creazione del primo profilo. Le modifiche salvate restano attive dopo il riavvio. I profili aggiuntivi e quelli importati mantengono le proprie impostazioni.</p>

<p>Fai clic sull’icona dell’ingranaggio per aprire le impostazioni del profilo. Seleziona Modifica per cambiare il nome giocatore o il ritratto, poi salva le modifiche. Qui puoi anche consultare il tempo di gioco e le statistiche.</p>

<p><a href="#riprendi-la-configurazione-del-profilo">Riprendi la configurazione</a>. Quando aggiungi un altro profilo, seleziona Avanti per salvare il nome. Se la configurazione si interrompe da quel momento in poi, il launcher riprende dall’ultimo passaggio salvato. Seleziona Annulla, poi scegli Continua per riprendere la configurazione o Interrompi per scartare il profilo incompleto. Dopo aver importato un profilo, controlla l’elenco dei giocatori prima di riaprire lo stesso archivio.</p>

<p><strong>Esportazione e importazione.</strong> Esporta crea uno ZIP del profilo. Scegli un nuovo nome per il file. Gli archivi esistenti restano intatti. Lo ZIP può contenere preferenze personali, nome e progressi. Conservalo come backup privato. Prima di importare verifica l’origine dell’archivio e al termine controlla che i salvataggi e le preimpostazioni siano ancora disponibili.</p>

<p>Quando importi un file ZIP nella sezione Trasferimento, il launcher crea un profilo separato e lo attiva. Se il nome è già in uso, il launcher aggiunge un numero. I profili esistenti mantengono le proprie impostazioni.</p>

<p><strong>Ripristino ed eliminazione.</strong> L’azzeramento dei progressi riguarda i risultati di gioco e i trofei. Ripristina le singole impostazioni dai rispettivi menu. L’eliminazione riguarda l’intero profilo selezionato. Se hai un solo profilo, non puoi eliminarlo finché non ne crei un altro.</p>

#### Contenuto di un archivio del profilo

<p><strong>Selezione dei file.</strong> L’esportazione raccoglie i file trasferibili previsti dal formato del profilo. Possono includere salvataggi, trofei locali, impostazioni, preimpostazioni dell’HUD e statistiche. L’archivio del profilo non include la libreria di gioco né il programma di installazione del software di sistema.</p>

<p>Il file ZIP include anche, se disponibili, l’avatar scelto, le assegnazioni di tasti e pulsanti, le preimpostazioni grafiche salvate e il tempo di gioco. Dopo l’importazione, verifica la selezione del monitor, del dispositivo di uscita audio e del controller.</p>

<p><strong>Controlli di importazione.</strong> Il file ZIP contiene un manifesto con la versione del formato, l’ID del titolo, il nome del profilo, le dimensioni e gli hash <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a>. Durante l’importazione vengono verificate la struttura, la presenza delle voci obbligatorie e la corrispondenza con il manifesto. Le voci duplicate o impreviste vengono rifiutate.</p>

<p><strong>Riservatezza dell’archivio.</strong> Gli hash permettono di rilevare differenze rispetto al manifesto. Non autenticano l’autore né nascondono il contenuto. L’archivio ZIP esportato non è cifrato. Prima di trasferire un profilo, verifica chi ha accesso alla destinazione e alle relative copie di sicurezza.</p>

#### Cosa succede quando azzeri i progressi

<p><strong>Dati interessati.</strong> L’azzeramento riguarda salvataggi, dati dei trofei, istantanee locali dei trucchi, tempo di gioco e contatori di combattimento del profilo attivo. Conferma prima il giocatore selezionato.</p>

<p><strong>Dati conservati.</strong> L’azzeramento dei progressi non modifica i file di configurazione del launcher né quelli di disposizione dell’HUD. Per ripristinare la grafica, l’audio o i comandi, usa il pannello delle impostazioni corrispondente.</p>

<p><strong>Dati residui.</strong> L’azzeramento dei progressi può spostare i dati precedenti in una cartella interna di backup del profilo. Questa funzione non cancella i dati dal disco in modo sicuro. Gli archivi esportati separatamente restano nelle destinazioni scelte.</p>

#### Tempo di gioco e statistiche

<p><strong>Cronologia degli avvii.</strong> Il launcher mostra il tempo di gioco totale e il primo e l’ultimo avvio registrati. Il tempo trascorso a giocare su un altro dispositivo o prima dell’inizio della registrazione potrebbe non essere incluso.</p>

<p><strong>Totale combinato.</strong> Le statistiche di combattimento riuniscono gli eventi registrati nelle diverse modalità, tra cui eliminazioni, colpi alla testa, uso dell’equipaggiamento e spostamenti. Il totale e le singole voci possono riferirsi agli stessi eventi. Non sommarli.</p>

<p><strong>Limiti.</strong> Alcuni valori si aggiornano solo quando si verificano nuovi eventi di gioco. Nei salvataggi più vecchi possono mancare i contatori necessari per ricostruire la cronologia completa. Gli azzeramenti e i risultati modificati possono influire sui confronti.</p>
</details>

<details open><summary><strong>📅 Date dei trofei e guide esterne</strong></summary>

#### Raccolta e stato dei trofei

<p>A destra nella notifica compare la scorciatoia attuale dell’overlay. Usala per aprire il pannello, poi seleziona Trofei per consultare il trofeo ottenuto.</p>

<p><strong>Collezione.</strong> Apri Trofei per il profilo attivo e filtra per stato e grado. Se non trovi un trofeo, controlla prima i filtri e il profilo.</p>

<p><strong>Registri locali.</strong> Lo stato di sblocco, le date e gli orari si riferiscono al profilo attivo. I trucchi possono modificare l’elenco. Un trofeo locale non dimostra che l’obiettivo sia stato raggiunto senza modifiche e non viene sincronizzato con un account ufficiale.</p>

<p>Nel profilo espandi «Trofei» e seleziona «Tutti i trofei» sotto i gradi. Il numero arancione a destra indica l’obiettivo. Quello a sinistra diventa arancione quando lo raggiungi.</p>

#### Come leggere le date dei trofei e il tempo di gioco

<p><strong>Quando hai ottenuto un trofeo.</strong> Date e orari usano il fuso orario di <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows e la lingua selezionata nel launcher. Se cambi fuso orario, un trofeo ottenuto vicino a mezzanotte potrebbe mostrare una data diversa.</p>

<p><strong>Date mancanti.</strong> Se la data e l’ora di ottenimento mancano o non sono valide, il campo resta vuoto. Il launcher non le sostituisce con la data di oggi, di importazione del profilo o di pubblicazione di una guida. Un trofeo può risultare ottenuto anche senza una data precisa.</p>

<p><strong>Durata.</strong> Per il primo minuto il contatore mostra i secondi, poi i minuti e i secondi. Da un’ora in poi mostra le ore e i minuti interi. Un trattino indica che non è disponibile un valore valido. L’intervallo tra il primo e l’ultimo avvio comprende le pause e non misura il tempo di gioco.</p>

<p><strong>Uso di una guida.</strong> Confronta il nome e il requisito del trofeo con quelli indicati nel launcher. Se segui una guida per console, individua l’azione e verifica il comando assegnato in Comandi. Un link non funzionante non modifica lo stato locale del trofeo.</p>

#### Link ai trofei e guide di terze parti

<p><strong>Guide ai trofei.</strong> Nel launcher i link in russo aprono <a href="https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies"><picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege</a>. Nelle altre sette lingue si apre la guida in inglese su <a href="https://www.playstationtrophies.org/game/call-of-duty-black-ops-declassified/guide/"><picture><img src="../../../docs/marks/trophy.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStationTrophies</a>. Se la guida si apre all’inizio della pagina, cerca il nome inglese del trofeo. L’overlay in gioco rimanda a <picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege in tutte le lingue.</p>

<p><strong>Condizioni per l’inserimento dei link.</strong> Questi link sono forniti a titolo informativo. L’<a href="https://github.com/VasyanVC">autore di <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> non ha accordi promozionali con questi siti, non riceve commissioni per le visite e non rappresenta i gestori.</p>

<p><strong>Che cosa include il link.</strong> Il launcher apre l’indirizzo nel browser di sistema solo su tua richiesta. Il link può identificare un trofeo specifico, ma non contiene il tuo nome giocatore, lo stato di sblocco, la data e l’ora, i salvataggi o le tue statistiche. Puoi consultare i trofei in locale senza visitare siti di guide.</p>

<p><strong>Politiche dei siti esterni.</strong> Quando apri un link, il browser si collega al sito selezionato. Il gestore stabilisce le condizioni d’uso e le regole per il trattamento delle richieste e l’uso dei cookie. Gli autori delle guide e gli altri titolari conservano i diritti sui rispettivi materiali. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified non controlla le pubblicazioni, la pubblicità, la disponibilità o l’accuratezza dei consigli.</p>
</details>

<details open><summary><strong>🎯 Allenamento, progressi e mod previste</strong></summary>

#### Trucchi, allenamento e modifiche ai progressi

<p><strong>Dinamiche di gioco.</strong> Nella versione 1.02 attiva un modificatore di combattimento in Trucchi e seleziona Gioca per iniziare l’allenamento con un salvataggio temporaneo e trofei separati. I progressi della sessione non vengono trasferiti al salvataggio principale. La sola opzione per saltare i filmati non avvia una sessione di allenamento.</p>

<p><strong>Risultati.</strong> Il livello, l’accesso alle missioni, le stelle, i punteggi, i tempi e i trofei vengono salvati nel profilo selezionato. Prima di confermare, controlla quale profilo è attivo. Usa un altro profilo per le prove.</p>

<p><strong>Ripristino di un risultato.</strong> Se i valori precedenti sono stati salvati prima dell’attivazione, il ripristino li recupera. In assenza di un’istantanea, il risultato selezionato può tornare al valore predefinito. Il ripristino di un’istantanea può sostituire un risultato più recente. Esporta prima una copia di sicurezza.</p>

<p><strong>Allenamento.</strong> Con «Proponi sempre l’allenamento» ricevi l’invito ogni volta che apri il menu corrispondente. Disattiva l’opzione per ripristinare il comportamento normale. Puoi ripetere l’allenamento senza cancellare il profilo.</p>

#### Come vengono applicati i modificatori locali

<p>Nessun rinculo o dispersione. Nelle esercitazioni offline, usa l’overlay per attivare o disattivare il rinculo e la dispersione sia quando spari dal fianco sia quando usi il mirino.</p>

<p><strong>Operazioni.</strong> Alleati invulnerabili dovrebbe proteggere gli alleati dai danni ordinari. L’effetto in combattimento resta da verificare. Gli eventi programmati possono rimuovere i personaggi. Salta filmati si applica ai dieci filmati di Operazioni. Le sequenze in gioco e i risultati delle missioni restano visibili.</p>

<p><strong>Interruttori.</strong> Il launcher salva i valori dei modificatori di gioco nelle impostazioni del profilo. All’avvio il runtime usa queste impostazioni per modificare il comportamento del gioco. L’effetto può variare in base alla modalità e alla presenza della meccanica interessata nella scena.</p>

<p><strong>Ritorno al gioco normale.</strong> Esci dall’allenamento e disattiva tutti i modificatori di combattimento, incluso Alleati invulnerabili, prima di selezionare di nuovo Gioca. Le modifiche dirette ai dati del profilo persistono. Controlla i risultati e, se necessario, ripristina le singole voci o usa un’esportazione precedente. Le operazioni sul profilo non sono progettate per modificare i dati dei servizi online ufficiali.</p>

#### Modifiche e ottimizzazione

<p><strong>Funzioni disponibili oggi.</strong> Le impostazioni grafiche, l’editor dell’HUD e i modificatori di gioco integrati funzionano indipendentemente dal futuro menu «Modifiche». Scegli un profilo e apri il pannello corrispondente per regolare le impostazioni. Non puoi ancora installare componenti aggiuntivi di terze parti dal menu «Modifiche».</p>

<p><strong>Cosa modificano le impostazioni.</strong> Le impostazioni del profilo determinano come il runtime elabora i fotogrammi e posiziona l’HUD. La preparazione degli shader crea una cache locale. Per modificare la gamma, la scala dell’HUD o l’antialiasing, il launcher non ha bisogno di sovrascrivere i file di gioco che hai fornito.</p>

<p><strong>Progetti per le mod create dall’autore.</strong> Intendo offrire le mie mod gratuitamente, senza richiedere contributi. Prevedo di salvare i componenti aggiuntivi separatamente e di applicare le modifiche all’avvio del gioco, preservando i file originali forniti dall’utente. Prima della pubblicazione documenterò i formati dei pacchetti, la procedura di attivazione e le versioni compatibili.</p>

<p>Tra le idee per le mod ci sono nuove modalità per la campagna e filmati migliorati. La scelta definitiva è ancora aperta. Prevediamo di sviluppare le mod in parallelo con i porting per <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux e <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android. <a href="ROADMAP.md#ordine-di-sviluppo-per-piattaforma">Fasi dello sviluppo</a></p>

<p><strong>Campagna.</strong> Una possibilità è rigiocare una missione a tempo o con una scelta limitata di armi. Prima di scegliere una modalità dovremo verificare gli obiettivi, i checkpoint e il salvataggio dei risultati in ciascun profilo.</p>

<p><strong>Filmati.</strong> Per migliorare la qualità dei video dovremo mantenere sincronizzati i dialoghi e i sottotitoli, consentire di saltare le scene e offrire la possibilità di tornare ai filmati originali. Entrambe le proposte sono ancora in discussione.</p>

<p><strong>Compatibilità e progresso.</strong> I miglioramenti delle prestazioni dipendono dalla scena, dall’hardware e dal driver. Fai una copia di sicurezza del profilo prima delle prove. Disattivare un’impostazione non annulla i risultati registrati, le modifiche ai salvataggi o i trofei ottenuti.</p>

<p>La partecipazione allo sviluppo e ai test delle mie mod è volontaria. Per i miei componenti aggiuntivi non prevedo vendite, attivazioni a pagamento, abbonamenti o privilegi per i donatori. Per pubblicare un componente aggiuntivo di terzi a nome del progetto occorre un’autorizzazione specifica dell’autore di Reclassified.</p>
</details>

---

<sub>[↑ Torna a 🎛️ Impostazioni del giocatore](README.md#impostazioni-del-giocatore) · [Tutte le guide](README.md) · [Ricevere assistenza](../SUPPORT.md#soluzioni-per-sintomo)</sub>
