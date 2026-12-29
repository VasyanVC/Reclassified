# Assistance

[<kbd><img src="../../docs/marks/gb.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;English</kbd>](../../SUPPORT.md) [<kbd><img src="../../docs/marks/ru.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Русский</kbd>](../ru/SUPPORT.md) [<kbd><img src="../../docs/marks/de.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Deutsch</kbd>](../de/SUPPORT.md) **[<kbd><img src="../../docs/marks/fr.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Français</kbd>](SUPPORT.md)** [<kbd><img src="../../docs/marks/es.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Español</kbd>](../es/SUPPORT.md) [<kbd><img src="../../docs/marks/it.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Italiano</kbd>](../it/SUPPORT.md) [<kbd><img src="../../docs/marks/pl.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;Polski</kbd>](../pl/SUPPORT.md) [<kbd><img src="../../docs/marks/jp.svg" width="18" height="12" align="absmiddle" alt=""/>&nbsp;日本語</kbd>](../ja/SUPPORT.md)

<sub>[<picture><img src="../../docs/marks/reclassified.svg" width="15" height="15" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](README.md#premiers-pas) › [Tous les guides](docs/README.md) › [🛟 Dépannage](docs/README.md#dépannage)</sub>

[Signaler un bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) · [Rechercher des signalements existants](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue) · [Suivre mes signalements](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+author%3A%40me) · [Informations à fournir](docs/Reports.md#informations-à-fournir)

[Limites connues et lacunes des tests](docs/Feedback.md#limites-connues-et-lacunes-des-tests) · [Améliorations récentes](docs/Feedback.md#vérifier-les-dernières-améliorations) · [Suggérer une amélioration](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml)

[Vérification d'une correction signalée](docs/Reports.md#vérifier-un-correctif-annoncé) · [Foire aux questions](#faq) · [Discussions communautaires](docs/Community.md) · [Choisir un formulaire de signalement](#choisir-un-formulaire-de-signalement) · [Sécurité](SECURITY.md)

## Diagnostic par symptôme

| Qu'est-ce qui s'est passé ? | Premiers pas |
| --- | --- |
| Je ne peux pas sélectionner Play | [Vérifiez le verrou](#pourquoi-le-bouton--jouer--est-il-verrouillé-) · [L'importation ou le firmware a échoué](#signaler-un-problème-de-configuration) |
| Le lanceur est vide ou le jeu ne s'ouvre pas | [Vérifier la première fenêtre](#problèmes-au-démarrage-et-écrans-noirs) |
| L'image semble fausse | [Flou, contours brillants ou coupures](#vérifier-laffichage) · [Défaut de procédure](docs/PLAYER.md#graphismes-et-performances) |
| Un bouton se comporte de façon inattendue | [Double entrée ou changement d'invites](#entrées-en-double-et-changements-dindications-de-touches) · [Détection des contrôleurs](#vérifier-les-entrées) |
| Le son est manquant ou hors de la synchronisation | [Dialogue, films et abandons](#son-et-vidéos) · [Correction du décalage audio](docs/PLAYER.md#correction-du-décalage-audio) |
| Les progrès semblent manquer | [Vérifiez votre profil avant d'enregistrer à nouveau](docs/Profiles.md#progression-manquante) |

## Trouver une réponse

| Question | Guide |
| --- | --- |
| Y a-t-il un téléchargement ? | [Disponibilité et FAQ](#faq) |
| De quelle édition ai-je besoin ? | [Trouver votre langue, l’identifiant du titre et la version](docs/Editions.md#trouver-une-langue-de-jeu) |
| Pourquoi le lanceur et le jeu utilisent-ils différentes langues? | [Vérifiez les deux paramètres de langue](docs/Editions.md#quel-paramètre-de-langue-modifier-) |
| Pourquoi le lanceur compile-t-il des shaders ? | [Préparation du code de jeu et des graphiques](docs/TECHNOLOGY.md#quest-ce-qui-est-compilé-sur-mon-pc-) |
| Comment puis-je importer une copie? | [Logiciels d'installation et de système](docs/Installation.md) |
| La configuration s'est arrêtée pendant que je créais un joueur | [Reprendre ou annuler la configuration du profil](docs/Profiles.md#reprendre-la-configuration-du-profil) |
| Mon surnom est manquant ou un renom a échoué | [Vérifier le nom enregistré et les outils du profil](docs/Profiles.md#reprendre-la-configuration-du-profil) · [Signaler un problème de profil](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml) |
| Ai-je besoin d'une nouvelle version, d'un patch de jeu ou d'un firmware? | [Identifier la mise à jour et protéger vos sauvegardes](docs/Installation.md#mises-à-jour) |
| Pourquoi la liste des supporters est-elle vide ou périmée ? | [Vérifier la liste des soutiens et la connexion](#liste-des-soutiens) |
| Puis-je garder les étapes de configuration hors ligne ? | [Accéder à la liste de contrôle et au formulaire de signalement vierge](docs/Setup.md#créer-une-liste-de-contrôle-unique) |
| Comment puis-je passer à un autre PC ? | [Transfert d'un joueur](docs/Profiles.md#transférer-un-profil-vers-un-autre-pc) · [Vérifier l’archive ZIP](docs/Profiles.md#vérifier-larchive-zip-avant-limportation) · [Vérifier les progrès accomplis](docs/Profiles.md#vérifier-le-transfert) |
| Une réinitialisation supprimera-t-elle ma mise en page HUD ? | [Comparer les options de réinitialisation](docs/Profiles.md#avant-la-réinitialisation) |
| Où sont mes sauvetages et mes trophées ? | [Profils et sauvegardes](docs/Profiles.md) |
| Comment puis-je changer la liaison de la superposition? | [Superposition en jeu](docs/PLAYER.md#superposition-en-jeu) |
| Que signifient les chiffres de performance? | [Méthode de référence](docs/Performance.md) |
| Où est le décor ? | [Filtrer l'index des paramètres](docs/Settings.csv) |
| Quelles sont les caractéristiques prévues? | [Feuille de route du développement](docs/ROADMAP.md) |

## Choisir un formulaire de signalement

Questions de recherche par symptôme d'abord. Ajoutez le titre ID et la version du jeu si vous les connaissez. Sélectionnez Nouveau numéro et choisissez le formulaire correspondant. Si vous ne pouvez pas accéder aux Questions, gardez une ébauche locale. Laissez tomber les renseignements personnels.

| Que s'est-il passé ? | Formulaire | Ce qui aide le plus |
| --- | --- | --- |
| Il manque une sauvegarde, un trophée ou un profil | [Enregistrements et profils](https://github.com/VasyanVC/Reclassified/issues/new?template=progress.yml) | [Vérifier avant d'écrire de nouvelles données](docs/Profiles.md#progression-manquante) |
| Un accident, un gel ou une autre faute | [Signaler un bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) | [Premiers symptômes et signalements sûrs](docs/Reports.md) |
| Un guide est faux ou un lien est brisé | [Commentaires sur la documentation](https://github.com/VasyanVC/Reclassified/issues/new?template=documentation.yml) | Page, titre et proposition de correction |
| Importer, vérifier ou lancer ne peut pas finir | [Configuration du jeu et premier lancement](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) | [Première étape infructueuse](#signaler-un-problème-de-configuration) et format source |
| Mauvaise langue, traduction ou caractères manquants | [Numéro de langue ou de texte](https://github.com/VasyanVC/Reclassified/issues/new?template=language.yml) | [Vérifier la langue et l'édition](docs/Feedback.md#signaler-un-problème-de-langue) |
| Le son tombe ou un film tombe hors de la synchronisation | [Lecture audio et cinématographique](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) | [Identifier la scène et la sortie](#son-et-vidéos) |
| Un appareil, une fixation ou une prompte se comporte mal | [Commandes et rapport de l'appareil](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) | Vérifier les étapes d'entrée et décrire la première différence · [Vérifier les étapes du traitement des entrées](#vérifier-les-entrées) |
| Une scène, une icône ou un menu ne semble pas bien | [Défaut de graphisme ou de HUD](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml) | Vérifications visuelles et scène exacte · [Vérifier l’affichage](#vérifier-laffichage) |
| Vous avez mesuré deux configurations | [Comparaison des performances](https://github.com/VasyanVC/Reclassified/issues/new?template=comparison.yml) | [Même scène et conditions d'échantillonnage](docs/Comparison.md) |
| Une fonctionnalité a cessé de fonctionner après une mise à jour | [Régression après une mise à jour](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml) | [Dernières versions en cours de fonctionnement et première version défaillante](docs/Comparison.md#en-cas-de-régression-dans-une-nouvelle-version) |
| Vous partagez un résultat de test structuré | [Procès-verbal d ' essai en version privée](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml) | Étapes et comportement attendu |
| Une tâche est manquante ou difficile | [Demande de fonctionnalité](https://github.com/VasyanVC/Reclassified/issues/new?template=feature.yml) | [Besoin du joueur et résultat testable](#demandes-de-fonctionnalités) |

Si un défaut graphique est aussi une régression, déposer un rapport de régression et inclure les vérifications visuelles. Toute personne ayant accès au dépôt peut lire des questions, des commentaires et des pièces jointes. Décrivez le problème sans partager les fichiers de cette version. Pour les rapports sensibles, suivez la [politique de sécurité](SECURITY.md).

## Signaler un problème de configuration

Utilisez votre propre jeu légalement acheté et le logiciel système officiel, non modifié <picture><img src="../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita. La cible est 3.74 ou plus tard. Cette version n'accepte que 3.74. Si un PUP échoue à la vérification, signalez la version et si la taille du fichier et <picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256 correspond. Gardez le fichier privé. · [logiciel système officiel et non modifié PS Vita](docs/Installation.md#4-configurer-le-logiciel-système)

Commencez par la [liste de contrôle pour votre édition](docs/Setup.md). Signalez la première étape qui a échoué, même si le symptôme final est un bouton de lecture non disponible.

### Pourquoi le bouton « Jouer » est-il verrouillé ?

Le verrou s'éclaircit lorsque le lanceur reconnaît à la fois le logiciel de jeu et le système et termine la préparation de shader. Vérifiez les deux lignes sous Jouer dans l'ordre.

| Ce que vous voyez | Prochaine étape | Si elle échoue encore |
| --- | --- | --- |
| La configuration du jeu est incomplète | Vérifiez séparément le jeu de base et le patch optionnel et le [logiciel système](docs/Installation.md#4-configurer-le-logiciel-système). Après avoir ajouté des fichiers ou choisi une langue, sélectionnez Vérifier et appliquer. Sans aucun changement en cours, utilisez Vérification. · [jeu de base et patch optionnel](docs/Installation.md#3-importer-le-jeu) | Pour les importations, inclure le format, les ID de titre et l'espace libre sur les lecteurs temporaires et de bibliothèque. |
| Le lanceur ne peut pas confirmer le résultat | Attendez que le statut se rafraîchisse. Vérifiez le profil actif et sauvegardez la sélection avant de répéter l'action. · [profil actif et sélection enregistrée](docs/Profiles.md#reprendre-la-configuration-du-profil) | Si la même étape vous bloque à nouveau, signalez la dernière action et le message que vous avez vu. |
| Le dossier logiciel du système existe mais la configuration demande toujours un PUP | [Réinstaller à partir de <picture><img src="../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony ou sélectionner le 3.74 PUP original](docs/Installation.md#4-configurer-le-logiciel-système). Le lanceur vérifie trois fichiers requis à l'intérieur de l'installation. | Conservez le dossier existant. Signalez la version du lanceur, la méthode que vous avez utilisée et le message à l'écran. Omettez les chemins locaux. |
| L'installation est complète et la préparation shader est disponible | Commencez la préparation du shader. Un [changement de pilote ou d'édition](docs/Installation.md#mises-à-jour) peut nécessiter une autre passe. | Notez le GPU, le pilote et la dernière progression visible. |
| La préparation de l'ombre est en cours et son bouton est désactivé | Laissez la passe actuelle terminer. Le bouton reste désactivé pendant que le travail est en cours. | Si la progression s'arrête, indiquez combien de temps l'affichage est resté inchangé et si le lanceur a répondu. |
| <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows signale l'erreur 183 pendant la préparation | Vérifiez si une bibliothèque récemment déplacée ou un lecteur externe est disponible. Préservez les fichiers et les liens de dossier existants. Une cible manquante pour un dossier de capture optionnel ne devrait plus bloquer Play. | Signalez le problème de configuration sous la préparation de Shader. Inclure le code d'erreur et la dernière étape qui a fonctionné. C'est un chemin personnel. · [Signaler le problème de configuration](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| Les deux rangées sont complètes mais la serrure reste | Vérifiez l'édition active et la version avant de modifier les paramètres. | Signaler les états de la ligne et tout message près de Play. |
| Jouer est déverrouillé mais le jeu n'apparaît jamais | Notez si une fenêtre s'ouvre et si vous entendez le son. | Trouvez le symptôme de démarrage correspondant. · [Trouver le symptôme correspondant au démarrage](#problèmes-au-démarrage-et-écrans-noirs) |

Utiliser les numéros → Nouveau numéro → Configuration du jeu et premier lancement si les numéros sont disponibles. Si l'importation s'est arrêtée avant la détection, choisissez Inconnu. N'envoyez pas de fichiers, de chemins complets, de comptes ou de journaux. Pour une erreur dans la liste de contrôle elle-même, choisissez la rétroaction Documentation.

### Problèmes au démarrage et écrans noirs

**Quelle fenêtre avez-vous vue en dernier ?** Un écran noir seul ne nous dit pas si le jeu s'est écrasé. Utilisez le match le plus proche ci-dessous. Si une version antérieure a fonctionné dans les mêmes conditions, [signaler une régression](docs/Reports.md#cela-fonctionnait-il-auparavant-) au lieu d'ouvrir deux questions.

| Ce que vous avez observé | Que vérifier ou inclure | Où le signaler? |
| --- | --- | --- |
| 🪟 Le lanceur s'ouvre mais ses menus n'apparaissent jamais | Vérifiez l'exigence [<picture><img src="../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2](docs/Installation.md#configuration). Mentionnez si des commandes de lanceur sont apparues. | Configuration → Fenêtre ou menus du lanceur · [Installation](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| 📂 <picture><img src="../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ signale des fichiers manquants, ou les profils arrêtent le chargement après un déplacement | Commencez par l'installation originale et complète. Le dossier de prévisualisation seul ne peut pas charger un lecteur. Gardez vos profils et sauvegardes intacts. Mentionnez le dossier que vous avez déplacé, sans partager un chemin personnel. | Configuration → Fenêtre ou menus du lanceur · [Installation](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| ▶️ Play était disponible, mais aucune fenêtre de jeu n'est apparue | Notez le dernier message sous Play et si le lanceur est resté ouvert ou retourné. | Configuration → Jouer ou première fenêtre · [Installation](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| 🔊 La fenêtre de jeu reste noire, mais le son ou la rétroaction du menu continue | Notez ce que vous pouvez entendre, si vous avez déjà vu une image, et le mode GPU et afficher en cours d'utilisation. | Graphisme → Écran noir avec son ou retour d'entrée · [Graphismes](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml) |
| ⏳ La première fenêtre reste vide sans signe clair de progrès | Donnez le temps approximatif que vous avez attendu. Si l'audio a été muté, dites-le. | Configuration → Jouer ou première fenêtre · [Installation](https://github.com/VasyanVC/Reclassified/issues/new?template=setup.yml) |
| 🚪 La fenêtre du jeu s'est fermée de façon inattendue | Identifiez le dernier écran que vous avez vu et si le lanceur est retourné. Inclure tout message d'erreur abrégé et expurgé. | Bogue → Crash ou sortie inattendue · [Bug](https://github.com/VasyanVC/Reclassified/issues/new?template=bug.yml) |

<sub>[Rechercher les signalements antérieurs d’écran noir](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+%22black+screen%22+sort%3Aupdated-desc) · [Vérifier un problème pendant une vidéo](#son-et-vidéos) · [Enregistrer un rapport hors ligne](docs/Community.md#modèle-de-rapport)</sub>

*Exemple* · J'ai sélectionné Play. La fenêtre de jeu est restée noire pendant environ 30 secondes. Je pouvais entendre de la musique de menu et un son quand j'ai déplacé la sélection. La fenêtre est restée ouverte.

Une observation suffit. Ne naviguez pas aveuglément dans les menus, réinitialisez votre profil ou supprimez les sauvegardes pour reproduire le problème.

## Vérifier les entrées

Utilisez un profil de test séparé si vous devez modifier une configuration de travail. Enregistrez la version et, si elle est connue, le titre ID et la version du jeu. Choisir Sans objet si vous n'avez pas sélectionné de jeu ou inconnu si la détection a échoué. Si le formulaire a une seule option pour les deux, sélectionnez-le et expliquez où vous avez arrêté.

| Étape | Quoi vérifier | Informations à fournir |
| --- | --- | --- |
| Détection | Le lanceur voit-il l'appareil avant de jouer? | Modèle, connexion et toute couche de mappage d'entrée. Omettre les identifiants de périphérique. |
| Attribution | L'action enregistrée correspond-elle à votre entrée ? | Mode actif, action assignée et si elle survit à un redémarrage. |
| Dépêchons | L'action fonctionne-t-elle alors que le mauvais symbole apparaît? | Mise en page des symboles sélectionnés, langue et dernier périphérique actif. |
| Superposition | Est-ce que l'indice correspond au raccourci assigné ? | Vérifiez le profil actif et utilisez une touche de touche ou de contrôleur. Les boutons de souris et les axes de bâton ne peuvent pas basculer la superposition. |
| Commentaires | Une action fonctionne-t-elle sans la réponse physique attendue? | Décrivez les vibrations ou les mouvements séparément. La détection seule ne confirme pas l'un ou l'autre. |

Pour un mauvais symbole avec une action de travail, utilisez Contrôles et rapport d'appareil. Pour une icône correctement sélectionnée qui est coupée ou dessinée au mauvais endroit, utilisez Graphics ou HUD défaut. Si une version antérieure a fonctionné, utilisez une régression après un rapport de mise à jour et incluez les détails d'entrée.

[Paramètres de contrôle](docs/PLAYER.md#commandes) · [Dispositifs vérifiés](docs/PLAYER.md#commandes-de-la-version-de-test) · [Indice des paramètres](docs/Settings.csv)

### Entrées en double et changements d’indications de touches

Dans un menu avec plusieurs lignes, appuyez une fois sur une direction et relâchez-la. Gardez la fenêtre au centre et laissez la souris immobile. Regardez la sélection et les symboles de bouton séparément.

| Ce que vous voyez | Contrôle suivant |
| --- | --- |
| La sélection se déplace deux fois | Répéter en appuyant sur un seul clavier dans le même menu. Notez quel appareil se répète et si cela se produit dans le programme de lanceur, le jeu ou les deux. |
| Une presse déclenche deux actions différentes | Dans Contrôles, comparez les deux affectations du profil actif. Si vous utilisez un remapper, vérifiez s'il envoie également une touche clavier. · [Commandes](docs/PLAYER.md#commandes) |
| La sélection se déplace une fois, mais les symboles changent | Dans Auto, essayez le clavier et le contrôleur à son tour. Un changement est prévu après le changement d'appareil. Notez si les symboles retournent alors que l'autre dispositif est au ralenti. |
| L'action fonctionne mais le symbole reste faux | Comparez la mise en page du symbole sélectionné avec l'invite. Laissez la liaison de travail en place. |

[Rechercher les signalements liés aux commandes](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+label%3Ainput+sort%3Aupdated-desc) · [Signaler un problème de commandes](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml)

<details><summary>Copier une courte comparaison dans un problème ou un suivi</summary>

```text
Build et menu ou scène :
Périphérique, type de connexion et logiciel de configuration des touches :
Un seul appui sur un bouton de la manette :
Un seul appui sur une touche du clavier :
Symboles avant et après :
```

Utilisez undestested pour une comparaison que vous n'avez pas pu faire. Omettre les noms de profil et les identifiants de périphérique.

</details>

### Vérifier la manette

**Un bouton, trois observations.** Dans un menu vous pouvez utiliser en toute sécurité, notez le bouton physique, l'action assignée dans Contrôles, et ce qui s'est réellement passé. Si l'action est correcte mais que l'icône diffère, enregistrez la mise en page du symbole. Si une seule presse se déplace deux fois, vérifiez d'abord les entrées doubles. · [Commandes](docs/PLAYER.md#commandes) · [des entrées doubles](#entrées-en-double-et-changements-dindications-de-touches)

**Rechercher les rapports précédents** · [<picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22DualSense%22+sort%3Aupdated-desc) · [<picture><img src="../../docs/marks/steam.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Steam Input](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22Steam+Input%22+sort%3Aupdated-desc) · [<picture><img src="../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22Bluetooth%22+sort%3Aupdated-desc) · [Vibrations](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+in%3Atitle%2Cbody+%22Vibration%22+sort%3Aupdated-desc)

Ces recherches incluent des questions fermées. Une mention d'un appareil dans un rapport ne dit rien sur le soutien officiel.

<details><summary>Mon contrôleur est détecté mais une fonctionnalité échoue</summary>

Commencez par un bouton que vous utilisez déjà. Vérifiez s'il répond dans le lanceur et pendant le jeu. Si seulement une prompte semble fausse, enregistrez la mise en page active du symbole avant de le modifier.

| Symptôme | Une comparaison utile |
| --- | --- |
| Une seule presse bouge deux fois | Si vous utilisez un remapper et que vous pouvez le suspendre en toute sécurité, comparez la même action de menu avec un seul chemin d'entrée actif. Restaurer l'installation originale après. |
| Pas de vibration | Avec le lanceur en focus, essayez la vibration de test une fois à une faible résistance au-dessus de zéro. Le bouton était-il manquant, désactivé ou disponible ? Signaler le type de connexion, puis décrire un événement dans le jeu séparément. Arrêtez si l'effet est inconfortable. · [Vibrations d ' essai](docs/PLAYER.md#manette-sticks-capteurs-de-mouvement-et-vibrations) |
| Motion manquante | Signaler le mouvement séparément des boutons ordinaires. Un contrôleur peut exposer des boutons à travers une couche de cartographie sans exposer ses capteurs. |
| Une seule connexion fonctionne | Si vous utilisez déjà USB et <picture><img src="../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth, comparez la même action sur la même version et le même profil. Laissez les connexions non testées en blanc dans vos notes. |

**Exemple** · <picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;DualSense sur USB. Le même bouton fonctionne dans le lanceur et dans le jeu. Avec la fenêtre focalisée, l'action fonctionne, mais je ne ressens aucune vibration. Je n'ai pas testé <picture><img src="../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth.

</details>

[Signaler un problème de commandes](https://github.com/VasyanVC/Reclassified/issues/new?template=controls.yml) · [Partager un test réussi](https://github.com/VasyanVC/Reclassified/issues/new?template=test-report.yml)

## Son et vidéos

Gardez la lecture à un niveau confortable. Décrivez le premier changement que vous avez remarqué. Aucun enregistrement n'est nécessaire.

<details><summary>🎧 Le son a disparu après la commutation des appareils</summary>

Vérifiez quelle sortie <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows a été sélectionnée. Notez si d'autres applications jouent encore à travers elle et si le changement s'est produit avant ou après Play. Si l'aperçu du lanceur et le jeu utilisent des sorties différentes, décrivez chacune séparément.

Après avoir connecté ou débranché un casque, ouvrez Audio dans la superposition. Rafraîchir la liste avec les flèches circulaires. Auto suit la sortie par défaut pendant la lecture. Sélectionnez un appareil par nom pour continuer à l'utiliser. Dans Volume Mixer, vérifiez la sortie, le volume et l'état du jeu pour ce périphérique. En savoir plus sur la sortie et le timing · [En savoir plus sur la sortie audio et la synchronisation](docs/PLAYER.md#audio-échantillons-et-synchronisation)

*Exemple* · J'ai passé d'un haut-parleur à un casque <picture><img src="../../docs/marks/bluetooth.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Bluetooth pendant un film. D'autres applications ont utilisé le casque. Le film est devenu silencieux, mais le menu suivant avait du son.

[Signaler un problème audio](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml) · [Vérifier les paramètres audio](docs/PLAYER.md#son-et-synchronisation)

</details>

| Observation | Vérifier avant de signaler un problème |
| --- | --- |
| Le dialogue est silencieux mais la musique joue | Vérifiez les niveaux de maître et de dialogue séparément. Identifiez la langue de jeu sélectionnée et le titre ID. |
| Un échantillon de menu diffère d'une mission | L'échantillon de voix est russe dans l'interface russe et anglais autrement. Le dialogue dans le jeu dépend de l'édition et de la langue de jeu sélectionnée. Pour un texte incorrect, utilisez la rétroaction en langue. · [retour d'information linguistique](docs/Feedback.md#signaler-un-problème-de-langue) |
| La musique d'écran d'accueil est silencieuse | Vérifiez l'enregistrement, le haut-parleur et le volume dans le lecteur de menu. Si le lecteur est caché, fermez le menu de profil et agrandissez la fenêtre. Si un tiret remplace le pourcentage de volume, sélectionnez l'enregistrement à réessayer. · [lecteur audio du menu](docs/PLAYER.md#musique-du-menu) |
| Seulement un film sonne différent | Une bande son peut être prémixée. Notez si l'audio de gameplay est normal avant et après le film. |
| Le son est régulièrement précoce ou tardif | Essayez la correction de retard audio. Si cela a commencé après la commutation des sorties, enregistrez le type de sortie et la valeur originale en ms. · [Correction du décalage audio](docs/PLAYER.md#correction-du-décalage-audio) |
| Un film commence en synchronisation et dérive | Comparez le début et la fin du même film. Notez quand l'écart devient évident en premier et s'il persiste quand le gameplay reprend. |
| Craquages ou coupures sonores | Gardez le délai inchangé. Notez si la parole, la musique et les effets se séparent. Vérifiez si l'image bégaie également à ce moment-là en utilisant la vue de frame pacing. · [vue de paçage du cadre](docs/PLAYER.md#graphismes-et-performances) |

[Trouver les signalements ouverts sur la lecture](https://github.com/VasyanVC/Reclassified/issues?q=is%3Aissue+is%3Aopen+label%3Aaudio-video+sort%3Aupdated-desc) · [Paramètres audio](docs/PLAYER.md#son-et-synchronisation) · [Fichier un rapport de lecture](https://github.com/VasyanVC/Reclassified/issues/new?template=audio.yml)

Si une version antérieure a fonctionné, utilisez le formulaire de régression une fois et incluez les détails audio là. · [forme de régression](https://github.com/VasyanVC/Reclassified/issues/new?template=regression.yml)

## Vérifier l’affichage

Revisiter la même vue dans un profil de test. Gardez la caméra immobile et changez un réglage à la fois. Enregistrez la valeur originale afin que vous puissiez la restaurer.

| Ce que vous voyez | Une comparaison à faire |
| --- | --- |
| La scène semble douce mais la superposition est nette | Gardez la taille de la fenêtre fixée. Comparez deux paramètres de résolution Render adjacents sur un bord éloigné. Notez si les détails changent et vérifiez les heures de la trame. · [temps par image](docs/PLAYER.md#graphismes-et-performances) |
| Bright contours des objets surround | Avec <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR désactivé, régler <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;CAS aiguisant à zéro et comparer le même bord. Maintenir l'anti-aliasing inchangé. |
| <picture><img src="../../docs/marks/gpu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SMAA ou l'affûtage est verrouillé | Éteignez [<picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;AMD FSR](docs/PLAYER.md#amd-fsr) pour régler ces commandes. |
| Les objets en mouvement quittent les sentiers | Comparez le même mouvement de caméra dans Qualité, Native AA et avec <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR désactivé. Gardez la taille de sortie et le capuchon de cadre fixé. |
| Le lanceur demande une version <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR | Choisissez 3.1.6 ou 2.3.4 dans Graphics même si <picture><img src="../../docs/marks/amd.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;FSR est éteint. |
| Une étiquette HUD sort de l'écran | Dans l'[éditeur HUD](docs/PLAYER.md#éditeur-hud), sélectionnez le mode et la scène correspondants. Comparez l'aperçu avec le même événement en jeu. Notez le bord, la langue et la disposition des symboles. |
| Seule la superposition est tronquée | Double-cliquez sur le [bord droit de la superposition](docs/PLAYER.md#superposition-en-jeu) pour rétablir sa largeur à 100%. Le moniteur de performance a sa propre taille. |
| L'ensemble de l'image est recoupé | Gardez la résolution de rendu fixe et comparez les vues fenêtrées et en plein écran. Enregistrez la résolution de sortie et les bords manquants dans chaque vue. |

Signalez un problème graphique ou HUD avec la version, la version de jeu, GPU, pilote et les deux valeurs que vous avez comparées. Si un bouton fonctionne mais affiche le mauvais symbole, suivez les vérifications d'entrée. · [Signaler un problème de graphisme ou de HUD](https://github.com/VasyanVC/Reclassified/issues/new?template=graphics.yml) · [Contrôles d'entrée](#vérifier-les-entrées)

## Liste des soutiens

Ouvrez la carte Supporter sur l'écran d'accueil. Dans une fenêtre plus grande, le tableau est déjà visible. Vous pouvez jouer sans compte <picture><img src="../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty ou sans contribution.

| Ce que vous voyez | Marche à suivre |
| --- | --- |
| Chargement des supporters... | Le lanceur attend toujours la première liste. Vous pouvez continuer à l'utiliser. |
| La liste des soutiens est vide | Une liste vide est valide. Une fois les noms affichés, élargissez le panneau pour rechercher ou sélectionner un niveau. |
| La liste n'est pas disponible | Vérifiez votre connexion et retournez à l'écran d'accueil. Le lanceur retrie automatiquement. La lecture locale fonctionne toujours. · [les relevés automatiques](docs/TECHNOLOGY.md#données-locales-et-accès-au-réseau) |
| Une liste plus ancienne est visible | Fermez le code QR élargi, puis fermez le panneau élargi pour voir toute mise à jour en attente. Vérifiez la [liste publique](https://gist.github.com/VasyanVC/275efb0fd693638622f4875708f8f3ae) si vous avez besoin de la comparer. |
| Un surnom semble manquer | Effacer la recherche et vérifier le bon groupe. <picture><img src="../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC ajoute des entrées manuellement. Un paiement seul ne met pas à jour le tableau. |

<sub>[Comment la liste est organisée](docs/Projects.md#liste-des-soutiens) · [Ce que le lanceur téléchargements](docs/TECHNOLOGY.md#données-locales-et-accès-au-réseau)</sub>

Conservez les reçus, les données de paiement et les coordonnées personnelles des rapports <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub.

## Demandes de fonctionnalités

Lisez d'abord la [feuille de route](docs/ROADMAP.md) et les [contrôles actuels](docs/PLAYER.md#commandes). Expliquez la tâche et une façon de vérifier le succès. Une demande d'accessibilité utile peut décrire un obstacle sans divulguer de renseignements médicaux.

**Exemple de requête** — Un lecteur utilisant un écran distant a besoin d'un texte plus grand dans un menu. Un test utile est de savoir si l'étiquette la plus longue reste visible après avoir appliqué la nouvelle échelle et rouvert ce menu. Cet exemple n'implique pas une fonction planifiée.

## Choisir un canal

Utiliser les [discussions](docs/Community.md#choisir-un-canal) pour les questions et les idées. Pour une erreur dans les guides, identifiez la page, le titre et la correction suggérée. Seuls les testeurs ayant accès à la version nommée doivent soumettre un rapport de version.

Écrire en anglais. Exclure les informations privées, les fichiers de jeu, les clés et le firmware. Suivre la [politique de sécurité](SECURITY.md) pour les rapports sensibles.

[Lignes directrices concernant les contributions](CONTRIBUTING.md) · [Retour au fichier README](README.md#premiers-pas)

## FAQ

[Comptes et vie privée](#comptes-vie-privée-et-données-locales) · [Mises à jour et vérification des fichiers](#mises-à-jour-signatures-et-fichiers-des-versions-publiées)

**Puis-je le télécharger ou la version à partir de source?**
Ce dépôt contient de la documentation et des ressources de projet. Il n'inclut pas une version jouable, un installateur ou le code source complet. <picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified est un projet indépendant et non commercial. Aucune date de sortie n'a été annoncée.

<details><summary>📦 J'ai un fichier ZIP. Que contient-il ?</summary>

| D'où ça vient | Que contient-il? | Que faire avec elle |
| --- | --- | --- |
| **Code → Télécharger ZIP** | Un instantané de ce dépôt | Ouvrez l'index de guide. Il n'y a pas d'installateur de jeu. · [indice indicatif](docs/README.md) |
| Artefact **Actions** nommé `Reclassified-setup-…` | Liste de contrôle hors ligne, index des paramètres, ébauche de rapport et manifeste de somme de contrôle | [Vérifier les fichiers de la liste de contrôle](docs/Setup.md#créer-une-liste-de-contrôle-unique) avant de les modifier. |
| Exportation de profil dans le lanceur | Données personnelles du joueur | Gardez-le privé. Voir [comment transférer un profil](docs/Profiles.md#transférer-un-profil-vers-un-autre-pc). |

Aucune de ces archives n'est jouable. Si vous ne pouvez pas identifier un ZIP, ne l'importez pas comme un jeu ou un profil.

</details>

**Je peux l'exécuter sur mon appareil ?**<br>
La version interne fonctionne avec <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows x64. Les [ports prévus](docs/Installation.md#plateformes) commencent par <picture><img src="../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux et <picture><img src="../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android aux côtés des mods, suivis par <picture><img src="../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS avec Vita Sync et ensuite par le <picture><img src="../../docs/nintendoswitch-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Nintendo Switch d'origine. Un port <picture><img src="../../docs/wiiu-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Wii U reste provisoire. Voir la séquence de développement. Pour comparer votre PC avec les tests enregistrés, commencez par le matériel et le mode d'alimentation. · [Voir l’ordre des phases de développement](docs/ROADMAP.md#ordre-des-portages) · [matériel et mode d'alimentation](docs/Installation.md#comparer-votre-pc)

**Puis-je utiliser <picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified avec un autre jeu <picture><img src="../../docs/marks/playstationvita.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PS Vita ?**<br>
<picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified n'exécute que <picture><img src="../../docs/marks/game.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Call of Duty: Black Ops Declassified. Vérifiez les [éditions prises en charge](docs/Editions.md) pour ce jeu. Pour les autres titres, voir [<picture><img src="../../docs/nativ-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Project Nativ](https://github.com/TheLostPantheon/nativ).

**A-t-il besoin d'un compte ou d'une connexion constante ?**
Le lanceur utilise des profils locaux. Une fois la configuration terminée, vous pouvez jouer hors ligne sans compte de projet. Le tableau de support, les vérifications de publication configurées, les téléchargements de logiciels système et les pages externes utilisent le réseau. · [Liste des soutiens](#liste-des-soutiens)

**Puis-je changer la langue du menu sans changer de voix ?**
Oui. L'aperçu vocal utilise le russe pour l'interface russe et l'anglais pour les sept autres langues. L'édition de jeu sélectionnée et le langage de jeu déterminent le dialogue que vous entendez en jeu. Appliquer un langage de jeu dans la configuration du jeu définit également le lanceur et les langues de superposition. Vous pouvez ensuite changer le launcher partagé et le langage de superposition dans le menu de profil sans changer le langage de jeu.

**Pourquoi y a-t-il six versions pour huit combinaisons ?**
Les quatre éditions 1.00 utilisent chacune un exécutable séparé. Chez 1.02 l'édition <picture><img src="../../docs/marks/us.svg" width="21" height="14" align="absmiddle" alt=""/></picture>&nbsp;US a son propre exécutable. Les trois autres utilisent un exécutable partagé avec leurs données régionales respectives.

**Le changement de HUD affecte-t-il mes sauvegardes ?**
Un préréglage modifie la mise en page. Choisir une autre scène dans l'éditeur ne commence pas une mission ou ne change pas quelles missions sont déverrouillées.

**Deux personnes peuvent-elles partager la même installation ?**
Oui. Donnez à chaque joueur un profil séparé. Vous pouvez exporter un profil sans exporter le jeu ou les paramètres d'un autre joueur.

**Pourquoi ma pratique a-t-elle disparu ?**

Pratique hors ligne sur 1.02 utilise une sauvegarde temporaire et des trophées séparés. Quitter la session, désactiver tous les modificateurs de combat et lancer à nouveau pour revenir à votre sauvegarde principale. Les modifications directes aux résultats du profil persistent. Si la progression normale est manquante, vérifiez le profil actif et les filtres avant d'importer une sauvegarde. · [Entraînement hors ligne](docs/Profiles.md#entraînement-hors-ligne-et-résultats-locaux) · [vérifier le profil actif et les filtres](docs/Profiles.md#progression-manquante)

## Comptes, vie privée et données locales

[Comptes](#accès-à-internet-inscription-et-abonnements) · [Transferts de données](#données-confidentialité-et-réseau) · [Accès local](#où-les-données-sont-traitées-et-qui-peut-y-accéder)

### Accès à Internet, inscription et abonnements

**Utilisation locale.** Une fois le jeu et les composants requis mis en place, le gameplay monojoueur et la visualisation des données locales ne nécessitent pas de connexion continue. Télécharger le logiciel du système, rafraîchir le supporteur, vérifier les versions et visiter les pages externes utilisent votre connexion Internet. Vous pouvez continuer à utiliser les fichiers préparés pendant les pannes de site.

**Comptes.** <picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified ne nécessite ni inscription, ni adresse e-mail, ni vérification par téléphone, ni abonnement, ni carte de paiement. Le lanceur ne gère aucune liste de diffusion et ne collecte aucune adresse e-mail. Vous choisissez le nom de votre profil local. Évitez d’y inclure vos coordonnées si vous comptez partager des captures d’écran.

### Données, confidentialité et réseau

**Sur votre PC.** Le lanceur lit les fichiers sélectionnés et les informations sur l’appareil. Il conserve localement vos paramètres, votre pseudonyme, votre avatar, votre progression, vos trophées, votre temps de jeu et vos compteurs de jeu. Le suivi utilise des mesures de performances. Les journaux de diagnostic peuvent contenir des chemins de fichiers, des versions et des erreurs.

**Transferts de données.** Le lanceur n'envoie pas de statistiques de jeu, d'enregistrements ou d'archives de profil à l'auteur. Le jeu local ne nécessite aucun téléchargement du jeu sur un serveur de projet. Voir [Mises à jour, téléchargements et sites externes](#mises-à-jour-téléchargements-et-sites-externes) pour plus de détails sur les demandes externes.

**Services du jeu.** Le multijoueur n'est actuellement pas disponible. Il peut être lancé pendant les travaux sur les ports et mods <picture><img src="../../docs/linux-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Linux et <picture><img src="../../docs/android-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Android ou pendant la phase <picture><img src="../../docs/macos-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;macOS. Aucune date n'a été fixée. [Plan multijoueur](docs/ROADMAP.md#multijoueur)

La version actuelle ne se connecte pas aux serveurs de jeu officiels, se connecter à un compte en ligne ou synchroniser les trophées <picture><img src="../../docs/marks/playstation.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;PlayStation. Les trophées de profil et les résultats reflètent le jeu local.

Avant de partager un enregistrement, vérifiez l’en-tête de la superposition et les notifications. Votre pseudo, votre avatar et vos trophées peuvent y apparaître. Pour signaler un problème, recadrez l’image sur la zone concernée.

### Où les données sont traitées et qui peut y accéder

**Métadonnées.** La vérification des fichiers s’appuie sur les chemins locaux, les identifiants d’édition, les tailles des fichiers, les dates de modification et les sommes de contrôle. Le jeu traite les commandes, les relevés des capteurs et les temps de rendu par image sur le PC du joueur.

**Accès et conservation.** Les autorisations de <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows régissent l’accès aux fichiers. Un profil de joueur sépare les paramètres de l’application sans les protéger par mot de passe ni les chiffrer. Les emplacements réseau et les dossiers synchronisés dans le cloud peuvent transférer des copies par leurs propres services, indépendamment du lanceur.

## Mises à jour, signatures et fichiers des versions publiées

[Demandes de réseau](#mises-à-jour-téléchargements-et-sites-externes) · [Vérifier un fichier](#certificats-signatures-numériques-et-vérification-des-fichiers) · [Relâcher les fichiers](#versions-publiées-code-source-et-lanceurs-tiers)

### Mises à jour, téléchargements et sites externes

**Interface utilisateur.** [<picture><img src="../../docs/marks/microsoftedge.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;WebView2](https://developer.microsoft.com/microsoft-edge/webview2/) cartographie l'adresse virtuelle reclassifiée.locale dans le répertoire local `LauncherWeb`. L'aide à la lecture, l'affichage des logos et la recherche du texte ne nécessitent aucun téléchargement de site Web. La numérisation d'un code QR vous permet d'ouvrir la page correspondante <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub ou <picture><img src="../../docs/marks/boosty.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Boosty de votre appareil. · `reclassified.local`

**Liste des soutiens.** Le lanceur vérifie une liste publique sur <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub Gist lorsque vous atteignez l'écran d'accueil. Bien que cet écran soit visible, le lanceur vérifie à nouveau environ une fois par heure et quand la connexion revient. Si un contrôle échoue, il se répète après une minute et augmente progressivement le délai à 15 minutes. Il cache la dernière liste valide localement et n'envoie aucun profil, sauvegarde ou données de paiement avec la demande. Voir le dépannage des planches. · [dépannage de la carte](#liste-des-soutiens)

**<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Recherche de nouvelles versions.** Si le paquet indique un dépôt de publication, le lanceur peut interroger [`api.github.com`](https://docs.github.com/en/rest) au démarrage pour connaître la dernière version. La comparaison se fait localement. La requête ne contient ni fichiers de profil, ni archive du jeu, ni statistiques de jeu. Si aucun dépôt n’est configuré, le lanceur utilise les informations de version locales.

**Téléchargement à la demande.** Télécharger les contacts du site web et du serveur de mise à jour de <picture><img src="../../docs/marks/sony.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Sony. Le lanceur vérifie la taille complète et [<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256](https://csrc.nist.gov/pubs/fips/180-4/upd1/final) de la mise à jour téléchargée 3.74 avant l'installation et rejette une erreur. Vous pouvez vérifier votre propre PUP compatible hors ligne.

**Services tiers.** Les guides externes et les pages des projets s’ouvrent dans le navigateur à votre demande. Le site peut recevoir votre adresse réseau et les en-têtes techniques de la requête. Ses règles s’appliquent à ces échanges. Ces données sont distinctes de vos statistiques de combat locales.

Le menu profile affiche la version installée. Cette version n'a pas de source de mise à jour configurée. Le [dépôt du projet](https://github.com/VasyanVC/Reclassified) contient de la documentation et des ressources de soutien. Pour l'ouvrir, connectez-vous à un compte <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub avec accès à ce dépôt privé. Son ZIP n'inclut pas de version jouable. Dans les versions liées à [GitHub Releases](https://github.com/VasyanVC/Reclassified/releases), sélectionnez Vérifier les mises à jour à côté de la version. Si une nouvelle version est disponible, What's new? affiche ses notes et Download ouvre la version sur GitHub. Rien n'est installé automatiquement.

### Certificats, signatures numériques et vérification des fichiers

**Signature de l’éditeur.** `Launcher.exe`, `LauncherShell.exe` et `game_cascade.exe` dans la version inspectée n'avaient pas de signature [<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Authenticode](https://learn.microsoft.com/en-us/windows-hardware/drivers/install/authenticode). <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows peut afficher un éditeur inconnu. Un nom de fichier, un logo ou une version ne peut à lui seul établir la provenance.

**Prochaines versions.** Si une prochaine version est signée, ouvrez les propriétés du fichier dans <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows et vérifiez le signataire et la validité de la signature sous « Signatures numériques ». Si une empreinte [<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256](https://csrc.nist.gov/pubs/fips/180-4/upd1/final) est publiée, comparez-la à celle du fichier téléchargé pour cette même version. En cas d’écart, interrompez l’installation.

**Sécurité des connexions.** Un certificat [<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;HTTPS](https://developer.mozilla.org/en-US/docs/Glossary/HTTPS) authentifie le site de téléchargement auquel vous vous connectez. Il ne prouve pas qui a créé le fichier. En cas d’alerte, vérifiez l’horloge de <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows et l’adresse du site. Le lanceur ne vous demande ni d’installer un certificat personnel de l’auteur ni de désactiver la validation des certificats.

### Versions publiées, code source et lanceurs tiers

**Sélection d’un fichier.** Lorsqu'une version est publiée, cochez l'étiquette, les notes et les actifs de la page de diffusion [<picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified](https://github.com/VasyanVC/Reclassified/releases). [Les archives sources](https://docs.github.com/en/repositories/releasing-projects-on-github/about-releases) correspondent à une balise de dépôt. Une version <picture><img src="../../docs/windows-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Windows est un téléchargement séparé si l'auteur en a fourni un. Une seule inscription <picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub n'établit pas de droits de provenance ou de redistribution.

**Vérifier un téléchargement.** Comparez l’empreinte [<picture><img src="../../docs/marks/secure.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;SHA-256](https://csrc.nist.gov/pubs/fips/180-4/upd1/final) du fichier téléchargé à une référence fiable et indépendante du site miroir, comme les notes de version de l’auteur. Pour les versions immuables compatibles avec la vérification des versions de [<picture><img src="../../docs/marks/github.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GitHub](https://docs.github.com/en/code-security/how-tos/secure-your-supply-chain/secure-your-dependencies/verify-release-integrity), suivez la procédure indiquée en lien. Des empreintes identiques confirment que les fichiers sont les mêmes, sans garantir leur sécurité ni leur statut juridique.

**Catalogues de logiciels et lanceurs.** Un lanceur tiers peut ouvrir la page des versions publiées par l’auteur. La redistribution des fichiers dépend de leurs licences respectives. Indiquez qui assure les mises à jour et l’assistance. Décrivez séparément les composants ajoutés, les requêtes réseau et le traitement des données. Les informations de <picture><img src="../../docs/marks/reclassified.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;Reclassified sur la confidentialité concernent l’application elle-même.

**Versions modifiées.** Avant de réutiliser du code, vérifiez la licence du dépôt et les conditions propres à chaque fichier. Indiquez les modifications, leurs dates et leurs auteurs. Pour les binaires sous [<picture><img src="../../docs/marks/gnu.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;GNU GPL v2](https://choosealicense.com/licenses/gpl-2.0/), respectez la section 3 relative au code source correspondant. Une archive du projet d’origine qui ne contient pas vos modifications peut être insuffisante. Ne présentez pas une version modifiée comme une publication de [<picture><img src="../../docs/author-mini.svg" width="18" height="18" align="absmiddle" alt=""/></picture>&nbsp;VasyanVC](https://github.com/VasyanVC). · [licence de dépôt](https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/customizing-your-repository/licensing-a-repository)
