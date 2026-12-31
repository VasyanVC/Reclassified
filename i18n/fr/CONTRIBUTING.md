# Contribuer à Reclassified

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Choisir une langue</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../ru/CONTRIBUTING.md"><img src="../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../CONTRIBUTING.md"><img src="../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../de/CONTRIBUTING.md"><img src="../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="CONTRIBUTING.md"><img src="../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../es/CONTRIBUTING.md"><img src="../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../it/CONTRIBUTING.md"><img src="../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../pl/CONTRIBUTING.md"><img src="../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../ja/CONTRIBUTING.md"><img src="../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="README.md#premiers-pas"><picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="docs/README.md">🧭&nbsp;Tous les guides</a> › <a href="docs/README.md#documentation-de-référence">🛠️ Contribuer</a></sub></p>

**La version 0.0.2 est en développement. La dernière version disponible pour Windows x64 est la 0.0.1.**<br>
🛠️ [Code source et compilation](../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

## 0.0.2 · RecompLauncher · Fichiers et étapes de compilation

Les tests locaux avec les paramètres du SDK ont couvert les quatre régions, les entrées incorrectes, la séparation des profils et le lancement de PCSB00232 avec la mise à jour 1.02. L’installation depuis le catalogue reste à tester.

Décrivez la modification, la version concernée, les étapes pour reproduire le problème et les résultats des tests. Excluez les fichiers générés, les profils, les identifiants et les données du jeu.

Le dossier src contient les sources du lanceur, du recompilateur et de l’environnement d’exécution. Une compilation complète nécessite d’autres dépendances et des fichiers locaux. Le jeu, le micrologiciel et les clés sont exclus du dépôt.

Pour compiler la préversion 0.0.2, il faut aussi le ZIP Windows d’origine de la version 0.0.1. Il fournit les ressources et les exécutables précompilés.

Dans [RecompLauncher](https://recomplauncher.com/sdk), ouvrez **Easy Setup** pour Reclassified 0.0.2 et sélectionnez le dossier du jeu de base. Vous pouvez aussi fournir un dossier séparé pour la mise à jour 1.02 de la même région et le logiciel système officiel 3.74 de la PS Vita, sous forme de fichier PUP d’origine ou de dossier système vérifié.

Attendez la confirmation de l’importation. RecompLauncher importe les fichiers sélectionnés une seule fois pendant la préparation. Cliquez sur **Play** pour ouvrir Reclassified. Si vous avez omis le logiciel système, ajoutez-le dans Reclassified. Préparez les shaders, puis lancez le jeu.

Vous pouvez ouvrir Reclassified.exe directement sans installer RecompLauncher. En cas de lancement direct ou si vous avez choisi **Skip Easy Setup**, importez les fichiers manuellement dans la configuration du jeu. Reclassified ne vous demande pas de sélectionner le dossier d’installation de RecompLauncher.

Une fois l’importation confirmée, le jeu est enregistré dans la bibliothèque. Vous pouvez jouer sans la copie d’origine. Vous pouvez supprimer les fichiers sources ou l’image du jeu situés hors de l’installation. Gardez une sauvegarde pour la réinstallation.

Conservez toute l’installation de Reclassified, y compris les données. Elles se trouvent dans `Data` en cas de lancement direct et dans `recompdata` pour les lancements via [RecompLauncher](https://recomplauncher.com/sdk). Les profils ne sont pas transférés automatiquement entre ces dossiers.

**Pour les développeurs qui testent une version locale uniquement.** Dans RecompLauncher, activez Developer tools sous Settings → Developers. Avec Add a build, sélectionnez le dossier de compilation contenant Reclassified.exe et recomplauncher.json.

L’ajout au catalogue de [RecompLauncher](https://recomplauncher.com/sdk) reste à confirmer.

Le code original de Reclassified et les outils d’automatisation de la documentation sont sous licence [GPL-3.0-only](../../LICENSE). Les composants tiers conservent leurs licences. Aucun droit n’est accordé sur le jeu, le micrologiciel, les illustrations ou les marques.

📄 [recomplauncher.json](../../src/recomplauncher.json) · [src/NOTICE.txt](../../src/NOTICE.txt)

<details>
<summary><picture><img src="../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Rubriques associées du lanceur</strong></summary>

Ouvrez les informations du lanceur et choisissez une rubrique ou consultez le même contenu ici en suivant les liens ci-dessous.

- 🚀 **<a href="../../docs/guide/fr.md#01-vue-densemble-et-premiers-pas">01 Vue d’ensemble et premiers pas</a>** — <a href="../../docs/guide/fr.md#diagnostiquer-et-signaler-un-problème">Diagnostiquer et signaler un problème</a>
- ⚖️ **<a href="../../docs/guide/fr.md#09-droits-et-conditions">09 Droits et conditions</a>** — <a href="../../docs/guide/fr.md#contribuer-au-projet-avec-ou-sans-soutien-financier">Contribuer au projet avec ou sans soutien financier</a> · <a href="../../docs/guide/fr.md#rapports-vidéos-et-extensions">Rapports, vidéos et extensions</a>

</details>

[Vue d’ensemble](README.md) · [Historique des tests](CHANGELOG.md)

## Comment participer

📝 [Commentaires sur la documentation](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml) · 🔒 [Politique de sécurité](SECURITY.md) · 🗺️ [Feuille de route du développement](docs/ROADMAP.md)

Pour signaler une explication manquante, une erreur dans le tableau de compatibilité ou un lien cassé, utilisez « Issues → New issue ». Rédigez votre message en anglais. Recherchez d’abord les signalements existants.

> [!CAUTION]
> 🔒 Pour signaler une faille de sécurité, demandez d’abord au développeur un moyen de contact privé. Ne publiez aucun détail sensible dans les tickets ou les discussions. [Sécurité des paiements](SECURITY.md#sécurité-des-paiements)

Ajoutez un lien vers la section concernée, expliquez le problème et proposez une correction. Pour les questions de compatibilité, indiquez uniquement l’identifiant du titre et la version. Ne joignez ni fichiers du jeu, ni clés, ni micrologiciel, ni profils, ni captures d’écran contenant des données personnelles, ni journaux non expurgés.

Dans une pull request portant sur la documentation, utilisez des liens relatifs, veillez à la cohérence du résumé et de la feuille de route et vérifiez le README sur téléphone et sur ordinateur. Distinguez les résultats observés de la prise en charge envisagée.

## Confirmer un bug sans écrire de code

**Version portable 0.0.1 · 31 décembre 2026** · Comparez le premier lancement dans un nouveau dossier au lancement suivant avec le même profil. Après le transfert, vérifiez que la langue, l’avatar et la progression ont été conservés.

📦 [Installation](docs/Installation.md) · 🛟 [Aide au démarrage](SUPPORT.md)

Commencez par les [bugs ouverts](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug). Si vous êtes autorisé à accéder à une version, consultez le signalement initial pour retrouver l’édition, la version et la scène exactes. Ignorez toute étape qui risquerait de faire perdre des données. Répondez dans le fil initial en indiquant l’un des résultats suivants.

| Résultat | Détails à ajouter |
| --- | --- |
| Observé | Version du lanceur, identifiant du titre, version du jeu, nombre d’essais et première différence visible |
| Non observé | Mêmes renseignements et éventuelles différences de réglages ou de matériel |
| Test impossible | Ne mentionnez un obstacle que si cela permet de préciser le signalement |

Un seul essai sans reproduire le problème ne suffit pas à confirmer sa résolution. Pour une modification de la documentation ou un futur correctif, mentionnez le numéro du ticket dans la pull request. [Guide de signalement](docs/Reports.md).

## Trier les signalements et les suggestions

Utilisez l’étiquette bug pour un comportement inattendu, enhancement pour de nouvelles fonctionnalités et documentation pour les guides. Vérifiez [tous les tickets](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue) avant de regrouper les doublons. Une proposition très commentée n’est pas automatiquement inscrite au programme. Après intégration d’un correctif, consignez la version concernée et les conditions du test dans l’[historique des tests](CHANGELOG.md).

Pour générer les notes de version, <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub regroupe les pull requests fusionnées selon leurs propres étiquettes. Ajoutez l’étiquette pertinente à la pull request ainsi qu’au ticket. Si la modification relève de plusieurs catégories, choisissez celle qui correspond à son effet principal sur les utilisateurs. Distinguez les résultats des tests privés des affirmations publiques sur la version.

## Préparer les filtres des tickets

<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub n’applique que des étiquettes existantes. Sur la branche par défaut, un responsable peut ouvrir « Actions → Prepare issue labels → Run workflow » et laisser « Preview » sélectionné. Le récapitulatif indique les étiquettes présentes et manquantes. Le mode « Preview » n’a qu’un accès en lecture.

Pour ajouter les étiquettes manquantes, lancez une nouvelle exécution manuelle en choisissant « Create missing ». Ce mode requiert le droit de modifier les tickets. Il ne renomme, ne recolore et ne supprime aucune étiquette existante et ne touche pas aux anciens tickets. En cas d’interruption, relancez « Preview » avant de réessayer. L’envoi d’un signalement par un joueur ne déclenche aucun workflow.

Si Actions est indisponible, créez manuellement les étiquettes manquantes à partir de la [liste des étiquettes](../../.github/labels.py). Même sans elles, les joueurs peuvent rechercher des [tickets par titre ou par symptôme](docs/Reports.md#trouver-un-signalement-existant).

## Vérifier une modification de la documentation

| Vérifier sur <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub | Points à vérifier |
| --- | --- |
| 📝 **Files changed** | Vérifiez la formulation et la portée des modifications. Pour une liste de contrôle générée automatiquement, examinez à la fois le [générateur](../../.github/setup_cards.py) et son résultat. |
| 👁️ **Rendu Markdown** | Ouvrez le fichier sur la branche proposée. Dépliez chaque section modifiée et vérifiez que les tableaux, les listes et les blocs de code se terminent aux endroits prévus. |
| 🔗 **Parcours du lecteur** | Partez de « [Tous les guides](docs/README.md) », suivez le lien modifié et revenez au point de départ via le lien en haut de page. Pour un formulaire de signalement, vérifiez le guide associé et les noms exacts des options. |
| 🌐 **Traductions du lanceur** | Repérez la [rubrique correspondante dans « Informations »](docs/Information.md#sections) d’après sa section et son objectif. Vérifiez que les prérequis, avertissements, numéros de version et étapes concordent dans les huit langues. Mettez à jour les huit guides en reprenant les libellés de menu affichés dans chaque langue. |

Si une correction dépend d’un affichage particulier, indiquez la page, la section et la largeur d’écran testées. Évitez de joindre des captures d’écran privées.

Ouvrez l’onglet « Checks » de la pull request et examinez « Documentation checks ». Cette tâche vérifie les chemins relatifs, les titres et les liens vers les notices des composants. Elle contrôle aussi les exigences indiquées pour le micrologiciel, les liens vers les formulaires de signalement et les 24 kits de configuration hors ligne avec leurs manifestes <picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. Les responsables peuvent également la lancer depuis Actions sur la branche par défaut. Un résultat positif ne valide ni le fonctionnement du jeu, ni les sites externes, ni les conditions de licence.

## Tenir à jour les tableaux avec fonction de recherche

Dans [Compatibility.csv](docs/Compatibility.csv), suivez l’ordre des éditions du README en plaçant la version de base en premier. Actualisez le [guide des éditions](docs/Editions.md) chaque fois que les résultats changent. Renseignez séparément les colonnes « Paquet », « Test du lanceur » et « Tests en jeu documentés ». Ne consignez un lancement qu’après avoir vérifié l’exécutable sélectionné, la session de jeu et le retour au même profil. Ne consignez une mission qu’après avoir observé le jeu en action. Le workflow de documentation compare les huit lignes aux guides et vérifie les six groupes d’environnements d’exécution.

Dans [Settings.csv](docs/Settings.csv), consacrez une ligne à chaque tâche. Indiquez les termes qu’un joueur pourrait rechercher, le menu et une action concrète. Entourez de guillemets les champs contenant des virgules. Le workflow refuse les clés en double, les lignes incomplètes et les préfixes de formule de tableur. Vérifiez le réglage dans le lanceur avant d’en modifier la description.

## Harmoniser les instructions de configuration

Les [huit listes de contrôle](docs/Setup.md) sont produites à partir du tableau de compatibilité par le [générateur de listes de contrôle](../../.github/setup_cards.py). Après avoir vérifié une modification des données sources, exécutez les commandes suivantes à la racine du dépôt et incluez le guide à jour dans la même pull request.

```sh
python3 -I .github/setup_cards.py --write
python3 -I .github/setup_cards.py --check
```

La vérification de la documentation rejette tout guide obsolète. Le [workflow manuel](../../.github/workflows/setup.yml) demande un identifiant de titre, une version et un format d’importation. Pour les archives, vous pouvez indiquer la taille décompressée en octets afin d’ajouter une [estimation de l’espace temporaire](docs/Installation.md#vérifier-lespace-nécessaire-pour-larchive) au récapitulatif et à la liste de contrôle. Maintenez la limite de 8 Gio et la réserve de 256 Mio en accord avec l’outil d’importation. L’artefact contient exactement quatre fichiers et sa durée de conservation demandée est de sept jours. Ses valeurs <picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 concernent les fichiers non modifiés de l’archive ZIP. Aucune des deux tâches ne nécessite de jeu, de micrologiciel ou de profil utilisateur.

## Formulaires de discussion

Le [guide de la communauté](docs/Community.md) renvoie à trois catégories de <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Discussions. Pour activer les formulaires, activez Discussions et choisissez le format questions-réponses pour « Q&A » et le format discussion ouverte pour « Ideas » et « Show and tell ». Les identifiants des catégories dans les URL doivent correspondre aux noms des fichiers modèles sur la branche par défaut. Les modèles ne créent pas de catégories.

Si le nom du dépôt ou les identifiants des catégories dans les URL changent, mettez à jour les liens et le sélecteur de formulaires de signalement en même temps. Le contrôle de la documentation vérifie les destinations locales. Après publication, vérifiez les formulaires en ligne sur <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub.

## Communauté

[Formats de signalement](docs/Community.md) · [Méthode de mesure des performances](docs/Performance.md)

Recherchez d’abord les signalements similaires dans <a href="https://github.com/VasyanVC/Reclassified/issues"><picture><img src="../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub Issues</a>. Indiquez les versions du lanceur et du jeu, l’identifiant du titre, les étapes à suivre, le résultat attendu et le résultat obtenu. Ne joignez ni sauvegardes, ni données personnelles, ni clés, ni fichiers du jeu.

### Soutenir le projet sur Boosty

Le soutien est facultatif. Les [abonnements](https://boosty.to/vasyanvc) et les [dons ponctuels](https://boosty.to/vasyanvc/donate) ne changent rien à l’accès aux fonctionnalités, aux mises à jour ou aux versions du logiciel. La liste est publique. Choisissez un pseudonyme que vous acceptez de rendre public. Ne publiez ni reçus ni données de paiement. Consultez les tarifs en vigueur sur <picture><img src="../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty.

🔐 **Qui met à jour la liste** · Tout le monde peut consulter et télécharger la liste. Seul le titulaire du compte du développeur peut modifier l’original. [<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Liste officielle · GitHub Gist](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae)

[Mur des soutiens](docs/Projects.md#mur-des-soutiens) · [<picture><img src="../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Abonnement mensuel ↗](https://boosty.to/vasyanvc) · [₽ Don ponctuel ↗](https://boosty.to/vasyanvc/donate) · [Sécurité des paiements](SECURITY.md#sécurité-des-paiements)

## Sources et aide de l’IA

Pour tout contenu réutilisé, citez l’auteur et ajoutez des liens vers la source et les conditions d’utilisation. Si vous avez eu recours à l’IA, nommez l’outil, précisez les fichiers concernés et décrivez vos propres vérifications. Indiquez les étapes non testées. Ne communiquez ni requêtes privées, ni identifiants de connexion, ni données du jeu. Consultez les [consignes de contribution](docs/AI.md#contribuer-avec-laide-de-lia).
