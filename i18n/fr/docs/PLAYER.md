# Guide du joueur

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Choisir une langue</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/PLAYER.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/PLAYER.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/PLAYER.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="PLAYER.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/PLAYER.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/PLAYER.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/PLAYER.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/PLAYER.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#premiers-pas"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Tous les guides</a> › <a href="README.md#paramètres-du-joueur">🎛️ Paramètres du joueur</a></sub></p>

**La version 0.0.2 est en développement. La dernière version disponible pour Windows x64 est la 0.0.1.**<br>
🛠️ [Code source et compilation](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Rubriques associées du lanceur</strong></summary>

Ouvrez les informations du lanceur et choisissez une rubrique ou consultez le même contenu ici en suivant les liens ci-dessous.

- 🎮 **<a href="../../../docs/guide/fr.md#04-paramètres-de-jeu-sur-pc">04 Paramètres de jeu sur PC</a>** — <a href="../../../docs/guide/fr.md#paramètres-de-jeu-sur-pc">Paramètres de jeu sur PC</a> · <a href="../../../docs/guide/fr.md#clavier-souris-et-indications-de-commandes">Clavier, souris et indications de commandes</a> · <a href="../../../docs/guide/fr.md#manette-sticks-capteurs-de-mouvement-et-vibrations">Manette, sticks, capteurs de mouvement et vibrations</a> · <a href="../../../docs/guide/fr.md#éditeur-du-hud-favoris-et-préréglages">Éditeur du HUD, favoris et préréglages</a>
- 🎛️ **<a href="../../../docs/guide/fr.md#05-superposition-et-réglages-en-jeu">05 Superposition et réglages en jeu</a>** — <a href="../../../docs/guide/fr.md#ouvrir-et-redimensionner-la-superposition">Ouvrir et redimensionner la superposition</a>

</details>

<sub>Ces paramètres concernent la version pour <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows. [Vérifiez la disponibilité par plateforme](Installation.md#plateformes) ou [recherchez un paramètre par mot-clé](Settings.csv).</sub>

[Superposition](#superposition-en-jeu) · [Graphismes](#graphismes-et-performances) · [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR](#amd-fsr) · [HUD](#éditeur-hud) · [Son](#son-et-synchronisation) · [Musique du menu](#musique-du-menu) · [Commandes](#commandes) · [Profils et trophées](Profiles.md)

| Objectif | Où aller |
| --- | --- |
| 🎛️ Réglages initiaux | Le jeu démarre en plein écran avec la synchronisation verticale activée, une limite de 60 images/s, un champ de vision de 90° et une échelle de rendu de 2×. Les quatre volumes sont à 100 %. Le périphérique de commande est sélectionné automatiquement. L’échelle des sous-titres du HUD est de 65 %.<br>[Premier lancement et personnalisation](Installation.md#premier-lancement-et-personnalisation) |
| 🎛️ Changer le raccourci de la superposition | **Commandes → Touche de l’interface en jeu → Ouvrir / fermer** · [Vérifier l’affectation des touches](#si-le-raccourci-cesse-de-fonctionner) |
| 📈 Afficher les temps par image | **Graphismes → Suivi des performances** dans le lanceur ou Affichage → Surveillance dans la superposition · Sélectionnez « Cadence des images ». |
| 🖥️ Comparer deux préréglages d’image | **Graphismes** · Choisissez une scène et faites glisser la ligne de séparation. Zoomez pour examiner le même détail des deux côtés. |
| 🧩 Déplacer un élément du HUD | [Éditeur HUD](#éditeur-hud) · Sélectionnez le mode et la scène avant de modifier la disposition. |
| ⌨️ Naviguer dans le menu d’accueil | Utilisez les touches Haut et Bas pour sélectionner une option du menu. Survoler votre profil ouvre le panneau du compte. Le bouton de confirmation de la manette ouvre toujours l’option sélectionnée. Pour naviguer dans le panneau, déplacez-y la sélection. |
| 🌐 Changer la langue du lanceur | Sur l’écran d’accueil, ouvrez le menu du profil. Choisissez une langue ou utilisez la flèche pour afficher les huit langues disponibles. Le profil actif mémorise ce choix. [Changez séparément la langue du jeu](Editions.md#quel-paramètre-de-langue-modifier-). |

## Rechercher dans le guide du lanceur

Ouvrez « Informations » sur l’écran d’accueil. Le guide contient 88 rubriques d’aide et 25 notices de composants. [Parcourez-les dans l’ordre du lanceur](Information.md). Vous pouvez effectuer des recherches hors ligne. Une connexion Internet est nécessaire pour suivre un lien vers un site web.

🔎 [Affichage](#affichage-fréquence-dimages-et-champ-de-vision) · [Son](#audio-échantillons-et-synchronisation) · [Commandes](#commandes) · [Bouton Jouer verrouillé ?](../SUPPORT.md#pourquoi-le-bouton--jouer--est-il-verrouillé-)

| Pour… | Dans le champ de recherche |
| --- | --- |
| Trouver un réglage | Saisissez quelques mots du titre ou de la description. Chaque résultat contient tous les mots, quel que soit leur ordre. Dans l’interface anglaise, essayez `audio delay`. |
| Parcourir plusieurs résultats | Appuyez sur Entrée pour passer au résultat suivant ou sur Maj + Entrée pour revenir au précédent. Vous pouvez aussi utiliser les flèches à l’écran. La navigation se poursuit en boucle dans les deux sens. · <kbd>Enter</kbd> · <kbd>Shift</kbd> · <kbd>Enter</kbd> |
| Revenir aux rubriques ouvertes | Videz le champ de recherche ou choisissez « Sommaire ». Le guide rouvre les rubriques qui étaient affichées avant la recherche. |

La recherche s’effectue dans la langue du lanceur. Les [textes des licences](Notices.md) restent dans leur langue d’origine. Si un terme traduit ne donne aucun résultat dans une notice, essayez le nom du composant, par exemple `zlib`.

## Paramètres du jeu

### Superposition en jeu

**La superposition ne met pas le jeu en pause.** Si nécessaire, faites-le avant de l’ouvrir. Faites glisser le bord droit pour régler la taille du panneau entre 70 % et 140 %. Double-cliquez sur ce bord pour revenir à 100 %. Le HUD conserve sa propre échelle.

**Commandes → Touche de l’interface en jeu → Ouvrir / fermer**

Choisissez une touche du clavier ou un bouton de la manette pour ouvrir et fermer la superposition. Chaque profil conserve séparément les affectations du clavier, de la manette standard et de la manette personnalisée.

Les boutons et la molette de la souris ainsi que les axes des sticks ne peuvent pas servir à ouvrir ou fermer la superposition. Les modifications apportées dans la superposition sont immédiatement enregistrées dans le profil actif. Lorsque vous quittez le panneau de réglages du lanceur, choisissez « Enregistrer » pour conserver les modifications ou « Annuler » pour abandonner toutes les modifications en attente.

| Commandes de la superposition | Jeu 1.00 | Jeu 1.02 |
| --- | :---: | :---: |
| Affichage, sortie audio, couleurs, volume général et décalage audio | ✓ | ✓ |
| Champ de vision et niveaux audio individuels | — | ✓ |

Choisissez le GPU de rendu dans le lanceur avant de démarrer le jeu.

| Mode de suivi | Quand l’utiliser |
| --- | --- |
| FPS | Gardez un petit compteur visible pendant la partie. |
| Compact | Vérifiez la régularité des images sans masquer une grande partie du HUD. |
| Cadence des images | Repérez les pics lorsque les mouvements semblent saccadés. |
| Système | Comparez l’utilisation des ressources en modifiant les paramètres graphiques. |
| Détaillé | Examinez à la fois les temps de rendu et les performances dans une scène reproductible. |

Sélectionnez « Désactivé » pour masquer le suivi. Le profil mémorise la position et l’échelle du panneau.

### Graphismes et performances

| Si vous modifiez… | Ne modifiez pas | Points à surveiller |
| --- | --- | --- |
| 🖥️ Taille de la fenêtre | Échelle de rendu | Menus tronqués ou HUD qui se décale par rapport aux bords |
| 🔍 Résolution de rendu | Taille de la fenêtre et position de la caméra | Détails de la scène 3D et variations du temps de rendu par image |
| 🎛️ Largeur de la superposition | Taille de la fenêtre et échelle de rendu | Retours à la ligne dans la superposition |

Pour [signaler un problème graphique](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml), indiquez la résolution de sortie en pixels et l’échelle de rendu. Les dimensions d’une capture d’écran ne suffisent pas à déterminer la résolution de rendu interne.

[Vérifier une scène floue ou un HUD tronqué](../SUPPORT.md#vérifier-laffichage) · [Comparer deux essais](Comparison.md#comparer-deux-essais)

Ajustez les [préréglages de couleur](#préréglages-de-couleurs) dans « Affichage ». Utilisez « Graphismes » pour comparer la qualité du rendu et suivre les temps de rendu par image.

Réglez la taille de l’affichage des performances entre 75 et 150 %. Ce réglage est indépendant de la largeur de la superposition. Pour comparer les temps de rendu par image, effectuez deux fois le même parcours après la préparation des shaders, sans changer de mode d’alimentation ni de réglage VSync. Réduisez la résolution de rendu d’un cran et répétez le test avant de modifier l’anticrénelage.

Prenez une scène comme référence. Réglez d’abord la fréquence d’images cible et le mode de fenêtre. Modifiez la résolution, le filtrage et l’anticrénelage un à un. À 30 FPS, le temps disponible par image est d’environ 33,3 ms. À 60 FPS, il passe à environ 16,7 ms. Les valeurs d’exemple du lanceur servent à positionner le panneau de suivi. Mesurez les performances réelles en mission.

La rubrique « **Graphismes** » propose cinq préréglages de qualité et un mode « Personnalisé ». Le contour et le titre indiquent le préréglage actif. Au-dessus de l’image, choisissez une scène et deux options, puis faites glisser la ligne de séparation sur le même détail avec un zoom de 2× ou 4×. L’aperçu ne modifie pas les paramètres actifs. Enregistrez ceux que vous souhaitez utiliser en jeu.

| Réglage | Points à vérifier |
| --- | --- |
| Périphérique de rendu | En mode automatique, le lanceur privilégie le GPU le plus performant. Vous pouvez aussi choisir le GPU intégré ou dédié. Si <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SwiftShader est disponible, utilisez-le pour tester le rendu sur le processeur à des fins de diagnostic. Choisissez le moniteur dans « Affichage ». |
| Ombres | Les niveaux « **Minimum** » et « Faible » utilisent des cartes d’ombres de 1024 × 1024. « Faible » adoucit les contours. « Moyen » utilise des cartes de 2048 × 2048 et « Maximum » des cartes de 3072 × 3072. |
| Textures et modèles | La version 1.02 ajoute cinq niveaux de détail pour chacun de ces deux réglages. Ces options sont indisponibles en version 1.00. |
| Filtrage anisotrope | Comparez les motifs du sol au loin sous le même angle de vue. Le filtrage va jusqu’à 16× et se règle indépendamment de <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA et <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS | Désactivez <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR et comparez les niveaux 1 à 4 de <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA sur les contours fins. Si des halos lumineux apparaissent, réduisez le renforcement de la netteté <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS. Réglez-le sur zéro pour le désactiver. |

**Exemple de comparaison.** Choisissez une scène enregistrée aux recoins sombres et au ciel lumineux. Déplacez la ligne de séparation en réglant le gamma, les ombres et les hautes lumières. Examinez ensuite les contours fins avec <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA et n’accentuez la netteté que si nécessaire. Vérifiez la fluidité en mission avec VSync et l’affichage du temps par image. L’aperçu permet de juger les couleurs et la composition. Le panneau en jeu affiche les temps réels.

### Préréglages de couleurs

Dans « Affichage », prenez « Original » comme référence. Chaque profil peut mémoriser jusqu’à cinq préréglages nommés. Leurs noms restent tels que vous les avez saisis lorsque vous changez la langue du lanceur. Chaque nom peut occuper jusqu’à 64 octets en UTF-8. Les lettres accentuées et certains autres caractères occupent plusieurs octets.

| Pour… | Choisissez… |
| --- | --- |
| Conserver un nouveau préréglage ou les modifications d’un préréglage existant | « **Enregistrer** » dans la barre d’outils ou dans la [boîte de dialogue de sortie](#enregistrer-annuler-et-réinitialiser). |
| Annuler un changement de nom en conservant le réglage de teinte précédent | « **Annuler** » une fois dans la barre d’outils. Une deuxième fois, vous annulez aussi le réglage de teinte. |
| Quitter sans conserver un nouveau préréglage | « **Annuler** » dans la boîte de dialogue de sortie. L’emplacement occupé uniquement par le préréglage abandonné redevient disponible. |
| Rétablir les paramètres d’affichage par défaut | « **Réinitialiser** » dans la barre d’outils. Les préréglages déjà enregistrés restent disponibles. |

Si le lanceur ne parvient pas à annuler une modification, vérifiez le profil actif et rouvrez « Affichage » avant de reprendre vos réglages. Vérifiez que le nom et les couleurs enregistrés correspondent à vos attentes. Une modification plus récente a pu affecter le même préréglage.

### AMD FSR

L’option **Graphismes → <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR** est désactivée par défaut. Son activation sélectionne Native AA. Choisissez [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR 3.1.6](https://gpuopen.com/fidelityfx-super-resolution-3/) ou [FSR 2.3.4](https://gpuopen.com/fidelityfx-superresolution-2/). Les deux versions utilisent les images précédentes pour reconstruire l’image courante. Cette version du lanceur ne génère pas d’images intermédiaires.

| Mode | Proportion approximative des pixels de la scène rendus avant reconstruction |
| --- | ---: |
| Native AA | 100% |
| Qualité | 44% |
| Équilibré | 35% |
| Performances | 25% |

La résolution de sortie reste identique. Ces pourcentages portent sur le nombre de pixels. Le temps par image dépend de la scène, du CPU et du GPU. Si des objets en mouvement laissent des traînées, essayez « Qualité » ou « Native AA », ou désactivez <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR.

- Désactivez <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR pour régler séparément <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA et <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS. Le filtrage anisotrope reste disponible dans les deux cas. Changer de préréglage graphique conserve vos réglages <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR.
- Si le lanceur vous demande de choisir une version de <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR, sélectionnez-en une même si l’effet est désactivé. Enregistrez, puis vérifiez si les shaders sont prêts.
- Après un changement d’écran ou de périphérique de rendu, vérifiez si les shaders sont prêts. Relancez leur préparation uniquement si le lanceur le demande. Un simple changement de sortie audio ne nécessite aucune préparation des shaders.

[Vérifier un problème graphique](../SUPPORT.md#vérifier-laffichage) · [Mentions légales des composants](Notices.md#interface-audio-entrées-et-rendu)

### Éditeur HUD

Choisissez « Opérations », « Contre-la-montre » ou « Hostiles », puis sélectionnez une scène. Faites glisser un élément sur l’aperçu et utilisez la grille pour affiner sa position. Comparez les deux dispositions avant d’enregistrer un préréglage. Modifier l’aperçu ne débloque aucune mission.

L’étoile ajoute un élément aux favoris. L’œil permet de l’afficher ou de le masquer. Même activée, une invite ne s’affiche que lorsque l’événement correspondant se produit en jeu. Prévoyez de la place pour les libellés plus longs et les icônes de commande si vous changez de langue ou de périphérique. Le lanceur traduit les noms des préréglages intégrés. Vos préréglages du HUD conservent les noms que vous leur avez donnés.

### Son et synchronisation

Le volume général agit sur l’ensemble du mixage. Réglez séparément les dialogues, les effets et la musique. Le volume général des nouveaux profils est fixé à 100 %. Pour les profils existants, le lanceur conserve la valeur enregistrée. Si une seule scène sonne différemment, vérifiez s’il s’agit d’une vidéo dont la bande-son est déjà mixée.

Le lanceur fait entendre un extrait de voix en russe dans l’interface russe et en anglais dans les sept autres langues. Le jeu utilise les dialogues disponibles pour votre édition et la langue choisie dans le jeu.

#### Musique du menu

L’écran d’accueil dispose d’un lecteur distinct pour Black Standard de <picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC. Son volume est indépendant du volume de la musique en jeu. Si le lecteur disparaît, revenez à l’écran d’accueil, fermez le menu du profil et agrandissez la fenêtre. La lecture peut se poursuivre lorsque les commandes sont masquées.

| Commande | Action |
| --- | --- |
| Disque | Mettez la lecture en pause ou reprenez-la. Si le chargement échoue, sélectionnez à nouveau le disque pour réessayer depuis la dernière position. |
| Forme d’onde | Cliquez ou faites glisser le pointeur pour vous déplacer dans le morceau. Sur un écran tactile, faites glisser un doigt, puis relevez-le pour terminer. Un deuxième contact ne devrait pas déplacer l’aperçu. |
| Clavier ou manette | Lorsque le bouton du disque est sélectionné, appuyez sur <kbd>Tab</kbd> pour passer à la forme d’onde. Utilisez ← ou → pour reculer ou avancer d’une seconde à la fois. À la manette, sélectionnez la forme d’onde et appuyez sur « Confirmer ». Appuyez à gauche ou à droite sur la croix directionnelle pour vous déplacer dans le morceau, puis sur « Confirmer » ou « Retour » pour terminer. |
| Haut-parleur | Coupez ou rétablissez le son. La lecture se poursuit même lorsque le son est coupé. |
| Volume | Faites glisser le curseur ou utilisez la molette au-dessus de la commande. |

La musique du menu s’estompe lorsque vous ouvrez « Son », réduisez le lanceur ou démarrez le jeu. Si le lanceur reste silencieux alors que vous entendez le son en mission, vérifiez d’abord le lecteur et le mélangeur de volume de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Pour les problèmes de dialogues ou de vidéos, consultez « [Son et vidéos](../SUPPORT.md#son-et-vidéos) ».

#### Correction du décalage audio

Pour corriger un décalage constant, ouvrez Son → Correction du décalage audio. Le lanceur propose des valeurs de −100 à +100 ms par pas de 1 ms. À 0 ms, le jeu continue d’ajuster automatiquement la synchronisation.

| Ce que vous remarquez | Réglage à essayer |
| --- | --- |
| Vous entendez le son avant le mouvement correspondant | Augmentez la valeur pour retarder le son. |
| Vous voyez le mouvement avant d’entendre le son | Diminuez la valeur pour réduire le délai ajouté. |
| Le décalage augmente ou le son se coupe | Laissez la valeur inchangée et [recherchez une dérive ou des coupures](../SUPPORT.md#son-et-vidéos). |

Notez la valeur d’origine. Modifiez-la légèrement, choisissez « Enregistrer » dans le lanceur et rejouez le même passage avec la même sortie audio. Si le résultat ne s’améliore pas, rétablissez la valeur d’origine. Vérifiez à nouveau la synchronisation lorsque vous passez des haut-parleurs au casque ou inversement.

[Vérifier le son et la synchronisation](../SUPPORT.md#son-et-vidéos) · [Signaler un problème de lecture](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml)

## Commandes

[Vérifier la détection, les affectations et les indications de touches](../SUPPORT.md#vérifier-les-entrées) · [Entrées en double ou indications qui changent](../SUPPORT.md#entrées-en-double-et-changements-dindications-de-touches) · [Ce qui a été testé](#commandes-de-la-version-001)

| Périphériques d’entrée | Comportement |
| --- | --- |
| Clavier et souris | Affectez des actions aux touches, aux boutons de la souris ou à la rotation de la molette. Les deux sens de défilement partagent la même affectation. Le clic central est une commande distincte. |
| Manette | Choisissez les symboles <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station, <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box ou <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console. Vérifiez le périphérique détecté avant de régler les sticks ou les vibrations. |
| Automatique | Les indications de touches s’adaptent au périphérique actif. Les déplacements au clavier et à la manette ne s’additionnent pas. |

Les noms des dispositions décrivent les indications à l’écran. Ils ne peuvent ajouter ni capteurs ni vibrations à un périphérique. Lorsque l’invite pour passer une séquence apparaît, maintenez le bouton enfoncé jusqu’à ce que l’anneau soit plein. Si vous le relâchez trop tôt, le compte à rebours s’annule.

## Commandes de la version 0.0.1

| Périphériques d’entrée | Comportement observé |
| --- | --- |
| Clavier et souris | Utilisé lors de la session sur l’Opération 1 |
| <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense | Détecté lors d’un test sous <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. [Vérifier un problème de commandes](../SUPPORT.md#vérifier-la-manette) |

> ✅ **Vérifié par le développeur** · Les vibrations fonctionnent sur les manettes testées par le développeur. Les vibrations peuvent varier selon le fabricant, le modèle et la version de la manette, le pilote et le mode de connexion.

<details><summary>Quelles fonctions de la <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense ont été testées ?</summary>

Lors d’un test en mode fenêtré le 12 décembre 2026, <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL a signalé que la manette <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense connectée prenait en charge le pavé tactile, le gyroscope et les vibrations. Le jeu a utilisé des événements programmés en mode manette.

| Signal | Éléments de vérification | Ce que ce test n’a pas permis de vérifier |
| --- | --- | --- |
| Connexion | <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows a détecté un périphérique nommé « <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense Wireless Controller » | Le nom seul ne permet pas de distinguer USB et <picture><img src="../../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth |
| Vibrations | <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL a accepté dix commandes de sortie | Les sensations du joueur, l’intensité et la synchronisation |
| Capteurs | <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL a détecté un gyroscope et un pavé tactile | Précision du mouvement et gestes tactiles pendant le jeu |

Pour compléter ce test, indiquez le type de connexion utilisé et la réaction observée. [Consultez les signalements existants](../SUPPORT.md#vérifier-la-manette).

</details>

Ces commandes correspondent à la version et peuvent évoluer. Le résultat obtenu avec la manette ne prouve pas que toutes les fonctions sont équivalentes.

## Profils et son

Les tests ont été réalisés avec un profil local distinct. Le champ de vision, le volume et les paramètres d’affichage ont été modifiés en jeu, puis vérifiés dans le lanceur. Les nouvelles valeurs définies dans le lanceur ont ensuite été vérifiées après redémarrage. Des enregistrements audio ont permis de tester séparément la musique du menu, les effets et les dialogues.

## Si le raccourci cesse de fonctionner

1. Vérifiez l’avatar et le nom du profil actif dans le lanceur.
2. Dans « Commandes », choisissez la touche du clavier ou le bouton de la manette qui ouvre et ferme la superposition.
3. Lancez le jeu et vérifiez l’indication du raccourci. Elle disparaît automatiquement. Le compteur de FPS peut rester visible après sa disparition.
4. Si l’indication semble incorrecte, comparez la disposition des boutons choisie avec le périphérique détecté. La disposition détermine les symboles et l’affectation détermine la commande à utiliser.

## Guide de référence du lanceur

<details open><summary><strong>🎛️ Utilisation de la superposition dans une mission</strong></summary>

#### Ouvrir et redimensionner la superposition

<p>Au démarrage du jeu, repérez l’indication du raccourci de la superposition. Elle indique la touche ou le bouton attribué au périphérique actif. Appuyez dessus pour ouvrir la superposition, puis à nouveau pour la fermer. Les cinq onglets sont « Trophées », « Affichage », « Audio », « Commandes » et « Codes de triche ».</p>

<p>Le jeu continue pendant que la superposition est ouverte. Si nécessaire, mettez-le d’abord en pause. L’en-tête indique votre avatar, votre pseudo, la langue et le périphérique d’entrée actif.</p>

<p>Faites glisser le bord droit pour régler la taille de 70 à 140 %. Un double-clic sur ce bord rétablit l’échelle de 100 %. La taille du HUD reste inchangée.</p>

<p>« Fenêtré » et « Plein écran » permettent de changer de mode d’affichage. « Quitter le jeu » demande une confirmation. Vous risquez de perdre toute progression non sauvegardée. Utilisez la molette au-dessus du contenu de l’onglet pour le faire défiler. Cliquez sur un titre accompagné d’une flèche pour développer ou réduire la section. Essayez Affichage → Surveillance.</p>

#### Affichage, son et suivi en jeu

<p>Les modifications apportées dans la superposition s’appliquent immédiatement et sont enregistrées dans le profil actif. Après avoir quitté le jeu, ouvrez ce profil dans le lanceur. Aucun enregistrement séparé n’est nécessaire.</p>

<p>Dans la superposition, ouvrez « Affichage » pour accéder à l’étalonnage et à la section « Surveillance ». La version 1.02 permet aussi d’y régler le champ de vision. Dans le lanceur, « Suivi des performances » se trouve sous « Graphismes ». Choisissez le GPU de rendu dans le lanceur avant de démarrer le jeu.</p>

<p>Dans la superposition, « Audio » permet de régler la sortie, le volume général et le décalage. La version 1.02 ajoute le réglage de chaque canal. Dans le lanceur, ouvrez « Son » et sélectionnez le haut-parleur pour tester un canal. « Réinitialiser » ne s’applique qu’au réglage concerné. Le volume général est de 100 % par défaut. Si vous entendez mal les voix, baissez d’abord la musique ou les effets.</p>

<p><strong>Vous avez branché un écran ou un casque en cours de partie ?</strong> Ouvrez « Affichage » ou « Audio » et sélectionnez les flèches circulaires à côté de la liste des périphériques. Survolez une ligne pour voir le nom complet, puis sélectionnez le périphérique. Le choix est enregistré dans le profil utilisé pour lancer la partie.</p>

#### Vérifier les réglages en jeu

<p>Choisissez une scène sans danger. La superposition ne met pas le jeu en pause. Modifiez un seul réglage, fermez le panneau avec la commande attribuée et comparez la même scène.</p>

<p>Pour le son, choisissez une scène avec des dialogues et de la musique. Vérifiez le volume général avant de régler chaque canal. Pour l’image, comparez les détails dans les ombres et les hautes lumières sans modifier le champ de vision.</p>

<p>Dans le lanceur, rouvrez le même profil. En cas d’écart, vérifiez si vous avez enregistré les modifications dans le lanceur ou restauré d’anciens réglages depuis une archive.</p>

#### Enregistrer, annuler et réinitialiser

<p>Dans la barre d’outils du lanceur, « Annuler » revient sur la dernière modification. « Réinitialiser » rétablit les valeurs par défaut de la section. Pour ne réinitialiser qu’un réglage, utilisez l’icône à côté de celui-ci si elle est disponible.</p>

<p>La boîte de dialogue « Enregistrer les modifications ? » n’impose aucune limite de temps. Choisissez « Enregistrer » pour conserver vos modifications ou « Annuler » pour rétablir les paramètres précédents et quitter la page. Pour rester sur la page, appuyez sur Échap (<kbd>Esc</kbd>) ou utilisez la commande « Retour » de la manette. Si vous étiez en train de saisir une valeur numérique, le curseur revient dans le champ concerné pour vous permettre de continuer.</p>

<p>Dans « Codes de triche », distinguez les options qui activent un effet de celles qui modifient la progression. Avant de modifier une donnée enregistrée, vérifiez le profil actif et attendez que le bouton de confirmation soit disponible. Exportez votre profil avant tout essai.</p>
</details>

<details open><summary><strong>🖥️ Affichage, graphismes et temps de rendu par image</strong></summary>

#### Affichage, fréquence d’images et champ de vision

<p><strong>Fenêtre de jeu.</strong> Le mode « Plein écran » change la présentation du jeu. Le mode « Automatique » suit l’écran principal de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows pendant la partie. Pour conserver un écran précis, sélectionnez-le par son nom. La liste indique le format, la résolution et la fréquence de rafraîchissement. Les Hz mesurent la fréquence de rafraîchissement de l’écran et les fps le nombre d’images produites par le jeu chaque seconde. Un écran de 144 Hz ne relève pas automatiquement une limite de 60 fps.</p>

<p><strong>Fréquence d’images et synchronisation.</strong> La fréquence d’origine visée est de 30 fps. À 60 fps, le système doit préparer de nouvelles images plus souvent. La synchronisation verticale coordonne la présentation des images avec le rafraîchissement de l’écran et peut influer sur la latence des commandes.</p>

<p><strong>Champ de vision.</strong> Comparez l’angle de vue d’origine et celui que vous avez choisi dans la même scène. Un champ de vision plus large montre davantage le décor et fait paraître plus petits les objets au centre de l’image. Vérifiez le résultat en intérieur et en extérieur.</p>

<p><strong>Étalonnage.</strong> Choisissez une image qui comporte à la fois des ombres et des hautes lumières. Déplacez la ligne de séparation pour repérer les zones où les détails disparaissent. L’aperçu vous aide à régler l’image sans effectuer de mesure sur votre écran.</p>

#### Graphismes, filtrage et netteté

<p>Choisissez le <a href="#graphismes-et-performances">périphérique de rendu et le préréglage de qualité</a> indépendamment de l’écran. Commencez par « Automatique ». La version 1.02 ajoute cinq niveaux de détail pour les textures et autant pour les modèles. Pour la reconstruction temporelle, consultez <a href="#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR</a>.</p>

<p><strong>Résolution interne.</strong> Le jeu calcule la scène à la résolution choisie et l’affiche dans la fenêtre. Une résolution plus élevée peut améliorer les détails fins et solliciter davantage le GPU. Un changement d’échelle peut nécessiter une nouvelle préparation des shaders.</p>

<p><strong>Filtrage et anticrénelage.</strong> Pour évaluer le filtrage anisotrope, observez les motifs du sol au loin. Les niveaux de <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a> modifient le traitement des contours très contrastés de l’image. Examinez les lignes fines et les diagonales. Le niveau de <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA ne multiplie pas la résolution.</p>

<p><a href="https://gpuopen.com/fidelityfx-cas/"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX</a> (Netteté). Le filtre utilise un algorithme de renforcement de la netteté adapté au contraste (<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS). Comparez les deux moitiés d’une même image. Réduisez la valeur si des halos lumineux ou du bruit apparaissent. Le filtre accentue les contours existants sans restituer les détails absents des textures.</p>

<p>Vous pouvez désactiver le filtrage ou le régler sur 2×, 4×, 8× ou 16×. Lorsque <a href="#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR</a> est désactivé, choisissez un niveau de <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA de 1 à 4 ou désactivez le SMAA. Une netteté de 0 % désactive <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS. La qualité des ombres se règle indépendamment.</p>

#### Choix des paramètres d’image

<p><strong>Ordre suggéré.</strong> Vérifiez d’abord les paramètres de la fenêtre et la fréquence d’images visée. Mesurez le temps de rendu par image dans une scène. Réglez séparément la résolution interne, le filtrage et le <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a>, puis ajustez la netteté. Vous distinguerez ainsi plus facilement les changements de niveau de détail des variations de contraste des contours.</p>

<p><strong>Fonctionnement du <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA.</strong> L’algorithme détecte les contours à partir des écarts de luminance, puis utilise les contours voisins et des tables de correspondance pour calculer des coefficients de mélange. La dernière passe combine les pixels voisins selon ces coefficients. Un renforcement trop marqué de la netteté après cette opération peut à nouveau accentuer les contours.</p>

<p><strong>Limites de la comparaison.</strong> L’aperçu permet d’examiner les détails d’une image fixe. Lancez un niveau pour juger les mouvements, la latence et les ralentissements ponctuels. Les valeurs de l’aperçu ne mesurent pas les performances de votre PC.</p>

#### Suivre et interpréter les indicateurs de performance

<p><strong>Choix de la vue.</strong> Pour garder un compteur à l’écran, choisissez « FPS seulement ». La vue compacte indique aussi la régularité de l’affichage. Les vues « Système » et « Détaillé » permettent de comparer la charge et les temps de rendu. Le graphique « Cadence des images » montre les variations du temps de rendu par image.</p>

<p><strong>Interprétation des valeurs.</strong> À 60 images par seconde, chaque image dispose d’environ 16,7 ms, contre 33,3 ms à 30 images par seconde. Les pics indiquent des images plus longues à produire. L’indicateur « 1% low » révèle les ralentissements ponctuels que la moyenne peut masquer.</p>

<p><strong>Aperçu et mesure.</strong> Le lanceur affiche des exemples de valeurs pour vous aider à régler la position et la taille de l’indicateur. Les mesures réelles apparaissent en jeu. Comparez la même scène dans des conditions similaires et ne modifiez qu’un réglage à la fois.</p>

<p>Si le compteur masque la mini-carte, ouvrez « Affichage » dans la superposition. Dans « Surveillance », réglez sa position horizontale et verticale ou sa taille (75 à 150 %). Choisissez « Désactivé » pour le masquer.</p>
</details>

<details open><summary><strong>🔊 Canaux audio et paramètres par profil</strong></summary>

#### Audio, échantillons et synchronisation

<p><strong>Sortie.</strong> En mode « Automatique », le son suit la sortie par défaut de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows pendant la partie. Si le casque devient la sortie par défaut lorsque vous le branchez, le son bascule sans redémarrage. L’icône indique le type de périphérique. Pour conserver une sortie précise, choisissez-la par son nom. Utilisez les flèches pour actualiser la liste.</p>

<p><strong>Niveaux de volume.</strong> Le volume général agit sur l’ensemble du son. Les effets, les voix et la musique se règlent séparément. Tant que le volume général est à zéro, augmenter celui d’une catégorie ne rétablit pas le son. Après avoir débranché le casque, vérifiez dans le mélangeur de volume quelle sortie le jeu utilise et si le son est coupé. Chaque sortie peut être mise en sourdine séparément.</p>

<p><strong>Aperçu.</strong> Utilisez les boutons en forme de haut-parleur pour comparer les catégories. L’interface russe utilise un extrait de voix en russe. Toutes les autres langues de l’interface utilisent l’extrait anglais. Écouter un extrait ne change pas la langue du jeu. Les dialogues, la musique et les effets peuvent déjà être mixés dans la bande-son d’une vidéo.</p>

<p><strong>Synchronisation.</strong> Le décalage se règle en millisecondes par rapport à la vidéo. Procédez par petits ajustements et comparez le même événement. Vérifiez à nouveau le résultat après un changement de sortie audio. La <a href="#musique-du-menu">musique du menu</a> possède son propre réglage de volume. Couper le son du lecteur n’arrête pas la lecture.</p>

#### Paramètres de jeu sur PC

<p>« <strong>Affichage</strong> » permet de choisir l’écran qui accueille la fenêtre. Le périphérique de rendu calcule les images. La résolution de rendu détermine leur taille avant l’affichage.</p>

<p><strong>Affichage et graphismes.</strong> Dans « Affichage », réglez le mode de fenêtre, la fréquence d’images, le champ de vision et les couleurs. Dans « Graphismes », réglez la résolution de rendu, le filtrage des textures, l’anticrénelage et la netteté.</p>

<p><strong>Commandes.</strong> Associez des actions aux touches du clavier, aux boutons de la souris et à la molette. Choisissez une disposition pour la manette et réglez les sticks et les vibrations. Les indications à l’écran tiennent compte du périphérique sélectionné et des commandes attribuées. Les vibrations dépendent du matériel et du type de connexion.</p>

<p><strong>Éditeur du HUD.</strong> Choisissez un mode et une scène. Déplacez les éléments dans l’aperçu, redimensionnez-les ou modifiez leur visibilité. Ajoutez les éléments que vous utilisez souvent aux favoris avec l’étoile et comparez votre disposition à celle d’origine.</p>

<p><strong>Audio et suivi des performances.</strong> Réglez le volume général et celui de chaque catégorie audio. Choisissez un simple compteur de FPS ou un relevé détaillé des temps de rendu par image. Dans l’aperçu, déplacez ou redimensionnez cet indicateur.</p>

<p><strong>Profils.</strong> Les paramètres, sauvegardes, trophées locaux et statistiques sont propres à chaque joueur. Exportez votre profil pour le transférer. Les modificateurs de jeu peuvent affecter la progression. Sauvegardez d’abord votre profil.</p>
</details>

<details open><summary><strong>🎮 Affectations et indications de commandes</strong></summary>

#### Raccourci de la superposition et périphérique d’entrée

<p>Dans « Commandes », sélectionnez le périphérique, développez « Touche de l’interface en jeu », puis choisissez « Ouvrir / fermer ». Appuyez sur la touche du clavier ou le bouton de la manette à utiliser.</p>

<p>Les axes des sticks, la molette et les boutons de la souris ne permettent pas d’ouvrir ou de fermer la superposition. Choisissez une touche ou un bouton libre pour éviter de l’ouvrir par inadvertance en jouant.</p>

<p>Si le raccourci ne fonctionne pas, vérifiez le périphérique d’entrée. Le clavier, la manette et le périphérique personnalisé ont chacun leur raccourci. L’icône de réinitialisation voisine rétablit l’affectation par défaut.</p>

#### Actions, affectations et icônes

<p>Recherchez le nom de l’action dans « Commandes ». Les affectations d’une même action peuvent varier entre le clavier et la souris, la manette et le périphérique personnalisé. Si un guide utilise une autre disposition, repérez l’action par sa fonction.</p>

<p>Par exemple, vérifiez l’icône à côté de « Pause » pour le périphérique actif. Changer de famille d’icônes modifie l’apparence des indications. Pour modifier l’affectation, sélectionnez la ligne de l’action et attribuez-lui une nouvelle commande.</p>

<p>Si une indication ne correspond pas à vos attentes, vérifiez le profil et le dernier périphérique utilisé en mode « Automatique ». Comparez les affectations dans « Commandes » avec les indications du HUD. La superposition a sa propre commande « Ouvrir / fermer ».</p>
</details>

<details open><summary><strong>🧩 Périphériques d’entrée, HUD et indications de touches</strong></summary>

#### Clavier, souris et indications de commandes

<p><strong>Réaffectation des commandes.</strong> Choisissez un périphérique d’entrée et une action, puis appuyez sur la touche ou le bouton souhaité. Tournez la molette pour affecter une action au défilement. Les deux sens partagent la même affectation. Le clic central est une commande distincte. Après chaque modification, vérifiez que les actions associées restent accessibles.</p>

<p><strong>Contexte de l’action.</strong> Un appui bref et un appui prolongé peuvent déclencher des actions différentes. Le rechargement et les interactions dépendent par exemple de la durée de l’appui. Au clavier, vous pouvez attribuer une touche distincte pour vous allonger.</p>

<p><strong>Libellés.</strong> Les indications de commandes suivent la disposition active. Si un symbole vous surprend, vérifiez le profil, le périphérique et les modifications enregistrées. La taille des icônes du HUD est indépendante de l’affectation des commandes.</p>

<p>En mode « Automatique », la source change selon le périphérique utilisé. Appuyez sur une touche ou déplacez la souris, puis appuyez sur un bouton de la manette ou bougez un stick. Observez les indications de commandes. Les mouvements des deux périphériques ne s’additionnent pas. Pour un modèle non standard, sélectionnez « Périphérique personnalisé » et affectez les boutons et les deux sens de chaque axe.</p>

<p>Dans la superposition, développez la vue avant ou arrière de la console et cliquez sur une zone en surbrillance pour accéder au groupe d’actions correspondant. Pour rétablir une seule affectation, faites un clic droit sur la ligne modifiée et choisissez « Réinitialiser l’affectation ».</p>

#### Manette, sticks, capteurs de mouvement et vibrations

<p><strong>Disposition des boutons.</strong> Les dispositions <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station, <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box et <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console changent les symboles des boutons. La couleur sélectionnée indique l’état de la connexion et les fonctions disponibles. Appuyez sur un bouton pour mettre en évidence les actions associées. Le schéma indique les mouvements des sticks.</p>

| Famille de symboles | Exemples |
| --- | --- |
| <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station | <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualShock 3, DualShock 4, DualSense |
| <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box | <picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360, Xbox One, Xbox Series |
| <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console | <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Switch Pro, Joy-Con (L/R), <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U Pro Controller |

<p><strong>Informations sur l’appareil.</strong> Pour sélectionner la manette active, le lanceur utilise <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL</a> pour lire son identifiant, sa famille, son type de connexion et ses capacités de vibration et de détection gyroscopique. Les diagnostics utilisent les valeurs des axes et l’état des boutons. Le test du gyroscope mesure la vitesse angulaire sur trois axes. Ces données sont traitées sur votre PC.</p>

<p><strong>Tests des commandes.</strong> Dans « Commandes », sélectionnez la manette connectée. Choisissez « Tester les sticks » en laissant les sticks au repos, puis déplacez-les sur toute leur course. Si « Tester le gyroscope » est disponible, observez les valeurs avec la manette immobile, puis inclinez-la. Changer la disposition des boutons ne peut pas activer un capteur absent.</p>

<p><strong>Vibrations.</strong> Gardez la fenêtre du lanceur active. Activez les vibrations, choisissez une intensité faible mais supérieure à zéro et sélectionnez une seule fois « Tester les vibrations ». Attendez que le bouton redevienne disponible. S’il disparaît lorsque vous changez de connexion, vérifiez si la nouvelle connexion indique que les vibrations sont prises en charge. Comparez le test à un événement précis en jeu et <a href="../SUPPORT.md#vérifier-la-manette">signalez les deux résultats séparément</a>. L’intensité s’applique aux événements locaux du jeu. La prise en charge des moteurs et des effets dépend de la manette et de la connexion.</p>

<p>Chaque nom désigne une famille de dispositions. Les axes, boutons et capteurs disponibles dépendent de la détection par <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows et <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL. Pour la manette <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U Pro Controller, il faut un pilote ou un adaptateur compatible. Un <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con</a> ne possède qu’un stick. Pour en avoir deux, utilisez une paire de Joy-Con reconnue comme une seule manette.</p>

#### Éditeur du HUD, favoris et préréglages

<p><strong>Choix de la scène.</strong> Sélectionnez « Opérations », « Contre-la-montre » ou « Hostiles ». Choisissez une vignette ou utilisez les flèches. La comparaison affiche l’image d’origine à côté de votre création. Changer d’aperçu ne lance aucune mission et n’en débloque aucune dans le profil.</p>

<p><strong>Catalogue.</strong> Recherchez un élément par son nom. L’étoile permet de gérer les favoris et l’œil de régler la visibilité en jeu. Retirer un élément des favoris le laisse dans le catalogue complet sans modifier sa visibilité.</p>

<p>Vous pouvez activer ou désactiver le marqueur d'élimination séparément. Déplacez l’indicateur de touche pour repositionner les deux marqueurs. La position et la taille de l’indicateur de posture se règlent indépendamment.</p>

<p><strong>Modification directement sur l’image.</strong> Sélectionnez un élément, déplacez-le et ajustez sa taille. Utilisez la grille et le plein écran pour le positionner avec précision. Réduisez le panneau flottant ou faites-le glisser par son en-tête hors de la zone à modifier.</p>

<p><strong>Indications à l’écran et boutons.</strong> Vérifiez la taille et l’opacité des boutons, les messages d’interaction et l’indication permettant de passer une vidéo. Comparez les libellés courts et longs. Même si leur affichage est activé, certains messages n’apparaissent que lors de l’événement correspondant.</p>

<p><strong>Enregistrement d’une disposition.</strong> Donnez un nom à la disposition, puis rouvrez l’éditeur du HUD dans le même profil. Vérifiez le nom du préréglage, les favoris et la position du panneau flottant. Si le lanceur ne peut pas confirmer l’enregistrement, vérifiez le profil sélectionné avant de réessayer. Conservez le préréglage précédent jusqu’à ce que vous ayez identifié la disposition active. Avant toute réinitialisation, vérifiez quel préréglage est sélectionné.</p>

#### Événements du HUD et commande pour passer les vidéos

<p><strong>Indications de commandes.</strong> L’icône d’une action indique la commande qui lui est attribuée. Déplacez-la à l’aide du groupe de HUD associé. Quand vous modifiez l’échelle, prévoyez de la place pour les noms longs, les nombres et les symboles des touches. Vérifiez la disposition dans tous les modes de jeu.</p>

<p><strong>Éléments temporaires.</strong> Les changements d’équipement, les avertissements et les interactions dépendent des événements du jeu. Un élément activé peut apparaître quand l’événement correspondant se produit. L’éditeur peut laisser un exemple à l’écran pour vous permettre de le positionner.</p>

<p>Dans la version 1.02, le réticule ou l’indicateur de touche devient brièvement rouge quand le jeu vous attribue l’élimination d’un ennemi. Cet effet ne se déclenche pas si vous touchez l’ennemi sans l’éliminer.</p>

<p>Quand vous changez de posture, une silhouette et l’icône du bouton attribué s’affichent pendant environ une seconde. La silhouette montre votre nouvelle posture et peut varier selon le personnage.</p>

<p>Quand vous changez d’arme, les deux emplacements d’armes s’affichent pendant environ deux secondes. L’arme active apparaît en plus clair.</p>

<p><strong>Vidéos.</strong> Pour passer la séquence en cours, maintenez le bouton indiqué jusqu’à ce que l’anneau se remplisse. Si vous le relâchez trop tôt, le compte à rebours s’annule. Maintenez-le à nouveau pour faire réapparaître l’invite masquée.</p>
</details>

## Comprendre les statistiques manquantes

Un tiret peut indiquer qu’aucune valeur n’a été enregistrée. Une ancienne sauvegarde peut être antérieure à l’ajout d’un compteur. La date d’importation ne remplace pas un horodatage manquant. N’ajoutez pas les valeurs détaillées au total qu’elles composent.

[Consulter les informations sur les données et le réseau](TECHNOLOGY.md#données-locales-et-accès-au-réseau) · [Signaler une erreur dans la documentation](../CONTRIBUTING.md)

---

[Premiers pas](../README.md#premiers-pas) · [Gérer les profils](Profiles.md) · [Suivre les trophées](Profiles.md#trophées-locaux)

[Signalement concernant les commandes et les périphériques](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml)

---

<sub>[↑ Retour aux paramètres du joueur](README.md#paramètres-du-joueur) · [Tous les guides](README.md) · [Obtenir de l’aide](../SUPPORT.md#diagnostic-par-symptôme)</sub>
