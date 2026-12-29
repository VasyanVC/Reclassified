# Commentaires sur la documentation

[<kbd><img src="../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../CONTRIBUTING.md) [<kbd><img src="../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../ru/CONTRIBUTING.md) [<kbd><img src="../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../de/CONTRIBUTING.md) **[<kbd><img src="../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](CONTRIBUTING.md)** [<kbd><img src="../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../es/CONTRIBUTING.md) [<kbd><img src="../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../it/CONTRIBUTING.md) [<kbd><img src="../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../pl/CONTRIBUTING.md) [<kbd><img src="../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../ja/CONTRIBUTING.md)

<sub>[<picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](README.md#premiers-pas) › [Tous les guides](docs/README.md) › [🛠️ Contribution](docs/README.md#référence-du-projet)</sub>

[Aperçu général](README.md) · [Historique des tests](CHANGELOG.md)

Problèmes d'utilisation → Nouveau problème pour une explication manquante, une entrée de compatibilité incorrecte ou un lien cassé. Veuillez écrire en anglais. Rechercher d'abord les rapports existants.

Lien vers la section touchée, expliquer le problème et suggérer une correction. Pour les questions de compatibilité, inclure seulement le titre ID et la version. Ne téléchargez pas les fichiers de jeu, les clés, le firmware, les profils, les captures d'écran contenant des informations personnelles ou des journaux non effacés.

Pour une demande de tirage de documentation, utilisez des liens relatifs, maintenez le résumé et la feuille de route en synchronisation et vérifiez le README sur un téléphone et un bureau. Conserver les résultats observés à l'écart du soutien prévu.

## Confirmer un bug sans écrire de code

Commencez par les bugs ouverts. Si vous avez autorisé l'accès à une version, consultez le rapport original pour connaître l'édition, la version et la scène exacte. Passez à toute étape qui risque la perte de données. Répondre au fil original avec l'un de ces résultats. · [ouvrir les bugs](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug)

| Résultat | Quoi ajouter |
| --- | --- |
| Observé | Construire, titre ID, version de jeu, tentatives et première différence visible |
| Non observé | Mêmes détails plus les différences dans les paramètres ou le matériel |
| Incapable de tester | Mentionnez un bloqueur seulement si vous pouvez clarifier le rapport |

Une tentative infructueuse n'établit pas de solution. Pour les modifications apportées à la documentation ou à un correctif futur, référez-vous au numéro d'émission dans la demande de tirage. Guide de présentation des rapports. · [Guide de signalement](docs/Reports.md)

## Trier les signalements et les suggestions

Utilisez le bug pour le comportement inattendu, l'amélioration pour les nouvelles capacités et la documentation pour les guides. Vérifiez tous les problèmes avant de fusionner les duplicatas. Une proposition avec de nombreux commentaires n'est pas automatiquement programmée. Lorsqu'un correctif atterrit, enregistrez la version affectée et les conditions d'essai dans l'historique de l'essai. · [tous les tickets](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue) · [historique des essais](CHANGELOG.md)

Pour générer les notes de version, <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub regroupe les pull requests fusionnées selon leurs propres étiquettes. Ajoutez l’étiquette pertinente à la pull request ainsi qu’au ticket. Si la modification relève de plusieurs catégories, choisissez celle qui correspond à son effet principal sur les utilisateurs. Distinguez les résultats des tests privés des affirmations publiques sur la version.

## Préparer les filtres des tickets

<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub n'applique que les étiquettes existantes. Sur la branche par défaut, un responsable peut ouvrir Actions → Préparer les étiquettes de problèmes → Exécuter le workflow et laisser Preview sélectionné. Le résumé énumère les étiquettes existantes et manquantes. Preview n'a lu que l'accès.

Choisissez Créer manquant dans un exercice manuel séparé pour ajouter des étiquettes manquantes. Ce mode a besoin d'une autorisation pour écrire des problèmes. Il ne renomme jamais, ne recolore jamais ou ne supprime pas les étiquettes existantes et ne change pas les problèmes plus anciens. Si un parcours s'arrête en partie, prévisualiser de nouveau avant de réessayer. Aucun workflow ne fonctionne sur une soumission de joueur.

Si Actions n'est pas disponible, créez manuellement les noms manquants dans la liste d'étiquettes. Sans ces étiquettes, les joueurs peuvent toujours rechercher le tracker par titre ou par symptôme. · [Liste des étiquettes](../../.github/labels.py) · [Tracker par titre ou symptôme](docs/Reports.md#trouver-un-signalement-existant)

## Vérifier une modification de la documentation

| Vérifier sur <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub | Que vérifier |
| --- | --- |
| 📝 **Fichiers modifiés** | Vérifiez le libellé et la portée. Pour une liste de contrôle générée, examinez le [générateur](../../.github/setup_cards.py) à côté de la sortie. |
| 👁️ **Marquage rendu** | Ouvrez le fichier sur la branche proposée. Élargir chaque section éditée et vérifier que les tableaux, les listes et les blocs de code se terminent au besoin. |
| 🔗 **Navigation des lecteurs** | Commencez [tous les guides](docs/README.md), suivez le lien édité, puis retournez en utilisant le pied de page. Pour un formulaire d'émission, vérifiez le guide lié et les noms exacts des options. |
| 🌐 **Traductions des lanceurs** | Faire correspondre le [sujet de l'information](docs/Information.md#sections) par sa section et son but. Vérifiez les huit langues pour les mêmes prérequis, avertissements, numéros de version et étapes. Mettre à jour les huit guides et utiliser les étiquettes de menu indiquées dans chaque langue. |

Pour une correction qui dépend d'une vue particulière, décrivez la page, la section et la largeur de l'écran que vous avez cochée. Évitez d'inclure des captures d'écran privées.

Ouvrez l'onglet Vérifications de la demande de tirage et vérifiez la documentation. L'emploi vérifie les trajectoires, les rubriques et les cibles d'avis de composantes relatives. Il vérifie également les exigences du firmware, les liens de forme de délivrance et les 24 kits de configuration hors ligne avec leurs manifestes <picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. Les mainteneurs peuvent également l'exécuter à partir d'Actions sur la branche par défaut. Une vérification de passage ne peut confirmer le gameplay, les sites Web externes ou les termes de licence.

## Tenir à jour les tableaux avec fonction de recherche

Gardez [Compatibility.csv](docs/Compatibility.csv) dans l'ordre d'édition README avec la version de base d'abord. Mettre à jour le guide de l'édition en même temps que chaque changement de preuve. Gardez le paquet, le test du lanceur et les colonnes de preuve Gameplay indépendants. Enregistrez un lancement seulement après avoir vérifié l'exécutable sélectionné, la session de jeu et le retour au même profil. Enregistrez une mission seulement après avoir observé le gameplay. Le flux de travail de documentation compare les huit lignes aux guides et vérifie les six groupes d'exécution. · [guide des éditions](docs/Editions.md)

Pour [Settings.csv](docs/Settings.csv), utilisez une tâche par ligne. Inclure les termes qu'un joueur peut rechercher, le menu et une action concrète. Champs de citation contenant des virgules. Le workflow rejette les clés dupliquées, les lignes incomplètes et les préfixes de formule de tableur. Vérifiez le réglage réel dans le lanceur avant de modifier sa description.

## Harmoniser les instructions de configuration

Les huit listes de vérification proviennent du tableau de compatibilité et du générateur de liste de vérification. Après avoir examiné un changement aux enregistrements sources, exécutez ce qui suit à partir de la racine du dépôt et incluez le guide mis à jour dans la même requête de tirage. · [huit listes de contrôle](docs/Setup.md) · [générateur de liste de contrôle](../../.github/setup_cards.py)

```sh
python3 -I .github/setup_cards.py --write
python3 -I .github/setup_cards.py --check
```

Le travail de documentation rejette un guide dépassé. Le workflow manuel prend un titre ID, version et format d'importation. Pour les archives, un compte d'octets déballés optionnel ajoute une estimation temporaire de l'espace au résumé et à la liste de contrôle. Conservez la limite de 8 GIB et la réserve de 256 MIB en concordance avec l'importateur. L'artefact contient exactement quatre fichiers et demande sept jours de conservation. Ses valeurs <picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 s'appliquent aux fichiers non édités à l'intérieur du ZIP. Aucun emploi n'a besoin d'un jeu, d'un firmware ou d'un profil d'utilisateur. · [flux de travail manuel](../../.github/workflows/setup.yml) · [estimation de l ' espace temporaire](docs/Installation.md#vérifier-lespace-nécessaire-pour-larchive)

## Formulaires de discussion

Le guide communautaire est relié à trois catégories de <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Discussions. Pour activer les formulaires, activez Discussions avec Q&A dans le format des questions et réponses, et Idées et Afficher et raconter comme discussions ouvertes. Leurs limaces URL doivent correspondre aux noms de fichiers modèles de la branche par défaut. Les modèles ne créent pas de catégories. · [guide de la communauté](docs/Community.md)

Si le nom du dépôt ou la catégorie des limaces changent, mettez à jour les liens et le sélectionneur de problèmes ensemble. La vérification de la documentation vérifie les cibles locales. Confirmez les formulaires en direct dans <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub après la publication.

## Communauté

[Formats de rapport](docs/Community.md) · [Méthode de référence](docs/Performance.md)

Utilisez le formulaire de documentation pour modifier le texte et le lien. Le formulaire d'essai est destiné aux observations reproductibles effectuées par des testeurs ayant accès à la version nommée. Les binaires publics ne sont pas disponibles. Gardez toutes les données personnelles et de jeu hors des rapports.

## Sources et aide de l’IA

Créditez tout matériel que vous avez réutilisé et liez à sa source et à ses termes. Si AI a aidé, nommez l'outil, identifiez les fichiers touchés et décrivez ce que vous avez coché vous-même. Inclure toutes les étapes non testées. Omettre les invites privées, les identifiants et les données de jeu. Voir les lignes directrices sur les contributions. · [l'orientation des contributions](docs/AI.md#contribuer-avec-laide-de-lia)
