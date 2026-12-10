#include "Background.h"
#include <allegro5/allegro_image.h>

Background::Background() {
    bitmap = nullptr;
    x = 0;
    speed = 5.0f; //5 pixels
    width = 0;
    height = 0;
}

Background::~Background() {
    if (bitmap != nullptr) {
        al_destroy_bitmap(bitmap);
    }
}
void Background::init(float screenWidth, float screenHeight) {
    bitmap = al_load_bitmap("assets/image/background.png");

    width = screenWidth;
    height = screenHeight;
    x = 0;
}
void Background::update() {
    x -= speed;

    if (x <= -width) {
        x += width;
    }
}
void Background::draw() {
    if (bitmap == nullptr) {
        return;
    }

    al_draw_scaled_bitmap(
        bitmap,
        0, 0,
        al_get_bitmap_width(bitmap),
        al_get_bitmap_height(bitmap), //這個前四個都是原始圖片本身裁切起點、尺寸
        x, 0, //從這裡往下四個是在視窗上的尺寸
        width, height,
        0 //翻轉
    );

    al_draw_scaled_bitmap(
        bitmap,
        0, 0,
        al_get_bitmap_width(bitmap),
        al_get_bitmap_height(bitmap),
        x + width, 0,
        width, height,
        0
    );
}