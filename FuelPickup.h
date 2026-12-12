#ifndef FUEL_PICKUP_H_INCLUDED
#define FUEL_PICKUP_H_INCLUDED

#include <allegro5/allegro.h>

class FuelPickup {
private:
    ALLEGRO_BITMAP* bitmap;

    float x;
    float y;
    float width;
    float height;
    float speed;

    bool active; //目前有沒有油箱

    double spawnTimer; //目前累積等待生成的時間
    double spawnInterval; //油箱的生成間隔

    void spawn(float screenWidth);

public:
    FuelPickup();
    ~FuelPickup();

    void init();
    void reset();
    void update(double deltaTime, float screenWidth);
    void draw();
    bool checkCollision(float left, float right,float top, float bottom) const;

    void collect();
};

#endif