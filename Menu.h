#ifndef MENU_H_INCLUDED
#define MENU_H_INCLUDED

#include <allegro5/bitmap.h>
#include "Button.h"

class Menu
{
public:
	// 玩家在主選單做的選擇
	enum class Choice { NONE, START, ABOUT, EXIT };
	void init();
	Choice update();
	void draw();
private:
	ALLEGRO_BITMAP *background = nullptr;
	Button start_btn, about_btn, exit_btn;
};

#endif