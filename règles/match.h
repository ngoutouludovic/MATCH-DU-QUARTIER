#pragma once
#include "Joueur.h"
#include "Ballon.h"
#include <vector>

struct Match {
    std::vector<Joueur> equipe0;
    std::vector<Joueur> equipe1;
    Ballon ballon;
    int score0 = 0;
    int score1 = 0;
    int mitemps = 1;
    int temps = 0;
    bool faute = false;

    void demarrer() {
        equipe0.clear();
        equipe1.clear();
        for (int i = 0; i < 5; i++) {
            Joueur j0; j0.equipe = 0; j0.x = 150 + i * 80; j0.y = 100 + i * 80;
            j0.posteX = j0.x; j0.posteY = j0.y;
            if (i == 0) j0.role = "gardien";
            else if (i < 3) j0.role = "defenseur";
            else j0.role = "attaquant";
            equipe0.push_back(j0);

            Joueur j1; j1.equipe = 1; j1.x = 650 - i * 80; j1.y = 100 + i * 80;
            j1.posteX = j1.x; j1.posteY = j1.y;
            if (i == 0) j1.role = "gardien";
            else if (i < 3) j1.role = "defenseur";
            else j1.role = "attaquant";
            equipe1.push_back(j1);
        }
        ballon.x = 400; ballon.y = 300; ballon.vx = 0; ballon.vy = 0;
    }

    bool butMarque() {
        // but a droite = equipe 0 marque, but a gauche = equipe 1 marque
        if (ballon.x > 780) { score0++; return true; }
        if (ballon.x < 20) { score1++; return true; }
        return false;
    }

    void tacle() {
        // 1 fois sur 3, faute -> coup franc
        if (rand() % 3 == 0) faute = true;
        else faute = false;
    }

    std::string vainqueur() {
        if (score0 > score1) return "Equipe 0 gagne";
        if (score1 > score0) return "Equipe 1 gagne";
        return "Match nul";
    }
};