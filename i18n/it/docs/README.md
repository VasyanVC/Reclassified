# 🧭 Guide di Reclassified

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md) › Guide</sub>

[<img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский](../../ru/docs/README.md) · [<img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English](../../../docs/README.md) · [<img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch](../../de/docs/README.md) · [<img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français](../../fr/docs/README.md) · [<img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español](../../es/docs/README.md) · **[<img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano&nbsp;✓](README.md)** · [<img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski](../../pl/docs/README.md) · [<img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語](../../ja/docs/README.md)

> [!NOTE]
> **Non è disponibile una build pubblica.** Lo ZIP contiene documentazione e risorse del progetto. Queste istruzioni riguardano la build interna per <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. [Download e file ZIP](../SUPPORT.md#domande-frequenti)

| Da dove vuoi iniziare? | Passaggio successivo |
| --- | --- |
| 🗺️ Voglio sapere quando posso giocare | [Stato delle piattaforme](Installation.md#piattaforme) · [Ordine dei porting](ROADMAP.md#ordine-di-sviluppo-per-piattaforma) · [Cronologia dei test](../CHANGELOG.md) |
| 🎮 Ho accesso alla build per <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows | [Controlla i requisiti](Installation.md#requisiti) · [Identifica la tua edizione](Editions.md#cerca-una-lingua-del-gioco) · [Apri la lista di controllo](Setup.md#scegli-la-tua-copia) |
| 🐞 Ho riscontrato un problema | [Trova il sintomo](../SUPPORT.md#soluzioni-per-sintomo) · [Controlla le segnalazioni esistenti](Reports.md#cerca-una-segnalazione-esistente) · [Scegli un modulo](../SUPPORT.md#scegli-un-modulo-di-segnalazione) |

[📖 Guida del launcher](Information.md) · [🎮 Installazione](#primo-avvio) · [🎛️ Gioca](#impostazioni-del-giocatore) · [🛟 Aiuto](#risoluzione-dei-problemi) · [📊 Test](#test) · [🧩 Progetto](#documentazione-di-riferimento-del-progetto)

## Primo avvio

| Ho… | Primi passi | Poi controlla |
| --- | --- | --- |
| **Una copia per <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita** | [Requisiti](Installation.md#requisiti) · [Trova l’ID del titolo](Installation.md#1-identifica-la-tua-copia) | [Lingue del gioco](Editions.md#cerca-una-lingua-del-gioco) |
| **Una cartella, un PKG o un archivio** | [Scegli un metodo di importazione](Setup.md#metodi-di-importazione) | [Lista di controllo per edizione e versione](Setup.md#scegli-la-tua-copia) |
| **Un file di aggiornamento** | [Patch del gioco o software di sistema?](Installation.md#aggiornamenti) | [Verifica il PUP ufficiale](Installation.md#4-configura-il-software-di-sistema) |
| **Un profilo esistente** | [Trasferire il profilo su un altro PC](Profiles.md#trasferire-il-profilo-su-un-altro-pc) | [Confronta i file ZIP](Profiles.md#verifica-il-file-zip-prima-dellimportazione) · [Verificare i progressi](Profiles.md#verificare-il-trasferimento) |

<sub>Lavori offline? [Prepara una lista di controllo personale](Setup.md#crea-ununica-lista-di-controllo) mentre hai accesso alla rete. Il flusso di lavoro usa le tue scelte e non richiede mai i file del gioco.</sub>

## Impostazioni del giocatore

**Trova un comando** · [Cerca nell’indice delle impostazioni](Settings.csv) o apri la [guida del giocatore](PLAYER.md). [Cerca nel launcher](PLAYER.md#cercare-nella-guida-del-launcher) per ricevere assistenza nella lingua selezionata.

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

[<img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский](../../ru/docs/README.md) · [<img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English](../../../docs/README.md) · [<img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch](../../de/docs/README.md) · [<img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français](../../fr/docs/README.md) · [<img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español](../../es/docs/README.md) · **[<img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano&nbsp;✓](README.md)** · [<img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski](../../pl/docs/README.md) · [<img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語](../../ja/docs/README.md)
