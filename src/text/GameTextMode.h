#ifndef GAME_TEXT_MODE_H
#define GAME_TEXT_MODE_H

#include <string>

#include "../core/Game.h"
#include "../core/UserInput.h"

/**
 * @brief Gère l'affichage et les interactions en mode texte.
 *
 * GameTextMode permet de jouer à une partie via la console.
 * Cette classe :
 * - lit les commandes clavier saisies par l'utilisateur,
 * - affiche les menus et les écrans de fin,
 * - affiche l'état courant du niveau sous forme textuelle,
 * - exécute la boucle principale de jeu en mode texte.
 */
class GameTextMode {

    private:

        Game* game; ///< Pointeur vers la partie actuellement manipulée.
        bool running; ///< Indique si la boucle de jeu texte est en cours d'exécution.

    public:

        /**
         * @brief Construit une interface en mode texte.
         *
         * L'objet est initialisé sans partie associée et avec un état d'exécution actif.
         */
        GameTextMode();

        /** @brief Destructeur par défaut. */
        ~GameTextMode() = default;

        /**
         * @brief Indique si la partie est en cours. 
         * 
         * @return true si la partie est en cours (running), false sinon.
         */
        bool isRunning() const;

        /**
         * @brief Associe une partie à l'interface texte.
         * @param g Partie à manipuler.
         */
        void setGame(Game& g);

        /**
         * @brief Modifie l'état d'exécution de la boucle texte.
         * @param newStatus Nouvel état d'exécution.
         */
        void setRunningStatus(const bool newStatus);

        /**
         * @brief Décode une commande texte utilisateur en entrée de jeu.
         *
         * Cette méthode traduit une chaîne de caractères en structure UserInput
         * et indique éventuellement si l'utilisateur souhaite quitter.
         *
         * @param command Commande saisie par l'utilisateur.
         * @param input Structure d'entrée à remplir.
         * @param shouldQuit Vaut true si la commande correspond à une demande de quitter.
         * @return true si la commande est valide, false sinon.
         */
        bool decodeCommand(const std::string& command, UserInput& input, bool& shouldQuit) const;

        /**
         * @brief Décode le choix de l'utilisateur après une fin de partie.
         *
         * @param choice Caractère saisi par l'utilisateur.
         * @param replay Vaut true si l'utilisateur souhaite rejouer, false sinon.
         * @return true si le choix est valide, false sinon.
         */
        bool decodeReplayChoice(char choice, bool& replay) const;

        /**
         * @brief Indique si un identifiant de niveau est disponible.
         *
         * @param level Identifiant du niveau à tester.
         * @return true si le niveau existe dans la liste des niveaux disponibles, false sinon.
         */
        bool isValidLevel(unsigned int level) const;

        /**
         * @brief Lit une commande utilisateur depuis l'entrée standard.
         *
         * Les commandes permettent de déplacer le joueur, de sauter,
         * de combiner déplacement et saut, ou de quitter.
         *
         * @return Structure UserInput correspondant à la commande saisie.
         */
        UserInput readInput();

        /**
         * @brief Affiche le menu de sélection du niveau.
         * @return Identifiant du niveau choisi.
         */
        unsigned int displayMenu();

        /**
         * @brief Affiche l'état courant de la partie dans la console.
         *
         * Cette méthode affiche la carte, les entités présentes,
         * ainsi que différentes informations de jeu
         * (niveau, score, état du joueur, timer, vies).
         */
        void displayGame();

        /**
         * @brief Affiche l'écran de défaite.
         */
        void displayLoseScreen();

        /**
         * @brief Affiche l'écran de victoire.
         */
        void displayWinScreen();

        /**
         * @brief Exécute la boucle principale du mode texte.
         *
         * Cette méthode gère l'affichage, la lecture des entrées,
         * les mises à jour successives du jeu et la détection
         * des conditions de fin de partie.
         */
        void run_loop();

        /**
         * @brief Demande à l'utilisateur s'il souhaite rejouer.
         * @return true si l'utilisateur souhaite rejouer, false sinon.
         */
        bool askReplay();
        
        /**
         * @brief Redimensionne la fenêtre du terminal.
         * @param cols Nombre de colonnes souhaité.
         * @param rows Nombre de lignes souhaité.
         */
        void resizeTerminal(const unsigned int cols, const unsigned int rows);

        /**
         * @brief Lance les tests de régression de la classe GameTextMode.
         *
         * Vérifie les postconditions du constructeur et des méthodes
         * utilitaires de décodage et de validation utilisées
         * par le mode texte.
         */
        static void testRegression();
};

#endif