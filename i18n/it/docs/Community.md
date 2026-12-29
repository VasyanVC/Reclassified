# Domande e segnalazioni

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Community.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Community.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Community.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Community.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Community.md) **[<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](Community.md)** [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Community.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Community.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#primi-passi) › [Tutte le guide](README.md) › [🛟 Risoluzione dei problemi](README.md#risoluzione-dei-problemi)</sub>

Controlla prima il [support](../SUPPORT.md#soluzioni-per-sintomo)o. Utilizza le [discussioni](https://github.com/VasyanVC/Reclassified/discussions) per domande e idee, o i problemi per una specifica richiesta di bug o funzionalità. · [Segnalazioni](../SUPPORT.md#scegli-un-modulo-di-segnalazione)

## Scegli un canale

| Cosa vuoi fare | Dove andare | Cosa includere |
| --- | --- | --- |
| 🗺️ Chiedere di un futuro porto | [Mappa della strada della piattaforma](ROADMAP.md#ordine-di-sviluppo-per-piattaforma) | Verifica prima lo stato. Se proponi una nuova idea, descrivi cosa vuoi fare su quel dispositivo. |
| 💬 Ottenere aiuto con la configurazione o un profilo | [Q&A](https://github.com/VasyanVC/Reclassified/discussions/categories/q-a) | Una sola domanda, la guida che hai usato e l'ultimo passo che ha funzionato |
| 💡 Confronta i possibili miglioramenti | [Idee](https://github.com/VasyanVC/Reclassified/discussions/categories/ideas) | Il giocatore ha bisogno, alternative e un trade-off |
| 📊 Condividere un layout HUD, impostazioni o una misura | [Mostra e racconta](https://github.com/VasyanVC/Reclassified/discussions/categories/show-and-tell) | Impostazioni nel testo, la scena, il risultato e qualsiasi limitazione |
| 🐞 Descrivere un fallimento o una regressione | [Segnalazioni](../SUPPORT.md#scegli-un-modulo-di-segnalazione) | Il primo fallimento, comportamento atteso e versione interessata se noto |
| 🛠️ Proporre una modifica specifica | [Richiesta di una funzionalità](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) | Un risultato concreto e un modo per verificarlo |

In Q&A, segna la risposta che ha risolto il tuo problema come risposta. Se un'idea diventa una richiesta concreta, apri un unico problema e ricollega alla discussione. Per un difetto sospetta, aggiungere nuove prove al problema esistente, se possibile. Seguire la [politica di sicurezza](../SECURITY.md) per le preoccupazioni private.

## Esempi

**Q&A** · “Come faccio a mantenere il mio preset HUD quando mi trasferisco in un altro PC?” Menzione se hai esportato il profilo e selezionato la stessa edizione. [Controllare la guida di trasferimento](Profiles.md) prima di inviare. Tenere la ZIP privata.

**Idee** · “Quali cambiamenti dovrebbero evidenziare l’anteprima del layout?” Spiegare l’attività e confrontare le opzioni prima di chiedere una specifica implementazione.

**Mostra e racconta** · “Ho confrontato Compact e Frame pacing nella stessa scena.” Elenca le due configurazioni, scala di visualizzazione e ciò che è rimasto leggibile. Per un risultato di prestazioni, seguire il [metodo di confronto](Comparison.md). Un breve test su una macchina non prevede ogni sistema.

[Controllare le proposte aperte](Feedback.md#proporre-un-miglioramento) · [Segnalare un errore](Reports.md) · [feedback linguistico](Feedback.md#segnala-un-problema-linguistico)

## Condividere un risultato di compatibilità

**[Sfoglia i risultati dei test](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+sort%3Aupdated-desc)** · [Controllare la copertura registrata](Setup.md#scegli-la-tua-copia) · [Vedere la storia del test](../CHANGELOG.md#risultati-dei-test)

Scegli la tua edizione e la versione nella guida di configurazione. Controllare prima una relazione esistente. Selezionare Condividi un risultato di prova per registrare una sessione di successo o un controllo parziale. Confermare il ID del titolo e la versione nella forma e finire il titolo suggerito con la scena o l'azione. · [Guida alla configurazione](Setup.md#scegli-la-tua-copia)

### Quale fase di prova dovrei scegliere?

Scegli il punto più lontano che hai osservato personalmente. Un breve test è utile anche se ti sei fermato a scelta.

| Cosa hai confermato? | Seleziona nel modulo | Rapporti |
| --- | --- | --- |
| Il launcher ha aperto o controllato i file | **Avvio o installazione solo** | [Ricerca](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Launcher+or+setup+only%22+sort%3Aupdated-desc) |
| La schermata del titolo o il menu del gioco è apparso | **Schermata del titolo o menu** | [Ricerca](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Title+screen+or+menus%22+sort%3Aupdated-desc) |
| Si potrebbe controllare il personaggio in una missione o in modalità | **Missione o modalità inserita** | [Ricerca](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Mission+or+mode+entered%22+sort%3Aupdated-desc) |
| Hai raggiunto la fine di una missione o modalità | **Missione o modalità completata** | [Ricerca](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Mission+or+mode+completed%22+sort%3Aupdated-desc) |
| Hai finito l'intera campagna su questa edizione e versione | **Completata la campagna** | [Ricerca](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Full+campaign+completed%22+sort%3Aupdated-desc) |
| Hai controllato una funzione separata, come un trasferimento del profilo | **Altri controlli** | [Ricerca](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Other+check%22+sort%3Aupdated-desc) |

<sub>Ogni ricerca cerca il nome del palco in rapporti di compatibilità aperti e chiusi. Aggiungi il tuo ID del titolo e versione (ad esempio, <code>PCSB00232 1.02</code>) per restringere i risultati. Una ricerca vuota significa che non sono stati trovati rapporti di corrispondenza.</sub>

*Esempio* · “Sono entrato nell’Operazione 1, mi sono spostato e mi sono fermato. Ho chiuso la sessione lì.” Scegliere Missione o modalità è entrato e dichiarare dove si è fermato.

Se un difetto ha già un filo, rispondete lì. Per segnalare un nuovo fallimento, utilizzare i moduli di bug. Le osservazioni comunitarie non modificano automaticamente la [tabella di compatibilità verificata](Compatibility.csv). · [risposta là](Reports.md#copia-un-commento-di-aggiornamento) · [forme di bug](../SUPPORT.md#scegli-un-modulo-di-segnalazione)

## Modello di segnalazione

**Scegli il formato giusto.** Utilizzare questa bozza per osservazioni. Per un confronto misurato, registrare entrambe le prove. Per informazioni private, seguire la [politica di sicurezza](../SECURITY.md). · [record entrambe le prove](Comparison.md#confronta-due-prove)

Copiare il testo, rimuovere le linee irrilevanti e rivederlo prima di condividere.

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

<sub>[↑ Torna alla risoluzione dei problemi](README.md#risoluzione-dei-problemi) · [Tutte le guide](README.md) · [Ricevere assistenza](../SUPPORT.md#soluzioni-per-sintomo)</sub>
