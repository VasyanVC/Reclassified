# De la PS Vita à Windows

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/TECHNOLOGY.md) **[<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](TECHNOLOGY.md)** [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/TECHNOLOGY.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/TECHNOLOGY.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#premiers-pas) › [Tous les guides](README.md) › [🧩 Référence du projet](README.md#référence-du-projet)</sub>

[Schéma de lancement](#schéma-de-lancement) · [Glossaire](#glossaire) · [Jeu original](#jeu-original) · [Crédits et projets connexes](Projects.md#crédits)

<sub>Cette page décrit la version interne de <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows. Pour les futurs ports, voir la [feuille de route de la plateforme](ROADMAP.md#ordre-des-portages).</sub>

## Schéma de lancement

Le développeur traduit le code de jeu et les versions de l'exécutable <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows à l'avance. Le lanceur sélectionne un runtime qui correspond à votre titre ID et la version du jeu. La [cible du logiciel système](Installation.md#4-configurer-le-logiciel-système) est 3.74 ou ultérieure. Chaque version a besoin d'un fichier <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony original vérifié. Cette version accepte le PUP non modifié de Sony pour la version 3.74 seulement. Le lanceur prépare les pipelines graphiques sur votre PC.

```mermaid
flowchart TD
    subgraph Dev["Compilation par le développeur"]
        A["Traduire le code Vita en C"] --> B["Compiler pour Windows x64"]
    end
    subgraph PC["Configuration par le joueur"]
        C["Vérifier le jeu et le correctif"] --> D["Sélectionner l’environnement d’exécution correspondant"]
        D --> E["Version actuelle : vérifier le fichier PUP officiel 3.74"]
        E --> F["Préparer les pipelines graphiques"]
        F --> G["Démarrer avec le profil local"]
    end
    B --> C
```

[Vérifier votre édition](Setup.md) · [Consulter les étapes sous forme de tableau](#suivre-les-étapes-dun-lancement) · [Préparation des shaders](#préparation-des-shaders)

## Suivre les étapes d’un lancement

| Étape | Que se passe-t-il? | Quoi vérifier |
| --- | --- | --- |
| Compilation par le développeur | Les instructions de jeu sont traduites à l'avance et compilées avec l'exécution. | [Construire des composants](Projects.md#ce-quutilise-reclassified) |
| Sélection de l'édition | Le lanceur jumele le titre ID et la version à l'un des six runtimes emballés. | [Huit colis vérifiés](Editions.md) |
| Préparation locale | Les fichiers de jeu et les logiciels système sont vérifiés séparément. | [Importation et firmware](Installation.md) |
| Préparation des graphiques | Les paramètres graphiques sélectionnés déterminent quels pipelines doivent être prêts. | [Cache d'ombre](#préparation-des-shaders) |
| Jeu | Le jeu de services d'exécution appelle et soumet le travail graphique. | [Temps par image et mémoire](Performance.md) |

## Qu'est-ce qui est compilé sur mon PC ?

Le lanceur prépare des pipelines graphiques pour votre GPU. Le code du jeu a déjà été compilé. Si la préparation se déroule à nouveau après une mise à jour du pilote, vérifiez l'état de préparation du shader avant d'importer à nouveau le jeu. · [préparation à l'ombre](Installation.md#mises-à-jour)

| Question | Réponse |
| --- | --- |
| Qu'est-ce que le recompilateur statique? | L'[outil en <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ) qui traduit les instructions <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita CPU en C. |
| Qu'est-ce que <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified? | Un port spécifique au jeu construit en utilisant la recompilation statique. Le lanceur sélectionne un exécutable préconstruit pour votre édition et votre version. · [édition et version](Setup.md#choisir-votre-exemplaire-du-jeu) |
| Puis-je compiler le jeu à partir de ce dépôt ? | Le dépôt ne contient que la documentation et les ressources du projet. Il ne comprend ni le kit exécutable ni un kit de version source. |

<details><summary>🔎 Exemple travaillé · Qu'est-ce qui change lorsque j'installe une mise à jour de jeu ?</summary>

Considérez une copie <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US avec le titre ID PCSE00097. Le titre ID reste le même lorsque la version du jeu change.

| Votre exemplaire | Ce que le lanceur sélectionne | Liste de contrôle |
| --- | --- | --- |
| Jeu de base seulement | L'exécution pour PCSE00097 version 1.00 | [Jeu de base](Setup.md#pcse00097-100) |
| Jeu de base avec la mise à jour correspondante 1.02 | L'exécution <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US pour la version 1.02 | [Jeu mis à jour](Setup.md#pcse00097-102) |

Le développeur a déjà compilé les deux runtimes. Si le lanceur vous demande de préparer à nouveau des shaders, cette étape concerne les graphiques sur votre PC. Il ne reconstruit pas le jeu exécutable. Voyez comment les autres éditions partagent les runtimes. · [Voir comment les autres éditions partagent les environnements d’exécution](Editions.md#lire-le-tableau)

</details>

## Avant de jouer

1. Sélection d'entrée. Un titre ID et une version identifient l'exécutable de jeu utilisé pour un test particulier.
2. **Traduction statique.** La chaîne d'outils traduit le code <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM et Thumb en C à l'avance.
3. **Compilation des hôtes.** Un compilateur produit le code natif <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. Les contrôles d'emballage comparent le résultat avec l'exécutable dans le colis d'essai.

## Pendant le jeu

[📊 Mesurer les temps par image](Performance.md#choisir-un-test) · [💡 Comparer les résultats des tests d’éclairage](Performance.md#test-déclairage-de-la-mission-1) · [🎛️ Ajuster les graphiques](PLAYER.md#graphismes-et-performances)

| Composante | Responsabilité |
| --- | --- |
| Temps d'exécution | Fournit les services <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita les appels de programme traduits |
| Couche graphique | Cartes <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM graphiques fonctionnent à l'hôte GPU à <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU et <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan |
| Lanceur de bureau | Sélectionne un profil et gère les paramètres locaux |
| Menu dans le jeu | Exposes paramètres dans la session en cours et les partage avec le lanceur |

Une compilation réussie teste la traduction et la chaîne d'outils. Une vérification du paquet confirme la présence des fichiers attendus. Un test de lancement vérifie l'exécution sélectionnée, l'enregistrement de session et le retour au lanceur. Une session de mission fait des exercices d'entrée et de rendu pendant le gameplay. Chaque résultat répond à une question différente. · [essai de lancement](Editions.md#tests-de-lancement)

## Préparation des shaders

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ traduit les programmes <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP pris en charge vers <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V. Un pipeline graphique combine des shaders avec l'état de rendu nécessaire pour un tirage. Le lanceur vérifie les variantes préparées pour le jeu sélectionné et les paramètres de rendu. Un changement de pilote ou de cache peut encore ralentir la première visite d'une scène.

## Données locales et accès au réseau

| Décision | Débit de données |
| --- | --- |
| Rechercher des informations ou afficher votre profil | L'interface <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 lit le contenu local. |
| Jouer hors ligne | Le profil actif stocke les paramètres, enregistre et enregistre les enregistrements locaux sur le PC. |
| Rafraîchir le tableau d'appui · [Liste des soutiens](Projects.md#liste-des-soutiens) | Le lanceur lit un fichier public JSON de <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub sans se connecter. Il conserve la dernière liste valide localement. |
| Télécharger le logiciel système | Si vous choisissez Télécharger, le lanceur contacte <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony et vérifie le fichier avant de l'installer. Vous pouvez également fournir votre propre PUP original. |
| Rechercher des mises à jour | Cette version lit la version installée localement. Avec un dépôt de mise à jour configuré, le lanceur peut vérifier <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub pour la dernière version publique. Le bouton de téléchargement ouvre la version dans votre navigateur. |
| Ouvrir un guide externe | Le navigateur du système se connecte au site sélectionné. |
| Exporter un profil | Le lanceur écrit un ZIP non chiffré à la destination choisie. |

Le lanceur vérifie la liste la première fois que vous ouvrez l'écran d'accueil, environ une fois par heure pendant qu'il est visible et lorsque votre connexion revient. Si un chèque échoue, la première réessayer est une minute plus tard. D'autres tentatives sont espacées jusqu'à 15 minutes d'intervalle. Vérifie la pause pendant que l'écran d'accueil est caché.

La copie locale contient des surnoms, des niveaux d'abonnement et des montants uniques en roubles. Le lanceur laisse la liste que vous lisez en place pendant que vous recherchez ou scannez un code QR. Fermez le code élargi et le panneau élargi pour voir une mise à jour en attente.

La demande n'inclut pas votre surnom local, vos fichiers de jeu, votre profil ou vos détails de paiement. L'hôte peut voir l'adresse réseau et demander les en-têtes. Une réponse manquante ou non valide ne bloque pas le jeu.

Les profils locaux gardent les paramètres de chaque joueur séparés. D'autres utilisateurs <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows ayant accès aux fichiers sous-jacents peuvent être en mesure de les lire.

## Crédits et périmètre

Les versions <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified sur [<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ). Voir [<picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL](https://www.libsdl.org/) et [<picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan](https://www.vulkan.org/) pour les technologies hôtes. Ce dépôt de documentation ne distribue aucun contenu de jeu d'exécution ou de tiers.

<details>
<summary>Explorer <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ par sujet</summary>

| Question | <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ documentation |
| --- | --- |
| Comment le code <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita devient un programme natif ? | [Architecture](https://github.com/TheLostPantheon/nativ/blob/main/docs/architecture.md) |
| Qu'est-ce qui fournit les services qu'un jeu attend de la console? | [Temps d'exécution](https://github.com/TheLostPantheon/nativ/blob/main/docs/runtime.md) |
| Comment le compilateur traduit les programmes graphiques? | [Compilateur d'ombres](https://github.com/TheLostPantheon/nativ/blob/main/docs/shader-compiler.md) |
| Comment <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ vérifie-t-il ses résultats? | [Vérification](https://github.com/TheLostPantheon/nativ/blob/main/docs/verification.md) |

Ces guides suivent la branche principale de <picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nativ. Pour les versions et éditions spécifiques testées ici, voir l'historique des tests [<picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../CHANGELOG.md#résultats-des-tests).

</details>

## Glossaire

| Durée | Signification dans ce projet |
| --- | --- |
| AOT | Traduction et compilation du code de jeu avant le lancement. |
| <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM et pouce | Ensembles d'instructions utilisés par le programme CPU original. |
| ABI | Les règles d'appel qui déterminent comment les fonctions reçoivent les arguments et les résultats de retour. |
| HLE | Une émulation de haut niveau d'un service système nécessaire au programme traduit. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM | L'interface graphique <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita utilisée pour soumettre le travail de rendu. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXP | Le format du programme <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita GPU géré par le chemin de traduction. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V | Une représentation intermédiaire pour les programmes shader utilisés avec <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. |
| ID du jeu | Un identificateur régional tel que PCSE00097. Il reste le même pour les mises à jour de jeu correspondantes. |
| PKG et PUP | Un jeu ou paquet patch et une mise à jour du logiciel système, respectivement. |

---

[Premiers pas](../README.md#premiers-pas) · [Résultats de référence](Performance.md) · [Mentions légales des composants](../../../docs/NOTICES.txt)

## À propos de Reclassified

<picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ traduit ses instructions <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM et Thumb en C à l'avance. Un compilateur natif exécute ensuite l'exécutable PC. Au lancement, <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified correspond à l'édition sélectionnée à son temps d'exécution, vérifie les fichiers et charge votre profil. Vous pouvez jouer localement sans installer un émulateur <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita séparé ou créer un compte en ligne.

**Ce qui change sur PC.** [<picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC) a intégré l'exécution avec un lanceur de bureau et une superposition dans le jeu. Utilisez une installation pour plusieurs joueurs, chacun avec ses propres sauvegardes, contrôles, HUD et l'historique du trophée. Passez de la souris au contrôleur, déplacez un élément HUD, ou comparez le temps de l'image avant et après un changement graphique. Vous pouvez vérifier le même profil lorsque vous revenez au lanceur.

<details open><summary><strong>🖥️ De <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita à PC</strong></summary>

#### Ce qui a changé depuis la version PlayStation Vita

<p>Sur <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita, le jeu utilise l’écran, les touches et les surfaces tactiles de la console. Sur PC, les indications s’adaptent au périphérique utilisé et à vos affectations.</p>

<p>Les profils conservent vos préférences. La superposition donne accès aux réglages en jeu. L’échelle du HUD, le champ de vision et la correction des couleurs modifient l’affichage. Les missions disponibles dépendent de la version du jeu.</p>

#### Avant le premier lancement

<p>Créez un profil, vérifiez la langue du menu et ouvrez « Préparer le jeu ». Comparez le code régional à celui de votre exemplaire avant de choisir la langue du jeu.</p>

<p>Vérifiez séparément les fichiers du jeu et le logiciel système. En cas d’échec, sélectionnez les bons fichiers dans la fiche correspondante et relancez la vérification. Vérifiez ensuite que les shaders sont prêts.</p>
</details>

## Jeu original

[<picture><img src="../../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Black Ops Declassified](https://www.activision.com/games/call-of-duty/call-of-duty-black-ops-declassified) est sorti pour <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita en 2012. Ses missions courtes ont été conçues pour jouer à la main. Opérations contient dix missions, Time Trials offre cinq défis chronométrés et des tests d'hostilités combien de temps vous pouvez résister aux vagues successives. L'original était aussi multijoueur.

La version actuelle prend en charge le jeu local. [Multiplayer](ROADMAP.md#multijoueur) a deux phases de lancement possibles et aucune date confirmée. Le projet ne se connecte pas actuellement aux serveurs de jeu officiels, se connecter à un compte en ligne ou synchroniser des trophées <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation. Voir les modes originaux et la [liste des trophées <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita](https://www.truetrophies.com/game/call-of-duty-black-ops-declassified/trophies). · [mode d'origine](https://gamerliving.net/review/a-trial-in-fps-on-the-ps-vita-call-of-duty-black-ops-declassified-review/)

## Référence du lanceur

<details open><summary><strong>⚙️ Des instructions <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM à un cadre rendu</strong></summary>

#### Les étapes de la recompilation statique

<p>L’analyseur repère les limites des fonctions et les branchements entre elles. Le processeur de la <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita prend en charge deux jeux d’instructions, <a href="https://www.arm.com/"><picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM</a> et Thumb. Pour décoder une instruction, il faut connaître son adresse et le mode d’exécution.</p>

<p>Le recompilateur décrit en C l’effet des instructions sur les registres, les indicateurs et les branchements. Par exemple, il conserve le lien entre un branchement conditionnel et les indicateurs définis par l’opération précédente. Cette traduction du code machine ne restitue ni les noms de variables ni les commentaires des auteurs.</p>

<p>Le compilateur du PC compile à l’avance ce code C et l’environnement d’exécution pour produire un programme x64. C’est pourquoi on parle de recompilation « statique ». Le jeu n’a plus à retraduire toutes les fonctions à chaque lancement. La préparation des shaders du GPU est une étape distincte.</p>

#### Mémoire, appels système et compatibilité

<p>Sur la <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita, une adresse mémoire se rapporte à l’espace d’adressage du jeu. L’environnement d’exécution l’associe à une zone de mémoire du PC. Lors d’un appel de fonction, il suit les règles de l’interface binaire d’application (ABI) pour trouver les arguments et savoir où écrire le résultat.</p>

<p>Les modules traduits traitent certains appels. Pour les autres, l’environnement d’exécution reproduit la fonction système requise par émulation de haut niveau (HLE). Par exemple, quand le jeu lit un fichier, il attend les données et le code de retour dans un format précis.</p>

<p>Cette approche associe du code compilé à l’avance à l’émulation de certains services. Les fonctions et leurs liaisons sont prévues pour un jeu précis. Un autre exécutable peut avoir des adresses, des branchements et une liste d’importations différents.</p>

#### De la commande de rendu à l’image

<p>La logique du jeu détermine ce qu’il faut afficher. Le système de rendu traite les commandes <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GXM et prépare les ressources du GPU. Les shaders effectuent certains calculs, comme la transformation des sommets et la détermination de la couleur des pixels.</p>

<p>Le cache permet de réutiliser les résultats déjà préparés. Si vous changez de carte graphique ou de pilote, vérifiez l’état du cache dans le lanceur. Devoir préparer à nouveau les shaders ne signifie pas que vos sauvegardes sont perdues.</p>
</details>

<details open><summary><strong>🎨 Traduction <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM, préparation shader et cache</strong></summary>

#### Rétro-ingénierie et recompilation statique

<p>La rétro-ingénierie étudie les échanges entre un programme et son environnement d’exécution. Pour prendre en charge une manette, il faut par exemple savoir quand le jeu lit les entrées, dans quel ordre il reçoit l’état des boutons et comment il interprète la plage de valeurs de chaque axe.</p>

<p>La décompilation traduit les instructions machine en langage de haut niveau. Les noms de variables, les commentaires et la structure du projet d’origine peuvent se perdre. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified ne demande pas les fichiers sources du studio, ne les modifie pas et ne les distribue pas.</p>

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

<p><strong>Quand relancer la préparation.</strong> L'état de préparation enregistre l'information sur les exécutables, la liste des shader et l'échelle de rendu. Certaines entrées locales incluent des chemins de fichiers, des tailles et des temps de modification. Les pilotes peuvent expulser les entrées en cache. Préparez des shaders sur la destination PC au lieu de copier un enregistrement de préparation. Si un avertissement de version apparaît, ouvrez Graphics et sélectionnez <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR 3.1.6 ou 2.3.4, même si l'effet est désactivé. Enregistrez vos changements et vérifiez à nouveau votre état de préparation.</p>
</details>

<details open><summary><strong>🧰 Construire des outils, des polices et des versions de composants</strong></summary>

#### Origine du code et outils de développement

<p>Version <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Des scripts <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python</a> et <a href="https://learn.microsoft.com/powershell/"><picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell</a> coordonnent la préparation et la compilation. <a href="https://llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM</a> et <a href="https://clang.llvm.org/"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Clang</a>, fournis par <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a>, compilent le code natif. L’interface hôte en <a href="https://learn.microsoft.com/en-us/dotnet/csharp/">C#</a> utilise .<a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NET 8</a> et <a href="https://learn.microsoft.com/dotnet/desktop/winforms/"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows Forms</a>. <a href="https://developer.microsoft.com/microsoft-edge/webview2/"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> affiche l’interface locale en <a href="https://developer.mozilla.org/en-US/docs/Web/HTML"><picture><img src="../../../docs/marks/html5.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HTML</a>, <a href="https://developer.mozilla.org/en-US/docs/Web/CSS"><picture><img src="../../../docs/marks/css3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CSS</a> et <a href="https://developer.mozilla.org/en-US/docs/Web/JavaScript"><picture><img src="../../../docs/marks/javascript.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;JavaScript</a>.</p>

<p><strong>Graphismes et médias.</strong> Le projet utilise <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> et <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a> s'appuie sur le code shader et les tableaux de recherche publiés. <a href="PLAYER.md#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR</a> utilise des informations provenant de cadres antérieurs. La version actuelle prend en charge FSR 3.1.6 et 2.3.4 sans génération de cadre. L'inventaire de <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a> énumère également les coefficients de décodage des médias <a href="https://github.com/FFmpeg/FFmpeg"><picture><img src="../../../docs/marks/ffmpeg.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FFmpeg</a>, <a href="https://github.com/Thealexbarney/LibAtrac9"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9</a> et <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE-VAG de <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream. Le contenu réel du paquet dépend de la plate-forme et de la version. · <a href="https://github.com/vgmstream/vgmstream">HE‑VAG</a></p>

<p><strong>Sources et mentions.</strong> Le fichier <a href="https://github.com/TheLostPantheon/nativ/blob/main/THIRD_PARTY.md">THIRD_PARTY.md</a> du projet d’origine recense les contributions issues de <a href="https://github.com/Vita3K/Vita3K"><picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K</a>, de la base d’identifiants de <a href="https://github.com/vitasdk"><picture><img src="../../../docs/marks/vitasdk.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VitaSDK</a> et des bibliothèques auxiliaires. <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL utilise la licence <a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a> et <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LibAtrac9 la licence <a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a>. Consultez chaque composant pour connaître la version, les conditions et le texte des mentions applicables.</p>

#### Polices du lanceur, du HUD et des boutons

<p><a href="https://fonts.google.com/specimen/Onest"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Onest</a><strong>.</strong> L’interface principale utilise la police variable Onest intégrée au lanceur. Certaines superpositions utilisent la même famille. Les libellés des touches emploient un jeu de glyphes issu d’Onest. © 2021 The Onest Project Authors. <a href="https://openfontlicense.org/open-font-license-official-text/"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1</a>.</p>

<p><strong>Polices système.</strong> Les identifiants d’édition et certaines valeurs numériques utilisent des polices à chasse fixe, dont <a href="https://learn.microsoft.com/en-us/typography/font-list/consolas"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Consolas</a> si elle est disponible. L’interface prévoit <a href="https://learn.microsoft.com/en-us/typography/font-list/segoe-ui"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Segoe UI</a> et une police générique sans empattement comme solutions de repli. <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows peut fournir les glyphes manquants. Référencer une police installée ne confère aucun droit de redistribution de son fichier.</p>

<p><a href="https://github.com/googlefonts/roboto-3-classic"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed</a> et <a href="https://github.com/Outfitio/Outfit-Fonts"><picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit</a>. L’arborescence des sources contient <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Condensed en caractères latins et cyrilliques pour l’interface native, ainsi qu’<picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit parmi les ressources de la marque. Leur présence ne signifie pas que chaque vue les utilise. © 2011 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Roboto Project Authors. © 2021 The <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Outfit Project Authors. Les deux polices sont sous <picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SIL Open Font License 1.1.</p>

<p><strong>Interface du jeu d’origine.</strong> Pour certains exemples du HUD, l’outil de compilation lit les contours et les chasses des glyphes dans la ressource fonts.gfx du jeu, sous le nom interne <picture><img src="../../../docs/marks/font.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Helvetica Medium Condensed. Cette source distincte n’est pas couverte par les licences libres des polices du lanceur. L’utilisation et la publication de ces exemples nécessitent un examen séparé.</p>

#### Versions et conditions de licence des composants

<p><strong>Outils de compilation.</strong> La chaîne d’outils <a href="https://github.com/mstorsjo/llvm-mingw"><picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;llvm-mingw</a> contient <a href="https://llvm.org/">LLVM</a>/Clang, <a href="https://www.python.org/"><picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python 3.14</a> et <a href="https://github.com/libffi/libffi"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;libffi</a>. Les mentions relatives à ces paquets de développement figurent ici, notamment la licence <a href="https://www.apache.org/licenses/LICENSE-2.0"><picture><img src="../../../docs/marks/apache.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apache 2.0</a> avec les exceptions <picture><img src="../../../docs/marks/llvm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;LLVM. L’application compilée fonctionne sans installation séparée de ces outils.</p>

<p>Interface du lanceur sous <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. La version x64 utilise <a href="https://learn.microsoft.com/en-us/dotnet/core/install/windows"><picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft.NET</a> 8.0.34 et <a href="https://developer.microsoft.com/microsoft-edge/webview2/">Microsoft Edge <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2</a> SDK 1.0.4370.26. Le SDK connecte le shell à l'interface. Les mises à jour <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution">WebView2 Runtime</a> installées séparément et peuvent avoir une version différente. Voir les notices des composants pour les versions et les textes de licence. · <a href="Notices.md">mentions légales des composants</a></p>

<p><a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> © 1999–2026 <a href="https://www.7-zip.org/license.txt">Igor Pavlov</a>. La notice de référence concerne l’utilitaire d’archivage externe 7-Zip 26.05. La majeure partie du code relève de la <a href="https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html"><picture><img src="../../../docs/marks/gnu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GNU LGPL</a> et certaines parties de la licence <a href="https://opensource.org/license/bsd-3-clause"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;BSD 3-Clause</a>. La restriction <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;un<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR s’applique à des portions du code et limite notamment le développement d’un compresseur RAR compatible. Si votre version diffère, consultez son fichier License.txt.</p>

<p><strong>Images, compression et audio.</strong> Les sources incluent <a href="https://github.com/nothings/stb"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image</a> et <picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;stb_image_write pour la lecture et l’écriture d’images, au choix sous licence <a href="https://opensource.org/license/mit"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MIT</a> ou dans le domaine public. La notice de <a href="https://www.zlib.net/"><picture><img src="../../../docs/marks/library.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;zlib</a> 1.3.1 présente les conditions de Jean-loup Gailly et de Mark Adler. Les coefficients <a href="https://github.com/vgmstream/vgmstream"><picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HE-VAG</a> de <picture><img src="../../../docs/marks/vgmstream.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;vgmstream sont utilisés sous licence <a href="https://opensource.org/license/isc"><picture><img src="../../../docs/marks/document.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ISC</a>.</p>
</details>

---

<sub>[↑ Retour à 🧩 Référence du projet](README.md#référence-du-projet) · [Tous les guides](README.md) · [Obtenir de l’aide](../SUPPORT.md#diagnostic-par-symptôme)</sub>
