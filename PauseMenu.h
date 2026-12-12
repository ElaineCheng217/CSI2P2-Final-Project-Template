#ifndef PAUSEMENU_H_INCLUDED
#define PAUSEMENU_H_INCLUDED

#include "Button.h"

/**
 * @brief 暫停功能：遊戲中右上角的暫停鍵，以及暫停後跳出來的選單（繼續、重新開始、回主選單）
 */
class PauseMenu
{
public:
	enum class Choice { NONE, RESUME, RESTART, MENU };
	void init();
	// 遊戲中（LEVEL）用：
	bool pause_clicked() const;   // 右上角的暫停鍵有沒有被按
	void draw_pause_button();    
	// 暫停中（PAUSE）用：
	Choice update();              // 玩家選了哪一個
	void draw();                 
private:
	Button pause_btn;
	Button resume_btn, restart_btn, menu_btn;
};

#endif