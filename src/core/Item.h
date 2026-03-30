#ifndef ITEM_H
#define ITEM_H

#include "Entity.h"
#include "Constants.h"

/**
 * @brief Types d'items disponibles dans le jeu.
 */
enum class ItemType {
    Coin,       ///< Pièce : augmente le score. 
    Mushroom,   ///< Champignon : passe l'état du joueur de small à tall ou augmente le score si le joueur est déjà "tall".
    FireFlower  ///< Fleur de feu : passe l'état du joueur à fire ou augmente le score si le joueur est déjà "fire". 
};

/**
 * @brief État d'un item (présent ou déjà collecté).
 */
enum class ItemState {
    Available, ///< Item présent dans le niveau et collectable. 
    Collected  ///< Item déjà collecté (ne doit plus interagir avec le joueur ni s'afficher). 
};



/**
 * @brief Représente un item du jeu.
 *
 * Item hérite de Entity (position, vitesse, hitbox, orientation). Il stocke son type
 * et son état (disponible/collecté). La détection de collision et l'application de
 * l'effet au joueur sont gérées par le module Game.
 */
class Item : public Entity {
    private:

        ItemType type; ///< Type de l'item (Coin, Mushroom, FireFlower).
        ItemState state; ///< État courant de l'item (disponible ou collecté).

    public:
        /**
         * @brief Constructeur par défaut interdit.
         *
         * Un item doit être créé avec une position et un type.
         */
        Item() = delete;

        /**
         * @brief Construit un item à une position donnée et d'un type donné.
         * @param pos Position initiale (coordonnées monde).
         * @param t Type de l'item.
         */
        Item(const Vec2& pos, const ItemType t);

        /** @brief Destructeur par défaut. */
        ~Item() = default;

        /**
         * @brief Renvoie le type de l'item.
         * @return Type de l'item.
         */
        ItemType getType() const;

        /**
         * @brief Indique si l'item est encore disponible (non collecté).
         * @return true si l'item est disponible, false s'il est collecté.
         */
        bool isAvailable() const;

        /**
         * @brief Marque l'item comme collecté.
         *
         * Typiquement appelée par Game lors d'une collision joueur/item.
         */
        void collect();

        /**
         * @brief Lance les tests de régression de la classe Item.
         *
         * Vérifie les postconditions du constructeur et de la méthode collect,
         * notamment l'initialisation correcte des attributs observables
         * (position, vitesse, direction, hitbox, type, disponibilité)
         * et la cohérence de l'état après collecte.
         */
        void static testRegression(); 
};

#endif 