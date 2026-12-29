# Tests de performances et de régression

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Comparison.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Comparison.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Comparison.md) **[<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](Comparison.md)** [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Comparison.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Comparison.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Comparison.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Comparison.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#premiers-pas) › [Tous les guides](README.md) › [📊 Tests](README.md#tests)</sub>

[📊 Choisir un test enregistré](Performance.md#choisir-un-test) · [🧮 Calculer sur <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](#calculer-sur-github) · [🐞 Signaler une régression](#en-cas-de-régression-dans-une-nouvelle-version)

## Comparer deux essais

Dans le test de batterie, seul Mission_01 a des résultats pour les deux versions. Les retests branchés couvrent les missions 1 et 7. Comparez les parcours de la même mission en utilisant la même source d'énergie. Le test de répétabilité de la mission 7 a son propre niveau de référence. · [Essai de batterie](Performance.md#campagne-de-tests-sur-radeon) · [les réessais branchés;](Performance.md#nouveaux-tests-sur-secteur) · [Essai de répétabilité de la mission 7](Performance.md#reproductibilité-des-tests-de-la-mission-7)

Utiliser la même [édition et patch](Editions.md), scène, position de la caméra et séquence d'entrée. Changez une variable. Pour une comparaison de version, conservez les mêmes paramètres graphiques. Pour une comparaison des paramètres, conservez la même version.

| Question | Exécuter A | Exécution B | Enregistrement |
| --- | --- | --- | --- |
| L'ouverture de la superposition ajoute-t-elle de la charge ? | Écran de titre, panneau fermé | Même écran, trophées ouverts | CPU, GPU et mémoire résidente pour les mêmes processus |
| La navigation affecte-t-elle le lanceur? | Accueil, visible | Changer les onglets à un rythme régulier | Shell et tous les processus <picture><img src="../../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2 |
| Une mission a-t-elle été moins lisse ? | Version antérieure | Version plus récente | Durée moyenne de FPS, 1% basse et p99 |
| Une entrée a-t-elle cessé de répondre? | Version de travail | Version suspectée | Paramètres du profil, appareil, action assignée et résultat observé |

### Répéter la vérification

1. Sauvegardez votre profil avant de changer de version. Utiliser un profil jetable pour les tests qui pourraient changer les progrès. Gardez vos sauvegardes privées.
2. Écrire la version, le titre ID, version de jeu, pilote, résolution, échelle, frame cap, VSync et mode de puissance. Gardez la fenêtre visible.
3. Laisser finir la préparation de l'ombrage. Exécutez la route une fois pour vous réchauffer. Pour un numéro de première diffusion, notez que le premier passe séparément.
4. Alternative A, B, A, B avec des fenêtres de prélèvement égales. Pour l'[essai de la superposition](Performance.md#impact-de-la-superposition-sur-les-performances), sautez les quatre premières secondes après chaque basculement et échantillonnez environ douze secondes.
5. Gardez chaque résultat. Si l'écart entre les répétitions dépasse le changement apparent, décrire la variation. Éviter une revendication de vitesse générale.

## Calculer sur GitHub

Avec l'accès à l'écriture et les Actions activées, ouvrez Actions → Comparez deux exécutions → Exécutez le workflow. Le workflow doit exister sur la branche par défaut. Sélectionnez une branche de confiance. Ce calcul utilise uniquement les numéros fournis. Il ne dirige jamais le jeu.

1. Saisissez une ou plusieurs paires. Chaque champ prend A, un espace, puis B. Utilisez jusqu'à huit chiffres avant le point décimal et jusqu'à quatre décimales. Omettre des unités et des milliers de séparateurs. FPS et p99 doivent être positifs. CPU et GPU acceptent 0–100, et la mémoire accepte zéro ou plus MiB. Laisser les lignes non mesurées en blanc. Les personnes ayant accès au dépôt peuvent voir les entrées et les journaux de flux de travail. Entrez seulement les mesures que vous avez l'intention de partager.
2. Pour l'[exemple d'écran de titre](Performance.md#impact-de-la-superposition-sur-les-performances), saisissez <code>13.87 13.93</code> sous GPU et <code>811.7 813.3</code> sous mémoire résidente.
3. Ouvrez l'exécution terminée et lisez Résumé. L'exemple donne +0.06 pp et +1.6 MiB à partir des chiffres affichés. Aucun problème ou commentaire n'est affiché automatiquement.
4. Avec vos propres données, choisissez Ébauche d'une comparaison ou Ébauche d'une régression dans le résumé. <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub ouvre un formulaire modifiable avec les mesures dans le champ de résultats. Confirmer les unités, ajouter les identifiants de version et le nombre de répétitions, puis examiner le rapport avant de soumettre. Si le champ est vide, copiez le tableau du résumé. Ne jamais présenter l'exemple comme une nouvelle observation.

Sans accès écrit, utilisez la comparaison Performance ou la [régression après une mise à jour](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) directement. Choisissez un formulaire · [Comparaison des performances](https://github.com/VasyanVC/Reclassified/issues/new?template=comparison.yml) · [Choisir un formulaire](../SUPPORT.md#choisir-un-formulaire-de-signalement) · [Calcul manuel](#interpréter-les-chiffres).

## Interpréter les chiffres

Exemple de la [mission 1](Performance.md#test-déclairage-de-la-mission-1). Avec le traçage, le FPS moyen est passé de 14.32 à 15.24, tandis que le temps d'exécution du p95 est passé de 83.70 à 88.15 ms. Plus d'images par seconde en moyenne peut toujours signifier des attentes plus longues pour certaines images.

Soustraire A de B. Une lecture GPU de 13.87% suivie d'une variation de 13.93% de +0.06 points de pourcentage. Un temps par image plus élevé de p99 signifie des cadres plus lents près de la queue. Un plus haut 1% faible indique généralement une livraison plus lisse. À un plafond de 60 FPS, comparez les deux mesures même lorsque la moyenne reste près de 60.

Utilisez le même dénominateur CPU tout au long. Un processus utilisant un noyau logique complet lit 100% dans un outil par cœur et environ 8.33% d'une machine à 12 fils. Inscrivez les pourcentages pour les comparaisons à l'échelle de la machine. Laissez les mesures manquantes en blanc.

## En cas de régression dans une nouvelle version

Une régression est un comportement qui a déjà fonctionné et qui échoue maintenant. Enregistrez la dernière version de travail que vous avez effectivement testée et la première version défaillante que vous avez testée. S'il y a des versions non testées entre les deux, dites-le. Si vous n'avez qu'une seule version, signalez un bug. · [signaler un bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml)

**Exemple** — Une entrée a fonctionné sur la version A et s'est arrêtée sur la version D. Si B et C n'ont jamais été testés, déclarez A comme la dernière version de travail que vous avez essayée et D comme la première défaillance que vous avez observée. Laissez la cause ouverte. Aucune rétrogradation ou répétition d'une étape risquée n'est nécessaire.

[Rechercher les régressions ouvertes](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) · [Signaler une régression](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) · [Vérifier un correctif annoncé](Reports.md#vérifier-un-correctif-annoncé)

| Champ de rapport | Inclure |
| --- | --- |
| Environnement | Titre ID, patch, OS, CPU, GPU, RAM, mode pilote et alimentation |
| A et B | Construire des identificateurs, le changement unique et tout écart non testé |
| Étapes | Scène, paramètres, actions, comportement attendu et réel |
| Preuves | Pour un bug fonctionnel, décrivez le premier changement visible. Pour un point de repère, inclure les répétitions, les unités, la durée d'échantillonnage et la portée du processus. |

Supprimer les chemins privés et les noms de comptes. Ne jamais joindre le contenu du jeu, le firmware, les clés, les sauvegardes ou les sauvegardes de mémoire.

[Mesures enregistrées](Performance.md) · [Historique des tests](../CHANGELOG.md) · [Assistance](../SUPPORT.md)

---

<sub>[↑ Retour aux tests](README.md#tests) · [Tous les guides](README.md) · [Obtenir de l’aide](../SUPPORT.md#diagnostic-par-symptôme)</sub>
