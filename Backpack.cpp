#include "Backpack.h"
#include "data/DataCenter.h"
#include "data/ImageCenter.h"
#include <allegro5/allegro_primitives.h>

namespace BackpackSetting {
	constexpr char shield_img_path[] = "./assets/image/item/shield.png";
	constexpr char glove_img_path[] = "./assets/image/item/boxing_glove.png";
	constexpr int max_items = 4;          // 背包最多4格
	constexpr double slot_size = 64;      // 每一格的大小（正方形）
	constexpr double slot_gap = 10;       // 格子之間的距離
	constexpr double margin = 15;         // 離畫面右邊、下面多遠
	constexpr double use_time = 3.0;      // 拿出來的道具可以維持幾秒
}

void
Backpack::init() {
	reset();
}

void
Backpack::reset() {
	items.clear();
	using_item = ItemType::NONE;
	use_timer = 0;
}

bool
Backpack::add(ItemType item) {
	if(item == ItemType::NONE) return false;
	if((int)items.size() >= BackpackSetting::max_items) return false;//背包滿了
	items.push_back(item);
	return true;
}

// 第i格的左上角x：4格靠右下角排一列
double
Backpack::slot_x(int i) const {
	using namespace BackpackSetting;
	DataCenter *DC = DataCenter::get_instance();
	double total_w = max_items * slot_size + (max_items - 1) * slot_gap;
	return DC->window_width - margin - total_w + i * (slot_size + slot_gap);
}

void
Backpack::update(double dt, bool can_use) {
	using namespace BackpackSetting;
	DataCenter *DC = DataCenter::get_instance();
	can_use_now = can_use && using_item == ItemType::NONE;//已經拿著一個就不能再拿

	// 手上的道具倒數，時間到就消失（浪費掉）
	if(using_item != ItemType::NONE) {
		use_timer -= dt;
		if(use_timer <= 0) {
			using_item = ItemType::NONE;
		}
	}

	// 滑鼠點了哪一格，就把那一格的道具拿出來用
	bool just_clicked = DC->mouse_state[1] && !DC->prev_mouse_state[1];
	if(!just_clicked || !can_use_now) return;
	double y = DC->window_height - margin - slot_size;
	const Point &m = DC->mouse;
	for(int i = 0; i < (int)items.size(); ++i) {
		double x = slot_x(i);
		if(m.x >= x && m.x <= x + slot_size && m.y >= y && m.y <= y + slot_size) {
			using_item = items[i];
			use_timer = use_time;
			items.erase(items.begin() + i);   // 從背包拿出來，後面的會往前補
			break;
		}
	}
}

void
Backpack::draw() {
	using namespace BackpackSetting;
	DataCenter *DC = DataCenter::get_instance();
	ImageCenter *IC = ImageCenter::get_instance();
	double y = DC->window_height - margin - slot_size;
	const Point &m = DC->mouse;

	for(int i = 0; i < max_items; ++i) {
		double x = slot_x(i);
		bool has_item = i < (int)items.size();
		bool hovered = has_item && can_use_now
			&& m.x >= x && m.x <= x + slot_size && m.y >= y && m.y <= y + slot_size;
		// 格子：滑鼠移上去變橘色
		ALLEGRO_COLOR fill = hovered ? al_map_rgba(255, 200, 80, 230) : al_map_rgba(255, 255, 255, 170);
		al_draw_filled_rounded_rectangle(x, y, x + slot_size, y + slot_size, 10, 10, fill);
		al_draw_rounded_rectangle(x, y, x + slot_size, y + slot_size, 10, 10, al_map_rgb(90, 70, 50), 3);
		if(!has_item) continue;
		// 道具圖示
		ALLEGRO_BITMAP *img = IC->get(items[i] == ItemType::SHIELD ? shield_img_path : glove_img_path);
		double pad = 6;
		al_draw_scaled_bitmap(img, 0, 0, al_get_bitmap_width(img), al_get_bitmap_height(img),
			x + pad, y + pad, slot_size - pad * 2, slot_size - pad * 2, 0);
		// 被擋住、或手上已經拿著一個時，格子變暗，表示現在不能點
		if(!can_use_now) {
			al_draw_filled_rounded_rectangle(x, y, x + slot_size, y + slot_size, 10, 10, al_map_rgba(0, 0, 0, 110));
		}
	}
}