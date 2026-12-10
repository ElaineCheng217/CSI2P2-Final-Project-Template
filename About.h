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
private:
	Button back_btn;
};

#endif