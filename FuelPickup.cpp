#include "FuelPickup.h"
#include <allegro5/allegro_image.h>
#include <cstdlib>
#include <iostream>

constexpr float GROUND_FUEL_Y = 445.0f;
constexpr float AIR_FUEL_Y = 160.0f;

// 建構子
FuelPickup::FuelPickup() {
    bitmap = nullptr;

    x = 0.0f;
    y = 0.0f;
    width = 70.0f;
    height = 70.0f;
    speed = 5.0f;

    reset();
}

// 解構子
FuelPickup::~FuelPickup() {
    if (bitmap != nullptr) {
        al_destroy_bitmap(bitmap);
    }
}

// 載入油箱圖片
void FuelPickup::init() {
    bitmap = al_load_bitmap(
        "assets/image/fuel_pickup.png"
    );

    if (bitmap == nullptr) {
        std::cerr << "Failed to load fuel pickup image!"
                  << std::endl;
    }
}

// 重設油箱狀態
void FuelPickup::reset() {
    active = false;
    spawnTimer = 0.0;
    spawnInterval = 5 + rand() % 6; //生成間隔隨機(5~10秒)
}

// 生成油箱
void FuelPickup::spawn(float screenWidth) { //希望油箱從畫面右側外面開始出現
    x = screenWidth;

    // 隨機決定油箱的高度
    if (rand() % 2 == 0) {
        y = GROUND_FUEL_Y;
    }
    else {
        y = AIR_FUEL_Y;
    }

    active = true;
}

// 更新油箱
void FuelPickup::update(double deltaTime,
                        float screenWidth) {
    if (active) {
        // 油箱往左移動
        x -= speed;

        // 油箱完全離開畫面
        if (x + width < 0) {
            reset();
        }
    }
    else {
        // 累積等待時間
        spawnTimer += deltaTime;

        if (spawnTimer >= spawnInterval && canSpawn) {
            spawn(screenWidth);
        }
    }
}

// 繪製油箱
void FuelPickup::draw() {
    if (!active || bitmap == nullptr) {
        return;
    }

    al_draw_scaled_bitmap(
        bitmap,
        0, 0,
        al_get_bitmap_width(bitmap),
        al_get_bitmap_height(bitmap),
        x, y,
        width, height,
        0
    );
}

bool FuelPickup::checkCollision(float left, float right,float top, float bottom) const {
    if (!active) {
        return false;
    }

    return left < x + width &&
           right > x &&
           top < y + height &&
           bottom > y;
}

void FuelPickup::collect() {
    reset();
}