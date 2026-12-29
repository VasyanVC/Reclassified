# Signaler un problème

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Reports.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Reports.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Reports.md) **[<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](Reports.md)** [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Reports.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Reports.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Reports.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Reports.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#premiers-pas) › [Tous les guides](README.md) › [🛟 Dépannage](README.md#dépannage)</sub>

**Un bogue peut valoir la peine d'être signalé même si cela s'est produit une seule fois.** Si le progrès semble manquant, arrêtez avant d'écraser une sauvegarde, d'importer une sauvegarde ou de réinitialiser un profil. Préservez une copie privée séparée si possible. Ne risquez pas de perdre des données pour reproduire un bug.

[Signaler un bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) · [Choisir un formulaire de signalement](../SUPPORT.md#choisir-un-formulaire-de-signalement) · [Orientations en matière de sécurité privée](../SECURITY.md)

[Vérifier les limites connues](Feedback.md#limites-connues-et-lacunes-des-tests) · [Signaler un texte incorrect](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) · [Proposer un changement](Feedback.md#suggérer-une-amélioration)

[Protégez une sauvegarde existante](Profiles.md#progression-manquante) · [Poser une question](Community.md#choisir-un-canal)

[Vérifier un correctif annoncé](#vérifier-un-correctif-annoncé) · [Copier un commentaire de suivi](#copier-un-commentaire-de-suivi)

## Trouver un signalement existant

Recherchez un symptôme distinctif ou le nom du menu touché. Dans les listes de contrôle de l'édition, cette version recherche votre titre ID et patch ensemble. Choisissez Toutes les versions à rechercher par titre ID seul. Les deux recherches comprennent les questions fermées et le travail sans étiquette. · [Listes de contrôle d'édition](Setup.md#choisir-votre-exemplaire-du-jeu)

<details><summary>Parcourir les signalements par domaine</summary>

Choisissez une zone pour voir d'abord les derniers numéros mis à jour. Ces filtres utilisent des étiquettes. Pour les rapports plus anciens ou un dépôt sans étiquettes, recherchez plutôt tous les problèmes par symptôme.

| Domaine | Ouvert | Fermé |
| --- | --- | --- |
| Configuration et lancement | [Ouvert](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Asetup+sort%3Aupdated-desc) | [Fermé](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Asetup+sort%3Aupdated-desc) |
| Graphiques et HUD | [Ouvert](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Agraphics+sort%3Aupdated-desc) | [Fermé](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Agraphics+sort%3Aupdated-desc) |
| Commandes | [Ouvert](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Ainput+sort%3Aupdated-desc) | [Fermé](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Ainput+sort%3Aupdated-desc) |
| Enregistrements et profils | [Ouvert](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aprogress+sort%3Aupdated-desc) | [Fermé](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Aprogress+sort%3Aupdated-desc) |
| Son et vidéos | [Ouvert](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aaudio-video+sort%3Aupdated-desc) | [Fermé](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Aaudio-video+sort%3Aupdated-desc) |
| Langue et texte | [Ouvert](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Alanguage+sort%3Aupdated-desc) | [Fermé](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Alanguage+sort%3Aupdated-desc) |
| Régression | [Ouvert](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aregression+sort%3Aupdated-desc) | [Fermé](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Aregression+sort%3Aupdated-desc) |
| Comparaisons des résultats | [Ouvert](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aperformance+sort%3Aupdated-desc) | [Fermé](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Aperformance+sort%3Aupdated-desc) |
| Essais de compatibilité | [Ouvert](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Acompatibility+sort%3Aupdated-desc) | [Fermé](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Acompatibility+sort%3Aupdated-desc) |

</details>

| Que trouver | <picture><img src="../../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Issues |
| --- | --- |
| Tous les signalements, y compris ceux qui sont clos | [Rechercher dans tous les tickets](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue) |
| Rapports marqués comme des bogues | [Bugs ouverts](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug) · [Bogues fermées](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+label%3Abug) |
| Par numéro | [PCSB00232](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+PCSB00232) · [PCSE00097](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+PCSE00097) · [PCSB00213](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+PCSB00213) · [PCSG00135](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+PCSG00135) |
| Régression par titre | [Ouvert](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+regression+in%3Atitle+sort%3Aupdated-desc) · [Fermé](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+regression+in%3Atitle+sort%3Aupdated-desc) · [Comment comparer les versions](Comparison.md#en-cas-de-régression-dans-une-nouvelle-version) |
| Problèmes que vous avez ouverts | [Mes rapports](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+author%3A%40me) quand ils ont été signés |

- **Même problème, toujours ouvert.** Ajouter un commentaire avec la version, l'édition et un détail le fil manque. Utilisez S'abonner pour suivre les mises à jour.
- **Rapport fermé.** Lisez le commentaire de clôture. Une fermeture peut signifier un duplicata, une décision ou une correction. Si une version ultérieure la ramène, indiquez une régression et référez-vous à la question précédente. · [signaler une régression](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml)
- **Pas de correspondance.** Utilisez un problème par problème. Un crash et une faute audio séparée font partie de différents rapports.

<sub>Tester une version sans signaler un défaut? Trouvez les résultats par étape de test ou [partagez vos observations](Community.md#partager-un-résultat-de-compatibilité). · [Trouver les résultats par étape de test](Community.md#quelle-étape-de-test-choisir-)</sub>

## Cela fonctionnait-il auparavant ?

- **Une seule version testée** — [Signaler un bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml). Une seule occurrence suffit.
- **Une version antérieure a fonctionné** — Rapporter une régression. Donnez les dernières versions de travail et les premières défaillances que vous avez utilisées. Aucun point de référence n'est requis. · [Signaler une régression](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml)
- Seulement un réglage a changé — Comparez les mesures si vous avez des tirages comparables. Pour une discussion sur les préférences, utilisez Afficher et dire. · [Comparer les mesures](https://github.com/VasyanVC/Reclassified/issues/new?template=comparison.yml) · [Présenter ses créations](Community.md#choisir-un-canal)

Gardez un problème par symptôme. Si une mise à jour coïncidait avec un pilote ou des paramètres changent, mentionnez les deux. Ne jamais risquer d'enregistrer ou de réinstaller une version plus ancienne uniquement pour compléter un rapport.

<details><summary>📆 Exemple de régression présentant une lacune dans les essais</summary>

| Version | Observation |
| --- | --- |
| A | Le préréglage HUD est chargé correctement. |
| B | Pas testé. |
| C | Le même préréglage est chargé d'un élément manquant. |

Saisissez A comme dernière version de travail et C comme première version défaillante que vous avez testée. Le changement aurait pu se produire en B ou C. Si vous ne connaissez que les dates, donnez-les plutôt. Gardez le préréglage enregistré privé.

</details>

**Écrire hors ligne ?** Choisissez votre édition et votre version, élargissez Copiez un rapport de bogue pour cette version et copiez le bloc dans une note privée. Lorsque vous revenez en ligne, recherchez le symptôme avant de le soumettre. Aucun accès aux actions n'est nécessaire. · [édition et version](Setup.md#choisir-votre-exemplaire-du-jeu)

## Informations à fournir

Vous avez modifié un réglage ? Retrouvez son nom dans l’[index des paramètres](Settings.csv), puis indiquez la valeur de votre profil. Exemple : « L’échelle de rendu était de 2× et la VSync était activée. » Si vous ignorez les valeurs par défaut, choisissez « Inconnu ». Conservez votre profil intact.

**Pour un problème de performance**, identifiez le scénario d'essai et mentionnez la GPU, la source d'énergie, la scène et la longueur de l'échantillon. Si le problème ne s'est produit qu'une seule fois, décrivez ce que vous avez vu. Un point de repère est facultatif. · [identifier le scénario d'essai](Performance.md#choisir-un-test)

| Symptôme | Observation la plus utile |
| --- | --- |
| [Contrôleur ou clavier](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) | Vérifier l'entrée. Inclure la connexion, tout remapper et l'endroit où l'entrée fonctionne. · [Vérifier les commandes](../SUPPORT.md#vérifier-la-manette) |
| Crash ou gel | Dernier écran visible, dernière action et poursuite du son ou de l'entrée |
| La mission cesse de progresser | Mission, objectif, point de contrôle et premier événement manquant |
| Sauvetage manquant ou trophée | Indique si le joueur local sélectionné a changé, quel enregistrement est manquant et si les filtres sont actifs. Omettre le nom du joueur. |
| [Progression manquante](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml) | Vérifiez le lecteur et les filtres. Décrivez le dernier enregistrement visible sans fixer les sauvegardes. · [Vérifier le joueur et les filtres](Profiles.md#progression-manquante) |
| [Dialogue silencieux](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) | Gameplay ou film, langue affectée et si la musique et les effets continuent de jouer |
| Le réglage de la superposition se réinitialise | Quel réglage, où vous l'avez changé et si le changement a survécu à un redémarrage |

**Rapport illustratif** · L'exemple ci-dessous décrit un problème hypothétique.

> [**Bogue] L'audio s'arrête après le retour du menu pause**
>
> Au cours d'une mission, j'ai fait une pause, j'ai ouvert Sound et repris sans changer les curseurs. Je m'attendais à ce que le dialogue et la musique reprennent ensemble. La musique reprit, mais le dialogue resta silencieux. C'est arrivé une fois. Je n'ai pas essayé de le répéter.

Ajoutez votre propre version, le titre ID et la version du jeu dans le formulaire. Utiliser Inconnu si le lanceur ne peut pas s'ouvrir. Ne jamais partager le contenu du jeu, le firmware, les clés, les sauvegardes, les sauvegardes de mémoire, les détails de compte ou les journaux non édités.

## Vérifier un correctif annoncé

Ouvrez les bogues avec une requête de tirage liée afficher les modifications proposées. Vérifiez si la demande de tirage a été fusionnée et quelle version l'inclut avant de procéder à un nouveau test. · [Bugs ouverts avec une pull request associée](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug+linked%3Apr+sort%3Aupdated-desc)

Commencer par les rapports terminés. Lisez le commentaire de clôture et vérifiez quelle version contient la modification. Un problème fermé à lui seul n'établit pas que le correctif est dans votre copie. · [rapports clôturés comme achevés](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aclosed+reason%3Acompleted+label%3Abug+sort%3Aupdated-desc)

1. Correspondez au titre ID, version de jeu, scène et paramètres pertinents. Enregistrez toute différence que vous ne pouvez pas éviter.
2. Utilisez un profil séparé si nécessaire. Passez à toute étape qui pourrait écraser le progrès ou exposer des données privées.
3. Comparez la même action sur les versions touchées et plus récentes lorsque les deux sont disponibles. Si vous n'avez qu'une seule version, dites-le.

| Que s'est-il passé ? | Où écrire |
| --- | --- |
| Le symptôme est à nouveau apparu. | Répondre au fil d'origine avec la première étape qui échoue toujours. |
| Vous ne pouviez pas le reproduire. | Répondre avec la version et le nombre de tentatives. Une exécution propre ne peut pas établir une correction pour tout le monde. |
| Le problème a disparu et est revenu plus tard | [Déposez une régression](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) et liez la question précédente. |
| Un symptôme différent est apparu | Cherchez ce symptôme avant d'ouvrir un rapport séparé. · [Rechercher ce symptôme](#trouver-un-signalement-existant) |

### Copier un commentaire de suivi

Copiez ce bloc dans le problème existant et supprimez les lignes inutilisées. Si la conversation est verrouillée, vérifiez un remplacement lié avant de déposer un nouveau rapport.

```text
Résultat : observé à nouveau / non observé / impossible à tester sans risque
Build testé :
Build antérieur concerné (si connu) :
ID du jeu et version du jeu :
Scène et action :
Problème observé lors de __ tentatives sur __ :
Différences par rapport à la configuration initiale :
```

[Mes rapports](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+author%3A%40me+sort%3Aupdated-desc) · [Les fils auxquels j'ai participé](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+involves%3A%40me+sort%3Aupdated-desc) · [Historique des tests](../CHANGELOG.md)

## Après l’envoi

Gardez le numéro du numéro et abonnez-vous au thread. Lorsqu'une nouvelle version est disponible, vérifiez la correction rapportée avant de déposer une autre déclaration. · [vérifier la correction rapportée](#vérifier-un-correctif-annoncé)

Si le tracker n'est pas disponible, gardez une ébauche de rapport local. Le mot "privé" dans une description de version ne rend pas un problème confidentiel. · [projet de rapport local](Community.md#modèle-de-rapport)

[Couverture connue des tests](../CHANGELOG.md#résultats-des-tests) · [Sauvegardes de profils](Profiles.md#transférer-un-profil-vers-un-autre-pc) · [Retour au fichier README](../README.md#premiers-pas)

---

<sub>[↑ Retour au dépannage](README.md#dépannage) · [Tous les guides](README.md) · [Obtenir de l’aide](../SUPPORT.md#diagnostic-par-symptôme)</sub>
