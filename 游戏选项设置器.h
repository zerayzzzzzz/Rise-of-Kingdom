#pragma once
#include"全局链接器.h"

struct bmsg_gameset {
	vector<vector<string>> strs;
	int funcstate = 0;
	vector<string> funckind = {};
};

class MAPBROWSE {
private:
	SDL_Event event;
	bool mouse_move = false;
	int XD = 0, YD = 0;
	int NX = 0, NY = 0;
	int MX = 0, MY = 0;
	int H = scy % SIZE ? scy / SIZE + 1 : scy / SIZE;
	int W = (scx) % SIZE ? (scx) / SIZE + 1 : (scx) / SIZE;
	int RX = (scx) % SIZE ? ((scx) / SIZE + 1) * SIZE - (scx) : 0;
	int RY = scy % SIZE ? (scy / SIZE + 1) * SIZE - scy : 0;
	int changedsize = SIZE;
	RBP rbp = {};
	int LSIZE = 0;
	void testDRBP();

public:
	void printmap(vector<vector<Draw_map>>m, SDL_Renderer* rend, bool vised = false);
};

class MORE_BUTTONS_ANDGAMESET {
protected:
	struct morebuttonsmsg {
		SDL_Texture* text = nullptr;//选项提示文字
		string text_str = {};
		SDL_Rect mb_rect = {};
		int func = 0;//1 加号  2 叉号  3 小方框  4 输入栏
		bool stop = false;
		bool open = false;//小方框按下
		int option = -1;//对应上一级的子项，表示在哪个子项下操作  也可存值
	};
	struct ButtonMessage {
		SDL_Texture* text = nullptr;//选项描述文字
		vector<vector<SDL_Texture*>> text_other = {};//选项附加描述文字
		vector<SDL_Texture*>text_option = {};//子项标题文字
		SDL_Rect text_rect = {};
		SDL_Rect text_other_rect = {};
		SDL_Rect button_rect = {};
		struct message {
			int funcstate = 0;//1模式介绍  2自制关卡介绍  3地图尺寸  4地图生成模式  5难度等级  6战争迷雾
			//7出生点  8玩家与阵营  9胜利条件  10地图参数  11保存时间  12游戏信息  13以后再说
			vector<string> function = {};//教程自制关卡、遭遇战、人机对战、读档、联机模式、地图编辑器、记录
			int buttonkind = 0;//1下拉菜单； 2 多选项（选项并排，点击选取哪个哪个高亮）  ；
			//3 列信息框+右端小方框（bool）；4 列信息框加左端小标题（标题可能是数字，图案，颜色等）和右边删除按钮+额外的一个增加按钮
			vector<morebuttonsmsg>mbs = {};//用于存储附加的更多按键
		}message;
		struct clicked {
			bool stop = false;//按钮不能使用
			bool open = false;//打开下拉菜单
			int stop_value = 0;//多功能按钮不能使用的项
			int value = 0;//多选项按钮的值
		}clicked;
	};
	struct DrawMaps {
		SDL_Texture* UnitMasks[6];
		GET_FILE_MESSAGES getFileNames;
		vector<string>names = {};
		struct SlidControl {
			SLIDING_BAR_WINDOW slidingbar;
			int print_y = 0;
			bool mouse_move = false;
			bool keep = false;
		}slid;
		struct DrawMapMessage {
			vector<vector<Draw_map>>map = {};
			vector<int>camp = {};
			vector<SDL_Texture*>texts = {};
			int filevalue = 0;
			bool open = false;
			SDL_Rect rect = {};
			SDL_Rect draw = {};
			double littleMapN = 0;
			int TestFri(int num) {
				for (int i = 0; i < camp.size(); ++i) {
					if (camp[i] == num) {
						if (num == 1)return 1;
						else return 2;
					}
				}
				return 3;
			}
		};
		vector<DrawMapMessage>maps = {};
		struct DrawCusMapMessage {
			vector<vector<Draw_map>>map = {};
			Editor_MapMessage em;
			vector<RBP>brirbps = {};
			vector<SDL_Texture*>texts = {};
			int listvalue = 0;//列表介绍显示的texts数量
			int filevalue = 0;
			bool open = false;
			SDL_Rect rect = {};
			SDL_Rect draw = {};
			double littleMapN = 0;
			int SlidH = 0;//滑动栏文本端总长
		};
		vector<DrawCusMapMessage>cusmaps = {};
		struct MapController {
			bool open = false;
			struct drawlight {
				bool open = false;//地图编辑器中地图管理器按键
				bool edt = false;//编辑按键
				bool del = false;//删除按键
				bool ret = false;//返回按键高亮
				bool sec = false;//双击地图
				bool back = false;//退回上级
			}drawlight;
			int mod = 0;//1存档  2内置地图
			int mapclickopen = -1;
			int cusclickopen = -1;
			struct SlidControl {
				SLIDING_BAR_WINDOW slidingbar;
				bool mouse_move = false;
				bool keep = false;
			}slid;
		}mapcontroller;
		struct DrawRecordMessage {
			vector<vector<Draw_map>>map = {};
			vector<SDL_Texture*>texts = {};
			vector<SDL_Texture*>front = {};
			int filevalue = 0;
			bool open = false;
			SDL_Rect rect = {};
			SDL_Rect draw = {};
			double littleMapN = 0;
		};
		struct RecordMsg {
			struct SlidControl {
				SLIDING_BAR_WINDOW slidingbar;
				bool mouse_move = false;
				bool keep = false;
			}slid;
			bool sec = false;//双击地图
			bool ret = false;//返回按钮是否要高亮
			int clickopen = -1;
			vector<DrawRecordMessage>records = {};
		}record;
	}drawmaps;
	vector<ButtonMessage>buttonmsg = {};
	struct SlidControl {
		SLIDING_BAR_WINDOW slidingbar;
		int print_y = 0;
		bool mouse_move = false;
		bool keep = false;
	}slid;
	struct PlayerAndCamp {
		vector<string>playersname = { u8"您",u8"ai玩家1",u8"ai玩家2",u8"ai玩家3",u8"ai玩家4",u8"ai玩家5",u8"ai玩家6",u8"ai玩家7" };
		SDL_Texture* nums[8] = {};
		SDL_Texture* names[8] = {};
		int players = 2;
		vector<vector<int>>DrawOrder = { {1},{2} };
		int value = 0;
		RBP DDraw = {};
		RBP rbp = {};
		SDL_Rect rect = {};
	}pac;
	struct Revise {
		string funcname = "";
		RBP DrawHead = {};
		int Tail_y = 0;
	}Revise;
	struct Input {
		string text = {};
		int button = -1;
		int mbsvalue = -1;
	}Input;
	bool chargeInputMapSize = false;
public:
	void SetButtonsSettings(SDL_Renderer* rend, RBP head, string str);

	void InitAllButton(SDL_Renderer* rend);
	void InitButtonClicked(SDL_Renderer* rend, ButtonMessage& BM);
	void setbutton(SDL_Renderer* rend, TTF_Font* font_O3, TTF_Font* font_O4, TTF_Font* font_O5, int interval, bmsg_gameset bm);
	void setmap(SDL_Renderer* rend, int num, string filename, bool insert);
	void setcusmap(SDL_Renderer* rend, int num, string filename, bool insert, bool pass = false);
	void setrecordmap(SDL_Renderer* rend, int num, string filename, bool insert);
	void setModeTextSlidingbar();
	void setDrawMapSlidingbar();
	void setRecordTextSlidingbar();
	void setMapControlllerSlidingbar(int all);
	void setMapSizeTexture();

	int GetKindValue();
	void SetButtonsRect(RBP head);
	void SetDrawmapValueAndRect(SDL_Renderer* rend);
	void SetCusDrawmapValueAndRect(SDL_Renderer* rend);
	void SetRecordDrawmapValueAndRect(SDL_Renderer* rend);
	bool FindKind_E(vector<string>strs, string kind);
	bool FindKind(vector<string>strs, string kind, RBP head = {});
	void print_portion(SDL_Renderer* rend, SDL_Texture* tex, SDL_Rect texrect, bool center = false, int alpha = 255);
	void printminimap(SDL_Renderer* rend, int num);
	void printmapedt(SDL_Renderer* rend);
	void printbuttons(SDL_Renderer* rend, TTF_Font* font_O4, string strkind, RBP head);

	void TestButtons(SDL_Renderer* rend, string kind, RBP rbp, bool& input, int event = 1);
	void SlidWheel(SDL_Renderer* rend, RBP rbp, int wheel);

	void SetInputString(string str);
	void BackInputString(SDL_Renderer* rend);
	void EnterString(SDL_Renderer* rend);

	bool IsSlidingbar_move();

	int TestRecordClickopen();
	bool TestMapsEdtopen();
	bool TestMapsEdtClickopen();

	void ClearReviseFunckind();
	void ClearMsg();
	void DestoryButtonsRes();
	void DestoryMapsRes();
};

class GAMESETTINGS {
private:
	SDL_Texture* background = NULL;
	vector<SDL_Texture*> texts = {};
	MORE_BUTTONS_ANDGAMESET buttons;
	string kind = "关卡";
	bool changemod = false;//这是鼠标移动上去时判定是否高亮的参数

	SDL_Rect gameset_rect;
	bool print = false;
	bool input = false;

	void SetTests(SDL_Renderer* rend);
	void SetButtons(SDL_Renderer* rend, TTF_Font* font);

	bool equalRBPandRect(RBP rbp, SDL_Rect rect);
public:
	void set_settings(SDL_Renderer* rend);

	void printSettings(SDL_Renderer* rend);

	void TestClickRBP(SDL_Renderer* rend, RBP rbp, int wheel = 0);
	//设置菜单唤醒和输出唤醒状态
	void setPrintState(bool state);
	bool returnPrintState();
	//检测输入状态
	void setInputState(bool state);
	bool returnInputState();
	//初始化游戏模式选项界面
	void ClearGameSettings(SDL_Renderer* rend);

	void inputstring(string str);
	void backstring(SDL_Renderer* rend);
	void enterstring(SDL_Renderer* rend);

	void DestorySettingsRes();
};
