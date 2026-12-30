# 🧭 Guides de Reclassified

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md) › Guides</sub>

[<img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский](../../ru/docs/README.md) · [<img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English](../../../docs/README.md) · [<img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch](../../de/docs/README.md) · **[<img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français&nbsp;✓](README.md)** · [<img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español](../../es/docs/README.md) · [<img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano](../../it/docs/README.md) · [<img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski](../../pl/docs/README.md) · [<img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語](../../ja/docs/README.md)

> [!NOTE]
> **Aucune version publique n’est disponible.** L’archive ZIP contient la documentation et les ressources du projet. Ces instructions concernent la version interne pour <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. [Téléchargements et fichiers ZIP](../SUPPORT.md#faq)

| Par où commencer ? | Prochaine étape |
| --- | --- |
| 🗺️ Je veux savoir quand je pourrai jouer | [État des plateformes](Installation.md#plateformes) · [Ordre des portages](ROADMAP.md#ordre-des-portages) · [Historique des tests](../CHANGELOG.md) |
| 🎮 J’ai accès à la version <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows | [Vérifier la configuration requise](Installation.md#configuration) · [Identifier votre édition](Editions.md#trouver-une-langue-de-jeu) · [Ouvrir votre liste de contrôle](Setup.md#choisir-votre-exemplaire-du-jeu) |
| 🐞 J’ai rencontré un problème | [Trouver le symptôme](../SUPPORT.md#diagnostic-par-symptôme) · [Consultez les signalements existants](Reports.md#trouver-un-signalement-existant) · [Choisir un formulaire](../SUPPORT.md#choisir-un-formulaire-de-signalement) |

[📖 Aide du lanceur](Information.md) · [🎮 Installation](#premier-lancement) · [🎛️ Jouer](#paramètres-du-joueur) · [🛟 Aide](#dépannage) · [📊 Tests](#tests) · [🧩 Projet](#documentation-de-référence)

## Premier lancement

| Je dispose de… | Premiers pas | À vérifier ensuite |
| --- | --- | --- |
| **Un exemplaire du jeu sur <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita** | [Configuration](Installation.md#configuration) · [Trouver l’identifiant du titre](Installation.md#1-identifier-votre-exemplaire-du-jeu) | [Langues du jeu](Editions.md#trouver-une-langue-de-jeu) |
| **Un dossier, un fichier PKG ou une archive** | [Choisir une méthode d'importation](Setup.md#méthodes-dimportation) | [Liste de contrôle par édition et version](Setup.md#choisir-votre-exemplaire-du-jeu) |
| **Un fichier de mise à jour** | [Correctif du jeu ou logiciel système ?](Installation.md#mises-à-jour) | [Vérifier le fichier PUP officiel](Installation.md#4-configurer-le-logiciel-système) |
| **Un profil existant** | [Transférer un profil vers un autre PC](Profiles.md#transférer-un-profil-vers-un-autre-pc) | [Comparer les fichiers ZIP](Profiles.md#vérifier-larchive-zip-avant-limportation) · [Vérifier la progression](Profiles.md#vérifier-le-transfert) |

<sub>Vous comptez travailler hors ligne ? [Préparez une liste de contrôle personnalisée](Setup.md#créer-une-liste-de-contrôle-unique) tant que vous êtes connecté. Le workflow utilise vos choix et n’a jamais besoin des fichiers du jeu.</sub>

## Paramètres du joueur

**Trouver une commande** · [Recherchez dans l’index des paramètres](Settings.csv) ou ouvrez le [guide du joueur](PLAYER.md). [Effectuez une recherche dans le lanceur](PLAYER.md#rechercher-dans-le-guide-du-lanceur) pour consulter l’aide dans la langue choisie.

| Domaine | Régler | Si quelque chose ne va pas |
| --- | --- | --- |
| 🎮 Périphériques d’entrée | [Commandes](PLAYER.md#commandes) · [Raccourci de la superposition](PLAYER.md#superposition-en-jeu) | [Commandes en double ou symboles incorrects](../SUPPORT.md#entrées-en-double-et-changements-dindications-de-touches) |
| 🖥️ Image | [Graphismes](PLAYER.md#graphismes-et-performances) · [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR](PLAYER.md#amd-fsr) · [Éditeur HUD](PLAYER.md#éditeur-hud) | [Image floue ou bords tronqués](../SUPPORT.md#vérifier-laffichage) |
| 🔊 Son | [Volume](PLAYER.md#son-et-synchronisation) · [Musique du menu](PLAYER.md#musique-du-menu) · [Correction du décalage](PLAYER.md#correction-du-décalage-audio) | [Dialogues, vidéos et coupures de son](../SUPPORT.md#son-et-vidéos) |
| 🏆 Progression | [Trophées locaux](Profiles.md#trophées-locaux) · [Statistiques](PLAYER.md#comprendre-les-statistiques-manquantes) | [Progression manquante](Profiles.md#progression-manquante) |

## Dépannage

> [!IMPORTANT]
> **Une sauvegarde a disparu ?** Gardez votre dernière sauvegarde fonctionnelle intacte. [Vérifiez le joueur et l’édition](Profiles.md#progression-manquante) avant toute importation, réinitialisation ou nouvelle partie.

- **Le bouton « Jouer » est verrouillé** → [Vérifiez les deux étapes de préparation](../SUPPORT.md#pourquoi-le-bouton--jouer--est-il-verrouillé-).
- **Fenêtre du lanceur vide ou écran noir ?** → [Choisissez la dernière fenêtre que vous avez vue](../SUPPORT.md#problèmes-au-démarrage-et-écrans-noirs).
- **Un problème est survenu** → [Choisissez un symptôme](../SUPPORT.md#diagnostic-par-symptôme) · [Limites connues](Feedback.md#limites-connues-et-points-restant-à-tester) · [Trouver un signalement existant](Reports.md#trouver-un-signalement-existant).
- [Prêt à le signaler ? → Choisissez un formulaire de signalement](../SUPPORT.md#choisir-un-formulaire-de-signalement) · [Donner un retour sur un correctif](Reports.md#vérifier-un-correctif-annoncé).
- **Vous avez une question ou une idée ?** → [Choisissez une discussion](Community.md#choisir-un-canal) · [Proposer une modification](Feedback.md#suggérer-une-amélioration).

## Tests

*Les vérifications des paquets, les [tests de lancement](Editions.md#tests-de-lancement), les brefs essais en mission et les parties complètes répondent à des questions différentes.*

| Question | Éléments de vérification | Essayer vous-même |
| --- | --- | --- |
| **Quelles éditions ont été vérifiées ?** | [Relevés de compatibilité](Compatibility.csv) · [Comment les lire](Editions.md#interpréter-les-résultats) | [Partager un résultat de test](Community.md#partager-un-résultat-de-compatibilité) |
| **Quelles performances ont été mesurées ?** | [Résultats des essais par scénario](Performance.md#choisir-un-test) · [Données par image](Campaign.csv) · [Graphique des temps par image](Campaign.svg) | [Comparer deux essais sur <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](Comparison.md#calculer-sur-github) |
| **Qu’est-ce qui a changé ?** | [Historique des tests](../CHANGELOG.md) · [Changements à vérifier](Feedback.md#vérifier-les-dernières-améliorations) | [Vérifier la présence d’une régression](Comparison.md#en-cas-de-régression-dans-une-nouvelle-version) |

## Documentation de référence

- **Développement** · [Feuille de route](ROADMAP.md) · [Contribuer](../CONTRIBUTING.md) · [Politique de sécurité](../SECURITY.md)
- **Technologie** · [Schéma de lancement](TECHNOLOGY.md#schéma-de-lancement) · [Environnement d’exécution et graphismes](TECHNOLOGY.md#pendant-le-jeu) · [Glossaire](TECHNOLOGY.md#glossaire)
- **Personnes et outils** · [Développeur](Projects.md#développeur) · [Crédits](Projects.md#crédits) · [Mur des soutiens](Projects.md#mur-des-soutiens) · [Projets connexes](Projects.md#comment-dautres-projets-abordent-le-problème) · [Utilisation de l’IA](AI.md)
- **Diffusion** · [Droits et licences](Rights.md) · [Mentions légales des composants](Notices.md) · [Données locales et accès au réseau](TECHNOLOGY.md#données-locales-et-accès-au-réseau)
- **Confidentialité et mises à jour** · [Comptes et données locales](../SUPPORT.md#comptes-vie-privée-et-données-locales) · [Requêtes externes](../SUPPORT.md#mises-à-jour-téléchargements-et-sites-externes) · [Vérifier un fichier](../SUPPORT.md#certificats-signatures-numériques-et-vérification-des-fichiers)

<sub>[↑ Retour au premier lancement](#premier-lancement) · [Signaler une erreur dans la documentation](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml) · [Présentation du dépôt](../README.md#premiers-pas)</sub>

[<img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский](../../ru/docs/README.md) · [<img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English](../../../docs/README.md) · [<img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch](../../de/docs/README.md) · **[<img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français&nbsp;✓](README.md)** · [<img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español](../../es/docs/README.md) · [<img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano](../../it/docs/README.md) · [<img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski](../../pl/docs/README.md) · [<img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語](../../ja/docs/README.md)
