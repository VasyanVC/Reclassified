# Guide du joueur

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/PLAYER.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/PLAYER.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/PLAYER.md) **[<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](PLAYER.md)** [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/PLAYER.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/PLAYER.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/PLAYER.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/PLAYER.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#premiers-pas) › [Tous les guides](README.md) › [🎛️ Paramètres du joueur](README.md#paramètres-du-joueur)</sub>

<sub>Ces paramètres s'appliquent à la version interne <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows. Vérifiez la disponibilité de la plate-forme ou trouvez un paramètre par mot-clé. · [Vérifiez la disponibilité de la plateforme](Installation.md#plateformes) · [trouver un paramètre par mot-clé](Settings.csv)</sub>

[Superposition](#superposition-en-jeu) · [Graphismes](#graphismes-et-performances) · [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR](#amd-fsr) · [HUD](#éditeur-hud) · [Son](#son-et-synchronisation) · [Musique du menu](#musique-du-menu) · [Commandes](#commandes) · [Profils et trophées](Profiles.md)

| Objectif | Où aller |
| --- | --- |
| 🎛️ Changer le raccourci de superposition | **Commandes → Bouton de basculement de superposition → Ouvrir / fermer** · [Vérifier l’affectation des touches](#si-le-raccourci-cesse-de-fonctionner) |
| 📈 Afficher les temps par image | **Graphiques → Surveillance** dans le lanceur ou Affichage → Surveillance dans la superposition · Sélectionner la zone de patinage. |
| 🖥️ Comparer deux préréglages d'images | **Graphismes** · Choisissez une scène et faites glisser le diviseur. Zoomez pour inspecter le même détail des deux côtés. |
| 🧩 Déplacer un élément HUD | [Éditeur HUD](#éditeur-hud) · Sélectionnez le mode et la scène avant de modifier la mise en page. |
| ⌨️ Naviguez dans le menu d'accueil | Utilisez Up ou Down pour sélectionner un élément de menu. Le survol de votre profil ouvre le panneau de compte. Le bouton de confirmation du contrôleur ouvre toujours l'élément sélectionné. Pour naviguer dans le panneau, déplacez le focus dedans. |
| 🌐 Changer le langage de l'interface | Ouvrez le menu profil sur l'écran d'accueil. Choisissez une langue ou utilisez la flèche pour voir les huit. Le choix appartient au profil actif. [Changez le langage du jeu séparément](Editions.md#quel-paramètre-de-langue-modifier-). |

## Rechercher dans le guide du lanceur

Ouvrez l'information sur l'écran d'accueil. Le guide contient 88 sujets d'aide et 25 avis de composantes. Parcourez-les dans l'ordre de lancement. Vous pouvez les rechercher hors ligne. Un lien vers un site Web nécessite une connexion Internet. · [Parcourir-les dans l'ordre des lanceurs](Information.md)

| Pour... | Dans la boîte de recherche |
| --- | --- |
| Trouver un réglage | Saisissez quelques mots du titre ou de la description. Chaque résultat contient tous les mots, quel que soit leur ordre. Dans l’interface anglaise, essayez `audio delay`. |
| Réviser plusieurs correspondances | Appuyez sur Entrée pour le résultat suivant ou Maj + Entrée pour le précédent. Vous pouvez également utiliser les flèches à l'écran. La liste s'enroule dans les deux sens. · <kbd>Enter</kbd> · <kbd>Shift</kbd> · <kbd>Enter</kbd> |
| Retourner aux sujets que vous avez ouverts | Effacez la boîte de recherche ou choisissez Contenu. Le guide restaure les sections qui étaient ouvertes avant que vous cherchiez. |

La recherche utilise le langage de lancement sélectionné. Les [textes de licence](Notices.md) restent dans leur langue originale. Si un terme traduit ne trouve rien dans un avis, essayez le nom du composant, tel que `zlib`.

## Paramètres du jeu

### Superposition en jeu

**La superposition ne met pas en pause le gameplay.** Pause d'abord si nécessaire. Faites glisser le bord droit pour redimensionner le panneau de 70% à 140%. Double-cliquez sur le bord pour restaurer 100%. Le HUD garde sa propre échelle.

**Commandes → Bouton de basculement de superposition → Ouvrir / fermer**

Choisissez une touche de touche ou de contrôleur pour ouvrir et fermer la superposition. Les fixations clavier, contrôleur standard et contrôleur personnalisé sont enregistrées séparément pour chaque profil.

Boutons de souris, la roue de défilement et les axes de bâton ne peuvent pas la basculer. Les changements de superposition s'enregistrent immédiatement sur le profil actif. Dans le lanceur, utilisez Enregistrer pour conserver les paramètres ordinaires ou Annuler pour revenir aux modifications en attente.

| Contrôles de la superposition | Jeu 1.00 | Jeu 1.02 |
| --- | :---: | :---: |
| Affichage et sortie audio, couleur, volume maître et retard audio | ✓ | ✓ |
| Champ de vision et niveaux audio individuels | — | ✓ |

Choisissez le rendu GPU dans le lanceur avant de commencer le jeu.

| Surveiller la vue | Quand l'utiliser |
| --- | --- |
| FPS | Gardez un petit comptoir visible pendant le jeu. |
| Compact | Vérifiez la marche sans couvrir une grande partie de la HUD. |
| Paçage du cadre | Recherchez des pics lorsque le mouvement est inégal. |
| Système | Comparer l'utilisation des ressources tout en modifiant les paramètres graphiques. |
| Détaillé | Inspectez le moment et la performance ensemble dans une scène répétable. |

Sélectionnez Off pour masquer le moniteur. La position et l'échelle du panneau appartiennent au profil.

### Graphismes et performances

| Si vous changez... | Gardez ça réparé. | Surveillez... |
| --- | --- | --- |
| 🖥️ Taille de la fenêtre | Échelle de soumission | Des menus ou un HUD qui se déplace par rapport aux bords |
| 🔍 Résolution des appels d'offres | Taille de la fenêtre et position de la caméra | Détail dans la scène 3D et changements dans le temps d'exécution |
| 🎛️ Largeur de la superposition | Taille de la fenêtre et échelle de rendu | Emballage du texte à l'intérieur de la superposition |

Pour un [rapport graphique](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml), indiquez à la fois la taille de sortie en pixels et l'échelle de rendu. Les dimensions d'une capture d'écran à elles seules ne peuvent pas nous dire la résolution de rendu interne.

[Vérifier une scène floue ou un HUD tronqué](../SUPPORT.md#vérifier-laffichage) · [Comparer deux essais](Comparison.md#comparer-deux-essais)

Ajustez les [préréglages de couleur](#préréglages-de-couleurs) sous Affichage. Utilisez Graphics pour comparer la qualité de rendu et les temps de monitoring.

Réglez la taille de la lecture des performances à 75–150%. Ce réglage est indépendant de la largeur de la superposition. Pour comparer les temps d'image, répéter une route deux fois après la préparation du shader avec le même mode de puissance et VSync. Réduire la résolution de rendu une étape et répéter avant de changer l'anti-aliasing.

Utilisez une scène comme référence. Réglez d'abord la cible d'image et le mode fenêtre. Changer la résolution, le filtrage et l'anti-aliasing un à la fois. À 30 FPS, le cadre a environ 33.3 ms. A 60 FPS le budget est d'environ 16.7 ms. Le lanceur montre les numéros d'échantillon pour organiser le moniteur. Mesurer le rendement réel d'une mission.

**Graphics** offre cinq préréglages de qualité et personnalisé. Le contour et le titre identifient le préréglage actif. Choisissez une scène et deux options au-dessus de l'image, puis faites glisser le diviseur sur le même détail au 2× ou au 4× zoom. L'aperçu laisse les paramètres actifs inchangés. Enregistrez les paramètres que vous souhaitez utiliser dans le jeu.

| Réglage | Que chercher |
| --- | --- |
| Dispositif de rendu | Commencez par Auto. Si nécessaire, choisissez un GPU intégré ou discret. <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SwiftShader rend sur le CPU pour les diagnostics. Choisissez l'écran séparément sous Affichage. |
| Ombres | Utilisation minimale et faible 1024 × 1024 cartes d'ombres. Faible adoucit les bords. Utilisation moyenne 2048 × 2048 et Utilisation maximale 3072 × 3072. |
| Textures et modèles | La version 1.02 ajoute cinq niveaux de détails pour chacun. Ces contrôles ne sont pas disponibles dans 1.00. |
| Filtrage anisotrope | Comparer les planchers distants avec le même angle de caméra. Le filtrage va jusqu'à 16× et peut être réglé indépendamment de <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR. |
| <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA et <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS | Avec <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR désactivé, comparez les niveaux 1 à 4 de <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA sur les bords fins. Réduire l'affûtage de <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS si des contours brillants apparaissent. Réglez-le à zéro pour désactiver l'affûtage. |

**Une comparaison pratique.** Choisissez une scène sauvée avec des coins sombres et un ciel lumineux. Déplacez le diviseur de comparaison tout en ajustant gamma, ombres et points forts. Ensuite, inspectez les bords fins avec <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA et aiguisez seulement au besoin. Vérifiez le mouvement dans une mission avec VSync et la vue frame-time. L'aperçu aide avec la couleur et la composition, tandis que le panneau live montre le timing réel.

### Préréglages de couleurs

Dans Display, utilisez Original comme référence. Chaque profil peut stocker jusqu'à cinq presets nommés. Les noms restent comme dactylographiés lorsque vous changez la langue de l'interface. Un nom peut utiliser jusqu'à 64 octets dans UTF-8. Les lettres Accented et certains autres caractères utilisent plus d'un octet.

| Pour... | Choisir... |
| --- | --- |
| Conservez un nouveau préréglage ou un changement à celui existant | **Enregistrer** dans la barre d'outils ou dans la [boîte de dialogue de sortie](#enregistrer-annuler-et-réinitialiser). |
| Annuler un renom tout en conservant le réglage de teinte précédent | Un autre désactive le réglage de la teinte. |
| Laisser sans tenir un nouveau préréglage | **Annuler** dans la boîte de dialogue de sortie. Une fente utilisée uniquement par le préréglage écarté devient disponible à nouveau. |
| Rétablir les paramètres d’affichage par défaut | **Réinitialiser** dans la barre d'outils. Les préréglages précédemment enregistrés restent disponibles. |

Si le lanceur ne peut pas annuler un changement, vérifiez le profil actif et rouvrez Display avant d'éditer à nouveau. Comparez le nom et les couleurs stockés avec ce que vous attendez. Une modification plus récente peut avoir changé le même préréglage.

### AMD FSR

Graphisme → <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR commence. L'activer sélectionne Native AA. Choisissez [FSR 3.1.6](https://gpuopen.com/fidelityfx-super-resolution-3/) ou [FSR 2.3.4](https://gpuopen.com/fidelityfx-superresolution-2/). Les deux utilisent des images antérieures pour reconstruire l'image. Cette version ne génère pas de cadres intermédiaires.

| Mode | Part approximative des pixels de scène rendus avant la reconstruction |
| --- | ---: |
| AA indigène | 100% |
| Qualité | 44% |
| Équilibré | 35% |
| Performances | 25% |

La taille de sortie reste la même. Ces pourcentages décrivent le nombre de pixels. Les temps de trame dépendent de la scène, CPU et GPU. Si des objets en mouvement quittent les sentiers, essayez Qualité, Native AA ou éteignez <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR.

- <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR doit être désactivé pour régler les commandes séparées <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA et <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS. Le filtrage anisotrope reste disponible de toute façon. La commutation des préréglages graphiques maintient vos paramètres <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR.
- Si le lanceur vous demande de choisir une version <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR, sélectionnez-en une même si l'effet est désactivé.
- Après avoir changé le moniteur ou l'appareil de rendu, vérifiez l'état de préparation de l'ombrage et répétez la préparation seulement si demandé. Changer seule la sortie audio ne nécessite aucune préparation shader.

[Vérifiez un problème graphique](../SUPPORT.md#vérifier-laffichage) · [Mentions légales des composants](Notices.md#interface-audio-entrées-et-rendu)

### Éditeur HUD

Choisissez Opérations, Essais temporels ou hostiles, puis sélectionnez une scène. Faites glisser un élément sur l'aperçu et utilisez la grille pour affiner le placement. Comparez les deux mises en page avant d'enregistrer un préréglage. Changer un aperçu ne déverrouille pas une mission.

L'étoile ajoute un favori. La visibilité des yeux est contrôlée. Un prompt activé a encore besoin d'un événement de gameplay correspondant. Laissez de la place pour des étiquettes plus longues et des icônes d'entrée lors de la commutation des langues ou des appareils. Le lanceur traduit les noms préréglés intégrés. Vos noms préréglés HUD restent tels que vous les avez entrés.

### Son et synchronisation

Utilisez le niveau maître pour l'ensemble du mélange. Régler le dialogue, les effets et la musique indépendamment. Les nouveaux profils commencent à 100% volume maître. Le lanceur conserve la valeur enregistrée d'un profil existant. Si une seule scène semble différente, vérifiez si c'est un film avec une bande son prémixée.

Le lanceur joue un échantillon de voix russe dans l'interface russe et un échantillon d'anglais dans les sept autres langues. Le jeu utilise le dialogue disponible pour votre édition et la langue de jeu sélectionnée.

#### Musique du menu

L'écran d'accueil dispose d'un lecteur séparé pour Black Standard par <picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC. Son volume est indépendant du décor musical du jeu. Si le lecteur disparaît, retournez à l'écran d'accueil, fermez le menu de profil et agrandissez la fenêtre. La lecture peut se poursuivre pendant que les contrôles sont cachés.

| Contrôle | Décision |
| --- | --- |
| Enregistrement | Si le chargement échoue, sélectionnez à nouveau l'enregistrement pour réessayer à partir de la dernière position. |
| Forme d'onde | Cliquez ou faites glisser pour chercher. Sur un écran tactile, faites glisser avec un doigt et soulevez-le pour finir. Une seconde touche devrait laisser l'aperçu en place. |
| Clavier ou contrôleur | À partir du bouton d'enregistrement, appuyez sur <kbd>Tab</kbd> pour focaliser la forme d'onde. Utilisez ← ou → pour bouger une seconde à la fois. Sur un contrôleur, focalisez la forme d'onde et appuyez sur Confirmer. Appuyez à gauche ou à droite sur le D-pad pour chercher, puis appuyez sur Confirmer ou Revenir à la fin. |
| Président | Mute ou unmute. La piste continue d'avancer tout en étant muette. |
| Volume | Faites glisser le curseur ou faites défiler le contrôle. |

La musique du menu disparaît lorsque vous ouvrez Sound, minimisez le lanceur ou démarrez le jeu. Si le lanceur est silencieux mais que vous entendez l'audio dans une mission, vérifiez d'abord le lecteur et le mélangeur de volume <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Pour les problèmes de dialogue ou de cinéma, voir Son et films. · [Son et vidéos](../SUPPORT.md#son-et-vidéos)

#### Correction du décalage audio

Utilisez Sound → Correction de retard audio pour un intervalle de temps cohérent. Le lanceur offre −100 à +100 ms en pas de 1 ms. À 0 ms, le jeu ajuste toujours automatiquement le timing.

| Ce que vous remarquez | Quoi essayer? |
| --- | --- |
| Vous entendez le son avant le mouvement correspondant | Augmentez la valeur pour retarder le son. |
| Vous voyez le mouvement avant d'entendre le son | Diminuer la valeur pour réduire le délai supplémentaire. |
| L'écart grandit, ou le son se brise | Laisser la valeur inchangée et vérifier la dérive ou les abandons. · [contrôle de la dérive ou des abandons](../SUPPORT.md#son-et-vidéos) |

Remarquez la valeur originale. Essayez un petit changement, sélectionnez Enregistrer dans le lanceur et répétez le même moment sur la même sortie. Restaurer la valeur originale si elle n'aide pas. Vérifiez à nouveau après avoir commuté les haut-parleurs et les écouteurs.

[Vérifier le son et la synchronisation](../SUPPORT.md#son-et-vidéos) · [Signaler un problème de lecture](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml)

## Commandes

[Vérifier la détection, les affectations et les indications de touches](../SUPPORT.md#vérifier-les-entrées) · [Double entrée ou changement d'invites](../SUPPORT.md#entrées-en-double-et-changements-dindications-de-touches) · [Ce qui a été testé](#commandes-de-la-version-de-test)

| Entrée | Comportement |
| --- | --- |
| Clavier et souris | Attribuer des actions aux touches, boutons de souris ou rotation des roues. Le défilement dans l'une ou l'autre direction utilise la même liaison. Le clic moyen est une entrée séparée. |
| Contrôleur | Choisissez les symboles <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station, <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box ou <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console. Vérifiez l'appareil détecté avant de régler des bâtons ou des vibrations. |
| Automatique | Les prompts suivent l'entrée active. Le clavier et le mouvement du contrôleur ne s'additionnent pas. |

Les noms de disposition décrivent les invites. Ils ne peuvent pas ajouter de capteurs ou de vibrations à un appareil. Pour l'invite de saut, maintenez le bouton jusqu'à ce que la bague se remplisse. Si vous relâchez le bouton trop tôt, le compte à rebours s’annule.

## Commandes de la version de test

| Entrée | Comportement observé |
| --- | --- |
| Clavier et souris | Utilisé pendant la session Opération 1 |
| <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense | Détecté dans un test <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Vérifiez un problème d'entrée · [Vérifier un problème de commandes](../SUPPORT.md#vérifier-la-manette) |

<details><summary>Quelles caractéristiques <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense ont été testées ?</summary>

Lors d'un test en mode fenêtre le 12 décembre 2026, <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL a rapporté la prise en charge du touchpad, du gyroscope et des vibrations sur un contrôleur <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense connecté. Le jeu a utilisé des événements scriptés en mode contrôleur.

| Signal | Preuves | Toujours invérifié par cette course |
| --- | --- | --- |
| Connexion | <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows a signalé un contrôleur sans fil <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense | Le nom seul ne peut pas identifier USB ou <picture><img src="../../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth |
| Vibrations | <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL accepté dix commandes de sortie | Ce que le joueur ressent, intensité et timing |
| Capteurs | <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL a signalé un gyro et un touchpad | Précision du mouvement et gestes tactiles pendant le jeu |

Pour un suivi utile, inclure la connexion que vous avez utilisée et la réponse que vous avez observée. Vérifiez les rapports existants. · [Consulter les signalements existants](../SUPPORT.md#vérifier-la-manette)

</details>

Ces contrôles décrivent la version interne et peuvent changer. Le résultat du contrôleur n'établit pas la parité des fonctions.

## Profils et son

Les tests ont utilisé un profil local distinct. Les paramètres du champ de vision, du volume et de l'affichage ont été modifiés dans le jeu et vérifiés dans le lanceur. Les nouvelles valeurs du lanceur ont ensuite été vérifiées après le redémarrage. Les enregistrements audio ont testé la musique, les effets et le dialogue de menu indépendamment.

## Si le raccourci cesse de fonctionner

1. Vérifiez l'avatar et le nom du profil actif dans le lanceur.
2. Dans Contrôles, choisissez le bouton clé ou contrôleur qui ouvre et ferme la superposition.
3. Commencez le jeu et vérifiez l'indice. L'indice disparaît automatiquement. Un compteur FPS visible peut rester à l'écran après son départ.
4. Si l'invite semble fausse, comparez la mise en page du bouton sélectionné avec l'appareil détecté. Une mise en page modifie les symboles, tandis que la liaison modifie l'entrée.

## Référence du lanceur

<details open><summary><strong>🎛️ Utilisation de la superposition dans une mission</strong></summary>

#### Ouvrir et redimensionner la superposition

<p>Lorsque le jeu commence, cherchez l'indice de superposition. Il affiche la clé ou le bouton assigné à votre appareil d'entrée actuel. Utilisez ce contrôle pour ouvrir la superposition et pressez-la de nouveau pour la fermer. Les cinq onglets sont Trophies, Display, Audio, Controls et Cheats.</p>

<p>Le jeu continue pendant que la superposition est ouverte. Si nécessaire, mettez-le d’abord en pause. L’en-tête indique votre avatar, votre pseudo, la langue et le périphérique d’entrée actif.</p>

<p>Faites glisser le bord droit pour régler la taille de 70 à 140 %. Un double-clic sur ce bord rétablit l’échelle de 100 %. La taille du HUD reste inchangée.</p>

<p>Modes d'affichage des commutateurs fendu et plein écran. Le jeu de sortie demande confirmation. Les progrès non enregistrés peuvent être perdus. Faites défiler la roue sur le contenu de l'onglet. Cliquez sur un cap avec une flèche pour l'agrandir ou l'effondrer. Essayez d'afficher → Surveillance.</p>

#### Affichage, son et suivi en jeu

<p>Les modifications apportées dans la superposition s’appliquent immédiatement et sont enregistrées dans le profil actif. Après avoir quitté le jeu, ouvrez ce profil dans le lanceur. Aucun enregistrement séparé n’est nécessaire.</p>

<p>Utiliser Display dans la superposition pour l'étalonnage et la surveillance. La version 1.02 vous permet également d'ajuster le champ de vision ici. Dans le lanceur, Monitoring est sous Graphics. Choisissez le rendu GPU dans le lanceur avant de commencer le jeu.</p>

<p>Dans la superposition, Audio contrôle la sortie, le volume maître et le délai. La version 1.02 ajoute des niveaux de canaux individuels. Dans le lanceur, ouvrez Sound et sélectionnez le haut-parleur pour tester un canal. Réinitialiser n'affecte que ce paramètre. Le niveau master par défaut est de 100%. Si la parole est difficile à entendre, baissez d'abord la musique ou les effets.</p>

<p><strong>Connecté un moniteur ou un casque pendant le jeu?</strong> Ouvrez Affichage ou Audio et sélectionnez les flèches circulaires à côté de la liste des appareils. Passez sur une ligne pour voir le nom complet, puis sélectionnez l'appareil. Le choix est enregistré dans le profil que vous avez lancé avec.</p>

#### Tester les réglages

<p>Choisissez une scène sans danger. La superposition ne met pas le jeu en pause. Modifiez un seul réglage, fermez le panneau avec la commande attribuée et comparez la même scène.</p>

<p>Dans une scène avec des voix et de la musique, vérifiez le volume général puis chaque canal. Comparez les ombres et les hautes lumières sans modifier le champ de vision.</p>

<p>Dans le lanceur, rouvrez le même profil. En cas d’écart, vérifiez si vous avez enregistré les modifications dans le lanceur ou restauré d’anciens réglages depuis une archive.</p>

#### Enregistrer, annuler et réinitialiser

<p>Dans la barre d’outils du lanceur, « Annuler » revient sur la dernière modification. « Réinitialiser » rétablit les valeurs par défaut de la section. Pour ne réinitialiser qu’un réglage, utilisez l’icône à côté de celui-ci si elle est disponible.</p>

<p>La boîte de dialogue Enregistrer les modifications n'a pas de limite de temps. Choisissez Enregistrer pour conserver vos modifications ou Annuler pour restaurer les paramètres précédents et quitter la page. Appuyez sur <kbd>Esc</kbd> ou utilisez l'action Back du contrôleur pour rester sur la page. Si vous tapiez dans un champ de nombres, focus retourne à ce champ afin que vous puissiez continuer à l'éditer.</p>

<p>Dans Cheats, distinguer les changements d'effet des changements de progrès. Avant de modifier un enregistrement, vérifiez le profil actif et attendez que le bouton de confirmation devienne disponible. Exportez votre profil avant d'expérimenter.</p>
</details>

<details open><summary><strong>🖥️ Affichage, graphiques et chronométrage des images</strong></summary>

#### Affichage, fréquence d’images et champ de vision

<p><strong>Fenêtre de jeu.</strong> Fullscreen change la façon dont le jeu est présenté. Auto suit l'écran primaire <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows pendant le jeu. Sélectionnez un affichage par nom pour continuer à l'utiliser. La liste montre le rapport d'aspect, la résolution et le taux de rafraîchissement. Monitor rafraîchissement dans Hz décrit les mises à jour d'affichage, tandis que fps mesure les images produites par le jeu. Un écran 144 Hz ne soulève pas automatiquement une limite de 60 fps.</p>

<p><strong>Fréquence d’images et synchronisation.</strong> La fréquence d’origine visée est de 30 fps. À 60 fps, le système doit préparer de nouvelles images plus souvent. La synchronisation verticale coordonne la présentation des images avec le rafraîchissement de l’écran et peut influer sur la latence des commandes.</p>

<p><strong>Champ de vision.</strong> Comparez l’angle de vue d’origine et celui que vous avez choisi dans la même scène. Un champ de vision plus large montre davantage le décor et fait paraître plus petits les objets au centre de l’image. Vérifiez le résultat en intérieur et en extérieur.</p>

<p><strong>Étalonnage.</strong> Choisissez une image qui comporte à la fois des ombres et des hautes lumières. Déplacez la ligne de séparation pour repérer les zones où les détails disparaissent. L’aperçu vous aide à régler l’image sans effectuer de mesure sur votre écran.</p>

#### Graphismes, filtrage et netteté

<p>Choisissez l'appareil de rendu et la qualité prédéfinie séparément de l'affichage. Commencez par Auto. La version 1.02 ajoute cinq niveaux de détail chacun pour les textures et les modèles. Pour la reconstruction temporelle, voir <a href="#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR</a>. · <a href="#graphismes-et-performances">dispositif de rendu et préréglage de qualité</a></p>

<p><strong>Résolution interne.</strong> Le jeu calcule la scène à la résolution choisie et l’affiche dans la fenêtre. Une résolution plus élevée peut améliorer les détails fins et solliciter davantage le GPU. Un changement d’échelle peut nécessiter une nouvelle préparation des shaders.</p>

<p><strong>Filtrage et anticrénelage.</strong> Pour évaluer le filtrage anisotrope, observez les motifs du sol au loin. Les niveaux de <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a> modifient le traitement des contours très contrastés de l’image. Examinez les lignes fines et les diagonales. Le niveau de SMAA ne multiplie pas la résolution.</p>

<p><a href="https://gpuopen.com/fidelityfx-cas/"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX</a> <strong>(Sharpness).</strong> Le filtre utilise l'algorithme d'affûtage contrasté-adaptif (<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS). Comparer les deux moitiés d'un seul cadre. Si des halos brillants ou du bruit apparaissent, réduisez la valeur. L'affûtage met l'accent sur les bords existants et ne peut pas récupérer les détails de texture manquants.</p>

<p>Le filtrage peut être désactivé ou réglé à 2×, 4×, 8× ou 16×. Avec <a href="#amd-fsr"><picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR</a> désactivé, choisissez un niveau <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA de 1 à 4 ou éteignez-le. Un niveau de netteté de 0% désactive <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FidelityFX <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS. La qualité de l'ombre peut être définie indépendamment.</p>

#### Choix des paramètres d’image

<p><strong>Ordre suggéré.</strong> Vérifiez d’abord les paramètres de la fenêtre et la fréquence d’images visée. Mesurez le temps de rendu par image dans une scène. Réglez séparément la résolution interne, le filtrage et le <a href="https://github.com/iryoku/smaa"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA</a>, puis ajustez la netteté. Vous distinguerez ainsi plus facilement les changements de niveau de détail des variations de contraste des contours.</p>

<p><strong>Fonctionnement du <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA.</strong> L'algorithme détecte les bords des différences de luminance, puis utilise les bords voisins et les tables de recherche pour calculer les poids de mélange. La passe finale mélange les pixels voisins avec ces poids. L'application d'un fort affûtage peut mettre à nouveau l'accent sur les bords.</p>

<p><strong>Limites de la comparaison.</strong> L’aperçu permet d’examiner les détails d’une image fixe. Lancez un niveau pour juger les mouvements, la latence et les ralentissements ponctuels. Les valeurs de l’aperçu ne mesurent pas les performances de votre PC.</p>

#### Suivre et interpréter les indicateurs de performance

<p><strong>Choix de la vue.</strong> Pour garder un compteur à l’écran, choisissez « FPS seulement ». La vue compacte indique aussi la régularité de l’affichage. Les vues système et détaillée permettent de comparer la charge et les durées. Le graphique de régularité montre les variations du temps de rendu par image.</p>

<p><strong>Interprétation des valeurs.</strong> À 60 images par seconde, chaque image dispose d’environ 16,7 ms, contre 33,3 ms à 30 images par seconde. Les pics indiquent des images plus longues à produire. L’indicateur « 1% low » révèle les ralentissements ponctuels que la moyenne peut masquer.</p>

<p><strong>Aperçu et mesure.</strong> Le lanceur affiche des exemples de valeurs pour vous aider à régler la position et la taille de l’indicateur. Les mesures réelles apparaissent en jeu. Comparez la même scène dans des conditions similaires et ne modifiez qu’un réglage à la fois.</p>

<p>Si le compteur masque la mini-carte, ouvrez « Affichage » dans la superposition. Dans « Suivi des performances », réglez sa position horizontale et verticale ou sa taille (75 à 150 %). Choisissez « Désactivé » pour le masquer.</p>
</details>

<details open><summary><strong>🔊 Chaînes audio et paramètres par profil</strong></summary>

#### Audio, échantillons et synchronisation

<p><strong>Produit.</strong> Auto suit la sortie par défaut de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows pendant la lecture. Si la connexion du casque change par défaut, le son bascule sans redémarrer. L'icône affiche le type d'appareil. Pour continuer à utiliser une sortie, choisissez-la par nom. Utilisez les flèches pour rafraîchir la liste.</p>

<p><strong>Niveaux de volume.</strong> Le volume maître contrôle le niveau global. Effets, voix et musique ont des contrôles séparés. L'élévation d'une catégorie ne peut pas restaurer le son alors que le niveau maître est zéro. Après avoir débranché le casque, vérifiez la sortie du jeu et le réglage de mute dans Volume Mixer. Chaque sortie peut avoir un état muet différent.</p>

<p><strong>Aperçu.</strong> Utilisez les boutons de haut-parleur pour comparer les catégories. L'interface russe utilise un échantillon de voix russe. Tous les autres langages d'interface utilisent l'exemple anglais. Prévisualiser l'audio laisse le langage du jeu inchangé. Une bande son de film peut déjà mélanger la parole, la musique et les effets.</p>

<p><strong>Synchronisation.</strong> L'offset déplace l'audio par rapport à la vidéo en millisecondes. Faites de petits ajustements et comparez le même événement. Vérifiez à nouveau après avoir changé le périphérique de sortie. La musique au menu a son propre volume. Mutting du joueur maintient la piste en marche. · <a href="#musique-du-menu">Musique du menu</a></p>

#### Paramètres de jeu sur PC

<p>L'<strong>affichage</strong> sélectionne l'écran de la fenêtre. L'appareil de rendu dessine les cadres. La résolution de rendu définit la taille de l'image avant d'atteindre l'affichage.</p>

<p><strong>Affichage et graphismes.</strong> Dans « Affichage », réglez le mode de fenêtre, la fréquence d’images, le champ de vision et les couleurs. Dans « Graphismes », réglez la résolution de rendu, le filtrage des textures, l’anticrénelage et la netteté.</p>

<p><strong>Commandes.</strong> Associez des actions aux touches du clavier, aux boutons de la souris et à la molette. Choisissez une disposition pour la manette et réglez les sticks et les vibrations. Les indications à l’écran tiennent compte du périphérique sélectionné et des commandes attribuées. Les vibrations dépendent du matériel et du type de connexion.</p>

<p><strong>Éditeur du HUD.</strong> Choisissez un mode et une scène. Déplacez les éléments dans l’aperçu, redimensionnez-les ou modifiez leur visibilité. Ajoutez les éléments fréquents aux favoris avec l’étoile et comparez votre disposition à celle d’origine.</p>

<p><strong>Audio et suivi des performances.</strong> Réglez le volume général et celui de chaque catégorie audio. Choisissez un simple compteur de FPS ou un relevé détaillé des temps de rendu par image. Dans l’aperçu, déplacez ou redimensionnez cet indicateur.</p>

<p><strong>Profils.</strong> Les paramètres, sauvegardes, trophées locaux et statistiques sont propres à chaque joueur. Exportez votre profil pour le transférer. Les modificateurs de jeu peuvent affecter la progression. Sauvegardez d’abord votre profil.</p>
</details>

<details open><summary><strong>🎮 Reliures et invites de périphérique</strong></summary>

#### Raccourci de la superposition et périphérique d’entrée

<p>Dans « Commandes », sélectionnez le périphérique, puis « Touche de l’interface en jeu » et « Ouvrir / fermer ». Appuyez sur la nouvelle touche ou le bouton de la manette.</p>

<p>Les axes des sticks, la molette et les boutons de la souris ne permettent pas d’ouvrir ou de fermer la superposition. Choisissez une touche ou un bouton libre pour éviter de l’ouvrir par inadvertance en jouant.</p>

<p>Si le raccourci ne fonctionne pas, vérifiez le périphérique d’entrée. Le clavier, la manette et le périphérique personnalisé ont chacun leur raccourci. L’icône de réinitialisation voisine rétablit l’affectation par défaut.</p>

#### Actions, affectations et icônes

<p>Recherchez le nom de l’action dans « Commandes ». Les affectations d’une même action peuvent varier entre le clavier et la souris, la manette et le périphérique personnalisé. Si un guide utilise une autre disposition, repérez l’action par sa fonction.</p>

<p>Par exemple, vérifiez l’icône à côté de « Pause » pour le périphérique actif. Changer de famille d’icônes modifie l’apparence des indications. Pour modifier l’affectation, sélectionnez la ligne de l’action et attribuez-lui une nouvelle commande.</p>

<p>Si une indication ne correspond pas à vos attentes, vérifiez le profil et le dernier périphérique utilisé en mode « Automatique ». Comparez les affectations dans « Commandes » avec les indications du HUD. La superposition a sa propre commande « Ouvrir / fermer ».</p>
</details>

<details open><summary><strong>🧩 Périphériques d'entrée, appels HUD et boutons</strong></summary>

#### Clavier, souris et indications de commandes

<p><strong>Réaffectation des commandes.</strong> Choisissez un appareil d'entrée et d'action, puis appuyez sur la touche ou le bouton désiré. Rotation de la roue pour lier le défilement. Les deux directions partagent une seule liaison. Le clic moyen est une entrée séparée. Vérifiez que les actions connexes restent accessibles après les modifications.</p>

<p><strong>Contexte de l’action.</strong> Un appui bref et un appui prolongé peuvent déclencher des actions différentes. Le rechargement et les interactions dépendent par exemple de la durée de l’appui. Au clavier, vous pouvez attribuer une touche distincte pour vous allonger.</p>

<p><strong>Libellés.</strong> Les indications de commandes suivent la disposition active. Si un symbole vous surprend, vérifiez le profil, le périphérique et les modifications enregistrées. La taille des icônes du HUD est indépendante de l’affectation des commandes.</p>

<p>En mode « Automatique », la source change selon le périphérique utilisé. Appuyez sur une touche ou déplacez la souris, puis appuyez sur un bouton de la manette ou bougez un stick. Observez les indications de commandes. Les mouvements des deux périphériques ne s’additionnent pas. Pour un modèle non standard, sélectionnez « Périphérique personnalisé » et affectez les boutons et les deux sens de chaque axe.</p>

<p>Dans la superposition, étendez la vue de la console avant ou arrière et cliquez sur une zone surlignée pour sauter à son groupe d'action. Pour restaurer une seule liaison, faites un clic droit sur la ligne modifiée et sélectionnez Réinitialiser la liaison.</p>

#### Manette, sticks, capteurs de mouvement et vibrations

<p><strong>Disposition des boutons.</strong> Les dispositions <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Gaming Station, <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Play Box et <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console changent les symboles des boutons. La couleur sélectionnée indique l’état de la connexion et les fonctions disponibles. Appuyez sur un bouton pour mettre en évidence les actions associées. Le schéma indique les mouvements des sticks.</p>

| Famille de symboles | Exemples |
| --- | --- |
| <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Station de jeux | <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualShock 3, DualShock 4, DualSense |
| Boîte à <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;jouer | <picture><img src="../../../docs/marks/xbox.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Xbox 360, Xbox One, Xbox Series |
| Console <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;portable | <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Switch Pro, Joy-Con (L/R), <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U Pro Controller |

<p><strong>Informations sur l’appareil.</strong> Pour sélectionner la manette active, le lanceur utilise <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL</a> pour lire son identifiant, sa famille, son type de connexion et ses capacités de vibration et de détection gyroscopique. Les diagnostics utilisent les valeurs des axes et l’état des boutons. Le test du gyroscope mesure la vitesse angulaire sur trois axes. Ces données sont traitées sur votre PC.</p>

<p><strong>Tests des commandes.</strong> Dans Contrôles, sélectionnez le contrôleur connecté. Utilisez des bâtons d'essai avec les bâtons au repos, puis déplacez-les à travers leur gamme complète. Si le gyroscope de test est disponible, vérifiez les lectures pendant que le contrôleur est toujours, puis inclinez-le. Changer la disposition du bouton ne peut pas activer un capteur manquant.</p>

<p><strong>Les vibrations.</strong> Gardez le lanceur au centre. Activer la vibration, choisir une faible résistance au-dessus de zéro et sélectionner la vibration d'essai une fois. Attendez que le bouton soit à nouveau disponible. S'il disparaît lorsque vous changez de connexion, vérifiez si la nouvelle connexion signale un support de vibration. Comparer le test avec un événement spécifique dans le jeu et rapporter les deux résultats séparément. La force s'applique aux événements de jeu locaux. Le support moteur et effet dépend du contrôleur et de la connexion. · <a href="../SUPPORT.md#vérifier-la-manette">rendre compte séparément des deux résultats</a></p>

<p>Chaque nom désigne une famille de dispositions. Les axes, boutons et capteurs disponibles dépendent de la détection par <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows et <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL. Pour la <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U, il faut un pilote ou un adaptateur compatible. Un <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con</a> ne possède qu’un stick. Pour en avoir deux, utilisez une paire de Joy-Con reconnue comme une seule manette.</p>

#### Éditeur du HUD, favoris et préréglages

<p><strong>Choix de la scène.</strong> Sélectionnez « Opérations », « Contre-la-montre » ou « Hostiles ». Choisissez une vignette ou utilisez les flèches. La comparaison affiche l’image d’origine à côté de votre création. Changer d’aperçu ne lance aucune mission et n’en débloque aucune dans le profil.</p>

<p><strong>Catalogue.</strong> Recherchez un élément par son nom. L’étoile permet de gérer les favoris et l’œil de régler la visibilité en jeu. Retirer un élément des favoris le laisse dans le catalogue complet sans modifier sa visibilité.</p>

<p><strong>Modification directement sur l’image.</strong> Sélectionnez un élément, déplacez-le et ajustez sa taille. Utilisez la grille et le plein écran pour le positionner avec précision. Réduisez le panneau flottant ou faites-le glisser par son en-tête hors de la zone à modifier.</p>

<p><strong>Indications à l’écran et boutons.</strong> Vérifiez la taille et l’opacité des boutons, les messages d’interaction et l’indication permettant de passer une vidéo. Comparez les libellés courts et longs. Même si leur affichage est activé, certains messages n’apparaissent que lors de l’événement correspondant.</p>

<p><strong>Sauver une mise en page.</strong> Donnez un nom à la mise en page, puis rouvrez l'éditeur HUD dans le même profil. Vérifiez le nom, les favoris et la position du panneau flottant. Si le lanceur ne peut pas confirmer une sauvegarde, vérifiez le profil sélectionné avant d'essayer à nouveau. Gardez le préréglage précédent jusqu'à ce que vous sachiez quelle disposition est active. Avant de réinitialiser, confirmez le préréglage sélectionné.</p>

#### Événements du HUD et commande pour passer les vidéos

<p><strong>Indications de commandes.</strong> L’icône d’une action indique la commande qui lui est attribuée. Déplacez-la à l’aide du groupe de HUD associé. Quand vous modifiez l’échelle, prévoyez de la place pour les noms longs, les nombres et les symboles des touches. Vérifiez la disposition dans tous les modes de jeu.</p>

<p><strong>Éléments temporaires.</strong> Les changements d’équipement, les avertissements et les interactions dépendent des événements du jeu. Un élément activé peut apparaître quand l’événement correspondant se produit. L’éditeur peut laisser un exemple à l’écran pour vous permettre de le positionner.</p>

<p><strong>Vidéos.</strong> Pour passer la séquence en cours, maintenez le bouton indiqué jusqu’à ce que l’anneau se remplisse. Si vous le relâchez trop tôt, le compte à rebours s’annule. Maintenez-le à nouveau pour faire réapparaître l’invite masquée.</p>
</details>

## Comprendre les statistiques manquantes

Un tiret peut signifier qu'il n'y a pas de valeur enregistrée. Un ancien save peut précéder un compteur. Un horodatage manquant n'est pas remplacé par la date d'importation. Ne pas ajouter une ventilation au total qu'elle décrit.

[Consulter les informations sur les données et le réseau](TECHNOLOGY.md#données-locales-et-accès-au-réseau) · [Signaler une erreur dans la documentation](../CONTRIBUTING.md)

---

[Premiers pas](../README.md#premiers-pas) · [Gérer les profils](Profiles.md) · [Trophées de piste](Profiles.md#trophées-locaux)

[Commandes et rapport de l'appareil](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml)

---

<sub>[↑ Retour aux paramètres du joueur](README.md#paramètres-du-joueur) · [Tous les guides](README.md) · [Obtenir de l’aide](../SUPPORT.md#diagnostic-par-symptôme)</sub>
