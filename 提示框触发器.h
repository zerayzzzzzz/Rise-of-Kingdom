#pragma once
#include"È«¾ÖÁ´½ÓÆ÷.h"

class HINT_BAR {
private:
	vector<SDL_Texture*>text = {};
	SDL_Rect rect = {};
	bool have = false;
	LARGE_INTEGER start, end;
public:
	void clear();
	void set(SDL_Renderer* rend, string str);
	void draw(SDL_Renderer* rend);
	bool test();
};