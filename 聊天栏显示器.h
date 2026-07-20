#pragma once
#include"全局链接器.h"

class CHATBAR {
private:
	struct remindmsg {
		vector<string>content = {};
		RBP place = {};//提示发生位置，用于跳转  全-1表示该段为回合标识
		int gamenum = 0;
		int mask = 0;
		bool Testrbp() {
			if (place.x == -1 && place.y == -1 && place.num == -1)return false;
			return true;
		}
		void Save(ofstream& ofs) const {
			size_t size = content.size();
			ofs.write((const char*)&size, sizeof(size));
			for (const string& str : content) {
				size_t sizes = str.size();
				ofs.write((const char*)&sizes, sizeof(sizes));
				ofs.write(str.data(), sizes);
			}

			ofs.write((const char*)&gamenum, sizeof(gamenum));
			ofs.write((const char*)&mask, sizeof(mask));
			place.Save(ofs);
		}
		void Load(ifstream& ifs) {
			size_t size;
			ifs.read((char*)&size, sizeof(size));
			content.resize(size);
			for (string& str : content) {
				size_t sizes;
				ifs.read((char*)&sizes, sizeof(sizes));
				str.resize(sizes);
				ifs.read(&str[0], sizes);
			}

			ifs.read((char*)&gamenum, sizeof(gamenum));
			ifs.read((char*)&mask, sizeof(mask));
			place.Load(ifs);
		}
	};
	vector<remindmsg>remtexts = {};
	struct charmsg{
		vector<string>content = {};
		RBP place = {};//提示发生位置，用于跳转  全-1表示该段为回合标识
		int frimask = 0;//该条记录的发起方标识
		int textmask = 0;//人机用  输出聊天/提示标识
		int gamenum = 0;
		int mask = 0;
		bool Testrbp() {
			if (place.x == -1 && place.y == -1 && place.num == -1)return false;
			return true;
		}
		void Save(ofstream& ofs) const {
			size_t size = content.size();
			ofs.write((const char*)&size, sizeof(size));
			for (const string& str : content) {
				size_t sizes = str.size();
				ofs.write((const char*)&sizes, sizeof(sizes));
				ofs.write(str.data(), sizes);
			}

			ofs.write((const char*)&gamenum, sizeof(gamenum));
			ofs.write((const char*)&mask, sizeof(mask));
			ofs.write((const char*)&frimask, sizeof(frimask));
			ofs.write((const char*)&textmask, sizeof(textmask));
			place.Save(ofs);
		}
		void Load(ifstream& ifs) {
			size_t size;
			ifs.read((char*)&size, sizeof(size));
			content.resize(size);
			for (string& str : content) {
				size_t sizes;
				ifs.read((char*)&sizes, sizeof(sizes));
				str.resize(sizes);
				ifs.read(&str[0], sizes);
			}

			ifs.read((char*)&gamenum, sizeof(gamenum));
			ifs.read((char*)&mask, sizeof(mask));
			ifs.read((char*)&frimask, sizeof(frimask));
			ifs.read((char*)&textmask, sizeof(textmask));
			place.Load(ifs);
		}
	};
	vector<remindmsg>selfchattexts = {};
	vector<charmsg>chattexts = {};
	struct DrawBarTexts {
		struct msg {
			SDL_Texture* text = nullptr;
			int fontsize = OSIZE / 5;
			SDL_Rect rect = { 0,6 * OSIZE + OSIZE / 3,3 * OSIZE - OSIZE / 3,4 * OSIZE - OSIZE / 3 - OSIZE / 5 };
		}msg;
		int remindsum = 0;//提示行数
		int selfsum = 0;//单人聊天频道聊天信息行数
		int chatsum = 0;//人机频道聊天信息行数
		void Save(ofstream& ofs) const {
			ofs.write((const char*)&remindsum, sizeof(remindsum));
			ofs.write((const char*)&selfsum, sizeof(selfsum));
			ofs.write((const char*)&chatsum, sizeof(chatsum));
		}
		void Load(ifstream& ifs) {
			ifs.read((char*)&remindsum, sizeof(remindsum));
			ifs.read((char*)&selfsum, sizeof(selfsum));
			ifs.read((char*)&chatsum, sizeof(chatsum));
		}
	}Drawtexts;
	struct DrawHeadMsg {
		bool have = false;//状态判断
		int content = -1;//段标识
		int content_value = -1;//段内行标识
		int value = -1;//行标识
		int length = 0;//单位内位移值
	}headmsg;
	struct DrawLight {
		bool have = false;
		SDL_Rect rect = {};//鼠标移动过程中检测段落是否含有坐标信息，鼠标在其上且含有坐标信息的背景绘制高亮
	}drawlight;

	struct CharbarController {
		int func = 1;
		bool open = false;
		bool Drawall = false;
		bool print_in = false;
		int funcmod = 0;//1 标记攻击坐标  2 标记防守坐标  3 标记坐标
		SDL_Rect Drawplace_Close = { 0,9 * OSIZE + OSIZE / 3,3 * OSIZE - OSIZE / 3,OSIZE - OSIZE / 3 };
		SDL_Rect Drawplace_Open = { 0,6 * OSIZE + OSIZE / 3,3 * OSIZE - OSIZE / 3,4 * OSIZE - OSIZE / 3 - OSIZE / 5 };
		bool mousemove = false;
		SLIDING_BAR_WINDOW slidingbar;
		void ClearInput() {
			print_in = false;
			SDL_FlushEvent(SDL_TEXTEDITING);
			SDL_FlushEvent(SDL_TEXTINPUT);
		}
		void SetFunc(int num) {
			if (num != func)slidingbar.clearmsg();
			func = num;
		}
	}charconer;
	std::mutex Lock;

	void print_portion(SDL_Renderer* rend, SDL_Texture* tex, SDL_Rect texrect, int alpha = 255);

	void SetSlidingbar(int allH);
	int GetCharsSize(int num);
	int GetCharsSize_Gamenum(int num);
	void TestChatGamenumMask(int num);
	void SetPrintNum(int& num);
	int GetPrintTopY();
	void TestDrawallChatnumMask(int& mask, int& value);

	void FlashChats(SDL_Renderer* rend);

	void TestRBPInChatmsg(RBP rbp, int mod);
public:
	void SetChatMsg(SDL_Renderer* rend);
	
	//检测聊天框功能按钮
	void TestCharbarFuncs(SDL_Renderer* rend, RBP rbp, int wheel = 0);
	//绘制聊天框
	void DrawChats(SDL_Renderer* rend);
	//将聊天内容添加到数组中(玩家聊天输入与消息提示输入)
	RBP TestRBPInString(string str);
	void GetChars();
	void PushChar(string str, int mod = 1, int frimask = 0, RBP rbp = {});
	//跳转游戏画面到事件发生位置
	void JumpToPlace(int num);

	bool TestCharbarOpen();
	bool TestCharbarInput();

	vector<RBP>GetToPlaces();

	void DestroyChatMsgs();

	void SaveChats(ofstream& ofs);
	void LoadChats(ifstream& ifs);

};