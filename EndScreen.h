#ifndef ENDSCREEN_H_INCLUDED
#define ENDSCREEN_H_INCLUDED

#include "Button.h"

/**
 * @brief 結束畫面：成功或失敗，下面有RESTART和MENU兩顆按鈕
 */
class EndScreen
{
public:
	enum class Choice { NONE, RESTART, MENU };
	void init();
	void show(bool win);   // 要顯示成功還是失敗：true = 成功，false = 失敗
	Choice update();
	void draw();
private:
	bool win = false;
	Button restart_btn, menu_btn;
};

#endif