#ifndef DELIVERYPROGRESS_H_INCLUDED
#define DELIVERYPROGRESS_H_INCLUDED

/**
 * @brief 送餐進度：畫面正上方的進度條，以及快到的時候從右邊出現顧客的家。
 * @details 熊貓沒被擋住的時間累積到total_time秒，就算抵達終點。
 */
class DeliveryProgress
{
public:
	void reset();                             
	bool update(double dt, bool blocked);      
	bool near_end() const;          // 快到了，用來停止生出新的障礙物
	void draw_house(double scroll_speed, double panda_right) const;  
	void draw_bar() const;    // 畫上方的進度條
private:
	double elapsed = 0;   // 已經騎了幾秒（被擋住的時間不算）
};

#endif