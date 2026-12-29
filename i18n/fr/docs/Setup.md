# Premier lancement par édition

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Setup.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Setup.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Setup.md) **[<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](Setup.md)** [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Setup.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Setup.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Setup.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Setup.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#premiers-pas) › [Tous les guides](README.md) › [🎮 Premier lancement](README.md#premier-lancement)</sub>

**Version interne <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.** Aucun jeu public exécutable n'est disponible. Utilisez votre propre jeu légalement acheté et un <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony PUP non modifié. Ciblez 3.74 ou plus tard. Cette version n'accepte que 3.74. Gardez tous les fichiers sur votre PC.

[📦 Méthodes d'importation](#méthodes-dimportation) · [📋 Liste de contrôle hors ligne](#créer-une-liste-de-contrôle-unique) · [🛟 Aide à la configuration](../SUPPORT.md#signaler-un-problème-de-configuration)

## Choisir votre exemplaire du jeu

Le jeu normal fonctionne sur 1.00. La pratique hors ligne nécessite la mise à jour 1.02 correspondante. Faites correspondre votre titre ID et sélectionnez la cellule sous votre version de jeu pour ouvrir sa liste de contrôle. Sélectionnez le ID pour les langues de jeu et les exigences de fichier. · [langues du jeu](Editions.md#trouver-une-langue-de-jeu)

| ID du jeu | Édition | Base 1.00 | Mise à jour de 1.02 |
| --- | --- | --- | --- |
| [PCSB00232](Editions.md#pcsb00232) | <picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russie et Pologne | [🚀 Lancement](#pcsb00232-100) | [🎮 Mission](#pcsb00232-102) |
| [PCSE00097](Editions.md#pcse00097) | <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;États-Unis | [🚀 Lancement](#pcse00097-100) | [🚀 Lancement](#pcse00097-102) |
| [PCSB00213](Editions.md#pcsb00213) | <picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europe | [🚀 Lancement](#pcsb00213-100) | [🚀 Lancement](#pcsb00213-102) |
| [PCSG00135](Editions.md#pcsg00135) | <picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japon | [🚀 Lancement](#pcsg00135-100) | [🚀 Lancement](#pcsg00135-102) |

🚀 **Lancement** · Le jeu a commencé et est retourné au lanceur. La couverture de la mission est inconnue.<br>
🎮 **Mission** · Un testeur a atteint le gameplay. Les lectures complètes restent non vérifiées.

<sub>[Consulter les relevés de tests](Compatibility.csv) · [Consulter les éléments de preuve](Editions.md#interpréter-les-résultats) · [Partager un résultat](Community.md#partager-un-résultat-de-compatibilité)</sub>

## Méthodes d'importation

- **Dossier** — choisissez le dossier du jeu qui contient directement `sce_sys`. Conservez sa structure. Placez la mise à jour dans un dossier distinct.
- **PKG** — Sélectionnez le paquet pour importer un fichier PKG pris en charge. Vous pouvez sélectionner la base et la mise à jour correspondante dans chaque ordre. Le lanceur installe la base avant la mise à jour. Il n'est pas nécessaire d'envelopper le PKG dans un ZIP.
- **Archive** — pour les archives ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z et <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR, cette version utilise <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip à l’emplacement `C:/Program Files/7-Zip/7z.exe`. Chaque archive doit contenir une seule édition, au plus 50 000 entrées et 8 Gio de données après décompression. En plus de l’espace réservé à la bibliothèque, prévoyez sur le disque temporaire la taille des données décompressées plus 256 Mio. Extrayez séparément les archives imbriquées avant l’importation. La limite de temps est de cinq minutes pour la décompression.

Une sauvegarde Content Manager est pour la récupération. Un patch autonome ne peut pas remplacer le jeu de base. · [Revoir les schémas de présentation pris en charge](Installation.md#2-créer-une-copie-privée)

## Créer une liste de contrôle unique

Avec l'accès à l'écriture, ouvrez Préparer une liste de contrôle de configuration et sélectionnez Exécuter le workflow sur la branche par défaut. Choisissez le titre ID, version et importation format. Les listes de contrôle ci-dessous fonctionnent également sans l'accès à Actions. · [Préparer une liste de contrôle d'installation](https://github.com/VasyanVC/Reclassified/actions/workflows/setup.yml)

**Archive seulement** · En option, entrez la [taille non comprimée en octets](Installation.md#vérifier-lespace-nécessaire-pour-larchive). Entrez un entier positif avec jusqu'à 19 chiffres, pas de zéros en tête et pas de séparateurs. Par exemple, inscrivez `3221225472` pour 3 GiB. Si la taille dépasse 8 GiB, la liste de contrôle sommaire et hors ligne affiche un avertissement au lieu d'une estimation de l'espace. Laissez le champ vide pour Dossier et PKG. La valeur est visible dans l'exécution. N'entrez jamais les chemins ou les fichiers de téléchargement.

**Déclaration d'un résultat?** Cherche d'abord. Les liens ci-dessous suggèrent un titre avec votre édition et votre version. Confirmez à la fois dans la forme et ajoutez le symptôme ou la scène de test. Garder les fichiers et les journaux privés. Comment faire un rapport. · [Comment faire rapport](Reports.md)

<details><summary>Télécharger et vérifier les fichiers hors ligne</summary>

Lorsqu'une exécution réussit, les lecteurs connectés avec accès au dépôt peuvent ouvrir Actions → Préparer une liste de contrôle d'installation, choisir l'exécution pour leur titre ID, version et format, et télécharger la ZIP sous Artifacts avant qu'elle n'expire. Le nom de l'artefact comprend les trois choix. Aucune version jouable n'est incluse.

Extraire le ZIP. Ouvrez Checklist.md dans un éditeur de texte, recherchez Settings.csv pour un réglage et gardez Bug-report.txt pour vos propres notes. Vérifiez les fichiers avant de les éditer. Dans <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell, à partir du répertoire extrait, exécutez la commande suivante.

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath .\Checklist.md, .\Bug-report.txt, .\Settings.csv
```

Comparez chaque valeur avec le même nom de fichier dans le résumé de l'exécution. La lettre n'a pas d'importance. La SHA256SUMS.txt locale est une copie pratique. Un match vérifie l'intégrité du fichier seulement. Si les valeurs diffèrent avant l'édition, confirmez l'exécution et téléchargez à nouveau. Ne jamais télécharger les fichiers de jeu, le firmware, les journaux ou les archives de profil sur ce workflow.

</details>

## PCSB00232 1.00

<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russie et Pologne · Russe, polonais

**Fichiers du jeu requis** · Jeu de base PCSB00232

Le **jeu normal** fonctionne sur 1.00. La pratique hors ligne nécessite la mise à jour correspondante de 1.02.

**Preuves** · Package vérifié. Lancement et retour vérifié. Gameplay pour cette combinaison reste non confirmé.

1. Dans le lanceur interne <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, créez ou sélectionnez un profil local et ouvrez la configuration du jeu.
2. Importez votre propre jeu de base PCSB00232 1.00 légalement acheté. Choisissez une méthode d'importation. · [Choisir une méthode d'importation](#méthodes-dimportation)
3. Pour exécuter la version 1.00, laissez la mise à jour non sélectionnée.
4. Utilisez Télécharger ou sélectionnez un <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP officiel non modifié de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Si vous incluez un PUP, le lanceur l'installe d'abord. Le projet cible 3.74 ou une version ultérieure, mais cette version n'accepte que 3.74.
5. Vérifier le PCSB00232 1.00 détecté. Choisissez une langue de jeu et sélectionnez Vérifier et appliquer. Lors de la configuration initiale, Next applique également des modifications. Si rien n'a changé, sélectionnez Vérifier. Préparez des shaders si demandé et examinez toutes les étapes sous Play.

Rechercher un signalement · [Cette version](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00232%22+%221.00%22) · [Toutes les versions](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00232%22+sort%3Aupdated-desc) · [Signaler un bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSB00232+1.00+%E2%80%94+) · [Partager un résultat de test](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSB00232+1.00+%E2%80%94+)

[Détails des éditions](Editions.md#pcsb00232) · [Vérifier le fichier PUP](Installation.md#4-configurer-le-logiciel-système) · [Changer de version](#choisir-votre-exemplaire-du-jeu) · [Signaler un problème de configuration](../SUPPORT.md#signaler-un-problème-de-configuration)

<details><summary>Copier un rapport de bug pour cette version</summary>

```text
[Bug] PCSB00232 1.00 — décrire brièvement le problème

Build ou date approximative :
Scène ou menu et dernière action :
Résultat attendu :
Résultat observé :
Fréquence ou nombre de tentatives :
Version de Windows, périphérique et pilote (le cas échéant) :
Build antérieur qui fonctionnait, si vous le connaissez :

Une seule occurrence suffit. Ne répétez jamais une étape qui met vos sauvegardes en danger.
N’incluez ni noms de comptes, ni chemins d’accès privés, ni profils, ni journaux, ni fichiers du jeu, ni micrologiciel.
Relisez vos notes avant de les copier dans le formulaire de signalement.
```

</details>

## PCSB00232 1.02

<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russie et Pologne · Russe, polonais

**Fichiers du jeu requis** · Jeu de base PCSB00232 et correctif PCSB00232

La pratique hors ligne nécessite cette mise à jour 1.02 correspondante.

**Preuves** · Package vérifié. Lancement et retour vérifié. Le test a atteint l'opération 1. Il n'a pas vérifié la campagne complète.

1. Dans le lanceur interne <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, créez ou sélectionnez un profil local et ouvrez la configuration du jeu.
2. Importez votre propre jeu de base PCSB00232 1.00 légalement acheté. Choisissez une méthode d'importation. · [Choisir une méthode d'importation](#méthodes-dimportation)
3. Ajoutez la mise à jour PCSB00232 1.02. Même si deux éditions partagent un exécutable, utilisez la mise à jour qui correspond à votre titre ID.
4. Utilisez Télécharger ou sélectionnez un <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP officiel non modifié de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Si vous incluez un PUP, le lanceur l'installe d'abord. Le projet cible 3.74 ou une version ultérieure, mais cette version n'accepte que 3.74.
5. Vérifier le PCSB00232 1.02 détecté. Choisissez une langue de jeu et sélectionnez Vérifier et appliquer. Lors de la configuration initiale, Next applique également des modifications. Si rien n'a changé, sélectionnez Vérifier. Préparez des shaders si demandé et examinez toutes les étapes sous Play.

Rechercher un signalement · [Cette version](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00232%22+%221.02%22) · [Toutes les versions](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00232%22+sort%3Aupdated-desc) · [Signaler un bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSB00232+1.02+%E2%80%94+) · [Partager un résultat de test](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSB00232+1.02+%E2%80%94+)

[Détails des éditions](Editions.md#pcsb00232) · [Vérifier le fichier PUP](Installation.md#4-configurer-le-logiciel-système) · [Changer de version](#choisir-votre-exemplaire-du-jeu) · [Signaler un problème de configuration](../SUPPORT.md#signaler-un-problème-de-configuration)

<details><summary>Copier un rapport de bug pour cette version</summary>

```text
[Bug] PCSB00232 1.02 — décrire brièvement le problème

Build ou date approximative :
Scène ou menu et dernière action :
Résultat attendu :
Résultat observé :
Fréquence ou nombre de tentatives :
Version de Windows, périphérique et pilote (le cas échéant) :
Build antérieur qui fonctionnait, si vous le connaissez :

Une seule occurrence suffit. Ne répétez jamais une étape qui met vos sauvegardes en danger.
N’incluez ni noms de comptes, ni chemins d’accès privés, ni profils, ni journaux, ni fichiers du jeu, ni micrologiciel.
Relisez vos notes avant de les copier dans le formulaire de signalement.
```

</details>

## PCSE00097 1.00

<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;États-Unis · Anglais

**Fichiers du jeu requis** · Jeu de base PCSE00097

Le **jeu normal** fonctionne sur 1.00. La pratique hors ligne nécessite la mise à jour correspondante de 1.02.

**Preuves** · Package vérifié. Lancement et retour vérifié. Gameplay pour cette combinaison reste non confirmé.

1. Dans le lanceur interne <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, créez ou sélectionnez un profil local et ouvrez la configuration du jeu.
2. Importez votre propre jeu de base PCSE00097 1.00 légalement acheté. Choisissez une méthode d'importation. · [Choisir une méthode d'importation](#méthodes-dimportation)
3. Pour exécuter la version 1.00, laissez la mise à jour non sélectionnée.
4. Utilisez Télécharger ou sélectionnez un <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP officiel non modifié de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Si vous incluez un PUP, le lanceur l'installe d'abord. Le projet cible 3.74 ou une version ultérieure, mais cette version n'accepte que 3.74.
5. Vérifier le PCSE00097 1.00 détecté. Choisissez une langue de jeu et sélectionnez Vérifier et appliquer. Lors de la configuration initiale, Next applique également des modifications. Si rien n'a changé, sélectionnez Vérifier. Préparez des shaders si demandé et examinez toutes les étapes sous Play.

Rechercher un signalement · [Cette version](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSE00097%22+%221.00%22) · [Toutes les versions](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSE00097%22+sort%3Aupdated-desc) · [Signaler un bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSE00097+1.00+%E2%80%94+) · [Partager un résultat de test](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSE00097+1.00+%E2%80%94+)

[Détails des éditions](Editions.md#pcse00097) · [Vérifier le fichier PUP](Installation.md#4-configurer-le-logiciel-système) · [Changer de version](#choisir-votre-exemplaire-du-jeu) · [Signaler un problème de configuration](../SUPPORT.md#signaler-un-problème-de-configuration)

<details><summary>Copier un rapport de bug pour cette version</summary>

```text
[Bug] PCSE00097 1.00 — décrire brièvement le problème

Build ou date approximative :
Scène ou menu et dernière action :
Résultat attendu :
Résultat observé :
Fréquence ou nombre de tentatives :
Version de Windows, périphérique et pilote (le cas échéant) :
Build antérieur qui fonctionnait, si vous le connaissez :

Une seule occurrence suffit. Ne répétez jamais une étape qui met vos sauvegardes en danger.
N’incluez ni noms de comptes, ni chemins d’accès privés, ni profils, ni journaux, ni fichiers du jeu, ni micrologiciel.
Relisez vos notes avant de les copier dans le formulaire de signalement.
```

</details>

## PCSE00097 1.02

<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;États-Unis · Anglais

**Fichiers du jeu requis** · Jeu de base PCSE00097 et correctif PCSE00097

La pratique hors ligne nécessite cette mise à jour 1.02 correspondante.

**Preuves** · Package vérifié. Lancement et retour vérifié. Gameplay pour cette combinaison reste non confirmé.

1. Dans le lanceur interne <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, créez ou sélectionnez un profil local et ouvrez la configuration du jeu.
2. Importez votre propre jeu de base PCSE00097 1.00 légalement acheté. Choisissez une méthode d'importation. · [Choisir une méthode d'importation](#méthodes-dimportation)
3. Ajoutez la mise à jour PCSE00097 1.02. Utilisez la mise à jour <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US pour cette édition.
4. Utilisez Télécharger ou sélectionnez un <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP officiel non modifié de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Si vous incluez un PUP, le lanceur l'installe d'abord. Le projet cible 3.74 ou une version ultérieure, mais cette version n'accepte que 3.74.
5. Vérifier le PCSE00097 1.02 détecté. Choisissez une langue de jeu et sélectionnez Vérifier et appliquer. Lors de la configuration initiale, Next applique également des modifications. Si rien n'a changé, sélectionnez Vérifier. Préparez des shaders si demandé et examinez toutes les étapes sous Play.

Rechercher un signalement · [Cette version](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSE00097%22+%221.02%22) · [Toutes les versions](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSE00097%22+sort%3Aupdated-desc) · [Signaler un bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSE00097+1.02+%E2%80%94+) · [Partager un résultat de test](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSE00097+1.02+%E2%80%94+)

[Détails des éditions](Editions.md#pcse00097) · [Vérifier le fichier PUP](Installation.md#4-configurer-le-logiciel-système) · [Changer de version](#choisir-votre-exemplaire-du-jeu) · [Signaler un problème de configuration](../SUPPORT.md#signaler-un-problème-de-configuration)

<details><summary>Copier un rapport de bug pour cette version</summary>

```text
[Bug] PCSE00097 1.02 — décrire brièvement le problème

Build ou date approximative :
Scène ou menu et dernière action :
Résultat attendu :
Résultat observé :
Fréquence ou nombre de tentatives :
Version de Windows, périphérique et pilote (le cas échéant) :
Build antérieur qui fonctionnait, si vous le connaissez :

Une seule occurrence suffit. Ne répétez jamais une étape qui met vos sauvegardes en danger.
N’incluez ni noms de comptes, ni chemins d’accès privés, ni profils, ni journaux, ni fichiers du jeu, ni micrologiciel.
Relisez vos notes avant de les copier dans le formulaire de signalement.
```

</details>

## PCSB00213 1.00

<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;**Europe** · Anglais, allemand, français, italien, espagnol

**Fichiers du jeu requis** · Jeu de base PCSB00213

Le **jeu normal** fonctionne sur 1.00. La pratique hors ligne nécessite la mise à jour correspondante de 1.02.

**Preuves** · Package vérifié. Lancement et retour vérifié. Gameplay pour cette combinaison reste non confirmé.

1. Dans le lanceur interne <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, créez ou sélectionnez un profil local et ouvrez la configuration du jeu.
2. Importez votre propre jeu de base PCSB00213 1.00 légalement acheté. Choisissez une méthode d'importation. · [Choisir une méthode d'importation](#méthodes-dimportation)
3. Pour exécuter la version 1.00, laissez la mise à jour non sélectionnée.
4. Utilisez Télécharger ou sélectionnez un <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP officiel non modifié de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Si vous incluez un PUP, le lanceur l'installe d'abord. Le projet cible 3.74 ou une version ultérieure, mais cette version n'accepte que 3.74.
5. Vérifier le PCSB00213 1.00 détecté. Choisissez une langue de jeu et sélectionnez Vérifier et appliquer. Lors de la configuration initiale, Next applique également des modifications. Si rien n'a changé, sélectionnez Vérifier. Préparez des shaders si demandé et examinez toutes les étapes sous Play.

Rechercher un signalement · [Cette version](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00213%22+%221.00%22) · [Toutes les versions](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00213%22+sort%3Aupdated-desc) · [Signaler un bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSB00213+1.00+%E2%80%94+) · [Partager un résultat de test](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSB00213+1.00+%E2%80%94+)

[Détails des éditions](Editions.md#pcsb00213) · [Vérifier le fichier PUP](Installation.md#4-configurer-le-logiciel-système) · [Changer de version](#choisir-votre-exemplaire-du-jeu) · [Signaler un problème de configuration](../SUPPORT.md#signaler-un-problème-de-configuration)

<details><summary>Copier un rapport de bug pour cette version</summary>

```text
[Bug] PCSB00213 1.00 — décrire brièvement le problème

Build ou date approximative :
Scène ou menu et dernière action :
Résultat attendu :
Résultat observé :
Fréquence ou nombre de tentatives :
Version de Windows, périphérique et pilote (le cas échéant) :
Build antérieur qui fonctionnait, si vous le connaissez :

Une seule occurrence suffit. Ne répétez jamais une étape qui met vos sauvegardes en danger.
N’incluez ni noms de comptes, ni chemins d’accès privés, ni profils, ni journaux, ni fichiers du jeu, ni micrologiciel.
Relisez vos notes avant de les copier dans le formulaire de signalement.
```

</details>

## PCSB00213 1.02

<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;**Europe** · Anglais, allemand, français, italien, espagnol

**Fichiers du jeu requis** · Jeu de base PCSB00213 et correctif PCSB00213

La pratique hors ligne nécessite cette mise à jour 1.02 correspondante.

**Preuves** · Package vérifié. Lancement et retour vérifié. Gameplay pour cette combinaison reste non confirmé.

1. Dans le lanceur interne <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, créez ou sélectionnez un profil local et ouvrez la configuration du jeu.
2. Importez votre propre jeu de base PCSB00213 1.00 légalement acheté. Choisissez une méthode d'importation. · [Choisir une méthode d'importation](#méthodes-dimportation)
3. Ajoutez la mise à jour PCSB00213 1.02. Même si deux éditions partagent un exécutable, utilisez la mise à jour qui correspond à votre titre ID.
4. Utilisez Télécharger ou sélectionnez un <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP officiel non modifié de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Si vous incluez un PUP, le lanceur l'installe d'abord. Le projet cible 3.74 ou une version ultérieure, mais cette version n'accepte que 3.74.
5. Vérifier le PCSB00213 1.02 détecté. Choisissez une langue de jeu et sélectionnez Vérifier et appliquer. Lors de la configuration initiale, Next applique également des modifications. Si rien n'a changé, sélectionnez Vérifier. Préparez des shaders si demandé et examinez toutes les étapes sous Play.

Rechercher un signalement · [Cette version](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00213%22+%221.02%22) · [Toutes les versions](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSB00213%22+sort%3Aupdated-desc) · [Signaler un bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSB00213+1.02+%E2%80%94+) · [Partager un résultat de test](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSB00213+1.02+%E2%80%94+)

[Détails des éditions](Editions.md#pcsb00213) · [Vérifier le fichier PUP](Installation.md#4-configurer-le-logiciel-système) · [Changer de version](#choisir-votre-exemplaire-du-jeu) · [Signaler un problème de configuration](../SUPPORT.md#signaler-un-problème-de-configuration)

<details><summary>Copier un rapport de bug pour cette version</summary>

```text
[Bug] PCSB00213 1.02 — décrire brièvement le problème

Build ou date approximative :
Scène ou menu et dernière action :
Résultat attendu :
Résultat observé :
Fréquence ou nombre de tentatives :
Version de Windows, périphérique et pilote (le cas échéant) :
Build antérieur qui fonctionnait, si vous le connaissez :

Une seule occurrence suffit. Ne répétez jamais une étape qui met vos sauvegardes en danger.
N’incluez ni noms de comptes, ni chemins d’accès privés, ni profils, ni journaux, ni fichiers du jeu, ni micrologiciel.
Relisez vos notes avant de les copier dans le formulaire de signalement.
```

</details>

## PCSG00135 1.00

<picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japon · Japonais

**Fichiers du jeu requis** · Jeu de base PCSG00135

Le **jeu normal** fonctionne sur 1.00. La pratique hors ligne nécessite la mise à jour correspondante de 1.02.

**Preuves** · Package vérifié. Lancement et retour vérifié. Gameplay pour cette combinaison reste non confirmé.

1. Dans le lanceur interne <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, créez ou sélectionnez un profil local et ouvrez la configuration du jeu.
2. Importez votre propre jeu de base PCSG00135 1.00 légalement acheté. Choisissez une méthode d'importation. · [Choisir une méthode d'importation](#méthodes-dimportation)
3. Pour exécuter la version 1.00, laissez la mise à jour non sélectionnée.
4. Utilisez Télécharger ou sélectionnez un <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP officiel non modifié de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Si vous incluez un PUP, le lanceur l'installe d'abord. Le projet cible 3.74 ou une version ultérieure, mais cette version n'accepte que 3.74.
5. Vérifier le PCSG00135 1.00 détecté. Choisissez une langue de jeu et sélectionnez Vérifier et appliquer. Lors de la configuration initiale, Next applique également des modifications. Si rien n'a changé, sélectionnez Vérifier. Préparez des shaders si demandé et examinez toutes les étapes sous Play.

Rechercher un signalement · [Cette version](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSG00135%22+%221.00%22) · [Toutes les versions](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSG00135%22+sort%3Aupdated-desc) · [Signaler un bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSG00135+1.00+%E2%80%94+) · [Partager un résultat de test](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSG00135+1.00+%E2%80%94+)

[Détails des éditions](Editions.md#pcsg00135) · [Vérifier le fichier PUP](Installation.md#4-configurer-le-logiciel-système) · [Changer de version](#choisir-votre-exemplaire-du-jeu) · [Signaler un problème de configuration](../SUPPORT.md#signaler-un-problème-de-configuration)

<details><summary>Copier un rapport de bug pour cette version</summary>

```text
[Bug] PCSG00135 1.00 — décrire brièvement le problème

Build ou date approximative :
Scène ou menu et dernière action :
Résultat attendu :
Résultat observé :
Fréquence ou nombre de tentatives :
Version de Windows, périphérique et pilote (le cas échéant) :
Build antérieur qui fonctionnait, si vous le connaissez :

Une seule occurrence suffit. Ne répétez jamais une étape qui met vos sauvegardes en danger.
N’incluez ni noms de comptes, ni chemins d’accès privés, ni profils, ni journaux, ni fichiers du jeu, ni micrologiciel.
Relisez vos notes avant de les copier dans le formulaire de signalement.
```

</details>

## PCSG00135 1.02

<picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japon · Japonais

**Fichiers du jeu requis** · Jeu de base PCSG00135 et correctif PCSG00135

La pratique hors ligne nécessite cette mise à jour 1.02 correspondante.

**Preuves** · Package vérifié. Lancement et retour vérifié. Gameplay pour cette combinaison reste non confirmé.

1. Dans le lanceur interne <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, créez ou sélectionnez un profil local et ouvrez la configuration du jeu.
2. Importez votre propre jeu de base PCSG00135 1.00 légalement acheté. Choisissez une méthode d'importation. · [Choisir une méthode d'importation](#méthodes-dimportation)
3. Ajoutez la mise à jour PCSG00135 1.02. Même si deux éditions partagent un exécutable, utilisez la mise à jour qui correspond à votre titre ID.
4. Utilisez Télécharger ou sélectionnez un <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita PUP officiel non modifié de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Si vous incluez un PUP, le lanceur l'installe d'abord. Le projet cible 3.74 ou une version ultérieure, mais cette version n'accepte que 3.74.
5. Vérifier le PCSG00135 1.02 détecté. Choisissez une langue de jeu et sélectionnez Vérifier et appliquer. Lors de la configuration initiale, Next applique également des modifications. Si rien n'a changé, sélectionnez Vérifier. Préparez des shaders si demandé et examinez toutes les étapes sous Play.

Rechercher un signalement · [Cette version](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSG00135%22+%221.02%22) · [Toutes les versions](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22PCSG00135%22+sort%3Aupdated-desc) · [Signaler un bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml&title=%5BBug%5D+PCSG00135+1.02+%E2%80%94+) · [Partager un résultat de test](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml&title=%5BTest%5D+PCSG00135+1.02+%E2%80%94+)

[Détails des éditions](Editions.md#pcsg00135) · [Vérifier le fichier PUP](Installation.md#4-configurer-le-logiciel-système) · [Changer de version](#choisir-votre-exemplaire-du-jeu) · [Signaler un problème de configuration](../SUPPORT.md#signaler-un-problème-de-configuration)

<details><summary>Copier un rapport de bug pour cette version</summary>

```text
[Bug] PCSG00135 1.02 — décrire brièvement le problème

Build ou date approximative :
Scène ou menu et dernière action :
Résultat attendu :
Résultat observé :
Fréquence ou nombre de tentatives :
Version de Windows, périphérique et pilote (le cas échéant) :
Build antérieur qui fonctionnait, si vous le connaissez :

Une seule occurrence suffit. Ne répétez jamais une étape qui met vos sauvegardes en danger.
N’incluez ni noms de comptes, ni chemins d’accès privés, ni profils, ni journaux, ni fichiers du jeu, ni micrologiciel.
Relisez vos notes avant de les copier dans le formulaire de signalement.
```

</details>

<sub>[↑ Retour aux éditions](#choisir-votre-exemplaire-du-jeu) · [Tous les guides](README.md) · [Obtenir de l’aide](../SUPPORT.md#diagnostic-par-symptôme)</sub>
