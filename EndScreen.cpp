#include "EndScreen.h"
#include "data/DataCenter.h"
#include "data/ImageCenter.h"
#include "data/FontCenter.h"
#include <allegro5/allegro_primitives.h>

namespace EndScreenSetting {
	constexpr char win_img_path[] = "./assets/image/screen/win.png";
	constexpr char lose_img_path[] = "./assets/image/screen/lose.png";
	constexpr double btn_w = 200, btn_h = 55;
	constexpr double btn_y = 525;   
	constexpr double btn_gap = 40;  
}

void
EndScreen::init() {
	using namespace EndScreenSetting;
	DataCenter *DC = DataCenter::get_instance();
	double cx = DC->window_width / 2;
	restart_btn = Button(cx - btn_gap / 2 - btn_w, btn_y, btn_w, btn_h, "RESTART");
	menu_btn    = Button(cx + btn_gap / 2,         btn_y, btn_w, btn_h, "MENU");
}

void
EndScreen::show(bool win) {
	this->win = win;
}

EndScreen::Choice
EndScreen::update() {
	DataCenter *DC = DataCenter::get_instance();
	if(restart_btn.is_clicked()) return Choice::RESTART;
	if(menu_btn.is_clicked()) return Choice::MENU;
	// 鍵盤捷徑：Enter = 再玩一次
	if(DC->key_state[ALLEGRO_KEY_ENTER] && !DC->prev_key_state[ALLEGRO_KEY_ENTER]) return Choice::RESTART;
	return Choice::NONE;
}

void
EndScreen::draw() {
	using namespace EndScreenSetting;
	DataCenter *DC = DataCenter::get_instance();
	ImageCenter *IC = ImageCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();

	// 背景圖，縮放成整個視窗大小
	ALLEGRO_BITMAP *img = IC->get(win ? win_img_path : lose_img_path);
	al_draw_scaled_bitmap(img,
		0, 0, al_get_bitmap_width(img), al_get_bitmap_height(img),
		0, 0, DC->window_width, DC->window_height, 0);

	// 按鈕後面墊一條半透明的黑色
	al_draw_filled_rectangle(0, btn_y - 15, DC->window_width, DC->window_height, al_map_rgba(0, 0, 0, 90));

	// 兩顆按鈕
	restart_btn.draw(FC->caviar_dreams[FontSize::MEDIUM]);
	menu_btn.draw(FC->caviar_dreams[FontSize::MEDIUM]);
}