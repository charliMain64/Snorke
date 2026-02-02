#include "Game.h"

int main() {
    Game game;

    // ~~~~GAME LOOP~~~~
    while (game.running()) {
        game.update();
        game.render();
    }

    return 0;
}
