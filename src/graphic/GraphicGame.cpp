#include "GameGraphicMode.h"
#include <string>

int main(){ 

    SDLContext context;
    TextureManager t(context.getRenderer());
    GameGraphicMode graphicMode(context, t);
    std::string path = "assets/levels/level1.txt";
    Level lvl(path);

    Vec2 spawnPosition = lvl.getSpawnPosition();
    Player p(spawnPosition);

    Game g(lvl, p);

    graphicMode.setGame(g);

    graphicMode.run_loop();



    return EXIT_SUCCESS;
}