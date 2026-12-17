#include "ObstacleManager.h"
#include "data/DataCenter.h"
#include "data/FontCenter.h"
#include <allegro5/allegro_primitives.h>
#include <cstdlib>
#include <ctime>

namespace ObstacleManagerSetting {
	constexpr int first_delay = 90;    // 開始後1.5 秒(90幀)才出現第一個
	constexpr int min_gap = 80;        // 兩個障礙物之間最少隔幾幀(1.2s)
	constexpr int max_gap = 140;       // 最多隔幾幀(2.3s)
	constexpr int popup_life = 45;     // 紅字顯示多久（0.75 秒）
}

void
ObstacleManager::reset() {
	obstacles.clear();
	popups.clear();
	spawning = true;
	spawn_timer = ObstacleManagerSetting::first_delay;
	srand(time(nullptr));   // 讓每一局的隨機順序都不一樣
}

void
ObstacleManager::spawn() {
	DataCenter *DC = DataCenter::get_instance();
	ObstacleType type = (rand() % 2 == 0) ? ObstacleType::CONE :
    //rand()%2會得到0或1，0是三角錐，1是鴿子，所以機率各半
    ObstacleType::PIGEON;
	// 從畫面右邊外面一點點出現
	obstacles.push_back(Obstacle(type, DC->window_width + 10));
}

// 畫面最右邊gap像素內，沒有任何障礙物就回傳 true（油箱要出現前先檢查）
bool
ObstacleManager::right_side_clear(double gap) const {
	DataCenter *DC = DataCenter::get_instance();
	for(const Obstacle &o : obstacles) {
		if(o.get_hitbox().x2 > DC->window_width - gap) return false;
	}
	return true;
}

int
ObstacleManager::update(double scroll_speed, const Rectangle &panda_box) {
	using namespace ObstacleManagerSetting;
	last_panda_box = panda_box;

	// 倒數，時間到就生一個新的，再隨機決定下一個要等多久
	spawn_timer--; // 每一幀倒數1
	if(spawn_timer <= 0 && spawning) { // <=0就生一個新的障礙物
		spawn();
		spawn_timer = min_gap + rand() % (max_gap - min_gap + 1);// 重新隨機設定下一次要等幾幀(80~140)
	}

	// 每個障礙物往左移
	for(Obstacle &o : obstacles) {
		o.update(scroll_speed);
	}

	// 檢查每個障礙物：撞到熊貓就扣油、跳出紅字、刪掉；跑出畫面也刪掉
	int damage = 0;
	for(size_t i = 0; i < obstacles.size(); ++i) {
		Rectangle box = obstacles[i].get_hitbox();
		bool hit = box.overlap(panda_box);
		if(hit) {
			damage += obstacles[i].get_damage();
			// 紅字出現在障礙物上方
			popups.push_back(DamagePopup{ (box.x1 + box.x2) / 2, box.y1 - 10, obstacles[i].get_damage(), popup_life });
		}
		if(hit || obstacles[i].is_off_screen()) {
			obstacles.erase(obstacles.begin() + i);
			--i;   // 刪掉一個之後，後面的會往前補，所以 i 要退一格
		}
	}

	// 紅字往上飄，時間到就刪掉(45幀)
	for(size_t i = 0; i < popups.size(); ++i) {
		popups[i].y -= 1;
		popups[i].life--;
		if(popups[i].life <= 0) {
			popups.erase(popups.begin() + i);
			--i;
		}
	}
	return damage;
}

void
ObstacleManager::draw() const {
	FontCenter *FC = FontCenter::get_instance();
	for(const Obstacle &o : obstacles) {
		o.draw();
	}

	// 紅字：越接近消失越透明
	for(const DamagePopup &p : popups) {
		float a = (float)p.life / ObstacleManagerSetting::popup_life;   // 1 = 不透明，0 = 完全透明
		// Allegro 的半透明顏色要把 r、g、b 都乘上 a
		ALLEGRO_COLOR shadow = al_map_rgba_f(0, 0, 0, a * 0.6f);
		ALLEGRO_COLOR red = al_map_rgba_f(0.9f * a, 0.1f * a, 0.1f * a, a);
		al_draw_textf(FC->caviar_dreams[FontSize::LARGE], shadow, p.x + 2, p.y + 2, ALLEGRO_ALIGN_CENTRE, "-%d", p.amount);
		al_draw_textf(FC->caviar_dreams[FontSize::LARGE], red, p.x, p.y, ALLEGRO_ALIGN_CENTRE, "-%d", p.amount);
	}

	// 測試用：把碰撞框畫成紅色外框
	if(show_hitbox) {
		ALLEGRO_COLOR red = al_map_rgb(255, 0, 0);
		for(const Obstacle &o : obstacles) {
			Rectangle r = o.get_hitbox();
			al_draw_rectangle(r.x1, r.y1, r.x2, r.y2, red, 2);
		}
		const Rectangle &p = last_panda_box;
		al_draw_rectangle(p.x1, p.y1, p.x2, p.y2, red, 2);
	}
}