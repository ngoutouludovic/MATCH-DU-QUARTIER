#ifndef JOURNAL_H
#define JOURNAL_H

#include <string>
#include <vector>

// Le journal enregistre les ENTREES, une par pas de
// simulation : quelles touches etaient enfoncees a
// chaque pas, pour les deux joueurs.
// On n'enregistre pas les positions : relire des
// positions ne prouve rien, rejouer des entrees
// recalcule tout, et c'est la qu'on voit si le jeu
// est deterministe.
class Journal {
public:
    // Les touches d'un pas, en masque de bits.
    // Joueur bleu, ZQSD : haut, bas, gauche, droite.
    // Joueur rouge, fleches : haut, bas, gauche, droite.
    enum Touche {
        BLEU_HAUT = 1, BLEU_BAS = 2,
        BLEU_GAUCHE = 4, BLEU_DROITE = 8,
        ROUGE_HAUT = 16, ROUGE_BAS = 32,
        ROUGE_GAUCHE = 64, ROUGE_DROITE = 128
    };

    // Appele a chaque pas de simulation, dans l'ordre.
    void enregistrer(int touches) {
        entrees_.push_back(touches);
    }

    int nombrePas() const { return entrees_.size(); }

    // L'entree d'un pas, pour le rejeu.
    // Hors journal, aucune touche : la partie est finie.
    int lire(int pas) const {
        if (pas < 0 || pas >= nombrePas()) {
            return 0;
        }
        return entrees_[pas];
    }

    // Ecrit le journal dans un fichier texte, une ligne
    // par pas : le numero du pas et le masque des touches.
    bool sauvegarder(const std::string& chemin) const;

    // Relit un journal sauvegarde. Rend faux si le
    // fichier est absent ou illisible.
    bool relire(const std::string& chemin);

private:
    std::vector<int> entrees_;
};

#endif