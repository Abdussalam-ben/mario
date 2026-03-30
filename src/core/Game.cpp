#include "Game.h"
#include <fstream>
#include <string>
#include <iostream> // à retirer après debug
#include <cmath>
#include <cassert>

using namespace std;


Game::Game(Level & l, Player & p) : level(l), player(p), timer(INITIAL_TIMER), currentScore(0), status(GameStatus::running){

    assert(INITIAL_TIMER > 0.f);

    enemies = l.getInitialEnemies();
    items = l.getInitialItems();
    platforms = l.getInitialPlatforms();
    mysteryTiles = l.getInitalMysteryTiles();
    loadBestScore(level.getId());
}


float Game::getTimer() const {
    return timer;
}

const Level& Game::getLevel() const {
    return level;
}

const Player& Game::getPlayer() const {
    return player;
}

Player & Game::getPlayer() {
    return player;
}

const vector<Enemy>& Game::getEnemies() const {
    return enemies;
}

const vector<Item>& Game::getItems() const {
    return items;

}
const vector<MovingPlatform>& Game::getPlatforms() const {
    return platforms;
}

const vector<FireBall>& Game::getFireBalls() const {
    return fireballs;
}

const std::vector<MysteryTile> & Game::getMysteryTiles() const {
    return mysteryTiles;
}

std::vector<Enemy> & Game::getEnemies() {
    return enemies;
}
std::vector<MysteryTile> & Game::getMysteryTiles() {
    return mysteryTiles;
}

std::vector<Item> & Game::getItems() {
    return items;
}

GameStatus Game::getGameStatus() const {
    assert(status == GameStatus::running || status == GameStatus::win || status == GameStatus::loseByLives || status == GameStatus::loseByTimer);
    return status;
}

GameStatus & Game::getGameStatus() {
    assert(status == GameStatus::running || status == GameStatus::win || status == GameStatus::loseByLives || status == GameStatus::loseByTimer);
    return status;
}

unsigned int Game::getCurrentScore() const {
    return currentScore;
}

void Game::updateCurrentScore(const unsigned int addedScore){
    currentScore += addedScore;
}

unsigned int Game::getBestScore() const {
    return bestScore;
}



void Game::loadBestScore(const unsigned int idLevel) {

    string scoreFilePath = BEST_SCORE_FOLDER_PATH + "level" + to_string(idLevel) + ".txt";

    ifstream scoreFile(scoreFilePath);

    if (!scoreFile.is_open()) { // si le fichier n'existe pas, on mets le bestScore à 0
        bestScore = 0;
        return;
    }

    

    scoreFile >> ws; // lis les "blancs"

    if (scoreFile.eof()) { // si le fichier est vide : on initialise le bestScore à 0
        bestScore = 0; 
        scoreFile.close();
        return;
    } 

    unsigned int c;
   
    scoreFile >> c; // on récupère le score
    scoreFile >> ws; // lis tous les caractères "blancs" restants (espace, tabulation, retour à la ligne)   
    assert(scoreFile.eof()); // fin du fichier
    bestScore = c;
    scoreFile.close();

}



bool Game::saveBestScore(const unsigned int idLevel) {

    if (currentScore > bestScore){
        bestScore = currentScore;
        string scoreFilePath = BEST_SCORE_FOLDER_PATH + "level" + to_string(idLevel) + ".txt";
        ofstream scoreFile(scoreFilePath);
        
        assert(scoreFile.is_open());

        scoreFile << bestScore;

        scoreFile.close();

        return true; // renvoie true si le meilleur score à changé
    }

    return false;

}

void Game::updateTimer(const float dt){
    assert(dt >= 0.f);
    timer -= dt;
    if (timer < 0.f) 
        timer = 0.f;
}


void Game::updatePlayer(const float dt, const UserInput input) {

    // Vérification du delta de temps
    assert(dt >= 0.f);

    // Vérification des constantes 
    assert(PLAYER_ACCEL_X >= 0.f);
    assert(PLAYER_MAX_VX >= 0.f);
    assert(FRICTION >= 0.f);
    assert(GRAVITY >= 0.f);
    assert(MAX_FALL_SPEED >= 0.f);
    assert(TILE_SIZE > 0.f);
    assert(PLAYER_BOUNCE_X_SPEED >= 0.f);
    assert(PLAYER_BOUNCE_Y_SPEED >= 0.f);

    player.updateInvulnerability(dt); 
    // -----------------------------------------------------------------
    // 1) Appliquer l'input le cas échéant
    // -----------------------------------------------------------------

    bool wasOnGround = player.canJump();
    // --- Horizontal (gauche / droite / none) ---

    if (input.left) {
        // Accélération vers la gauche
        player.updateVelocity(Vec2(-PLAYER_ACCEL_X * dt, 0.f));

        // Limiter par la vitesse max
        if (player.getVelocity().x < -PLAYER_MAX_VX) {
            player.setVelocity(Vec2(-PLAYER_MAX_VX, player.getVelocity().y));
        }
    }

    else if (input.right) {
        // Accélération vers la droite
        player.updateVelocity(Vec2(PLAYER_ACCEL_X * dt, 0.f));

        // Clamp vitesse max
        if (player.getVelocity().x > PLAYER_MAX_VX) {
            player.setVelocity(Vec2(PLAYER_MAX_VX, player.getVelocity().y));
        }
    }
    
    else {

        if (wasOnGround) {
        // Pas d'input horizontal : on applique la friction pour ramener vx vers 0 si le joueur n'est pas en l'air. 
            float vx = player.getVelocity().x;

            if (vx > 0.f) {
                vx -= FRICTION * dt;
                if (vx < 0.f) vx = 0.f;
            } 
            else if (vx < 0.f) {
                vx += FRICTION * dt;
                if (vx > 0.f) vx = 0.f;
            }

            player.setVelocity(Vec2(vx, player.getVelocity().y));
        }
    }

    // --- Vertical : saut ---

    if (input.jump && wasOnGround) {
        player.jump(); 
        // debug cout << "Vy dans update = " << player.getVelocity().y << endl;
    }

    // --- Shoot --- : esquisse à compléter plus tard 
    /*
    if (input.shoot && player.canShootFireBall()) {

        // Spawn devant le joueur 
        Vec2 fireballPos = player.getPosition();

        if (player.getDir() == Facing::right) {
            fireballPos.x += player.getHitbox().width;   // devant le joueur
        } else {
            fireballPos.x -= FIREBALL_WIDTH;             // devant à gauche
        }

        FireBall f(fireballPos, FIREBALL_TTL, player.getDir());
        level.getFireBalls().push_back(f);
    }
    */

    // -----------------------------------------------------------------
    // 2) Appliquer la force de gravité pour ramener le joueur vers y = 0
    // -----------------------------------------------------------------

    // --- Application de la force de gravité ---

    Vec2 gravity(0.f, GRAVITY * dt);
    player.updateVelocity(gravity);


    // --- Limiter si supérieur à la valeur max ---

    if (player.getVelocity().y > MAX_FALL_SPEED)
        player.setVelocity(Vec2(player.getVelocity().x, MAX_FALL_SPEED));


    // -----------------------------------------------------------------------------
    // 3) Intégration (position projetée avant check collisions décor)
    // -----------------------------------------------------------------------------
    Vec2 playerPos = player.getPosition();
    Vec2 playerVel = player.getVelocity();
    float xCurrent  = playerPos.x;
    float yCurrent  = playerPos.y;
    float vxCurrent = playerVel.x;
    float vyCurrent = playerVel.y;

    float xNew = xCurrent + vxCurrent * dt;
    float yNew = yCurrent + vyCurrent * dt;

    // -----------------------------------------------------------------------------
    // 4) Résolution collisions décor (axe X puis  axe Y)
    // -----------------------------------------------------------------------------
    const float eps = 0.001f; // epsilon pour éviter les erreurs de calculs sur les limites (ex : quand les hitboxs se touchent exactement)

    // ----------------------
    // A) Résolution sur X
    // ----------------------

    // Hitbox candidate en X 

    Rect hbCandidateX(xNew, yCurrent, player.getHitbox().width, player.getHitbox().height);

    // Indices tuiles recouvertes (monde) par la hitbox candidate X
    int leftTileX   = static_cast<int>(floor(hbCandidateX.x / TILE_SIZE));
    int rightTileX  = static_cast<int>(floor((hbCandidateX.x + hbCandidateX.width  - eps) / TILE_SIZE));
    int topTileX = static_cast<int>(floor(hbCandidateX.y / TILE_SIZE));
    int bottomTileX    = static_cast<int>(floor((hbCandidateX.y + hbCandidateX.height - eps) / TILE_SIZE));

    if (vxCurrent > 0.f) { // le joueur se déplace vers la droite : on prend l'indice des tuiles à sa droite
        int tx = rightTileX;
        for (int ty = topTileX; ty <= bottomTileX; ty++) { // plusieurs tuiles : le joueur peut recouvrir plusieurs tuiles en meme temps s'il est plus grand. 
            if (level.isSolid(tx, ty)) { // si il s'agit d'un bloc solide, on regarde si les deux hitboxs s'intersecte
                Rect hbTile(static_cast<float>(tx) * TILE_SIZE, static_cast<float>(ty) * TILE_SIZE, TILE_SIZE, TILE_SIZE);

                if (hbCandidateX.intersects(hbTile)) {
                    // auquel cas on place le joueur contre la face gauche de la tuile
                    xNew = static_cast<float>(tx) * TILE_SIZE - hbCandidateX.width;
                    vxCurrent = 0.f;
                    break;
                }
            }
        }
    }
    else if (vxCurrent < 0.f) { // le joueur se déplace vers la droite : on prend l'indice des tuiles à sa droite
        int tx = leftTileX;

        for (int ty = topTileX; ty <= bottomTileX; ty++) {
            if (level.isSolid(tx, ty)) { // si il s'agit d'un bloc solide, on regarde si les deux hitboxs s'intersecte
                Rect hbTile(static_cast<float>(tx)* TILE_SIZE, static_cast<float>(ty) * TILE_SIZE, TILE_SIZE, TILE_SIZE);

                if (hbCandidateX.intersects(hbTile)) { 
                    // auquel cas on place le joueur contre la face droite de la tuile
                    xNew = (static_cast<float>(tx) + 1.f) * TILE_SIZE;
                    vxCurrent = 0.f;
                    break;
                }
            }
        }
    }

    // ----------------------
    // B) Résolution sur Y
    // ----------------------

    Rect hbCandidateY(xNew, yNew, player.getHitbox().width, player.getHitbox().height);

    int leftTileY = static_cast<int>(floor(hbCandidateY.x / TILE_SIZE));
    int rightTileY = static_cast<int>(floor((hbCandidateY.x + hbCandidateY.width - eps) / TILE_SIZE));
    int topTileY = static_cast<int>(floor(hbCandidateY.y / TILE_SIZE));
    int bottomTileY = static_cast<int>(floor((hbCandidateY.y + hbCandidateY.height - eps) / TILE_SIZE));

    bool onGround = false;

    if (vyCurrent > 0.f) { // le joueur se déplace tombe : on prend l'indice des tuiles en bas 

        int ty = bottomTileY;

        for (int tx = leftTileY; tx <= rightTileY; tx++) { // le joueur peut etre plus large que les tuiles et recouvrir donc plusieurs tuiles à l'horizontal
            if (level.isSolid(tx, ty)) { 
                Rect hbTile(static_cast<float>(tx) * TILE_SIZE, static_cast<float>(ty) * TILE_SIZE, TILE_SIZE, TILE_SIZE);
                if (hbCandidateY.intersects(hbTile)) {
                    // poser sur le haut de la tuile
                        yNew = static_cast<float>(ty) * TILE_SIZE - hbCandidateY.height;
                        vyCurrent = 0.f;
                        onGround = true;
                        break;
                }
            }
        }
    }
    else if (vyCurrent < 0.f) { // le joueur monte : on prend l'indice des tuiles en haut
        int ty = topTileY;

        for (int tx = leftTileY; tx <= rightTileY; tx++) {
            if (level.isSolid(tx, ty)) {
                Rect hbTile(static_cast<float>(tx) * TILE_SIZE, static_cast<float>(ty) * TILE_SIZE, TILE_SIZE, TILE_SIZE);
                if (hbCandidateY.intersects(hbTile)) {
                    if (level.getTile(static_cast<unsigned int>(tx), static_cast<unsigned int>(ty)) == TileType::Breakable){ // s'il s'agit d'une tuile cassable, on la détruit.
                        level.setTile(static_cast<unsigned int>(tx), static_cast<unsigned int>(ty), TileType::Empty);
                    }

                    else if (level.getTile(static_cast<unsigned int>(tx), static_cast<unsigned int>(ty)) == TileType::Mystery) { // tuile mystère
                        activateMysteryBox(tx, ty);
                    }

                    
                    // coller sous la tuile
                    yNew = (static_cast<float>(ty) + 1.f) * TILE_SIZE;
                    vyCurrent = 0.f;
                    break;
                }
            }
        }
    }

    if (!onGround){ // cette partie sert à gérer le cas où le joueur n'a pas de vitesse en y -> il faut vérifier s'il est sur le sol pour que OnGround ne reste pas faux.

        const float posBelowPlayerY = yNew + player.getHitbox().height + 1.f;

        // on calcule les indices des cases à gauche et droite de Player dans le cas où il chevauche deux tuiles
        int tileLeftX = static_cast<int>(floor((xNew + 1.f) / TILE_SIZE));
        int tileRightX = static_cast<int>(floor((xNew + player.getHitbox().width -2.f) / TILE_SIZE));
        int tileBelowY = static_cast<int>(floor(posBelowPlayerY / TILE_SIZE));

        if (level.isSolid(tileLeftX, tileBelowY) || level.isSolid(tileRightX, tileBelowY)){ // un sol sous les pieds du joueur 
            onGround = true;
            
            yNew = static_cast<float>(tileBelowY) * TILE_SIZE - player.getHitbox().height; // recalcule la position du joueur en y sur le dessus de la tuile
            vyCurrent = 0.f;
        }


    }

    // -----------------------------------------------------------------------------
    // 5) Mise à jour finale de la nouvelle position et de la nouvelle vitesse du joueur 
    //    + direction en fonction de la vitesse en x 
    // ----------------------------------------------------------------------------- 

    Vec2 newPosition(xNew, yNew);
    Vec2 newVelocity(vxCurrent, vyCurrent);
    (vxCurrent < 0.f) ? player.setDirection(Facing::left) : player.setDirection(Facing::right);

    player.setPosition(newPosition);
    player.setVelocity(newVelocity);
    player.updateJumpingState(onGround);

    // -----------------------------------------------------------------------------
    // 6) Vérifications des limites et clamp (joueur doit rester dans niveau) : 
    //    !attention! repère type SDL Y augmente vers le bas 
    // -----------------------------------------------------------------------------


    float xMin = 0.f;
    float xMax = static_cast<float>(level.getWidth()) * TILE_SIZE - player.getHitbox().width;
    float yMax = static_cast<float>(level.getHeight()) * TILE_SIZE - player.getHitbox().height;

    if (player.getPosition().x < xMin) {player.setPosition(Vec2(xMin, player.getPosition().y));} // le joueur a atteint la limite gauche

    if (player.getPosition().x > xMax) {player.setPosition(Vec2(xMax, player.getPosition().y));} // limite droite

    if (player.getPosition().y > yMax) {
        player.loseLife();
        resetGame();
    }

    
    

    // debug

    // cout << "Player position DANS FONCTION UPDATE : (" << player.getPosition().x << "," << player.getPosition().y << ")." << endl;
}


void Game::updateEnemies(const float dt){

    // Vérification du delta de temps
    assert(dt >= 0.f);

    // Vérification des constantes
    assert(TILE_SIZE > 0.f);
    assert(GRAVITY >= 0.f);
    assert(MAX_FALL_SPEED >= 0.f);


    // Principe : on itère sur le vector d'ennemis et on maj leur position à chacun

   
    vector<Enemy>::iterator it;
    

    for (it = enemies.begin(); it != enemies.end(); it++){

        Enemy & enemy = *it;

        if (!enemy.isAlive()) {continue;} // si l'ennemi est déjà mort on ne traite pas son cas et on passe à l'itération suivante -> NB : peut etre juste retirer un ennemi quand il est mort ? 

        // -----------------------------------------------------------------------------
        // 1) Calcul des données de base : hauteur, largeur, position 
        // -----------------------------------------------------------------------------

        float width = enemy.getHitbox().width;
        float height = enemy.getHitbox().height;
        float xCurrent  = enemy.getPosition().x;
        float yCurrent  = enemy.getPosition().y;
        

        // -----------------------------------------------------------------
        // 2) Appliquer la force de gravité pour ramener l'ennemi vers y = 0
        // -----------------------------------------------------------------

        // --- Application de la force de gravité ---

        Vec2 gravity(0.f, GRAVITY * dt);
        enemy.updateVelocity(gravity);


        // --- Limiter si supérieur à la valeur max ---

        if (enemy.getVelocity().y > MAX_FALL_SPEED)
            enemy.setVelocity(Vec2(enemy.getVelocity().x, MAX_FALL_SPEED));



        // -----------------------------------------------------------------
        // 3) Récupérer la vitesse courante après application de gravité + intégration de la position
        // -----------------------------------------------------------------


        float vxCurrent = enemy.getVelocity().x;
        float vyCurrent = enemy.getVelocity().y;

        float xNew = xCurrent + vxCurrent * dt;
        float yNew = yCurrent + vyCurrent * dt;



        // -----------------------------------------------------------------------------
        // 4) Résolution collisions décor (axe X puis  axe Y)
        // -----------------------------------------------------------------------------

        const float eps = 0.001f; // epsilon pour éviter les erreurs de calculs sur les limites (ex : quand les hitboxs se touchent exactement)

        // ----------------------
        // A) Résolution sur X
        // ----------------------

        // Hitbox candidate en X 

        Rect hbCandidateX(xNew, yCurrent, width, height);

        // Indices tuiles recouvertes (monde) par la hitbox candidate X
        int leftTileX   = static_cast<int>(floor(hbCandidateX.x / TILE_SIZE));
        int rightTileX  = static_cast<int>(floor((hbCandidateX.x + hbCandidateX.width  - eps) / TILE_SIZE));
        int topTileX = static_cast<int>(floor(hbCandidateX.y / TILE_SIZE));
        int bottomTileX    = static_cast<int>(floor((hbCandidateX.y + hbCandidateX.height - eps) / TILE_SIZE));

        if (vxCurrent > 0.f) { // l'ennemi se déplace vers la droite : on prend l'indice des tuiles à sa droite
            int tx = rightTileX;

            for (int ty = topTileX; ty <= bottomTileX; ty++) { // plusieurs tuiles : le joueur peut recouvrir plusieurs tuiles en meme temps s'il est plus grand. 
                if (level.isSolid(tx, ty)) { // si il s'agit d'un bloc solide, on regarde si les deux hitboxs s'intersecte
                    Rect hbTile(static_cast<float>(tx) * TILE_SIZE, static_cast<float>(ty) * TILE_SIZE, TILE_SIZE, TILE_SIZE);

                    if (hbCandidateX.intersects(hbTile)) {
                        // auquel cas on place le joueur contre la face gauche de la tuile
                        xNew = static_cast<float>(tx) * TILE_SIZE - hbCandidateX.width;
                        vxCurrent = -vxCurrent; // maj de la vélocité : on le fait changer de sens (mode patrouille)
                        break;
                    }
                }
            }
        }
        else if (vxCurrent < 0.f) { // le joueur se déplace vers la droite : on prend l'indice des tuiles à sa droite
            int tx = leftTileX;

            for (int ty = topTileX; ty <= bottomTileX; ty++) {
                if (level.isSolid(tx, ty)) { // si il s'agit d'un bloc solide, on regarde si les deux hitboxs s'intersecte
                    Rect hbTile(static_cast<float>(tx) * TILE_SIZE, static_cast<float>(ty) * TILE_SIZE, TILE_SIZE, TILE_SIZE);

                    if (hbCandidateX.intersects(hbTile)) { 
                        // auquel cas on place le joueur contre la face droite de la tuile
                        xNew = (static_cast<float>(tx) + 1.f) * TILE_SIZE;
                        vxCurrent = -vxCurrent;
                        break;
                    }
                }
            }
        }

        // ----------------------
        // B) Résolution sur Y
        // ----------------------

        Rect hbCandidateY(xNew, yNew, width, height);

        int leftTileY = static_cast<int>(floor(hbCandidateY.x / TILE_SIZE));
        int rightTileY = static_cast<int>(floor((hbCandidateY.x + hbCandidateY.width - eps) / TILE_SIZE));
        int topTileY = static_cast<int>(floor(hbCandidateY.y / TILE_SIZE));
        int bottomTileY = static_cast<int>(floor((hbCandidateY.y + hbCandidateY.height - eps) / TILE_SIZE));

        bool onGround = false;

        if (vyCurrent > 0.f) { // l'ennemi tombe : on prend l'indice des tuiles en bas 

            int ty = bottomTileY;

            for (int tx = leftTileY; tx <= rightTileY; tx++) { // l'ennemi peut etre plus large que les tuiles et recouvrir donc plusieurs tuiles à l'horizontal
                if (level.isSolid(tx, ty)) { 
                    Rect hbTile(static_cast<float>(tx) * TILE_SIZE, static_cast<float>(ty) * TILE_SIZE, TILE_SIZE, TILE_SIZE);
                    if (hbCandidateY.intersects(hbTile)) {
                        // poser sur le haut de la tuile
                            yNew = static_cast<float>(ty) * TILE_SIZE - hbCandidateY.height;
                            vyCurrent = 0.f;
                            onGround = true;
                            break;
                    }
                }
            }
        }

        else if (vyCurrent < 0.f) { // l'ennemi monte : on prend l'indice des tuiles en haut
            int ty = topTileY;

            for (int tx = leftTileY; tx <= rightTileY; ++tx) {
                if (level.isSolid(tx, ty)) {
                    Rect hbTile(static_cast<float>(tx) * TILE_SIZE, static_cast<float>(ty) * TILE_SIZE, TILE_SIZE, TILE_SIZE);
                    if (hbCandidateY.intersects(hbTile)) {
                        // coller sous la tuile
                        yNew = (static_cast<float>(ty) + 1.f) * TILE_SIZE;
                        vyCurrent = 0.f;
                        break;
                    }
                }
            }
        }

        if (!onGround){ // cette partie sert à gérer le cas où l'ennemi n'a pas de vitesse en y -> il faut vérifier s'il est sur le sol pour que OnGround ne reste pas faux.

            const float posBelowEnemyY = yNew + height + 1.f;

            // on calcule les indices des cases à gauche et droite de l'ennemi dans le cas où il chevauche deux tuiles
            int tileLeftX = static_cast<int>(floor((xNew + 1.f) / TILE_SIZE));
            int tileRightX = static_cast<int>(floor((xNew + width - 2.f) / TILE_SIZE));
            int tileBelowY = static_cast<int>(floor(posBelowEnemyY / TILE_SIZE));

            if (level.isSolid(tileLeftX, tileBelowY) || level.isSolid(tileRightX, tileBelowY)){ // un sol sous les pieds de l'ennemi 
                onGround = true;
                vyCurrent = 0.f;
                yNew = static_cast<float>(tileBelowY) * TILE_SIZE - height; // recalcule la position de l'ennemi en y sur le dessus de la tuile
            }


        }

        if (onGround){ // cette partie sert à gérer le cas ou l'ennemi est sur le sol et se trouve en bord de plateforme -> il doit changer de direction
            
            if (vxCurrent > 0){ // l'ennemi se dirige à droite

                int frontX = static_cast<int>(floor((xNew + width + 1.f) / TILE_SIZE));
                int belowY = static_cast<int>(floor((yNew + height + 1.f) / TILE_SIZE)); 

                if (!level.isSolid(frontX, belowY))
                    vxCurrent = - vxCurrent;

            }

            else if (vxCurrent < 0){
                int frontX = static_cast<int>(floor((xNew - 1.f) / TILE_SIZE));
                int belowY = static_cast<int>(floor((yNew + height + 1.f) / TILE_SIZE)); 

                if (!level.isSolid(frontX, belowY))
                    vxCurrent = - vxCurrent;
            }

        }
        // ------------------------------------------------------------------------------------------------------------------------------
        // 5) Mise à jour finale de la nouvelle position et de la nouvelle vitesse de l'ennemi + direction en fonction de la vitesse en x 
        // ------------------------------------------------------------------------------------------------------------------------------

        Vec2 newPosition(xNew, yNew);
        Vec2 newVelocity(vxCurrent, vyCurrent);
        (vxCurrent < 0) ? enemy.setDirection(Facing::left) : enemy.setDirection(Facing::right);
        enemy.setPosition(newPosition);
        enemy.setVelocity(newVelocity);
        



        // -----------------------------------------------------------------------------
        // 6) Vérifications des limites et clamp (enemy doit rester dans niveau) : 
        //    !attention! repère type SDL Y augmente vers le bas 
        // -----------------------------------------------------------------------------


        float xMin = 0.f;
        float xMax = static_cast<float>(level.getWidth()) * TILE_SIZE - width;
        float yMax = static_cast<float>(level.getHeight())  * TILE_SIZE;

        if (enemy.getPosition().x < xMin) {enemy.setPosition(Vec2(xMin, enemy.getPosition().y));} // l'ennemi a atteint la limite gauche

        if (enemy.getPosition().x > xMax) {enemy.setPosition(Vec2(xMax, enemy.getPosition().y));} // limite droite

        if (enemy.getPosition().y > yMax) // on élimine l'ennemi s'il tombe en dessous de la limite basse du niveau.
            enemy.eliminate();
        

    }

}


void Game::updateItems() {

    

    // Vérification des constantes
    // assert(TILE_SIZE > 0.f);
    // assert(GRAVITY >= 0.f);
    // assert(MAX_FALL_SPEED >= 0.f);


    // Principe : on itère sur le vector d'items et on maj leur position à chacun

    
    vector<Item>::iterator it;
    

    for (it = items.begin(); it != items.end(); it++){
        Item & item = *it;

        if (!item.isAvailable()){
            continue;
        }
        Rect hitBoxItem = item.getHitbox();
        Rect hitBoxPlayer = player.getHitbox();

        if (hitBoxPlayer.intersects(hitBoxItem)){

            switch(item.getType()){

                case ItemType::Coin :
                
                    updateCurrentScore(SCORE_COIN_COLLECTED);
                    item.collect();
                    break;
                    
                case ItemType::Mushroom :

                    if (player.getState() == PlayerState::small)
                        player.setState(PlayerState::tall);
                    

                    else 
                        updateCurrentScore(SCORE_MUSHROOM_COLLECTED);
                    

                    item.collect();
                    break;

                case ItemType::FireFlower : 
                {
                    PlayerState state = player.getState();
                    if (state == PlayerState::small || state == PlayerState::tall){
                        player.setState(PlayerState::fire);
                    }

                    else 
                        updateCurrentScore(SCORE_FIREFLOWER_COLLECTED);
                    

                    item.collect();
                    break;
                }

                default:
                    break;

            }
        }
    }
}
//void Game::updateFireBalls(const float dt) {}


//void Game::updatePlatforms(const float dt) {}


void Game::activateMysteryBox(int tx, int ty) {

    vector<MysteryTile>::iterator it;

    for (it = mysteryTiles.begin(); it != mysteryTiles.end() ; it++) {

        MysteryTile & mt = *it;
        
        if (!mt.isAvailable())
            continue;

        Rect mtHitBox = mt.getHitbox();
        float mtPosX = mtHitBox.x;
        float mtPosY = mtHitBox.y;
        float mtHeight = mtHitBox.height;

        if (mtPosX == static_cast<float>(tx) * TILE_SIZE && mtPosY == static_cast<float>(ty) * TILE_SIZE) {
            mt.setCollected(); // la tuile passe en mode collectée. 
            ItemType containedItemType = mt.getContainedItemType(); 
            Item containedItem(Vec2(mtPosX, mtPosY - mtHeight), containedItemType); // création d'un item 
            items.push_back(containedItem); 
            return;
        }
        

    }

}

void Game::handleCollisionsPlayerEnemies() {

    
    vector<Enemy>::iterator it;
    

    for (it = enemies.begin(); it != enemies.end(); it++){

        Enemy & enemy = *it;
        if (!enemy.isAlive()) 
            continue; // on passe à l'ennemi suivant si l'ennemi courant est mort. 

        Rect playerHitBox = player.getHitbox();
        Rect enemyHitBox = enemy.getHitbox();

        if (!playerHitBox.intersects(enemyHitBox)) 
            continue; // si les hitboxs ne s'intersectent pas, pas de collision, on passe à l'ennemi suivant

    
        float eps = 2.f;

        float playerPosX = playerHitBox.x;
        float playerPosY = playerHitBox.y;
        float playerWidth = playerHitBox.width;
        float playerHeight = playerHitBox.height;
        float playerVelY = player.getVelocity().y;

        float enemyPosX = enemyHitBox.x;
        float enemyWidth = enemyHitBox.width;
        float enemyPosY = enemyHitBox.y;
        
        if (playerVelY > 0.f && // si 1) le joueur tombe 2) que le bas du joueur à peu près en haut de l'ennemi et que 3) les deux sont a peu près alignés -> elimination de l'ennemi
            playerPosX < enemyPosX + enemyWidth - eps && 
            playerPosX + playerWidth > enemyPosX + eps &&
            playerPosY + playerHeight <= enemyPosY + 8.f){


                enemy.eliminate();
                updateCurrentScore(SCORE_ENEMY_ELIMINATED);

                player.setVelocity(Vec2(player.getVelocity().x, -PLAYER_BOUNCE_Y_SPEED));

                break; // on sort de la boucle pour éviter les doubles collisions.
                
        }

        else {
            if (player.isInvulnerable()) {
                break;
            }

            unsigned int oldLives = player.getLives();
            PlayerState oldState = player.getState();

            player.takeDamage();

            // Si le joueur était small, il a perdu une vie
            if (oldState == PlayerState::small && hasLostLife(oldLives)) {
                resetGame();
            }
            else {
                // Sinon on évite qu'il reste collé à l'ennemi
                float bounceX = (player.getPosition().x < enemy.getPosition().x) ? -PLAYER_BOUNCE_X_SPEED : PLAYER_BOUNCE_X_SPEED;
                player.setVelocity(Vec2(bounceX, player.getVelocity().y));
            }

            break;
        }

    }

}


GameStatus Game::checkEndConditions() const {

    // 1) Conditions de défaite : timer nul ou plus de vies

    if (player.getLives() == 0)
        return GameStatus::loseByLives;

    if (timer <= 0.f) 
        return GameStatus::loseByTimer;


    const Vec2 endPos = level.getEndPosition();
    const Rect endRect(endPos.x, endPos.y, TILE_SIZE, TILE_SIZE);

    if (player.getHitbox().intersects(endRect)) 
        return GameStatus::win;

    else 
        return GameStatus::running;
}

void Game::resetTimer() { 
    assert(INITIAL_TIMER > 0.f);
    timer = INITIAL_TIMER; 
}


bool Game::hasLostLife(const unsigned int oldLives) const {
    assert(oldLives >= player.getLives());
    if (player.getLives() < oldLives){
        return true;
    }
    return false;
}

void Game::resetGame() {
    enemies = level.getInitialEnemies();
    items = level.getInitialItems();
    platforms = level.getInitialPlatforms();
    mysteryTiles = level.getInitalMysteryTiles();
    fireballs.clear();

    level.resetTileMap();

    resetTimer();
    player.respawn(level.getSpawnPosition());
    player.setVelocity(Vec2(0.f, 0.f));
    player.setState(PlayerState::small);
}



// void Game::testRegression(const string& levelFilePath) {
//     cout << "[DEBUT] - Test de regression classe Game" << endl;

//     // =========================================================
//     // TEST 1 : constructeur + getters principaux
//     // Postconditions attendues :
//     // - le niveau référencé par Game est bien celui passé au constructeur
//     // - le joueur référencé par Game est bien celui passé au constructeur
//     // - les vecteurs d'entités courantes sont correctement copiés depuis Level
//     // - le vecteur de boules de feu est initialement vide
//     // - le timer vaut INITIAL_TIMER
//     // - le score courant vaut 0
//     // - l'état du jeu vaut running
//     // =========================================================
//     {
//         Level level(levelFilePath);
//         Player player(level.getSpawnPosition());
//         Game game(level, player);

//         assert(game.getLevel().getId() == level.getId());
//         assert(&game.getPlayer() == &player);

//         assert(game.getEnemies().size() == level.getInitialEnemies().size());
//         assert(game.getItems().size() == level.getInitialItems().size());
//         assert(game.getPlatforms().size() == level.getInitialPlatforms().size());
//         assert(game.getFireBalls().empty());

//         assert(game.getTimer() == INITIAL_TIMER);
//         assert(game.getCurrentScore() == 0);
//         assert(game.getGameStatus() == GameStatus::running);

//         cout << "[TEST 1] - Aucune erreur detectee lors de l'appel au constructeur et aux getters principaux." << endl;
//     }

//     // =========================================================
//     // TEST 2 : updateCurrentScore()
//     // Postconditions attendues :
//     // - le score courant augmente du nombre de points passé en paramètre
//     // =========================================================
//     {
//         Level level(levelFilePath);
//         Player player(level.getSpawnPosition());
//         Game game(level, player);

//         game.updateCurrentScore(100);
//         assert(game.getCurrentScore() == 100);

//         game.updateCurrentScore(250);
//         assert(game.getCurrentScore() == 350);

//         cout << "[TEST 2] - Aucune erreur detectee lors de l'appel a updateCurrentScore()." << endl;
//     }

//     // =========================================================
//     // TEST 3 : updateTimer() + resetTimer()
//     // Postconditions attendues :
//     // - le timer diminue de dt
//     // - le timer est borné inférieurement à 0
//     // - resetTimer() remet le timer à INITIAL_TIMER
//     // =========================================================
//     {
//         Level level(levelFilePath);
//         Player player(level.getSpawnPosition());
//         Game game(level, player);

//         game.updateTimer(10.f);
//         assert(game.getTimer() == INITIAL_TIMER - 10.f);

//         game.updateTimer(INITIAL_TIMER + 100.f);
//         assert(game.getTimer() == 0.f);

//         game.resetTimer();
//         assert(game.getTimer() == INITIAL_TIMER);

//         cout << "[TEST 3] - Aucune erreur detectee lors des appels a updateTimer() et resetTimer()." << endl;
//     }

//     // =========================================================
//     // TEST 4 : hasLostLife()
//     // Postconditions attendues :
//     // - hasLostLife(oldLives) renvoie true si le joueur a perdu une vie
//     // =========================================================
//     {
//         Level level(levelFilePath);
//         Player player(level.getSpawnPosition());
//         Game game(level, player);

//         unsigned int oldLives = player.getLives();
//         player.loseLife();

//         assert(player.getLives() == oldLives - 1);
//         assert(game.hasLostLife(oldLives) == true);

//         cout << "[TEST 4] - Aucune erreur detectee lors de l'appel a hasLostLife()." << endl;
//     }

//     // =========================================================
//     // TEST 5 : checkEndConditions()
//     // Postconditions attendues :
//     // - running si aucune condition de fin n'est remplie
//     // - win si le joueur atteint la zone de fin
//     // - loseByTimer si le timer atteint 0
//     // - loseByLives si le joueur n'a plus de vies
//     // =========================================================
//     {
//         Level level1(levelFilePath);
//         Player player1(level1.getSpawnPosition());
//         Game game1(level1, player1);
//         assert(game1.checkEndConditions() == GameStatus::running);

//         Level level2(levelFilePath);
//         Player player2(level2.getSpawnPosition());
//         Game game2(level2, player2);
//         player2.setPosition(level2.getEndPosition());
//         assert(game2.checkEndConditions() == GameStatus::win);

//         Level level3(levelFilePath);
//         Player player3(level3.getSpawnPosition());
//         Game game3(level3, player3);
//         game3.updateTimer(INITIAL_TIMER + 1.f);
//         assert(game3.checkEndConditions() == GameStatus::loseByTimer);

//         Level level4(levelFilePath);
//         Player player4(level4.getSpawnPosition());
//         Game game4(level4, player4);
//         unsigned int nbLives = player4.getLives();
//         for (unsigned int i = 0; i < nbLives; i++) {
//             player4.loseLife();
//         }
//         assert(player4.getLives() == 0);
//         assert(game4.checkEndConditions() == GameStatus::loseByLives);

//         cout << "[TEST 5] - Aucune erreur detectee lors de l'appel a checkEndConditions()." << endl;
//     }

//     // =========================================================
//     // TEST 6 : resetGame()
//     // Postconditions attendues :
//     // - les vecteurs d'entités courantes sont restaurés à leur état initial
//     // - le vecteur de boules de feu est vidé
//     // - le timer est réinitialisé
//     // - le joueur est replacé au spawn
//     // - la vitesse du joueur devient nulle
//     // - l'état du joueur redevient small
//     // - la tilemap est réinitialisée
//     // =========================================================
//     {
//         Level level(levelFilePath);
//         Player player(level.getSpawnPosition());
//         Game game(level, player);

//         game.updateCurrentScore(200);
//         game.updateTimer(15.f);

//         player.setPosition(Vec2(200.f, 50.f));
//         player.setVelocity(Vec2(12.f, -7.f));
//         player.setState(PlayerState::fire);

//         if (!game.enemies.empty()) {
//             game.enemies[0].eliminate();
//         }

//         // On modifie la tilemap courante
//         level.setTile(7, 4, TileType::Empty);
//         assert(level.getTile(7, 4) == TileType::Empty);

//         game.resetGame();

//         assert(game.getEnemies().size() == level.getInitialEnemies().size());
//         assert(game.getItems().size() == level.getInitialItems().size());
//         assert(game.getPlatforms().size() == level.getInitialPlatforms().size());
//         assert(game.getFireBalls().empty());

//         assert(game.getTimer() == INITIAL_TIMER);
//         assert(player.getPosition().x == level.getSpawnPosition().x);
//         assert(player.getPosition().y == level.getSpawnPosition().y);
//         assert(player.getVelocity().x == 0.f);
//         assert(player.getVelocity().y == 0.f);
//         assert(player.getState() == PlayerState::small);

//         assert(level.getTile(7, 4) == TileType::Breakable); // la tileMap a bien été reset

//         cout << "[TEST 6] - Aucune erreur detectee lors de l'appel a resetGame()." << endl;
//     }

//     // =========================================================
//     // TEST 7 : updatePlayer() avec déplacement horizontal à droite
//     // Postconditions attendues :
//     // - la position x du joueur augmente
//     // - la vitesse horizontale devient positive ou nulle
//     // - la direction du joueur devient right
//     // =========================================================
//     {
//         Level level(levelFilePath);
//         Player player(level.getSpawnPosition());
//         Game game(level, player);

//         UserInput input;
//         input.right = true;

//         float oldX = player.getPosition().x;
//         game.updatePlayer(0.1f, input);

//         assert(player.getPosition().x >= oldX);
//         assert(player.getVelocity().x >= 0.f);
//         assert(player.getDir() == Facing::right);

//         cout << "[TEST 7] - Aucune erreur detectee lors de l'appel a updatePlayer() avec deplacement a droite." << endl;
//     }

//     // =========================================================
//     // TEST 8 : updatePlayer() avec saut
//     // Postconditions attendues :
//     // - le joueur ne peut plus sauter immédiatement après le saut
//     // - la vitesse verticale devient négative
//     // =========================================================
//     {
//         Level level(levelFilePath);
//         Player player(level.getSpawnPosition());
//         Game game(level, player);
//         float oldVelY = player.getVelocity().y;

//         UserInput input;
//         input.jump = true;

//         game.updatePlayer(0.1f, input);

//         assert(player.canJump() == false);
//         assert(player.getVelocity().y < oldVelY);

//         cout << "[TEST 8] - Aucune erreur detectee lors de l'appel a updatePlayer() avec saut." << endl;
//     }

//     // =========================================================
//     // TEST 9 : updatePlayer() casse un bloc cassable par dessous
//     // Postconditions attendues :
//     // - si le joueur heurte un bloc Breakable par dessous, la tuile devient Empty
//     // =========================================================
//     {
//         Level level(levelFilePath);
//         Player player(level.getSpawnPosition());
//         Game game(level, player);

//         // Bloc cassable existant à (7,4)
//         assert(level.getTile(7, 4) == TileType::Breakable);

//         player.setPosition(Vec2(7.f * TILE_SIZE, 5.f * TILE_SIZE + 1.f));
//         player.setVelocity(Vec2(0.f, -JUMP_SPEED));
//         player.updateJumpingState(false);

//         UserInput input;
//         game.updatePlayer(0.1f, input);

//         assert(level.getTile(7, 4) == TileType::Empty);

//         cout << "[TEST 9] - Aucune erreur detectee lors de la destruction d'un bloc cassable par dessous." << endl;
//     }

//     // =========================================================
//     // TEST 10 : updateItems() - collecte d'une pièce
//     // Postconditions attendues :
//     // - l'item est marqué comme collecté
//     // - le score courant augmente de SCORE_COIN_COLLECTED
//     // - une seconde mise à jour ne recollecte pas l'item
//     // =========================================================
//     {
//         Level level(levelFilePath);
//         Player player(level.getSpawnPosition());
//         Game game(level, player);

//         assert(!game.items.empty());
//         Item& coin = game.items[0];
//         assert(coin.getType() == ItemType::Coin);

//         player.setPosition(coin.getPosition());
//         unsigned int oldScore = game.getCurrentScore();

//         game.updateItems();
//         assert(coin.isAvailable() == false);
//         assert(game.getCurrentScore() == oldScore + SCORE_COIN_COLLECTED);

//         unsigned int scoreAfterFirstCollect = game.getCurrentScore();
//         game.updateItems();
//         assert(game.getCurrentScore() == scoreAfterFirstCollect);

//         cout << "[TEST 10] - Aucune erreur detectee lors de la collecte d'une piece." << endl;
//     }

//     // =========================================================
//     // TEST 11 : updateItems() - collecte d'un mushroom depuis small
//     // Postconditions attendues :
//     // - l'item est collecté
//     // - l'état du joueur devient tall
//     // - le score ne change pas
//     // =========================================================
//     {
//         Level level(levelFilePath);
//         Player player(level.getSpawnPosition());
//         Game game(level, player);

//         Item& mushroom = game.items[1];
//         assert(mushroom.getType() == ItemType::Mushroom);

//         player.setState(PlayerState::small);
//         unsigned int oldScore = game.getCurrentScore();
//         player.setPosition(mushroom.getPosition());

//         game.updateItems();

//         assert(mushroom.isAvailable() == false);
//         assert(player.getState() == PlayerState::tall);
//         assert(game.getCurrentScore() == oldScore);

//         cout << "[TEST 11] - Aucune erreur detectee lors de la collecte d'un mushroom depuis small." << endl;
//     }

//     // =========================================================
//     // TEST 12 : updateItems() - collecte d'un mushroom depuis tall
//     // Postconditions attendues :
//     // - l'item est collecté
//     // - l'état du joueur reste inchangé
//     // - le score augmente de SCORE_MUSHROOM_COLLECTED
//     // =========================================================
//     {
//         Level level(levelFilePath);
//         Player player(level.getSpawnPosition());
//         Game game(level, player);

//         Item& mushroom = game.items[1];
//         assert(mushroom.getType() == ItemType::Mushroom);

//         player.setState(PlayerState::tall);
//         unsigned int oldScore = game.getCurrentScore();
//         player.setPosition(mushroom.getPosition());

//         game.updateItems();

//         assert(mushroom.isAvailable() == false);
//         assert(player.getState() == PlayerState::tall);
//         assert(game.getCurrentScore() == oldScore + SCORE_MUSHROOM_COLLECTED);

//         cout << "[TEST 12] - Aucune erreur detectee lors de la collecte d'un mushroom depuis tall." << endl;
//     }

//     // =========================================================
//     // TEST 13 : updateItems() - collecte d'une fire flower depuis small
//     // Postconditions attendues :
//     // - l'item est collecté
//     // - l'état du joueur devient fire
//     // - le score ne change pas
//     // =========================================================
//     {
//         Level level(levelFilePath);
//         Player player(level.getSpawnPosition());
//         Game game(level, player);

//         Item& flower = game.items[2];
//         assert(flower.getType() == ItemType::FireFlower);

//         player.setState(PlayerState::small);
//         unsigned int oldScore = game.getCurrentScore();
//         player.setPosition(flower.getPosition());

//         game.updateItems();

//         assert(flower.isAvailable() == false);
//         assert(player.getState() == PlayerState::fire);
//         assert(game.getCurrentScore() == oldScore);

//         cout << "[TEST 13] - Aucune erreur detectee lors de la collecte d'une fire flower depuis small." << endl;
//     }

//     // =========================================================
//     // TEST 14 : updateItems() - collecte d'une fire flower depuis fire
//     // Postconditions attendues :
//     // - l'item est collecté
//     // - l'état du joueur reste fire
//     // - le score augmente de SCORE_FIREFLOWER_COLLECTED
//     // =========================================================
//     {
//         Level level(levelFilePath);
//         Player player(level.getSpawnPosition());
//         Game game(level, player);

//         Item& flower = game.items[2];
//         assert(flower.getType() == ItemType::FireFlower);

//         player.setState(PlayerState::fire);
//         unsigned int oldScore = game.getCurrentScore();
//         player.setPosition(flower.getPosition());

//         game.updateItems();

//         assert(flower.isAvailable() == false);
//         assert(player.getState() == PlayerState::fire);
//         assert(game.getCurrentScore() == oldScore + SCORE_FIREFLOWER_COLLECTED);

//         cout << "[TEST 14] - Aucune erreur detectee lors de la collecte d'une fire flower depuis fire." << endl;
//     }

//     // =========================================================
//     // TEST 15 : handleCollisionsPlayerEnemies() - écrasement d'un ennemi
//     // Postconditions attendues :
//     // - l'ennemi est éliminé
//     // - le score augmente de SCORE_ENEMY_ELIMINATED
//     // - la vitesse verticale du joueur devient -PLAYER_BOUNCE_SPEED
//     // =========================================================
//     {
//         Level level(levelFilePath);
//         Player player(level.getSpawnPosition());
//         Game game(level, player);

//         assert(!game.enemies.empty());
//         Enemy& enemy = game.enemies[0];

//         float enemyX = enemy.getPosition().x;
//         float enemyY = enemy.getPosition().y;
//         float playerH = player.getHitbox().height;

//         player.setPosition(Vec2(enemyX, enemyY - playerH + 1.f));
//         player.setVelocity(Vec2(0.f, 50.f));

//         unsigned int oldScore = game.getCurrentScore();

//         game.handleCollisionsPlayerEnemies();

//         assert(enemy.isAlive() == false);
//         assert(game.getCurrentScore() == oldScore + SCORE_ENEMY_ELIMINATED);
//         assert(player.getVelocity().y  == -PLAYER_BOUNCE_SPEED);

//         cout << "[TEST 15] - Aucune erreur detectee lors d'une collision joueur/ennemi par ecrasement." << endl;
//     }

//     // =========================================================
//     // TEST 16 : handleCollisionsPlayerEnemies() - dégât latéral depuis small
//     // Postconditions attendues :
//     // - le joueur perd une vie
//     // - resetGame() est déclenché
//     // - le joueur revient à la position de spawn
//     // =========================================================
//     {
//         Level level(levelFilePath);
//         Player player(level.getSpawnPosition());
//         Game game(level, player);

//         assert(!game.enemies.empty());
//         Enemy& enemy = game.enemies[0];

//         player.setState(PlayerState::small);
//         unsigned int oldLives = player.getLives();

//         player.setPosition(enemy.getPosition());
//         player.setVelocity(Vec2(0.f, 0.f));

//         game.handleCollisionsPlayerEnemies();

//         assert(player.getLives() == oldLives - 1);
//         assert(player.getPosition().x == level.getSpawnPosition().x);
//         assert(player.getPosition().y == level.getSpawnPosition().y);

//         cout << "[TEST 16] - Aucune erreur detectee lors d'une collision laterale joueur/ennemi depuis small." << endl;
//     }

//     // =========================================================
//     // TEST 17 : handleCollisionsPlayerEnemies() - invulnérabilité
//     // Postconditions attendues :
//     // - si le joueur est invulnérable, aucun dégât supplémentaire n'est appliqué
//     // =========================================================
//     {
//         Level level(levelFilePath);
//         Player player(level.getSpawnPosition());
//         Game game(level, player);

//         assert(!game.enemies.empty());
//         Enemy& enemy = game.enemies[0];

//         // Premier contact : tall -> small + invulnérable
//         player.setState(PlayerState::tall);
//         unsigned int livesBefore = player.getLives();
//         player.setPosition(enemy.getPosition());
//         player.setVelocity(Vec2(0.f, 0.f));

//         game.handleCollisionsPlayerEnemies();

//         assert(player.getState() == PlayerState::small);
//         assert(player.getLives() == livesBefore);
//         assert(player.isInvulnerable() == true);

//         // Deuxième contact immédiat : aucun nouvel effet
//         PlayerState oldState = player.getState();
//         unsigned int oldLives = player.getLives();

//         player.setPosition(enemy.getPosition());
//         game.handleCollisionsPlayerEnemies();

//         assert(player.getState() == oldState);
//         assert(player.getLives() == oldLives);

//         cout << "[TEST 17] - Aucune erreur detectee pour une collision pendant l'invulnerabilite." << endl;
//     }

//     // =========================================================
//     // TEST 18 : updateEnemies() - rebond contre le mur de blocs solides
//     // Postconditions attendues :
//     // - l'ennemi reste présent dans le vecteur après mise à jour
//     // - l'ennemi reste vivant
//     // - sa vitesse horizontale s'inverse au contact du mur
//     //
//     // Obstacle utilisé : les blocs solides de la ligne 6,
//     // en particulier la tuile solide située en (3,6).
//     // =========================================================
//     {
//         Level level(levelFilePath);
//         Player player(level.getSpawnPosition());
//         Game game(level, player);

//         assert(!game.enemies.empty());

//         Enemy& enemy = game.enemies[0];

//         // Vérification de l'obstacle choisi
//         assert(level.getTile(3, 6) == TileType::Solid);
//         assert(level.getTile(4, 6) == TileType::Solid);

//         // On place l'ennemi juste à gauche du bloc solide (3,6),
//         // sur le sol, avec une vitesse vers la droite.
//         enemy.setPosition(Vec2(3.f * TILE_SIZE - enemy.getHitbox().width - 1.f,
//                                7.f * TILE_SIZE - enemy.getHitbox().height));
//         enemy.setVelocity(Vec2(ENEMY_VELOCITY_X, 0.f));

//         size_t oldSize = game.enemies.size();

//         game.updateEnemies(0.2f);

//         assert(game.enemies.size() == oldSize);
//         assert(game.enemies[0].isAlive() == true);

//         // Après collision avec le mur, l'ennemi doit repartir vers la gauche
//         assert(game.enemies[0].getVelocity().x < 0.f);

//         cout << "[TEST 18] - Aucune erreur detectee lors du rebond d'un ennemi contre le mur en (3,6)-(4,6)." << endl;
//     }

//     // =========================================================
//     // TEST 19 : updateEnemies() - ennemi hors limites basses
//     // Postconditions attendues :
//     // - un ennemi en dessous de la limite basse du niveau est éliminé
//     // =========================================================
//     {
//         Level level(levelFilePath);
//         Player player(level.getSpawnPosition());
//         Game game(level, player);

//         assert(!game.enemies.empty());

//         Enemy& enemy = game.enemies[0];
//         enemy.setPosition(Vec2(0.f, static_cast<float>(level.getHeight()) * TILE_SIZE + 10.f));

//         game.updateEnemies(0.f);

//         assert(enemy.isAlive() == false);

//         cout << "[TEST 19] - Aucune erreur detectee lors de l'elimination d'un ennemi hors limites basses." << endl;
//     }

//     // =========================================================
//     // TEST 20 : saveBestScore() / loadBestScore()
//     // Postconditions attendues :
//     // - saveBestScore() renvoie true si currentScore > bestScore
//     // - bestScore est mis à jour
//     // - un nouvel objet Game recharge correctement cette valeur
//     // =========================================================
//     {
//         Level level(levelFilePath);
//         Player player(level.getSpawnPosition());
//         Game game(level, player);

//         unsigned int oldBest = game.getBestScore();

//         game.updateCurrentScore(oldBest + 500);
//         bool changed = game.saveBestScore(level.getId());

//         assert(changed == true);
//         assert(game.getBestScore() == oldBest + 500);

//         Level level2(levelFilePath);
//         Player player2(level2.getSpawnPosition());
//         Game game2(level2, player2);

//         assert(game2.getBestScore() == oldBest + 500);

//         cout << "[TEST 20] - Aucune erreur detectee lors des appels a saveBestScore() et loadBestScore()." << endl;
//     }

//     cout << "[FIN] - Test de regression sur Game : OK !" << endl;
// }