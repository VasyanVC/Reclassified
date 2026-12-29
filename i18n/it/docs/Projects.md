# Guida al progetto

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Projects.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Projects.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Projects.md) [<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](../../fr/docs/Projects.md) [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Projects.md) **[<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](Projects.md)** [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Projects.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Projects.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#primi-passi) › [Tutte le guide](README.md) › [🧩 Documentazione di riferimento del progetto](README.md#documentazione-di-riferimento-del-progetto)</sub>

[🧩 Avvisi sui componenti](Notices.md) · [📜 Licensing](Rights.md) · [👥 Crediti](#crediti) · [Con l’aiuto dell’IA](AI.md)

## Cosa utilizza Reclassified

| Progetto | Role |
| --- | --- |
| [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) | Traduzione statica e il runtime che fornisce i servizi <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita utilizzati da questo gioco. |
| [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM](https://github.com/llvm/llvm-project) e [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw](https://github.com/mstorsjo/llvm-mingw) | Compili il C generato e il runtime host per <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. |
| [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK) | [Ricostruzione <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR](PLAYER.md#amd-fsr) e affilatura <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS nel menu grafico. |
| [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://github.com/libsdl-org/SDL) e [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) | Finestra, dispositivo e integrazione grafica sull'attuale obiettivo PC. |

Vedi le note dei componenti per i dettagli delle licenze. Il progetto è mantenuto in modo indipendente da [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC). · [avvisi sui componenti](../../../docs/NOTICES.txt)

## Come affrontano il problema gli altri progetti

Questi riferimenti descrivono altre implementazioni. Elencando un progetto qui non implica codice condiviso, compatibilità, approvazione o affiliazione.

| Domanda | Altre letture |
| --- | --- |
| Come funziona un flusso di controllo della maniglia ricompiler statico? | Traduzione del documento [<picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp](https://github.com/N64Recomp/N64Recomp) e [<picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenonRecomp](https://github.com/hedge-dev/XenonRecomp) per diversi processori. |
| Come fanno i porti di gioco ad utilizzare questi strumenti? | [<picture><img src="../../../docs/marks/zelda64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Zelda64Recomp](https://github.com/Zelda64Recomp/Zelda64Recomp) utilizza <picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp. [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NocturneRecomp](https://github.com/birabittoh/NocturneRecomp) utilizza il <picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK. |
| Perché un programma tradotto ha bisogno di un runtime? | [<picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64ModernRuntime](https://github.com/N64Recomp/N64ModernRuntime) e [<picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK](https://github.com/rexglue/rexglue-sdk) illustrano l'integrazione di runtime e piattaforme. |
| Perché gestire i programmi GPU separatamente? | [<picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenosRecomp](https://github.com/hedge-dev/XenosRecomp) documenta uno strumento di traduzione grafica per <picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified utilizza il percorso grafico <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita. |
| Cosa fa un documento di progetto <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita specifico per il gioco? | [<picture><img src="../../../docs/marks/ssdelta.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ss-delta](https://github.com/vita-recomps/ss-delta), [<picture><img src="../../../docs/marks/vita-recomps.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;utakata](https://github.com/vita-recomps/utakata) e [<picture><img src="../../../docs/marks/psnova.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Phantasy Star Nova Recomp](https://github.com/aggc01/phantasy-star-nova-recomp) descrivono la loro configurazione, controlli e stato. Seguire la guida di installazione [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](Installation.md) per questo gioco. |
| Come fa un emulatore multi-titolo a segnalare la compatibilità? | [<picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K](https://github.com/Vita3K/Vita3K), [<picture><img src="../../../docs/marks/pcsx2.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PCSX2](https://github.com/PCSX2/pcsx2) e [<picture><img src="../../../docs/marks/rpcs3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RPCS3](https://github.com/RPCS3/rpcs3) organizzano il supporto intorno a diversi giochi e sistemi. |
| Dove posso esplorare strumenti di analisi e progetti di conservazione? | [<picture><img src="../../../docs/marks/ghidra.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ghidra](https://github.com/NationalSecurityAgency/ghidra) fornisce strumenti di reverse-engineering. Impressionante Game Decompilations e impressionante Decomp Games indice progetti indipendenti. · [Decompilazioni di gioco impressionante](https://github.com/CharlotteCross1998/awesome-game-decompilations) · [Giochi di Decomp impressionante](https://github.com/SubmitGame/awesome-decomp-games) |

## Confronto tra approcci

La **ricompilazione statica** traduce le istruzioni della macchina prima del gioco. La decompilazione recupera una rappresentazione di livello superiore per l'analisi. L'emulazione fornisce un comportamento atteso dall'ambiente hardware o software originale. Un progetto può combinare queste tecniche. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified esegue la logica del gioco tradotto insieme alle implementazioni dei servizi di sistema che il gioco utilizza.

[Torna al README](../README.md#primi-passi) · [Leggi la guida tecnica](TECHNOLOGY.md)

<details open><summary><strong>🔎 Altri progetti studiati durante lo sviluppo</strong></summary>

#### Progetti esaminati e relative differenze

<p><strong>Ricompilazione statica.</strong> La documentazione di <a href="https://github.com/N64Recomp/N64Recomp"><picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp</a>, <a href="https://github.com/hedge-dev/XenonRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenonRecomp</a>, <a href="https://github.com/hedge-dev/XenosRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenosRecomp</a>, <a href="https://github.com/rexglue/rexglue-sdk"><picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue</a> e <a href="https://github.com/andrewrk/jamulator"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;jamulator</a> illustra diversi metodi per tradurre il codice macchina, elaborare gli shader ed eseguire programmi su piattaforme diverse e con vari formati di dati.</p>

<p><strong>Dati forniti dall'utente.</strong> <a href="https://github.com/Zelda64Recomp/Zelda64Recomp"><picture><img src="../../../docs/marks/zelda64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Zelda64Recomp</a>, <a href="https://github.com/hedge-dev/UnleashedRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;UnleashedRecomp</a> e <a href="https://github.com/HarbourMasters/Shipwright"><picture><img src="../../../docs/marks/harbourmasters.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ship of Harkinian</a> spiegano che occorre fornire una copia compatibile del gioco. <a href="https://github.com/OpenMW/openmw"><picture><img src="../../../docs/marks/openmw.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenMW</a> e <a href="https://github.com/scummvm/scummvm"><picture><img src="../../../docs/marks/scummvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ScummV</a>M descrivono come fornire i dati di gioco. Sono esempi utili per documentare la configurazione iniziale. Ogni distribuzione richiede un proprio inventario.</p>

<p><strong>Significato di questi riferimenti.</strong> La consultazione della documentazione di altri progetti non implica l’integrazione del loro codice, una collaborazione o l’estensione delle loro licenze a <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified. Le dipendenze effettivamente utilizzate sono indicate a parte. Le esclusioni di risorse dichiarate da ogni progetto riguardano solo il relativo pacchetto.</p>

#### Ricompilatori e SDK esaminati

<p><a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> e <a href="https://github.com/sp00nznet/vitarecomp"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaRecomp</a>. Questa versione si basa su <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ. Il progetto indipendente <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;sp00nznet/vitarecomp descrive l’analisi dei binari, la traduzione da <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> a C e le librerie di runtime. Nomi simili di strumenti in repository diversi non dimostrano la provenienza dei file. I crediti si riferiscono alle fonti effettivamente utilizzate.</p>

<p><a href="https://github.com/rexglue/rexglue-sdk"><picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK</a> e <a href="https://github.com/zonehammer/conan-recomp"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Conan Recompiled</a>. <picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue documenta gli strumenti e il supporto in fase di esecuzione per i progetti <a href="https://www.xbox.com/"><picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360</a> e riconosce il contributo di <a href="https://github.com/xenia-project/xenia"><picture><img src="../../../docs/marks/xenia-project.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xenia</a>. <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Conan Recompiled descrive la traduzione del codice <picture><img src="../../../docs/marks/chip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerPC in C++ per <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 e distingue la licenza del proprio codice da quelle delle dipendenze. Entrambi i progetti sono stati esaminati come esempi di architettura e attribuzione.</p>

<p><a href="https://github.com/vitasdk"><picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a> e librerie di supporto. I file di intestazione, gli identificatori di funzione e i programmi di esempio hanno scopi diversi. <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ cita il database degli identificatori di <picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK come fonte per associare gli ID numerici ai nomi. Ciò non conferisce diritti sull’implementazione del software di sistema del fornitore.</p>
</details>

## Sviluppatore

Sono [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC), uno sviluppatore indipendente. Vivo nella Federazione <picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt="Flag of Russia"/></picture>&nbsp;Russa / Repubblica di <picture><img src="../../../docs/marks/crimea.svg" width="20" height="23" align="absmiddle" alt="Coat of arms of Crimea"/></picture>&nbsp;Crimea / Eroe Città di <picture><img src="../../../docs/marks/sevastopol.svg" width="19" height="23" align="absmiddle" alt="Coat of arms of Sevastopol"/></picture>&nbsp;Sevastopol. Ho tra i 20 e i 35 anni. Mi sono formata come economista e specialista della finanza. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified è il mio primo progetto. Voglio che la gente sia in grado di giocare i giochi che amano indipendentemente dalla piattaforma originale. Ecco perché sostengo lo sviluppo aperto che aiuta a mantenere i giochi accessibili. Lavoro sulla porta <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, disegnare il launcher e rivedere le modifiche prima di ogni versione.

Rispetto il [diritto d'autore](Rights.md#condivisione-e-attribuzione). Per me, questo significa usare il materiale legalmente, accreditare i creatori e rispettare i termini di licenza. Rendere i giochi più accessibili non giustifica mai violare i diritti dei loro creatori.

Gestisco questo progetto non commerciale in modo indipendente. Uso gli [strumenti AI](AI.md#strumenti-di-ia-per-lo-sviluppo), impostare gli obiettivi, rivedere i risultati e decidere quali modifiche includere. Organizzo di pubblicare versioni su <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub quando sono pronti per la distribuzione. Il supporto su <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty è facoltativo.

[La mia pagina <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty](https://boosty.to/vasyanvc) · [Bacheca dei sostenitori](#bacheca-dei-sostenitori) · [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified su <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](https://github.com/VasyanVC/Reclassified)

## Crediti

| Progetto o strumento | Ruolo in <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified | Profili <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub |
| --- | --- | --- |
| [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md) | Direzione del progetto, adattamento del gioco, launcher, interfaccia e test | [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) |
| [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) | Ricompiler statico e runtime | [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon](https://github.com/TheLostPantheon) · [Contributori](#collaboratori-di-project-nativ) |
| <picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [GLM](https://docs.z.ai/guides/overview/overview) via <picture><img src="../../../docs/zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [ZCode](https://zcode.z.ai/en) | implementazione core, architettura e confini dei moduli | [<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Z.ai](https://github.com/zai-org) |
| <picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [DeepSeek](https://www.deepseek.com/) via <picture><img src="../../../docs/opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [OpenCode](https://opencode.ai/docs/) | Assistenza primaria con test, correzioni di bug, prestazioni, integrazione delle caratteristiche e progettazione dell'interfaccia | <picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [DeepSeek](https://github.com/deepseek-ai) |
| <picture><img src="../../../docs/chatgpt-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [ChatGPT](https://chatgpt.com/) (<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [Codex](https://openai.com/codex/)) | Ulteriori aiuti a rivedere i registri delle versioni, fare correzioni mirate e controllare le prestazioni, i flussi di lavoro e l'interfaccia per le regressioni | [<picture><img src="../../../docs/marks/openai.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenAI](https://github.com/openai) · [Repository di <picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex](https://github.com/openai/codex) |

<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC mantiene <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified e prende decisioni di rilascio. Le ultime tre voci sono strumenti di sviluppo. Giocare non richiede nessun account AI o chiave API. [Come AI è stato utilizzato](AI.md#strumenti-e-responsabilità)

<details><summary>Esplora il lavoro dietro questi crediti</summary>

| Cos'e' cambiato? | Storia di <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub |
| --- | --- |
| Panoramica e stato del progetto | [Revisione README](https://github.com/VasyanVC/Reclassified/commits/main/README.md) |
| Risultati misurati | [Revisioni della guida alle prestazioni](https://github.com/VasyanVC/Reclassified/commits/main/docs/Performance.md) |
| Autorizzazione e riconoscimento | [Revisioni del credito](https://github.com/VasyanVC/Reclassified/commits/main/docs/Projects.md) |
| Ricompiler a monte e runtime | [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ commette](https://github.com/TheLostPantheon/nativ/commits/main/) |

I primi tre link tracciano la documentazione di questo repository. Una modifica a monte può richiedere tempo per raggiungere una versione <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified.

</details>

### Collaboratori di Project Nativ

[<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon](https://github.com/TheLostPantheon) sviluppa <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ. La sua lista di contributori accredita anche le seguenti persone per il codice, la ricerca o le idee utilizzate a monte. · [lista dei contributori](https://github.com/TheLostPantheon/nativ/blob/main/CONTRIBUTORS.md)

- [Tzeentchnet](https://github.com/Tzeentchnet) — report del firmware <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, documentazione della versione e analisi grafica.
- [Luufen](https://github.com/Luufen) — caching versione runtime, decodifica audio e gestione delle istruzioni.
- [Ecstatic-Magician](https://github.com/Ecstatic-Magician) — supporto per texture palettizzate.
- [nckstwrt](https://github.com/nckstwrt) — una correzione per le letture in coda dopo la decompressione.

[Revisione delle fonti di energia](https://github.com/TheLostPantheon/nativ/blob/b8364cdc9f6a404264634172a8a268f2abb6da9e/CONTRIBUTORS.md) · [Avviso di licenza <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ](../../../docs/NOTICES.txt#L30) · [Suggerisci una correzione di credito](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml)

### Storia del progetto

<details open><summary><strong>👥 ruoli di sviluppo nelle parole dell'autore</strong></summary>

<p><a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a></p>

<p><strong>Project Creator</strong> — Definisco la visione del progetto e decido quali caratteristiche originali conservare su PC.</p>

<p><strong>Game Producer</strong> — Pianifico le tappe del progetto, stabilisco le priorità in base ai commenti dei giocatori e decido quali modifiche includere in ogni aggiornamento.</p>

<p><strong>Visual Designer</strong> — Progetto l’identità visiva, i loghi, la tipografia e le animazioni delle finestre.</p>

<p><strong>UI/UX Designer</strong> — Progetto la navigazione, la ricerca e i pannelli delle impostazioni che si adattano alle dimensioni della finestra.</p>

<p><strong>UI Programmer</strong> — Implemento le transizioni tra pannelli, la navigazione tra gli elementi dell’interfaccia tramite controller e il salvataggio delle impostazioni tra le sessioni.</p>

<p><strong>Launcher Developer</strong> — Sviluppo la configurazione iniziale, la verifica delle edizioni, la banca dati e la migrazione dei profili.</p>

<p><strong>Tools Engineer</strong> — Sviluppo strumenti per confrontare i fotogrammi, verificare le risorse e diagnosticare problemi nelle build.</p>

<p><strong>HUD Programmer</strong> — Sviluppo l’editor dell’HUD e regolo la scala, i punti di ancoraggio e l’allineamento di contatori, indicazioni e icone dei pulsanti.</p>

<p><strong>PC Port Engineer</strong> — Integro il runtime di <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ con il launcher e adatto l’avvio del gioco a <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64.</p>

<p><strong>Graphics Programmer</strong> — Implemento i controlli per la risoluzione di rendering e il campo visivo, oltre alle anteprime per confrontare l’immagine prima e dopo le modifiche.</p>

<p><strong>Rendering Engineer</strong> — Verifico i fotogrammi prodotti da <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan, il rendering delle ombre e la composizione dell’HUD a diverse risoluzioni.</p>

<p><strong>Technical Artist</strong> — Confronto illuminazione, colore e luminosità con le registrazioni del gioco originale e regolo la gamma e il dettaglio delle ombre.</p>

<p><strong>Shader Programmer</strong> — Adatto l’elaborazione delle immagini negli shader e verifico l’antialiasing, la nitidezza e la correzione del colore nelle scene in movimento.</p>

<p><strong>Performance Engineer</strong> — Analizzo i tempi dei singoli fotogrammi, ottimizzo la preparazione degli shader e configuro il monitoraggio delle prestazioni.</p>

<p><strong>Input Programmer</strong> — Implemento i comandi per mouse, tastiera e controller, la riassegnazione delle azioni e la vibrazione.</p>

<p><strong>Gameplay Programmer</strong> — Implemento i comandi per cambiare postura, le opzioni di allenamento e i modificatori di gioco integrati.</p>

<p><strong>Systems Designer</strong> — Definisco in che modo le impostazioni di allenamento influiscono sui progressi e quali risultati vengono salvati nel profilo del giocatore.</p>

<p><strong>Audio Programmer</strong> — Implemento controlli del volume separati per dialoghi, musica ed effetti e aggiungo anteprime audio al menu.</p>

<p><strong>Localization Specialist</strong> — Traduco i testi del launcher e verifico che rientrino nello spazio disponibile nei menu e nelle indicazioni a schermo.</p>

<p><strong>Technical Writer</strong> — Scrivo guide alla configurazione e al recupero dei profili, descrizioni delle impostazioni e note sulle licenze.</p>

<p><strong>QA Tester</strong> — Provo le modalità Operazioni, Prove a tempo e Ostili. Riproduco i problemi segnalati e verifico le correzioni.</p>

<p><strong>QA Automation Engineer</strong> — Automatizzo i test del launcher in diverse lingue e con varie dimensioni della finestra e riproduco i fotogrammi registrati per individuare regressioni.</p>

<p><strong>Build Engineer</strong> — Compilo il runtime e il launcher per <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 e verifico il contenuto del pacchetto e gli hash dei file.</p>

<p>Il team <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> ha sviluppato la tecnologia di ricompilazione statica sottostante. Vedere Diritti e termini per il gioco originale e i crediti patrimoniali. · <a href="Rights.md#crediti-diritti-e-licenze">Diritti e condizioni</a></p>
</details>

<picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty: Black Ops Declassified per <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita © 2012 <picture><img src="../../../docs/marks/activision.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Activision Publishing, Inc.

### Librerie e risorse grafiche

- [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/), [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) e [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM](https://llvm.org/) — grafica host, piattaforma e tecnologie di compilazione.

[<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Monocypher](https://github.com/LoupVaillant/Monocypher) · [<picture><img src="../../../docs/marks/kenney.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Kenney](https://kenney.nl/assets/input-prompts) · [<picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK](https://vitasdk.org/) · [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL Gamepad](https://wiki.libsdl.org/SDL3/SDL_GamepadType)

Caro ImGui ([ocornut](https://github.com/ocornut)) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Dear ImGui](https://github.com/ocornut/imgui) · [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw](https://github.com/mstorsjo/llvm-mingw) ([mstorsjo](https://github.com/mstorsjo)) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9](https://github.com/Thealexbarney/LibAtrac9) ([Thealexbarney](https://github.com/Thealexbarney)) · [<picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA](https://github.com/iryoku/smaa) ([iryoku](https://github.com/iryoku)) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image](https://github.com/nothings/stb) ([niente](https://github.com/nothings))

[Testi di licenza e avvisi dei componenti](../../../docs/NOTICES.txt)

<details open><summary><strong>🧭 Obiettivi del progetto, manutenzione e sostegno volontario</strong></summary>

#### Obiettivi e distribuzione del progetto

<p><strong>Scopo.</strong> Usa il launcher per preparare i file, scegliere un profilo e avviare il gioco con le impostazioni salvate. Se più persone usano lo stesso PC, crea profili separati per consentire a ciascuna di avere i propri salvataggi e comandi.</p>

<p><strong>Termini di distribuzione.</strong> L’uso, la modifica e la distribuzione di ciascun componente sono regolati dalla relativa licenza. La distribuzione gratuita di <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified non impone ulteriori restrizioni ai diritti concessi da tali licenze.</p>

<p>Questa build esegue solo <a href="https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified"><picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty®: Black Ops Declassified</a>. Il launcher sceglie il runtime in base all’edizione e alla versione del gioco. Il runtime confronta gli hash <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a> dei componenti richiesti con i valori noti. Rinominare un altro gioco non ne modifica gli hash. Se i valori non coincidono, l’avvio viene bloccato.</p>

#### Manutenzione e aggiornamenti del progetto

<p><strong>Il ruolo dell’autore.</strong> <a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a> cura l’adattamento del gioco, l’interfaccia del launcher e l’integrazione con le impostazioni di <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified si basa su <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>. Ogni progetto decide autonomamente quali versioni pubblicare e quando.</p>

<p><strong>Differenze di versione.</strong> I comandi, la disposizione dell’HUD, le opzioni grafiche e la preparazione dei dati possono variare rispetto al gioco originale e ad altre build di <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ. Le istruzioni per altre build possono fare riferimento a cartelle, comandi o formati di configurazione diversi.</p>

<p><strong>Pubblicazione delle versioni.</strong> L'autore <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified seleziona le modifiche, verifica la compatibilità e decide quando pubblicare. Le modifiche a monte non vengono incorporate automaticamente. Prima di aggiornare, controlla la versione installata nel menu del profilo, legge le note di rilascio ed esporta il tuo profilo. Gli aggiornamenti del launcher e le patch di gioco sono distribuiti separatamente.</p>

#### Sostegno volontario all’autore

<p>Il supporto è facoltativo. Visita <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> nel tuo browser per abbonarti o dare un contributo una tantum. È inoltre possibile utilizzare il link o il codice QR sulla schermata iniziale del launcher o in Informazioni. Prima di contribuire, controllare che il creatore è <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>.</p>

<p><strong>Parità di accesso.</strong> L’accesso all’applicazione, alle funzioni e agli aggiornamenti è indipendente dai contributi. Il sostegno economico non conferisce diritti sul gioco né assistenza prioritaria e non garantisce l’aggiunta di una funzione.</p>

<p><strong>Pagamenti.</strong> Il launcher non accetta pagamenti né richiede dati di pagamento. Prima di trasferire denaro, verifica il destinatario, le commissioni, le regole sui rimborsi e le condizioni di riservatezza del servizio di pagamento. Non è garantito che il contributo sia riconosciuto come beneficenza o dia diritto ad agevolazioni fiscali. Il trattamento giuridico dipende dalle circostanze e dalla legge applicabile.</p>
</details>


## Bacheca dei sostenitori

La schermata iniziale mostra un'anteprima. Quando i nomi sono disponibili, espandere la lista per cercare un soprannome o saltare a un gruppo. In una finestra compatta, aprire la scheda Supporter. È possibile ingrandire il codice <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty QR. Se un aggiornamento è in attesa, chiudere il codice ingrandito e la scheda espansa per vederlo.

| Sezione | Che cosa appare |
| --- | --- |
| ₽ **Donazioni di una volta** | Soprannomi e importi in rubli. La lista è ordinata da soprannome, indipendentemente dalla quantità. |
| 🎖️ **Abbonamenti** | Maresciallo, generale, capitano, sergente e privato, in quell'ordine. Ogni gruppo elenca soprannomi senza prezzi di abbonamento. I gruppi vuoti rimangono nascosti. |

I nomi che iniziano con 0–9 appaiono prima, seguiti da nomi che iniziano con A–Z o a–z, poi tutti gli altri nomi. All'interno di ogni gruppo, i numeri ordinano naturalmente, quindi 2Fox viene prima di 12Fox.

Aggiorgo manualmente l'elenco dei supporter pubblici. Un pagamento non aggiunge automaticamente un nome. Il launcher controlla l'elenco sulla schermata iniziale e può visualizzare una copia cache offline. Per i dettagli, vedere l'[accesso alla rete](TECHNOLOGY.md#dati-locali-e-accesso-alla-rete) e la [risoluzione dei problemi](../SUPPORT.md#bacheca-dei-sostenitori). Tenere i dati di pagamento e le ricevute fuori dai rapporti pubblici. · [elenco di supporti pubblici](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae)

[Testo integrale](../../../docs/reclassified-wordmark.svg) · [Marchio breve](../../../docs/reclassified-app-icon.svg) · [Torna all’inizio](../README.md#primi-passi)

---

<sub>[↑ Torna alla documentazione di riferimento del progetto](README.md#documentazione-di-riferimento-del-progetto) · [Tutte le guide](README.md) · [Ricevere assistenza](../SUPPORT.md#soluzioni-per-sintomo)</sub>
