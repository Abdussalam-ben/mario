#ifndef TEXTURE_MANAGER_H
#define TEXTURE_MANAGER_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <string>
#include <unordered_map>

/**
 * @brief Gère le chargement et la mise en cache des textures SDL.
 *
 * Cette classe évite de charger plusieurs fois la même image en mémoire.
 * Chaque texture est associée à son chemin de fichier et stockée dans un cache.
 *
 * Le renderer (qui est un objet SDL_Renderer) est passé lors de la création de
 * l'instance et ne sera pas détruit par cette classe.
 */
class TextureManager {

    private:
        std::unordered_map<std::string, SDL_Texture*> textureCache;///< Cache associatif stockant les textures chargées (association chemin <-> texture)
        SDL_Renderer* renderer;///< Pointeur vers le renderer utilisé pour créer les textures

    public:
        /**
         * @brief Constructeur de la classe TextureManager.
         *
         * Ce constructeur initialise le renderer de SDL à utiliser pour la création
         * des textures. Le renderer est fourni à l'extérieur.
         *
         * @param rend Le renderer SDL à utiliser pour créer des textures.
         */
        TextureManager(SDL_Renderer* rend);

        /**
         * @brief Destructeur de la classe TextureManager.
         *
         * Ce destructeur libère toutes les textures stockées dans le cache.
         * Chaque texture est détruite par appel à SDL_DestroyTexture pour libérer
         * la mémoire allouée par SDL.
         */
        ~TextureManager();

        /**
         * @brief Renvoie une texture depuis le cache ou la charge et la renvoie si elle n'est pas déjà présente.
         *
         * Cette fonction vérifie si une texture est déjà présente dans le cache en
         * fonction de son chemin d'image. Si elle y est, elle est retournée. Sinon,
         * elle est chargée via la fonction `loadTextureInCache` et ajoutée au cache.
         *
         * @param imagePath Le chemin d'accès à l'image à charger.
         * @return Un pointeur vers la texture demandée.
         */
        SDL_Texture* getTexture(const std::string& imagePath);

        /**
         * @brief Charge une texture à partir d'un fichier image et l'ajoute au cache.
         *
         * Cette méthode charge l'image et crée une texture correspondante.
         * La texture est ensuite stockée dans le cache pour éviter de la recharger
         * à chaque utilisation.
         *
         * @param imagePath Le chemin d'accès à l'image à charger.
         */
        void loadTextureInCache(const std::string& imagePath);

};

#endif