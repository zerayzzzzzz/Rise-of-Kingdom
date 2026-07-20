#pragma once
#include"总包含.h"
#include"全局锁管理器.h"
#include"Win文件选择框.h"
//#define LOCKMAPMSG() std::lock_guard<std::mutex>lock(StaticLock::GetLock().MapmsgLock)
#define GTU GBKtoU8
#define UTG U8toGBK
#define LTU WCHARStoU8
#define UTL U8toWCHARS
#define GTL GBKtoWCHARS
#define LTG WCHARStoGBK
#define MAPLOCK_GUARD std::lock_guard<std::mutex>mglock(StaticLock::GetLock().MapmsgLock);
#define MAPLOCK_UNIQUE std::unique_lock<std::mutex>mlock(StaticLock::GetLock().MapmsgLock);
#define MAPUNLOCK mlock.unlock();
#define MAPUNLOCKED if(mlock.owns_lock())

using namespace std;
using namespace chrono;

extern int diflevel;
extern bool AllMapKindOne;
extern vector<int> player;

extern bool printgo;

extern LARGE_INTEGER startCount, endCount, F;

//保存当前地图生成使用的种子
extern unsigned int MAPSEED;

extern int BUILD_MAX;
extern int ARMY_MAX;
#define SIZE _size
#define OSIZE old_size
extern double changeOfsize;

extern int numOfgame;
extern bool createcountry;

extern vector<vector<bool>>visitt;

//  坐标
struct RBP {
	int x = 0;
	int y = 0;
	int num = 0;
	//string target = "";
	RBP() {
		x = 0;
		y = 0;
		num = -1;
	}
	RBP(int xt, int yt, int numt) {
		x = xt;
		y = yt;
		num = numt;
	}
	RBP(int xt, int yt) {
		x = xt;
		y = yt;
	}
	bool empty() {
		if (num == -1)return true;
		else return false;
	}
	bool charge(RBP rbp) {
		if (x == rbp.x && y == rbp.y)return true;
		return false;
	}
	void get(RBP rbp) {
		x = rbp.x;
		y = rbp.y;
		num = rbp.num;
	}
	void Save(ofstream& ofs) const {
		ofs.write((const char*)&x, sizeof(x));
		ofs.write((const char*)&y, sizeof(y));
		ofs.write((const char*)&num, sizeof(num));
	}
	void Load(ifstream& ifs) {
		ifs.read((char*)&x, sizeof(x));
		ifs.read((char*)&y, sizeof(y));
		ifs.read((char*)&num, sizeof(num));
	}

};
struct FRBP {
	float x = 0;
	float y = 0;
	int num = 0;
	//string target = "";
	FRBP() {
		x = 0;
		y = 0;
		num = -1;
	}
	FRBP(float xt, float yt, int numt) {
		x = xt;
		y = yt;
		num = numt;
	}
	FRBP(float xt, float yt) {
		x = xt;
		y = yt;
	}
	bool empty() {
		if (num == -1)return true;
		else return false;
	}
	void Save(ofstream& ofs) const {
		ofs.write((const char*)&x, sizeof(x));
		ofs.write((const char*)&y, sizeof(y));
		ofs.write((const char*)&num, sizeof(num));
	}
	void Load(ifstream& ifs) {
		ifs.read((char*)&x, sizeof(x));
		ifs.read((char*)&y, sizeof(y));
		ifs.read((char*)&num, sizeof(num));
	}

};
struct DRBP {
	double x = 0;
	double y = 0;
	int num = 0;
	//string target = "";
	DRBP() {
		x = 0;
		y = 0;
		num = -1;
	}
	DRBP(double xt, double yt, int numt) {
		x = xt;
		y = yt;
		num = numt;
	}
	DRBP(double xt, double yt) {
		x = xt;
		y = yt;
	}
	bool empty() {
		if (num == -1)return true;
		else return false;
	}
	void Save(ofstream& ofs) const {
		ofs.write((const char*)&x, sizeof(x));
		ofs.write((const char*)&y, sizeof(y));
		ofs.write((const char*)&num, sizeof(num));
	}
	void Load(ifstream& ifs) {
		ifs.read((char*)&x, sizeof(x));
		ifs.read((char*)&y, sizeof(y));
		ifs.read((char*)&num, sizeof(num));
	}

};

extern SDL_Texture* Restri[8];//建筑建造时范围限制绘制图片
extern string str_build[9];
extern string str_army[8];
extern string str_armyfunc[7];
extern SDL_Texture* img_main, * img_bk, * img_choicebk1, * img_choicebk2, * img_choicebk3, * img_maskOfgamename, * img_gamename;
extern SDL_Texture* img_1, * img_2, * menu, * img_3, * img_4, * img_5, * img_6, * img_7, * img_8, * img_9,
* img_10, * img_11, * img_12, * img_13, * img_14, * img_15, * img_16;
extern SDL_Texture* stopButton;
//兵种变量
extern SDL_Texture* img_army_self[10];
extern SDL_Texture* img_army_friend[10];
extern SDL_Texture* img_army_enemy[10];
extern SDL_Texture* RemindPhoto[10];
extern SDL_Texture* img_map[6];
extern SDL_Texture* img_Bridge[8];
extern SDL_Texture* img_Mountain[9];
extern SDL_Texture* img_Rivers[14];
extern SDL_Texture* img_BlackCompensation[12];
extern SDL_Texture* img_Flag[72];
extern SDL_Texture* img_map_map[6];
extern SDL_Texture* img_build[24];
extern SDL_Texture* img_armystate[23];
extern SDL_Texture* img_buildstate[10];
extern SDL_Texture* img_more_button[18];
extern SDL_Texture* HighLight;
extern SDL_Texture* FuncsButton[15];
extern SDL_Texture* img_LightBK;
extern SDL_Texture* ChatbarFuncsButton[6];

extern SDL_Texture* img_RegardTo;
extern SDL_Texture* img_Operation;
extern SDL_Texture* img_UI;
extern SDL_Texture* img_Block;
extern SDL_Texture* img_Resource;
extern SDL_Texture* img_Building;
extern SDL_Texture* img_Unit;
extern SDL_Texture* img_Ruler;
//光标参数
extern bool _choice;

extern int wheel_som;

extern bool click_button;

extern int NXN, NYN;

extern SDL_Event event_m, event_k;

//获取用户屏幕像素并规定单个地图元素的大小
extern const int scx, scy;
extern int _size;
extern const int old_size;

//  资源
struct Resource {
	int 食物 = 0;
	int 木材 = 0;
	int 石材 = 0;
	int 贝壳 = 0;
	void Save(ofstream& ofs) const {
		ofs.write((const char*)&食物, sizeof(食物));
		ofs.write((const char*)&木材, sizeof(木材));
		ofs.write((const char*)&石材, sizeof(石材));
		ofs.write((const char*)&贝壳, sizeof(贝壳));
	}
	void Load(ifstream& ifs) {
		ifs.read((char*)&食物, sizeof(食物));
		ifs.read((char*)&木材, sizeof(木材));
		ifs.read((char*)&石材, sizeof(石材));
		ifs.read((char*)&贝壳, sizeof(贝壳));
	}

};
extern Resource map_res[5];
extern int priceOfmap[6];
//地图信息
struct Map_Message {
	//地图总长、总宽
	int MAPSIZEX = 0;
	int MAPSIZEY = 0;
	//暂时不知道设这项值是干啥的
	int difValueOfX = 0;
	int difValueOfY = 0;
	RBP 出生坐标 = {};
	RBP 主城坐标 = {};
	RBP 缩放坐标 = {};
	//初始视角坐标修正值
	int CPX = 0, CPY = 0;
	//鼠标滚轮拖动导致的地图单个元素大小变化量
	int changedSize = 0;
	//地图拖动坐标计算
	int DSIZE = SIZE;
	int LSIZE = 0;
	int MSIZE = (int)(1.25 * OSIZE);
	int RX = 0, RY = 0;
	int XD = 3 * OSIZE, YD = 0;
	int NX = 0, NY = 0;
	//窗口绘制地图区块数量
	int num_t = 10;
	int num_w = scx / (scy / num_t);
	int NT = num_t, NW = num_w - 3;
	//鼠标事件中根据鼠标坐标得出的地图坐标值
	int NXU = 0, NYU = 0;
	void Save(ofstream& ofs) const {
		ofs.write((const char*)&MAPSIZEX, sizeof(MAPSIZEX));
		ofs.write((const char*)&MAPSIZEY, sizeof(MAPSIZEY));
		ofs.write((const char*)&difValueOfX, sizeof(difValueOfX));
		ofs.write((const char*)&difValueOfY, sizeof(difValueOfY));
		出生坐标.Save(ofs);
		主城坐标.Save(ofs);
		缩放坐标.Save(ofs);
		ofs.write((const char*)&CPX, sizeof(CPX));
		ofs.write((const char*)&CPY, sizeof(CPY));
		ofs.write((const char*)&changedSize, sizeof(changedSize));
		ofs.write((const char*)&DSIZE, sizeof(DSIZE));
		ofs.write((const char*)&LSIZE, sizeof(LSIZE));
		ofs.write((const char*)&RX, sizeof(RX));
		ofs.write((const char*)&RY, sizeof(RY));
		ofs.write((const char*)&XD, sizeof(XD));
		ofs.write((const char*)&YD, sizeof(YD));
		ofs.write((const char*)&NX, sizeof(NX));
		ofs.write((const char*)&NY, sizeof(NY));
		ofs.write((const char*)&num_t, sizeof(num_t));
		ofs.write((const char*)&num_w, sizeof(num_w));
		ofs.write((const char*)&NT, sizeof(NT));
		ofs.write((const char*)&NW, sizeof(NW));
		ofs.write((const char*)&NXU, sizeof(NXU));
		ofs.write((const char*)&NYU, sizeof(NYU));
	}
	void Load(ifstream& ifs) {
		ifs.read((char*)&MAPSIZEX, sizeof(MAPSIZEX));
		ifs.read((char*)&MAPSIZEY, sizeof(MAPSIZEY));
		ifs.read((char*)&difValueOfX, sizeof(difValueOfX));
		ifs.read((char*)&difValueOfY, sizeof(difValueOfY));
		出生坐标.Load(ifs);
		主城坐标.Load(ifs);
		缩放坐标.Load(ifs);
		ifs.read((char*)&CPX, sizeof(CPX));
		ifs.read((char*)&CPY, sizeof(CPY));
		ifs.read((char*)&changedSize, sizeof(changedSize));
		ifs.read((char*)&DSIZE, sizeof(DSIZE));
		ifs.read((char*)&LSIZE, sizeof(LSIZE));
		ifs.read((char*)&RX, sizeof(RX));
		ifs.read((char*)&RY, sizeof(RY));
		ifs.read((char*)&XD, sizeof(XD));
		ifs.read((char*)&YD, sizeof(YD));
		ifs.read((char*)&NX, sizeof(NX));
		ifs.read((char*)&NY, sizeof(NY));
		ifs.read((char*)&num_t, sizeof(num_t));
		ifs.read((char*)&num_w, sizeof(num_w));
		ifs.read((char*)&NT, sizeof(NT));
		ifs.read((char*)&NW, sizeof(NW));
		ifs.read((char*)&NXU, sizeof(NXU));
		ifs.read((char*)&NYU, sizeof(NYU));
	}
};
//玩家与阵营信息
struct Player_Camp {
	int self_mask = 0;
	vector<int>Playernums = {};
	vector<vector<int>>camp = {};
	void Save(ofstream& ofs) const {
		ofs.write((const char*)&self_mask, sizeof(self_mask));
		size_t size = Playernums.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const int& i : Playernums) ofs.write((const char*)&i, sizeof(i));
		size = camp.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const vector<int>& i : camp) {
			size_t sizes = i.size();
			ofs.write((const char*)&sizes, sizeof(sizes));
			for (const int& j : i) {
				ofs.write((const char*)&j, sizeof(j));
			}
		}
	}
	void Load(ifstream& ifs) {
		ifs.read((char*)&self_mask, sizeof(self_mask));
		size_t size;
		ifs.read((char*)&size, sizeof(size));
		Playernums.resize(size);
		for (int& i : Playernums) ifs.read((char*)&i, sizeof(i));
		ifs.read((char*)&size, sizeof(size));
		camp.resize(size);
		for (vector<int>& i : camp) {
			size_t sizes;
			ifs.read((char*)&sizes, sizeof(sizes));
			i.resize(sizes);
			for (int& j : i) {
				ifs.read((char*)&j, sizeof(j));
			}
		}
	}
};
//游戏模式信息
struct Gamemode_Message {
	int mode = 0;//游戏模式
	string arname = "";//存档名称
	string name = "";
	int MAPX = 0, MAPY = 0;//地图尺寸
	int mode_CreateMap = 0;//地图生成模式
	int seed = 0;//种子
	int GameLevel = 0;//遭遇战难度等级
	int WarFog = 0;//战争迷雾
	int BrithPlace = 0;//出生点模式
	//vector<vector<int>>playerCamp = {};//玩家与阵营
	vector<int>WinCondition = {};//胜利条件
	void Save(ofstream& ofs) const {
		ofs.write((const char*)&mode, sizeof(mode));
		ofs.write((const char*)&MAPX, sizeof(MAPX));
		ofs.write((const char*)&MAPY, sizeof(MAPY));
		ofs.write((const char*)&mode_CreateMap, sizeof(mode_CreateMap));
		ofs.write((const char*)&seed, sizeof(seed));
		ofs.write((const char*)&GameLevel, sizeof(GameLevel));
		ofs.write((const char*)&WarFog, sizeof(WarFog));
		ofs.write((const char*)&BrithPlace, sizeof(BrithPlace));
		size_t size = WinCondition.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const int& i : WinCondition) ofs.write((const char*)&i, sizeof(i));
		size = arname.size();
		ofs.write((const char*)&size, sizeof(size));
		ofs.write(arname.data(), size);
		size = name.size();
		ofs.write((const char*)&size, sizeof(size));
		ofs.write(name.data(), size);
	}
	void Load(ifstream& ifs) {
		ifs.read((char*)&mode, sizeof(mode));
		ifs.read((char*)&MAPX, sizeof(MAPX));
		ifs.read((char*)&MAPY, sizeof(MAPY));
		ifs.read((char*)&mode_CreateMap, sizeof(mode_CreateMap));
		ifs.read((char*)&seed, sizeof(seed));
		ifs.read((char*)&GameLevel, sizeof(GameLevel));
		ifs.read((char*)&WarFog, sizeof(WarFog));
		ifs.read((char*)&BrithPlace, sizeof(BrithPlace));
		size_t size;
		ifs.read((char*)&size, sizeof(size));
		WinCondition.resize(size);
		for (int& i : WinCondition) ifs.read((char*)&i, sizeof(i));
		ifs.read((char*)&size, sizeof(size));
		arname.resize(size);
		ifs.read(&arname[0], size);
		ifs.read((char*)&size, sizeof(size));
		name.resize(size);
		ifs.read(&name[0], size);
	}
};
//游戏胜利条件信息
struct GameOver_Message {
	vector<bool>winCond = {};
	vector<int>winmasks = {};
	vector<int>failmasks = {};
	bool GameFail = false;
	bool GameWin = false;
	void Save(ofstream& ofs) const {
		size_t size = winCond.size();
		ofs.write((const char*)&size, sizeof(size));
		// vector<bool> 的元素是 proxy，不可取地址，按索引读取到临时 bool 再写入
		for (size_t idx = 0; idx < winCond.size(); ++idx) {
			bool b = winCond[idx];
			ofs.write(reinterpret_cast<const char*>(&b), sizeof(b));
		}
		size = winmasks.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const int& i : winmasks) ofs.write((const char*)&i, sizeof(i));
	}
	void Load(ifstream& ifs) {
		size_t size;
		ifs.read((char*)&size, sizeof(size));
		winCond.resize(size);
		for (size_t idx = 0; idx < winCond.size(); ++idx) {
			bool val;
			ifs.read(reinterpret_cast<char*>(&val), sizeof(val));
			winCond[idx] = val;
		}
		ifs.read((char*)&size, sizeof(size));
		winmasks.resize(size);
		for (int& i : winmasks) ifs.read((char*)&i, sizeof(i));
	}
};

//地图编辑器保存的内置地图的初始化设置
struct winmsg {
	int kind = 0;
	bool need = false;
	int value = 0;
};
struct Editor_MapMessage {
	string name = "";//地图名称（文件名称）
	string auther = "";//作者
	string version = "";//版本
	string state = "";//备注
	string mapretio = "";//地图区块比例
	int mapnum[6] = {};
	vector<RBP>brithplace = {};
	int players = 0;
	vector<vector<int>>playersMask = {};
	vector<winmsg>wins = {};//胜利条件
	bool aiBuildandUpgarde = false;//人机允许发展
	bool playerBuildandUpgarde = false;//玩家允许发展
	Resource res = {};//初始资源
	int mapkind = 0;//地图种类
	vector<string>texts = {};
	bool isLockmap = false;
	int passmask = 0;
	bool ModetwoCont = false;//用于判断是否有模式2的纯进攻型人机
	struct PlayMsg {
		bool open = false;//在有通关时开启记录
		int win_count = 0;//通关次数
		string first_wintime = {};//首次通关时间
		string frist_win_playtime = {};//首次通关用时
		int first_usebout = 0;//首次通关用总回合
		string quick_wintime = {};//最快通关时间
		string quick_win_playtime = {};//最快通关用时
		int quick_usebout = 0;//最快通关用总回合
		void Save(ofstream& ofs) const {
			int cnt = open;
			ofs.write((const char*)&cnt, sizeof(cnt));

			ofs.write((const char*)&win_count, sizeof(win_count));
			ofs.write((const char*)&first_usebout, sizeof(first_usebout));
			ofs.write((const char*)&quick_usebout, sizeof(quick_usebout));

			size_t size = first_wintime.size();
			ofs.write((const char*)&size, sizeof(size));
			ofs.write(first_wintime.data(), size);
			size = frist_win_playtime.size();
			ofs.write((const char*)&size, sizeof(size));
			ofs.write(frist_win_playtime.data(), size);
			size = quick_wintime.size();
			ofs.write((const char*)&size, sizeof(size));
			ofs.write(quick_wintime.data(), size);
			size = quick_win_playtime.size();
			ofs.write((const char*)&size, sizeof(size));
			ofs.write(quick_win_playtime.data(), size);
		}
		void Load(ifstream& ifs) {
			int cnt = 0;
			ifs.read((char*)&cnt, sizeof(cnt));
			open = cnt;

			ifs.read((char*)&win_count, sizeof(win_count));
			ifs.read((char*)&first_usebout, sizeof(first_usebout));
			ifs.read((char*)&quick_usebout, sizeof(quick_usebout));

			size_t size;
			ifs.read((char*)&size, sizeof(size));
			first_wintime.resize(size);
			ifs.read(&first_wintime[0], size);
			ifs.read((char*)&size, sizeof(size));
			frist_win_playtime.resize(size);
			ifs.read(&frist_win_playtime[0], size);
			ifs.read((char*)&size, sizeof(size));
			quick_wintime.resize(size);
			ifs.read(&quick_wintime[0], size);
			ifs.read((char*)&size, sizeof(size));
			quick_win_playtime.resize(size);
			ifs.read(&quick_win_playtime[0], size);
		}
	}playmsg;
	Editor_MapMessage() {
		name = "";
		auther = "";
		version = "";
		state = "";
		mapretio = "";
		for (int i = 0; i < 6; ++i)mapnum[i] = 0;
		brithplace = {};
		playersMask = {};
		wins = {};
		aiBuildandUpgarde = false;
		playerBuildandUpgarde = false;
		res = {};
		mapkind = 0;
		texts = {};
		isLockmap = false;
		playmsg = {};
	}
	void Save(ofstream& ofs) const {
		ofs.write((const char*)&mapkind, sizeof(mapkind));
		size_t size = brithplace.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const RBP& i : brithplace) i.Save(ofs);
		size = playersMask.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const vector<int>& i : playersMask) {
			size_t sizes = i.size();
			ofs.write((const char*)&sizes, sizeof(sizes));
			for (const int& j : i) {
				ofs.write((const char*)&j, sizeof(j));
			}
		}
		size = wins.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const winmsg& i : wins) ofs.write((const char*)&i, sizeof(i));
		int cnt = aiBuildandUpgarde;
		ofs.write((const char*)&cnt, sizeof(cnt));
		cnt = playerBuildandUpgarde;
		ofs.write((const char*)&cnt, sizeof(cnt));
		res.Save(ofs);
		ofs.write((const char*)&mapnum, sizeof(mapnum));
		ofs.write((const char*)&players, sizeof(players));

		size = name.size();
		ofs.write((const char*)&size, sizeof(size));
		ofs.write(name.data(), size);
		size = auther.size();
		ofs.write((const char*)&size, sizeof(size));
		ofs.write(auther.data(), size);
		size = version.size();
		ofs.write((const char*)&size, sizeof(size));
		ofs.write(version.data(), size);
		size = state.size();
		ofs.write((const char*)&size, sizeof(size));
		ofs.write(state.data(), size);
		size = mapretio.size();
		ofs.write((const char*)&size, sizeof(size));
		ofs.write(mapretio.data(), size);

		size = texts.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const string& str : texts) {
			size = str.size();
			ofs.write((const char*)&size, sizeof(size));
			ofs.write(str.data(), size);
		}
		playmsg.Save(ofs);
	}
	void Load(ifstream& ifs) {
		ifs.read((char*)&mapkind, sizeof(mapkind));
		size_t size;
		ifs.read((char*)&size, sizeof(size));
		brithplace.resize(size);
		for (RBP& i : brithplace) i.Load(ifs);
		ifs.read((char*)&size, sizeof(size));
		playersMask.resize(size);
		for (vector<int>& i : playersMask) {
			size_t sizes;
			ifs.read((char*)&sizes, sizeof(sizes));
			i.resize(sizes);
			for (int& j : i) {
				ifs.read((char*)&j, sizeof(j));
			}
		}
		ifs.read((char*)&size, sizeof(size));
		wins.resize(size);
		for (winmsg& i : wins) ifs.read((char*)&i, sizeof(i));
		int cnt = 0;
		ifs.read((char*)&cnt, sizeof(cnt));
		aiBuildandUpgarde = cnt;
		cnt = 0;
		ifs.read((char*)&cnt, sizeof(cnt));
		playerBuildandUpgarde = cnt;
		res.Load(ifs);
		ifs.read((char*)&mapnum, sizeof(mapnum));
		ifs.read((char*)&players, sizeof(players));

		ifs.read((char*)&size, sizeof(size));
		name.resize(size);
		ifs.read(&name[0], size);
		ifs.read((char*)&size, sizeof(size));
		auther.resize(size);
		ifs.read(&auther[0], size);
		ifs.read((char*)&size, sizeof(size));
		version.resize(size);
		ifs.read(&version[0], size);
		ifs.read((char*)&size, sizeof(size));
		state.resize(size);
		ifs.read(&state[0], size);
		ifs.read((char*)&size, sizeof(size));
		mapretio.resize(size);
		ifs.read(&mapretio[0], size);

		ifs.read((char*)&size, sizeof(size));
		texts.resize(size);
		for (string& str : texts) {
			ifs.read((char*)&size, sizeof(size));
			str.resize(size);
			ifs.read(&str[0], size);
		}
		playmsg.Load(ifs);
	}
};

//地图元素
struct MAP {
	int map_num = 0;
	int build_num = 0;
	int army_num = 0;
	int armyvalue = 0;
	int visit = 0;
	bool vised = false;
	int fri = 0;
	int price = 0;
	struct buildingmsg {
		bool downOfbuild = false;
		int frimask = 0;
		int WorkerHas = false;
	}buildingmsg;
	struct Mapmsg {
		bool D_Mountain = false;
		bool R_Mountain = false;
		int mountainkind = 0;
		bool emcped = false;
		int emcp[4] = { -1,-1,-1,-1 };//环境补偿
		bool riversIpoint = false;//河流交汇点
		bool printriver = false;
		vector<int>riverps = {};
		bool printbridge = false;
		vector<int>bridgeps = {};
		int drawunitstates = 0;
		void Save(ofstream& ofs) const {
			ofs.write((const char*)&D_Mountain, sizeof(D_Mountain));
			ofs.write((const char*)&R_Mountain, sizeof(R_Mountain));
			ofs.write((const char*)&mountainkind, sizeof(mountainkind));
			ofs.write((const char*)&emcped, sizeof(emcped));
			ofs.write((const char*)&emcp, sizeof(emcp));
			ofs.write((const char*)&riversIpoint, sizeof(riversIpoint));
			ofs.write((const char*)&printriver, sizeof(printriver));
			size_t size = riverps.size();
			ofs.write((const char*)&size, sizeof(size));
			for (const int& i : riverps)
				ofs.write((const char*)&i, sizeof(i));
			ofs.write((const char*)&printbridge, sizeof(printbridge));
			size = bridgeps.size();
			ofs.write((const char*)&size, sizeof(size));
			for (const int& i : bridgeps)
				ofs.write((const char*)&i, sizeof(i));
		}
		void Load(ifstream& ifs) {
			ifs.read((char*)&D_Mountain, sizeof(D_Mountain));
			ifs.read((char*)&R_Mountain, sizeof(R_Mountain));
			ifs.read((char*)&mountainkind, sizeof(mountainkind));
			ifs.read((char*)&emcped, sizeof(emcped));
			ifs.read((char*)&emcp, sizeof(emcp));
			ifs.read((char*)&riversIpoint, sizeof(riversIpoint));
			ifs.read((char*)&printriver, sizeof(printriver));
			size_t size;
			ifs.read((char*)&size, sizeof(size));
			riverps.resize(size);
			for (int& i : riverps)
				ifs.read((char*)&i, sizeof(i));
			ifs.read((char*)&printbridge, sizeof(printbridge));
			size;
			ifs.read((char*)&size, sizeof(size));
			bridgeps.resize(size);
			for (int& i : bridgeps)
				ifs.read((char*)&i, sizeof(i));
		}
	}mapmsg;

	int restriOfb2 = 0;
	int restriOfbother = 0;
	void Save(ofstream& ofs) const {
		ofs.write((const char*)&map_num, sizeof(map_num));
		ofs.write((const char*)&build_num, sizeof(build_num));
		ofs.write((const char*)&army_num, sizeof(army_num));
		ofs.write((const char*)&armyvalue, sizeof(armyvalue));
		ofs.write((const char*)&visit, sizeof(visit));
		ofs.write((const char*)&vised, sizeof(vised));
		ofs.write((const char*)&fri, sizeof(fri));
		ofs.write((const char*)&price, sizeof(price));
		ofs.write((const char*)&buildingmsg, sizeof(buildingmsg));
		ofs.write((const char*)&restriOfb2, sizeof(restriOfb2));
		ofs.write((const char*)&restriOfbother, sizeof(restriOfbother));
		mapmsg.Save(ofs);
	}
	void Load(ifstream& ifs) {
		ifs.read((char*)&map_num, sizeof(map_num));
		ifs.read((char*)&build_num, sizeof(build_num));
		ifs.read((char*)&army_num, sizeof(army_num));
		ifs.read((char*)&armyvalue, sizeof(armyvalue));
		ifs.read((char*)&visit, sizeof(visit));
		ifs.read((char*)&vised, sizeof(vised));
		ifs.read((char*)&fri, sizeof(fri));
		ifs.read((char*)&price, sizeof(price));
		ifs.read((char*)&buildingmsg, sizeof(buildingmsg));
		ifs.read((char*)&restriOfb2, sizeof(restriOfb2));
		ifs.read((char*)&restriOfbother, sizeof(restriOfbother));
		mapmsg.Load(ifs);
	}

};
struct Draw_map {
	int map_num = 0;
	int army_num = 0;
	int build_num = 0;
	int fri = 0;
	int vised = 0;
	struct Mapmsg {
		bool D_Mountain = false;
		bool R_Mountain = false;
		int mountainkind = 0;
		bool emcped = false;
		int emcp[4] = { -1,-1,-1,-1 };//环境补偿
		bool riversIpoint = false;//河流交汇点
		bool printriver = false;
		vector<int>riverps = {};
		bool printbridge = false;
		vector<int>bridgeps = {};
		int drawunitstates = 0;
		void Save(ofstream& ofs) const {
			ofs.write((const char*)&D_Mountain, sizeof(D_Mountain));
			ofs.write((const char*)&R_Mountain, sizeof(R_Mountain));
			ofs.write((const char*)&mountainkind, sizeof(mountainkind));
			ofs.write((const char*)&emcped, sizeof(emcped));
			ofs.write((const char*)&emcp, sizeof(emcp));
			ofs.write((const char*)&riversIpoint, sizeof(riversIpoint));
			ofs.write((const char*)&printriver, sizeof(printriver));
			size_t size = riverps.size();
			ofs.write((const char*)&size, sizeof(size));
			for (const int& i : riverps)
				ofs.write((const char*)&i, sizeof(i));
			ofs.write((const char*)&printbridge, sizeof(printbridge));
			size = bridgeps.size();
			ofs.write((const char*)&size, sizeof(size));
			for (const int& i : bridgeps)
				ofs.write((const char*)&i, sizeof(i));
		}
		void Load(ifstream& ifs) {
			ifs.read((char*)&D_Mountain, sizeof(D_Mountain));
			ifs.read((char*)&R_Mountain, sizeof(R_Mountain));
			ifs.read((char*)&mountainkind, sizeof(mountainkind));
			ifs.read((char*)&emcped, sizeof(emcped));
			ifs.read((char*)&emcp, sizeof(emcp));
			ifs.read((char*)&riversIpoint, sizeof(riversIpoint));
			ifs.read((char*)&printriver, sizeof(printriver));
			size_t size;
			ifs.read((char*)&size, sizeof(size));
			riverps.resize(size);
			for (int& i : riverps)
				ifs.read((char*)&i, sizeof(i));
			ifs.read((char*)&printbridge, sizeof(printbridge));
			size;
			ifs.read((char*)&size, sizeof(size));
			bridgeps.resize(size);
			for (int& i : bridgeps)
				ifs.read((char*)&i, sizeof(i));
		}
	}mapmsg;
	void setMapmsg(MAP::Mapmsg msg) {
		mapmsg.D_Mountain = msg.D_Mountain;
		mapmsg.emcped = msg.emcped;
		mapmsg.mountainkind = msg.mountainkind;
		mapmsg.riversIpoint = msg.riversIpoint;
		mapmsg.printriver = msg.printriver;
		mapmsg.printbridge = msg.printbridge;
		for (int i = 0; i < 4; ++i) {
			mapmsg.emcp[i] = msg.emcp[i];
		}
		for (int i : msg.riverps)mapmsg.riverps.emplace_back(i);
		for (int i : msg.bridgeps)mapmsg.bridgeps.emplace_back(i);
	}
	void Save(ofstream& ofs) const {
		ofs.write((const char*)&map_num, sizeof(map_num));
		ofs.write((const char*)&build_num, sizeof(build_num));
		ofs.write((const char*)&army_num, sizeof(army_num));
		ofs.write((const char*)&fri, sizeof(fri));
		ofs.write((const char*)&vised, sizeof(vised));
		mapmsg.Save(ofs);
	}
	void Load(ifstream& ifs) {
		ifs.read((char*)&map_num, sizeof(map_num));
		ifs.read((char*)&build_num, sizeof(build_num));
		ifs.read((char*)&army_num, sizeof(army_num));
		ifs.read((char*)&fri, sizeof(fri));
		ifs.read((char*)&vised, sizeof(vised));
		mapmsg.Load(ifs);
	}
};

struct Menumapmsg {
	double movex = 0;
	double movey = 0;
	int num_t = 10;
	int num_w = scx / (scy / num_t) - 3;
	int x = 0, y = 0;
	DRBP dlt = {};
};

extern RBP dcs[8];

extern string strOfgameover[23];
struct Game_Statistics {//游戏统计，用于结算
	int build = 0;//建造建筑
	int losebuild = 0;//毁坏建筑
	int train = 0;//训练单位
	int deadunit = 0;//死亡单位
	int des_building = 0;//摧毁建筑
	int kill_unit = 0;//击杀单位
	int get_civilian = 0;//获取平民
	int dead_civilian = 0;//平民死亡
	int tran_environment = 0;//改变环境

	int get_food = 100;
	int used_food = 0;
	int get_wood = 100;
	int used_wood = 0;
	int get_stone = 100;
	int used_stone = 0;
	int get_money = 100;
	int used_money = 0;

	void Save(ofstream& ofs) const {
		ofs.write((const char*)&build, sizeof(build));
		ofs.write((const char*)&losebuild, sizeof(losebuild));
		ofs.write((const char*)&train, sizeof(train));
		ofs.write((const char*)&deadunit, sizeof(deadunit));
		ofs.write((const char*)&des_building, sizeof(des_building));
		ofs.write((const char*)&kill_unit, sizeof(kill_unit));
		ofs.write((const char*)&get_civilian, sizeof(get_civilian));
		ofs.write((const char*)&dead_civilian, sizeof(dead_civilian));
		ofs.write((const char*)&tran_environment, sizeof(tran_environment));
		ofs.write((const char*)&get_food, sizeof(get_food));
		ofs.write((const char*)&used_food, sizeof(used_food));
		ofs.write((const char*)&get_wood, sizeof(get_wood));
		ofs.write((const char*)&used_wood, sizeof(used_wood));
		ofs.write((const char*)&get_stone, sizeof(get_stone));
		ofs.write((const char*)&used_stone, sizeof(used_stone));
		ofs.write((const char*)&get_money, sizeof(get_money));
		ofs.write((const char*)&used_money, sizeof(used_money));
	}
	void Load(ifstream& ifs) {
		ifs.read((char*)&build, sizeof(build));
		ifs.read((char*)&losebuild, sizeof(losebuild));
		ifs.read((char*)&train, sizeof(train));
		ifs.read((char*)&deadunit, sizeof(deadunit));
		ifs.read((char*)&des_building, sizeof(des_building));
		ifs.read((char*)&kill_unit, sizeof(kill_unit));
		ifs.read((char*)&get_civilian, sizeof(get_civilian));
		ifs.read((char*)&dead_civilian, sizeof(dead_civilian));
		ifs.read((char*)&tran_environment, sizeof(tran_environment));
		ifs.read((char*)&get_food, sizeof(get_food));
		ifs.read((char*)&used_food, sizeof(used_food));
		ifs.read((char*)&get_wood, sizeof(get_wood));
		ifs.read((char*)&used_wood, sizeof(used_wood));
		ifs.read((char*)&get_stone, sizeof(get_stone));
		ifs.read((char*)&used_stone, sizeof(used_stone));
		ifs.read((char*)&get_money, sizeof(get_money));
		ifs.read((char*)&used_money, sizeof(used_money));
	}

};

struct settings_msg {
	int clicked_retio = 9;
	int win_mod = 2;
	int winw = 0, winh = 0;
	bool win_Flag = false;
	int fps = 120;
	bool win_changed_size = false;
	bool VSused = true;
	bool GPUused = true;
	bool music_open = false;
	bool sound_open = false;
	int musicValue = 100;
	int soundValue = 100;
	bool vol_save = false;
	//bool print_carton = false;
	bool print_blood = true;
	bool print_attackvalue = false;
	bool print_way = false;
	bool print_color = false;
	bool print_mag = false;
	bool print_state = true;

	int savetime = 5;
	string music_path = "./GameBGM/";

	int GameopenSum = 0;
	void Save(ofstream& ofs) const {
		ofs.write((const char*)&clicked_retio, sizeof(clicked_retio));
		ofs.write((const char*)&win_mod, sizeof(win_mod));
		ofs.write((const char*)&winw, sizeof(winw));
		ofs.write((const char*)&winh, sizeof(winh));
		ofs.write((const char*)&win_Flag, sizeof(win_Flag));
		ofs.write((const char*)&fps, sizeof(fps));
		ofs.write((const char*)&win_changed_size, sizeof(win_changed_size));
		ofs.write((const char*)&VSused, sizeof(VSused));
		ofs.write((const char*)&GPUused, sizeof(GPUused));
		ofs.write((const char*)&music_open, sizeof(music_open));
		ofs.write((const char*)&sound_open, sizeof(sound_open));
		ofs.write((const char*)&musicValue, sizeof(musicValue));
		ofs.write((const char*)&soundValue, sizeof(soundValue));
		ofs.write((const char*)&vol_save, sizeof(vol_save));
		ofs.write((const char*)&print_blood, sizeof(print_blood));
		ofs.write((const char*)&print_attackvalue, sizeof(print_attackvalue));
		ofs.write((const char*)&print_way, sizeof(print_way));
		ofs.write((const char*)&print_color, sizeof(print_color));
		ofs.write((const char*)&print_mag, sizeof(print_mag));
		ofs.write((const char*)&print_state, sizeof(print_state));

		ofs.write((const char*)&savetime, sizeof(savetime));
		int size = music_path.size();
		ofs.write((const char*)&size, sizeof(size));
		ofs.write(music_path.data(), size);

		ofs.write((const char*)&GameopenSum, sizeof(GameopenSum));
	}
	void Load(ifstream& ifs) {
		ifs.read((char*)&clicked_retio, sizeof(clicked_retio));
		ifs.read((char*)&win_mod, sizeof(win_mod));
		ifs.read((char*)&winw, sizeof(winw));
		ifs.read((char*)&winh, sizeof(winh));
		ifs.read((char*)&win_Flag, sizeof(win_Flag));
		ifs.read((char*)&fps, sizeof(fps));
		ifs.read((char*)&win_changed_size, sizeof(win_changed_size));
		ifs.read((char*)&VSused, sizeof(VSused));
		ifs.read((char*)&GPUused, sizeof(GPUused));
		ifs.read((char*)&music_open, sizeof(music_open));
		ifs.read((char*)&sound_open, sizeof(sound_open));
		ifs.read((char*)&musicValue, sizeof(musicValue));
		ifs.read((char*)&soundValue, sizeof(soundValue));
		ifs.read((char*)&vol_save, sizeof(vol_save));
		ifs.read((char*)&print_blood, sizeof(print_blood));
		ifs.read((char*)&print_attackvalue, sizeof(print_attackvalue));
		ifs.read((char*)&print_way, sizeof(print_way));
		ifs.read((char*)&print_color, sizeof(print_color));
		ifs.read((char*)&print_mag, sizeof(print_mag));
		ifs.read((char*)&print_state, sizeof(print_state));

		ifs.read((char*)&savetime, sizeof(savetime));
		int size = 0;
		ifs.read((char*)&size, sizeof(size));
		music_path.resize(size);
		ifs.read(&music_path[0], size);

		ifs.read((char*)&GameopenSum, sizeof(GameopenSum));
	}
};

extern RBP mouse_rbp;
