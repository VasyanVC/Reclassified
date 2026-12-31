# Bug e miglioramenti

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Seleziona una lingua</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Feedback.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Feedback.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Feedback.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Feedback.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Feedback.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Feedback.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Feedback.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Feedback.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#primi-passi"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Tutte le guide</a> › <a href="README.md#risoluzione-dei-problemi">🛟 Risoluzione dei problemi</a></sub></p>

📦 [Windows x64 · 0.0.1](https://github.com/VasyanVC/Reclassified/releases) · [src · 0.0.2](https://github.com/VasyanVC/Reclassified/tree/main/src) · [Codice sorgente e compilazione](../../../src/BUILD.txt) · [GPL-3.0-only](../../../LICENSE)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Argomenti correlati nel launcher</strong></summary>

Apri le informazioni nel launcher e scegli una sezione oppure usa i link qui sotto per leggere gli stessi argomenti qui.

- 🚀 **<a href="../../../docs/guide/it.md#01-panoramica-e-primi-passi">01 Panoramica e primi passi</a>** — <a href="../../../docs/guide/it.md#individuare-e-segnalare-errori">Individuare e segnalare errori</a>
- ⚖️ **<a href="../../../docs/guide/it.md#09-diritti-e-condizioni">09 Diritti e condizioni</a>** — <a href="../../../docs/guide/it.md#come-contribuire">Come contribuire</a> · <a href="../../../docs/guide/it.md#modifiche-e-ottimizzazione">Modifiche e ottimizzazione</a>

</details>

[Qualcosa non va? Segnala un bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) · [Consulta i bug aperti](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug) · [Trova un modulo specifico](../SUPPORT.md#scegli-un-modulo-di-segnalazione)

[Qualcosa potrebbe funzionare meglio? Suggerisci un miglioramento](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) · [Proposte aperte](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement) · [Proposte più discusse](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement+sort%3Acomments-desc)

## Limiti noti e test mancanti

[Compatibilità del software di sistema](Installation.md#4-configura-il-software-di-sistema) · Scarica il software di sistema dal sito di <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony o seleziona il PUP originale. L’obiettivo è supportare la versione 3.74 e successive. Al momento è accettata solo la 3.74. Nella versione 0.0.2, usa "Cartella 3.74" solo per i file già estratti da una precedente installazione.

Questa tabella raccoglie i limiti attuali, le funzioni previste e le prove ancora da effettuare. La [cronologia dei test](../CHANGELOG.md#risultati-dei-test) distingue i risultati in gioco del 15 dicembre dalle verifiche del launcher del 29 dicembre. Alcune voci non hanno una segnalazione corrispondente. Consulta l’[elenco delle segnalazioni](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue).

| Ambito | Cosa sappiamo | Come contribuire |
| --- | --- | --- |
| 🖥️ Piattaforme disponibili | <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 · 0.0.1. Non sono state fissate date di uscita per i [porting previsti](ROADMAP.md#ordine-di-sviluppo-per-piattaforma). <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U è ancora da valutare. | Se proponi una piattaforma, [descrivi come vorresti usarla](#proporre-un-miglioramento). |
| 📊 Frequenza fotogrammi | La GPU <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon integrata non ha raggiunto l’obiettivo di 60 FPS nella [nuova prova della missione 7](Performance.md#ripetibilità-dei-risultati-della-missione-7) e nel [test dell’illuminazione della missione 1](Performance.md#test-di-illuminazione-della-missione-1). | In un [confronto](Comparison.md) indica GPU, alimentazione, scala di rendering e scena. |
| Lingue del gioco | Le lingue e i filmati disponibili dipendono dall’edizione. La lingua scelta per il gioco influisce anche sui dialoghi. La lingua del launcher determina quella della sua interfaccia, delle notifiche dei trofei e dell’indicazione per saltare i filmati. | [Controlla l’ID del titolo](Editions.md). [Segnala un testo errato](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) se, dopo aver scelto una lingua supportata, ne compare un’altra. |
| Scorciatoia dell’overlay | Per aprire e chiudere l’overlay puoi usare un tasto della tastiera o un pulsante del controller. Non puoi usare pulsanti del mouse o assi delle levette. | [Segnala un’assegnazione che non funziona](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) o [richiedi un altro tipo di input](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml). |
| Statistiche | Un valore può restare vuoto se manca la data e l’ora o se un vecchio salvataggio non contiene il relativo contatore. | [Controlla le statistiche mancanti](PLAYER.md#capire-le-statistiche-mancanti). Se scompare un valore già registrato, conserva il salvataggio originale. |
| Campagna | Lo sviluppatore ha completato tutte le missioni e le ha rigiocate senza riscontrare problemi che impedissero di proseguire. Tutte e otto le combinazioni hanno superato le [verifiche di avvio e ritorno al launcher](Editions.md#verifiche-di-avvio). Il test in gioco separato riguarda l’operazione 1 su PCSB00232 1.02. | [Condividi il risultato del test](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml) indicando l’edizione, la missione e l’ultimo checkpoint raggiunto. |
| Multigiocatore | Previsto per il 2027. | Consulta il [piano di sviluppo](ROADMAP.md#multigiocatore). La build attuale supporta il gioco in locale. |
| Controller fisici | La vibrazione ha funzionato sui controller provati dallo sviluppatore. Il rilevamento di <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense è stato verificato. Le prove software degli input non dimostrano che la vibrazione o i comandi di movimento funzionino su un dispositivo fisico. | [Descrivi il dispositivo](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml), la connessione e l’azione che dovrebbe produrre una risposta fisica. |
| Allenamento offline | Sono stati osservati sette degli otto effetti provati. La protezione degli alleati resta da confermare. | Indica la scena e il risultato osservato in un [resoconto del test](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml). |
| Prestazioni | I risultati pubblicati sono stati ottenuti su un portatile con 16 GB di RAM. Non sono disponibili misurazioni equivalenti con 8 GB. | [Confronta due prove](Comparison.md) con lo stesso percorso, driver, scala e limite FPS. |

### Due comportamenti da tenere d’occhio

Ciascun problema si è presentato una sola volta durante i test interni e non si è ripetuto nelle verifiche successive. Puoi segnalare entrambi i problemi anche se non riesci a riprodurli.

| Cosa noti | Cosa includere |
| --- | --- |
| Il contorno della selezione scompare quando premi Tab in [Configura gioco → Banca dati](Profiles.md#trovare-i-file-nella-banca-dati). | Nel test in tedesco è stata raggiunta l’edizione prevista, ma il browser non indicava dove si trovasse il focus della tastiera. [Indica l’ultimo pulsante visibile](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml), la lingua dell’interfaccia, la scala dello schermo e se avevi appena ridimensionato la finestra o cambiato applicazione. |
| La posizione di riproduzione della [musica del menu](PLAYER.md#musica-del-menu) salta o si blocca quando si disattiva l’audio. | Una verifica dei tempi ha superato la tolleranza di 160 ms prima di qualsiasi tocco. Non è stato possibile stabilirne il motivo. [Indica i tempi visualizzati](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml), se la finestra era visibile e se il brano era appena ricominciato. |

## Miglioramenti recenti da verificare

Stai già seguendo una segnalazione specifica? [Confronta il tuo risultato con la segnalazione originale](Reports.md#verificare-una-correzione-segnalata).

| Modifica | Come verificarla | Se il risultato è diverso |
| --- | --- | --- |
| Le indicazioni a schermo seguono la nuova scorciatoia dell’overlay | Assegna un altro tasto nell’overlay. Riapri il launcher e controlla lo stesso profilo. | [Segnalazione sui comandi](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) |
| Nei nuovi profili il volume generale parte dal massimo | Con l’audio disattivato, controlla il cursore in un profilo nuovo. Torna al profilo originale e verifica il valore salvato. | [Segnalazione sull’audio](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| Il [lettore del menu](PLAYER.md#musica-del-menu) continua ad avanzare anche con l’audio disattivato | Avvia il brano, disattiva l’audio per 20 secondi e controlla la posizione prima e dopo averlo riattivato. Il brano si ripete in ciclo, quindi scegli un punto vicino all’inizio. | [Segnala un problema di riproduzione](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| Spostarsi nel brano con il tocco nel [lettore del menu](PLAYER.md#musica-del-menu) | Metti in pausa il brano. Trascina la forma d’onda con un dito e tienilo fermo. Tocca un altro punto con un secondo dito. L’anteprima dovrebbe restare sotto il primo dito. Se il gesto viene annullato, dovrebbe essere ripristinata la posizione precedente. | [Indica dispositivo, dimensioni della finestra e tempo visualizzato](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| Il launcher termina i processi del browser durante la partita | Confronta lo stato con il launcher visibile e quello con una sessione in corso. Conta separatamente i processi del gioco e del launcher. | [Processi inclusi e misurazioni](Performance.md#misurazioni-del-launcher) |
| Selezione di un archivio di gioco | Seleziona una sola edizione supportata in una cartella o in un archivio ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z o <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Controlla l’ID del titolo e la versione rilevati prima di applicare modifiche. Annulla e verifica che il gioco installato sia rimasto invariato. | [Requisiti degli archivi](Installation.md#3-importa-il-gioco) · [Segnalazione sulla configurazione](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| Verificare le impostazioni del primo profilo | Modifica un’impostazione, salvala e riavvia il launcher. Verifica che il nuovo valore sia ancora selezionato. | [Ripristino del profilo](Profiles.md#riprendi-la-configurazione-del-profilo) |
| Un profilo può riprendere la configurazione dopo un riavvio | In un nuovo profilo di prova completa un passaggio, chiudi il launcher e riaprilo. La procedura guidata dovrebbe riprendere dall’ultimo passaggio salvato. Se la selezione di un file non riesce, verifica che quel passaggio rimanga aperto. | [Ripristino del profilo](Profiles.md#riprendi-la-configurazione-del-profilo) |
| Nomi dopo un cambio di lingua | In un profilo di prova assegna a una preimpostazione colore il nome `Display`. Cambia lingua. La voce del menu dovrebbe cambiare, mentre il nome della preimpostazione dovrebbe restare invariato. Controlla anche l’[elenco dei profili](Profiles.md#riprendi-la-configurazione-del-profilo) e la [Banca dati](Profiles.md#trovare-i-file-nella-banca-dati). | [Bug dell’interfaccia o del profilo](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) |
| Annullare una modifica a una preimpostazione | Salva una preimpostazione in un profilo di prova. Cambia la tinta, rinomina la preimpostazione e seleziona Annulla per annullare l’ultima modifica. Dovrebbe tornare il nome precedente con la nuova tinta. All’uscita scegli Annulla per scartare le modifiche. Riapri Schermo nello stesso profilo e verifica che sia tornata la tinta salvata in origine. | [Preimpostazioni colore](PLAYER.md#preimpostazioni-colore) · [Segnala un problema](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) |
| Cambio di lingua al ritorno alla schermata iniziale | Esci da Grafica e cambia subito lingua nel menu del profilo. Dopo il riavvio sia il menu sia lo stesso profilo dovrebbero usare quella lingua. | [Segnala un problema linguistico](#segnala-un-problema-linguistico) |
| Trovare una licenza in una finestra piccola | In Informazioni cerca prima `zlib`, poi `vgmstream`. Controlla che il titolo selezionato resti sotto la barra di ricerca. Cancella la ricerca e verifica che gli argomenti aperti in precedenza siano ancora aperti. | [Ricerca nella guida e scorciatoie](PLAYER.md#cercare-nella-guida-del-launcher) |
| Tornare al campo del ritardo audio | In un profilo di prova inserisci un nuovo valore del ritardo in Audio. Con il cursore ancora nel campo, prova a chiudere il launcher. Alla richiesta di salvataggio premi Esc. Dovresti poter modificare lo stesso valore senza fare di nuovo clic nel campo. Chiudi il launcher e scegli Annulla alla richiesta successiva. Riavvia e controlla che il ritardo e il volume siano quelli originali. | [Salva, annulla e ripristina](PLAYER.md#salva-annulla-e-ripristina) |
| Tornare indietro durante la configurazione | Quando crei un profilo, premi Esc appena si apre Configura gioco. Se torni a Interfaccia (HUD), seleziona di nuovo Avanti. In Configura gioco controlla che Indietro e Avanti siano visibili e che Indietro ti riporti all’HUD. | [Riprendi la configurazione](Profiles.md#riprendi-la-configurazione-del-profilo) |
| La lingua del gioco confermata resta associata al profilo | In Configura gioco seleziona la lingua evidenziata e applicala. Riavvia il launcher con una seconda edizione disponibile. L’[edizione salvata](Installation.md#5-verifica-e-gioca) dovrebbe restare selezionata. | [Segnalazione sulla configurazione](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| La preimpostazione dell’HUD viene mantenuta dopo il riavvio | In un profilo di prova salva un layout con un nome, aggiungilo ai preferiti e sposta il pannello mobile. Riapri il launcher e verifica tutte e tre le modifiche nello stesso profilo. | [Verifica un layout salvato](PLAYER.md#editor-dellhud-preferiti-e-preimpostazioni) |
| La verifica dei file e la preparazione degli shader sono separate | Con gioco e software di sistema pronti e shader ancora da preparare, controlla il messaggio in Configura gioco. Dovrebbe indicare la compilazione degli shader. Gioca si sblocca al termine della preparazione. | [Verifica se il gioco è pronto](Installation.md#5-verifica-e-gioca) |
| La navigazione nella Banca dati resta visibile in una finestra di altezza ridotta | In Configura gioco → Banca dati premi Tab fino a evidenziare il link all’ultima sezione. Restringi la finestra e passa da una cartella all’altra. Il link selezionato dovrebbe restare visibile e il titolo non dovrebbe mai coprire la riga attiva. | [Navigazione nella Banca dati](Profiles.md#trovare-i-file-nella-banca-dati) |
| Il controller apre la voce del menu selezionata | Nella schermata iniziale porta il focus su Impostazioni con il sottomenu chiuso e passa il puntatore sul profilo senza fare clic. Premi Giù per selezionare Trofei. Conferma con il controller, poi torna indietro. Trofei dovrebbe essere ancora selezionato. | [Menu principale e comandi](PLAYER.md) |
| La bacheca dei sostenitori si aggiorna dopo un’interruzione della connessione | Ripristina la connessione con la bacheca aperta. Se l’ultimo elenco valido era vuoto, i primi nomi disponibili dovrebbero comparire senza dover riaprire la bacheca. Durante un’interruzione può restare visibile l’elenco in cache. | [Risoluzione dei problemi della bacheca](../SUPPORT.md#bacheca-dei-sostenitori) |
| La pagina Audio mostra le modifiche ai dispositivi | Collega le cuffie mentre è aperta un’altra pagina. Torna in Audio e controlla l’elenco delle uscite. | [Segnala un problema audio](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| Un controller si ricollega durante un test | In Comandi seleziona Prova vibrazione una volta. Se la connessione cambia, verifica se il test è disponibile per il dispositivo attuale. Annota il risultato della prova separatamente dalle risposte fisiche osservate in gioco. | [Verifiche del controller](../SUPPORT.md#verifiche-del-controller) |
| I titoli delle finestre di selezione di sistema seguono la lingua del launcher | Cambia la lingua dell’interfaccia, apri la finestra per scegliere un gioco o un profilo e annulla. Verifica il titolo separatamente dai pulsanti standard di <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. | [Segnala un errore di traduzione](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) |

Una modifica visibile in una build di sviluppo potrebbe non essere presente nella tua. Se qualcosa che prima funzionava ora non funziona più, [segnala una regressione](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml). Se li conosci, includi entrambi gli identificativi.

## Proporre un miglioramento

1. Consulta l’[indice delle impostazioni](Settings.csv), il [piano di sviluppo](ROADMAP.md) e le [proposte precedenti](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aenhancement). L’impostazione potrebbe già esistere con un altro nome.
2. Se esiste una proposta corrispondente, aggiungi una reazione o descrivi un caso d’uso che la discussione non ha ancora affrontato. Iscriviti per ricevere gli aggiornamenti. Il numero di commenti misura la partecipazione alla discussione, non la priorità.
3. Altrimenti, [apri una sola richiesta di funzionalità](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml). Descrivi cosa vuoi fare, a che punto incontri difficoltà e come verificare una soluzione. Non servono dati medici o personali.

<details><summary>♿ Suggerisci un miglioramento dell'accessibilità</summary>

Descrivi cosa deve vedere, sentire o fare il giocatore per completare l’attività. Puoi omettere i dettagli personali o medici.

| Invece di… | Fornisci un esempio verificabile |
| --- | --- |
| “Ingrandite i testi.” | “Vorrei poter ingrandire i sottotitoli dei dialoghi senza ridimensionare la minimappa.” |
| “Migliorate le indicazioni sui pulsanti.” | “Mostrate il pulsante assegnato accanto all’indicatore di pressione prolungata, anche quando cambio controller.” |

Puoi fornire un esempio pubblico tratto da un altro progetto. Inserisci un link diretto alla sezione pertinente, spiega quale comportamento è utile e cosa dovrebbe restare invariato. Non servono schermate o risorse copiate.

Seleziona Accessibility nel campo Area. Il modulo registra la scelta nel testo della segnalazione. Chi gestisce il repository può anche aggiungere l’etichetta accessibility.

[Cerca richieste per area](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aenhancement+in%3Abody+%22Accessibility%22+sort%3Aupdated-desc) · [Sfoglia le segnalazioni per etichetta](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aaccessibility+sort%3Aupdated-desc) · [Proponi una modifica](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

</details>

Esempio di proposta · Visualizzare in anteprima le etichette più lunghe dell’HUD prima di salvare

- **Obiettivo** — creare un layout dell’HUD che funzioni con due lingue dell’interfaccia.
- **Ostacolo** — l’etichetta breve rientra nello spazio disponibile. Per controllare la versione più lunga bisogna cambiare lingua e riaprire lo stesso layout.
- **Verifica del risultato** — il giocatore può vedere l’etichetta più lunga in anteprima e annullare senza modificare il layout salvato o la lingua attiva.

Questo esempio illustra una richiesta. Non rappresenta un impegno nel piano di sviluppo.

## Segnala un problema linguistico

🌐 Controlla prima entrambe le selezioni. [Confronta la lingua del launcher con quella del gioco](Editions.md#quale-impostazione-della-lingua-devo-cambiare) · [Cerca segnalazioni precedenti sulla lingua](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Alanguage+sort%3Aupdated-desc)

Usa [Language or text issue](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) per testi errati, un passaggio imprevisto alla lingua di riserva o caratteri mancanti. Scrivi la segnalazione in inglese. Basta una breve descrizione dell’azione interessata. Non incollare dialoghi, caricare file di lingua o allegare profili.

- **Testo corretto ma tagliato** — usa il [modulo per la grafica](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml) indicando risoluzione, scala dell’interfaccia e schermata interessata.
- **Lingua assente dalla tua edizione del gioco** — consulta la [tabella delle lingue](Editions.md#cerca-una-lingua-del-gioco) prima di segnalare un difetto.
- **Richiesta di una nuova lingua** — usa [Feature request](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) e specifica se la richiesta riguarda il launcher, l’overlay o i contenuti del gioco.

[Segui le mie segnalazioni](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+author%3A%40me) · [Guida alla segnalazione di bug](Reports.md) · [Politica di sicurezza](../SECURITY.md)

---

<sub>[↑ Torna a 🛟 Risoluzione dei problemi](README.md#risoluzione-dei-problemi) · [Tutte le guide](README.md) · [Ricevere assistenza](../SUPPORT.md#soluzioni-per-sintomo)</sub>
