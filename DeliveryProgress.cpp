#include "DeliveryProgress.h"
#include "data/DataCenter.h"
#include "data/ImageCenter.h"
#include <allegro5/allegro_primitives.h>
#include <cmath>


namespace ProgressSetting {
	constexpr char house_img_path[] = "./assets/image/arrival.png";
	constexpr double total_time = 60.0;     // 要騎幾秒才會到
	constexpr double near_end_time = 4.0;   // 最後幾秒不再生出新的障礙物
	constexpr double ground_y = 525;        
	constexpr double house_w = 360, house_h = 270;
	constexpr double bar_w = 300, bar_h = 16, bar_y = 22;
	constexpr double alarm_width = 40;      // 紅光從邊邊往內多寬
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
DeliveryProgress::draw_bar(double wind_time, double customer_time) const {
	using namespace ProgressSetting;
	DataCenter *DC = DataCenter::get_instance();
	double x = (DC->window_width - bar_w) / 2; // 置中
	double ratio = elapsed / total_time;
	if(ratio > 1) ratio = 1;

	// 進度條
	al_draw_filled_rounded_rectangle(x, bar_y, x + bar_w, bar_y + bar_h, 8, 8, al_map_rgba(255, 255, 255, 200));
	if(ratio > 0.03)
		al_draw_filled_rounded_rectangle(x, bar_y, x + bar_w * ratio, bar_y + bar_h, 8, 8, al_map_rgb(255, 150, 40));
	al_draw_rounded_rectangle(x, bar_y, x + bar_w, bar_y + bar_h, 8, 8, al_map_rgb(90, 70, 50), 2);

	// 季風、奧客出現的位置：秒數 / 總秒數 = 在進度條上的比例
	double cy = bar_y + bar_h / 2;
	draw_sign(x + bar_w * (wind_time / total_time), cy);
	draw_sign(x + bar_w * (customer_time / total_time), cy);

	// 終點紅旗：旗桿 + 三角形旗子
	double pole_x = x + bar_w + 12;
	double pole_top = bar_y - 12, pole_bottom = bar_y + bar_h + 6;
	al_draw_line(pole_x, pole_top, pole_x, pole_bottom, al_map_rgb(90, 70, 50), 3);
	al_draw_filled_triangle(pole_x, pole_top, pole_x + 22, pole_top + 8, pole_x, pole_top + 16, al_map_rgb(230, 40, 40));
}

// 三角警示牌：黃色三角形 + 咖啡色外框 + 驚嘆號，(cx, cy) 是中心
void
DeliveryProgress::draw_sign(double cx, double cy) const {
	double half_w = 13, top = cy - 13, bottom = cy + 11;
	ALLEGRO_COLOR brown = al_map_rgb(90, 70, 50);
	al_draw_filled_triangle(cx, top, cx - half_w, bottom, cx + half_w, bottom, al_map_rgb(255, 205, 40));
	al_draw_triangle(cx, top, cx - half_w, bottom, cx + half_w, bottom, brown, 2);
	al_draw_line(cx, top + 8, cx, bottom - 8, brown, 3);  // 驚嘆號的直線
	al_draw_filled_circle(cx, bottom - 4, 1.8, brown);    // 驚嘆號的點
}

// 季風、奧客靠近，畫面四周閃紅光
void
DeliveryProgress::draw_alarm(bool on) const {
	using namespace ProgressSetting;
	if(!on) return;
	DataCenter *DC = DataCenter::get_instance();
	double W = DC->window_width, H = DC->window_height;

	// 閃爍：每 0.25 秒切換一次亮／暗（一秒閃 2 次）
	bool light_on = (int)(al_get_time() * 4) % 2 == 0;
	if(!light_on) return;   
	double strength = 0.6;     

	// 一圈一圈的框，越外面越紅、越裡面越淡
	int layers = 10;
	double band = alarm_width / layers;
	for(int i = 0; i < layers; ++i) {
		double a = strength * (1.0 - (double)i / layers);
		ALLEGRO_COLOR red = al_map_rgba_f(1.0 * a, 0, 0, a);  
		double d = i * band + band / 2;  // 這一圈離邊邊多遠
		al_draw_rectangle(d, d, W - d, H - d, red, band);
	}
}