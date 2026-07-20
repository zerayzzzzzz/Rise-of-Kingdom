#pragma once
#include"侧边滑动栏.h"
#include"函数接口.h"
//初始化数据
void SLIDING_BAR_WINDOW::setBKWinmsg(RBP BKprint, int w, int h, SDL_Color BK) {
	BKprintRBP = BKprint;
	winW = w;
	winH = h;
	BKcolor = BK;
}
void SLIDING_BAR_WINDOW::setLWinmsg(RBP LWprint, int w, int h, SDL_Color LW) {
	LwinRBP = LWprint;
	lwinW = w;
	lwinH = h;
	LWcolor = LW;
}
//数据变化时更新短框位置与大小
void SLIDING_BAR_WINDOW::setLWinhigh(int h) {
	lwinH = h;
}
void SLIDING_BAR_WINDOW::TestLWinY(int allH, int HeadWidth) {
	int wid = winH * HeadWidth / allH;
	LwinRBP.y = wid + BKprintRBP.y;
	if (LwinRBP.y + lwinH > BKprintRBP.y + winH)LwinRBP.y = BKprintRBP.y + winH - lwinH;
}
//鼠标拖动与滚轮滑动移动
void SLIDING_BAR_WINDOW::setDTH(bool is, int mouseY) {
	if (is) {
		if (!mouseDTH) {
			mouseDTH = mouseY;
			return;
		}
		else {
			LwinRBP.y += mouseY - mouseDTH;
			mouseDTH = mouseY;
			if (LwinRBP.y < BKprintRBP.y)LwinRBP.y = BKprintRBP.y;
			else if (LwinRBP.y + lwinH > BKprintRBP.y + winH)LwinRBP.y = BKprintRBP.y + winH - lwinH;
		}
	}
	else mouseDTH = 0;
}
void SLIDING_BAR_WINDOW::setDTH_b2(int slid) {
	LwinRBP.y -= slid;
	if (LwinRBP.y < BKprintRBP.y)LwinRBP.y = BKprintRBP.y;
	else if (LwinRBP.y + lwinH > BKprintRBP.y + winH)LwinRBP.y = BKprintRBP.y + winH - lwinH;
}

void SLIDING_BAR_WINDOW::sethave() { have = true; }
void SLIDING_BAR_WINDOW::setmask(int num) { mask = num; }
void SLIDING_BAR_WINDOW::clearmsg() {
	BKprintRBP = {};
	winW = 0;
	winH = 0;
	BKcolor = {};
	LwinRBP = {};
	lwinW = 0;
	lwinH = 0;
	LWcolor = {};
	mouseDTH = 0;
	have = false;
	mask = -1;
}
//绘制滑动栏
void SLIDING_BAR_WINDOW::DrawWin(SDL_Renderer* rend, RBP print, int w, int h, SDL_Color sc) {
	Drawline(rend, w, { print.x + w / 2,print.y,0 }, { print.x + w / 2,print.y + h,0 }, sc);
}
void SLIDING_BAR_WINDOW::DrawSlidingbar(SDL_Renderer* rend) {
	DrawWin(rend, BKprintRBP, winW, winH, BKcolor);
	DrawWin(rend, LwinRBP, lwinW, lwinH, LWcolor);
}
//检测鼠标点击位置或进检测y轴
bool SLIDING_BAR_WINDOW::chargeMouserbp(RBP rbp) {
	if (chargeRBP_interval(rbp, LwinRBP, lwinW, lwinH))return true;
	return false;
}
bool SLIDING_BAR_WINDOW::chargeMouseY(int y) {
	if (y > BKprintRBP.y && y < BKprintRBP.y + winH)return true;
	else return false;
}
//返回初始化标记
bool SLIDING_BAR_WINDOW::returnhave() { return have; }
int SLIDING_BAR_WINDOW::returnmask() { return mask; }
//获取长框长度
int SLIDING_BAR_WINDOW::returnWinH() { return winH; }
//设置短框沉底
void SLIDING_BAR_WINDOW::SetLwinToDown() { LwinRBP.y = BKprintRBP.y + winH - lwinH; }
//获取短框信息
RBP SLIDING_BAR_WINDOW::getLwinRBP() { return { LwinRBP.y,LwinRBP.y + lwinH,0 }; }
//用于音频控制，返回比例过后的数值
void SLIDING_BAR_WINDOW::getRetio(int& value) {
	if (LwinRBP.y - BKprintRBP.y == 0) {
		value = 0;
		return;
	}
	value = 128 * (LwinRBP.y - BKprintRBP.y) / (winH - lwinH);
}
//返回纵向栏的最左上角绘制坐标
RBP SLIDING_BAR_WINDOW::returnPrintPlace(RBP LeftTop, int allH) {
	int printH = LeftTop.y - (allH * 10 * abs(BKprintRBP.y - LwinRBP.y)) / winH / 10;//static_cast<int>(std::round());
	return { LeftTop.x,(int)printH,LeftTop.num };
}
float SLIDING_BAR_WINDOW::returnFPrintPlace(int Topy, int allH) {
	int printH = Topy - (allH * 1.0 * abs(BKprintRBP.y - LwinRBP.y)) / winH;
	return printH;
}
