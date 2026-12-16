#include "DeliveryProgress.h"
#include "data/DataCenter.h"
#include "data/ImageCenter.h"
#include <allegro5/allegro_primitives.h>


namespace ProgressSetting {
	constexpr char house_img_path[] = "./assets/image/arrival.png";
	constexpr double total_time = 60.0;     // 要騎幾秒才會到
	constexpr double near_end_time = 4.0;   // 最後幾秒不再生出新的障礙物
	constexpr double ground_y = 525;        
	constexpr double house_w = 360, house_h = 270;
	constexpr double bar_w = 300, bar_h = 16, bar_y = 22;
}

void
DeliveryProgress::reset() {
	elapsed = 0;
}

bool
DeliveryProgress::update(double dt, bool blocked) {
	if(!blocked) elapsed += dt;   // 被風、奧客擋住的時候沒有前進，不算時間
	return elapsed >= ProgressSetting::total_time;
}

bool
DeliveryProgress::near_end() const {
	return ProgressSetting::total_time - elapsed <= ProgressSetting::near_end_time;
}

// 顧客家跟著馬路往左移，剛好在時間到的那一刻停在熊貓面前
void
DeliveryProgress::draw_house(double scroll_speed, double panda_right) const {
	using namespace ProgressSetting;
	DataCenter *DC = DataCenter::get_instance();
	double remaining = total_time - elapsed;  
	double house_x = panda_right + remaining * DC->FPS * scroll_speed;//剩下的秒數換算成距離
	if(house_x > DC->window_width) return; 
	ALLEGRO_BITMAP *img = ImageCenter::get_instance()->get(house_img_path);
	al_draw_scaled_bitmap(img, 0, 0, al_get_bitmap_width(img), al_get_bitmap_height(img),
		house_x, ground_y - house_h, house_w, house_h, 0);
}

void
DeliveryProgress::draw_bar() const {
	using namespace ProgressSetting;
	DataCenter *DC = DataCenter::get_instance();
	double x = (DC->window_width - bar_w) / 2; 
	double ratio = elapsed / total_time;
	if(ratio > 1) ratio = 1;

	// 進度條：白底、橘色進度、外框
	al_draw_filled_rounded_rectangle(x, bar_y, x + bar_w, bar_y + bar_h, 8, 8, al_map_rgba(255, 255, 255, 200));
	if(ratio > 0.03)
		al_draw_filled_rounded_rectangle(x, bar_y, x + bar_w * ratio, bar_y + bar_h, 8, 8, al_map_rgb(255, 150, 40));
	al_draw_rounded_rectangle(x, bar_y, x + bar_w, bar_y + bar_h, 8, 8, al_map_rgb(90, 70, 50), 2);

	// 終點紅旗：旗桿 + 三角形旗子
	double pole_x = x + bar_w + 12;
	double pole_top = bar_y - 12, pole_bottom = bar_y + bar_h + 6;
	al_draw_line(pole_x, pole_top, pole_x, pole_bottom, al_map_rgb(90, 70, 50), 3);
	al_draw_filled_triangle(pole_x, pole_top, pole_x + 22, pole_top + 8, pole_x, pole_top + 16, al_map_rgb(230, 40, 40));
}