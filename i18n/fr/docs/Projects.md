# Guide du projet

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Choisir une langue</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Projects.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Projects.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Projects.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Projects.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Projects.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Projects.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Projects.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Projects.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#premiers-pas"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Tous les guides</a> › <a href="README.md#documentation-de-référence">🧩 Documentation de référence</a></sub></p>

📦 [Windows x64 · 0.0.1](https://github.com/VasyanVC/Reclassified/releases) · [src · 0.0.2](https://github.com/VasyanVC/Reclassified/tree/main/src) · [Code source et compilation](../../../src/BUILD.txt) · [GPL-3.0-only](../../../LICENSE)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Rubriques associées du lanceur</strong></summary>

Ouvrez les informations du lanceur et choisissez une rubrique ou consultez le même contenu ici en suivant les liens ci-dessous.

- 📦 **<a href="../../../docs/guide/fr.md#03-configuration-et-lancement">03 Configuration et lancement</a>** — <a href="../../../docs/guide/fr.md#soutien-volontaire-à-lauteur">Soutien volontaire à l’auteur</a>
- 🛠️ **<a href="../../../docs/guide/fr.md#07-mon-travail-sur-le-projet">07 Mon travail sur le projet</a>** — <a href="../../../docs/guide/fr.md#mon-travail-sur-le-projet">Mon travail sur le projet</a>
- ⚙️ **<a href="../../../docs/guide/fr.md#08-technologie-et-données">08 Technologie et données</a>** — <a href="../../../docs/guide/fr.md#projets-étudiés-et-différences-entre-eux">Projets étudiés et différences entre eux</a> · <a href="../../../docs/guide/fr.md#recompilateurs-et-sdk-étudiés">Recompilateurs et SDK étudiés</a>

</details>

[🧩 Mentions légales des composants](Notices.md) · [📜 Licences](Rights.md) · [👥 Crédits](#crédits) · [Assistance IA](AI.md)

## Ce qu’utilise Reclassified

| Projet | Rôle |
| --- | --- |
| [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) | Traduction statique et environnement d’exécution fournissant les services <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita utilisés par le jeu. |
| [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM](https://github.com/llvm/llvm-project) et [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw](https://github.com/mstorsjo/llvm-mingw) | Compilation du code C généré et de l’environnement d’exécution hôte pour <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. |
| [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK) | [Reconstruction par <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR](PLAYER.md#amd-fsr) et renforcement de la netteté par <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS dans le menu des graphismes. |
| [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://github.com/libsdl-org/SDL) et [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) | Intégration de la fenêtre, des périphériques et du rendu graphique sur la plateforme PC actuelle. |

Consultez les [mentions légales des composants](../../../docs/NOTICES.txt) pour connaître les licences applicables. [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) assure la maintenance du projet en toute indépendance.

## Comment d’autres projets abordent le problème

Ces références décrivent d’autres implémentations. La mention d’un projet ici n’implique ni partage de code, ni compatibilité, ni approbation, ni affiliation.

| Question | Pour en savoir plus |
| --- | --- |
| Comment un recompilateur statique gère-t-il le flux de contrôle ? | [<picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp](https://github.com/N64Recomp/N64Recomp) et [<picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenonRecomp](https://github.com/hedge-dev/XenonRecomp) décrivent la traduction du code pour différents processeurs. |
| Comment les portages de jeux utilisent-ils ces outils ? | [<picture><img src="../../../docs/marks/zelda64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Zelda64Recomp](https://github.com/Zelda64Recomp/Zelda64Recomp) utilise <picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp. [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NocturneRecomp](https://github.com/birabittoh/NocturneRecomp) utilise le <picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK. |
| Pourquoi un programme traduit a-t-il besoin d’un environnement d’exécution ? | [<picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64ModernRuntime](https://github.com/N64Recomp/N64ModernRuntime) et [<picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK](https://github.com/rexglue/rexglue-sdk) illustrent l’intégration de l’environnement d’exécution à la plateforme. |
| Pourquoi gérer séparément les programmes GPU ? | [<picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenosRecomp](https://github.com/hedge-dev/XenosRecomp) décrit un outil de traduction des programmes graphiques pour <picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified suit la chaîne de rendu de la <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita. |
| Que documente un projet <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita consacré à un jeu précis ? | [<picture><img src="../../../docs/marks/ssdelta.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ss-delta](https://github.com/vita-recomps/ss-delta), [<picture><img src="../../../docs/marks/vita-recomps.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;utakata](https://github.com/vita-recomps/utakata) et [<picture><img src="../../../docs/marks/psnova.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Phantasy Star Nova Recomp](https://github.com/aggc01/phantasy-star-nova-recomp) décrivent chacun leur configuration, leurs commandes et leur état d’avancement. Pour ce jeu, suivez le [guide d’installation de <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](Installation.md). |
| Comment un émulateur prenant en charge plusieurs jeux présente-t-il leur compatibilité ? | [<picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K](https://github.com/Vita3K/Vita3K), [<picture><img src="../../../docs/marks/pcsx2.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PCSX2](https://github.com/PCSX2/pcsx2) et [<picture><img src="../../../docs/marks/rpcs3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RPCS3](https://github.com/RPCS3/rpcs3) présentent la compatibilité par jeu et par système. |
| Où découvrir des outils d’analyse et des projets de préservation ? | [<picture><img src="../../../docs/marks/ghidra.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ghidra](https://github.com/NationalSecurityAgency/ghidra) propose des outils de rétro-ingénierie. [<picture><img src="../../../docs/marks/awesome.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Awesome Game Decompilations](https://github.com/CharlotteCross1998/awesome-game-decompilations) et [<picture><img src="../../../docs/marks/awesome.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Awesome Decomp Games](https://github.com/SubmitGame/awesome-decomp-games) recensent des projets indépendants. |

## Comparaison des approches

La **recompilation statique** traduit les instructions machine avant le lancement du jeu. La décompilation reconstitue une représentation de plus haut niveau pour l’analyse. L’émulation reproduit le comportement attendu du matériel ou de l’environnement logiciel d’origine. Un projet peut combiner ces techniques. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified exécute la logique traduite du jeu avec des implémentations des services système qu’il utilise.

[Retour au fichier README](../README.md#premiers-pas) · [Lire le guide technique](TECHNOLOGY.md)

<details open><summary><strong>🔎 Autres projets étudiés en cours de développement</strong></summary>

#### Projets étudiés et différences entre eux

<p><strong>Recompilation statique.</strong> La documentation de <a href="https://github.com/N64Recomp/N64Recomp"><picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp</a>, <a href="https://github.com/hedge-dev/XenonRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenonRecomp</a>, <a href="https://github.com/hedge-dev/XenosRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenosRecomp</a>, <a href="https://github.com/rexglue/rexglue-sdk"><picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue</a> et <a href="https://github.com/andrewrk/jamulator"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;jamulator</a> présente différentes façons de traduire le code machine, de traiter les shaders et d’exécuter des programmes sur diverses plateformes avec différents formats de données.</p>

<p><strong>Données fournies par l’utilisateur.</strong> <a href="https://github.com/Zelda64Recomp/Zelda64Recomp"><picture><img src="../../../docs/marks/zelda64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Zelda64Recomp</a>, <a href="https://github.com/hedge-dev/UnleashedRecomp"><picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;UnleashedRecomp</a> et <a href="https://github.com/HarbourMasters/Shipwright"><picture><img src="../../../docs/marks/harbourmasters.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ship of Harkinian</a> expliquent qu’il faut fournir un jeu compatible. <a href="https://github.com/OpenMW/openmw"><picture><img src="../../../docs/marks/openmw.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenMW</a> et <a href="https://github.com/scummvm/scummvm"><picture><img src="../../../docs/marks/scummvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ScummVM</a> décrivent comment les utilisateurs fournissent les données du jeu. Ces guides illustrent la façon de documenter la configuration. Chaque distribution nécessite son propre inventaire.</p>

<p><strong>Signification de ces références.</strong> La consultation de la documentation n’implique ni intégration de code, ni partenariat, ni transfert de la licence d’un autre projet à <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified. Les dépendances utilisées sont indiquées séparément. Les exclusions de ressources annoncées par un projet concernent uniquement son propre paquet.</p>

#### Recompilateurs et SDK étudiés

<p><a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> et <a href="https://github.com/sp00nznet/vitarecomp"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaRecomp</a>. Cette version repose sur <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ. Le projet distinct <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;sp00nznet/vitarecomp décrit l’analyse des fichiers binaires, la traduction d’<a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> en C et les bibliothèques d’exécution. Des noms d’outils similaires dans des dépôts différents ne prouvent pas l’origine des fichiers. Les crédits indiquent la source effectivement utilisée.</p>

<p><a href="https://github.com/rexglue/rexglue-sdk"><picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK</a> et <a href="https://github.com/zonehammer/conan-recomp"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Conan Recompiled</a>. <picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue décrit ses outils et son environnement d’exécution pour les projets <a href="https://www.xbox.com/"><picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360</a> et cite <a href="https://github.com/xenia-project/xenia"><picture><img src="../../../docs/marks/xenia-project.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xenia</a> dans ses crédits. <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Conan Recompiled décrit la traduction du code <picture><img src="../../../docs/marks/chip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerPC en C++ pour <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 et distingue la licence de son code de celles de ses dépendances. Ces projets ont été étudiés comme exemples d’architecture et de mention des contributions.</p>

<p><a href="https://github.com/vitasdk"><picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a> et bibliothèques auxiliaires. Les fichiers d’en-tête, les identifiants de fonctions et les exemples de programmes ont des usages distincts. <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ cite la base d’identifiants de <picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK pour la correspondance entre identifiants numériques et noms. Cela ne confère aucun droit sur l’implémentation du logiciel système du fabricant.</p>
</details>

## Développeur

Je suis [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC), développeur indépendant. Je vis en Fédération de Russie&nbsp;<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture> / République de Crimée&nbsp;<picture><img src="../../../docs/marks/crimea.svg" width="20" height="23" align="absmiddle" alt=""/></picture> / ville-héros de Sébastopol&nbsp;<picture><img src="../../../docs/marks/sevastopol.svg" width="19" height="23" align="absmiddle" alt=""/></picture>. J’ai entre 20 et 35 ans. J’ai une formation d’économiste et de spécialiste de la finance. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified est mon premier projet. Je veux que chacun puisse jouer aux jeux qu’il aime, quelle que soit leur plateforme d’origine. C’est pourquoi je soutiens le développement ouvert qui contribue à préserver l’accès aux jeux. Je travaille sur le portage pour <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, je conçois le lanceur et j’examine les modifications avant chaque compilation.

Je respecte le [droit d’auteur](Rights.md#partage-et-mention-des-auteurs). Pour moi, cela signifie utiliser les contenus en toute légalité, citer leurs créateurs et respecter les conditions des licences. Rendre les jeux plus accessibles ne justifie jamais de porter atteinte aux droits de leurs créateurs.

Je mène ce projet non commercial en toute indépendance. J’utilise des [outils d’IA](AI.md#outils-dia-pour-le-développement), je fixe les objectifs, j’examine les résultats et je décide des changements à intégrer. Je publie les versions et les notes de mise à jour sur <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a>. Le soutien sur <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> est facultatif.

[Ma page <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty](https://boosty.to/vasyanvc) · [Mur des soutiens](#mur-des-soutiens) · [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified sur <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](https://github.com/VasyanVC/Reclassified)

## Crédits

| Projet ou outil | Rôle dans <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified | Profils <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub |
| --- | --- | --- |
| [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md) | Direction du projet, adaptation du jeu, lanceur, interface et essais | [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) |
| [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) | Recompilateur statique et environnement d’exécution | [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon](https://github.com/TheLostPantheon) · [Contributeurs](#contributeurs-de-project-nativ) |
| <picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [GLM](https://docs.z.ai/guides/overview/overview) via <picture><img src="../../../docs/zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [ZCode](https://zcode.z.ai/en) | Implémentation du cœur du projet, architecture et délimitation des modules | [<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Z.ai](https://github.com/zai-org) |
| <picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [DeepSeek](https://www.deepseek.com/) via <picture><img src="../../../docs/opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [OpenCode](https://opencode.ai/docs/) | Aide principale pour les tests, les corrections de bugs, les performances, l’intégration des fonctionnalités et la conception de l’interface | <picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [DeepSeek](https://github.com/deepseek-ai) |
| <picture><img src="../../../docs/chatgpt-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [ChatGPT](https://chatgpt.com/) (<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [Codex](https://openai.com/codex/)) | Aide complémentaire pour l’examen des journaux de compilation, les corrections ciblées et la recherche de régressions dans les performances, les procédures et l’interface | [<picture><img src="../../../docs/marks/openai.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenAI](https://github.com/openai) · [Dépôt <picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex](https://github.com/openai/codex) |

<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC assure la maintenance de <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified et décide des publications. Les trois dernières entrées sont des outils de développement. Aucun compte de service d’IA ni aucune clé API ne sont nécessaires pour jouer. [Utilisation de l’IA](AI.md#outils-et-responsabilités)

<details><summary>Découvrir les contributions citées ici</summary>

| Qu’est-ce qui a changé ? | Historique sur <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub |
| --- | --- |
| Présentation et état d’avancement du projet | [Révisions du README](https://github.com/VasyanVC/Reclassified/commits/main/README.md) |
| Résultats mesurés | [Révisions du guide des performances](https://github.com/VasyanVC/Reclassified/commits/main/docs/Performance.md) |
| Auteurs et remerciements | [Révisions des crédits](https://github.com/VasyanVC/Reclassified/commits/main/docs/Projects.md) |
| Recompilateur et environnement d’exécution du projet amont | [Commits de <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ](https://github.com/TheLostPantheon/nativ/commits/main/) |

Les trois premiers liens permettent de suivre l’évolution de la documentation de ce dépôt. Une modification du projet amont peut mettre du temps à être intégrée à une version de <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified.

</details>

### Contributeurs de Project Nativ

[<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon](https://github.com/TheLostPantheon) développe <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ. La [liste des contributeurs](https://github.com/TheLostPantheon/nativ/blob/main/CONTRIBUTORS.md) de Nativ remercie aussi les personnes suivantes pour leurs apports au projet amont, sous forme de code, de recherches ou d’idées.

- [Tzeentchnet](https://github.com/Tzeentchnet) — signalement des informations sur le logiciel système sous <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, documentation de compilation et analyse graphique.
- [Luufen](https://github.com/Luufen) — mise en cache de la compilation de l’environnement d’exécution, décodage audio et traitement des instructions.
- [Ecstatic-Magician](https://github.com/Ecstatic-Magician) — prise en charge des textures à palette.
- [nckstwrt](https://github.com/nckstwrt) — correction des lectures en attente après décompression.

[Révision des sources](https://github.com/TheLostPantheon/nativ/blob/b8364cdc9f6a404264634172a8a268f2abb6da9e/CONTRIBUTORS.md) · [Notice de licence de <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ](../../../docs/NOTICES.txt#L30) · [Proposer une correction des crédits](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml)

### Contexte du projet

<details open><summary><strong>👥 Les rôles de l’auteur dans le développement, racontés par lui-même</strong></summary>

<p><a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a></p>

<p><strong>Créateur du projet</strong> — Je définis les orientations du projet et je décide quelles fonctionnalités du jeu d’origine conserver sur PC.</p>

<p><strong>Producteur du jeu</strong> — Je planifie les étapes du projet, je classe les retours des joueurs par ordre de priorité et je décide des changements à intégrer à chaque mise à jour.</p>

<p><strong>Graphiste</strong> — Je conçois l’identité visuelle, les logos, la typographie et les animations des fenêtres.</p>

<p><strong>Concepteur UI/UX</strong> — Je conçois la navigation, la recherche et la disposition des paramètres selon la taille de la fenêtre.</p>

<p><strong>Programmeur d’interface</strong> — Je programme les transitions entre les panneaux, la navigation à la manette d’une commande à l’autre et la conservation des paramètres d’une session à l’autre.</p>

<p><strong>Développeur du lanceur</strong> — Je développe la configuration initiale, la vérification des éditions, la base de données et la migration des profils.</p>

<p><strong>Ingénieur en développement d’outils</strong> — Je développe des outils pour comparer les images, vérifier les ressources et diagnostiquer les problèmes des versions compilées.</p>

<p><strong>Programmeur du HUD</strong> — Je développe l’éditeur du HUD et je règle l’échelle, l’ancrage et l’alignement des compteurs, des indications et des icônes de boutons.</p>

<p><strong>Ingénieur chargé du portage sur PC</strong> — J’intègre l’environnement d’exécution de <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ au lanceur et j’adapte le lancement du jeu à <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64.</p>

<p><strong>Programmeur graphique</strong> — Je développe les réglages de la résolution de rendu et du champ de vision ainsi que les aperçus avant et après réglage.</p>

<p><strong>Ingénieur en rendu graphique</strong> — Je vérifie les images produites par <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan, le rendu des ombres et la composition du HUD à différentes résolutions.</p>

<p><strong>Artiste technique</strong> — Je compare l’éclairage, les couleurs et la luminosité à des enregistrements du jeu d’origine et j’ajuste le gamma et les détails dans les ombres.</p>

<p><strong>Programmeur de shaders</strong> — J’adapte le traitement de l’image dans les shaders et je vérifie l’anticrénelage, le renforcement de la netteté et la correction des couleurs en mouvement.</p>

<p><strong>Ingénieur en optimisation des performances</strong> — J’analyse les temps de rendu par image, j’optimise la préparation des shaders et je configure le suivi des performances.</p>

<p><strong>Programmeur des commandes</strong> — Je programme les commandes à la souris, au clavier et à la manette, leur réaffectation et les vibrations.</p>

<p><strong>Programmeur des mécaniques de jeu</strong> — Je programme les commandes de changement de posture, les options d’entraînement et les modificateurs de jeu intégrés.</p>

<p><strong>Concepteur de systèmes</strong> — Je définis l’effet des réglages d’entraînement sur la progression et les résultats à conserver dans le profil du joueur.</p>

<p><strong>Programmeur audio</strong> — Je crée des réglages de volume distincts pour les dialogues, la musique et les effets, et j’ajoute des extraits audio au menu.</p>

<p><strong>Spécialiste de la localisation</strong> — Je traduis les textes du lanceur et je vérifie qu’ils tiennent dans l’espace prévu dans les menus et les messages.</p>

<p><strong>Rédacteur technique</strong> — Je rédige des guides de configuration et de récupération des profils, des descriptions des paramètres et des notes sur les licences.</p>

<p><strong>Testeur assurance qualité</strong> — Je teste les modes « Opérations », « Contre-la-montre » et « Hostiles ». Je reproduis les problèmes signalés et je vérifie les correctifs.</p>

<p><strong>Ingénieur en automatisation des tests</strong> — J’automatise les tests du lanceur dans plusieurs langues et tailles de fenêtre. Je rejoue des images enregistrées pour détecter les régressions.</p>

<p><strong>Ingénieur de compilation</strong> — Je compile l’environnement d’exécution et le lanceur pour <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 et je vérifie le contenu du paquet et les empreintes des fichiers.</p>

<p>L’équipe de <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> a développé la technologie de recompilation statique sur laquelle repose le projet. Consultez « <a href="Rights.md#crédits-droits-et-licences">Droits et conditions</a> » pour les crédits du jeu d’origine et de ses ressources.</p>
</details>

<picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty: Black Ops Declassified pour <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita © 2012 <picture><img src="../../../docs/marks/activision.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Activision Publishing, Inc.

### Bibliothèques et illustrations

- [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/), [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) et [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM](https://llvm.org/) — technologies de la plateforme hôte pour le rendu graphique, l’intégration au système et la compilation.

[<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Monocypher](https://github.com/LoupVaillant/Monocypher) · [<picture><img src="../../../docs/marks/kenney.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Kenney](https://kenney.nl/assets/input-prompts) · [<picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK](https://vitasdk.org/) · [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL Gamepad](https://wiki.libsdl.org/SDL3/SDL_GamepadType)

[<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Dear ImGui](https://github.com/ocornut/imgui) ([ocornut](https://github.com/ocornut)) · [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw](https://github.com/mstorsjo/llvm-mingw) ([mstorsjo](https://github.com/mstorsjo)) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9](https://github.com/Thealexbarney/LibAtrac9) ([Thealexbarney](https://github.com/Thealexbarney)) · [<picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA](https://github.com/iryoku/smaa) ([iryoku](https://github.com/iryoku)) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image](https://github.com/nothings/stb) ([nothings](https://github.com/nothings))

[Textes des licences et mentions légales des composants](../../../docs/NOTICES.txt)

<details open><summary><strong>🧭 Objectifs du projet, maintenance et soutien volontaire</strong></summary>

#### Objectifs et diffusion du projet

<p><strong>Objet.</strong> Utilisez le lanceur pour préparer les fichiers, sélectionner un profil et démarrer le jeu avec les paramètres enregistrés. Créez des profils distincts pour les joueurs qui partagent un PC mais souhaitent conserver leurs propres sauvegardes et commandes.</p>

<p><strong>Conditions de distribution.</strong> La licence de chaque composant régit son utilisation, sa modification et sa distribution. Le choix de distribuer <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified gratuitement n’ajoute aucune restriction aux droits accordés par ces licences.</p>

<p>Seul <a href="https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified"><picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty®: Black Ops Declassified</a> fonctionne avec cette version. Le lanceur choisit l’environnement d’exécution selon l’édition et la version. Celui-ci vérifie les empreintes <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a> des fichiers requis. Renommer le dossier d’un autre jeu ne change pas ces empreintes. Tout écart bloque le lancement.</p>

#### Maintenance et mises à jour du projet

<p><strong>Rôle de l’auteur.</strong> <a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a> assure la maintenance de l’adaptation au jeu, de l’interface du lanceur et de l’intégration des paramètres <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified s’appuie sur <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>. Les deux projets suivent des calendriers de publication indépendants.</p>

<p><strong>Différences de version.</strong> Les commandes, la disposition du HUD, les options graphiques et la préparation des données peuvent différer du jeu d’origine et des autres versions fondées sur <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ. Les guides d’autres versions peuvent indiquer des dossiers, commandes ou formats de configuration différents.</p>

<p><strong>Processus de publication.</strong> L’auteur de <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified sélectionne les modifications, vérifie la compatibilité et décide du moment de la publication. Les modifications du projet amont ne sont pas intégrées automatiquement. Avant une mise à niveau, vérifiez la version installée dans le menu du profil, lisez les notes de version et exportez votre profil. Les mises à jour du lanceur et les correctifs du jeu sont distribués séparément.</p>

#### Soutien volontaire à l’auteur

<p>Le soutien est facultatif. Ouvrez <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> dans votre navigateur pour <a href="https://boosty.to/vasyanvc">vous abonner</a> ou <a href="https://boosty.to/vasyanvc/donate">apporter une contribution ponctuelle</a>. Vous pouvez aussi utiliser le lien ou le code QR sur l’écran d’accueil du lanceur ou dans « Informations ». Avant de contribuer, vérifiez que le créateur est bien <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>.</p>

<p><strong>Égalité d’accès.</strong> L’accès à l’application, aux fonctionnalités et aux mises à jour ne dépend d’aucune contribution. Un soutien financier ne donne aucun droit sur le jeu et ne garantit ni assistance prioritaire ni ajout d’une fonctionnalité.</p>

<p><strong>Paiements.</strong> Le lanceur n’accepte aucun paiement et ne demande aucune donnée de paiement. Avant tout versement, vérifiez le bénéficiaire, les frais, les règles de remboursement et la politique de confidentialité du service de paiement. Aucun statut caritatif ni avantage fiscal n’est garanti. Le traitement juridique dépend des circonstances et du droit applicable.</p>
</details>

## Mur des soutiens

L’écran d’accueil affiche un aperçu. Lorsque des noms sont disponibles, développez la liste pour rechercher un pseudo ou accéder à un groupe. Dans une fenêtre compacte, ouvrez le « Mur des soutiens ». Vous pouvez agrandir le code QR de <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty. Si une mise à jour est en attente, fermez le code agrandi et le mur déployé pour la voir. Le lien et le code QR au bas du tableau de soutien ouvrent le profil Boosty de l’auteur. Le lien pour un don ponctuel se trouve dans "Informations".

### Soutenir le projet sur Boosty

<p align="center"><a href="https://boosty.to/vasyanvc"><picture><source media="(max-width: 700px)" srcset="support-card-mobile.svg"><img src="support-card.svg" width="100%" alt="Soutenir Reclassified · Abonnement mensuel ou don ponctuel · Votre pseudo sur le mur des soutiens du lanceur · boosty.to/vasyanvc"></picture></a></p>

#### Comment soutenir le projet

- **[<picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Abonnement mensuel ↗](https://boosty.to/vasyanvc)** — Scannez le code QR pour ouvrir la page du créateur et choisir une formule d’abonnement.
- **[₽ Don ponctuel ↗](https://boosty.to/vasyanvc/donate)** — Ce lien ouvre le formulaire de don ponctuel. Aucun abonnement n’est nécessaire.

[Sécurité des paiements](../SECURITY.md#sécurité-des-paiements) · [<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](https://github.com/VasyanVC/Reclassified)

Le soutien est facultatif. Les [abonnements](https://boosty.to/vasyanvc) et les [dons ponctuels](https://boosty.to/vasyanvc/donate) ne changent rien à l’accès aux fonctionnalités, aux mises à jour ou aux versions du logiciel.

<p align="center"><strong>Tarifs mensuels des abonnements au 30 décembre 2026</strong></p>

<table align="center"><thead><tr><th align="center" width="248">Grade dans le lanceur</th><th align="center" width="124"><picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;RUB</th><th align="center" width="124"><picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;USD</th><th align="center" width="124"><picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;EUR</th></tr></thead><tbody>
<tr><td align="center"><strong>Maréchal</strong></td><td align="center">5 000</td><td align="center">65,00</td><td align="center">61,00</td></tr>
<tr><td align="center"><strong>Général</strong></td><td align="center">2 500</td><td align="center">33,00</td><td align="center">31,00</td></tr>
<tr><td align="center"><strong>Capitaine</strong></td><td align="center">1 000</td><td align="center">13,00</td><td align="center">12,20</td></tr>
<tr><td align="center"><strong>Sergent</strong></td><td align="center">500</td><td align="center">6,50</td><td align="center">6,10</td></tr>
<tr><td align="center"><strong>Soldat</strong></td><td align="center">250</td><td align="center">3,30</td><td align="center">3,10</td></tr>
</tbody></table>

<p align="center">Vérifiez le montant et la devise sur <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty avant de payer.</p>

La liste est publique. Choisissez un pseudonyme que vous acceptez de rendre public. Ne publiez ni reçus ni données de paiement. Consultez les tarifs en vigueur sur <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty.

| Rubrique | Ce qui apparaît |
| --- | --- |
| ₽ **[Dons ponctuels](https://boosty.to/vasyanvc/donate)** | Pseudos et montants en roubles. La liste est triée par pseudo, quel que soit le montant. |
| 🎖️ **[Abonnements](https://boosty.to/vasyanvc)** | Maréchal, Général, Capitaine, Sergent et Soldat, dans cet ordre. Chaque groupe affiche les pseudos sans les tarifs d’abonnement. Les groupes vides restent masqués. |

Les noms commençant par un chiffre de 0 à 9 apparaissent en premier, suivis de ceux qui commencent par une lettre de A à Z ou de a à z, puis de tous les autres. Dans chaque groupe, le tri tient compte de la valeur des nombres. Ainsi, 2Fox précède 12Fox.

Je mets à jour manuellement la [liste publique des soutiens](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae). Aucun paiement n’y ajoute automatiquement un nom. Le lanceur consulte la liste depuis l’écran d’accueil et peut afficher une copie en cache hors ligne. Pour en savoir plus, consultez les rubriques sur l’[accès au réseau](TECHNOLOGY.md#données-locales-et-accès-au-réseau) et le [dépannage](../SUPPORT.md#mur-des-soutiens). Ne joignez ni informations de paiement ni reçus à vos signalements publics.

### Qui met à jour la liste

🔐 **VasyanVC** · Tout le monde peut consulter et télécharger la liste. Seul le titulaire du compte du développeur peut modifier l’original.

Le lanceur ne consulte la liste qu’à l’adresse définie par le développeur. Modifier une copie locale ne change rien pour les autres joueurs. [<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Liste officielle · GitHub Gist](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae)

[Logotype complet](../../../docs/reclassified-wordmark.svg) · [Logo abrégé](../../../docs/reclassified-app-icon.svg) · [Retour au début](../README.md#premiers-pas)

---

<sub>[↑ Retour à la documentation de référence](README.md#documentation-de-référence) · [Tous les guides](README.md) · [Obtenir de l’aide](../SUPPORT.md#diagnostic-par-symptôme)</sub>
