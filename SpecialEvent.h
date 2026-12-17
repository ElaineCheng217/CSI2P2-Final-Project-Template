#ifndef SPECIAL_EVENT_H_INCLUDED
#define SPECIAL_EVENT_H_INCLUDED

#include <allegro5/allegro.h>

enum class SpecialEventType {
    NONE,
    WIND,
    CUSTOMER
};

enum class SpecialEventState {
    WAITING,
    APPROACHING,
    BLOCKING,
    DEFEATED 
};

class SpecialEvent {
private:
    SpecialEventType type;
    SpecialEventState state;

    double remainingTime;
    double travelTime;

    bool windSpawned; //是否已生成過
    bool customerSpawned;

    float x;
    float y;
    float width;
    float height;
    float vx, vy;        // 飛走的速度
    float angle;         // 旋轉角度
    double defeatTime;   // 已經飛了幾秒
    float hitX, hitY;    // 被打中的位置

    ALLEGRO_BITMAP* windBitmap;
    ALLEGRO_BITMAP* customerBitmap;

    void spawn(SpecialEventType eventType,
               float screenWidth);

public:
    SpecialEvent();

    void init();
    void destroy();
    void reset();

    void trigger(SpecialEventType eventType);

    void update(double deltaTime,
                float screenWidth,
                float scrollSpeed);

    void draw() const;
    void drawCountdown(float screenWidth) const;

    bool isActive() const;
    bool willReachPanda(float scrollSpeed) const; // 會不會碰到熊貓
    void defeat();                                
    double getRemainingTime() const;
    SpecialEventType getType() const;
    double getWindSpawnTime() const;       // 季風在第幾秒出現
    double getCustomerSpawnTime() const;   // 奧客在第幾秒出現
    double getTimeToNextEvent() const;     // 再過幾秒會出現下一個
    SpecialEventState getState() const;
};

#endif