#include "FireBall.h"
#include <cassert>
#include <iostream>

using namespace std;


FireBall::FireBall(const Vec2 & pos, const float ttl, const Facing dir) : timeToLive(ttl), state(FireBallState::Active) {
    
    assert(pos.x >= 0.f);
    assert(pos.y >= 0.f);
    assert(FIREBALL_WIDTH > 0.f);
    assert(FIREBALL_HEIGHT > 0.f);
    assert(FIREBALL_SPEED > 0.f);
    assert(ttl > 0.f);
    assert(dir == Facing::left || dir == Facing::right);

    position = pos;
    width = FIREBALL_WIDTH;
    height = FIREBALL_HEIGHT;
    facing = dir;
    velocity = Vec2((dir == Facing::right) ? FIREBALL_SPEED : -FIREBALL_SPEED, 0.f);    
}

float FireBall::getTimeToLive() const {
    return timeToLive;
}

bool FireBall::isActive() const {
    return state == FireBallState::Active;
}

void FireBall::decreaseTTL(const float dt){
    assert(dt > 0.f);
    if (timeToLive > dt) 
        timeToLive -= dt;
    else {
        timeToLive = 0.f; 
        eliminate();
    }
}

void FireBall::eliminate() {
    assert(state == FireBallState::Active);
    state = FireBallState::Expired;
}

void FireBall::testRegression() {

    cout << "[DEBUT] - Test de regression classe FireBall" << endl;

    // ===========================================
    // TEST 1 : constructeur avec direction right
    // Postconditions attendues :
    // - position correcte
    // - hitbox correcte
    // - direction correcte
    // - vitesse = +FIREBALL_SPEED sur x
    // - TTL correct
    // - fireball active
    // ===========================================
    Vec2 pos1(100.f, 200.f);
    float ttl1 = 3.f;
    FireBall f1(pos1, ttl1, Facing::right);

    assert(f1.getPosition().x == pos1.x);
    assert(f1.getPosition().y == pos1.y);

    Rect hitBox1 = f1.getHitbox();
    assert(hitBox1.x == pos1.x);
    assert(hitBox1.y == pos1.y);
    assert(hitBox1.width == FIREBALL_WIDTH);
    assert(hitBox1.height == FIREBALL_HEIGHT);

    assert(f1.getDir() == Facing::right);
    assert(f1.getVelocity().x == FIREBALL_SPEED);
    assert(f1.getVelocity().y == 0.f);

    assert(f1.getTimeToLive() == ttl1);
    assert(f1.isActive() == true);

    cout << "[TEST 1] - Aucune erreur detectee lors de l'appel au constructeur (dir = right)." << endl;

    // Sauvegarde état observable
    Vec2 oldPos1 = f1.getPosition();
    Vec2 oldVel1 = f1.getVelocity();
    Facing oldDir1 = f1.getDir();
    Rect oldHb1 = f1.getHitbox();

    // =========================
    // TEST 2 : decreaseTTL avec dt < ttl
    // Postconditions attendues :
    // - TTL diminue de dt
    // - fireball reste active
    // - position/vitesse/direction/hitbox inchangées
    // =========================
    f1.decreaseTTL(1.f);

    assert(f1.getTimeToLive() == 2.f);
    assert(f1.isActive() == true);

    assert(f1.getPosition().x == oldPos1.x);
    assert(f1.getPosition().y == oldPos1.y);

    assert(f1.getVelocity().x == oldVel1.x);
    assert(f1.getVelocity().y == oldVel1.y);

    assert(f1.getDir() == oldDir1);

    Rect hitBox1AfterDec = f1.getHitbox();
    assert(hitBox1AfterDec.x == oldHb1.x);
    assert(hitBox1AfterDec.y == oldHb1.y);
    assert(hitBox1AfterDec.width == oldHb1.width);
    assert(hitBox1AfterDec.height == oldHb1.height);

    cout << "[TEST 2] - Aucune erreur detectee lors de l'appel a decreaseTTL (dt < ttl)." << endl;

    // =========================
    // TEST 3 : decreaseTTL avec dt > ttl restant
    // Postconditions attendues :
    // - TTL devient 0
    // - fireball expire
    // - position/vitesse/direction/hitbox inchangées
    // =========================
    f1.decreaseTTL(3.f);

    assert(f1.getTimeToLive() == 0.f);
    assert(f1.isActive() == false);

    assert(f1.getPosition().x == oldPos1.x);
    assert(f1.getPosition().y == oldPos1.y);

    assert(f1.getVelocity().x == oldVel1.x);
    assert(f1.getVelocity().y == oldVel1.y);

    assert(f1.getDir() == oldDir1);

    Rect hitBox1Expired = f1.getHitbox();
    assert(hitBox1Expired.x == oldHb1.x);
    assert(hitBox1Expired.y == oldHb1.y);
    assert(hitBox1Expired.width == oldHb1.width);
    assert(hitBox1Expired.height == oldHb1.height);

    cout << "[TEST 3] - Aucune erreur detectee lors de l'appel a decreaseTTL (dt > ttl)." << endl;

    // =========================
    // TEST 4 : constructeur avec direction left
    // Postconditions attendues :
    // - position correcte
    // - hitbox correcte
    // - direction left
    // - vitesse = -FIREBALL_SPEED sur x
    // - TTL correct
    // - fireball active
    // =========================
    Vec2 pos2(50.f, 75.f);
    float ttl2 = 5.f;
    FireBall f2(pos2, ttl2, Facing::left);

    assert(f2.getPosition().x == pos2.x);
    assert(f2.getPosition().y == pos2.y);

    Rect hitBox2 = f2.getHitbox();
    assert(hitBox2.x == pos2.x);
    assert(hitBox2.y == pos2.y);
    assert(hitBox2.width == FIREBALL_WIDTH);
    assert(hitBox2.height == FIREBALL_HEIGHT);

    assert(f2.getDir() == Facing::left);
    assert(f2.getVelocity().x == -FIREBALL_SPEED);
    assert(f2.getVelocity().y == 0.f);

    assert(f2.getTimeToLive() == ttl2);
    assert(f2.isActive() == true);

    cout << "[TEST 4] - Aucune erreur detectee lors de l'appel au constructeur (dir = left)." << endl;

    // =========================
    // TEST 5 : eliminate()
    // Postconditions attendues :
    // - la fireball devient expirée
    // - TTL inchangé
    // - position/vitesse/direction/hitbox inchangées
    // =========================
    float oldTTL2 = f2.getTimeToLive();
    Vec2 oldPos2 = f2.getPosition();
    Vec2 oldVel2 = f2.getVelocity();
    Facing oldDir2 = f2.getDir();
    Rect oldHb2 = f2.getHitbox();

    f2.eliminate();

    assert(f2.isActive() == false);
    assert(f2.getTimeToLive() == oldTTL2);

    assert(f2.getPosition().x == oldPos2.x);
    assert(f2.getPosition().y == oldPos2.y);

    assert(f2.getVelocity().x == oldVel2.x);
    assert(f2.getVelocity().y == oldVel2.y);

    assert(f2.getDir() == oldDir2);

    Rect hitBox2New = f2.getHitbox();
    assert(hitBox2New.x == oldHb2.x);
    assert(hitBox2New.y == oldHb2.y);
    assert(hitBox2New.width == oldHb2.width);
    assert(hitBox2New.height == oldHb2.height);

    cout << "[TEST 5] - Aucune erreur detectee lors de l'appel a eliminate." << endl;

    cout << "[FIN] - Test de regression sur FireBall : OK !" << endl;
}