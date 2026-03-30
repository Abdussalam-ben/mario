#include "Player.h"
#include <iostream>
#include <cassert>

using namespace std;

Player::Player(const Vec2& pos) : lives(PLAYER_LIVES), isJumping(false),state(PlayerState::small), invulnerable(false), invulnerabilityTimer(0.f), movingState(PlayerMovingState::notMoving), deltaTimeSinceLastMovingStateUpdate(0){
    
    assert(pos.x >= 0.f);
    assert(pos.y >= 0.f);
    assert(PLAYER_LIVES > 0);
    assert(PLAYER_WIDTH > 0.f);
    assert(PLAYER_HEIGHT > 0.f);

    position = pos;
    velocity = Vec2(0.f, 0.f);
    width = PLAYER_WIDTH; 
    height = PLAYER_HEIGHT; 
    facing = Facing::right;
}




unsigned int Player::getLives() const {
    return lives;
}

PlayerState Player::getState() const {
    assert (state == PlayerState::small || state == PlayerState::tall ||state == PlayerState::fire);
    return state;
}

bool Player::canJump() const {
    return !isJumping;
}

bool Player::isStaticHorizontally() const {
    return velocity.x == 0.f;
}

bool Player::canShootFireBall() const {
    return state == PlayerState::fire;
}

bool Player::isInvulnerable() const {
    return invulnerable;
}

void Player::updateInvulnerability(const float dt) {
    assert(dt >= 0.f);
    if (invulnerable) {
        invulnerabilityTimer -= dt;
        if (invulnerabilityTimer <= 0.f) {
            invulnerabilityTimer = 0.f;
            invulnerable = false;
        }
    }
}



void Player::setState(const PlayerState newState) {
    assert(newState == PlayerState::small || newState == PlayerState::tall ||newState == PlayerState::fire);
    state = newState;
    assert(state == newState);
    if (state == PlayerState::tall || state == PlayerState::fire) {
        float delta = TALL_PLAYER_HEIGHT - height;
        height = TALL_PLAYER_HEIGHT;
        position.y -= delta; // on remonte le joueur pour que ses pieds restent à la même position (sinon ils peuvent se retrouver sous le sol -> le joueur perd une vie)
    }

    else {
        float delta = height - PLAYER_HEIGHT;
        height = PLAYER_HEIGHT;
        position.y += delta; // on redescend le joueur
    }
}

void Player::updateJumpingState(const bool onGround) {
    isJumping = !onGround;
}

void Player::jump(){

    assert(JUMP_SPEED > 0.f); // on est dans un repère type SDL donc -JUMP_SPEED doit être négatif 
    
    if (!isJumping){
        Vec2 jumpForce(0.f, -JUMP_SPEED);
        updateVelocity(jumpForce);
        isJumping = true;
        //[DEBUG] cout << "Vy dans jump = " << getVelocity().y << endl;
    }


}

void Player::respawn(const Vec2& spawnPos) {
    assert(spawnPos.x >= 0.f);
    assert(spawnPos.y >= 0.f);

    position = spawnPos;
    velocity = Vec2(0.f, 0.f);
    isJumping = false;
    facing = Facing::right;
    invulnerable = false;
    invulnerabilityTimer = 0.f;
}

void Player::takeDamage() {

    assert(PLAYER_INVULNERABILITY_DURATION >= 0.f);

    if (invulnerable) return;

    if (state == PlayerState::fire) {
        setState(PlayerState::tall);
    }
    else if (state == PlayerState::tall) {
        setState(PlayerState::small);
    }
    else { // small
        loseLife();
    }

    invulnerable = true;
    invulnerabilityTimer = PLAYER_INVULNERABILITY_DURATION;
}

void Player::loseLife() {

    assert(lives > 0);

    if (lives > 0)
        lives--;
}

PlayerMovingState Player::getMovingState() const {
    assert(movingState == PlayerMovingState::notMoving || 
           movingState == PlayerMovingState::step1 || 
           movingState == PlayerMovingState::step2 || 
           movingState == PlayerMovingState::step3);

    return movingState;
}

void Player::updateMovingState() {

    switch (movingState) {

        case PlayerMovingState::notMoving : 
            movingState = PlayerMovingState::step1;
            break;

        
        case PlayerMovingState::step1 : 
            movingState = PlayerMovingState::step2;
            break;

        case PlayerMovingState::step2 : 
            movingState = PlayerMovingState::step3;
            break;

        case PlayerMovingState::step3 : 
            movingState = PlayerMovingState::step1;
            break;

        default:
            break;
        
    }
}

unsigned int Player::getDeltaSinceLastMovingStateUpdate() const {
    return deltaTimeSinceLastMovingStateUpdate;
}

void Player::updateDeltaSinceLastMovingStateUpdate(const unsigned int newDelta) {
    deltaTimeSinceLastMovingStateUpdate = newDelta;
}

void Player::testRegression() {

    cout << "[DEBUT] - Test de regression classe Player" << endl;

    // =========================
    // TEST 1 : constructeur
    // Postconditions attendues :
    // - la position initiale est bien celle passée en paramètre
    // - la vitesse initiale est nulle
    // - la direction initiale est right
    // - le nombre de vies initial vaut PLAYER_LIVES
    // - l'état initial est small
    // - le joueur peut sauter
    // - le joueur ne peut pas tirer de boule de feu
    // - le joueur n'est pas invulnérable
    // - la hitbox est correctement initialisée
    // =========================
    Vec2 posInit(120.f, 300.f);
    Player p(posInit);

    assert(p.getPosition().x == posInit.x);
    assert(p.getPosition().y == posInit.y);
    assert(p.getVelocity().x == 0.f);
    assert(p.getVelocity().y == 0.f);
    assert(p.getDir() == Facing::right);

    assert(p.getLives() == PLAYER_LIVES);
    assert(p.getState() == PlayerState::small);

    assert(p.canJump() == true);
    assert(p.canShootFireBall() == false);
    assert(p.isInvulnerable() == false);

    Rect hb = p.getHitbox();
    assert(hb.x == posInit.x);
    assert(hb.y == posInit.y);
    assert(hb.width == PLAYER_WIDTH);
    assert(hb.height == PLAYER_HEIGHT);

    cout << "[TEST 1] - Aucune erreur detectee lors de l'appel au constructeur de Player." << endl;

    // =========================
    // TEST 2 : setState + canShootFireBall
    // Postconditions attendues :
    // - l'état du joueur devient celui passé en paramètre
    // - canShootFireBall() renvoie true si et seulement si l'état est fire
    // =========================
    p.setState(PlayerState::tall);
    assert(p.getState() == PlayerState::tall);
    assert(p.canShootFireBall() == false);

    p.setState(PlayerState::fire);
    assert(p.getState() == PlayerState::fire);
    assert(p.canShootFireBall() == true);

    p.setState(PlayerState::small);
    assert(p.getState() == PlayerState::small);
    assert(p.canShootFireBall() == false);

    cout << "[TEST 2] - Aucune erreur detectee lors de l'appel a setState et canShootFireBall." << endl;

    // =========================
    // TEST 3 : updateJumpingState
    // Postconditions attendues :
    // - si onGround == true, le joueur n'est plus considéré en saut
    // - si onGround == false, le joueur est considéré en saut
    // - canJump() reflète correctement l'état de saut
    // =========================
    p.updateJumpingState(true);
    assert(p.canJump() == true);

    p.updateJumpingState(false);
    assert(p.canJump() == false);

    cout << "[TEST 3] - Aucune erreur detectee lors de l'appel a updateJumpingState." << endl;

    // =========================
    // TEST 4 : jump
    // Postconditions attendues :
    // - le joueur ne peut plus sauter immédiatement après l'appel
    // - la vitesse horizontale reste inchangée
    // - la vitesse verticale devient -JUMP_SPEED
    // =========================
    p.setVelocity(Vec2(0.f, 0.f));
    p.updateJumpingState(true);
    p.jump();

    assert(p.canJump() == false);
    assert(p.getVelocity().x == 0.f);
    assert(p.getVelocity().y == -JUMP_SPEED);

    cout << "[TEST 4] - Aucune erreur detectee lors de l'appel a jump." << endl;

    // =========================
    // TEST 5 : respawn
    // Postconditions attendues :
    // - la position devient celle passée en paramètre
    // - la vitesse devient nulle
    // - la direction devient right
    // - le joueur n'est plus considéré en saut
    // =========================
    Vec2 spawnPos(50.f, 80.f);
    p.setVelocity(Vec2(12.f, -3.f));
    p.updateJumpingState(false);
    p.respawn(spawnPos);

    assert(p.getPosition().x == spawnPos.x);
    assert(p.getPosition().y == spawnPos.y);
    assert(p.getVelocity().x == 0.f);
    assert(p.getVelocity().y == 0.f);
    assert(p.getDir() == Facing::right);
    assert(p.canJump() == true);

    cout << "[TEST 5] - Aucune erreur detectee lors de l'appel a respawn." << endl;

    // =========================
    // TEST 6 : loseLife
    // Postconditions attendues :
    // - le nombre de vies diminue de 1
    // =========================
    unsigned int oldLives = p.getLives();
    p.loseLife();
    assert(p.getLives() == oldLives - 1);

    cout << "[TEST 6] - Aucune erreur detectee lors de l'appel a loseLife." << endl;

    // =========================
    // TEST 7.1 : takeDamage depuis fire
    // Postconditions attendues :
    // - l'état fire devient tall
    // - le nombre de vies reste inchangé
    // - le joueur devient invulnérable
    // =========================
    p.setState(PlayerState::fire);
    unsigned int livesBefore = p.getLives();
    p.takeDamage();

    assert(p.getState() == PlayerState::tall);
    assert(p.getLives() == livesBefore);
    assert(p.isInvulnerable() == true);

    cout << "[TEST 7.1] - Aucune erreur detectee lors de l'appel a takeDamage depuis fire." << endl;

    // =========================
    // TEST 7.2 : takeDamage pendant invulnérabilité
    // Postconditions attendues :
    // - aucun dégât supplémentaire n'est appliqué
    // - l'état reste inchangé
    // - le nombre de vies reste inchangé
    // - le joueur reste invulnérable
    // =========================
    PlayerState oldState = p.getState();
    livesBefore = p.getLives();
    p.takeDamage();

    assert(p.getState() == oldState);
    assert(p.getLives() == livesBefore);
    assert(p.isInvulnerable() == true);

    cout << "[TEST 7.2] - Aucune erreur detectee : takeDamage est bien ignore pendant l'invulnerabilite." << endl;

    // =========================
    // TEST 7.3 : updateInvulnerability
    // Postconditions attendues :
    // - lorsque la durée d'invulnérabilité est écoulée, le joueur redevient vulnérable
    // =========================
    p.updateInvulnerability(PLAYER_INVULNERABILITY_DURATION);
    assert(p.isInvulnerable() == false);

    cout << "[TEST 7.3] - Aucune erreur detectee lors de l'appel a updateInvulnerability." << endl;

    // =========================
    // TEST 7.4 : takeDamage depuis tall
    // Postconditions attendues :
    // - l'état tall devient small
    // - le nombre de vies reste inchangé
    // - le joueur devient invulnérable
    // =========================
    p.setState(PlayerState::tall);
    livesBefore = p.getLives();
    p.takeDamage();

    assert(p.getState() == PlayerState::small);
    assert(p.getLives() == livesBefore);
    assert(p.isInvulnerable() == true);

    cout << "[TEST 7.4] - Aucune erreur detectee lors de l'appel a takeDamage depuis tall." << endl;

    // Fin invulnérabilité
    p.updateInvulnerability(PLAYER_INVULNERABILITY_DURATION);
    assert(p.isInvulnerable() == false);

    // =========================
    // TEST 7.5 : takeDamage depuis small
    // Postconditions attendues :
    // - l'état reste small
    // - le nombre de vies diminue de 1
    // - le joueur devient invulnérable
    // =========================
    p.setState(PlayerState::small);
    livesBefore = p.getLives();
    p.takeDamage();

    assert(p.getState() == PlayerState::small);
    assert(p.getLives() == livesBefore - 1);
    assert(p.isInvulnerable() == true);

    cout << "[TEST 7.5] - Aucune erreur detectee lors de l'appel a takeDamage depuis small." << endl;

    cout << "[FIN] - Test de regression sur Player : OK !" << endl;
}