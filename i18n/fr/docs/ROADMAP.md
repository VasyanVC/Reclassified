# Feuille de route du développement

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Choisir une langue</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/ROADMAP.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/ROADMAP.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/ROADMAP.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="ROADMAP.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/ROADMAP.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/ROADMAP.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/ROADMAP.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/ROADMAP.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#premiers-pas"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Tous les guides</a> › <a href="README.md#documentation-de-référence">🧩 Documentation de référence</a></sub></p>

**La version 0.0.2 est en développement. La dernière version disponible pour Windows x64 est la 0.0.1.**<br>
🛠️ [Code source et compilation](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary>🔧 0.0.2 · RecompLauncher Easy Setup · Fichiers et étapes de compilation</summary>

Dans [RecompLauncher](https://recomplauncher.com/sdk), ouvrez **Easy Setup** pour Reclassified 0.0.2 et sélectionnez le dossier du jeu de base. Vous pouvez aussi fournir un dossier séparé pour la mise à jour 1.02 de la même région et le logiciel système officiel 3.74 de la PS Vita, sous forme de fichier PUP d’origine ou de dossier système vérifié.

Attendez la confirmation de l’importation. RecompLauncher importe les fichiers sélectionnés une seule fois pendant la préparation. Cliquez sur **Play** pour ouvrir Reclassified. Si vous avez omis le logiciel système, ajoutez-le dans Reclassified. Préparez les shaders, puis lancez le jeu.

Vous pouvez ouvrir Reclassified.exe directement sans installer RecompLauncher. En cas de lancement direct ou si vous avez choisi **Skip Easy Setup**, importez les fichiers manuellement dans la configuration du jeu. Reclassified ne vous demande pas de sélectionner le dossier d’installation de RecompLauncher.

Une fois l’importation confirmée, le jeu est enregistré dans la bibliothèque. Vous pouvez jouer sans la copie d’origine. Vous pouvez supprimer les fichiers sources ou l’image du jeu situés hors de l’installation. Gardez une sauvegarde pour la réinstallation.

Conservez toute l’installation de Reclassified, y compris les données. Elles se trouvent dans `Data` en cas de lancement direct et dans `recompdata` pour les lancements via [RecompLauncher](https://recomplauncher.com/sdk). Les profils ne sont pas transférés automatiquement entre ces dossiers.

L’ajout au catalogue de [RecompLauncher](https://recomplauncher.com/sdk) reste à confirmer.

📄 [recomplauncher.json](../../../src/recomplauncher.json) · [src/NOTICE.txt](../../../src/NOTICE.txt)

</details>

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Rubriques associées du lanceur</strong></summary>

Ouvrez les informations du lanceur et choisissez une rubrique ou consultez le même contenu ici en suivant les liens ci-dessous.

- 🖥️ **<a href="../../../docs/guide/fr.md#02-compatibilité-et-performances">02 Compatibilité et performances</a>** — <a href="../../../docs/guide/fr.md#plateformes-et-configuration-requise">Plateformes et configuration requise</a> · <a href="../../../docs/guide/fr.md#tests-linux">Tests <picture><img src="../../../docs/linux-mini.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Linux</a> · <a href="../../../docs/guide/fr.md#macos-et-apple-silicon"><picture><img src="../../../docs/macos-mini.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;macOS et Apple Silicon</a> · <a href="../../../docs/guide/fr.md#nintendo-switch-de-première-génération"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch de première génération</a>
- ⚖️ **<a href="../../../docs/guide/fr.md#09-droits-et-conditions">09 Droits et conditions</a>** — <a href="../../../docs/guide/fr.md#modifications-et-optimisation">Modifications et optimisation</a>

</details>

La première version de <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> pour <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> x64, la 0.0.1, est sortie le 31 décembre 2026. Cette version permet de jouer hors ligne. Nous continuons d’améliorer les performances, la stabilité et l’interface du lanceur. Les dates de sortie sur les autres plateformes ne sont pas encore fixées.

[🗺️ Plateformes](#ordre-des-portages) · [🌐 Multijoueur](#multijoueur) · [Historique des tests](../CHANGELOG.md#résultats-des-tests)

| État | Signification | Aller à une tâche |
| --- | --- | --- |
| ✅ **Vérifié** | Ces résultats regroupent les contrôles techniques et les essais du développeur. | [Paquet <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](#1-vérifier-le-paquet-pour-windows-x64) · [Éditions](#2-vérifier-deux-versions-de-chacune-des-quatre-éditions) · [Mesures de performance](#3-comparer-les-résultats-des-tests-de-performances-de-lopération-1) <br>[Vibrations](#5-tester-les-vibrations-sur-une-manette-physique) · [Nouvelles parties complètes par édition](#6-terminer-le-jeu-pour-chaque-région) |
| 🔎 **À vérifier** | Des tests ou une vérification restent nécessaires. | [8 GB RAM](#4-mesurer-les-performances-dun-pc-doté-de-8-gb-de-ram) · [Vérification avant publication](#10-vérifier-les-droits-de-distribution-et-le-contenu-du-paquet) |
| 🗓️ **Prévu** | Les travaux sont prévus, sans date de sortie fixée. | [<picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux](#7-évaluer-linux-x86-64) · [<picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android](#11-planifier-le-portage-vers-android) · [<picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS](#8-évaluer-macos-sur-apple-silicon) · [<picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch](#9-évaluer-la-nintendo-switch-dorigine) |

💭 **À l’étude** · Après la phase consacrée à la <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch, nous pourrions étudier un [portage sur <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U](#portage-éventuel-sur-wii-u). Aucun travail n’est programmé.

## Multijoueur

🌐 **Le mode multijoueur est indisponible pour le moment. Son lancement est prévu pour 2027.** La version <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows permet actuellement de jouer en local. Les modes en ligne et les services de mise en relation des joueurs restent à confirmer.

Ce plan ne garantit pas le rétablissement des serveurs d’origine, de la connexion à <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation ou de la synchronisation des trophées. [Accès actuel au réseau](TECHNOLOGY.md#données-locales-et-accès-au-réseau) · [Entraînement hors ligne](Profiles.md#entraînement-hors-ligne-et-résultats-locaux)

## Ordre des portages

```mermaid
flowchart TD
    W["Windows x64 · 0.0.1"] --> P["Linux x86-64 + Android + mods"]
    P --> M["macOS · Apple Silicon + Vita Sync"]
    M --> S["Nintendo Switch d’origine"]
    S -.-> U["Wii U · À l’étude"]
    W -.-> MP["Le mode multijoueur est prévu pour 2027."]

```

**À chaque étape**, nous continuerons d’optimiser les performances, d’améliorer la stabilité et de perfectionner le lanceur et son interface.

| Phase | Travaux par plateforme | En parallèle |
| --- | --- | --- |
| 1 | <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux x86-64 et <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android | Développer des [mods](Profiles.md#modifications-et-optimisation). De nouveaux modes de campagne et des cinématiques améliorées font partie des pistes envisagées. Le choix reste à faire. |
| 2 | <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS sur Apple Silicon | Intégrer la synchronisation via Vita Sync. Elle est indisponible dans la version actuelle. |
| 3 | <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch d’origine | Vérifier la mémoire, les graphismes et les commandes sur la console. |
| Éventuel portage ultérieur | <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U | Aucun travail n’est programmé. |

🌐 [Le mode multijoueur est prévu pour 2027.](#multijoueur)

### Tests prévus à chaque phase

<p><strong>Phase 1.</strong> Sous <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux, nous testerons la compilation des shaders, le son et les commandes. Nous comparerons les temps de rendu par image avec ceux relevés sous <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows dans la même mission. Sur <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android, nous vérifierons d’abord le démarrage et la stabilité sur de longues sessions. La liste des appareils compatibles reste à définir.</p>

<p><strong>Phase 2.</strong> Sous <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS, nous comparerons les performances de <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal avec 8 et 16 Go de mémoire unifiée. Pour <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita Sync, nous devrons tester le transfert de la progression entre appareils et la gestion des conflits entre sauvegardes.</p>

<p><strong>Phase 3.</strong> Sur la <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch d’origine, nous comparerons les modes portable et téléviseur. Nous vérifierons la consommation de mémoire, la qualité de l’image et la réactivité des commandes. Nous déciderons ensuite s’il y a lieu de porter le jeu sur <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U.</p>

### Idées de mods

<p><strong>Campagne.</strong> Une piste consiste à rejouer une mission contre la montre ou avec un choix d’armes limité. Avant de retenir un mode, nous devrons vérifier les objectifs, les points de contrôle et l’enregistrement des résultats dans chaque profil.</p>

<p><strong>Cinématiques.</strong> Pour améliorer la qualité des vidéos, il faudra préserver la synchronisation des dialogues et des sous-titres, permettre de passer les scènes et proposer un retour aux vidéos d’origine. Ces deux pistes restent à l’étude.</p>

<sub>[Configuration requise par plateforme](Installation.md#plateformes) · [Résultats consignés](Performance.md) · [Limites connues](Feedback.md#limites-connues-et-points-restant-à-tester)</sub>

[Suggérer une amélioration](Feedback.md#suggérer-une-amélioration) · [Propositions ouvertes](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement) · [Propositions les plus discutées](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement+sort%3Acomments-desc)

## Version actuelle

**Version portable 0.0.1** · Extrayez toute l’archive dans un dossier où vous pouvez écrire. Lancez <code>Reclassified.exe</code> à côté du dossier <code>App</code>. Le fichier ZIP du code source disponible sur <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/github.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;GitHub</a> ne contient pas le lanceur.

📦 [Installation](Installation.md) · 👤 [Transférer un profil](Profiles.md) · 🛟 [Aide au démarrage](../SUPPORT.md)

### 1 Vérifier le paquet pour Windows x64

**Vérifié** · <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows

Sur le PC de test sous Windows, nous avons vérifié l’extraction, l’intégrité des fichiers, la création du profil, les deux parcours de configuration et le lancement hors ligne. Il reste à tester un PC doté de 8 Go de RAM avec une installation propre. · [Premiers pas](Installation.md)

[Éléments de preuve et contexte](../CHANGELOG.md#résultats-des-tests)

### 2 Vérifier deux versions de chacune des quatre éditions

**Vérifié** · Éditions

Les huit combinaisons ont passé la vérification du paquet et les [tests de lancement](Editions.md#tests-de-lancement). Les parties complètes font l’objet d’un suivi distinct.

[Éléments de preuve et contexte](../README.md#compatibilité)

### 3 Comparer les résultats des tests de performances de l’opération 1

**Vérifié** · Performances

Présenter les temps par image mesurés séparément de la configuration minimale et des résultats des autres missions.

[Éléments de preuve et contexte](Performance.md)

## Validation sur PC

### 4 Mesurer les performances d’un PC doté de 8 GB de RAM

**À vérifier** · Performances

Refaire le même parcours une fois le cache de shaders prêt. Mesurer le 99e centile du temps par image, l’indicateur « 1% low » en FPS et la consommation de mémoire. Conserver [la même scène et les mêmes conditions de test](Comparison.md#comparer-deux-essais) à chaque essai.

[Éléments de preuve et contexte](Performance.md) · [Tâche connexe 3](#3-comparer-les-résultats-des-tests-de-performances-de-lopération-1)

### 5 Tester les vibrations sur une manette physique

**Vérifié** · Commandes

Les vibrations fonctionnent sur les manettes testées par le développeur. Les vibrations peuvent varier selon le fabricant, le modèle et la version de la manette, le pilote et le mode de connexion.

[Éléments de preuve et contexte](PLAYER.md#commandes-de-la-version-001) · [Tâche connexe 1](#1-vérifier-le-paquet-pour-windows-x64)

### 6 Terminer le jeu pour chaque région

**Vérifié** · Éditions

Le développeur a terminé toutes les missions et les a rejouées sans rencontrer de problème bloquant. Le développeur confirme qu’il est possible de terminer la campagne dans les quatre éditions, en version 1.00 comme en version 1.02.

[Éléments de preuve et contexte](Editions.md#interpréter-les-résultats) · [Tâche connexe 2](#2-vérifier-deux-versions-de-chacune-des-quatre-éditions)

<a name="desktop-ports"></a>

## Portages prévus

### 7 Évaluer Linux x86-64

**Prévu** · Plateformes

Planifier le portage sur <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux en parallèle du portage sur <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android et du développement des mods. Commencer par <picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS. Vérifier <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan, les chemins d’accès aux profils et les commandes.

[Éléments de preuve et contexte](Installation.md#plateformes)

<a name="after-nintendo-switch"></a>

### 11 Planifier le portage vers Android

**Prévu** · Plateformes

Nous prévoyons de développer le portage vers <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android en parallèle de la version <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux et des mods. Les appareils compatibles, la configuration requise et la date de sortie restent à déterminer.

[Aperçu des plateformes](Installation.md#plateformes) · [Tâche parallèle 7](#7-évaluer-linux-x86-64)

### 8 Évaluer macOS sur Apple Silicon

**Prévu** · Plateformes

À la phase suivante, prévoir l’intégration de Vita Sync et tester la version <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM64 avec <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal sur un <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mac M1. La version minimale de <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS reste à déterminer.

[Éléments de preuve et contexte](Installation.md#plateformes) · [Première phase · Tâche 7](#7-évaluer-linux-x86-64) · [Tâche 11](#11-planifier-le-portage-vers-android)

<a name="after-the-linux-and-macos-ports"></a>

## Après le portage vers macOS

### 9 Évaluer la Nintendo Switch d’origine

**Prévu** · Plateformes

Après le portage vers <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS, nous prévoyons une version pour console. Évaluer les besoins en mémoire, les graphismes, les entrées et les conditions de distribution pour la <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch d’origine.

[Éléments de preuve et contexte](Installation.md#plateformes) · [Tâche précédente 8](#8-évaluer-macos-sur-apple-silicon)

<a name="after-android"></a>

## Portage éventuel sur Wii U

**À l’étude** · <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U

Une fois la phase <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch terminée, nous pourrions envisager un portage sur <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U. Nous ne nous engageons ni à développer ni à publier cette version.

[Tâche précédente 9](#9-évaluer-la-nintendo-switch-dorigine)

## Vérifications avant chaque publication

### 10 Vérifier les droits de distribution et le contenu du paquet

**À vérifier** · Publication

**Reclassified 0.0.1 · Windows x64** · [Versions](https://github.com/VasyanVC/Reclassified/releases)<br>Le lanceur détecte la région et la version de votre exemplaire du jeu et sélectionne automatiquement l’exécutable <a href="https://www.microsoft.com/windows/"><picture><img src="../../../docs/windows-mini.svg" width="17" height="17" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> correspondant, déjà compilé. Votre PC n’a pas à compiler le code du jeu.

Pour chaque fichier, vérifier la provenance, la licence, les obligations relatives au code source et les conséquences pour la vie privée. Sur un PC doté d’une installation vierge de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, utiliser uniquement le paquet proposé, l’exemplaire du jeu et le logiciel système du joueur. Sans accès aux dossiers de développement, vérifier le premier lancement, la création du profil, la préparation, le démarrage du jeu avec « Jouer » et le retour au lanceur.

[Éléments de preuve et contexte](Rights.md)

---

[Premiers pas](../README.md#premiers-pas) · [Résultats des tests](../CHANGELOG.md#résultats-des-tests) · [Historique des tests](../CHANGELOG.md)

---

<sub>[↑ Retour à la documentation de référence](README.md#documentation-de-référence) · [Tous les guides](README.md) · [Obtenir de l’aide](../SUPPORT.md#diagnostic-par-symptôme)</sub>
