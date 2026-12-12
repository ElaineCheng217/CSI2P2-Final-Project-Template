#ifndef BACKGROUND_H_INCLUDED
#define BACKGROUND_H_INCLUDED

#include <allegro5/allegro.h>

class Background {
private:
    ALLEGRO_BITMAP* bitmap;

    float x;//背景圖片的水平座標
    float speed; //移動距離 per update
    float width; 
    float height;

public:
    Background();
    ~Background();

    void init(float screenWidth, float screenHeight);
    void update();
    void draw();
    float get_speed() const { return speed; }  // 每一幀往左移幾像素（障礙物要用）
};

#endif