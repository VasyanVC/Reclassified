# Bugs et améliorations

[<kbd><img src="../../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../../docs/Feedback.md) [<kbd><img src="../../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../../ru/docs/Feedback.md) [<kbd><img src="../../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../../de/docs/Feedback.md) **[<kbd><img src="../../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](Feedback.md)** [<kbd><img src="../../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../../es/docs/Feedback.md) [<kbd><img src="../../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../../it/docs/Feedback.md) [<kbd><img src="../../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../../pl/docs/Feedback.md) [<kbd><img src="../../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../../ja/docs/Feedback.md)

<sub>[<picture><img src="../../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](../README.md#premiers-pas) › [Tous les guides](README.md) › [🛟 Dépannage](README.md#dépannage)</sub>

**Quelque chose s'est cassé ?** · [Signaler un bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) · [Consulter les bugs ouverts](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Abug) · [Trouver un formulaire spécialisé](../SUPPORT.md#choisir-un-formulaire-de-signalement)

Quelque chose pourrait fonctionner mieux? Proposer une amélioration · [Suggérer une amélioration](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) · [Propositions ouvertes](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement) · [Propositions les plus discutées](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aenhancement+sort%3Acomments-desc)

## Limites connues et lacunes des tests

[Compatibilité des logiciels du système](Installation.md#4-configurer-le-logiciel-système) · Utilisez le <picture><img src="../../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony PUP officiel non modifié. La cible est 3.74 ou ultérieure. Cette version accepte 3.74 seulement.

Ce tableau présente les limites actuelles, les caractéristiques prévues et les lacunes dans les essais. L'historique du test distingue les résultats du jeu du 15 décembre des vérifications du lanceur du 29 décembre. Certaines entrées n'ont pas de problème correspondant. Voir le traqueur de problèmes pour les rapports. · [historique des essais](../CHANGELOG.md#résultats-des-tests) · [pisteur d'émission](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue)

| Domaine | Ce qui est connu | Qu'est-ce qui aiderait |
| --- | --- | --- |
| 🖥️ Disponibilité de la plateforme | Seulement <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64 est en test interne. Les ports prévus n'ont pas de dates de sortie. <picture><img src="../../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U est provisoire. · [Portages prévus](ROADMAP.md#ordre-des-portages) | Pour les suggestions de plateforme, décrivez votre cas d'utilisation. · [décrire votre cas d'utilisation](#suggérer-une-amélioration) |
| 📊 Taux-cadre | Le <picture><img src="../../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Radeon intégré a raté la cible de 60 FPS de la mission 7 et l'essai d'éclairage de la mission 1. · [Réexamen de la mission 7](Performance.md#reproductibilité-des-tests-de-la-mission-7) · [Test d’éclairage de la mission 1](Performance.md#test-déclairage-de-la-mission-1) | Inclure votre GPU, source d'énergie, échelle de rendu et scène dans une [comparaison](Comparison.md). |
| Langues du jeu | Votre édition détermine les langues et les films disponibles. Le langage de jeu que vous sélectionnez affecte également le dialogue. Le langage du lanceur contrôle sa propre interface, les notifications de trophée et l'invite de saut. | Vérifiez votre titre ID. Signalez un texte incorrect si une sélection prise en charge affiche la mauvaise langue. · [Vérifier l’identifiant du titre](Editions.md) · [Signaler un texte incorrect](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) |
| Raccourci de superposition | Le toggle accepte une touche clavier ou un bouton contrôleur. Les boutons de souris et les axes de bâton ne peuvent pas basculer. | Signaler une obligation qui échoue ou demande un autre type d'entrée. · [Signaler une affectation de touche qui ne fonctionne pas](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) · [demander un autre type d'entrée](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) |
| Statistiques | Un horodatage manquant ou une vieille sauvegarde sans compteur enregistré peut laisser une valeur vide. | Examinez les statistiques manquantes. Si une valeur enregistrée précédemment disparaît, conservez l'enregistrement original. · [Vérifier les statistiques manquantes](PLAYER.md#comprendre-les-statistiques-manquantes) |
| Campagne | Les huit combinaisons ont passé des vérifications de lancement et de retour. Le record de gameplay séparé couvre l'opération 1 sur PCSB00232 1.02. · [vérification du lancement et du retour](Editions.md#tests-de-lancement) | Partager un résultat d'essai avec l'édition, la mission et le dernier point de contrôle atteint. · [Partager un résultat de test](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml) |
| Multijoueur | Deux phases de lancement possibles. Aucune date n'est fixée. | Voir la [feuille de route](ROADMAP.md#multijoueur). La version actuelle prend en charge le jeu local. |
| Contrôleurs physiques | La détection de <picture><img src="../../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense a été vérifiée. Les tests d'entrée du logiciel n'établissent pas les vibrations ou le support de mouvement sur un appareil physique. | [Décrivez l'appareil](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml), la connexion et l'action qui devraient produire une rétroaction. |
| Entraînement hors ligne | Sept des huit effets testés avaient des observations à l'appui, mais la protection de l'allié n'a pas été confirmée. | Consigner la scène et les résultats observés dans un rapport d'essai. · [procès-verbal d'essai](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml) |
| Performances | Les résultats des ordinateurs portables publiés utilisent 16 GB de RAM. Aucune mesure équivalente de 8 GB n'est enregistrée. | Comparez deux parcours avec le même itinéraire, le même conducteur, l'échelle et le même bouchon. · [Comparer deux essais](Comparison.md) |

### Deux anomalies à surveiller

Chacun d'eux s'est produit une fois au cours des tests internes et n'a pas réapparu lors des contrôles de suivi. Vous pouvez déclarer l'un ou l'autre même si vous ne pouvez pas le reproduire.

| Ce que vous remarquez | Informations à fournir |
| --- | --- |
| Le contour du focus disparaît lorsque vous appuyez sur Tab dans la [configuration du jeu → Base de données](Profiles.md#trouver-des-fichiers-dans-la-base-de-données). | Le test allemand a atteint l'édition prévue, mais le navigateur n'a pas indiqué la mise au point du clavier. Signalez le dernier bouton visible, le langage d'interface, l'échelle d'affichage et si vous venez de redimensionner la fenêtre ou de commuter des applications. · [Signaler le dernier bouton visible](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) |
| La position de la musique du menu saute ou décroît alors qu'elle est muette. · [musique de menu](PLAYER.md#musique-du-menu) | Un contrôle de chronométrage est tombé en dehors de la tolérance de 160 ms avant toute entrée tactile. On ne pouvait pas dire pourquoi. Signalez les heures affichées, si la fenêtre était visible et si la piste venait d'être en boucle. · [Signaler les heures affichées](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |

## Vérifier les dernières améliorations

Vous avez déjà suivi un problème spécifique? [Comparez votre résultat avec le rapport original](Reports.md#vérifier-un-correctif-annoncé).

| Changements internes | Comment vérifier | Si elle diffère |
| --- | --- | --- |
| Les conseils d'entrée suivent une nouvelle liaison de la superposition | Attribuez une clé différente dans la superposition. Réouvrez le lanceur et vérifiez le même profil. | [Rapport d'entrée](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) |
| Les nouveaux profils commencent à plein volume | Avec la lecture mutée, inspectez le curseur sur un nouveau profil. Retourner et vérifier la valeur enregistrée sur votre profil d'origine. | [Rapport audio](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| Le lecteur de menu garde le temps en silence · [lecteur audio du menu](PLAYER.md#musique-du-menu) | Démarrez la piste, mutez-la pendant 20 secondes, puis vérifiez la position avant et après la démutation. Les boucles de piste, utilisez donc un point près du début. | [Signaler un problème de lecture](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| Touchez la recherche dans le lecteur de menu · [lecteur audio du menu](PLAYER.md#musique-du-menu) | Arrête la piste. Faites glisser la forme d'onde d'un doigt et tenez-la immobile. Touchez un autre point avec un deuxième doigt. L'aperçu devrait rester sous le premier doigt. Si le geste est annulé, la position précédente devrait être rétablie. | [Signaler l'appareil, la taille de la fenêtre et le temps affiché](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| Le lanceur libère les processus du navigateur pendant la lecture | Comparez le lanceur visible avec une session en cours d'exécution. Comptez le jeu et le lanceur séparément. | [Portée du processus et mesures](Performance.md#mesures-du-lanceur) |
| Sélection d'une archive de jeu | Sélectionnez une édition prise en charge dans un dossier, ZIP, <picture><img src="../../../docs/marks/7zip.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;7z ou <picture><img src="../../../docs/marks/winrar.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;RAR. Vérifiez le titre détecté ID et la version avant d'appliquer quoi que ce soit. Annuler et vérifier que le jeu installé n'a pas changé. | [Exigences en matière d'archives](Installation.md#3-importer-le-jeu) · [Rapport de configuration](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| Un profil peut reprendre la configuration après un redémarrage | Sur un nouveau profil de test, effectuez une étape, fermez le lanceur et rouvrez-le. L'assistant devrait revenir à la dernière étape enregistrée. Si une sélection de fichiers échoue, vérifiez que l'assistant garde cette étape ouverte. | [Récupération du profil](Profiles.md#reprendre-la-configuration-du-profil) |
| Noms après un changement de langue | Sur un profil de test, nommez un écran préréglé de couleur. Changer de langue. L'étiquette du menu doit changer pendant que le nom préréglé reste le même. Vérifiez aussi la liste de profil et la [base de données](Profiles.md#trouver-des-fichiers-dans-la-base-de-données). · [Liste de profils](Profiles.md#reprendre-la-configuration-du-profil) · `Display` | [Bogue d'interface ou de profil](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) |
| Annuler une modification prédéfinie | Enregistrer un préréglage dans un profil de test. Changez la teinte, renommez le préréglage et sélectionnez Annuler. Le nom précédent doit revenir avec la nouvelle teinte. Choisissez Annuler lorsque vous partez. Réouvrir l'affichage dans le même profil et vérifier que la teinte originale enregistrée est retournée. | [Préréglages de couleurs](PLAYER.md#préréglages-de-couleurs) · [Signaler un problème](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) |
| Changements de langue au retour à l'écran d'accueil | Laissez les graphiques et changez immédiatement les langues dans le menu de profil. Le menu et le même profil devraient utiliser cette langue après un redémarrage. | [Signaler un problème linguistique](#signaler-un-problème-de-langue) |
| Trouver une licence dans une petite fenêtre | Dans Information, recherchez `zlib`, puis `vgmstream`. Vérifiez que le titre sélectionné reste en dessous de la barre de recherche. Effacer la requête et vérifier que les sujets précédemment ouverts sont toujours ouverts. | [Guider la recherche et les raccourcis](PLAYER.md#rechercher-dans-le-guide-du-lanceur) |
| Retour au champ de retard audio | Sur un profil de test, tapez un nouveau retard audio dans Sound. Alors que le curseur est toujours dans le champ, essayez de fermer le lanceur. Appuyez sur Esc à l'invite de sauvegarde. Vous devriez être en mesure de modifier la même valeur sans cliquer à nouveau sur le champ. Fermez le lanceur et choisissez Annuler à l'invite suivante. Redémarrer et vérifier le délai et le volume d'origine. | [Enregistrer, annuler et réinitialiser](PLAYER.md#enregistrer-annuler-et-réinitialiser) |
| Retourner pendant l'installation | Lors de la création d'un profil, appuyez sur Esc lorsque la configuration du jeu s'ouvre. Si vous atterrissez sur Interface (HUD), sélectionnez Next à nouveau. Une fois que la configuration du jeu est ouverte, vérifiez que Back et Next sont visibles et Back vous renvoie au HUD. | [Reprendre la configuration](Profiles.md#reprendre-la-configuration-du-profil) |
| Une langue de jeu confirmée reste avec le profil | Dans la configuration du jeu, sélectionnez la langue surlignée et appliquez-la. Redémarrez le lanceur avec une deuxième édition disponible. L'[édition sauvegardée](Installation.md#5-vérifier-et-jouer) doit rester sélectionnée. | [Rapport de configuration](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| Un préréglage HUD survit à un redémarrage | Sur un profil de test, enregistrez une mise en page nommée, marquez un favori et déplacez le panneau flottant. Réouvrez le lanceur et vérifiez les trois dans le même profil. | [Vérifier une disposition enregistrée](PLAYER.md#éditeur-du-hud-favoris-et-préréglages) |
| Les vérifications des fichiers et la préparation des shader sont séparées | Avec le logiciel de jeu et de système prêt et les shaders toujours en attente, vérifiez le message dans la configuration de jeu. Il devrait pointer vers la compilation shader. Jouer déverrouille quand la préparation se termine. | [Vérifier l'état de préparation](Installation.md#5-vérifier-et-jouer) |
| La navigation de la base de données reste visible dans une fenêtre courte | Dans la configuration du jeu → Base de données, appuyez sur Tab pour cibler le dernier lien de section. Affiner la fenêtre, puis passer à travers les dossiers. Le lien sélectionné devrait rester en vue et le titre ne devrait jamais couvrir la ligne focalisée. | [Navigation de la base de données](Profiles.md#trouver-des-fichiers-dans-la-base-de-données) |
| Le contrôleur ouvre l'élément de menu sélectionné | Sur l'écran d'accueil, focus Paramètres avec son sous-menu fermé et survoler le profil sans cliquer. Appuyez vers le bas pour sélectionner Trophies. Confirmez avec le contrôleur, puis revenez. Les trophées devraient encore être sélectionnés. | [Menu d'accueil et contrôles](PLAYER.md) |
| La planche de support se rétablit après une panne | Avec le tableau ouvert, reconnectez-vous. Si la dernière liste valide était vide, les premiers noms disponibles devraient apparaître sans rouvrir le tableau. Une liste mise en cache peut rester visible lors d'une panne. | [Dépannage du tableau de bord](../SUPPORT.md#liste-des-soutiens) |
| Les modifications du périphérique atteignent la page Son | Connectez un casque alors qu'une autre page est ouverte. Retournez au son et vérifiez la liste de sortie. | [Signaler un problème audio](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) |
| Un contrôleur se reconnecte lors d'un test | Dans Contrôles, essayez la vibration d'essai une fois. Si la connexion change, vérifiez si le test est disponible pour l'appareil actuel. Enregistrez le résultat du test séparément de toute rétroaction dans le jeu. | [Vérifier la manette](../SUPPORT.md#vérifier-la-manette) |
| Les titres des récupérateurs autochtones suivent la langue de l'interface | Sélectionnez un langage d'interface différent, ouvrez un jeu ou un sélectionneur de profil et annulez. Vérifiez le titre, séparément des boutons standard <picture><img src="../../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows. | [Signaler une erreur de traduction](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) |

Un changement visible dans une version de développement peut ne pas exister dans la version que vous avez. Si un comportement précédemment utilisé échoue, rapportez une régression. Inclure les deux identificateurs s'ils sont connus. · [signaler une régression](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml)

## Suggérer une amélioration

1. Vérifiez l'[index des paramètres](Settings.csv), la [feuille de route](ROADMAP.md) et les propositions précédentes. Un paramètre peut déjà exister sous un autre nom. · [Propositions antérieures](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aenhancement)
2. Si une proposition correspondante existe, ajoutez une réaction ou expliquez un cas d'utilisation que le thread n'a pas couvert. Abonnez-vous aux mises à jour. Les commentaires comptent les mesures discutées, pas la priorité.
3. Sinon, ouvrez une demande de fonctionnalité. Décrivez la tâche, où elle devient difficile et une façon de vérifier une solution. Aucun historique médical ou de données personnelles n'est nécessaire. · [ouvrir une demande de fonctionnalité](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

<details><summary>♿ Proposer une amélioration de l'accessibilité</summary>

Décrivez la tâche en fonction de ce que le joueur doit voir, entendre ou faire. Vous pouvez laisser de côté les détails personnels ou médicaux.

| Au lieu de... | Donnez un exemple testable |
| --- | --- |
| Ajouter un texte plus grand. | Laissez-moi agrandir les sous-titres de dialogue sans mettre à l'échelle la mini-carte. |
| Imprimer les invites de bouton. | Afficher le bouton assigné à côté de l'indicateur de maintien, même lorsque je change de contrôleur. |

Un exemple public d'un autre projet est facultatif. Lien direct vers la section pertinente, expliquer quel comportement aide, et dire ce qui devrait rester inchangé. Aucune capture d'écran ni aucun actif copié n'est nécessaire.

Sélectionnez Accessibilité dans le champ Zone. Le formulaire enregistre ce choix dans l'organisme responsable. Un responsable peut également ajouter l'étiquette d'accessibilité.

[Rechercher les demandes par domaine](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aenhancement+in%3Abody+%22Accessibility%22+sort%3Aupdated-desc) · [Parcourir les tickets avec étiquettes](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Aaccessibility+sort%3Aupdated-desc) · [Proposer un changement](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

</details>

Exemple de proposition · Prévisualiser plus longtemps les étiquettes HUD avant d'enregistrer

- **Tâche** — Disposer une mise en page HUD qui fonctionne dans deux langages d'interface.
- **Barrière** — Une étiquette courte s'adapte. La vérification de la version plus longue nécessite un changement de langage et une révision de la même disposition.
- Vérification de succès — Le lecteur peut prévisualiser l'étiquette plus longue et annuler sans changer la mise en page enregistrée ou la langue active.

Cet exemple illustre une demande, mais il ne s'agit pas d'un engagement sur la feuille de route.

## Signaler un problème de langue

🌐 Vérifiez les deux sélections en premier. Comparez les langues de lancement et de jeu · [Comparer les langues du lanceur et du jeu](Editions.md#quel-paramètre-de-langue-modifier-) · [Trouver les signalements antérieurs concernant la langue](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Alanguage+sort%3Aupdated-desc)

Utilisez Langage ou problème de texte pour une formulation incorrecte, un repli inattendu ou des caractères manquants. Rédigez le rapport en anglais. Une brève description de l'action touchée est suffisante. Ne collez jamais le dialogue, n'envoyez pas de fichiers linguistiques ou n'attachez pas de profil. · [Numéro de langue ou de texte](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml)

- **Texte correct mais recadré** — Utilisez le formulaire graphique avec résolution, échelle UI et l'écran affecté. · [forme graphique](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml)
- **Langue absente de votre édition de jeu** — Passez en revue la table de langue avant de déposer un défaut. · [tableau des langues](Editions.md#trouver-une-langue-de-jeu)
- **Nouvelle demande de langue** — Utiliser la [demande de fonctionnalité](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) et spécifier le lanceur, le superposition ou le contenu du jeu.

[Suivre mes rapports](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+author%3A%40me) · [Guide de signalement des bugs](Reports.md) · [Politique de sécurité](../SECURITY.md)

---

<sub>[↑ Retour au dépannage](README.md#dépannage) · [Tous les guides](README.md) · [Obtenir de l’aide](../SUPPORT.md#diagnostic-par-symptôme)</sub>
