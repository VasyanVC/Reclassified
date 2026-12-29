# Da PS Vita a Windows

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/TECHNOLOGY.md) **[<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](TECHNOLOGY.md)** [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/TECHNOLOGY.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#primi-passi) › [Tutte le guide](README.md) › [🧩 Documentazione di riferimento del progetto](README.md#documentazione-di-riferimento-del-progetto)</sub>

[Schema di avvio](#schema-di-avvio) · [Glossario](#glossario) · [Gioco originale](#gioco-originale) · [Crediti e progetti correlati](Projects.md#crediti)

<sub>Questa pagina descrive la versione <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows interna. Per i porti futuri, vedere la roadmap della piattaforma. · [piattaforma roadmap](ROADMAP.md#ordine-di-sviluppo-per-piattaforma)</sub>

## Schema di avvio

Lo sviluppatore traduce il codice di gioco e versioni l'eseguibile <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows prima del tempo. Il launcher seleziona un runtime che corrisponde al tuo ID del titolo e alla versione di gioco. L'obiettivo del software di sistema è 3.74 o successivo. Ogni rilascio ha bisogno di un file <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony originale verificato. Questa versione accetta Sony non modificato PUP solo per la versione 3.74. Il launcher prepara le pipeline grafiche sul tuo PC. · [target di software di sistema](Installation.md#4-configura-il-software-di-sistema)

```mermaid
flowchart TD
    subgraph Dev["Build dello sviluppatore"]
        A["Tradurre il codice di Vita in C"] --> B["Compilare per Windows x64"]
    end
    subgraph PC["Configurazione del giocatore"]
        C["Verificare il gioco e la patch"] --> D["Selezionare il runtime corrispondente"]
        D --> E["Build attuale: verificare il file PUP ufficiale della versione 3.74"]
        E --> F["Preparare le pipeline grafiche"]
        F --> G["Avviare con un profilo locale"]
    end
    B --> C
```

[Controlla la tua edizione](Setup.md) · [Leggi le tappe come tavolo](#seguire-un-avvio-passo-per-passo) · [Preparazione degli shader](#preparazione-degli-shader)

## Seguire un avvio passo per passo

| Fase | Cosa succede? | Cosa controllare |
| --- | --- | --- |
| Build dello sviluppatore | Le istruzioni del gioco sono tradotte in anticipo e compilate con il runtime. | [Componenti di costruzione](Projects.md#cosa-utilizza-reclassified) |
| Selezione dell'edizione | Il launcher coppia il ID del titolo e la versione con uno dei sei runtime confezionati. | [Otto pacchetti verificati](Editions.md) |
| Preparazione locale | I file di gioco e il software di sistema sono verificati separatamente. | [Importazione e firmware](Installation.md) |
| Preparazione grafica | Le impostazioni grafiche selezionate determinano quali linee devono essere pronte. | [Shader cache](#preparazione-degli-shader) |
| Gioco d'azzardo | Il gioco di servizi runtime chiama e presenta il lavoro di grafica. | [Tempi di cornice e memoria](Performance.md) |

## Cosa viene compilato sul mio PC?

Il launcher prepara le linee grafiche per il vostro GPU. Il codice di gioco è già stato compilato. Se la preparazione corre di nuovo dopo un aggiornamento del driver, controlla la disponibilità del paralume prima di importare il gioco di nuovo. · [prontezza di ombreggiatura](Installation.md#aggiornamenti)

| Domanda | Risposta |
| --- | --- |
| Qual è il ricompiler statico? | Lo [strumento in <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) che traduce le istruzioni <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita CPU in C. |
| Cos'è <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified? | Una porta specifica per il gioco costruita con ricompilazione statica. Il launcher seleziona un eseguibile precostruito per la tua [edizione e versione](Setup.md#scegli-la-tua-copia). |
| Posso compilare il gioco da questo repository? | Il repository contiene solo la documentazione e le risorse di progetto. Non include né l'eseguibile né un kit di versione sorgente. |

<details><summary>🔎 Esempio di lavoro · Quali cambiamenti quando installo un aggiornamento di gioco?</summary>

Considera una copia <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US con il ID del titolo PCSE00097. Il ID del titolo rimane lo stesso quando la versione di gioco cambia.

| La tua copia | Cosa seleziona il launcher | Lista di controllo |
| --- | --- | --- |
| Gioco di base solo | Il runtime per la versione PCSE00097 1.00 | [Gioco di base](Setup.md#pcse00097-100) |
| Gioco di base con l'aggiornamento 1.02 corrispondente | Il runtime <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US per la versione 1.02 | [Gioco aggiornato](Setup.md#pcse00097-102) |

Lo sviluppatore ha già compilato entrambi i runtime. Se il launcher ti chiede di preparare di nuovo gli shader, questo passo riguarda la grafica sul tuo PC. Non ricostruisce il gioco eseguibile. [Vedi come le altre edizioni condividono runtime](Editions.md#come-leggere-la-tabella).

</details>

## Prima di giocare

1. Selezione di input. Un ID del titolo e la versione identificano l'eseguibile di gioco utilizzato per un test particolare.
2. La toolchain traduce il codice <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM e Thumb in C in anticipo.
3. **La compilazione dell'host.** Un compilatore produce il codice <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 nativo. I controlli di imballaggio confrontano il risultato con l'eseguibile nel pacchetto di prova.

## Durante il gioco

[📊 Misurare i tempi per fotogramma](Performance.md#scegli-un-test) · [💡 Confronta i risultati dell'illuminazione](Performance.md#test-di-illuminazione-della-missione-1) · [🎛️ Regolare la grafica](PLAYER.md#grafica-e-prestazioni)

| Componenti | Responsabilità |
| --- | --- |
| Tempo di esecuzione | Fornisce i servizi <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita le chiamate del programma tradotto |
| Strato grafico | Maps <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM grafica lavorare per l'host GPU attraverso <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU e <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan |
| Launcher Desktop | Seleziona un profilo e gestisce le impostazioni locali |
| Menù in gioco | Esprime le impostazioni nella sessione in esecuzione e le condivide con il programma launcher |

Una compilazione di successo testa la traduzione e la toolchain. Un pacchetto di controllo conferma che i file attesi sono presenti. Un [test di lancio](Editions.md#verifiche-di-avvio) controlla il runtime selezionato, la registrazione di sessione e il ritorno al launcher. Una sessione di missione esercita input e rendering durante il gameplay. Ogni risultato risponde a una domanda diversa.

## Preparazione degli shader

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ traduce i programmi <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP supportati a <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V. Una pipeline grafica combina shader con lo stato di rendering necessario per un pareggio. Il launcher controlla le varianti preparate per il gioco selezionato e le impostazioni di rendering. Un driver o un cambio di cache può ancora fare una prima visita a una scena più lenta.

## Dati locali e accesso alla rete

| Azione | Flusso di dati |
| --- | --- |
| Cerca informazioni o visualizza il tuo profilo | L'interfaccia <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 legge i contenuti locali. |
| Gioca offline | Il profilo attivo memorizza le impostazioni, salva e i record locali sulla PC. |
| Aggiornare la scheda di supporto · [bacheca dei sostenitori](Projects.md#bacheca-dei-sostenitori) | Il launcher legge un file JSON pubblico da <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub senza autenticarsi. Conserva sul PC l’ultimo elenco valido. |
| Scarica il software di sistema | Se si sceglie Download, il launcher contatta <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony e verifica il file prima di installarlo. Puoi anche fornire il tuo PUP originale. |
| Controllare gli aggiornamenti | Questa versione legge la versione installata localmente. Con un repository di aggiornamento configurato, il launcher può controllare <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub per l'ultima versione pubblica. Il pulsante download apre il rilascio nel tuo browser. |
| Aprire una guida esterna | Il browser di sistema si collega al sito selezionato. |
| Esportare un profilo | Il launcher scrive una ZIP non crittografata alla destinazione scelta. |

Il launcher controlla l'elenco la prima volta che si apre la schermata iniziale, circa una volta all'ora mentre è visibile e quando la connessione ritorna. Se un assegno fallisce, la prima riprovazione è un minuto dopo. Ulteriori tentativi sono distanziati fino a 15 minuti di distanza. Controlla la pausa mentre la schermata iniziale è nascosta.

La copia locale contiene soprannomi, abbonamenti e importi una volta in rubli. Il launcher lascia l'elenco in cui si sta leggendo mentre si cerca o esegue una scansione di un codice QR. Chiudere il codice ingrandito e la scheda espansa per vedere un aggiornamento in sospeso.

La richiesta non include il vostro soprannome locale, i file di gioco, il profilo o i dettagli di pagamento. L'host può vedere l'indirizzo di rete e richiedere intestazioni. Una risposta mancante o non valida non blocca il gioco.

I profili locali tengono separate le impostazioni di ogni giocatore. Altri utenti <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows con accesso ai file sottostanti possono essere in grado di leggerli.

## Crediti e finalità

Versioni <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified su [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ). Vedere [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/) e [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) per le tecnologie host. Questo repository di documentazione distribuisce nessun contenuto di gioco runtime o di terze parti.

<details>
<summary>Esplora <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ per argomento</summary>

| Domanda | Documentazione <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ |
| --- | --- |
| Come fa il codice <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita a diventare un programma nativo? | [Architettura](https://github.com/TheLostPantheon/nativ/blob/main/docs/architecture.md) |
| Cosa fornisce ai servizi un gioco si aspetta dalla console? | [Tempo di esecuzione](https://github.com/TheLostPantheon/nativ/blob/main/docs/runtime.md) |
| Come fa il compilatore a tradurre programmi grafici? | [Compilatore Shader](https://github.com/TheLostPantheon/nativ/blob/main/docs/shader-compiler.md) |
| Come fa <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ a controllare i suoi risultati? | [Verifica](https://github.com/TheLostPantheon/nativ/blob/main/docs/verification.md) |

Queste guide seguono il ramo principale di <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ. Per le versioni specifiche e le edizioni testate qui, vedi la cronologia dei test [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../CHANGELOG.md#risultati-dei-test).

</details>

## Glossario

| Termine per la presentazione | Significato in questo progetto |
| --- | --- |
| AOT | Traduzione ahead-of-time e compilazione del codice di gioco prima del lancio. |
| <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM e Thumb | I set di istruzioni utilizzati dal programma originale CPU. |
| ABI | Le regole di chiamata che determinano come le funzioni ricevono argomenti e risultati di ritorno. |
| HLE | Emulazione di alto livello di un servizio di sistema necessario dal programma tradotto. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM | L'interfaccia grafica <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita utilizzata per presentare il lavoro di rendering. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP | Il formato di programma <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita GPU gestito dal percorso di traduzione. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V | Una rappresentazione intermedia per i programmi di shader utilizzati con <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. |
| ID del gioco | Un identificatore regionale come PCSE00097. Rimane lo stesso per gli aggiornamenti di gioco corrispondenti. |
| PKG e PUP | Un pacchetto di gioco o patch e un aggiornamento software di sistema, rispettivamente. |

---

[Primi passi](../README.md#primi-passi) · [Risultati Benchmark](Performance.md) · [Avvisi sui componenti](../../../docs/NOTICES.txt)

## A proposito di Reclassified

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ traduce le sue istruzioni <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM e Thumb in C prima del tempo. Un compilatore nativo poi versioni PC eseguibile. Al lancio, <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified corrisponde all'edizione selezionata per il suo runtime, controlla i file e carica il tuo profilo. È possibile giocare localmente senza installare un emulatore <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita separato o creare un account online.

**Che cosa cambia su PC.** [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) ha integrato il runtime con un launcher desktop e un overlay in-game. Utilizzare un'installazione per diversi giocatori, ognuno con i propri salvataggi, controlli, HUD e storia trofeo. Passare dal mouse al controller, spostare un elemento HUD, o confrontare il tempo della cornice prima e dopo un cambiamento grafico. È possibile controllare lo stesso profilo quando si torna al programma launcher.

<details open><summary><strong>🖥️ Da <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita a PC</strong></summary>

#### Cosa è cambiato rispetto alla versione per PlayStation Vita

<p>Su <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita si usano lo schermo, i tasti e le superfici tattili della console. Su PC le indicazioni si adattano al dispositivo di input e ai comandi assegnati.</p>

<p>I profili salvano le tue preferenze. Il pannello in sovrimpressione permette di modificare le impostazioni durante la partita. La scala dell’HUD, il campo visivo e la correzione del colore influiscono sull’immagine. Le missioni disponibili dipendono dalla versione del gioco.</p>

#### Prima di avviare il gioco

<p>Crea un profilo, controlla la lingua del menu e apri «Configura gioco». Se sono disponibili più edizioni, verifica che il codice regionale corrisponda a quello della tua copia prima di scegliere la lingua del gioco.</p>

<p>Verifica separatamente i file di gioco e il software di sistema. Se una verifica non riesce, seleziona i file corretti nella scheda corrispondente e ripeti la verifica. Poi controlla se gli shader sono pronti.</p>
</details>

## Gioco originale

[<picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Black Ops Declassified](https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified) è stato rilasciato per <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita nel 2012. Le sue brevi missioni sono state progettate per il gioco portatile. Operazioni contiene dieci missioni, Time Trials offre cinque sfide timed e Hostiles test per quanto tempo è possibile resistere alle onde successive. L'originale ha anche caratterizzato multiplayer.

La versione attuale supporta il gioco locale. [Multigiocatore](ROADMAP.md#multigiocatore) ha due possibili fasi di lancio e nessuna data confermata. Il progetto non si collega attualmente ai server di gioco ufficiali, accedi a un account online o sincronizza i trofei <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation. Vedere le [modalità originali](https://gamerliving.net/review/a-trial-in-fps-on-the-ps-vita-call-of-duty-black-ops-declassified-review/) e la lista trofeo <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita. · [Lista trofei Vita](https://www.truetrophies.com/game/call-of-duty-black-ops-declassified/trophies)

## Guida di riferimento del launcher

<details open><summary><strong>⚙️ Dalle istruzioni <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM ad un fotogramma reso</strong></summary>

#### Ricompilazione statica passo per passo

<p>L’analisi individua i confini delle funzioni e i salti tra di esse. Il processore di PS <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita supporta due codifiche delle istruzioni, <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> e Thumb. Per interpretare ogni istruzione occorre conoscerne l’indirizzo e la modalità di esecuzione.</p>

<p>Il codice C generato riproduce il funzionamento dei registri, dei flag e dei salti. Ad esempio, un salto condizionato può dipendere dai flag impostati dall’operazione precedente. La traduzione conserva questa dipendenza. Non recupera i commenti degli autori né i nomi originali delle variabili.</p>

<p>Un compilatore per PC compila in anticipo il codice C e il runtime in un programma per x64. Per questo si parla di ricompilazione statica. Non occorre tradurre di nuovo tutte le funzioni a ogni avvio del gioco. La preparazione degli shader della GPU è un processo separato.</p>

#### Memoria, chiamate di sistema e compatibilità

<p>Il runtime associa ogni indirizzo nello spazio di memoria del gioco per PS <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita a un’area di memoria del PC. Quando chiama una funzione, segue le regole che indicano dove si trovano gli argomenti e dove scrivere il risultato. Queste regole fanno parte dell’interfaccia binaria dell’applicazione (ABI).</p>

<p>I moduli tradotti gestiscono alcune chiamate. Per le altre, il runtime riproduce la funzione di sistema mediante emulazione di alto livello (HLE). Ad esempio, quando legge un file, il gioco si aspetta di ricevere i dati e il codice del risultato in un formato preciso.</p>

<p>Questo metodo combina codice già compilato ed emulazione di singoli servizi. Le funzioni e i relativi collegamenti sono pensati per un solo gioco. In un altro eseguibile possono cambiare gli indirizzi, i salti e le importazioni.</p>

#### Dalla chiamata di disegno al fotogramma

<p>La logica di gioco determina cosa mostrare e invia comandi <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM. Il livello grafico elabora i comandi e prepara le risorse per la GPU. Gli shader eseguono calcoli come la trasformazione dei vertici e la determinazione del colore dei pixel.</p>

<p>La cache consente di riutilizzare i risultati già preparati. Verificane lo stato nel launcher dopo aver cambiato la GPU o il driver. Ripetere la preparazione degli shader non implica che tu abbia perso i salvataggi.</p>
</details>

<details open><summary><strong>🎨 Traduzione <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM, preparazione shader e cache</strong></summary>

#### Ingegneria inversa e ricompilazione statica

<p>L’ingegneria inversa studia come un programma interagisce con il suo runtime. Ad esempio, il supporto per un controller dipende dal momento in cui il gioco legge gli input, dall’ordine degli stati dei pulsanti e dall’intervallo di valori degli assi.</p>

<p>La decompilazione esprime le istruzioni macchina in un linguaggio di livello superiore. I nomi, i commenti e la struttura originale del progetto possono andare perduti. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified non richiede, modifica né distribuisce i file sorgente originali dello sviluppatore.</p>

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

<p><strong>Quando ripetere la preparazione degli shader.</strong> La prontezza registra le informazioni sugli eseguibili, sull'elenco dei shader e sulla scala di rendering. Alcune voci locali includono percorsi di file, dimensioni e tempi di modifica. I conducenti possono espellere le voci della cache. Preparare gli shader sulla destinazione PC invece di copiare un record di disponibilità. Se appare un avviso di versione, aprire Grafica e selezionare <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR 3.1.6 o 2.3.4, anche se l'effetto è spento. Risparmia i tuoi cambiamenti e controlla di nuovo la disponibilità.</p>
</details>

<details open><summary><strong>🧰 Creare strumenti, font e versioni dei componenti</strong></summary>

#### Provenienza del codice e strumenti di sviluppo

<p>Build per <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Gli script <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python</a> e <a href="https://learn.microsoft.com/powershell/"><picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell</a> coordinano la preparazione e la compilazione. <a href="https://llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM</a> e <a href="https://clang.llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Clang</a> di <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a> compilano il codice nativo. L’applicazione in <a href="https://learn.microsoft.com/en-us/dotnet/csharp/">C</a># usa .<a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NET 8</a> e <a href="https://learn.microsoft.com/dotnet/desktop/winforms/"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows Forms</a>. <a href="https://developer.microsoft.com/microsoft-edge/webview2/"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> visualizza l’interfaccia locale realizzata in <a href="https://developer.mozilla.org/en-US/docs/Web/HTML"><picture><img src="../../../docs/marks/html5.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HTML</a>, <a href="https://developer.mozilla.org/en-US/docs/Web/CSS"><picture><img src="../../../docs/marks/css3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CSS</a> e <a href="https://developer.mozilla.org/en-US/docs/Web/JavaScript"><picture><img src="../../../docs/marks/javascript.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;JavaScript</a>.</p>

<p><strong>Grafica e media.</strong> Il progetto utilizza <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> e <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a> disegna sul codice shader pubblicato e tabelle di ricerca. <a href="PLAYER.md#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR</a> utilizza le informazioni provenienti da fotogrammi precedenti. La versione attuale supporta FSR 3.1.6 e 2.3.4 senza generazione di frame. L'inventario di <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> elenca anche i coefficienti di decodifica media <a href="https://github.com/FFmpeg/FFmpeg"><picture><img src="../../../docs/marks/ffmpeg.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FFmpeg</a>, <a href="https://github.com/Thealexbarney/LibAtrac9"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9</a> e <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE-VAG da <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream. Il contenuto effettivo del pacchetto dipende dalla piattaforma e dalla versione. · <a href="https://github.com/vgmstream/vgmstream">HE‑VAG</a></p>

<p><strong>Fonti e comunicazioni.</strong> Il file <a href="https://github.com/TheLostPantheon/nativ/blob/main/THIRD_PARTY.md">THIRD_PARTY.md</a> del progetto di origine elenca i contributi derivati da <a href="https://github.com/Vita3K/Vita3K"><picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K</a>, dalla banca dati degli identificatori di <a href="https://github.com/vitasdk"><picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a> e dalle librerie di supporto. <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL usa la licenza <a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a> e <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9 la licenza <a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a>. Per ogni componente consulta la versione, le condizioni e il testo degli avvisi applicabili.</p>

#### Caratteri del launcher, dell’HUD e dei pulsanti

<p><a href="https://fonts.google.com/specimen/Onest"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest</a><strong>.</strong> L’interfaccia principale usa il carattere variabile Onest incorporato nel launcher. Alcuni overlay usano la stessa famiglia di caratteri. Le etichette dei tasti usano un insieme di glifi ricavato da Onest. © 2021 The Onest Project Authors. <a href="https://openfontlicense.org/open-font-license-official-text/"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1</a>.</p>

<p><strong>Caratteri di sistema.</strong> Gli identificativi delle edizioni e alcuni valori numerici usano caratteri a larghezza fissa, tra cui <a href="https://learn.microsoft.com/en-us/typography/font-list/consolas"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Consolas</a> se disponibile. Le alternative per l’interfaccia includono <a href="https://learn.microsoft.com/en-us/typography/font-list/segoe-ui"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Segoe UI</a> e un carattere generico senza grazie. <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows può fornire i glifi mancanti. Fare riferimento a un carattere installato non dà il diritto di ridistribuirne il file.</p>

<p><a href="https://github.com/googlefonts/roboto-3-classic"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed</a> e <a href="https://github.com/Outfitio/Outfit-Fonts"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit</a>. L’albero dei sorgenti include <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed con caratteri latini e cirillici per l’interfaccia nativa e <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit tra le risorse del marchio. La loro presenza non implica che vengano usati in ogni schermata. © 2011 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Project Authors. © 2021 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit Project Authors. Entrambi i caratteri sono distribuiti con licenza <picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1.</p>

<p><strong>Interfaccia del gioco originale.</strong> Per alcuni esempi dell’HUD lo strumento di compilazione legge i contorni e le larghezze di avanzamento dei glifi dalla risorsa fonts.gfx del gioco, con il nome interno <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Helvetica Medium Condensed. Questa risorsa non è coperta dalle licenze aperte dei caratteri del launcher. L’uso e la pubblicazione degli esempi richiedono una verifica separata.</p>

#### Versioni e condizioni d’uso dei componenti

<p><strong>Strumenti di compilazione.</strong> La toolchain <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a> comprende <a href="https://llvm.org/">LLVM</a>/Clang, <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python 3.14</a> e <a href="https://github.com/libffi/libffi"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;libffi</a>. Qui sono riportati gli avvisi dei relativi pacchetti di sviluppo, inclusa la licenza <a href="https://www.apache.org/licenses/LICENSE-2.0"><picture><img src="../../../docs/marks/apache.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apache 2.0</a> con le eccezioni di <picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM. Per eseguire l’applicazione compilata non occorre installare separatamente questi strumenti di sviluppo.</p>

<p>Interfaccia del launcher per <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. La versione x64 utilizza <a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft.NET</a> 8.0.34 e <a href="https://developer.microsoft.com/microsoft-edge/webview2/">Microsoft Edge <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> SDK 1.0.4370.26. La SDK collega la shell all'interfaccia. Gli aggiornamenti <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution">WebView2 Runtime</a> installati separatamente e possono avere una versione diversa. Vedere le note dei componenti per le versioni e i testi di licenza. · <a href="Notices.md">avvisi sui componenti</a></p>

<p><a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> © 1999–2026 <a href="https://www.7-zip.org/license.txt">Igor Pavlov</a>. Questo avviso riguarda il programma di compressione esterno 7-Zip 26.05. Gran parte del codice è soggetta alla <a href="https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html"><picture><img src="../../../docs/marks/gnu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GNU LGPL</a> e alcune parti alla licenza <a href="https://opensource.org/license/bsd-3-clause"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;BSD 3-Clause</a>. Ad alcune parti del codice si applica la restrizione di <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;un<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR, che limita anche lo sviluppo di un compressore compatibile con RAR. Se hai installato una versione diversa, consulta il relativo file License.txt.</p>

<p><strong>Immagini, compressione e audio.</strong> L’albero dei sorgenti include <a href="https://github.com/nothings/stb"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image</a> e <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image_write per la lettura e la scrittura delle immagini, con la possibilità di scegliere tra la licenza <a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a> e l’alternativa di pubblico dominio. L’avviso di <a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a> 1.3.1 riporta le condizioni di Jean-loup Gailly e Mark Adler. I coefficienti <a href="https://github.com/vgmstream/vgmstream"><picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE-VAG</a> di <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream sono utilizzati con licenza <a href="https://opensource.org/license/isc"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ISC</a>.</p>
</details>

---

<sub>[↑ Torna alla documentazione di riferimento del progetto](README.md#documentazione-di-riferimento-del-progetto) · [Tutte le guide](README.md) · [Ricevere assistenza](../SUPPORT.md#soluzioni-per-sintomo)</sub>
