#include "About.h"
#include "data/DataCenter.h"
#include "data/FontCenter.h"
#include <allegro5/allegro_primitives.h>

// 彈出視窗的位置&故事文字
namespace AboutSetting {
	constexpr double panel_x = 90, panel_y = 30;     
	constexpr double panel_w = 620, panel_h = 540;   
	constexpr double pad = 40;                       
	constexpr double view_top = panel_y + 84;        
	constexpr double view_bottom = panel_y + panel_h - 90;  
	constexpr double scroll_step = 40;              
	const char *story =
		"Meet Panda, a food delivery rider on a mission to earn a five-star rating! "
		"But delivering food isn't as easy as it sounds. From annoying pigeons and traffic cones "
		"to powerful winds and angry customers, trouble is everywhere!"
		"\n\n"
		"Help Panda overcome obstacles and deliver the food before running out of fuel. "
		"Succeed, and you'll earn a five-star review and a generous tip. "
		"Fail, and Panda might lose his job and end up working as a clown at the zoo!";
}

void
AboutPage::init() {
	using namespace AboutSetting;
	double w = 160, h = 55;
	close_btn = Button(panel_x + (panel_w - w) / 2, panel_y + panel_h - h - 20, w, h, "CLOSE");
	scroll = 0;
}

// 滑鼠是不是在視窗裡面
bool
AboutPage::mouse_in_panel() const {
	using namespace AboutSetting;
	const Point &m = DataCenter::get_instance()->mouse;
	return m.x >= panel_x && m.x <= panel_x + panel_w
		&& m.y >= panel_y && m.y <= panel_y + panel_h;
}

bool
AboutPage::update() {
	using namespace AboutSetting;
	DataCenter *DC = DataCenter::get_instance();

	scroll -= DC->mouse_wheel * scroll_step;//往下滾是負數，所以減完scroll變大，內容就往上移
	double max_scroll = content_h - (view_bottom - view_top);//max_scroll限制範圍，scroll最小是0，也就是最上面
	if(max_scroll < 0) max_scroll = 0;
	if(scroll > max_scroll) scroll = max_scroll;
	if(scroll < 0) scroll = 0;

	bool just_clicked = DC->mouse_state[1] && !DC->prev_mouse_state[1];
	bool close = close_btn.is_clicked()
		|| (DC->key_state[ALLEGRO_KEY_ESCAPE] && !DC->prev_key_state[ALLEGRO_KEY_ESCAPE])
		|| (just_clicked && !mouse_in_panel());
	if(close) {
		scroll = 0;  
		return true;
	}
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

static bool count_line(int line_num, const char *line, int size, void *extra) {
	int *count = (int *)extra;
	*count += 1;
	return true;  
}

double
AboutPage::draw_content(double y) {
	using namespace AboutSetting;
	FontCenter *FC = FontCenter::get_instance();
	ALLEGRO_FONT *mid = FC->caviar_dreams[FontSize::MEDIUM];
	ALLEGRO_COLOR ink = al_map_rgb(60, 40, 20);
	ALLEGRO_COLOR accent = al_map_rgb(200, 100, 30);
	const double left = panel_x + pad;
	const double max_w = panel_w - pad * 2 - 16; 
	const double line_h = 27;
	const double col2 = panel_x + panel_w / 2 + 10;

	// STORY
	al_draw_text(mid, accent, left, y, ALLEGRO_ALIGN_LEFT, "STORY");
	y += 40;
	al_draw_multiline_text(mid, ink, left, y, max_w, line_h, ALLEGRO_ALIGN_LEFT, story);
	int lines = 0;
	al_do_multiline_text(mid, max_w, story, count_line, &lines);   
	y += lines * line_h + 30;

	// HOW TO PLAY
	al_draw_text(mid, accent, left, y, ALLEGRO_ALIGN_LEFT, "HOW TO PLAY");
	y += 44;
	double r;
	r = draw_key("UP", left, y);     al_draw_text(mid, ink, r + 12, y + 4, ALLEGRO_ALIGN_LEFT, "Jump");
	r = draw_key("II", col2, y);     al_draw_text(mid, ink, r + 12, y + 4, ALLEGRO_ALIGN_LEFT, "Pause");
	y += 50;
	r = draw_key("DOWN", left, y);   al_draw_text(mid, ink, r + 12, y + 4, ALLEGRO_ALIGN_LEFT, "Slide");
	r = draw_key("Mouse", col2, y);  al_draw_text(mid, ink, r + 12, y + 4, ALLEGRO_ALIGN_LEFT, "Use items");
	y += 40;
	return y;
}

void
AboutPage::draw() {
	using namespace AboutSetting;
	DataCenter *DC = DataCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	const double left = panel_x + pad;
	const double right = panel_x + panel_w - pad;
	const double cx = panel_x + panel_w / 2;

	al_draw_filled_rectangle(0, 0, DC->window_width, DC->window_height, al_map_rgba(0, 0, 0, 150));

	al_draw_filled_rounded_rectangle(panel_x, panel_y, panel_x + panel_w, panel_y + panel_h, 20, 20, al_map_rgb(250, 240, 220));
	al_draw_rounded_rectangle(panel_x, panel_y, panel_x + panel_w, panel_y + panel_h, 20, 20, al_map_rgb(120, 100, 80), 4);

	al_draw_text(FC->caviar_dreams[FontSize::LARGE], al_map_rgb(60, 40, 20), cx, panel_y + 20, ALLEGRO_ALIGN_CENTRE, "ABOUT");
	al_draw_line(left, panel_y + 72, right, panel_y + 72, al_map_rgb(200, 180, 150), 2);

	//畫出捲動的內容，設定一個剪裁範圍
	al_set_clipping_rectangle(panel_x, view_top, panel_w, view_bottom - view_top);
	double start_y = view_top + 8 - scroll;          
	double end_y = draw_content(start_y);
	content_h = end_y - start_y + 8;                
	al_reset_clipping_rectangle();                   

	double view_h = view_bottom - view_top;
	if(content_h > view_h) {
		double bar_x = right + 12;
		double bar_h = view_h * view_h / content_h;               
		double bar_y = view_top + (view_h - bar_h) * scroll / (content_h - view_h);
		al_draw_filled_rounded_rectangle(bar_x, view_top, bar_x + 6, view_bottom, 3, 3, al_map_rgb(230, 215, 190));
		al_draw_filled_rounded_rectangle(bar_x, bar_y, bar_x + 6, bar_y + bar_h, 3, 3, al_map_rgb(160, 130, 100));
	}

	close_btn.draw(FC->caviar_dreams[FontSize::MEDIUM]);
}