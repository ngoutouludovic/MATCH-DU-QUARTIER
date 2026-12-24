
    #include <iostream>
    #include <vector>
    #include <cmath>
    #include <ctime>
    #include <cstdlib>
    #include <string>

    using namespace std;

    const int LARGEUR = 50;
    const int HAUTEUR = 17;

    enum Poste { GARDIEN, DEFENSEUR, ATTAQUANT };

    struct Joueur {
        int x, y;
        int baseX, baseY;
        int equipe;
        Poste poste;
        int etourdi = 0;
    };

    struct Ballon {
        double x, y;
        double vx, vy;
    };

    double dist(double x1, double y1, double x2, double y2) {
        return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
    }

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

    int plusProcheDuBallon(const vector<Joueur>& j, const Ballon& b, int equipe) {
        int debut = (equipe == 1) ? 0 : 5;
        int meilleur = debut + 1;
        double minD = 9999;
        for (int i = debut; i < debut + 5; i++) {
            if (j[i].poste == GARDIEN) continue;
            double d = dist(j[i].x, j[i].y, b.x, b.y);
            if (d < minD) {
                minD = d;
                meilleur = i;
            }
        }
        return meilleur;
    }

    void fairePasse(const vector<Joueur>& j, Ballon& b, int passeurIdx) {
        int equipe = j[passeurIdx].equipe;
        int debut = (equipe == 1) ? 0 : 5;
        int cible = -1;
        double meilleurScore = -9999;

        for (int i = debut; i < debut + 5; i++) {
            if (i == passeurIdx) continue;
            double avance = (equipe == 1) ? (j[i].x - j[passeurIdx].x) : (j[passeurIdx].x - j[i].x);
            double d = dist(j[passeurIdx].x, j[passeurIdx].y, j[i].x, j[i].y);
            double score = avance * 2.0 - d * 0.5;
            if (score > meilleurScore) {
                meilleurScore = score;
                cible = i;
            }
        }

        if (cible != -1) {
            double dx = j[cible].x - b.x;
            double dy = j[cible].y - b.y;
            double norme = sqrt(dx * dx + dy * dy);
            if (norme > 0) {
                b.vx = (dx / norme) * 2.2;
                b.vy = (dy / norme) * 1.5;
            }
        }
    }

    

    int main() {
        srand(time(0));
        vector<Joueur> joueurs(10);
        Ballon ballon;
        initMatch(joueurs, ballon);

        int score1 = 0, score2 = 0;
        int ctrl1 = 4, ctrl2 = 9;
        bool auto1 = true, auto2 = true;
        int flaqueX = 16, flaqueY = 8, flaqueRayon = 2;
        string message = "Coup d'envoi ! (~ = Flaque, > = Pente)";

        const int TOURS_PAR_MT = 25;

        for (int miTemps = 1; miTemps <= 2; miTemps++) {
            if (miTemps == 2) {
                cout << "\n*** MI-TEMPS ! Score : J1 [" << score1 << "] - [" << score2 << "] J2 ***\n";
                initMatch(joueurs, ballon);
            }

            for (int tour = 1; tour <= TOURS_PAR_MT; tour++) {
                if (auto1) ctrl1 = plusProcheDuBallon(joueurs, ballon, 1);
                if (auto2) ctrl2 = plusProcheDuBallon(joueurs, ballon, 2);

                void afficherTerrain(const vector<Joueur>& joueurs,const Ballon& ballon, int ctrl1, int ctrl2, int score1, int score2, int tour, int TOURS_PAR_MT, int miTemps, int flaqueX, int flaqueY, int flaqueRayon, string (message));

                // Commandes Joueur 1
                char cmd1;
                cout << "J1 ('1') [z/q/s/d: Bouger | c: Changer | e: Passe | t: Tir | r: Tacle] : ";
                cin >> cmd1;
                cmd1 = tolower(cmd1);

                if (joueurs[ctrl1].etourdi == 0) {
                    if (cmd1 == 'z' && joueurs[ctrl1].y > 1) joueurs[ctrl1].y -= 2;
                    else if (cmd1 == 's' && joueurs[ctrl1].y < HAUTEUR - 2) joueurs[ctrl1].y += 2;
                    else if (cmd1 == 'q' && joueurs[ctrl1].x > 1) joueurs[ctrl1].x -= 2;
                    else if (cmd1 == 'd' && joueurs[ctrl1].x < LARGEUR - 2) joueurs[ctrl1].x += 2;
                    else if (cmd1 == 'c') { auto1 = false; ctrl1 = (ctrl1 + 1) % 5; }
                    else if (cmd1 == 'e' && dist(joueurs[ctrl1].x, joueurs[ctrl1].y, ballon.x, ballon.y) <= 2.5) {
                        fairePasse(joueurs, ballon, ctrl1); auto1 = true;
                        message = "Passe de J1 !";
                    }
                    else if (cmd1 == 't' && dist(joueurs[ctrl1].x, joueurs[ctrl1].y, ballon.x, ballon.y) <= 2.5) {
                        int puissance;
                        cout << "Puissance du tir (1 a 5) : ";
                        cin >> puissance;
                        puissance = max(1, min(5, puissance));
                        ballon.vx = 1.5 + puissance * 0.6;
                        ballon.vy = ((rand() % 3) - 1) * 0.8;
                        message = "Frappe de J1 (Puissance " + to_string(puissance) + "/5) !";
                    }
                    else if (cmd1 == 'r') {
                        joueurs[ctrl1].x += 2;
                        for (int i = 5; i < 10; i++) {
                            if (dist(joueurs[ctrl1].x, joueurs[ctrl1].y, joueurs[i].x, joueurs[i].y) <= 2.2) {
                                if (dist(joueurs[ctrl1].x, joueurs[ctrl1].y, ballon.x, ballon.y) > 2.2) {
                                    message = "FAUTE DE J1 ! Coup franc pour l'equipe 2 !";
                                    ballon.x = joueurs[i].x; ballon.y = joueurs[i].y; ballon.vx = -3.0;
                                } else {
                                    joueurs[i].etourdi = 2; ballon.vx = 2.0;
                                    message = "Tacle reussi de J1 !";
                                }
                            }
                        }
                    }
                }

                // Commandes Joueur 2
                char cmd2;
                cout << "J2 ('2') [i/j/k/l: Bouger | u: Changer | o: Passe | m: Tir | p: Tacle] : ";
                cin >> cmd2;
                cmd2 = tolower(cmd2);

                if (joueurs[ctrl2].etourdi == 0) {
                    if (cmd2 == 'i' && joueurs[ctrl2].y > 1) joueurs[ctrl2].y -= 2;
                    else if (cmd2 == 'k' && joueurs[ctrl2].y < HAUTEUR - 2) joueurs[ctrl2].y += 2;
                    else if (cmd2 == 'j' && joueurs[ctrl2].x > 1) joueurs[ctrl2].x -= 2;
                    else if (cmd2 == 'l' && joueurs[ctrl2].x < LARGEUR - 2) joueurs[ctrl2].x += 2;
                    else if (cmd2 == 'u') { auto2 = false; ctrl2 = 5 + ((ctrl2 - 5 + 1) % 5); }
                    else if (cmd2 == 'o' && dist(joueurs[ctrl2].x, joueurs[ctrl2].y, ballon.x, ballon.y) <= 2.5) {
                        fairePasse(joueurs, ballon, ctrl2); auto2 = true;
                        message = "Passe de J2 !";
                    }
                    else if (cmd2 == 'm' && dist(joueurs[ctrl2].x, joueurs[ctrl2].y, ballon.x, ballon.y) <= 2.5) {
                        int puissance;
                        cout << "Puissance du tir (1 a 5) : ";
                        cin >> puissance;
                        puissance = max(1, min(5, puissance));
                        ballon.vx = -(1.5 + puissance * 0.6);
                        ballon.vy = ((rand() % 3) - 1) * 0.8;
                        message = "Frappe de J2 (Puissance " + to_string(puissance) + "/5) !";
                    }
                    else if (cmd2 == 'p') {
                        joueurs[ctrl2].x -= 2;
                        for (int i = 0; i < 5; i++) {
                            if (dist(joueurs[ctrl2].x, joueurs[ctrl2].y, joueurs[i].x, joueurs[i].y) <= 2.2) {
                                if (dist(joueurs[ctrl2].x, joueurs[ctrl2].y, ballon.x, ballon.y) > 2.2) {
                                    message = "FAUTE DE J2 ! Coup franc pour l'equipe 1 !";
                                    ballon.x = joueurs[i].x; ballon.y = joueurs[i].y; ballon.vx = 3.0;
                                } else {
                                    joueurs[i].etourdi = 2; ballon.vx = -2.0;
                                    message = "Tacle reussi de J2 !";
                                }
                            }
                        }
                    }
                }
        }
    }
}

