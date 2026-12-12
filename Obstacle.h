#ifndef OBSTACLE_H_INCLUDED
#define OBSTACLE_H_INCLUDED

#include "shapes/Rectangle.h"

// 障礙物的種類
enum class ObstacleType { CONE, PIGEON };

/**
 * @brief 一個障礙物：三角錐（在地上）或鴿子（在空中）。
 */
class Obstacle
{
public:
	Obstacle(ObstacleType type, double x);
	void update(double scroll_speed);   // 往左移
	void draw() const;
	Rectangle get_hitbox() const;       // 碰撞框
	int get_damage() const;             // 撞到扣幾格油
	bool is_off_screen() const;         // 是不是已經完全跑出畫面左邊
private:
	ObstacleType type;
	double x, y;    
	double w, h;   
};

#endif