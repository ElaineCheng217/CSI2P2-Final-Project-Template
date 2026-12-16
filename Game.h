#ifndef GAME_H_INCLUDED
#define GAME_H_INCLUDED

#include <allegro5/allegro.h>
#include <allegro5/allegro_audio.h>
#include "UI.h"
#include "Menu.h"
#include "About.h"
#include "Panda.h"
#include "background.h"
#include "Fuel.h"
#include "FuelPickup.h"
#include "ObstacleManager.h"
#include "EndScreen.h"
#include "PauseMenu.h"
#include "SpecialEvent.h"
#include "ItemPickup.h"
#include "Backpack.h"
#include "DeliveryProgress.h"

/**
 * @brief Main class that runs the whole game.
 * @details All game procedures must be processed through this class.
 */
class Game
{
public:
	void execute();
public:
	Game(bool testMode = false);
	~Game();
	void game_init();
	bool game_update();
	void game_draw();
private:
	void reset_level();
private:
	/**
	 * @brief States of the game process in game_update.
	 * @see Game::game_update()
	 */
	/*-----Pandash start-----*/
	enum class STATE {
		MENU,  // 主選單 -> LEVEL, ABOUT, (EXIT 關遊戲)
		ABOUT, // 說明頁 -> MENU
		LEVEL, // 遊戲中 -> PAUSE, END
		PAUSE, // 暫停   -> LEVEL
		END    // 結束   -> MENU（正式結束畫面 12/11 做）
	};
	/*-----Pandash end-----*/
	STATE state;
	ALLEGRO_EVENT event;
	ALLEGRO_BITMAP *game_icon;
	ALLEGRO_BITMAP *background;
private:
	ALLEGRO_DISPLAY *display;
	ALLEGRO_TIMER *timer;
	ALLEGRO_EVENT_QUEUE *event_queue;
	UI *ui;
	/*-----Pandash start-----*/
	Menu *menu;
	AboutPage *about;
	Panda panda;                     
	Background scrollingbackground;  
	Fuel fuel;
	FuelPickup fuelPickup;
	ObstacleManager obstacles;
	EndScreen endscreen;
	PauseMenu pausemenu;
	SpecialEvent specialEvent;
	ItemPickup itemPickup;
	Backpack backpack;          
	DeliveryProgress progress; 
	/*-----Pandash end-----*/
	/*-----Pandash Phase 5 start-----*/
	ALLEGRO_SAMPLE_INSTANCE *bgm = nullptr;
	const char *current_bgm_path = nullptr;

	ALLEGRO_SAMPLE_INSTANCE *countdown_sound = nullptr;
	void update_countdown_audio();
	void stop_countdown_audio();
	void update_bgm();
	/*-----Pandash Phase 5 end-----*/
};

#endif
