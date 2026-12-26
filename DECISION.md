# Decisions

## Decision de la semaine 4 : enregistrer les entrees, pas les etats

Ce qui est enregistre : a chaque pas de simulation, le masque
des touches enfoncees par les deux joueurs (ZQSD pour le bleu,
les fleches pour le rouge), dans `journal.txt`, une ligne par
pas. Le code est dans `regles/journal.h` et `regles/journal.cpp` :
`enregistrer` pendant la partie, `sauvegarder` a la fin,
`relire` puis `lire` pas par pas pour le rejeu.

Pourquoi les entrees et pas les etats : enregistrer les
positions des joueurs et du ballon ne prouverait rien, parce
que relire un enregistrement de positions redonne toujours les
memes positions, meme si le jeu depend de l'heure courante ou
d'un generateur non initialise. Enregistrer les entrees oblige
au contraire le modele a recalculer chaque etat depuis l'etat
initial. Si le rejeu redonne la meme partie, c'est que le
calcul ne depend que de l'etat precedent et des entrees, donc
que le jeu est deterministe. C'est aussi beaucoup plus petit :
un entier par pas, contre la position et la vitesse de trois
objets.

Ce que ca nous donne pour la suite : un defaut vu en partie
peut etre rejoue a l'identique autant de fois qu'on veut,
donc corrige sans avoir a le reproduire a la main. Et la
comparaison entre l'original et le rejeu peut se faire pas
par pas, ce qui dit ou une divergence commence, pas seulement
qu'elle existe.

Limite assumee : le rejeu n'est fidele que si la simulation
avance par pas fixes. Si le deplacement dependait du temps
reel ecoule entre deux images, les memes entrees donneraient
des parties differentes selon la machine. La decision qui va
avec celle-ci, a appliquer dans la boucle : un pas de
simulation fixe, et l'affichage qui interpole entre deux pas
si besoin.