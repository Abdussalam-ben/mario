#ifndef PLAYER_H
#define PLAYER_H

#include "Entity.h"
#include "Constants.h"

/**
 * @brief États possibles du joueur.
 */
enum class PlayerState {
    small, ///< Joueur à l'état normal.
    tall,  ///< Joueur agrandi après avoir récupéré un champignon.
    fire   ///< Joueur capable de tirer des boules de feu après avoir récupéré une fleur de feu.
};

enum class PlayerMovingState {
    notMoving,
    step1, 
    step2,
    step3
};

/**
 * @brief Représente le joueur du jeu.
 *
 * Player hérite de Entity (position, vitesse, hitbox, orientation). Il stocke
 * le nombre de vies restantes, son état (small, tall, fire), son état de saut
 * et son éventuelle invulnérabilité temporaire après un dégât.
 *
 * Les déplacements, collisions et interactions du joueur avec le décor
 * et les autres entités sont gérés par le module Game.
 */
class Player : public Entity {

    private: 
    
        unsigned int lives; ///< Nombre de vies restantes.
        bool isJumping; ///< Indique si le joueur est actuellement en saut.
        PlayerState state; ///< État courant du joueur.
        bool invulnerable; ///< Indique si le joueur est temporairement invulnérable.
        float invulnerabilityTimer; ///< Temps restant d'invulnérabilité.
        PlayerMovingState movingState;
        unsigned int deltaTimeSinceLastMovingStateUpdate;

    public:

        /**
         * @brief Constructeur par défaut interdit.
         *
         * Un joueur doit être créé avec une position.
         */
        Player() = delete;

        /**
         * @brief Construit un joueur à une position donnée.
         * @param pos Position initiale du joueur dans le monde.
         */
        Player(const Vec2& pos);

        /** @brief Destructeur par défaut. */
        ~Player() = default;
        
        /**
         * @brief Renvoie le nombre de vies restantes.
         * @return Nombre de vies du joueur.
         */
        unsigned int getLives() const;

        /**
         * @brief Renvoie l'état courant du joueur.
         * @return État du joueur (small, tall ou fire).
         */
        PlayerState getState() const;

        /**
         * @brief Indique si le joueur peut sauter.
         * @return true si le joueur n'est pas en saut, false sinon.
         */
        bool canJump() const;

        /**
         * @brief Indique si le joueur peut tirer une boule de feu.
         * @return true si le joueur est dans l'état fire, false sinon.
         */
        bool canShootFireBall() const;

        /**
         * @brief Indique si le joueur est actuellement invulnérable.
         * @return true si le joueur est invulnérable, false sinon.
         */
        bool isInvulnerable() const;

        /**
         * @brief Met à jour la durée d'invulnérabilité restante du joueur.
         *
         * Si le joueur est invulnérable, cette méthode décrémente le temps
         * restant et met fin à l'invulnérabilité lorsque le compteur atteint 0.
         *
         * @param dt Temps écoulé depuis la dernière mise à jour.
         */
        void updateInvulnerability(const float dt);

        /**
         * @brief Modifie l'état du joueur.
         * @param newState Nouvel état du joueur.
         */
        void setState(const PlayerState newState);

        /**
         * @brief Met à jour l'état de saut du joueur.
         * @param onGround true si le joueur est au sol, false sinon.
         */
        void updateJumpingState(const bool onGround);
        
        /**
         * @brief Fait sauter le joueur.
         *
         * Applique une vitesse verticale négative si le joueur n'est pas déjà en saut.
         */
        void jump();

        /**
         * @brief Replace le joueur à une position donnée.
         *
         * Réinitialise également sa vitesse, son orientation et son état de saut.
         *
         * @param spawnPos Nouvelle position du joueur.
         */
        void respawn(const Vec2& spawnPos);

        /**
         * @brief Applique un dégât au joueur.
         *
         * Si le joueur est invulnérable, aucun effet n'est appliqué.
         * Sinon :
         * - fire devient tall,
         * - tall devient small,
         * - small perd une vie.
         *
         * Après un dégât, le joueur devient temporairement invulnérable.
         */
        void takeDamage();

        /**
         * @brief Fait perdre une vie au joueur.
         */
        void loseLife();

        PlayerMovingState getMovingState() const;

        void updateMovingState();

        unsigned int getDeltaSinceLastMovingStateUpdate() const;

        void updateDeltaSinceLastMovingStateUpdate(const unsigned int newDelta);

        bool isStaticHorizontally() const;
    

        /**
         * @brief Lance les tests de régression de la classe Player.
         *
         * Vérifie les postconditions du constructeur et des principales méthodes
         * de la classe, notamment la gestion du saut, du respawn, des dégâts,
         * des vies et de l'invulnérabilité temporaire.
         */
        static void testRegression();
};

#endif