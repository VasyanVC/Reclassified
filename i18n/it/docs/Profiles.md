# Profili, salvataggi e trofei

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Profiles.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Profiles.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Profiles.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Profiles.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Profiles.md) **[<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](Profiles.md)** [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Profiles.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Profiles.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#primi-passi) › [Tutte le guide](README.md) › [🎛️ Impostazioni del giocatore](README.md#impostazioni-del-giocatore)</sub>

<sub>Questi passaggi coprono i trasferimenti del profilo <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows. I [piani di piattaforma futuri](ROADMAP.md#ordine-di-sviluppo-per-piattaforma) non implicano che i salvataggi si trasferiranno tra piattaforme.</sub>

> [!WARNING]
> **Mancano progressi?** Controllare il giocatore selezionato e il ID del titolo prima di resettare, cancellare o importare nulla. Tenere il vostro ultimo backup di lavoro separato. Non sovrascriverlo mai per riprodurre un bug.

[Riprendi la configurazione](#riprendi-la-configurazione-del-profilo) · [Versioni di commutazione](Installation.md#aggiornamenti) · [Trasferire il profilo su un altro PC](#trasferire-il-profilo-su-un-altro-pc) · [Controllare un trasferimento](#verificare-il-trasferimento) · [Confronta le opzioni di ripristino](#prima-di-azzerare-i-progressi) · [Segnala i progressi mancanti](#progressi-mancanti)

[Allenamento offline](#esercitazioni-offline-e-registri-locali) · [Trofei locali](#trofei-locali) · [Statistiche](PLAYER.md#capire-le-statistiche-mancanti)

## Riprendi la configurazione del profilo

Durante il [primo lancio](Installation.md#primo-avvio), inserire un soprannome e selezionare Next. Dopo che il launcher salva il nome, può riprendere la configurazione dall'ultima fase salvata. Controllare quale profilo è attivo prima di continuare.

**Vedere un nome generico del profilo?** Un giocatore più anziano può aver salvato il progresso senza un soprannome. Il launcher mostra l'esistente ID online se uno è disponibile. Altrimenti, mostra Profilo nella lingua selezionata. Cambiare la lingua o il ritratto lascia il nome salvato da solo. Controlla il tuo tempo di gioco e trofei prima di scegliere un soprannome.

| Situazione | Cosa fare |
| --- | --- |
| Creare il tuo primo giocatore | Completa i passaggi per questo profilo. Non c'è un giocatore precedente a cui tornare. |
| Creazione di un altro giocatore | Digitare un nome da solo non crea un profilo. Selezionare Next per salvarlo. Per lasciare la configurazione, scegliere Annulla. Continuare ti riporta alla configurazione. Dopo due secondi, Stop diventa disponibile. Scarta il profilo incompiuto. Controllare quale giocatore è attivo quando si ritorna. |
| Ritorno alla HUD dalla configurazione del gioco | Chiudere prima l'elenco delle lingue o il database. Una volta che il passaggio è pronto, selezionare Torna per tornare alla HUD. Se un cambiamento è ancora in fase di salvataggio, attendere il risultato prima di tornare indietro. |
| Assicurarsi se un'importazione è terminata | Controllare il giocatore selezionato e l'elenco dei profili prima di importare di nuovo. Importando lo stesso ZIP due volte può creare una seconda copia. |
| Il launcher non poteva confermare una selezione di file | Rimanete nello stesso passo. Controllare l'edizione, la lingua e lo stato dopo l'aggiornamento della configurazione. Se i file sono mancanti, riconnettere l'unità o selezionarli di nuovo. Se le impostazioni corrette sono già lì, continuare. · [edizione, lingua e stato](Installation.md#5-verifica-e-gioca) |
| Un'impostazione non ha salvato | Controllare il profilo selezionato, provare a salvare di nuovo e verificare il valore dopo la riapertura del launcher. Se l'errore ritorna, [segnalalo](../SUPPORT.md#soluzioni-per-sintomo) senza attaccare il tuo profilo. |
| Il mio soprannome non ha salvato | Tenere il profilo corrente. Se l'editor mostra un errore, controlla il giocatore selezionato e il nome mostrato dopo la riapertura del launcher. Se altre modifiche del profilo falliscono, verificare che l'[installazione interna](Installation.md#primo-avvio) include gli script di interprete e supporto <picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python. Non resettare il profilo per correggere un rinominamento fallito. |

## Di quali file ho bisogno?

| Articolo | Come muoverlo | Cosa aspettarsi |
| --- | --- | --- |
| Giocatore locale | Esportare il profilo selezionato come ZIP privato | L'esportazione può includere salva, impostazioni, preset HUD, tempo di gioco, statistiche e trofei locali. |
| Gioco e aggiornamento facoltativo | Prepara [la tua edizione](Setup.md) separatamente | Abbina il ID del titolo e la versione utilizzata sull'originale PC. Un gioco ZIP e un profilo ZIP hanno scopi diversi. |
| Software di sistema <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita | Utilizzare la [configurazione del gioco](Installation.md#4-configura-il-software-di-sistema) sulla destinazione | Il profilo non include l'installatore firmware. |
| Preparazione grafica | Controlla la disponibilità dell'ombrellone sulla destinazione PC | Un driver grafico modificato o un'edizione può richiedere un aggiornamento della cache. |

<details><summary>💾 Se importo un profilo, la partita riprende dal punto esatto in cui l’ho esportato?</summary>

Un profilo ZIP è un backup dei dati memorizzati. Non cattura il gioco in esecuzione. Confrontare l'ultimo checkpoint salvato con il checkpoint sulla destinazione PC. L'ultima scena che hai visto potrebbe essere stata dopo.

| Cosa ricordi? | Cosa confrontare |
| --- | --- |
| Una scena che hai raggiunto | L'ultimo checkpoint che conosci è stato salvato |
| Una notifica trofeo | L'ingresso nella lista dei trofei locali dello stesso giocatore · [elenco trofeo locale](#trofei-locali) |
| Un cambiamento HUD | La preimpostazione salvata per la stessa modalità e scena |

Se manca un checkpoint salvato in precedenza, [proteggere il profilo originale](#progressi-mancanti) prima di continuare. Non rigiocare una missione per dimostrare la perdita.

</details>

## Trasferire il profilo su un altro PC

**Quello che abbiamo provato.** Su uno PC, il launcher ha esportato un profilo di prova, ha rifiutato di sovrascrivere lo ZIP, l'ha importato come un giocatore separato e ha mantenuto il giocatore selezionato dopo un riavvio. Quando si sposta in un altro PC, confronta i tuoi salvataggi e trofei prima di rimuovere il profilo originale. · [confrontare i tuoi salvataggi e trofei](#verificare-il-trasferimento)

### Sul PC di origine

1. Terminare la sessione corrente e tornare al launcher. Confermare il giocatore selezionato, il ID del titolo e la versione di gioco.
2. Si noti un salvataggio che si può riconoscere, un preset HUD e il conteggio trofeo guadagnato.
3. Esportare il profilo attivo in una nuova ZIP. Il launcher suggerisce un nome di file timestamp. Se il nome del file è già in uso, sceglierne uno diverso. Tenere le esportazioni di ogni giocatore separate. Tenere una copia lontano dalla libreria di destinazione.
4. Trattare l'archivio come dati personali. È non criptato e può includere il nome del giocatore. Trasferirlo in privato. Non caricarlo a <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Issues, Discussioni o Azioni.

### Sul PC di destinazione

1. Confermare i requisiti [<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](Installation.md#requisiti). Preparare l'edizione di gioco corrispondente, patch se usato e software di sistema. Se la destinazione ha già dei progressi, rispedisci prima quei profili.
2. Controllare il trasferito ZIP se avete l'originale. Importa il tuo profilo non modificato ZIP attraverso i controlli del profilo. Configurazione del gioco gestisce i pacchetti di gioco separatamente. · [Controllare il trasferimento ZIP](#verifica-il-file-zip-prima-dellimportazione)
3. Verificare che il profilo importato sia selezionato. Confermare l'edizione prima di premere Play e completare qualsiasi preparazione in sospeso.

**Un numero dopo il nome è normale.** Le importazioni creano un giocatore separato. Ad esempio, un vecchio profilo senza soprannome salvato è elencato come Predefinito nell'archivio e può apparire come Predefinito (2) dopo l'importazione. Il tuo profilo originale mantiene il suo nome e il suo progresso. · `Default`

### Verifica il file ZIP prima dell’importazione

<details>
<summary>Il file è cambiato tra i PC? Confrontare le due copie senza aprirle.</summary>

Confronta l'esportazione originale con la copia che hai trasferito. Due esportazioni separate possono differire anche quando il giocatore non ha fatto progressi.

1. Nella PC originale, aprire <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell nella cartella contenente l'esportazione. Sostituire `Profile.zip` con il nome file effettivo.
2. Eseguire lo stesso comando sulla destinazione PC nella cartella contenente la copia trasferita.
3. Confronta i risultati completi in privato. Il comando legge il file senza estrarlo o inviarlo ovunque.

```powershell
(Get-FileHash -LiteralPath '.\Profile.zip' -Algorithm SHA256 -ErrorAction Stop).Hash
```

| Risultato | Prossimo passo |
| --- | --- |
| Entrambi i valori corrispondono | Conferma che hai scelto l'esportazione del giocatore giusto, quindi verifica i progressi importati. · [verificare i progressi importati](#verificare-il-trasferimento) |
| I valori differiscono | Tenere l'originale e copiarlo di nuovo sotto un nuovo nome. Confrontare la nuova copia con l'originale. |
| Nessun risultato o errore | Controlla il nome del file e la cartella e aspetta che il trasferimento finisca. Un risultato mancante non ti dice nulla sull'integrità del file. |

Una partita non può dirvi se l'esportazione originale era completa o proveniva da una fonte attendibile. Se il launcher rifiuta una copia corrispondente, controlla i requisiti dell'archivio. In un rapporto, la quota corrispondeva solo, differiva o non controllata. Mantenere la ZIP, nomi di file, percorsi e hashes privato. · [controllare i requisiti dell'archivio](#se-larchivio-viene-rifiutato)

</details>

## Verificare il trasferimento

Utilizzare l'originale PC come riferimento. Mantenere intatto fino a quando tutti i controlli pertinenti passano.

| Check | Confronta | Se qualcosa differisce |
| --- | --- | --- |
| Identità | Giocatore attivo e ID del titolo | Selezionare il profilo previsto prima di cambiare i file. |
| Progressi | Un salvataggio familiare o un checkpoint | Smettere prima di creare un salvataggio sostitutivo. Controllare l'edizione originale e la versione. |
| Fotogramma | Il preset HUD salvato nella stessa modalità | Confronta la stessa modalità e la stessa scena dell'[editor HUD](PLAYER.md#editor-hud). |
| Trofei | Conteggio accumulato e una voce nota | Controllare il grado e i filtri di stato. I record locali appartengono al giocatore selezionato. |
| Preferenze | Volume, modalità di visualizzazione e un binding di input | Controllare il dispositivo selezionato e se la modifica è stata salvata. |

### Se l’archivio viene rifiutato

Il manifesto registra la versione del formato, il ID del titolo, il nome del profilo, le dimensioni e <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 hashes. L'importatore controlla i file richiesti e rifiuta le voci duplicate o inaspettate. I checksum non possono stabilire chi ha creato un archivio.

Tenere la copia rifiutata separata. Confrontalo con la ZIP originale prima di esportare di nuovo. Se entrambe le copie corrispondono e il giocatore originale ha ancora i progressi attesi, fare un'esportazione fresca sotto un nome diverso. Lascia intatto il manifesto. Registra il primo errore nelle tue parole se il fallimento persiste. · [Confrontalo con l'originale ZIP](#verifica-il-file-zip-prima-dellimportazione)

## Prima di azzerare i progressi

| Azione | Ambito | Cosa fare prima |
| --- | --- | --- |
| Ripristinare un'impostazione | Il pannello delle impostazioni selezionato | Utilizzare questo per le modifiche grafiche, audio o input. Registra il valore corrente. |
| Ripristinare i progressi | Salvataggi, trofei locali, tempo di gioco, contatori e snapshot modificanti | Esporta prima il giocatore attivo. Le preferenze del launcher e i layout HUD rimangono separati. |
| Eliminare un profilo | L'intero giocatore locale selezionato | Verificare un backup indipendente. Il launcher richiede un altro profilo prima che l'ultimo possa essere rimosso. |

Le esportazioni iniziali sono file separati. Un ripristino dei progressi non li aggiornerà. Mantenere la copia fatta prima del reset.

## Progressi mancanti

**Pausa prima della prossima scrittura.** Se il gioco è ancora salva, lasciarlo finire. Mantenere l'originale PC e qualsiasi esportazione precedente intatta. Salta qualsiasi controllo che potrebbe sostituire i dati.

| Che cosa sembra sbagliato | Controllare senza scrivere un nuovo salvataggio |
| --- | --- |
| Un checkpoint sembra più vecchio | Confronta il giocatore selezionato, il ID del titolo e la versione di gioco con l'ultima sessione. Evitare di iniziare un nuovo gioco in quella slot. |
| Un trasferimento fermato | Tenere invariata la ZIP respinta. Notare se il guasto si è verificato prima o dopo la selezione del giocatore. Rivedere la lista di controllo del trasferimento. · [Verificare la lista di controllo del trasferimento](#verificare-il-trasferimento) |
| Il conteggio trofeo differisce | Cancellare il grado e i filtri di stato. Confrontare il totale guadagnato con il numero visibile nella lista. · [Recensione dei trofei locali](#trofei-locali) |
| Il layout HUD è cambiato | Controlla il profilo, la modalità preimpostata e di gioco. Se un salvataggio è stato interrotto, riaprire l'editor e controllare il nome preimpostato, i preferiti e la posizione del pannello prima di sovrascrivere qualsiasi cosa. · [preimpostazioni nominate](PLAYER.md#editor-dellhud-preferiti-e-preimpostazioni) |

[Ricerca report aperti](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aprogress+sort%3Aupdated-desc) · [Segnala un problema con un salvataggio o un profilo](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml)

<details><summary>Esempio di un rapporto che non ha bisogno di allegati</summary>

> Dopo aver importato un profilo su un secondo PC, lo stesso checkpoint appare su entrambe le macchine. L'originale mostra 12 trofei guadagnati e il giocatore importato mostra 9 con entrambi i filtri cancellati. Mi sono fermato prima di iniziare un'altra sessione. L'esportazione originale è intatta.

Includi solo ciò che hai già osservato. Un rapporto non può ripristinare un salvataggio.

</details>

Un timestamp vuoto può significare che non è stato registrato alcun tempo. I salvataggi più vecchi possono anticipare un contatore. [Leggi le statistiche mancanti](PLAYER.md#capire-le-statistiche-mancanti) prima di concludere che un record è scomparso.

Per una domanda, utilizzare [Q&A](https://github.com/VasyanVC/Reclassified/discussions/categories/q-a) quando disponibile.

Includere la versione del launcher, ID del titolo, versione di gioco, ultimo passo di successo e il tipo di record interessato. Lasciare i nomi dei giocatori, i percorsi privati, le esportazioni, i salvataggi, le chiavi e i registri completi.

[Guida comunitaria](Community.md) · [Guida alle segnalazioni](Reports.md) · [Torna al README](../README.md#primi-passi)

## Trovare i file nel database

Configurazione di gioco aperta → Database per individuare i file per un'edizione installata. Scegliere Mostra per un file o Apri per una cartella.

In una piccola finestra, i pulsanti dell'edizione e la sezione collegano ogni pergamena orizzontalmente. Utilizzare le barre di scorrimento o premere Tab e Shift+Tab per passare tra i controlli. La sezione evidenziata segue la cartella concentrata o il file.

## Progressi e trofei

### Esercitazioni offline e registri locali

**La pratica richiede l'aggiornamento del gioco 1.02.** In Cheats, abilitare almeno un modifier di combattimento e selezionare Play. La pratica utilizza un registro temporaneo del trofeo e dei trofei. Spegnere ogni modificatore di combattimento prima di tornare al gioco normale. Saltare i cutsceni da solo lascia il gioco normale attivo.

Le modifiche dirette al livello, l'accesso alla missione, le stelle, i punteggi, i tempi o i trofei persistono nel profilo selezionato. Esporta il tuo profilo prima di modificare i record. Un trofeo locale riflette il profilo attuale e non stabilisce che un playthrough non sia stato modificato.

### Trofei locali

Una carta di trofeo che mostra 3 / 5 ha bisogno di altri due passi. Controllare la serratura per vedere se è stato guadagnato. Platinum traccia gli altri 33 trofei. La freccia sotto un trofeo chiuso apre la sua guida.

Il launcher legge il catalogo trofeo per l'edizione mostrata nella configurazione del gioco. Il progresso appartiene al profilo attivo. Se la lista sembra sbagliata, confermare l'edizione e la lingua e controllare il profilo prima di segnalare un trofeo mancante. · [conferma l'edizione e la lingua](Installation.md#5-verifica-e-gioca)

[<picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege](https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies) · [<picture><img src="../../../docs/marks/trophy.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStationTrophies](https://www.playstationtrophies.org/game/call-of-duty-black-ops-declassified/guide/)

I 34 trofei <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita includono 18 bronzo, 11 argento, quattro oro e un platino. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified mantiene un record separato per ogni giocatore locale. Trofei aperti, filtro per grado o stato guadagnato, quindi selezionare una voce per i suoi requisiti. Una notifica appare nella lingua dell'interfaccia. Dove è disponibile un timestamp, il launcher lo visualizza nella tua zona di tempo <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.

Per verificare i progressi dopo un trasferimento, passare al profilo importato e cancellare entrambi i filtri. Una data mancante rimane vuota. I record modificati manualmente possono influenzare l'elenco. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified non invia questi record a <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Network.

## Guida di riferimento del launcher

<details open><summary><strong>🏆 Progressi del trofeo di lettura e sessioni di confronto</strong></summary>

#### Progressi e guide ai trofei

<p>«Trofei» elenca i 34 trofei. Apri il contatore per scegliere un grado. I filtri per i trofei bloccati e ottenuti modificano l’elenco senza cancellare i dati.</p>

<p>La scheda mostra i progressi verso l’obiettivo. Ad esempio, 3 / 5 significa che mancano due passaggi. Il lucchetto indica se hai ottenuto il trofeo. Per il platino contano gli altri 33 trofei.</p>

<p>La freccia sotto la coppa apre la guida per il trofeo bloccato e scompare quando lo sblocchi. «Guide» apre l’elenco completo. L’overlay usa le guide di <a href="https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies"><picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege</a>.</p>

<p><strong>Manca un premio?</strong> Scorrere le carte. Passare sopra il contatore di grado e selezionare la prima riga per mostrare tutti i gradi. Fare clic sul filtro di stato attivo di nuovo per cancellarlo. Cambiare un filtro restituisce l'elenco in alto.</p>

#### Quando i risultati differiscono

<p>Mancano assegnazioni o trofei? Controlla il nome giocatore del profilo, la regione del gioco e lo schema dei comandi attivo. Esegui un backup del profilo prima di importare o reimpostare i dati. Il ripristino potrebbe modificare dati utili per la diagnosi.</p>

<p>Se il gioco balbetta, riproduci la stessa scena dopo aver preparato gli shader. Notare la risoluzione, il tappo FPS e quando si verifica lo stutter. Controllare se succede solo la prima volta o su ogni passaggio. Se sicuro, controllare se il problema accade di nuovo dopo il riavvio. Nel rapporto bug, includere la versione del launcher, il ID del titolo, la versione di gioco, i passaggi, il risultato atteso e quello che è successo. Lasciare fuori salva, archivi di profilo e file di gioco. · <a href="Reports.md#cosa-includere">segnalazione bug</a></p>
</details>

<details open><summary><strong>💾 Esportazioni, reimpostazioni e statistiche</strong></summary>

#### Profili, archivi e ripristino

<p><strong>Profilo attivo.</strong> Scegli tra 27 avatar. Controllare il nome del giocatore e il ritratto nel programma del launcher e sovrapporre. Esci dal gioco prima di cambiare i profili. Controlli, immagini, audio, layout HUD, risultati e salvataggi appartengono al profilo selezionato. I profili sullo stesso PC possono usare i file di gioco preparati in comune.</p>

<p><a href="#riprendi-la-configurazione-del-profilo">Riprendi la configurazione</a>. Quando si aggiunge un altro profilo, selezionare Next per salvare il nome. Se la configurazione viene interrotta dopo di che, il launcher riprende all'ultimo passo salvato. Selezionare Annulla, quindi scegliere Continua a riprendere la configurazione o Smettere di scartare il profilo incompiuto. Dopo aver importato un profilo, controlla l'elenco dei giocatori prima di aprire nuovamente lo stesso archivio.</p>

<p><strong>Esportazione e importazione.</strong> Export crea un profilo ZIP. Scegli un nuovo nome di file. Gli archivi esistenti sono rimasti intatti. Può contenere preferenze personali, nome e progresso. Tienilo come un backup privato. Verificare la fonte di un archivio prima di importare e verificare che i salvaggi e i preset siano ancora disponibili in seguito.</p>

<p><strong>Ripristino ed eliminazione.</strong> L’azzeramento dei progressi riguarda i risultati di gioco e i trofei. Ripristina le singole impostazioni dai rispettivi menu. L’eliminazione riguarda l’intero profilo selezionato. Prima di eliminare l’ultimo profilo, creane un altro.</p>

#### Contenuto di un archivio del profilo

<p><strong>Selezione dei file.</strong> L’esportazione raccoglie i file trasferibili previsti dal formato del profilo. Possono includere salvataggi, trofei locali, impostazioni, preimpostazioni dell’HUD e statistiche. L’archivio del profilo non include la libreria di gioco né il programma di installazione del software di sistema.</p>

<p><strong>Controlli di importazione.</strong> Il file ZIP contiene un manifesto con la versione del formato, l’ID del titolo, il nome del profilo, le dimensioni e gli hash <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a>. Durante l’importazione vengono verificate la struttura, la presenza delle voci obbligatorie e la corrispondenza con il manifesto. Le voci duplicate o impreviste vengono rifiutate.</p>

<p><strong>Riservatezza dell’archivio.</strong> Gli hash permettono di rilevare differenze rispetto al manifesto. Non autenticano l’autore né nascondono il contenuto. L’archivio ZIP esportato non è cifrato. Prima di trasferire un profilo, verifica chi ha accesso alla destinazione e alle relative copie di sicurezza.</p>

#### Cosa succede quando azzeri i progressi

<p><strong>Dati interessati.</strong> Un reset colpisce salva, record di trofeo, istantanee locali di imbroglio, tempo di gioco e contatori di combattimento per il profilo attivo. Conferma prima il giocatore selezionato.</p>

<p><strong>Dati conservati.</strong> L’azzeramento dei progressi non modifica i file di configurazione del launcher né quelli di disposizione dell’HUD. Per ripristinare la grafica, l’audio o i comandi, usa il pannello delle impostazioni corrispondente.</p>

<p><strong>Dati residui.</strong> L’azzeramento dei progressi può spostare i dati precedenti in una cartella interna di backup del profilo. Questa funzione non cancella i dati dal disco in modo sicuro. Gli archivi esportati separatamente restano nelle destinazioni scelte.</p>

#### Tempo di gioco e statistiche

<p><strong>Cronologia degli avvii.</strong> Il launcher mostra il tempo di gioco totale e il primo e l’ultimo avvio registrati. Il tempo trascorso a giocare su un altro dispositivo o prima dell’inizio della registrazione potrebbe non essere incluso.</p>

<p><strong>Totale combinato.</strong> Le statistiche di combattimento riuniscono gli eventi registrati nelle diverse modalità, tra cui eliminazioni, colpi alla testa, uso dell’equipaggiamento e spostamenti. Il totale e le singole voci possono riferirsi agli stessi eventi. Non sommarli.</p>

<p><strong>Limiti.</strong> Alcuni valori richiedono nuovi eventi di gioco. Nei salvataggi più vecchi possono mancare i contatori necessari per ricostruire la cronologia completa. Gli azzeramenti e i risultati modificati possono influire sui confronti.</p>
</details>

<details open><summary><strong>📅 Date del Trofeo e guide esterne</strong></summary>

#### Raccolta e stato dei trofei

<p>La notifica mostra la tua attuale scorciatoia overlay a destra. Usalo per aprire il pannello, quindi selezionare Trofei per rivedere il premio.</p>

<p><strong>Collezione.</strong> Apri Trofei per il profilo attivo e filtra per stato e grado. Se non trovi un trofeo, controlla prima i filtri e il profilo.</p>

<p><strong>Registri locali.</strong> Lo stato di sblocco, le date e gli orari si riferiscono al profilo attivo. I trucchi possono modificare l’elenco. Un trofeo locale non dimostra che l’obiettivo sia stato raggiunto senza modifiche e non viene sincronizzato con un account ufficiale.</p>

<p>Nel profilo espandi «Trofei» e seleziona «Tutti i trofei» sotto i gradi. Il numero arancione a destra indica l’obiettivo. Quello a sinistra diventa arancione quando lo raggiungi.</p>

#### Come leggere le date dei trofei e il tempo di gioco

<p><strong>Quando ti sei guadagnato un trofeo.</strong> Date e orari utilizzano il fuso orario <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows e la lingua selezionata nel launcher. Se si cambia fusi orari, un trofeo guadagnato vicino a mezzanotte può mostrare una data diversa.</p>

<p><strong>Date mancanti.</strong> Se la data e l’ora di ottenimento mancano o non sono valide, il campo resta vuoto. Il launcher non le sostituisce con la data di oggi, di importazione del profilo o di pubblicazione di una guida. Un trofeo può risultare ottenuto anche senza una data precisa.</p>

<p><strong>Durata.</strong> Per il primo minuto il contatore mostra i secondi, poi i minuti e i secondi. Da un’ora in poi mostra le ore e i minuti interi. Un trattino indica che non è disponibile un valore valido. L’intervallo tra il primo e l’ultimo avvio comprende le pause e non misura il tempo di gioco.</p>

<p><strong>Uso di una guida.</strong> Confronta il nome e il requisito del trofeo con quelli indicati nel launcher. Se segui una guida per console, individua l’azione e verifica il comando assegnato in Comandi. Un link non funzionante non modifica lo stato locale del trofeo.</p>

#### Link ai trofei e guide di terze parti

<p><strong>Guide di trofeo.</strong> Nel launcher, i collegamenti russi aprono <a href="https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies"><picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege</a>. Le altre sette lingue aprono la guida inglese su <a href="https://www.playstationtrophies.org/game/call-of-duty-black-ops-declassified/guide/"><picture><img src="../../../docs/marks/trophy.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStationTrophies</a>. Se la guida si apre in cima, cerca il nome del trofeo inglese. Il overlay in-game si collega a <picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege in tutte le lingue.</p>

<p><strong>Condizioni per l’inserimento dei link.</strong> Questi link sono forniti a titolo informativo. L’autore di <a href="https://github.com/VasyanVC"><picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> non ha accordi promozionali con questi siti, non riceve commissioni per le visite e non rappresenta i gestori.</p>

<p><strong>Che cosa include il link.</strong> Il launcher apre l’indirizzo nel browser di sistema solo su tua richiesta. Il link può identificare un trofeo specifico, ma non contiene il tuo soprannome, lo stato di sblocco, la data e l’ora, i salvataggi o le tue statistiche. Puoi consultare i trofei in locale senza visitare siti di guide.</p>

<p><strong>Politiche dei siti esterni.</strong> Quando apri un link, il browser si collega al sito selezionato. Il gestore stabilisce le condizioni d’uso e le regole per il trattamento delle richieste e l’uso dei cookie. Gli autori delle guide e gli altri titolari conservano i diritti sui rispettivi materiali. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified non controlla le pubblicazioni, la pubblicità, la disponibilità o l’accuratezza dei consigli.</p>
</details>

<details open><summary><strong>🎯 Pratica, progresso e mod pianificati</strong></summary>

#### Trucchi, allenamento e modifiche ai progressi

<p><strong>Dinamiche di gioco.</strong> Su 1.02, abilitare un modifier di combattimento in Cheats e selezionare Play per iniziare la pratica con un salvataggio temporaneo e trofei separati. I progressi da quella sessione non si trasferiscono al salvataggio principale. Saltare cutscenes da solo non inizia una sessione di pratica.</p>

<p><strong>Risultati.</strong> Il livello, l’accesso alle missioni, le stelle, i punteggi, i tempi e i trofei vengono salvati nel profilo selezionato. Prima di confermare, controlla quale profilo è attivo. Usa un altro profilo per le prove.</p>

<p><strong>Ripristino di un risultato.</strong> Se i valori precedenti sono stati salvati prima dell’attivazione, il ripristino li recupera. In assenza di un’istantanea, il risultato selezionato può tornare al valore predefinito. Il ripristino di un’istantanea può sostituire un risultato più recente. Esporta prima una copia di sicurezza.</p>

<p><strong>Allenamento.</strong> Con «Proponi sempre l’allenamento» ricevi l’invito ogni volta che apri il menu corrispondente. Disattiva l’opzione per ripristinare il comportamento normale. Puoi ripetere l’allenamento senza cancellare il profilo.</p>

#### Come vengono applicati i modificatori locali

<p>Nessun rinculo o dispersione. Nelle esercitazioni offline, usa l’overlay per attivare o disattivare il rinculo e la dispersione sia quando spari dal fianco sia quando usi il mirino.</p>

<p><strong>Operazioni.</strong> Gli alleati invulnerabili sono destinati a proteggere gli alleati dai danni ordinari. Il suo effetto in combattimento ha ancora bisogno di verifica. Gli eventi Scripted possono rimuovere i caratteri. Skip video si applica ai dieci video delle Operazioni. Sequenze di gioco e risultati di missione rimangono visibili.</p>

<p><strong>Interruttori.</strong> Il launcher salva i valori dei modificatori di gioco nelle impostazioni del profilo. All’avvio il runtime usa queste impostazioni per modificare il comportamento del gioco. L’effetto può variare in base alla modalità e alla presenza della meccanica interessata nella scena.</p>

<p><strong>Ritorno al gioco normale.</strong> Esci dalla pratica e spegni tutti i modificatori di combattimento, inclusi gli alleati Invulnerabili, prima di selezionare nuovamente Play. Persistono modifiche dirette ai record del profilo. Rivedere i risultati e ripristinare i singoli record o utilizzare una precedente esportazione come necessario. Le operazioni del profilo non sono destinate a modificare i record ufficiali di servizio online.</p>

#### Modifiche e ottimizzazione

<p><strong>Funzioni disponibili oggi.</strong> Le impostazioni grafiche, l’editor dell’HUD e i modificatori di gioco integrati funzionano indipendentemente dal menu delle modifiche previsto per il futuro. Scegli un profilo e apri il pannello corrispondente. Il menu non consente ancora di installare componenti aggiuntivi di terze parti.</p>

<p><strong>Cosa modificano le impostazioni.</strong> Le impostazioni del profilo determinano come il runtime elabora i fotogrammi e posiziona l’HUD. La preparazione degli shader crea una cache locale. Per modificare la gamma, la scala dell’HUD o l’antialiasing, il launcher non deve sovrascrivere i file di gioco che hai fornito.</p>

<p><strong>Progetti per le mod create dall’autore.</strong> Intendo offrire le mie mod gratuitamente, senza richiedere contributi. Prevedo di salvare i componenti aggiuntivi separatamente e di applicare le modifiche all’avvio del gioco, preservando i file originali forniti dall’utente. Prima della pubblicazione documenterò i formati dei pacchetti, la procedura di attivazione e le versioni compatibili.</p>

<p>Idee per mod includono nuove modalità di campagna e cutscenes migliorati. La selezione finale è ancora aperta. Pianifichiamo di sviluppare mod accanto ai porti <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux e <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android. Fase di sviluppo · <a href="ROADMAP.md#ordine-di-sviluppo-per-piattaforma">Fasi di sviluppo</a></p>

<p><strong>Compatibilità e progresso.</strong> I miglioramenti delle prestazioni dipendono dalla scena, dall’hardware e dal driver. Fai una copia di sicurezza del profilo prima delle prove. Disattivare un’impostazione non annulla i risultati registrati, le modifiche ai salvataggi o i trofei ottenuti.</p>

<p>La partecipazione allo sviluppo e ai test è volontaria. Per i miei componenti aggiuntivi non prevedo vendite, attivazioni a pagamento, abbonamenti o privilegi per i donatori. Per pubblicare un componente aggiuntivo di terzi a nome del progetto occorre un’autorizzazione specifica dell’autore di Reclassified.</p>
</details>

---

<sub>[↑ Torna alle impostazioni del giocatore](README.md#impostazioni-del-giocatore) · [Tutte le guide](README.md) · [Ricevere assistenza](../SUPPORT.md#soluzioni-per-sintomo)</sub>
