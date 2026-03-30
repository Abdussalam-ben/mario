#include "TextureManager.h"
#include <cassert>

using namespace std;

TextureManager::TextureManager(SDL_Renderer* rend) {

    assert(rend != nullptr);
    renderer = rend;
}

TextureManager::~TextureManager() {

    unordered_map<string , SDL_Texture*>::iterator it;
    
    for (it = textureCache.begin(); it!= textureCache.end(); it++){
        
        if (it->second != nullptr){
            SDL_DestroyTexture(it->second); // Libération de la mémoire allouée textures
        }
    }

    textureCache.clear(); // On vide la map après avoir libéré la mémoire des textures
}



SDL_Texture* TextureManager::getTexture(const std::string& imagePath) {
    
    unordered_map<std::string, SDL_Texture*>::iterator it = textureCache.find(imagePath);

    // 1) cas 1 : la texture se trouve déjà dans le cache : on la retourne telle quelle
    if (it != textureCache.end())
        return it->second;

    // 2) cas 2 : elle n'est pas dans le cache, on la charge via loadTextureinCache puis on la renvoie. 

    loadTextureInCache(imagePath);

    return textureCache[imagePath];

}


void TextureManager::loadTextureInCache(const std::string& imagePath) {

    SDL_Surface * image = nullptr;
    image = IMG_Load(imagePath.c_str());
    assert(image != nullptr);

    SDL_Texture * texture = nullptr;
    texture = SDL_CreateTextureFromSurface(renderer, image);
    assert(texture != nullptr);

    textureCache.insert({imagePath, texture});

    // on peut détruire la surface car la texture n'en a plus besoin après la création, cependant, pas de destruction de la texture sinon inutilisable pour le reste du programme (adresse mémoire -> buffer de pixel)
    SDL_FreeSurface(image);
}
