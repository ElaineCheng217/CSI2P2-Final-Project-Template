#ifndef ABOUT_H_INCLUDED
#define ABOUT_H_INCLUDED

#include "Button.h"

class AboutPage
{
public:
	void init();
	bool update();   
	void draw();    
private:
	bool mouse_in_panel() const;
	double draw_key(const char *key, double x, double y);
	double draw_content(double y);   
private:
	double scroll = 0;       
	double content_h = 0;   
	Button close_btn;
};

#endif