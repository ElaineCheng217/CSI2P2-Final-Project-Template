#include <iostream>
#include "Panda.h"
#include <allegro5/allegro_primitives.h>

// 遊戲世界的物理參數
constexpr float GROUND_Y = 0.0f;
constexpr float GRAVITY = -0.6f;
constexpr float JUMP_SPEED = 13.0f; //向上跳的時候的初始速度

// 地面在螢幕上的位置(用於畫面繪製)
constexpr float SCREEN_GROUND_Y = 450.0f;

// 熊貓的建構子
Panda::Panda() {
    x = 120.0f;
    y = GROUND_Y;
    velocityY = 0.0f;

    isJumping = false;
    isSliding = false;
}

// 跳躍
/*void Panda::jump() {
    // 沒有跳躍或滑行時才能起跳
    if (!isJumping && !isSliding) {
        velocityY = JUMP_SPEED;
        isJumping = true;
    }
}*/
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
    // 滑行時降低身體高度
    float height = isSliding ? 35.0f : 70.0f;

    // 將世界座標轉換成螢幕座標 因為螢幕座標的左上角是(0,0)
    float screenY = SCREEN_GROUND_Y - y;

    // 暫時使用矩形代表熊貓(改)
    al_draw_filled_rectangle(
        x, //左
        screenY - height,//上
        x + 70.0f,//右
        screenY,//下
        al_map_rgb(230, 230, 230)//顏色
    );
}
