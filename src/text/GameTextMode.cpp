#include "GameTextMode.h"
#include <iostream>
#include <algorithm>
#include <limits>
#include <cassert>

using namespace std;

GameTextMode::GameTextMode() : game(nullptr), running(true) {}


void GameTextMode::setGame(Game & g) {
    game = &g;
}

bool GameTextMode::isRunning() const{
    return running;
}

void GameTextMode::setRunningStatus(const bool newStatus) {
    running = newStatus;
}

bool GameTextMode::decodeCommand(const string& command, UserInput& input, bool& quit) const {
    input.left = false;
    input.right = false;
    input.jump = false;
    input.shoot = false;
    quit = false;

    if (command == "q") {
        input.left = true;
    }
    else if (command == "d") {
        input.right = true;
    }
    else if (command == "z") {
        input.jump = true;
    }
    else if (command == "qz" || command == "zq") {
        input.left = true;
        input.jump = true;
    }
    else if (command == "dz" || command == "zd") {
        input.right = true;
        input.jump = true;
    }
    else if (command == "n") {
        // commande neutre : ne fait rien mais est valide.
    }
    else if (command == "e") {
        quit = true;
    }
    else {
        return false;
    }

    return true;
}

UserInput GameTextMode::readInput() {
    UserInput input;
    bool validInput = false;
    string command;

    do {
        cout << "Votre commande (q : gauche, d : droite, z : saut, qz/zq : gauche + saut, dz/zd : droite + saut, n : aucune, e : quitter) : ";
        cin >> ws;
        getline(cin, command);

        bool quit = false;
        validInput = decodeCommand(command, input, quit);

        if (quit) { // cas où le joueur a entré 'e'
            running = false;
        }

        if (!validInput) {
            cout << "Commande invalide." << endl;
        }

    } while (!validInput);

    return input;
}

bool GameTextMode::decodeReplayChoice(char choice, bool& replay) const {
    if (choice == 'y') {
        replay = true;
        return true;
    }
    if (choice == 'n') {
        replay = false;
        return true;
    }
    return false;
}

bool GameTextMode::isValidLevel(unsigned int level) const {
    return find(AVAILABLE_LEVELS.begin(), AVAILABLE_LEVELS.end(), level) != AVAILABLE_LEVELS.end();
}

unsigned int GameTextMode::displayMenu(){
    
    assert(!AVAILABLE_LEVELS.empty());

    system("clear");

    for (unsigned i = 0; i<50; i++)
        cout << "-";

    cout << endl;
    cout << "SuperMario++ - Menu" << endl;


    unsigned int chosenLevel = 0;
    bool validLevel = false;

   
    do {
        cout << "Sélectionnez un niveau disponible (";
        for (unsigned int i = 0; i<AVAILABLE_LEVELS.size() - 1; i++) // affiche les niveaux disponibles 
            cout << AVAILABLE_LEVELS[i]<< "|";

        cout << AVAILABLE_LEVELS[AVAILABLE_LEVELS.size() - 1] << ") : ";
        cin >> chosenLevel;

        if (cin.fail()) {
            cin.clear(); // reset l'état du flux qui était en erreur. 
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // effacer le contenu du buffer
            cout << "Entrée invalide (nombre attendu)." << endl;
            validLevel = false;
            continue;
        }

        validLevel = isValidLevel(chosenLevel);

        if (!validLevel)
            cout << "Ce niveau n'existe pas." << endl;

    } while (!validLevel);

    return chosenLevel;

}

void GameTextMode::displayGame(){

    assert(game != nullptr);

    

    // 1) On reconstitue le tableau de tuiles + entités pour l'afficher ensuite

    const Level & lvl = game->getLevel();
    float x_position, y_position; // coordonnées en pixel
    unsigned int index_x, index_y; // coordonnées en indice tableau
    const unsigned int levelWidth = lvl.getWidth(); // largeur du niveau en nb de tuiles 
    const unsigned int levelHeight = lvl.getHeight(); // hauteur du niveau en nb de tuiles 


    vector<char> renderGrid;
    const vector<TileType> & tiles = lvl.getTileMap();
    vector<TileType>::const_iterator it;

    for (it = tiles.begin(); it != tiles.end() ; it++){ // on reconstitue d'abord le tableau de tuiles puis on superpose/remplace par les entités si besoin

        TileType tileType = *it;

        switch(tileType){
            case TileType::Empty:
                renderGrid.push_back(' ');
                break;

            case TileType::Ground:
                renderGrid.push_back('#');
                break;

            case TileType::Mystery:
                renderGrid.push_back('?');
                break;

            case TileType::Breakable:
                renderGrid.push_back('B');
                break;

            case TileType::Unbreakable:
                renderGrid.push_back('U');
                break;

            case TileType::Pipe :
                renderGrid.push_back('T');
                break;

            default :
                break;
        }
    }

    // 2 ) on place le drapeau de fin 

    Vec2 endPosition = lvl.getEndPosition();
    x_position = endPosition.x;
    y_position = endPosition.y;

    index_x = static_cast<unsigned int>(x_position / TILE_SIZE);
    index_y = static_cast<unsigned int>(y_position / TILE_SIZE);

    if (index_x < levelWidth && index_y < levelHeight)
        renderGrid[index_y * levelWidth + index_x] = 'E';



    // 3) on place les ennemis 

    const vector<Enemy> & enemies = game->getEnemies();
    vector<Enemy>::const_iterator it_enemies;

    for (it_enemies = enemies.begin() ; it_enemies != enemies.end() ; it_enemies++){
        const Enemy & enemy = *it_enemies;

        if (!enemy.isAlive()) continue;

        Vec2 enemyPos = enemy.getPosition();
        x_position = enemyPos.x;
        y_position = enemyPos.y;
        index_x = static_cast<unsigned int>(x_position / TILE_SIZE);
        index_y = static_cast<unsigned int>(y_position / TILE_SIZE);

        if (index_x < levelWidth && index_y < levelHeight)
            enemy.getType() == EnemyType::Goomba ? renderGrid[index_y * levelWidth + index_x] = 'G' : renderGrid[index_y * levelWidth + index_x] = 'K';

    }

    // 4) on place les items

    const vector<Item> & items = game->getItems();
    vector<Item>::const_iterator it_items;

    for (it_items = items.begin() ; it_items != items.end() ; it_items++){
        const Item & item = *it_items;

        if (!item.isAvailable()) continue;

        Vec2 itemPos = item.getPosition();
        x_position = itemPos.x;
        y_position = itemPos.y;
        index_x = static_cast<unsigned int>(x_position / TILE_SIZE);
        index_y = static_cast<unsigned int>(y_position / TILE_SIZE);

        if (index_x < levelWidth && index_y < levelHeight)
            switch(item.getType()){

                case ItemType::Coin : 
                    renderGrid[index_y * levelWidth + index_x] = 'C';
                    break;

                case ItemType::Mushroom : 
                    renderGrid[index_y * levelWidth + index_x] = 'M';
                    break;

                case ItemType::FireFlower : 
                    renderGrid[index_y * levelWidth + index_x] = 'L';
                    break;

                default : 
                    break;
            }

    }

    //5 on place le joueur
    Vec2 playerPos = game->getPlayer().getPosition();

    x_position = playerPos.x;
    y_position = playerPos.y;
    index_x = static_cast<unsigned int>(x_position / TILE_SIZE);
    index_y = static_cast<unsigned int>(y_position / TILE_SIZE);

    if (index_x < levelWidth && index_y < levelHeight){
        renderGrid[index_y * levelWidth+ index_x] = 'P';
    }



    // 4) partie affichage



    system("clear"); // efface la console
    resizeTerminal(NB_COLS_TERMINAL, NB_ROWS_TERMINAL); // redimensionnement du terminal 


     // affichage des param de la partie (id, bestScore, currentScore, timer, lives)
    unsigned int levelId = game->getLevel().getId();
    unsigned int bestScore = game->getBestScore();
    unsigned int currentScore = game->getCurrentScore();
    unsigned int timer = static_cast<int>(game->getTimer());
    unsigned int playerLives = game->getPlayer().getLives();
    
    for (unsigned int i = 0; i<levelWidth; i++){cout << "-";}
    cout << endl;

    cout << "Super Mario : niveau " << levelId << endl;

    // affichage du score courant / meilleur score

    cout << "Meilleur score : " << bestScore << " | Score actuel : " << currentScore << endl;

    // affichage de l'état du joueur

    cout << "Etat du joueur : ";

    PlayerState status = game->getPlayer().getState();

    switch(status){
        case PlayerState::small : 
            cout << "Petit Mario";
            break;
        
        case PlayerState::tall : 
            cout << "Grand Mario";
            break;

        case PlayerState::fire : 
            cout << "Mario de feu";
            break;

        default : 
            break;
    }

    cout << endl;

    // affichage du timer 

    cout << "Timer : " << timer << endl;

    // affichage du nombre de vies restantes

    cout << "Nombre de vies : " << playerLives << endl;

    for (unsigned int i = 0; i<levelWidth; i++){cout << "-";}


    
    for (unsigned int y = 0; y < levelHeight; y++) {
        for (unsigned int x = 0; x < levelWidth; x++) {
            cout << renderGrid[y * levelWidth + x];
        }
        cout << '\n';
    }
    

}

void GameTextMode::displayLoseScreen(){

    assert(game != nullptr);
    //cout << "[DEBUG] : on rentre bien dans la focntion d'écran de fin - défaite." << endl;
    unsigned int levelId = game->getLevel().getId();
    GameStatus status = game->getGameStatus();

    system("clear");
    resizeTerminal(NB_COLS_TERMINAL, NB_ROWS_TERMINAL); // resize terminal
    for (unsigned i = 0; i<50; i++){cout << "-";}
    cout << endl;

    if (status == GameStatus::loseByLives)
        cout << "Niveau " << levelId <<" - VOUS AVEZ PERDU : votre joueur n'a plus de vie." << endl;

    else if (status == GameStatus::loseByTimer)
        cout << "Niveau " << levelId <<" - VOUS AVEZ PERDU : le temps est échu." << endl; 
        
}

void GameTextMode::displayWinScreen(){

    assert(game != nullptr);

    Level lvl = game->getLevel();
    unsigned int levelId = game->getLevel().getId();
    unsigned int bestScore = game->getBestScore();
    unsigned int currentScore = game->getCurrentScore();
    
    system("clear");
    resizeTerminal(NB_COLS_TERMINAL, NB_ROWS_TERMINAL); // resize terminal
    for (unsigned i = 0; i<50; i++){cout << "-";}
    cout << endl;

    cout << "Niveau " << levelId <<" - VOUS AVEZ GAGNÉ : FÉLICITATIONS." << endl;
    cout << "Votre score : " << currentScore << " points." << endl;
    if (currentScore > bestScore){
        cout << "Vous avez battu le meilleur score ! " << endl;
    }

    for (unsigned i = 0; i<50; i++){cout << "-";}
    cout << endl;
    

}


void GameTextMode::run_loop(){

    assert(game != nullptr);
    assert(STEPS_PER_INPUT > 0);
    assert(FRAME_TIME > 0.f);
    
    GameStatus & status = game->getGameStatus(); // on récupère le statut courant de la partie

    while(running){

        UserInput input;


        displayGame();
        input = readInput();
        if(!running) {
            break; // pour le cas où l'utilisateur a saisi la commande pour quitter le jeu, on ne veut pas résoudre l'itération en cours, on s'arrête tout de suite. 
        }

        for (int i = 0; i < STEPS_PER_INPUT; i++) {
            game->updatePlayer(FRAME_TIME, input);
            game->updateEnemies(FRAME_TIME);
            game->updateItems();
            game->handleCollisionsPlayerEnemies();
            game->updateTimer(1.f/(float)STEPS_PER_INPUT);

            input.jump = false; // Le saut doit être traité comme une impulsion ponctuelle : on conserve left/right sur tous les sous-steps,
                                // mais on consomme jump après le premier pour éviter qu'un seul appui relance un saut dès le retour au sol.

        }

        // check des conditions de fin de la partie

        status = game->checkEndConditions();

        
        // A) si le joueur a perdu, on affiche l'écran de fin - version défaite 
        if (status == GameStatus::loseByLives || status == GameStatus::loseByTimer){
            running = false;
            displayLoseScreen();
        }

        // B) si le joueur a gagné, on affiche l'écran de fin - version victoire 
        else if (status == GameStatus::win){
            running = false;
            game->updateCurrentScore(static_cast<unsigned int>(game->getTimer())); // maj du score -> bonus de fin on ajoute le temps restant. 
            //cout << "[DEBUG] - CURRENT SCORE = " << game->getCurrentScore() << endl;
            displayWinScreen();
            game->saveBestScore(game->getLevel().getId()); // si le score courant est supérieur au meilleur score on le sauvegarde dans le fichier.
        }

        // sinon on ne fait rien, GameStatus reste à running donc on fait un nouveau tour de boucle. 


    }

}


bool GameTextMode::askReplay(){

    bool validInput = false;
    bool replay = false;
    char choice;
   
    do {
        cout << "Fin de partie : voulez-vous rejouer ? [y|n]";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            validInput = false;
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // vide le buffer (entrée )

        validInput = decodeReplayChoice(choice, replay);

        if (!validInput)
            cout << "Cette commande n'est pas valide : entrez 'y' pour rejouer, 'n' pour quitter." << endl;

        
    } while (!validInput);

    return replay;

}

void GameTextMode::resizeTerminal(const unsigned int cols, const unsigned int rows) {
    cout << "\x1B[8;" << rows << ";" << cols << "t"; // séquence ANSI (escape code) permettant de redimensionner un terminal.
}

void GameTextMode::testRegression() {
    cout << "[DEBUT] - Test de regression classe GameTextMode" << endl;

    // =========================================================
    // TEST 1 : constructeur
    // Postconditions attendues :
    // - game vaut nullptr
    // - running vaut true
    // =========================================================
    {
        GameTextMode textMode;

        assert(textMode.game == nullptr);
        assert(textMode.running == true);

        cout << "[TEST 1] - Aucune erreur detectee lors de l'appel au constructeur de GameTextMode." << endl;
    }

    // =========================================================
    // TEST 2 : setGame()
    // Postconditions attendues :
    // - le pointeur game référence bien l'objet Game passé en paramètre
    // =========================================================
    {
        Level level("assets/levels/level0.txt");
        Player player(level.getSpawnPosition());
        Game game(level, player);
        GameTextMode textMode;

        textMode.setGame(game);

        assert(textMode.game == &game);

        cout << "[TEST 2] - Aucune erreur detectee lors de l'appel a setGame()." << endl;
    }

    // =========================================================
    // TEST 3 : setRunningStatus()
    // Postconditions attendues :
    // - running prend bien la valeur passée en paramètre
    // =========================================================
    {
        GameTextMode textMode;

        textMode.setRunningStatus(false);
        assert(textMode.running == false);

        textMode.setRunningStatus(true);
        assert(textMode.running == true);

        cout << "[TEST 3] - Aucune erreur detectee lors de l'appel a setRunningStatus()." << endl;
    }

    // =========================================================
    // TEST 4 : isValidLevel()
    // Postconditions attendues :
    // - la fonction renvoie true pour un niveau disponible
    // - la fonction renvoie false pour un niveau indisponible
    // =========================================================
    {
        GameTextMode textMode;

        assert(textMode.isValidLevel(0) == true);
        assert(textMode.isValidLevel(999) == false);

        cout << "[TEST 4] - Aucune erreur detectee lors de l'appel a isValidLevel()." << endl;
    }

    // =========================================================
    // TEST 5 : decodeReplayChoice() avec 'y'
    // Postconditions attendues :
    // - la commande est reconnue comme valide
    // - replay vaut true
    // =========================================================
    {
        GameTextMode textMode;
        bool replay = false;

        bool valid = textMode.decodeReplayChoice('y', replay);

        assert(valid == true);
        assert(replay == true);

        cout << "[TEST 5] - Aucune erreur detectee lors du decodage du choix 'y' (replay)." << endl;
    }

    // =========================================================
    // TEST 6 : decodeReplayChoice() avec 'n'
    // Postconditions attendues :
    // - la commande est reconnue comme valide
    // - replay vaut false
    // =========================================================
    {
        GameTextMode textMode;
        bool replay = true;

        bool valid = textMode.decodeReplayChoice('n', replay);

        assert(valid == true);
        assert(replay == false);

        cout << "[TEST 6] - Aucune erreur detectee lors du decodage du choix 'n' (replay)." << endl;
    }

    // =========================================================
    // TEST 7 : decodeReplayChoice() avec une commande invalide
    // Postconditions attendues :
    // - la commande est reconnue comme invalide
    // =========================================================
    {
        GameTextMode textMode;
        bool replay = false;

        bool valid = textMode.decodeReplayChoice('x', replay);

        assert(valid == false);

        cout << "[TEST 7] - Aucune erreur detectee lors du decodage d'un choix invalide (replay)." << endl;
    }

    // =========================================================
    // TEST 8 : decodeCommand() avec "q"
    // Postconditions attendues :
    // - la commande est reconnue comme valide
    // - input.left vaut true
    // - input.right, input.jump, input.shoot valent false
    // - shouldQuit vaut false
    // =========================================================
    {
        GameTextMode textMode;
        UserInput input;
        bool shouldQuit = false;

        bool valid = textMode.decodeCommand("q", input, shouldQuit);

        assert(valid == true);
        assert(input.left == true);
        assert(input.right == false);
        assert(input.jump == false);
        assert(input.shoot == false);
        assert(shouldQuit == false);

        cout << "[TEST 8] - Aucune erreur detectee lors du decodage de la commande 'q' (commande de jeu)." << endl;
    }

    // =========================================================
    // TEST 9 : decodeCommand() avec "d"
    // Postconditions attendues :
    // - la commande est reconnue comme valide
    // - input.right vaut true
    // - les autres champs valent false
    // =========================================================
    {
        GameTextMode textMode;
        UserInput input;
        bool shouldQuit = false;

        bool valid = textMode.decodeCommand("d", input, shouldQuit);

        assert(valid == true);
        assert(input.left == false);
        assert(input.right == true);
        assert(input.jump == false);
        assert(input.shoot == false);
        assert(shouldQuit == false);

        cout << "[TEST 9] - Aucune erreur detectee lors du decodage de la commande 'd' (commande de jeu)." << endl;
    }

    // =========================================================
    // TEST 10 : decodeCommand() avec "z"
    // Postconditions attendues :
    // - la commande est reconnue comme valide
    // - input.jump vaut true
    // - les autres champs valent false
    // =========================================================
    {
        GameTextMode textMode;
        UserInput input;
        bool shouldQuit = false;

        bool valid = textMode.decodeCommand("z", input, shouldQuit);

        assert(valid == true);
        assert(input.left == false);
        assert(input.right == false);
        assert(input.jump == true);
        assert(input.shoot == false);
        assert(shouldQuit == false);

        cout << "[TEST 10] - Aucune erreur detectee lors du decodage de la commande 'z'. (commande de jeu)" << endl;
    }

    // =========================================================
    // TEST 11 : decodeCommand() avec "qz"
    // Postconditions attendues :
    // - la commande est reconnue comme valide
    // - input.left et input.jump valent true
    // - input.right vaut false
    // =========================================================
    {
        GameTextMode textMode;
        UserInput input;
        bool shouldQuit = false;

        bool valid = textMode.decodeCommand("qz", input, shouldQuit);

        assert(valid == true);
        assert(input.left == true);
        assert(input.right == false);
        assert(input.jump == true);
        assert(shouldQuit == false);

        cout << "[TEST 11] - Aucune erreur detectee lors du decodage de la commande 'qz' (commande de jeu)." << endl;
    }

    // =========================================================
    // TEST 12 : decodeCommand() avec "dz"
    // Postconditions attendues :
    // - la commande est reconnue comme valide
    // - input.right et input.jump valent true
    // - input.left vaut false
    // =========================================================
    {
        GameTextMode textMode;
        UserInput input;
        bool shouldQuit = false;

        bool valid = textMode.decodeCommand("dz", input, shouldQuit);

        assert(valid == true);
        assert(input.left == false);
        assert(input.right == true);
        assert(input.jump == true);
        assert(shouldQuit == false);

        cout << "[TEST 12] - Aucune erreur detectee lors du decodage de la commande 'dz'(commande de jeu)." << endl;
    }

    // =========================================================
    // TEST 13 : decodeCommand() avec "n"
    // Postconditions attendues :
    // - la commande est reconnue comme valide
    // - aucun champ de déplacement ou saut n'est activé
    // - shouldQuit vaut false
    // =========================================================
    {
        GameTextMode textMode;
        UserInput input;
        bool shouldQuit = false;

        bool valid = textMode.decodeCommand("n", input, shouldQuit);

        assert(valid == true);
        assert(input.left == false);
        assert(input.right == false);
        assert(input.jump == false);
        assert(input.shoot == false);
        assert(shouldQuit == false);

        cout << "[TEST 13] - Aucune erreur detectee lors du decodage de la commande 'n' (commande de jeu)." << endl;
    }

    // =========================================================
    // TEST 14 : decodeCommand() avec "e"
    // Postconditions attendues :
    // - la commande est reconnue comme valide
    // - shouldQuit vaut true
    // - aucun champ de déplacement ou saut n'est activé
    // =========================================================
    {
        GameTextMode textMode;
        UserInput input;
        bool shouldQuit = false;

        bool valid = textMode.decodeCommand("e", input, shouldQuit);

        assert(valid == true);
        assert(input.left == false);
        assert(input.right == false);
        assert(input.jump == false);
        assert(input.shoot == false);
        assert(shouldQuit == true);

        cout << "[TEST 14] - Aucune erreur detectee lors du decodage de la commande 'e' (commande de jeu)." << endl;
    }

    // =========================================================
    // TEST 15 : decodeCommand() avec commande invalide
    // Postconditions attendues :
    // - la commande est reconnue comme invalide
    // =========================================================
    {
        GameTextMode textMode;
        UserInput input;
        bool shouldQuit = false;

        bool valid = textMode.decodeCommand("abc", input, shouldQuit);

        assert(valid == false);

        cout << "[TEST 15] - Aucune erreur detectee lors du decodage d'une commande invalide. (commande de jeu)" << endl;
    }

    cout << "[FIN] - Test de regression sur GameTextMode : OK !" << endl;
}