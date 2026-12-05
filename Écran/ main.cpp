#include "../regles/Match.h"
#include "NKCanvas.h"
#include <iostream>

int main() {
    Match match;
    match.demarrer();

    NKCanvas canvas(800, 600);
    canvas.setTitle("Match du quartier - Ngoutou Mvembe Ludovic");

    while (canvas.isOpen()) {
        // fond terre
        canvas.clear(139, 69, 19);

        // terrain
        canvas.setColor(34, 139, 34);
        canvas.fillRect(20, 20, 760, 560);

        // flaque
        canvas.setColor(0, 100, 200);
        canvas.fillCircle(400, 300, 40);

        // ballon
        canvas.setColor(255, 255, 255);
        canvas.fillCircle((int)match.ballon.x, (int)match.ballon.y, 8);

        // joueurs equipe 0 en bleu
        canvas.setColor(0, 0, 255);
        for (auto &j : match.equipe0) canvas.fillCircle((int)j.x, (int)j.y, 12);

        // joueurs equipe 1 en rouge
        canvas.setColor(255, 0, 0);
        for (auto &j : match.equipe1) canvas.fillCircle((int)j.x, (int)j.y, 12);

        // score
        canvas.setColor(255, 255, 255);
        canvas.drawText(350, 10, "Score : " + std::to_string(match.score0) + " - " + std::to_string(match.score1));

        match.ballon.avancer();
        canvas.show();
    }
    return 0;
}