#pragma once
#include"变量结构链接器.h"

class SLIDING_BAR_WINDOW {
private:
	RBP BKprintRBP = {};
	int winW = 0;
	int winH = 0;
	SDL_Color BKcolor = {};
	RBP LwinRBP = {};
	int lwinW = 0;
	int lwinH = 0;
	SDL_Color LWcolor = {};
	int mouseDTH = 0;
	bool have = false;
	int mask = -1;
public:
	//初始化数据
	void setBKWinmsg(RBP BKprint, int w, int h, SDL_Color BK);
	void setLWinmsg(RBP LWprint, int w, int h, SDL_Color LW);
	//数据变化时更新短框位置与大小
	void setLWinhigh(int h);
	void TestLWinY(int allH, int HeadWidth);
	//鼠标拖动与滚轮滑动移动
	void setDTH(bool is, int mouseY = 0);
	void setDTH_b2(int slid = 0);
	
	void sethave();
	void setmask(int num);
	void clearmsg();
	//绘制滑动栏
	void DrawWin(SDL_Renderer* rend, RBP print, int w, int h, SDL_Color sc);
	void DrawSlidingbar(SDL_Renderer* rend);
	//检测鼠标点击位置或进检测y轴
	bool chargeMouserbp(RBP rbp);
	bool chargeMouseY(int y);
	//返回初始化标记
	bool returnhave();
	int returnmask();
	//获取长框长度
	int returnWinH();
	//设置短框沉底
	void SetLwinToDown();
	//获取短框信息
	RBP getLwinRBP();
	//用于音频控制，返回比例过后的数值
	void getRetio(int& value);
	//返回纵向栏的最左上角绘制坐标
	RBP returnPrintPlace(RBP LeftTop, int allH);
	float returnFPrintPlace(int Topy, int allH);
};

