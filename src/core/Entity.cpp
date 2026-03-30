#include "Entity.h"
#include <cassert>
#include <iostream>

using namespace std;



Entity::Entity(): position(), velocity(), width(0.f), height(0.f), facing(Facing::right) {}

Entity::~Entity() {}


// NB : aucun test de précondition strict n'est imposé dans Entity::getPosition(),
// car cette classe est une classe de base générique.
// Une entité peut légitimement avoir une position négative,
// être temporairement en dehors du niveau selon le contexte du jeu.

Vec2 Entity::getPosition() const {
    //assert(position.x >= 0.f);
    //assert(position.y >= 0.f);
    return position;
}

Vec2 Entity::getVelocity() const {
    return velocity;
}

Rect Entity::getHitbox() const {
    assert(width >= 0.f);
    assert(height >= 0.f);
    return Rect(position.x, position.y, width, height);
}

Facing Entity::getDir() const {
    assert(facing == Facing::left || facing == Facing::right);
    return facing;
}

void Entity::setDirection(const Facing dir) {
    //assert(dir == Facing::left || dir == Facing::right);
    facing = dir;
}

void Entity::updateVelocity(const Vec2& vel) {
    Vec2 oldVelocity = velocity;
    velocity += vel;
    assert(velocity.x == oldVelocity.x + vel.x);
    assert(velocity.y == oldVelocity.y + vel.y);
}

void Entity::setPosition(const Vec2& pos) {
    //assert(pos.x >= 0.f);
    //assert(pos.y >= 0.f);
    position = pos;

}

void Entity::setVelocity(const Vec2& vel) {
    velocity = vel;
    
}

void Entity::testRegression() {

    cout << "[DEBUT] - Test de regression classe Entity" << endl;

    // =========================================
    // TEST 1 : constructeur par défaut
    // Postconditions attendues :
    // - position = (0,0)
    // - vitesse = (0,0)
    // - dimensions = 0
    // - direction = right
    // =========================================
    Entity e;

    assert(e.getPosition().x == 0.f);
    assert(e.getPosition().y == 0.f);

    assert(e.getVelocity().x == 0.f);
    assert(e.getVelocity().y == 0.f);

    assert(e.getDir() == Facing::right);

    Rect hb0 = e.getHitbox();
    assert(hb0.x == 0.f);
    assert(hb0.y == 0.f);
    assert(hb0.width == 0.f);
    assert(hb0.height == 0.f);

    cout << "[TEST 1] - Aucune erreur detectee lors de l'appel au constructeur de Entity." << endl;

    // =========================================
    // TEST 2 : setPosition()
    // Postconditions attendues :
    // - position modifiée correctement
    // - hitbox repositionnée
    // - vitesse inchangée
    // =========================================
    Vec2 oldVel = e.getVelocity();
    Vec2 pos1(12.f, 34.f);
    e.setPosition(pos1);

    assert(e.getPosition().x == 12.f);
    assert(e.getPosition().y == 34.f);

    assert(e.getVelocity().x == oldVel.x);
    assert(e.getVelocity().y == oldVel.y);

    Rect hb1 = e.getHitbox();
    assert(hb1.x == 12.f);
    assert(hb1.y == 34.f);
    assert(hb1.width == 0.f);
    assert(hb1.height == 0.f);

    cout << "[TEST 2] - Aucune erreur detectee lors de l'appel a setPosition." << endl;

    // =========================================
    // TEST 3 : setVelocity()
    // Postconditions attendues :
    // - vitesse remplacée correctement
    // - position inchangée
    // =========================================
    Vec2 oldPos = e.getPosition();
    Vec2 vel1(5.f, -3.f);
    e.setVelocity(vel1);

    assert(e.getVelocity().x == 5.f);
    assert(e.getVelocity().y == -3.f);

    assert(e.getPosition().x == oldPos.x);
    assert(e.getPosition().y == oldPos.y);

    cout << "[TEST 3] - Aucune erreur detectee lors de l'appel a setVelocity." << endl;

    // =========================================
    // TEST 4 : updateVelocity()
    // Postconditions attendues :
    // - vitesse incrémentée correctement
    // - position inchangée
    // =========================================
    oldPos = e.getPosition();
    Vec2 addedVel(2.f, 7.f);
    e.updateVelocity(addedVel);

    assert(e.getVelocity().x == 7.f);
    assert(e.getVelocity().y == 4.f);

    assert(e.getPosition().x == oldPos.x);
    assert(e.getPosition().y == oldPos.y);

    cout << "[TEST 4] - Aucune erreur detectee lors de l'appel a updateVelocity." << endl;

    // =========================================
    // TEST 5 : setDirection()
    // Postconditions attendues :
    // - direction modifiée correctement
    // - position et vitesse inchangées
    // =========================================
    oldPos = e.getPosition();
    oldVel = e.getVelocity();

    e.setDirection(Facing::left);
    assert(e.getDir() == Facing::left);
    assert(e.getPosition().x == oldPos.x);
    assert(e.getPosition().y == oldPos.y);
    assert(e.getVelocity().x == oldVel.x);
    assert(e.getVelocity().y == oldVel.y);

    e.setDirection(Facing::right);
    assert(e.getDir() == Facing::right);
    assert(e.getPosition().x == oldPos.x);
    assert(e.getPosition().y == oldPos.y);
    assert(e.getVelocity().x == oldVel.x);
    assert(e.getVelocity().y == oldVel.y);

    cout << "[TEST 5] - Aucune erreur detectee lors de l'appel a setDirection." << endl;

    cout << "[FIN] - Test de regression sur Entity : OK !" << endl;
}