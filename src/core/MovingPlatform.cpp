#include "MovingPlatform.h"
#include <cassert>
#include <iostream>

using namespace std;


MovingPlatform::MovingPlatform(const Vec2 & pos, const float amp, const PlatformAxis ax) : amplitude(amp), axis(ax), forward(true){

    assert(pos.x >= 0.f);
    assert(pos.y >= 0.f);
    assert(amp > 0.f);
    assert(ax == PlatformAxis::Horizontal || ax == PlatformAxis::Vertical);
    assert(MOVINGPLATFORM_WIDTH > 0.f);
    assert(MOVINGPLATFORM_HEIGHT > 0.f);

    position = pos; 
    startPosition = pos;
    width = MOVINGPLATFORM_WIDTH;
    height = MOVINGPLATFORM_HEIGHT;
    facing = Facing::right; // on initialise facing même si pas utile pour cette classe. 

    velocity = (axis == PlatformAxis::Horizontal) ? Vec2(MOVINGPLATFORM_SPEED, 0.f) : Vec2(0.f, MOVINGPLATFORM_SPEED);
    
}


float MovingPlatform::getAmplitude() const {
    return amplitude;
}

PlatformAxis MovingPlatform::getAxis() const {
    return axis;
}

bool MovingPlatform::reachEnd() const {
    const float eps = 0.001f; // tolérance

    if (axis == PlatformAxis::Horizontal) { // déplacement horizontal
        const float minX = startPosition.x;
        const float maxX = startPosition.x + amplitude;

        if (forward) 
            return position.x >= maxX - eps;
        else
            return position.x <= minX + eps;
    } 
    
    else { // déplacement vertical
        const float minY = startPosition.y;
        const float maxY = startPosition.y + amplitude;

        if (forward) 
            return position.y >= maxY - eps;
        else 
            return position.y <= minY + eps;
    }
}

void MovingPlatform::reverseDirection() {
    forward = !forward;
    if (axis == PlatformAxis::Horizontal) 
        velocity.x = -velocity.x;
    else 
        velocity.y = -velocity.y;
}


void MovingPlatform::testRegression() {

    cout << "[DEBUT] - Test de regression classe MovingPlatform" << endl;

    // ==================================================
    // TEST 1 : constructeur horizontal
    // ==================================================
    Vec2 pos1(100.f, 200.f);
    float amp1 = 50.f;
    MovingPlatform p1(pos1, amp1, PlatformAxis::Horizontal);

    assert(p1.getPosition().x == pos1.x);
    assert(p1.getPosition().y == pos1.y);

    assert(p1.getAmplitude() == amp1);
    assert(p1.getAxis() == PlatformAxis::Horizontal);

    assert(p1.getVelocity().x == MOVINGPLATFORM_SPEED);
    assert(p1.getVelocity().y == 0.f);

    assert(p1.getDir() == Facing::right);

    Rect hb1 = p1.getHitbox();
    assert(hb1.x == pos1.x);
    assert(hb1.y == pos1.y);
    assert(hb1.width == MOVINGPLATFORM_WIDTH);
    assert(hb1.height == MOVINGPLATFORM_HEIGHT);

    assert(p1.reachEnd() == false);

    cout << "[TEST 1] - Aucune erreur detectee lors de l'appel au constructeur (axe horizontal)." << endl;

    // ==================================================
    // TEST 2 : reachEnd() à l'extrémité max horizontale
    // ==================================================
    p1.setPosition(Vec2(150.f, 200.f));
    assert(p1.reachEnd() == true);

    p1.setPosition(Vec2(149.f, 200.f));
    assert(p1.reachEnd() == false);

    cout << "[TEST 2] - Aucune erreur detectee lors de l'appel a reachEnd() (axe horizontal)." << endl;

    // ==================================================
    // TEST 3 : reverseDirection() horizontal
    // ==================================================
    Vec2 oldPos1 = p1.getPosition();
    Vec2 oldVel1 = p1.getVelocity();
    float oldAmp1 = p1.getAmplitude();
    PlatformAxis oldAxis1 = p1.getAxis();
    Facing oldDir1 = p1.getDir();
    Rect oldHb1 = p1.getHitbox();

    p1.reverseDirection();

    assert(p1.getVelocity().x == -oldVel1.x);
    assert(p1.getVelocity().y == oldVel1.y);

    assert(p1.getPosition().x == oldPos1.x);
    assert(p1.getPosition().y == oldPos1.y);
    assert(p1.getAmplitude() == oldAmp1);
    assert(p1.getAxis() == oldAxis1);
    assert(p1.getDir() == oldDir1);

    Rect hb1After = p1.getHitbox();
    assert(hb1After.x == oldHb1.x);
    assert(hb1After.y == oldHb1.y);
    assert(hb1After.width == oldHb1.width);
    assert(hb1After.height == oldHb1.height);

    p1.setPosition(Vec2(100.f, 200.f));
    assert(p1.reachEnd() == true);

    p1.setPosition(Vec2(101.f, 200.f));
    assert(p1.reachEnd() == false);

    cout << "[TEST 3] - Aucune erreur detectee lors de l'appel a reverseDirection() (axe horizontal)." << endl;

    // Double inversion
    p1.reverseDirection();
    assert(p1.getVelocity().x == oldVel1.x);
    assert(p1.getVelocity().y == oldVel1.y);

    // ==================================================
    // TEST 4 : constructeur vertical
    // ==================================================
    Vec2 pos2(20.f, 30.f);
    float amp2 = 80.f;
    MovingPlatform p2(pos2, amp2, PlatformAxis::Vertical);

    assert(p2.getPosition().x == pos2.x);
    assert(p2.getPosition().y == pos2.y);

    assert(p2.getAmplitude() == amp2);
    assert(p2.getAxis() == PlatformAxis::Vertical);

    assert(p2.getVelocity().x == 0.f);
    assert(p2.getVelocity().y == MOVINGPLATFORM_SPEED);

    assert(p2.getDir() == Facing::right);

    Rect hb2 = p2.getHitbox();
    assert(hb2.x == pos2.x);
    assert(hb2.y == pos2.y);
    assert(hb2.width == MOVINGPLATFORM_WIDTH);
    assert(hb2.height == MOVINGPLATFORM_HEIGHT);

    assert(p2.reachEnd() == false);

    cout << "[TEST 4] - Aucune erreur detectee lors de l'appel au constructeur (axe vertical)." << endl;

    // ==================================================
    // TEST 5 : reachEnd() à l'extrémité max verticale
    // ==================================================
    p2.setPosition(Vec2(20.f, 110.f));
    assert(p2.reachEnd() == true);

    p2.setPosition(Vec2(20.f, 109.f));
    assert(p2.reachEnd() == false);

    cout << "[TEST 5] - Aucune erreur detectee lors de l'appel a reachEnd() (axe vertical)." << endl;

    // ==================================================
    // TEST 6 : reverseDirection() vertical
    // ==================================================
    Vec2 oldPos2 = p2.getPosition();
    Vec2 oldVel2 = p2.getVelocity();
    float oldAmp2 = p2.getAmplitude();
    PlatformAxis oldAxis2 = p2.getAxis();
    Facing oldDir2 = p2.getDir();
    Rect oldHb2 = p2.getHitbox();

    p2.reverseDirection();

    assert(p2.getVelocity().x == oldVel2.x);
    assert(p2.getVelocity().y == -oldVel2.y);

    assert(p2.getPosition().x == oldPos2.x);
    assert(p2.getPosition().y == oldPos2.y);
    assert(p2.getAmplitude() == oldAmp2);
    assert(p2.getAxis() == oldAxis2);
    assert(p2.getDir() == oldDir2);

    Rect hb2After = p2.getHitbox();
    assert(hb2After.x == oldHb2.x);
    assert(hb2After.y == oldHb2.y);
    assert(hb2After.width == oldHb2.width);
    assert(hb2After.height == oldHb2.height);

    p2.setPosition(Vec2(20.f, 30.f));
    assert(p2.reachEnd() == true);

    p2.setPosition(Vec2(20.f, 31.f));
    assert(p2.reachEnd() == false);

    cout << "[TEST 6] - Aucune erreur detectee lors de l'appel a reverseDirection() (axe vertical)." << endl;

    cout << "[FIN] - Test de regression sur MovingPlatform : OK !" << endl;
}