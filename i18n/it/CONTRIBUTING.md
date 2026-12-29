# Feedback sulla documentazione

[<kbd><img src="../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../CONTRIBUTING.md) [<kbd><img src="../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../ru/CONTRIBUTING.md) [<kbd><img src="../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../de/CONTRIBUTING.md) [<kbd><img src="../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../fr/CONTRIBUTING.md) [<kbd><img src="../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../es/CONTRIBUTING.md) **[<kbd><img src="../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](CONTRIBUTING.md)** [<kbd><img src="../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../pl/CONTRIBUTING.md) [<kbd><img src="../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../ja/CONTRIBUTING.md)

<sub>[<picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](README.md#primi-passi) › [Tutte le guide](docs/README.md) › [🛠️ Come contribuire](docs/README.md#documentazione-di-riferimento-del-progetto)</sub>

[Panoramica](README.md) · [Cronologia dei test](CHANGELOG.md)

Utilizzare problemi → Nuovo problema per una spiegazione mancante, voce di compatibilità errata o collegamento rotto. Si prega di scrivere in inglese. Cerca prima i rapporti esistenti.

Link alla sezione interessata, spiegare il problema e suggerire una correzione. Per domande di compatibilità, includere solo il ID del titolo e la versione. Non caricare file di gioco, chiavi, firmware, profili, screenshot contenenti informazioni personali o log non rilevati.

Per una richiesta di pull di documentazione, utilizzare i link relativi, mantenere il riepilogo e la roadmap in sincronizzazione e controllare README su un telefono e desktop. Tenere i risultati osservati separati dal supporto pianificato.

## Confermare un bug senza scrivere codice

Inizia con i [bug aperti](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug). Se hai autorizzato l'accesso a una versione, controlla il report originale per l'edizione esatta, la versione e la scena. Salta qualsiasi passo che rischi la perdita di dati. Rispondi al thread originale con uno di questi risultati.

| Risultato | Cosa aggiungere |
| --- | --- |
| Osservato | Costruire, ID del titolo, versione di gioco, tentativi e prima differenza visibile |
| Non osservato | Stessi dettagli più eventuali differenze nelle impostazioni o nell'hardware |
| Incapace di testare | Menzione di un blocco solo se è possibile chiarire la relazione |

Un tentativo infruttuoso non stabilisce una soluzione. Per le modifiche alla documentazione o a una patch futura, fare riferimento al numero di emissione nella richiesta pull. Guida di segnalazione. · [Guida alle segnalazioni](docs/Reports.md)

## Classificare segnalazioni e suggerimenti

Utilizzare bug per comportamento inaspettato, il miglioramento per nuove funzionalità e la documentazione per le guide. Controllare tutti i problemi prima di unire i duplicati. Una proposta con molti commenti non è programmata automaticamente. Quando una terra fissa, registrare la versione interessata e le condizioni di prova nella storia di prova. · [tutte le segnalazioni](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue) · [cronologia dei test](CHANGELOG.md)

I gruppi <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub si unirono alle richieste di estrazione da parte delle loro etichette per le note di rilascio generate. Applicare l'etichetta pertinente alla richiesta pull così come il problema. Se un cambiamento abbraccia le categorie, utilizzare l'impatto principale dell'utente. Tenere i risultati dei test privati separati dai reclami di rilascio pubblico.

## Preparare i filtri per le segnalazioni

<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub applica solo etichette che già esistono. Sul ramo predefinito, un manutentore può aprire Azioni → Preparare le etichette dei problemi → Eseguire il flusso di lavoro e lasciare Preview selezionato. Il riassunto elenca le etichette esistenti e mancanti. L'anteprima ha solo letto l'accesso.

Scegliere Crea mancante in un'esecuzione manuale separata per aggiungere etichette mancanti. Questa modalità ha bisogno del permesso di scrivere problemi. Non rinomina mai, ricolora o rimuove le etichette esistenti e non cambia i problemi più vecchi. Se una corsa si ferma a metà strada attraverso, anteprima di nuovo prima di riprovare. Nessun flusso di lavoro viene eseguito su una presentazione del giocatore.

Se le azioni non sono disponibili, crea i nomi mancanti manualmente dall'elenco delle etichette. Senza queste etichette, i giocatori possono ancora cercare il [tracker per titolo o sintomo](docs/Reports.md#cerca-una-segnalazione-esistente). · [elenco etichette](../../.github/labels.py)

## Verificare una modifica alla documentazione

| Recensione in <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub | Cosa verificare |
| --- | --- |
| 📝 **I file sono cambiati** | Per una lista di controllo generata, controlla il [generator](../../.github/setup_cards.py)e accanto all'output. |
| 👁️ **Contrassegnamento** | Aprire il file sul ramo proposto. Espandere ogni sezione modificata e controllare che le tabelle, le liste e i blocchi di codice finiscono dove previsto. |
| 🔗 **Navigazione dei lettori** | Avviare a [Tutte le guide](docs/README.md), seguire il link modificato, quindi tornare utilizzando il piè di pagina. Per un modulo di segnalazione, verificare la guida collegata e i nomi delle opzioni esatte. |
| 🌐 **Traduzioni di Launcher** | Abbina l'argomento Informazioni per la sua sezione e lo scopo. Controllare tutte le otto lingue per gli stessi prerequisiti, avvisi, numeri di versione e passi. Aggiornare tutte le otto guide e utilizzare le etichette dei menu mostrate in ogni lingua. · [Argomento delle informazioni](docs/Information.md#sezioni) |

Per una correzione che dipende da una particolare vista, descrivere la pagina, la sezione e la larghezza dello schermo che hai controllato. Evitare compresi gli screenshot privati.

Aprire la scheda di controllo della richiesta di pull e ispezionare i controlli di documentazione. Il lavoro controlla i percorsi relativi, le voci e gli obiettivi di avviso dei componenti. Controlla anche i requisiti del firmware, i link del modulo di segnalazione e tutti i 24 kit di configurazione offline con i loro manifesti <picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. I manutentori possono anche eseguirlo da Azioni sul ramo predefinito. Un controllo di passaggio non può confermare il gameplay, siti Web esterni o termini di licenza.

## Mantenere le tabelle ricercabili

Mantenere l'ordine [Compatibility.csv](docs/Compatibility.csv) in edizione README con la prima versione base. Aggiornare la guida dell'edizione a fianco di ogni cambiamento di prova. Tenere indipendente il pacchetto, il test del Launcher e le colonne di prova del gioco. Registra un lancio solo dopo aver controllato l'eseguibile selezionato, la sessione di gioco e il ritorno allo stesso profilo. Registra una missione solo dopo aver osservato il gameplay. Il flusso di lavoro della documentazione confronta le otto righe contro le guide e controlla i sei gruppi runtime. · [guida alle edizioni](docs/Editions.md)

Per [Settings.csv](docs/Settings.csv), utilizzare un'attività per riga. Includere i termini che un giocatore potrebbe cercare, il menu e un'azione concreta. Campi citati contenenti virgole. Il flusso di lavoro rifiuta le chiavi duplicate, le righe incomplete e i prefissi della formula del foglio di calcolo. Verificare l'effettiva impostazione del launcher prima di cambiare la sua descrizione.

## Mantenere sincronizzate le istruzioni di configurazione

Le otto liste di controllo provengono dalla tabella di compatibilità e dal generatore della lista di controllo. Dopo aver esaminato una modifica ai record di origine, eseguire il seguente dalla root del repository e includere la guida aggiornata nella stessa richiesta pull. · [8 liste di controllo](docs/Setup.md) · [generatore di lista di controllo](../../.github/setup_cards.py)

```sh
python3 -I .github/setup_cards.py --write
python3 -I .github/setup_cards.py --check
```

Il lavoro di documentazione rifiuta una guida obsoleta. Il [flusso di lavoro manuale](../../.github/workflows/setup.yml) prende un ID del titolo, versione e formato di importazione. Per gli archivi, un numero di byte non imballato opzionale aggiunge una [stima temporanea dello spazio](docs/Installation.md#verifica-dello-spazio-necessario-per-larchivio) al riepilogo e alla lista di controllo. Tenere il limite 8 GiB e 256 MiB riserva in sincronizzazione con l'importatore. L'artefatto contiene esattamente quattro file e richiede sette giorni di conservazione. I suoi valori <picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 si applicano ai file non editati all'interno dello ZIP. Né il lavoro ha bisogno di un gioco, un firmware o un profilo utente.

## Moduli di discussione

La guida comunitaria collega a tre categorie <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Discussions. Per attivare i moduli, attivare Discussione con Q&A nel formato domanda e risposta e idee e mostrare e dire come discussioni aperte. I loro slug URL devono corrispondere ai nomi dei file del modello sul ramo predefinito. I modelli non creano categorie. · [guida della comunità](docs/Community.md)

Se il nome del repository o le slitte di categoria cambiano, aggiorna i link e il selezionatore del problema insieme. Il controllo della documentazione verifica gli obiettivi locali. Confermare i moduli dal vivo in <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub dopo la pubblicazione.

## Comunità

[Formati di report](docs/Community.md) · [Metodologia dei benchmark](docs/Performance.md)

Utilizzare il modulo di documentazione per le modifiche di testo e link. Il modulo di prova è per osservazioni riproducibili da parte dei tester con accesso alla versione denominata. I binari pubblici non sono disponibili. Tenere tutti i dati personali e di gioco fuori dai rapporti.

## Fonti e assistenza dell’IA

Credito qualsiasi materiale riutilizzato e link alla sua fonte e termini. Se AI ha aiutato, nominare lo strumento, identificare i file colpiti e descrivere ciò che hai controllato te stesso. Includi eventuali passaggi non testati. Omettere richieste private, credenziali e dati di gioco. Consultare la guida ai contributi. · [Orientamento dei contributi](docs/AI.md#come-contribuire-con-lia)
