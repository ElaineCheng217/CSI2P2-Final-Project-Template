#include "SpecialEvent.h"
#include <allegro5/allegro_image.h>
#include <iostream>
#include "data/FontCenter.h"
#include <allegro5/allegro_primitives.h>
#include <cmath>

constexpr double WIND_SPAWN_TIME = 22.0; //在遊戲開始秒後生成
constexpr double CUSTOMER_SPAWN_TIME = 42.0;

constexpr double WIND_DURATION = 5.0;
constexpr double CUSTOMER_DURATION = 7.0;

constexpr float BLOCK_X = 320.0f; //特殊事件移動到螢幕的x = 320的時候，會自動阻擋熊貓

SpecialEvent::SpecialEvent() {
    windBitmap = nullptr;
    customerBitmap = nullptr;

    reset();
}

void SpecialEvent::init() {
    windBitmap = al_load_bitmap(
        "assets/image/obstacle/wind.png"
    );

    customerBitmap = al_load_bitmap(
        "assets/image/obstacle/angry_customer.png"
    );

    if (!windBitmap) {
        std::cerr << "Failed to load wind.png\n";
    }

    if (!customerBitmap) {
        std::cerr << "Failed to load customer.png\n";
    }
}

void SpecialEvent::destroy() {
    if (windBitmap) {
        al_destroy_bitmap(windBitmap);
        windBitmap = nullptr;
    }

    if (customerBitmap) {
        al_destroy_bitmap(customerBitmap);
        customerBitmap = nullptr;
    }
}

void SpecialEvent::reset() { //整局重新開始
    type = SpecialEventType::NONE;
    state = SpecialEventState::WAITING;

    remainingTime = 0.0;
    travelTime = 0.0;

    windSpawned = false;
    customerSpawned = false;

    x = 0;
    y = 0;
    width = 0;
    height = 0;
    vx = vy = 0;
    angle = 0;
    defeatTime = 0;
    hitX = hitY = 0;
}

//開始生成特殊關卡
void SpecialEvent::spawn(SpecialEventType eventType, float screenWidth) {
    type = eventType;
    state = SpecialEventState::APPROACHING;

    x = screenWidth;

    if (type == SpecialEventType::WIND) {
        width = 220;
        height = 150;
        y = 340;

        windSpawned = true;
    }
    else if (type == SpecialEventType::CUSTOMER) {
        width = 170;
        height = 220;
        y = 305;

        customerSpawned = true;
    }
}
//觸發特殊關卡(關卡開始阻擋)
void SpecialEvent::trigger(SpecialEventType eventType) {
    if (isActive()) {
        return;
    }

    if (eventType == SpecialEventType::NONE) {
        return;
    }

    type = eventType;
    state = SpecialEventState::BLOCKING;

    if (type == SpecialEventType::WIND) {
        remainingTime = WIND_DURATION;
    }
    else if (type == SpecialEventType::CUSTOMER) {
        remainingTime = CUSTOMER_DURATION;
    }
}

void SpecialEvent::update(double deltaTime,
                          float screenWidth,
                          float scrollSpeed) {

    if (state == SpecialEventState::BLOCKING) {

        remainingTime -= deltaTime;

        if (remainingTime <= 0.0) {
            remainingTime = 0.0;
            type = SpecialEventType::NONE;
            state = SpecialEventState::WAITING;
        }

        return;
    }

    // 只有正常前進時才累積路程時間
    travelTime += deltaTime;

    //被擋掉了 -> 往右上方飛走（奧客還會轉圈），1.5 秒後消失
    if (state == SpecialEventState::DEFEATED) {
        x += vx;
        y += vy;
        vy += 0.6f;   // 重力：先往上飛，再掉下去
        if (type == SpecialEventType::CUSTOMER) {
            angle += 0.3f;
        }
        defeatTime += deltaTime;
        if (defeatTime >= 1.5) {
            type = SpecialEventType::NONE;
            state = SpecialEventState::WAITING;
        }
        return;
    }

    if (state == SpecialEventState::WAITING) {

        if (!windSpawned &&
            travelTime >= WIND_SPAWN_TIME) {

            spawn(SpecialEventType::WIND, screenWidth);
        }
        else if (!customerSpawned &&
                 travelTime >= CUSTOMER_SPAWN_TIME) {

            spawn(SpecialEventType::CUSTOMER, screenWidth);
        }
    }

    else if (state == SpecialEventState::APPROACHING) {

        x -= scrollSpeed;

        if (x <= BLOCK_X) {
            x = BLOCK_X;

            trigger(type);
        }
    }
}

void SpecialEvent::draw() const {
    if (state == SpecialEventState::WAITING) {
        return;
    }

    ALLEGRO_BITMAP* bitmap = nullptr;

    if (type == SpecialEventType::WIND) {
        bitmap = windBitmap;
    }
    else if (type == SpecialEventType::CUSTOMER) {
        bitmap = customerBitmap;
    }

    if (!bitmap) {
        return;
    }

    // 羽侖：被擋掉時，邊飛邊轉，並在被打中的地方跳出字
    if (state == SpecialEventState::DEFEATED) {
        float bw = al_get_bitmap_width(bitmap);
        float bh = al_get_bitmap_height(bitmap);
        al_draw_scaled_rotated_bitmap(bitmap, bw / 2, bh / 2,
            x + width / 2, y + height / 2,
            width / bw, height / bh, angle, 0);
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

bool SpecialEvent::willReachPanda(float scrollSpeed) const {
    return state == SpecialEventState::APPROACHING && x - scrollSpeed <= BLOCK_X;
}

// 被正確的道具擋掉了
void SpecialEvent::defeat() {
    state = SpecialEventState::DEFEATED;
    defeatTime = 0;
    angle = 0;
    hitX = x + width / 2;
    hitY = y - 20;
    if (type == SpecialEventType::CUSTOMER) {
        vx = 10.0f;   // 奧客被打飛：往右上方飛很遠
        vy = -16.0f;
    }
    else {
        vx = 14.0f;  // 風被盾牌擋回去：往右邊吹走
        vy = -4.0f;
    }
}

bool SpecialEvent::isActive() const {
    return state == SpecialEventState::BLOCKING;
}

double SpecialEvent::getRemainingTime() const {
    return remainingTime;
}

SpecialEventType SpecialEvent::getType() const {
    return type;
}

void SpecialEvent::drawCountdown(float screenWidth) const {
    if (!isActive()) {
        return;
    }

    FontCenter* FC = FontCenter::get_instance();

    float centerX = screenWidth / 2.0f;

    const char* message;

    if (type == SpecialEventType::WIND) {
        message = "NORTHEAST MONSOON!";
    }
    else {
        message = "DIFFICULT CUSTOMER!";
    }

    // 繪製提示框背景
    al_draw_filled_rounded_rectangle(
        centerX - 220,//左
        110,//上
        centerX + 220,//右
        230,//下
        12, 12,
        al_map_rgba(0, 0, 0, 200)
    );

    // 顯示事件名稱
    al_draw_text(
        FC->caviar_dreams[FontSize::LARGE],
        al_map_rgb(255, 210, 100),
        centerX,
        130,
        ALLEGRO_ALIGN_CENTRE,
        message
    );

    // 顯示剩餘秒數
    al_draw_textf(
        FC->caviar_dreams[FontSize::LARGE],
        al_map_rgb(255, 255, 255),
        centerX,
        175,
        ALLEGRO_ALIGN_CENTRE,
        "%d s",
        static_cast<int>(std::ceil(remainingTime))
    );
}

SpecialEventState SpecialEvent::getState() const {
    return state;
}


double SpecialEvent::getWindSpawnTime() const {
    return WIND_SPAWN_TIME;
}

double SpecialEvent::getCustomerSpawnTime() const {
    return CUSTOMER_SPAWN_TIME;
}

// 再過幾秒會出現下一個事件；現在已經出現了、或兩個都出現過了，就回傳-1
double SpecialEvent::getTimeToNextEvent() const {
    if (state != SpecialEventState::WAITING) {
        return -1;
    }
    if (!windSpawned) {
        return WIND_SPAWN_TIME - travelTime;
    }
    if (!customerSpawned) {
        return CUSTOMER_SPAWN_TIME - travelTime;
    }
    return -1;
}