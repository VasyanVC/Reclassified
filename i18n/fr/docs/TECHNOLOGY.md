# De la PS Vita à Windows

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Choisir une langue</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/TECHNOLOGY.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/TECHNOLOGY.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/TECHNOLOGY.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="TECHNOLOGY.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/TECHNOLOGY.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/TECHNOLOGY.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/TECHNOLOGY.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/TECHNOLOGY.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#premiers-pas"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Tous les guides</a> › <a href="README.md#documentation-de-référence">🧩 Documentation de référence</a></sub></p>

**La version 0.0.2 est en développement. La dernière version disponible pour Windows x64 est la 0.0.1.**<br>
🛠️ [Code source et compilation](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary>🔧 0.0.2 · RecompLauncher Easy Setup · Fichiers et étapes de compilation</summary>

Les tests locaux avec les paramètres du SDK ont couvert les quatre régions, les entrées incorrectes, la séparation des profils et le lancement de PCSB00232 avec la mise à jour 1.02. L’installation depuis le catalogue reste à tester.

Le dossier src contient les sources du lanceur, du recompilateur et de l’environnement d’exécution. Une compilation complète nécessite d’autres dépendances et des fichiers locaux. Le jeu, le micrologiciel et les clés sont exclus du dépôt.

Pour compiler la préversion 0.0.2, il faut aussi le ZIP Windows d’origine de la version 0.0.1. Il fournit les ressources et les exécutables précompilés.

Dans [RecompLauncher](https://recomplauncher.com/sdk), ouvrez **Easy Setup** pour Reclassified 0.0.2 et sélectionnez le dossier du jeu de base. Vous pouvez aussi fournir un dossier séparé pour la mise à jour 1.02 de la même région et le logiciel système officiel 3.74 de la PS Vita, sous forme de fichier PUP d’origine ou de dossier système vérifié.

Attendez la confirmation de l’importation. RecompLauncher importe les fichiers sélectionnés une seule fois pendant la préparation. Cliquez sur **Play** pour ouvrir Reclassified. Si vous avez omis le logiciel système, ajoutez-le dans Reclassified. Préparez les shaders, puis lancez le jeu.

Vous pouvez ouvrir Reclassified.exe directement sans installer RecompLauncher. En cas de lancement direct ou si vous avez choisi **Skip Easy Setup**, importez les fichiers manuellement dans la configuration du jeu. Reclassified ne vous demande pas de sélectionner le dossier d’installation de RecompLauncher.

Une fois l’importation confirmée, le jeu est enregistré dans la bibliothèque. Vous pouvez jouer sans la copie d’origine. Vous pouvez supprimer les fichiers sources ou l’image du jeu situés hors de l’installation. Gardez une sauvegarde pour la réinstallation.

Conservez toute l’installation de Reclassified, y compris les données. Elles se trouvent dans `Data` en cas de lancement direct et dans `recompdata` pour les lancements via [RecompLauncher](https://recomplauncher.com/sdk). Les profils ne sont pas transférés automatiquement entre ces dossiers.

L’ajout au catalogue de [RecompLauncher](https://recomplauncher.com/sdk) reste à confirmer.

Le code original de Reclassified et les outils d’automatisation de la documentation sont sous licence [GPL-3.0-only](../../../LICENSE). Les composants tiers conservent leurs licences. Aucun droit n’est accordé sur le jeu, le micrologiciel, les illustrations ou les marques.

📄 [recomplauncher.json](../../../src/recomplauncher.json) · [src/NOTICE.txt](../../../src/NOTICE.txt)

</details>

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Rubriques associées du lanceur</strong></summary>

Ouvrez les informations du lanceur et choisissez une rubrique ou consultez le même contenu ici en suivant les liens ci-dessous.

- 📦 **<a href="../../../docs/guide/fr.md#03-configuration-et-lancement">03 Configuration et lancement</a>** — <a href="../../../docs/guide/fr.md#comment-fonctionne-la-compilation-des-shaders">Comment fonctionne la compilation des shaders</a>
- ⚙️ **<a href="../../../docs/guide/fr.md#08-technologie-et-données">08 Technologie et données</a>** — <a href="../../../docs/guide/fr.md#les-étapes-de-la-recompilation-statique">Les étapes de la recompilation statique</a> · <a href="../../../docs/guide/fr.md#mémoire-appels-système-et-compatibilité">Mémoire, appels système et compatibilité</a> · <a href="../../../docs/guide/fr.md#de-la-commande-de-rendu-à-limage">De la commande de rendu à l’image</a> · <a href="../../../docs/guide/fr.md#comment-fonctionne-reclassified">Comment fonctionne <picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a>

</details>

[Langages et outils](#langages-et-outils) · [Schéma de lancement](#schéma-de-lancement) · [Glossaire](#glossaire) · [Jeu d’origine](#jeu-dorigine) · [Crédits et projets connexes](Projects.md#crédits)

<sub>Cette page décrit la version pour <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows. Pour les futurs portages, consultez la [feuille de route des plateformes](ROADMAP.md#ordre-des-portages).</sub>

Le lanceur détecte la région et la version de votre exemplaire du jeu et sélectionne automatiquement l’exécutable <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> correspondant, déjà compilé. Votre PC n’a pas à compiler le code du jeu.

## Langages et outils

| Langage ou format | Rôle |
| --- | --- |
| <picture><img src="../../../docs/marks/chip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;C | Code du jeu recompilé, environnement d’exécution natif et rendu avec <picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. |
| <picture><img src="../../../docs/marks/cplusplus.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;C++ | Communication entre le lanceur et le jeu, ainsi que l’interface superposée en jeu. |
| <picture><img src="../../../docs/marks/csharp.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;C# · <picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET 8 | Application <picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows et intégration de <picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2. |
| <picture><img src="../../../docs/marks/html5.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;HTML · <picture><img src="../../../docs/marks/css3.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;CSS · <picture><img src="../../../docs/marks/javascript.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;JavaScript | Structure, apparence et comportement des écrans du lanceur. |
| <picture><img src="../../../docs/marks/gpu.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GLSL | Shaders des effets graphiques, compilés en SPIR-V lors de la création de la version. |
| <picture><img src="../../../docs/marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python | Outils de recompilation statique et utilitaires intégrés pour importer les fichiers et gérer les profils. |
| <picture><img src="../../../docs/marks/powershell.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PowerShell | Scripts de compilation et de test destinés au développement. |
| Markdown · YAML | Guides, workflows <picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Actions, formulaires de signalement et modèles de discussion. |

> ℹ️ La rubrique [Languages](https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/customizing-your-repository/about-repository-languages) tient compte des fichiers de la branche par défaut. Le dossier src contient les sources du lanceur, du recompilateur et de l’environnement d’exécution. Une compilation complète nécessite d’autres dépendances et des fichiers locaux. Le jeu, le micrologiciel et les clés sont exclus du dépôt. Le code inclus dans le ZIP joint à la version publiée est exclu de ces statistiques.

## Schéma de lancement

Le lanceur choisit automatiquement l’exécutable déjà compilé correspondant à l’identifiant du titre et à la version du jeu. Pour le [logiciel système](Installation.md#4-configurer-le-logiciel-système), l’objectif est de prendre en charge la version 3.74 et les suivantes. Chaque version nécessite un fichier d’origine de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony vérifié. Cette version du lanceur n’accepte que le fichier PUP 3.74 non modifié de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Le lanceur prépare les pipelines graphiques sur votre PC.

```mermaid
flowchart TD
    subgraph Dev["Compilation par le développeur"]
        A["Traduire le code Vita en C"] --> B["Compiler pour Windows x64"]
    end
    subgraph PC["Configuration par le joueur"]
        C["Vérifier le jeu et le correctif"] --> D["Sélectionner l’environnement d’exécution correspondant"]
        D --> E["PS Vita 3.74 · Sony / PUP / 📂"]
        E --> F["Préparer les pipelines graphiques"]
        F --> G["Démarrer avec le profil local"]
    end
    B --> C
```

[Vérifier votre édition](Setup.md) · [Consulter les étapes sous forme de tableau](#suivre-les-étapes-dun-lancement) · [Préparation des shaders](#préparation-des-shaders)

## Suivre les étapes d’un lancement

**📦 Version 0.0.1 · <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64 · 31 décembre 2026**

<a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> 159.0.4402.78 · <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Python</a> 3.15.2 · <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> 26.06

La version portable 0.0.1 utilise <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> 159.0.4402.78 dans le dossier <code>App/WebView2</code>. La mise à jour du runtime du système ne modifie pas cette copie. La licence de la version 26.06 de <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> incluse dans l’archive figure dans <code>App/Nativ/7zip/License.txt</code>.

La version portable inclut <a href="https://dotnet.microsoft.com/"><picture><img src="../../../docs/marks/dotnet.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> et <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a>. Si la fenêtre reste vide, vérifiez que le dossier <code>App</code> est présent et extrayez à nouveau l’archive dans un autre dossier. Le jeu nécessite un pilote <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> fourni par le fabricant de votre carte graphique ou de votre PC.

📦 [Installation](Installation.md) · 👤 [Transférer un profil](Profiles.md) · 🛟 [Aide au démarrage](../SUPPORT.md)

| Étape | Déroulement | Points à vérifier |
| --- | --- | --- |
| **Démarrage rapide** | Le lanceur détecte la région et la version de votre exemplaire du jeu et sélectionne automatiquement l’exécutable <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> correspondant, déjà compilé. Votre PC n’a pas à compiler le code du jeu. | [Composants de la compilation](Projects.md#ce-quutilise-reclassified) |
| Sélection de l’édition | Le lanceur choisit automatiquement l’exécutable déjà compilé correspondant à l’identifiant du titre et à la version du jeu. | [1.00 · 1.02](Editions.md) |
| Préparation locale | Les fichiers du jeu et le logiciel système sont vérifiés séparément. | [Importation et logiciel système](Installation.md) |
| Préparation du rendu graphique | Les paramètres graphiques sélectionnés déterminent quels pipelines doivent être prêts. | [Cache de shaders](#préparation-des-shaders) |
| Jeu | L’environnement d’exécution traite les appels du jeu et soumet les commandes de rendu. | [Temps par image et mémoire](Performance.md) |

## Qu’est-ce qui est compilé sur mon PC ?

Après avoir changé de carte graphique ou mis à jour son pilote, vérifiez que les shaders sont prêts.

| Question | Réponse |
| --- | --- |
| Qu’est-ce que le recompilateur statique ? | C’est l’[outil de <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) qui traduit en C les instructions du processeur de la <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita. |
| Qu’est-ce que <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified ? | Le lanceur détecte la région et la version de votre exemplaire du jeu et sélectionne automatiquement l’exécutable <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> correspondant, déjà compilé. Votre PC n’a pas à compiler le code du jeu. |
| Puis-je compiler le jeu à partir de ce dépôt ? | Pour compiler la préversion 0.0.2, il faut aussi le ZIP Windows d’origine de la version 0.0.1. Il fournit les ressources et les exécutables précompilés. |

<details><summary>🔎 Exemple concret · Que change l’installation d’une mise à jour du jeu ?</summary>

Prenons une copie <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;américaine portant l’identifiant PCSE00097. L’identifiant du titre reste le même lorsque la version du jeu change.

| Votre exemplaire | Ce que le lanceur sélectionne | Liste de contrôle |
| --- | --- | --- |
| Jeu de base seulement | L’environnement d’exécution de PCSE00097 en version 1.00 | [Jeu de base](Setup.md#pcse00097-100) |
| Jeu de base avec la mise à jour 1.02 correspondante | L’environnement d’exécution <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;américain pour la version 1.02 | [Jeu mis à jour](Setup.md#pcse00097-102) |

Attendez la fin de l’importation. Si le lanceur vous le demande, préparez les shaders pour votre carte graphique, puis sélectionnez « Jouer ».

</details>

## Avant de jouer

1. **Sélection des données d’entrée.** L’identifiant du titre et la version permettent d’identifier l’exécutable du jeu utilisé pour un test donné.
2. **Traduction statique.** Avant l’exécution, la chaîne d’outils traduit en C le code <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM et Thumb.
3. **Démarrage rapide** · Après avoir changé de carte graphique ou mis à jour son pilote, vérifiez que les shaders sont prêts.

## Pendant le jeu

[📊 Mesurer les temps par image](Performance.md#choisir-un-test) · [💡 Comparer les résultats des tests d’éclairage](Performance.md#test-déclairage-de-la-mission-1) · [🎛️ Régler les graphismes](PLAYER.md#graphismes-et-performances)

| Composant | Responsabilité |
| --- | --- |
| Environnement d’exécution | Fournit les services <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita appelés par le programme traduit |
| Couche graphique | Transpose les opérations graphiques <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM de la <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita sur le GPU hôte via <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU et <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan |
| Lanceur de bureau | Sélectionne un profil et gère les paramètres locaux |
| Menu en jeu | Permet de modifier les paramètres en cours de partie et les partage avec le lanceur |

Une compilation réussie met à l’épreuve la traduction et la chaîne d’outils. La vérification du paquet confirme la présence des fichiers attendus. Un [test de lancement](Editions.md#tests-de-lancement) vérifie l’environnement d’exécution sélectionné, l’enregistrement de la session et le retour au lanceur. Une session en mission permet de tester les commandes et le rendu en jeu. Chaque résultat répond à une question différente.

## Préparation des shaders

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ traduit en <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V les programmes <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP pris en charge. Un pipeline graphique associe les shaders à l’état de rendu nécessaire à un appel de dessin. Le lanceur vérifie les variantes préparées pour le jeu et les paramètres de rendu sélectionnés. Un changement de pilote ou de cache peut néanmoins ralentir le premier passage dans une scène.

## Données locales et accès au réseau

| Action | Flux de données |
| --- | --- |
| Rechercher dans « Informations » ou consulter votre profil | L’interface <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 lit le contenu local. |
| Jouer hors ligne | Le profil actif conserve les paramètres, les sauvegardes et les résultats locaux sur le PC. |
| Actualiser le [mur des soutiens](Projects.md#mur-des-soutiens) | Le lanceur lit un fichier JSON public sur <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub sans s’authentifier. Il conserve localement la dernière liste valide. |
| Télécharger le logiciel système | Le téléchargement depuis le site de <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> nécessite une connexion Internet. La vérification d’un PUP d’origine ou d’un dossier 3.74 déjà préparé fonctionne hors ligne. |
| Rechercher des mises à jour | Dans cette version, le lanceur lit localement le numéro de version installé. Si un dépôt de mises à jour est configuré, le lanceur peut rechercher la dernière version publique sur <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub. Le bouton de téléchargement ouvre la page de cette version dans votre navigateur. |
| Ouvrir un guide externe | Le navigateur du système se connecte au site sélectionné. |
| Exporter un profil | Le lanceur crée une archive ZIP non chiffrée à l’emplacement choisi. |

Le lanceur vérifie la liste à la première ouverture de l’écran d’accueil, environ une fois par heure tant qu’il reste visible et au rétablissement de la connexion. En cas d’échec, il réessaie une minute plus tard. Le délai entre les tentatives suivantes peut atteindre 15 minutes. Les vérifications sont suspendues lorsque l’écran d’accueil est masqué.

[<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Liste officielle · GitHub Gist](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae) · Le lanceur ne consulte la liste qu’à l’adresse définie par le développeur. Modifier une copie locale ne change rien pour les autres joueurs.

La copie locale contient les pseudos, les [niveaux d’abonnement](https://boosty.to/vasyanvc) et les montants des [dons ponctuels](https://boosty.to/vasyanvc/donate) en roubles. Le lanceur conserve la liste affichée pendant que vous effectuez une recherche ou scannez un code QR. Fermez le code agrandi et le mur déployé pour voir une mise à jour en attente.

La requête ne contient ni votre pseudo local, ni les fichiers du jeu, ni votre profil, ni vos informations de paiement. L’hébergeur peut voir l’adresse réseau et les en-têtes de la requête. Une réponse absente ou invalide n’empêche pas de jouer.

Les profils locaux séparent les paramètres de chaque joueur. D’autres utilisateurs de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows ayant accès aux fichiers correspondants pourraient les lire.

## Crédits et périmètre

<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified s’appuie sur [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ). Pour les technologies du système hôte, consultez [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/) et [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/). Ce dépôt de documentation ne distribue ni environnement d’exécution ni contenu de jeu appartenant à des tiers.

<details>
<summary>Explorer <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ par sujet</summary>

| Question | Documentation de <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ |
| --- | --- |
| Comment le code de la <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita devient-il un programme natif ? | [Architecture](https://github.com/TheLostPantheon/nativ/blob/main/docs/architecture.md) |
| Quel composant fournit les services qu’un jeu attend de la console ? | [Environnement d’exécution](https://github.com/TheLostPantheon/nativ/blob/main/docs/runtime.md) |
| Comment le compilateur traduit-il les programmes graphiques ? | [Compilateur de shaders](https://github.com/TheLostPantheon/nativ/blob/main/docs/shader-compiler.md) |
| Comment <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ vérifie-t-il ses résultats ? | [Vérification](https://github.com/TheLostPantheon/nativ/blob/main/docs/verification.md) |

Ces guides suivent la branche principale de <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ. Pour connaître les versions et les éditions effectivement testées ici, consultez l’[historique des tests de <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../CHANGELOG.md#résultats-des-tests).

</details>

## Glossaire

| Terme | Signification dans ce projet |
| --- | --- |
| AOT | Traduction et compilation du code du jeu avant le lancement. |
| <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM et Thumb | Jeux d’instructions utilisés par le programme d’origine du processeur central. |
| ABI | Règles d’appel qui déterminent comment les fonctions reçoivent leurs arguments et renvoient leurs résultats. |
| HLE | Émulation de haut niveau d’un service système nécessaire au programme traduit. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM | Interface graphique de la <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita qui sert à soumettre les commandes de rendu. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP | Format des programmes du GPU de la <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita pris en charge par la chaîne de traduction. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V | Représentation intermédiaire des programmes de shaders utilisés avec <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. |
| Identifiant du titre | Identifiant régional tel que PCSE00097. Il reste identique pour les mises à jour correspondantes du jeu. |
| PKG et PUP | Le premier est un paquet du jeu ou d’un correctif, le second une mise à jour du logiciel système. |

---

[Premiers pas](../README.md#premiers-pas) · [Résultats des tests de performances](Performance.md) · [Mentions légales des composants](../../../docs/NOTICES.txt)

## À propos de Reclassified

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ traduit à l’avance les instructions <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM et Thumb du jeu en C. Un compilateur natif produit ensuite l’exécutable pour PC. Au lancement, <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified associe l’édition sélectionnée à son environnement d’exécution, vérifie les fichiers et charge votre profil. Vous pouvez jouer en local sans installer d’émulateur <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita distinct ni créer de compte en ligne.

**Ce qui change sur PC.** [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) a intégré l’environnement d’exécution à un lanceur de bureau et à une superposition en jeu. Plusieurs joueurs peuvent partager une installation tout en conservant leurs propres sauvegardes, commandes, HUD et historiques de trophées. Passez de la souris à la manette, déplacez un élément du HUD ou comparez le temps par image avant et après une modification des graphismes. À votre retour dans le lanceur, vous pouvez vérifier le même profil.

<details open><summary><strong>🖥️ De la <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita au PC</strong></summary>

#### Ce qui a changé depuis la version PlayStation Vita

<p><strong>Le jeu original.</strong> Sur <picture><img src="../../../docs/marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita, vous utilisez les deux sticks, l’écran tactile et le pavé tactile arrière. Le portage sur PC conserve les missions et les conditions d’obtention des trophées d’origine. Le mode multijoueur est indisponible pour le moment. Son lancement est prévu pour 2027.</p>

<p><strong>Lanceur.</strong> Créez des profils avec leurs propres sauvegardes et réglages. Faites une recherche dans le guide, gérez la musique de fond et consultez la liste des soutiens du projet. Pour vérifier les mises à jour, une source doit être configurée. Choisissez parmi 27 avatars et suivez votre temps de jeu. Vous pouvez transférer votre profil avec vos réglages et votre progression dans un fichier ZIP. L’affichage, les graphismes, le son, les commandes et le HUD sont préconfigurés pour le premier profil.</p>

<p><strong>Préparation du jeu.</strong> Importez les fichiers de votre exemplaire du jeu, choisissez la mise à jour qui correspond à votre édition et sélectionnez une langue disponible pour cette région. Ouvrez la base de données pour retrouver les fichiers du jeu, les sauvegardes et les journaux.</p>

<p><strong>Shaders.</strong> Avant de lancer le jeu, préparez les shaders connus pour votre GPU. Le pilote peut encore avoir à traiter certains effets lors de leur première apparition.</p>

<p><strong>Audio.</strong> Choisissez une sortie filaire ou <picture><img src="../../../docs/marks/bluetooth.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth reconnue par <picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows. Testez les canaux, ajustez le décalage audio et réglez séparément le volume général et celui des effets, des voix et de la musique.</p>

<p><strong>Affichage.</strong> Choisissez le moniteur, le mode d’affichage, la synchronisation verticale et le champ de vision. Sur PC, la limite par défaut est de 60 FPS. Vous pouvez revenir à la cible d’origine de 30 FPS. Des limites plus élevées sont à l’étude.</p>

<p><strong>Couleurs.</strong> Comparez la même image avant et après l’étalonnage. Réglez la luminosité, le contraste, le gamma, la saturation, la température de couleur, la teinte, les ombres et les hautes lumières.</p>

<p><strong>Graphismes.</strong> Choisissez le GPU et la résolution de rendu. Réglez les ombres, le filtrage des textures, les reflets spéculaires, les halos et l’effet de diffusion lumineuse (bloom). La version 1.02 permet aussi de régler le niveau de détail des textures et des modèles.</p>

<p><strong>Qualité d’image.</strong> Utilisez <picture><img src="../../../docs/marks/amd.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR pour l’anticrénelage ou la mise à l’échelle sans génération d’images. Désactivez FSR pour régler séparément l’anticrénelage SMAA et la netteté CAS.</p>

<p><strong>Suivi des performances.</strong> Suivez les FPS, le temps de rendu par image, la charge du processeur et la lecture audio en jeu. L’aperçu du lanceur utilise des données d’exemple.</p>

<p><strong>Commandes.</strong> Reconfigurez le clavier, la souris et la manette. Remplacez les gestes tactiles par des touches ou des boutons pour lancer une grenade ou retenir votre souffle. Les indications suivent la configuration choisie.</p>

<p><strong>Manettes.</strong> Choisissez une disposition pour votre manette ou personnalisez les commandes. Activez le passage automatique entre la souris et la manette. Testez les sticks et réglez la zone morte. Les manettes compatibles permettent de viser au gyroscope et prennent en charge les vibrations. Les vibrations fonctionnent sur les manettes testées par le développeur.</p>

<p><strong>HUD et superposition.</strong> Prévisualisez le HUD des différents modes, déplacez, redimensionnez ou masquez ses éléments et enregistrez vos préréglages. Définissez un raccourci pour modifier les réglages sans interrompre la partie. Dans la version 1.02, un bref éclat rouge confirme l’élimination d’un ennemi. L’indicateur de posture montre si vous êtes debout, accroupi ou allongé.</p>

<p><strong>Trophées.</strong> Filtrez les 34 trophées d’origine par grade ou par état, consultez votre progression lorsqu’elle est disponible et ouvrez un guide. Les trophées obtenus restent dans le profil et ne sont pas synchronisés avec le <picture><img src="../../../docs/marks/playstation.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Network.</p>

<p><strong>Entraînement et codes de triche.</strong> Passez les vidéos des opérations ou essayez l’un des huit modificateurs de combat disponibles en version 1.02, comme les munitions illimitées. Passer les vidéos ne lance pas l’entraînement. La progression et les trophées de l’entraînement ne sont pas transférés au profil principal.</p>

<p><strong>Données conservées.</strong> Si vous quittez l’entraînement normalement, vos réglages de course automatique et de sous-titres sont conservés. Les scores modifiés et les trophées débloqués directement par des codes de triche sont enregistrés dans le profil sélectionné.</p>

#### Avant le premier lancement

<p>Créez un profil, vérifiez la langue du menu et ouvrez « Préparer le jeu ». Si plusieurs éditions sont disponibles, comparez le code régional à celui de votre exemplaire avant de choisir la langue du jeu.</p>

<p>Vérifiez séparément les fichiers du jeu et le logiciel système. En cas d’échec, sélectionnez les bons fichiers dans la fiche correspondante et relancez la vérification. Vérifiez ensuite que les shaders sont prêts.</p>
</details>

## Jeu d’origine

[<picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Black Ops Declassified](https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified) est sorti sur <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita en 2012. Ses missions courtes ont été conçues pour une console portable. Le mode « Opérations » comprend dix missions, « Contre-la-montre » propose cinq défis chronométrés et « Hostiles » mesure combien de temps vous résistez à des vagues successives d’ennemis. Le jeu d’origine proposait aussi un mode multijoueur.

La version actuelle permet de jouer en local. [Le mode multijoueur est prévu pour 2027.](ROADMAP.md#multijoueur) Pour le moment, le projet ne se connecte ni aux serveurs officiels du jeu ni à un compte en ligne et ne synchronise pas les trophées <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation. Consultez les [modes d’origine](https://gamerliving.net/review/a-trial-in-fps-on-the-ps-vita-call-of-duty-black-ops-declassified-review/) et la [liste des trophées <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita](https://www.truetrophies.com/game/call-of-duty-black-ops-declassified/trophies).

## Guide de référence du lanceur

<details open><summary><strong>⚙️ Des instructions <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM au rendu d’une image</strong></summary>

#### Les étapes de la recompilation statique

<p>L’analyseur repère les limites des fonctions et les branchements entre elles. Le processeur de la <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita prend en charge deux modes d’encodage des instructions, <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> et Thumb. Pour décoder une instruction, il faut connaître son adresse et le mode d’exécution.</p>

<p>Le recompilateur décrit en C l’effet des instructions sur les registres, les indicateurs et les branchements. Par exemple, il conserve le lien entre un branchement conditionnel et les indicateurs définis par l’opération précédente. Cette traduction du code machine ne restitue ni les noms de variables ni les commentaires des auteurs.</p>

<p>Le compilateur du PC produit à l’avance un programme x64 à partir de ce code C et de l’environnement d’exécution. C’est pourquoi on parle de recompilation « statique ». Le jeu n’a plus à retraduire toutes les fonctions à chaque lancement. La préparation des shaders du GPU est une étape distincte.</p>

#### Mémoire, appels système et compatibilité

<p>Sur la <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita, une adresse mémoire se rapporte à l’espace d’adressage du jeu. L’environnement d’exécution l’associe à une zone de mémoire du PC. Lors d’un appel de fonction, il suit les règles de l’interface binaire d’application (ABI) pour trouver les arguments et savoir où écrire le résultat.</p>

<p>Les modules traduits traitent certains appels. Pour les autres, l’environnement d’exécution reproduit la fonction système requise par émulation de haut niveau (HLE). Par exemple, quand le jeu lit un fichier, il attend les données et le code de retour dans un format précis.</p>

<p>Cette approche associe du code compilé à l’avance à l’émulation de certains services. Les fonctions et leurs liaisons sont prévues pour un jeu précis. Un autre exécutable peut avoir des adresses, des branchements et une liste d’importations différents.</p>

#### De la commande de rendu à l’image

<p>La logique du jeu détermine ce qu’il faut afficher. Le système de rendu traite les commandes <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM et prépare les ressources du GPU. Les shaders effectuent certains calculs, comme la transformation des sommets et la détermination de la couleur des pixels.</p>

<p>Le cache permet au jeu de réutiliser les données déjà préparées. Si vous changez de carte graphique ou de pilote, vérifiez dans le lanceur si les shaders sont prêts. Leur préparation ne supprime pas vos sauvegardes.</p>
</details>

<details open><summary><strong>🎨 Traduction du code <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM, préparation des shaders et cache</strong></summary>

#### Rétro-ingénierie et recompilation statique

<p>La rétro-ingénierie étudie les échanges entre un programme et son environnement d’exécution. Pour prendre en charge une manette, il faut par exemple savoir quand le jeu lit les entrées, dans quel ordre il reçoit l’état des boutons et comment il interprète la plage de valeurs de chaque axe.</p>

<p>La décompilation traduit les instructions machine en langage de haut niveau. Les noms de variables, les commentaires et la structure du projet d’origine peuvent se perdre. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified n’a pas besoin des fichiers sources du studio, ne les modifie pas et ne les distribue pas.</p>

<p>La version actuelle de <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified pour Windows traduit à l’avance les instructions <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> en C et compile le résultat pour x64. Le code obtenu reproduit la logique du jeu. Même si le paquet ne contient pas le projet source du studio, les droits de reproduction, d’adaptation et de distribution de ce code doivent être examinés séparément.</p>

<p>Un émulateur de console généraliste vise plusieurs programmes d’une même plateforme. Ici, l’environnement d’exécution reproduit certains services système pour un seul jeu. Le lanceur vérifie le contenu des éditions compatibles, prépare les fichiers de travail locaux et transmet les réglages du profil. Renommer le dossier d’un autre jeu ne le rend pas compatible.</p>

#### Fonctionnement

<p><a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a><strong>.</strong> <a href="https://github.com/TheLostPantheon"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;TheLostPantheon</a> et les contributeurs de <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ ont développé le recompilateur statique et l’environnement d’exécution.</p>

<p><strong>Recompilation.</strong> Lors de la création de l’application, le recompilateur traduit les instructions <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> en code source C. Un compilateur produit ensuite un exécutable pour <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. Cette traduction n’est pas répétée à chaque lancement.</p>

<p><strong>Préparation locale.</strong> Le lanceur vérifie et décompresse les données sélectionnées, prépare la bibliothèque et applique le profil actif. Il crée les fichiers de travail, la configuration et les caches. Les niveaux, les textures et le son nécessitent toujours vos données de jeu.</p>

<p><strong>Pendant l’exécution.</strong> L’environnement d’exécution gère les appels système, les entrées et le son. La version PC utilise <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> et l’API graphique <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. La préparation des shaders réduit la charge de rendu. Les performances varient selon le GPU, le pilote et la résolution.</p>

#### Shaders, cache et préparation au lancement

<p><strong>Objet.</strong> Les shaders décrivent les opérations que le processeur graphique effectue pour produire l’image. La préparation traite à l’avance les variantes connues pour réduire le travail au premier affichage d’une scène. La traduction des instructions du processeur central est une opération distincte.</p>

<p><strong>Vérification avant le lancement.</strong> Après avoir vérifié le jeu et le logiciel système, lancez la compilation des shaders. Le lanceur vérifie le résultat et enregistre localement la fin de la préparation. Attendez que « Jouer » soit disponible. En cas d’interruption, vous devrez peut-être relancer l’opération.</p>

<p><strong>Délais au premier lancement.</strong> Même après la préparation, le pilote peut avoir besoin de traiter certaines scènes lors de la première utilisation, en particulier après une mise à jour ou une réinitialisation du cache.</p>

#### Comment fonctionne la compilation des shaders

<p><strong>Programmes GPU.</strong> Pour les programmes <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP pris en charge, <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> traduit les instructions graphiques en <a href="https://www.khronos.org/spirv/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V</a>. Sous <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, le moteur <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan®</a> accepte cette représentation intermédiaire. Les programmes intégrés de traitement d’image et les shaders issus des ressources du jeu ont des origines distinctes.</p>

<p><strong>Préparation des pipelines.</strong> Le rendu d’un objet nécessite des shaders et un état de rendu compatible. Ensemble, ils forment un pipeline graphique. Le lanceur prépare les combinaisons connues à l’avance. Le pilote peut réutiliser les résultats de compilation lors des lancements suivants.</p>

<p><strong>Signification de « Shaders prêts ».</strong> La vérification compare les modules connus aux modules compilés avec succès. Les variantes ignorées pour l’échelle choisie sont comptées séparément. Elle contrôle la préparation des pipelines, les erreurs et l’enregistrement local dans warm.txt. Le résultat vaut pour la configuration vérifiée.</p>

<p><strong>Quand relancer la préparation.</strong> L’état de préparation conserve des informations sur les exécutables, la liste des shaders et l’échelle de rendu. Certaines entrées locales contiennent les chemins des fichiers, leur taille et leur date de modification. Les pilotes peuvent supprimer des entrées du cache. Sur le PC de destination, préparez les shaders au lieu de copier le relevé de préparation. Si un avertissement de version apparaît, ouvrez « Graphismes » et sélectionnez <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR 3.1.6 ou 2.3.4, même si l’effet est désactivé. Enregistrez vos modifications et vérifiez à nouveau si les shaders sont prêts.</p>
</details>

<details open><summary><strong>🧰 Outils de compilation, polices et versions des composants</strong></summary>

#### Origine du code et outils de développement

<p>Version <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Des scripts <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python</a> et <a href="https://learn.microsoft.com/powershell/"><picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell</a> coordonnent la préparation et la compilation. <a href="https://llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM</a> et <a href="https://clang.llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Clang</a>, fournis par <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a>, compilent le code natif. L’interface hôte en <a href="https://learn.microsoft.com/en-us/dotnet/csharp/">C#</a> utilise <a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;.NET 8</a> et <a href="https://learn.microsoft.com/dotnet/desktop/winforms/"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows Forms</a>. <a href="https://developer.microsoft.com/microsoft-edge/webview2/"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> affiche l’interface locale en <a href="https://developer.mozilla.org/en-US/docs/Web/HTML"><picture><img src="../../../docs/marks/html5.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HTML</a>, <a href="https://developer.mozilla.org/en-US/docs/Web/CSS"><picture><img src="../../../docs/marks/css3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CSS</a> et <a href="https://developer.mozilla.org/en-US/docs/Web/JavaScript"><picture><img src="../../../docs/marks/javascript.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;JavaScript</a>.</p>

<p><strong>Graphismes et médias.</strong> Le projet utilise <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> et <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. Le <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a> s’appuie sur du code de shaders et des tables de correspondance publiés. <a href="PLAYER.md#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR</a> exploite des informations provenant des images précédentes. La version actuelle prend en charge FSR 3.1.6 et 2.3.4 sans génération d’images. L’inventaire de <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> mentionne également le décodage multimédia par <a href="https://github.com/FFmpeg/FFmpeg"><picture><img src="../../../docs/marks/ffmpeg.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FFmpeg</a>, <a href="https://github.com/Thealexbarney/LibAtrac9"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9</a> et les coefficients <a href="https://github.com/vgmstream/vgmstream"><picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE‑VAG</a> de <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream. Le contenu réel du paquet dépend de la plateforme et de la version.</p>

<p><strong>Sources et mentions.</strong> Le fichier <a href="https://github.com/TheLostPantheon/nativ/blob/main/THIRD_PARTY.md"><code>THIRD_PARTY.md</code></a> du projet d’origine recense les contributions issues de <a href="https://github.com/Vita3K/Vita3K"><picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K</a>, de la base d’identifiants de <a href="https://github.com/vitasdk"><picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a> et des bibliothèques auxiliaires. <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL utilise la licence <a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a> et <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9 la licence <a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a>. Consultez chaque composant pour connaître la version, les conditions et le texte des mentions applicables.</p>

#### Polices du lanceur, du HUD et des boutons

<p><a href="https://fonts.google.com/specimen/Onest"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest</a><strong>.</strong> L’interface principale utilise la police variable <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest intégrée au lanceur. Certaines superpositions utilisent la même famille. Les libellés des touches emploient un jeu de glyphes issu d’<picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest. © 2021 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest Project Authors. <a href="https://openfontlicense.org/open-font-license-official-text/"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1</a>.</p>

<p><strong>Polices système.</strong> Les identifiants d’édition et certaines valeurs numériques utilisent des polices à chasse fixe, dont <a href="https://learn.microsoft.com/en-us/typography/font-list/consolas"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Consolas</a> si elle est disponible. L’interface prévoit <a href="https://learn.microsoft.com/en-us/typography/font-list/segoe-ui"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Segoe UI</a> et une police générique sans empattement comme solutions de repli. <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows peut fournir les glyphes manquants. Référencer une police installée ne confère aucun droit de redistribution de son fichier.</p>

<p><a href="https://github.com/googlefonts/roboto-3-classic"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed</a> et <a href="https://github.com/Outfitio/Outfit-Fonts"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit</a>. L’arborescence des sources contient <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed en caractères latins et cyrilliques pour l’interface native, ainsi qu’<picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit parmi les ressources de la marque. Leur présence ne signifie pas que chaque vue les utilise. © 2011 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Project Authors. © 2021 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit Project Authors. Les deux polices sont sous <picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1.</p>

<p><strong>Interface du jeu d’origine.</strong> Pour certains exemples du HUD, l’outil de compilation lit les contours et les chasses des glyphes dans la ressource fonts.gfx du jeu, sous le nom interne <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Helvetica Medium Condensed. Cette source distincte n’est pas couverte par les licences libres des polices du lanceur. L’utilisation et la publication de ces exemples nécessitent un examen séparé.</p>

#### Versions et conditions de licence des composants

<p><strong>Outils de compilation.</strong> La chaîne d’outils <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a> contient <a href="https://llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM</a>/Clang, <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python 3.14</a> et <a href="https://github.com/libffi/libffi"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;libffi</a>. Les mentions relatives à ces paquets de développement figurent ici, notamment la licence <a href="https://www.apache.org/licenses/LICENSE-2.0"><picture><img src="../../../docs/marks/apache.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apache 2.0</a> avec les exceptions <picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM. L’application compilée fonctionne sans installation séparée de ces outils.</p>

<p>Interface du lanceur sous <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. La version x64 utilise <a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft <picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;.NET</a> 8.0.34 et <a href="https://developer.microsoft.com/microsoft-edge/webview2/">Microsoft Edge <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> SDK 1.0.4370.26. Le SDK relie l’application hôte à l’interface. Le composant <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution">WebView2 Runtime</a> installé se met à jour séparément et peut porter un autre numéro de version. Consultez les <a href="Notices.md">mentions légales des composants</a> pour connaître les versions et les textes des licences.</p>

<p><a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> © 1999–2026 <a href="https://www.7-zip.org/license.txt">Igor Pavlov</a>. La notice de référence concerne l’utilitaire d’archivage externe <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip 26.05. La majeure partie du code relève de la <a href="https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html"><picture><img src="../../../docs/marks/gnu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GNU LGPL</a> et certaines parties de la licence <a href="https://opensource.org/license/bsd-3-clause"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;BSD 3-Clause</a>. La restriction <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;unRAR s’applique à des portions du code et limite notamment le développement d’un compresseur <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR compatible. Si votre version diffère, consultez son fichier License.txt.</p>

<p><strong>Images, compression et audio.</strong> Les sources incluent <a href="https://github.com/nothings/stb"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image</a> et <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image_write pour la lecture et l’écriture d’images, au choix sous licence <a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a> ou dans le domaine public. La notice de <a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a> 1.3.1 présente les conditions de Jean-loup Gailly et de Mark Adler. Les coefficients <a href="https://github.com/vgmstream/vgmstream"><picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE-VAG</a> de <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream sont utilisés sous licence <a href="https://opensource.org/license/isc"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ISC</a>.</p>
</details>

---

<sub>[↑ Retour à la documentation de référence](README.md#documentation-de-référence) · [Tous les guides](README.md) · [Obtenir de l’aide](../SUPPORT.md#diagnostic-par-symptôme)</sub>
