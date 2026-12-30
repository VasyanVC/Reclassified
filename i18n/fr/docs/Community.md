# Questions et signalements

[<img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский](../../ru/docs/Community.md) · [<img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English](../../../docs/Community.md) · [<img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch](../../de/docs/Community.md) · **[<img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français&nbsp;✓](Community.md)** · [<img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español](../../es/docs/Community.md) · [<img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano](../../it/docs/Community.md) · [<img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski](../../pl/docs/Community.md) · [<img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語](../../ja/docs/Community.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#premiers-pas) › [Tous les guides](README.md) › [🛟 Dépannage](README.md#dépannage)</sub>

Consultez d’abord la rubrique « [Assistance](../SUPPORT.md#diagnostic-par-symptôme) ». Posez vos questions et partagez vos idées dans [Discussions](https://github.com/VasyanVC/Reclassified/discussions). Utilisez [Issues](../SUPPORT.md#choisir-un-formulaire-de-signalement) pour un bug précis ou une demande de fonctionnalité.

## Choisir un canal

| Votre objectif | Où aller | Informations à fournir |
| --- | --- | --- |
| 🗺️ Poser une question sur un futur portage | [Feuille de route des plateformes](ROADMAP.md#ordre-des-portages) | Vérifiez d’abord l’état du projet. Si vous avez une nouvelle idée, décrivez ce que vous souhaitez faire sur cet appareil. |
| 💬 Obtenir de l'aide pour la configuration ou un profil | [Q&A](https://github.com/VasyanVC/Reclassified/discussions/categories/q-a) | Une seule question, le guide que vous avez utilisé et la dernière étape qui a fonctionné |
| 💡 Comparer les améliorations possibles | [Ideas](https://github.com/VasyanVC/Reclassified/discussions/categories/ideas) | Besoin du joueur, solutions possibles et compromis à envisager |
| 📊 Partager une disposition du HUD, des paramètres ou une mesure | [Show and tell](https://github.com/VasyanVC/Reclassified/discussions/categories/show-and-tell) | Réglages décrits par écrit, scène, résultat et limites éventuelles |
| 🐞 Décrire une défaillance ou une régression | [Issues](../SUPPORT.md#choisir-un-formulaire-de-signalement) | Premier échec, comportement attendu et version concernée si vous la connaissez |
| 🛠️ Proposer une modification précise | [Demande de fonctionnalité](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) | Un résultat concret et un moyen de le vérifier |

Dans Q&A, marquez comme solution la réponse qui a résolu votre problème. Si une idée devient une demande précise, ouvrez un seul ticket avec un lien vers la discussion. Si vous soupçonnez un défaut, ajoutez si possible vos observations au ticket existant. Pour les questions confidentielles, suivez la [politique de sécurité](../SECURITY.md).

## Exemples

**Q&A** · « Comment conserver mon préréglage du HUD quand je change de PC ? » Précisez si vous avez exporté le profil et choisi la même édition. [Consultez le guide de transfert](Profiles.md) avant de publier votre question. Ne partagez pas l’archive ZIP.

**Ideas** · « Quels changements l’aperçu d’une disposition devrait-il mettre en évidence ? » Expliquez la tâche et comparez les options avant de demander une mise en œuvre précise.

**Show and tell** · « J’ai comparé les modes “Compact” et “Cadence des images” dans la même scène. » Indiquez les deux configurations, l’échelle d’affichage et les éléments restés lisibles. Pour présenter des mesures de performances, suivez la [méthode de comparaison](Comparison.md). Un test bref sur une seule machine ne permet pas de prévoir les résultats sur tous les systèmes.

[Vérifier les propositions ouvertes](Feedback.md#suggérer-une-amélioration) · [Signaler un bug](Reports.md) · [Signaler un problème de langue](Feedback.md#signaler-un-problème-de-langue)

## Partager un résultat de compatibilité

**[Parcourir les résultats des tests](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+sort%3Aupdated-desc)** · [Vérifier la couverture des tests consignés](Setup.md#choisir-votre-exemplaire-du-jeu) · [Voir l'historique des tests](../CHANGELOG.md#résultats-des-tests)

Choisissez votre édition et votre version dans le [guide de configuration](Setup.md#choisir-votre-exemplaire-du-jeu). Recherchez d’abord un signalement existant. Sélectionnez « Partager un résultat de test » pour consigner une session réussie ou une vérification partielle. Confirmez l’identifiant du titre et la version dans le formulaire, puis complétez le titre proposé avec la scène ou l’action.

### Quelle étape de test choisir ?

Choisissez l’étape la plus avancée que vous avez constatée vous-même. Un test bref est utile, même si vous avez décidé de l’interrompre.

| Ce que vous avez confirmé | Option du formulaire | Signalements |
| --- | --- | --- |
| Le lanceur s’est ouvert ou a vérifié les fichiers | **Launcher or setup only** | [Rechercher](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Launcher+or+setup+only%22+sort%3Aupdated-desc) |
| L’écran titre ou le menu du jeu est apparu | **Title screen or menus** | [Rechercher](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Title+screen+or+menus%22+sort%3Aupdated-desc) |
| Vous avez pu contrôler le personnage dans une mission ou un mode de jeu | **Mission or mode entered** | [Rechercher](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Mission+or+mode+entered%22+sort%3Aupdated-desc) |
| Vous avez atteint la fin d’une mission ou d’un mode de jeu | **Mission or mode completed** | [Rechercher](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Mission+or+mode+completed%22+sort%3Aupdated-desc) |
| Vous avez terminé toute la campagne avec cette édition et cette version | **Full campaign completed** | [Rechercher](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Full+campaign+completed%22+sort%3Aupdated-desc) |
| Vous avez testé une fonction distincte, comme un transfert de profil | **Other check** | [Rechercher](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Other+check%22+sort%3Aupdated-desc) |

<sub>Chaque recherche porte sur le nom de l’étape dans les signalements de compatibilité ouverts et fermés. Ajoutez l’identifiant du titre et la version (par exemple <code>PCSB00232 1.02</code>) pour affiner les résultats. Si la recherche ne donne rien, aucun signalement correspondant n’a été trouvé.</sub>

*Exemple* · « J’ai lancé l’opération 1, déplacé mon personnage, puis mis le jeu en pause. J’ai terminé la session à ce stade. » Choisissez « Mission or mode entered » et indiquez où vous vous êtes arrêté.

Si le problème a déjà son fil de discussion, [répondez-y](Reports.md#copier-un-commentaire-de-suivi). Pour signaler une nouvelle panne, utilisez les [formulaires de signalement de bugs](../SUPPORT.md#choisir-un-formulaire-de-signalement). Les observations de la communauté ne modifient pas automatiquement le [tableau de compatibilité vérifié](Compatibility.csv).

## Modèle de signalement

**Choisissez le bon format.** Utilisez ce brouillon pour vos observations. Pour comparer des mesures, [consignez les deux essais](Comparison.md#comparer-deux-essais). Pour les informations privées, suivez la [politique de sécurité](../SECURITY.md).

Copiez le texte, supprimez les lignes inutiles et relisez-le avant de le partager.

```text
Build, ID du jeu et version
Système d’exploitation, CPU, GPU, RAM, pilote
Scène, commandes et paramètres
Étape la plus avancée atteinte et raison de l’arrêt du test
Dernières actions ou étapes pour reproduire le problème
Résultat attendu et résultat observé
Nombre de répétitions, FPS et temps par image
```

Excluez les fichiers du jeu, les mises à jour, les clés, le micrologiciel, les images mémoire, le code traduit, les archives de sauvegarde et les chemins personnels. Vérifiez qu’aucune notification ni aucun nom de compte n’apparaît dans les coins des captures d’écran.

---

[Premiers pas](../README.md#premiers-pas) · [Consignes de contribution](../CONTRIBUTING.md) · [Politique de sécurité](../SECURITY.md)

---

<sub>[↑ Retour au dépannage](README.md#dépannage) · [Tous les guides](README.md) · [Obtenir de l’aide](../SUPPORT.md#diagnostic-par-symptôme)</sub>

[<img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский](../../ru/docs/Community.md) · [<img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English](../../../docs/Community.md) · [<img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch](../../de/docs/Community.md) · **[<img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français&nbsp;✓](Community.md)** · [<img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español](../../es/docs/Community.md) · [<img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano](../../it/docs/Community.md) · [<img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski](../../pl/docs/Community.md) · [<img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語](../../ja/docs/Community.md)
