#ifndef GAME_GRAPHIC_MODE_H
#define GAME_GRAPHIC_MODE_H


#include "../core/Game.h"
#include "TextureManager.h"
#include "SDLContext.h"
#include "../core/UserInput.h"

class GameGraphicMode{

    private:
        
        SDLContext * context;
        TextureManager * textures;
        Game * game;
        bool running;
        


    public:

        GameGraphicMode(SDLContext & c, TextureManager & t);
        ~GameGraphicMode();
        void setGame(Game& g);
        UserInput readInput() const;
        int computeCameraX();
        void renderBackGround();
        void renderPlayer();
        void renderMap();
        void renderEnemies();
        void renderItems();
        void renderMysteryTiles();
        void renderGame();
        void run_loop();
        

};


#endif