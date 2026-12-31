# 🧭 Guide di Reclassified

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Seleziona una lingua</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/README.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/README.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/README.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/README.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/README.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="README.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/README.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/README.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › 🧭&nbsp;Guide</sub></p>

**La versione 0.0.2 è in fase di sviluppo. L’ultima versione disponibile per Windows x64 è la 0.0.1.**<br>
🛠️ [Codice sorgente e compilazione](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary>🔧 0.0.2 · RecompLauncher Easy Setup · File e istruzioni di compilazione</summary>

La cartella src contiene i sorgenti del launcher, del ricompilatore e dell’ambiente di esecuzione. Per una compilazione completa servono altre dipendenze e file locali. Il repository non include il gioco, il firmware né le chiavi.

Per compilare la versione preliminare 0.0.2 serve anche lo ZIP originale per Windows della versione 0.0.1, che fornisce risorse ed eseguibili precompilati.

In [RecompLauncher](https://recomplauncher.com/sdk) apri **Easy Setup** per Reclassified 0.0.2 e scegli la cartella del gioco base. Puoi anche indicare una cartella separata per l’aggiornamento 1.02 della stessa regione e il software di sistema ufficiale 3.74 per PS Vita, come file PUP originale o cartella di sistema verificata.

Attendi la conferma dell’importazione. RecompLauncher importa i file selezionati una sola volta durante la preparazione. Seleziona **Play** per aprire Reclassified. Se hai saltato il software di sistema, aggiungilo in Reclassified. Prepara gli shader e avvia il gioco.

Puoi aprire Reclassified.exe direttamente senza installare RecompLauncher. Se avvii il programma direttamente o scegli **Skip Easy Setup**, importa i file manualmente nella configurazione del gioco. Non devi selezionare la cartella di installazione di RecompLauncher in Reclassified.

Dopo la conferma dell’importazione, il gioco è salvato nella libreria. La copia originale non serve più per giocare. Puoi eliminare i file di origine o l’immagine del gioco che si trovano fuori dalla cartella di installazione. Conserva un backup per la reinstallazione.

Conserva l’intera installazione di Reclassified, inclusi i dati. L’avvio diretto usa `Data`, mentre l’avvio tramite [RecompLauncher](https://recomplauncher.com/sdk) usa `recompdata`. I profili non vengono trasferiti automaticamente tra le due cartelle.

L’inserimento nel catalogo di [RecompLauncher](https://recomplauncher.com/sdk) è ancora da confermare.

📄 [recomplauncher.json](../../../src/recomplauncher.json) · [src/NOTICE.txt](../../../src/NOTICE.txt)

</details>

> [!NOTE]
> **<a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> 0.0.1, la prima versione per <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64, è uscita il 31 dicembre 2026.** Puoi creare un profilo senza il gioco. Per giocare, prepara la tua copia del gioco, il software di sistema e gli shader. · [Versioni](https://github.com/VasyanVC/Reclassified/releases) · [Primi passi](Installation.md)<br>L’archivio del repository contiene il codice sorgente e la documentazione. Scarica il launcher pronto all’uso da [Releases](https://github.com/VasyanVC/Reclassified/releases).

| Da dove vuoi iniziare? | Passaggio successivo |
| --- | --- |
| 🗺️ Voglio sapere quando posso giocare | [Stato delle piattaforme](Installation.md#piattaforme) · [Ordine dei porting](ROADMAP.md#ordine-di-sviluppo-per-piattaforma) · [Cronologia dei test](../CHANGELOG.md) |
| 🎮 <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 | [Controlla i requisiti](Installation.md#requisiti) · [Identifica la tua edizione](Editions.md#cerca-una-lingua-del-gioco) · [Apri la lista di controllo](Setup.md#scegli-la-tua-copia) |
| 🐞 Ho riscontrato un problema | [Trova il sintomo](../SUPPORT.md#soluzioni-per-sintomo) · [Controlla le segnalazioni esistenti](Reports.md#cerca-una-segnalazione-esistente) · [Scegli un modulo](../SUPPORT.md#scegli-un-modulo-di-segnalazione) |

[📖 Guida del launcher](Information.md) · [🎮 Installazione](#primo-avvio) · [🎛️ Gioca](#impostazioni-del-giocatore) · [🛟 Aiuto](#risoluzione-dei-problemi) · [📊 Test](#test) · [🧩 Progetto](#documentazione-di-riferimento-del-progetto)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Argomenti correlati nel launcher</strong></summary>

Apri le informazioni nel launcher e scegli una sezione oppure usa i link qui sotto per leggere gli stessi argomenti qui.

| Sezione del launcher | Guide pratiche |
| --- | --- |
| 🚀 <a href="../../../docs/guide/it.md#01-panoramica-e-primi-passi">01 Panoramica e primi passi</a> | <a href="Installation.md">Dalla tua copia per <picture><img src="../../../docs/marks/playstationvita.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;PS Vita al primo avvio</a> · <a href="../SUPPORT.md">Assistenza</a> |
| 🖥️ <a href="../../../docs/guide/it.md#02-compatibilità-e-prestazioni">02 Compatibilità e prestazioni</a> | <a href="Performance.md">Prestazioni e utilizzo delle risorse</a> · <a href="ROADMAP.md">Piano di sviluppo</a> |
| 📦 <a href="../../../docs/guide/it.md#03-configurazione-e-avvio">03 Configurazione e avvio</a> | <a href="Editions.md">Guida alle edizioni</a> · <a href="Setup.md">Primo avvio per edizione</a> |
| 🎮 <a href="../../../docs/guide/it.md#04-impostazioni-di-gioco-su-pc">04 Impostazioni di gioco su PC</a> | <a href="PLAYER.md">Guida del giocatore</a> · <a href="Comparison.md">Test delle prestazioni e di regressione</a> |
| 🎛️ <a href="../../../docs/guide/it.md#05-pannello-e-impostazioni-in-gioco">05 Pannello e impostazioni in gioco</a> | <a href="PLAYER.md">Guida del giocatore</a> · <a href="../SUPPORT.md">Assistenza</a> |
| 👤 <a href="../../../docs/guide/it.md#06-profilo-e-progressi">06 Profilo e progressi</a> | <a href="Profiles.md">Profili, salvataggi e trofei</a> · <a href="Reports.md">Segnala un problema</a> |
| 🛠️ <a href="../../../docs/guide/it.md#07-il-mio-lavoro-sul-progetto">07 Il mio lavoro sul progetto</a> | <a href="Projects.md">Guida al progetto</a> · <a href="AI.md">Uso dell’IA</a> |
| ⚙️ <a href="../../../docs/guide/it.md#08-tecnologia-e-dati">08 Tecnologia e dati</a> | <a href="TECHNOLOGY.md">Da <picture><img src="../../../docs/marks/playstationvita.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;PS Vita a <picture><img src="../../../docs/windows-mini.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> · <a href="../SECURITY.md">Politica di sicurezza</a> |
| ⚖️ <a href="../../../docs/guide/it.md#09-diritti-e-condizioni">09 Diritti e condizioni</a> | <a href="Rights.md">Diritti e distribuzione</a> · <a href="../CONTRIBUTING.md">Feedback sulla documentazione</a> |
| 📜 <a href="../../../docs/guide/it.md#10-testi-di-licenza-e-avvisi">10 Testi di licenza e avvisi</a> | <a href="Notices.md">Avvisi sui componenti</a> · <a href="Rights.md">Diritti e distribuzione</a> |

</details>

## Primo avvio

**Versione portatile 0.0.1** · Estrai l’intero archivio in una cartella con permessi di scrittura. Avvia <code>Reclassified.exe</code> accanto alla cartella <code>App</code>. Il file ZIP del codice sorgente su <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub</a> non contiene il launcher.

📦 [Installazione](Installation.md) · 👤 [Trasferire un profilo](Profiles.md) · 🛟 [Aiuto per l’avvio](../SUPPORT.md) · [Requisiti](Installation.md#requisiti) · [Gioca è bloccato?](../SUPPORT.md#perché-il-pulsante-gioca-è-bloccato)

| Ho… | Primi passi | Poi controlla |
| --- | --- | --- |
| **Una copia per <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita** | [Requisiti](Installation.md#requisiti) · [Trova l’ID del titolo](Installation.md#1-identifica-la-tua-copia) | [Lingue del gioco](Editions.md#cerca-una-lingua-del-gioco) |
| **Una cartella, un PKG o un archivio** | [Scegli un metodo di importazione](Setup.md#metodi-di-importazione) | [Lista di controllo per edizione e versione](Setup.md#scegli-la-tua-copia) |
| **Un file di aggiornamento** | [Patch del gioco o software di sistema?](Installation.md#aggiornamenti) | [Software di sistema](Installation.md#4-configura-il-software-di-sistema) |
| **Un profilo esistente** | [Trasferire il profilo su un altro PC](Profiles.md#trasferire-il-profilo-su-un-altro-pc) | [Confronta i file ZIP](Profiles.md#verifica-il-file-zip-prima-dellimportazione) · [Verificare i progressi](Profiles.md#verificare-il-trasferimento) |

<sub>Lavori offline? [Prepara una lista di controllo personale](Setup.md#crea-ununica-lista-di-controllo) mentre hai accesso alla rete. Il flusso di lavoro usa le tue scelte e non richiede mai i file del gioco.</sub>

## Impostazioni del giocatore

**Trova un comando** · [Cerca nell’indice delle impostazioni](Settings.csv) o apri la [guida del giocatore](PLAYER.md). [Cerca nel launcher](PLAYER.md#cercare-nella-guida-del-launcher) per ricevere assistenza nella lingua selezionata.

🔎 [Cerca nel launcher](PLAYER.md#cercare-nella-guida-del-launcher) · [Schermo](PLAYER.md#schermo-frequenza-dei-fotogrammi-e-campo-visivo) · [Audio](PLAYER.md#audio-campioni-e-sincronizzazione) · [Comandi](PLAYER.md#comandi)

| Ambito | Regola | Se qualcosa non va |
| --- | --- | --- |
| 🎮 Input | [Comandi](PLAYER.md#comandi) · [Scorciatoia dell’overlay](PLAYER.md#overlay-in-gioco) | [Input doppi o simboli errati](../SUPPORT.md#input-doppi-e-indicazioni-a-schermo-che-cambiano) |
| 🖥️ Immagine | [Grafica](PLAYER.md#grafica-e-prestazioni) · [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR](PLAYER.md#amd-fsr) · [Editor dell’HUD](PLAYER.md#editor-dellhud) | [Immagine sfocata o bordi tagliati](../SUPPORT.md#verifiche-visive) |
| 🔊 Audio | [Volume](PLAYER.md#audio-e-sincronizzazione) · [Musica del menu](PLAYER.md#musica-del-menu) · [Correzione del ritardo](PLAYER.md#correzione-ritardo-audio) | [Dialoghi, filmati e interruzioni audio](../SUPPORT.md#audio-e-filmati) |
| 🏆 Progressi | [Trofei locali](Profiles.md#trofei-locali) · [Statistiche](PLAYER.md#capire-le-statistiche-mancanti) | [Progressi mancanti](Profiles.md#progressi-mancanti) |

## Risoluzione dei problemi

> [!IMPORTANT]
> **Manca un salvataggio?** Lascia intatto l’ultimo backup funzionante. [Controlla il giocatore e l’edizione](Profiles.md#progressi-mancanti) prima di importare, azzerare i progressi o iniziare una nuova partita.

- Gioca è bloccato → [Verifica i due passaggi di preparazione](../SUPPORT.md#perché-il-pulsante-gioca-è-bloccato).
- **Finestra del launcher vuota o schermo nero?** → [Scegli l’ultima finestra che hai visto](../SUPPORT.md#problemi-di-avvio-e-schermate-nere).
- **Qualcosa è andato storto** → [Scegli un sintomo](../SUPPORT.md#soluzioni-per-sintomo) · [Limiti noti](Feedback.md#limiti-noti-e-test-mancanti) · [Cerca una segnalazione esistente](Reports.md#cerca-una-segnalazione-esistente).
- **Vuoi segnalarlo?** → [Scegli un modulo di segnalazione](../SUPPORT.md#scegli-un-modulo-di-segnalazione) · [Verifica l’esito di una correzione](Reports.md#verificare-una-correzione-segnalata).
- **Hai una domanda o un'idea?** → [Scegli una discussione](Community.md#scegli-un-canale) · [Proponi una modifica](Feedback.md#proporre-un-miglioramento).

## Test

*Le verifiche del pacchetto, i [test di avvio](Editions.md#verifiche-di-avvio), le brevi prove in missione e le partite complete rispondono a domande diverse.*

| Domanda | Riscontri | Prova di persona |
| --- | --- | --- |
| **Quali edizioni sono state controllate?** | [Dati sulla compatibilità](Compatibility.csv) · [Come leggerli](Editions.md#come-leggere-i-risultati) | [Condividi il risultato del test](Community.md#condividere-il-risultato-di-una-prova-di-compatibilità) |
| **Quali prestazioni sono state misurate?** | [Risultati dei test per scenario](Performance.md#scegli-un-test) · [Dati sui fotogrammi](Campaign.csv) · [Grafico dei tempi per fotogramma](Campaign.svg) | [Confronta due prove su <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](Comparison.md#calcola-su-github) |
| **Cosa è cambiato?** | [Cronologia dei test](../CHANGELOG.md) · [Modifiche da verificare](Feedback.md#miglioramenti-recenti-da-verificare) | [Verifica se c’è una regressione](Comparison.md#quando-una-versione-presenta-una-regressione) |

## Documentazione di riferimento del progetto

- **Sviluppo** · [Piano di sviluppo](ROADMAP.md) · [Come contribuire](../CONTRIBUTING.md) · [Politica di sicurezza](../SECURITY.md)
- **Tecnologia** · [Schema di avvio](TECHNOLOGY.md#schema-di-avvio) · [Runtime e grafica](TECHNOLOGY.md#durante-il-gioco) · [Glossario](TECHNOLOGY.md#glossario)
- **Persone e strumenti** · [Sviluppatore](Projects.md#sviluppatore) · [Crediti](Projects.md#crediti) · [Bacheca dei sostenitori](Projects.md#bacheca-dei-sostenitori) · [Progetti correlati](Projects.md#come-affrontano-il-problema-gli-altri-progetti) · [Uso dell’IA](AI.md)
- **Distribuzione** · [Diritti e licenze](Rights.md) · [Avvisi sui componenti](Notices.md) · [Dati locali e accesso alla rete](TECHNOLOGY.md#dati-locali-e-accesso-alla-rete)
- **Privacy e aggiornamenti** · [Account e dati locali](../SUPPORT.md#account-privacy-e-dati-locali) · [Richieste esterne](../SUPPORT.md#aggiornamenti-download-e-siti-esterni) · [Verificare un file](../SUPPORT.md#certificati-firme-digitali-e-verifica-dei-file)

<sub>[↑ Torna al primo avvio](#primo-avvio) · [Segnala un errore nella documentazione](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml) · [Panoramica del repository](../README.md#primi-passi)</sub>
