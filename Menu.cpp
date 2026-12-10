#include "Menu.h"
#include "data/DataCenter.h"
#include "data/ImageCenter.h"
#include "data/FontCenter.h"
#include <allegro5/allegro_primitives.h>

// 調整背景圖或按鈕大小，改這
namespace MenuSetting {
	constexpr char background_img_path[] = "./assets/image/menu_background.png";
	constexpr double btn_center_x = 560;  
	constexpr double btn_w = 240;
	constexpr double btn_h = 60;
	constexpr double btn_gap = 25;         
	constexpr double first_btn_y = 250;    
}

void
Menu::init() {
	ImageCenter *IC = ImageCenter::get_instance();
	background = IC->get(MenuSetting::background_img_path);

	// 三顆按鈕水平置中，由上往下排
	double x = MenuSetting::btn_center_x - MenuSetting::btn_w / 2;
	double y = MenuSetting::first_btn_y;
	double step = MenuSetting::btn_h + MenuSetting::btn_gap;
	start_btn = Button(x, y,            MenuSetting::btn_w, MenuSetting::btn_h, "START");
	about_btn = Button(x, y + step,     MenuSetting::btn_w, MenuSetting::btn_h, "ABOUT");
	exit_btn  = Button(x, y + step * 2, MenuSetting::btn_w, MenuSetting::btn_h, "EXIT");
}

Menu::Choice
Menu::update() {
	DataCenter *DC = DataCenter::get_instance();
	if(start_btn.is_clicked()) return Choice::START;
	if(about_btn.is_clicked()) return Choice::ABOUT;
	if(exit_btn.is_clicked()) return Choice::EXIT;
	// 按Enter直接開始
	if(DC->key_state[ALLEGRO_KEY_ENTER] && !DC->prev_key_state[ALLEGRO_KEY_ENTER]) return Choice::START;
	return Choice::NONE;
}

void
Menu::draw() {
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();

	al_draw_scaled_bitmap(background,
		0, 0, al_get_bitmap_width(background), al_get_bitmap_height(background),
		0, 0, DC->window_width, DC->window_height, 0);

	// 三顆按鈕
	ALLEGRO_FONT *font = FC->caviar_dreams[FontSize::MEDIUM];
	start_btn.draw(font);
	about_btn.draw(font);
	exit_btn.draw(font);
}