#include "journal.h"

#include <fstream>
#include <string>

using namespace std;

bool Journal::sauvegarder(const string& chemin) const {
    ofstream sortie(chemin);
    if (!sortie) {
        return false;
    }
    // Premiere ligne : le nombre de pas, pour savoir
    // a la relecture si le fichier est complet.
    sortie << "pas : " << nombrePas() << "\n";
    for (int i = 0; i < nombrePas(); i++) {
        sortie << "pas : " << i + 1
               << ", touches : " << entrees_[i] << "\n";
    }
    return true;
}

bool Journal::relire(const string& chemin) {
    ifstream entree(chemin);
    if (!entree) {
        return false;
    }
    entrees_.clear();

    string mot;
    char signe;
    int nombre;
    // L'en-tete : pas : N
    if (!(entree >> mot >> signe >> nombre)) {
        return false;
    }
    // Puis une ligne par pas. On verifie que les pas se
    // suivent : un journal tronque ou melange est refuse
    // plutot que rejoue de travers.
    for (int i = 0; i < nombre; i++) {
        int pas, touches;
        if (!(entree >> mot >> signe >> pas >> signe
              >> mot >> signe >> touches)) {
            return false;
        }
        if (pas != i + 1) {
            return false;
        }
        entrees_.push_back(touches);
    }
    return true;
}