# Performances et utilisation des ressources

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Performance.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Performance.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Performance.md) **[<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](Performance.md)** [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Performance.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Performance.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Performance.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Performance.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#premiers-pas) › [Tous les guides](README.md) › [📊 Tests](README.md#tests)</sub>

## Choisir un test

| Essai | Ce qu'il montre | Portée |
| --- | --- | --- |
| 🪟 [Lanceur <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows](#ressources-utilisées-par-le-lanceur) | CPU et mémoire privée avant et après la mise à jour du lanceur | Accueil, information et fenêtre minimisée |
| 🔋 [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon sur batterie](#campagne-de-tests-sur-radeon) | Horaires d ' exécution à l ' entrée de la mission | Dix missions, une de référence |
| 🔌 [<picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon sur puissance AC](#nouveaux-tests-sur-secteur) | Variation entre les parcours | Missions 1 et 7 |
| 🔁 [Répétabilité](#reproductibilité-des-tests-de-la-mission-7) | Si l'utilisation de la mémoire inférieure persistait | Mission 7, trois manches |
| 💡 [Comparaison de l'éclairage](#test-déclairage-de-la-mission-1) | Cadres moyens et lents après un changement de rendu | Mission 1, deux paires |
| 💻 [<picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GeForce RTX 4060 Ordinateur portable GPU](#opération-1) | Taux de cadre à deux paramètres préréglages | Essai de fonctionnement historique 1 |

*Commencez par correspondre à votre matériel. Les résultats de différents GPU, modes d'alimentation et versions ne sont pas directement comparables.* · [correspondant à votre matériel](Installation.md#comparer-votre-pc)

<sub>[Comparer deux essais](Comparison.md) · [Superposition](#impact-de-la-superposition-sur-les-performances) · [Lanceur](#mesures-du-lanceur) · [Stockage](#stockage-local)</sub>

**Combien de mémoire le lanceur utilise-t-il ?** Comparez CPU et la mémoire privée pendant que le lanceur est visible ou minimisé. Le jeu a ses propres exigences de mémoire. Lors d'un test antérieur, les processus du navigateur ont fermé pendant le gameplay. Le shell restant a utilisé 24.8–25.9 MiB de mémoire résidente, à l'exclusion du jeu et de son assistant. [Voir les mesures de gameplay antérieures](#ce-qui-reste-actif-après-avoir-sélectionné--jouer-). · [CPU et mémoire privée](#ressources-utilisées-par-le-lanceur)

**Une nouvelle version a-t-elle changé le fonctionnement du jeu ?** Comparez la même scène deux fois et enregistrez la dernière version qui a fonctionné. Un seul cadre lent mérite d'être étudié, mais il n'identifie pas une régression. · [Comparer la même scène deux fois](Comparison.md)

## Campagne de tests sur Radeon

15 décembre 2026 · PCSB00232 · <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows ordinateur portable sur batterie · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Radeon Graphiques intégrés · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan · 1920 × 1080

**15.24 FPS** sur 2 400 cadres · **65.61 ms** par cadre · 6 images dans la cible 16.67 ms.

La version mise à jour était en moyenne inférieure à 60 FPS dans chaque mission testée. Les mesures ne couvrent que les premiers instants de dix missions. Ils n'établissent pas que les missions peuvent être achevées. Le premier test Opération 1 a utilisé un processeur graphique différent et une fenêtre d'échantillonnage. · [Essai de fonctionnement 1 antérieur](#opération-1)

![Temps par image moyen et 99e centile du temps par image. Les intervalles moyens vont de 56.7 à 80.6 ms.](Campaign.svg)

[Consulter les 11 échantillons](Campaign.csv) · [Comparer vos propres essais](Comparison.md#comparer-deux-essais)

**Je lis le tableau.** Chaque point indique l'intervalle moyen. La marque blanche indique p99, la période de référence à laquelle 99 % des échantillons sont tombés. Les ID de niveau suivent l'ordre de capture. Une ligne plus longue signifie que les cadres plus lents se distinguent davantage de la moyenne.

<details>
<summary>Trouver une mission ou comparer les deux versions</summary>

Ouvrez le CSV sur <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub et filtrez pour <code>Mission_01</code>. Sélectionnez un numéro de ligne pour partager cette mesure. Filtre pour mettre à jour afin d'exclure le niveau de référence. · <code>Updated</code>

Seule la première mission a un point de référence dans ce test de batterie. Sa moyenne est passée de 12.391 à 12.411 FPS alors que p99 est passée de 116.735 à 118.321 ms. Une exécution par version avec des charges de travail légèrement différentes ne peut pas établir une accélération ou une régression.

</details>

<details>
<summary>Conditions d'essai et limites de mesure</summary>

- Les préfixes exécutables <picture><img src="../../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 sont <code>2e8afce3</code> (baseline) et <code>acc91ec3</code> (mise à jour). Tous les deux ont couru directement avec un profil isolé, audio muet, films ignorés et réseau désactivés.
- Les deux ont utilisé la présentation FIFO, 2× échelle de rendu, <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA niveau 2 et 16× filtrage anisotrope. <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR et la génération de cadre étaient éteintes.
- Chaque entrée couvre les cadres 2201–2440. La fenêtre se termine avant un écran de réessayer plus tard sur la première route. Chaque nouveau cadre de jeu compte une fois. Dans l'ensemble, FPS divise le nombre de trames par le temps total écoulé.
- Le CSV inclut le nombre de cadres dans le budget, l'utilisation de GPU 3D et la mémoire résidente de processus en MiB. L'utilisation de GPU à elle seule ne permet pas de déterminer le coût d'un effet spécifique.

</details>

## Nouveaux tests sur secteur

15 décembre 2026 · PCSB00232 · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon intégré · Puissance AC · 2× échelle de rendu · <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA niveau 2 · Fenêtre 1920 × 1080. Chaque parcours a échantillonné 240 cadres. Comparer sur une rangée. Les échantillons de batterie ont utilisé une ligne de base séparée. · [Échantillons de piles](#campagne-de-tests-sur-radeon)

| Mission | Référence FPS | Mise à jour de FPS | Répéter FPS | Dans les 16.67 ms sur les trois pistes |
| --- | ---: | ---: | ---: | ---: |
| 1 | 11.98 | 11.84 | 14.93 | 0 sur 720 |
| 7 | 14.55 | 17.12 | 17.61 | 3 sur 720 |

La **mission 7** a fonctionné plus rapidement dans les deux échantillons mis à jour. La mission 1 avait des mouvements de combat et de caméra différents. Sa première mise à jour a eu un temps par image p95 pire (118.38 ms contre 100.25 ms). Ni l'une ni l'autre route n'a maintenu 60 FPS. Ces tests courts ne permettent pas de prédire les performances pendant toute la durée de la campagne ou de la batterie.

[Comparer vos propres essais](Comparison.md#comparer-deux-essais) · [Signaler une régression](Reports.md#cela-fonctionnait-il-auparavant-)

### Reproductibilité des tests de la mission 7

15 décembre 2026 · Essai de puissance AC séparé · PCSB00232 · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon intégré · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan

Chaque exécution a échantillonné 240 images consécutives au début de la mission 7 avec une entrée scriptée et un cache shader chaud. Ces parcours utilisaient une base de référence séparée. Comparez les trois colonnes ci-dessous entre elles, et non avec les échantillons de mission antérieurs.

| Métrique | Référence | Version finale | Même version, répétée |
| --- | ---: | ---: | ---: |
| 🎞️ Moyenne FPS | 15.35 | 15.55 | 15.51 |
| Durée moyenne de l'image | 65.16 ms | 64.31 ms | 64.48 ms |
| 99th percentile temps d'exécution | 71.94 ms | 67.92 ms | 67.42 ms |
| Utilisation 3D de GPU | 99.25% | 99.04% | 98.93% |
| Ensemble de travail du processus | 2 707 millions d'euros | 2 559 millions d'euros | 2 716 MiB |

**Qu'est-ce qui a changé ?** Les deux dernières courses ont donné une moyenne de 15.53 FPS ensemble. Tous deux ont raté le budget d'encadrement de 16.67 ms pour 60 FPS. L'utilisation de la mémoire inférieure lors de la première série n'a pas été reportée à la répétition. La caméra s'est terminée à un angle différent sur la répétition, de sorte que ces résultats n'établissent pas une accélération générale.

[Comment comparer les versions](Comparison.md#comparer-deux-essais) · [Tableau des essais de batterie](#campagne-de-tests-sur-radeon)

## Test d’éclairage de la mission 1

15 décembre 2026 · <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 · PCSB00232** · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS · <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon intégré · <picture><img src="../../../docs/marks/vulkan.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Vulkan FIFO · 2× échelle de rendu · <picture><img src="../../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA niveau 2

Chaque fois, 240 images ont été échantillonnées au début de la première mission. Les paramètres graphiques et la séquence d'entrée sont restés les mêmes. Le nombre d'appels de tirages variait légèrement. La deuxième paire s'est déroulée dans l'ordre inverse, avec la version mise à jour en premier.

| Traçage des clôtures GPU | Moyenne FPS | Durée moyenne de l'image | Heure d'exécution p95 | Heure d'exécution p99 |
| --- | ---: | ---: | ---: | ---: |
| À | 13.69 → 15.19 | 73.07 → 65.85 ms | 95.61 → 75.58 ms | 108.80 → 93.44 ms |
| Arrêt | 14.32 → 15.24 | 69.85 → 65.60 ms | 83.70 → 88.15 ms | 104.59 → 98.40 ms |

**Lire chaque ligne de base à la version mise à jour.** Les temps par image inférieurs sont meilleurs. La moyenne s'est améliorée dans les deux paires, mais avec le tracé hors, le percentile 95th a augmenté de 4.45 ms. Aucune mise à jour n'a produit de cadre dans le budget de 16.67 ms pour 60 FPS.

<sub>Le résultat 15.24 FPS avec le traçage et la batterie de dix-missions moyenne ronde à la même valeur. Ils proviennent de différents tests. · [moyenne de la batterie à dix missions](#campagne-de-tests-sur-radeon)</sub>

## Opération 1

Test sous <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows du 6 décembre 2026. Build 40124763, échelle de rendu 2×, présentation FIFO, objectif de 60 FPS. Les 42 essais couvraient 18 combinaisons de réglages. Chaque essai mesurait les images 2201 à 2800, soit 25 200 images au total. La comparaison ci-dessous porte sur les deux extrêmes. Le portable utilisé pour les essais du projet est équipé d’un <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, d’un GPU <picture><img src="../../../docs/marks/nvidia.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RTX 4060 Laptop avec 8 GB de VRAM et de 16 GB de RAM, sous <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows 11 Pro. Aucun résultat de test sur un système doté de 8 GB de RAM n’est disponible.

Chaque cellule est la médiane des résultats individuels. Le 1% faible reflète des cadres lents. Dans le cadre d'un essai, p99 est la période de référence à laquelle 99 % des échantillons sont tombés. RSS mesure la mémoire du processus résident. Le système CPU comprend d'autres processus. Ces chiffres sont pour la scène de jeu, pas le lanceur autonome.

| Paramètres de la scène | Exécutions | FPS | 1% faible | p99 ms | Système CPU | GPU 3D | RSS MiB | GPU MiB dédié |
|---|---|---|---|---|---|---|---|---|
| Plus haut | 5 | 60.00 | 52.38 | 17.90 | 10.38% | 36.62% | 921.16 | 794.18 |
| Plus faible | 3 | 59.90 | 40.48 | 19.20 | 10.06% | 33.48% | 937.67 | 822.61 |

Le réglage le plus élevé variait de 57.41 à 60.00 FPS sur cinq manches. Son taux le plus faible était de 1 % en 16.02 FPS. Les deux préréglages présentaient des nombres d'échantillons différents et étaient plafonnés. Cela ne montre pas que la qualité supérieure est plus rapide.

## Impact de la superposition sur les performances

### Test répété sur l’écran titre

15 décembre 2026 · PCSB00232 1.02 · mise à jour de la version <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows · 960 × 544 · FIFO · audio muet · Puissance AC. Sur l'ordinateur portable <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Ryzen 5 7535HS, le testeur a alterné deux fois entre l'écran titre et le panneau Trophies. Chaque état a une moyenne de deux fenêtres d'environ 12 secondes. L'échantillonnage a duré quatre secondes après chaque basculement.

| Aide au jeu et à la console | CPU | GPU | Ensemble de travail | Engagement privé |
| --- | --- | --- | --- | --- |
| Enveloppe fermée | 2.89% | 13.87% | 811.7 MiB | 1306.9 MiB |
| Trophées ouverts | 3.05% | 13.93% | 813.3 MiB | 1308.2 MiB |

CPU ici est une part de la capacité totale de la machine. En utilisant les valeurs arrondies affichées, ouvrir le panneau ajouté 0.16 CPU points de pourcentage, 0.06 GPU points et 1.6 MiB de mémoire résidente. Les mesures originales avant l'arrondi donnent respectivement des points 0.15, 0.06 et 1.5 MiB. C'est un test de menu statique. Il ne peut prédire la mission FPS ou la durée de vie de la batterie.

### Mesure unique antérieure

15 décembre 2026 · Une course avant et après à 960×544 avec un son muet. Chaque état a été échantillonné pendant cinq secondes. Le panneau ouvert affiche des trophées sur le même écran de titre. CPU est mesuré pour l'ensemble du processus de jeu, avec un noyau logique égal à 100%. La première scène de référence utilise le système entier CPU.

| État | CPU avant | CPU après | RSS avant (MiB) | RSS après (MiB) |
| --- | --- | --- | --- | --- |
| Fermé | 29.1% | 35.6% | 822.2 | 814.5 |
| Ouvert | 46.9% | 34.4% | 862.0 | 817.7 |
| Fermé à nouveau | 35.0% | 27.5% | 853.4 | 817.7 |

L'échantillon à panneaux ouverts utilisait moins de mémoire résidente lors de la deuxième série. La première lecture du panneau fermé CPU est montée tandis que la dernière est tombée. Cette courte paire ne peut pas établir un avantage typique d'économie de CPU, de changement de taux de cadre ou de batterie.

## Mesures du lanceur

### Ressources utilisées par le lanceur

29 décembre 2026 · Version interne <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. Ces courts tests comparent le lanceur précédent avec celui mis à jour sur le même ordinateur portable, branché à la puissance AC. <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 a utilisé le <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD Radeon GPU intégré avec <picture><img src="../../../docs/marks/microsoft.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Direct3D 11. Les deux versions utilisaient un port de vue de 785 × 569 <picture><img src="../../../docs/marks/css3.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CSS pixel à l'échelle de 140 %. Chaque valeur est la médiane de quatre tours, montrée comme précédent → mis à jour.

| État du lanceur | CPU (% d'un processeur logique) | Engagement privé (MiB) |
| --- | --- | --- |
| La maison, la musique | 42.22% → 15.61% | 291.5 → 285.3 |
| Accueil, musique muette | 16.47% → 9.60% | 283.5 → 282.3 |
| Renseignements, 2-10 s | 7.12% → 3.80% | 371.9 → 390.4 |
| Renseignements, 12-20 s | 2.73% → 4.39% | 318.2 → 328.9 |
| Minimisé après une demande retardée | 1.64% → 0.31% | 294.9 → 261.2 |
| La maison, la musique à nouveau | 41.67% → 16.62% | 332.0 → 344.9 |
| Informations, deuxième visite | 1.48% → 1.48% | 340.7 → 314.1 |
| À la maison, muté de nouveau | 18.34% → 9.21% | 321.8 → 311.0 |

L'utilisation médiane de CPU a diminué dans 4 des 4 comparaisons d'écrans d'accueil. L'engagement privé médian a augmenté dans 3 des 8 états mesurés. Ces chiffres utilisent les médianes arrondies du tableau. Les mesures comprennent la première visite à l'information et une visite de retour plus tard dans la même session.

Dans un test séparé, le lecteur de menu a fermé son contexte audio autour de 15.0 secondes après que nous l'avons muté. La position de lecture a continué d'avancer. Unmuting a repris la lecture près de la position prévue. La fermeture du contexte audio ne garantit pas une diminution immédiate de l'utilisation de la mémoire <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Le lanceur récupère la suspension du navigateur si une requête en attente a empêché la première tentative. Au cours du premier cycle de minimisation et de restauration, le programme de lanceur a enregistré la suspension <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 dans 0 de 4 tours avant le changement et 4 de 4 après.

<details>
<summary>Gammes d ' échantillons et méthode d ' essai</summary>

| État du lanceur | Métrique | Plage précédente | Plage mise à jour |
| --- | --- | --- | --- |
| La maison, la musique | CPU (%) | 35.73–43.33 | 14.98–16.69 |
| La maison, la musique | Engagement privé (MiB) | 290.4–292.3 | 283.9–286.4 |
| Accueil, musique muette | CPU (%) | 14.83–17.64 | 9.05–10.45 |
| Accueil, musique muette | Engagement privé (MiB) | 281.9–285.8 | 277.7–284.4 |
| Renseignements, 2-10 s | CPU (%) | 5.07–8.58 | 2.73–5.46 |
| Renseignements, 2-10 s | Engagement privé (MiB) | 309.8–427.4 | 356.9–423.5 |
| Renseignements, 12-20 s | CPU (%) | 1.76–9.17 | 1.76–8.39 |
| Renseignements, 12-20 s | Engagement privé (MiB) | 298.9–342.7 | 301.1–329.6 |
| Minimisé après une demande retardée | CPU (%) | 0.78–2.50 | 0.16–0.78 |
| Minimisé après une demande retardée | Engagement privé (MiB) | 290.1–297.2 | 253.0–269.5 |
| La maison, la musique à nouveau | CPU (%) | 38.39–43.54 | 15.14–20.12 |
| La maison, la musique à nouveau | Engagement privé (MiB) | 307.4–380.4 | 302.7–394.9 |
| Informations, deuxième visite | CPU (%) | 1.09–4.53 | 0.78–3.28 |
| Informations, deuxième visite | Engagement privé (MiB) | 326.8–391.4 | 312.9–316.9 |
| À la maison, muté de nouveau | CPU (%) | 15.29–20.76 | 7.34–10.14 |
| À la maison, muté de nouveau | Engagement privé (MiB) | 313.6–331.4 | 307.5–316.4 |

Le test a utilisé quatre paires d'exécutions, chaque version passant deux fois. Chaque course a utilisé un nouveau profil local. Nous avons mesuré chaque état d'origine et la fenêtre minimisée pendant 10 secondes. Lors de la première visite à l'information, nous avons pris deux échantillons de 8 secondes chacun, de 2 à 10 secondes et de 12 à 20 secondes après l'ouverture de la page. Le premier échantillon muté a commencé 17 secondes après avoir muté le joueur. Pour tester la réessayer après avoir minimisé la fenêtre, le script a programmé une réponse simulée pour 5.1 secondes plus tard. Après la restauration de la fenêtre, nous avons confirmé que la requête simulée avait été remplie en moins de neuf secondes. L'échantillon de 10 secondes a commencé neuf secondes après la minimisation.

Après un second cycle de réduction et de restauration, le script a mesuré 10 secondes de plus dans chaque état tout en jouant de la musique à la maison, en lisant l'information et en rentrant à la maison avec la musique muette. Ces mesures ont commencé au moins 95 secondes avant la séance. Le dernier échantillon a commencé 18 secondes après le mutage.

Le premier échantillon d'écran d'accueil a commencé après un échauffement de 16 secondes. La comptabilité d'emploi <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows a couvert la commande de lancement et ses descendants, y compris les processus de courte durée qui ont commencé et quitté entre les vérifications. Nous avons soustrait l'heure CPU du processus de test. Pour l'engagement privé, nous avons résumé les octets privés des processus enfant du commandement de lancement et leurs descendants une fois par seconde. Ceci excluait l'emballage de commande et le processus de test. Nous avons pris la médiane pour chaque course, puis la médiane de ces quatre résultats. Le commit privé diffère de la mémoire résidente. Ces échantillons peuvent manquer les processus et les pics à courte durée de vie. Une lecture arrondie de CPU de 0.00% n'exclut pas une brève activité. La sortie audio a été mutée tout au long. Nous avons vérifié l'état du joueur et la position de la piste avant et après chaque mesure de la maison, y compris les deux échantillons mutés.

Nous avons exécuté chaque version à partir d'une copie séparée et vérifiée sur un bureau inactif de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows pour isoler l'entrée du pointeur. Une fenêtre sur le bureau actif peut utiliser différentes ressources. Les tâches d'arrière-plan et les conditions de puissance peuvent influer sur les mesures, en particulier lorsque les plages se chevauchent. Ces résultats ne peuvent pas prédire les taux d'images de jeu, l'utilisation totale du système CPU ou la durée de vie de la batterie.

</details>


<details>
<summary>Combien de mémoire le lanceur utilise-t-il après le changement de pages?</summary>

Lors d'un test de contrainte séparé, nous avons commencé chaque version deux fois et avons visité neuf pages dans chaque langue de lancement. Nous avons élargi les 113 entrées dans Information avant de retourner à la maison. Nous avons utilisé le même PC et le même mouvement réduit dans les deux versions. Nous n'avons pas forcé la collecte des ordures.

| Quand nous avons pris l'échantillon | Lanceur précédent (MiB) | Lancement mis à jour (MiB) |
| --- | ---: | ---: |
| Après 72 visites de pages | 1,050.5–1,051.0 | 1,076.2–1,098.5 |
| Après 30 secondes sur Home | 539.1–551.9 | 548.8–556.6 |
| Après encore 30 secondes minimisé | 422.8–431.1 | 402.7–410.9 |
| 10 secondes après la restauration de la fenêtre | 468.1–477.0 | 475.6–481.8 |

Chaque gamme montre deux observations de commit privé à travers les processus du lanceur, y compris <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2. Le commit privé diffère à la fois de l'utilisation physique RAM et de l'utilisation de la mémoire vidéo. Les deux versions ont publié de la mémoire après le retour à la maison. La version mise à jour a utilisé plus juste après la navigation et moins tout en minimisé. Ces vérifications brèves ne permettent pas d'établir l'utilisation maximale ou d'exclure une fuite de mémoire.

</details>

### Ce qui reste actif après avoir sélectionné « Jouer »

Version précédente de <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. Ce test a mesuré la mémoire résidente. Il a compté les processus du navigateur pendant que le lanceur était ouvert et le shell restant pendant le gameplay.

| État | Processus comptés | Mémoire résidente | CPU | GPU |
| --- | --- | --- | --- | --- |
| Maison visible | Shell et six processus <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 | 388.5 MiB | 0.36% | 0.07% |
| Changements d'onglets animés | Mêmes sept processus | 486.0 MiB | 2.54% | 3.56% |
| Minimisé après la navigation | Mêmes sept processus | 206.5 MiB | 0.03% | 0.00% |
| Jouer | Coque seule, 12 échantillons | 24.8–25.9 MiB | — | — |
| Entraînement hors ligne | Coque seule, 11 échantillons | 16.4–17.6 MiB | — | — |

Les trois premières rangées couvrent chacune une fenêtre d'échantillonnage. Le test de navigation est passé entre le son, les trophées, les commandes et l'affichage. Dans un test de lancement séparé, les processus du navigateur sont sortis lorsque le jeu a commencé. Les deux dernières lignes excluent le jeu et son assistant. Un tiret signifie qu'aucune valeur n'a été enregistrée. Ajouter des ensembles de travail peut compter les pages partagées plus d'une fois. Ces numéros ne peuvent pas établir une exigence minimale de RAM.

### Contenu de l’aide

Dans une version antérieure, le chargement de quatre images d'aide à la demande a réduit le document d'entrée du programme de lanceur de 4 107 148 à 3 489 252 octets. Dans sept échantillons isolés de <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 utilisant la même localité, le temps médian pour construire le contenu d'aide est passé de 25.5 à 10.6 ms. Ces mesures excluent la peinture et ne mesurent pas le démarrage total du lanceur. Les textes de licence complets restent consultables.

Une autre version a réduit le document d'entrée à 3 235 749 octets en supprimant les cadres de démonstration inutilisés. L'aperçu du 29 décembre utilise 3,872,216 octets. Il comprend le guide élargi, les traductions mises à jour, le profil du développeur et le tableau de support. Les mesures de temps antérieures ne couvrent pas ces changements.

## Stockage local

Planification d'une importation? Vérifier d'abord l'espace temporaire. Les chiffres ci-dessous décrivent une bibliothèque existante. · [Vérifier d’abord l’espace pour les fichiers temporaires](Installation.md#vérifier-lespace-nécessaire-pour-larchive)

Tailles logiques des fichiers en MiB, d'une bibliothèque de développement le 15 décembre. Les lignes peuvent comprendre des données de travail et des contenus qui se chevauchent. Le grand arbre de travail PCSB00232 est spécifique à cette bibliothèque. Ces valeurs ne sont pas des dimensions de téléchargement ou des exigences minimales de disque.

| Édition | Base | Lot | Établi avec mise à jour |
|---|---|---|---|
| PCSB00213 | 2286.6 | 425.1 | 2425.8 |
| PCSB00232 | 3629.1 | 363.4 | 6410.3 |
| PCSE00097 | 2239.6 | 380.2 | 2378.6 |
| PCSG00135 | 2201.8 | 345.8 | 2341.5 |

L'aperçu interne du 29 décembre contient 1.141 fichiers totalisant environ 2.28 GiB par taille logique. Cela inclut six runtimes de jeu et environ 1.42 GiB de ressources web de lanceur, la plupart d'entre eux chargent sur demande. Vous devez fournir séparément les données du jeu original et le logiciel système <picture><img src="../../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita. Le total couvre uniquement le dossier de prévisualisation. Le lanceur interne a également besoin de fichiers de support à l'extérieur de ce dossier pour charger des profils et préparer le jeu. Permettre un espace supplémentaire pour l'archive originale, l'extraction temporaire, le firmware, les caches shader et les sauvegardes. Les liens durs peuvent réduire l'espace utilisé sur le disque.

## Réseau et tests reproductibles

Le jeu local préparé fonctionne sur votre PC sans serveur <picture><img src="../../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified dédié. Le lanceur peut télécharger le logiciel système à partir de <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony et récupérer la [liste des supporteurs](TECHNOLOGY.md#données-locales-et-accès-au-réseau) à partir de <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Gist. Cette version n'a pas de dépôt de mise à jour configuré. Des guides externes s'ouvrent dans votre navigateur. [Multijoueur](ROADMAP.md#multijoueur) est prévu, sans date de lancement confirmée. Aucune mesure des ressources du serveur n'est disponible.

Titre de l'enregistrement ID, patch, version, pilote, résolution, bouchon, VSync et mode d'alimentation. Chauffer les ombres et répéter une route deux fois. A 30 FPS, le cadre a 33.3 ms, à 60 FPS environ 16.7 ms. Ne changer qu'un seul réglage par comparaison. Utilisez le formulaire de déclaration dans le guide de la collectivité.

---

[Premiers pas](../README.md#premiers-pas) · [Comparer les paramètres graphiques](PLAYER.md#graphismes-et-performances) · [Partager les mesures](Community.md)

---

<sub>[↑ Retour aux tests](README.md#tests) · [Tous les guides](README.md) · [Obtenir de l’aide](../SUPPORT.md#diagnostic-par-symptôme)</sub>
