# Tests de performances et de régression

<table align="center"><thead><tr><th colspan="8" align="center">🌐 Choisir une langue</th></tr></thead><tbody><tr><td align="center" valign="top" width="77"><a href="../../ru/docs/Comparison.md"><img src="../../../docs/marks/ru.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Русский&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../../docs/Comparison.md"><img src="../../../docs/marks/gb.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;English&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../de/docs/Comparison.md"><img src="../../../docs/marks/de.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Deutsch&nbsp;</a></td><td align="center" valign="top" width="77"><a href="Comparison.md"><img src="../../../docs/marks/fr.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;✅<br>&nbsp;Français&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../es/docs/Comparison.md"><img src="../../../docs/marks/es.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Español&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../it/docs/Comparison.md"><img src="../../../docs/marks/it.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Italiano&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../pl/docs/Comparison.md"><img src="../../../docs/marks/pl.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;Polski&nbsp;</a></td><td align="center" valign="top" width="77"><a href="../../ja/docs/Comparison.md"><img src="../../../docs/marks/jp.svg" width="21" height="14" align="absmiddle" alt=""/>&nbsp;⬜<br>&nbsp;日&#8288;本&#8288;語&nbsp;</a></td></tr></tbody></table>

<p align="center"><sub><a href="../README.md#premiers-pas"><picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified</a> › <a href="README.md">🧭&nbsp;Tous les guides</a> › <a href="README.md#tests">📊 Tests</a></sub></p>

**La version 0.0.2 est en développement. La dernière version disponible pour Windows x64 est la 0.0.1.**<br>
🛠️ [Code source et compilation](../../../src/BUILD.txt) · [src](https://github.com/VasyanVC/Reclassified/tree/main/src) · [GPL-3.0-only](../../../LICENSE) · [Releases](https://github.com/VasyanVC/Reclassified/releases)

<details>
<summary><picture><img src="../../../docs/marks/reclassified.svg" width="16" height="16" align="absmiddle" alt=""/></picture>&nbsp;<strong>Rubriques associées du lanceur</strong></summary>

Ouvrez les informations du lanceur et choisissez une rubrique ou consultez le même contenu ici en suivant les liens ci-dessous.

- 🚀 **<a href="../../../docs/guide/fr.md#01-vue-densemble-et-premiers-pas">01 Vue d’ensemble et premiers pas</a>** — <a href="../../../docs/guide/fr.md#vérifier-les-réglages-en-jeu">Vérifier les réglages en jeu</a>
- 🖥️ **<a href="../../../docs/guide/fr.md#02-compatibilité-et-performances">02 Compatibilité et performances</a>** — <a href="../../../docs/guide/fr.md#performances-et-temps-de-rendu-par-image">Performances et temps de rendu par image</a>
- 🎮 **<a href="../../../docs/guide/fr.md#04-paramètres-de-jeu-sur-pc">04 Paramètres de jeu sur PC</a>** — <a href="../../../docs/guide/fr.md#suivre-et-interpréter-les-indicateurs-de-performance">Suivre et interpréter les indicateurs de performance</a>
- 🎛️ **<a href="../../../docs/guide/fr.md#05-superposition-et-réglages-en-jeu">05 Superposition et réglages en jeu</a>** — <a href="../../../docs/guide/fr.md#affichage-son-et-suivi-en-jeu">Affichage, son et suivi en jeu</a>

</details>

[📊 Choisir un test documenté](Performance.md#choisir-un-test) · [🧮 Calculer sur <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](#calculer-sur-github) · [🐞 Signaler une régression](#en-cas-de-régression-dans-une-nouvelle-version)

## Comparer deux essais

Dans le [test sur batterie](Performance.md#campagne-de-tests-sur-radeon), seule Mission_01 donne des résultats pour les deux versions. Les [nouveaux tests sur secteur](Performance.md#nouveaux-tests-sur-secteur) couvrent les missions 1 et 7. Comparez les essais d’une même mission avec la même alimentation. Le [test de répétabilité de la mission 7](Performance.md#reproductibilité-des-tests-de-la-mission-7) a sa propre mesure de référence.

Utilisez la même [édition et le même correctif](Editions.md), la même scène, la même position de caméra et la même séquence de commandes. Ne modifiez qu’une variable. Pour comparer des versions, gardez les mêmes réglages graphiques. Pour comparer des réglages, gardez la même version.

| Question | Essai A | Essai B | À relever |
| --- | --- | --- | --- |
| Ouvrir la superposition augmente-t-il la charge ? | Écran titre, superposition fermée | Même écran, onglet « Trophées » ouvert | Charge du CPU et du GPU, mémoire résidente des mêmes processus |
| La navigation a-t-elle un effet sur le lanceur ? | Écran d’accueil visible | Changer d’onglet à un rythme régulier | Interface hôte et tous les processus <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 |
| Une mission est-elle devenue moins fluide ? | Version antérieure | Version plus récente | FPS moyens, 1% low et p99 des temps de rendu par image |
| Une commande a-t-elle cessé de répondre ? | Version fonctionnelle | Version suspectée | Réglages du profil, périphérique, action affectée et résultat observé |

### Répéter la vérification

1. Sauvegardez votre profil avant de changer de version. Utilisez un profil temporaire pour les tests susceptibles de modifier la progression. Gardez vos sauvegardes privées.
2. Notez la version du lanceur, l’identifiant du titre, la version du jeu, le pilote, la résolution, l’échelle de rendu, la limite de FPS, la VSync et le mode d’alimentation. Gardez la fenêtre visible.
3. Attendez la fin de la préparation des shaders. Effectuez une fois le trajet pour préchauffer le cache. Si le problème survient au premier passage, consignez ce passage séparément.
4. Alternez les essais A, B, A, B avec des périodes de mesure de même durée. Pour le [test de la superposition](Performance.md#impact-de-la-superposition-sur-les-performances), ignorez les quatre premières secondes après chaque changement d’état, puis mesurez pendant environ douze secondes.
5. Conservez chaque résultat. Si l’écart entre les répétitions dépasse le changement apparent, décrivez les variations sans conclure à un gain de vitesse général.

## Calculer sur GitHub

Si vous avez les droits d’écriture et qu’Actions est activé, ouvrez « Actions → Compare two runs → Run workflow ». Le workflow doit exister sur la branche par défaut. Choisissez une branche de confiance. Le calcul utilise uniquement les valeurs fournies et ne lance jamais le jeu.

1. Saisissez une ou plusieurs paires. Pour chaque champ, indiquez A, une espace, puis B. Utilisez au maximum huit chiffres avant le point décimal et quatre après. N’ajoutez ni unité ni séparateur de milliers. Les FPS et le p99 doivent être strictement positifs. Les valeurs du CPU et du GPU vont de 0 à 100. La mémoire en MiB doit être positive ou nulle. Laissez les lignes sans mesure vides. Les personnes ayant accès au dépôt peuvent voir les entrées et les journaux du workflow. Ne saisissez que les mesures que vous souhaitez partager.
2. Pour l’[exemple de l’écran titre](Performance.md#impact-de-la-superposition-sur-les-performances), saisissez <code>13.87 13.93</code> dans le champ du GPU et <code>811.7 813.3</code> dans celui de la mémoire résidente.
3. Ouvrez l’exécution terminée et consultez « Summary ». À partir des chiffres affichés, l’exemple donne +0,06 pp et +1,6 MiB. Aucun ticket ni commentaire n’est publié automatiquement.
4. Pour vos propres données, choisissez « Draft a comparison » ou « Draft a regression » dans le récapitulatif. <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub ouvre un formulaire modifiable où les mesures figurent dans le champ des résultats. Vérifiez les unités, ajoutez les identifiants des versions et le nombre de répétitions, puis relisez le signalement avant de l’envoyer. Si le champ est vide, copiez le tableau du récapitulatif. Ne présentez jamais l’exemple comme une nouvelle observation.

Sans accès en écriture, utilisez directement « [Performance comparison](https://github.com/VasyanVC/Reclassified/issues/new?template=comparison.yml) » ou « [Regression after an update](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) ». [Choisir un formulaire](../SUPPORT.md#choisir-un-formulaire-de-signalement) · [Calcul manuel](#interpréter-les-chiffres).

## Interpréter les chiffres

Exemple de la [mission 1](Performance.md#test-déclairage-de-la-mission-1). Traçage désactivé, la moyenne est passée de 14,32 à 15,24 FPS, tandis que le p95 des temps de rendu par image est passé de 83,70 à 88,15 ms. Même avec davantage d’images par seconde en moyenne, certaines images peuvent se faire attendre plus longtemps.

Soustrayez A de B. Une charge du GPU passant de 13,87 % à 13,93 % varie de +0,06 point de pourcentage. Un p99 plus élevé traduit un allongement des temps de rendu parmi les images les plus lentes. Un « 1% low » plus élevé indique généralement une meilleure fluidité. Avec une limite de 60 FPS, comparez les deux indicateurs même si la moyenne reste proche de 60.

Gardez la même base de calcul pour le CPU. Un processus qui occupe entièrement un cœur logique représente 100 % dans un outil de mesure par cœur et environ 8,33 % de la capacité totale d’une machine à 12 threads. Pour les comparaisons, utilisez les pourcentages rapportés à la machine entière. Laissez vides les champs des mesures manquantes.

## En cas de régression dans une nouvelle version

Une régression se produit lorsqu’une fonction qui marchait auparavant ne fonctionne plus. Parmi les versions effectivement testées, notez la dernière qui fonctionnait et la première présentant le problème. Précisez si des versions intermédiaires n’ont pas été testées. Si vous n’avez qu’une seule version, [signalez un bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml).

**Exemple** — Une commande fonctionnait dans la version A et ne fonctionne plus dans la version D. Si vous n’avez pas testé B et C, indiquez A comme dernière version fonctionnelle essayée et D comme première version où vous avez constaté l’échec. Ne présumez pas de la cause. Inutile de revenir à une version antérieure ou de répéter une étape risquée.

[Rechercher les régressions ouvertes](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [Signaler une régression](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) · [Vérifier un correctif annoncé](Reports.md#vérifier-un-correctif-annoncé)

| Champ du signalement | Inclure |
| --- | --- |
| Environnement | Identifiant du titre, correctif, système d’exploitation, CPU, GPU, RAM, pilote et mode d’alimentation |
| A et B | Identifiants des versions, seule variable modifiée et éventuelles versions intermédiaires non testées |
| Étapes | Scène, paramètres, actions, comportement attendu et réel |
| Éléments de vérification | Pour un bug fonctionnel, décrivez le premier changement visible. Pour un test de performances, précisez le nombre de répétitions, les unités, la durée de mesure et les processus pris en compte. |

Supprimez les chemins privés et les noms de compte. Ne joignez jamais de contenu du jeu, de micrologiciel, de clés, de sauvegardes ou d’images mémoire.

[Mesures enregistrées](Performance.md) · [Historique des tests](../CHANGELOG.md) · [Assistance](../SUPPORT.md)

---

<sub>[↑ Retour aux tests](README.md#tests) · [Tous les guides](README.md) · [Obtenir de l’aide](../SUPPORT.md#diagnostic-par-symptôme)</sub>
