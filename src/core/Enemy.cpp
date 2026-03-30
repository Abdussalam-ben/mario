#include "Enemy.h"
#include <iostream>
#include <cassert> 

using namespace std;

Enemy::Enemy(const Vec2 & pos, const EnemyType t) : type(t), state(EnemyState::Alive), movingState(EnemyMovingState::step1), deltaTimeSinceLastMovingStateUpdate(0){

    assert(pos.x >= 0.f);
    assert(pos.y >= 0.f);
    assert(t == EnemyType::Goomba || t == EnemyType::Koopa);
    assert(ENEMY_WIDTH > 0.f);
    assert(ENEMY_HEIGHT > 0.f);

    position = pos;
    velocity = Vec2(ENEMY_VELOCITY_X, 0.f);
    width = ENEMY_WIDTH;
    height = ENEMY_HEIGHT;
    facing = Facing::right;
}


EnemyType Enemy::getType() const { 
    return type;
}

bool Enemy::isAlive() const {
    return state == EnemyState::Alive;
}

void Enemy::eliminate() {
    assert(state == EnemyState::Alive);
    state = EnemyState::Dead;
}

EnemyMovingState Enemy::getMovingState() const {
    assert(movingState == EnemyMovingState::step1 || 
           movingState == EnemyMovingState::step2);

    return movingState;
}

void Enemy::updateMovingState() {

    switch (movingState) {

        case EnemyMovingState::step1 :
            movingState = EnemyMovingState::step2;
            break;

        case EnemyMovingState::step2 :
            movingState = EnemyMovingState::step1;
            break;

        default : 
            movingState = EnemyMovingState::step1;
            break;
    }
}

unsigned int Enemy::getDeltaSinceLastMovingStateUpdate() const {
    return deltaTimeSinceLastMovingStateUpdate;
}

void Enemy::updateDeltaSinceLastMovingStateUpdate(const unsigned int newDelta) {
    deltaTimeSinceLastMovingStateUpdate = newDelta;
}


void Enemy::testRegression() {

    cout << "[DEBUT] - Test de régression classe Enemy" << endl;

    // ===============================================
    // TEST 1 : Construction Goomba
    // Postconditions testées :
    // - la position initiale est bien celle donnee
    // - le type est bien initialise
    // - l'ennemi est vivant apres construction
    // ===============================================

    Vec2 pos1(100.0f, 200.0f);
    Enemy e1(pos1, EnemyType::Goomba);

    assert(e1.getPosition().x == pos1.x);
    assert(e1.getPosition().y == pos1.y);
    assert(e1.getType() == EnemyType::Goomba);
    assert(e1.isAlive() == true);

    cout << "[TEST 1] - Aucune erreur détectée lors de la construction de Goomba." << endl;

    // On memorise les autres attributs
    Vec2 vel1_before = e1.getVelocity();
    Rect hitbox1_before = e1.getHitbox();
    Facing dir1_before = e1.getDir();

    // ===============================================
    // TEST 2 : eliminate() sur Goomba
    // Postconditions testees :
    // - l'ennemi devient mort
    // - le type ne change pas
    // - la position ne change pas
    // - la vitesse ne change pas
    // - la direction ne change pas
    // - la hitbox reste identique
    // ===============================================
    e1.eliminate();

    assert(e1.isAlive() == false);
    assert(e1.getType() == EnemyType::Goomba);

    assert(e1.getPosition().x == pos1.x);
    assert(e1.getPosition().y == pos1.y);

    assert(e1.getVelocity().x == vel1_before.x);
    assert(e1.getVelocity().y == vel1_before.y);

    assert(e1.getDir() == dir1_before);

    Rect hitbox1_after = e1.getHitbox();
    assert(hitbox1_after.x == hitbox1_before.x);
    assert(hitbox1_after.y == hitbox1_before.y);
    assert(hitbox1_after.width == hitbox1_before.width);
    assert(hitbox1_after.height == hitbox1_before.height);

    cout << "[TEST 2] - Aucune erreur détectée lors l'appel à eliminate sur Goomba." << endl;


    // ===============================================
    // TEST 3 : Construction Koopa
    // Postconditions testees :
    // - la position initiale est bien celle donnee
    // - le type est bien initialise
    // - l'ennemi est vivant apres construction
    // ===============================================
    Vec2 pos2(50.0f, 75.0f);
    Enemy e2(pos2, EnemyType::Koopa);

    assert(e2.getPosition().x == pos2.x);
    assert(e2.getPosition().y == pos2.y);
    assert(e2.getType() == EnemyType::Koopa);
    assert(e2.isAlive() == true);

    Vec2 vel2_before = e2.getVelocity();
    Rect hitbox2_before = e2.getHitbox();
    Facing dir2_before = e2.getDir();

    cout << "[TEST 3] - Aucune erreur détectée lors de la construction de Koopa." << endl;


    // ===============================================
    // TEST 4 : eliminate() sur Koopa
    // Postconditions testees :
    // - l'ennemi devient mort
    // - les autres attributs observables restent inchanges
    // ===============================================
    e2.eliminate();

    assert(e2.isAlive() == false);
    assert(e2.getType() == EnemyType::Koopa);

    assert(e2.getPosition().x == pos2.x);
    assert(e2.getPosition().y == pos2.y);

    assert(e2.getVelocity().x == vel2_before.x);
    assert(e2.getVelocity().y == vel2_before.y);

    assert(e2.getDir() == dir2_before);

    Rect hitbox2_after = e2.getHitbox();
    assert(hitbox2_after.x == hitbox2_before.x);
    assert(hitbox2_after.y == hitbox2_before.y);
    assert(hitbox2_after.width == hitbox2_before.width);
    assert(hitbox2_after.height == hitbox2_before.height);

    cout << "[TEST 4] - Aucune erreur détectée lors de l'appel à eliminate sur Koopa." << endl;


    cout << "[FIN] - Test de regression sur Enemy : OK !" << endl;
}