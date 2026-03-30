#ifndef RECT_H
#define RECT_H

/**
 * @brief Représente un rectangle dans le plan.
 *
 * Cette structure est utilisée pour modéliser les hitboxs des entités
 * du jeu et effectuer des tests d'intersection entre rectangles.
 */
struct Rect {
    float x;      ///< Coordonnée x du coin supérieur gauche du rectangle.
    float y;      ///< Coordonnée y du coin supérieur gauche du rectangle.
    float width;  ///< Largeur du rectangle.
    float height; ///< Hauteur du rectangle.

    /**
     * @brief Construit un rectangle nul à l'origine.
     *
     * Le rectangle est initialisé en (0,0) avec une largeur
     * et une hauteur nulles.
     */
    Rect();

    /**
     * @brief Construit un rectangle à partir de ses coordonnées et dimensions.
     * @param newX Coordonnée x du coin supérieur gauche.
     * @param newY Coordonnée y du coin supérieur gauche.
     * @param newW Largeur du rectangle.
     * @param newH Hauteur du rectangle.
     */
    Rect(const float newX, const float newY, const float newW, const float newH);

    /**
     * @brief Indique si deux rectangles s'intersectent.
     *
     * Deux rectangles sont considérés en intersection s'ils se recouvrent.
     * Si leurs bords se touchent exactement sans recouvrement, la méthode renvoie false.
     *
     * @param other Rectangle à tester.
     * @return true si les deux rectangles se recouvrent, false sinon.
     */
    bool intersects(const Rect& other) const;

    /**
     * @brief Lance les tests de régression de la structure Rect.
     *
     * Vérifie les postconditions des constructeurs et de la méthode intersects.
     */
    static void testRegression();
};

#endif