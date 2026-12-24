#include "match.h"
#include <cmath>

double dist(double x1,double y1, double x2, double y2) {
    return hypot(x1 - x2, y1- y2);
};

 void initMatch(vector<Joueur>& j, Ballon& b) {
    b = {LARGEUR / 2.0, HAUTEUR / 2.0, 0, 0};

             // Equipe 1 (Gauche)
             j[0] = {2, HAUTEUR / 2, 2, HAUTEUR / 2, 1, GARDIEN, 0};
             j[1] = {10, 4, 10, 4, 1, DEFENSEUR, 0};
             j[2] = {10, HAUTEUR - 5, 10, HAUTEUR - 5, 1, DEFENSEUR, 0};
             j[3] = {19, 5, 19, 5, 1, ATTAQUANT, 0};
             j[4] = {21, HAUTEUR - 6, 21, HAUTEUR - 6, 1, ATTAQUANT, 0};

             // Equipe 2 (Droite)
             j[5] = {LARGEUR - 3, HAUTEUR / 2, LARGEUR - 3, HAUTEUR / 2, 2, GARDIEN, 0};
             j[6] = {LARGEUR - 11, 4, LARGEUR - 11, 4, 2, DEFENSEUR, 0};
             j[7] = {LARGEUR - 11, HAUTEUR - 5, LARGEUR - 11, HAUTEUR - 5, 2, DEFENSEUR, 0};
             j[8] = {LARGEUR - 20, 5, LARGEUR - 20, 5, 2, ATTAQUANT, 0};
             j[9] = {LARGEUR - 22, HAUTEUR - 6, LARGEUR - 22, HAUTEUR - 6, 2, ATTAQUANT, 0}; 
 }
    