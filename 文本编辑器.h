#pragma once
#include"全局链接器.h"
#include"函数接口.h"

class TEXTEDITOR {
private:
#include <cstdint>
	bool isUtf8Start(uint8_t c);

	struct textedt {
		int inputmod = 0;//标识应用场景 1表示游戏聊天框输入 2表示...以后待定
		string textstr = "";
		SDL_Texture* text = nullptr;
		SDL_Rect Drawrect = {};
	}textedt;
public:
	//back退字符
	void BackChars_utf8(string& strs);
	void BackChars_gbk(string& strs);
	//分割字符串
	vector<string> CatStrings_utf8(const string& str, int value, int width);

	void SetInputBegin(int num);
	void AddChars(SDL_Renderer* rend, string str);
	void BackChar(SDL_Renderer* rend);
	void PrintStr(SDL_Renderer* rend);
	string returnTextstr();
	//这里记得做一下释放
	void ClearInput();
	void StopInput();


	//控制sdl窗口显示输入法
	void OpenHint();
	void SetHintRect(SDL_Rect rect);
	void OpenPrintIn();
	void StopPrintIn();

};

