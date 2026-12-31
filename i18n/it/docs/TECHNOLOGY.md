# Da PS Vita a Windows

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Seleziona una lingua</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/TECHNOLOGY.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/TECHNOLOGY.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/TECHNOLOGY.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/TECHNOLOGY.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/TECHNOLOGY.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="TECHNOLOGY.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/TECHNOLOGY.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/TECHNOLOGY.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#primi-passi"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Tutte le guide</a> › <a href="README.md#documentazione-di-riferimento-del-progetto">🧩 Documentazione di riferimento del progetto</a></sub></p>

**La versione 0.0.2 è in fase di sviluppo. L’ultima versione disponibile per Windows x64 è la 0.0.1.**<br>
🛠️ [Codice sorgente e compilazione](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary>🔧 0.0.2 · RecompLauncher Easy Setup · File e istruzioni di compilazione</summary>

I test locali con i parametri dell’SDK hanno riguardato la scelta di tutte e quattro le regioni, i dati non validi, la separazione dei profili e l’avvio di PCSB00232 con l’aggiornamento 1.02. L’installazione dal catalogo non è stata verificata.

La cartella src contiene i sorgenti del launcher, del ricompilatore e dell’ambiente di esecuzione. Per una compilazione completa servono altre dipendenze e file locali. Il repository non include il gioco, il firmware né le chiavi.

Per compilare la versione preliminare 0.0.2 serve anche lo ZIP originale per Windows della versione 0.0.1, che fornisce risorse ed eseguibili precompilati.

In [RecompLauncher](https://recomplauncher.com/sdk) apri **Easy Setup** per Reclassified 0.0.2 e scegli la cartella del gioco base. Puoi anche indicare una cartella separata per l’aggiornamento 1.02 della stessa regione e il software di sistema ufficiale 3.74 per PS Vita, come file PUP originale o cartella di sistema verificata.

Attendi la conferma dell’importazione. RecompLauncher importa i file selezionati una sola volta durante la preparazione. Seleziona **Play** per aprire Reclassified. Se hai saltato il software di sistema, aggiungilo in Reclassified. Prepara gli shader e avvia il gioco.

Puoi aprire Reclassified.exe direttamente senza installare RecompLauncher. Se avvii il programma direttamente o scegli **Skip Easy Setup**, importa i file manualmente nella configurazione del gioco. Non devi selezionare la cartella di installazione di RecompLauncher in Reclassified.

Dopo la conferma dell’importazione, il gioco è salvato nella libreria. La copia originale non serve più per giocare. Puoi eliminare i file di origine o l’immagine del gioco che si trovano fuori dalla cartella di installazione. Conserva un backup per la reinstallazione.

Conserva l’intera installazione di Reclassified, inclusi i dati. L’avvio diretto usa `Data`, mentre l’avvio tramite [RecompLauncher](https://recomplauncher.com/sdk) usa `recompdata`. I profili non vengono trasferiti automaticamente tra le due cartelle.

L’inserimento nel catalogo di [RecompLauncher](https://recomplauncher.com/sdk) è ancora da confermare.

Il codice originale di Reclassified e gli strumenti di automazione della documentazione sono distribuiti con licenza [GPL-3.0-only](../../../LICENSE). I componenti di terze parti mantengono le proprie licenze. Non vengono concessi diritti su gioco, firmware, immagini o marchi.

📄 [recomplauncher.json](../../../src/recomplauncher.json) · [src/NOTICE.txt](../../../src/NOTICE.txt)

</details>

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Argomenti correlati nel launcher</strong></summary>

Apri le informazioni nel launcher e scegli una sezione oppure usa i link qui sotto per leggere gli stessi argomenti qui.

- 📦 **<a href="../../../docs/guide/it.md#03-configurazione-e-avvio">03 Configurazione e avvio</a>** — <a href="../../../docs/guide/it.md#come-funziona-la-compilazione-degli-shader">Come funziona la compilazione degli shader</a>
- ⚙️ **<a href="../../../docs/guide/it.md#08-tecnologia-e-dati">08 Tecnologia e dati</a>** — <a href="../../../docs/guide/it.md#ricompilazione-statica-passo-per-passo">Ricompilazione statica passo per passo</a> · <a href="../../../docs/guide/it.md#memoria-chiamate-di-sistema-e-compatibilità">Memoria, chiamate di sistema e compatibilità</a> · <a href="../../../docs/guide/it.md#dalla-chiamata-di-disegno-al-fotogramma">Dalla chiamata di disegno al fotogramma</a> · <a href="../../../docs/guide/it.md#come-funziona-reclassified">Come funziona <picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a>

</details>

[Linguaggi e strumenti](#linguaggi-e-strumenti) · [Schema di avvio](#schema-di-avvio) · [Glossario](#glossario) · [Gioco originale](#gioco-originale) · [Crediti e progetti correlati](Projects.md#crediti)

<sub>Questa pagina descrive la build per <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows. Per i porting futuri consulta il [piano di sviluppo per piattaforma](ROADMAP.md#ordine-di-sviluppo-per-piattaforma).</sub>

Il launcher rileva la regione e la versione della tua copia e seleziona automaticamente l’eseguibile di <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> già compilato per quell’edizione. Non occorre compilare il codice del gioco sul PC.

## Linguaggi e strumenti

| Linguaggio o formato | Funzione |
| --- | --- |
| <picture><img src="../../../docs/marks/chip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;C | Codice ricompilato del gioco, ambiente di esecuzione nativo e rendering con <picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. |
| <picture><img src="../../../docs/marks/cplusplus.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;C++ | Comunicazione tra il launcher e il gioco e gestione dell’overlay durante la partita. |
| <picture><img src="../../../docs/marks/csharp.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;C# · <picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET 8 | Applicazione per <picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows e integrazione con <picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2. |
| <picture><img src="../../../docs/marks/html5.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;HTML · <picture><img src="../../../docs/marks/css3.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;CSS · <picture><img src="../../../docs/marks/javascript.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;JavaScript | Struttura, aspetto e comportamento delle schermate del launcher. |
| <picture><img src="../../../docs/marks/gpu.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GLSL | Shader per gli effetti grafici, compilati in SPIR-V durante la creazione della versione. |
| <picture><img src="../../../docs/marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python | Strumenti di ricompilazione statica e utilità incluse per importare file e gestire profili. |
| <picture><img src="../../../docs/marks/powershell.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PowerShell | Script di compilazione e di test per lo sviluppo. |
| Markdown · YAML | Guide, flussi di lavoro di <picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Actions, moduli di segnalazione e modelli di discussione. |

> ℹ️ La sezione [Languages](https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/customizing-your-repository/about-repository-languages) rispecchia i file del ramo predefinito. La cartella src contiene i sorgenti del launcher, del ricompilatore e dell’ambiente di esecuzione. Per una compilazione completa servono altre dipendenze e file locali. Il repository non include il gioco, il firmware né le chiavi. Il codice nello ZIP allegato alla versione pubblicata è escluso da queste percentuali.

## Schema di avvio

Il launcher determina la build necessaria in base all’ID e alla versione del gioco. L’[obiettivo per il software di sistema](Installation.md#4-configura-il-software-di-sistema) è la versione 3.74 o successive. Ogni versione richiede un file originale di <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony verificato. Questa build accetta solo il PUP non modificato di <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony per la versione 3.74. Il launcher prepara le pipeline grafiche sul tuo PC.

```mermaid
flowchart TD
    subgraph Dev["Build dello sviluppatore"]
        A["Tradurre il codice di Vita in C"] --> B["Compilare per Windows x64"]
    end
    subgraph PC["Configurazione del giocatore"]
        C["Verificare il gioco e la patch"] --> D["Selezionare il runtime corrispondente"]
        D --> E["PS Vita 3.74 · Sony / PUP / 📂"]
        E --> F["Preparare le pipeline grafiche"]
        F --> G["Avviare con un profilo locale"]
    end
    B --> C
```

[Controlla la tua edizione](Setup.md) · [Consulta le fasi in formato tabellare](#seguire-un-avvio-passo-per-passo) · [Preparazione degli shader](#preparazione-degli-shader)

## Seguire un avvio passo per passo

**📦 Versione 0.0.1 · <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 · 31 dicembre 2026**

<a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> 159.0.4402.78 · <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python</a> 3.15.2 · <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> 26.06

La versione portatile 0.0.1 usa <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> 159.0.4402.78 nella cartella <code>App/WebView2</code>. Gli aggiornamenti del runtime di sistema non modificano questa copia. La licenza della versione inclusa di <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> 26.06 si trova in <code>App/Nativ/7zip/License.txt</code>.

La versione portatile include <a href="https://dotnet.microsoft.com/"><picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> e <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a>. Se la finestra rimane vuota, verifica che sia presente la cartella <code>App</code> ed estrai di nuovo l’archivio in un’altra cartella. Per il gioco serve un driver <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> fornito dal produttore della scheda video o del PC.

📦 [Installazione](Installation.md) · 👤 [Trasferire un profilo](Profiles.md) · 🛟 [Aiuto per l’avvio](../SUPPORT.md)

| Fase | Cosa succede | Cosa controllare |
| --- | --- | --- |
| **Avvio rapido** | Il launcher rileva la regione e la versione della tua copia e seleziona automaticamente l’eseguibile di <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> già compilato per quell’edizione. Non occorre compilare il codice del gioco sul PC. | [Componenti della build](Projects.md#cosa-utilizza-reclassified) |
| Selezione dell'edizione | Il launcher determina la build necessaria in base all’ID e alla versione del gioco. | [1.00 · 1.02](Editions.md) |
| Preparazione locale | I file di gioco e il software di sistema sono verificati separatamente. | [Importazione e firmware](Installation.md) |
| Preparazione grafica | Le impostazioni grafiche selezionate determinano quali pipeline devono essere pronte. | [Cache degli shader](#preparazione-degli-shader) |
| Gioco | Il runtime gestisce le chiamate del gioco e invia i comandi grafici. | [Tempi per fotogramma e memoria](Performance.md) |

## Cosa viene compilato sul mio PC?

Dopo aver cambiato la scheda grafica o aggiornato il driver, verifica che gli shader siano pronti.

| Domanda | Risposta |
| --- | --- |
| Cos’è il ricompilatore statico? | Lo [strumento di <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) che traduce in C le istruzioni della CPU di <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita. |
| Cos'è <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified? | Il launcher rileva la regione e la versione della tua copia e seleziona automaticamente l’eseguibile di <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> già compilato per quell’edizione. Non occorre compilare il codice del gioco sul PC. |
| Posso compilare il gioco da questo repository? | Per compilare la versione preliminare 0.0.2 serve anche lo ZIP originale per Windows della versione 0.0.1, che fornisce risorse ed eseguibili precompilati. |

<details><summary>🔎 Esempio pratico · Cosa cambia quando installo un aggiornamento del gioco?</summary>

Consideriamo una copia <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;statunitense con ID del titolo PCSE00097. L’ID del titolo rimane uguale quando cambia la versione del gioco.

| La tua copia | Cosa seleziona il launcher | Lista di controllo |
| --- | --- | --- |
| Solo gioco base | Il runtime per PCSE00097 versione 1.00 | [Gioco base](Setup.md#pcse00097-100) |
| Gioco base con il relativo aggiornamento 1.02 | Il runtime <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;statunitense per la versione 1.02 | [Gioco aggiornato](Setup.md#pcse00097-102) |

Attendi la fine dell’importazione. Se richiesto, prepara gli shader per la tua scheda grafica, quindi seleziona «Gioca».

</details>

## Prima di giocare

1. **Selezione dei dati di partenza.** L’ID del titolo e la versione identificano l’eseguibile del gioco usato per una specifica prova.
2. **Traduzione statica.** La toolchain traduce il codice <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM e Thumb in C prima dell’esecuzione.
3. **Avvio rapido** · Dopo aver cambiato la scheda grafica o aggiornato il driver, verifica che gli shader siano pronti.

## Durante il gioco

[📊 Misura i tempi per fotogramma](Performance.md#scegli-un-test) · [💡 Confronta i risultati dell’illuminazione](Performance.md#test-di-illuminazione-della-missione-1) · [🎛️ Regola la grafica](PLAYER.md#grafica-e-prestazioni)

| Componente | Responsabilità |
| --- | --- |
| Runtime | Fornisce i servizi di <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita richiamati dal programma tradotto |
| Livello grafico | Traduce le operazioni grafiche <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM di <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita per la GPU del sistema ospitante tramite <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU e <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan |
| Launcher desktop | Seleziona un profilo e gestisce le impostazioni locali |
| Menu in gioco | Rende disponibili le impostazioni durante la partita e le condivide con il launcher |

Una compilazione riuscita mette alla prova la traduzione e la toolchain. La verifica del pacchetto conferma la presenza dei file previsti. Un [test di avvio](Editions.md#verifiche-di-avvio) controlla il runtime selezionato, la registrazione della sessione e il ritorno al launcher. Una sessione in missione mette alla prova i comandi e il rendering durante la partita. Ogni risultato risponde a una domanda diversa.

## Preparazione degli shader

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ traduce in <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V i programmi <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP supportati. Una pipeline grafica combina gli shader con lo stato di rendering necessario per un’operazione di disegno. Il launcher verifica le varianti preparate per il gioco selezionato e le impostazioni di rendering. Un cambio di driver o di cache può comunque rallentare il primo accesso a una scena.

## Dati locali e accesso alla rete

| Azione | Flusso di dati |
| --- | --- |
| Cerca in Informazioni o visualizza il tuo profilo | L'interfaccia <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 legge i contenuti locali. |
| Gioca offline | Il profilo attivo memorizza sul PC impostazioni, salvataggi e risultati locali. |
| Aggiorna la [bacheca dei sostenitori](Projects.md#bacheca-dei-sostenitori) | Il launcher legge un file JSON pubblico da <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub senza autenticarsi. Conserva sul PC l’ultimo elenco valido. |
| Scarica il software di sistema | Per scaricare dal sito di <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> serve una connessione a Internet. Puoi verificare un PUP originale o una cartella 3.74 già preparata anche offline. |
| Cerca aggiornamenti | Questa build legge in locale la versione installata. Se è configurato un repository per gli aggiornamenti, il launcher può cercare l’ultima versione pubblica su <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub. Il pulsante di download apre nel browser la pagina della versione. |
| Apri una guida esterna | Il browser di sistema si collega al sito selezionato. |
| Esporta un profilo | Il launcher scrive uno ZIP non cifrato nella destinazione scelta. |

Il launcher controlla l’elenco alla prima apertura della schermata iniziale, circa una volta all’ora mentre è visibile e quando si ripristina la connessione. Se un controllo fallisce, riprova dopo un minuto. L’intervallo tra i tentativi successivi aumenta fino a 15 minuti. I controlli si interrompono quando la schermata iniziale è nascosta.

[<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Elenco ufficiale · GitHub Gist](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae) · Il launcher scarica l’elenco solo dall’indirizzo indicato dallo sviluppatore. Le modifiche a una copia locale non influiscono su ciò che vedono gli altri giocatori.

La copia locale contiene soprannomi, [livelli di abbonamento](https://boosty.to/vasyanvc) e importi delle [donazioni una tantum](https://boosty.to/vasyanvc/donate) in rubli. Mentre esegui una ricerca o scansioni un codice QR, il launcher mantiene visibile l’elenco che stai leggendo. Per vedere un aggiornamento in sospeso chiudi il codice ingrandito e la bacheca espansa.

La richiesta non include il soprannome locale, i file del gioco, il profilo o i dati di pagamento. Il server può vedere l’indirizzo di rete e le intestazioni della richiesta. Una risposta assente o non valida non impedisce di giocare.

I profili locali mantengono separate le impostazioni di ogni giocatore. Altri utenti <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows con accesso ai relativi file potrebbero riuscire a leggerle.

## Crediti e finalità

<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified si basa su [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ). Per le tecnologie del sistema ospitante consulta [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/) e [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/). Questo repository di documentazione non distribuisce runtime né contenuti di gioco di terze parti.

<details>
<summary>Esplora <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ per argomento</summary>

| Domanda | Documentazione di <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ |
| --- | --- |
| Come si trasforma il codice di <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita in un programma nativo? | [Architettura](https://github.com/TheLostPantheon/nativ/blob/main/docs/architecture.md) |
| Cosa fornisce i servizi che un gioco si aspetta dalla console? | [Runtime](https://github.com/TheLostPantheon/nativ/blob/main/docs/runtime.md) |
| Come traduce il compilatore i programmi grafici? | [Compilatore degli shader](https://github.com/TheLostPantheon/nativ/blob/main/docs/shader-compiler.md) |
| Come verifica i risultati <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ? | [Verifica](https://github.com/TheLostPantheon/nativ/blob/main/docs/verification.md) |

Queste guide seguono il ramo principale di <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ. Per conoscere le build e le edizioni specifiche provate qui, consulta la [cronologia dei test di <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../CHANGELOG.md#risultati-dei-test).

</details>

## Glossario

| Termine | Significato in questo progetto |
| --- | --- |
| AOT | Traduzione e compilazione anticipate del codice del gioco prima dell’avvio. |
| <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM e Thumb | Insiemi di istruzioni usati dal programma originale per la CPU. |
| ABI | Convenzioni di chiamata che determinano come le funzioni ricevono gli argomenti e restituiscono i risultati. |
| HLE | Emulazione ad alto livello di un servizio di sistema necessario al programma tradotto. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM | Interfaccia grafica di <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita usata per inviare i comandi di rendering. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP | Formato dei programmi della GPU di <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita gestito dal sistema di traduzione. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V | Rappresentazione intermedia dei programmi shader usati con <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. |
| ID del gioco | Un identificativo regionale come PCSE00097. Resta invariato con gli aggiornamenti corrispondenti del gioco. |
| PKG e PUP | Rispettivamente, un pacchetto del gioco o di una patch e un aggiornamento del software di sistema. |

---

[Primi passi](../README.md#primi-passi) · [Risultati dei benchmark](Performance.md) · [Avvisi sui componenti](../../../docs/NOTICES.txt)

## Informazioni su Reclassified

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ traduce le istruzioni <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM e Thumb del gioco in C prima dell’esecuzione. Un compilatore nativo genera poi l’eseguibile per PC. All’avvio <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified associa l’edizione selezionata al relativo runtime, verifica i file e carica il profilo. Puoi giocare in locale senza installare un emulatore di <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita separato o creare un account online.

**Cosa cambia su PC.** [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) ha integrato il runtime con un launcher desktop e un overlay in gioco. Usa la stessa installazione per più giocatori, ciascuno con i propri salvataggi, comandi, HUD e cronologia dei trofei. Passa dal mouse al controller, sposta un elemento dell’HUD o confronta il tempo per fotogramma prima e dopo una modifica grafica. Al ritorno nel launcher puoi controllare lo stesso profilo.

<details open><summary><strong>🖥️ Da <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita a PC</strong></summary>

#### Cosa è cambiato rispetto alla versione per PlayStation Vita

<p><strong>Il gioco originale.</strong> Su <picture><img src="../../../docs/marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita usi le due levette, lo schermo tattile e il touch pad posteriore. La versione per PC mantiene le missioni e i requisiti per ottenere i trofei del gioco originale. Il multigiocatore non è ancora disponibile. Il lancio è previsto per il 2027.</p>

<p><strong>Launcher.</strong> Crea profili con salvataggi e impostazioni separati. Cerca nella guida, gestisci la musica di sottofondo e consulta l’elenco dei sostenitori. Per verificare la disponibilità di aggiornamenti occorre configurare una fonte. Scegli fra 27 avatar e tieni traccia del tempo di gioco. Puoi trasferire il profilo con le impostazioni e i progressi in un file ZIP. Per il primo profilo, schermo, grafica, audio, comandi e HUD sono già configurati.</p>

<p><strong>Preparazione del gioco.</strong> Importa i file della tua copia del gioco, scegli l’aggiornamento adatto alla tua edizione e seleziona una lingua disponibile per quella regione. Apri la banca dati per trovare i file del gioco, i salvataggi e i registri.</p>

<p><strong>Shader.</strong> Prima di avviare il gioco, prepara gli shader noti per la tua GPU. Il driver potrebbe comunque dover elaborare alcuni effetti la prima volta che compaiono.</p>

<p><strong>Audio.</strong> Scegli un’uscita cablata o <picture><img src="../../../docs/marks/bluetooth.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth riconosciuta da <picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows. Prova i canali, regola il ritardo audio e imposta separatamente il volume generale e quello degli effetti, delle voci e della musica.</p>

<p><strong>Schermo.</strong> Scegli il monitor, la modalità della finestra, la sincronizzazione verticale e il campo visivo. Su PC il limite predefinito è di 60 FPS. Puoi tornare ai 30 FPS originali. Stiamo valutando limiti più alti.</p>

<p><strong>Colore.</strong> Confronta lo stesso fotogramma prima e dopo la calibrazione. Regola luminosità, contrasto, gamma, saturazione, temperatura del colore, tinta, ombre e alte luci.</p>

<p><strong>Grafica.</strong> Scegli la GPU e la risoluzione di rendering. Regola le ombre, il filtraggio delle texture, i riflessi speculari, gli aloni e il bloom. La versione 1.02 ti permette anche di regolare il livello di dettaglio delle texture e dei modelli.</p>

<p><strong>Qualità dell’immagine.</strong> Usa <picture><img src="../../../docs/marks/amd.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR per l’anti-aliasing o l’upscaling senza generazione di fotogrammi. Disattiva FSR per regolare separatamente l’anti-aliasing SMAA e la nitidezza CAS.</p>

<p><strong>Monitoraggio.</strong> Durante la partita controlla gli FPS, il tempo per fotogramma, il carico della CPU e la riproduzione audio. L’anteprima del launcher usa dati di esempio.</p>

<p><strong>Comandi.</strong> Personalizza tastiera, mouse e controller. Al posto dei comandi touch puoi usare tasti o pulsanti per lanciare granate o trattenere il respiro. Le indicazioni seguono lo schema e le assegnazioni scelti.</p>

<p><strong>Controller.</strong> Scegli uno schema per il controller o personalizza le assegnazioni. Attiva il passaggio automatico tra mouse e controller. Prova le levette e regola la zona morta. I controller compatibili supportano la mira con il giroscopio e la vibrazione. La vibrazione ha funzionato sui controller provati dallo sviluppatore.</p>

<p><strong>HUD e overlay.</strong> Guarda in anteprima il layout dell’HUD nelle varie modalità, sposta, ridimensiona o nascondi gli elementi e salva le tue preimpostazioni. Assegna una scorciatoia per modificare le impostazioni senza mettere in pausa la partita. Nella versione 1.02, un breve lampo rosso conferma l’eliminazione di un nemico. L’indicatore di postura mostra se sei in piedi, accovacciato o sdraiato.</p>

<p><strong>Trofei.</strong> Filtra i 34 trofei originali per grado o stato, controlla i progressi quando disponibili e apri una guida. I trofei ottenuti restano nel profilo e non vengono sincronizzati con <picture><img src="../../../docs/marks/playstation.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Network.</p>

<p><strong>Allenamento e trucchi.</strong> Salta i filmati delle operazioni o prova uno degli otto modificatori di combattimento disponibili nella versione 1.02, come le munizioni infinite. Saltare i filmati non avvia l’allenamento. I progressi e i trofei dell’allenamento non vengono trasferiti al profilo principale.</p>

<p><strong>Cosa viene salvato.</strong> Se esci normalmente dall’allenamento, le impostazioni della corsa automatica e dei sottotitoli vengono conservate. I punteggi modificati e i trofei sbloccati direttamente con i trucchi vengono salvati nel profilo selezionato.</p>

#### Prima di avviare il gioco

<p>Crea un profilo, controlla la lingua del menu e apri «Configura gioco». Se sono disponibili più edizioni, verifica che il codice regionale corrisponda a quello della tua copia prima di scegliere la lingua del gioco.</p>

<p>Verifica separatamente i file di gioco e il software di sistema. Se una verifica non riesce, seleziona i file corretti nella scheda corrispondente e ripeti la verifica. Poi controlla se gli shader sono pronti.</p>
</details>

## Gioco originale

[<picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Black Ops Declassified](https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified) è uscito per <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita nel 2012. Le sue missioni brevi sono state pensate per una console portatile. Operazioni contiene dieci missioni, Prove a tempo offre cinque sfide a cronometro e Ostili mette alla prova la tua capacità di resistere a ondate successive. Il gioco originale includeva anche il multigiocatore.

La build attuale supporta il gioco in locale. [Il multigiocatore è previsto per il 2027.](ROADMAP.md#multigiocatore) Il progetto al momento non si collega ai server ufficiali del gioco, non accede ad account online e non sincronizza i trofei di <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation. Consulta le [modalità originali](https://gamerliving.net/review/a-trial-in-fps-on-the-ps-vita-call-of-duty-black-ops-declassified-review/) e l’[elenco dei trofei di <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita](https://www.truetrophies.com/game/call-of-duty-black-ops-declassified/trophies).

## Guida di riferimento del launcher

<details open><summary><strong>⚙️ Dalle istruzioni <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM a un fotogramma renderizzato</strong></summary>

#### Ricompilazione statica passo per passo

<p>L’analisi individua i confini delle funzioni e i salti tra di esse. Il processore di PS <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita supporta due codifiche delle istruzioni, <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> e Thumb. Per interpretare ogni istruzione occorre conoscerne l’indirizzo e la modalità di esecuzione.</p>

<p>Il codice C generato riproduce il funzionamento dei registri, dei flag e dei salti. Ad esempio, un salto condizionato può dipendere dai flag impostati dall’operazione precedente. La traduzione conserva questa dipendenza. Non recupera i commenti degli autori né i nomi originali delle variabili.</p>

<p>Prima dell’esecuzione del gioco, un compilatore per PC converte il codice C e il runtime in un programma per x64. Per questo si parla di ricompilazione statica. Non occorre tradurre di nuovo tutte le funzioni a ogni avvio del gioco. La preparazione degli shader della GPU è un processo separato.</p>

#### Memoria, chiamate di sistema e compatibilità

<p>Il runtime associa ogni indirizzo nello spazio di memoria del gioco per PS <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita a un’area di memoria del PC. Quando chiama una funzione, segue le regole che indicano dove si trovano gli argomenti e dove scrivere il risultato. Queste regole fanno parte dell’interfaccia binaria dell’applicazione (ABI).</p>

<p>I moduli tradotti gestiscono alcune chiamate. Per le altre, il runtime riproduce la funzione di sistema mediante emulazione di alto livello (HLE). Ad esempio, quando legge un file, il gioco si aspetta di ricevere i dati e il codice del risultato in un formato preciso.</p>

<p>Questo metodo combina codice già compilato ed emulazione di singoli servizi. Le funzioni e i relativi collegamenti sono pensati per un solo gioco. In un altro eseguibile possono cambiare gli indirizzi, i salti e le importazioni.</p>

#### Dalla chiamata di disegno al fotogramma

<p>La logica di gioco determina cosa mostrare e invia comandi <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM. Il livello grafico elabora i comandi e prepara le risorse per la GPU. Gli shader eseguono calcoli come la trasformazione dei vertici e la determinazione del colore dei pixel.</p>

<p>La cache consente di riutilizzare i risultati già preparati. Verificane lo stato nel launcher dopo aver cambiato la GPU o il driver. Ripetere la preparazione degli shader non implica che tu abbia perso i salvataggi.</p>
</details>

<details open><summary><strong>🎨 Traduzione del codice <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM, preparazione degli shader e cache</strong></summary>

#### Ingegneria inversa e ricompilazione statica

<p>L’ingegneria inversa studia come un programma interagisce con il suo runtime. Ad esempio, il supporto per un controller dipende dal momento in cui il gioco legge gli input, dall’ordine degli stati dei pulsanti e dall’intervallo di valori degli assi.</p>

<p>La decompilazione esprime le istruzioni macchina in un linguaggio di livello superiore. I nomi, i commenti e la struttura originale del progetto possono andare perduti. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified non richiede i file sorgente originali dello sviluppatore, non li modifica e non li distribuisce.</p>

<p><picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified traduce le istruzioni <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> in C e le compila per x64 prima dell’esecuzione. Il codice risultante implementa la logica di gioco. I diritti di riproduzione, adattamento e distribuzione vanno valutati separatamente anche se il pacchetto non include il progetto sorgente originale.</p>

<p>Un emulatore di console generico è progettato per eseguire più programmi. Questo runtime riproduce alcuni servizi di sistema per un solo gioco. Il launcher verifica le edizioni supportate, prepara i file locali e trasmette le impostazioni del profilo. Rinominare la cartella di un altro gioco non lo rende compatibile.</p>

#### Come funziona

<p><a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a><strong>.</strong> <a href="https://github.com/TheLostPantheon"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon</a> e i collaboratori di <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ hanno sviluppato il ricompilatore statico e il runtime.</p>

<p><strong>Ricompilazione.</strong> Durante la compilazione dell’applicazione, il ricompilatore traduce le istruzioni <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> in codice sorgente C. Un compilatore lo converte in un eseguibile per <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. La traduzione non si ripete a ogni avvio.</p>

<p><strong>Preparazione locale.</strong> Il launcher verifica ed estrae i dati selezionati, prepara la libreria e applica il profilo attivo. Crea file di lavoro, configurazioni e cache. I livelli, le texture e l’audio dipendono comunque dai dati della tua copia del gioco.</p>

<p><strong>Durante l’esecuzione.</strong> Il runtime gestisce le chiamate di sistema, gli input e l’audio. La versione per PC utilizza <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> e l’API grafica <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. Preparare gli shader riduce il lavoro durante il rendering. Le prestazioni dipendono dalla GPU, dal driver e dalla risoluzione.</p>

#### Shader, cache e preparazione all’avvio

<p><strong>Scopo.</strong> Gli shader descrivono le operazioni che la GPU esegue per generare l’immagine. Preparare in anticipo le varianti note riduce il lavoro alla prima visualizzazione di una scena. Questa operazione è distinta dalla traduzione delle istruzioni della CPU.</p>

<p><strong>Verifica della preparazione.</strong> Dopo aver verificato il gioco e il software di sistema, avvia la compilazione degli shader. Il launcher controlla il risultato e registra il completamento in locale. Attendi che «Gioca» diventi disponibile. Se la procedura si interrompe, potrebbe essere necessario ripeterla.</p>

<p><strong>Rallentamenti al primo avvio.</strong> Anche dopo la preparazione degli shader, il driver potrebbe dover elaborare alcune scene la prima volta che vengono mostrate, soprattutto dopo un aggiornamento o un ripristino della cache.</p>

#### Come funziona la compilazione degli shader

<p><strong>Programmi per la GPU.</strong> Per i programmi <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP supportati, <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> traduce le istruzioni grafiche in <a href="https://www.khronos.org/spirv/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V</a>. Su <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows il backend <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan®</a> accetta questa rappresentazione intermedia. I programmi integrati per l’elaborazione delle immagini e gli shader derivati dalle risorse del gioco hanno origini diverse.</p>

<p><strong>Preparazione delle pipeline grafiche.</strong> Per disegnare un oggetto servono shader e uno stato di rendering compatibile. Insieme formano una pipeline grafica. Il launcher prepara in anticipo le combinazioni note. Agli avvii successivi il driver può riutilizzare i risultati delle compilazioni precedenti.</p>

<p><strong>Che cosa significa «Shader pronti».</strong> La verifica confronta i moduli noti con quelli compilati correttamente e conta a parte le varianti escluse alla scala selezionata. Controlla il completamento delle pipeline grafiche, gli eventuali errori e il registro locale warm.txt. Lo stato di preparazione riflette l’esito di questa verifica per una configurazione specifica.</p>

<p><strong>Quando ripetere la preparazione degli shader.</strong> Lo stato di preparazione registra informazioni sugli eseguibili, l’elenco degli shader e la scala di rendering. Alcune voci locali includono percorsi, dimensioni e date di modifica dei file. I driver possono rimuovere elementi dalla cache. Prepara gli shader sul PC di destinazione invece di copiare i dati sullo stato di preparazione. Se compare un avviso sulla versione, apri Grafica e seleziona <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR 3.1.6 o 2.3.4 anche se l’effetto è disattivato. Salva le modifiche e controlla di nuovo lo stato di preparazione.</p>
</details>

<details open><summary><strong>🧰 Strumenti di compilazione, caratteri e versioni dei componenti</strong></summary>

#### Provenienza del codice e strumenti di sviluppo

<p>Build per <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Gli script <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python</a> e <a href="https://learn.microsoft.com/powershell/"><picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell</a> coordinano la preparazione e la compilazione. <a href="https://llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM</a> e <a href="https://clang.llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Clang</a> di <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a> compilano il codice nativo. L’applicazione in <a href="https://learn.microsoft.com/en-us/dotnet/csharp/">C#</a> usa <a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;.NET 8</a> e <a href="https://learn.microsoft.com/dotnet/desktop/winforms/"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows Forms</a>. <a href="https://developer.microsoft.com/microsoft-edge/webview2/"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> visualizza l’interfaccia locale realizzata in <a href="https://developer.mozilla.org/en-US/docs/Web/HTML"><picture><img src="../../../docs/marks/html5.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HTML</a>, <a href="https://developer.mozilla.org/en-US/docs/Web/CSS"><picture><img src="../../../docs/marks/css3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CSS</a> e <a href="https://developer.mozilla.org/en-US/docs/Web/JavaScript"><picture><img src="../../../docs/marks/javascript.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;JavaScript</a>.</p>

<p><strong>Grafica e media.</strong> Il progetto usa <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> e <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a> si basa sul codice degli shader e sulle tabelle di consultazione pubblicati. <a href="PLAYER.md#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR</a> usa informazioni dei fotogrammi precedenti. La build attuale supporta FSR 3.1.6 e 2.3.4 senza generazione di fotogrammi. L’inventario di <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> elenca anche la decodifica multimediale con <a href="https://github.com/FFmpeg/FFmpeg"><picture><img src="../../../docs/marks/ffmpeg.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FFmpeg</a>, <a href="https://github.com/Thealexbarney/LibAtrac9"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9</a> e i coefficienti <a href="https://github.com/vgmstream/vgmstream"><picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE‑VAG</a> di <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream. Il contenuto effettivo del pacchetto dipende dalla piattaforma e dalla build.</p>

<p><strong>Fonti e comunicazioni.</strong> Il file <a href="https://github.com/TheLostPantheon/nativ/blob/main/THIRD_PARTY.md"><code>THIRD_PARTY.md</code></a> del progetto di origine elenca i contributi derivati da <a href="https://github.com/Vita3K/Vita3K"><picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K</a>, dalla banca dati degli identificatori di <a href="https://github.com/vitasdk"><picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a> e dalle librerie di supporto. <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL usa la licenza <a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a> e <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9 la licenza <a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a>. Per ogni componente consulta la versione, le condizioni e il testo degli avvisi applicabili.</p>

#### Caratteri del launcher, dell’HUD e dei pulsanti

<p><a href="https://fonts.google.com/specimen/Onest"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest</a><strong>.</strong> L’interfaccia principale usa il carattere variabile <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest incorporato nel launcher. Alcuni overlay usano la stessa famiglia di caratteri. Le etichette dei tasti usano un insieme di glifi ricavato da <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest. © 2021 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest Project Authors. <a href="https://openfontlicense.org/open-font-license-official-text/"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1</a>.</p>

<p><strong>Caratteri di sistema.</strong> Gli identificativi delle edizioni e alcuni valori numerici usano caratteri a larghezza fissa, tra cui <a href="https://learn.microsoft.com/en-us/typography/font-list/consolas"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Consolas</a> se disponibile. Le alternative per l’interfaccia includono <a href="https://learn.microsoft.com/en-us/typography/font-list/segoe-ui"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Segoe UI</a> e un carattere generico senza grazie. <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows può fornire i glifi mancanti. Fare riferimento a un carattere installato non dà il diritto di ridistribuirne il file.</p>

<p><a href="https://github.com/googlefonts/roboto-3-classic"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed</a> e <a href="https://github.com/Outfitio/Outfit-Fonts"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit</a>. L’albero dei sorgenti include <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed con caratteri latini e cirillici per l’interfaccia nativa e <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit tra le risorse del marchio. La loro presenza non implica che vengano usati in ogni schermata. © 2011 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Project Authors. © 2021 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit Project Authors. Entrambi i caratteri sono distribuiti con licenza <picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1.</p>

<p><strong>Interfaccia del gioco originale.</strong> Per alcuni esempi dell’HUD lo strumento di compilazione legge i contorni e le larghezze di avanzamento dei glifi dalla risorsa fonts.gfx del gioco, con il nome interno <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Helvetica Medium Condensed. Questa risorsa non è coperta dalle licenze aperte dei caratteri del launcher. L’uso e la pubblicazione degli esempi richiedono una verifica separata.</p>

#### Versioni e condizioni d’uso dei componenti

<p><strong>Strumenti di compilazione.</strong> La toolchain <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a> comprende <a href="https://llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM</a>/Clang, <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python 3.14</a> e <a href="https://github.com/libffi/libffi"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;libffi</a>. Qui sono riportati gli avvisi dei relativi pacchetti di sviluppo, inclusa la licenza <a href="https://www.apache.org/licenses/LICENSE-2.0"><picture><img src="../../../docs/marks/apache.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apache 2.0</a> con le eccezioni di <picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM. Per eseguire l’applicazione compilata non occorre installare separatamente questi strumenti di sviluppo.</p>

<p>Interfaccia del launcher per <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. La build x64 usa <a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft <picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> 8.0.34 e <a href="https://developer.microsoft.com/microsoft-edge/webview2/">Microsoft Edge <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> SDK 1.0.4370.26. L’SDK collega la shell all’interfaccia. <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution">WebView2 Runtime</a> installato si aggiorna separatamente e può avere una versione diversa. Per le versioni e i testi delle licenze consulta gli <a href="Notices.md">avvisi sui componenti</a>.</p>

<p><a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> © 1999–2026 <a href="https://www.7-zip.org/license.txt">Igor Pavlov</a>. Questo avviso riguarda il programma di compressione esterno <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip 26.05. Gran parte del codice è soggetta alla <a href="https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html"><picture><img src="../../../docs/marks/gnu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GNU LGPL</a> e alcune parti alla licenza <a href="https://opensource.org/license/bsd-3-clause"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;BSD 3-Clause</a>. Ad alcune parti del codice si applica la restrizione di <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;unRAR, che limita anche lo sviluppo di un compressore compatibile con <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Se hai installato una versione diversa, consulta il relativo file License.txt.</p>

<p><strong>Immagini, compressione e audio.</strong> L’albero dei sorgenti include <a href="https://github.com/nothings/stb"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image</a> e <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image_write per la lettura e la scrittura delle immagini, con la possibilità di scegliere tra la licenza <a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a> e l’alternativa di pubblico dominio. L’avviso di <a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a> 1.3.1 riporta le condizioni di Jean-loup Gailly e Mark Adler. I coefficienti <a href="https://github.com/vgmstream/vgmstream"><picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE-VAG</a> di <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream sono utilizzati con licenza <a href="https://opensource.org/license/isc"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ISC</a>.</p>
</details>

---

<sub>[↑ Torna alla documentazione di riferimento del progetto](README.md#documentazione-di-riferimento-del-progetto) · [Tutte le guide](README.md) · [Ricevere assistenza](../SUPPORT.md#soluzioni-per-sintomo)</sub>
