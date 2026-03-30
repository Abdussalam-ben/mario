#include "Item.h"
#include <cassert>
#include <iostream>

using namespace std;

Item::Item(const Vec2& pos, const ItemType t) : type(t), state(ItemState::Available){
    
    assert(pos.x >= 0.f);
    assert(pos.y >= 0.f);
    assert(t == ItemType::Coin || t == ItemType::Mushroom || t == ItemType::FireFlower);
    // assert(ITEM_WIDTH > 0.f);
    // assert(ITEM_HEIGHT > 0.f);

    position = pos;
    velocity = Vec2();
    if (t == ItemType::Coin) {
        width = COIN_WIDTH;
        height = COIN_HEIGHT;
    }

    else if (t == ItemType::Mushroom) {
        width = MUSHROOM_WIDTH;
        height = MUSHROOM_HEIGHT;
    }

    else {
        width = FLOWER_WIDTH;
        height = FLOWER_HEIGHT;
    }
    facing = Facing::left; // on initialise quand même la valeur de facing même si on ne l'utilisera pas pour Item. 
}


ItemType Item::getType() const {
    return type;
}

bool Item::isAvailable() const {
    return state == ItemState::Available;
}

void Item::collect() {
    assert(state == ItemState::Available);
    state = ItemState::Collected;
}

// void Item::testRegression() {

//     cout << "[DEBUT] - Test de regression classe Item" << endl;

//     // =================================
//     // TEST 1 : constructeur Coin
//     // Postconditions attendues :
//     // - position correcte
//     // - type correct
//     // - item disponible
//     // - vitesse nulle
//     // - direction left
//     // - hitbox correcte
//     // =================================
//     Vec2 pos1(100.f, 200.f);
//     Item i1(pos1, ItemType::Coin);

//     assert(i1.getPosition().x == pos1.x);
//     assert(i1.getPosition().y == pos1.y);

//     assert(i1.getType() == ItemType::Coin);
//     assert(i1.isAvailable() == true);

//     assert(i1.getVelocity().x == 0.f);
//     assert(i1.getVelocity().y == 0.f);

//     assert(i1.getDir() == Facing::left);

//     Rect hb1 = i1.getHitbox();
//     assert(hb1.x == pos1.x);
//     assert(hb1.y == pos1.y);
//     assert(hb1.width == ITEM_WIDTH);
//     assert(hb1.height == ITEM_HEIGHT);

//     cout << "[TEST 1] - Aucune erreur detectee lors de l'appel au constructeur (type = Coin)." << endl;

//     // Sauvegarde avant collect()
//     Vec2 oldPos1 = i1.getPosition();
//     Vec2 oldVel1 = i1.getVelocity();
//     Facing oldDir1 = i1.getDir();
//     Rect oldHb1 = i1.getHitbox();
//     ItemType oldType1 = i1.getType();

//     // =================================
//     // TEST 2 : collect() sur Coin
//     // Postconditions attendues :
//     // - item non disponible
//     // - autres attributs observables inchangés
//     // =================================
//     i1.collect();

//     assert(i1.isAvailable() == false);
//     assert(i1.getType() == oldType1);

//     assert(i1.getPosition().x == oldPos1.x);
//     assert(i1.getPosition().y == oldPos1.y);

//     assert(i1.getVelocity().x == oldVel1.x);
//     assert(i1.getVelocity().y == oldVel1.y);

//     assert(i1.getDir() == oldDir1);

//     Rect hb1After = i1.getHitbox();
//     assert(hb1After.x == oldHb1.x);
//     assert(hb1After.y == oldHb1.y);
//     assert(hb1After.width == oldHb1.width);
//     assert(hb1After.height == oldHb1.height);

//     cout << "[TEST 2] - Aucune erreur detectee lors de l'appel a collect() sur Coin." << endl;

//     // =================================
//     // TEST 3 : constructeur Mushroom
//     // =================================
//     Vec2 pos2(50.f, 75.f);
//     Item i2(pos2, ItemType::Mushroom);

//     assert(i2.getPosition().x == pos2.x);
//     assert(i2.getPosition().y == pos2.y);

//     assert(i2.getType() == ItemType::Mushroom);
//     assert(i2.isAvailable() == true);

//     assert(i2.getVelocity().x == 0.f);
//     assert(i2.getVelocity().y == 0.f);
//     assert(i2.getDir() == Facing::left);

//     Rect hb2 = i2.getHitbox();
//     assert(hb2.x == pos2.x);
//     assert(hb2.y == pos2.y);
//     assert(hb2.width == ITEM_WIDTH);
//     assert(hb2.height == ITEM_HEIGHT);

//     cout << "[TEST 3] - Aucune erreur detectee lors de l'appel au constructeur (type = Mushroom)." << endl;

//     Vec2 oldPos2 = i2.getPosition();
//     Vec2 oldVel2 = i2.getVelocity();
//     Facing oldDir2 = i2.getDir();
//     Rect oldHb2 = i2.getHitbox();
//     ItemType oldType2 = i2.getType();

//     // =================================
//     // TEST 4 : collect() sur Mushroom
//     // =================================
//     i2.collect();

//     assert(i2.isAvailable() == false);
//     assert(i2.getType() == oldType2);

//     assert(i2.getPosition().x == oldPos2.x);
//     assert(i2.getPosition().y == oldPos2.y);

//     assert(i2.getVelocity().x == oldVel2.x);
//     assert(i2.getVelocity().y == oldVel2.y);

//     assert(i2.getDir() == oldDir2);

//     Rect hb2After = i2.getHitbox();
//     assert(hb2After.x == oldHb2.x);
//     assert(hb2After.y == oldHb2.y);
//     assert(hb2After.width == oldHb2.width);
//     assert(hb2After.height == oldHb2.height);

//     cout << "[TEST 4] - Aucune erreur detectee lors de l'appel a collect() sur Mushroom." << endl;

//     // =================================
//     // TEST 5 : constructeur FireFlower
//     // =================================
//     Vec2 pos3(10.f, 20.f);
//     Item i3(pos3, ItemType::FireFlower);

//     assert(i3.getPosition().x == pos3.x);
//     assert(i3.getPosition().y == pos3.y);

//     assert(i3.getType() == ItemType::FireFlower);
//     assert(i3.isAvailable() == true);

//     assert(i3.getVelocity().x == 0.f);
//     assert(i3.getVelocity().y == 0.f);
//     assert(i3.getDir() == Facing::left);

//     Rect hb3 = i3.getHitbox();
//     assert(hb3.x == pos3.x);
//     assert(hb3.y == pos3.y);
//     assert(hb3.width == ITEM_WIDTH);
//     assert(hb3.height == ITEM_HEIGHT);

//     cout << "[TEST 5] - Aucune erreur detectee lors de l'appel au constructeur (type = FireFlower)." << endl;

//     Vec2 oldPos3 = i3.getPosition();
//     Vec2 oldVel3 = i3.getVelocity();
//     Facing oldDir3 = i3.getDir();
//     Rect oldHb3 = i3.getHitbox();
//     ItemType oldType3 = i3.getType();

//     // =================================
//     // TEST 6 : collect() sur FireFlower
//     // =================================
//     i3.collect();

//     assert(i3.isAvailable() == false);
//     assert(i3.getType() == oldType3);

//     assert(i3.getPosition().x == oldPos3.x);
//     assert(i3.getPosition().y == oldPos3.y);

//     assert(i3.getVelocity().x == oldVel3.x);
//     assert(i3.getVelocity().y == oldVel3.y);

//     assert(i3.getDir() == oldDir3);

//     Rect hb3After = i3.getHitbox();
//     assert(hb3After.x == oldHb3.x);
//     assert(hb3After.y == oldHb3.y);
//     assert(hb3After.width == oldHb3.width);
//     assert(hb3After.height == oldHb3.height);

//     cout << "[TEST 6] - Aucune erreur detectee lors de l'appel a collect() sur FireFlower." << endl;

//     cout << "[FIN] - Test de regression sur Item : OK !" << endl;
// }