#ifndef USER_INPUT_H
#define USER_INPUT_H

/**
 * @brief Représente l'état des commandes du joueur pour une frame.
 *
 * Cette structure regroupe les différentes actions possibles
 * (déplacement horizontal, saut, tir) sous forme de booléens.
 * Elle est utilisée par Game pour mettre à jour le joueur
 * en fonction des entrées clavier.
 */
struct UserInput {
    bool left;  ///< true si la commande gauche est activée.
    bool right; ///< true si la commande droite est activée.
    bool jump;  ///< true si la commande de saut est activée.
    bool shoot; ///< true si la commande de tir est activée.

    /**
     * @brief Construit une entrée utilisateur neutre.
     *
     * Toutes les commandes sont initialisées à false.
     *
     * @post left == false
     * @post right == false
     * @post jump == false
     * @post shoot == false
     */
    UserInput() : left(false), right(false), jump(false), shoot(false) {}
};

#endif