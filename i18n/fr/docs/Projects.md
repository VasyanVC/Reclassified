# Guide du projet

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Projects.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Projects.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Projects.md) **[<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](Projects.md)** [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Projects.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Projects.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Projects.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Projects.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#premiers-pas) › [Tous les guides](README.md) › [🧩 Référence du projet](README.md#référence-du-projet)</sub>

[🧩 Mentions légales des composants](Notices.md) · [📜 Octroi de licences](Rights.md) · [👥 Crédits](#crédits) · [Assistance IA](AI.md)

## Ce qu’utilise Reclassified

| Projet | Rôle |
| --- | --- |
| [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) | Traduction statique et l'exécution qui fournit les services <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita utilisés par ce jeu. |
| [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM](https://github.com/llvm/llvm-project) et [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw](https://github.com/mstorsjo/llvm-mingw) | Compilez le temps d'exécution C et hôte généré pour <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. |
| [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK) | Reconstruction <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR et affûtage <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS dans le menu graphique. · [Reconstruction de FSR](PLAYER.md#amd-fsr) |
| [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://github.com/libsdl-org/SDL) et [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) | Intégration des fenêtres, des périphériques et des graphiques sur la cible actuelle de PC. |

Voir les avis sur les composantes pour obtenir des détails sur les licences. Le projet est géré de façon indépendante par [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC). · [mentions légales des composants](../../../docs/NOTICES.txt)

## Comment d'autres projets abordent le problème

Ces références décrivent d'autres implémentations. L'inscription d'un projet ici n'implique pas le partage du code, de la compatibilité, de l'approbation ou de l'affiliation.

| Question | Pour en savoir plus |
| --- | --- |
| Comment un recompilateur statique gère-t-il le débit de commande? | Traduction de documents [<picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp](https://github.com/N64Recomp/N64Recomp) et [<picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenonRecomp](https://github.com/hedge-dev/XenonRecomp) pour différents processeurs. |
| Comment les ports de jeu utilisent-ils ces outils? | [<picture><img src="../../../docs/marks/zelda64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Zelda64Recomp](https://github.com/Zelda64Recomp/Zelda64Recomp) utilise <picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64Recomp. [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NocturneRecomp](https://github.com/birabittoh/NocturneRecomp) utilise le <picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK. |
| Pourquoi un programme traduit a-t-il besoin d'un temps d'exécution? | [<picture><img src="../../../docs/marks/n64recomp.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;N64ModernRuntime](https://github.com/N64Recomp/N64ModernRuntime) et [<picture><img src="../../../docs/marks/rexglue.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ReXGlue SDK](https://github.com/rexglue/rexglue-sdk) illustrent l'intégration de l'exécution et de la plate-forme. |
| Pourquoi gérer séparément les programmes GPU ? | [<picture><img src="../../../docs/marks/hedge-dev.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;XenosRecomp](https://github.com/hedge-dev/XenosRecomp) documente un outil de traduction graphique pour <picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified utilise le chemin graphique <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita. |
| Qu'est-ce qu'un document de projet <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita spécifique au jeu? | [<picture><img src="../../../docs/marks/ssdelta.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ss-delta](https://github.com/vita-recomps/ss-delta), [<picture><img src="../../../docs/marks/vita-recomps.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;utakata](https://github.com/vita-recomps/utakata) et [<picture><img src="../../../docs/marks/psnova.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Phantasy Star Nova Recomp](https://github.com/aggc01/phantasy-star-nova-recomp) décrivent leur propre configuration, contrôles et statut. Suivez le guide d'installation de [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](Installation.md) pour ce jeu. |
| Comment un émulateur multi-titres déclare-t-il la compatibilité? | [<picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K](https://github.com/Vita3K/Vita3K), [<picture><img src="../../../docs/marks/pcsx2.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PCSX2](https://github.com/PCSX2/pcsx2) et [<picture><img src="../../../docs/marks/rpcs3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RPCS3](https://github.com/RPCS3/rpcs3) organisent le support autour de différents jeux et systèmes. |
| Où puis-je explorer les outils d'analyse et les projets de préservation? | [<picture><img src="../../../docs/marks/ghidra.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ghidra](https://github.com/NationalSecurityAgency/ghidra) fournit des outils d'ingénierie inverse. Des projets indépendants d'excellente décompilation de jeux et d'impressionnante décomp Games. · [Impressionnantes décompilations de jeux](https://github.com/CharlotteCross1998/awesome-game-decompilations) · [Super jeux de décomp](https://github.com/SubmitGame/awesome-decomp-games) |

## Comparaison des approches

La recompilation statique traduit les instructions de la machine avant de jouer. La décompilation récupère une représentation de niveau supérieur aux fins d'analyse. L'émulation fournit le comportement attendu de l'environnement matériel ou logiciel d'origine. Un projet peut combiner ces techniques. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified exécute la logique de jeu traduite aux côtés des implémentations des services système que le jeu utilise.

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

Je suis [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC), un développeur indépendant. Je vis dans la Fédération de <picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt="Flag of Russia"/></picture>&nbsp;Russie / République de Crimée / <picture><img src="../../../docs/marks/crimea.svg" width="20" height="23" align="absmiddle" alt="Coat of arms of Crimea"/></picture>&nbsp;Hero Ville de Sébastopol. J'ai entre 20 et 35 ans. J'ai suivi une formation d'économiste et de spécialiste des finances. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified est mon premier projet. Je veux que les gens puissent jouer aux jeux qu'ils aiment quelle que soit la plateforme originale. C'est pourquoi je soutiens le développement ouvert qui aide à garder les jeux accessibles. Je travaille sur le port <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, conçoit le lanceur et examine les changements avant chaque version.

Je respecte les droits d'auteur. Pour moi, cela signifie utiliser du matériel légalement, créditer les créateurs et respecter les conditions de licence. Rendre les jeux plus accessibles ne justifie jamais de porter atteinte aux droits de leurs créateurs. · [droit d'auteur](Rights.md#partage-et-mention-des-auteurs)

Je dirige ce projet non commercial indépendamment. J'utilise les [outils AI](AI.md#outils-dia-pour-le-développement), fixe les objectifs, examine les résultats et décide des changements à inclure. Je compte publier des versions sur <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub quand elles seront prêtes à être distribuées. La prise en charge sur <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty est facultative.

[Ma page <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty](https://boosty.to/vasyanvc) · [Liste des soutiens](#liste-des-soutiens) · [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified sur <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](https://github.com/VasyanVC/Reclassified)

## Crédits

| Projet ou outil | Rôle dans <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified | Profils <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub |
| --- | --- | --- |
| [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md) | Direction du projet, adaptation du jeu, lanceur, interface et essais | [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) |
| [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) | Récompilateur statique et temps d'exécution | [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon](https://github.com/TheLostPantheon) · [Contributeurs](#contributeurs-de-project-nativ) |
| <picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [GLM](https://docs.z.ai/guides/overview/overview) via <picture><img src="../../../docs/zcode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [ZCode](https://zcode.z.ai/en) | Principales limites de mise en œuvre, d'architecture et de module | [<picture><img src="../../../docs/glm-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Z.ai](https://github.com/zai-org) |
| <picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [DeepSeek](https://www.deepseek.com/) via <picture><img src="../../../docs/opencode-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [OpenCode](https://opencode.ai/docs/) | Assistance primaire pour les tests, les corrections de bugs, les performances, l'intégration des fonctionnalités et la conception de l'interface | <picture><img src="../../../docs/deepseek-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [DeepSeek](https://github.com/deepseek-ai) |
| <picture><img src="../../../docs/chatgpt-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [ChatGPT](https://chatgpt.com/) (<picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture> [Codex](https://openai.com/codex/)) | Aide supplémentaire à l'examen des journaux de versions, à la réalisation de corrections ciblées et à la vérification des performances, des flux de travail et de l'interface pour les régressions | [<picture><img src="../../../docs/marks/openai.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;OpenAI](https://github.com/openai) · [Dépôt <picture><img src="../../../docs/codex-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Codex](https://github.com/openai/codex) |

<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC maintient <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified et prend des décisions de publication. Les trois dernières entrées sont des outils de développement. Lecture ne nécessite aucun compte AI ou clé API. [Comment AI a été utilisé](AI.md#outils-et-responsabilités)

<details><summary>Explorez le travail derrière ces crédits</summary>

| Qu'est-ce qui a changé ? | Historique de <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub |
| --- | --- |
| Présentation et état d’avancement du projet | [Révisions de README](https://github.com/VasyanVC/Reclassified/commits/main/README.md) |
| Résultats mesurés | [Révisions du guide d ' exécution](https://github.com/VasyanVC/Reclassified/commits/main/docs/Performance.md) |
| Authorship et reconnaissance | [Révisions du crédit](https://github.com/VasyanVC/Reclassified/commits/main/docs/Projects.md) |
| Recompilateur en amont et temps d'exécution | [commits <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ](https://github.com/TheLostPantheon/nativ/commits/main/) |

Les trois premiers liens suivent la documentation de ce dépôt. Un changement en amont peut prendre du temps pour atteindre une version <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified.

</details>

### Contributeurs de Project Nativ

[<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon](https://github.com/TheLostPantheon) développe <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ. Sa liste de contributeurs crédite également les personnes suivantes pour le code, la recherche ou les idées utilisées en amont. · [liste des contributeurs](https://github.com/TheLostPantheon/nativ/blob/main/CONTRIBUTORS.md)

- [Tzeentchnet](https://github.com/Tzeentchnet) — Rapport du firmware <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, documentation de la version et analyse graphique.
- [Luufen](https://github.com/Luufen) — version d'exécution en cache, décodage audio et traitement des instructions.
- [Ecstatic-Magician](https://github.com/Ecstatic-Magician) — support des textures palettisées.
- [nckstwrt](https://github.com/nckstwrt) — un correctif pour les lectures en attente après la décompression.

[Révision des sources](https://github.com/TheLostPantheon/nativ/blob/b8364cdc9f6a404264634172a8a268f2abb6da9e/CONTRIBUTORS.md) · [Avis de licence <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ](../../../docs/NOTICES.txt#L30) · [Proposer une correction des crédits](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml)

### Contexte du projet

<details open><summary><strong>👥 Rôles de développement dans les propres mots de l'auteur</strong></summary>

<p><a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a></p>

<p><strong>Project Creator</strong> — Je définis les orientations du projet et je décide quelles fonctionnalités du jeu d’origine conserver sur PC.</p>

<p><strong>Game Producer</strong> — Je planifie les étapes du projet, je classe les retours des joueurs par ordre de priorité et je décide des changements à intégrer à chaque mise à jour.</p>

<p><strong>Visual Designer</strong> — Je conçois l’identité visuelle, les logos, la typographie et les animations des fenêtres.</p>

<p><strong>UI/UX Designer</strong> — Je conçois la navigation, la recherche et la disposition des paramètres selon la taille de la fenêtre.</p>

<p><strong>UI Programmer</strong> — Je programme les transitions entre les panneaux, la navigation à la manette d’une commande à l’autre et l’enregistrement durable des paramètres.</p>

<p><strong>Launcher Developer</strong> — Je développe la configuration initiale, la vérification des éditions, la base de données et la migration des profils.</p>

<p><strong>Tools Engineer</strong> — Je développe des outils pour comparer les images, vérifier les ressources et diagnostiquer les problèmes des versions compilées.</p>

<p><strong>HUD Programmer</strong> — Je développe l’éditeur du HUD et je règle l’échelle, l’ancrage et l’alignement des compteurs, des indications et des icônes de boutons.</p>

<p><strong>PC Port Engineer</strong> — J’intègre l’environnement d’exécution de <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ au lanceur et j’adapte le lancement du jeu à <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64.</p>

<p><strong>Graphics Programmer</strong> — Je développe les réglages de la résolution de rendu et du champ de vision ainsi que les aperçus avant et après réglage.</p>

<p><strong>Rendering Engineer</strong> — Je vérifie les images produites par <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan, le rendu des ombres et la composition du HUD à différentes résolutions.</p>

<p><strong>Technical Artist</strong> — Je compare l’éclairage, les couleurs et la luminosité à des enregistrements du jeu d’origine et j’ajuste le gamma et les détails dans les ombres.</p>

<p><strong>Shader Programmer</strong> — J’adapte le traitement de l’image dans les shaders et je vérifie l’anticrénelage, le renforcement de la netteté et la correction des couleurs en mouvement.</p>

<p><strong>Performance Engineer</strong> — J’analyse les temps de rendu par image, j’optimise la préparation des shaders et je configure le suivi des performances.</p>

<p><strong>Input Programmer</strong> — Je prends en charge les commandes à la souris, au clavier et à la manette, leur réaffectation et les vibrations.</p>

<p><strong>Gameplay Programmer</strong> — Je programme les commandes de changement de posture, les options d’entraînement et les modificateurs de jeu intégrés.</p>

<p><strong>Systems Designer</strong> — Je définis l’effet des réglages d’entraînement sur la progression et les résultats à conserver dans le profil du joueur.</p>

<p><strong>Audio Programmer</strong> — Je crée des réglages de volume distincts pour les dialogues, la musique et les effets, et j’ajoute des extraits audio au menu.</p>

<p><strong>Localization Specialist</strong> — Je traduis les textes du lanceur et je vérifie qu’ils tiennent dans l’espace prévu dans les menus et les messages.</p>

<p><strong>Technical Writer</strong> — Je rédige des guides de configuration et de récupération des profils, des descriptions des paramètres et des notes sur les licences.</p>

<p><strong>QA Tester</strong> — Je teste les modes « Opérations », « Contre-la-montre » et « Hostiles ». Je reproduis les problèmes signalés et je vérifie les correctifs.</p>

<p><strong>QA Automation Engineer</strong> — J’automatise les tests du lanceur dans plusieurs langues et tailles de fenêtre. Je rejoue des images enregistrées pour détecter les régressions.</p>

<p><strong>Build Engineer</strong> — Je compile l’environnement d’exécution et le lanceur pour <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 et je vérifie le contenu du paquet et les empreintes des fichiers.</p>

<p>L'équipe <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> a développé la technologie de recompilation statique sous-jacente. Voir Droits et termes pour les crédits de jeu et d'actif originaux. · <a href="Rights.md#crédits-droits-et-licences">Droits et conditions</a></p>
</details>

<picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty: Black Ops Declassified pour <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita © 2012 <picture><img src="../../../docs/marks/activision.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Activision Publishing, Inc.

### Bibliothèques et illustrations

- [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/), [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) et [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM](https://llvm.org/) — graphiques hôtes, plateformes et technologies de compilateur.

[<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Monocyphe](https://github.com/LoupVaillant/Monocypher) · [<picture><img src="../../../docs/marks/kenney.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Kenney](https://kenney.nl/assets/input-prompts) · [<picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK](https://vitasdk.org/) · [Jeu <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://wiki.libsdl.org/SDL3/SDL_GamepadType)

<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Chère ImGui ([ocornut](https://github.com/ocornut)) · [Cher ImGui](https://github.com/ocornut/imgui) · [<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Llvm-mingw](https://github.com/mstorsjo/llvm-mingw) ([mstorsjo](https://github.com/mstorsjo)) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9](https://github.com/Thealexbarney/LibAtrac9) ([Thealexbarney](https://github.com/Thealexbarney)) · [<picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA](https://github.com/iryoku/smaa) ([iryoku](https://github.com/iryoku)) · _image de stb (rien) · [<picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image](https://github.com/nothings/stb) · [riens](https://github.com/nothings)

[Textes de licence et avis de composants](../../../docs/NOTICES.txt)

<details open><summary><strong>🧭 Objectifs du projet, entretien et soutien volontaire</strong></summary>

#### Objectifs et diffusion du projet

<p><strong>Objet.</strong> Utilisez le lanceur pour préparer les fichiers, sélectionner un profil et démarrer le jeu avec les paramètres enregistrés. Créez des profils distincts pour les joueurs qui partagent un PC mais souhaitent conserver leurs propres sauvegardes et commandes.</p>

<p><strong>Conditions de distribution.</strong> La licence de chaque composant régit son utilisation, sa modification et sa distribution. Le choix de distribuer <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified gratuitement n’ajoute aucune restriction aux droits accordés par ces licences.</p>

<p>Seul <a href="https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified"><picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty®: Black Ops Declassified</a> fonctionne avec cette version. Le lanceur choisit l’environnement d’exécution selon l’édition et la version. Celui-ci vérifie les empreintes <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a> des fichiers requis. Renommer le dossier d’un autre jeu ne change pas ces empreintes. Tout écart bloque le lancement.</p>

#### Maintenance et mises à jour du projet

<p><strong>Rôle de l’auteur.</strong> <a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a> assure la maintenance de l’adaptation au jeu, de l’interface du lanceur et de l’intégration des paramètres <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified s’appuie sur <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>. Chaque équipe décide quand publier ses versions.</p>

<p><strong>Différences de version.</strong> Les commandes, la disposition du HUD, les options graphiques et la préparation des données peuvent différer du jeu d’origine et des autres versions fondées sur <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ. Les guides d’autres versions peuvent indiquer des dossiers, commandes ou formats de configuration différents.</p>

<p><strong>Processus de publication.</strong> L'auteur <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified sélectionne les modifications, vérifie la compatibilité et décide quand publier. Les modifications en amont ne sont pas automatiquement incorporées. Avant de mettre à jour, vérifiez la version installée dans le menu profil, lisez les notes de sortie et exportez votre profil. Les mises à jour des lanceurs et les correctifs de jeu sont distribués séparément.</p>

#### Soutien volontaire à l’auteur

<p>Le soutien est facultatif. Visitez <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a> dans votre navigateur pour vous abonner ou faire une contribution ponctuelle. Vous pouvez également utiliser le lien ou le code QR sur l'écran d'accueil du lanceur ou dans Information. Avant de contribuer, vérifiez que le créateur est <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>.</p>

<p><strong>Égalité d’accès.</strong> L’accès à l’application, aux fonctionnalités et aux mises à jour ne dépend d’aucune contribution. Un soutien financier ne donne aucun droit sur le jeu et ne garantit ni assistance prioritaire ni ajout d’une fonctionnalité.</p>

<p><strong>Paiements.</strong> Le lanceur n’accepte aucun paiement et ne demande aucune donnée de paiement. Avant tout versement, vérifiez le bénéficiaire, les frais, les règles de remboursement et la politique de confidentialité du service de paiement. Aucun statut caritatif ni avantage fiscal n’est garanti. Le traitement juridique dépend des circonstances et du droit applicable.</p>
</details>


## Liste des soutiens

L'écran d'accueil affiche un aperçu. Lorsque des noms sont disponibles, élargissez la liste pour rechercher un surnom ou sautez vers un groupe. Dans une fenêtre compacte, ouvrez la carte Supporter. Vous pouvez agrandir le code <picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty QR. Si une mise à jour est en cours, fermez le code élargi et le panneau élargi pour le voir.

| Rubrique | Ce qui apparaît |
| --- | --- |
| ₽ **Dons ponctuels** | Pseudos et quantités en roubles. La liste est ordonnée par surnom, indépendamment de la quantité. |
| 🎖️ **Abonnements** | Marshal, Général, Capitaine, Sergent et Soldat, dans cet ordre. Chaque groupe liste des surnoms sans prix d'abonnement. Les groupes vides restent cachés. |

Les noms commençant par 0–9 apparaissent en premier, suivis des noms commençant par A–Z ou a–z, puis de tous les autres noms. Au sein de chaque groupe, les nombres trient naturellement, donc 2Fox vient avant 12Fox.

J'actualise manuellement la liste des supporters publics. Un paiement n'ajoute pas automatiquement un nom. Le lanceur vérifie la liste sur l'écran d'accueil et peut afficher une copie mise en cache hors ligne. Pour plus de détails, consultez l'[accès au réseau](TECHNOLOGY.md#données-locales-et-accès-au-réseau) et le [dépannage](../SUPPORT.md#liste-des-soutiens). Conserver les détails de paiement et les reçus hors des rapports publics. · [liste de soutien public](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae)

[Mots-clés complets](../../../docs/reclassified-wordmark.svg) · [Marque courte](../../../docs/reclassified-app-icon.svg) · [Retour au début](../README.md#premiers-pas)

---

<sub>[↑ Retour à 🧩 Référence du projet](README.md#référence-du-projet) · [Tous les guides](README.md) · [Obtenir de l’aide](../SUPPORT.md#diagnostic-par-symptôme)</sub>
