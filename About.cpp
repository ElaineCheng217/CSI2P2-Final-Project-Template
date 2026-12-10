#include "About.h"
#include "data/DataCenter.h"
#include "data/FontCenter.h"
#include <allegro5/allegro_primitives.h>

// 彈出視窗&說明文字
namespace AboutSetting {
	constexpr double panel_x = 90, panel_y = 30;     
	constexpr double panel_w = 620, panel_h = 540;  
	constexpr double pad = 40;                       

	const char *story[] = {
		"Panda delivers food around the city.",
		"Reach the customer before the fuel runs out!",
		"Success: a 5-star review and tips.",
		"Fail: fired... now a clown at the zoo.",
	};
	constexpr int story_count = sizeof(story) / sizeof(story[0]);
}

void
AboutPage::init() {
	using namespace AboutSetting;
	double w = 160, h = 55;
	back_btn = Button(panel_x + (panel_w - w) / 2, panel_y + panel_h - h - 20, w, h, "BACK");
}

bool
AboutPage::mouse_in_panel() const {
	using namespace AboutSetting;
	const Point &m = DataCenter::get_instance()->mouse;
	return m.x >= panel_x && m.x <= panel_x + panel_w
		&& m.y >= panel_y && m.y <= panel_y + panel_h;
}

bool
AboutPage::update() {
	DataCenter *DC = DataCenter::get_instance();
	if(back_btn.is_clicked()) return true;
	if(DC->key_state[ALLEGRO_KEY_ESCAPE] && !DC->prev_key_state[ALLEGRO_KEY_ESCAPE]) return true;
	// 點視窗外面也會關掉
	bool just_clicked = DC->mouse_state[1] && !DC->prev_mouse_state[1];
	if(just_clicked && !mouse_in_panel()) return true;
	return false;
}

double
AboutPage::draw_key(const char *key, double x, double y) {
	FontCenter *FC = FontCenter::get_instance();
	ALLEGRO_FONT *font = FC->caviar_dreams[FontSize::MEDIUM];
	double text_w = al_get_text_width(font, key);
	double box_w = text_w + 24;
	double box_h = 34;
	al_draw_filled_rounded_rectangle(x, y, x + box_w, y + box_h, 6, 6, al_map_rgb(255, 255, 255));
	al_draw_rounded_rectangle(x, y, x + box_w, y + box_h, 6, 6, al_map_rgb(120, 100, 80), 2);
	al_draw_text(font, al_map_rgb(60, 40, 20), x + box_w / 2, y + 4, ALLEGRO_ALIGN_CENTRE, key);
	return x + box_w;
}

void
AboutPage::draw() {
	using namespace AboutSetting;
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	ALLEGRO_FONT *big = FC->caviar_dreams[FontSize::LARGE];
	ALLEGRO_FONT *mid = FC->caviar_dreams[FontSize::MEDIUM];
	ALLEGRO_COLOR ink = al_map_rgb(60, 40, 20);         
	ALLEGRO_COLOR accent = al_map_rgb(200, 100, 30);    
	const double left = panel_x + pad;
	const double cx = panel_x + panel_w / 2;          

	al_draw_filled_rectangle(0, 0, DC->window_width, DC->window_height, al_map_rgba(0, 0, 0, 150));

	al_draw_filled_rounded_rectangle(panel_x, panel_y, panel_x + panel_w, panel_y + panel_h, 20, 20, al_map_rgb(250, 240, 220));
	al_draw_rounded_rectangle(panel_x, panel_y, panel_x + panel_w, panel_y + panel_h, 20, 20, al_map_rgb(120, 100, 80), 4);

	al_draw_text(big, ink, cx, panel_y + 20, ALLEGRO_ALIGN_CENTRE, "ABOUT");
	al_draw_line(left, panel_y + 72, panel_x + panel_w - pad, panel_y + 72, al_map_rgb(200, 180, 150), 2);

	double y = panel_y + 88;
	al_draw_text(mid, accent, left, y, ALLEGRO_ALIGN_LEFT, "STORY");
	y += 36;
	for(int i = 0; i < story_count; ++i) {
		al_draw_text(mid, ink, left, y, ALLEGRO_ALIGN_LEFT, story[i]);
		y += 32;
	}

	y += 18;
	al_draw_text(mid, accent, left, y, ALLEGRO_ALIGN_LEFT, "HOW TO PLAY");
	y += 40;
	const double col2 = cx + 10; 
	double r;
	r = draw_key("UP", left, y);     al_draw_text(mid, ink, r + 12, y + 4, ALLEGRO_ALIGN_LEFT, "Jump");
	r = draw_key("P", col2, y);      al_draw_text(mid, ink, r + 12, y + 4, ALLEGRO_ALIGN_LEFT, "Pause");
	y += 46;
	r = draw_key("DOWN", left, y);   al_draw_text(mid, ink, r + 12, y + 4, ALLEGRO_ALIGN_LEFT, "Slide");
	r = draw_key("Mouse", col2, y);  al_draw_text(mid, ink, r + 12, y + 4, ALLEGRO_ALIGN_LEFT, "Use items");
	y += 50;

	ALLEGRO_COLOR danger = al_map_rgb(200, 40, 40);
	al_draw_text(mid, danger, left, y, ALLEGRO_ALIGN_LEFT, "Cone  -3 fuel");
	al_draw_text(mid, danger, col2, y, ALLEGRO_ALIGN_LEFT, "Pigeon  -5 fuel");

	back_btn.draw(mid);
}