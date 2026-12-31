# Guida al progetto

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Seleziona una lingua</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Projects.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Projects.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Projects.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../fr/docs/Projects.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Projects.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Projects.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Projects.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Projects.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#primi-passi"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Tutte le guide</a> › <a href="README.md#documentazione-di-riferimento-del-progetto">🧩 Documentazione di riferimento del progetto</a></sub></p>

📦 [Windows x64 · 0.0.1](https://github.com/VasyanVC/Reclassified/releases) · [src · 0.0.2](https://github.com/VasyanVC/Reclassified/tree/main/src) · [Codice sorgente e compilazione](../../../src/BUILD.txt) · [GPL-3.0-only](../../../LICENSE)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Argomenti correlati nel launcher</strong></summary>

Apri le informazioni nel launcher e scegli una sezione oppure usa i link qui sotto per leggere gli stessi argomenti qui.

- 📦 **<a href="../../../docs/guide/it.md#03-configurazione-e-avvio">03 Configurazione e avvio</a>** — <a href="../../../docs/guide/it.md#sostegno-volontario-allautore">Sostegno volontario all’autore</a>
- 🛠️ **<a href="../../../docs/guide/it.md#07-il-mio-lavoro-sul-progetto">07 Il mio lavoro sul progetto</a>** — <a href="../../../docs/guide/it.md#il-mio-lavoro-sul-progetto">Il mio lavoro sul progetto</a>
- ⚙️ **<a href="../../../docs/guide/it.md#08-tecnologia-e-dati">08 Tecnologia e dati</a>** — <a href="../../../docs/guide/it.md#progetti-esaminati-e-relative-differenze">Progetti esaminati e relative differenze</a> · <a href="../../../docs/guide/it.md#ricompilatori-e-sdk-esaminati">Ricompilatori e SDK esaminati</a>

</details>

[🧩 Avvisi sui componenti](Notices.md) · [📜 Licenze](Rights.md) · [👥 Crediti](#crediti) · [Con l’aiuto dell’IA](AI.md)

## Cosa utilizza Reclassified

| Progetto | Ruolo |
| --- | --- |
| [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) | Traduzione statica e runtime che fornisce i servizi di <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita usati dal gioco. |
| [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM](https://github.com/llvm/llvm-project) e [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw](https://github.com/mstorsjo/llvm-mingw) | Compilano per <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows il codice C generato e il runtime del sistema ospitante. |
| [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK) | [Ricostruzione <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR](PLAYER.md#amd-fsr) e nitidezza <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS nel menu Grafica. |
| [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://github.com/libsdl-org/SDL) e [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) | Integrazione di finestra, dispositivi e grafica sulla piattaforma PC attuale. |

Per i dettagli sulle licenze consulta gli [avvisi sui componenti](../../../docs/NOTICES.txt). [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) cura il progetto in modo indipendente.

## Come affrontano il problema gli altri progetti

Questi riferimenti descrivono altre implementazioni. La presenza di un progetto in questo elenco non implica condivisione di codice, compatibilità, approvazione o affiliazione.

| Domanda | Altre letture |
| --- | --- |
| Come gestisce il flusso di controllo un ricompilatore statico? | [<picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp](https://github.com/N64Recomp/N64Recomp) e [<picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenonRecomp](https://github.com/hedge-dev/XenonRecomp) documentano la traduzione per processori diversi. |
| Come si usano questi strumenti nei porting dei giochi? | [<picture><img src="../../../docs/marks/zelda64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Zelda64Recomp](https://github.com/Zelda64Recomp/Zelda64Recomp) utilizza <picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp. [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NocturneRecomp](https://github.com/birabittoh/NocturneRecomp) utilizza il <picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK. |
| Perché un programma tradotto ha bisogno di un runtime? | [<picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64ModernRuntime](https://github.com/N64Recomp/N64ModernRuntime) e [<picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK](https://github.com/rexglue/rexglue-sdk) illustrano l’integrazione tra runtime e piattaforma. |
| Perché gestire separatamente i programmi della GPU? | [<picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenosRecomp](https://github.com/hedge-dev/XenosRecomp) documenta uno strumento di traduzione dei programmi grafici per <picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified usa la pipeline grafica di <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita. |
| Cosa documenta un progetto dedicato a un singolo gioco per <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita? | [<picture><img src="../../../docs/marks/ssdelta.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ss-delta](https://github.com/vita-recomps/ss-delta), [<picture><img src="../../../docs/marks/vita-recomps.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;utakata](https://github.com/vita-recomps/utakata) e [<picture><img src="../../../docs/marks/psnova.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Phantasy Star Nova Recomp](https://github.com/aggc01/phantasy-star-nova-recomp) descrivono ciascuno la propria configurazione, i comandi e lo stato di sviluppo. Per questo gioco segui la [guida all’installazione di <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](Installation.md). |
| Come documenta la compatibilità un emulatore che supporta più titoli? | [<picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K](https://github.com/Vita3K/Vita3K), [<picture><img src="../../../docs/marks/pcsx2.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PCSX2](https://github.com/PCSX2/pcsx2) e [<picture><img src="../../../docs/marks/rpcs3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RPCS3](https://github.com/RPCS3/rpcs3) organizzano le informazioni sulla compatibilità per giochi e sistemi diversi. |
| Dove posso esplorare strumenti di analisi e progetti di conservazione? | [<picture><img src="../../../docs/marks/ghidra.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ghidra](https://github.com/NationalSecurityAgency/ghidra) offre strumenti di ingegneria inversa. [<picture><img src="../../../docs/marks/awesome.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Awesome Game Decompilations](https://github.com/CharlotteCross1998/awesome-game-decompilations) e [<picture><img src="../../../docs/marks/awesome.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Awesome Decomp Games](https://github.com/SubmitGame/awesome-decomp-games) raccolgono elenchi di progetti indipendenti. |

## Confronto tra approcci

La **ricompilazione statica** traduce le istruzioni macchina prima dell’avvio del gioco. La decompilazione ricostruisce una rappresentazione di livello più alto per l’analisi. L’emulazione riproduce il comportamento previsto dall’hardware o dall’ambiente software originale. Un progetto può combinare queste tecniche. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified esegue la logica tradotta del gioco insieme alle implementazioni dei servizi di sistema che il gioco usa.

[Torna al README](../README.md#primi-passi) · [Leggi la guida tecnica](TECHNOLOGY.md)

<details open><summary><strong>🔎 Altri progetti studiati durante lo sviluppo</strong></summary>

#### Progetti esaminati e relative differenze

<p><strong>Ricompilazione statica.</strong> La documentazione di <a href="https://github.com/N64Recomp/N64Recomp"><picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp</a>, <a href="https://github.com/hedge-dev/XenonRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenonRecomp</a>, <a href="https://github.com/hedge-dev/XenosRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenosRecomp</a>, <a href="https://github.com/rexglue/rexglue-sdk"><picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue</a> e <a href="https://github.com/andrewrk/jamulator"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;jamulator</a> illustra diversi metodi per tradurre il codice macchina, elaborare gli shader ed eseguire programmi su piattaforme diverse e con vari formati di dati.</p>

<p><strong>Dati forniti dall'utente.</strong> <a href="https://github.com/Zelda64Recomp/Zelda64Recomp"><picture><img src="../../../docs/marks/zelda64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Zelda64Recomp</a>, <a href="https://github.com/hedge-dev/UnleashedRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;UnleashedRecomp</a> e <a href="https://github.com/HarbourMasters/Shipwright"><picture><img src="../../../docs/marks/harbourmasters.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ship of Harkinian</a> spiegano che occorre fornire una copia compatibile del gioco. <a href="https://github.com/OpenMW/openmw"><picture><img src="../../../docs/marks/openmw.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenMW</a> e <a href="https://github.com/scummvm/scummvm"><picture><img src="../../../docs/marks/scummvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ScummVM</a> descrivono come fornire i dati di gioco. Sono esempi utili per documentare la configurazione iniziale. Ogni distribuzione richiede un proprio inventario.</p>

<p><strong>Significato di questi riferimenti.</strong> La consultazione della documentazione di altri progetti non implica l’integrazione del loro codice, una collaborazione o l’estensione delle loro licenze a <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified. Le dipendenze effettivamente utilizzate sono indicate a parte. Le esclusioni di risorse dichiarate da ogni progetto riguardano solo il relativo pacchetto.</p>

#### Ricompilatori e SDK esaminati

<p><a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> e <a href="https://github.com/sp00nznet/vitarecomp"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaRecomp</a>. Questa versione si basa su <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ. Il progetto indipendente <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;sp00nznet/vitarecomp descrive l’analisi dei binari, la traduzione da <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> a C e le librerie di runtime. Nomi simili di strumenti in repository diversi non dimostrano la provenienza dei file. I crediti si riferiscono alle fonti effettivamente utilizzate.</p>

<p><a href="https://github.com/rexglue/rexglue-sdk"><picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK</a> e <a href="https://github.com/zonehammer/conan-recomp"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Conan Recompiled</a>. <picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue documenta gli strumenti e il supporto in fase di esecuzione per i progetti <a href="https://www.xbox.com/"><picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360</a> e riconosce il contributo di <a href="https://github.com/xenia-project/xenia"><picture><img src="../../../docs/marks/xenia-project.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xenia</a>. <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Conan Recompiled descrive la traduzione del codice <picture><img src="../../../docs/marks/chip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerPC in C++ per <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 e distingue la licenza del proprio codice da quelle delle dipendenze. Entrambi i progetti sono stati esaminati come esempi di architettura e attribuzione.</p>

<p><a href="https://github.com/vitasdk"><picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a> e librerie di supporto. I file di intestazione, gli identificatori di funzione e i programmi di esempio hanno scopi diversi. <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ cita il database degli identificatori di <picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK come fonte per associare gli ID numerici ai nomi. Ciò non conferisce diritti sull’implementazione del software di sistema del fornitore.</p>
</details>

## Sviluppatore

Sono [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC), uno sviluppatore indipendente. Vivo nella Federazione Russa&nbsp;<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture> / Repubblica di Crimea&nbsp;<picture><img src="../../../docs/marks/crimea.svg" width="20" height="23" align="absmiddle" alt=""/></picture> / Città eroina di Sebastopoli&nbsp;<picture><img src="../../../docs/marks/sevastopol.svg" width="19" height="23" align="absmiddle" alt=""/></picture>. Ho tra i 20 e i 35 anni. Ho una formazione in economia e finanza. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified è il mio primo progetto. Voglio che le persone possano continuare a giocare ai titoli che amano, indipendentemente dalla piattaforma originale. Per questo sostengo lo sviluppo aperto che aiuta a mantenere accessibili i giochi. Lavoro al porting per <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, progetto il launcher e rivedo le modifiche prima di ogni build.

Rispetto il [diritto d’autore](Rights.md#condivisione-e-attribuzione). Per me significa usare i materiali in modo lecito, riconoscere il lavoro dei creatori e rispettare le condizioni delle licenze. Rendere i giochi più accessibili non giustifica mai la violazione dei diritti di chi li ha creati.

Gestisco in modo indipendente questo progetto senza fini commerciali. Uso [strumenti di IA](AI.md#strumenti-di-ia-per-lo-sviluppo), definisco gli obiettivi, esamino i risultati e decido quali modifiche includere. Pubblico le versioni e le note di rilascio su <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a>. Il sostegno su <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> è facoltativo.

[La mia pagina <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty](https://boosty.to/vasyanvc) · [Bacheca dei sostenitori](#bacheca-dei-sostenitori) · [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified su <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](https://github.com/VasyanVC/Reclassified)

## Crediti

| Progetto o strumento | Ruolo in <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified | Profili <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub |
| --- | --- | --- |
| [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md) | Direzione del progetto, adattamento del gioco, launcher, interfaccia e test | [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) |
| [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) | Ricompilatore statico e runtime | [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon](https://github.com/TheLostPantheon) · [Collaboratori](#collaboratori-di-project-nativ) |
| <picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [GLM](https://docs.z.ai/guides/overview/overview) via <picture><img src="../../../docs/zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [ZCode](https://zcode.z.ai/en) | Implementazione di base, architettura e definizione dei confini dei moduli | [<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Z.ai](https://github.com/zai-org) |
| <picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [DeepSeek](https://www.deepseek.com/) via <picture><img src="../../../docs/opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [OpenCode](https://opencode.ai/docs/) | Assistenza principale per test, correzione di bug, prestazioni, integrazione delle funzioni e progettazione dell’interfaccia | <picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [DeepSeek](https://github.com/deepseek-ai) |
| <picture><img src="../../../docs/chatgpt-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [ChatGPT](https://chatgpt.com/) (<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [Codex](https://openai.com/codex/)) | Assistenza aggiuntiva per la revisione dei log di compilazione, le correzioni mirate e i controlli delle prestazioni e di eventuali regressioni nei flussi di lavoro e nell’interfaccia | [<picture><img src="../../../docs/marks/openai.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenAI](https://github.com/openai) · [Repository di <picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex](https://github.com/openai/codex) |

<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC cura <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified e prende le decisioni sulla pubblicazione. Le ultime tre voci sono strumenti di sviluppo. Per giocare non servono account per servizi di IA né chiavi API. [Come è stata usata l’IA](AI.md#strumenti-e-responsabilità)

<details><summary>Scopri i contributi citati nei crediti</summary>

| Cosa è cambiato? | Cronologia su <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub |
| --- | --- |
| Panoramica e stato del progetto | [Revisioni del README](https://github.com/VasyanVC/Reclassified/commits/main/README.md) |
| Risultati misurati | [Revisioni della guida alle prestazioni](https://github.com/VasyanVC/Reclassified/commits/main/docs/Performance.md) |
| Autori e ringraziamenti | [Revisioni dei crediti](https://github.com/VasyanVC/Reclassified/commits/main/docs/Projects.md) |
| Ricompilatore e runtime del progetto di origine | [Commit di <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ](https://github.com/TheLostPantheon/nativ/commits/main/) |

I primi tre link documentano le modifiche alla documentazione di questo repository. Può passare del tempo prima che una modifica al progetto di origine venga inclusa in una build di <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified.

</details>

### Collaboratori di Project Nativ

[<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon](https://github.com/TheLostPantheon) sviluppa <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ. L’[elenco dei collaboratori](https://github.com/TheLostPantheon/nativ/blob/main/CONTRIBUTORS.md) riconosce anche le persone seguenti per il codice, le ricerche o le idee usati nel progetto di origine.

- [Tzeentchnet](https://github.com/Tzeentchnet) — informazioni sul firmware in <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, documentazione sulla compilazione e analisi grafica.
- [Luufen](https://github.com/Luufen) — gestione della cache di compilazione del runtime, decodifica audio ed elaborazione delle istruzioni.
- [Ecstatic-Magician](https://github.com/Ecstatic-Magician) — supporto per le texture con tavolozza di colori.
- [nckstwrt](https://github.com/nckstwrt) — correzione delle letture in coda dopo la decompressione.

[Revisione del codice sorgente](https://github.com/TheLostPantheon/nativ/blob/b8364cdc9f6a404264634172a8a268f2abb6da9e/CONTRIBUTORS.md) · [Avviso di licenza di <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ](../../../docs/NOTICES.txt#L30) · [Proponi una correzione ai crediti](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml)

### Storia del progetto

<details open><summary><strong>👥 Ruoli nello sviluppo descritti dall’autore</strong></summary>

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

<p>Il team di <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> ha sviluppato la tecnologia di ricompilazione statica alla base del progetto. Per i crediti del gioco originale e delle sue risorse consulta <a href="Rights.md#crediti-diritti-e-licenze">Diritti e condizioni</a>.</p>
</details>

<picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty: Black Ops Declassified per <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita © 2012 <picture><img src="../../../docs/marks/activision.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Activision Publishing, Inc.

### Librerie e risorse grafiche

- [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/), [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) e [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM](https://llvm.org/) — tecnologie per la grafica, la piattaforma di esecuzione e la compilazione.

[<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Monocypher](https://github.com/LoupVaillant/Monocypher) · [<picture><img src="../../../docs/marks/kenney.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Kenney](https://kenney.nl/assets/input-prompts) · [<picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK](https://vitasdk.org/) · [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL Gamepad](https://wiki.libsdl.org/SDL3/SDL_GamepadType)

[<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Dear ImGui](https://github.com/ocornut/imgui) ([ocornut](https://github.com/ocornut)) · [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw](https://github.com/mstorsjo/llvm-mingw) ([mstorsjo](https://github.com/mstorsjo)) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9](https://github.com/Thealexbarney/LibAtrac9) ([Thealexbarney](https://github.com/Thealexbarney)) · [<picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA](https://github.com/iryoku/smaa) ([iryoku](https://github.com/iryoku)) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image](https://github.com/nothings/stb) ([nothings](https://github.com/nothings))

[Testi delle licenze e avvisi sui componenti](../../../docs/NOTICES.txt)

<details open><summary><strong>🧭 Obiettivi del progetto, manutenzione e sostegno volontario</strong></summary>

#### Obiettivi e distribuzione del progetto

<p><strong>Scopo.</strong> Usa il launcher per preparare i file, scegliere un profilo e avviare il gioco con le impostazioni salvate. Se più persone usano lo stesso PC, crea profili separati per consentire a ciascuna di avere i propri salvataggi e comandi.</p>

<p><strong>Termini di distribuzione.</strong> L’uso, la modifica e la distribuzione di ciascun componente sono regolati dalla relativa licenza. La distribuzione gratuita di <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified non impone ulteriori restrizioni ai diritti concessi da tali licenze.</p>

<p>Questa build esegue solo <a href="https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified"><picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty®: Black Ops Declassified</a>. Il launcher sceglie il runtime in base all’edizione e alla versione del gioco. Il runtime confronta gli hash <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a> dei componenti richiesti con i valori noti. Rinominare un altro gioco non ne modifica gli hash. Se i valori non coincidono, l’avvio viene bloccato.</p>

#### Manutenzione e aggiornamenti del progetto

<p><strong>Il ruolo dell’autore.</strong> <a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a> cura l’adattamento del gioco, l’interfaccia del launcher e l’integrazione con le impostazioni di <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified si basa su <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>. Ogni progetto decide autonomamente quali versioni pubblicare e quando.</p>

<p><strong>Differenze di versione.</strong> I comandi, la disposizione dell’HUD, le opzioni grafiche e la preparazione dei dati possono variare rispetto al gioco originale e ad altre build di <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ. Le istruzioni per altre build possono fare riferimento a cartelle, comandi o formati di configurazione diversi.</p>

<p><strong>Pubblicazione delle versioni.</strong> L’autore di <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified seleziona le modifiche, verifica la compatibilità e decide quando pubblicare. Le modifiche del progetto di origine non vengono integrate automaticamente. Prima di aggiornare controlla la versione installata nel menu del profilo, leggi le note di rilascio ed esporta il profilo. Gli aggiornamenti del launcher e le patch del gioco vengono distribuiti separatamente.</p>

#### Sostegno volontario all’autore

<p>Il sostegno è facoltativo. Visita <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> nel browser per <a href="https://boosty.to/vasyanvc">abbonarti</a> o <a href="https://boosty.to/vasyanvc/donate">versare un contributo una tantum</a>. Puoi anche usare il link o il codice QR nella schermata iniziale del launcher o in Informazioni. Prima di contribuire verifica che il creatore sia <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>.</p>

<p><strong>Parità di accesso.</strong> L’accesso all’applicazione, alle funzioni e agli aggiornamenti è indipendente dai contributi. Il sostegno economico non conferisce diritti sul gioco né assistenza prioritaria e non garantisce l’aggiunta di una funzione.</p>

<p><strong>Pagamenti.</strong> Il launcher non accetta pagamenti né richiede dati di pagamento. Prima di trasferire denaro, verifica il destinatario, le commissioni, le regole sui rimborsi e le condizioni di riservatezza del servizio di pagamento. Non è garantito che il contributo sia riconosciuto come beneficenza o dia diritto ad agevolazioni fiscali. Il trattamento giuridico dipende dalle circostanze e dalla legge applicabile.</p>
</details>

## Bacheca dei sostenitori

La schermata iniziale mostra un’anteprima. Quando sono disponibili dei nomi, espandi l’elenco per cercare un soprannome o passare a un gruppo. In una finestra compatta apri Bacheca dei sostenitori. Puoi ingrandire il codice QR di <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty. Per vedere un aggiornamento in sospeso, chiudi il codice ingrandito e la bacheca espansa. Il link e il codice QR in fondo alla bacheca dei sostenitori aprono il profilo Boosty dell’autore. Il link per una donazione singola si trova in "Informazioni".

### Sostegno su Boosty

<p align="center"><a href="https://boosty.to/vasyanvc"><picture><source media="(max-width: 700px)" srcset="support-card-mobile.svg"><img src="support-card.svg" width="100%" alt="Sostieni Reclassified · Abbonamento mensile o donazione una tantum · Il tuo nickname sulla bacheca dei sostenitori · boosty.to/vasyanvc"></picture></a></p>

#### Come sostenere il progetto

- **[<picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Abbonamento mensile ↗](https://boosty.to/vasyanvc)** — Scansiona il codice QR per aprire la pagina dello sviluppatore e scegliere un livello di abbonamento.
- **[₽ Donazione una tantum ↗](https://boosty.to/vasyanvc/donate)** — Il link apre il modulo per una donazione una tantum. Non serve un abbonamento.

[Sicurezza dei pagamenti](../SECURITY.md#sicurezza-dei-pagamenti) · [<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](https://github.com/VasyanVC/Reclassified)

Il sostegno è facoltativo. Gli [abbonamenti](https://boosty.to/vasyanvc) e le [donazioni singole](https://boosty.to/vasyanvc/donate) non influiscono sull’accesso a funzionalità, aggiornamenti o build.

<p align="center"><strong>Tariffe mensili degli abbonamenti al 30 dicembre 2026</strong></p>

<table align="center"><thead><tr><th align="center" width="248">Grado nel launcher</th><th align="center" width="124"><picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;RUB</th><th align="center" width="124"><picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;USD</th><th align="center" width="124"><picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;EUR</th></tr></thead><tbody>
<tr><td align="center"><strong>Maresciallo</strong></td><td align="center">5 000</td><td align="center">65,00</td><td align="center">61,00</td></tr>
<tr><td align="center"><strong>Generale</strong></td><td align="center">2 500</td><td align="center">33,00</td><td align="center">31,00</td></tr>
<tr><td align="center"><strong>Capitano</strong></td><td align="center">1 000</td><td align="center">13,00</td><td align="center">12,20</td></tr>
<tr><td align="center"><strong>Sergente</strong></td><td align="center">500</td><td align="center">6,50</td><td align="center">6,10</td></tr>
<tr><td align="center"><strong>Soldato</strong></td><td align="center">250</td><td align="center">3,30</td><td align="center">3,10</td></tr>
</tbody></table>

<p align="center">Prima di pagare, verifica importo e valuta su <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty.</p>

L’elenco è pubblico. Scegli un nickname che vuoi condividere. Non pubblicare ricevute o dati di pagamento. Consulta i prezzi aggiornati su <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty.

| Sezione | Che cosa appare |
| --- | --- |
| ₽ **[Donazioni una tantum](https://boosty.to/vasyanvc/donate)** | Soprannomi e importi in rubli. L’elenco è ordinato per soprannome indipendentemente dall’importo. |
| 🎖️ **[Abbonamenti](https://boosty.to/vasyanvc)** | Maresciallo, Generale, Capitano, Sergente e Soldato, in quest’ordine. Ogni gruppo mostra i soprannomi senza i prezzi degli abbonamenti. I gruppi vuoti restano nascosti. |

Compaiono prima i nomi che iniziano con 0–9, poi quelli che iniziano con A–Z o a–z e infine tutti gli altri. All’interno di ogni gruppo i numeri seguono l’ordine naturale, quindi 2Fox precede 12Fox.

Aggiorno manualmente l’[elenco pubblico dei sostenitori](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae). Un pagamento non aggiunge automaticamente un nome. Il launcher consulta l’elenco nella schermata iniziale e può mostrarne una copia in cache offline. Per i dettagli consulta l’[accesso alla rete](TECHNOLOGY.md#dati-locali-e-accesso-alla-rete) e la [risoluzione dei problemi](../SUPPORT.md#bacheca-dei-sostenitori). Non includere dati di pagamento o ricevute nelle segnalazioni pubbliche.

### Chi aggiorna l’elenco

🔐 **VasyanVC** · Chiunque può consultare e scaricare l’elenco. Solo il titolare dell’account dello sviluppatore può modificare l’originale.

Il launcher scarica l’elenco solo dall’indirizzo indicato dallo sviluppatore. Le modifiche a una copia locale non influiscono su ciò che vedono gli altri giocatori. [<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Elenco ufficiale · GitHub Gist](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae)

[Logo completo](../../../docs/reclassified-wordmark.svg) · [Logo abbreviato](../../../docs/reclassified-app-icon.svg) · [Torna all’inizio](../README.md#primi-passi)

---

<sub>[↑ Torna alla documentazione di riferimento del progetto](README.md#documentazione-di-riferimento-del-progetto) · [Tutte le guide](README.md) · [Ricevere assistenza](../SUPPORT.md#soluzioni-per-sintomo)</sub>
