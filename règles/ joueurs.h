#pragma once
#include <string>

struct Joueur {
    std::string nom;
    std::string role; // gardien, defenseur, attaquant
    int equipe = 0; // 0 ou 1
    float x = 0;
    float y = 0;
    float posteX = 0;
    float posteY = 0;
    bool controle = false;

    void allerVers(float cibleX, float cibleY, float vitesse) {
        if (x < cibleX) x += vitesse;
        if (x > cibleX) x -= vitesse;
        if (y < cibleY) y += vitesse;
        if (y > cibleY) y -= vitesse;
    }
    void retrouverPoste(float vitesse) {
        allerVers(posteX, posteY, vitesse);
    }
};