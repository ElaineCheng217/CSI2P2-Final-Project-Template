#ifndef OBSTACLEMANAGER_H_INCLUDED
#define OBSTACLEMANAGER_H_INCLUDED

#include <vector>
#include "Obstacle.h"

/**
 * @brief 撞到時跳出來的紅字，會往上飄並慢慢消失。
 */
struct DamagePopup {
	double x, y;   
	int amount;    
	int life;     
};

/**
 * @brief 管理畫面上所有的障礙物：定時生出新的、移動、刪掉跑出畫面的、檢查有沒有撞到熊貓。
 */
class ObstacleManager
{
public:
	void reset();   // 新的一局：清空所有障礙物
	// 每一幀呼叫。回傳這一幀熊貓撞到障礙物、總共要扣幾格油（沒撞到就是0）
	int update(double scroll_speed, const Rectangle &panda_box);
	void draw() const;
	void set_spawning(bool on) { spawning = on; }   // 要不要繼續生新的障礙物（快到終點時關掉）
	bool right_side_clear(double gap) const;  // 畫面最右邊gap像素內有沒有障礙物（沒有=true）
	void toggle_hitbox() { show_hitbox = !show_hitbox; }   // 按H顯示/隱藏碰撞框（測試用）
private:
	void spawn();   // 在畫面右邊生出一個新的障礙物
private:
	std::vector<Obstacle> obstacles;
	std::vector<DamagePopup> popups;   // 畫面上的紅字
	int spawn_timer = 0;        // 倒數幾幀後生下一個
	bool show_hitbox = false;
	bool spawning = true;
	Rectangle last_panda_box;   // 記住熊貓的碰撞框，畫碰撞框時用
};

#endif