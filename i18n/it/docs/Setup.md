# Primo avvio per edizione

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Setup.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Setup.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Setup.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Setup.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Setup.md) **[<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](Setup.md)** [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Setup.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Setup.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#primi-passi) › [Tutte le guide](README.md) › [🎮 Primo avvio](README.md#primo-avvio)</sub>

**Versione interna <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.** Nessun gioco pubblico eseguibile è disponibile. Utilizza il tuo gioco legalmente acquistato e un <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony PUP non modificato. Obiettivo 3.74 o successivo. Questa versione accetta solo 3.74. Tenere tutti i file sul vostro PC.

[📦 Metodi di importazione](#metodi-di-importazione) · [📋 Elenco di controllo offline](#crea-ununica-lista-di-controllo) · [🛟 Guida alla configurazione](../SUPPORT.md#segnalazioni-sulla-configurazione)

## Scegli la tua copia

Il gioco normale funziona su 1.00. La pratica offline richiede l'aggiornamento 1.02 corrispondente. Abbina il tuo ID del titolo e seleziona la cella sotto la tua versione di gioco per aprire la sua lista di controllo. Selezionare la ID per le [lingue di gioco](Editions.md#cerca-una-lingua-del-gioco) e i requisiti di file.

| ID del gioco | Edizione | Base 1.00 | Aggiornato 1.02 |
| --- | --- | --- | --- |
| [PCSB00232](Editions.md#pcsb00232) | <picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russia e Polonia | [🚀 Lancio](#pcsb00232-100) | [🎮 Missione](#pcsb00232-102) |
| [PCSE00097](Editions.md#pcse00097) | <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Stati Uniti | [🚀 Lancio](#pcse00097-100) | [🚀 Lancio](#pcse00097-102) |
| [PCSB00213](Editions.md#pcsb00213) | <picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europa | [🚀 Lancio](#pcsb00213-100) | [🚀 Lancio](#pcsb00213-102) |
| [PCSG00135](Editions.md#pcsg00135) | <picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Giappone | [🚀 Lancio](#pcsg00135-100) | [🚀 Lancio](#pcsg00135-102) |

🚀 **Lancio** · Il gioco è iniziato e tornato al launcher. La copertura della missione è sconosciuta.<br>
🎮 **Missione** · Un tester ha raggiunto il gameplay. I playthrough completi rimangono non verificati.

<sub>[Visualizza i record di test](Compatibility.csv) · [Leggi le prove](Editions.md#come-leggere-i-risultati) · [Condividi il risultato](Community.md#condividere-un-risultato-di-compatibilità)</sub>

## Metodi di importazione

- **Cartella** — Scegli la cartella di gioco che contiene direttamente `sce_sys`. Conserva la sua struttura. Tenere la patch in una directory separata.
- **PKG** — Selezionare il pacchetto per importare un file PKG supportato. È possibile selezionare la base e l'aggiornamento corrispondente in entrambi gli ordini. Il launcher installa la base prima dell'aggiornamento. Non c'è bisogno di avvolgere lo PKG in uno ZIP.
- **Archivio** — Per ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z o <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR, questa versione utilizza <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip a `C:/Program Files/7-Zip/7z.exe`. Ogni archivio deve contenere una singola edizione, con non più di 50.000 voci e una dimensione totale non compressa fino a 8 GiB. Prenotare la dimensione non imballata più 256 MiB sull'unità temporanea oltre allo spazio della libreria. Estrarre gli archivi nidificati separatamente prima di importare. Tempo di estrazione fuori dopo cinque minuti.

Un backup Content Manager è per il recupero. Una patch standalone non può sostituire il gioco di base. · [Rivedere i layout supportati](Installation.md#2-crea-una-copia-privata)

## Crea un’unica lista di controllo

Con l'accesso di scrittura, aprire [Preparare una lista di controllo di configurazione](https://github.com/VasyanVC/Reclassified/actions/workflows/setup.yml) e selezionare Esegui flusso di lavoro sul ramo di default. Scegli il ID del titolo, la versione e il formato di importazione. Le liste di controllo qui sotto funzionano anche senza l'accesso Azioni.

**Archivio solo** · Opzionalmente inserire la [dimensione non compressa in byte](Installation.md#verifica-dello-spazio-necessario-per-larchivio). Inserire un intero positivo con fino a 19 cifre, senza zeri iniziali e senza separatori. Ad esempio, inserire `3221225472` per 3 GiB. Se la dimensione supera 8 GiB, la lista di controllo sommaria e offline mostra un avviso invece di una stima spaziale. Lascia il campo vuoto per Cartella e PKG. Il valore è visibile nella corsa. Non inserire mai i percorsi o caricare i file.

**Segnalare un risultato?** Per prima cosa. I link qui sotto suggeriscono un titolo con la tua edizione e versione. Confermare sia nella forma che aggiungere il sintomo o la scena del test. Tenere i file e i registri privati. [Come segnalare](Reports.md).

<details><summary>Scaricare e verificare i file offline</summary>

Quando un'esecuzione riesce, i lettori firmati con accesso al repository possono aprire Azioni → Preparare una lista di controllo di configurazione, scegliere l'esecuzione per il loro ID del titolo, versione e formato, e scaricare il ZIP sotto Artifacts prima che scada. Il nome dell'artefatto include tutte e tre le scelte. Nessuna versione giocabile è inclusa.

Estrarre la ZIP. Aprire Checklist.md in un editor di testo, cercare Settings.csv per un'impostazione e mantenere Bug-report.txt per le proprie note. Controllare i file prima di modificarli. In <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell, dalla directory estratta, eseguire il seguente comando.

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath .\Checklist.md, .\Bug-report.txt, .\Settings.csv
```

Confronta ogni valore con lo stesso nome del file nel riepilogo dell'esecuzione. Il caso delle lettere non importa. La SHA256SUMS.txt locale è una copia di convenienza. Una corrispondenza controlla solo l'integrità dei file. Se i valori differiscono prima di modificare, confermare l'esecuzione e scaricare di nuovo. Non caricare mai file di gioco, firmware, registri o archivi di profilo a questo flusso di lavoro.

</details>

## PCSB00232 1.00

<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russia e Polonia · Russo, polacco

**File di gioco necessari** · Gioco base PCSB00232

Il **gioco normale** funziona su 1.00. La pratica offline richiede l'aggiornamento 1.02 corrispondente.

**Prove** · Pacchetto verificato. Avviare e restituire verificato. Gioco per questa combinazione rimane non confermato.

1. Nel launcher <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows interno, creare o selezionare un profilo locale e aprire la configurazione del gioco.
2. Importa il tuo gioco di base PCSB00232 1.00 legalmente acquistato. [Scegli un metodo di importazione](#metodi-di-importazione).
3. Per eseguire la versione 1.00, lasciare l'aggiornamento non selezionato.
4. Utilizzare Download o selezionare un <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP ufficiale non modificato da <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Se si include un PUP, il launcher lo installa prima. Il progetto si rivolge a 3.74 o più tardi, ma questa versione accetta solo 3.74.
5. Verificare il rilevato PCSB00232 1.00. Scegli una lingua di gioco e seleziona Controlla e applica. Durante la configurazione iniziale, Next applica anche le modifiche. Se nulla è cambiato, selezionare Check. Preparare gli shader se richiesto e rivedere eventuali passaggi sotto Play.

Cercare segnalazioni · [Questa versione](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00232%22+%221.00%22) · [Tutte le versioni](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00232%22+sort%3Aupdated-desc) · [Segnalare un errore](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSB00232+1.00+%E2%80%94+) · [Condividi un risultato di test](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSB00232+1.00+%E2%80%94+)

[Dettagli sulle edizioni](Editions.md#pcsb00232) · [Verificare la PUP](Installation.md#4-configura-il-software-di-sistema) · [Cambia la versione](#scegli-la-tua-copia) · [Segnala un problema di configurazione iniziale](../SUPPORT.md#segnalazioni-sulla-configurazione)

<details><summary>Copia un bug report per questa versione</summary>

```text
[Bug] PCSB00232 1.00 — descrivi brevemente il problema

Build o data approssimativa:
Scena o menu e ultima azione:
Risultato previsto:
Risultato effettivo:
Frequenza o numero di tentativi:
Versione di Windows, dispositivo e driver (se pertinenti):
Build precedente in cui funzionava, se nota:

Basta che si verifichi una volta. Non ripetere mai un passaggio che metta a rischio i salvataggi.
Ometti i nomi degli account, i percorsi privati, i profili, i registri, i file di gioco e il firmware.
Rileggi gli appunti prima di copiarli nel modulo di segnalazione.
```

</details>

## PCSB00232 1.02

<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russia e Polonia · Russo, polacco

**File di gioco necessari** · Gioco base PCSB00232 e patch PCSB00232

La pratica offline richiede questo aggiornamento 1.02 corrispondente.

**Prove** · Pacchetto verificato. Avvio e ritorno verificato. Il test raggiunto Operazione 1. Non ha verificato la campagna completa.

1. Nel launcher <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows interno, creare o selezionare un profilo locale e aprire la configurazione del gioco.
2. Importa il tuo gioco di base PCSB00232 1.00 legalmente acquistato. [Scegli un metodo di importazione](#metodi-di-importazione).
3. Aggiungi l'aggiornamento PCSB00232 1.02. Anche se due edizioni condividono un eseguibile, usa l'aggiornamento che corrisponde al tuo ID del titolo.
4. Utilizzare Download o selezionare un <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP ufficiale non modificato da <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Se si include un PUP, il launcher lo installa prima. Il progetto si rivolge a 3.74 o più tardi, ma questa versione accetta solo 3.74.
5. Verificare il rilevato PCSB00232 1.02. Scegli una lingua di gioco e seleziona Controlla e applica. Durante la configurazione iniziale, Next applica anche le modifiche. Se nulla è cambiato, selezionare Check. Preparare gli shader se richiesto e rivedere eventuali passaggi sotto Play.

Cercare segnalazioni · [Questa versione](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00232%22+%221.02%22) · [Tutte le versioni](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00232%22+sort%3Aupdated-desc) · [Segnalare un errore](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSB00232+1.02+%E2%80%94+) · [Condividi un risultato di test](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSB00232+1.02+%E2%80%94+)

[Dettagli sulle edizioni](Editions.md#pcsb00232) · [Verificare la PUP](Installation.md#4-configura-il-software-di-sistema) · [Cambia la versione](#scegli-la-tua-copia) · [Segnala un problema di configurazione iniziale](../SUPPORT.md#segnalazioni-sulla-configurazione)

<details><summary>Copia un bug report per questa versione</summary>

```text
[Bug] PCSB00232 1.02 — descrivi brevemente il problema

Build o data approssimativa:
Scena o menu e ultima azione:
Risultato previsto:
Risultato effettivo:
Frequenza o numero di tentativi:
Versione di Windows, dispositivo e driver (se pertinenti):
Build precedente in cui funzionava, se nota:

Basta che si verifichi una volta. Non ripetere mai un passaggio che metta a rischio i salvataggi.
Ometti i nomi degli account, i percorsi privati, i profili, i registri, i file di gioco e il firmware.
Rileggi gli appunti prima di copiarli nel modulo di segnalazione.
```

</details>

## PCSE00097 1.00

<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Stati Uniti · Inglese

**File di gioco necessari** · Gioco base PCSE00097

Il **gioco normale** funziona su 1.00. La pratica offline richiede l'aggiornamento 1.02 corrispondente.

**Prove** · Pacchetto verificato. Avviare e restituire verificato. Gioco per questa combinazione rimane non confermato.

1. Nel launcher <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows interno, creare o selezionare un profilo locale e aprire la configurazione del gioco.
2. Importa il tuo gioco di base PCSE00097 1.00 legalmente acquistato. [Scegli un metodo di importazione](#metodi-di-importazione).
3. Per eseguire la versione 1.00, lasciare l'aggiornamento non selezionato.
4. Utilizzare Download o selezionare un <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP ufficiale non modificato da <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Se si include un PUP, il launcher lo installa prima. Il progetto si rivolge a 3.74 o più tardi, ma questa versione accetta solo 3.74.
5. Verificare il rilevato PCSE00097 1.00. Scegli una lingua di gioco e seleziona Controlla e applica. Durante la configurazione iniziale, Next applica anche le modifiche. Se nulla è cambiato, selezionare Check. Preparare gli shader se richiesto e rivedere eventuali passaggi sotto Play.

Cercare segnalazioni · [Questa versione](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSE00097%22+%221.00%22) · [Tutte le versioni](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSE00097%22+sort%3Aupdated-desc) · [Segnalare un errore](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSE00097+1.00+%E2%80%94+) · [Condividi un risultato di test](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSE00097+1.00+%E2%80%94+)

[Dettagli sulle edizioni](Editions.md#pcse00097) · [Verificare la PUP](Installation.md#4-configura-il-software-di-sistema) · [Cambia la versione](#scegli-la-tua-copia) · [Segnala un problema di configurazione iniziale](../SUPPORT.md#segnalazioni-sulla-configurazione)

<details><summary>Copia un bug report per questa versione</summary>

```text
[Bug] PCSE00097 1.00 — descrivi brevemente il problema

Build o data approssimativa:
Scena o menu e ultima azione:
Risultato previsto:
Risultato effettivo:
Frequenza o numero di tentativi:
Versione di Windows, dispositivo e driver (se pertinenti):
Build precedente in cui funzionava, se nota:

Basta che si verifichi una volta. Non ripetere mai un passaggio che metta a rischio i salvataggi.
Ometti i nomi degli account, i percorsi privati, i profili, i registri, i file di gioco e il firmware.
Rileggi gli appunti prima di copiarli nel modulo di segnalazione.
```

</details>

## PCSE00097 1.02

<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Stati Uniti · Inglese

**File di gioco necessari** · Gioco base PCSE00097 e patch PCSE00097

La pratica offline richiede questo aggiornamento 1.02 corrispondente.

**Prove** · Pacchetto verificato. Avviare e restituire verificato. Gioco per questa combinazione rimane non confermato.

1. Nel launcher <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows interno, creare o selezionare un profilo locale e aprire la configurazione del gioco.
2. Importa il tuo gioco di base PCSE00097 1.00 legalmente acquistato. [Scegli un metodo di importazione](#metodi-di-importazione).
3. Aggiungi l'aggiornamento PCSE00097 1.02. <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Usa l'aggiornamento US per questa edizione.
4. Utilizzare Download o selezionare un <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP ufficiale non modificato da <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Se si include un PUP, il launcher lo installa prima. Il progetto si rivolge a 3.74 o più tardi, ma questa versione accetta solo 3.74.
5. Verificare il rilevato PCSE00097 1.02. Scegli una lingua di gioco e seleziona Controlla e applica. Durante la configurazione iniziale, Next applica anche le modifiche. Se nulla è cambiato, selezionare Check. Preparare gli shader se richiesto e rivedere eventuali passaggi sotto Play.

Cercare segnalazioni · [Questa versione](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSE00097%22+%221.02%22) · [Tutte le versioni](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSE00097%22+sort%3Aupdated-desc) · [Segnalare un errore](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSE00097+1.02+%E2%80%94+) · [Condividi un risultato di test](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSE00097+1.02+%E2%80%94+)

[Dettagli sulle edizioni](Editions.md#pcse00097) · [Verificare la PUP](Installation.md#4-configura-il-software-di-sistema) · [Cambia la versione](#scegli-la-tua-copia) · [Segnala un problema di configurazione iniziale](../SUPPORT.md#segnalazioni-sulla-configurazione)

<details><summary>Copia un bug report per questa versione</summary>

```text
[Bug] PCSE00097 1.02 — descrivi brevemente il problema

Build o data approssimativa:
Scena o menu e ultima azione:
Risultato previsto:
Risultato effettivo:
Frequenza o numero di tentativi:
Versione di Windows, dispositivo e driver (se pertinenti):
Build precedente in cui funzionava, se nota:

Basta che si verifichi una volta. Non ripetere mai un passaggio che metta a rischio i salvataggi.
Ometti i nomi degli account, i percorsi privati, i profili, i registri, i file di gioco e il firmware.
Rileggi gli appunti prima di copiarli nel modulo di segnalazione.
```

</details>

## PCSB00213 1.00

<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europa · Inglese, tedesco, francese, italiano, spagnolo

**File di gioco necessari** · Gioco base PCSB00213

Il **gioco normale** funziona su 1.00. La pratica offline richiede l'aggiornamento 1.02 corrispondente.

**Prove** · Pacchetto verificato. Avviare e restituire verificato. Gioco per questa combinazione rimane non confermato.

1. Nel launcher <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows interno, creare o selezionare un profilo locale e aprire la configurazione del gioco.
2. Importa il tuo gioco di base PCSB00213 1.00 legalmente acquistato. [Scegli un metodo di importazione](#metodi-di-importazione).
3. Per eseguire la versione 1.00, lasciare l'aggiornamento non selezionato.
4. Utilizzare Download o selezionare un <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP ufficiale non modificato da <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Se si include un PUP, il launcher lo installa prima. Il progetto si rivolge a 3.74 o più tardi, ma questa versione accetta solo 3.74.
5. Verificare il rilevato PCSB00213 1.00. Scegli una lingua di gioco e seleziona Controlla e applica. Durante la configurazione iniziale, Next applica anche le modifiche. Se nulla è cambiato, selezionare Check. Preparare gli shader se richiesto e rivedere eventuali passaggi sotto Play.

Cercare segnalazioni · [Questa versione](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00213%22+%221.00%22) · [Tutte le versioni](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00213%22+sort%3Aupdated-desc) · [Segnalare un errore](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSB00213+1.00+%E2%80%94+) · [Condividi un risultato di test](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSB00213+1.00+%E2%80%94+)

[Dettagli sulle edizioni](Editions.md#pcsb00213) · [Verificare la PUP](Installation.md#4-configura-il-software-di-sistema) · [Cambia la versione](#scegli-la-tua-copia) · [Segnala un problema di configurazione iniziale](../SUPPORT.md#segnalazioni-sulla-configurazione)

<details><summary>Copia un bug report per questa versione</summary>

```text
[Bug] PCSB00213 1.00 — descrivi brevemente il problema

Build o data approssimativa:
Scena o menu e ultima azione:
Risultato previsto:
Risultato effettivo:
Frequenza o numero di tentativi:
Versione di Windows, dispositivo e driver (se pertinenti):
Build precedente in cui funzionava, se nota:

Basta che si verifichi una volta. Non ripetere mai un passaggio che metta a rischio i salvataggi.
Ometti i nomi degli account, i percorsi privati, i profili, i registri, i file di gioco e il firmware.
Rileggi gli appunti prima di copiarli nel modulo di segnalazione.
```

</details>

## PCSB00213 1.02

<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europa · Inglese, tedesco, francese, italiano, spagnolo

**File di gioco necessari** · Gioco base PCSB00213 e patch PCSB00213

La pratica offline richiede questo aggiornamento 1.02 corrispondente.

**Prove** · Pacchetto verificato. Avviare e restituire verificato. Gioco per questa combinazione rimane non confermato.

1. Nel launcher <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows interno, creare o selezionare un profilo locale e aprire la configurazione del gioco.
2. Importa il tuo gioco di base PCSB00213 1.00 legalmente acquistato. [Scegli un metodo di importazione](#metodi-di-importazione).
3. Aggiungi l'aggiornamento PCSB00213 1.02. Anche se due edizioni condividono un eseguibile, usa l'aggiornamento che corrisponde al tuo ID del titolo.
4. Utilizzare Download o selezionare un <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP ufficiale non modificato da <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Se si include un PUP, il launcher lo installa prima. Il progetto si rivolge a 3.74 o più tardi, ma questa versione accetta solo 3.74.
5. Verificare il rilevato PCSB00213 1.02. Scegli una lingua di gioco e seleziona Controlla e applica. Durante la configurazione iniziale, Next applica anche le modifiche. Se nulla è cambiato, selezionare Check. Preparare gli shader se richiesto e rivedere eventuali passaggi sotto Play.

Cercare segnalazioni · [Questa versione](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00213%22+%221.02%22) · [Tutte le versioni](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00213%22+sort%3Aupdated-desc) · [Segnalare un errore](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSB00213+1.02+%E2%80%94+) · [Condividi un risultato di test](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSB00213+1.02+%E2%80%94+)

[Dettagli sulle edizioni](Editions.md#pcsb00213) · [Verificare la PUP](Installation.md#4-configura-il-software-di-sistema) · [Cambia la versione](#scegli-la-tua-copia) · [Segnala un problema di configurazione iniziale](../SUPPORT.md#segnalazioni-sulla-configurazione)

<details><summary>Copia un bug report per questa versione</summary>

```text
[Bug] PCSB00213 1.02 — descrivi brevemente il problema

Build o data approssimativa:
Scena o menu e ultima azione:
Risultato previsto:
Risultato effettivo:
Frequenza o numero di tentativi:
Versione di Windows, dispositivo e driver (se pertinenti):
Build precedente in cui funzionava, se nota:

Basta che si verifichi una volta. Non ripetere mai un passaggio che metta a rischio i salvataggi.
Ometti i nomi degli account, i percorsi privati, i profili, i registri, i file di gioco e il firmware.
Rileggi gli appunti prima di copiarli nel modulo di segnalazione.
```

</details>

## PCSG00135 1.00

<picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Giappone · Giapponese

**File di gioco necessari** · Gioco base PCSG00135

Il **gioco normale** funziona su 1.00. La pratica offline richiede l'aggiornamento 1.02 corrispondente.

**Prove** · Pacchetto verificato. Avviare e restituire verificato. Gioco per questa combinazione rimane non confermato.

1. Nel launcher <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows interno, creare o selezionare un profilo locale e aprire la configurazione del gioco.
2. Importa il tuo gioco di base PCSG00135 1.00 legalmente acquistato. [Scegli un metodo di importazione](#metodi-di-importazione).
3. Per eseguire la versione 1.00, lasciare l'aggiornamento non selezionato.
4. Utilizzare Download o selezionare un <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP ufficiale non modificato da <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Se si include un PUP, il launcher lo installa prima. Il progetto si rivolge a 3.74 o più tardi, ma questa versione accetta solo 3.74.
5. Verificare il rilevato PCSG00135 1.00. Scegli una lingua di gioco e seleziona Controlla e applica. Durante la configurazione iniziale, Next applica anche le modifiche. Se nulla è cambiato, selezionare Check. Preparare gli shader se richiesto e rivedere eventuali passaggi sotto Play.

Cercare segnalazioni · [Questa versione](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSG00135%22+%221.00%22) · [Tutte le versioni](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSG00135%22+sort%3Aupdated-desc) · [Segnalare un errore](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSG00135+1.00+%E2%80%94+) · [Condividi un risultato di test](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSG00135+1.00+%E2%80%94+)

[Dettagli sulle edizioni](Editions.md#pcsg00135) · [Verificare la PUP](Installation.md#4-configura-il-software-di-sistema) · [Cambia la versione](#scegli-la-tua-copia) · [Segnala un problema di configurazione iniziale](../SUPPORT.md#segnalazioni-sulla-configurazione)

<details><summary>Copia un bug report per questa versione</summary>

```text
[Bug] PCSG00135 1.00 — descrivi brevemente il problema

Build o data approssimativa:
Scena o menu e ultima azione:
Risultato previsto:
Risultato effettivo:
Frequenza o numero di tentativi:
Versione di Windows, dispositivo e driver (se pertinenti):
Build precedente in cui funzionava, se nota:

Basta che si verifichi una volta. Non ripetere mai un passaggio che metta a rischio i salvataggi.
Ometti i nomi degli account, i percorsi privati, i profili, i registri, i file di gioco e il firmware.
Rileggi gli appunti prima di copiarli nel modulo di segnalazione.
```

</details>

## PCSG00135 1.02

<picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Giappone · Giapponese

**File di gioco necessari** · Gioco base PCSG00135 e patch PCSG00135

La pratica offline richiede questo aggiornamento 1.02 corrispondente.

**Prove** · Pacchetto verificato. Avviare e restituire verificato. Gioco per questa combinazione rimane non confermato.

1. Nel launcher <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows interno, creare o selezionare un profilo locale e aprire la configurazione del gioco.
2. Importa il tuo gioco di base PCSG00135 1.00 legalmente acquistato. [Scegli un metodo di importazione](#metodi-di-importazione).
3. Aggiungi l'aggiornamento PCSG00135 1.02. Anche se due edizioni condividono un eseguibile, usa l'aggiornamento che corrisponde al tuo ID del titolo.
4. Utilizzare Download o selezionare un <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP ufficiale non modificato da <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Se si include un PUP, il launcher lo installa prima. Il progetto si rivolge a 3.74 o più tardi, ma questa versione accetta solo 3.74.
5. Verificare il rilevato PCSG00135 1.02. Scegli una lingua di gioco e seleziona Controlla e applica. Durante la configurazione iniziale, Next applica anche le modifiche. Se nulla è cambiato, selezionare Check. Preparare gli shader se richiesto e rivedere eventuali passaggi sotto Play.

Cercare segnalazioni · [Questa versione](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSG00135%22+%221.02%22) · [Tutte le versioni](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSG00135%22+sort%3Aupdated-desc) · [Segnalare un errore](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSG00135+1.02+%E2%80%94+) · [Condividi un risultato di test](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSG00135+1.02+%E2%80%94+)

[Dettagli sulle edizioni](Editions.md#pcsg00135) · [Verificare la PUP](Installation.md#4-configura-il-software-di-sistema) · [Cambia la versione](#scegli-la-tua-copia) · [Segnala un problema di configurazione iniziale](../SUPPORT.md#segnalazioni-sulla-configurazione)

<details><summary>Copia un bug report per questa versione</summary>

```text
[Bug] PCSG00135 1.02 — descrivi brevemente il problema

Build o data approssimativa:
Scena o menu e ultima azione:
Risultato previsto:
Risultato effettivo:
Frequenza o numero di tentativi:
Versione di Windows, dispositivo e driver (se pertinenti):
Build precedente in cui funzionava, se nota:

Basta che si verifichi una volta. Non ripetere mai un passaggio che metta a rischio i salvataggi.
Ometti i nomi degli account, i percorsi privati, i profili, i registri, i file di gioco e il firmware.
Rileggi gli appunti prima di copiarli nel modulo di segnalazione.
```

</details>

<sub>[↑ Torna alle edizioni](#scegli-la-tua-copia) · [Tutte le guide](README.md) · [Ricevere assistenza](../SUPPORT.md#soluzioni-per-sintomo)</sub>
