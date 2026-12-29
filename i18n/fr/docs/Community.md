# Questions et signalements

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Community.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Community.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Community.md) **[<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](Community.md)** [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Community.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Community.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Community.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Community.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#premiers-pas) › [Tous les guides](README.md) › [🛟 Dépannage](README.md#dépannage)</sub>

Vérifiez le [support](../SUPPORT.md#diagnostic-par-symptôme) d'abord. Utilisez [Discussions](https://github.com/VasyanVC/Reclassified/discussions) pour des questions et des idées, ou Problèmes pour une requête de bogues ou de fonctionnalités spécifiques. · [Sujets](../SUPPORT.md#choisir-un-formulaire-de-signalement)

## Choisir un canal

| Ce que tu veux faire | Où aller | Informations à fournir |
| --- | --- | --- |
| 🗺️ Poser une question sur un futur portage | [Feuille de route de la Plateforme](ROADMAP.md#ordre-des-portages) | Vérifiez d'abord l'état. Pour une nouvelle idée, décrivez ce que vous voulez faire sur cet appareil. |
| 💬 Obtenir de l'aide pour la configuration ou un profil | [Q&A](https://github.com/VasyanVC/Reclassified/discussions/categories/q-a) | Une seule question, le guide que vous avez utilisé et la dernière étape qui a fonctionné |
| 💡 Comparer les améliorations possibles | [Les idées](https://github.com/VasyanVC/Reclassified/discussions/categories/ideas) | Le joueur a besoin, des alternatives et un compromis |
| 📊 Partager une disposition du HUD, des paramètres ou une mesure | [Présenter ses créations](https://github.com/VasyanVC/Reclassified/discussions/categories/show-and-tell) | Paramètres dans le texte, la scène, le résultat et toute limitation |
| 🐞 Décrire une défaillance ou une régression | [Sujets](../SUPPORT.md#choisir-un-formulaire-de-signalement) | Première défaillance, comportement attendu et version affectée si connu |
| 🛠️ Proposer un changement spécifique | [Demande de fonctionnalité](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) | Un résultat concret et un moyen de le vérifier |

Dans Q&A, marquez la réponse qui a résolu votre problème comme la réponse. Si une idée devient une demande concrète, ouvrez une seule question et revenez à la discussion. Dans le cas d'un défaut présumé, ajouter de nouvelles preuves à la question existante, dans la mesure du possible. Suivre la [politique de sécurité](../SECURITY.md) pour les préoccupations privées.

## Exemples

**Q&A** · Comment puis-je conserver mon préréglage HUD lors d'un déplacement vers un autre PC ? Vérifiez le guide de transfert avant d'afficher. Gardez le ZIP privé. · [Consulter le guide de transfert](Profiles.md)

**Les idées** · Quelles modifications devraient être mises en évidence par un aperçu de la mise en page?

**Présenter ses créations** · J'ai comparé Compact et Frame pacing dans la même scène.Liste les deux configurations, l'échelle d'affichage et ce qui restait lisible. Pour un résultat de performance, suivez la [méthode de comparaison](Comparison.md). Un court test sur une seule machine ne prédit pas tous les systèmes.

[Vérifier les propositions ouvertes](Feedback.md#suggérer-une-amélioration) · [Signaler un bug](Reports.md) · [Retour d'information linguistique](Feedback.md#signaler-un-problème-de-langue)

## Partager un résultat de compatibilité

**[Parcourir les résultats des tests](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+sort%3Aupdated-desc)** · [Vérifier la couverture des tests consignés](Setup.md#choisir-votre-exemplaire-du-jeu) · [Voir l'historique des tests](../CHANGELOG.md#résultats-des-tests)

Choisissez votre édition et votre version dans le [guide de configuration](Setup.md#choisir-votre-exemplaire-du-jeu). Vérifiez d'abord un rapport existant. Sélectionnez Partager un résultat de test pour enregistrer une session réussie ou une vérification partielle. Confirmez le titre ID et la version dans la forme et terminez le titre suggéré avec la scène ou l'action.

### Quelle étape de test choisir ?

Choisissez le point le plus éloigné que vous avez observé personnellement. Un court test est utile même si vous avez arrêté par choix.

| Ce que vous avez confirmé | Sélectionner dans le formulaire | Rapports |
| --- | --- | --- |
| Le lanceur a ouvert ou vérifié les fichiers | **Lanceur ou configuration uniquement** | [Rechercher](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Launcher+or+setup+only%22+sort%3Aupdated-desc) |
| L'écran de titre ou le menu propre du jeu est apparu | **Ecran de titre ou menus** | [Rechercher](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Title+screen+or+menus%22+sort%3Aupdated-desc) |
| Vous pouvez contrôler le personnage dans une mission ou un mode | **Mission ou mode entré** | [Rechercher](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Mission+or+mode+entered%22+sort%3Aupdated-desc) |
| Vous avez atteint la fin d'une mission ou mode | **Mission ou mode achevé** | [Rechercher](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Mission+or+mode+completed%22+sort%3Aupdated-desc) |
| Vous avez terminé toute la campagne sur cette édition et version | **Campagne complète terminée** | [Rechercher](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Full+campaign+completed%22+sort%3Aupdated-desc) |
| Vous avez vérifié une fonctionnalité séparée, comme un transfert de profil | **Autre contrôle** | [Rechercher](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Acompatibility+in%3Abody+%22Other+check%22+sort%3Aupdated-desc) |

<sub>Chaque recherche recherche le nom de la scène dans des rapports de compatibilité ouverts et fermés. Ajoutez votre titre ID et version (par exemple <code>PCSB00232 1.02</code>) pour réduire les résultats. Une recherche vide signifie qu'aucun rapport correspondant n'a été trouvé.</sub>

*Exemple* · Je suis entré dans l'opération 1, je me suis déplacé et je me suis arrêté. J'ai terminé la session là-bas.=Choisissez Mission ou mode entré et indiquez où vous avez arrêté.

Si un défaut a déjà un fil, répondez-y. Pour signaler un nouvel échec, utilisez les [formulaires de bogue](../SUPPORT.md#choisir-un-formulaire-de-signalement). Les observations communautaires ne modifient pas automatiquement le [tableau de compatibilité vérifié](Compatibility.csv). · [y répondre](Reports.md#copier-un-commentaire-de-suivi)

## Modèle de rapport

**Choisissez le bon format.** Utilisez cette ébauche pour les observations. Pour une comparaison mesurée, enregistrez les deux essais. Pour des informations privées, suivez la [politique de sécurité](../SECURITY.md). · [enregistrer les deux séries](Comparison.md#comparer-deux-essais)

Copiez le texte, supprimez les lignes non pertinentes et examinez-le avant de partager.

```text
Build, ID du jeu et version
Système d’exploitation, CPU, GPU, RAM, pilote
Scène, commandes et paramètres
Étape la plus avancée atteinte et raison de l’arrêt du test
Dernières actions ou étapes pour reproduire le problème
Résultat attendu et résultat observé
Nombre de répétitions, FPS et temps par image
```

Exclure les fichiers de jeu, les mises à jour, les clés, le firmware, les dumps de mémoire, le code traduit, enregistrer les archives et les chemins personnels. Vérifiez les coins des captures d'écran pour les notifications et les noms de compte.

---

[Premiers pas](../README.md#premiers-pas) · [Lignes directrices concernant les contributions](../CONTRIBUTING.md) · [Politique de sécurité](../SECURITY.md)

---

<sub>[↑ Retour au dépannage](README.md#dépannage) · [Tous les guides](README.md) · [Obtenir de l’aide](../SUPPORT.md#diagnostic-par-symptôme)</sub>
