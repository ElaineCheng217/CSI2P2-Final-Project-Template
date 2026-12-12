#include "PauseMenu.h"
#include "data/DataCenter.h"
#include "data/FontCenter.h"
#include <allegro5/allegro_primitives.h>

namespace PauseSetting {
	constexpr double pause_size = 50; // 右上角暫停鍵的正方形大小
	constexpr double pause_margin = 15;            // 離畫面邊緣多遠
	constexpr double panel_w = 320, panel_h = 340; // 暫停選單的大小
	constexpr double btn_w = 220, btn_h = 55;
	constexpr double btn_gap = 20;                 // 按鈕之間的距離
}

void
PauseMenu::init() {
	using namespace PauseSetting;
	DataCenter *DC = DataCenter::get_instance();

	// 右上角的暫停鍵
	pause_btn = Button(DC->window_width - pause_size - pause_margin, pause_margin, pause_size, pause_size, "II");

	// 暫停選單裡的三顆按鈕，在畫面正中間由上往下排
	double x = (DC->window_width - btn_w) / 2;
	double panel_y = (DC->window_height - panel_h) / 2;
	double y = panel_y + 90;   
	double step = btn_h + btn_gap;
	resume_btn  = Button(x, y,            btn_w, btn_h, "RESUME");
	restart_btn = Button(x, y + step,     btn_w, btn_h, "RESTART");
	menu_btn    = Button(x, y + step * 2, btn_w, btn_h, "MENU");
}

bool
PauseMenu::pause_clicked() const {
	return pause_btn.is_clicked();
}

void
PauseMenu::draw_pause_button() {
	FontCenter *FC = FontCenter::get_instance();
	pause_btn.draw(FC->caviar_dreams[FontSize::MEDIUM]);
}

PauseMenu::Choice
PauseMenu::update() {
	DataCenter *DC = DataCenter::get_instance();
	if(resume_btn.is_clicked()) return Choice::RESUME;
	if(restart_btn.is_clicked()) return Choice::RESTART;
	if(menu_btn.is_clicked()) return Choice::MENU;
	// 按ESC也可以繼續遊戲
	if(DC->key_state[ALLEGRO_KEY_ESCAPE] && !DC->prev_key_state[ALLEGRO_KEY_ESCAPE]) return Choice::RESUME;
	return Choice::NONE;
}

void
PauseMenu::draw() {
	using namespace PauseSetting;
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	double panel_x = (DC->window_width - panel_w) / 2;
	double panel_y = (DC->window_height - panel_h) / 2;

	// 整個畫面變暗
	al_draw_filled_rectangle(0, 0, DC->window_width, DC->window_height, al_map_rgba(0, 0, 0, 140));
	// 米色圓角方框
	al_draw_filled_rounded_rectangle(panel_x, panel_y, panel_x + panel_w, panel_y + panel_h, 20, 20, al_map_rgb(250, 240, 220));
	al_draw_rounded_rectangle(panel_x, panel_y, panel_x + panel_w, panel_y + panel_h, 20, 20, al_map_rgb(120, 100, 80), 4);
	// 標題
	al_draw_text(FC->caviar_dreams[FontSize::LARGE], al_map_rgb(60, 40, 20),
		DC->window_width / 2, panel_y + 25, ALLEGRO_ALIGN_CENTRE, "PAUSED");
	// 三顆按鈕
	ALLEGRO_FONT *font = FC->caviar_dreams[FontSize::MEDIUM];
	resume_btn.draw(font);
	restart_btn.draw(font);
	menu_btn.draw(font);
}