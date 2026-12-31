# Historique des tests

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Choisir une langue</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../ru/CHANGELOG.md"><img src="../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../CHANGELOG.md"><img src="../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../de/CHANGELOG.md"><img src="../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="CHANGELOG.md"><img src="../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../es/CHANGELOG.md"><img src="../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../it/CHANGELOG.md"><img src="../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../pl/CHANGELOG.md"><img src="../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../ja/CHANGELOG.md"><img src="../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="README.md#premiers-pas"><picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="docs/README.md">🧭&nbsp;Tous les guides</a> › <a href="docs/README.md#tests">📊 Tests</a></sub></p>

**La version 0.0.2 est en développement. La dernière version disponible pour Windows x64 est la 0.0.1.**<br>
🛠️ [Code source et compilation](../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

## 0.0.2 · RecompLauncher · Fichiers et étapes de compilation

- 📂 Dans la version 0.0.2, choisissez Dossier dans la configuration du jeu et sélectionnez le dossier parent d’une seule édition. Le lanceur lit les fichiers `sce_sys/param.sfo` des sous-dossiers pour identifier le jeu, la mise à jour, la région et les versions. Pour la version 1.00, le jeu de base suffit.
- 📦 Les archives ZIP, 7z et RAR peuvent être imbriquées sur deux niveaux. Chaque import est limité à 16 archives, 50 000 entrées et 8 Gio de données décompressées au total.
- 🌐 Le mode multijoueur est indisponible pour le moment. Son lancement est prévu pour 2027.

Les tests locaux avec les paramètres du SDK ont couvert les quatre régions, les entrées incorrectes, la séparation des profils et le lancement de PCSB00232 avec la mise à jour 1.02. L’installation depuis le catalogue reste à tester.

Dans [RecompLauncher](https://recomplauncher.com/sdk), ouvrez **Easy Setup** pour Reclassified 0.0.2 et sélectionnez le dossier du jeu de base. Vous pouvez aussi fournir un dossier séparé pour la mise à jour 1.02 de la même région et le logiciel système officiel 3.74 de la PS Vita, sous forme de fichier PUP d’origine ou de dossier système vérifié.

Attendez la confirmation de l’importation. RecompLauncher importe les fichiers sélectionnés une seule fois pendant la préparation. Cliquez sur **Play** pour ouvrir Reclassified. Si vous avez omis le logiciel système, ajoutez-le dans Reclassified. Préparez les shaders, puis lancez le jeu.

Vous pouvez ouvrir Reclassified.exe directement sans installer RecompLauncher. En cas de lancement direct ou si vous avez choisi **Skip Easy Setup**, importez les fichiers manuellement dans la configuration du jeu. Reclassified ne vous demande pas de sélectionner le dossier d’installation de RecompLauncher.

Une fois l’importation confirmée, le jeu est enregistré dans la bibliothèque. Vous pouvez jouer sans la copie d’origine. Vous pouvez supprimer les fichiers sources ou l’image du jeu situés hors de l’installation. Gardez une sauvegarde pour la réinstallation.

Conservez toute l’installation de Reclassified, y compris les données. Elles se trouvent dans `Data` en cas de lancement direct et dans `recompdata` pour les lancements via [RecompLauncher](https://recomplauncher.com/sdk). Les profils ne sont pas transférés automatiquement entre ces dossiers.

L’ajout au catalogue de [RecompLauncher](https://recomplauncher.com/sdk) reste à confirmer.

📄 [recomplauncher.json](../../src/recomplauncher.json) · [src/NOTICE.txt](../../src/NOTICE.txt)

## 2026-12-31

**Nouveautés · 0.0.1** · [Versions](https://github.com/VasyanVC/Reclassified/releases)

La première version de <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> pour <a href="https://www.microsoft.com/windows/"><picture><img src="../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64, la 0.0.1, est sortie le 31 décembre 2026. Créez un profil avec des préréglages pour l’affichage, les graphismes, le son, les commandes et le HUD. Vérifiez-les un à un ou passez directement à la préparation du jeu. Préparez les fichiers et les shaders, puis jouez hors ligne. Le lanceur propose huit langues et conserve les profils et les sauvegardes dans le dossier Data par défaut.

**Version 0.0.1** · [Nouveautés sur PC](../../docs/guide/fr.md#différences-entre-la-version-pc-et-le-jeu-original-sur-ps-vita) · [Quel ZIP choisir ?](../../docs/guide/fr.md#versions-publiées-code-source-et-lanceurs-tiers) · [Vérifier le SHA-256](../../docs/guide/fr.md#certificats-signatures-numériques-et-vérification-des-fichiers)

🛠️ **Démarrage rapide**

- Le lanceur détecte la région et la version de votre exemplaire du jeu et sélectionne automatiquement l’exécutable <a href="https://www.microsoft.com/windows/"><picture><img src="../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> correspondant, déjà compilé. Votre PC n’a pas à compiler le code du jeu.
- Pour la <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../docs/marks/playstationvita.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;PS Vita</a>, choisissez le téléchargement depuis le site de <a href="https://www.playstation.com/en-us/support/hardware/psvita/system-software/"><picture><img src="../../docs/marks/sony.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Sony</a> pour installer automatiquement la version 3.74, sélectionnez un fichier PUP d’origine ou indiquez un dossier système 3.74 déjà préparé. Le lanceur vérifie la taille et l’empreinte SHA-256 du PUP ou les trois fichiers requis dans le dossier. Les autres versions ne sont pas encore prises en charge.
- Pour importer le jeu et sa mise à jour ensemble, sélectionnez le dossier contenant <code>app0</code> et <code>patch0</code>. Les deux doivent avoir le même identifiant de jeu (Title ID). Pour la version 1.00, <code>app0</code> suffit. L’entraînement nécessite la mise à jour 1.02.
- Attendez la fin de l’importation. Si le lanceur vous le demande, préparez les shaders pour votre carte graphique, puis sélectionnez « Jouer ».

<sub>Résultats d’une version précédente. Les essais de démarrage de cette version sont consignés séparément.</sub>

Sur le PC de test sous Windows, nous avons vérifié l’extraction, l’intégrité des fichiers, la création du profil, les deux parcours de configuration et le lancement hors ligne. Il reste à tester un PC doté de 8 Go de RAM avec une installation propre.

<details>
<summary><picture><img src="../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Rubriques associées du lanceur</strong></summary>

Ouvrez les informations du lanceur et choisissez une rubrique ou consultez le même contenu ici en suivant les liens ci-dessous.

- 🖥️ **<a href="../../docs/guide/fr.md#02-compatibilité-et-performances">02 Compatibilité et performances</a>** — <a href="../../docs/guide/fr.md#performances-et-temps-de-rendu-par-image">Performances et temps de rendu par image</a>
- 📦 **<a href="../../docs/guide/fr.md#03-configuration-et-lancement">03 Configuration et lancement</a>** — <a href="../../docs/guide/fr.md#shaders-cache-et-préparation-au-lancement">Shaders, cache et préparation au lancement</a>
- 🎮 **<a href="../../docs/guide/fr.md#04-paramètres-de-jeu-sur-pc">04 Paramètres de jeu sur PC</a>** — <a href="../../docs/guide/fr.md#suivre-et-interpréter-les-indicateurs-de-performance">Suivre et interpréter les indicateurs de performance</a>
- 👤 **<a href="../../docs/guide/fr.md#06-profil-et-progression">06 Profil et progression</a>** — <a href="../../docs/guide/fr.md#temps-de-jeu-et-statistiques">Temps de jeu et statistiques</a>

</details>

[Compatibilité actuelle](README.md#compatibilité) · [Avant de changer de version](docs/Installation.md#mises-à-jour) · [Ce que signifie chaque vérification](docs/Editions.md#interpréter-les-résultats)

[Régressions en cours](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [Compléter un signalement](docs/Reports.md#copier-un-commentaire-de-suivi) · [Comment vérifier les changements récents](docs/Feedback.md#vérifier-les-dernières-améliorations) · [Ce qui doit encore être testé](docs/Feedback.md#limites-connues-et-points-restant-à-tester)

## Résultats des tests

> **Vérifié par le développeur** · Le développeur a terminé toutes les missions et les a rejouées sans rencontrer de problème bloquant. Les vibrations fonctionnent sur les manettes testées par le développeur. Le jeu a fonctionné sur les différentes configurations PC testées par le développeur. Les essais du développeur et les mesures de performances ont été réalisés séparément.

[Vibrations](docs/ROADMAP.md#5-tester-les-vibrations-sur-une-manette-physique) · [Nouvelles parties complètes par édition](docs/ROADMAP.md#6-terminer-le-jeu-pour-chaque-région)

**Résultats à la date du test** · 29 décembre 2026 · Lanceur <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows · Version interne 0.0.1

| Domaine | Vérifié localement | Vérifications à effectuer |
| --- | --- | --- |
| [Démarrage du jeu](docs/Editions.md#tests-de-lancement) | Les 30 lancements répartis sur quatre éditions ont atteint l’image 489, puis le jeu est revenu au lanceur. Chaque essai utilisait les fichiers correspondant à la version 1.00 ou 1.02. | Missions jouables et parties complètes pour chaque version |
| [Sélection des archives](docs/Installation.md#3-importer-le-jeu) | Les 40 mêmes exemples de métadonnées ont donné des résultats concordants dans des dossiers et des archives ZIP, <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z et <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Les 44 sélections d’archives sous <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows comprenaient des chemins en caractères cyrilliques et japonais. | Autres méthodes de compression et outils d’archivage |
| [Mises à jour du jeu](docs/Installation.md#3-importer-le-jeu) | Nous avons installé le jeu de base japonais à partir d’archives ZIP, <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z et <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 en un seul volume, puis appliqué la mise à jour 1.02 correspondante dans le même format. Nous avons vérifié l’installation après chaque redémarrage. | Installation des autres éditions et import de fichiers PKG seuls |
| [Premier lancement après une mise à jour](docs/Editions.md#tests-de-lancement) | Lors d’un essai distinct avec une archive ZIP, le lanceur installé a préparé les shaders, lancé la version 1.02 à partir des fichiers mis à jour et enregistré une session au retour. | Une mission complète après la mise à jour |
| [Profils](docs/Profiles.md#reprendre-la-configuration-du-profil) | Le changement de profil a empêché l’exécution de demandes de réinitialisation, de suppression et de changement d’édition concernant l’ancien profil. La configuration interrompue a repris après un redémarrage. | Tests de migration plus poussés avec des profils anciens |
| [Préréglages de couleurs](docs/PLAYER.md#préréglages-de-couleurs) | Nous avons vérifié l’annulation de la dernière modification, l’abandon des changements, la réinitialisation et la réutilisation des emplacements après redémarrage. Nous avons simulé des réponses perdues et des modifications incompatibles. | Import d’autres profils provenant de versions antérieures |
| [Interface](docs/PLAYER.md) | Douze écrans testés dans huit langues et cinq tailles de fenêtre. Les 120 contrôles des codes QR dans « Informations » ont confirmé les destinations prévues. | Autres écrans, manettes physiques et relecture des traductions |
| [Recherche dans le guide](docs/PLAYER.md#rechercher-dans-le-guide-du-lanceur) | Nous avons recherché les 113 titres dans huit langues et deux tailles de fenêtre. Après avoir effacé la recherche, nous avons vérifié le titre visible, les raccourcis clavier et les rubriques restées ouvertes. | Autres méthodes de saisie et lecteurs d’écran |
| [Mur des soutiens](docs/Projects.md#mur-des-soutiens) | Nous avons vérifié la liste publique et testé la recherche, le défilement et les reconnexions avec des entrées simulées. | Prochaines modifications de la liste des soutiens en ligne |
| [Vérification de la version](docs/Installation.md#mises-à-jour) | Après simulation de la perte d’une réponse, la requête suivante a abouti et le lanceur a indiqué l’état de la version locale. Les réponses du serveur étaient simulées. Aucune source de mise à jour n’est configurée dans cette version. | Vérification complète du processus de mise à jour avec une version réellement publiée |
| [Ressources](docs/Performance.md#ressources-utilisées-par-le-lanceur) | Nous avons comparé la charge du processeur et la mémoire privée sur le même PC, puis répété le test de réduction et de restauration de la fenêtre. | PC avec 8 Go de RAM et sessions plus longues |

Les 30 tests de démarrage ont utilisé des fichiers locaux déjà préparés et des profils de test distincts. Les essais d’importation ont porté sur une copie séparée de l’édition japonaise et des composants système déjà vérifiés. Les archives ZIP et <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 contenaient des fichiers non compressés, les archives <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z des fichiers compressés.

- **Vérification du micrologiciel** · Le lanceur vérifie à nouveau le fichier sélectionné avant l’installation. La [vérification du logiciel système](docs/Installation.md#4-configurer-le-logiciel-système) exige un fichier PUP officiel de <picture><img src="../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony non modifié. Le projet vise la version 3.74 ou ultérieure. Cette version du lanceur n’accepte que la 3.74.
- Performances <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon · Les [nouveaux tests sur secteur](docs/Performance.md#nouveaux-tests-sur-secteur) ont donné des résultats mitigés. Lors d’un [essai distinct de la mission 7](docs/Performance.md#reproductibilité-des-tests-de-la-mission-7), les deux derniers passages ont atteint une moyenne de 15,53 FPS. Aucun n’a maintenu 60 FPS.

**Résultats à la date du test** · Version de développement privée · <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 · Bilan des tests du 15 décembre 2026

| Domaine | Observations sur la version de test | Points restant à vérifier |
| --- | --- | --- |
| Campagne | L’opération 1 a fonctionné sur PCSB00232 avec la mise à jour 1.02. Un [test distinct sur <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon](docs/Performance.md#campagne-de-tests-sur-radeon) a mesuré les performances au début de dix missions. | Campagne jouée jusqu’au bout |
| Éditions | Les fichiers des paquets ont été vérifiés pour les huit combinaisons d’édition et de version | Parties complètes pour chaque région |
| Périphériques d’entrée | Clavier et souris en mission, détection de la <picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense | Vibrations ressenties, détection des mouvements et partie complète à la manette |
| Paramètres | Après redémarrage, le jeu et le lanceur ont conservé le volume, le champ de vision et le mode d’affichage | Tests sur d’autres écrans et PC |
| Superposition | Une affectation modifiée dans le jeu a bien été reprise dans le lanceur | Autres manettes physiques et configurations personnalisées |
| Performances | Passage entre les cinq vues du suivi des performances et l’option « Désactivé » | Performances sur différents PC |
| Trophées locaux | Un trophée de bronze obtenu en jeu était toujours présent après redémarrage | Toutes les conditions d’obtention des trophées |
| Audio | Coupure du son testée séparément pour les voix, les effets et la musique du menu | Qualité d’écoute tout au long du jeu |

[Comparer les mesures](docs/Comparison.md) · [Interpréter les vérifications des paquets](docs/Editions.md#lire-le-tableau)

## 2026-12-29

- « [Préparer le jeu](docs/Installation.md) » distingue désormais quatre situations. Le jeu est absent, le logiciel système manque, les shaders sont en préparation ou le jeu est prêt à démarrer. Une installation incomplète du micrologiciel n’est plus considérée comme prête.
- La [sélection des fichiers](docs/Installation.md#3-importer-le-jeu) vérifie chaque jeu de base et chaque mise à jour de l’archive avant de valider le choix. Les boutons « Retour » et « Suivant » restent accessibles si une étape de l’assistant de configuration a été interrompue.
- La [récupération des profils et des archives](docs/Profiles.md) distingue les configurations inachevées des profils terminés. L’actualisation du joueur actif invalide toute confirmation antérieure concernant un autre joueur. Les exports existants sont protégés contre l’écrasement accidentel.
- Sur l’[écran d’accueil](docs/Projects.md#mur-des-soutiens), le mur des soutiens et l’avis sur le multijoueur restent visibles à l’ouverture du menu du compte. Un message spécifique permet de distinguer un échec d’actualisation d’une liste vide.
- Quand la [musique du menu](docs/PLAYER.md#musique-du-menu) est en sourdine, l’indicateur de progression s’actualise moins souvent. Si le chargement échoue après une période de silence, une nouvelle tentative conserve désormais la position dans le morceau. Sur écran tactile, seul le premier doigt commande l’aperçu. Annuler le glissement rétablit la position initiale.
- Les [paramètres](docs/PLAYER.md#enregistrer-annuler-et-réinitialiser) ne peuvent plus être modifiés tant que l’enregistrement ou l’annulation en cours n’est pas terminé. Si vous changez de langue en revenant au menu, votre choix est désormais enregistré.
- Dans « [Affichage](docs/PLAYER.md#préréglages-de-couleurs) », vous pouvez annuler un changement de nom sans perdre un réglage de couleur antérieur. Si vous annulez les modifications en quittant la section, les emplacements occupés uniquement par des préréglages non enregistrés se libèrent.
- Les [noms personnalisés](docs/Profiles.md#reprendre-la-configuration-du-profil) restent tels que vous les avez saisis quand vous changez de langue, même si un pseudo ou le nom d’un préréglage correspond à une commande du menu.
- Pour les [dispositions du HUD](docs/PLAYER.md#éditeur-hud), le lanceur vérifie désormais la présence du préréglage enregistré si la confirmation d’enregistrement se perd. Le test des vibrations bloque aussi les clics répétés en attendant une réponse.
- Dans les huit langues du lanceur, la section « [Informations](docs/Projects.md#développeur) » présente le développeur, les [outils d’IA et leurs rôles](docs/AI.md#outils-et-responsabilités), les moyens de soutenir le projet et les limites actuelles des fonctionnalités. Dans les [résultats de recherche](docs/PLAYER.md#rechercher-dans-le-guide-du-lanceur), le titre sélectionné reste visible pendant le chargement d’une licence longue. Les notes de version conservent leur formulation d’origine.
- Cette version permettait uniquement de jouer en local. Consultez les [projets actuels pour le multijoueur](docs/ROADMAP.md#multijoueur).

## 2026-12-15

### Comparaisons reproductibles

- [Test de l’écran titre](docs/Performance.md#impact-de-la-superposition-sur-les-performances) avec deux périodes de mesure par état et [vérification distincte du passage du lanceur au jeu](docs/Performance.md#mesures-du-lanceur). Pour répéter ces contrôles, consultez le [guide de comparaison](docs/Comparison.md).

### Mesures du lanceur et de la superposition

- Le lanceur charge quatre images d’aide à la demande. Les tests en mode bureau et en mode compact ont porté sur les textes des licences, la navigation et le démarrage.
- Les [mesures avant et après modification](docs/Performance.md#impact-de-la-superposition-sur-les-performances) portent sur la charge du processeur et la mémoire résidente à l’écran titre. Le test de performances en jeu présenté plus haut sur cette page utilisait une autre version.

### Commandes de la superposition et des profils

- Le lanceur a bien repris le raccourci de la superposition modifié en jeu.
- Les indications au clavier et à la manette correspondent au raccourci enregistré. Le volume général est désormais réglé par défaut à 100 % pour les nouvelles configurations. Les valeurs déjà choisies sont conservées.
- Le test du lanceur en mode compact a porté sur la saisie et la restauration des raccourcis, l’affichage des trophées et la navigation. Les tests logiciels ont vérifié 26 emplacements de boutons de la manette ainsi que les gâchettes. Ils ne mesurent ni les vibrations physiques ni la détection des mouvements.
- Résultats d’une version précédente. Les essais de démarrage de cette version sont consignés séparément. Les six environnements d’exécution compilés correspondaient aux fichiers inclus dans les paquets. Ces contrôles n’étendent pas les tests de missions aux autres éditions.

## 2026-12-14

- Le lanceur choisit automatiquement l’exécutable déjà compilé correspondant à l’identifiant du titre et à la version du jeu.
- **Opération 1** — test de PCSB00232 1.02 avec un profil isolé. Vérification du clavier, de la souris, du raccourci de la superposition et des changements d’affichage.
- **Conservation des réglages du profil** — vérification du champ de vision, du volume et du mode d’affichage dans le lanceur et dans le jeu après redémarrage.
- **Son** — enregistrement de la sortie audio de <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows en coupant séparément les dialogues, les effets et la musique du menu. La qualité d’écoute subjective reste à évaluer.
- Suivi — vérification des modes FPS, détaillé, régularité des images, système, compact et désactivé. L’indication du raccourci a disparu tandis que le suivi restait visible.
- **Trophées** — un trophée de bronze obtenu hors ligne était toujours présent après redémarrage.
- **Entraînement** — 14 sessions automatisées ont permis de constater sept des huit effets testés. La protection des alliés n’a pas été confirmée.

L’archive du dépôt contient le code source et la documentation. Téléchargez le lanceur prêt à l’emploi dans [Releases](https://github.com/VasyanVC/Reclassified/releases). · [Versions](https://github.com/VasyanVC/Reclassified/releases)
