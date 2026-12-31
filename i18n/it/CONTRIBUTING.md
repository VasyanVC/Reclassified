# Contribuire a Reclassified

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Seleziona una lingua</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../ru/CONTRIBUTING.md"><img src="../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../CONTRIBUTING.md"><img src="../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../de/CONTRIBUTING.md"><img src="../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../fr/CONTRIBUTING.md"><img src="../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../es/CONTRIBUTING.md"><img src="../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="CONTRIBUTING.md"><img src="../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../pl/CONTRIBUTING.md"><img src="../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../ja/CONTRIBUTING.md"><img src="../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="README.md#primi-passi"><picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="docs/README.md">🧭&nbsp;Tutte le guide</a> › <a href="docs/README.md#documentazione-di-riferimento-del-progetto">🛠️ Come contribuire</a></sub></p>

**La versione 0.0.2 è in fase di sviluppo. L’ultima versione disponibile per Windows x64 è la 0.0.1.**<br>
🛠️ [Codice sorgente e compilazione](../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

## 0.0.2 · RecompLauncher · File e istruzioni di compilazione

I test locali con i parametri dell’SDK hanno riguardato la scelta di tutte e quattro le regioni, i dati non validi, la separazione dei profili e l’avvio di PCSB00232 con l’aggiornamento 1.02. L’installazione dal catalogo non è stata verificata.

Descrivi la modifica, la versione interessata, i passaggi per riprodurre il problema e i risultati dei test. Escludi dalla patch file generati, profili, credenziali e dati di gioco.

La cartella src contiene i sorgenti del launcher, del ricompilatore e dell’ambiente di esecuzione. Per una compilazione completa servono altre dipendenze e file locali. Il repository non include il gioco, il firmware né le chiavi.

Per compilare la versione preliminare 0.0.2 serve anche lo ZIP originale per Windows della versione 0.0.1, che fornisce risorse ed eseguibili precompilati.

In [RecompLauncher](https://recomplauncher.com/sdk) apri **Easy Setup** per Reclassified 0.0.2 e scegli la cartella del gioco base. Puoi anche indicare una cartella separata per l’aggiornamento 1.02 della stessa regione e il software di sistema ufficiale 3.74 per PS Vita, come file PUP originale o cartella di sistema verificata.

Attendi la conferma dell’importazione. RecompLauncher importa i file selezionati una sola volta durante la preparazione. Seleziona **Play** per aprire Reclassified. Se hai saltato il software di sistema, aggiungilo in Reclassified. Prepara gli shader e avvia il gioco.

Puoi aprire Reclassified.exe direttamente senza installare RecompLauncher. Se avvii il programma direttamente o scegli **Skip Easy Setup**, importa i file manualmente nella configurazione del gioco. Non devi selezionare la cartella di installazione di RecompLauncher in Reclassified.

Dopo la conferma dell’importazione, il gioco è salvato nella libreria. La copia originale non serve più per giocare. Puoi eliminare i file di origine o l’immagine del gioco che si trovano fuori dalla cartella di installazione. Conserva un backup per la reinstallazione.

Conserva l’intera installazione di Reclassified, inclusi i dati. L’avvio diretto usa `Data`, mentre l’avvio tramite [RecompLauncher](https://recomplauncher.com/sdk) usa `recompdata`. I profili non vengono trasferiti automaticamente tra le due cartelle.

**Solo per gli sviluppatori che provano una build locale.** In RecompLauncher attiva Developer tools in Settings → Developers. Con Add a build scegli la cartella di compilazione che contiene Reclassified.exe e recomplauncher.json.

L’inserimento nel catalogo di [RecompLauncher](https://recomplauncher.com/sdk) è ancora da confermare.

Il codice originale di Reclassified e gli strumenti di automazione della documentazione sono distribuiti con licenza [GPL-3.0-only](../../LICENSE). I componenti di terze parti mantengono le proprie licenze. Non vengono concessi diritti su gioco, firmware, immagini o marchi.

📄 [recomplauncher.json](../../src/recomplauncher.json) · [src/NOTICE.txt](../../src/NOTICE.txt)

<details>
<summary><picture><img src="../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Argomenti correlati nel launcher</strong></summary>

Apri le informazioni nel launcher e scegli una sezione oppure usa i link qui sotto per leggere gli stessi argomenti qui.

- 🚀 **<a href="../../docs/guide/it.md#01-panoramica-e-primi-passi">01 Panoramica e primi passi</a>** — <a href="../../docs/guide/it.md#individuare-e-segnalare-errori">Individuare e segnalare errori</a>
- ⚖️ **<a href="../../docs/guide/it.md#09-diritti-e-condizioni">09 Diritti e condizioni</a>** — <a href="../../docs/guide/it.md#come-contribuire">Come contribuire</a> · <a href="../../docs/guide/it.md#segnalazioni-video-ed-estensioni">Segnalazioni, video ed estensioni</a>

</details>

[Panoramica](README.md) · [Cronologia dei test](CHANGELOG.md)

## Come contribuire

📝 [Feedback sulla documentazione](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml) · 🔒 [Politica di sicurezza](SECURITY.md) · 🗺️ [Piano di sviluppo](docs/ROADMAP.md)

Usa Issues → New issue per segnalare una spiegazione mancante, un errore nella tabella di compatibilità o un link non funzionante. Scrivi in inglese. Prima cerca tra le segnalazioni esistenti.

> [!CAUTION]
> 🔒 Per segnalare una vulnerabilità, chiedi prima allo sviluppatore un canale privato. Non pubblicare dettagli sensibili nelle segnalazioni o nelle discussioni. [Sicurezza dei pagamenti](SECURITY.md#sicurezza-dei-pagamenti)

Inserisci il link alla sezione interessata, spiega il problema e proponi una correzione. Per le domande sulla compatibilità indica solo l’ID del titolo e la versione. Non caricare file di gioco, chiavi, firmware, profili, schermate con dati personali o registri da cui non hai rimosso i dati sensibili.

Nelle pull request relative alla documentazione usa link relativi, mantieni aggiornati sia il riepilogo sia il piano di sviluppo e controlla il README su telefono e computer. Tieni distinti i risultati osservati dal supporto previsto.

## Confermare un bug senza scrivere codice

**Versione portatile 0.0.1 · 31 dicembre 2026** · Confronta il primo avvio in una nuova cartella con il secondo avvio con lo stesso profilo. Dopo il trasferimento verifica che la lingua, l’avatar e i progressi siano rimasti invariati.

📦 [Installazione](docs/Installation.md) · 🛟 [Aiuto per l’avvio](SUPPORT.md)

Parti dai [bug aperti](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug). Se hai accesso autorizzato a una build, verifica nella segnalazione originale quali edizione, versione e scena usare. Salta i passaggi che rischiano di causare la perdita di dati. Rispondi nella discussione originale indicando uno dei seguenti esiti.

| Risultato | Cosa aggiungere |
| --- | --- |
| Osservato | Build, ID del titolo, versione del gioco, numero di tentativi e prima differenza visibile |
| Non osservato | Gli stessi dati ed eventuali differenze nelle impostazioni o nell’hardware |
| Test impossibile | Indica cosa ti ha impedito di eseguire il test solo se aiuta a chiarire la segnalazione |

Un solo tentativo in cui il problema non si ripresenta non basta a confermarne la risoluzione. Se modifichi la documentazione o prepari una futura patch, cita il numero della segnalazione nella pull request. [Guida alle segnalazioni](docs/Reports.md).

## Classificare segnalazioni e suggerimenti

Usa bug per i comportamenti imprevisti, enhancement per le nuove funzioni e documentation per le guide. Esamina [tutte le segnalazioni](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue) prima di unire i duplicati. Una proposta molto commentata non entra automaticamente nel piano di sviluppo. Quando una correzione viene integrata, annota nella [cronologia dei test](CHANGELOG.md) la build interessata e le condizioni di prova.

Quando genera le note di rilascio, <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub raggruppa le pull request integrate in base alle loro etichette. Applica l’etichetta pertinente sia alla pull request sia alla segnalazione. Se la modifica riguarda più categorie, scegli quella che descrive l’effetto principale per l’utente. Tieni separati i risultati dei test privati da quanto dichiari per le versioni pubbliche.

## Preparare i filtri per le segnalazioni

<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub applica solo le etichette già esistenti. Sul ramo predefinito, chi gestisce il repository può aprire Actions → Prepare issue labels → Run workflow e lasciare selezionato Preview. Il riepilogo elenca le etichette presenti e quelle mancanti. Preview ha accesso in sola lettura.

Per aggiungere le etichette mancanti, seleziona Create missing in una nuova esecuzione manuale. Questa modalità richiede permessi di scrittura sulle segnalazioni. Non rinomina, ricolora o elimina le etichette esistenti e non modifica le segnalazioni precedenti. Se l’esecuzione si interrompe, ripeti l’anteprima prima di riprovare. L’invio di una segnalazione da parte di un giocatore non avvia alcun flusso di lavoro.

Se Actions non è disponibile, crea a mano le etichette mancanti usando i nomi dell’[elenco delle etichette](../../.github/labels.py). Anche senza queste etichette, i giocatori possono cercare le [segnalazioni per titolo o sintomo](docs/Reports.md#cerca-una-segnalazione-esistente).

## Verificare una modifica alla documentazione

| Revisione su <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub | Cosa verificare |
| --- | --- |
| 📝 **Files changed** | Verifica il testo e l’ambito della modifica. Per una lista di controllo generata automaticamente, esamina sia il [generatore](../../.github/setup_cards.py) sia il risultato. |
| 👁️ **Anteprima del Markdown** | Apri il file sul ramo proposto. Espandi ogni sezione modificata e verifica che le tabelle, gli elenchi e i blocchi di codice terminino nel punto previsto. |
| 🔗 **Navigazione tra le pagine** | Parti da [Tutte le guide](docs/README.md), segui il link modificato e torna indietro tramite il link in alto. Per i moduli di segnalazione, verifica la guida collegata e i nomi esatti delle opzioni. |
| 🌐 **Traduzioni del launcher** | Individua l’[argomento di Informazioni](docs/Information.md#sezioni) in base alla sezione e allo scopo. Verifica che prerequisiti, avvertenze, numeri di versione e passaggi coincidano nelle otto lingue. Aggiorna tutte e otto le guide usando le diciture dei menu nella rispettiva lingua. |

Se la correzione dipende da come viene visualizzata la pagina, indica la pagina, la sezione e la larghezza dello schermo usata per la verifica. Evita di includere schermate con contenuti privati.

Apri la scheda Checks della pull request e controlla Documentation checks. Questa procedura verifica i percorsi relativi, i titoli, le destinazioni dei link agli avvisi sui componenti, i requisiti dichiarati per il firmware, i link ai moduli di segnalazione e tutti i 24 kit di configurazione offline con i relativi manifesti <picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. Chi gestisce il repository può avviarla anche da Actions sul ramo predefinito. Il superamento dei controlli non conferma il funzionamento del gioco, la validità dei siti esterni o le condizioni delle licenze.

## Aggiornare le tabelle consultabili

In [Compatibility.csv](docs/Compatibility.csv) mantieni le edizioni nell’ordine del README, con la versione base per prima. Aggiorna la [guida alle edizioni](docs/Editions.md) ogni volta che cambiano i riscontri. Tieni separate le colonne Pacchetto, Test del launcher e Riscontri in gioco. Registra un avvio solo dopo aver verificato l’eseguibile selezionato, la sessione di gioco e il ritorno allo stesso profilo. Registra una missione solo dopo aver osservato il gioco in azione. Il flusso di lavoro della documentazione confronta le otto righe con le guide e controlla i sei gruppi di runtime.

In [Settings.csv](docs/Settings.csv) dedica una riga a ogni attività. Includi i termini che un giocatore potrebbe cercare, il menu e un’azione concreta. Racchiudi tra virgolette i campi che contengono virgole. Il flusso di lavoro rifiuta chiavi duplicate, righe incomplete e prefissi delle formule dei fogli di calcolo. Prima di cambiare la descrizione di un’impostazione, verificala nel launcher.

## Mantenere sincronizzate le istruzioni di configurazione

Le [otto liste di controllo](docs/Setup.md) derivano dalla tabella di compatibilità e dal [generatore di liste di controllo](../../.github/setup_cards.py). Dopo aver verificato una modifica ai dati di origine, esegui il comando seguente dalla cartella principale del repository e includi la guida aggiornata nella stessa pull request.

```sh
python3 -I .github/setup_cards.py --write
python3 -I .github/setup_cards.py --check
```

Il controllo della documentazione rifiuta una guida non aggiornata. Il [flusso di lavoro manuale](../../.github/workflows/setup.yml) richiede l’ID del titolo, la versione e il formato di importazione. Per gli archivi puoi indicare la dimensione dei dati decompressi in byte per aggiungere una [stima dello spazio temporaneo](docs/Installation.md#verifica-dello-spazio-necessario-per-larchivio) al riepilogo e alla lista di controllo. Mantieni il limite di 8 GiB e la riserva di 256 MiB in linea con lo strumento di importazione. L’artefatto contiene esattamente quattro file e ne richiede la conservazione per sette giorni. I valori <picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 si riferiscono ai file originali nello ZIP. Nessuna delle due procedure richiede il gioco, il firmware o un profilo utente.

## Moduli per le discussioni

La [guida della comunità](docs/Community.md) rimanda a tre categorie di <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Discussions. Per attivare i moduli, abilita Discussions e imposta Q&A come categoria di domande e risposte e Ideas e Show and tell come discussioni aperte. Gli identificativi delle categorie negli URL devono corrispondere ai nomi dei file dei modelli sul ramo predefinito. I modelli non creano le categorie.

Se il nome del repository o gli identificativi delle categorie negli URL cambiano, aggiorna insieme i link e la schermata di scelta del tipo di segnalazione. Il controllo della documentazione verifica le destinazioni locali. Dopo la pubblicazione verifica i moduli direttamente su <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub.

## Comunità

[Formati delle segnalazioni](docs/Community.md) · [Metodologia dei benchmark](docs/Performance.md)

Cerca prima segnalazioni simili in <a href="https://github.com/VasyanVC/Reclassified/issues"><picture><img src="../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Issues</a>. Indica le versioni del launcher e del gioco, l’ID del titolo, i passaggi per riprodurre il problema, il risultato previsto e quello effettivo. Non allegare salvataggi, dati personali, chiavi o file del gioco.

### Sostegno su Boosty

Il sostegno è facoltativo. Gli [abbonamenti](https://boosty.to/vasyanvc) e le [donazioni singole](https://boosty.to/vasyanvc/donate) non influiscono sull’accesso a funzionalità, aggiornamenti o build. L’elenco è pubblico. Scegli un nickname che vuoi condividere. Non pubblicare ricevute o dati di pagamento. Consulta i prezzi aggiornati su <picture><img src="../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty.

🔐 **Chi aggiorna l’elenco** · Chiunque può consultare e scaricare l’elenco. Solo il titolare dell’account dello sviluppatore può modificare l’originale. [<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Elenco ufficiale · GitHub Gist](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae)

[Bacheca dei sostenitori](docs/Projects.md#bacheca-dei-sostenitori) · [<picture><img src="../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Abbonamento mensile ↗](https://boosty.to/vasyanvc) · [₽ Donazione una tantum ↗](https://boosty.to/vasyanvc/donate) · [Sicurezza dei pagamenti](SECURITY.md#sicurezza-dei-pagamenti)

## Fonti e assistenza dell’IA

Indica l’autore di ogni materiale riutilizzato e inserisci i link alla fonte e alle condizioni d’uso. Se hai usato l’IA, indica lo strumento, i file interessati e le verifiche che hai svolto personalmente. Specifica anche i passaggi non verificati. Ometti prompt privati, credenziali e dati di gioco. Consulta le [linee guida per i contributi](docs/AI.md#come-contribuire-con-lia).
