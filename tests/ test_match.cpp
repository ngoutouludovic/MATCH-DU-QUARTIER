#include "../regles/Match.h"
#include <iostream>

int main() {
    Match m;
    m.demarrer();
    std::cout << "Test Match du quartier - Ngoutou Mvembe Ludovic" << std::endl;

    std::cout << "Etape 1 : Match demarre, 5 vs 5, score 0-0" << std::endl;
    std::cout << "Etape 2 : Joueur 0 avance vers le ballon" << std::endl;
    m.equipe0[4].allerVers(m.ballon.x, m.ballon.y, 5);

    std::cout << "Etape 3 : Passe vers coequipier" << std::endl;
    m.ballon.tirerVers(m.equipe0[3].x, m.equipe0[3].y, 1);

    std::cout << "Etape 4 : Tir vers le but adverse" << std::endl;
    m.ballon.tirerVers(790, 300, 2);
    for (int i = 0; i < 20; i++) m.ballon.avancer();

    std::cout << "Etape 5 : Verification but : " << (m.butMarque() ? "BUT !" : "Pas de but") << " Score " << m.score0 << "-" << m.score1 << std::endl;

    std::cout << "Etape 6 : Ballon dans la flaque, il ralentit" << std::endl;
    m.ballon.dansFlaque();

    std::cout << "Etape 7 : Ballon sur la pente, il glisse" << std::endl;
    m.ballon.surPente();

    std::cout << "Etape 8 : Tacle, verification faute" << std::endl;
    m.tacle();
    std::cout << "Faute ? " << (m.faute ? "Oui, coup franc" : "Non") << std::endl;

    std::cout << "Etape 9 : Joueurs se replacent a leur poste" << std::endl;
    for (auto &j : m.equipe0) j.retrouverPoste(3);

    std::cout << "Etape 10 : Fin 2e mi-temps, vainqueur : " << m.vainqueur() << std::endl;
    std::cout << "TEST OK" << std::endl;
    return 0;
}