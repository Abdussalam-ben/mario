#include "MysteryTile.h"
#include <cassert>




MysteryTile::MysteryTile(const Vec2 & pos, const ItemType & t) {

    position = pos;
    velocity = Vec2();
    width = TILE_SIZE;
    height = TILE_SIZE;
    facing = Facing::right; // peu importe
    state = MysteryTileState::available;
    animFrame = MysteryTileFrame::availableStep1;
    deltaTimeSinceLastFrameUpdate = 0;
    containedItem = t;
}
MysteryTileFrame MysteryTile::getAnimFrame() const {
    return animFrame;
}

void MysteryTile::updateAnimFrame() {
    
    switch(animFrame) {

        case MysteryTileFrame::availableStep1 :
            animFrame = MysteryTileFrame::availableStep2;
            break;

        case MysteryTileFrame::availableStep2 :
            animFrame = MysteryTileFrame::availableStep3;
            break;

        case MysteryTileFrame::availableStep3 :
            animFrame = MysteryTileFrame::availableStep1;
            break;

        case MysteryTileFrame::collected:
            break;

        default:
            break;
    }
}


unsigned int MysteryTile::getDeltaSinceLastFrameUpdate() const {
    return deltaTimeSinceLastFrameUpdate;
}

void MysteryTile::updateDeltaSinceLastFrameUpdate(unsigned int now) {
    deltaTimeSinceLastFrameUpdate = now;
}

bool MysteryTile::isAvailable() const {
    return state == MysteryTileState::available;
}

void MysteryTile::setCollected() {

    state = MysteryTileState::collected;
    animFrame = MysteryTileFrame::collected;
}

ItemType MysteryTile::getContainedItemType() const {
    return containedItem;
}