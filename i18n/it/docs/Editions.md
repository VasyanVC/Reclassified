# Guida alle edizioni

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Seleziona una lingua</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Editions.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Editions.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Editions.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Editions.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Editions.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Editions.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Editions.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Editions.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#primi-passi"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Tutte le guide</a> › <a href="README.md#primo-avvio">🎮 Primo avvio</a></sub></p>

**La versione 0.0.2 è in fase di sviluppo. L’ultima versione disponibile per Windows x64 è la 0.0.1.**<br>
🛠️ [Codice sorgente e compilazione](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Argomenti correlati nel launcher</strong></summary>

Apri le informazioni nel launcher e scegli una sezione oppure usa i link qui sotto per leggere gli stessi argomenti qui.

- 📦 **<a href="../../../docs/guide/it.md#03-configurazione-e-avvio">03 Configurazione e avvio</a>** — <a href="../../../docs/guide/it.md#la-tua-copia-del-gioco-e-il-software-di-sistema">La tua copia del gioco e il software di sistema</a> · <a href="../../../docs/guide/it.md#preparazione-del-gioco-e-verifica-delle-versioni">Preparazione del gioco e verifica delle versioni</a> · <a href="../../../docs/guide/it.md#lingua-del-launcher-lingua-del-gioco-e-regione">Lingua del launcher, lingua del gioco e regione</a>

</details>

Cerca l’ID del titolo sulla scheda di gioco o nei metadati dell’applicazione. Parti dalla tua copia del gioco originale 1.00 acquistata legalmente. Per la versione 1.02 aggiungi l’aggiornamento con lo stesso ID del titolo. L’[allenamento offline](Profiles.md#esercitazioni-offline-e-registri-locali) richiede questo aggiornamento. In entrambi i casi serve [il software di sistema ufficiale di <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita senza modifiche](Installation.md#4-configura-il-software-di-sistema). L’obiettivo è supportare la versione 3.74 e successive. Questa build accetta solo la 3.74.

> 💡 **Hai già installato la versione 1.02?** Se importi di nuovo `app0`, l’aggiornamento per lo stesso ID del titolo rimane installato. Per provare la versione 1.00 separatamente, estrai lo ZIP in una nuova cartella vuota e importa solo `app0` in quella cartella. Lascia intatta la libreria originale.

> 📂 Nella versione 0.0.2 scegli Cartella nella configurazione del gioco e seleziona la cartella che contiene una sola edizione. Il launcher legge i file `sce_sys/param.sfo` nelle sottocartelle per identificare il gioco, l’aggiornamento, la regione e le versioni. Per la versione 1.00 basta il gioco base.

[PCSB00232](#pcsb00232) · [PCSE00097](#pcse00097) · [PCSB00213](#pcsb00213) · [PCSG00135](#pcsg00135)

[Parti dalla lista di controllo per la tua versione esatta](Setup.md) · [Perché cambia il runtime](TECHNOLOGY.md#schema-di-avvio)

## Cerca una lingua del gioco

Scegli una lingua, controlla l’ID del titolo sulla tua copia e apri la lista di controllo per la tua versione. La patch deve corrispondere al gioco base anche quando due edizioni condividono una lingua.

| Lingue del gioco | ID del gioco | Configurazione per versione |
| --- | --- | --- |
| <kbd><picture><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Inglese</kbd> <kbd><picture><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Francese</kbd> <kbd><picture><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Tedesco</kbd> <kbd><picture><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Italiano</kbd> <kbd><picture><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Spagnolo</kbd> | [PCSB00213](#pcsb00213) | [1.00](Setup.md#pcsb00213-100) · [1.02](Setup.md#pcsb00213-102) |
| <kbd><picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Inglese</kbd> | [PCSE00097](#pcse00097) | [1.00](Setup.md#pcse00097-100) · [1.02](Setup.md#pcse00097-102) |
| <kbd><picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Giapponese</kbd> | [PCSG00135](#pcsg00135) | [1.00](Setup.md#pcsg00135-100) · [1.02](Setup.md#pcsg00135-102) |
| <kbd><picture><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Polacco</kbd> <kbd><picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russo</kbd> | [PCSB00232](#pcsb00232) | [1.00](Setup.md#pcsb00232-100) · [1.02](Setup.md#pcsb00232-102) |

### Quale impostazione della lingua devo cambiare?

| Cosa vuoi cambiare | Dove cercare | Cosa aspettarsi |
| --- | --- | --- |
| 🌐 Menu e messaggi del launcher | Selettore della lingua nel menu del profilo | L’indicazione per saltare i filmati e le notifiche dei trofei locali seguono questa impostazione. L’[anteprima della voce](PLAYER.md#audio-e-sincronizzazione) è in russo per l’interfaccia russa e in inglese negli altri casi. |
| 🎮 Menu del gioco, dialoghi o filmati | **Configura gioco** → edizione e lingua del gioco → Verifica e applica | Le lingue disponibili dipendono dai file della tua copia. Quando applichi una lingua al gioco, imposti anche quella del launcher e dell’overlay. Puoi cambiare la lingua dell’interfaccia in seguito. |

<details><summary>🌐 La mia copia include l'inglese. Quale aggiornamento mi serve?</summary>

Usa l’aggiornamento con lo stesso ID del titolo della tua copia. Sia [PCSE00097](#pcse00097) sia [PCSB00213](#pcsb00213) includono l’inglese, ma i rispettivi aggiornamenti non sono intercambiabili. [Esegui un backup del profilo](Profiles.md#sul-pc-di-origine) prima di cambiare edizione.

*Esempio* · In Configura gioco scegli una copia <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;statunitense, applica l’inglese e imposta il launcher in tedesco. I menu appaiono in tedesco. Sia l’anteprima della voce sia i dialoghi della missione sono in inglese. Se non senti i dialoghi, [verifica le impostazioni audio](../SUPPORT.md#audio-e-filmati).

</details>

**Lingue del launcher** · Inglese, russo, tedesco, francese, spagnolo, italiano, polacco e giapponese.

[Segnala un problema linguistico](Feedback.md#segnala-un-problema-linguistico) · [Richiedi un'altra lingua](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

## Cerca nei registri dei test

Apri [Compatibility.csv](Compatibility.csv). Cerca Inglese per trovare entrambe le edizioni che includono l’inglese, 1.02 per le edizioni aggiornate oppure operazione 1 per la missione documentata. Il gruppo di runtime identifica l’eseguibile usato dal pacchetto. Le edizioni indicate come Aggiornamento condiviso richiedono comunque la patch della propria regione. Il launcher determina la build necessaria in base all’ID e alla versione del gioco.

Seleziona una versione nella [lista di controllo dell’edizione](Setup.md#scegli-la-tua-copia) per accedere ai link delle segnalazioni per la tua copia. Per citare una riga della tabella, seleziona il numero su <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub e copia l’indirizzo. Includi anche l’ID del titolo e la versione perché le righe possono spostarsi.

## Come leggere i risultati

✅ **Lo sviluppatore conferma che è possibile completare la campagna in tutte e quattro le edizioni con le versioni 1.00 e 1.02.** Lo sviluppatore ha completato tutte le missioni e le ha rigiocate senza riscontrare problemi che impedissero di proseguire.

Queste verifiche riguardano la build per <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. L’ID del titolo identifica un’edizione del gioco, non la piattaforma su cui puoi eseguirla. [Controlla lo stato delle piattaforme](Installation.md#piattaforme).

[Confronta tutte le edizioni e le versioni](Setup.md#scegli-la-tua-copia) · [Cerca segnalazioni per fase del test](Community.md#quale-fase-del-test-devo-scegliere)

| Cosa risulta dai dati | Cosa ha verificato chi ha eseguito il test |
| --- | --- |
| 📦 **Pacchetto verificato** | Il pacchetto includeva l’eseguibile previsto per questo ID del titolo e questa versione. |
| 🚀 **Avvio e ritorno verificati** | Il launcher ha avviato il runtime previsto, registrato una sessione e riaperto lo stesso profilo di prova. |
| 🎮 **Raggiunta l’operazione 1** | Un test separato ha raggiunto la fase giocabile della prima operazione nell’edizione indicata. |

### Verifiche di avvio

<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Windows x64** · 29 dicembre 2026. In 30 sessioni il gioco si è avviato ed è tornato allo stesso profilo del giocatore.

- **18** con una lingua selezionata, coprendo tutte le lingue elencate sia nella versione 1.00 sia nella 1.02
- **8** con la selezione iniziale, una volta per edizione e versione
- **4** in allenamento offline con la versione 1.02, una per edizione

| ID del gioco | Lingue del gioco selezionate nelle versioni 1.00 e 1.02 | Selezione iniziale | Allenamento nella versione 1.02 | Avvii |
| --- | --- | --- | --- | ---: |
| PCSB00232 | <kbd><picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russo</kbd> <kbd><picture><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Polacco</kbd> | Entrambe le versioni | <kbd><picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russo</kbd> | 7 |
| PCSE00097 | <kbd><picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Inglese (US)</kbd> | Entrambe le versioni | <kbd><picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Inglese (US)</kbd> | 5 |
| PCSB00213 | <kbd><picture><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Inglese (UK)</kbd> <kbd><picture><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Tedesco</kbd> <kbd><picture><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Francese</kbd> <kbd><picture><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Italiano</kbd> <kbd><picture><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Spagnolo</kbd> | Entrambe le versioni | <kbd><picture><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Inglese (UK)</kbd> | 13 |
| PCSG00135 | <kbd><picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Giapponese</kbd> | Entrambe le versioni | <kbd><picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Giapponese</kbd> | 5 |

<details>
<summary>🔍 Come abbiamo verificato ogni avvio</summary>

<sub>Risultati di una build precedente. I test di avvio di questa build sono registrati separatamente.</sub>

Ogni test ha usato un giocatore temporaneo, una copia già preparata dell’edizione scelta e il software di sistema ufficiale di <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita 3.74. Il launcher ha rilevato l’ID del titolo, caricato il relativo catalogo dei trofei, preparato gli shader e si è ricaricato prima di Gioca. Le verifiche hanno confermato che il runtime previsto ha montato l’edizione corretta, raggiunto il fotogramma 489 e registrato una nuova sessione. Il launcher è tornato allo stesso profilo senza richiedere una nuova preparazione degli shader.

Ogni prova ha usato una cartella di lavoro separata, tastiera e mouse, audio disattivato e finestra di gioco nascosta. Abbiamo verificato la lingua selezionata nel launcher e l’avvio del gioco. Queste prove non confermano la lingua effettiva dei dialoghi, la precisione dei sottotitoli, la qualità visiva, i progressi nelle missioni o il completamento della campagna. Le otto combinazioni hanno usato file già preparati, quindi i risultati non coprono tutti i formati di importazione.

</details>

[Come segnalare un risultato in gioco](Community.md#quale-fase-del-test-devo-scegliere)

[Prova un’altra build di questa edizione](Comparison.md) · [Consulta la cronologia dei test](../CHANGELOG.md)

## PCSB00232

<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russia e <picture><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Polonia · Russo, polacco

| Versione del gioco | File di gioco necessari | Copertura dei test |
| --- | --- | --- |
| 1.00 | Gioco base PCSB00232 | Pacchetto verificato. Avvio e ritorno verificati |
| 1.02 | Gioco base PCSB00232 e patch PCSB00232 | Pacchetto verificato. Avvio e ritorno verificati. Raggiunta l’operazione 1 |

Usa questa edizione per il russo o il polacco. Il [test dell’operazione 1](../CHANGELOG.md#risultati-dei-test) riguarda la versione 1.02.

[Prepara questa copia](Installation.md) · [Spazio di archiviazione](Performance.md#archiviazione-locale) · [Invia il risultato di un test](Community.md#modello-di-segnalazione)

## PCSE00097

<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Stati Uniti · Inglese

| Versione del gioco | File di gioco necessari | Copertura dei test |
| --- | --- | --- |
| 1.00 | Gioco base PCSE00097 | Pacchetto verificato. Avvio e ritorno verificati |
| 1.02 | Gioco base PCSE00097 e patch PCSE00097 | Pacchetto verificato. Avvio e ritorno verificati |

L’aggiornamento <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;statunitense ha un runtime dedicato. La patch europea non può sostituirlo.

[Prepara questa copia](Installation.md) · [Spazio di archiviazione](Performance.md#archiviazione-locale) · [Invia il risultato di un test](Community.md#modello-di-segnalazione)

## PCSB00213

<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europa · Inglese, tedesco, francese, italiano, spagnolo

| Versione del gioco | File di gioco necessari | Copertura dei test |
| --- | --- | --- |
| 1.00 | Gioco base PCSB00213 | Pacchetto verificato. Avvio e ritorno verificati |
| 1.02 | Gioco base PCSB00213 e patch PCSB00213 | Pacchetto verificato. Avvio e ritorno verificati |

L’altra edizione europea, [PCSB00232](#pcsb00232), usa file di lingua diversi. Mantieni separate le due installazioni.

[Prepara questa copia](Installation.md) · [Spazio di archiviazione](Performance.md#archiviazione-locale) · [Invia il risultato di un test](Community.md#modello-di-segnalazione)

## PCSG00135

<picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Giappone · Giapponese

| Versione del gioco | File di gioco necessari | Copertura dei test |
| --- | --- | --- |
| 1.00 | Gioco base PCSG00135 | Pacchetto verificato. Avvio e ritorno verificati |
| 1.02 | Gioco base PCSG00135 e patch PCSG00135 | Pacchetto verificato. Avvio e ritorno verificati |

Puoi usare il launcher in inglese e mantenere il gioco in giapponese. La lingua dell’interfaccia non sostituisce i dialoghi o i filmati.

[Prepara questa copia](Installation.md) · [Spazio di archiviazione](Performance.md#archiviazione-locale) · [Invia il risultato di un test](Community.md#modello-di-segnalazione)

## Passare da un’edizione all’altra

> [!TIP]
> [Esegui un backup del profilo attivo](Profiles.md#sul-pc-di-origine) prima di cambiare edizione. Una lingua in comune non rende intercambiabili gli aggiornamenti.

Esegui un backup del profilo attivo prima di cambiare edizione. Seleziona il nuovo ID del titolo, verifica i file e poi controlla che gli shader siano pronti. Usa profili separati per mantenere indipendenti i salvataggi. Non condividere i pacchetti di origine né i backup dei profili.

[Primi passi](../README.md#primi-passi) · [Perché ci sono sei eseguibili](#come-leggere-la-tabella)

## Come leggere la tabella

Il launcher rileva la regione e la versione della tua copia e seleziona automaticamente l’eseguibile di <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> già compilato per quell’edizione. Non occorre compilare il codice del gioco sul PC.

**Perché sei eseguibili coprono otto combinazioni.** Ogni edizione 1.00 ha una build dedicata. Per la 1.02 l’edizione <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;statunitense usa un eseguibile e le altre tre ne condividono un secondo con file specifici per regione. Entrambe le versioni hanno superato le verifiche del pacchetto per tutti e quattro gli ID del titolo. Usa l’aggiornamento corrispondente all’esatto ID del tuo titolo. Dopo aver cambiato la scheda grafica o aggiornato il driver, verifica che gli shader siano pronti.

[Consulta un esempio di selezione del runtime](TECHNOLOGY.md#cosa-viene-compilato-sul-mio-pc) · [Torna alla compatibilità](../README.md#compatibilità)

---

<sub>[↑ Torna al primo avvio](README.md#primo-avvio) · [Tutte le guide](README.md) · [Ricevere assistenza](../SUPPORT.md#soluzioni-per-sintomo)</sub>
