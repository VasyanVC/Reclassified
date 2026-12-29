# Profils, sauvegardes et trophées

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Profiles.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Profiles.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Profiles.md) **[<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](Profiles.md)** [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Profiles.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Profiles.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Profiles.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Profiles.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#premiers-pas) › [Tous les guides](README.md) › [🎛️ Paramètres du joueur](README.md#paramètres-du-joueur)</sub>

<sub>Ces étapes couvrent les transferts de profils <picture><img src="../../../docs/windows-mini.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Windows. Les futurs plans de plate-forme n'impliquent pas que les sauvegardes se transféreront entre les plates-formes. · [Plans des futures plates-formes](ROADMAP.md#ordre-des-portages)</sub>

> [!WARNING]
> **Des progrès manquants ?** Vérifiez le joueur sélectionné et le titre ID avant de réinitialiser, supprimer ou importer quoi que ce soit. Gardez votre dernière sauvegarde de travail séparée. Ne jamais l'écraser pour reproduire un bug.

[Reprendre la configuration](#reprendre-la-configuration-du-profil) · [Changer les versions](Installation.md#mises-à-jour) · [Transférer un profil vers un autre PC](#transférer-un-profil-vers-un-autre-pc) · [Vérifier un transfert](#vérifier-le-transfert) · [Comparer les options de réinitialisation](#avant-la-réinitialisation) · [Signaler une progression manquante](#progression-manquante)

[Entraînement hors ligne](#entraînement-hors-ligne-et-résultats-locaux) · [Trophées locaux](#trophées-locaux) · [Statistiques](PLAYER.md#comprendre-les-statistiques-manquantes)

## Reprendre la configuration du profil

Lors du [premier lancement](Installation.md#premier-lancement), saisissez un surnom et sélectionnez Suivant. Après que le lanceur enregistre le nom, il peut reprendre la configuration à partir de la dernière étape enregistrée. Vérifiez quel profil est actif avant de continuer.

**Vous voyez un nom de profil générique ?** Un joueur plus âgé peut avoir enregistré des progrès sans surnom. Le lanceur affiche le ID en ligne existant si celui-ci est disponible. Sinon, il affiche Profil dans la langue sélectionnée. Changer la langue ou le portrait laisse le nom enregistré seul. Vérifiez votre temps de jeu et les trophées avant de choisir un surnom.

| Situation actuelle | Marche à suivre |
| --- | --- |
| Création de votre premier joueur | Remplissez les étapes pour ce profil. Il n'y a pas de joueur précédent à revenir. |
| Création d'un autre lecteur | Dactylographier un nom à lui seul ne crée pas de profil. Sélectionnez Suivant pour l'enregistrer. Pour quitter l'installation, choisissez Annuler. Continuer vous ramène à l'installation. Après deux secondes, Stop devient disponible. Il rejette le profil inachevé. Vérifiez quel joueur est actif à votre retour. |
| Retour vers le HUD depuis la configuration du jeu | Fermez d'abord la liste linguistique ou la base de données. Une fois l'étape prête, sélectionnez Retour pour revenir au HUD. Si un changement est encore enregistré, attendez le résultat avant de revenir en arrière. |
| Ne sait pas si l'importation est terminée | Vérifiez le joueur sélectionné et la liste des profils avant d'importer à nouveau. Importer le même ZIP deux fois peut créer une seconde copie. |
| Le lanceur n'a pas pu confirmer une sélection de fichiers | Restez sur la même marche. Vérifiez l'édition, la langue et l'état après la mise à jour. Si les fichiers manquent, reconnectez le lecteur ou sélectionnez-les à nouveau. Si les paramètres corrects sont déjà là, continuez. · [édition, langue et statut](Installation.md#5-vérifier-et-jouer) |
| Un réglage n'a pas été enregistré | Vérifiez le profil sélectionné, essayez de nouveau Enregistrer et vérifiez la valeur après la réouverture du lanceur. Si l'erreur retourne, signalez-la sans joindre votre profil. · [le rapporter](../SUPPORT.md#diagnostic-par-symptôme) |
| Mon surnom n'a pas sauvé | Gardez le profil actuel. Si l'éditeur affiche une erreur, vérifiez le joueur sélectionné et le nom affiché après la réouverture du lanceur. Si d'autres changements de profil échouent également, vérifiez que l'[installation interne](Installation.md#premier-lancement) inclut l'interpréteur <picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python et les scripts de support. Ne pas réinitialiser le profil pour corriger un renommé échoué. |

## De quels fichiers ai-je besoin ?

| Objet | Comment le déplacer | À quoi s'attendre |
| --- | --- | --- |
| Joueur local | Exporter le profil sélectionné en tant que ZIP privé | L'exportation peut inclure des sauvegardes, paramètres, presets HUD, temps de jeu, statistiques et trophées locaux. |
| Jeu et mise à jour optionnelle | Préparez [votre édition](Setup.md) séparément | Correspondez au titre ID et à la version utilisée sur le PC original. Un jeu ZIP et un profil ZIP ont des finalités différentes. |
| Logiciel système <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita | Utiliser la [configuration du jeu](Installation.md#4-configurer-le-logiciel-système) sur la destination | Le profil n'inclut pas l'installateur de firmware. |
| Préparation des graphiques | Vérifier que les shaders sont prêts sur le PC de destination | Un pilote ou une édition graphique modifié peut nécessiter une mise à jour du cache. |

<details><summary>💾 L'importation d'un profil reprendra-t-elle le moment exact où je l'ai exporté?</summary>

Un profil ZIP est une sauvegarde de données stockées. Il ne capture pas le jeu en cours d'exécution. Comparez le dernier point de contrôle enregistré avec le point de contrôle sur la destination PC. La dernière scène que vous avez vue est peut-être plus tard.

| Ce dont vous vous souvenez | À comparer |
| --- | --- |
| Une scène que vous avez atteinte | Le dernier point de contrôle que tu connais a été sauvé. |
| Une notification de trophée | L'entrée dans la [liste des trophées locaux](#trophées-locaux) du même joueur |
| Un changement de HUD | Le préréglage enregistré pour le même mode et la même scène |

Si un point de contrôle précédemment enregistré est manquant, protéger le profil original avant de continuer. Ne rejouez pas une mission pour prouver la perte. · [protéger le profil d'origine](#progression-manquante)

</details>

## Transférer un profil vers un autre PC

**Ce qu'on a testé.** Sur un PC, le lanceur a exporté un profil de test, a refusé d'écraser le ZIP, l'a importé comme un joueur distinct et a conservé ce joueur sélectionné après un redémarrage. Lorsque vous vous déplacez vers un autre PC, comparez vos sauvegardes et trophées avant de retirer le profil original. · [comparez vos épargnes et trophées](#vérifier-le-transfert)

### Sur le PC d’origine

1. Finissez la session en cours et retournez au lanceur. Confirmez le joueur sélectionné, le titre ID et la version du jeu.
2. Notez qu'une sauvegarde vous pouvez reconnaître, un préréglage HUD et le nombre de trophées gagnés. Gardez les notes privées.
3. Exporter le profil actif vers un nouveau ZIP. Le lanceur suggère un nom de fichier horodaté. Si ce nom de fichier est déjà utilisé, choisissez un autre nom. Gardez les exportations de chaque joueur séparément. Gardez une copie loin de la bibliothèque de destination.
4. Traiter les archives comme des données personnelles. Il n'est pas chiffré et peut inclure le nom du joueur. Transférez-le en privé. Ne le téléchargez pas sur <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Issues, Discussions ou Actions.

### Sur le PC de destination

1. Confirmez les exigences de [<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](Installation.md#configuration). Préparez l'édition de jeu correspondante, patch si utilisé et le logiciel système. Si la destination a déjà progressé, sauvegardez d'abord ces profils.
2. Vérifiez le ZIP transféré si vous avez l'original. Importez votre propre profil non modifié ZIP à travers les contrôles de profil. Configuration du jeu gère les paquets de jeu séparément. · [Vérifier l’archive ZIP transférée](#vérifier-larchive-zip-avant-limportation)
3. Vérifiez que le profil importé est sélectionné. Confirmez l'édition avant d'appuyer sur Play et terminez toute préparation en attente.

**Un numéro après le nom est normal.** Chaque importation crée un joueur distinct. Par exemple, un profil plus ancien sans surnom sauvegardé est listé comme Par défaut dans l'archive et peut apparaître comme Par défaut (2) après l'importation. Votre profil original conserve son nom et ses progrès. · `Default`

### Vérifier l’archive ZIP avant l’importation

<details>
<summary>Le fichier a-t-il changé entre les PC? Comparez les deux copies sans les ouvrir.</summary>

Comparez l'exportation originale avec la copie que vous avez transférée. Deux exportations distinctes peuvent différer même lorsque le joueur n'a pas fait de progrès.

1. Sur la PC originale, ouvrez la <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell dans le dossier contenant l'exportation. Remplacez la `Profile.zip` par le nom de fichier réel.
2. Exécutez la même commande sur la destination PC dans le dossier contenant la copie transférée.
3. Comparer les résultats complets en privé. La commande lit le fichier sans l'extraire ou l'envoyer n'importe où.

```powershell
(Get-FileHash -LiteralPath '.\Profile.zip' -Algorithm SHA256 -ErrorAction Stop).Hash
```

| Résultat | Prochaine étape |
| --- | --- |
| Les deux valeurs correspondent | Le contenu du fichier correspond. Confirmez que vous avez choisi l'exportation du bon joueur, puis vérifiez les progrès importés. · [vérifier les progrès importés](#vérifier-le-transfert) |
| Les valeurs diffèrent | Arrêtez avant d'importer. Conservez l'original et copiez-le à nouveau sous un nouveau nom. Comparez la nouvelle copie avec l'original. |
| Aucun résultat ou erreur | Vérifiez le nom et le dossier du fichier et attendez que le transfert soit terminé. Un résultat manquant ne vous dit rien sur l'intégrité du fichier. |

Une correspondance ne peut pas vous dire si l'exportation originale était complète ou provenait d'une source de confiance. Si le lanceur rejette une copie correspondante, vérifiez les exigences d'archive. Dans un rapport, la part n'a été qu'apparie, différait ou n'a pas été vérifiée. Gardez le ZIP, noms de fichiers, chemins et hachages privés. · [vérifier les besoins en archives](#si-larchive-est-rejetée)

</details>

## Vérifier le transfert

Utilisez le PC d'origine comme référence. Gardez-le intact jusqu'à ce que tous les contrôles pertinents passent.

| Vérifier | Comparer | Si quelque chose diffère |
| --- | --- | --- |
| Identité | Joueur actif et titre ID | Sélectionnez le profil attendu avant de modifier les fichiers. |
| Progrès accomplis | Une sauvegarde ou un point de contrôle familier | Arrêtez avant de créer une sauvegarde de remplacement. Vérifiez l'édition et la version originales. |
| Mise en page | Votre préréglage HUD enregistré dans le même mode | Comparez le même mode et la même scène dans l'[éditeur HUD](PLAYER.md#éditeur-hud). |
| Trophées | Nombre de gains et une entrée connue | Vérifiez la qualité et les filtres d'état. Les enregistrements locaux appartiennent au joueur sélectionné. |
| Préférences | Volume, mode d'affichage et une liaison d'entrée | Vérifiez l'appareil sélectionné et si le changement a été enregistré. |

### Si l'archive est rejetée

Le manifeste enregistre la version format, le titre ID, le nom du profil, les tailles et les hachages <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. L'importateur vérifie les dossiers requis et rejette les entrées dupliquées ou inattendues. Les contrôleurs ne peuvent établir qui a créé une archive.

Gardez la copie rejetée séparée. Comparez-le avec le ZIP original avant d'exporter à nouveau. Si les deux copies correspondent et que le lecteur original a encore les progrès attendus, faites une nouvelle exportation sous un nom différent. Laissez le manifeste intact. Enregistrez la première erreur dans vos propres mots si l'échec persiste. · [Comparer avec l’archive ZIP d’origine](#vérifier-larchive-zip-avant-limportation)

## Avant la réinitialisation

| Décision | Portée | Que faire d'abord |
| --- | --- | --- |
| Restaurer un réglage | Le panneau de paramètres sélectionné | Utilisez ceci pour les modifications graphiques, audio ou d'entrée. Enregistrez la valeur actuelle. |
| Effacer les progrès | Enregistre, trophées locaux, temps de jeu, compteurs et instantanés de modification | Exportez d'abord le lecteur actif. Les préférences des lanceurs et les mises en page HUD restent séparées. |
| Supprimer un profil | Tout le joueur local sélectionné | Vérifier une sauvegarde indépendante. Le lanceur nécessite un autre profil avant que le dernier puisse être supprimé. |

Les exportations antérieures sont des fichiers séparés. Une réinitialisation de progression ne les mettra pas à jour. Gardez la copie faite avant la réinitialisation.

## Progression manquante

**Pause avant la prochaine écriture.** Si le jeu est encore en train de sauver, laissez-le finir. Conserver le PC original et toute exportation antérieure intacte. Sautez toute vérification qui pourrait remplacer les données.

| Qu'est-ce qui ne va pas | Vérifier sans créer de nouvelle sauvegarde |
| --- | --- |
| Un point de contrôle semble plus vieux | Comparez le joueur sélectionné, le titre ID et la version du jeu avec votre dernière session. Évitez de commencer un nouveau jeu dans cette fente. |
| Un transfert arrêté | Conserver le ZIP rejeté inchangé. Notez si l'échec s'est produit avant ou après la sélection du joueur. Examiner la liste de contrôle pour le transfert. · [Consulter la liste de contrôle du transfert](#vérifier-le-transfert) |
| Le nombre de trophées diffère | Effacer les filtres de grade et d'état. Comparez le total gagné avec le nombre visible dans la liste. Consultez les trophées locaux. · [Examiner les trophées locaux](#trophées-locaux) |
| Une mise en page HUD modifiée | Vérifiez le profil, nommé préréglage et mode de jeu. Si une sauvegarde a été interrompue, rouvrez l'éditeur et vérifiez le nom, les favoris et l'emplacement du panneau avant d'écraser quoi que ce soit. · [Nommé preset](PLAYER.md#éditeur-du-hud-favoris-et-préréglages) |

[Rechercher les signalements ouverts](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aprogress+sort%3Aupdated-desc) · [Signaler un problème de sauvegarde ou de profil](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml)

<details><summary>Exemple de rapport qui n'a pas besoin de pièces jointes</summary>

> Après avoir importé un profil sur un second PC, le même point de contrôle apparaît sur les deux machines. L'original montre 12 trophées gagnés et le joueur importé montre 9 avec les deux filtres nettoyés. J'ai arrêté avant de commencer une autre session. L'exportation originale est intacte.

Inclure seulement ce que vous avez déjà observé. Un rapport ne peut pas restaurer une sauvegarde.

</details>

Un horodatage blanc peut signifier qu'aucun temps n'a été enregistré. Les sauvegardes plus anciennes peuvent précéder un compteur. Lisez les statistiques manquantes avant de conclure qu'un dossier a disparu. · [Lisez à propos des statistiques manquantes](PLAYER.md#comprendre-les-statistiques-manquantes)

Pour une question, utilisez [Q&A](https://github.com/VasyanVC/Reclassified/discussions/categories/q-a) quand disponible.

Inclure la version du lanceur, le titre ID, la version du jeu, la dernière étape réussie et le type d'enregistrement affecté. Laissez les noms des joueurs, les chemins privés, les exportations, les sauvegardes, les clés et les journaux complets.

[Guide de la communauté](Community.md) · [Guide de signalement](Reports.md) · [Retour au fichier README](../README.md#premiers-pas)

## Trouver des fichiers dans la base de données

Ouvrir la configuration du jeu → Base de données pour localiser les fichiers d'une édition installée. Choisissez Afficher pour un fichier ou Ouvrir pour un dossier.

Dans une petite fenêtre, les boutons d'édition et la section relient chaque défilement horizontalement. Utilisez les barres de défilement ou appuyez sur Tab et Maj + Tab pour se déplacer entre les commandes. La section surlignée suit le dossier ou le fichier focalisé.

## Progression et trophées

### Entraînement hors ligne et résultats locaux

**La pratique nécessite la mise à jour du jeu 1.02.** Dans Cheats, activez au moins un modificateur de combat et sélectionnez Play. La pratique utilise une sauvegarde temporaire et des dossiers de trophée séparés. Éteignez chaque modificateur de combat avant de revenir au jeu normal. Sauter les coulisses seules laisse le jeu normal actif.

Les modifications directes à votre niveau, accès à la mission, étoiles, scores, temps ou trophées persistent dans le profil sélectionné. Exportez votre profil avant d'éditer les enregistrements. Un trophée local reflète le profil actuel et n'établit pas qu'une playthrough n'était pas modifiée.

### Trophées locaux

Une carte trophée montrant 3 / 5 a besoin de deux étapes supplémentaires. Vérifiez la serrure pour voir si elle a été gagnée. Platinum suit les 33 autres trophées. La flèche sous un trophée verrouillé ouvre son guide.

Le lanceur lit le catalogue des trophées pour l'édition montrée dans la configuration du jeu. Le progrès appartient au profil actif. Si la liste semble erronée, confirmez l'édition et la langue et vérifiez le profil avant de signaler un trophée manquant. · [confirmer l'édition et la langue](Installation.md#5-vérifier-et-jouer)

[<picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege](https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies) · [<picture><img src="../../../docs/marks/trophy.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Trophies de PlayStation](https://www.playstationtrophies.org/game/call-of-duty-black-ops-declassified/guide/)

Les 34 trophées <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita comprennent 18 bronze, 11 argent, quatre or et un platine. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified conserve un enregistrement séparé pour chaque joueur local. Ouvrir les trophées, filtrer par grade ou statut gagné, puis sélectionner une entrée pour ses exigences. Une notification apparaît dans le langage de l'interface. Lorsqu'un horodatage est disponible, le lanceur l'affiche dans votre fuseau horaire <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.

Pour vérifier la progression après un transfert, passez au profil importé et effacez les deux filtres. Un rendez-vous manquant reste vide. Les enregistrements édités manuellement peuvent affecter la liste. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified ne soumet pas ces enregistrements à <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Network.

## Référence du lanceur

<details open><summary><strong>🏆 Lecture de l'avancement des trophées et comparaison des sessions</strong></summary>

#### Progression et guides des trophées

<p>La liste « Trophées » compte 34 trophées. Ouvrez le compteur pour choisir un grade. Les filtres « Verrouillés » et « Obtenus » modifient la liste sans effacer de données.</p>

<p>Le compteur de la fiche indique votre progression vers l’objectif. Par exemple, à 3 / 5, il reste deux étapes. Le cadenas indique si vous avez obtenu le trophée. Le trophée de platine tient compte des 33 autres trophées.</p>

<p>La flèche sous la coupe ouvre le guide du trophée verrouillé. Elle disparaît dès que vous obtenez le trophée. « Guides » ouvre la liste complète. Dans la superposition, cette liste s’ouvre sur <a href="https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies"><picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege</a>.</p>

<p><strong>Il manque un prix ?</strong> Faites défiler les cartes. Passez par le compteur de grades et sélectionnez la première ligne pour afficher toutes les grades. Cliquez à nouveau sur le filtre d'état actif pour l'effacer. Changer de filtre renvoie la liste en haut.</p>

#### En cas de résultats différents

<p>Des affectations ou des trophées manquent ? Vérifiez le pseudo, la région du jeu et la disposition active. Sauvegardez le profil séparément avant toute importation ou réinitialisation. Une réinitialisation peut modifier des données utiles au diagnostic.</p>

<p>Si le jeu bégaie, rejouez la même scène après avoir préparé des shaders. Notez la résolution, le capuchon FPS et quand le bégaiement se produit. Vérifiez si cela n'arrive que la première fois ou sur chaque passe. Si vous êtes sûr, vérifiez si le problème se reproduit après le redémarrage. Dans votre <a href="Reports.md#informations-à-fournir">rapport de bogue</a>, incluez la version du lanceur, le titre ID, la version du jeu, les étapes, le résultat attendu et ce qui s'est passé. Laissez les sauvegardes, les archives de profil et les fichiers de jeu.</p>
</details>

<details open><summary><strong>💾 Exportations, réinitialisations et statistiques</strong></summary>

#### Profils, archives et réinitialisation

<p><strong>Profil actif.</strong> Choisissez parmi 27 avatars. Vérifiez le nom du joueur et le portrait dans le lanceur et superposition. Quitter le jeu avant de changer de profil. Les commandes, l'image, l'audio, les mises en page HUD, les résultats et les sauvegardes appartiennent au profil sélectionné. Les profils sur le même PC peuvent utiliser des fichiers de jeu préparés partagés.</p>

<p><a href="#reprendre-la-configuration-du-profil">Reprendre l'installation</a>. Lors de l'ajout d'un autre profil, sélectionnez Suivant pour enregistrer le nom. Si la configuration est interrompue après cela, le lanceur reprend à la dernière étape enregistrée. Sélectionnez Annuler, puis choisissez Continuer à reprendre la configuration ou arrêter de jeter le profil inachevé. Après avoir importé un profil, vérifiez la liste des lecteurs avant d'ouvrir à nouveau la même archive.</p>

<p><strong>Exportation et importation.</strong> Exporter crée un profil ZIP. Choisissez un nouveau nom de fichier. Les archives existantes sont laissées intactes. Il peut contenir des préférences personnelles, le nom et le progrès. Gardez-le comme une sauvegarde privée. Vérifiez la source d'une archive avant d'importer et vérifiez que vos sauvegardes et vos préréglages sont toujours disponibles.</p>

<p><strong>Réinitialiser et supprimer.</strong> La réinitialisation de la progression concerne les résultats et les trophées. Réinitialisez les paramètres individuels dans leurs menus respectifs. La suppression efface tout le profil sélectionné. Créez un autre profil avant de supprimer le dernier.</p>

#### Contenu d’une archive de profil

<p><strong>Sélection de fichiers.</strong> L’exportation regroupe les fichiers transférables prévus par le format du profil. Ils peuvent inclure les sauvegardes, les trophées locaux, les paramètres, les préréglages du HUD et les statistiques. L’archive ne contient ni la bibliothèque du jeu ni le programme d’installation du logiciel système.</p>

<p><strong>Vérifications à l’importation.</strong> L’archive ZIP contient un manifeste indiquant la version du format, l’identifiant du titre, le nom du profil, les tailles des fichiers et leurs empreintes <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a>. L’importation vérifie la structure, la présence des entrées requises et la concordance avec le manifeste. Les entrées en double ou inattendues sont refusées.</p>

<p><strong>Confidentialité des archives.</strong> Les empreintes permettent de détecter des écarts par rapport au manifeste. Elles n’authentifient pas l’auteur et ne masquent pas le contenu. L’archive ZIP exportée n’est pas chiffrée. Avant de transférer un profil, vérifiez qui a accès au dossier de destination et à ses sauvegardes.</p>

#### Effets de la réinitialisation de la progression

<p><strong>Données concernées.</strong> Une réinitialisation affecte les sauvegardes, les dossiers trophées, les clichés de triche locaux, le temps de jeu et les compteurs de combat pour le profil actif. Confirmez d'abord le joueur sélectionné.</p>

<p><strong>Données conservées.</strong> La réinitialisation de la progression préserve la configuration du lanceur et les fichiers de disposition du HUD. Pour rétablir les graphismes, le son ou les commandes, ouvrez le panneau de réglages correspondant.</p>

<p><strong>Données restantes.</strong> La réinitialisation peut déplacer les anciennes données dans un dossier de sauvegarde interne au profil. Elle ne garantit pas l’effacement sécurisé des données sur le disque. Les archives exportées séparément restent également aux emplacements choisis.</p>

#### Temps de jeu et statistiques

<p><strong>Historique des lancements.</strong> Le lanceur indique le temps de jeu total ainsi que le premier et le dernier lancement enregistrés. Le temps passé à jouer sur un autre appareil ou avant le début du suivi peut ne pas être comptabilisé.</p>

<p><strong>Totaux cumulés.</strong> Les statistiques de combat regroupent les événements enregistrés dans les différents modes, dont les éliminations, les tirs à la tête, l’utilisation de l’équipement et les déplacements. Le détail et le total peuvent concerner les mêmes événements. Ne les additionnez pas.</p>

<p><strong>Limites.</strong> Certaines valeurs nécessitent de nouveaux événements en jeu. Les anciennes sauvegardes ne contiennent pas toujours les compteurs nécessaires pour reconstituer tout l’historique. La réinitialisation ou la modification des résultats peut fausser les comparaisons.</p>
</details>

<details open><summary><strong>📅 Dates du trophée et guides externes</strong></summary>

#### Collection et état des trophées

<p>La notification affiche votre raccourci de superposition actuel sur la droite. Utilisez-le pour ouvrir le panneau, puis sélectionnez Trophies pour examiner le prix.</p>

<p><strong>Collection.</strong> Ouvrez « Trophées » dans le profil actif. Filtrez les trophées par état et par grade. Si une entrée semble manquer, vérifiez d’abord les filtres et le profil.</p>

<p><strong>Données locales.</strong> L’état de déverrouillage et les horodatages correspondent au profil actif. Les codes de triche peuvent modifier la liste. Un trophée local ne prouve pas que le jeu a été terminé sans modifications et ne se synchronise pas avec un compte officiel.</p>

<p>Dans votre profil, dépliez la fiche « Trophées » et sélectionnez « Tous les trophées » sous le bilan par grade. Le nombre orange à droite indique l’objectif. Le nombre de gauche devient orange quand vous l’atteignez.</p>

#### Comprendre les dates d’obtention des trophées et le temps de jeu

<p><strong>Quand tu as gagné un trophée.</strong> Les dates et heures utilisent votre fuseau horaire <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows et la langue que vous avez sélectionnée dans le lanceur. Si vous changez de fuseau horaire, un trophée gagné vers minuit peut montrer une date différente.</p>

<p><strong>Dates manquantes.</strong> Si l’horodatage est absent ou invalide, le champ de date reste vide. Le lanceur n’y inscrit ni la date du jour, ni celle de l’importation du profil, ni celle de la publication d’un guide. Un trophée peut apparaître comme obtenu sans date précise.</p>

<p><strong>Durée.</strong> Le compteur affiche les secondes pendant la première minute, puis les minutes et les secondes. À partir d’une heure, il affiche les heures et les minutes entières. Un tiret indique l’absence de valeur valide. L’intervalle entre le premier et le dernier lancement inclut les pauses et ne mesure pas le temps de jeu.</p>

<p><strong>Utilisation d’un guide.</strong> Comparez le nom du trophée et sa condition d’obtention avec la fiche du lanceur. Si le guide concerne une console, repérez l’action indiquée et cherchez la touche correspondante dans « Commandes ». Un lien rompu ne change pas l’état local du trophée.</p>

#### Liens vers les trophées et guides externes

<p><strong>Des guides de trophées.</strong> Dans le lanceur, des liens russes ouvrent <a href="https://stratege.ru/vita/games/call_of_duty_black_ops_declassified/trophies"><picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege</a>. Les sept autres langues ouvrent le guide anglais sur <a href="https://www.playstationtrophies.org/game/call-of-duty-black-ops-declassified/guide/"><picture><img src="../../../docs/marks/trophy.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStationTrophies</a>. Si le guide s'ouvre en haut, recherchez le nom du trophée anglais. La superposition en jeu se connecte à <picture><img src="../../../docs/marks/stratege.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Stratege dans toutes les langues.</p>

<p><strong>Conditions de publication des liens.</strong> Ces liens sont fournis à titre informatif. L’<a href="https://github.com/VasyanVC">auteur de <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> n’a conclu aucun accord promotionnel avec ces sites, ne perçoit aucune commission de recommandation et ne représente pas leurs exploitants.</p>

<p><strong>Ce que le lien inclut.</strong> Le lanceur ouvre l’adresse dans votre navigateur par défaut uniquement à votre demande. Le lien peut désigner un trophée précis. Il ne contient ni votre pseudonyme, ni l’état de déverrouillage, ni l’horodatage, ni vos sauvegardes ni vos statistiques. Vous pouvez consulter vos trophées locaux sans ouvrir un site de guides.</p>

<p><strong>Règles des sites externes.</strong> Lorsque vous ouvrez le lien, le navigateur se connecte au site choisi. Son exploitant définit les conditions d’utilisation, le traitement des requêtes et les règles relatives aux cookies. Les auteurs des guides et les autres titulaires de droits conservent leurs droits sur les contenus. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified ne contrôle ni les publications, ni la publicité, ni la disponibilité du site, ni l’exactitude des conseils.</p>
</details>

<details open><summary><strong>🎯 Pratique, progrès et mods prévus</strong></summary>

#### Codes de triche, entraînement et modification de la progression

<p><strong>Jeu.</strong> Sur 1.02, activez un modificateur de combat dans Cheats et sélectionnez Play pour commencer à pratiquer avec une sauvegarde temporaire et des trophées séparés. Les progrès de cette session ne sont pas transférés à votre sauvegarde principale. Sauter des coulisses à elle seule ne commence pas une séance de pratique.</p>

<p><strong>Résultats.</strong> Le niveau, les missions accessibles, les étoiles, les scores, les temps et les trophées sont enregistrés dans le profil sélectionné. Vérifiez le profil actif avant de confirmer. Utilisez un profil distinct pour vos essais.</p>

<p><strong>Réinitialiser un résultat.</strong> Si les valeurs précédentes ont été enregistrées avant l’activation, la réinitialisation les rétablit. Sans instantané, le résultat sélectionné peut revenir à sa valeur par défaut. La restauration d’un instantané peut remplacer un résultat plus récent. Exportez d’abord une copie de sauvegarde.</p>

<p><strong>Entraînement.</strong> Si vous activez « Toujours proposer l’entraînement », le jeu vous propose de vous entraîner chaque fois que vous ouvrez le menu concerné. Désactivez cette option pour rétablir le comportement habituel. Vous pouvez refaire l’entraînement sans réinitialiser votre profil.</p>

#### Comment les modificateurs locaux sont appliqués

<p>Sans recul ni dispersion. À l’entraînement hors ligne, utilisez la superposition pour activer ou désactiver le recul et la dispersion au tir à la hanche ou en visant.</p>

<p><strong>Opérations.</strong> Les alliés invulnérables sont destinés à protéger les alliés contre les dommages ordinaires. Son effet au combat doit encore être vérifié. Les événements scriptés peuvent supprimer les caractères. Sauter des vidéos s'applique aux dix vidéos Operations. Les séquences du jeu et les résultats de la mission restent visibles.</p>

<p><strong>Options à activer ou à désactiver.</strong> Le lanceur enregistre les valeurs des modificateurs de jeu dans les paramètres du profil. Au lancement, l’environnement d’exécution les applique pour changer le comportement du jeu. L’effet peut varier selon le mode et selon que la scène fait appel ou non à la mécanique concernée.</p>

<p><strong>Retour à un jeu normal.</strong> Exécutez la pratique et éteignez tous les modificateurs de combat, y compris les alliés invulnérables, avant de sélectionner Play à nouveau. Les modifications directes aux enregistrements de profil persistent. Examiner les résultats et restaurer les dossiers individuels ou utiliser une exportation antérieure au besoin. Les opérations de profil ne visent pas à modifier les dossiers officiels des services en ligne.</p>

#### Modifications et optimisation

<p><strong>Disponible aujourd’hui.</strong> Les réglages graphiques, l’éditeur du HUD et les modificateurs de jeu intégrés fonctionnent indépendamment du futur menu « Modifications ». Sélectionnez un profil et ouvrez les réglages correspondants. Ce menu ne permet pas encore d’installer des extensions tierces.</p>

<p><strong>Effets des paramètres.</strong> Les paramètres du profil déterminent comment l’environnement d’exécution traite les images et positionne le HUD. La préparation des shaders crée un cache local. Pour modifier le gamma, l’échelle du HUD ou l’anticrénelage, le lanceur n’a pas besoin d’écraser les fichiers du jeu que vous avez fournis.</p>

<p><strong>Mods prévus par l’auteur.</strong> Je compte proposer mes mods gratuitement, sans contribution obligatoire. Je prévois de stocker les extensions séparément et d’appliquer les modifications au lancement tout en préservant les fichiers d’origine fournis par l’utilisateur. Je documenterai les formats des paquets, les étapes d’activation et les versions compatibles avant la publication.</p>

<p>Les idées pour les mods incluent de nouveaux modes de campagne et des scénarios de réduction améliorés. La sélection finale est toujours ouverte. Nous prévoyons développer des mods aux côtés des ports <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux et <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android. <a href="ROADMAP.md#ordre-des-portages">Phases de développement</a></p>

<p><strong>Compatibilité et progression.</strong> Les gains de performances varient selon la scène, le matériel et le pilote. Sauvegardez votre profil avant tout essai. Désactiver un réglage n’annule ni les résultats enregistrés, ni les modifications des sauvegardes, ni les trophées obtenus.</p>

<p>La participation au développement et aux tests de mes extensions est volontaire. Je ne prévois ni de vendre mes mods, ni de faire payer leur activation, ni de proposer un abonnement ou des avantages en échange de dons. La publication d’une extension tierce au nom du projet nécessite l’accord distinct de l’auteur de Reclassified.</p>
</details>

---

<sub>[↑ Retour aux paramètres du joueur](README.md#paramètres-du-joueur) · [Tous les guides](README.md) · [Obtenir de l’aide](../SUPPORT.md#diagnostic-par-symptôme)</sub>
