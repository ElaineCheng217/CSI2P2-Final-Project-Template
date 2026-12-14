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
    BLOCKING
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
    double getRemainingTime() const;
    SpecialEventType getType() const;
};

#endif