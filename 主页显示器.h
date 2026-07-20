#pragma once
#include"全局链接器.h"


class HomePrinting {
private:
	RBP mouse;
	GAMESETTINGS gamesets;
	GET_FILE_MESSAGES getFileNames;
	vector<vector<Draw_map>>drawm = {};
	Menumapmsg mp;
public:
	HomePrinting(SDL_Renderer* rend);
	//绘制背景板
	void Setmp();
	void Flishmp();
	void DrawBK(SDL_Renderer* rend);
	//主界面显示
	int printMAINmenu(SDL_Window* win, SDL_Renderer* rend);
};
