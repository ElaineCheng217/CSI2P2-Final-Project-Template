#include "Game.h"
#include "Utils.h"
#include "data/DataCenter.h"
#include "data/OperationCenter.h"
#include "data/SoundCenter.h"
#include "data/ImageCenter.h"
#include "data/GIFCenter.h"
#include "data/FontCenter.h"
#include "Player.h"
#include "Level.h"
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_acodec.h>
#include <vector>
#include <cstring>
#include <iostream>
#include <cstdlib>
#include <ctime>



// fixed settings
constexpr char game_icon_img_path[] = "./assets/image/game_icon.png";
constexpr char game_start_sound_path[] = "./assets/sound/growl.wav";
constexpr char background_img_path[] = "./assets/image/StartBackground.jpg";
/*-----Pandash Phase 5 start-----*/
constexpr char menu_music_path[] = "./assets/sound/MenuMusic.ogg";
constexpr char game_music_path[] = "./assets/sound/GameMusic.ogg";
constexpr char gameover_music_path[] = "./assets/sound/GameOver.ogg";
constexpr char success_music_path[] = "./assets/sound/Success.ogg";
constexpr char fuel_pickup_sound_path[] = "./assets/sound/FuelPickup.ogg";
constexpr char countdown_sound_path[] = "./assets/sound/Countdown.ogg";
/*-----Pandash Phase 5 end-----*/
/**
 * @brief Game entry.
 * @details The function processes all allegro events and update the event state to a generic data storage (i.e. DataCenter).
 * For timer event, the game_update and game_draw function will be called if and only if the current is timer.
 */
void
Game::execute() {
	DataCenter *DC = DataCenter::get_instance();
	// main game loop
	bool run = true;
	while(run) {
		// process all events here
		al_wait_for_event(event_queue, &event);
		switch(event.type) {
			case ALLEGRO_EVENT_TIMER: {
				run &= game_update();
				game_draw();
				break;
			} case ALLEGRO_EVENT_DISPLAY_CLOSE: { // stop game
				run = false;
				break;
			} case ALLEGRO_EVENT_KEY_DOWN: {
				DC->key_state[event.keyboard.keycode] = true;
				if(state == STATE::LEVEL && !specialEvent.isActive() && event.keyboard.keycode == ALLEGRO_KEY_UP) {
					panda.jump();
				}
				break;
			} case ALLEGRO_EVENT_KEY_UP: {
				DC->key_state[event.keyboard.keycode] = false;
				break;
			} case ALLEGRO_EVENT_MOUSE_AXES: {
				DC->mouse.x = event.mouse.x;
				DC->mouse.y = event.mouse.y;
				DC->mouse_wheel += event.mouse.dz;  // 滾輪滾了幾格
				break;
			} case ALLEGRO_EVENT_MOUSE_BUTTON_DOWN: {
				DC->mouse_state[event.mouse.button] = true;
				break;
			} case ALLEGRO_EVENT_MOUSE_BUTTON_UP: {
				DC->mouse_state[event.mouse.button] = false;
				break;
			} default: break;
		}
	}
}

/**
 * @brief Initialize all allegro addons and the game body.
 * @details Only one timer is created since a game and all its data should be processed synchronously.
 */
Game::Game(bool testMode) {
	DataCenter *DC = DataCenter::get_instance();
	GAME_ASSERT(al_init(), "failed to initialize allegro.");

	// initialize allegro addons
	bool addon_init = true;
	addon_init &= al_init_primitives_addon();
	addon_init &= al_init_font_addon();
	addon_init &= al_init_ttf_addon();
	addon_init &= al_init_image_addon();
	addon_init &= al_init_acodec_addon();
	GAME_ASSERT(addon_init, "failed to initialize allegro addons.");

	if(testMode) {
		timer = nullptr;
		event_queue = nullptr;
		display = nullptr;
		debug_log("Game initialized in test mode.\n");
		return;
	}

	// initialize events
	bool event_init = true;
	event_init &= al_install_keyboard();
	event_init &= al_install_mouse();
	event_init &= al_install_audio();
	GAME_ASSERT(event_init, "failed to initialize allegro events.");

	// initialize game body
	GAME_ASSERT(
		timer = al_create_timer(1.0 / DC->FPS),
		"failed to create timer.");
	GAME_ASSERT(
		event_queue = al_create_event_queue(),
		"failed to create event queue.");
	GAME_ASSERT(
		display = al_create_display(DC->window_width, DC->window_height),
		"failed to create display.");

	debug_log("Game initialized.\n");
	game_init();
}

/**
 * @brief Initialize all auxiliary resources.
 */
void
Game::game_init() {
	DataCenter *DC = DataCenter::get_instance();
	SoundCenter *SC = SoundCenter::get_instance();
	ImageCenter *IC = ImageCenter::get_instance();
	FontCenter *FC = FontCenter::get_instance();
	// set window icon
	game_icon = IC->get(game_icon_img_path);
	al_set_display_icon(display, game_icon);

	// register events to event_queue
    al_register_event_source(event_queue, al_get_display_event_source(display));
    al_register_event_source(event_queue, al_get_keyboard_event_source());
    al_register_event_source(event_queue, al_get_mouse_event_source());
    al_register_event_source(event_queue, al_get_timer_event_source(timer));

	// init sound setting
	SC->init();

	// init font setting
	FC->init();

	ui = new UI();
	ui->init();

	DC->level->init();

	// game start
	background = IC->get(background_img_path);
	debug_log("Game state: change to MENU\n");
	menu = new Menu();
	menu->init();
	about = new AboutPage();
	about->init();
	scrollingbackground.init(DC->window_width, DC->window_height);  
	panda.init();
	std::srand(static_cast<unsigned int>(std::time(nullptr)));
	fuelPickup.init();
	fuelPickup.reset();
	specialEvent.init(); 
	itemPickup.init(); 
	backpack.init();   
	endscreen.init();
	pausemenu.init();

// Preload obstacle assets
IC->get("./assets/image/obstacle/cone.png");
GIFCenter::get_instance()->get("./assets/image/obstacle/pigeon.gif");
state = STATE::MENU;
al_start_timer(timer);
}

/**
 * @brief The function processes all data update.
 * @details The behavior of the whole game body is determined by its state.
 * @return Whether the game should keep running (true) or reaches the termination criteria (false).
 * @see Game::STATE
 */
bool
Game::game_update() { 
	DataCenter *DC = DataCenter::get_instance();
	SoundCenter *SC = SoundCenter::get_instance();
	const char *end_music_path = nullptr; //用來記錄this frame是成功or失敗
	switch(state) {
		case STATE::MENU: {
			Menu::Choice choice = menu->update();
			if(choice == Menu::Choice::START) {
				debug_log("<Game> state: change to LEVEL\n");
				reset_level();
				state = STATE::LEVEL;
			} else if(choice == Menu::Choice::ABOUT) {
				debug_log("<Game> state: change to ABOUT\n");
				state = STATE::ABOUT;
			} else if(choice == Menu::Choice::EXIT) {
				return false;   
			}
			break;
		} case STATE::ABOUT: {
			if(about->update()) {
				debug_log("<Game> state: change to MENU\n");
				state = STATE::MENU;
			}
			break;
		}case STATE::LEVEL: {
			backpack.update(1.0 / DC->FPS, !specialEvent.isActive());
			if(specialEvent.willReachPanda(scrollingbackground.get_speed())) {
				ItemType need = (specialEvent.getType() == SpecialEventType::WIND) ? ItemType::SHIELD : ItemType::GLOVE;
				if(backpack.get_using() == need) {
					specialEvent.defeat();     
				}
				backpack.finish_using();        
			}
			panda.setHolding(backpack.get_using());   
			bool wasBlocked = specialEvent.isActive();
			specialEvent.update(1.0 / DC->FPS,DC->window_width,scrollingbackground.get_speed());
			bool blocked = wasBlocked || specialEvent.isActive();
		if(!blocked){
			panda.slide(DC->key_state[ALLEGRO_KEY_DOWN]);
			
			panda.update();
			scrollingbackground.update();
			// 剩4秒快到終點、或右邊剛生出障礙物時，先不要生油箱
			fuelPickup.setSpawning(!progress.near_end() && obstacles.right_side_clear(150));
			fuelPickup.update(1.0 / DC->FPS,DC->window_width);
			itemPickup.update(1.0/DC->FPS,DC->window_width,scrollingbackground.get_speed());

			ItemType collectedItem = itemPickup.checkCollision(panda.getLeft(),panda.getRight(),panda.getTop(),panda.getBottom());

			backpack.add(collectedItem);   // 撿到的道具放進背包

			if(collectedItem == ItemType::GLOVE || collectedItem == ItemType::SHIELD) {
				SC->play(fuel_pickup_sound_path, ALLEGRO_PLAYMODE_ONCE);
				}
			if(fuelPickup.checkCollision(panda.getLeft(),panda.getRight(),panda.getTop(),panda.getBottom())){
				fuel.refill(15.0f);
				SC->play(fuel_pickup_sound_path, ALLEGRO_PLAYMODE_ONCE);

				fuelPickup.collect();

			}
			//障礙物移動 + 檢查有沒有撞到熊貓，撞到就扣油
			// 快到終點、或油箱還在右邊時，先不要生障礙物
			obstacles.set_spawning(!progress.near_end() && fuelPickup.getRight() < DC->window_width - 150);
			Rectangle panda_box(panda.getLeft(), panda.getTop(), panda.getRight(), panda.getBottom());
			int damage = obstacles.update(scrollingbackground.get_speed(), panda_box);
			if(damage > 0) {
				fuel.refill(-damage);   // refill負的 = 扣油
				debug_log("<Game> hit! fuel -%d\n", damage);
			}
		}
		else{
			panda.slide(false);
			panda.update();
		}
			fuel.update(1.0/DC->FPS); //FPS == 60 frames/sec (delta t = 1/60秒，一秒更新60次)

			// 送餐進度，時間到就抵達 -> 成功畫面
			if(progress.update(1.0 / DC->FPS, blocked)) {
				endscreen.show(true);
				end_music_path = success_music_path; 
				debug_log("<Game> state: change to END (win)\n");
				state = STATE::END;
				break;
			}
			// 按H顯示/隱藏碰撞框（測試用）
			if(DC->key_state[ALLEGRO_KEY_H] && !DC->prev_key_state[ALLEGRO_KEY_H]) {
				obstacles.toggle_hitbox();
			}
			if(fuel.isEmpty()){
				endscreen.show(false);
				end_music_path = gameover_music_path;
				debug_log("<Game> state: change to END\n");
				state = STATE::END;
				break;
			}
			// 按右上角的暫停鍵（或 ESC）-> 暫停
			bool esc = DC->key_state[ALLEGRO_KEY_ESCAPE] && !DC->prev_key_state[ALLEGRO_KEY_ESCAPE];
			if(pausemenu.pause_clicked() || esc) {
				debug_log("<Game> state: change to PAUSE\n");
				state = STATE::PAUSE;
			}
			break;
				} case STATE::PAUSE: {
			// 暫停選單的三顆按鈕
			PauseMenu::Choice choice = pausemenu.update();
			if(choice == PauseMenu::Choice::RESUME) {
				debug_log("<Game> state: change to LEVEL\n");
				state = STATE::LEVEL;
			} else if(choice == PauseMenu::Choice::RESTART) {
				reset_level();
				debug_log("<Game> state: change to LEVEL\n");
				state = STATE::LEVEL;
			} else if(choice == PauseMenu::Choice::MENU) {
				debug_log("<Game> state: change to MENU\n");
				state = STATE::MENU;
			}
			break;
		} case STATE::END: {
		// 結束畫面的按鈕
			EndScreen::Choice choice = endscreen.update();
			if(choice == EndScreen::Choice::RESTART) {
				reset_level();
				debug_log("<Game> state: change to LEVEL\n");
				state = STATE::LEVEL;
			} else if(choice == EndScreen::Choice::MENU) {
				debug_log("<Game> state: change to MENU\n");
				state = STATE::MENU;
			}
			if(state != STATE::END) { //為了避免成功或失敗的音效重疊到新開始得遊戲
    			SC->stop_all(gameover_music_path);
    			SC->stop_all(success_music_path);
			}
			break;
		}
	}
	update_bgm();
	update_countdown_audio();
	if(end_music_path != nullptr) {
    	SC->play(end_music_path, ALLEGRO_PLAYMODE_ONCE);
	}
	SC->update();

	memcpy(DC->prev_key_state, DC->key_state, sizeof(DC->key_state));
	memcpy(DC->prev_mouse_state, DC->mouse_state, sizeof(DC->mouse_state));
	DC->mouse_wheel = 0; // 每一幀結束時把mouse_wheel歸零
	return true;
}

/**
 * @brief Draw the whole game and objects.
 */
void
Game::game_draw() {
	DataCenter* DC = DataCenter::get_instance();
	al_clear_to_color(al_map_rgb(100, 100, 100));

	switch(state) {
		case STATE::MENU: {
			menu->draw();
			break;
		}
		case STATE::ABOUT: {
			menu->draw();    // 先畫主選單當背景
			about->draw();   // 再把彈出視窗蓋在上面
			break;
		} case STATE::LEVEL: {
			scrollingbackground.draw(); 
			progress.draw_house(scrollingbackground.get_speed(), panda.getRight()); 
			fuelPickup.draw();
			itemPickup.draw();
			obstacles.draw(); 
			specialEvent.draw();  
			panda.draw();
			progress.draw_alarm(specialEvent.getState() == SpecialEventState::APPROACHING); 
			fuel.draw(); 
			specialEvent.drawCountdown(DC->window_width);
			progress.draw_bar(specialEvent.getWindSpawnTime(), specialEvent.getCustomerSpawnTime());
			backpack.draw();       
			pausemenu.draw_pause_button();    
			break;
		} case STATE::PAUSE: {
			scrollingbackground.draw();
			progress.draw_house(scrollingbackground.get_speed(), panda.getRight()); 
			fuelPickup.draw();
			obstacles.draw();
			panda.draw();
			specialEvent.draw();  
			progress.draw_alarm(specialEvent.getState() == SpecialEventState::APPROACHING);  
			fuel.draw();
			specialEvent.drawCountdown(DC->window_width);
			progress.draw_bar(specialEvent.getWindSpawnTime(), specialEvent.getCustomerSpawnTime());
			backpack.draw();
			pausemenu.draw();
			break;
		} case STATE::END: {
			endscreen.draw();
			break;
		}
	}
	al_flip_display();
}

// 重新開始一局，把所有東西都恢復成一開始的樣子
void
Game::reset_level() {
	stop_countdown_audio();
	fuel.reset();
	fuelPickup.reset();
	obstacles.reset();
	panda.reset();
	specialEvent.reset();
	itemPickup.reset();
	backpack.reset(); 
	progress.reset();  
}

/*-----Pandash Phase 5 start-----*/
void Game::update_bgm() {
    SoundCenter *SC = SoundCenter::get_instance();

    const char *desired_path = nullptr;

    switch(state) {
        case STATE::MENU:
        case STATE::ABOUT:
            desired_path = menu_music_path;
            break;

        case STATE::LEVEL:
        case STATE::PAUSE:
            desired_path = game_music_path;
            break;

        case STATE::END:
            desired_path = nullptr;
            break;
    }

    // 如果要播放的音樂改變，就切換音樂
    if(current_bgm_path != desired_path) {
        SC->stop(bgm);
        bgm = nullptr;

        current_bgm_path = desired_path;

        if(desired_path != nullptr) {
            bgm = SC->play(
                desired_path,
                ALLEGRO_PLAYMODE_LOOP
            );
        }
    }

    // 處理暫停與恢復
    if(bgm != nullptr) {
        if(state == STATE::PAUSE &&
           SC->is_playing(bgm)) {
            SC->toggle_playing(bgm);
        }
        else if(state != STATE::PAUSE &&
                !SC->is_playing(bgm)) {
            SC->toggle_playing(bgm);
        }
    }
}

void Game::stop_countdown_audio() {
    SoundCenter *SC = SoundCenter::get_instance();

    if(countdown_sound != nullptr) {
        SC->stop(countdown_sound);
        countdown_sound = nullptr;
    }
}

void Game::update_countdown_audio() {
    SoundCenter *SC = SoundCenter::get_instance();

    // 暫停遊戲時暫停音效
    if(state == STATE::PAUSE) {
        if(countdown_sound != nullptr &&
           SC->is_playing(countdown_sound)) {

            SC->toggle_playing(countdown_sound);
        }
        return;
    }

    // 不在遊戲關卡中，停止音效
    if(state != STATE::LEVEL) {
        stop_countdown_audio();
        return;
    }

    SpecialEventState event_state = specialEvent.getState();

    // 特殊事件靠近或阻擋熊貓時，持續播放音效
    if(event_state == SpecialEventState::APPROACHING ||
       event_state == SpecialEventState::BLOCKING) {

        if(countdown_sound == nullptr) {
            countdown_sound = SC->play(
                countdown_sound_path,
                ALLEGRO_PLAYMODE_LOOP
            );
        }
        else if(!SC->is_playing(countdown_sound)) {
            SC->toggle_playing(countdown_sound);
        }
    }
    else {
        // 特殊事件結束或被擊退
        stop_countdown_audio();
    }
}
/*-----Pandash Phase 5 end-----*/


Game::~Game() {
	if(bgm != nullptr) {
    	SoundCenter::get_instance()->stop(bgm);
    	bgm = nullptr;
	}
	stop_countdown_audio();
	panda.destroy();  
	specialEvent.destroy();
	itemPickup.destroy();
	if(display) al_destroy_display(display);
	if(timer) al_destroy_timer(timer);
	if(event_queue) al_destroy_event_queue(event_queue);
	delete menu;
	delete about;
}
