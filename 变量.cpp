#pragma once
#include"全局链接器.h"
using namespace std;
using namespace chrono;

//获取用户屏幕像素并规定单个地图元素的大小
const int scx = GetSystemMetrics(SM_CXSCREEN), scy = GetSystemMetrics(SM_CYSCREEN);
int _size = scy / 10;
const int old_size = _size;

PLAY_SOUND musicer;
SETTINGS sets;
MAP_PROCESSOE mapcreater;
LOGIC_CANVAS canvas;
TEXTEDITOR textedt;
RBP mouse_rbp = {};

//地图处理器需要
vector<vector<bool>>visitt;

int diflevel  = 1;
bool  AllMapKindOne = false;
vector<int> player;

bool printgo = false;

LARGE_INTEGER startCount, endCount, F;

//保存当前地图生成使用的种子
unsigned int MAPSEED;

int BUILD_MAX = 9;
int ARMY_MAX = 10;
//游戏回合数
int numOfgame = 1;
//界面交互变量//有些图片不需要位运算透明了，记得去掉
SDL_Texture* img_main, * img_bk, * img_choicebk1, * img_choicebk2, * img_choicebk3, * img_maskOfgamename, * img_gamename;
SDL_Texture* img_1, * img_2, * menu, * img_3, * img_4, * img_5, * img_6, * img_7, * img_8, * img_9,
* img_10, * img_11, * img_12, * img_13, * img_14, * img_15, * img_16;
SDL_Texture* stopButton;
//兵种变量
SDL_Texture* img_army_self[10];
SDL_Texture* img_army_friend[10];
SDL_Texture* img_army_enemy[10];

SDL_Texture* RemindPhoto[10];
SDL_Texture* Restri[8];
SDL_Texture* img_map[6];
SDL_Texture* img_Bridge[8];
SDL_Texture* img_Mountain[9];
SDL_Texture* img_BlackCompensation[12];
SDL_Texture* img_Rivers[14];
SDL_Texture* img_Flag[72];
SDL_Texture* img_map_map[6];
SDL_Texture* img_build[24];
SDL_Texture* img_armystate[23];
SDL_Texture* img_buildstate[10];
SDL_Texture* img_more_button[18];
SDL_Texture* HighLight;
SDL_Texture* FuncsButton[15];//小地图下的功能栏按键
SDL_Texture* img_LightBK;
SDL_Texture* ChatbarFuncsButton[6];

SDL_Texture* img_RegardTo;
SDL_Texture* img_Operation;
SDL_Texture* img_UI;
SDL_Texture* img_Block;
SDL_Texture* img_Resource;
SDL_Texture* img_Building;
SDL_Texture* img_Unit;
SDL_Texture* img_Ruler;
//界面显示光标
bool _choice = false;

bool click_button = true;

int NXN = 0, NYN = 0;

SDL_Event event_m,event_k;

RBP dcs[8] = { {1,0},{-1,0},{0,1},{0,-1},{1,1},{1,-1},{-1,1},{-1,-1} };
Resource map_res[5] = { { 5,2,2,1 } ,
    { 8,5,2,1 },
    { 3,1,5,1 },
    { 6,1,2,3 },
    { 1,1,0,0 }
};
int priceOfmap[6] = { 1,2,4,3,1,0 };
