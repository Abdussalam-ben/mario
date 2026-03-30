#ifndef FIREBALL_H
#define FIREBALL_H

#include "Entity.h"
#include "Constants.h"

/**
 * @brief État d'une boule de feu (projectile).
 */
enum class FireBallState {
    Active,   ///< Projectile actif (doit être mis à jour et peut interagir). 
    Expired   ///< Projectile expiré (TTL écoulé).
};

/**
 * @brief Représente une boule de feu tirée par le joueur (état fleur).
 *
 * FireBall hérite de Entity (position, vitesse, hitbox, orientation). Elle possède une durée
 * de vie (TTL) et un état (active/expired). La mise à jour (déplacement, décrémentation du TTL,
 * désactivation hors limites, collisions) est gérée par le module Game.
 */
class FireBall : public Entity {

    private:
      
        float timeToLive; ///< Durée de vie restante du projectile (en secondes).
        FireBallState state; ///< État courant du projectile (actif ou expiré).

    public:
        /**
         * @brief Constructeur par défaut interdit.
         *
         * Une boule de feu doit être créée avec une position et une durée de vie.
         */
        FireBall() = delete;

        /**
         * @brief Construit une boule de feu.
         * @param pos Position initiale (coordonnées monde).
         * @param ttl Durée de vie initiale (en secondes).
         */
        FireBall(const Vec2& pos, const float ttl, const Facing dir);

        /** @brief Destructeur par défaut. */
        ~FireBall() = default;

        /**
         * @brief Renvoie la durée de vie restante.
         * @return TTL restant (en secondes).
         */
        float getTimeToLive() const;

        /**
         * @brief Indique si la boule de feu est active.
         * @return true si active, false si expirée.
         */
        bool isActive() const;

        /**
         * @brief Décrémente la durée de vie de la boule de feu. 
         *          
        */
        void decreaseTTL(const float dt);

        /**
         * @brief Désactive la boule de feu (passage à l'état Expired).
         *
         * Typiquement appelée par Game lors d'un impact (ennemi, mur, sortie du niveau, TTL écoulé).
         */
        void eliminate();

        /**
         * @brief Lance les tests de régression de la classe FireBall.
         *
         * Vérifie les postconditions du constructeur, de la méthode decreaseTTL
         * et de la méthode eliminate, notamment l'initialisation correcte des
         * attributs observables (position, vitesse, direction, hitbox, TTL, état)
         * et la cohérence de l'état après expiration.
         */
        void static testRegression();
};

#endif 