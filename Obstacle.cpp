#include "Obstacle.h"
#include "data/ImageCenter.h"
#include "data/GIFCenter.h"
#include <allegro5/allegro.h>

// 位置、大小、傷害、圖片路徑，若要調整難度改這裡
namespace ObstacleSetting {
	constexpr char cone_img_path[] = "./assets/image/obstacle/cone.png";
	constexpr char pigeon_gif_path[] = "./assets/image/obstacle/pigeon.gif";
	constexpr double ground_y = 525;         // 地面的y（跟Panda.cpp的 SCREEN_GROUND_Y 一樣）
	constexpr double cone_w = 60, cone_h = 55;
	constexpr double pigeon_w = 70, pigeon_h = 70;
	constexpr double pigeon_y = 320;         // 鴿子高度：站著會撞到、滑行剛好鑽過去
	constexpr double pigeon_extra_speed = 2; // 鴿子自己也在飛，比地面再快一點
	constexpr int cone_damage = 3;
	constexpr int pigeon_damage = 5;
}

Obstacle::Obstacle(ObstacleType type, double x) : type(type), x(x) {
	using namespace ObstacleSetting;
	if(type == ObstacleType::CONE) {
		w = cone_w;
		h = cone_h;
		y = ground_y - cone_h;   // 底部貼在地面上
	} else {
		w = pigeon_w;
		h = pigeon_h;
		y = pigeon_y;
	}
}

void
Obstacle::update(double scroll_speed) {
	// 地面往左移多少，障礙物就往左移多少
	x -= scroll_speed;
	if(type == ObstacleType::PIGEON) x -= ObstacleSetting::pigeon_extra_speed;
}

Rectangle
Obstacle::get_hitbox() const {//碰撞框：只框住真正有三角錐的地方，非整張圖片
	if(type == ObstacleType::CONE) {
		return Rectangle(x + 10, y + 8, x + w - 10, y + h);
	} else {
		return Rectangle(x + 10, y + 8, x + w - 8, y + h - 14);
	}
}

int
Obstacle::get_damage() const {
	return (type == ObstacleType::CONE) ? ObstacleSetting::cone_damage : ObstacleSetting::pigeon_damage;
}

bool
Obstacle::is_off_screen() const {
	return x + w < 0;  
}

void
Obstacle::draw() const {
	using namespace ObstacleSetting;
	ALLEGRO_BITMAP *img;
	if(type == ObstacleType::CONE) {
		img = ImageCenter::get_instance()->get(cone_img_path);
	} else {
		ALGIF_ANIMATION *gif = GIFCenter::get_instance()->get(pigeon_gif_path);
		img = algif_get_bitmap(gif, al_get_time());
	}
	if(img == nullptr) return;
	al_draw_scaled_bitmap(img,
		0, 0, al_get_bitmap_width(img), al_get_bitmap_height(img),
		x, y, w, h, 0);
}