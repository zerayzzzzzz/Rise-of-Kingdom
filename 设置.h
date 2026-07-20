#pragma once
#include"变量结构链接器.h"
#include"全局链接器.h"
#include"帧率显示器.h"

bool equalRBP(RBP source_rbp, RBP target_rbp);
class PLAYERMESSAGE;

struct buttonmessage {
	vector<vector<string>> strs;
	int funcstate = 0;
	string funckind = "";
	int buttonkind = 0;
};

class MORE_BUTTONS_ANDSETTING {
protected:
	struct ButtonMessage {
		SDL_Texture* text = nullptr;//选项描述文字
		vector<SDL_Texture*>text_other = {};//选项附加描述文字
		vector<SDL_Texture*>text_option = {};//选项附属选项文字
		SDL_Rect text_rect = {};//选项文字
		SDL_Rect text_other_rect = {};//选项解释文字
		SDL_Rect button_rect = {};//按钮
		SDL_Rect lbutton_rect = {};//音频进度条拖动小按钮
		struct message {
			int funcstate = 0;//1 全屏/窗口 2 窗口可调整大小 3 去除上框 4 硬件加速 5 帧率 6 垂直同步；1 背景音 2 背景音乐名 3 音效音 4 关闭背景音 5 关闭音效音；1 自动存档 2 显示动画 3 显示血量 4 显示伤害数字
			string function = "";//画面、音频、游戏
			int buttonkind = 0;//1 小方框（bool）；2 进度条（0~n）；3 多选项（选项并排，点击选取哪个哪个高亮）；4 标题按钮 ；5 按钮
		}message;
		struct clicked {
			bool stop = false;//按钮不能使用
			bool open = false;//打开功能
			int stop_value = 0;//多功能按钮不能使用的项
			int value = 0;//多选项按钮的值
			int xvalue = 0;//进度条的位置
		}clicked;
		struct othermsg {
			int kind = 0;//1 切换音乐按钮；
			string playingMusic = "";
			SDL_Texture* text_music = nullptr;
		}othermsg;
	};
	vector<ButtonMessage>buttonmsg = {};
	struct Revise {
		string funcname = "";
		RBP place_now = {};
	};
	vector<Revise>Revs = {};
	SLIDING_BAR_WINDOW slidingbar;
public:
	void setbutton(SDL_Renderer* rend, TTF_Font* font_O3, TTF_Font* font_O4, TTF_Font* font_O5, buttonmessage bm);
	void SetButtonsRects(SDL_Rect rec, settings_msg& sm);
	void SetButtonsStation(settings_msg& sm);
	void test_playingMusic(SDL_Renderer* rend, TTF_Font* font_O4, ButtonMessage& bm);
	void FlashMucisPath(SDL_Renderer* rend, TTF_Font* font_O4, settings_msg& sm);
	void ClearSetStation(SDL_Window** win, settings_msg& sm);

	void printbuttons(SDL_Renderer* rend, TTF_Font* font_O4, string strkind);
	struct SLID {
		SLIDING_BAR_WINDOW slidingbar = {};
		bool mouse_move = false;
		int mask = 0;//绘制图片编号
		SDL_Rect pngrect = {};//图片大小
		float retio = 0;//图片与绘制区域x轴大小比例
		SDL_Rect drawrect = {};//图片绘制范围
		void SetSlid(int allH);
		void SetMsg();
		void ClearSlid();
		void print_portion(SDL_Renderer* rend, SDL_Texture* tex);
	}slid;
	void DrawTrains(SDL_Renderer* rend);

	void testbuttons(SDL_Window** win, string kind, RBP rbp, settings_msg& sm, int event = 1, int wheel = 0);
	void stop_musicerbuttons_status();
	struct SetActions {
		bool flash_music_path = false;
		bool sec_warnning = false;
		int mod_Flash = 0;//1 重置所有设置  2 重置关卡进度  3 清空游戏记录
		SDL_Rect drawrect = {};
		SDL_Rect yes = {};
		SDL_Rect no = {};
		SDL_Rect text = {};
		SDL_Rect option = {};
		bool y = false, n = false;
		vector<SDL_Texture*>texts = {};
		void set(SDL_Renderer* rend, TTF_Font* font_2, TTF_Font* font_3, SDL_Rect _drawrect, SDL_Rect _yes, SDL_Rect _no, SDL_Rect _text, SDL_Rect _option);
		void SetTests(SDL_Renderer* rend, TTF_Font* font_2, TTF_Font* font_3);
		void ClearStation();
		void DestroyRes();
		void DrawSecAffirmPanel(SDL_Renderer* rend, TTF_Font* font_4);
		int TestClick(RBP rbp);
	}setaction;

	void DestoryButtonsRes();
};

class SETTINGS {
private:
	TTF_Font* font_O2 = NULL;
	TTF_Font* font_O3 = NULL;
	TTF_Font* font_O4 = NULL;
	TTF_Font* font_O5 = NULL;
	SDL_Window** win = nullptr;
	SDL_Renderer** rend = nullptr;
	SDL_Texture* background = NULL;
	vector<SDL_Texture*> texts = {};
	MORE_BUTTONS_ANDSETTING buttons;
	string kind = "画面";

	SDL_Event set_event;
	SDL_Rect set_rect;
	FPS set_fps;
	settings_msg setmsg;
	bool print = false;
	bool QuitGame = false;
	struct GameSets {
		Map_Message Mapmsg = {};//地图参数设置
		Player_Camp camp = {};//游戏中玩家阵营与己方标识设置
		vector<Game_Statistics>playersStatics = {};//游戏中的各单位行为统计
		Gamemode_Message gamemsg = {};//游戏选项设置
		GameOver_Message overmsg = {};//游戏胜利条件与游戏结束种类标识
		int numOfgame = 0;//游戏回合数
		bool Come = false;//游戏选项设置其设置完成退出用
		Editor_MapMessage edtmsg = {};//地图编辑器相关设置
		bool gameleave = false;//游戏进行中离开游戏
		int MapKind[6] = { 0 };//记录地图区块数量
		time_t start = 0, end = 0;
	}gameset;
	struct Timer {
		LARGE_INTEGER F;
		struct clock {
			LARGE_INTEGER startCount, endCount;
			bool timing = false;
			string mask = {};
		};
		vector<clock>timers = {};
		std::mutex Lock;
	}timer;
	struct Colors {
		vector<SDL_Color>pcs = { { 149,230,69,255 } ,
			{ 230,69,69,255 } ,
			{ 230,195,69,255 } ,
			{ 38,130,61,255 } ,
			{ 69,230,230,255 } ,
			{ 69,149,230,255 } ,
			{ 149,69,230,255 } ,
			{ 230,69,195,255 } };
	}colors;
	struct GameLocks {
		int PassLocks[10] = { 0 };//后十关的锁，通关前一个关卡解锁后一个关卡
		int GameModLocks[5] = { 0 };//自制关卡、遭遇战、人机对战、存档和地图编辑器
		void Save(ofstream& ofs) const {
			ofs.write((const char*)&PassLocks, sizeof(PassLocks));
			ofs.write((const char*)&GameModLocks, sizeof(GameModLocks));
		}
		void Load(ifstream& ifs) {
			ifs.read((char*)&PassLocks, sizeof(PassLocks));
			ifs.read((char*)&GameModLocks, sizeof(GameModLocks));
		}
	}gamelocks;

	void Create_Font(TTF_Font** font, int size);

	void SetTests(SDL_Renderer* rend);
	void SetButtons(SDL_Renderer* rend, TTF_Font* font);

	bool equalRBPandRect(RBP rbp, SDL_Rect rect);
public:
	CHATBAR chatbar;
	HINT_BAR hintbar;
	struct DrawMsgs {
		vector<SDL_Texture*>texts = {};
		bool have = false;
		struct SLID {
			SLIDING_BAR_WINDOW slidingbar = {};
			bool mousemove = false;
			int allH = 0;
		}slid;
		void set(SDL_Renderer* rend, TTF_Font* font, settings_msg& setmsg, SETTINGS::GameSets& gameset, SETTINGS::Timer& timer);
		void clear();
		void slidclear();
		bool shave();
		void cmove(bool d);
		bool mmove();
		void smove(int y);
		void print_portion_x(SDL_Renderer* rend, SDL_Texture* text, SDL_Rect rect);
		void draw(SDL_Renderer* rend);
	}drawmsgs;
	void set_settings(SDL_Window** _win, SDL_Renderer** _rend);
	void ClearSettings();

	void printSettings(SDL_Renderer* rend);

	void TestClick(SDL_Renderer* rend);
	void TestClickRBP(RBP rbp, int wheel = 0);
	//设置菜单唤醒和输出唤醒状态
	void setPrintState(bool state);
	bool returnPrintState();
	//游戏结束和输出结束状态
	void setQuitGameState(bool state);
	bool returnQuitGameState();
	//设置游戏地图参数
	void setMap_Messagemsg(Map_Message map_msg);
	Map_Message returnMapmsg();
	void setMapMaxsize(RBP rbp);
	void setMapmessage(RBP rbp = {});
	void setMapmessageAgain(int changedSize);
	void setDifValueRBP(RBP rbp);
	void setBirthRBP(RBP rbp);
	void setRedioRBP(RBP rbp);
	void setMaincityRBP(RBP rbp);
	void setCPRBP(RBP rbp);
	void setDRBP(RBP rbp);
	void setNRBP(RBP rbp);
	void setURBP(RBP rbp);
	void setWinSizeRBP();
	void setNWinSize(RBP rbp);
	void setLSize();
	void testDRBP();
	RBP returnURBP(int num = 0);
	void clear_Now_Mapmsg();

	void SaveMapmsg(ofstream& ofs);
	void LoadMapmsg(ifstream& ifs);
	//设置玩家数量与阵营
	void setSelf(int mask);
	void setPlayerAndCamp(Player_Camp pc);
	void setPlayernums(int num);
	void setCampmsg(vector<vector<int>>camp);
	bool setCampmsg(int c1, int c2, bool ally = true);
	bool testCampTrue(int c1, int c2);
	void PlayerFail(int num);
	int returnPlayernums();
	int returnCampnums();
	int returnCampmember_nums(int num);
	int returnSelfmask();
	int returnSelfCampMask();
	void ClearPlayerandCamp();
	Player_Camp returnPlayerAndCamp();
	//设置游戏模式相关参数
	void setGameMode(int mod);
	void setArchiveName(string name);
	void setGame_Name(string name);
	void setGame_MapcreateMode(int mod);
	void setGame_Seed(int seed);
	void setGame_MapX(int x);
	void setGame_MapY(int y);
	void setGame_Level(int lev);
	void setGame_Fog(int mod);
	void setGame_Brithplace(int mod);
	void setGame_Wincond(vector<int>cond);
	void setGamemsg(Gamemode_Message gm);
	void ClearGamemsg();
	Gamemode_Message returnGamemsg();
	//游戏结束条件判断
	void setGameOver_Mask(vector<int>mask);
	void TestGameCondition(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players);
	vector<bool>returnWinCond();
	bool returnWinCond_State(int num);
	bool returnGameFail();
	bool returnGameWin();
	GameOver_Message returnGameOvermsg();
	//游戏统计数据设置
	void PushAGameStatistic();
	void setGameStatic_build(int num, int value);
	void setGameStatic_losebuild(int num, int value);
	void setGameStatic_train(int num, int value);
	void setGameStatic_deadunit(int num, int value);
	void setGameStatic_des_building(int num, int value);
	void setGameStatic_kill_unit(int num, int value);
	void setGameStatic_get_civilian(int num, int value);
	void setGameStatic_dead_civilian(int num, int value);
	void setGameStatic_tran_environment(int num, int value);
	void setGameStatic_food(int num, int value);
	void setGameStatic_wood(int num, int value);
	void setGameStatic_stone(int num, int value);
	void setGameStatic_money(int num, int value);
	void setGameStatic_usedfood(int num, int value);
	void setGameStatic_usedwood(int num, int value);
	void setGameStatic_usedstone(int num, int value);
	void setGameStatic_usedmoney(int num, int value);
	Game_Statistics returnPlayersStatic(int num);
	int returnPlayersStaticValue();
	//设置游戏开始与结束时间
	void setStartTime();
	void setEndTime();
	string returnContinueTime();
	string returnPlayTime();
	time_t returnStartTime();
	//设置离开游戏参数
	void setGameLeave(bool b);
	bool returnGameLeave();
	//设置地图编辑器相关参数
	void setEdtname(string name);
	void setEdtstate(string state);
	void setEdtBrithRBP(vector<RBP>rbp);
	void delEdtBrithRBP(RBP rbp);
	void setEdtCamp(vector<vector<int>>camp);
	void setEdtPlayers(int num);
	void setEdtkind(int k);
	void setEdtAuther(string str);
	void setEdtVersion(string str);
	void setEdtWins(vector<winmsg>vec);
	void setEdtAiBAU(bool is);
	void setEdtPlayerBAU(bool is);
	void setEdtRes(Resource res);
	void setEdtMapretio(string str);
	void setEdtMapnums(int mapnum[6]);
	void setEdtmsg(Editor_MapMessage em);
	void setEdtLockmsg(bool is);
	void setEdtPassmask(int num);
	void setEdtMTC(bool is);
	void setEdtPlaymsg(string datetime, string playtime);
	Editor_MapMessage returnEdtmsg();
	void SaveEdtsettings(ofstream& ofs);
	void LoadEdtsettings(ifstream& ifs);
	//设置地图区块数量
	void setMapKind(int num, int value);
	void setMapKind_O(int num, bool add = true);
	int returnMapKind(int num);
	//返回游戏回合数
	void setGameTime(int num);
	int returnGameTime();
	//进入游戏变量设置
	void setGameComing(bool com);
	bool returnGameComing();
	//游戏对局设置操作
	void ClearGameset();
	void SaveGamesettings(ofstream& ofs);
	void LoadGamesettings(ifstream& ifs);
	//计时器
	bool setTimemsg(int time, string mask);
	void PopTimemsg(string str);
	//获取当前时间
	string GetCurrentDateTime();
	string GetAssignTime(time_t onetime);
	string GetAssignTime_D(time_t onetime);
	//获取阵营颜色标识
	SDL_Color returnColor(int mask);

	void get_CSize_rbp(int& x, int& y);
	void get_CorrectWin_rbp(RBP& rbp);
	void get_TrueRetio_rbp(RBP& rbp);
	void get_TrueRetio_rbp(int& x, int& y);
	void get_StopSeconds(int multiple = 1);
	//设置窗口大小
	void setWinSize(int w, int h);
	SDL_Window* returnWin();

	TTF_Font* returnfont_O2();
	TTF_Font* returnfont_O3();
	TTF_Font* returnfont_O4();
	TTF_Font* returnfont_O5();
	int returnfps_set();
	float returnfps_sec();
	settings_msg returnsetmsg();
	settings_msg& returnSetmsg();
	void updateFPS(SDL_Renderer* rend, TTF_Font* font, int x, int y, SDL_Color color = { 0,0,0,255 });
	int returnFPS();

	void SaveSettings(ofstream& ofs);
	void LoadSettings(ifstream& ifs);

	void SetLocks(int mod, int mask);
	void SaveLocks(ofstream& ofs);
	void LoadLocks(ifstream& ifs);
	GameLocks returnGameLocks();

	GameSets& returnGameset();
	Timer& returnTimer();

	void SetGameOpen();
	bool TestGameOpen();
	void DelGameOpen();

	void DestorySettingsRes();
};

