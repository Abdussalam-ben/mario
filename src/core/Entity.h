#ifndef ENTITY_H
#define ENTITY_H

#include "Vec2.h"
#include "Rect.h"

/**
 * @brief Direction horizontale d'une entité.
 */
enum class Facing {
    left,  ///< Entité orientée vers la gauche.
    right  ///< Entité orientée vers la droite.
};

/**
 * @brief Classe générique représentant une entité du jeu.
 *
 * Entity stocke les propriétés communes aux objets dynamiques du jeu :
 * leur position, leur vitesse, leurs dimensions (utilisées notamment pour la hitbox)
 * et leur orientation horizontale.
 *
 * Cette classe sert de base à plusieurs entités spécialisées du jeu
 * (joueur, ennemis, projectiles, items, plateformes mobiles, etc.).
 */
class Entity {

    protected:
        Vec2 position;   ///< Position de l'entité dans le monde.
        Vec2 velocity;   ///< Vitesse de l'entité.
        float width;     ///< Largeur de l'entité.
        float height;    ///< Hauteur de l'entité.
        Facing facing;   ///< Orientation horizontale de l'entité.

    public:
        /**
         * @brief Construit une entité par défaut.
         *
         * L'entité est initialisée à la position (0,0), avec une vitesse nulle,
         * des dimensions nulles et une orientation vers la droite.
         */
        Entity();

        /** @brief Destructeur de la classe Entity. */
        ~Entity();

        /**
         * @brief Renvoie la position de l'entité.
         * @return Position courante de l'entité.
         */
        Vec2 getPosition() const;

        /**
         * @brief Renvoie la vitesse de l'entité.
         * @return Vitesse courante de l'entité.
         */
        Vec2 getVelocity() const;

        /**
         * @brief Renvoie la hitbox de l'entité.
         * @return Rectangle représentant la hitbox courante.
         */
        Rect getHitbox() const;

        /**
         * @brief Renvoie l'orientation horizontale de l'entité.
         * @return Direction courante de l'entité.
         */
        Facing getDir() const;

        /**
         * @brief Ajoute un vecteur à la vitesse courante de l'entité.
         * @param vel Vecteur de vitesse à ajouter.
         */
        void updateVelocity(const Vec2 & vel);

        /**
         * @brief Modifie l'orientation horizontale de l'entité.
         * @param dir Nouvelle direction.
         */
        void setDirection(const Facing dir);

        /**
         * @brief Modifie la position de l'entité.
         * @param pos Nouvelle position.
         */
        void setPosition(const Vec2 & pos);

        /**
         * @brief Remplace la vitesse de l'entité.
         * @param vel Nouvelle vitesse.
         */
        void setVelocity(const Vec2 & vel);

        /**
         * @brief Lance les tests de régression de la classe Entity.
         *
         * Vérifie les postconditions du constructeur par défaut et des méthodes
         * setPosition, setVelocity, updateVelocity et setDirection.
         */
        static void testRegression();
    };

#endif