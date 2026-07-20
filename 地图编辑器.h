#pragma once
#include"全局链接器.h"
#include"单位功能接口.h"//
#include"人机生成.h"//
#include"玩家生成.h"//
#include"小地图显示器.h"//
#include"文件存取器.h"//

class PLAYER_AI;

class EDT_MENU {
private:
	struct buttonmsg {
		SDL_Texture* buttontext = nullptr;
		string str = {};
		int option = 0;
		int func = 0;
		bool light = false;
		bool open = false;
		int value = 0;
		SDL_Rect rect = {};
	};
	vector<buttonmsg>buttons = {};//结算面板按钮文字
	struct content {
		vector<SDL_Texture*>texts = {};
		vector<string>strs = {};
		int option = 0;
		SDL_Rect rect = {};
	};
	vector<content>texts;//结算面板绘制文字
	SDL_Rect drawrect = { (scx - 6 * OSIZE) / 2,(scy - 6 * OSIZE) / 2,6 * OSIZE,6 * OSIZE };//绘制背景板坐标参数
	SLIDING_BAR_WINDOW slidingbar;
	int SlidH = 0;
	bool seted = false;//判断初始化状态
	bool mousemove = false;
	int print = 0;//1 显示保存界面  2 显示设置界面
	bool mod_sec = false;//游戏选项设置器通过编辑按键进入地图编辑器则为true
	struct Name {
		string name = {};//u8
		int value = 0;//记录重复另存的次数/格式为name_value 命名完成后value+1/0用原名
	};
	vector<Name>names = {};
	vector<vector<int>>camps = {};
	struct Input {
		int input = 0;//输入标识
		string text = {};
	}input;

	void print_portion(SDL_Renderer* rend, SDL_Texture* tex, SDL_Rect texrect);
	void setSlidingbar(int all);
public:
	struct HighLightButtons {
		bool msgSave = false;
		bool Sets = false;
		bool Quit = false;

		bool overQuit = false;
	}highlightbuttons;
	void Setmenu(SDL_Renderer* rend);
	void SetButtonTexts(SDL_Renderer* rend);
	void FlashTexts(SDL_Renderer* rend, vector<vector<string>>strs, int kind);

	//绘制游戏功能选项
	void printFUNCTIONmessage(SDL_Renderer* rend);

	void Drawmenu(SDL_Renderer* rend);
	void printASKmessage(SDL_Renderer* rend);

	int TestClick(RBP rbp, int wheel = 0);

	void BackInputString(SDL_Renderer* rend);
	void InputString(SDL_Renderer* rend, string str);
	int TestInput();
	void ClearInput();

	void setSavename(string& name, int mod);
	void setSaveState();
	void GetBeginName(SDL_Renderer* rend, string name);

	void setPrint(int mod);
	int returnPrint();
	bool returnseted();

	void Set_SetsEdtMsg(vector<vector<int>>camps);
	void Get_SetsEdiMsg(SDL_Renderer* rend, Editor_MapMessage em);
	void DestroyRes();
};

class MAP_EDITOR {
private:
	vector<vector<MAP>> m = {};
	vector<SDL_Texture*> Units_name = {};
	vector<SDL_Texture*> Funcs_name = {};
	vector<SDL_Texture*> players_name = {};
	vector<shared_ptr<PLAYERMESSAGE>> players = {};
	vector<vector<RBP>>rivers;
	MINI_Map minimap;
	SDL_Event event;
	SLIDING_BAR_WINDOW slidingbar;
	bool mouse_move = false;
	string Game_savename = "";
	EDT_MENU overmenu;
	int mapnum[6] = {};

	struct FuncStates {
		bool creation = false;
		bool deleting = false;
		struct editTerrain {
			int choiceTerrain = 0;
			int mode = 1;
			int del_mod = 1;
			bool coverDraw_mask = false;
			bool mouse_move = false;
			RBP begin = {};
			RBP end = {};
			editTerrain() {
				coverDraw_mask = false;
				mouse_move = false;
				begin = {};
				end = {};
			}
		}editTerrain;
		bool addplayer = false;
		bool delplayer = false;
		int choicedplayer = -1;
		struct editUnits {
			int createplayer_mode = 1;
			vector<int> LineFeed = { 0,3,6,9,10,11,14,17,20 };
			int choiceUnit = 0;
			int playerMask = 0;
			int unitmask = 0;
			int unitclass = 1;
			RBP addrbp = {};
			bool slidingbar_move = false;
			bool mouse_move = false;
			SLIDING_BAR_WINDOW slidingbar;
		}editUnits;
	}state;
	vector<vector<int>>playersMask = {};
	vector<RBP>brithplace = {};

	void SetUnits_name(SDL_Renderer* rend, TTF_Font* font);
	void SetFuncs_name(SDL_Renderer* rend, TTF_Font* font);
	void SetMapMsg();
	int GetPlayerMask();
	void AddPlayer(SDL_Renderer* rend);
	void AddPlayer_sec(RBP rbp = {});
	void DelPlayer(int num);
	//绘制地图格子
	void DrawMapGirds(SDL_Renderer* rend);
	void DrawMap(vector<vector<MAP>>& m, SDL_Renderer* rend);

	void DrawCreateFunctions(SDL_Renderer* rend);
	void DrawPlayerList(SDL_Renderer* rend);

	void DrawHint(SDL_Renderer* rend, RBP rbp);

	void DrawTerrainMenu(SDL_Renderer* rend);
	void DrawUnitsMenu(SDL_Renderer* rend);
	void DrawJoinPlayersMenu(SDL_Renderer* rend);

	RBP TestRBPLeftTop(RBP f, RBP s);
	RBP TestRBPRightDown(RBP f, RBP s);
	SDL_Rect TestRectSize(RBP f, RBP s);
	void DrawSetTerrainState(SDL_Renderer* rend, int mode = 0);
	void DrawDelTerrainState(SDL_Renderer* rend, int mode = 0);
	void DrawSetUnitsState(SDL_Renderer* rend, int mode = 0);

	void TestClick(SDL_Renderer* rend, RBP rbp);

	vector<vector<RBP>> TestRiversWay(vector<RBP>head);
	void ClearMapmsg();
	void ClearMapUnitmask();
	void TestMapBlock();

	void GetMapnum();
	void GetPlayersBrithplace();
	void setOverMenu(SDL_Renderer* rend);

	bool TestPlayers();
public:
	MAP_EDITOR(SDL_Renderer* rend);
	MAP_EDITOR(SDL_Renderer* rend, string filepath);

	void SetMap();

	void Editorer(SDL_Window* win, SDL_Renderer* rend);
};