#pragma once 
#include <string>
using namespace std;

const int LARGEUR = 50;
const int HAUTEUR = 17;

enum Poste { GARDIEN ,DEFENSEUR, ATTAQUANT };

struct Joueur {
    int x, y;
    int baseX, baseY;
    int equipe;
    Poste poste;
    int etourdit = 0;
};
struct Ballon {
    double x, y;
    double vx, vy;
};
double dist(double x1, double y1, double x2, double y2);