# Performances et utilisation des ressources

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Choisir une langue</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Performance.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Performance.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Performance.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Performance.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Performance.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Performance.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Performance.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Performance.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#premiers-pas"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Tous les guides</a> › <a href="README.md#tests">📊 Tests</a></sub></p>

**La version 0.0.2 est en développement. La dernière version disponible pour Windows x64 est la 0.0.1.**<br>
🛠️ [Code source et compilation](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Rubriques associées du lanceur</strong></summary>

Ouvrez les informations du lanceur et choisissez une rubrique ou consultez le même contenu ici en suivant les liens ci-dessous.

- 🖥️ **<a href="../../../docs/guide/fr.md#02-compatibilité-et-performances">02 Compatibilité et performances</a>** — <a href="../../../docs/guide/fr.md#matériel-pour-windows">Matériel pour <picture><img src="../../../docs/windows-mini.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;Windows</a> · <a href="../../../docs/guide/fr.md#performances-et-temps-de-rendu-par-image">Performances et temps de rendu par image</a>
- 🎮 **<a href="../../../docs/guide/fr.md#04-paramètres-de-jeu-sur-pc">04 Paramètres de jeu sur PC</a>** — <a href="../../../docs/guide/fr.md#choix-des-paramètres-dimage">Choix des paramètres d’image</a> · <a href="../../../docs/guide/fr.md#suivre-et-interpréter-les-indicateurs-de-performance">Suivre et interpréter les indicateurs de performance</a>

</details>

## Choisir un test

| Test | Ce qu’il mesure | Portée |
| --- | --- | --- |
| 🪟 [Lanceur <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](#ressources-utilisées-par-le-lanceur) | Charge CPU et mémoire privée avant et après la mise à jour du lanceur | Accueil, Informations et fenêtre réduite |
| 🔋 [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon sur batterie](#campagne-de-tests-sur-radeon) | Temps par image en début de mission | Dix missions, une seule mesure de référence |
| 🔌 [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon sur secteur](#nouveaux-tests-sur-secteur) | Variations entre les essais | Missions 1 et 7 |
| 🔁 [Répétabilité](#reproductibilité-des-tests-de-la-mission-7) | Persistance de la baisse de consommation de mémoire | Mission 7, trois essais |
| 💡 [Comparaison de l’éclairage](#test-déclairage-de-la-mission-1) | Temps moyen par image et images lentes après une modification du rendu | Mission 1, deux paires |
| 💻 [<picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GeForce RTX 4060 Laptop GPU](#opération-1) | Fréquence d’images avec deux préréglages | Ancien test de l’Opération 1 |

*Commencez par [repérer les tests correspondant à votre matériel](Installation.md#comparer-votre-pc). Les résultats obtenus avec des GPU, des modes d’alimentation ou des versions différents ne sont pas directement comparables.*

<sub>[Comparer deux essais](Comparison.md) · [Superposition](#impact-de-la-superposition-sur-les-performances) · [Lanceur](#mesures-du-lanceur) · [Stockage](#stockage-local)</sub>

**Combien de mémoire le lanceur utilise-t-il ?** Comparez la [charge CPU et la mémoire privée](#ressources-utilisées-par-le-lanceur) lorsque la fenêtre du lanceur est visible ou réduite. Le jeu a ses propres besoins en mémoire. Lors d’un essai antérieur, les processus du navigateur se sont arrêtés pendant la partie. L’interface restante occupait entre 24,8 et 25,9 MiB de mémoire résidente, hors jeu et processus auxiliaire du jeu. [Voir les anciennes mesures en jeu](#ce-qui-reste-actif-après-avoir-sélectionné--jouer-).

**Une nouvelle version a-t-elle changé le fonctionnement du jeu ?** [Comparez deux passages dans la même scène](Comparison.md) et notez la dernière version qui fonctionnait. Une seule image lente mérite qu’on l’examine, mais ne suffit pas à établir une régression.

## Campagne de tests sur Radeon

15 décembre 2026 · PCSB00232 · PC portable sous <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows, sur batterie · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · GPU intégré <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Radeon Graphics · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan · 1920 × 1080

**15,24 FPS** sur 2 400 images · **65,61 ms** par image · **6 images** dans le délai cible de 16,67 ms.

La version mise à jour est restée en moyenne sous les 60 FPS dans chacune des missions testées. Les mesures ne couvrent que les premiers instants de dix missions. Elles ne prouvent pas qu’il soit possible de les terminer. L’[ancien test de l’Opération 1](#opération-1) utilisait un autre processeur graphique et une autre fenêtre d’échantillonnage.

![Temps par image moyen et 99e centile. Les intervalles moyens vont de 56,7 à 80,6 ms.](Campaign.svg)

[Consulter les 11 échantillons](Campaign.csv) · [Comparer vos propres essais](Comparison.md#comparer-deux-essais)

**Lecture du graphique.** Chaque point représente l’intervalle moyen. Le repère blanc indique le p99, le temps par image que 99 % des mesures ne dépassent pas. Les identifiants de niveau suivent l’ordre des captures. Plus le trait est long, plus les images lentes s’écartent de la moyenne.

<details>
<summary>Trouver une mission ou comparer les deux versions</summary>

Ouvrez le fichier CSV sur <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub et filtrez les lignes avec <code>Mission_01</code>. Sélectionnez un numéro de ligne pour partager la mesure correspondante. Filtrez sur « <code>Mise à jour</code> » (Updated en anglais) pour exclure la version de référence.

Seule la première mission dispose d’une mesure de référence dans ce test sur batterie. Sa moyenne est passée de 12,391 à 12,411 FPS et le p99 de 116,735 à 118,321 ms. Un seul essai par version avec des charges de travail légèrement différentes ne permet de conclure ni à un gain de vitesse ni à une régression.

</details>

<details>
<summary>Conditions de test et limites des mesures</summary>

- Les empreintes <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 des exécutables commencent par <code>2e8afce3</code> (référence) et <code>acc91ec3</code> (mise à jour). Les deux exécutables ont été lancés directement avec un profil isolé, le son coupé, les vidéos ignorées et le réseau désactivé.
- Les deux versions utilisaient la présentation FIFO, une échelle de rendu de 2×, le <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA de niveau 2 et un filtrage anisotrope de 16×. <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR et la génération d’images étaient désactivés.
- Chaque mesure couvre les images 2201 à 2440. Sur le premier parcours, la fenêtre de mesure se termine avant l’apparition de l’écran proposant de réessayer. Chaque nouvelle image du jeu compte une seule fois. La fréquence globale en FPS s’obtient en divisant le nombre d’images par la durée totale écoulée.
- Le fichier CSV indique le nombre d’images produites dans le délai imparti, le taux d’utilisation du moteur 3D du GPU et la mémoire résidente du processus en MiB. Le taux d’utilisation du GPU ne suffit pas à isoler le coût d’un effet précis.

</details>

## Nouveaux tests sur secteur

15 décembre 2026 · PCSB00232 · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · GPU <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon intégré · Sur secteur · Échelle de rendu de 2× · <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA de niveau 2 · Fenêtre de 1920 × 1080. Chaque essai porte sur 240 images. Comparez les valeurs d’une même ligne. Les [mesures sur batterie](#campagne-de-tests-sur-radeon) utilisent une autre référence.

| Mission | FPS de référence | FPS après mise à jour | FPS au second essai | Images produites en 16,67 ms ou moins sur les trois essais |
| --- | ---: | ---: | ---: | ---: |
| 1 | 11,98 | 11,84 | 14,93 | 0 sur 720 |
| 7 | 14,55 | 17,12 | 17,61 | 3 sur 720 |

La **mission 7** a été plus rapide lors des deux essais de la version mise à jour. Pour la mission 1, les combats et les mouvements de caméra différaient. Le premier essai après mise à jour affichait un temps par image plus élevé au p95 (118,38 ms contre 100,25 ms). Aucun des deux parcours n’a maintenu 60 FPS. Ces essais courts ne permettent de prédire ni les performances sur l’ensemble de la campagne ni l’autonomie de la batterie.

[Comparer vos propres essais](Comparison.md#comparer-deux-essais) · [Signaler une régression](Reports.md#cela-fonctionnait-il-auparavant-)

### Reproductibilité des tests de la mission 7

15 décembre 2026 · Test distinct sur secteur · PCSB00232 · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · GPU <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon intégré · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan

Chaque essai porte sur 240 images consécutives au début de la mission 7, avec une séquence de commandes programmée et un cache de shaders déjà alimenté. Ces essais utilisent une référence distincte. Comparez uniquement les trois colonnes ci-dessous entre elles, sans y mêler les mesures précédentes par mission.

| Indicateur | Référence | Version finale | Nouvel essai de la même version |
| --- | ---: | ---: | ---: |
| 🎞️ FPS moyens | 15,35 | 15,55 | 15,51 |
| Temps moyen par image | 65,16 ms | 64,31 ms | 64,48 ms |
| 99e centile du temps par image | 71,94 ms | 67,92 ms | 67,42 ms |
| Utilisation du moteur 3D du GPU | 99,25% | 99,04% | 98,93% |
| Mémoire résidente du processus | 2 707 MiB | 2 559 MiB | 2 716 MiB |

**Qu’est-ce qui a changé ?** Les deux essais de la version finale donnent une moyenne globale de 15,53 FPS. Aucun n’a tenu le délai de 16,67 ms par image nécessaire pour atteindre 60 FPS. La baisse de consommation de mémoire du premier essai ne s’est pas reproduite au second. L’angle final de la caméra était différent au second essai. Ces résultats ne prouvent donc pas un gain de vitesse général.

[Comment comparer les versions](Comparison.md#comparer-deux-essais) · [Graphique du test sur batterie](#campagne-de-tests-sur-radeon)

## Test d’éclairage de la mission 1

**15 décembre 2026 · <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 · PCSB00232** · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · GPU <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon intégré · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan FIFO · Échelle de rendu de 2× · <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA de niveau 2

Chaque essai porte sur 240 images en début de première mission. Les paramètres graphiques et la séquence de commandes sont restés identiques. Le nombre d’appels de rendu a légèrement varié. Pour la seconde paire, l’ordre des tests a été inversé et la version mise à jour est passée en premier.

| Traçage des barrières de synchronisation GPU (fences) | FPS moyens | Temps moyen par image | Temps par image au p95 | Temps par image au p99 |
| --- | ---: | ---: | ---: | ---: |
| Activé | 13,69 → 15,19 | 73,07 → 65,85 ms | 95,61 → 75,58 ms | 108,80 → 93,44 ms |
| Désactivé | 14,32 → 15,24 | 69,85 → 65,60 ms | 83,70 → 88,15 ms | 104,59 → 98,40 ms |

**Lisez chaque ligne de la version de référence à la version mise à jour.** Plus le temps par image est court, mieux c’est. La moyenne s’est améliorée dans les deux paires, mais sans traçage, le 95e centile a augmenté de 4,45 ms. Aucun des deux essais après mise à jour n’a produit une seule image dans le délai de 16,67 ms nécessaire pour atteindre 60 FPS.

<sub>Après arrondi, le résultat de 15,24 FPS sans traçage et la [moyenne des dix missions sur batterie](#campagne-de-tests-sur-radeon) coïncident. Ils proviennent de tests distincts.</sub>

## Opération 1

Test sous <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows du 6 décembre 2026. Build 40124763, échelle de rendu 2×, présentation FIFO, objectif de 60 FPS. Les 42 essais couvraient 18 combinaisons de réglages. Chaque essai mesurait les images 2201 à 2800, soit 25 200 images au total. La comparaison ci-dessous porte sur les deux extrêmes. Le portable utilisé pour les essais du projet est équipé d’un <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, d’un GPU <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RTX 4060 Laptop avec 8 Go de VRAM et de 16 Go de RAM, sous <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro.

🔎 **[8 GB RAM](ROADMAP.md#4-mesurer-les-performances-dun-pc-doté-de-8-gb-de-ram)** · Aucun résultat de test sur un système doté de 8 Go de RAM n’est disponible.

La deuxième colonne indique le nombre d’essais par préréglage. Les colonnes suivantes donnent, pour chaque indicateur, la médiane des valeurs relevées lors de ces essais. Le « 1% low » reflète les images lentes. Pour chaque essai, le p99 est le temps par image que 99 % des mesures ne dépassent pas. Le RSS mesure la mémoire résidente du processus. La charge CPU du système inclut les autres processus. Ces chiffres concernent la scène en jeu et ne mesurent pas les performances du lanceur seul.

| Paramètres de la scène | Essais | FPS | 1% low (FPS) | p99 ms | Charge CPU du système | GPU 3D | RSS MiB | Mémoire GPU dédiée (MiB) |
|:---|---:|---:|---:|---:|---:|---:|---:|---:|
| Qualité maximale | 5 | 60,00 | 52,38 | 17,90 | 10,38% | 36,62% | 921,16 | 794,18 |
| Qualité minimale | 3 | 59,90 | 40,48 | 19,20 | 10,06% | 33,48% | 937,67 | 822,61 |

Avec le réglage le plus élevé, les cinq essais ont donné entre 57,41 et 60,00 FPS. Le plus faible « 1% low » était de 16,02 FPS. Les deux préréglages ont été testés sur des nombres d’échantillons différents avec une limite de fréquence d’images. Ces résultats ne prouvent pas qu’une qualité supérieure améliore la vitesse.

## Impact de la superposition sur les performances

### Test répété sur l’écran titre

15 décembre 2026 · PCSB00232 1.02 · version <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows mise à jour · 960 × 544 · FIFO · son coupé · Sur secteur. Sur le portable équipé du <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, le testeur a alterné deux fois entre l’écran titre et le panneau « Trophées ». Pour chaque état, le résultat est la moyenne de deux périodes d’environ 12 secondes. Les quatre secondes suivant chaque changement ont été exclues des mesures.

| Jeu et processus auxiliaire de console | CPU | GPU | Mémoire résidente | Mémoire privée engagée |
| --- | --- | --- | --- | --- |
| Superposition fermée | 2,89% | 13,87% | 811,7 MiB | 1306,9 MiB |
| Panneau « Trophées » ouvert | 3,05% | 13,93% | 813,3 MiB | 1308,2 MiB |

La charge CPU représente ici une part de la capacité totale de la machine. D’après les valeurs arrondies du tableau, l’ouverture du panneau a augmenté la charge CPU de 0,16 point de pourcentage, la charge GPU de 0,06 point et la mémoire résidente de 1,6 MiB. Avant arrondi, les écarts sont respectivement de 0,15 point, 0,06 point et 1,5 MiB. Ce test sur un menu statique ne permet de prédire ni la fréquence d’images en mission ni l’autonomie de la batterie.

### Mesure unique antérieure

15 décembre 2026 · Un seul essai avant et après modification, en 960×544, son coupé. Chaque état a été mesuré pendant cinq secondes. Le panneau ouvert affichait les trophées sur le même écran titre. La mesure de charge CPU couvre tout le processus du jeu, un cœur logique correspondant à 100 %. Le test de scène précédent mesurait la charge CPU de tout le système.

| État | CPU avant | CPU après | RSS avant (MiB) | RSS après (MiB) |
| --- | --- | --- | --- | --- |
| Fermé | 29,1% | 35,6% | 822,2 | 814,5 |
| Ouvert | 46,9% | 34,4% | 862,0 | 817,7 |
| Fermé à nouveau | 35,0% | 27,5% | 853,4 | 817,7 |

Lors du second essai, la mémoire résidente était plus faible avec le panneau ouvert. Panneau fermé, la première mesure de charge CPU a augmenté et la dernière a diminué. Ces deux brefs essais ne suffisent pas à établir une économie habituelle de ressources CPU, une variation de la fréquence d’images ou un gain d’autonomie.

## Mesures du lanceur

### Ressources utilisées par le lanceur

29 décembre 2026 · Versions internes pour <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. Ces tests courts comparent l’ancien lanceur et la version mise à jour sur le même portable branché sur secteur. <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 utilisait le GPU intégré <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Radeon avec <picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Direct3D 11. Les deux versions utilisaient une zone d’affichage de 785 × 569 pixels <picture><img src="../../../docs/marks/css3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CSS à une échelle de 140 %. Chaque valeur est la médiane de quatre essais, présentée dans l’ordre version précédente → version mise à jour.

| État du lanceur | CPU (% d’un processeur logique) | Mémoire privée engagée (MiB) |
| --- | --- | --- |
| Accueil, musique en cours de lecture | 42,22% → 15,61% | 291,5 → 285,3 |
| Accueil, musique en sourdine | 16,47% → 9,60% | 283,5 → 282,3 |
| Informations, 2–10 s | 7,12% → 3,80% | 371,9 → 390,4 |
| Informations, 12–20 s | 2,73% → 4,39% | 318,2 → 328,9 |
| Fenêtre réduite après une requête à réponse différée | 1,64% → 0,31% | 294,9 → 261,2 |
| Accueil, reprise de la musique | 41,67% → 16,62% | 332,0 → 344,9 |
| Informations, deuxième visite | 1,48% → 1,48% | 340,7 → 314,1 |
| Accueil, musique de nouveau en sourdine | 18,34% → 9,21% | 321,8 → 311,0 |

À l’écran d’accueil, la charge CPU médiane a diminué dans 4 comparaisons sur 4. La médiane de la mémoire privée engagée a augmenté dans 3 états sur 8. Ces décomptes reposent sur les médianes arrondies du tableau. Les mesures couvrent la première visite de la rubrique « Informations » et une deuxième visite plus tard dans la même session.

Lors d’un test distinct, le lecteur du menu a fermé son contexte audio environ 15,0 secondes après la mise en sourdine. La position de lecture a continué d’avancer. Lorsque nous avons rétabli le son, la lecture a repris près de la position attendue. La fermeture du contexte audio ne garantit pas une baisse immédiate de la consommation de mémoire sous <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Si une requête en attente empêche la suspension du navigateur, le lanceur réessaie. Lors du premier cycle de réduction et de restauration de la fenêtre, le lanceur a enregistré la suspension de <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 dans 0 essai sur 4 avant la modification et 4 sur 4 après.

<details>
<summary>Plages de valeurs et méthode de test</summary>

| État du lanceur | Indicateur | Plage précédente | Plage mise à jour |
| --- | --- | --- | --- |
| Accueil, musique en cours de lecture | CPU (%) | 35,73–43,33 | 14,98–16,69 |
| Accueil, musique en cours de lecture | Mémoire privée engagée (MiB) | 290,4–292,3 | 283,9–286,4 |
| Accueil, musique en sourdine | CPU (%) | 14,83–17,64 | 9,05–10,45 |
| Accueil, musique en sourdine | Mémoire privée engagée (MiB) | 281,9–285,8 | 277,7–284,4 |
| Informations, 2–10 s | CPU (%) | 5,07–8,58 | 2,73–5,46 |
| Informations, 2–10 s | Mémoire privée engagée (MiB) | 309,8–427,4 | 356,9–423,5 |
| Informations, 12–20 s | CPU (%) | 1,76–9,17 | 1,76–8,39 |
| Informations, 12–20 s | Mémoire privée engagée (MiB) | 298,9–342,7 | 301,1–329,6 |
| Fenêtre réduite après une requête à réponse différée | CPU (%) | 0,78–2,50 | 0,16–0,78 |
| Fenêtre réduite après une requête à réponse différée | Mémoire privée engagée (MiB) | 290,1–297,2 | 253,0–269,5 |
| Accueil, reprise de la musique | CPU (%) | 38,39–43,54 | 15,14–20,12 |
| Accueil, reprise de la musique | Mémoire privée engagée (MiB) | 307,4–380,4 | 302,7–394,9 |
| Informations, deuxième visite | CPU (%) | 1,09–4,53 | 0,78–3,28 |
| Informations, deuxième visite | Mémoire privée engagée (MiB) | 326,8–391,4 | 312,9–316,9 |
| Accueil, musique de nouveau en sourdine | CPU (%) | 15,29–20,76 | 7,34–10,14 |
| Accueil, musique de nouveau en sourdine | Mémoire privée engagée (MiB) | 313,6–331,4 | 307,5–316,4 |

Le test comprenait quatre paires d’essais. Chaque version est passée en premier deux fois. Chaque essai utilisait un nouveau profil local. Nous avons mesuré chaque état de l’écran d’accueil et la fenêtre réduite pendant 10 secondes. À la première visite de la rubrique « Informations », nous avons effectué deux mesures de 8 secondes chacune, de 2 à 10 secondes et de 12 à 20 secondes après l’ouverture de la page. La première mesure en sourdine a commencé 17 secondes après la coupure du son du lecteur. Pour tester la nouvelle tentative de suspension après réduction de la fenêtre, le script a programmé une réponse simulée avec un délai de 5,1 secondes. Après restauration de la fenêtre, nous avons confirmé que la requête simulée avait abouti en moins de neuf secondes. La mesure de 10 secondes a débuté neuf secondes après la réduction de la fenêtre.

Après un deuxième cycle de réduction et de restauration de la fenêtre, le script a effectué de nouvelles mesures de 10 secondes dans chacun des trois états suivants, accueil avec musique, lecture des « Informations » et retour à l’accueil avec la musique en sourdine. Ces mesures ont commencé au moins 95 secondes après le début de la session. La dernière a débuté 18 secondes après la mise en sourdine.

La première mesure sur l’écran d’accueil a débuté après 16 secondes de mise en route. La comptabilisation par objet de travail <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows couvrait la commande de lancement et tous ses processus descendants, y compris ceux créés et arrêtés entre deux relevés. Nous avons soustrait le temps CPU du processus de test. Pour la mémoire privée engagée, nous avons additionné une fois par seconde les octets privés des processus enfants de la commande de lancement et de leurs descendants, en excluant le processus qui encapsule la commande et celui du test. Nous avons calculé la médiane de chaque essai, puis celle des quatre résultats. La mémoire privée engagée diffère de la mémoire résidente. Les relevés peuvent manquer des pics et des processus de courte durée. Une charge CPU arrondie à 0,00 % n’exclut pas une brève activité. La sortie audio est restée en sourdine pendant tout le test. Avant et après chaque mesure à l’accueil, y compris les deux mesures avec le lecteur en sourdine, nous avons vérifié son état et la position dans le morceau.

Pour isoler les actions du pointeur, nous avons lancé chaque version à partir d’une copie distincte et vérifiée sur un bureau <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows inactif. Une fenêtre sur le bureau actif peut consommer des ressources différentes. Les tâches en arrière-plan et le mode d’alimentation peuvent influer sur les mesures, en particulier lorsque les plages se chevauchent. Ces résultats ne permettent pas de prédire la fréquence d’images en jeu, la charge CPU totale du système ou l’autonomie de la batterie.

</details>


<details>
<summary>Combien de mémoire le lanceur utilise-t-il après plusieurs changements de page ?</summary>

Lors d’un test de charge distinct, nous avons lancé chaque version deux fois et consulté neuf pages dans chaque langue du lanceur. Nous avons développé les 113 entrées de la rubrique « Informations » avant de revenir à l’accueil. Les deux versions ont été testées sur le même PC avec les animations réduites. Nous n’avons pas forcé le passage du ramasse-miettes.

| Moment du relevé | Lanceur précédent (MiB) | Lanceur mis à jour (MiB) |
| --- | ---: | ---: |
| Après 72 visites de pages | 1,050,5–1,051,0 | 1,076,2–1,098,5 |
| Après 30 secondes à l’accueil | 539,1–551,9 | 548,8–556,6 |
| Après 30 secondes supplémentaires avec la fenêtre réduite | 422,8–431,1 | 402,7–410,9 |
| 10 secondes après la restauration de la fenêtre | 468,1–477,0 | 475,6–481,8 |

Chaque plage correspond à deux relevés de mémoire privée engagée pour l’ensemble des processus du lanceur, <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 compris. Cette mesure diffère de l’utilisation de la RAM physique et de la mémoire vidéo. Les deux versions ont libéré de la mémoire après le retour à l’accueil. La version mise à jour en utilisait davantage juste après la navigation et moins lorsque la fenêtre était réduite. Ces vérifications brèves ne permettent ni de déterminer le pic de consommation ni d’exclure une fuite de mémoire.

</details>

### Ce qui reste actif après avoir sélectionné « Jouer »

Version antérieure du lanceur pour <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Ce test mesurait la mémoire résidente. Il comptabilisait les processus du navigateur lorsque le lanceur était ouvert et l’interface restante pendant la partie.

| État | Processus comptés | Mémoire résidente | CPU | GPU |
| --- | --- | --- | --- | --- |
| Écran d’accueil visible | Interface du lanceur et six processus <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 | 388,5 MiB | 0,36% | 0,07% |
| Transitions animées entre onglets | Les sept mêmes processus | 486,0 MiB | 2,54% | 3,56% |
| Fenêtre réduite après navigation | Les sept mêmes processus | 206,5 MiB | 0,03% | 0,00% |
| En jeu | Interface seule, 12 échantillons | 24,8–25,9 MiB | — | — |
| Entraînement hors ligne | Interface seule, 11 échantillons | 16,4–17,6 MiB | — | — |

Les trois premières lignes couvrent chacune une période d’échantillonnage. Le test de navigation alternait entre « Son », « Trophées », « Commandes » et « Affichage ». Lors d’un test de lancement distinct, les processus du navigateur se sont arrêtés au démarrage du jeu. Les deux dernières lignes excluent le jeu et son processus auxiliaire. Un tiret indique qu’aucune valeur n’a été enregistrée. Additionner les mémoires résidentes peut faire compter plusieurs fois les mêmes pages partagées. Ces valeurs ne permettent pas de fixer un minimum de RAM.

### Contenu de l’aide

Dans une version antérieure, le chargement à la demande de quatre images d’aide a réduit la taille du document initial du lanceur de 4 107 148 à 3 489 252 octets. Sur sept mesures isolées dans <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 avec la même langue, le temps médian de construction du contenu de l’aide est passé de 25,5 à 10,6 ms. Ces mesures excluent le dessin à l’écran et ne portent pas sur le temps total de démarrage du lanceur. La recherche couvre toujours le texte intégral des licences.

Dans une autre version, la suppression d’images de démonstration inutilisées a ramené le document initial à 3 235 749 octets. La préversion du 29 décembre utilise 3 872 216 octets. Elle comprend le guide enrichi, les traductions mises à jour, le profil du développeur et le mur des soutiens. Les mesures de temps antérieures ne couvrent pas ces changements.

## Stockage local

**Vous prévoyez une importation ?** [Vérifiez d’abord l’espace pour les fichiers temporaires](Installation.md#vérifier-lespace-nécessaire-pour-larchive). Les chiffres ci-dessous décrivent une bibliothèque existante.

Tailles logiques des fichiers en MiB, relevées le 15 décembre dans une bibliothèque de développement. Les lignes peuvent inclure des données de travail et du contenu commun à plusieurs lignes. Le volumineux répertoire de travail de PCSB00232 est propre à cette bibliothèque. Ces chiffres ne correspondent ni à la taille des téléchargements ni à l’espace disque minimal requis.

| Édition | Base | Correctif | Jeu préparé avec mise à jour |
|---|---|---|---|
| PCSB00213 | 2286,6 | 425,1 | 2425,8 |
| PCSB00232 | 3629,1 | 363,4 | 6410,3 |
| PCSE00097 | 2239,6 | 380,2 | 2378,6 |
| PCSG00135 | 2201,8 | 345,8 | 2341,5 |

La préversion interne du 29 décembre contient 1 141 fichiers d’une taille logique totale d’environ 2,28 GiB. Ce chiffre inclut six environnements d’exécution du jeu et environ 1,42 GiB de ressources web du lanceur, pour la plupart chargées à la demande. Vous devez fournir séparément les données du jeu d’origine et le logiciel système de la <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita. Le total couvre uniquement le dossier de la préversion. Pour charger les profils et préparer le jeu, le lanceur interne utilise aussi des fichiers auxiliaires situés hors de ce dossier. Prévoyez de l’espace supplémentaire pour l’archive d’origine, les fichiers temporaires d’extraction, le logiciel système, les caches de shaders et les sauvegardes. Les liens physiques peuvent réduire l’espace occupé sur le disque.

## Réseau et tests reproductibles

Une fois le jeu préparé, vous pouvez jouer en local sur votre PC sans serveur <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified dédié. Le lanceur peut télécharger le logiciel système auprès de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony et récupérer la [liste des soutiens](TECHNOLOGY.md#données-locales-et-accès-au-réseau) sur <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Gist. Aucun dépôt de mises à jour n’est configuré dans cette version. Les guides externes s’ouvrent dans votre navigateur. Le [multijoueur](ROADMAP.md#multijoueur) est prévu sans date de lancement confirmée. Aucune mesure des ressources serveur n’est disponible.

Notez l’identifiant du titre, le correctif, la version du logiciel, le pilote, la résolution, la limite de FPS, le réglage VSync et le mode d’alimentation. Préparez le cache des shaders, puis effectuez deux fois le même parcours. Le temps disponible par image est de 33,3 ms à 30 FPS et d’environ 16,7 ms à 60 FPS. Modifiez un seul réglage par comparaison. Utilisez le formulaire de signalement du guide de la communauté.

---

[Premiers pas](../README.md#premiers-pas) · [Comparer les paramètres graphiques](PLAYER.md#graphismes-et-performances) · [Partager les mesures](Community.md)

---

<sub>[↑ Retour aux tests](README.md#tests) · [Tous les guides](README.md) · [Obtenir de l’aide](../SUPPORT.md#diagnostic-par-symptôme)</sub>
