# Domande e segnalazioni

[<img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский](../../ru/docs/Community.md) · [<img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English](../../../docs/Community.md) · [<img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch](../../de/docs/Community.md) · [<img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français](../../fr/docs/Community.md) · [<img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español](../../es/docs/Community.md) · **[<img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano&nbsp;✓](Community.md)** · [<img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski](../../pl/docs/Community.md) · [<img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語](../../ja/docs/Community.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#primi-passi) › [Tutte le guide](README.md) › [🛟 Risoluzione dei problemi](README.md#risoluzione-dei-problemi)</sub>

Consulta prima l’[assistenza](../SUPPORT.md#soluzioni-per-sintomo). Usa [Discussions](https://github.com/VasyanVC/Reclassified/discussions) per le domande e le idee o [Issues](../SUPPORT.md#scegli-un-modulo-di-segnalazione) per un bug specifico o una richiesta di funzionalità.

## Scegli un canale

| Cosa vuoi fare | Dove andare | Cosa includere |
| --- | --- | --- |
| 🗺️ Chiedere informazioni su un futuro porting | [Piano di sviluppo per piattaforma](ROADMAP.md#ordine-di-sviluppo-per-piattaforma) | Verifica prima lo stato. Se proponi una nuova idea, descrivi cosa vuoi fare su quel dispositivo. |
| 💬 Ricevere assistenza per la configurazione o un profilo | [Q&A](https://github.com/VasyanVC/Reclassified/discussions/categories/q-a) | Una sola domanda, la guida usata e l’ultimo passaggio riuscito |
| 💡 Confrontare possibili miglioramenti | [Ideas](https://github.com/VasyanVC/Reclassified/discussions/categories/ideas) | L’esigenza del giocatore, le alternative e un compromesso da valutare |
| 📊 Condividere un layout dell’HUD, le impostazioni o una misurazione | [Show and tell](https://github.com/VasyanVC/Reclassified/discussions/categories/show-and-tell) | Impostazioni in formato testuale, scena, risultato ed eventuali limiti |
| 🐞 Descrivere un malfunzionamento o una regressione | [Issues](../SUPPORT.md#scegli-un-modulo-di-segnalazione) | Primo errore, comportamento previsto e build interessata, se nota |
| 🛠️ Proporre una modifica specifica | [Richiesta di una funzionalità](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) | Un risultato concreto e un modo per verificarlo |

In Q&A contrassegna come risposta il messaggio che ha risolto il problema. Se un’idea diventa una richiesta concreta, apri una sola segnalazione e inserisci il link alla discussione. Se sospetti un difetto, aggiungi quando possibile i nuovi riscontri alla segnalazione esistente. Per le questioni riservate segui la [politica di sicurezza](../SECURITY.md).

## Esempi

**Q&A** · “Come posso mantenere la preimpostazione dell’HUD quando passo a un altro PC?” Specifica se hai esportato il profilo e selezionato la stessa edizione. [Consulta la guida al trasferimento](Profiles.md) prima di pubblicare il messaggio. Non condividere lo ZIP.

**Ideas** · “Quali modifiche dovrebbe evidenziare l’anteprima di un layout?” Spiega cosa vuoi fare e confronta le opzioni prima di chiedere un’implementazione specifica.

**Show and tell** · “Ho confrontato Compatto e Cadenza dei fotogrammi nella stessa scena.” Indica le due configurazioni, la scala dello schermo e quali elementi sono rimasti leggibili. Per i risultati sulle prestazioni segui il [metodo di confronto](Comparison.md). Un test breve su un solo computer non permette di prevedere i risultati su tutti i sistemi.

[Consulta le proposte aperte](Feedback.md#proporre-un-miglioramento) · [Segnalare un errore](Reports.md) · [Osservazioni sulla lingua](Feedback.md#segnala-un-problema-linguistico)

## Condividere il risultato di una prova di compatibilità

**[Sfoglia i risultati dei test](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+sort%3Aupdated-desc)** · [Verifica cosa è stato testato](Setup.md#scegli-la-tua-copia) · [Consulta la cronologia dei test](../CHANGELOG.md#risultati-dei-test)

Scegli edizione e versione nella [guida alla configurazione](Setup.md#scegli-la-tua-copia). Prima controlla se esiste già una segnalazione. Seleziona «Condividi il risultato del test» per documentare una sessione riuscita o una verifica parziale. Conferma l’ID del titolo e la versione nel modulo e completa il titolo suggerito con la scena o l’azione.

### Quale fase del test devo scegliere?

Scegli il punto più avanzato che hai osservato di persona. Anche un test breve è utile, persino se hai scelto tu di interromperlo.

| Cosa hai verificato | Seleziona nel modulo | Segnalazioni |
| --- | --- | --- |
| Il launcher si è aperto o ha verificato i file | **Launcher or setup only** | [Cerca](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Launcher+or+setup+only%22+sort%3Aupdated-desc) |
| È comparsa la schermata del titolo o un menu del gioco | **Title screen or menus** | [Cerca](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Title+screen+or+menus%22+sort%3Aupdated-desc) |
| Hai potuto controllare il personaggio in una missione o modalità | **Mission or mode entered** | [Cerca](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Mission+or+mode+entered%22+sort%3Aupdated-desc) |
| Hai raggiunto la fine di una missione o modalità | **Mission or mode completed** | [Cerca](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Mission+or+mode+completed%22+sort%3Aupdated-desc) |
| Hai completato l’intera campagna con questa edizione e versione | **Full campaign completed** | [Cerca](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Full+campaign+completed%22+sort%3Aupdated-desc) |
| Hai verificato una funzione specifica, ad esempio il trasferimento di un profilo | **Other check** | [Cerca](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Other+check%22+sort%3Aupdated-desc) |

<sub>Ogni ricerca individua il nome della fase nelle segnalazioni di compatibilità aperte e chiuse. Per restringere i risultati aggiungi l’ID del titolo e la versione, ad esempio <code>PCSB00232 1.02</code>. Se non compaiono risultati, non sono state trovate segnalazioni corrispondenti.</sub>

*Esempio* · “Ho avviato l’operazione 1, mi sono mosso e ho messo il gioco in pausa. Ho terminato la sessione lì.” Scegli Mission or mode entered e indica dove ti sei fermato.

Se esiste già una discussione sul difetto, [rispondi lì](Reports.md#copia-un-commento-di-aggiornamento). Per un nuovo problema usa i [moduli per i bug](../SUPPORT.md#scegli-un-modulo-di-segnalazione). Le osservazioni della comunità non modificano automaticamente la [tabella di compatibilità verificata](Compatibility.csv).

## Modello di segnalazione

**Scegli il formato giusto.** Usa questa bozza per le osservazioni. Se confronti misurazioni, [documenta entrambe le prove](Comparison.md#confronta-due-prove). Per le informazioni riservate segui la [politica di sicurezza](../SECURITY.md).

Copia il testo, elimina le righe non pertinenti e rileggilo prima di condividerlo.

```text
Build e ID del titolo / versione
Sistema operativo, CPU, GPU, RAM, driver
Scena, comandi e impostazioni
Fase più avanzata raggiunta e motivo della conclusione del test
Ultime azioni o passaggi per riprodurre il problema
Risultato previsto e risultato effettivo
Numero di ripetizioni, FPS e tempo per fotogramma
```

Escludi file di gioco, aggiornamenti, chiavi, firmware, dump di memoria, codice tradotto, archivi dei salvataggi e percorsi personali. Controlla se negli angoli delle schermate compaiono notifiche o nomi degli account.

---

[Primi passi](../README.md#primi-passi) · [Linee guida per contribuire](../CONTRIBUTING.md) · [Politica di sicurezza](../SECURITY.md)

---

<sub>[↑ Torna a 🛟 Risoluzione dei problemi](README.md#risoluzione-dei-problemi) · [Tutte le guide](README.md) · [Ricevere assistenza](../SUPPORT.md#soluzioni-per-sintomo)</sub>

[<img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский](../../ru/docs/Community.md) · [<img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English](../../../docs/Community.md) · [<img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch](../../de/docs/Community.md) · [<img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français](../../fr/docs/Community.md) · [<img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español](../../es/docs/Community.md) · **[<img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano&nbsp;✓](Community.md)** · [<img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski](../../pl/docs/Community.md) · [<img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語](../../ja/docs/Community.md)
