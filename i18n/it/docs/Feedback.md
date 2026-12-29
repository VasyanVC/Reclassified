# Bug e miglioramenti

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Feedback.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Feedback.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Feedback.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Feedback.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Feedback.md) **[<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](Feedback.md)** [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Feedback.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Feedback.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#primi-passi) › [Tutte le guide](README.md) › [🛟 Risoluzione dei problemi](README.md#risoluzione-dei-problemi)</sub>

C'è qualcosa di rotto? · [Segnalare un errore](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) · [Controllare i bug aperti](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug) · [Trova un modulo specializzato](../SUPPORT.md#scegli-un-modulo-di-segnalazione)

**Qualcosa potrebbe funzionare meglio?** Suggerisci un miglioramento · [Proporre un miglioramento](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) · [Proposte aperte](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement) · [Proposte più discusse](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement+sort%3Acomments-desc)

## Limiti noti e test mancanti

[Compatibilità del software di sistema](Installation.md#4-configura-il-software-di-sistema) · Utilizzare il <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony PUP ufficiale non modificato. L'obiettivo è 3.74 o successivo. Questa versione accetta solo 3.74.

Questa tabella copre i limiti attuali, le caratteristiche pianificate e le lacune nel test. La storia del test distingue i risultati del gameplay del 15 dicembre dai controlli del launcher del 29 dicembre. Alcune voci non hanno un problema corrispondente. Vedi il tracker del problema per i rapporti. · [cronologia dei test](../CHANGELOG.md#risultati-dei-test) · [registro delle segnalazioni](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue)

| Area geografica | Che cosa è noto | Cosa aiuterebbe? |
| --- | --- | --- |
| 🖥️ Disponibilità della piattaforma | Solo <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 è in prova interna. Le porte pianificate non hanno date di rilascio. <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U è tentativo. · [Porting previsti](ROADMAP.md#ordine-di-sviluppo-per-piattaforma) | Per i suggerimenti della piattaforma, descrivere il tuo caso di utilizzo. · [descrivere il caso di utilizzo](#proporre-un-miglioramento) |
| 📊 Tasso di fotogramma | La <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon integrata ha mancato l'obiettivo 60 FPS nella rete Mission 7 e nel test di illuminazione Mission 1. · [Missione 7 rete](Performance.md#ripetibilità-dei-risultati-della-missione-7) · [Test di illuminazione della missione 1](Performance.md#test-di-illuminazione-della-missione-1) | Includi il tuo GPU, fonte di energia, scala di render e scena in un [confronto](Comparison.md). |
| Lingue del gioco | La tua edizione determina quali lingue e film sono disponibili. La lingua di gioco che si seleziona colpisce anche il dialogo. La lingua del launcher controlla la propria interfaccia, le notifiche di trofeo e il prompt dei salti. | Controlla il tuo ID del titolo. Se una selezione supportata visualizza la lingua errata. · [Verifica l’ID del titolo](Editions.md) · [Segnala testo errato](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) |
| Scorciatoia dell’overlay | Il tasto di attivazione accetta una chiave della tastiera o un pulsante del controller. I pulsanti del mouse e gli assi del bastone non possono attivarlo. | Segnala un binding che non riesce o richieda un altro tipo di input. · [Segnala un’assegnazione che non funziona](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) · [richiedere un altro tipo di input](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) |
| Statistiche | Un timestamp mancante o un vecchio salvataggio senza un contatore registrato può lasciare un valore vuoto. | Verificare le [statistiche mancanti](PLAYER.md#capire-le-statistiche-mancanti). Se un valore precedentemente registrato scompare, conservare il salvataggio originale. |
| Campagna | Tutte le otto combinazioni hanno superato i controlli di lancio e di ritorno. Il record di gameplay separato copre l'Operazione 1 su PCSB00232 1.02. · [controlli di lancio e ritorno](Editions.md#verifiche-di-avvio) | Condividi un risultato di prova con l'edizione, la missione e l'ultimo checkpoint raggiunto. · [Condividi un risultato di test](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml) |
| Multigiocatore | Sono possibili due fasi di lancio. Non è stata fissata alcuna data. | Vedi la [roadmap](ROADMAP.md#multigiocatore). La versione attuale supporta il gioco locale. |
| Controllori fisici | Il rilevamento <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense è stato verificato. I test di input del software non stabiliscono il supporto di vibrazione o movimento su un dispositivo fisico. | [Descrivi il dispositivo](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml), la connessione e l'azione che dovrebbero produrre feedback. |
| Allenamento offline | Sette di otto effetti sperimentati hanno avuto osservazioni di sostegno. | Registra la scena e osserva il risultato in un [rapporto di prova](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml). |
| Prestazioni | I risultati del computer portatile pubblicato utilizzano 16 GB di RAM. Non viene registrata alcuna misura equivalente 8 GB. | [Confronta due prove](Comparison.md) con lo stesso percorso, driver, scala e cappuccio. |

### Due comportamenti da tenere d’occhio

Ciascuno si è verificato una volta durante i test interni e non si è ripreso nei controlli di follow-up. È possibile segnalare uno anche se non è possibile riprodurlo.

| Che cosa si nota | Cosa includere |
| --- | --- |
| Il profilo di messa a fuoco scompare mentre si preme Tab in Configurazione di gioco → Database. · [Configurazione del gioco → Database](Profiles.md#trovare-i-file-nel-database) | Il test tedesco ha raggiunto l'edizione prevista, ma il browser non ha indicato la messa a fuoco della tastiera. [Segnala l'ultimo pulsante visibile](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml), la lingua di interfaccia, la scala di visualizzazione e se hai appena ridimensionato la finestra o le app commutate. |
| La posizione di riproduzione della musica del menu salta o si blocca quando si disattiva l’audio. · [menu musica](PLAYER.md#musica-del-menu) | Un controllo di temporizzazione cadde al di fuori della tolleranza di 160 ms prima di qualsiasi ingresso touch. Non sapevamo perche'. Segnala i tempi visualizzati, se la finestra era visibile e se la pista era appena loop. · [Segnala gli orari visualizzati](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |

## Miglioramenti recenti da verificare

Hai già tracciato un problema specifico? [Confronta il tuo risultato con il report originale](Reports.md#verificare-una-correzione-segnalata).

| Variazione interna | Come controllarlo | Se differisce |
| --- | --- | --- |
| Suggerimenti di ingresso seguire un nuovo legame di sovrapposizione | Assegnare una chiave diversa nell'overlay. Riaprire il launcher e controllare lo stesso profilo. | [Rapporto sull'ingresso](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) |
| Nuovi profili iniziano a pieno volume master | Con la riproduzione disattivata, ispezionare il cursore su un profilo fresco. Torna indietro e verifica il valore salvato sul tuo profilo originale. | [Rapporto audio](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| Il giocatore di menu mantiene il tempo mentre è muto · [lettore del menu](PLAYER.md#musica-del-menu) | Avviare la pista, mutela per 20 secondi, quindi controllare la posizione prima e dopo la dismutazione. I loop, quindi usa un punto vicino all'inizio. | [Segnala un problema di riproduzione](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| Toccare la ricerca nel menu · [lettore del menu](PLAYER.md#musica-del-menu) | Pausa la pista. Trascinare la forma d'onda con un dito e tenerlo fermo. Toccare un altro punto con un secondo dito. L'anteprima dovrebbe rimanere sotto il primo dito. Se il gesto viene annullato, la posizione precedente deve essere ripristinata. | [Segnala il dispositivo, la dimensione della finestra e il tempo mostrato](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| Launcher rilascia i processi del browser durante il gioco | Confrontare il launcher visibile con una sessione in esecuzione. Contare il gioco e il launcher separatamente. | [Campo di applicazione del processo e misure](Performance.md#misurazioni-del-launcher) |
| Selezione di un archivio di gioco | Selezionare un'edizione supportata in una cartella, ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z o <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Controllare il titolo rilevato ID e la versione prima di applicare qualsiasi cosa. Annullare e verificare che il gioco installato non sia cambiato. | [Requisiti di archivio](Installation.md#3-importa-il-gioco) · [Rapporto di configurazione](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| Un profilo può riprendere la configurazione dopo un riavvio | Su un nuovo profilo di prova, completare un passo, chiudere il launcher e riaprirlo. Il mago dovrebbe tornare all'ultimo passo salvato. Se una selezione di file fallisce, controlla che la procedura guidata rimanga aperta. | [Ripristino del profilo](Profiles.md#riprendi-la-configurazione-del-profilo) |
| Nomi dopo un cambiamento di lingua | Su un profilo di prova, nominare un `Display` a colori preimpostato. Cambia le lingue. L'etichetta del menu dovrebbe cambiare mentre il nome preimpostato rimane lo stesso. Controlla anche l'[elenco dei profili](Profiles.md#riprendi-la-configurazione-del-profilo) e il [database](Profiles.md#trovare-i-file-nel-database). | [Interfaccia o bug del profilo](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) |
| Annullare una modifica preimpostata | Salvare una preimpostazione in un profilo di prova. Modificare la tinta, rinominare il preset e selezionare Undo. Il nome precedente dovrebbe tornare con la nuova tinta. Scegliere Annulla quando si parte. Riaprire Display nello stesso profilo e verificare che la tinta salvata originale sia tornata. | [Preimpostazioni di colore](PLAYER.md#preimpostazioni-di-colore) · [Segnala un problema](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) |
| Cambiamenti di lingua al ritorno alla schermata iniziale | Lascia Grafica e passa immediatamente le lingue nel menu del profilo. Il menu e lo stesso profilo dovrebbero usare quella lingua dopo un riavvio. | [Segnala un problema linguistico](#segnala-un-problema-linguistico) |
| Trovare una licenza in una piccola finestra | In Informazioni, cercare `zlib`, quindi `vgmstream`. Controllare che l'intestazione selezionata rimanga sotto la barra di ricerca. Cancellare la query e verificare che gli argomenti precedentemente aperti sono ancora aperti. | [Ricerca guida e scorciatoie](PLAYER.md#cercare-nella-guida-del-launcher) |
| Ritorno al campo di ritardo audio | Su un profilo di prova, digitare un nuovo ritardo audio in Sound. Mentre il cursore è ancora sul campo, cercare di chiudere il launcher. Premere Esc al prompt dei salvataggi. Si dovrebbe essere in grado di modificare lo stesso valore senza fare clic sul campo di nuovo. Chiudere il launcher e scegliere Annulla al prompt successivo. Riavviare e controllare il ritardo e il volume originale. | [Salva, annulla e ripristina](PLAYER.md#salva-annulla-e-ripristina) |
| Tornare indietro durante la configurazione | Quando si crea un profilo, premere Esc come Impostazione gioco si apre. Se si atterra su Interface (HUD), selezionare nuovamente Avanti. Una volta che la configurazione del gioco è aperta, controlla che Back e Next sono visibili e Back ti restituisce allo HUD. | [Riprendi la configurazione](Profiles.md#riprendi-la-configurazione-del-profilo) |
| Una lingua di gioco confermata rimane con il profilo | Nella configurazione del gioco, selezionare la lingua evidenziata e applicarla. Riavviare il launcher con una seconda edizione disponibile. L'[edizione salvata](Installation.md#5-verifica-e-gioca) dovrebbe rimanere selezionata. | [Rapporto di configurazione](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| Un preset HUD sopravvive a un riavvio | Su un profilo di prova, salvare un layout chiamato, contrassegnare un favorito e spostare il pannello galleggiante. Riaprire il launcher e controllare tutti e tre nello stesso profilo. | [Controllare un layout salvato](PLAYER.md#editor-dellhud-preferiti-e-preimpostazioni) |
| I controlli di file e la preparazione del shader sono separati | Con il software di gioco e di sistema pronto e shader ancora in sospeso, controllare il messaggio nella configurazione di gioco. Dovrebbe puntare alla compilazione di shader. Giocare si sblocca quando la preparazione termina. | [Controllare la disponibilità](Installation.md#5-verifica-e-gioca) |
| La navigazione del database rimane visibile in una breve finestra | In Impostazione del gioco → Database, premere Tab per focalizzare l'ultima sezione link. Abbassa la finestra, poi passare attraverso le cartelle. Il link selezionato dovrebbe rimanere in vista e la voce non dovrebbe mai coprire la riga concentrata. | [Navigazione del database](Profiles.md#trovare-i-file-nel-database) |
| Il controller apre la voce del menu selezionata | Nella schermata iniziale, focalizzare Impostazioni con il suo submenu chiuso e passare sopra il profilo senza fare clic. Premere Giù per selezionare Trofei. Conferma con il controllore, poi torna indietro. I trofei dovrebbero essere ancora selezionati. | [Menu principale e comandi](PLAYER.md) |
| La scheda di supporto si riprende dopo un outage | Con la tavola aperta, ricollegatevi. Se l'ultima lista valida era vuota, i primi nomi disponibili dovrebbero apparire senza riaprire la scheda. Una lista cache può rimanere visibile durante un'outage. | [Risoluzione dei problemi del Consiglio](../SUPPORT.md#bacheca-dei-sostenitori) |
| Le modifiche del dispositivo raggiungono la pagina del suono | Collegare un auricolare mentre un'altra pagina è aperta. Ritorna a Sound e controlla l'elenco di output. | [Segnala un problema audio](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| Un controller si ricollega durante un test | Nei Controlli, prova una volta la vibrazione Test. Se la connessione cambia, verificare se il test è disponibile per il dispositivo corrente. Registrare il risultato del test separatamente da qualsiasi feedback nel gioco. | [Verifiche del controller](../SUPPORT.md#verifiche-del-controller) |
| I titoli del raccoglitore nativo seguono la lingua dell'interfaccia | Seleziona una lingua di interfaccia diversa, apri un gioco o un raccoglitore di profilo e cancella. Controllare il titolo, separatamente dai pulsanti standard <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. | [Segnala una traduzione](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) |

Una modifica visibile in una versione di sviluppo potrebbe non esistere nella versione che hai. Se un comportamento di lavoro precedente fallisce, segnala una regressione. Includi entrambi gli identificatori se noti. · [segnalare una regressione](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml)

## Proporre un miglioramento

1. Controllare l'[indice delle impostazioni](Settings.csv), la [roadmap](ROADMAP.md) e le [proposte precedenti](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aenhancement). Un'impostazione può già esistere sotto un altro nome.
2. Se esiste una proposta di corrispondenza, aggiungere una reazione o spiegare un caso di utilizzo che il thread non ha coperto. Iscriviti per gli aggiornamenti. Il conteggio dei commenti misura la discussione, non la priorità.
3. Altrimenti, apri una richiesta di funzionalità. Descrivi il compito, dove diventa difficile e un modo per verificare una soluzione. Non è necessaria alcuna storia medica o dati personali. · [aperto una funzione richiesta](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

<details><summary>♿ Suggerisci un miglioramento dell'accessibilità</summary>

Descrivi il compito in termini di ciò che il giocatore ha bisogno di vedere, ascoltare o fare. Puoi lasciare i dettagli personali o medici.

| Invece di... | Dare un esempio testable |
| --- | --- |
| “Aggiungi testo più grande.” | “Lasciatemi ingrandire i sottotitoli di dialogo senza scagliare il minimap.” |
| “Migliorare le richieste del pulsante.” | “Mostra il pulsante assegnato accanto all’indicatore di attesa, anche quando cambio controller.” |

Un esempio pubblico da un altro progetto è facoltativo. Collegare direttamente alla sezione relativa, spiegare quale comportamento aiuta, e dire che cosa dovrebbe rimanere invariato. Non sono necessari screenshot o beni copiati.

Selezionare Accessibilità nel campo Area. Il modulo registra questa scelta nel corpo del problema. Un manutentore può anche aggiungere l'etichetta di accessibilità.

[Richieste di ricerca per area](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aenhancement+in%3Abody+%22Accessibility%22+sort%3Aupdated-desc) · [Sfoglia le segnalazioni per etichetta](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aaccessibility+sort%3Aupdated-desc) · [Proporre un cambiamento](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

</details>

Proposta di esempio · Anteprima etichette HUD più lunghe prima di salvare

- Compito — Organizzare un layout HUD che funziona in due lingue di interfaccia.
- **Barrier** — Una breve etichetta si adatta. Controllare la versione più lunga richiede la commutazione delle lingue e rivisitare lo stesso layout.
- **Controllo di successo** — Il giocatore può visualizzare in anteprima l'etichetta più lunga e annullare senza cambiare il layout salvato o la lingua attiva.

Questo esempio illustra una richiesta. Non è un impegno roadmap.

## Segnala un problema linguistico

🌐 Controlla prima entrambe le selezioni. [Confronta il launcher e le lingue di gioco](Editions.md#quale-impostazione-linguistica-dovrei-cambiare) · [Trova i rapporti linguistici precedenti](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Alanguage+sort%3Aupdated-desc)

Utilizzare lingua o problema di testo per la formulazione errata, un inaspettato fallback o personaggi mancanti. Scrivi il rapporto in inglese. Una breve descrizione dell'azione colpita è sufficiente. Non incollare mai il dialogo, caricare file di lingua o collegare un profilo. · [Problema di lingua o di testo](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml)

- Testo corretto ma ritagliato — Utilizzare il modulo grafico con risoluzione, scala UI e lo schermo interessato. · [forma grafica](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml)
- **Lingua assente dalla tua edizione di gioco** — Rivedere la [tabella di lingua](Editions.md#cerca-una-lingua-del-gioco) prima di archiviare un difetto.
- **Nuova richiesta di lingua** — Utilizzare la richiesta di funzionalità e specificare il launcher, il sovrapposizione o il contenuto di gioco. · [Richiesta di una funzionalità](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

[Traccia i miei rapporti](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+author%3A%40me) · [Guida alla segnalazione di bug](Reports.md) · [Politica di sicurezza](../SECURITY.md)

---

<sub>[↑ Torna alla risoluzione dei problemi](README.md#risoluzione-dei-problemi) · [Tutte le guide](README.md) · [Ricevere assistenza](../SUPPORT.md#soluzioni-per-sintomo)</sub>
