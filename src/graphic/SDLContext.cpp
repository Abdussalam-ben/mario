#include "SDLContext.h"
#include "../core/Constants.h"
#include <cassert>


SDLContext::SDLContext(){


    assert(SDL_Init(SDL_INIT_VIDEO) == 0);

    assert(IMG_Init(IMG_INIT_PNG) == IMG_INIT_PNG); // retourne les flags initialisés si succès. 

    window = SDL_CreateWindow(GAME_NAME.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    assert(window != nullptr);

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    assert(renderer != nullptr);

    SDL_RenderSetLogicalSize(renderer, WINDOW_NES_WIDTH, WINDOW_NES_HEIGHT); // Définit une résolution logique de rendu en coordonnées NES (256x240).
                                                                            // SDL s'occupe automatiquement du scaling pour remplir la fenêtre réelle (1024x960),
                                                                            // ce qui permet de coder tous les éléments en pixels NES sans conversion manuelle.

}

SDLContext::~SDLContext() {
    if (renderer != nullptr) 
        SDL_DestroyRenderer(renderer);
    if (window != nullptr) 
        SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
}

SDL_Window * SDLContext::getWindow() const {
    return window;
}

SDL_Renderer * SDLContext::getRenderer() const {
    return renderer;
}

