#ifndef ENEMY_H
#define ENEMY_H

#include "Entity.h"
#include "Constants.h"

/**
 * @brief Types d'ennemis disponibles dans le jeu.
 */
enum class EnemyType {
    Goomba, ///< Ennemi de type Goomba. 
    Koopa   ///< Ennemi de type Koopa. 
};

/**
 * @brief État de vie d'un ennemi.
 */
enum class EnemyState {
    Alive, ///< Ennemi actif (présent dans le niveau).
    Dead   ///< Ennemi éliminé (ne doit plus interagir). 
};

enum class EnemyMovingState {
    step1, 
    step2,
};


/**
 * @brief Représente un ennemi du jeu. 
 *
 * Enemy hérite de Entity (position, vitesse, hitbox, orientation). Il stocke
 * uniquement son type et son état (vivant / éliminé). Le comportement
 * (patrouille, changement de direction, collisions) est géré par le module Game.
 */
class Enemy : public Entity {

    private:
        
        EnemyType type; ///< Type de l'ennemi (Goomba, Koopa...).
        EnemyState state; ///< État courant de l'ennemi (vivant ou éliminé).
        EnemyMovingState movingState;
        unsigned int deltaTimeSinceLastMovingStateUpdate;

    public:
        /**
         * @brief Constructeur par défaut interdit.
         *
         * Un ennemi doit être créé avec une position et un type.
         */
        Enemy() = delete; 

        /**
         * @brief Construit un ennemi à une position donnée et d'un type donné.
         * @param pos Position initiale (coordonnées monde).
         * @param t Type de l'ennemi.
         */
        Enemy(const Vec2 & pos, const EnemyType t);

        /** @brief Destructeur par défaut. */
        ~Enemy() = default;

        /**
         * @brief Renvoie le type de l'ennemi.
         * @return Type de l'ennemi.
         */
        EnemyType getType() const;

        /**
         * @brief Indique si l'ennemi est encore actif (vivant).
         * @return true si l'ennemi est vivant, false s'il est éliminé.
         */
        bool isAlive() const;

        /**
         * @brief Élimine l'ennemi (passe son état à Dead).
         *
         * Cette méthode est typiquement appelée par Game lors d'une collision
         * (par exemple : le joueur lui saute par dessus).
         */
        void eliminate();


        EnemyMovingState getMovingState() const;

        void updateMovingState();

        unsigned int getDeltaSinceLastMovingStateUpdate() const;

        void updateDeltaSinceLastMovingStateUpdate(const unsigned int newDelta);


        /**
         * @brief Lance les tests de régression de la classe Enemy.
         *
         * Vérifie les postconditions des méthodes de la classe,
         * notamment l'initialisation correcte des attributs observables
         * (position, vitesse, direction, hitbox, type, état de vie)
         * et la cohérence de l'état après élimination.
         */
        static void testRegression();
    };

#endif 