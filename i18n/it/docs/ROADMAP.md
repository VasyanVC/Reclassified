# Piano di sviluppo

[<img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский](../../ru/docs/ROADMAP.md) · [<img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English](../../../docs/ROADMAP.md) · [<img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch](../../de/docs/ROADMAP.md) · [<img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français](../../fr/docs/ROADMAP.md) · [<img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español](../../es/docs/ROADMAP.md) · **[<img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano&nbsp;✓](ROADMAP.md)** · [<img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski](../../pl/docs/ROADMAP.md) · [<img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語](../../ja/docs/ROADMAP.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#primi-passi) › [Tutte le guide](README.md) › [🧩 Documentazione di riferimento del progetto](README.md#documentazione-di-riferimento-del-progetto)</sub>

<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 è l’unica piattaforma in fase di test interni. Per le altre piattaforme non sono ancora state annunciate date. Usa la tabella per cercare un’attività in base allo stato. I numeri identificano le attività e non indicano l’ordine di pubblicazione.

[📋 Tabella per area](https://github.com/users/VasyanVC/projects/1/views/1) · [📌 Bacheca per stato](https://github.com/users/VasyanVC/projects/1/views/2) · [🗺️ Piattaforme](#ordine-di-sviluppo-per-piattaforma) · [🌐 Multigiocatore](#multigiocatore) · [Cronologia dei test](../CHANGELOG.md#risultati-dei-test)

| Stato | Significato | Vai a un’attività |
| --- | --- | --- |
| ✅ **Verificato** | Sono disponibili risultati documentati per la verifica indicata. | [Pacchetto per <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](#1-verificare-il-pacchetto-per-windows-x64) · [Edizioni](#2-verificare-due-versioni-per-ciascuna-delle-quattro-edizioni) · [Test delle prestazioni](#3-confrontare-i-benchmark-delloperazione-1) |
| 🔎 **Da verificare** | Servono ancora test o una revisione. | [8 GB di RAM](#4-misurare-le-prestazioni-su-un-pc-con-8-gb-di-ram) · [Vibrazione](#5-verificare-la-vibrazione-di-un-controller-fisico) · [Partite complete](#6-completare-il-gioco-per-ogni-regione) · [Verifica prima della pubblicazione](#10-verificare-i-diritti-di-distribuzione-e-il-contenuto-del-pacchetto) |
| 🗓️ **In programma** | Il lavoro è previsto, ma non è stata fissata una data di uscita. | [<picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux](#7-valutare-linux-x86-64) · [<picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android](#11-pianificare-il-porting-per-android) · [<picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS](#8-valutare-macos-su-apple-silicon) · [<picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch](#9-valutare-la-nintendo-switch-originale) |

💭 **Da valutare** · Potremmo valutare un [porting per <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U](#possibile-porting-per-wii-u) dopo la fase dedicata a <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch. Non è stato programmato alcun intervento.

## Multigiocatore

🌐 La modalità multigiocatore non è ancora disponibile. Potrebbe arrivare durante i lavori su <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux, <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android e le mod oppure nella fase dedicata a <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS. Non è stata fissata alcuna data. La versione per <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows consente di giocare in locale. Le modalità online e i servizi di matchmaking non sono stati confermati.

Il piano non garantisce il ripristino dei server originali, dell’accesso a <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation o della sincronizzazione dei trofei. [Accesso attuale alla rete](TECHNOLOGY.md#dati-locali-e-accesso-alla-rete) · [Allenamento offline](Profiles.md#esercitazioni-offline-e-registri-locali)

## Ordine di sviluppo per piattaforma

```mermaid
flowchart TD
    W["Windows x64 · Test interni"] --> P["Linux x86-64 + Android + mod"]
    P --> M["macOS · Apple Silicon + Vita Sync"]
    M --> S["Nintendo Switch originale"]
    S -.-> U["Wii U · Da valutare"]
    P -.-> MP["Possibile avvio del multigiocatore · senza data"]
    M -.-> MP
```

**In ogni fase** continueremo a ottimizzare le prestazioni, migliorare la stabilità e perfezionare il launcher e la sua interfaccia.

| Fase | Lavoro sulle piattaforme | In parallelo |
| --- | --- | --- |
| 1 | <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux x86-64 e <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android | Sviluppare [mod](Profiles.md#modifiche-e-ottimizzazione). Tra le proposte ci sono nuove modalità per la campagna e filmati migliorati. La scelta definitiva è ancora aperta. |
| 2 | <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS su Apple Silicon | Aggiungere la sincronizzazione tramite Vita Sync. Non è disponibile nella versione attuale. |
| 3 | <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch originale | Verificare l’uso della memoria, la grafica e i comandi sulla console. |
| Possibile porting successivo | <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U | Non è stato programmato alcun intervento. |

Le linee tratteggiate indicano le due fasi in cui potrebbe uscire la [modalità multigiocatore](#multigiocatore) e il possibile porting per console. Non indicano date di uscita.

<sub>[Requisiti per piattaforma](Installation.md#piattaforme) · [Risultati registrati](Performance.md) · [Limiti noti](Feedback.md#limiti-noti-e-test-mancanti)</sub>

[Proporre un miglioramento](Feedback.md#proporre-un-miglioramento) · [Proposte aperte](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement) · [Proposte più discusse](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement+sort%3Acomments-desc)

## Build attuale

### 1 Verificare il pacchetto per Windows x64

**Verificato** · <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows

Sul PC di prova l’installazione interna ha superato la verifica dei file, l’avvio del launcher e l’ingresso nel gioco. La [cartella della versione preliminare dipende da altri file](Installation.md#primo-avvio). La [verifica prima della pubblicazione](#10-verificare-i-diritti-di-distribuzione-e-il-contenuto-del-pacchetto) prevede ancora un’installazione pulita.

[Riscontri e contesto](../CHANGELOG.md#risultati-dei-test)

### 2 Verificare due versioni per ciascuna delle quattro edizioni

**Verificato** · Edizioni

Tutte e otto le combinazioni hanno superato le verifiche del pacchetto e dell’[avvio](Editions.md#verifiche-di-avvio). Le partite complete vengono registrate separatamente.

[Riscontri e contesto](../README.md#compatibilità)

### 3 Confrontare i benchmark dell’Operazione 1

**Verificato** · Prestazioni

Distinguere i tempi per fotogramma registrati dai requisiti minimi e dai risultati delle altre missioni.

[Riscontri e contesto](Performance.md)

## Verifica su PC

### 4 Misurare le prestazioni su un PC con 8 GB di RAM

**Da verificare** · Prestazioni

Ripeti lo stesso percorso dopo il preriscaldamento degli shader. Misura il 99º percentile del tempo per fotogramma, gli FPS dell’1% più lento e l’uso di memoria. Usa [la stessa scena e le stesse condizioni](Comparison.md#confronta-due-prove) a ogni prova.

[Riscontri e contesto](Performance.md) · [Attività correlata 3](#3-confrontare-i-benchmark-delloperazione-1)

### 5 Verificare la vibrazione di un controller fisico

**Da verificare** · Comandi

Verifica il rilevamento del controller, le indicazioni sui pulsanti e il feedback aptico su un dispositivo fisico.

[Riscontri e contesto](PLAYER.md#comandi) · [Attività correlata 1](#1-verificare-il-pacchetto-per-windows-x64)

### 6 Completare il gioco per ogni regione

**Da verificare** · Edizioni

Lo sviluppatore conferma che è possibile completare la campagna in tutte e quattro le edizioni con le versioni 1.00 e 1.02. Annota per ogni prova l’edizione, la patch, l’operazione e la riproducibilità del risultato.

[Riscontri e contesto](Installation.md) · [Attività correlata 2](#2-verificare-due-versioni-per-ciascuna-delle-quattro-edizioni)

<a name="desktop-ports"></a>

## Porting previsti

### 7 Valutare Linux x86-64

**In programma** · Piattaforme

Pianifica il porting per <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux in parallelo con <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android e le mod. Inizia da <picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS. Verifica <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan, i percorsi dei profili e l’input.

[Riscontri e contesto](Installation.md#piattaforme)

<a name="after-nintendo-switch"></a>

### 11 Pianificare il porting per Android

**In programma** · Piattaforme

Prevediamo di sviluppare il porting per <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android in parallelo con <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux e le mod. Restano da definire i dispositivi compatibili, i requisiti di sistema e la data di uscita.

[Panoramica delle piattaforme](Installation.md#piattaforme) · [Attività parallela 7](#7-valutare-linux-x86-64)

### 8 Valutare macOS su Apple Silicon

**In programma** · Piattaforme

Nella fase successiva, pianifica l’integrazione di Vita Sync e prova la build <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM64 con <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal su un <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mac con M1. La versione minima di <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS è ancora da definire.

[Riscontri e contesto](Installation.md#piattaforme) · [Prima fase · Attività 7](#7-valutare-linux-x86-64) · [Attività 11](#11-pianificare-il-porting-per-android)

<a name="after-the-linux-and-macos-ports"></a>

## Dopo il porting per macOS

### 9 Valutare la Nintendo Switch originale

**In programma** · Piattaforme

Dopo il porting per <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS prevediamo di adattare il gioco a una console. Valuta i requisiti di memoria, la grafica, l’input e le condizioni di distribuzione per la <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch originale.

[Riscontri e contesto](Installation.md#piattaforme) · [Attività precedente 8](#8-valutare-macos-su-apple-silicon)

<a name="after-android"></a>

## Possibile porting per Wii U

**Da valutare** · <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U

Potremmo valutare un porting per <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U al termine della fase dedicata a <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch. Non abbiamo preso alcun impegno a sviluppare o pubblicare questa versione.

[Attività precedente 9](#9-valutare-la-nintendo-switch-originale)

## Prima della pubblicazione

### 10 Verificare i diritti di distribuzione e il contenuto del pacchetto

**Da verificare** · Pubblicazione

**Prima pubblicazione • versione 0.0.1 • prevista per il 30 dicembre 2026**<br>Verifica la provenienza di ogni file, la licenza, i requisiti relativi al codice sorgente e le implicazioni per la privacy. Su un PC con un’installazione pulita di <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, usa solo la distribuzione proposta, il gioco e il software di sistema del giocatore. Senza accedere alle cartelle di sviluppo, verifica il primo avvio, la creazione del profilo, la preparazione, il pulsante Gioca e il ritorno al launcher.

[Riscontri e contesto](Rights.md)

---

[Primi passi](../README.md#primi-passi) · [Risultati dei test](../CHANGELOG.md#risultati-dei-test) · [Cronologia dei test](../CHANGELOG.md)

---

<sub>[↑ Torna alla documentazione di riferimento del progetto](README.md#documentazione-di-riferimento-del-progetto) · [Tutte le guide](README.md) · [Ricevere assistenza](../SUPPORT.md#soluzioni-per-sintomo)</sub>

[<img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский](../../ru/docs/ROADMAP.md) · [<img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English](../../../docs/ROADMAP.md) · [<img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch](../../de/docs/ROADMAP.md) · [<img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français](../../fr/docs/ROADMAP.md) · [<img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español](../../es/docs/ROADMAP.md) · **[<img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano&nbsp;✓](ROADMAP.md)** · [<img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski](../../pl/docs/ROADMAP.md) · [<img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語](../../ja/docs/ROADMAP.md)
