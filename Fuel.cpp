#include "Fuel.h"
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include "data/FontCenter.h"

Fuel::Fuel() { //負責初始化油量
    reset(); 
}

void Fuel::reset() { //把油箱變成100%
    currentFuel = MAX_FUEL;
}

void Fuel::update(double deltaTime) {
    currentFuel -= CONSUMPTION_RATE * deltaTime;

    if (currentFuel < 0.0f) {
        currentFuel = 0.0f;
    }
}

void Fuel::refill(float amount) { //refill amount 的油
    currentFuel += amount;

    if (currentFuel > MAX_FUEL) {
        currentFuel = MAX_FUEL;
    }
    else if (currentFuel < 0.0f) {
        currentFuel = 0.0f;
    }
}

float Fuel::getFuel() const {
    return currentFuel;
}

float Fuel::getMaxFuel() const {
    return MAX_FUEL;
}

bool Fuel::isEmpty() const {
    return currentFuel <= 0.0f;
}

void Fuel::draw() const {
    float x = 20.0f;
    float y = 65.0f;
    float width = 200.0f;
    float height = 25.0f;

    float ratio = currentFuel / MAX_FUEL;

    ALLEGRO_COLOR color;

    // 根據剩餘油量決定顏色
    if (ratio > 0.5f) {
        color = al_map_rgb(50, 205, 50);
    }
    else if (ratio >= 0.2f) {
        color = al_map_rgb(255, 215, 0);
    }
    else {
        color = al_map_rgb(220, 50, 50);
    }

    // 繪製油量條底色
    al_draw_filled_rectangle(
        x, y,
        x + width, y + height,
        al_map_rgb(50, 50, 50)
    );

    // 繪製剩餘油量
    al_draw_filled_rectangle(
        x, y,
        x + width * ratio, y + height,
        color
    );

    // 繪製白色外框
    al_draw_rectangle(
        x, y,
        x + width, y + height,
        al_map_rgb(255, 255, 255),
        2.0f
    );

    // 取得字型
    FontCenter* FC = FontCenter::get_instance();
    ALLEGRO_FONT* font = FC->caviar_dreams[FontSize::SMALL];
    ALLEGRO_FONT* titleFont = FC->caviar_dreams[FontSize::LARGE];
    // 繪製 FUEL這幾個字
    for (int dx = 0; dx <= 2; dx++) { //位移一點點重複繪製 做一個加粗效果
    al_draw_text(
        titleFont,
        al_map_rgb(255, 255, 255),
        x + dx,
        y - al_get_font_line_height(titleFont) - 5,
        ALLEGRO_ALIGN_LEFT,
        "FUEL"
    );
}

// 繪製油量百分比
    al_draw_textf(
        font,
        al_map_rgb(255, 255, 255),
        x + width / 2,
        y + (height - al_get_font_line_height(font)) / 2,
        ALLEGRO_ALIGN_CENTRE,
        "%.0f%%",
        ratio * 100.0f
    );
}