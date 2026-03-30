#ifndef MYSTERY_TILE_H
#define MYSTERY_TILE_H

#include "Entity.h"
#include "Item.h"



enum class MysteryTileState {
    available, 
    collected
};

enum class MysteryTileFrame {
    availableStep1,
    availableStep2,
    availableStep3, 
    collected
};

class MysteryTile : public Entity {

    private:
        MysteryTileState state;
        ItemType containedItem;
        MysteryTileFrame animFrame;
        unsigned int deltaTimeSinceLastFrameUpdate;

    public:
        MysteryTile() = delete;
        MysteryTile(const Vec2 & pos, const ItemType & t);
        ItemType getContainedItemType() const;
        MysteryTileFrame getAnimFrame() const;
        void updateAnimFrame();
        unsigned int getDeltaSinceLastFrameUpdate() const;
        void updateDeltaSinceLastFrameUpdate(unsigned int now);
        bool isAvailable() const;
        void setCollected();
};




#endif