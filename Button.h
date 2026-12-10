#ifndef BUTTON_H_INCLUDED
#define BUTTON_H_INCLUDED

#include <string>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "data/DataCenter.h"

//Elaine
class Button
{
public:
	Button() {}
	Button(double x, double y, double w, double h, const std::string &text)
		: x(x), y(y), w(w), h(h), text(text) {}

	bool is_hovered() const {
		const Point &mouse = DataCenter::get_instance()->mouse;
		return mouse.x >= x && mouse.x <= x + w
			&& mouse.y >= y && mouse.y <= y + h;
	}

	bool is_clicked() const {
		DataCenter *DC = DataCenter::get_instance();
		bool just_pressed = DC->mouse_state[1] && !DC->prev_mouse_state[1];
		return just_pressed && is_hovered();
	}

	void draw(ALLEGRO_FONT *font) const {
		// 原本白色，滑鼠移上去變橘色
		ALLEGRO_COLOR fill = is_hovered() ? al_map_rgb(255, 200, 80) : al_map_rgb(255, 255, 255);
		al_draw_filled_rounded_rectangle(x, y, x + w, y + h, 12, 12, fill);
		al_draw_rounded_rectangle(x, y, x + w, y + h, 12, 12, al_map_rgb(40, 40, 40), 3);
		// 文字在按鈕中間
		int font_h = al_get_font_line_height(font);
		al_draw_text(font, al_map_rgb(40, 40, 40),
			x + w / 2, y + (h - font_h) / 2,
			ALLEGRO_ALIGN_CENTRE, text.c_str());
	}

public:
	double x = 0, y = 0, w = 0, h = 0;  
    std::string text; 
};

#endif