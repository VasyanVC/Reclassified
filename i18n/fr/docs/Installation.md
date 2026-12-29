# De votre exemplaire du jeu sur PS Vita au premier lancement

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Installation.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Installation.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Installation.md) **[<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](Installation.md)** [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Installation.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Installation.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Installation.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Installation.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#premiers-pas) › [Tous les guides](README.md) › [🎮 Premier lancement](README.md#premier-lancement)</sub>

> [!IMPORTANT]
> Ce guide couvre le lanceur interne <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. La documentation ZIP ne contient aucun installateur. Vous avez besoin de votre propre copie légalement achetée du jeu <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita original et du logiciel système officiel. Si vous utilisez une mise à jour, joignez son titre ID au jeu de base. · [logiciel du système officiel](#4-configurer-le-logiciel-système)

[Obtenir la liste de contrôle de votre édition](Setup.md) · [Choisir une méthode d'importation](Setup.md#méthodes-dimportation) · [Signaler un problème de configuration](../SUPPORT.md#signaler-un-problème-de-configuration)

[Configuration](#configuration) · [Premier lancement](#premier-lancement) · [Importation](#3-importer-le-jeu) · [Logiciels système](#4-configurer-le-logiciel-système) · [Prochain lancement](#lancer-une-deuxième-session) · [Mises à jour](#mises-à-jour)

[Liste de contrôle hors ligne et vérification des dossiers](Setup.md#créer-une-liste-de-contrôle-unique)

## Configuration

Nous prévoyons de tester un PC avec 8 GB du système RAM. Les essais <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows à ce jour ont utilisé 16 GB. Les performances stables à 8 GB restent non vérifiées. La mémoire vidéo est séparée.

| Objet | Configuration de développement actuelle |
| --- | --- |
| Système | <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. Le guide du lanceur recommande une installation Windows 11 à jour. |
| Lanceur | <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft Edge WebView2 Runtime est requis séparément. Le paquet interne comprend.<picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NET, l'interpréteur <picture><img src="../../../docs/marks/python.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Python et les scripts de support. |
| Graphismes | <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan à <picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3 GPU. GPU minimum et VRAM sont encore en cours d'évaluation. |
| Jeu | Votre propre édition <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita correspondante à 1.00. Le jeu normal fonctionne avec le jeu de base. La pratique hors ligne nécessite la mise à jour officielle 1.02 pour le même titre ID. · [Entraînement hors ligne](Profiles.md#entraînement-hors-ligne-et-résultats-locaux) |
| Logiciels système | Logiciel système officiel <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita. Cible 3.74 ou ultérieure. Version actuelle 3.74 seulement. |
| Importation | Un répertoire de jeu ou de gestion autonome PKG. [<picture><img src="../../../docs/marks/archive.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ZIP](https://support.microsoft.com/en-us/windows/zip-and-unzip-files-8d28fa72-f2f9-712f-67df-f80cf89fd4e5), [<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z](https://www.7-zip.org/7z.html) et [<picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR](https://www.rarlab.com/) utilise une installation locale de <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip. |

### Comparer votre PC

L'ordinateur portable de test exécute <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro avec un <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, 16 GB de RAM et deux processeurs graphiques. Vérifiez quel GPU le jeu utilisé avant de comparer les taux d'images.

| Votre configuration | Référence la plus proche | Quoi vérifier |
| --- | --- | --- |
| 🔋 <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon intégré sur batterie | [Dix entrées de mission](Performance.md#campagne-de-tests-sur-radeon) | Comparez le même mode de mission et de puissance. |
| 🔌 <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon intégré sur la puissance AC | [Missions 1 et 7](Performance.md#nouveaux-tests-sur-secteur) | Comparer fonctionne dans la même rangée. Le test de la batterie a utilisé un niveau de référence différent. |
| 💻 <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GeForce RTX 4060 Ordinateur portable GPU · 8 GB VRAM | [Opération 1](Performance.md#opération-1) | Ce test historique a utilisé une version différente et une fenêtre d'échantillonnage. |
| 🔎 Système 8 GB RAM | [Essai matériel en attente](ROADMAP.md#4-mesurer-les-performances-dun-pc-doté-de-8-gb-de-ram) | Les essais prévus porteront sur un processeur à quatre cœurs et huit threads et un GPU doté de 4 GB de VRAM. Aucune estimation du nombre de FPS n’est disponible. |

<sub>Différent matériel? Comparez deux fonctionne sur votre propre PC avec la même mission, les mêmes paramètres et le même mode de puissance. · [Comparer deux essais sur votre PC](Comparison.md#comparer-deux-essais)</sub>

### Plateformes

[🗺️ Étapes du développement](ROADMAP.md#ordre-des-portages) · [📊 Résultats des essais <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](Performance.md) · [🛟 Aide à la configuration](../SUPPORT.md#signaler-un-problème-de-configuration)

| Plateforme | Disponibilité |
| --- | --- |
| <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Windows x64** | La version de développement actuelle. <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 est recommandée. Windows 10 22H2 est une cible de compatibilité. |
| <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Linux x86‑64** | Prévu aux côtés de <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android et mods. Les premiers essais sont prévus pour <picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS avec <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. <picture><img src="../../../docs/marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine et <picture><img src="../../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Proton restent non vérifiés. |
| <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Android** | Prévu aux côtés de [<picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux](ROADMAP.md#11-planifier-le-portage-vers-android) et mods. Les appareils pris en charge et les exigences minimales doivent encore être déterminés. |
| <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**macOS · Apple Silicon** | Prévu avec Vita Sync dans la prochaine phase. La première cible est un <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mac M1 avec <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal. Les Mac <picture><img src="../../../docs/marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel sont en dehors du plan actuel. |
| <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Nintendo Switch** | Nous planifions un port vers la console d'origine après le port <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS. L'utilisation d'invites de bouton <picture><img src="../../../docs/marks/nintendo.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo sur PC ne nécessite pas de version console. |
| <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;**Wii U** | Nous pouvons explorer un port après la phase <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch. · [À l’étude](ROADMAP.md#portage-éventuel-sur-wii-u) |

<details open><summary><strong>🖥️ Spécifications et durées du cadre <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows</strong></summary>

#### Plateformes et configuration requise

<p>La version interne actuelle fonctionne sous <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. À chaque étape, nous continuerons d’améliorer les performances, la stabilité, le lanceur et son interface.</p>

<p>Nous prévoyons de développer des mods en parallèle des portages sur <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux x86‑64 et <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android dès la première phase.</p>

<p>La phase suivante associera le portage sur <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS à l’intégration de Vita Sync. Nous prévoyons ensuite un portage sur la <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a> d’origine. Un portage sur <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U reste envisageable par la suite.</p>

<p>Le multijoueur n’est pas encore disponible. Il pourrait être lancé pendant le développement des versions <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux et <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android et des mods ou lors de la phase <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS. Aucune date n’est fixée.</p>

[Phases de développement](ROADMAP.md#ordre-des-portages) · [Multijoueur](ROADMAP.md#multijoueur)

<p>Chaque plateforme a besoin d'un lanceur compatible et d'un temps d'exécution. Aucune version publique n'est disponible. Si une version est publiée sur <a href="https://github.com/VasyanVC/Reclassified/releases"><picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Releases</a>, vérifiez le système d'exploitation, l'architecture CPU et la version avant de la télécharger.</p>

<p>Les configurations envisagées serviront aux essais. Les exigences minimales, les fréquences d’images et les dates de sortie restent à confirmer. N’achetez pas de matériel sur la seule base de ces estimations.</p>

#### Matériel pour Windows

<p>Préférez <a href="https://www.microsoft.com/windows/windows-11"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11</a> x64. La cible de compatibilité <a href="https://learn.microsoft.com/en-us/windows/release-health/status-windows-10-22H2">Windows 10 x64</a> est 22H2. Vérifiez le pilote <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a> et <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft Edge WebView2 Runtime</a>. Rejoindre l'écran d'accueil confirme que le lanceur a démarré et chargé un profil. La configuration du jeu et le gameplay nécessitent des vérifications séparées.</p>

<p>Les mesures <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows actuelles utilisent 16 GB du système RAM. Les essais à 8 GB sont toujours en cours. La mémoire vidéo est séparée.</p>

<p>Le portable de test du projet utilise <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro, un <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Ryzen 5 7535HS, 16 Go de RAM et un <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NVIDIA GeForce RTX 4060 Laptop GPU avec 8 Go de mémoire vidéo.</p>

<p>Autre cible de test avec 4 cœurs, 8 threads, 8 Go de RAM et 4 Go de mémoire vidéo. 30 ou 60 FPS stables à confirmer.</p>

<p>Prévoyez de la place pour le jeu extrait, la mise à jour, le logiciel système, le cache des shaders et les profils. Vérifiez l’espace libre avant l’extraction, car l’archive et les fichiers extraits peuvent coexister pendant l’importation.</p>

#### Performances et temps de trame

<p>Commencez à 30 FPS et basse résolution. Comptez 33,3 ms par image à 30 FPS et 16,7 ms à 60 FPS. La moyenne peut masquer les saccades.</p>

<p>Dans « Suivi des performances », sélectionnez « Cadence des images ». Après la préparation des shaders, parcourez deux fois le même trajet sans changer les réglages d’alimentation, de résolution ou de VSync.</p>

<p>En cas de baisse de fréquence, réduisez la résolution de rendu d’un cran. Testez l’anticrénelage séparément. Sans amélioration, rétablissez la qualité initiale et vérifiez les tâches en arrière-plan et le mode d’alimentation.</p>
</details>

<details open><summary><strong>🗓️ Plans de plates-formes et éventuels ports futurs</strong></summary>

#### Tests Linux

<p>Pour les premiers essais, nous proposons <a href="https://ubuntu.com/about/release-cycle"><picture><img src="../../../docs/marks/ubuntu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ubuntu 24.04 LTS</a> x86‑64, 16 Go de RAM et une carte graphique équipée d’un pilote <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. Cette configuration servira de référence pour la comparaison avec <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Nous testerons les autres distributions séparément.</p>

<p>Nous prévoyons de conserver <a href="https://github.com/libsdl-org/SDL"><picture><img src="../../../docs/marks/libsdl-org.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SDL3</a> et <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan. Nous testerons séparément <a href="https://docs.mesa3d.org/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Mesa</a> et les pilotes des fabricants pour vérifier la compilation des shaders, le son, les commandes et la stabilité du temps de rendu par image.</p>

<p>La fenêtre du lanceur, les chemins des profils et le verrouillage des fichiers restent à adapter. Le fonctionnement avec <picture><img src="../../../docs/marks/wine.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wine et <picture><img src="../../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Proton n’a pas été vérifié.</p>

#### Android

<p>Les travaux sur <picture><img src="../../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android sont prévus aux côtés de <picture><img src="../../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux et de mods. Aucune version ou liste de compatibilité de l'appareil n'est encore disponible.</p>

#### macOS et Apple Silicon

<p>Les premiers tests sont prévus sur un <a href="https://support.apple.com/en-us/111883"><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;MacBook Air (M1, 2020)</a> sous <a href="https://support.apple.com/en-sg/120282"><picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS Sequoia 15</a>. Nous comparerons les modèles avec 8 et 16 Go de mémoire unifiée, en commençant par celui de 16 Go. La version minimale de macOS reste à définir.</p>

<p>L’exécution native sur <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Apple Silicon nécessite une version <picture><img src="../../../docs/marks/arm.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;ARM64. Nous prévoyons d’utiliser <a href="https://developer.apple.com/metal/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal</a> et de convertir les shaders <a href="https://www.khronos.org/spirv/"><picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SPIR-V</a> en <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Metal Shading Language. Ne transférez pas le cache de shaders de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows.</p>

<p>Le CPU et le GPU partagent la mémoire. Les essais porteront sur le transfert des textures, la consommation de mémoire et la fluidité une fois le portable à sa température de fonctionnement. Les Mac <picture><img src="../../../docs/marks/intel.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Intel ne sont pas prévus pour le moment.</p>

<p>Nous prévoyons d’ajouter la synchronisation via Vita Sync en parallèle du portage sur <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS. Cette fonction n’est pas encore disponible.</p>

#### Nintendo Switch d’origine

<p>Après la phase <picture><img src="../../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS, nous prévoyons de porter le jeu sur la <a href="https://www.nintendo.com/us/gaming-systems/switch/"><picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch</a> d’origine. Aucune version pour console n’est encore disponible. Les essais permettront de préciser la version du logiciel système, l’espace nécessaire et la fréquence d’images visée.</p>

<p>Nous devons évaluer les limites de mémoire, le rendu et les commandes, puis tester les modes portable et TV. La compatibilité reste à confirmer.</p>

<p><picture><img src="../../../docs/marks/controller.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Portable Console règle les icônes sur PC. Utilisez la version PC avec <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Joy-Con ou <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Pro Controller connecté au PC.</p>

#### Wii U

<p>Nous pouvons explorer un port <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U après la phase <picture><img src="../../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch. Aucun travail de développement n'est prévu.</p>
</details>

## Premier lancement

**Conservez l'installation interne ensemble.** Démarrez <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified depuis son raccourci lanceur. Le dossier de prévisualisation dépend d'autres parties de l'installation pour charger les profils et préparer le jeu. Si vous avez déplacé juste ce dossier, vérifiez l'installation avant de modifier les données du joueur. · [vérifier l'installation](../SUPPORT.md#problèmes-au-démarrage-et-écrans-noirs)

1. Créez un profil. Choisissez un avatar et la langue de l’interface. Votre pseudonyme doit comporter 10 à 24 caractères sans espaces. Seuls les lettres (A–Z, a–z), les chiffres (0–9) et les symboles `! ? . _ -` sont autorisés. Utilisez au moins une majuscule, un chiffre et l’un de ces symboles. L’assistant enregistre votre progression au fur et à mesure. [Reprendre une configuration interrompue](Profiles.md#reprendre-la-configuration-du-profil).

   Le lanceur utilise votre langue d'interface pour les titres des fichiers et des dossiers. <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows fournit des boutons standard tels qu'Open et Annuler, de sorte que leur langue peut différer.
2. **Choisissez l'affichage, les graphiques, le son, les commandes et les paramètres HUD.** Commencez par des valeurs par défaut si vous voulez comparer les performances plus tard.
3. Ouvrez la configuration du jeu. Sélectionnez votre jeu et votre logiciel système dans l'un ou l'autre ordre. Confirmez le titre détecté ID, sélectionnez une langue disponible et choisissez Vérifier et appliquer. Lors de la configuration initiale, Next applique également vos choix.
4. **Finissez la création du profil.** Sélectionnez Suivant, consultez Cheats and Information, puis sélectionnez Créer le profil.
5. **Préparez des shaders.** Sur l'écran d'accueil, choisissez Shader Compilation sous Play si vous êtes invité. Une mise à jour du pilote ou une réinitialisation du cache peut nécessiter une autre compilation.
6. **Confirmez le profil actif et l'édition.** Si Play reste verrouillé, vérifiez les deux lignes de préparation en dessous. · [Si Lecture reste verrouillée](../SUPPORT.md#pourquoi-le-bouton--jouer--est-il-verrouillé-)

### Choisir votre point de départ

<details><summary>J'ai un dossier, un PKG ou une archive</summary>

Pour une nouvelle édition, sélectionnez le jeu de base et, en option, la mise à jour régionale correspondante. Vous pouvez sélectionner des fichiers dans n'importe quel ordre. Si vous incluez un PUP, le lanceur installe d'abord le logiciel système. Il installe le jeu de base avant la mise à jour correspondante. La pratique exige 1.02 pour cette édition. Si l'édition est déjà installée, basculez sans l'importer à nouveau. Pour un dossier, choisissez le répertoire contenant <code>sce_sys</code>. Un seul PKG n'a pas besoin d'emballage ZIP. Utilisez une édition par archive. Vous pouvez emballer le jeu de base, sa mise à jour correspondante ou les deux. Vérifiez la mise en page et les limites. · [commuter sans l'importer à nouveau](#5-vérifier-et-jouer) · [Vérifier la disposition et les limites](#3-importer-le-jeu)

</details>

<details><summary>J'ai une sauvegarde ou seulement une mise à jour</summary>

Gardez une sauvegarde de Content Manager pour la récupération. Le lanceur ne peut pas l'importer directement. Une mise à jour 1.02 nécessite également une base 1.00 avec le même titre ID. [Identifier l'édition](Editions.md) · [Examiner les exigences en matière de copie](#2-créer-une-copie-privée).

</details>

<details><summary>J'ai le jeu mais j'ai toujours besoin du logiciel système <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita</summary>

Dans la configuration du jeu, utilisez Télécharger ou sélectionnez votre propre PUP. La version actuelle vérifie le 3.74 PUP séparément de la mise à jour du jeu. Vérifiez la taille du fichier et <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. · [Vérifier la taille du fichier et son empreinte SHA-256](#4-configurer-le-logiciel-système)

</details>

## 1 Identifier votre exemplaire du jeu

[Comparer les identifiants des titres et les langues du jeu](Editions.md)

Vérifiez le titre ID sur la carte ou dans les métadonnées de l'application installée. Utilisez le même ID pour les deux dossiers. La base est 1.00 et la mise à jour optionnelle supportée est 1.02. Un patch seul ne peut pas démarrer le jeu. Choisissez l'édition par ID avant de choisir une langue. PCSB00213 et PCSB00232 ont des ensembles de langages différents, bien que les deux soient des versions européennes.

## 2 Créer une copie privée

Utilisez votre propre copie du jeu. Choisissez une méthode d'exportation permise pour votre système et votre emplacement. Gardez une sauvegarde séparée.

- **Une sauvegarde de la console.** Sur un système avec Content Manager Assistant déjà disponible, connectez votre <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita au PC, ouvrez Content Manager → Copier le contenu → <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita System au PC → Applications, sélectionnez le jeu si listé et copiez-le. Vérifiez les instructions de transfert et de sauvegarde de l'application <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. C'est une copie de récupération. Une sauvegarde Content Manager n'est pas une importation de lanceur prise en charge. · [transfert d'une demande](https://manuals.playstation.net/document/en/psvita/cm/app_pc.html) · [instructions de sauvegarde](https://manuals.playstation.net/document/en/psvita/cm/backup_pc.html)
- **Décharge de dossier.** Si votre <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita fournit déjà un accès autorisé aux fichiers de jeu lisibles, localisez le dossier de titre sous `gro0:app` pour une carte ou `ux0:app` pour un jeu installé. Copiez le dossier complet dans un nouveau répertoire sur le PC, en conservant les noms de fichiers et la hiérarchie. Copiez le dossier correspondant de `ux0:patch` séparément si la mise à jour est installée. Vérifiez le transfert effectué avant la déconnexion. Voir le démarrage rapide <picture><img src="../../../docs/marks/vita3k.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vita3K pour la mise en page du répertoire Vita. Ses formats d'installation diffèrent de ce lanceur. · [Démarrage rapide de Vita3K](https://vita3k.org/quickstart)
- **Paquet existant.** Si vous avez déjà un PKG compatible à partir d'une source autorisée, choisissez-le directement. Le lanceur n'acquiert pas le jeu, les mises à jour ou les licences manquantes. Les sauvegardes chiffrées, les copies incomplètes et les exécutables modifiés peuvent échouer la vérification. Les renommer ou les mettre dans un ZIP ne les rendra pas compatibles.

Exemple pour l'édition <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US. Sélectionnez chaque dossier qui contient directement `sce_sys`. Gardez vos originaux à l'extérieur de la bibliothèque enregistrable.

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

Créer un profil local. Ouvrez la configuration du jeu et choisissez Dossier ou paquet. Si la base et la mise à jour sont séparées, vous pouvez sélectionner une première. Dans une archive combinée, gardez les deux répertoires séparés. La modification du titre ID efface la sélection de sources précédente. Le lanceur lit les métadonnées locales et vérifie le titre ID et la version avant d'accepter une sélection. Utilisez 1.00 pour le jeu de base et 1.02 pour sa mise à jour optionnelle. Passer cette vérification ne garantit pas que l'exécutable ou chaque ressource correspondra.

ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z et <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR ont besoin de [<picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip](https://www.7-zip.org/) dans leur installation standard <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Inclure au plus un jeu de base et une mise à jour correspondante. Une version non prise en charge ou un deuxième jeu dans la même archive fait que le lanceur rejette toute la sélection. L'importateur rejette les chemins dupliqués et les entrées chiffrées. Extraire les archives imbriquées séparément. Un PKG autonome n'a pas besoin d'emballage d'archives.

**Si une archive <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR ne s'ouvre pas**, testez votre propre archive dans <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip et vérifiez le titre ID et la version de chaque élément. Le lanceur reconnaît désormais les entrées ordinaires de <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR5 avec des champs de lien vides. Si l'archive passe le test mais que le lanceur le refuse toujours, signalez le problème de configuration. Inclure la version <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip et la taille non emballée. Garder les noms de fichiers, les chemins et les données de jeu privées. · [signaler le problème d'installation](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml)

### Vérifier l’espace nécessaire pour l’archive

📦 **Avant l'importation** · Dans <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip, ouvrez l'archive à son niveau supérieur et sélectionnez toutes les entrées. Utilisez le total déballé Taille en octets. La colonne Taille emballée affiche les données compressées et peut sous-estimer l'espace nécessaire.

| Quoi vérifier | Limite ou prescription |
| --- | --- |
| Contenu de l'archive | Jusqu’à 50 000 entrées et 8 GiB après décompression (8 589 934 592 octets). Aucune de ces deux limites n’augmente avec l’espace disque disponible. |
| Lecteur temporaire | Taille déballée plus 256 MiB. Une archive 3 GiB après extraction nécessite 3 328 MiB d'espace temporaire. |
| Librairie | Laissez de l'espace supplémentaire pour le jeu installé et les mises à jour. Si les deux emplacements partagent un seul disque, budget pour les deux à la fois. Voir tailles mesurées. · [Voir les tailles mesurées](Performance.md#stockage-local) |

[Calculer l'espace temporaire sur <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](Setup.md#créer-une-liste-de-contrôle-unique) · Choisissez Archive et entrez seulement le nombre d'octets déballés. Pour l'exemple ci-dessus, inscrivez `3221225472`. Le calcul ne peut pas inspecter votre archive ou vérifier l'un ou l'autre disque.

## 4 Configurer le logiciel système

Utilisez un PUP officiel non modifié de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified accepte actuellement uniquement 3.74. La cible est 3.74 ou plus tard. Nous avons l'intention d'ajouter un support pour les versions plus récentes au fur et à mesure de leur vérification.

| Fichier | Résultat |
| --- | --- |
| Original <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony 3.74 PUP | Accepté lorsque l'en-tête, la taille et <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 correspondent. Le lanceur vérifie de nouveau le fichier local avant l'installation. |
| Une version ultérieure de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony | Attendez une version de lanceur qui la supporte explicitement. Un numéro de version plus élevé ne peut pas confirmer la compatibilité. |
| Plus âgé, modifié, incomplet ou inconnu PUP | Rejeté. Obtenir le fichier original directement de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Renaming d'un fichier ne peut pas changer son contenu. |

Ouvrez la ligne du logiciel système dans la configuration du jeu. Choisissez Télécharger pour demander la mise à jour à partir de la [page d'assistance <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation](https://www.playstation.com/en-us/support/hardware/psvita/system-software/) ou sélectionnez un PUP local. Le contrôle local fonctionne hors ligne. Un téléchargement de firmware n'installe pas de patch de jeu.

**Si le logiciel système semble encore manquant**, laissez le dossier existant en place. Le lanceur vérifie l'enregistrement de la version installée et deux modules requis sur la même liste de fichiers que les utilisations d'exécution. Un nom de dossier ne peut à lui seul établir que l'installation est complète. Sélectionnez à nouveau le PUP original ou utilisez Télécharger, puis vérifiez l'indicateur du logiciel système.

Pour le 3.74 PUP officiel, la taille attendue est de 133 834 240 octets. Les deux chemins vérifient <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256. Pour inspecter votre propre fichier dans <picture><img src="../../../docs/marks/powershell.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PowerShell, exécutez ce qui suit à partir du répertoire qui le contient et remplacez son nom réel.

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath .\PSVUPDAT.PUP
```

<picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 · `6EF6DC8DA6DB026F28647713E473486D770087A605C52A8D751BFCA7478386CF`

## 5 Vérifier et jouer

[🔒 Le jeu est verrouillé](../SUPPORT.md#pourquoi-le-bouton--jouer--est-il-verrouillé-) · [🪟 Fenêtre blanche ou écran noir](../SUPPORT.md#problèmes-au-démarrage-et-écrans-noirs)

1. Sélectionnez la langue du jeu. Utiliser Vérifier et appliquer pour enregistrer les modifications en cours ou vérifier la configuration actuelle. Vous pouvez basculer entre les éditions installées sans les importer à nouveau.
2. Passez en revue les indicateurs logiciels du jeu et du système. Si vous avez sélectionné une mise à jour, confirmez l'édition et la version.
3. Retournez au menu principal. Si Shader Compilation est en attente sous Play, sélectionnez-le et attendez qu'il finisse. Modifier les éditions ou mettre à jour votre pilote graphique peut nécessiter un nouveau cache shader.
4. Vérifiez le profil actif, puis sélectionnez Jouer. Si le bouton reste verrouillé, suivez l'étape en attente directement au-dessous.

**Garder une édition sélectionnée.** Si la seule édition installée diffère de votre choix enregistré, le lanceur peut l'afficher temporairement. Pour le conserver, sélectionnez sa langue même si elle est déjà surlignée, puis choisissez Vérifier et appliquer. Annuler laisse votre édition sauvegardée inchangée. Si vous avez plusieurs éditions et qu'aucune n'est sélectionnée, choisissez le titre ID en premier.

Gardez votre jeu, PUP, épargne et le profil exporte privé. Une vérification de hachage réussie établit uniquement l'identité du fichier. Avant de partager une capture d'écran ou un rapport, supprimez les chemins personnels et les notifications.

---

[Premiers pas](../README.md#premiers-pas) · [Premier lancement](#premier-lancement) · [Configuration des commandes](PLAYER.md#commandes)

[Configuration du jeu et premier lancement](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml)

### Lancer une deuxième session

Sélectionnez le profil par nom et avatar. Vérifiez l'édition sous Configuration du jeu et utilisez Play. Réutiliser les fichiers préparés pour d'autres profils sur ce PC. Après une mise à jour du pilote ou un changement d'échelle de rendu, vérifiez si la préparation shader est à nouveau demandée.

**Si Play n'est pas disponible**, lisez l'étape en attente directement au-dessous. Utiliser la [configuration du jeu → Base de données](Profiles.md#trouver-des-fichiers-dans-la-base-de-données) pour localiser le paquet source ou le répertoire préparé. Dans Information, recherchez des profils, des shaders ou HUD pour trouver de l'aide sans ouvrir de navigateur.

## Mises à jour

**Quelle version regardez-vous ?** La barre de titre et le menu de profil montrent la version <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified installée. La configuration du jeu montre la version du jeu et vérifie séparément le logiciel système <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita. Par exemple, voir 3.74 aux côtés de 1.00 est normal si vous jouez sans le patch optionnel.

| Ce qui a changé | Quoi vérifier |
| --- | --- |
| Version <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified | Dans le menu profil, sélectionnez le numéro de version pour lire les notes de version installées, si disponible. Vérifiez que les mises à jour n'ont pas de source de mise à jour dans cette version. [Exporter chaque profil de joueur](Profiles.md#sur-le-pc-dorigine) avant de changer de version. Le dépôt ZIP ne peut pas mettre à jour le lanceur. |
| Jeu de base · 1.00 | Vérifiez votre titre ID. Si vous n'avez que la mise à jour, importez d'abord le jeu original. Le paquet 1.00 ne nécessite pas de patch. La couverture Gameplay est suivie séparément. · [Vérifier l’identifiant du titre](Setup.md#choisir-votre-exemplaire-du-jeu) · [Couverture des jeux](Editions.md#interpréter-les-résultats) |
| Patch de jeu officiel · 1.02 | Gardez la base 1.00. Faites correspondre le titre ID sur les deux copies et importez la mise à jour. Le téléchargement du logiciel système ne peut pas fournir ce patch. · [importer la mise à jour](#3-importer-le-jeu) |
| Logiciel système <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita · 3.74 seulement dans cette version | Ouvrez [Configuration du jeu → Logiciel système](#4-configurer-le-logiciel-système). Choisissez Télécharger ou utilisez un fichier PUP de l’assistance [<picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation](https://www.playstation.com/en-us/support/hardware/psvita/system-software/). Cela ne met pas le jeu à jour. |
| Pilote graphique | Vérifiez l'état de préparation des shaders ci-dessous. Si la préparation est en cours, laissez-la finir avant de comparer les performances. · [Comparaison des performances](Comparison.md#comparer-deux-essais) |

<details>
<summary>Avant et après avoir modifié une version</summary>

**Avant** · Terminez la session et retournez au lanceur. Gardez la précédente exportation intacte et enregistrez la nouvelle sous un nom différent. Profil Les ZIP contiennent des données personnelles et ne sont pas chiffrés. Gardez-les privés.

**Après** · Confirmez le joueur actif, le titre ID et la version du jeu. Utilisez la liste de contrôle de profil pour comparer un point de contrôle familier, un préréglage HUD et le nombre de trophées gagnés. Si la progression semble fausse, faites une [pause avant d'écrire une nouvelle sauvegarde](Profiles.md#progression-manquante). · [Liste de contrôle du profil](Profiles.md#vérifier-le-transfert)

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

**Quelque chose a arrêté de fonctionner ?** Si la même action a fonctionné sur une version précédente, [signaler une régression](Reports.md#cela-fonctionnait-il-auparavant-). Si la configuration n'a jamais fini, identifiez la première étape bloquée. Vous pouvez signaler une observation sans réinstaller une version plus ancienne. · [identifier la première étape bloquée](../SUPPORT.md#signaler-un-problème-de-configuration)

## Référence du lanceur

<details open><summary><strong>🎮 Configuration de PC, profils et le menu principal</strong></summary>

#### Windows 11, Windows 10 et configuration du PC

<p><strong>Configuration recommandée.</strong> Utilisez une installation officielle de <a href="https://www.microsoft.com/windows/windows-11"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11</a> x64 sous licence, activée et à jour. Les éditions Home et Pro conviennent aux PC personnels. Le lanceur ne nécessite aucun abonnement à <a href="https://www.microsoft.com/microsoft-365"><picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft 365</a>. Il ne demande pas de clé <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows et ne gère pas l’activation.</p>

<p>Compatibilité avec <a href="https://support.microsoft.com/en-us/windows/deployment/updates-lifecycle/windows-10-support-has-ended-on-october-14-2025"><picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 10</a>. La prise en charge standard de Windows 10 Home et Pro a pris fin le 14 octobre 2025. Les versions LTSC et les mises à jour de sécurité étendues suivent des calendriers distincts. La compatibilité dépend du numéro de build de Windows, des pilotes et des composants système. Les tests ne couvrent pas toutes les versions de Windows 10.</p>

<p><strong>Interface et jeu.</strong> Le paquet <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 comprend.<picture><img src="../../../docs/marks/dotnet.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;NET. Les menus nécessitent <a href="https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution"><picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Microsoft Edge WebView2 Runtime</a>. Si la fenêtre est vide, vérifiez l'exécution et réparez-la en utilisant l'installateur de Microsoft si nécessaire. Le renduur de jeu a besoin d'un pilote <a href="https://www.vulkan.org/"><picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan</a>. Obtenez les mises à jour du pilote auprès du fabricant de graphiques ou de PC.</p>

#### Premier lancement et personnalisation

<p>À la première utilisation ou lors de l’ajout d’un profil, sélectionnez l’icône en forme de crayon pour choisir l’un des 27 avatars. Choisissez la langue des menus. Votre pseudonyme doit comporter 10 à 24 caractères sans espaces. Seuls les lettres de l’alphabet anglais, les chiffres et les symboles <code>! ? . _ -</code> sont autorisés. Utilisez au moins une majuscule, un chiffre et l’un de ces symboles.</p>

<p>Neuf segments indiquent la progression. Après avoir choisi votre pseudo, réglez l’affichage, les graphismes, le son, les commandes et le HUD. Passez ensuite aux rubriques « Préparer le jeu », « Codes de triche » et « Informations ». L’activation des codes de triche est facultative.</p>

<p>Les réglages sont enregistrés au fur et à mesure. Utilisez Retour et Suivant pour changer d’étape. Une fois le pseudo enregistré, la configuration reprend à la prochaine ouverture du lanceur. Créer le profil ouvre le menu principal.</p>

<p>Le premier profil est obligatoire. Pour supprimer un profil supplémentaire en cours de création, sélectionnez « Annuler » sous la barre de progression, puis « Interrompre » au bout de deux secondes. Vérifiez ensuite quel profil est actif.</p>

#### Menu principal et étapes du lancement

<p><strong>Premiers pas.</strong> Choisissez un profil dans le menu principal. Si « Jouer » est indisponible, consultez les indications sous le bouton. Vérifiez le jeu et le logiciel système, puis préparez les shaders. Vous pouvez régler l’affichage, les graphismes, les commandes, le HUD et le son avant de lancer une mission.</p>

<p><strong>Enregistrement des modifications.</strong> Les paramètres standard s’appliquent dès leur modification. Choisissez « Enregistrer » pour les conserver. Si une confirmation apparaît en quittant le menu, choisissez « Enregistrer » ou « Annuler ». Les préréglages nommés se créent séparément.</p>

<p><a href="PLAYER.md#musique-du-menu">Musique au menu</a>. Sur l'écran d'accueil, sélectionnez l'enregistrement pour arrêter ou reprendre la lecture. Si la piste ne se charge pas, sélectionnez à nouveau l'enregistrement pour réessayer. Faites glisser à travers la forme d'onde avec votre souris ou votre doigt à chercher. Avec le bouton d'enregistrement focalisé, appuyez sur <kbd>Tab</kbd> pour atteindre la chronologie. Appuyez sur la touche flèche gauche ou droite pour déplacer une seconde à la fois. Sur un contrôleur, focalisez la chronologie, appuyez sur Confirmer, puis appuyez à gauche ou à droite sur le D-pad. Appuyez sur Confirmer ou Revenir à la fin.</p>

<p><strong>Liens et disponibilité.</strong> Au bas de l'écran d'accueil, le code de gauche QR ouvre <a href="https://github.com/TheLostPantheon/nativ"><picture><img src="../../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ</a>. Le tableau d'appui se connecte à <a href="https://boosty.to/vasyanvc"><picture><img src="../../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty</a>. En haut de l'information, les trois codes QR ouvrent le profil GitHub de <a href="https://github.com/VasyanVC"><picture><img src="../../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC</a>, <a href="https://github.com/VasyanVC/Reclassified">Reclassified</a> et <a href="https://boosty.to/vasyanvc">Boosty</a>. Pour ouvrir le dépôt privé Reclassified, connectez-vous à <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub avec un compte qui a accès. Le dépôt ZIP contient des ressources de documentation et de support. Il n'inclut pas une version jouable. Les modifications et Native Sync ne sont pas encore disponibles. Native Sync est l'étiquette courante du menu. La <a href="ROADMAP.md#ordre-des-portages">feuille de route</a> énumère l'intégration Vita Sync comme travail prévu.</p>
</details>

<details open><summary><strong>📦 Paquets, archives et fichiers temporaires</strong></summary>

#### Votre jeu et le logiciel système

<p><strong>Fichiers sources.</strong> Dans « Préparer le jeu », choisissez un dossier ou un paquet issu de votre propre exemplaire. Si la loi et votre licence le permettent, vous pouvez en créer une image locale. Vérifiez la région et la version de la mise à jour. Les paquets de différentes éditions peuvent être incompatibles.</p>

<p><strong>Logiciel système.</strong> Le logiciel système doit être obtenu séparément. Respectez les conditions du fournisseur pour son acquisition et son utilisation. Consultez la rubrique « Logiciel système » pour installer le fichier PUP.</p>

<p><strong>Vérification.</strong> Sélectionnez Vérifier pour actualiser l'état des fichiers installés. Ready indique des contrôles techniques de compatibilité qui ne peuvent établir la provenance ou accorder des droits. La base de données indique où résident la source et les données préparées.</p>

<p><strong>Sauvegardes.</strong> Créez un profil ou importez votre propre archive. Sauvegardez votre progression avant toute importation ou réinitialisation. Conservez votre jeu d’origine, ses mises à jour et vos fichiers personnels en dehors de la bibliothèque de travail.</p>

#### Configuration du jeu et vérification des versions

<p><strong>Premiers pas.</strong> Choisissez votre dossier de jeu ou package et logiciel système dans l'un ou l'autre ordre. La version 1.00 est suffisante pour un jeu normal. La pratique nécessite la mise à jour correspondante de 1.02. Sélectionnez une langue et choisissez Vérifier et appliquer. Au cours de la configuration initiale, Next applique également ces modifications.</p>

<p><strong>Éditions régionales.</strong> PCSE00097 ( <picture><img src="../../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US), PCSB00213 (<picture><img src="../../../docs/marks/eu.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Europe), PCSB00232 (<picture><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Russie et Pologne) et PCSG00135 (<picture><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;Japon) utilisent des dossiers séparés. La version 1.00 nécessite un temps d'exécution régional correspondant. Mise à jour optionnelle 1.02 doit correspondre à la région de votre jeu. Les langues disponibles varient selon l'édition. Certaines améliorations et tricheries ciblent 1.02.</p>

<p><strong>Changement d’édition.</strong> Dans la configuration du jeu, sélectionnez une édition installée et une langue disponible. Vous pouvez changer sans importer les mêmes fichiers à nouveau. Choisissez Vérifiez et appliquez, puis vérifiez l'état de préparation des shader. Votre profil actif se souvient du choix. Utilisez des profils séparés pour maintenir le progrès à l'écart.</p>

<p><strong>Dossiers et paquets.</strong> Sélectionnez le répertoire de jeu pour les données extraites. Le sélectionneur de paquets liste PKG, ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z et <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Une extension vous permet de sélectionner un fichier, mais le contenu a encore besoin de la mise en page attendue. Une mise à jour ne peut pas remplacer le jeu de base. Vous pouvez sélectionner des fichiers dans n'importe quel ordre. Si un PUP est inclus, le lanceur l'installe d'abord, suivi du jeu de base puis de la mise à jour correspondante.</p>

<p><strong>Si la vérification échoue.</strong> Vérifiez que le dossier est accessible, que le lecteur a de l'espace libre et que la version du paquet correspond. Sauvegarder les progrès avant d'importer à nouveau. Évitez de mélanger des fichiers de l'installation de quelqu'un d'autre. Vérifiez les langues de chaque titre ID avant d'importer une autre édition. · <a href="Editions.md#trouver-une-langue-de-jeu">Vérifier les langues pour chaque identifiant de titre</a></p>

#### Importer des fichiers ZIP, 7z, RAR et PKG

<p><strong>Utilisation du lanceur.</strong> Dans la configuration du jeu, choisissez l'option de paquetage. Pour ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z et <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR cette version appelle l'installation <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows de <a href="https://www.7-zip.org/"><picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip</a> à <code>C:\Program Files\7-Zip\7z.exe</code>. Un PKG autonome peut être sélectionné directement sans d'abord le mettre dans un ZIP.</p>

<p><strong>Combinaisons possibles.</strong> Utilisez une seule édition par archive. Incluez un jeu de base et une mise à jour ou un seul des deux. Le lanceur recherche les fichiers PKG et les dossiers contenant sce_sys/param.sfo. Si le jeu se trouve dans une archive ZIP imbriquée, extrayez d’abord celle-ci séparément.</p>

<p><strong>Extraction manuelle.</strong> Ouvrez votre archive dans <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7-Zip, choisissez « Extraire » et sélectionnez un dossier vide distinct. Conservez l’arborescence. Si vous obtenez un fichier PKG, sélectionnez-le dans le lanceur. Pour un jeu décompressé, choisissez le dossier qui contient directement sce_sys. Ne fusionnez pas les dossiers de différentes éditions.</p>

#### Limites d’importation et fichiers temporaires

<p><strong>Avant l’extraction.</strong> Le lanceur vérifie le contenu de l’archive. Il refuse les entrées chiffrées, les liens, les chemins en double et ceux qui pointent hors du dossier de destination. L’importation est limitée à 50 000 entrées et à un total de 8 GiB de données non compressées par archive. Ces limites s’appliquent à l’importation d’archives dans cette version du lanceur.</p>

<p><strong>Espace disque disponible.</strong> Le disque qui héberge les fichiers temporaires doit pouvoir accueillir les données décompressées et disposer d’au moins 256 MiB supplémentaires. La bibliothèque de travail occupe aussi de l’espace à sa destination. Vérifiez le disque des fichiers temporaires de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows même si la bibliothèque se trouve sur un autre disque.</p>

<p><strong>Après l’extraction.</strong> L’extraction est limitée à cinq minutes. Le lanceur vérifie ensuite les chemins obtenus, les types de paquets et les éditions. Le nettoyage habituel supprime le dossier de travail temporaire. Ces contrôles ne prouvent pas l’authenticité des contenus. Utilisez des archives de source fiable.</p>
</details>

<details open><summary><strong>💾 Logiciels, langues et stockage du système</strong></summary>

#### Téléchargement et installation du logiciel système

<p><strong>Deux méthodes d’installation.</strong> Sélectionnez un.up local ou choisissez Télécharger. Les deux chemins vérifient actuellement la taille du fichier officiel <a href="https://www.playstation.com/en-ca/legal/ps-vita-system-software-license-agreement/"><picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation Vita</a> 3.74 et <a href="https://csrc.nist.gov/pubs/fips/180-4/upd1/final"><picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256</a> par rapport aux valeurs connues. Les erreurs sont rejetées.</p>

<p><strong>Fonctionnement du téléchargement.</strong> Le lanceur demande la page du fournisseur et localise la mise à jour du système. La disponibilité dépend du fournisseur. Les adresses, la disponibilité régionale et les modalités peuvent changer. Si le téléchargement échoue, vous pouvez sélectionner un fichier compatible que vous avez obtenu légalement plus tôt. Le lien PSVUPDAT.PUP ouvre la page de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony consacrée au logiciel système. Si le lanceur signale toujours les fichiers manquants, laissez le dossier en place. <a href="#4-configurer-le-logiciel-système">Réinstaller le logiciel système</a> en utilisant Download ou le 3.74 PUP d'origine. Le lanceur vérifie l'enregistrement de la version et deux modules requis.</p>

<p><strong>Mises à jour séparées.</strong> Le logiciel système et les mises à jour du jeu ont des fonctions distinctes. Installer l’un ne met pas l’autre à jour. Le téléchargement du logiciel système ne fournit ni niveaux, ni sauvegardes, ni mise à jour du jeu.</p>

#### Langue du lanceur, langue du jeu et région

<p><strong>Langue du lanceur.</strong> L'application d'un langage de jeu définit également le lanceur et les langues de superposition. Vous pouvez ensuite modifier le langage d'interface dans le menu de profil. Ce choix est sauvegardé pour le profil actif. Il affecte les étiquettes, les messages, l'invite de saut et les notifications de trophées locaux. Il laisse inchangé le texte, le dialogue et les vidéos dans le jeu.</p>

<p><strong>Langue du jeu.</strong> Le lanceur vérifie la sélection par rapport aux langues détectées dans l'installation. Si une langue manque, vérifiez votre édition et vos fichiers. Le sélecteur ne télécharge pas les traductions ou ne fournit pas les enregistrements vocaux manquants.</p>

<p><strong>Région et transferts.</strong> Les éditions se distinguent par leur région. Conservez une copie de vos sauvegardes avant de les transférer d’une édition à une autre. Une langue commune ne garantit pas la compatibilité de votre progression ou de votre mise à jour avec une autre version.</p>

#### Base de données, fichiers de travail et sauvegardes

<p><strong>Emplacement des fichiers.</strong> Configuration du jeu ouvert → Base de données. Choisissez une édition installée pour localiser le paquet source, les fichiers extraits, les médias, les actifs, les logiciels système, le profil, le lanceur et les diagnostics. Afficher sélectionne un fichier. Ouvrir entre un dossier. Les entrées dépendent des données disponibles.</p>

<p><strong>Écritures sur le disque.</strong> L’importation, l’extraction, la préparation, les modifications des paramètres et les sessions de jeu créent ou modifient des fichiers locaux. Conservez des copies distinctes de l’image d’origine du jeu et de la mise à jour système. La bibliothèque sert d’espace de travail.</p>

<p><strong>Avant de déplacer les fichiers.</strong> Quittez le jeu et attendez la fin des opérations sur les fichiers. Exportez séparément chaque profil à conserver. Après le déplacement, vérifiez que la bibliothèque est détectée, que les profils se chargent et que votre progression est intacte avant de supprimer les anciennes copies.</p>
</details>

---

<sub>[↑ Retour au premier lancement](README.md#premier-lancement) · [Tous les guides](README.md) · [Obtenir de l’aide](../SUPPORT.md#diagnostic-par-symptôme)</sub>
