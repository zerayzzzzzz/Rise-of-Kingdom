#pragma once
#include"全局链接器.h"

class GAMEOVER_MENU {
private:
	SDL_Rect Endrect = { (scx - 6 * OSIZE) / 2 ,(scy - 6 * OSIZE) / 2 ,6 * OSIZE,6 * OSIZE };
	SDL_Rect Stoprect = { (scx - 3 * OSIZE) / 2 ,(scy - 3 * OSIZE) / 2 ,3 * OSIZE,3 * OSIZE };
	vector<SDL_Texture*>statictexts = {};
	vector<int>playermasks = {};
	vector<SDL_Texture*> Themetexts = {};
	SLIDING_BAR_WINDOW slidingbar;
	int print = 0;//1 显示选项  2 显示结算菜单  3 显示游戏信息与统计界面
	int printproject = 0;//1 进入设置选项
	bool away = false;//游戏结束后在结算界面判断是否退出
	bool mousemove = false;
	int SlidH = 0;//滑动栏allH，用于得出画面头y坐标
	struct Buttons {
		SDL_Rect Return = { };
	}buttons;

	void print_portion(SDL_Renderer* rend, SDL_Texture* tex, SDL_Rect texrect);
	void setSlidingbar(int all);

	void setThemestrs(SDL_Renderer* rend);
	void setStaticstrs(SDL_Renderer* rend);
public:
	struct HighLightButtons {
		bool gameContinue = false;
		bool stopMenu = false;
		bool drawMsg = false;

		bool Continue = false;
		bool Sets = false;
		bool Quit = false;

		bool overQuit = false;
		bool msgClose = false;
	}highlightbuttons;
	void SetMessage(SDL_Renderer* rend);
	//绘制游戏功能选项
	void printFUNCTIONmessage(SDL_Renderer* rend);

	void printGameStopmsg(SDL_Renderer* rend);
	void printGAMEOVERmessage(SDL_Renderer* rend);
	void printASKmessage(SDL_Renderer* rend);
	void printGamemessage(SDL_Renderer* rend);

	void FlashThemetexts(SDL_Renderer* rend);
	void FlashStatictexts(SDL_Renderer* rend, vector<shared_ptr<PLAYERMESSAGE>>& players);

	void TestClick(SDL_Renderer* rend, RBP rbp, int wheel = 0);

	void SetPrint(SDL_Renderer* rend, vector<shared_ptr<PLAYERMESSAGE>>& players, int mod);
	int returnPrint();
	void SetPrintProject();
	int returnPrintProject();
	void SetAway(bool y);
	bool returnAway();

	void DesRes();
};

class GAMING {
private:
	vector<vector<MAP>>m;
	vector<shared_ptr<PLAYERMESSAGE>>playersContainer;
	vector<vector<RBP>>rivers;
	SDL_Texture* text[14] = { NULL };
	int playernums = 1;
	int nowplaying = 1;
	string Game_savename = "";

	MINI_Map minimap;
	GAMEOVER_MENU menu;

	struct TTF_Message {
		int mousepx = 0, mousepy = 0;
		int mknum[6] = { 0 };
		int seed = 0;
	}TTF_Message;
	void SetTTFprint(SDL_Renderer* rend);
	void ChargeTTF(SDL_Renderer* rend);
 
	void changeMAPmessage(int wheel);

	SDL_Texture* numbers[15] = { NULL };
	void SetNumttf(SDL_Renderer* rend);
	void Drawprints_little(SDL_Renderer* rend, vector<string> str, int x, int y);

	int _num = 0;//游戏结束时再循环几次，计时用

	bool printmsgOfMap = false;
	RBP MousePlace = {};
	bool mouse_move = false;
	bool print_way = false;//Tab控制显示单位路径（在设置项开启的情况下）

	atomic<bool>AILock = false;
	atomic<bool>AIok = true;
	bool Player_cont = false;

public:
	GAMING(SDL_Window* win, SDL_Renderer* rend);

	void AIPlaying();
	void ThreadAIPlaying();

	void PrintMap(vector<vector<MAP>>& m, SDL_Renderer* rend);
	void PrintRiver(vector<vector<MAP>>& m, SDL_Renderer* rend);
	void printRivers(SDL_Renderer* rend, vector<RBP> WAY);
	//检查地图区块单位数量
	void TestUnitValue();
	//绘制可选显示信息
	void printMappriceMsg(vector<vector<MAP>>& m, SDL_Renderer* rend);
	//将坐标周围区块显现
	void visited(vector<vector<MAP>>& m);
};