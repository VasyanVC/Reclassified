# Profils, sauvegardes et trophées

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Choisir une langue</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Profiles.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Profiles.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Profiles.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Profiles.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Profiles.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Profiles.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Profiles.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Profiles.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#premiers-pas"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Tous les guides</a> › <a href="README.md#paramètres-du-joueur">🎛️ Paramètres du joueur</a></sub></p>

**La version 0.0.2 est en développement. La dernière version disponible pour Windows x64 est la 0.0.1.**<br>
🛠️ [Code source et compilation](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

Conservez toute l’installation de Reclassified, y compris les données. Elles se trouvent dans `Data` en cas de lancement direct et dans `recompdata` pour les lancements via [RecompLauncher](https://recomplauncher.com/sdk). Les profils ne sont pas transférés automatiquement entre ces dossiers.

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Rubriques associées du lanceur</strong></summary>

Ouvrez les informations du lanceur et choisissez une rubrique ou consultez le même contenu ici en suivant les liens ci-dessous.

- 👤 **<a href="../../../docs/guide/fr.md#06-profil-et-progression">06 Profil et progression</a>** — <a href="../../../docs/guide/fr.md#profils-archives-et-réinitialisation">Profils, archives et réinitialisation</a> · <a href="../../../docs/guide/fr.md#contenu-dune-archive-de-profil">Contenu d’une archive de profil</a> · <a href="../../../docs/guide/fr.md#effets-de-la-réinitialisation-de-la-progression">Effets de la réinitialisation de la progression</a> · <a href="../../../docs/guide/fr.md#collection-et-état-des-trophées">Collection et état des trophées</a> · <a href="../../../docs/guide/fr.md#codes-de-triche-entraînement-et-modification-de-la-progression">Codes de triche, entraînement et modification de la progression</a>

</details>

<sub>Ces instructions concernent les transferts de profils sous <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows. Les [portages prévus](ROADMAP.md#ordre-des-portages) ne garantissent pas que les sauvegardes seront transférables d’une plateforme à l’autre.</sub>

> [!WARNING]
> **Votre progression a disparu ?** Vérifiez le joueur sélectionné et l’identifiant du titre avant toute réinitialisation, suppression ou importation. Conservez à part votre dernière sauvegarde fonctionnelle. Ne l’écrasez jamais pour reproduire un bug.

[Reprendre la configuration](#reprendre-la-configuration-du-profil) · [Changer de version](Installation.md#mises-à-jour) · [Transférer un profil vers un autre PC](#transférer-un-profil-vers-un-autre-pc) · [Vérifier un transfert](#vérifier-le-transfert) · [Comparer les options de réinitialisation](#avant-la-réinitialisation) · [Signaler une progression manquante](#progression-manquante)

[Entraînement hors ligne](#entraînement-hors-ligne-et-résultats-locaux) · [Trophées locaux](#trophées-locaux) · [Statistiques](PLAYER.md#comprendre-les-statistiques-manquantes)

## Reprendre la configuration du profil

Au [premier lancement](Installation.md#premier-lancement), saisissez un pseudo et sélectionnez « Suivant ». Une fois le nom enregistré, le lanceur peut reprendre la configuration à la dernière étape sauvegardée. Vérifiez le profil actif avant de continuer.

**Vous voyez un nom de profil générique ?** Un ancien profil peut contenir une progression enregistrée sans avoir de pseudo. Le lanceur affiche l’identifiant en ligne existant, s’il est disponible. Sinon, il affiche « Profil » dans la langue choisie. Changer de langue ou de portrait ne modifie pas le nom enregistré. Vérifiez votre temps de jeu et vos trophées avant de choisir un pseudo.

| Situation | Marche à suivre |
| --- | --- |
| Création du premier profil de joueur | Terminez les étapes de configuration de ce profil. Il n’existe aucun profil précédent auquel revenir. L’affichage, les graphismes, le son, les commandes et le HUD sont préconfigurés pour le premier profil. La case « <strong>Passer à la préparation du jeu</strong> » apparaît uniquement pour le premier profil. Elle est décochée par défaut. Sélectionnez « Suivant » pour vérifier ou modifier les réglages des étapes 2 à 6. Pour passer directement à l’étape 7 avec les mêmes réglages, cochez d’abord la case. |
| Création d’un autre profil de joueur | La saisie du nom ne suffit pas à créer un profil. Sélectionnez « Suivant » pour l’enregistrer. Pour quitter la configuration, choisissez « Annuler ». « Continuer » vous ramène à la configuration. Au bout de deux secondes, « Interrompre » devient disponible et permet de supprimer le profil inachevé. À votre retour, vérifiez quel joueur est actif. |
| Retour au HUD depuis « Préparer le jeu » | Fermez d’abord la liste des langues ou la base de données. Une fois l’étape prête, sélectionnez « Retour » pour revenir au HUD. Si une modification est en cours d’enregistrement, attendez le résultat avant de revenir en arrière. |
| Vous ignorez si l’importation est terminée | Vérifiez le joueur sélectionné et la liste des profils avant de relancer l’importation. Importer deux fois la même archive ZIP peut créer un doublon. |
| Le lanceur n’a pas pu confirmer la sélection de fichiers | Restez à la même étape. Après l’actualisation de la configuration, vérifiez l’[édition, la langue et l’état](Installation.md#5-vérifier-et-jouer). Si les fichiers manquent, reconnectez le disque ou sélectionnez-les à nouveau. Si les bons paramètres sont déjà en place, continuez. |
| Un réglage n’a pas été enregistré | Vérifiez le profil sélectionné, choisissez à nouveau « Enregistrer », puis contrôlez la valeur après avoir rouvert le lanceur. Si l’erreur se reproduit, [signalez-la](../SUPPORT.md#diagnostic-par-symptôme) sans joindre votre profil. |
| Mon pseudo n’a pas été enregistré | Conservez le profil actuel. Si l’éditeur affiche une erreur, rouvrez le lanceur et vérifiez le joueur sélectionné et le nom affiché. Si d’autres modifications du profil échouent aussi, vérifiez que l’[installation interne](Installation.md#premier-lancement) comprend l’interpréteur <picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python et les scripts auxiliaires. Ne réinitialisez pas le profil pour résoudre un problème de changement de nom. |

## De quels fichiers ai-je besoin ?

| Élément | Méthode de transfert | À quoi s'attendre |
| --- | --- | --- |
| Joueur local | Exportez le profil sélectionné dans une archive ZIP à conserver en privé | L’export peut contenir les sauvegardes, les paramètres, les préréglages du HUD, le temps de jeu, les statistiques et les trophées locaux. |
| Jeu et mise à jour facultative | Préparez [votre édition](Setup.md) séparément | Utilisez le même identifiant de titre et la même version que sur le PC d’origine. Une archive ZIP du jeu et une archive ZIP de profil ont des usages différents. |
| Logiciel système de la <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita | Sur le PC de destination, ouvrez « [Préparer le jeu](Installation.md#4-configurer-le-logiciel-système) » | Le profil ne contient pas le programme d’installation du logiciel système. |
| Préparation du rendu graphique | Vérifier que les shaders sont prêts sur le PC de destination | Changer de pilote graphique ou d’édition peut nécessiter une actualisation du cache. |

<details><summary>💾 L’importation d’un profil me permet-elle de reprendre la partie à l’instant précis de l’exportation ?</summary>

L’archive ZIP d’un profil sauvegarde les données enregistrées. Elle ne capture pas la partie en cours. Comparez le dernier point de contrôle enregistré à celui du PC de destination. Vous avez peut-être atteint une scène ultérieure depuis ce point de contrôle.

| Ce dont vous vous souvenez | À comparer |
| --- | --- |
| Une scène que vous avez atteinte | Le dernier point de contrôle dont vous êtes sûr qu’il a été sauvegardé |
| Une notification de trophée | L’entrée correspondante dans la [liste des trophées locaux](#trophées-locaux) du même joueur |
| Une modification du HUD | Le préréglage enregistré pour le même mode et la même scène |

Si un point de contrôle déjà enregistré a disparu, [protégez le profil d’origine](#progression-manquante) avant de continuer. Ne rejouez pas une mission pour prouver cette perte.

</details>

## Transférer un profil vers un autre PC

**Version portable 0.0.1 · 31 décembre 2026** · Par défaut, le dossier <code>Data</code> contient les profils, les sauvegardes, les paramètres, la bibliothèque et le cache des shaders. Fermez le jeu et le lanceur avant le transfert. Copiez le dossier Reclassified en entier et conservez l’original jusqu’à ce que vous ayez vérifié votre progression au nouvel emplacement.

📦 [Installation](Installation.md) · 🛟 [Aide au démarrage](../SUPPORT.md)

**Ce que nous avons testé.** Sur un même PC, le lanceur a exporté un profil de test, refusé d’écraser l’archive ZIP, importé le profil comme joueur distinct et conservé la sélection de ce joueur après redémarrage. Si vous changez de PC, [comparez vos sauvegardes et vos trophées](#vérifier-le-transfert) avant de supprimer le profil d’origine.

### Sur le PC d’origine

1. Terminez la session en cours et revenez au lanceur. Vérifiez le joueur sélectionné, l’identifiant du titre et la version du jeu.
2. Notez une sauvegarde reconnaissable, un préréglage du HUD et le nombre de trophées obtenus. Gardez ces notes confidentielles.
3. Exportez le profil actif dans une nouvelle archive ZIP. Le lanceur propose un nom de fichier horodaté. Si ce nom est déjà utilisé, choisissez-en un autre. Conservez séparément les exports de chaque joueur. Gardez une copie en dehors de la bibliothèque de destination.
4. Traitez l’archive comme une donnée personnelle. Elle n’est pas chiffrée et peut contenir le nom du joueur. Transférez-la en privé. Ne la publiez pas sur <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Issues, Discussions ou Actions.

### Sur le PC de destination

1. Vérifiez la [configuration requise sous <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](Installation.md#configuration). Préparez l’édition correspondante du jeu, le correctif éventuel et le logiciel système. Si des profils contiennent déjà une progression sur le PC de destination, sauvegardez-les d’abord.
2. [Vérifiez l’archive ZIP transférée](#vérifier-larchive-zip-avant-limportation) si vous disposez de l’original. Importez l’archive ZIP non modifiée de votre propre profil depuis les commandes de gestion des profils. La rubrique « Préparer le jeu » traite séparément les paquets du jeu.
3. Vérifiez que le profil importé est sélectionné. Confirmez l’édition et terminez les étapes de préparation en attente avant de choisir « Jouer ».

**Un numéro après le nom est normal.** L’importation crée un joueur distinct. Par exemple, un ancien profil sans pseudo enregistré figure sous le nom `Default` dans l’archive et peut apparaître sous le nom `Default (2)` après l’importation. Le profil d’origine conserve son nom et sa progression.

### Vérifier l’archive ZIP avant l’importation

<details>
<summary>Le fichier a-t-il changé d’un PC à l’autre ? Comparez les deux copies sans les ouvrir.</summary>

Comparez le fichier exporté d’origine à la copie transférée. Deux exports distincts peuvent différer même si le joueur n’a pas progressé.

1. Sur le PC d’origine, ouvrez <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell dans le dossier contenant le fichier exporté. Remplacez `Profile.zip` par le nom réel du fichier.
2. Sur le PC de destination, exécutez la même commande dans le dossier contenant la copie transférée.
3. Comparez les résultats complets en privé. La commande lit le fichier sans l’extraire ni l’envoyer où que ce soit.

```powershell
(Get-FileHash -LiteralPath '.\Profile.zip' -Algorithm SHA256 -ErrorAction Stop).Hash
```

| Résultat | Prochaine étape |
| --- | --- |
| Les deux valeurs correspondent | Le contenu des deux fichiers est identique. Assurez-vous d’avoir choisi l’export du bon joueur, puis [vérifiez la progression importée](#vérifier-le-transfert). |
| Les valeurs diffèrent | N’importez pas le fichier. Conservez l’original, copiez-le à nouveau sous un autre nom et comparez la nouvelle copie à l’original. |
| Aucun résultat ou erreur | Vérifiez le nom du fichier et le dossier, puis attendez la fin du transfert. L’absence de résultat ne permet pas de conclure sur l’intégrité du fichier. |

Même si les valeurs correspondent, rien ne garantit que l’export d’origine soit complet ou provienne d’une source fiable. Si le lanceur refuse une copie identique, [vérifiez les conditions d’importation de l’archive](#si-larchive-est-refusée). Dans votre signalement, indiquez uniquement « identiques », « différentes » ou « non vérifiées ». Gardez confidentiels l’archive ZIP, les noms de fichiers, les chemins et les empreintes.

</details>

## Vérifier le transfert

Prenez le PC d’origine comme référence. N’y changez rien tant que toutes les vérifications utiles n’ont pas abouti.

| Vérifier | Comparer | Si quelque chose diffère |
| --- | --- | --- |
| Identité | Joueur actif et identifiant du titre | Sélectionnez le profil attendu avant de modifier les fichiers. |
| Progression | Une sauvegarde ou un point de contrôle familier | Ne créez pas de sauvegarde de remplacement. Vérifiez l’édition et la version d’origine. |
| Disposition | Votre préréglage du HUD enregistré pour le même mode | [Comparez le même mode et la même scène dans l’éditeur du HUD](PLAYER.md#éditeur-hud). |
| Trophées | Nombre de trophées obtenus et une entrée connue | Vérifiez les filtres de grade et d’état. Les données locales sont propres au joueur sélectionné. |
| Préférences | Volume, mode d’affichage et affectation d’une commande | Vérifiez le périphérique sélectionné et assurez-vous que la modification a été enregistrée. |

### Si l’archive est refusée

Le manifeste indique la version du format, l’identifiant du titre, le nom du profil, les tailles et les empreintes <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. L’outil d’importation vérifie les fichiers requis et refuse les entrées en double ou inattendues. Les sommes de contrôle ne permettent pas d’identifier l’auteur d’une archive.

Conservez la copie refusée à part. [Comparez-la à l’archive ZIP d’origine](#vérifier-larchive-zip-avant-limportation) avant de relancer l’exportation. Si les deux copies sont identiques et que le joueur d’origine a toujours la progression attendue, faites un nouvel export sous un autre nom. Laissez le manifeste intact. Si le problème persiste, décrivez la première erreur avec vos propres mots.

## Avant la réinitialisation

| Action | Portée | Première précaution |
| --- | --- | --- |
| Restaurer un réglage | Le panneau de paramètres sélectionné | Utilisez cette option pour modifier les graphismes, le son ou les commandes. Notez la valeur actuelle. |
| Réinitialiser la progression | Sauvegardes, trophées locaux, temps de jeu, compteurs et instantanés des modificateurs | Exportez d’abord le profil du joueur actif. Les préférences du lanceur et les dispositions du HUD restent distinctes. |
| Supprimer un profil | Toutes les données du joueur local sélectionné | Vérifiez une copie de sauvegarde indépendante. Le lanceur exige un autre profil avant d’autoriser la suppression du dernier. |

Les exports antérieurs sont des fichiers distincts. Réinitialiser la progression ne les modifie pas. Conservez la copie effectuée avant la réinitialisation.

## Progression manquante

**Évitez toute nouvelle écriture.** Si une sauvegarde est en cours, laissez-la se terminer. Conservez le PC d’origine et tous les exports antérieurs en l’état. Évitez les vérifications susceptibles d’écraser des données.

| Anomalie constatée | Vérifier sans créer de nouvelle sauvegarde |
| --- | --- |
| Un point de contrôle semble antérieur à celui attendu | Comparez le joueur sélectionné, l’identifiant du titre et la version du jeu avec ceux de votre dernière session. Évitez de commencer une nouvelle partie dans cet emplacement. |
| Un transfert s’est interrompu | Conservez l’archive ZIP refusée en l’état. Notez si l’échec est survenu avant ou après la sélection du joueur. [Consultez la liste de contrôle du transfert](#vérifier-le-transfert). |
| Le nombre de trophées diffère | Effacez les filtres de grade et d’état. Comparez le total des trophées obtenus au nombre de trophées visibles dans la liste. [Consultez les trophées locaux](#trophées-locaux). |
| La disposition du HUD a changé | Vérifiez le profil, le [préréglage nommé](PLAYER.md#éditeur-du-hud-favoris-et-préréglages) et le mode de jeu. Si un enregistrement a été interrompu, rouvrez l’éditeur et vérifiez le nom du préréglage, les favoris et la position du panneau avant d’écraser quoi que ce soit. |

[Rechercher les signalements ouverts](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aprogress+sort%3Aupdated-desc) · [Signaler un problème de sauvegarde ou de profil](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml)

<details><summary>Exemple de signalement sans pièce jointe</summary>

> Après l’importation d’un profil sur un second PC, le même point de contrôle apparaît sur les deux machines. Le profil d’origine indique 12 trophées obtenus et le profil importé 9, une fois les deux filtres effacés. Je me suis arrêté avant de lancer une autre session. L’export d’origine est intact.

Indiquez uniquement ce que vous avez déjà observé. Un signalement ne permet pas de restaurer une sauvegarde.

</details>

Un champ d’horodatage vide peut indiquer qu’aucune heure n’a été enregistrée. Certaines sauvegardes peuvent être antérieures à l’ajout d’un compteur. [Consultez la rubrique sur les statistiques manquantes](PLAYER.md#comprendre-les-statistiques-manquantes) avant de conclure à la disparition d’une donnée.

Pour poser une question, utilisez la rubrique [Q&A](https://github.com/VasyanVC/Reclassified/discussions/categories/q-a) si elle est disponible.

Indiquez la version du lanceur, l’identifiant du titre, la version du jeu, la dernière étape réussie et le type de donnée touché. Excluez les noms de joueurs, les chemins privés, les exports, les sauvegardes, les clés et les journaux complets.

[Guide de la communauté](Community.md) · [Guide de signalement](Reports.md) · [Retour au fichier README](../README.md#premiers-pas)

## Trouver des fichiers dans la base de données

Ouvrez « Préparer le jeu » → « Base de données » pour retrouver les fichiers d’une édition installée. Choisissez « Afficher » pour un fichier ou « Ouvrir » pour un dossier.

Dans une petite fenêtre, les boutons des éditions et les liens des sections défilent horizontalement dans deux zones distinctes. Utilisez les barres de défilement ou les touches Tab et Maj+Tab pour passer d’une commande à l’autre. La section en surbrillance correspond au dossier ou au fichier sélectionné.

## Progression et trophées

### Entraînement hors ligne et résultats locaux

**L’entraînement nécessite la mise à jour 1.02 du jeu.** Dans « Codes de triche », activez au moins un modificateur de combat et sélectionnez « Jouer ». L’entraînement utilise une sauvegarde temporaire et un suivi distinct des trophées. Désactivez tous les modificateurs de combat avant de reprendre une partie normale. Le seul fait de passer les cinématiques laisse le mode normal actif.

Les modifications directes du niveau, de l’accès aux missions, des étoiles, des scores, des temps ou des trophées persistent dans le profil sélectionné. Exportez votre profil avant de modifier ces données. Un trophée local reflète l’état du profil actuel et ne prouve pas qu’une partie s’est déroulée sans modifications.

### Trophées locaux

Si la fiche d’un trophée affiche 3 / 5, il reste deux étapes. Le cadenas indique si vous avez obtenu le trophée. Le trophée de platine tient compte des 33 autres trophées. La flèche sous un trophée verrouillé ouvre son guide.

Le lanceur lit le catalogue de trophées de l’édition affichée dans « Préparer le jeu ». La progression est propre au profil actif. Si la liste semble incorrecte, [confirmez l’édition et la langue](Installation.md#5-vérifier-et-jouer) et vérifiez le profil avant de signaler un trophée manquant.

[<picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege](https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies) · [<picture><img src="../../../docs/marks/trophy.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStationTrophies](https://www.playstationtrophies.org/game/call-of-duty-black-ops-declassified/guide/)

Les 34 trophées <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita se répartissent en 18 trophées de bronze, 11 d’argent, quatre d’or et un de platine. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified suit séparément les résultats de chaque joueur local. Ouvrez « Trophées », filtrez par grade ou par état d’obtention, puis sélectionnez un trophée pour consulter ses conditions. Une notification apparaît dans la langue du lanceur. Lorsqu’un horodatage est disponible, le lanceur l’affiche dans le fuseau horaire de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.

Pour vérifier la progression après un transfert, passez au profil importé et effacez les deux filtres. En l’absence de date, le champ reste vide. Les modifications manuelles des données peuvent influer sur la liste. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified ne transmet pas ces données au <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Network.

## Guide de référence du lanceur

<details open><summary><strong>🏆 Lire la progression des trophées et comparer les sessions</strong></summary>

#### Progression et guides des trophées

<p>La liste « Trophées » compte 34 trophées. Ouvrez le compteur pour choisir un grade. Les filtres « Verrouillés » et « Débloqués » modifient la liste sans effacer de données.</p>

<p>Le compteur de la fiche indique votre progression vers l’objectif. Par exemple, à 3 / 5, il reste deux étapes. Le cadenas indique si vous avez obtenu le trophée. Le trophée de platine tient compte des 33 autres trophées.</p>

<p>La flèche sous la coupe ouvre le guide du trophée verrouillé. Elle disparaît dès que vous obtenez le trophée. « Guides » ouvre la liste complète. Dans la superposition, cette liste s’ouvre sur <a href="https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies"><picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege</a>.</p>

<p><strong>Il manque un trophée ?</strong> Faites défiler les fiches. Survolez le compteur des grades et sélectionnez la première ligne pour afficher tous les grades. Cliquez à nouveau sur le filtre d’état actif pour l’effacer. Tout changement de filtre ramène la liste en haut.</p>

#### En cas de résultats différents

<p>Des affectations ou des trophées manquent ? Vérifiez le pseudo, la région du jeu et la disposition active. Sauvegardez le profil séparément avant toute importation ou réinitialisation. Une réinitialisation peut modifier des données utiles au diagnostic.</p>

<p>Si le jeu présente des saccades, rejouez la même scène après avoir préparé les shaders. Notez la résolution, la limite de FPS et le moment où les saccades apparaissent. Vérifiez si elles se produisent uniquement au premier passage ou à chaque fois. Si vous pouvez le faire sans risque, vérifiez si le problème se reproduit après un redémarrage. Dans votre <a href="Reports.md#informations-à-fournir">signalement de bug</a>, indiquez la version du lanceur, l’identifiant du titre, la version du jeu, les étapes, le résultat attendu et le résultat observé. Ne joignez ni sauvegardes, ni archives de profil, ni fichiers du jeu.</p>
</details>

<details open><summary><strong>💾 Exportations, réinitialisations et statistiques</strong></summary>

#### Profils, archives et réinitialisation

<p><strong>Profil actif.</strong> Choisissez parmi 27 avatars. Vérifiez le nom et le portrait du joueur dans le lanceur et dans la superposition. Quittez le jeu avant de changer de profil. Les commandes, l’image, le son, les dispositions du HUD, les résultats et les sauvegardes sont propres au profil sélectionné. Les profils d’un même PC peuvent partager les fichiers du jeu déjà préparés. Seul le premier profil reçoit ces réglages à sa création. Vos modifications enregistrées sont conservées au redémarrage. Les autres profils et les profils importés gardent leurs propres réglages.</p>

<p>Cliquez sur la roue dentée pour ouvrir les paramètres du profil. Sélectionnez Modifier pour changer votre pseudo ou votre portrait, puis enregistrez les modifications. Vous pouvez aussi y consulter votre temps de jeu et vos statistiques.</p>

<p><a href="#reprendre-la-configuration-du-profil">Reprendre la configuration</a>. Lors de l’ajout d’un profil, sélectionnez « Suivant » pour enregistrer son nom. Si la configuration est ensuite interrompue, le lanceur la reprend à la dernière étape enregistrée. Sélectionnez « Annuler », puis « Continuer » pour reprendre la configuration ou « Interrompre » pour supprimer le profil inachevé. Après avoir importé un profil, vérifiez la liste des joueurs avant de rouvrir la même archive.</p>

<p><strong>Exportation et importation.</strong> L’exportation crée une archive ZIP du profil. Choisissez un nouveau nom de fichier. Les archives existantes restent intactes. L’archive peut contenir vos préférences, votre nom et votre progression. Conservez-la comme copie de sauvegarde privée. Vérifiez sa provenance avant l’importation, puis assurez-vous que vos sauvegardes et vos préréglages sont toujours disponibles.</p>

<p>Dans la rubrique Transfert, l’importation d’un fichier ZIP crée un profil distinct et l’active. Si le pseudo est déjà pris, le lanceur y ajoute un numéro. Les profils existants conservent leurs réglages.</p>

<p><strong>Réinitialiser et supprimer.</strong> La réinitialisation de la progression concerne les résultats et les trophées. Réinitialisez les paramètres individuels dans leurs menus respectifs. La suppression efface tout le profil sélectionné. Créez un autre profil avant de supprimer le dernier.</p>

#### Contenu d’une archive de profil

<p><strong>Sélection de fichiers.</strong> L’exportation regroupe les fichiers transférables prévus par le format du profil. Ils peuvent inclure les sauvegardes, les trophées locaux, les paramètres, les préréglages du HUD et les statistiques. L’archive ne contient ni la bibliothèque du jeu ni le programme d’installation du logiciel système.</p>

<p>Le fichier ZIP contient aussi, lorsqu’ils sont disponibles, votre choix d’avatar, vos affectations de touches et de boutons, vos préréglages graphiques enregistrés et votre temps de jeu. Après l’importation, vérifiez l’écran, le périphérique de sortie audio et la manette sélectionnés.</p>

<p><strong>Vérifications à l’importation.</strong> L’archive ZIP contient un manifeste indiquant la version du format, l’identifiant du titre, le nom du profil, les tailles des fichiers et leurs empreintes <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a>. L’importation vérifie la structure, la présence des entrées requises et la concordance avec le manifeste. Les entrées en double ou inattendues sont refusées.</p>

<p><strong>Confidentialité des archives.</strong> Les empreintes permettent de détecter des écarts par rapport au manifeste. Elles n’authentifient pas l’auteur et ne masquent pas le contenu. L’archive ZIP exportée n’est pas chiffrée. Avant de transférer un profil, vérifiez qui a accès au dossier de destination et à ses sauvegardes.</p>

#### Effets de la réinitialisation de la progression

<p><strong>Données concernées.</strong> Une réinitialisation touche les sauvegardes, les données des trophées, les instantanés locaux des codes de triche, le temps de jeu et les compteurs de combat du profil actif. Vérifiez d’abord le joueur sélectionné.</p>

<p><strong>Données conservées.</strong> La réinitialisation de la progression préserve la configuration du lanceur et les fichiers de disposition du HUD. Pour rétablir les graphismes, le son ou les commandes, ouvrez le panneau de réglages correspondant.</p>

<p><strong>Données restantes.</strong> La réinitialisation peut déplacer les anciennes données dans un dossier de sauvegarde interne au profil. Elle ne garantit pas l’effacement sécurisé des données sur le disque. Les archives exportées séparément restent également aux emplacements choisis.</p>

#### Temps de jeu et statistiques

<p><strong>Historique des lancements.</strong> Le lanceur indique le temps de jeu total ainsi que le premier et le dernier lancement enregistrés. Le temps passé à jouer sur un autre appareil ou avant le début du suivi peut ne pas être comptabilisé.</p>

<p><strong>Totaux cumulés.</strong> Les statistiques de combat regroupent les événements enregistrés dans les différents modes, dont les éliminations, les tirs à la tête, l’utilisation de l’équipement et les déplacements. Le détail et le total peuvent concerner les mêmes événements. Ne les additionnez pas.</p>

<p><strong>Limites.</strong> Certaines valeurs nécessitent de nouveaux événements en jeu. Les anciennes sauvegardes ne contiennent pas toujours les compteurs nécessaires pour reconstituer tout l’historique. La réinitialisation ou la modification des résultats peut fausser les comparaisons.</p>
</details>

<details open><summary><strong>📅 Dates d’obtention des trophées et guides externes</strong></summary>

#### Collection et état des trophées

<p>Le raccourci actuel de la superposition s’affiche à droite de la notification. Utilisez-le pour ouvrir le panneau, puis sélectionnez « Trophées » pour consulter le trophée obtenu.</p>

<p><strong>Collection.</strong> Ouvrez « Trophées » dans le profil actif. Filtrez les trophées par état et par grade. Si une entrée semble manquer, vérifiez d’abord les filtres et le profil.</p>

<p><strong>Données locales.</strong> L’état de déverrouillage et les horodatages correspondent au profil actif. Les codes de triche peuvent modifier la liste. Un trophée local ne prouve pas que le jeu a été terminé sans modifications et ne se synchronise pas avec un compte officiel.</p>

<p>Dans votre profil, dépliez la fiche « Trophées » et sélectionnez « Tous les trophées » sous le bilan par grade. Le nombre orange à droite indique l’objectif. Le nombre de gauche devient orange quand vous l’atteignez.</p>

#### Comprendre les dates d’obtention des trophées et le temps de jeu

<p><strong>Date d’obtention d’un trophée.</strong> Les dates et heures suivent le fuseau horaire de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows et la langue choisie dans le lanceur. Si vous changez de fuseau horaire, un trophée obtenu vers minuit peut s’afficher à une autre date.</p>

<p><strong>Dates manquantes.</strong> Si l’horodatage est absent ou invalide, le champ de date reste vide. Le lanceur n’y inscrit ni la date du jour, ni celle de l’importation du profil, ni celle de la publication d’un guide. Un trophée peut apparaître comme obtenu sans date précise.</p>

<p><strong>Durée.</strong> Le compteur affiche les secondes pendant la première minute, puis les minutes et les secondes. À partir d’une heure, il affiche les heures et les minutes entières. Un tiret indique l’absence de valeur valide. L’intervalle entre le premier et le dernier lancement inclut les pauses et ne mesure pas le temps de jeu.</p>

<p><strong>Utilisation d’un guide.</strong> Comparez le nom du trophée et sa condition d’obtention avec la fiche du lanceur. Si le guide concerne une console, repérez l’action indiquée et cherchez la touche correspondante dans « Commandes ». Un lien rompu ne change pas l’état local du trophée.</p>

#### Liens vers les trophées et guides externes

<p><strong>Guides des trophées.</strong> Dans le lanceur en russe, les liens ouvrent <a href="https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies"><picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege</a>. Dans les sept autres langues, ils ouvrent le guide anglais de <a href="https://www.playstationtrophies.org/game/call-of-duty-black-ops-declassified/guide/"><picture><img src="../../../docs/marks/trophy.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStationTrophies</a>. Si le guide s’ouvre en haut de page, recherchez le nom anglais du trophée. La superposition en jeu renvoie à <picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege dans toutes les langues.</p>

<p><strong>Conditions de publication des liens.</strong> Ces liens sont fournis à titre informatif. L’<a href="https://github.com/VasyanVC">auteur de <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> n’a conclu aucun accord promotionnel avec ces sites, ne perçoit aucune commission de recommandation et ne représente pas leurs exploitants.</p>

<p><strong>Ce que le lien inclut.</strong> Le lanceur ouvre l’adresse dans votre navigateur par défaut uniquement à votre demande. Le lien peut désigner un trophée précis. Il ne contient ni votre pseudonyme, ni l’état de déverrouillage, ni l’horodatage, ni vos sauvegardes ni vos statistiques. Vous pouvez consulter vos trophées locaux sans ouvrir un site de guides.</p>

<p><strong>Règles des sites externes.</strong> Lorsque vous ouvrez le lien, le navigateur se connecte au site choisi. Son exploitant définit les conditions d’utilisation, le traitement des requêtes et les règles relatives aux cookies. Les auteurs des guides et les autres titulaires de droits conservent leurs droits sur les contenus. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified ne contrôle ni les publications, ni la publicité, ni la disponibilité du site, ni l’exactitude des conseils.</p>
</details>

<details open><summary><strong>🎯 Entraînement, progression et mods prévus</strong></summary>

#### Codes de triche, entraînement et modification de la progression

<p><strong>Jeu.</strong> En version 1.02, activez un modificateur de combat dans « Codes de triche » et sélectionnez « Jouer » pour lancer un entraînement avec une sauvegarde temporaire et des trophées distincts. La progression de cette session ne se transfère pas à votre sauvegarde principale. Passer les cinématiques ne suffit pas à lancer un entraînement.</p>

<p><strong>Résultats.</strong> Le niveau, les missions accessibles, les étoiles, les scores, les temps et les trophées sont enregistrés dans le profil sélectionné. Vérifiez le profil actif avant de confirmer. Utilisez un profil distinct pour vos essais.</p>

<p><strong>Réinitialiser un résultat.</strong> Si les valeurs précédentes ont été enregistrées avant l’activation, la réinitialisation les rétablit. Sans instantané, le résultat sélectionné peut revenir à sa valeur par défaut. La restauration d’un instantané peut remplacer un résultat plus récent. Exportez d’abord une copie de sauvegarde.</p>

<p><strong>Entraînement.</strong> Si vous activez « Toujours proposer l’entraînement », le jeu vous propose de vous entraîner chaque fois que vous ouvrez le menu concerné. Désactivez cette option pour rétablir le comportement habituel. Vous pouvez refaire l’entraînement sans réinitialiser votre profil.</p>

#### Comment les modificateurs locaux sont appliqués

<p><strong>Sans recul ni dispersion.</strong> À l’entraînement hors ligne, utilisez la superposition pour activer ou désactiver le recul et la dispersion au tir à la hanche ou en visant.</p>

<p><strong>Opérations.</strong> L’option « Alliés invulnérables » vise à protéger les alliés des dégâts ordinaires. Son effet en combat reste à vérifier. Les événements programmés peuvent faire disparaître des personnages. « Passer les vidéos » s’applique aux dix vidéos du mode Opérations. Les séquences en jeu et les résultats des missions restent visibles.</p>

<p><strong>Options à activer ou à désactiver.</strong> Le lanceur enregistre les valeurs des modificateurs de jeu dans les paramètres du profil. Au lancement, l’environnement d’exécution les applique pour changer le comportement du jeu. L’effet peut varier selon le mode et selon que la scène fait appel ou non à la mécanique concernée.</p>

<p><strong>Retour au jeu normal.</strong> Quittez l’entraînement et désactivez tous les modificateurs de combat, y compris « Alliés invulnérables », avant de sélectionner à nouveau « Jouer ». Les modifications directes des données du profil persistent. Vérifiez les résultats et rétablissez les données une par une ou utilisez un export antérieur si nécessaire. Les opérations sur les profils ne sont pas conçues pour modifier les données des services en ligne officiels.</p>

#### Modifications et optimisation

<p><strong>Disponible aujourd’hui.</strong> Les réglages graphiques, l’éditeur du HUD et les modificateurs de jeu intégrés fonctionnent indépendamment du futur menu « Modifications ». Sélectionnez un profil et ouvrez les réglages correspondants. Ce menu ne permet pas encore d’installer des extensions tierces.</p>

<p><strong>Effets des paramètres.</strong> Les paramètres du profil déterminent comment l’environnement d’exécution traite les images et positionne le HUD. La préparation des shaders crée un cache local. Pour modifier le gamma, l’échelle du HUD ou l’anticrénelage, le lanceur n’a pas besoin d’écraser les fichiers du jeu que vous avez fournis.</p>

<p><strong>Mods prévus par l’auteur.</strong> Je compte proposer mes mods gratuitement, sans contribution obligatoire. Je prévois de stocker les extensions séparément et d’appliquer les modifications au lancement tout en préservant les fichiers d’origine fournis par l’utilisateur. Je documenterai les formats des paquets, les étapes d’activation et les versions compatibles avant la publication.</p>

<p>Parmi les idées de mods figurent de nouveaux modes de campagne et des cinématiques améliorées. Le choix définitif reste ouvert. Nous prévoyons de développer les mods en parallèle des portages sur <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux et <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android. <a href="ROADMAP.md#ordre-des-portages">Phases de développement</a></p>

<p><strong>Campagne.</strong> Une piste consiste à rejouer une mission contre la montre ou avec un choix d’armes limité. Avant de retenir un mode, nous devrons vérifier les objectifs, les points de contrôle et l’enregistrement des résultats dans chaque profil.</p>

<p><strong>Cinématiques.</strong> Pour améliorer la qualité des vidéos, il faudra préserver la synchronisation des dialogues et des sous-titres, permettre de passer les scènes et proposer un retour aux vidéos d’origine. Ces deux pistes restent à l’étude.</p>

<p><strong>Compatibilité et progression.</strong> Les gains de performances varient selon la scène, le matériel et le pilote. Sauvegardez votre profil avant tout essai. Désactiver un réglage n’annule ni les résultats enregistrés, ni les modifications des sauvegardes, ni les trophées obtenus.</p>

<p>La participation au développement et aux tests de mes extensions est volontaire. Je ne prévois ni de vendre mes mods, ni de faire payer leur activation, ni de proposer un abonnement ou des avantages en échange de dons. La publication d’une extension tierce au nom du projet nécessite l’accord distinct de l’auteur de Reclassified.</p>
</details>

---

<sub>[↑ Retour aux paramètres du joueur](README.md#paramètres-du-joueur) · [Tous les guides](README.md) · [Obtenir de l’aide](../SUPPORT.md#diagnostic-par-symptôme)</sub>
