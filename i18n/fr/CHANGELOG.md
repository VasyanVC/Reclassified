# Historique des tests

[<kbd><img src="../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../CHANGELOG.md) [<kbd><img src="../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../ru/CHANGELOG.md) [<kbd><img src="../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../de/CHANGELOG.md) **[<kbd><img src="../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](CHANGELOG.md)** [<kbd><img src="../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../es/CHANGELOG.md) [<kbd><img src="../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../it/CHANGELOG.md) [<kbd><img src="../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../pl/CHANGELOG.md) [<kbd><img src="../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../ja/CHANGELOG.md)

<sub>[<picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](README.md#premiers-pas) › [Tous les guides](docs/README.md) › [📊 Tests](docs/README.md#tests)</sub>

[Compatibilité actuelle](README.md#compatibilité) · [Avant de changer de version](docs/Installation.md#mises-à-jour) · [Ce que signifie chaque vérification](docs/Editions.md#interpréter-les-résultats)

[Régressions ouvertes](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [Ajouter un suivi à une question](docs/Reports.md#copier-un-commentaire-de-suivi) · [Comment vérifier les changements récents](docs/Feedback.md#vérifier-les-dernières-améliorations) · [Ce qui doit encore être testé](docs/Feedback.md#limites-connues-et-lacunes-des-tests)

## Résultats des tests

29 décembre 2026 · Lanceur <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows · Version interne 0.0.1

| Domaine | Vérifié localement | Contrôles restants |
| --- | --- | --- |
| [Démarrage du jeu](docs/Editions.md#tests-de-lancement) | Les 30 lancements sur quatre éditions ont atteint le cadre 489 et sont retournés au lanceur. Chaque exécution a utilisé les fichiers de données correspondants pour 1.00 ou 1.02. | Missions jouables et lectures complètes pour chaque version |
| [Sélection des archives](docs/Installation.md#3-importer-le-jeu) | Les 40 mêmes exemples de métadonnées ont donné des résultats cohérents dans les dossiers ZIP, <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z et <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Les sélections d'archives 44 <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows comprenaient des chemins cyrilliques et japonais. | Autres méthodes de compression et outils d'archivage |
| [Mises à jour du jeu](docs/Installation.md#3-importer-le-jeu) | Installé le jeu de base japonais à partir de ZIP, <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z et un seul volume <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5. Appliquée la mise à jour correspondante 1.02 dans le même format. Vérification de l'installation après chaque redémarrage. | Installation à partir d'autres éditions et fichiers PKG standalone |
| [Premier lancement après une mise à jour](docs/Editions.md#tests-de-lancement) | Dans un autre test ZIP, le lanceur installé a préparé des shaders, a lancé 1.02 à partir des fichiers mis à jour et a enregistré une session à retour. | Une mission complète après mise à niveau |
| [Profils](docs/Profiles.md#reprendre-la-configuration-du-profil) | Un commutateur de profile a bloqué la réinitialisation, la suppression et les modifications d'édition. La configuration interrompue a repris après un redémarrage. | Test de migration plus large avec des profils plus anciens |
| [Préréglages de couleurs](docs/PLAYER.md#préréglages-de-couleurs) | Checked Undo, Annuler, Réinitialiser et réutiliser la fente après le redémarrage. Simulation de réponses manquées et de modifications contradictoires. | Plus de profils importés des anciennes versions |
| [Interface](docs/PLAYER.md) | Douze écrans en huit langues et cinq tailles de fenêtre. Tous les 120 QR contrôles dans l'information correspondaient à leurs destinations. | Affichages supplémentaires, contrôleurs physiques et revue de la langue |
| [Recherche de guide](docs/PLAYER.md#rechercher-dans-le-guide-du-lanceur) | Recherche de l'ensemble des 113 rubriques en huit langues à deux tailles de fenêtre. Vérification de l'en-tête visible, des raccourcis clavier et des sujets ouverts après suppression de la recherche. | Plus de méthodes d'entrée et de lecteurs d'écran |
| [Liste des soutiens](docs/Projects.md#liste-des-soutiens) | Vérification de la liste publique et vérification de la recherche, défilement et reconnectation avec des entrées simulées. | Futurs changements en direct à la liste des supporters |
| [Vérification de la version](docs/Installation.md#mises-à-jour) | Après une réponse simulée perdue, la prochaine demande complétée et le lanceur ont signalé l'état de la version locale. Nous avons simulé des réponses à distance. Cette version n'a pas de source de mise à jour. | Vérification de mise à jour de bout en bout par rapport à une véritable version |
| [Ressources](docs/Performance.md#ressources-utilisées-par-le-lanceur) | Comparé CPU et mémoire privée sur le même PC et répété le test de minimis et de restauration. | Un 8 GB PC et sessions plus longues |

Les 30 vérifications de démarrage ont utilisé des fichiers locaux préparés et des profils de test séparés. Les contrôles d'importation ont utilisé une copie séparée de l'édition japonaise et des composants du système précédemment vérifiés. ZIP et <picture><img src="../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 ont stocké les fichiers sans compression. Les archives <picture><img src="../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z utilisaient la compression. Le dépôt ne contient que la documentation et les ressources du projet.

- **Contrôles du micrologiciel** · Le lanceur revérifie un fichier sélectionné avant l'installation. La [vérification du logiciel du système](docs/Installation.md#4-configurer-le-logiciel-système) nécessite un <picture><img src="../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony PUP officiel non modifié. La cible est 3.74 ou plus tard. Cette version n'accepte que 3.74.
- Performances <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon · Les résultats des retests branchés étaient mitigés. Un test de mission 7 séparé a permis d'obtenir une moyenne de 15.53 FPS sur les deux dernières manches. Ni soutenu 60 FPS. · [Nouveaux tests sur secteur](docs/Performance.md#nouveaux-tests-sur-secteur) · [épreuve distincte de la mission 7](docs/Performance.md#reproductibilité-des-tests-de-la-mission-7)

Version de développement privé · <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 · Aperçu du test du 15 décembre 2026

| Domaine | Observé dans la version d ' essai | Ce qui reste ouvert |
| --- | --- | --- |
| Campagne | L'opération 1 a fonctionné sur PCSB00232 avec la mise à jour 1.02. Un autre test <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon a échantillonné dix entrées de mission. · [Essai Radeon](docs/Performance.md#campagne-de-tests-sur-radeon) | Achèvement de la campagne complète |
| Éditions | Vérification des fichiers de paquets utilisés par les huit combinaisons d'édition et de version | Pleins jeux dans toutes les régions |
| Entrée | Clavier et souris dans une mission, détection <picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense | Vibrations physiques, entrée de mouvement et un contrôleur complet playthrough |
| Paramètres | Volume, champ de vision et mode d'affichage persistaient entre le jeu et le lanceur après le redémarrage | Couverture sur plus d'écrans et de PC |
| Superposition | Confirmé qu'un changement de liaison dans le jeu est apparu dans le lanceur | Autres contrôleurs physiques et schémas personnalisés |
| Performances | Interrupté entre cinq vues de moniteur et désactivé | Performances sur différents PC |
| Trophées locaux | Gagne un trophée de bronze et le confirme après le redémarrage | Chaque condition de trophée |
| Audio | Contrôle indépendant des voix, des effets et de la musique de menu | La qualité de l'écoute tout au long du jeu |

[Comparer les mesures](docs/Comparison.md) · [Comment lire les vérifications de colis](docs/Editions.md#lire-le-tableau)

## 2026-12-29

- La [configuration du jeu](docs/Installation.md) distingue désormais un jeu manquant, le logiciel système manquant, la préparation du shader et un jeu prêt à démarrer. Une installation firmware incomplète n'est plus aussi prête.
- La sélection des fichiers vérifie maintenant chaque jeu de base et met à jour dans une archive avant d'accepter la sélection. Retour et suivant séjour disponible après une étape interrompue dans l'assistant de configuration. · [Sélection du fichier](docs/Installation.md#3-importer-le-jeu)
- La [récupération de profils et d'archives](docs/Profiles.md) maintient la configuration inachevée distincte des profils complétés. Rafraîchir le joueur actif invalide une confirmation précédente pour un autre joueur. Les exportations existantes sont protégées contre le remplacement accidentel.
- L'[écran d'accueil](docs/Projects.md#liste-des-soutiens) permet de garder la carte de support et la notice multijoueur visibles lorsque le menu du compte s'ouvre. Un rafraîchissement échoué a son propre message, séparé d'une liste vide.
- La [musique du menu](docs/PLAYER.md#musique-du-menu) met à jour l'indicateur de progression moins souvent alors qu'elle est muette. Si le chargement échoue après une période de silence, le réessayer conserve maintenant votre place dans la piste. Lorsque vous cherchez par le toucher, seul le premier doigt contrôle l'aperçu. L'annulation d'une traînée maintient votre position originale.
- Les [paramètres](docs/PLAYER.md#enregistrer-annuler-et-réinitialiser) attendent une sauvegarde ou une annulation en attente avant d'apporter d'autres modifications. Changer de langue au fur et à mesure que vous retournez dans le menu permet maintenant d'enregistrer votre choix.
- L'[affichage](docs/PLAYER.md#préréglages-de-couleurs) vous permet maintenant de défaire un renom sans perdre un ajustement de couleur précédent. Annuler à la sortie libère les fentes utilisées uniquement par les préréglages non sauvés.
- Les [noms personnalisés](docs/Profiles.md#reprendre-la-configuration-du-profil) restent tels que vous les avez saisis lorsque vous changez de langue, même si un surnom ou un nom prédéfini correspond à une commande de menu.
- Les [mises en page HUD](docs/PLAYER.md#éditeur-hud) vérifient maintenant le préréglage enregistré si le lanceur perd la confirmation de sauvegarde. Le test de vibration bloque également les clics en double pendant qu'il attend une réponse.
- L'[information](docs/Projects.md#développeur) comprend le profil du développeur, [les outils AI et leurs rôles](docs/AI.md#outils-et-responsabilités), les options de support et les limitations de fonctionnalités actuelles dans les huit langues de lancement. Les [résultats de la recherche](docs/PLAYER.md#rechercher-dans-le-guide-du-lanceur) maintiennent maintenant la rubrique sélectionnée visible lorsqu'une longue licence est chargée. Les notes de version conservent leur libellé original.
- Cette version ne prend en charge que la lecture locale. Voir le [plan multijoueur actuel](docs/ROADMAP.md#multijoueur).

## 2026-12-15

### Comparaisons reproductibles

- Test de l'écran de titre avec deux fenêtres par état et un contrôle séparé de la main du lanceur. Voir le [guide de comparaison](docs/Comparison.md) pour répéter les vérifications. · [Essai de l'écran de titre](docs/Performance.md#impact-de-la-superposition-sur-les-performances) · [vérification du passage de relais par le lanceur](docs/Performance.md#mesures-du-lanceur)

### Mesures du lanceur et de la superposition

- Le lanceur charge quatre images d'aide sur demande. Les vérifications de bureau et compactes comprenaient le texte de licence, la navigation et le démarrage.
- [Avant et après les mesures](docs/Performance.md#impact-de-la-superposition-sur-les-performances) couvrent CPU et la mémoire résidente sur l'écran de titre. La scène de référence plus haut cette page a utilisé une version différente.

### Commandes de la superposition et des profils

- Le lanceur reflétait un changement à la liaison de superposition faite dans le jeu.
- Le clavier et les invites de contrôleur reflètent le raccourci enregistré. Le volume maître par défaut est maintenant 100% pour les nouveaux réglages. Les choix de volume explicite existants sont préservés.
- Le test de lanceur compact a couvert la capture et la restauration des raccourcis, l'affichage des trophées et la navigation. Tests d'entrée logiciel vérifié 26 fentes bouton contrôleur et des déclencheurs. Ils ne mesurent pas les vibrations physiques ni la détection des mouvements.
- Les six versions d'exécution correspondaient à leurs homologues emballés. Ces vérifications n'étendent pas la couverture de la mission à d'autres éditions.

## 2026-12-14

- Intégrité du paquet — six exécutables <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows correspondaient à leurs sorties de version correspondantes. Quatre exécutables dédiés couvrent 1.00. Deux exécutables couvrent 1.02 pour les quatre éditions, l'une pour le <picture><img src="../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US et l'autre partagée par les trois autres.
- **Opération 1** — essai PCSB00232 1.02 avec un profil isolé. Clavier et souris vérifiés, le raccourci de superposition et les changements d'affichage.
- La persistance du profil — champ de vision, volume et mode d'affichage vérifié à travers le lanceur et le jeu après un redémarrage.
- **Sound** — capté la sortie audio <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows tout en mutant le dialogue, les effets et la musique de menu séparément. La qualité de l'écoute subjective n'est toujours pas évaluée.
- Surveillance — cochée FPS, détaillée, frame pacing, système, compact et off. Vérifié que l'indice de raccourci s'est dégagé pendant que le moniteur est resté visible.
- **Trophées** — a confirmé qu'un trophée de bronze gagné lors d'un jeu hors ligne est resté après le redémarrage.
- **Pratique** — 14 séances scénarisées ont produit des preuves pour sept des huit effets testés. L'effet de protection de l'allié n'a pas été confirmé.

Ce journal enregistre les modifications apportées aux versions internes. Aucune version publique n'est encore disponible.
