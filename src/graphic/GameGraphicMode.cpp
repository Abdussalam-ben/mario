#include "GameGraphicMode.h"
#include <vector>
#include <iostream>

using namespace std;

GameGraphicMode::GameGraphicMode(SDLContext & c, TextureManager & t) : context(&c), textures(&t), game(nullptr), running(true){}

GameGraphicMode::~GameGraphicMode() {}

void GameGraphicMode::setGame(Game& g) {
    game = &g;
}


int GameGraphicMode::computeCameraX() {
    int cameraX;
    Rect playerHitBox = game->getPlayer().getHitbox();
    int playerX = static_cast<int>(playerHitBox.x);
    int playerWidth = static_cast<int>(playerHitBox.width);
    int levelWidthPx = static_cast<int>(game->getLevel().getWidth() * (unsigned int)TILE_SIZE);

    cameraX = playerX - (WINDOW_NES_WIDTH - playerWidth) / 2;

    if (cameraX < 0)
        cameraX = 0;

    if (cameraX > (int)(levelWidthPx - WINDOW_NES_WIDTH))
        cameraX = levelWidthPx - WINDOW_NES_WIDTH;

    return cameraX;

}

void GameGraphicMode::renderBackGround() {
    SDL_Renderer * renderer = context->getRenderer();
    SDL_SetRenderDrawColor(renderer, 92, 148, 252, 255);
    SDL_RenderClear(renderer);
    
}


void GameGraphicMode::renderPlayer() {
    Player& p = game->getPlayer(); 
    Rect playerHitBox = p.getHitbox();
    
    SDL_Rect playerRect;
    playerRect.x = (int)playerHitBox.x - computeCameraX(); 
    playerRect.y = (int)playerHitBox.y;
    playerRect.w = (int)playerHitBox.width;
    playerRect.h = (int)playerHitBox.height;

    Facing playerDirection = p.getDir();
    SDL_Texture* playerTexture = nullptr;

    string playerStateStr;
    string playerDirStr;
    string playerActionStr;
    string spritePath = SPRITES_FOLDER;

    playerDirection == Facing::left ? playerDirStr = "leftdir" : playerDirStr = "rightdir";


    // Le cas où le joueur a été touché
    
    if (p.isInvulnerable()) { // partie permettant de faire clignonter le rendu player quand il a été touché par un ennemi -> on affiche la texture toute les 100 ms
        Uint32 now = SDL_GetTicks();
        if ((now / 100) % 2 == 0) 
            return; //on n'effectue pas le rendu joueur cette frame
    }

    switch (p.getState()) {

            case PlayerState::small : 
                playerStateStr = "small_mario_";
                break;

            case PlayerState::tall : 
                playerStateStr = "tall_mario_";
                break;

            case PlayerState::fire : 
                playerStateStr = "fire_mario_";
                break;
            
            default : 
                break;
    }

    // 1) Saut 


    if (!p.canJump()) { // le joueur est en train de sauter
        
        playerActionStr = "jumping_";
        spritePath += playerStateStr + playerActionStr + playerDirStr + ".png";
        playerTexture = textures->getTexture(spritePath);
        
        if (playerTexture != nullptr)
            SDL_RenderCopy(context->getRenderer(), playerTexture, nullptr, &playerRect);

        return;
    }

    // 2) Immobile

    if (p.isStaticHorizontally()) {
        playerActionStr = "initial";
        spritePath += playerStateStr + playerActionStr + ".png";
        playerTexture = textures->getTexture(spritePath);


        if (playerTexture != nullptr)
            SDL_RenderCopy(context->getRenderer(), playerTexture, nullptr, &playerRect);

        return;
    }

    // 3) Marche — mise à jour du cycle d'animation si le timer est écoulé

    unsigned int now = (unsigned int) SDL_GetTicks();
    if (now - p.getDeltaSinceLastMovingStateUpdate() >= MOVING_STATE_UPDATE_TIMER) {
        p.updateDeltaSinceLastMovingStateUpdate((unsigned int)now);
        p.updateMovingState(); // on met à jour 
    }

    string playerStepStr;
    playerActionStr = "walking_";

    // lecture de l'état après la mise à jour éventuelle
    switch (p.getMovingState()) {

        case PlayerMovingState::step1:
            playerStepStr = "_step1";
            break;

        case PlayerMovingState::step2:
            playerStepStr = "_step2";
            break;

        case PlayerMovingState::step3:
            playerStepStr = "_step3";
            break;

        default:
            break;
    }

    spritePath += playerStateStr + playerActionStr + playerDirStr + playerStepStr + ".png";
    playerTexture = textures->getTexture(spritePath);

    if (playerTexture != nullptr)
        SDL_RenderCopy(context->getRenderer(), playerTexture, nullptr, &playerRect);
}

void GameGraphicMode::renderEnemies() {
    SDL_Renderer * renderer = context->getRenderer(); 

    vector<Enemy> & enemies = game->getEnemies();
    vector<Enemy>::iterator it;
    int cameraX = computeCameraX();

    // 1) Itération sur l'ensemble des ennemies du niveau 
    for (it = enemies.begin(); it != enemies.end(); it++) {
        
        Enemy & enemy = *it;
        if (!enemy.isAlive()) continue; // si l'ennemi est mort, on passe à l'itération suivante

        // 2) On récupère les données sur l'ennemi courant
        Rect enemyHitBox = enemy.getHitbox();
    
        SDL_Rect enemyRect;
        enemyRect.x = (int)enemyHitBox.x - cameraX;
        enemyRect.y = (int)enemyHitBox.y;
        enemyRect.w = (int)enemyHitBox.width;
        enemyRect.h = (int)enemyHitBox.height;

        Facing enemyDir = enemy.getDir();
        SDL_Texture* enemyTexture = nullptr;

        // 3) mise à jour du cycle d'animation si le timer est écoulé
        unsigned int now = (unsigned int) SDL_GetTicks();
        if (now - enemy.getDeltaSinceLastMovingStateUpdate() >= MOVING_STATE_UPDATE_TIMER) {
            enemy.updateDeltaSinceLastMovingStateUpdate((unsigned int)now);
            enemy.updateMovingState(); // on met à jour 
        }

        // cas 1 : Goomba 

        if (enemy.getType() == EnemyType::Goomba){
            
            switch (enemy.getMovingState()) {

                case EnemyMovingState::step1 :
                    enemyTexture = textures->getTexture("assets/sprites/goomba_step_1.png");
                    break;

                case EnemyMovingState::step2 :
                    enemyTexture = textures->getTexture("assets/sprites/goomba_step_2.png");
                    break;

                default : 
                    enemyTexture = textures->getTexture("assets/sprites/goomba_step_1.png");
                    break;
            }
        }

        // cas 2 : Koopa 

        else {
            switch (enemy.getMovingState()) {

                case EnemyMovingState::step1 : 
                    enemyTexture = textures->getTexture(enemyDir == Facing::left ? "assets/sprites/koopa_leftdir_step_1.png" : "assets/sprites/koopa_rightdir_step_1.png");
                    break;

                case EnemyMovingState::step2 : 
                    enemyTexture = textures->getTexture(enemyDir == Facing::left ? "assets/sprites/koopa_leftdir_step_2.png" : "assets/sprites/koopa_rightdir_step_2.png");
                    break;

                default : 
                    enemyTexture = textures->getTexture(enemyDir == Facing::left ? "assets/sprites/koopa_leftdir_step_1.png" : "assets/sprites/koopa_rightdir_step_1.png");
                    break;
 
            }
        }

        if (enemyTexture != nullptr)
            SDL_RenderCopy(renderer, enemyTexture, nullptr, &enemyRect);
        
    }
}


void GameGraphicMode::renderItems() {

    SDL_Renderer * renderer = context->getRenderer(); 
    vector<Item> & items = game->getItems();
    vector<Item>::iterator it;
    int cameraX = computeCameraX();

    for (it = items.begin(); it != items.end(); it++) {


        Item & item = *it;

        if (!item.isAvailable())
            continue; 

        Rect itemHitBox = item.getHitbox();
    
        SDL_Rect itemRect;
        itemRect.x = (int)itemHitBox.x - cameraX;
        itemRect.y = (int)itemHitBox.y;
        itemRect.w = (int)itemHitBox.width;
        itemRect.h = (int)itemHitBox.height;

        
        SDL_Texture* itemTexture = nullptr;

        
        switch(item.getType()) {

            case ItemType::Coin :
                itemTexture = textures->getTexture("assets/sprites/coin.png");
                break;

            case ItemType::Mushroom :
                itemTexture = textures->getTexture("assets/sprites/mushroom.png");
                break;

            case ItemType::FireFlower : 
                itemTexture = textures->getTexture("assets/sprites/fireflower.png");
                break;

            default :
                itemTexture = nullptr;
                break;

        }

        if (itemTexture != nullptr)
            SDL_RenderCopy(renderer, itemTexture, nullptr, &itemRect);
    }


}


void GameGraphicMode::renderMysteryTiles() {

    SDL_Renderer * renderer = context->getRenderer(); 
    vector<MysteryTile> & mysteryTiles = game->getMysteryTiles();
    vector<MysteryTile>::iterator it;
    int cameraX = computeCameraX();

    for (it = mysteryTiles.begin(); it != mysteryTiles.end(); it++) {

        MysteryTile & mt = *it;
        Rect mtHitBox= mt.getHitbox();
    
        SDL_Rect mtRect;
        mtRect.x = (int)mtHitBox.x - cameraX;
        mtRect.y = (int)mtHitBox.y;
        mtRect.w = (int)mtHitBox.width;
        mtRect.h = (int)mtHitBox.height;

        
        SDL_Texture* mtTexture = nullptr;

        // 3) mise à jour du cycle d'animation si le timer est écoulé
        unsigned int now = (unsigned int) SDL_GetTicks();
        if (now - mt.getDeltaSinceLastFrameUpdate() >= MOVING_STATE_UPDATE_TIMER) {
            mt.updateDeltaSinceLastFrameUpdate((unsigned int)now);
            mt.updateAnimFrame(); // on met à jour 
        }

        switch (mt.getAnimFrame()) {

            case MysteryTileFrame::availableStep1: 
                mtTexture = textures->getTexture("assets/sprites/mysterytile_available_step_1.png");
                break;

            case MysteryTileFrame::availableStep2: 
                mtTexture = textures->getTexture("assets/sprites/mysterytile_available_step_2.png");
                break;

            case MysteryTileFrame::availableStep3: 
                mtTexture = textures->getTexture("assets/sprites/mysterytile_available_step_3.png");
                break;

            case MysteryTileFrame::collected: 
                mtTexture = textures->getTexture("assets/sprites/mysterytile_collected.png");
                break;

            default:
                mtTexture = textures->getTexture("assets/sprites/mysterytile_available_step_1.png");
                break;
        }

        SDL_RenderCopy(renderer, mtTexture, nullptr, &mtRect);

    }

}


void GameGraphicMode::renderMap() {
    Level l = game->getLevel();
    unsigned int levelWidth = l.getWidth();
    unsigned int levelHeight = l.getHeight();

    int cameraX = computeCameraX();
    
    SDL_Rect tileRect;
    SDL_Texture * tileTexture = nullptr;

    for (unsigned int y = 0; y<levelHeight; y++){
        for (unsigned int x = 0; x<levelWidth; x++){
            tileRect.x = x * 16 - cameraX;
            tileRect.y = y * 16;
            tileRect.w = 16;
            tileRect.h = 16;
            switch(l.getTile(x, y)) {

                case TileType::Ground : 
                    tileTexture = textures->getTexture("assets/sprites/ground.png");
                    break;

                case TileType::Breakable : 
                    tileTexture = textures->getTexture("assets/sprites/breakable.png");
                    break;

                case TileType::Unbreakable : 
                    tileTexture = textures->getTexture("assets/sprites/unbreakable.png");
                    break;

                case TileType::Pipe : // revoir l'affichage dans GAME !!!
                    tileTexture = textures->getTexture("assets/sprites/pipe.png");
                    break;

                default : 
                    tileTexture = nullptr;
                    break;
                    

                
            }

            if (tileTexture != nullptr)
                        SDL_RenderCopy(context->getRenderer(), tileTexture, nullptr, &tileRect);
            
        }
    }
}






void GameGraphicMode::renderGame() {
    
    renderBackGround();
    renderMap();
    renderEnemies();
    renderMysteryTiles();
    renderItems();
    renderPlayer();
    
    
    SDL_RenderPresent(context->getRenderer());

}







void GameGraphicMode::run_loop() {
    bool quit = false;
    UserInput input;
    SDL_Event event;
    // cout << "spawn x=" << game->getPlayer().getHitbox().x 
    // << " y=" << game->getPlayer().getHitbox().y << endl;
    while (!quit) {
        while (SDL_PollEvent(&event)) {

            switch (event.type) {
                case SDL_QUIT:
                    quit = true;
                    break;

                case SDL_KEYDOWN:
                    if (event.key.repeat == 0) { // ignore l'auto-repeat : sans ça, SDK génère plusieurs événements de type KEYDOWN si on maintient la touche enfoncée. 
                        switch (event.key.keysym.sym) {
                            case SDLK_ESCAPE:
                                quit = true;
                                break;

                            case SDLK_SPACE:
                                input.jump = true;   
                                break;

                            case SDLK_q:
                                input.left = true;
                                break;

                            case SDLK_d:
                                input.right = true;
                                break;

                            default:
                                break;
                        }
                    }
                    break;

                case SDL_KEYUP: // traiter le relachement de la touche permet d'éviter que l'input reste true. 
                    switch (event.key.keysym.sym) {
                        case SDLK_q:
                            input.left = false;
                            break;

                        case SDLK_d:
                            input.right = false;
                            break;

                        default:
                            break;
                    }
                    break;

                default:
                    break;
            }
        }

        game->updatePlayer(FRAME_TIME, input);
        game->updateEnemies(FRAME_TIME);
        game->updateItems();
        // game->updateMysteryTiles();
        game->handleCollisionsPlayerEnemies();

        // le saut ne doit valoir vrai qu'une seule frame
        input.jump = false;

        renderGame();
        SDL_Delay(1000 / 60);
    }
}

