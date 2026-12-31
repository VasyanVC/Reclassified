# Guide des éditions

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Choisir une langue</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Editions.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Editions.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Editions.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Editions.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Editions.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Editions.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Editions.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Editions.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#premiers-pas"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Tous les guides</a> › <a href="README.md#premier-lancement">🎮 Premier lancement</a></sub></p>

**La version 0.0.2 est en développement. La dernière version disponible pour Windows x64 est la 0.0.1.**<br>
🛠️ [Code source et compilation](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Rubriques associées du lanceur</strong></summary>

Ouvrez les informations du lanceur et choisissez une rubrique ou consultez le même contenu ici en suivant les liens ci-dessous.

- 📦 **<a href="../../../docs/guide/fr.md#03-configuration-et-lancement">03 Configuration et lancement</a>** — <a href="../../../docs/guide/fr.md#votre-jeu-et-le-logiciel-système">Votre jeu et le logiciel système</a> · <a href="../../../docs/guide/fr.md#configuration-du-jeu-et-vérification-des-versions">Configuration du jeu et vérification des versions</a> · <a href="../../../docs/guide/fr.md#langue-du-lanceur-langue-du-jeu-et-région">Langue du lanceur, langue du jeu et région</a>

</details>

Relevez l’identifiant du titre sur votre carte de jeu ou dans les métadonnées de l’application. Partez de votre propre exemplaire du jeu d’origine en version 1.00, acheté légalement. Pour passer à la version 1.02, ajoutez la mise à jour portant le même identifiant de titre. Elle est indispensable pour l’[entraînement hors ligne](Profiles.md#entraînement-hors-ligne-et-résultats-locaux). Les deux versions nécessitent [le logiciel système officiel et non modifié de la <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita](Installation.md#4-configurer-le-logiciel-système). Le projet vise la version 3.74 ou ultérieure. Cette version du lanceur n’accepte que la 3.74.

> 💡 **La version 1.02 est déjà installée ?** Si vous importez à nouveau `app0`, la mise à jour associée à cet identifiant de titre reste installée. Pour essayer la version 1.00 séparément, décompressez l’archive ZIP dans un nouveau dossier vide et importez-y uniquement `app0`. Conservez votre bibliothèque d’origine intacte.

> 📂 Dans la version 0.0.2, choisissez Dossier dans la configuration du jeu et sélectionnez le dossier parent d’une seule édition. Le lanceur lit les fichiers `sce_sys/param.sfo` des sous-dossiers pour identifier le jeu, la mise à jour, la région et les versions. Pour la version 1.00, le jeu de base suffit.

[PCSB00232](#pcsb00232) · [PCSE00097](#pcse00097) · [PCSB00213](#pcsb00213) · [PCSG00135](#pcsg00135)

[Commencer par la liste de contrôle de la version exacte](Setup.md) · [Pourquoi l’environnement d’exécution change](TECHNOLOGY.md#schéma-de-lancement)

## Trouver une langue de jeu

Choisissez une langue, vérifiez l’identifiant du titre sur votre exemplaire et ouvrez la liste de contrôle de votre version. Le correctif doit correspondre au jeu de base, même si deux éditions proposent la même langue.

| Langues du jeu | Identifiant du titre | Configuration par version |
| --- | --- | --- |
| <kbd><picture><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Anglais</kbd> <kbd><picture><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Français</kbd> <kbd><picture><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Allemand</kbd> <kbd><picture><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Italien</kbd> <kbd><picture><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Espagnol</kbd> | [PCSB00213](#pcsb00213) | [1.00](Setup.md#pcsb00213-100) · [1.02](Setup.md#pcsb00213-102) |
| <kbd><picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Anglais</kbd> | [PCSE00097](#pcse00097) | [1.00](Setup.md#pcse00097-100) · [1.02](Setup.md#pcse00097-102) |
| <kbd><picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japonais</kbd> | [PCSG00135](#pcsg00135) | [1.00](Setup.md#pcsg00135-100) · [1.02](Setup.md#pcsg00135-102) |
| <kbd><picture><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Polonais</kbd> <kbd><picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russe</kbd> | [PCSB00232](#pcsb00232) | [1.00](Setup.md#pcsb00232-100) · [1.02](Setup.md#pcsb00232-102) |

### Quel paramètre de langue modifier ?

| Ce que vous voulez changer | Où chercher | À quoi s'attendre |
| --- | --- | --- |
| 🌐 Menus et messages du lanceur | Sélecteur de langue du menu du profil | Ce réglage détermine la langue de l’indication permettant de passer une vidéo et des notifications de trophées locaux. L’[extrait vocal](PLAYER.md#son-et-synchronisation) est en russe dans l’interface russe et en anglais dans les autres langues. |
| 🎮 Menus, dialogues ou vidéos du jeu | **Préparer le jeu** → édition et langue du jeu → Vérifier et appliquer | Les fichiers de votre exemplaire déterminent les langues disponibles. La langue appliquée au jeu s’applique aussi au lanceur et à la superposition. Vous pouvez ensuite modifier la langue de l’interface. |

<details><summary>🌐 Mon édition propose l’anglais. De quelle mise à jour ai-je besoin ?</summary>

Choisissez la mise à jour correspondant à l’identifiant du titre de votre exemplaire. [PCSE00097](#pcse00097) et [PCSB00213](#pcsb00213) proposent toutes deux l’anglais, mais leurs mises à jour ne sont pas interchangeables. [Sauvegardez votre profil](Profiles.md#sur-le-pc-dorigine) avant de changer d’édition.

*Exemple* · Dans « Préparer le jeu », choisissez l’édition <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;américaine et appliquez l’anglais. Passez ensuite le lanceur en allemand. Les menus s’affichent en allemand, tandis que l’extrait vocal et les dialogues de mission sont en anglais. Si les dialogues sont muets, [vérifiez les réglages audio](../SUPPORT.md#son-et-vidéos).

</details>

**Langues du lanceur** · Anglais, russe, allemand, français, espagnol, italien, polonais et japonais.

[Signaler un problème de langue](Feedback.md#signaler-un-problème-de-langue) · [Demander une autre langue](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

## Rechercher dans les relevés de tests

Ouvrez [Compatibility.csv](Compatibility.csv). Recherchez « Anglais » pour trouver les deux éditions proposant cette langue, « 1.02 » pour les éditions mises à jour ou « Opération 1 » pour la mission documentée. Le groupe d’environnements d’exécution identifie l’exécutable utilisé par le paquet. Les éditions portant la mention « Mise à jour partagée » nécessitent toujours le correctif propre à leur région. Le lanceur choisit automatiquement l’exécutable déjà compilé correspondant à l’identifiant du titre et à la version du jeu.

Choisissez une version dans la [liste de contrôle de votre édition](Setup.md#choisir-votre-exemplaire-du-jeu) pour obtenir les liens de signalement adaptés. Pour citer une ligne du tableau, sélectionnez son numéro sur <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub et copiez l’adresse. Indiquez aussi l’identifiant du titre et la version, car l’ordre des lignes peut changer.

## Interpréter les résultats

✅ **Le développeur confirme qu’il est possible de terminer la campagne dans les quatre éditions, en version 1.00 comme en version 1.02.** Le développeur a terminé toutes les missions et les a rejouées sans rencontrer de problème bloquant.

Ces vérifications concernent la version pour <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. L’identifiant du titre désigne une édition du jeu, pas une plateforme hôte compatible. [Consultez l’état des plateformes](Installation.md#plateformes).

[Comparer toutes les éditions et versions](Setup.md#choisir-votre-exemplaire-du-jeu) · [Trouver les signalements par étape de test](Community.md#quelle-étape-de-test-choisir-)

| Mention dans le tableau | Ce qu'un testeur a confirmé |
| --- | --- |
| 📦 **Paquet vérifié** | Le paquet contenait l’exécutable prévu pour cet identifiant de titre et cette version. |
| 🚀 **Lancement et retour vérifiés** | Le lanceur a démarré l’environnement d’exécution attendu, enregistré une session et retrouvé le même profil de test au retour. |
| 🎮 **Opération 1 atteinte** | Un essai distinct a permis de jouer à la première opération avec l’édition indiquée. |

### Tests de lancement

<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Windows x64** · 29 décembre 2026. Le jeu a démarré et le lanceur a retrouvé le même profil de joueur au retour lors de 30 sessions.

- **18** sessions avec choix de la langue, couvrant toutes les langues indiquées en 1.00 et en 1.02
- **8** sessions avec la sélection initiale, une par combinaison d’édition et de version
- **4** sessions d’entraînement hors ligne en 1.02, une par édition

| Identifiant du titre | Langues choisies pour le jeu en 1.00 et en 1.02 | Sélection initiale | Entraînement en 1.02 | Lancements |
| --- | --- | --- | --- | ---: |
| PCSB00232 | <kbd><picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russe</kbd> <kbd><picture><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Polonais</kbd> | Les deux versions | <kbd><picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russe</kbd> | 7 |
| PCSE00097 | <kbd><picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Anglais (États-Unis)</kbd> | Les deux versions | <kbd><picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Anglais (États-Unis)</kbd> | 5 |
| PCSB00213 | <kbd><picture><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Anglais (Royaume-Uni)</kbd> <kbd><picture><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Allemand</kbd> <kbd><picture><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Français</kbd> <kbd><picture><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Italien</kbd> <kbd><picture><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Espagnol</kbd> | Les deux versions | <kbd><picture><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Anglais (Royaume-Uni)</kbd> | 13 |
| PCSG00135 | <kbd><picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japonais</kbd> | Les deux versions | <kbd><picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japonais</kbd> | 5 |

<details>
<summary>🔍 Comment nous avons vérifié chaque lancement</summary>

<sub>Résultats d’une version précédente. Les essais de démarrage de cette version sont consignés séparément.</sub>

Chaque essai utilisait un profil temporaire, une copie préparée de l’édition choisie et le logiciel système officiel 3.74 de la <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita. Le lanceur a détecté l’identifiant du titre, chargé le catalogue de trophées correspondant et préparé les shaders. Il a été rechargé avant la sélection de « Jouer ». Les contrôles ont confirmé que l’environnement d’exécution prévu avait monté la bonne édition, atteint l’image 489 et enregistré une nouvelle session. Le lanceur est revenu au même profil sans redemander la préparation des shaders.

Chaque essai utilisait un dossier de travail distinct, le clavier et la souris. Le son était coupé et la fenêtre du jeu masquée. Nous avons vérifié la langue sélectionnée dans le lanceur et le démarrage du jeu. Ces contrôles ne confirment ni la langue entendue en jeu, ni l’exactitude des sous-titres, ni la qualité visuelle, ni la progression en mission, ni la possibilité de terminer la campagne. Les huit combinaisons utilisant des fichiers déjà préparés, les résultats ne couvrent pas tous les formats d’importation.

</details>

[Comment communiquer un résultat en jeu](Community.md#quelle-étape-de-test-choisir-)

[Tester une autre version de cette édition](Comparison.md) · [Consulter l’historique des tests enregistrés](../CHANGELOG.md)

## PCSB00232

<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russie et <picture><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Pologne · Russe, polonais

| Version du jeu | Fichiers du jeu requis | Étendue des tests |
| --- | --- | --- |
| 1.00 | Jeu de base PCSB00232 | Paquet vérifié. Lancement et retour vérifiés |
| 1.02 | Jeu de base PCSB00232 et correctif PCSB00232 | Paquet vérifié. Lancement et retour vérifiés. Opération 1 atteinte |

Choisissez cette édition pour jouer en russe ou en polonais. Le [test de l’opération 1](../CHANGELOG.md#résultats-des-tests) concerne la version 1.02.

[Préparer cet exemplaire du jeu](Installation.md) · [Mesures de l’espace occupé](Performance.md#stockage-local) · [Signaler un résultat de test](Community.md#modèle-de-signalement)

## PCSE00097

<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;États-Unis · Anglais

| Version du jeu | Fichiers du jeu requis | Étendue des tests |
| --- | --- | --- |
| 1.00 | Jeu de base PCSE00097 | Paquet vérifié. Lancement et retour vérifiés |
| 1.02 | Jeu de base PCSE00097 et correctif PCSE00097 | Paquet vérifié. Lancement et retour vérifiés |

La mise à jour <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;américaine possède son propre environnement d’exécution. Le correctif européen ne peut pas la remplacer.

[Préparer cet exemplaire du jeu](Installation.md) · [Mesures de l’espace occupé](Performance.md#stockage-local) · [Signaler un résultat de test](Community.md#modèle-de-signalement)

## PCSB00213

<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;**Europe** · Anglais, allemand, français, italien, espagnol

| Version du jeu | Fichiers du jeu requis | Étendue des tests |
| --- | --- | --- |
| 1.00 | Jeu de base PCSB00213 | Paquet vérifié. Lancement et retour vérifiés |
| 1.02 | Jeu de base PCSB00213 et correctif PCSB00213 | Paquet vérifié. Lancement et retour vérifiés |

L’autre édition européenne, [PCSB00232](#pcsb00232), utilise des fichiers de langue différents. Conservez les deux installations séparément.

[Préparer cet exemplaire du jeu](Installation.md) · [Mesures de l’espace occupé](Performance.md#stockage-local) · [Signaler un résultat de test](Community.md#modèle-de-signalement)

## PCSG00135

Japon · Japonais

| Version du jeu | Fichiers du jeu requis | Étendue des tests |
| --- | --- | --- |
| 1.00 | Jeu de base PCSG00135 | Paquet vérifié. Lancement et retour vérifiés |
| 1.02 | Jeu de base PCSG00135 et correctif PCSG00135 | Paquet vérifié. Lancement et retour vérifiés |

Le lanceur peut s’afficher en anglais tandis que le jeu reste en japonais. La langue de l’interface ne remplace ni les dialogues ni les vidéos.

[Préparer cet exemplaire du jeu](Installation.md) · [Mesures de l’espace occupé](Performance.md#stockage-local) · [Signaler un résultat de test](Community.md#modèle-de-signalement)

## Changer d’édition

> [!TIP]
> [Sauvegardez le profil actif](Profiles.md#sur-le-pc-dorigine) avant de changer d’édition. Une langue commune ne rend pas les mises à jour interchangeables.

Sauvegardez le profil actif avant le changement. Sélectionnez le nouvel identifiant de titre, vérifiez les fichiers, puis assurez-vous que les shaders sont prêts. Utilisez des profils distincts pour séparer les sauvegardes. Gardez les paquets d’origine et les copies de sauvegarde des profils privés.

[Premiers pas](../README.md#premiers-pas) · [Pourquoi six exécutables ?](#lire-le-tableau)

## Lire le tableau

Le lanceur détecte la région et la version de votre exemplaire du jeu et sélectionne automatiquement l’exécutable <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> correspondant, déjà compilé. Votre PC n’a pas à compiler le code du jeu.

**Pourquoi six exécutables couvrent huit combinaisons.** En 1.00, chaque édition dispose de son propre exécutable. En 1.02, l’édition <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;américaine utilise un exécutable et les trois autres en partagent un deuxième avec des fichiers propres à chaque région. Les deux versions ont réussi les contrôles des paquets pour les quatre identifiants de titre. Utilisez la mise à jour correspondant exactement au vôtre. Après avoir changé de carte graphique ou mis à jour son pilote, vérifiez que les shaders sont prêts.

[Voir un exemple de sélection de l’environnement d’exécution](TECHNOLOGY.md#quest-ce-qui-est-compilé-sur-mon-pc-) · [Retour à la compatibilité](../README.md#compatibilité)

---

<sub>[↑ Retour au premier lancement](README.md#premier-lancement) · [Tous les guides](README.md) · [Obtenir de l’aide](../SUPPORT.md#diagnostic-par-symptôme)</sub>
