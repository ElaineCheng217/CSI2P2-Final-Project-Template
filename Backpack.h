#ifndef BACKPACK_H_INCLUDED
#define BACKPACK_H_INCLUDED

#include <vector>
#include "ItemPickup.h"   

/**
 * @brief 背包工具列：畫面右下角4格，放撿到的盾牌和拳擊手套。
 * @details 用滑鼠點一格就把道具拿出來用，拿出來的道具會維持3秒，
 * 時間到還沒擋到東西，道具浪費。
 */
class Backpack
{
public:
	void init();
	void reset();     // 新一局清空背包
	bool add(ItemType item);                 
	void update(double dt, bool can_use);    
	void draw();
	ItemType get_using() const { return using_item; }//現在手上拿著什麼（沒有就是NONE）
	void finish_using() { using_item = ItemType::NONE; } // 道具用掉了
private:
	double slot_x(int i) const;              // 第 i 格的左上角 x
	bool can_use_now = true;                 // 現在能不能點（被擋時不能再點）
	std::vector<ItemType> items;             // 背包裡的道具，最多4個
	ItemType using_item = ItemType::NONE;    // 正在使用的道具
	double use_timer = 0;                    // 道具還能拿多久（秒）
};

#endif