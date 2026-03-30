#ifndef MOVINGPLATFORM_H
#define MOVINGPLATFORM_H

#include "Entity.h"
#include "Constants.h"

/**
 * @brief Axe de déplacement d'une plateforme mobile.
 */
enum class PlatformAxis {
    Horizontal, ///< Déplacement selon l'axe X. 
    Vertical    ///< Déplacement selon l'axe Y. 
};



/**
 * @brief Représente une plateforme mobile se déplaçant automatiquement.
 *
 * La plateforme effectue un mouvement aller-retour sur un axe (horizontal ou vertical),
 * entre sa position de départ (startPosition) et une position limite située à
 * startPosition + amplitude sur l'axe choisi. La mise à jour du déplacement et la
 * gestion des collisions sont gérées par le module Game.
 */
class MovingPlatform : public Entity {

    private:

        Vec2 startPosition; ///< Position de départ de la plateforme (borne minimale).
        float amplitude; ///< Amplitude maximale du déplacement (distance parcourue sur l'axe).
        PlatformAxis axis;///< Axe du mouvement (horizontal ou vertical).
        bool forward; ///<Indique le sens du mouvement (true : se déplace vers la borne max, false : se déplace vers la position de départ).


    public:
        /**
         * @brief Constructeur par défaut interdit.
         *
         * Une plateforme mobile doit être créée avec une position, une amplitude et un axe.
         */
        MovingPlatform() = delete;

        /**
         * @brief Construit une plateforme mobile.
         * @param pos Position initiale (et position de départ du mouvement).
         * @param amp Amplitude du déplacement (distance maximale parcourue).
         * @param ax Axe du déplacement (horizontal/vertical).
         */
        MovingPlatform(const Vec2& pos, const float amp, const PlatformAxis ax);

        /** @brief Destructeur par défaut. */
        ~MovingPlatform() = default;

        /**
         * @brief Renvoie l'amplitude du déplacement de la plateforme.
         * @return Amplitude maximale du déplacement.
         */
        float getAmplitude() const; 

        /**
        * @brief Renvoie l'axe de déplacement de la plateforme.
        * @return Axe du mouvement (horizontal ou vertical).
        */
        PlatformAxis getAxis() const;

        /**
         * @brief Indique si la plateforme a atteint une extrémité de sa course.
         *
         * Cette méthode est utilisée par Game pour savoir quand inverser le sens de déplacement.
         * @return true si la plateforme atteint une borne (min ou max), sinon false.
         */
        bool reachEnd() const;

        /**
         * @brief Inverse le sens de déplacement (aller/retour).
         *
         * Cette méthode inverse également la vitesse sur l'axe de déplacement.
         */
        void reverseDirection();

        /**
         * @brief Lance les tests de régression de la classe MovingPlatform.
         *
         * Vérifie les postconditions du constructeur, de la méthode reachEnd
         * et de la méthode reverseDirection, notamment l'initialisation correcte
         * des attributs observables (position, vitesse, direction, hitbox,
         * amplitude, axe) et la cohérence du comportement d'aller-retour.
         */
        void static testRegression();
};

#endif 