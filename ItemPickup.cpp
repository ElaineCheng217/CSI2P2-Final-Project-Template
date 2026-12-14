#include "ItemPickup.h"
#include <allegro5/allegro_image.h>
#include <algorithm>
#include <cstdlib>
#include <random>
#include <iostream>

ItemPickup::ItemPickup() {
    shieldBitmap = nullptr;
    gloveBitmap = nullptr;

    width = 100.0f;
    height = 100.0f;

    travelTime = 0.0;
}

void ItemPickup::init() {
    shieldBitmap = al_load_bitmap(
        "assets/image/item/shield.png"
    );

    gloveBitmap = al_load_bitmap(
        "assets/image/item/boxing_glove.png"
    );

    if (!shieldBitmap) {
        std::cerr << "Failed to load shield.png\n";
    }

    if (!gloveBitmap) {
        std::cerr << "Failed to load boxing_glove.png\n";
    }
}

void ItemPickup::destroy() {
    if (shieldBitmap) {
        al_destroy_bitmap(shieldBitmap);
        shieldBitmap = nullptr;
    }

    if (gloveBitmap) {
        al_destroy_bitmap(gloveBitmap);
        gloveBitmap = nullptr;
    }
}

void ItemPickup::reset() {
    items.clear();
    travelTime = 0.0;

    std::vector<ItemType> types = {
        ItemType::SHIELD,
        ItemType::SHIELD,
        ItemType::GLOVE,
        ItemType::GLOVE
    };

    // 隨機打亂道具順序
    static std::mt19937 generator(std::random_device{}());

    std::shuffle(
        types.begin(),
        types.end(),
        generator
    );

    for (int i = 0; i < 4; ++i) {
        PickupItem item;

        item.type = types[i];

        // 每個區間隨機選擇生成時間
        item.spawnTime =
            3.0 + i * 4.0 + (rand() % 201) / 100.0;

        item.x = 0;

        // 隨機決定地面或空中
        if (rand() % 2 == 0) {
            item.y = 400.0f;
        }
        else {
            item.y = 180.0f;
        }

        item.spawned = false;
        item.active = false;

        items.push_back(item);
    }
}

void ItemPickup::update(double deltaTime,
                        float screenWidth,
                        float scrollSpeed) {

    travelTime += deltaTime;

    for (PickupItem& item : items) {

        // 尚未生成，而且已經到達生成時間
        if (!item.spawned &&
            travelTime >= item.spawnTime) {

            item.x = screenWidth;
            item.spawned = true;
            item.active = true;
        }

        // 已經生成的道具向左移動
        if (item.active) {
            item.x -= scrollSpeed;

            // 離開畫面後消失
            if (item.x + width < 0) {
                item.active = false;
            }
        }
    }
}

void ItemPickup::draw() const {

    for (const PickupItem& item : items) {

        if (!item.active) {
            continue;
        }

        ALLEGRO_BITMAP* bitmap = nullptr;

        if (item.type == ItemType::SHIELD) {
            bitmap = shieldBitmap;
        }
        else if (item.type == ItemType::GLOVE) {
            bitmap = gloveBitmap;
        }

        if (!bitmap) {
            continue;
        }

        al_draw_scaled_bitmap(
            bitmap,
            0, 0,
            al_get_bitmap_width(bitmap),
            al_get_bitmap_height(bitmap),
            item.x, item.y,
            width, height,
            0
        );
    }
}

ItemType ItemPickup::checkCollision(
    float left,
    float right,
    float top,
    float bottom) {

    for (PickupItem& item : items) {

        if (!item.active) {
            continue;
        }

        bool hit =
            left < item.x + width &&
            right > item.x &&
            top < item.y + height &&
            bottom > item.y;

        if (hit) {
            item.active = false;

            return item.type;
        }
    }

    return ItemType::NONE;
}