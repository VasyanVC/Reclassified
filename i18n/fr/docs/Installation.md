# De votre exemplaire du jeu sur PS Vita au premier lancement

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Choisir une langue</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Installation.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Installation.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Installation.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Installation.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Installation.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Installation.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Installation.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Installation.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#premiers-pas"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Tous les guides</a> › <a href="README.md#premier-lancement">🎮 Premier lancement</a></sub></p>

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Rubriques associées du lanceur</strong></summary>

Ouvrez les informations du lanceur et choisissez une rubrique ou consultez le même contenu ici en suivant les liens ci-dessous.

- 🚀 **<a href="../../../docs/guide/fr.md#01-vue-densemble-et-premiers-pas">01 Vue d’ensemble et premiers pas</a>** — <a href="../../../docs/guide/fr.md#avant-le-premier-lancement">Avant le premier lancement</a>
- 📦 **<a href="../../../docs/guide/fr.md#03-configuration-et-lancement">03 Configuration et lancement</a>** — <a href="../../../docs/guide/fr.md#premier-lancement-et-personnalisation">Premier lancement et personnalisation</a> · <a href="../../../docs/guide/fr.md#votre-jeu-et-le-logiciel-système">Votre jeu et le logiciel système</a> · <a href="../../../docs/guide/fr.md#téléchargement-et-installation-du-logiciel-système">Téléchargement et installation du logiciel système</a> · <a href="../../../docs/guide/fr.md#shaders-cache-et-préparation-au-lancement">Shaders, cache et préparation au lancement</a>

</details>

> [!IMPORTANT]
> Ce guide concerne la version interne du lanceur pour <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. L’archive ZIP de documentation ne contient aucun programme d’installation. Il vous faut votre propre exemplaire du jeu original sur <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita, acheté légalement, et le [logiciel système officiel](#4-configurer-le-logiciel-système). Si vous utilisez une mise à jour, son identifiant de titre doit correspondre à celui du jeu de base.

[Obtenir la liste de contrôle de votre édition](Setup.md) · [Choisir une méthode d'importation](Setup.md#méthodes-dimportation) · [Signaler un problème de configuration](../SUPPORT.md#signaler-un-problème-de-configuration)

[Configuration](#configuration) · [Premier lancement](#premier-lancement) · [Importation](#3-importer-le-jeu) · [Logiciel système](#4-configurer-le-logiciel-système) · [Prochain lancement](#lancer-une-deuxième-session) · [Mises à jour](#mises-à-jour)

[Liste de contrôle hors ligne et vérification des fichiers](Setup.md#créer-une-liste-de-contrôle-unique)

## Configuration

Le jeu a fonctionné sur les différentes configurations PC testées par le développeur. Le PC utilisé pour les mesures sous <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows disposait de 16 Go de mémoire vive.

🔎 **[8 GB RAM](ROADMAP.md#4-mesurer-les-performances-dun-pc-doté-de-8-gb-de-ram)** · Aucun test n’a encore été réalisé sur un PC doté de 8 Go de mémoire vive. La mémoire vidéo est comptée séparément.

| Élément | Configuration de développement actuelle |
| --- | --- |
| Système | <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. Le guide du lanceur recommande une installation <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 à jour. |
| Lanceur | <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft Edge WebView2 Runtime est requis séparément. Le paquet interne comprend <picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;.NET, l’interpréteur <picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python et les scripts auxiliaires. |
| Graphismes | <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan via <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU. Le GPU minimal et la quantité de VRAM nécessaire sont encore à l’étude. |
| Jeu | Votre propre exemplaire d’une édition <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita compatible en version 1.00. Le jeu de base suffit pour jouer normalement. L’[entraînement hors ligne](Profiles.md#entraînement-hors-ligne-et-résultats-locaux) nécessite la mise à jour officielle 1.02 portant le même identifiant de titre. |
| Logiciel système | Logiciel système officiel de la <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita. L’objectif est de prendre en charge la version 3.74 ou ultérieure. La version actuelle du lanceur n’accepte que la 3.74. |
| Importation | Un dossier de jeu ou un fichier PKG seul. Le traitement des archives [<picture><img src="../../../docs/marks/archive.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZIP](https://support.microsoft.com/en-us/windows/zip-and-unzip-files-8d28fa72-f2f9-712f-67df-f80cf89fd4e5), [<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z](https://www.7-zip.org/7z.html) et [<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR](https://www.rarlab.com/) nécessite une installation locale de <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip. |

### Comparer votre PC

Le portable de test fonctionne sous <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro avec un <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, 16 Go de RAM et deux processeurs graphiques. Vérifiez quel GPU le jeu a utilisé avant de comparer les fréquences d’images.

| Votre configuration | Référence la plus proche | Points à vérifier |
| --- | --- | --- |
| 🔋 <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon intégrée sur batterie | [Début de dix missions](Performance.md#campagne-de-tests-sur-radeon) | Comparez la même mission avec le même mode d’alimentation. |
| 🔌 <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon intégrée sur secteur | [Missions 1 et 7](Performance.md#nouveaux-tests-sur-secteur) | Comparez les essais d’une même ligne. Le test sur batterie utilisait une référence différente. |
| 💻 <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GeForce RTX 4060 Laptop GPU · 8 GB VRAM | [Opération 1](Performance.md#opération-1) | Ce test antérieur utilisait une autre version et une autre période de mesure. |
| 🔎 8 Go de RAM système | [Test matériel à effectuer](ROADMAP.md#4-mesurer-les-performances-dun-pc-doté-de-8-gb-de-ram) | Les essais prévus porteront sur un processeur à quatre cœurs et huit threads et un GPU doté de 4 Go de VRAM. Aucune estimation de la fréquence d’images n’est disponible. |

<sub>Votre matériel est différent ? [Comparez deux essais sur votre PC](Comparison.md#comparer-deux-essais) avec la même mission, les mêmes réglages et le même mode d’alimentation.</sub>

### Plateformes

[🗺️ Ordre des phases de développement](ROADMAP.md#ordre-des-portages) · [📊 Résultats des tests sous <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](Performance.md) · [🛟 Aide à la configuration](../SUPPORT.md#signaler-un-problème-de-configuration)

| Plateforme | Disponibilité |
| --- | --- |
| <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Windows x64** | Version de développement actuelle. <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 est recommandé. La compatibilité avec <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10 22H2 est visée. |
| <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Linux x86‑64** | Portage prévu en parallèle d’<picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android et des mods. Les premiers tests sont prévus sous <picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS avec <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. Le fonctionnement avec <picture><img src="../../../docs/marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine et <picture><img src="../../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Proton reste à vérifier. |
| <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Android** | [Portage prévu en parallèle de <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux et des mods](ROADMAP.md#11-planifier-le-portage-vers-android). Les appareils pris en charge et la configuration minimale restent à déterminer. |
| <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**macOS · Apple Silicon** | Portage prévu avec Vita Sync à la phase suivante. Les premiers tests viseront un <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mac M1 avec <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal. Les Mac <picture><img src="../../../docs/marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel ne figurent pas dans le plan actuel. |
| <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Nintendo Switch** | Après <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS, nous prévoyons un portage sur la console d’origine. L’affichage des symboles des boutons <picture><img src="../../../docs/marks/nintendo.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo sur PC n’exige pas de version pour console. |
| <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Wii U** | [À l’étude](ROADMAP.md#portage-éventuel-sur-wii-u). Nous pourrions envisager un portage après la phase consacrée à la <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch. |

<details open><summary><strong>🖥️ Configuration <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows et temps de rendu par image</strong></summary>

#### Plateformes et configuration requise

<p>La version interne actuelle fonctionne sous <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. À chaque étape, nous continuerons d’améliorer les performances, la stabilité, le lanceur et son interface.</p>

<p>Nous prévoyons de développer des mods en parallèle des portages sur <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux x86‑64 et <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android dès la première phase.</p>

<p>La phase suivante associera le portage sur <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS à l’intégration de Vita Sync. Nous prévoyons ensuite un portage sur la <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a> d’origine. Un portage sur <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U reste envisageable par la suite.</p>

<p>Le multijoueur n’est pas encore disponible. Il pourrait être lancé pendant le développement des mods et des versions pour <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux et <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android ou lors du portage sur <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS. Aucune date n’est fixée.</p>

[Phases de développement](ROADMAP.md#ordre-des-portages) · [Multijoueur](ROADMAP.md#multijoueur)

<p>Chaque plateforme nécessite un lanceur et un environnement d’exécution compatibles. Aucune version publique n’est disponible. Si une version est publiée sur <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a>, vérifiez le système d’exploitation, l’architecture du processeur et le numéro de version avant de la télécharger.</p>

<p>Les configurations envisagées serviront aux essais. Les exigences minimales, les fréquences d’images et les dates de sortie restent à confirmer. N’achetez pas de matériel sur la seule base de ces estimations.</p>

<p><strong>Phase 1.</strong> Sous <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux, nous testerons la compilation des shaders, le son et les commandes. Nous comparerons les temps de rendu par image avec ceux relevés sous <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows dans la même mission. Sur <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android, nous vérifierons d’abord le démarrage et la stabilité sur de longues sessions. La liste des appareils compatibles reste à définir.</p>

<p><strong>Phase 2.</strong> Sous <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS, nous comparerons les performances de <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal avec 8 et 16 Go de mémoire unifiée. Pour <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita Sync, nous devrons tester le transfert de la progression entre appareils et la gestion des conflits entre sauvegardes.</p>

<p><strong>Phase 3.</strong> Sur la <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch d’origine, nous comparerons les modes portable et téléviseur. Nous vérifierons la consommation de mémoire, la qualité de l’image et la réactivité des commandes. Nous déciderons ensuite s’il y a lieu de porter le jeu sur <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U.</p>

#### Matériel pour Windows

<p>Privilégiez <a href="https://www.microsoft.com/windows/windows-11"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11</a> x64. Pour <a href="https://learn.microsoft.com/en-us/windows/release-health/status-windows-10-22H2"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10 x64</a>, la compatibilité visée concerne la version 22H2. Vérifiez le pilote <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> et <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft Edge WebView2 Runtime</a>. L’arrivée à l’écran d’accueil confirme que le lanceur a démarré et chargé un profil. La configuration et le fonctionnement du jeu nécessitent des vérifications distinctes.</p>

<p>Les mesures actuelles sous <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows ont été réalisées avec 16 Go de RAM. Les tests avec 8 Go restent à effectuer. La mémoire vidéo est comptée séparément.</p>

<p>Le portable de test du projet utilise <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro, un <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Ryzen 5 7535HS, 16 Go de RAM et un <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NVIDIA GeForce RTX 4060 Laptop GPU avec 8 Go de mémoire vidéo.</p>

<p>Nous prévoyons aussi de tester une configuration plus modeste avec 4 cœurs, 8 threads, 8 Go de RAM et 4 Go de mémoire vidéo. Il reste à vérifier si elle permet de maintenir 30 ou 60 FPS.</p>

<p>Prévoyez de la place pour le jeu extrait, la mise à jour, le logiciel système, le cache des shaders et les profils. Vérifiez l’espace libre avant l’extraction, car l’archive et les fichiers extraits peuvent coexister pendant l’importation.</p>

#### Performances et temps de rendu par image

<p>Commencez à 30 FPS avec une résolution de rendu modérée. Comptez 33,3 ms par image à 30 FPS et 16,7 ms à 60 FPS. La moyenne peut masquer les saccades.</p>

<p>Dans « Suivi des performances », sélectionnez « Cadence des images ». Après la préparation des shaders, parcourez deux fois le même trajet sans changer les réglages d’alimentation, de résolution ou de VSync.</p>

<p>En cas de baisse de fréquence, réduisez la résolution de rendu d’un cran. Testez l’anticrénelage séparément. Sans amélioration, rétablissez la qualité initiale et vérifiez les tâches en arrière-plan et le mode d’alimentation.</p>
</details>

<details open><summary><strong>🗓️ Plateformes prévues et portages envisagés</strong></summary>

#### Tests Linux

<p>Pour les premiers essais, nous proposons <a href="https://ubuntu.com/about/release-cycle"><picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS</a> x86‑64, 16 Go de RAM et une carte graphique équipée d’un pilote <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. Cette configuration servira de référence pour la comparaison avec <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Nous testerons les autres distributions séparément.</p>

<p>Nous prévoyons de conserver <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> et <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. Nous testerons séparément <a href="https://docs.mesa3d.org/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mesa</a> et les pilotes des fabricants pour vérifier la compilation des shaders, le son, les commandes et la stabilité du temps de rendu par image.</p>

<p>La fenêtre du lanceur, les chemins des profils et le verrouillage des fichiers restent à adapter. Le fonctionnement avec <picture><img src="../../../docs/marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine et <picture><img src="../../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Proton n’a pas été vérifié.</p>

#### Android

<p>Le développement de la version <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android est prévu en parallèle de celui de la version <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux et des mods. Aucune version ni liste d’appareils compatibles n’est encore disponible.</p>

#### macOS et Apple Silicon

<p>Les premiers tests sont prévus sur un <a href="https://support.apple.com/en-us/111883"><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MacBook Air (M1, 2020)</a> sous <a href="https://support.apple.com/en-sg/120282"><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS Sequoia 15</a>. Nous comparerons les modèles avec 8 et 16 Go de mémoire unifiée, en commençant par celui de 16 Go. La version minimale de <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS reste à définir.</p>

<p>L’exécution native sur <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apple Silicon nécessite une version <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM64. Nous prévoyons d’utiliser <a href="https://developer.apple.com/metal/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal</a> et de convertir les shaders <a href="https://www.khronos.org/spirv/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V</a> en <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal Shading Language. Ne transférez pas le cache de shaders de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.</p>

<p>Le CPU et le GPU partagent la mémoire. Les essais porteront sur le transfert des textures, la consommation de mémoire et la fluidité une fois le portable à sa température de fonctionnement. Les Mac <picture><img src="../../../docs/marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel ne sont pas prévus pour le moment.</p>

<p>Nous prévoyons d’ajouter la synchronisation via Vita Sync en parallèle du portage sur <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS. Cette fonction n’est pas encore disponible.</p>

#### Nintendo Switch d’origine

<p>Après la phase <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS, nous prévoyons de porter le jeu sur la <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a> d’origine. Aucune version pour console n’est encore disponible. Les essais permettront de préciser la version du logiciel système, l’espace nécessaire et la fréquence d’images visée.</p>

<p>Nous devons évaluer les limites de mémoire, le rendu et les commandes, puis comparer les modes portable et TV. La compatibilité reste à confirmer.</p>

<p>Sur PC, la disposition « <picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console » détermine les symboles des boutons à l’écran. Si vous connectez des <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con ou une manette <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Pro Controller à votre ordinateur, utilisez la version PC.</p>

#### Wii U

<p>Nous pourrions étudier un portage sur <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U après la phase consacrée à la <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch. Aucun travail de développement n’est programmé.</p>
</details>

## Premier lancement

**Conservez ensemble tous les éléments de l’installation interne.** Démarrez <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified à partir du raccourci du lanceur. Le dossier de prévisualisation dépend d’autres éléments de l’installation pour charger les profils et préparer le jeu. Si vous avez déplacé ce seul dossier, [vérifiez l’installation](../SUPPORT.md#problèmes-au-démarrage-et-écrans-noirs) avant de modifier les données des joueurs.

1. **Créez un profil.** Choisissez un avatar et la langue de l’interface. Votre pseudo doit comporter de 10 à 24 caractères sans espaces. Seuls les caractères A–Z, a–z, 0–9 et les signes suivants (`! ? . _ -`) sont autorisés. Utilisez au moins une majuscule, un chiffre et l’un de ces signes. L’assistant enregistre votre progression au fur et à mesure. [Reprendre une configuration interrompue](Profiles.md#reprendre-la-configuration-du-profil).

   Le lanceur affiche les titres des fenêtres de sélection de fichiers et de dossiers dans la langue de l’interface. Les boutons standard comme « Ouvrir » et « Annuler » sont fournis par <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows et peuvent donc s’afficher dans une autre langue.
2. **Réglez l’affichage, les graphismes, le son, les commandes et le HUD.** Si vous souhaitez comparer les performances plus tard, commencez par les valeurs par défaut.
3. **Ouvrez « Préparer le jeu ».** Sélectionnez le jeu et le logiciel système dans l’ordre de votre choix. Vérifiez l’identifiant du titre détecté, choisissez une langue disponible, puis sélectionnez « Vérifier et appliquer ». Pendant la configuration initiale, « Suivant » applique aussi vos choix.
4. **Terminez la création du profil.** Sélectionnez « Suivant », consultez « Codes de triche » et « Informations », puis sélectionnez « Créer un profil ».
5. **Préparez les shaders.** Si nécessaire, choisissez « Compiler les shaders » sous « Jouer » sur l’écran d’accueil. Une mise à jour du pilote ou une réinitialisation du cache peut imposer une nouvelle compilation.
6. **Vérifiez le profil et l’édition actifs.** [Si « Jouer » reste verrouillé](../SUPPORT.md#pourquoi-le-bouton--jouer--est-il-verrouillé-), vérifiez les deux lignes de préparation sous le bouton.

### Choisir votre point de départ

<details><summary>J’ai un dossier, un fichier PKG ou une archive</summary>

Pour une nouvelle édition, sélectionnez le jeu de base et, si vous le souhaitez, la mise à jour régionale correspondante. L’ordre de sélection des fichiers est libre. Si vous ajoutez un fichier PUP, le lanceur installe d’abord le logiciel système. Le jeu de base est installé avant la mise à jour correspondante. L’entraînement exige la version 1.02 de cette édition. Si l’édition est déjà installée, [sélectionnez-la sans la réimporter](#5-vérifier-et-jouer). Pour un dossier, choisissez celui qui contient <code>sce_sys</code>. Un fichier PKG seul n’a pas besoin d’être placé dans un ZIP. Limitez chaque archive à une édition. Elle peut contenir le jeu de base, la mise à jour correspondante ou les deux. [Vérifiez la structure et les limites](#3-importer-le-jeu).

</details>

<details><summary>J'ai une sauvegarde ou seulement une mise à jour</summary>

Conservez votre sauvegarde Content Manager pour la restauration. Le lanceur ne peut pas l’importer directement. La mise à jour 1.02 nécessite aussi le jeu de base 1.00 portant le même identifiant de titre. [Identifier l’édition](Editions.md) · [Consultez les conditions de copie](#2-créer-une-copie-privée).

</details>

<details><summary>J’ai le jeu, mais il me manque le logiciel système de la <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita</summary>

Dans « Préparer le jeu », utilisez « Télécharger » ou sélectionnez votre propre fichier PUP. Le lanceur actuel vérifie le fichier PUP 3.74 séparément de la mise à jour du jeu. [Vérifiez la taille du fichier et son empreinte <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256](#4-configurer-le-logiciel-système).

</details>

## 1 Identifier votre exemplaire du jeu

[Comparer les identifiants des titres et les langues du jeu](Editions.md)

Vérifiez l’identifiant du titre sur la carte ou dans les métadonnées de l’application installée. Les deux dossiers doivent porter le même identifiant. La version de base est la 1.00 et la mise à jour facultative prise en charge est la 1.02. Un correctif seul ne permet pas de lancer le jeu. Sélectionnez l’édition par son identifiant avant de choisir la langue. Bien que toutes deux européennes, PCSB00213 et PCSB00232 proposent des langues différentes.

## 2 Créer une copie privée

Utilisez votre propre exemplaire du jeu. Choisissez une méthode d’exportation autorisée pour votre système et dans votre région. Conservez une copie distincte de vos sauvegardes.

- [Sauvegarde](https://manuals.playstation.net/document/en/psvita/cm/backup_pc.html) de la console. Sur un système où Content Manager Assistant est déjà disponible, connectez votre <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita au PC. Ouvrez « Content Manager → Copy Content → <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita System to PC → Applications », sélectionnez le jeu s’il est répertorié et copiez-le. Consultez les instructions de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony sur le [transfert d’applications](https://manuals.playstation.net/document/en/psvita/cm/app_pc.html) et la sauvegarde. Cette copie sert à la restauration. Le lanceur ne prend pas en charge l’importation d’une sauvegarde Content Manager.
- **Copie du dossier.** Si vous disposez déjà d’un accès autorisé aux fichiers lisibles du jeu sur votre <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita, cherchez le dossier du titre sous `gro0:app` pour une carte ou `ux0:app` pour un jeu installé. Copiez le dossier complet dans un nouveau répertoire du PC en conservant les noms des fichiers et l’arborescence. Si la mise à jour est installée, copiez séparément le dossier correspondant sous `ux0:patch`. Vérifiez que le transfert est terminé avant de déconnecter la console. Le [guide de démarrage rapide de <picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K](https://vita3k.org/quickstart) présente l’arborescence de la <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita. Les formats d’installation de cet émulateur diffèrent de ceux du lanceur.
- **Paquet existant.** Si vous avez déjà un fichier PKG compatible provenant d’une source autorisée, sélectionnez-le directement. Le lanceur ne récupère ni le jeu, ni les mises à jour, ni les licences manquantes. La vérification peut échouer avec des sauvegardes chiffrées, des copies incomplètes ou des exécutables modifiés. Les renommer ou les placer dans une archive ZIP ne les rendra pas compatibles.

Exemple pour l’édition <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;américaine. Sélectionnez chaque dossier contenant directement `sce_sys`. Gardez les originaux hors de la bibliothèque accessible en écriture.

```text
Base/PCSE00097/
  sce_sys/param.sfo
  eboot.bin
  build.psa
  …
Update/PCSE00097/
  sce_sys/param.sfo
  …
```

## 3 Importer le jeu

Créez un profil local. Ouvrez « Préparer le jeu », puis choisissez « Dossier » ou « Paquet ». Si le jeu de base et la mise à jour sont séparés, vous pouvez les sélectionner dans l’ordre de votre choix. S’ils se trouvent dans la même archive, gardez-les dans deux dossiers distincts. Changer d’identifiant de titre efface la sélection des sources. Avant de l’accepter, le lanceur lit les métadonnées locales et vérifie l’identifiant du titre et la version. Utilisez la version 1.00 du jeu de base et, si vous le souhaitez, la mise à jour 1.02. Même si la vérification réussit, il se peut que l’exécutable ou certaines ressources ne correspondent pas aux fichiers attendus.

Pour les archives ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z et <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR, installez [<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip](https://www.7-zip.org/) à l’emplacement <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows par défaut. L’archive doit contenir au plus un jeu de base et une mise à jour correspondante. Une version incompatible ou un deuxième jeu dans la même archive entraîne le rejet de toute la sélection. L’outil d’importation refuse les chemins en double et les entrées chiffrées. Extrayez séparément les archives imbriquées. Un fichier PKG seul s’importe directement.

**Si une archive <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR ne s’ouvre pas**, testez-la dans <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip et vérifiez l’identifiant du titre et la version de chaque élément. Le lanceur reconnaît désormais les entrées <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 ordinaires dont les champs de lien sont vides. Si le test réussit mais que le lanceur refuse toujours l’archive, [signalez le problème d’installation](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml). Précisez la version de <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip et la taille après décompression. Ne communiquez ni noms de fichiers, ni chemins d’accès, ni données du jeu.

### Vérifier l’espace nécessaire pour l’archive

📦 **Avant l’importation** · Dans <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip, ouvrez la racine de l’archive et sélectionnez toutes les entrées. Relevez le total de la colonne « Taille », en octets, qui correspond aux données décompressées. La colonne « Taille compressée » peut sous-estimer l’espace nécessaire.

| Points à vérifier | Limite ou condition |
| --- | --- |
| Contenu de l’archive | Jusqu’à 50 000 entrées et 8 GiB après décompression (8 589 934 592 octets). Aucune de ces deux limites n’augmente avec l’espace disque disponible. |
| Disque des fichiers temporaires | Taille après décompression plus 256 MiB. Si les fichiers extraits occupent 3 GiB, prévoyez 3 328 MiB d’espace temporaire. |
| Disque de la bibliothèque | Prévoyez de l’espace supplémentaire pour le jeu installé et les mises à jour. Si les deux emplacements sont sur le même disque, prévoyez la somme des deux volumes. [Voir les tailles mesurées](Performance.md#stockage-local). |

[Calculer l’espace temporaire sur <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](Setup.md#créer-une-liste-de-contrôle-unique) · Choisissez « Archive » et saisissez uniquement la taille en octets après décompression. Dans l’exemple ci-dessus, saisissez `3221225472`. Le calcul ne permet d’inspecter ni l’archive ni les disques.

## 4 Configurer le logiciel système

Utilisez un fichier PUP officiel non modifié de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified n’accepte actuellement que la version 3.74. À terme, nous visons la prise en charge de la version 3.74 et des suivantes. Nous prévoyons d’ajouter les versions plus récentes au fil des vérifications.

| Fichier | Résultat |
| --- | --- |
| Fichier PUP 3.74 d’origine de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony | Accepté si l’en-tête, la taille et l’empreinte <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 correspondent aux valeurs attendues. Le lanceur vérifie à nouveau le fichier local avant l’installation. |
| Une version ultérieure de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony | Attendez une version du lanceur qui la prenne explicitement en charge. Un numéro de version plus élevé ne garantit pas la compatibilité. |
| Fichier PUP ancien, modifié, incomplet ou inconnu | Refusé. Procurez-vous le fichier d’origine directement auprès de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Renommer un fichier ne change pas son contenu. |

Dans « Préparer le jeu », ouvrez la ligne « Logiciel système ». Choisissez « Télécharger » pour demander la mise à jour depuis la [page d’assistance <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation](https://www.playstation.com/en-us/support/hardware/psvita/system-software/) ou sélectionnez un fichier PUP local. La vérification locale fonctionne hors ligne. Télécharger le logiciel système n’installe aucun correctif du jeu.

**Si le logiciel système est toujours signalé comme manquant**, laissez le dossier existant en place. Le lanceur vérifie les informations sur la version installée et deux modules indispensables à l’aide de la même liste de fichiers que l’environnement d’exécution. Le nom du dossier ne suffit pas à confirmer que l’installation est complète. Sélectionnez à nouveau le fichier PUP d’origine ou choisissez « Télécharger », puis vérifiez l’indicateur du logiciel système.

La taille attendue du fichier PUP officiel 3.74 est de 133 834 240 octets. Les deux méthodes vérifient l’empreinte <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. Pour examiner votre fichier dans <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell, exécutez la commande suivante depuis le dossier qui le contient en remplaçant le nom de l’exemple par celui de votre fichier.

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath .\PSVUPDAT.PUP
```

<picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 · `6EF6DC8DA6DB026F28647713E473486D770087A605C52A8D751BFCA7478386CF`

## 5 Vérifier et jouer

[🔒 Le bouton « Jouer » est verrouillé](../SUPPORT.md#pourquoi-le-bouton--jouer--est-il-verrouillé-) · [🪟 Fenêtre vide ou écran noir](../SUPPORT.md#problèmes-au-démarrage-et-écrans-noirs)

1. Sélectionnez la langue du jeu. Choisissez « Vérifier et appliquer » pour enregistrer les modifications en attente ou « Vérifier » pour contrôler la configuration actuelle. Vous pouvez passer d’une édition installée à une autre sans les réimporter.
2. Vérifiez les indicateurs du jeu et du logiciel système. Si vous avez sélectionné une mise à jour, confirmez l’édition et la version.
3. Revenez au menu principal. Si « Compiler les shaders » apparaît sous « Jouer », sélectionnez cette option et attendez la fin de la compilation. Un changement d’édition ou une mise à jour du pilote graphique peut nécessiter un nouveau cache de shaders.
4. Vérifiez le profil actif, puis sélectionnez « Jouer ». Si le bouton reste verrouillé, suivez l’étape indiquée juste en dessous.

**Conserver l’édition sélectionnée.** Si la seule édition installée diffère de votre choix enregistré, le lanceur peut l’afficher temporairement. Pour la conserver, sélectionnez sa langue, même si elle est déjà en surbrillance, puis choisissez « Vérifier et appliquer ». Si vous annulez, l’édition enregistrée reste inchangée. Si vous disposez de plusieurs éditions et qu’aucune n’est sélectionnée, choisissez d’abord l’identifiant du titre.

Gardez confidentiels le jeu, le fichier PUP, les sauvegardes et les profils exportés. La vérification de l’empreinte confirme uniquement l’identité du fichier. Avant de partager une capture d’écran ou un rapport, masquez les chemins personnels et les notifications.

---

[Premiers pas](../README.md#premiers-pas) · [Premier lancement](#premier-lancement) · [Configurer les commandes](PLAYER.md#commandes)

[Configuration du jeu et premier lancement](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml)

### Lancer une deuxième session

Sélectionnez le profil d’après son nom et son avatar. Vérifiez l’édition dans « Préparer le jeu », puis choisissez « Jouer ». Les autres profils de ce PC peuvent réutiliser les fichiers préparés. Après une mise à jour du pilote ou un changement d’échelle de rendu, vérifiez si le lanceur demande à nouveau de préparer les shaders.

**Si le bouton « Jouer » est indisponible**, lisez l’étape indiquée juste en dessous. Ouvrez [« Préparer le jeu » → « Base de données »](Profiles.md#trouver-des-fichiers-dans-la-base-de-données) pour retrouver le paquet source ou le dossier préparé. Dans « Informations », recherchez « profils », « shaders » ou « HUD » pour consulter l’aide sans ouvrir le navigateur.

## Mises à jour

**De quelle version s’agit-il ?** La barre de titre et le menu du profil indiquent la version installée de <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified. La rubrique « Préparer le jeu » affiche la version du jeu et vérifie séparément le logiciel système de la <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita. Par exemple, il est normal de voir 3.74 à côté de 1.00 si vous jouez sans le correctif facultatif.

| Ce qui a changé | Points à vérifier |
| --- | --- |
| Version de <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified | Dans le menu du profil, sélectionnez le numéro de version pour lire les notes de la version installée, si elles sont disponibles. La fonction de recherche des mises à jour ne dispose d’aucune source dans cette version. [Exportez chaque profil de joueur](Profiles.md#sur-le-pc-dorigine) avant de changer de version. L’archive ZIP du dépôt ne permet pas de mettre à jour le lanceur. |
| Jeu de base · 1.00 | [Vérifiez l’identifiant du titre](Setup.md#choisir-votre-exemplaire-du-jeu). Si vous ne disposez que de la mise à jour, importez d’abord le jeu d’origine. Le paquet 1.00 ne nécessite aucun correctif. Les [tests en jeu](Editions.md#interpréter-les-résultats) font l’objet d’un suivi distinct. |
| Correctif officiel du jeu · 1.02 | Conservez le jeu de base 1.00. Vérifiez que l’identifiant du titre est le même sur les deux copies et [importez la mise à jour](#3-importer-le-jeu). Le téléchargement du logiciel système ne fournit pas ce correctif. |
| Logiciel système de la <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita · Uniquement la version 3.74 dans cette édition du lanceur | Ouvrez [« Préparer le jeu » → « Logiciel système »](#4-configurer-le-logiciel-système). Choisissez « Télécharger » ou utilisez un fichier PUP fourni par l’[assistance <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation](https://www.playstation.com/en-us/support/hardware/psvita/system-software/). Cette opération ne met pas le jeu à jour. |
| Pilote graphique | Sous « Jouer », vérifiez si les shaders sont prêts. Si leur préparation reste à faire, attendez qu’elle se termine avant de [comparer les performances](Comparison.md#comparer-deux-essais). |

<details>
<summary>Avant et après un changement de version</summary>

**Avant** · Terminez la session et revenez au lanceur. Conservez le profil exporté précédemment et enregistrez le nouvel export sous un autre nom. Les archives ZIP des profils contiennent des données personnelles et ne sont pas chiffrées. Gardez-les confidentielles.

**Après** · Vérifiez le joueur actif, l’identifiant du titre et la version du jeu. Suivez la [liste de contrôle du profil](Profiles.md#vérifier-le-transfert) pour comparer un point de contrôle connu, un préréglage du HUD et le nombre de trophées obtenus. Si votre progression vous paraît anormale, [attendez avant de faire une nouvelle sauvegarde](Profiles.md#progression-manquante).

Copiez ce bloc dans une note privée pour comparer deux sessions.

```text
Build du lanceur avant / après
ID du jeu et version du jeu avant / après
Vérification du logiciel système
Version du pilote et état de préparation des shaders
Point de contrôle, préréglage du HUD et nombre de trophées
Première différence constatée
```

</details>

**Une fonction ne marche plus ?** Si la même action fonctionnait dans une version précédente, [signalez une régression](Reports.md#cela-fonctionnait-il-auparavant-). Si la configuration n’a jamais abouti, [repérez la première étape bloquée](../SUPPORT.md#signaler-un-problème-de-configuration). Vous pouvez signaler ce que vous avez constaté sans réinstaller une ancienne version.

## Guide de référence du lanceur

<details open><summary><strong>🎮 Configuration du PC, profils et menu principal</strong></summary>

#### Windows 11, Windows 10 et configuration du PC

<p><strong>Configuration recommandée.</strong> Utilisez une installation officielle de <a href="https://www.microsoft.com/windows/windows-11"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11</a> x64 sous licence, activée et à jour. Les éditions Home et Pro conviennent aux PC personnels. Le lanceur ne nécessite aucun abonnement à <a href="https://www.microsoft.com/microsoft-365"><picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft 365</a>. Il ne demande pas de clé <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows et ne gère pas l’activation.</p>

<p>Compatibilité avec <a href="https://support.microsoft.com/en-us/windows/deployment/updates-lifecycle/windows-10-support-has-ended-on-october-14-2025"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10</a>. La prise en charge standard de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10 Home et Pro a pris fin le 14 octobre 2025. Les versions LTSC et les mises à jour de sécurité étendues suivent des calendriers distincts. La compatibilité dépend du numéro de build de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, des pilotes et des composants système. Les tests ne couvrent pas toutes les versions de Windows 10.</p>

<p><strong>Interface et jeu.</strong> Le paquet <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 inclut <picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;.NET. Les menus nécessitent <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft Edge WebView2 Runtime</a>. Si la fenêtre reste vide, vérifiez ce composant et, au besoin, réparez-le à l’aide du programme d’installation de <picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft. Le moteur de rendu du jeu nécessite un pilote <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. Procurez-vous les mises à jour du pilote auprès du fabricant de la carte graphique ou du PC.</p>

#### Premier lancement et personnalisation

<p>À la première utilisation ou lors de l’ajout d’un profil, sélectionnez l’icône en forme de crayon pour choisir l’un des 27 avatars. Choisissez la langue des menus. Votre pseudo doit comporter 10 à 24 caractères sans espaces. Utilisez uniquement des lettres de l’alphabet anglais, des chiffres et les symboles <code>! ? . _ -</code> avec au moins une majuscule, un chiffre et l’un de ces symboles.</p>

<p>Neuf segments indiquent la progression. Après avoir choisi votre pseudo, réglez l’affichage, les graphismes, le son, les commandes et le HUD. Passez ensuite aux rubriques « Préparer le jeu », « Codes de triche » et « Informations ». L’activation des codes de triche est facultative.</p>

<p>Les réglages sont enregistrés au fur et à mesure. Utilisez « Retour » et « Suivant » pour changer d’étape. Une fois le pseudo enregistré, la configuration reprend à la prochaine ouverture du lanceur. « Créer le profil » ouvre le menu principal.</p>

<p>Le premier profil est obligatoire. Pour supprimer un profil supplémentaire en cours de création, sélectionnez « Annuler » sous la barre de progression, puis « Interrompre » au bout de deux secondes. Vérifiez ensuite quel profil est actif.</p>

#### Menu principal et étapes du lancement

<p><strong>Premiers pas.</strong> Choisissez un profil dans le menu principal. Si « Jouer » est indisponible, consultez les indications sous le bouton. Vérifiez le jeu et le logiciel système, puis préparez les shaders. Vous pouvez régler l’affichage, les graphismes, les commandes, le HUD et le son avant de lancer une mission.</p>

<p><strong>Enregistrement des modifications.</strong> Les paramètres standard s’appliquent dès leur modification. Choisissez « Enregistrer » pour les conserver. Si une confirmation apparaît en quittant le menu, choisissez « Enregistrer » ou « Annuler ». Les préréglages nommés se créent séparément.</p>

<p><a href="PLAYER.md#musique-du-menu">Musique du menu</a>. Sur l’écran d’accueil, sélectionnez le disque pour mettre la lecture en pause ou la reprendre. Si le morceau ne se charge pas, sélectionnez à nouveau le disque pour réessayer. Pour changer de position, faites glisser la souris ou le doigt sur la forme d’onde. Au clavier, une fois le bouton du disque sélectionné, appuyez sur <kbd>Tab</kbd> pour atteindre la barre de lecture. Utilisez les flèches gauche et droite pour reculer ou avancer d’une seconde à la fois. À la manette, sélectionnez la barre de lecture, appuyez sur « Confirmer », puis sur la gauche ou la droite de la croix directionnelle. Appuyez sur « Confirmer » ou « Retour » pour terminer.</p>

<p><strong>Liens et disponibilité.</strong> En bas de l’écran d’accueil, le code QR de gauche ouvre <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>. Le mur des soutiens renvoie à <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a>. En haut de la rubrique « Informations », les trois codes QR ouvrent le <a href="https://github.com/VasyanVC">profil <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub de <picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>, <a href="https://github.com/VasyanVC/Reclassified"><picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> et <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a>. Pour ouvrir le dépôt privé de <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified, connectez-vous à <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub avec un compte qui y a accès. L’archive ZIP du dépôt contient la documentation et les ressources d’assistance. Elle ne contient aucune version jouable. Les modifications et Native Sync ne sont pas encore disponibles. Le menu affiche actuellement le nom « Native Sync ». La <a href="ROADMAP.md#ordre-des-portages">feuille de route</a> prévoit l’intégration de Vita Sync.</p>

[<picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Abonnement mensuel ↗](https://boosty.to/vasyanvc) · [₽ Don ponctuel ↗](https://boosty.to/vasyanvc/donate) · [Comment soutenir le projet](Projects.md#comment-soutenir-le-projet)
</details>

<details open><summary><strong>📦 Paquets, archives et fichiers temporaires</strong></summary>

#### Votre jeu et le logiciel système

<p><strong>Fichiers sources.</strong> Dans « Préparer le jeu », choisissez un dossier ou un paquet issu de votre propre exemplaire. Si la loi et votre licence le permettent, vous pouvez en créer une image locale. Vérifiez la région et la version de la mise à jour. Les paquets de différentes éditions peuvent être incompatibles.</p>

<p><strong>Logiciel système.</strong> Le logiciel système doit être obtenu séparément. Respectez les conditions du fournisseur pour son acquisition et son utilisation. Consultez la rubrique « Logiciel système » pour installer le fichier PUP.</p>

<p><strong>Vérification.</strong> Sélectionnez « Vérifier » pour actualiser l’état des fichiers installés. L’état « Prêt » indique que les contrôles techniques de compatibilité ont réussi. Ces contrôles ne permettent pas d’établir la provenance des fichiers et ne confèrent aucun droit. La base de données indique où se trouvent la source et les données préparées.</p>

<p><strong>Sauvegardes.</strong> Créez un profil ou importez votre propre archive. Sauvegardez votre progression avant toute importation ou réinitialisation. Conservez votre jeu d’origine, ses mises à jour et vos fichiers personnels en dehors de la bibliothèque de travail.</p>

#### Configuration du jeu et vérification des versions

<p><strong>Premiers pas.</strong> Sélectionnez le dossier ou le paquet du jeu et le logiciel système dans l’ordre de votre choix. La version 1.00 suffit pour jouer normalement. L’entraînement exige la mise à jour 1.02 correspondante. Sélectionnez une langue et choisissez « Vérifier et appliquer ». Lors de la configuration initiale, « Suivant » applique aussi ces modifications.</p>

<p><strong>Éditions régionales.</strong> PCSE00097 (<picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;États-Unis), PCSB00213 (<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europe), PCSB00232 (<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russie et <picture><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Pologne) et PCSG00135 (Japon) utilisent des dossiers distincts. La version 1.00 nécessite un environnement d’exécution adapté à la région. La mise à jour facultative 1.02 doit correspondre à la région du jeu. Les langues disponibles varient selon l’édition. Certaines améliorations et certains codes de triche sont conçus pour la version 1.02.</p>

<p><strong>Changement d’édition.</strong> Dans « Préparer le jeu », sélectionnez une édition installée et une langue disponible. Vous pouvez changer d’édition sans réimporter les mêmes fichiers. Choisissez « Vérifier et appliquer », puis vérifiez si les shaders sont prêts. Le profil actif mémorise votre choix. Utilisez des profils distincts pour séparer les progressions.</p>

<p><strong>Dossiers et paquets.</strong> Si vous avez déjà extrait les données, sélectionnez le dossier du jeu. Le sélecteur de paquets affiche les fichiers PKG, ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z et <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. L’extension permet de sélectionner un fichier, mais son contenu doit respecter l’arborescence attendue. Une mise à jour ne remplace pas le jeu de base. Vous pouvez sélectionner les fichiers dans l’ordre de votre choix. Si la sélection comprend un fichier PUP, le lanceur installe d’abord celui-ci, puis le jeu de base et enfin la mise à jour correspondante.</p>

<p><strong>Si la vérification échoue.</strong> Vérifiez que le dossier est accessible, que le disque dispose d’espace libre et que la version du paquet correspond à celle attendue. Sauvegardez votre progression avant de relancer l’importation. Évitez d’ajouter des fichiers issus de l’installation d’un autre joueur. <a href="Editions.md#trouver-une-langue-de-jeu">Vérifiez les langues de chaque identifiant de titre</a> avant d’importer une autre édition.</p>

#### Importer des fichiers ZIP, 7z, RAR et PKG

<p><strong>Utilisation du lanceur.</strong> Dans « Préparer le jeu », choisissez l’option d’importation d’un paquet. Pour les fichiers ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z et <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR, cette version utilise <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> pour <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows installé à l’emplacement <code>C:\Program Files\7-Zip\7z.exe</code>. Vous pouvez sélectionner directement un fichier PKG sans le placer au préalable dans une archive ZIP.</p>

<p><strong>Combinaisons possibles.</strong> Utilisez une seule édition par archive. Incluez un jeu de base et une mise à jour ou un seul des deux. Le lanceur recherche les fichiers PKG et les dossiers contenant sce_sys/param.sfo. Si le jeu se trouve dans une archive ZIP imbriquée, extrayez d’abord celle-ci séparément.</p>

<p><strong>Extraction manuelle.</strong> Ouvrez votre archive dans <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip, choisissez « Extraire » et sélectionnez un dossier vide distinct. Conservez l’arborescence. Si vous obtenez un fichier PKG, sélectionnez-le dans le lanceur. Pour un jeu décompressé, choisissez le dossier qui contient directement sce_sys. Ne fusionnez pas les dossiers de différentes éditions.</p>

#### Limites d’importation et fichiers temporaires

<p><strong>Avant l’extraction.</strong> Le lanceur vérifie le contenu de l’archive. Il refuse les entrées chiffrées, les liens, les chemins en double et ceux qui pointent hors du dossier de destination. Dans cette version du lanceur, chaque archive importée est limitée à 50 000 entrées et à un total de 8 GiB de données non compressées.</p>

<p><strong>Espace disque disponible.</strong> Le disque qui héberge les fichiers temporaires doit pouvoir accueillir les données décompressées et disposer d’au moins 256 MiB supplémentaires. La bibliothèque de travail occupe aussi de l’espace à sa destination. Vérifiez le disque des fichiers temporaires de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows même si la bibliothèque se trouve sur un autre disque.</p>

<p><strong>Après l’extraction.</strong> L’extraction est limitée à cinq minutes. Le lanceur vérifie ensuite les chemins obtenus, les types de paquets et les éditions. Le nettoyage habituel supprime le dossier de travail temporaire. Ces contrôles ne prouvent pas l’authenticité des contenus. Utilisez des archives de source fiable.</p>
</details>

<details open><summary><strong>💾 Logiciel système, langues et stockage</strong></summary>

#### Téléchargement et installation du logiciel système

<p><strong>Deux méthodes d’installation.</strong> Sélectionnez un fichier .pup local ou choisissez « Télécharger ». Dans les deux cas, le lanceur compare actuellement la taille et l’empreinte <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a> du fichier officiel <a href="https://www.playstation.com/en-ca/legal/ps-vita-system-software-license-agreement/"><picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita</a> 3.74 aux valeurs de référence. Il refuse le fichier en cas d’écart.</p>

<p><strong>Fonctionnement du téléchargement.</strong> Le lanceur interroge la page du fournisseur pour y repérer la mise à jour système. Sa disponibilité dépend du fournisseur. Les adresses, la disponibilité selon la région et les conditions peuvent changer. Si le téléchargement échoue, vous pouvez sélectionner un fichier compatible obtenu légalement auparavant. Le lien PSVUPDAT.PUP ouvre la page de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony consacrée au logiciel système. Si le lanceur signale toujours des fichiers manquants, laissez le dossier en place. <a href="#4-configurer-le-logiciel-système">Réinstallez le logiciel système</a> à l’aide de l’option « Télécharger » ou du fichier PUP 3.74 d’origine. Le lanceur vérifie les informations de version et deux modules indispensables.</p>

<p><strong>Mises à jour séparées.</strong> Le logiciel système et les mises à jour du jeu ont des fonctions distinctes. Installer l’un ne met pas l’autre à jour. Le téléchargement du logiciel système ne fournit ni niveaux, ni sauvegardes, ni mise à jour du jeu.</p>

#### Langue du lanceur, langue du jeu et région

<p><strong>Langue du lanceur.</strong> Lorsque vous appliquez une langue au jeu, le lanceur et la superposition adoptent aussi cette langue. Vous pouvez ensuite changer la langue de l’interface dans le menu du profil. Le profil actif mémorise ce choix. Il s’applique aux libellés, aux messages, à l’invite pour passer les vidéos et aux notifications locales de trophées. Il ne modifie ni les textes, ni les dialogues, ni les vidéos du jeu.</p>

<p><strong>Langue du jeu.</strong> Le lanceur vérifie que la langue choisie figure parmi celles détectées dans l’installation. Si une langue manque, vérifiez votre édition et vos fichiers. Le sélecteur ne télécharge pas de traductions et ne fournit pas les voix manquantes.</p>

<p><strong>Région et transferts.</strong> Les éditions se distinguent par leur région. Conservez une copie de vos sauvegardes avant de les transférer d’une édition à une autre. Une langue commune ne garantit pas la compatibilité de votre progression ou de votre mise à jour avec une autre version.</p>

#### Base de données, fichiers de travail et sauvegardes

<p><strong>Emplacement des fichiers.</strong> Ouvrez « Préparer le jeu » → « Base de données ». Choisissez une édition installée pour retrouver le paquet source, les fichiers extraits, les médias, les ressources, le logiciel système, le profil, le lanceur et les diagnostics. « Afficher » sélectionne un fichier et « Ouvrir » ouvre un dossier. Les éléments affichés dépendent des données disponibles.</p>

<p><strong>Écritures sur le disque.</strong> L’importation, l’extraction, la préparation, les modifications des paramètres et les sessions de jeu créent ou modifient des fichiers locaux. Conservez des copies distinctes de l’image d’origine du jeu et de la mise à jour système. La bibliothèque sert d’espace de travail.</p>

<p><strong>Avant de déplacer les fichiers.</strong> Quittez le jeu et attendez la fin des opérations sur les fichiers. Exportez séparément chaque profil à conserver. Après le déplacement, vérifiez que la bibliothèque est détectée, que les profils se chargent et que votre progression est intacte avant de supprimer les anciennes copies.</p>
</details>

---

<sub>[↑ Retour au premier lancement](README.md#premier-lancement) · [Tous les guides](README.md) · [Obtenir de l’aide](../SUPPORT.md#diagnostic-par-symptôme)</sub>
