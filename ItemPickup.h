#ifndef ITEM_PICKUP_H_INCLUDED
#define ITEM_PICKUP_H_INCLUDED

#include <allegro5/allegro.h>
#include <vector>

enum class ItemType {
    NONE,
    SHIELD,
    GLOVE
};

// 單一道具的資料
struct PickupItem {
    ItemType type;
    double spawnTime;

    float x;
    float y;

    bool spawned;
    bool active;
};

class ItemPickup {
private:
    ALLEGRO_BITMAP* shieldBitmap;
    ALLEGRO_BITMAP* gloveBitmap;

    std::vector<PickupItem> items;

    double travelTime;

    float width;
    float height;

public:
    ItemPickup();

    void init();
    void destroy();
    void reset();

    void update(double deltaTime,
                float screenWidth,
                float scrollSpeed);

    void draw() const;

    ItemType checkCollision(float left,
                            float right,
                            float top,
                            float bottom);
};

#endif