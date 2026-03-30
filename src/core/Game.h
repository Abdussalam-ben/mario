#ifndef GAME_H
#define GAME_H

#include <string>
#include <vector>

#include "Constants.h"
#include "FireBall.h"
#include "Level.h"
#include "Player.h"
#include "UserInput.h"

/**
 * @brief États globaux possibles d'une partie.
 */
enum class GameStatus {
    running,     ///< La partie est en cours.
    win,         ///< Le joueur a atteint la fin du niveau.
    loseByTimer, ///< Le temps est écoulé.
    loseByLives  ///< Le joueur n'a plus de vies.
};

/**
 * @brief Gère une partie en cours.
 *
 * Game référence un niveau et un joueur, puis stocke l'état dynamique
 * de la partie :
 * - les ennemis restants,
 * - les items restants,
 * - les plateformes mobiles,
 * - les boules de feu actives,
 * - le timer,
 * - le score courant,
 * - le meilleur score,
 * - l'état global de la partie.
 *
 * Cette classe est responsable des mises à jour de gameplay :
 * déplacements, collisions, collecte d'items, gestion du temps,
 * conditions de victoire/défaite et réinitialisation.
 */
class Game {

    private:

        Level& level; ///< Référence vers le niveau de la partie.
        Player& player; ///< Référence vers le joueur de la partie.

        std::vector<Enemy> enemies; ///< Ensemble courant des ennemis.
        std::vector<Item> items; ///< Ensemble courant des items.
        std::vector<MovingPlatform> platforms; ///< Ensemble courant des plateformes mobiles.
        std::vector<FireBall> fireballs; ///< Ensemble courant des boules de feu actives.
        std::vector<MysteryTile> mysteryTiles;

        float timer; ///< Temps restant avant défaite.
        unsigned int currentScore; ///< Score courant de la partie.
        unsigned int bestScore; ///< Meilleur score enregistré pour ce niveau.
        GameStatus status; ///< État global courant de la partie.

    public:

        /**
         * @brief Constructeur par défaut interdit.
         *
         * Une partie doit être créée à partir d'un niveau et d'un joueur existants.
         */
        Game() = delete;

        /**
         * @brief Construit une partie à partir d'un niveau et d'un joueur.
         * @param l Niveau utilisé pour la partie.
         * @param p Joueur utilisé pour la partie.
         */
        Game(Level & l, Player & p);

        /** @brief Destructeur par défaut. */
        ~Game() = default;

        /**
         * @brief Renvoie le niveau associé à la partie.
         * @return Référence constante vers le niveau.
         */
        const Level & getLevel() const;

        /**
         * @brief Renvoie le joueur associé à la partie.
         * @return Référence constante vers le joueur.
         */
        const Player & getPlayer() const;

        /**
         * @brief Renvoie le joueur associé à la partie.
         * @return Référence vers le joueur.
         */
        Player & getPlayer();

        /**
         * @brief Renvoie les ennemis courants.
         * @return Référence constante vers le vecteur d'ennemis.
         */
        const std::vector<Enemy> & getEnemies() const;

        /**
         * @brief Renvoie les items courants.
         * @return Référence constante vers le vecteur d'items.
         */
        const std::vector<Item> & getItems() const;

        /**
         * @brief Renvoie les plateformes mobiles courantes.
         * @return Référence constante vers le vecteur de plateformes.
         */
        const std::vector<MovingPlatform> & getPlatforms() const;

        /**
         * @brief Renvoie les boules de feu courantes.
         * @return Référence constante vers le vecteur de boules de feu.
         */
        const std::vector<FireBall> & getFireBalls() const;

        const std::vector<MysteryTile> & getMysteryTiles() const;

        std::vector<Enemy> & getEnemies();
        std::vector<MysteryTile> & getMysteryTiles();
        std::vector<Item> & getItems();

        /**
         * @brief Renvoie le temps restant.
         * @return Valeur courante du timer.
         */
        float getTimer() const;

        /**
         * @brief Réinitialise le timer à sa valeur initiale.
         */
        void resetTimer();

        /**
         * @brief Indique si le joueur a perdu une vie par rapport à une ancienne valeur.
         * @param oldLives Ancien nombre de vies du joueur.
         * @return true si le nombre de vies courant est plus faible, false sinon.
         */
        bool hasLostLife(const unsigned int oldLives) const;

        /**
         * @brief Renvoie l'état global courant de la partie.
         * @return État de la partie.
         */
        GameStatus getGameStatus() const;

        /**
         * @brief Renvoie une référence vers l'état global courant de la partie.
         * @return Référence vers l'état de la partie.
         */
        GameStatus& getGameStatus();

        /**
         * @brief Renvoie le meilleur score enregistré pour ce niveau.
         * @return Meilleur score.
         */
        unsigned int getBestScore() const;

        /**
         * @brief Renvoie le score courant de la partie.
         * @return Score courant.
         */
        unsigned int getCurrentScore() const;

        /**
         * @brief Met à jour le score courant.
         * @param addedScore Nombre de points à ajouter.
         */
        void updateCurrentScore(const unsigned int addedScore);

        /**
         * @brief Charge le meilleur score associé à un niveau.
         * @param idLevel Identifiant du niveau.
         */
        void loadBestScore(const unsigned int idLevel);

        /**
         * @brief Sauvegarde le meilleur score si le score courant est supérieur.
         * @param idLevel Identifiant du niveau.
         * @return true si le meilleur score a été modifié, false sinon.
         */
        bool saveBestScore(const unsigned int idLevel);

        /**
         * @brief Met à jour le timer de la partie.
         * @param dt Temps écoulé depuis la dernière mise à jour.
         */
        void updateTimer(const float dt);

        /**
         * @brief Met à jour le joueur selon le temps écoulé et les entrées utilisateur.
         * @param dt Temps écoulé depuis la dernière mise à jour.
         * @param input Entrées utilisateur de la frame courante.
         */
        void updatePlayer(const float dt, const UserInput input);

        /**
         * @brief Met à jour l'ensemble des ennemis.
         * @param dt Temps écoulé depuis la dernière mise à jour.
         */
        void updateEnemies(const float dt);

        /**
         * @brief Met à jour les items et gère leur collecte par le joueur.
         */
        void updateItems();

        void updateMysteryTiles();

        // void updateFireBalls(const float dt);
        // void updatePlatforms(const float dt);


        void activateMysteryBox(int tx, int ty);

        /**
         * @brief Gère les collisions entre le joueur et les ennemis.
         */
        void handleCollisionsPlayerEnemies();

        /**
         * @brief Vérifie les conditions de fin de partie.
         * @return L'état de partie correspondant à la situation courante.
         */
        GameStatus checkEndConditions() const;

        /**
         * @brief Réinitialise la partie à son état initial.
         *
         * Cette méthode restaure :
         * - les ennemis,
         * - les items,
         * - les plateformes,
         * - la tilemap du niveau,
         * - le timer,
         * - la position et l'état du joueur.
         */
        void resetGame();

        /**
         * @brief Lance les tests de régression de la classe Game.
         * @param filePath Chemin du fichier de niveau utilisé pour les tests.
         */
        static void testRegression(const std::string& filePath);

        // void updateFireBalls(const float dt); A COMPLETER
        // void updatePlatforms(const float dt);
};

#endif