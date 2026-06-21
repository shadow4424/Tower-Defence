/// Entry point. Constructs the Game object (which opens the raylib window)
/// and runs the main loop until the player closes the window.
#include "td/app/Game.hpp"

int main() {
    td::Game game;
    game.run();
    return 0;
}
