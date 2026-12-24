#pragma once
#include <vector>
#include "../regles/modele.h"
using namespace std;
 
 void afficherTerrain(const vector<Joueur>& joueurs,const Ballon& ballon, int ctrl1, int ctrl2, int score1, int score2, int tour, int TOURS_PAR_MT, int miTemps, int flaqueX, int flaqueY, int flaqueRayon, string (message));
