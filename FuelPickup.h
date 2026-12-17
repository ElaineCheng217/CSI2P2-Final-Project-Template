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
    bool canSpawn = true; //現在能不能生新的油箱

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
    void setSpawning(bool on) { canSpawn = on; } //要不要讓油箱出現
    float getRight() const { return active ? x + width : -1.0f; } //油箱右邊的x，沒有油箱就回傳-1
};

#endif