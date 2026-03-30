#ifndef VEC2_H
#define VEC2_H

/**
 * @brief Représente un vecteur 2D (x, y).
 *
 * Cette structure est utilisée dans tout le projet pour stocker
 * des positions et des vitesses.
 */
struct Vec2 {

    float x; ///< Composante horizontale du vecteur.
    float y; ///< Composante verticale du vecteur.

    /**
     * @brief Construit un vecteur nul.
     *
     * Initialise les deux composantes à 0.
     *
     * @post x == 0.f
     * @post y == 0.f
     */
    Vec2();

    /**
     * @brief Construit un vecteur à partir de deux composantes.
     *
     * @param newX Valeur de la composante horizontale.
     * @param newY Valeur de la composante verticale.
     *
     * @post x == newX
     * @post y == newY
     */
    Vec2(const float newX, const float newY);
    
    /**
     * @brief Teste l'égalité entre deux vecteurs.
     *
     * @param otherVec Vecteur à comparer.
     * @return true si les deux composantes sont égales, false sinon.
     */
    bool operator==(const Vec2& otherVec) const;

    /**
     * @brief Ajoute un vecteur au vecteur courant.
     *
     * @param otherVec Vecteur à ajouter.
     * @return Référence vers le vecteur courant après modification.
     *
     * @post x == ancienne_valeur_x + otherVec.x
     * @post y == ancienne_valeur_y + otherVec.y
     */
    Vec2& operator+=(const Vec2& otherVec);

    /**
     * @brief Calcule la distance euclidienne entre deux vecteurs.
     *
     * Cette méthode est utile pour mesurer la distance entre deux positions
     * dans le plan.
     *
     * @param otherVec Vecteur cible.
     * @return Distance entre le vecteur courant et otherVec.
     */

    /**
     * @brief Lance les tests de régression de la structure Vec2.
     *
     * Vérifie les postconditions des constructeurs, de l'opérateur d'égalité,
     * de l'opérateur d'addition avec affectation et de la méthode distance.
     */
    static void testRegression();
};

#endif