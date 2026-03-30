#ifndef SDL_CONTEXT_H
#define SDL_CONTEXT_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

/**
 * @brief Encapsule les ressources principales de SDL pour l'affichage.
 *
 * Cette classe gère :
 * - la création et la destruction d'une fenêtre SDL ;
 * - la création et la destruction d'un moteur de rendu SDL.
 *
 * Elle centralise l'initialisation et la libération des ressources associées.
 */
class SDLContext{

    private : 
        SDL_Window * window;///< Fenêtre SDL pour afficher l'interface graphique.
        SDL_Renderer * renderer; ///< Contexte de rendu SDL pour dessiner les objets sur la fenêtre.

    public : 
        /**
         * @brief Constructeur qui initialise SDL et crée la fenêtre ainsi que le renderer.
         *
         * Le constructeur initialise la bibliothèque SDL et configure une fenêtre
         * ainsi qu'un moteur de rendu. Il vérifie également que toutes les ressources
         * sont bien créées et initialisées avec des assertions pour garantir que les
         * erreurs de création sont détectées immédiatement.
         */
        SDLContext();


        /**
         * @brief Destructeur qui libère les ressources allouées.
         *
         * Le destructeur détruit la fenêtre et le renderer, puis désinitialise SDL_image
         * et SDL.
         */
        ~SDLContext();

        /**
         * @brief Renvoie le pointeur de la fenêtre SDL.
         * @return Fenêtre SDL associée à cette instance.
         */
        SDL_Window * getWindow() const;

        /**
         * @brief Renvoie le pointeur du contexte de rendu SDL.
         * @return Moteur de rendu SDL associé à cette instance.
         */
        SDL_Renderer * getRenderer() const;
};
#endif