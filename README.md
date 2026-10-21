# Escape Race : robot autonome évitant les obstacles

Code Arduino d'un robot autonome à deux roues (servomoteurs à rotation continue) qui avance tout seul dans un espace clos en évitant les obstacles, grâce à deux capteurs à ultrasons.

**Auteur :** Nassim Belabed, BUT GEII (IUT de Vélizy-Rambouillet)

## Comportement

Le robot boucle sur trois cas, dans cet ordre de priorité :

1. **Obstacle à moins de 20 cm devant :** arrêt (0,2 s), marche arrière (0,5 s), puis rotation sur place (0,6 s) pour repartir dans une autre direction.
2. **Mur à moins de 15 cm sur la gauche :** la roue droite ralentit pendant 0,3 s pour corriger la trajectoire vers la droite, sans s'arrêter.
3. **Voie libre :** les deux roues tournent à pleine vitesse.

Une **LED témoin de batterie** s'allume quand la tension d'alimentation de l'Arduino mesurée en interne passe sous 4,7 V.

## Matériel (d'après le code)

| Élément | Broches |
|---|---|
| Servomoteur roue gauche | 9 |
| Servomoteur roue droite | 10 |
| Capteur à ultrasons avant (trig / echo) | 2 / 3 |
| Capteur à ultrasons gauche (trig / echo) | 5 / 6 |
| LED batterie faible | 4 |

## Points techniques

- **Mesure de distance :** impulsion de 10 µs sur la broche trig, durée de l'écho mesurée avec `pulseIn` (délai maximal de 20 ms pour ne pas bloquer la boucle), puis conversion en centimètres. Sans écho, la fonction renvoie 999.
- **Servomoteurs à rotation continue :** la valeur envoyée donne le sens et la vitesse (90 = arrêt, 180 et 0 = pleine vitesse dans un sens ou dans l'autre). Les roues étant montées en miroir, il faut des valeurs opposées pour avancer.
- **Surveillance de la tension :** la fonction `lireVcc()` mesure la référence interne de 1,1 V par rapport à l'alimentation du microcontrôleur pour en déduire la tension en millivolts, sans composant externe.

## Utilisation

1. Ouvrir `escape_race/escape_race.ino` dans l'Arduino IDE (la bibliothèque `Servo` est fournie avec l'IDE).
2. Câbler les éléments selon le tableau ci-dessus, puis téléverser.

## Remarque

Le code a été retrouvé et remis en forme (indentation, macros du préprocesseur dans `lireVcc()`), sans changer la logique. Il n'a pas été recompilé après cette remise en forme.
