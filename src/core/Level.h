#ifndef LEVEL_H
#define LEVEL_H

#include <vector>
#include <string>
#include "Vec2.h"
#include "Enemy.h"
#include "Item.h"
#include "MysteryTile.h"
#include "MovingPlatform.h"

/**
 * @brief Types de tuiles composant la carte du niveau.
 */
enum class TileType {
    Empty,     ///< Case vide, sans collision.
    Ground, 
    Mystery,
    Unbreakable,     ///< Bloc solide, non traversable.
    Breakable, ///< Bloc cassable.
    Pipe       ///< Tuyau, considéré comme solide.
};

/**
 * @brief Représente un niveau du jeu.
 *
 * Un niveau contient :
 * - un identifiant,
 * - des dimensions (largeur et hauteur),
 * - une tilemap courante décrivant l'état actuel du décor,
 * - une copie de la tilemap initiale permettant une réinitialisation,
 * - une position de départ pour le joueur,
 * - une position de fin,
 * - les entités initiales présentes dans le niveau
 *   (ennemis, items et plateformes mobiles).
 *
 * Le niveau est construit à partir d’un fichier texte décrivant
 * la carte et les différentes entités à placer.
 */
class Level {

    private:

        unsigned int idLevel; ///< Identifiant du niveau.
        unsigned int levelWidth; ///< Largeur du niveau, en nombre de tuiles.
        unsigned int levelHeight; ///< Hauteur du niveau, en nombre de tuiles.
        std::vector<TileType> initialTileMap; ///< Copie de la tilemap initiale, utilisée pour réinitialiser le niveau.
        std::vector<TileType> tileMap; ///< Tilemap courante du niveau.
        Vec2 spawnPosition; ///< Position initiale du joueur dans le monde.
        Vec2 endPosition; ///< Position de fin du niveau dans le monde.
        std::vector<Enemy> initialEnemies; ///< Ensemble des ennemis présents au chargement du niveau.
        std::vector<Item> initialItems; ///< Ensemble des items présents au chargement du niveau.
        std::vector<MovingPlatform> initialPlatforms; ///< Ensemble des plateformes mobiles présentes au chargement du niveau.
        std::vector<MysteryTile> initalMysteryTiles;

    public:

        /**
         * @brief Constructeur par défaut interdit.
         *
         * Un niveau doit obligatoirement être créé à partir d’un fichier.
         */
        Level() = delete;

        /**
         * @brief Construit un niveau à partir d’un fichier texte.
         *
         * Le fichier doit contenir :
         * - l’identifiant du niveau,
         * - ses dimensions,
         * - puis la carte décrite ligne par ligne.
         *
         * @param filePath Chemin du fichier décrivant le niveau.
         */
        Level(const std::string& filePath);

        /** @brief Destructeur par défaut. */
        ~Level() = default;

        /**
         * @brief Renvoie la largeur du niveau.
         * @return Largeur du niveau, en nombre de tuiles.
         */
        unsigned int getWidth() const;

        /**
         * @brief Renvoie la hauteur du niveau.
         * @return Hauteur du niveau, en nombre de tuiles.
         */
        unsigned int getHeight() const;

        /**
         * @brief Renvoie l’identifiant du niveau.
         * @return Identifiant du niveau.
         */
        unsigned int getId() const;

        /**
         * @brief Renvoie la tilemap courante du niveau.
         * @return Référence constante vers le vecteur de tuiles courant.
         */
        const std::vector<TileType>& getTileMap() const;

        /**
         * @brief Renvoie les ennemis initiaux du niveau.
         * @return Référence constante vers le vecteur des ennemis initiaux.
         */
        const std::vector<Enemy>& getInitialEnemies() const;

        /**
         * @brief Renvoie les items initiaux du niveau.
         * @return Référence constante vers le vecteur des items initiaux.
         */
        const std::vector<Item>& getInitialItems() const;

        /**
         * @brief Renvoie les plateformes mobiles initiales du niveau.
         * @return Référence constante vers le vecteur des plateformes mobiles initiales.
         */
        const std::vector<MovingPlatform>& getInitialPlatforms() const;

        const std::vector<MysteryTile>& getInitalMysteryTiles() const;

        /**
         * @brief Renvoie la position de fin du niveau.
         * @return Position de fin dans le monde.
         */
        Vec2 getEndPosition() const;

        /**
         * @brief Renvoie la tuile située à des coordonnées données dans la grille.
         *
         * Les coordonnées sont exprimées en indices de grille
         * et non en coordonnées monde.
         *
         * @param x Coordonnée horizontale dans la grille.
         * @param y Coordonnée verticale dans la grille.
         * @return Type de la tuile située à la position (x, y).
         */
        TileType getTile(unsigned int x, unsigned int y) const;

        /**
         * @brief Modifie le type d'une tuile dans la tilemap courante.
         *
         * Cette méthode n'affecte pas la tilemap initiale.
         *
         * @param x Coordonnée horizontale dans la grille.
         * @param y Coordonnée verticale dans la grille.
         * @param type Nouveau type de la tuile.
         */
        void setTile(const unsigned int x, const unsigned int y, const TileType type);

        /**
         * @brief Indique si une case de la grille est solide.
         *
         * Une case est considérée comme solide si elle contient une tuile
         * de type Solid, Breakable ou Pipe.
         *
         * Si les coordonnées sont hors des limites de la grille,
         * la méthode renvoie false.
         *
         * @param x Coordonnée horizontale dans la grille.
         * @param y Coordonnée verticale dans la grille.
         * @return true si la case est solide, false sinon.
         */
        bool isSolid(int x, int y) const;

        /**
         * @brief Renvoie la position de départ du joueur.
         * @return Position initiale du joueur dans le monde.
         */
        Vec2 getSpawnPosition() const;

        /**
         * @brief Réinitialise la tilemap courante à son état initial.
         *
         * Cette méthode restaure la carte telle qu’elle était
         * lors du chargement du niveau.
         */
        void resetTileMap();

        /**
         * @brief Lance les tests de régression de la classe Level.
         *
         * Vérifie les postconditions du constructeur et des principales
         * méthodes publiques de la classe :
         * - lecture correcte des dimensions et de l’identifiant,
         * - contenu correct de la tilemap,
         * - positions de spawn et de fin,
         * - contenu des vecteurs d’entités initiales,
         * - comportement de isSolid,
         * - modification d’une tuile avec setTile,
         * - restauration de la carte avec resetTileMap.
         *
         * @param filePath Chemin du fichier de niveau utilisé pour les tests.
         */
        static void testRegression(const std::string& filePath);
};

#endif