#ifndef PANDA_H_INCLUDED
#define PANDA_H_INCLUDED
#include <allegro5/allegro.h>
#include "ItemPickup.h"

class Panda {
private:
    float x;
    float y;
    float velocityY;

    bool isJumping;
    bool isSliding;
    
    ALLEGRO_BITMAP* normalBitmap;
    ALLEGRO_BITMAP* jumpBitmap;
    ALLEGRO_BITMAP* slideBitmap;
    ALLEGRO_BITMAP* shieldBitmap;   
    ALLEGRO_BITMAP* gloveBitmap;    
    ItemType holding;              

public:
    Panda();//初始化熊貓的位置及狀態
    ~Panda();

    void init();
    void destroy();
    void setHolding(ItemType item);
    void reset();//回到地面、停止跳躍和滑行
    void jump();//讓熊貓開始跳躍
    void slide(bool sliding);//是否滑行
    void update();//更新位置、速度、狀態
    void draw();//把熊貓畫在遊戲視窗上
    float getLeft() const;
    float getRight() const;
    float getTop() const;
    float getBottom() const;
};

#endif