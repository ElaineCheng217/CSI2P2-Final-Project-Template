#include <iostream>
#include "Panda.h"
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>

// 遊戲世界的物理參數
constexpr float GROUND_Y = 0.0f;
constexpr float GRAVITY = -0.4f;
constexpr float JUMP_SPEED = 13.0f; //向上跳的時候的初始速度

// 地面在螢幕上的位置(用於畫面繪製)
constexpr float SCREEN_GROUND_Y = 525.0f;

// 熊貓的建構子
Panda::Panda() {
    x = 120.0f;
    y = GROUND_Y;
    velocityY = 0.0f;

    isJumping = false;
    isSliding = false;

    normalBitmap = NULL;
    jumpBitmap = NULL;
    slideBitmap = NULL;
    shieldBitmap = NULL;
    gloveBitmap = NULL;
    holding = ItemType::NONE;
}

void Panda::init() {
    normalBitmap = al_load_bitmap("assets/image/normal_panda.png");
    jumpBitmap = al_load_bitmap("assets/image/jumping_panda.png");
    slideBitmap = al_load_bitmap("assets/image/sliding_panda.png");
    shieldBitmap = al_load_bitmap("assets/image/panda_shield.png");   
    gloveBitmap = al_load_bitmap("assets/image/panda_glove.png");   

    if (!normalBitmap || !jumpBitmap || !slideBitmap) {
        std::cerr << "Failed to load panda images!"<< std::endl;
    }
}

void Panda::destroy() {
    if (normalBitmap) {
        al_destroy_bitmap(normalBitmap);
        normalBitmap = NULL;
    }

    if (jumpBitmap) {
        al_destroy_bitmap(jumpBitmap);
        jumpBitmap = NULL;
    }

    if (slideBitmap) {
        al_destroy_bitmap(slideBitmap);
        slideBitmap = NULL;
    }
        
    if (shieldBitmap) {
        al_destroy_bitmap(shieldBitmap);
        shieldBitmap = NULL;
    }

    if (gloveBitmap) {
        al_destroy_bitmap(gloveBitmap);
        gloveBitmap = NULL;
    }
}

Panda::~Panda() {
    destroy();
}

void Panda::jump() {
    

    if (!isJumping && !isSliding) { 
        velocityY = JUMP_SPEED;
        isJumping = true;
    }
}

// 滑行
void Panda::slide(bool sliding) { //當玩家一直按著向下鍵的時候 sliding就會一直是true
    // 只有不在空中時才能滑行
    isSliding = sliding && !isJumping;
}

// 更新熊貓的位置與狀態
void Panda::update() {
    if (isJumping) {
        y += velocityY;
        velocityY += GRAVITY;

        // 判斷是否落地
        if (y <= GROUND_Y) {
            y = GROUND_Y;
            velocityY = 0.0f;
            isJumping = false;
        }
    }
}

// 繪製熊貓
void Panda::draw() {
    // 選擇目前應該顯示的圖片
    ALLEGRO_BITMAP* currentBitmap = normalBitmap;

    if (isJumping) {
        currentBitmap = jumpBitmap;
    }
    else if (isSliding) {
        currentBitmap = slideBitmap;
    }
    
    // 手上拿著道具時（沒在滑行），換成拿道具的圖
    if (!isSliding && holding == ItemType::SHIELD && shieldBitmap) {
        currentBitmap = shieldBitmap;
    }
    else if (!isSliding && holding == ItemType::GLOVE && gloveBitmap) {
        currentBitmap = gloveBitmap;
    }

    if (currentBitmap == nullptr) {
        return;
    }

    // 設定圖片的繪製尺寸
    float width = 175.0f;
    float height = isSliding ? 105.0f : 210.0f;

    // 世界座標轉換成螢幕座標
    float screenY = SCREEN_GROUND_Y - y;

    // 繪製熊貓圖片
    al_draw_scaled_bitmap(
        currentBitmap,
        0, 0,
        al_get_bitmap_width(currentBitmap),
        al_get_bitmap_height(currentBitmap),
        x, screenY - height,
        width, height,
        0
    );
}

float Panda::getLeft() const {
    return x+30.0f;
}

float Panda::getRight() const {
    return x + 150.0f;
}

float Panda::getTop() const {
    float height = isSliding ? 150.0f : 240.0f;

    return SCREEN_GROUND_Y - y - height+20.0f;
}

float Panda::getBottom() const {
    return SCREEN_GROUND_Y - y+20.0f;
}

// 回到地面、停止跳躍和滑行（Restart用）
void Panda::reset() {
    x = 120.0f;
    y = GROUND_Y;
    velocityY = 0.0f;
    isJumping = false;
    isSliding = false;
    holding = ItemType::NONE;
}

// 手上拿著什麼道具
void Panda::setHolding(ItemType item) {
    holding = item;
}