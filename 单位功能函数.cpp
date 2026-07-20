#pragma once
#include"全局链接器.h"

//建筑集
Build 建筑集[9] = { { "主城",{},50,50,0,1,-3,1,3,0,0,0,0},
	{ "民房",{},20,20,0,1,-5,1,2,0,0,0,0},
	{ "农田",{},15,15,0,1,1,1,2,60,0,0,0},
	{ "木匠坊",{},20,20,0,1,1,1,2,-3,10,0,-2} ,
	{ "采石场",{},25,25,0,1,1,1,2,-3,0,10,-2} ,
	{ "捕鱼坊",{},20,20,0,1,1,1,2,8,0,0,10},
	{ "兵营",{},30,30,0,2,1,1,4,0,-8,-5,-10},
	{ "军械坊",{},30,30,0,2,1,1,4,0,-8,-5,-10},
	{ "哨塔",{},30,30,5,2,1,1,3,-10,-8,-5,-10}
};//目前已改了民房和主城
//单位集
Army 单位集[10] = { { "民兵",{},10,10,1,4,4,1,1,2,-2,0,0,-4 },
	{ "士兵",{},15,15,2,5,4,1,1,3,-4,0,0,-6 },
	{ "骑兵",{},20,20,2,6,6,1,1,4,-6,0,0,-8 },
	{ "弓兵",{},12,12,1,5,4,1,2,3,-4,0,0,-6 },
	{ "工程队",{},24,24,1,0,4,3,0,3,-6,0,0,-6 },
	{ "攻城椎",{},30,30,3,8,4,4,1,4,-6,-5,0,-10 },
	{ "攻城投石车",{},25,25,2,10,4,4,3,4,-8,-5,-3,-12 },
	{ "平民",{},5,5,0,3,4,1,1,0,-2,0,0,3 },
	{ "主城工程队",{},0,0,0,0,4,0,1,0,0,0,0,0},
	{ "民房工程队",{},0,0,0,0,4,0,1,0,0,0,0,0}
};
//枚举集
enum State {//状态
	待命,
	建造,
	升级,
	维修,
	训练,
	收起,
	拆除,
	部署,
	征兵,
	招工,
	攻击,
	移动,
	采集,
	赴工,
	赴职,
	赴击,
	工作,
	赴役,
	服役,
	回家,
	休息,
	寻址,
	会和,
	搬家,
	赴址,
	建造民房,
	建造主城,
	遣散,
	施工,
	驻守,
	驻扎,
	探索,
	逃跑
}STATUS;
//单位权重
float 单位价值集[23] = { 6,3,2.5,2.5 ,2.5 ,2.5 ,3.6,3.6,4.8,3,4.8,3.6,2.5,1,2,2.7,1.8,2.4,5,4.3,0.4,3,3 };

Resource 生产消耗集[18] = {
	//{-15,-5,-5,0},
	{0,0,0,0},
	{-5,-5,0,-5},
	{-5,0,0,-5},
	{-5,-5,0,-5},
	{-5,-5,-3,-5},
	{-5,-5,-1,-5},

	{-5,-5,-5,-5},
	{-5,-5,-5,-5},
	{-5,-5,-5,-5},

	{-5,0,0,-5},
	{-7,0,0,-7},
	{-10,0,0,-10},
	{-8,0,0,-7},
	{-15,0,0,-5},
	{-15,-5,-2,-5},
	{-15,-5,-5,-5},

	{-3,-6,-6,-3},//升级耗材
	{-2,-10,-5,-3}//维修耗材
};

//单位基类
bool UNIT::chargeFri(vector<vector<MAP>>& m, RBP rbp) {
	MAPLOCK_GUARD;
	int num = m[rbp.y][rbp.x].fri;
	if ((num < 0 && unit.类功能.fri>0) || (num > 0 && unit.类功能.fri < 0))return true;
	else return false;
}
string UNIT::getAllWhattodo() {
	ChargeWhattodo();
	string str = "";
	for (int i = 0; i < unit.类功能.whattodo.size(); ++i) {
		str = str + " " + unit.类功能.whattodo[i];
	}
	if (str.empty())str = "待命";
	return str;
}
string UNIT::getnameStringOfBuilding(int num) {
	if (num == 1)return "主城";
	else if (num == 2)return "民房";
	else if (num == 3)return "农田";
	else if (num == 4)return "木匠坊";
	else if (num == 5)return "采石场";
	else if (num == 6)return "捕鱼坊";
	else if (num == 7)return "兵营";
	else if (num == 8)return "军械坊";
	else if (num == 9)return "哨塔";
}
string UNIT::getnameStringOfArmy(int num) {
	if (num == 1)return "民兵";
	else if (num == 2)return "士兵";
	else if (num == 3)return "骑兵";
	else if (num == 4)return "弓兵";
	else if (num == 5)return "工程队";
	else if (num == 6)return "攻城椎";
	else if (num == 7)return "攻城投石车";
	else if (num == 8)return "平民";
	else if (num == 9)return "主城工程队";
	else if (num == 10)return "民房工程队";
}
int UNIT::getnamesize(string str) {
	return str.size();
}
string UNIT::GetSimpleName(string name) {
	string str = name;
	bool test = false;
	for (int i = str.size() - 1; i >= 0; --i) {
		if (!test) {
			if (str[i] == '_') {
				test = true;
				str.erase(str.begin() + i);
			}
		}
		else {
			if (str[i] == '_') {
				str.erase(str.begin() + i);
				break;
			}
			str.erase(str.begin() + i);
		}
	}
	return str;
}
string UNIT::GetShortName(string name) {
	string str = name;
	bool test = false;
	int mask = 0;
	for (int i = str.size() - 1; i >= 0; --i) {
		if (!test) {
			if (str[i] == '_') test = true;
		}
		else {
			if (str[i] == '_') break;
			if (mask < 4)mask++;
			else str.erase(str.begin() + i);
		}
	}
	return str;
}

void UNIT::print_portion(SDL_Renderer* rend, SDL_Texture* tex, SDL_Rect texrect, int top, int down) {
	if (texrect.y + texrect.h<top || texrect.y>down)return;
	if (texrect.y < top) {
		int w = 0, h = 0;
		SDL_QueryTexture(tex, NULL, NULL, &w, &h);
		SDL_Rect rects = { 0,top - texrect.y,w,h * (texrect.y + texrect.h - top) / texrect.h };
		SDL_Rect rectt = { texrect.x,top, texrect.w,texrect.y + texrect.h - top };
		Drawpng(rend, tex, rects, rectt);
	}
	else if (texrect.y + texrect.h > down) {
		int w = 0, h = 0;
		SDL_QueryTexture(tex, NULL, NULL, &w, &h);
		SDL_Rect rects = { 0,0,w,h * (down - texrect.y) / texrect.h };
		SDL_Rect rectt = { texrect.x,texrect.y, texrect.w,down - texrect.y };
		Drawpng(rend, tex, rects, rectt);
	}
	else Drawpng(rend, tex, texrect);
}

UNIT::UNIT(vector<vector<MAP>>& m, RBP rbp, int unitnum, int unitclass, int fri, string kind) {
	unit.unit_num = unitnum;
	unit_am.unitnum = unitnum;
	unit.等级 = unitclass;
	unit.坐标 = rbp;
	unit.类功能.fri = fri;
	unit.类功能.kind = kind;
	m[rbp.y][rbp.x].fri = fri;
	if (kind == "建筑") {
		m[rbp.y][rbp.x].build_num = unitnum;
		unit_am.kind = 1;
	}
	else if (kind == "单位") {
		m[rbp.y][rbp.x].army_num = unitnum;
		unit_am.kind = 2;
	}
}
//初始化，刷新和绘制简略信息
void UNIT::SetDrawSimpleMsg(SDL_Renderer* rend) {
	string name = {};
	if (unit.类功能.fri == sets.returnSelfmask())name = GetSimpleName(unit.name);
	else {
		if (unit.类功能.kind == "单位")name = getnameStringOfArmy(unit.unit_num);
		else if (unit.类功能.kind == "建筑")name = getnameStringOfBuilding(unit.unit_num);
	}
	msgs.Tests.name = name;
	vector<string>strs = {
		name + u8" 攻击" + to_string(unit.攻击) + u8" 防御" + to_string(unit.防御),
		u8"血量 " + to_string(unit.血量) + u8"/" + to_string(unit.上限血量),
		u8"食物 " + (string)(unit.产耗.食物 > 0 ? u8"+" : u8"") + to_string(unit.产耗.食物) +
		u8" 木材 " + (string)(unit.产耗.木材 > 0 ? u8"+" : u8"") + to_string(unit.产耗.木材),
		u8"石材 " + (string)(unit.产耗.石材 > 0 ? u8"+" : u8"") + to_string(unit.产耗.石材) +
		u8" 贝壳 " + (string)(unit.产耗.贝壳 > 0 ? u8"+" : u8"") + to_string(unit.产耗.贝壳)
	};
	for (int i = 0; i < strs.size(); ++i) {
		if (strs[i].empty())continue;
		SDL_Texture* text = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
		msgs.simpletexts.emplace_back(text);
	}
}
void UNIT::TestDrawMsg(SDL_Renderer* rend, int mod) {
	if (msgs.Tests.攻击 != unit.攻击 || msgs.Tests.防御 != unit.防御) {
		msgs.Tests.攻击 = unit.攻击;
		msgs.Tests.防御 = unit.防御;
		SDL_DestroyTexture(msgs.simpletexts[0]);
		msgs.simpletexts[0] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &msgs.simpletexts[0], msgs.Tests.name + u8" 攻击" + to_string(unit.攻击) + u8" 防御" + to_string(unit.防御));

		if (msgs.texts.size() >= 5) {
			SDL_DestroyTexture(msgs.texts[4]);
			msgs.texts[4] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[4], u8"攻击 " + to_string(unit.攻击) + u8" 攻击距离 " + to_string(unit.攻击距离) + u8" 防御 " + to_string(unit.防御)); 
		}
	}
	if (msgs.Tests.血量 != unit.血量 || msgs.Tests.上限血量 != unit.上限血量) {
		msgs.Tests.血量 = unit.血量;
		msgs.Tests.上限血量 = unit.上限血量;
		SDL_DestroyTexture(msgs.simpletexts[1]);
		msgs.simpletexts[1] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &msgs.simpletexts[1], u8"血量 " + to_string(unit.血量) + u8"/" + to_string(unit.上限血量));

		if (msgs.texts.size() >= 4) {
			SDL_DestroyTexture(msgs.texts[3]);
			msgs.texts[3] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[3], u8"血量 " + to_string(unit.血量) + u8"/" + to_string(unit.上限血量));
		}
	}
	if (msgs.Tests.食物 != unit.产耗.食物 || msgs.Tests.木材 != unit.产耗.木材) {
		msgs.Tests.食物 = unit.产耗.食物;
		msgs.Tests.木材 = unit.产耗.木材;
		SDL_DestroyTexture(msgs.simpletexts[2]);
		msgs.simpletexts[2] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &msgs.simpletexts[2],
			u8"食物 " + (string)(unit.产耗.食物 > 0 ? u8"+" : u8"") + to_string(unit.产耗.食物) +
			u8" 木材 " + (string)(unit.产耗.木材 > 0 ? u8"+" : u8"") + to_string(unit.产耗.木材));

		if (msgs.texts.size() >= 7) {
			SDL_DestroyTexture(msgs.texts[6]);
			msgs.texts[6] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[6],
				u8"产耗 食物 " + ((unit.产耗.食物 >= 0 ? u8"+" : u8"") + to_string(unit.产耗.食物)) +
				u8" 木材 " + ((unit.产耗.木材 >= 0 ? u8"+" : u8"") + to_string(unit.产耗.木材)));
		}
	}
	if (msgs.Tests.石材 != unit.产耗.石材 || msgs.Tests.贝壳 != unit.产耗.贝壳) {
		msgs.Tests.石材 = unit.产耗.石材;
		msgs.Tests.贝壳 = unit.产耗.贝壳;
		SDL_DestroyTexture(msgs.simpletexts[3]);
		msgs.simpletexts[3] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &msgs.simpletexts[3],
			u8"石材 " + (string)(unit.产耗.石材 > 0 ? u8"+" : u8"") + to_string(unit.产耗.石材) +
			u8" 贝壳 " + (string)(unit.产耗.贝壳 > 0 ? u8"+" : u8"") + to_string(unit.产耗.贝壳));

		if (msgs.texts.size() >= 8) {
			SDL_DestroyTexture(msgs.texts[7]);
			msgs.texts[7] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[7],
				u8"     石材 " + ((unit.产耗.石材 >= 0 ? u8"+" : u8"") + to_string(unit.产耗.石材)) +
				u8" 贝壳 " + ((unit.产耗.贝壳 >= 0 ? u8"+" : u8"") + to_string(unit.产耗.贝壳)));
		}
	}
	if (mod) {
		if (!equalRBP(msgs.Tests.place, unit.坐标)) {
			msgs.Tests.place = unit.坐标;
			SDL_DestroyTexture(msgs.texts[1]);
			msgs.texts[1] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[1], u8"坐标 （" + to_string(unit.坐标.x + 1) + u8"," + to_string(unit.坐标.y + 1) + u8"）" + u8" 阵营 " + to_string(unit.类功能.fri));
		}
		if (unit.类功能.kind == "建筑" && msgs.Tests.等级 != unit.等级) {
			msgs.Tests.等级 = unit.等级;
			SDL_DestroyTexture(msgs.texts[2]);
			msgs.texts[2] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[2], u8"等级 " + to_string(unit.等级));
		}
		if (msgs.Tests.人力 != unit.人力) {
			msgs.Tests.人力 = unit.人力;
			SDL_DestroyTexture(msgs.texts[5]);
			msgs.texts[5] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[5], u8"人力 " + to_string(abs(unit.人力)) + u8"/" + to_string(abs(unit.上限人力)));
		}
		if (msgs.Tests.state != getAllWhattodo()) {
			msgs.Tests.state = getAllWhattodo();
			SDL_DestroyTexture(msgs.texts[8]);
			msgs.texts[8] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[8], u8"状态:" + getAllWhattodo());
		}
	}
}
void UNIT::DrawSimpleMsg(SDL_Renderer* rend, SDL_Rect rec, int top, int down) {
	if (msgs.simpletexts.empty())SetDrawSimpleMsg(rend);
	TestDrawMsg(rend);
	SDL_Rect rect = rec;
	rect.x += OSIZE / 20;
	rect.y += OSIZE / 10;
	for (int i = 0; i < msgs.simpletexts.size(); ++i) {
		if (rect.y + OSIZE / 5 <= top || rect.y >= down) {
			rect.y += OSIZE / 5;
			continue;
		}
		SDL_QueryTexture(msgs.simpletexts[i], NULL, NULL, &rect.w, &rect.h);
		print_portion(rend, msgs.simpletexts[i], rect, top, down);
		if (i == 1) {
			SDL_Rect r = rect;
			r.x += rect.w + OSIZE / 10;
			if (r.y < top && r.y + OSIZE / 5 > top) {
				r.h = r.y + OSIZE / 5 - top;
				r.y = top;
			}
			else if (r.y + OSIZE / 5 > down && r.y < down)r.h = down - r.y;
			int num = unit.血量 * 100 / unit.上限血量;
			r.w = (3 * OSIZE - OSIZE / 4 - OSIZE / 5 - r.x) * unit.血量 / unit.上限血量;
			Drawrect(rend, r, { 255,255,255,255 }, true);
			if (num > 75) Drawrect(rend, r, { 32,255,32,255 }, false);
			else if (num > 25)Drawrect(rend, r, { 255,255,32,255 }, false);
			else Drawrect(rend, r, { 255,32,32,255 }, false);
		}
		rect.y += OSIZE / 5;
	}
}
//初始化刷新与绘制基础数值与详细信息
void UNIT::SetDrawBasicMsg(SDL_Renderer* rend) {
	vector<string> strs = { GetShortName(unit.name),
		u8"坐标 （" + to_string(unit.坐标.x + 1) + u8"," + to_string(unit.坐标.y + 1) + u8"）" + u8" 阵营 " + to_string(unit.类功能.fri),
		u8"等级 " + to_string(unit.等级),
		u8"血量 " + to_string(unit.血量) + u8"/" + to_string(unit.上限血量),
		u8"攻击 " + to_string(unit.攻击) + u8" 攻击距离 " + to_string(unit.攻击距离) + u8" 防御 " + to_string(unit.防御),
		u8"人力 " + to_string(abs(unit.人力)) + u8"/" + to_string(abs(unit.上限人力)),
		u8"产耗 食物 " + ((unit.产耗.食物 >= 0 ? u8"+" : u8"") + to_string(unit.产耗.食物)) + u8" 木材 " + ((unit.产耗.木材 >= 0 ? u8"+" : u8"") + to_string(unit.产耗.木材)),
		u8"     石材 " + ((unit.产耗.石材 >= 0 ? u8"+" : u8"") + to_string(unit.产耗.石材)) + u8" 贝壳 " + ((unit.产耗.贝壳 >= 0 ? u8"+" : u8"") + to_string(unit.产耗.贝壳)),
		u8"状态:" + getAllWhattodo() };
	for (int i = 0; i < strs.size(); ++i) {
		if (strs[i].empty())continue;
		SDL_Texture* text = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
		msgs.texts.emplace_back(text);
	}
}
void UNIT::DrawBasicMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down) {
	if (msgs.texts.empty())SetDrawBasicMsg(rend);
	TestDrawMsg(rend, 1);
	rec.y += OSIZE / 10;
	for (int i = 0; i < msgs.texts.size(); ++i) {
		if (rec.y + OSIZE / 5 <= top || rec.y >= down) {
			rec.y += OSIZE / 5;
			continue;
		}
		SDL_QueryTexture(msgs.texts[i], NULL, NULL, &rec.w, &rec.h);
		print_portion(rend, msgs.texts[i], rec, top, down);
		if (i == 3) {
			SDL_Rect r = rec;
			r.x += rec.w + OSIZE / 10;
			if (r.y < top && r.y + OSIZE / 5 > top) {
				r.h = r.y + OSIZE / 5 - top;
				r.y = top;
			}
			else if (r.y + OSIZE / 5 > down && r.y < down)r.h = down - r.y;
			int num = unit.血量 * 100 / unit.上限血量;
			r.w = (3 * OSIZE - OSIZE / 4 - OSIZE / 5 - r.x) * unit.血量 / unit.上限血量;
			Drawrect(rend, r, { 255,255,255,255 }, true);
			if (num > 75) Drawrect(rend, r, { 32,255,32,255 }, false);
			else if (num > 25)Drawrect(rend, r, { 255,255,32,255 }, false);
			else Drawrect(rend, r, { 255,32,32,255 }, false);
		}
		rec.y += OSIZE / 5;
	}
	rec.y += OSIZE / 10;
	if (rec.y > top && rec.y < down) Drawline(rend, 2, { rec.x - OSIZE / 10,rec.y,0 }, { rec.x - OSIZE / 10 + 3 * OSIZE - OSIZE / 4,rec.y ,0 }, { 110,110,110,255 });
	rec.y += OSIZE / 10;
}
void UNIT::DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	rec.x += OSIZE / 20;
	DrawBasicMsg(rend, rec, top, down);
	if (msgs.funcs.empty())PushButtons(rend);
	for (int i = 0; i < msgs.funcs.size(); ++i) {
		if (msgs.funcs[i].texts.empty())msgs.funcs[i].Flash(rend, sets.returnfont_O5());
		if (msgs.funcs[i].buttons[0].func == -1) {
			for (int n = 0; n < msgs.funcs[i].buttons.size(); ++n) {
				if (msgs.funcs[i].buttons[n].HightLight)print_portion(rend, img_more_button[14], msgs.funcs[i].buttons[n].rect, top, down);
				else print_portion(rend, img_more_button[13], msgs.funcs[i].buttons[n].rect, top, down);
				SDL_Rect rect = msgs.funcs[i].buttons[n].rect;
				int w = 0, h = 0;
				SDL_QueryTexture(msgs.funcs[i].texts[n], NULL, NULL, &w, &h);
				rect.x += (rect.w - w) / 2;
				rect.y += (rect.h - h) / 2;
				rect.w = w; rect.h = h;
				print_portion(rend, msgs.funcs[i].texts[n], rect, top, down);
			}
		}
		else {
			for (int n = 0; n < msgs.funcs[i].buttons.size(); ++n) {
				if (msgs.funcs[i].buttons[n].HightLight)print_portion(rend, img_more_button[4], msgs.funcs[i].buttons[n].rect, top, down);
				else print_portion(rend, img_more_button[3], msgs.funcs[i].buttons[n].rect, top, down);
				msgs.funcs[i].buttons[n].rect.x = rec.x + OSIZE * n;
				msgs.funcs[i].buttons[n].rect.y = rec.y;
				SDL_Rect rect = msgs.funcs[i].buttons[n].rect;
				int w = 0, h = 0;
				SDL_QueryTexture(msgs.funcs[i].texts[n], NULL, NULL, &w, &h);
				rect.x += (rect.w - w) / 2;
				rect.y += (rect.h - h) / 2;
				rect.w = w; rect.h = h;
				print_portion(rend, msgs.funcs[i].texts[n], rect, top, down);
			}
			rec.y += msgs.funcs[i].buttons[0].rect.h;
		}
	}
}
//绘制攻击信息
void UNIT::SetDrawAttackMsg(SDL_Renderer* rend) {
	if (!FindStation("攻击") || unit.类功能.enemy_rbp.empty())return;
	vector<string>strs = { u8"单位正在作战..." };
	string str = u8"攻击区块 ";
	for (int i = 0; i < unit.类功能.enemy_rbp.size(); ++i) {
		RBP rbp = unit.类功能.enemy_rbp[i];
		str += u8"(" + to_string(rbp.x + 1) + u8"," + to_string(rbp.y + 1) + u8") ";
		if (i + 1 % 3 == 2) {
			strs.emplace_back(str);
			str = u8"    ";
		}
	}
	for (int i = 0; i < strs.size(); ++i) {
		if (strs[i].empty())continue;
		SDL_Texture* text = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
		attackmsg.attacktexts.emplace_back(text);
	}
	attackmsg.attackmsg.rbps = unit.类功能.enemy_rbp;
}
void UNIT::TestDrawAttackMsg(SDL_Renderer* rend) {
	if (!FindStation("攻击") || unit.类功能.enemy_rbp.empty())return;
	if (attackmsg.attackmsg.rbps.size() != unit.类功能.enemy_rbp.size()) {
		DestroyAttackMsgRes();
		SetDrawAttackMsg(rend);
	}
	else {
		bool is = true;
		for (int i = 0; i < attackmsg.attackmsg.rbps.size(); ++i)if (!equalRBP(attackmsg.attackmsg.rbps[i], unit.类功能.enemy_rbp[i])) { is = false; break; }
		if (!is) {
			DestroyAttackMsgRes();
			SetDrawAttackMsg(rend);
		}
	}
}
void UNIT::DrawAttackMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down) {
	if (!FindStation("攻击") || unit.类功能.enemy_rbp.empty()) { DestroyAttackMsgRes(); return; }
	if (attackmsg.attacktexts.empty())SetDrawAttackMsg(rend);
	else TestDrawAttackMsg(rend);
	rec.y += OSIZE / 10;
	for (int n = 0; n < attackmsg.attacktexts.size(); ++n) {
		if (rec.y + OSIZE / 5 < top || rec.y > down) {
			rec.y += OSIZE / 5;
			continue;
		}
		SDL_Rect rect = rec;
		SDL_QueryTexture(attackmsg.attacktexts[n], NULL, NULL, &rect.w, &rect.h);
		print_portion(rend, attackmsg.attacktexts[n], rect, top, down);
		rec.y += rect.h;
	}
	rec.y += OSIZE / 10;
	if (rec.y > top && rec.y < down)Drawline(rend, 2, { 0,rec.y,0 }, { 3 * OSIZE - OSIZE / 4,rec.y,0 }, { 0,0,0,255 });
	rec.y += OSIZE / 10;

}
void UNIT::DestroyAttackMsgRes() {
	for (int i = 0; i < attackmsg.attacktexts.size(); ++i)if (attackmsg.attacktexts[i])SDL_DestroyTexture(attackmsg.attacktexts[i]);
	attackmsg = {};
	for (int i = 0; i < attackmsg.Drawattackvalue.size(); ++i)if (attackmsg.Drawattackvalue[i].text)SDL_DestroyTexture(attackmsg.Drawattackvalue[i].text);
	attackmsg.Drawattackvalue = {};
}
//初始化按钮
void UNIT::PushButtons(SDL_Renderer* rend) {
	statemsg sm;
	vector<string>strs = { u8"返回" };
	sm.textstrs = strs;
	sm.push({ 3 * OSIZE - OSIZE / 4 - OSIZE / 2,3 * OSIZE,OSIZE / 2,OSIZE / 4 }, -1, 0);
	msgs.funcs.emplace_back(sm);
	vector<vector<string>>strst = {};
	if (unit.类功能.kind == "建筑") {
		if (unit.unit_num == 1) strst = { {u8"平民列表",u8"全部召回"},{u8"建造建筑"},{u8"训练单位",u8"集结点"},{u8"维修"},{u8"升级"},{u8"收起"} };
		else if (unit.unit_num == 2) strst = { {u8"平民列表",u8"全部召回"},{u8"维修"},{u8"升级"},{u8"收起"},{u8"拆除"} };
		else if (unit.unit_num == 3) strst = { {u8"员工列表"},{u8"维修"},{u8"拆除"} };
		else if (unit.unit_num == 4 || unit.unit_num == 5 || unit.unit_num == 6) strst = { {u8"员工列表"},{u8"维修"},{u8"升级"},{u8"拆除"} };
		else if (unit.unit_num == 7 || unit.unit_num == 8) strst = { {u8"驻防列表"},{u8"训练单位",u8"集结点"},{u8"维修"},{u8"升级"},{u8"拆除"} };
		else if (unit.unit_num == 9) strst = { {u8"驻防列表"},{u8"维修"},{u8"升级"},{u8"拆除"} };
	}
	else if (unit.类功能.kind == "单位") {
		if (unit.unit_num == 1) strst = { {u8"移动"},{ u8"探索" },{u8"攻击"},{u8"驻守"},{u8"遣散"} };
		else if (unit.unit_num == 2 || unit.unit_num == 3 || unit.unit_num == 4 || unit.unit_num == 6 || unit.unit_num == 7) strst = { {u8"移动"},{ u8"攻击" },{u8"驻守"},{u8"遣散"} };
		else if (unit.unit_num == 5) strst = { {u8"移动"},{u8"施工"},{u8"遣散"} };
		else if (unit.unit_num == 8) strst = { {u8"移动"},{ u8"攻击" },{u8"驻守"},{u8"采集"} };
		else if (unit.unit_num == 9) strst = { {u8"移动"},{ u8"攻击" },{u8"驻守"},{u8"建造主城"} };
		else if (unit.unit_num == 10) strst = { {u8"移动"},{ u8"攻击" },{u8"驻守"},{u8"建造民房"} };
	}
	for (int i = 0; i < strst.size(); ++i) {
		statemsg sm;
		sm.textstrs = strst[i];
		for (int n = 0; n < strst[i].size(); ++n) sm.push({ OSIZE * n,0,OSIZE,OSIZE / 3 }, i + 1, 0);
		msgs.funcs.emplace_back(sm);
	}
}
//检测按钮
int UNIT::TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect) {
	if (rbp.x > 3 * OSIZE)return 0;
	if (rbp.num == 1) {
		for (int i = 0; i < msgs.funcs.size(); ++i) {
			for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
				if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect)) {
					if (msgs.funcs[i].buttons[j].func == -1)return 1;
				}
			}
		}
	}
	else if (rbp.num == 2) {
		for (int i = 0; i < msgs.funcs.size(); ++i) {
			for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
				msgs.funcs[i].buttons[j].HightLight = false;
				if (msgs.funcs[i].buttons[j].open)msgs.funcs[i].buttons[j].HightLight = true;
				if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect))msgs.funcs[i].buttons[j].HightLight = true;
			}
		}
	}
	return 0;
}
//释放信息资源
void UNIT::DestroyMsgRes() {
	for (int i = 0; i < msgs.simpletexts.size(); ++i)if (msgs.simpletexts[i])SDL_DestroyTexture(msgs.simpletexts[i]);
	for (int i = 0; i < msgs.texts.size(); ++i)if (msgs.texts[i])SDL_DestroyTexture(msgs.texts[i]);
	for (int i = 0; i < msgs.funcs.size(); ++i)
		for (int n = 0; n < msgs.funcs[i].texts.size(); ++n) if (msgs.funcs[i].texts[n])SDL_DestroyTexture(msgs.funcs[i].texts[n]);
	msgs = {};
	for (int i = 0; i < attackmsg.attacktexts.size(); ++i)if (attackmsg.attacktexts[i])SDL_DestroyTexture(attackmsg.attacktexts[i]);
}
void UNIT::ClearMapMsg(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (Test_kind() == 2) {
		if (Test_mask() < 7) {
			MAPLOCK_GUARD;
			m[unit.坐标.y][unit.坐标.x].build_num = 0;
			if (m[unit.坐标.y][unit.坐标.x].army_num)return;
			m[unit.坐标.y][unit.坐标.x].fri = 0;
			if (!sets.testCampTrue(sets.returnSelfmask(), unit.类功能.fri))return;
			for (int i = unit.坐标.y - 4; i <= unit.坐标.y + 4 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
				if (i < 0)continue;
				for (int j = unit.坐标.x - 4; j <= unit.坐标.x + 4 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
					if (j < 0)continue;
					m[i][j].restriOfb2 = 0;
					m[i][j].restriOfbother = 0;
				}
			}
		}
		else if (Test_mask() == 7 || Test_mask() == 8) {
			MAPLOCK_GUARD;
			m[unit.坐标.y][unit.坐标.x].build_num = 0;
			if (m[unit.坐标.y][unit.坐标.x].army_num)return;
			m[unit.坐标.y][unit.坐标.x].fri = 0;
			if (!sets.testCampTrue(sets.returnSelfmask(), unit.类功能.fri))return;
			for (int i = unit.坐标.y - 4; i <= unit.坐标.y + 4 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
				if (i < 0)continue;
				for (int j = unit.坐标.x - 4; j <= unit.坐标.x + 4 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
					if (j < 0)continue;
					m[i][j].restriOfb2 = 0;
					m[i][j].restriOfbother = 0;
				}
			}
		}
		else if (Test_mask() == 9) {
			MAPLOCK_GUARD;
			m[unit.坐标.y][unit.坐标.x].build_num = 0;
			if (m[unit.坐标.y][unit.坐标.x].army_num)return;
			m[unit.坐标.y][unit.坐标.x].fri = 0;
			if (!sets.testCampTrue(sets.returnSelfmask(), unit.类功能.fri))return;
			for (int i = unit.坐标.y - 4; i <= unit.坐标.y + 4 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
				if (i < 0)continue;
				for (int j = unit.坐标.x - 4; j <= unit.坐标.x + 4 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
					if (j < 0)continue;
					m[i][j].restriOfb2 = 0;
					m[i][j].restriOfbother = 0;
				}
			}
		}
	}
	else if (Test_kind() == 1) {
		MAPLOCK_GUARD;
		if (m[unit.坐标.y][unit.坐标.x].armyvalue > 0)m[unit.坐标.y][unit.坐标.x].armyvalue--;
		m[unit.坐标.y][unit.坐标.x].army_num = 0;
		if (m[unit.坐标.y][unit.坐标.x].armyvalue || m[unit.坐标.y][unit.坐标.x].build_num) return;
		m[unit.坐标.y][unit.坐标.x].fri = 0;
	}
}
void UNIT::ClearAction(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {}
void UNIT::ClearHumans(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {}
//快捷查找
int UNIT::Test_kind() {
	if (unit.类功能.kind == "单位")return 1;
	else if (unit.类功能.kind == "建筑")return 2;
	else return 0;
}
int UNIT::Test_mask() {
	return unit.unit_num;
}
bool UNIT::Test_rbp(RBP rbp) {
	if (equalRBP(rbp, unit.坐标))return true;
	return false;
}
bool UNIT::Test_name(string name) {
	if (name == unit.name)return true;
	return false;
}
bool UNIT::Test_fri(int other) {
	if (sets.testCampTrue(other, unit.类功能.fri))return true;
	else return false;
}
int UNIT::Test_teammask() { return -1; }
bool UNIT::Stop_do(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) { return true; }
int UNIT::Get_MoveValue() { return 0; }
bool UNIT::Get_ImpackMask() { return false; }
void UNIT::Set_ImpackMask() {}
string UNIT::returnHI() { return {}; }
//检测是否在详情页进行了游戏画面操作（快捷操作禁止判断）
bool UNIT::TestSecClick() {
	if (msgs.build || msgs.construction || msgs.move || msgs.setmass)return true;
	return false;
}
void UNIT::ClearSecs() {
	msgs.attack = false;
	msgs.build = 0;
	msgs.construction = false;
	msgs.move = false;
	msgs.setmass = false;
}
//绘制游戏画面上的相关操做
void UNIT::DrawDoStates(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	SDL_Rect rec = { sets.returnMapmsg().XD + (sets.returnURBP().x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (sets.returnURBP().y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE };
	if (msgs.build > 0) {
		if (msgs.build == 2) {
			for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
				for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
					MAPLOCK_GUARD;
					if (m[i][j].visit == 0)continue;
					if (m[i][j].restriOfb2 == 1) {
						SDL_Rect recs = { sets.returnMapmsg().XD + (j + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (i + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE };
						if (i - 1 >= 0 && m[i - 1][j].restriOfb2 == 0) Drawpng(rend, Restri[0], recs);
						if (i + 1 < sets.returnMapmsg().MAPSIZEY && m[i + 1][j].restriOfb2 == 0) Drawpng(rend, Restri[2], recs);
						if (j - 1 >= 0 && m[i][j - 1].restriOfb2 == 0) Drawpng(rend, Restri[1], recs);
						if (j + 1 < sets.returnMapmsg().MAPSIZEX && m[i][j + 1].restriOfb2 == 0) Drawpng(rend, Restri[3], recs);
					}
				}
			}
		}
		else {
			for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
				for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
					MAPLOCK_GUARD;
					if (m[i][j].visit == 0)continue;
					if (m[i][j].restriOfbother == 1) {
						SDL_Rect recs = { sets.returnMapmsg().XD + (j + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (i + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE };
						if (i - 1 >= 0 && m[i - 1][j].restriOfbother == 0) Drawpng(rend, Restri[0], recs);
						if (i + 1 < sets.returnMapmsg().MAPSIZEY && m[i + 1][j].restriOfbother == 0) Drawpng(rend, Restri[2], recs);
						if (j - 1 >= 0 && m[i][j - 1].restriOfbother == 0) Drawpng(rend, Restri[1], recs);
						if (j + 1 < sets.returnMapmsg().MAPSIZEX && m[i][j + 1].restriOfbother == 0) Drawpng(rend, Restri[3], recs);
					}
				}
			}
		}
		MAPLOCK_GUARD;
		if (m[sets.returnURBP().y][sets.returnURBP().x].visit == 1 && m[sets.returnURBP().y][sets.returnURBP().x].build_num == 0 && m[sets.returnURBP().y][sets.returnURBP().x].army_num == 0 &&
			!m[sets.returnURBP().y][sets.returnURBP().x].buildingmsg.downOfbuild &&
			((msgs.build == 2 || msgs.build == 3) && m[sets.returnURBP().y][sets.returnURBP().x].map_num == 1 ||
				msgs.build == 4 && m[sets.returnURBP().y][sets.returnURBP().x].map_num == 2 ||
				msgs.build == 5 && m[sets.returnURBP().y][sets.returnURBP().x].map_num == 3 && !m[sets.returnURBP().y][sets.returnURBP().x].mapmsg.D_Mountain && !m[sets.returnURBP().y][sets.returnURBP().x].mapmsg.R_Mountain ||
				msgs.build == 6 && m[sets.returnURBP().y][sets.returnURBP().x].map_num == 4 ||
				(msgs.build == 7 || msgs.build == 8 || msgs.build == 9) && (m[sets.returnURBP().y][sets.returnURBP().x].map_num == 1 || m[sets.returnURBP().y][sets.returnURBP().x].map_num == 5))) {
			if (msgs.build == 2 && m[sets.returnURBP().y][sets.returnURBP().x].restriOfb2 == 1 ||
				msgs.build != 2 && m[sets.returnURBP().y][sets.returnURBP().x].restriOfbother == 1) {
				Drawpng(rend, img_3, rec); Drawpng(rend, img_1, rec);
			}
			else { Drawpng(rend, img_4, rec); Drawpng(rend, img_1, rec); }
		}
		else { Drawpng(rend, img_4, rec); Drawpng(rend, img_1, rec); }
	}
	if (msgs.move || msgs.setmass || msgs.attack)
		Drawpng(rend, img_1, rec);
	if (msgs.construction) {
		bool del = false;
		MAPLOCK_GUARD;
		if (!m[sets.returnURBP().y][sets.returnURBP().x].vised)del = true;
		else {
			if (msgs.construction == 1) { if (m[sets.returnURBP().y][sets.returnURBP().x].map_num != 1 && m[sets.returnURBP().y][sets.returnURBP().x].map_num != 5)del = true; }
			else if (msgs.construction == 2) { if (m[sets.returnURBP().y][sets.returnURBP().x].map_num != 1)del = true; }
			else if (msgs.construction == 3) { if (m[sets.returnURBP().y][sets.returnURBP().x].map_num != 2)del = true; }
			else if (msgs.construction == 4) { if (m[sets.returnURBP().y][sets.returnURBP().x].map_num != 3 || m[sets.returnURBP().y][sets.returnURBP().x].price < priceOfmap[m[sets.returnURBP().y][sets.returnURBP().x].map_num - 1])del = true; }
			else if (msgs.construction == 5) { if (m[sets.returnURBP().y][sets.returnURBP().x].map_num != 4 || m[sets.returnURBP().y][sets.returnURBP().x].mapmsg.printbridge)del = true; }
		}
		if (del) { Drawpng(rend, img_4, rec); Drawpng(rend, img_1, rec); }
		else { Drawpng(rend, img_3, rec); Drawpng(rend, img_1, rec); }
	}
}
void UNIT::DrawWay(SDL_Renderer* rend) {}

void UNIT::ClearMoretodo() {
	unit.类功能.moretodo = {};
}
void UNIT::PushMoretodo(string str) {
	unit.类功能.moretodo.emplace_back(str);
}
void UNIT::PushEnemyRBP(RBP rbp) {
	unit.类功能.enemy_rbp.emplace_back(rbp);
}
void UNIT::SetMaskname(string str) {
	unit.other_id = str;
}
void UNIT::SetHouseMsg(string homeid, RBP houserbp) {}
//玩家操作
void UNIT::Goto(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP end, vector<shared_ptr<UNIT>>& units) {
	MAPLOCK_UNIQUE;
	if (m[end.y][end.x].map_num == 6 || m[end.y][end.x].map_num == 0) {
		if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
		return;
	}
	MAPUNLOCK;
	if (Test_kind() == 2) {
		if (Test_mask() == 1 || Test_mask() == 2) {
			for (int i = 0; i < units.size(); ++i) {
				if (units[i]->Test_kind() == 1 && units[i]->Test_rbp(unit.坐标) && units[i]->Test_mask() == 8 && units[i]->FindStation("休息")) {
					auto ping = dynamic_cast<平民*>(units[i].get());
					if (ping) {
						MAPLOCK_UNIQUE;
						if (m[end.y][end.x].fri) {
							if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri)) {
								if (m[end.y][end.x].army_num != 0) {
									MAPUNLOCK;
									return;
								}
								else if (m[end.y][end.x].build_num != 0) {
									if (ping->return_unit().类功能.fri != m[end.y][end.x].fri) {
										MAPUNLOCK;
										return;
									}
									else {
										for (int n = 0; n < units.size(); ++n) {
											if (units[n]->Test_rbp(end) && units[n]->Test_kind() == 2) {
												if (units[n]->return_unit().unit_num == 1 || units[n]->return_unit().unit_num == 2) {
													bool backhome = false;
													if (units[n]->return_unit().unit_num == 1) {
														auto pingt = dynamic_cast<主城*>(units[n].get());
														if (pingt != nullptr) {
															if (pingt->equalHunams(units) && pingt->FindStation("等待")) {
																MAPUNLOCK;
																if (ping->SetWay(m, lked, end, 0)) {
																	ping->AddStation("参军");
																	ping->SetMaskname(units[n]->return_unit().name);
																	pingt->sethumans();
																}
															}
															else {
																for (string str : pingt->returnlist()) {
																	if (ping->Test_name(str)) {
																		backhome = true;
																		break;
																	}
																}
																if (backhome) {
																	MAPUNLOCK; 
																	if (ping->SetWay(m, lked, end, 0))ping->AddStation("回家");
																}
																else {
																	MAPUNLOCK;
																	if (ping->SetWay(m, lked, end, 0)) {
																		ping->AddStation("移动");
																		ping->PushMoretodo("驻守");
																	}
																}
															}
														}
													}
													else if (units[n]->return_unit().unit_num == 2) {
														auto pingt = dynamic_cast<民房*>(units[n].get());
														if (pingt != nullptr) {
															for (string str : pingt->returnlist()) {
																if (ping->Test_name(str)) {
																	backhome = true;
																	break;
																}
															}
															if (backhome) {
																MAPUNLOCK; 
																if (ping->SetWay(m, lked, end, 0))ping->AddStation("回家");
															}
															else {
																MAPUNLOCK;
																if (ping->SetWay(m, lked, end, 0)) {
																	ping->AddStation("移动");
																	ping->PushMoretodo("驻守");
																}
															}
														}
													}
												}
												if (units[n]->return_unit().unit_num == 3 || units[n]->return_unit().unit_num == 4 ||
													units[n]->return_unit().unit_num == 5 || units[n]->return_unit().unit_num == 6) {
													if (units[n]->return_unit().人力 < units[n]->return_unit().上限人力) {
														ping->ClearMoretodo();
														MAPUNLOCK;
														if (ping->SetWay(m, lked, end, 0)) {
															ping->AddStation("赴职");
															ping->SetMaskname(units[n]->return_unit().name);
														}
													}
													else {
														MAPUNLOCK;
														if (ping->SetWay(m, lked, end, 0)) {
															ping->AddStation("移动");
															ping->PushMoretodo("驻守");
														}
													}
												}
												else if (units[n]->return_unit().unit_num == 7) {
													auto pingt = dynamic_cast<兵营*>(units[n].get());
													if (pingt != nullptr) {
														if (pingt->equalHunams(units) && pingt->FindStation("等待")) {
															MAPUNLOCK;
															if (ping->SetWay(m, lked, end, 0)) {
																ping->AddStation("参军");
																ping->SetMaskname(pingt->return_unit().name);
																pingt->sethumans();
															}
														}
														else if (pingt->chargeHunams()) {
															MAPUNLOCK;
															if (ping->SetWay(m, lked, end, 0)) {
																ping->AddStation("移动");
																ping->PushMoretodo("驻扎");
															}
														}
														else {
															MAPUNLOCK;
															if (ping->SetWay(m, lked, end, 0)) {
																ping->AddStation("移动");
																ping->PushMoretodo("驻守");
															}
														}
													}

												}
												else if (units[n]->return_unit().unit_num == 8) {
													auto pingt = dynamic_cast<军械厂*>(units[n].get());
													if (pingt != nullptr) {
														if (pingt->equalHunams(units) && pingt->FindStation("等待")) {
															MAPUNLOCK;
															if (ping->SetWay(m, lked, end, 0)) {
																ping->AddStation("参军");
																ping->SetMaskname(pingt->return_unit().name);
																pingt->sethumans();
															}
														}
														else if (pingt->chargeHunams()) {
															MAPUNLOCK;
															if (ping->SetWay(m, lked, end, 0)) {
																ping->AddStation("移动");
																ping->PushMoretodo("驻扎");
															}
														}
														else {
															MAPUNLOCK;
															if (ping->SetWay(m, lked, end, 0)) {
																ping->AddStation("移动");
																ping->PushMoretodo("驻守");
															}
														}
													}
												}
												else if (units[n]->return_unit().unit_num == 9) {
													auto pingt = dynamic_cast<哨塔*>(units[n].get());
													if (pingt != nullptr)
														if (pingt->chargeHunams()) {
															MAPUNLOCK;
															if (ping->SetWay(m, lked, end, 0)) {
																ping->AddStation("移动");
																ping->PushMoretodo("驻扎");
															}
														}
														else {
															MAPUNLOCK;
															if (ping->SetWay(m, lked, end, 0)) {
																ping->AddStation("移动");
																ping->PushMoretodo("驻守");
															}
														}
												}
												else {
													MAPUNLOCK;
													if (ping->SetWay(m, lked, end, 0)) {
														ping->AddStation("移动");
														ping->PushMoretodo("驻守");
													}
												}
											}
										}
									}
								}
							}
							else {
								ping->ClearMoretodo();
								MAPUNLOCK;
								if (ping->SetWay(m, lked, end, 1)) {
									ping->AddStation("赴击");
									ping->PushMoretodo("攻击");
									ping->PushEnemyRBP(end);
								}
								else {
									if (chargeNeighboringRBP(unit.坐标, end)) {
										ping->PushMoretodo("攻击");
										ping->PushEnemyRBP(end);
									}
								}
							}
						}
						else {
							ping->ClearMoretodo();
							if (m[end.y][end.x].buildingmsg.downOfbuild && m[end.y][end.x].buildingmsg.frimask == unit.类功能.fri) {
								if (m[end.y][end.x].buildingmsg.WorkerHas == false) {
									MAPUNLOCK;
									if (ping->SetWay(m, lked, end, 0)) {
										ping->AddStation("赴役");
										MAPLOCK_GUARD;
										m[end.y][end.x].buildingmsg.WorkerHas = true;
									}
								}
							}
							else {
								MAPUNLOCK;
								if (ping->SetWay(m, lked, end, 0)) ping->AddStation("赴工");
							}
						}
						if (!ping->FindStation("休息")) changeman(1);
						{ MAPUNLOCKED MAPUNLOCK; }
						break;
					}
				}
			}
		}
		else if (Test_mask() == 3 || Test_mask() == 4 || Test_mask() == 5 || Test_mask() == 6) {
			for (int i = 0; i < units.size(); ++i) {
				if (units[i]->Test_kind() == 1 && units[i]->Test_rbp(unit.坐标) && units[i]->Test_mask() == 8 && units[i]->FindStation("工作")) {
					auto ping = dynamic_cast<平民*>(units[i].get());
					if (ping) {
						MAPLOCK_UNIQUE;
						if (m[end.y][end.x].fri) {
							if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri)) {
								if (m[end.y][end.x].army_num != 0) {
									MAPUNLOCK;
									return;
								}
								else if (m[end.y][end.x].build_num != 0) {
									if (ping->return_unit().类功能.fri != m[end.y][end.x].fri) {
										MAPUNLOCK;
										return;
									}
									else {
										for (int n = 0; n < units.size(); ++n) {
											if (units[n]->Test_rbp(end) && units[n]->Test_kind() == 2) {
												if (units[n]->return_unit().unit_num == 1 || units[n]->return_unit().unit_num == 2) {
													bool backhome = false;
													if (units[n]->return_unit().unit_num == 1) {
														auto pingt = dynamic_cast<主城*>(units[n].get());
														if (pingt != nullptr) {
															if (pingt->equalHunams(units) && pingt->FindStation("等待")) {
																MAPUNLOCK;
																if (ping->SetWay(m, lked, end, 0)) {
																	ping->AddStation("参军");
																	ping->SetMaskname(units[n]->return_unit().name);
																	pingt->sethumans();
																}
															}
															else {
																for (string str : pingt->returnlist()) {
																	if (ping->Test_name(str)) {
																		backhome = true;
																		break;
																	}
																}
																if (backhome) {
																	MAPUNLOCK; 
																	if (ping->SetWay(m, lked, end, 0))ping->AddStation("回家");
																}
																else {
																	MAPUNLOCK;
																	if (ping->SetWay(m, lked, end, 0)) {
																		ping->AddStation("移动");
																		ping->PushMoretodo("驻守");
																	}
																}
															}
														}
													}
													else if (units[n]->return_unit().unit_num == 2) {
														auto pingt = dynamic_cast<民房*>(units[n].get());
														if (pingt != nullptr) {
															for (string str : pingt->returnlist()) {
																if (ping->Test_name(str)) {
																	backhome = true;
																	break;
																}
															}
															if (backhome) {
																MAPUNLOCK;
																if (ping->SetWay(m, lked, end, 0))ping->AddStation("回家");
															}
															else {
																MAPUNLOCK;
																if (ping->SetWay(m, lked, end, 0)) {
																	ping->AddStation("移动");
																	ping->PushMoretodo("驻守");
																}
															}
														}
													}
												}
												if (units[n]->return_unit().unit_num == 3 || units[n]->return_unit().unit_num == 4 ||
													units[n]->return_unit().unit_num == 5 || units[n]->return_unit().unit_num == 6) {
													if (units[n]->return_unit().人力 < units[n]->return_unit().上限人力) {
														ping->ClearMoretodo();
														MAPUNLOCK;
														if (ping->SetWay(m, lked, end, 0)) {
															ping->AddStation("赴职");
															ping->SetMaskname(units[n]->return_unit().name);
														}
													}
													else {
														MAPUNLOCK;
														if (ping->SetWay(m, lked, end, 0)) {
															ping->AddStation("移动");
															ping->PushMoretodo("驻守");
														}
													}
												}
												else if (units[n]->return_unit().unit_num == 7) {
													auto pingt = dynamic_cast<兵营*>(units[n].get());
													if (pingt != nullptr) {
														if (pingt->equalHunams(units) && pingt->FindStation("等待")) {
															MAPUNLOCK;
															if (ping->SetWay(m, lked, end, 0)) {
																ping->AddStation("参军");
																ping->SetMaskname(pingt->return_unit().name);
																pingt->sethumans();
															}
														}
														else if (pingt->chargeHunams()) {
															MAPUNLOCK;
															if (ping->SetWay(m, lked, end, 0)) {
																ping->AddStation("移动");
																ping->PushMoretodo("驻扎");
															}
														}
														else {
															MAPUNLOCK;
															if (ping->SetWay(m, lked, end, 0)) {
																ping->AddStation("移动");
																ping->PushMoretodo("驻守");
															}
														}
													}

												}
												else if (units[n]->return_unit().unit_num == 8) {
													auto pingt = dynamic_cast<军械厂*>(units[n].get());
													if (pingt != nullptr) {
														if (pingt->equalHunams(units) && pingt->FindStation("等待")) {
															MAPUNLOCK;
															if (ping->SetWay(m, lked, end, 0)) {
																ping->AddStation("参军");
																ping->SetMaskname(pingt->return_unit().name);
																pingt->sethumans();
															}
														}
														else if (pingt->chargeHunams()) {
															MAPUNLOCK;
															if (ping->SetWay(m, lked, end, 0)) {
																ping->AddStation("移动");
																ping->PushMoretodo("驻扎");
															}
														}
														else {
															MAPUNLOCK;
															if (ping->SetWay(m, lked, end, 0)) {
																ping->AddStation("移动");
																ping->PushMoretodo("驻守");
															}
														}
													}
												}
												else if (units[n]->return_unit().unit_num == 9) {
													auto pingt = dynamic_cast<哨塔*>(units[n].get());
													if (pingt != nullptr)
														if (pingt->chargeHunams()) {
															MAPUNLOCK;
															if (ping->SetWay(m, lked, end, 0)) {
																ping->AddStation("移动");
																ping->PushMoretodo("驻扎");
															}
														}
														else {
															MAPUNLOCK;
															if (ping->SetWay(m, lked, end, 0)) {
																ping->AddStation("移动");
																ping->PushMoretodo("驻守");
															}
														}
												}
												else {
													MAPUNLOCK;
													if (ping->SetWay(m, lked, end, 0)) {
														ping->AddStation("移动");
														ping->PushMoretodo("驻守");
													}
												}
											}
										}
									}
								}
							}
							else {
								ping->ClearMoretodo();
								MAPUNLOCK;
								if (ping->SetWay(m, lked, end, 1)) {
									ping->AddStation("赴击");
									ping->PushMoretodo("攻击");
									ping->PushEnemyRBP(end);
								}
								else {
									if (chargeNeighboringRBP(unit.坐标, end)) {
										ping->PushMoretodo("攻击");
										ping->PushEnemyRBP(end);
									}
								}
							}
						}
						else {
							ping->ClearMoretodo();
							if (m[end.y][end.x].buildingmsg.downOfbuild && m[end.y][end.x].buildingmsg.frimask == unit.类功能.fri) {
								if (m[end.y][end.x].buildingmsg.WorkerHas == false) {
									MAPUNLOCK;
									if (ping->SetWay(m, lked, end, 0)) {
										ping->AddStation("赴役");
										MAPLOCK_GUARD;
										m[end.y][end.x].buildingmsg.WorkerHas = true;
									}
								}
							}
							else {
								MAPUNLOCK;
								if (ping->SetWay(m, lked, end, 0)) ping->AddStation("赴工");
							}
						}
						if (!ping->FindStation("工作")) {
							changeman(-1);
							if (unit.人力 == 0) {
								DelStation("生产");
								AddStation("待命");
							}
						}
						break;
					}
				}
			}
		}
		else if (Test_mask() == 7 || Test_mask() == 8 || Test_mask() == 9) {
			for (int i = 0; i < units.size(); ++i) {
				if (units[i]->Test_kind() == 1 && units[i]->Test_rbp(unit.坐标)) {
					if (units[i]->FindStation("驻扎")) {
						if (units[i]->Test_mask() == 8) {
							auto ping = dynamic_cast<平民*>(units[i].get());
							if (ping) {
								MAPLOCK_UNIQUE;
								if (m[end.y][end.x].fri) {
									if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri)) {
										if (m[end.y][end.x].army_num != 0) {
											MAPUNLOCK;
											return;
										}
										else if (m[end.y][end.x].build_num != 0) {
											if (ping->return_unit().类功能.fri != m[end.y][end.x].fri) {
												MAPUNLOCK;
												return;
											}
											else {
												for (int n = 0; n < units.size(); ++n) {
													if (units[n]->Test_rbp(end) && units[n]->Test_kind() == 2) {
														if (units[n]->return_unit().unit_num == 1 || units[n]->return_unit().unit_num == 2) {
															bool backhome = false;
															if (units[n]->return_unit().unit_num == 1) {
																auto pingt = dynamic_cast<主城*>(units[n].get());
																if (pingt != nullptr) {
																	if (pingt->equalHunams(units) && pingt->FindStation("等待")) {
																		MAPUNLOCK;
																		if (ping->SetWay(m, lked, end, 0)) {
																			ping->AddStation("参军");
																			ping->SetMaskname(units[n]->return_unit().name);
																			pingt->sethumans();
																		}
																	}
																	else {
																		for (string str : pingt->returnlist()) {
																			if (ping->Test_name(str)) {
																				backhome = true;
																				break;
																			}
																		}
																		if (backhome) {
																			MAPUNLOCK; 
																			if (ping->SetWay(m, lked, end, 0))ping->AddStation("回家");
																		}
																		else {
																			MAPUNLOCK;
																			if (ping->SetWay(m, lked, end, 0)) {
																				ping->AddStation("移动");
																				ping->PushMoretodo("驻守");
																			}
																		}
																	}
																}
															}
															else if (units[n]->return_unit().unit_num == 2) {
																auto pingt = dynamic_cast<民房*>(units[n].get());
																if (pingt != nullptr) {
																	for (string str : pingt->returnlist()) {
																		if (ping->Test_name(str)) {
																			backhome = true;
																			break;
																		}
																	}
																	if (backhome) {
																		MAPUNLOCK; 
																		if (ping->SetWay(m, lked, end, 0))ping->AddStation("回家");
																	}
																	else {
																		MAPUNLOCK;
																		if (ping->SetWay(m, lked, end, 0)) {
																			ping->AddStation("移动");
																			ping->PushMoretodo("驻守");
																		}
																	}
																}
															}
														}
														if (units[n]->return_unit().unit_num == 3 || units[n]->return_unit().unit_num == 4 ||
															units[n]->return_unit().unit_num == 5 || units[n]->return_unit().unit_num == 6) {
															if (units[n]->return_unit().人力 < units[n]->return_unit().上限人力) {
																ping->ClearMoretodo();
																MAPUNLOCK;
																if (ping->SetWay(m, lked, end, 0)) {
																	ping->AddStation("赴职");
																	ping->SetMaskname(units[n]->return_unit().name);
																}
															}
															else {
																MAPUNLOCK;
																if (ping->SetWay(m, lked, end, 0)) {
																	ping->AddStation("移动");
																	ping->PushMoretodo("驻守");
																}
															}
														}
														else if (units[n]->return_unit().unit_num == 7) {
															auto pingt = dynamic_cast<兵营*>(units[n].get());
															if (pingt != nullptr) {
																if (pingt->equalHunams(units) && pingt->FindStation("等待")) {
																	MAPUNLOCK;
																	if (ping->SetWay(m, lked, end, 0)) {
																		ping->AddStation("参军");
																		ping->SetMaskname(pingt->return_unit().name);
																		pingt->sethumans();
																	}
																}
																else if (pingt->chargeHunams()) {
																	MAPUNLOCK;
																	if (ping->SetWay(m, lked, end, 0)) {
																		ping->AddStation("移动");
																		ping->PushMoretodo("驻扎");
																	}
																}
																else {
																	MAPUNLOCK;
																	if (ping->SetWay(m, lked, end, 0)) {
																		ping->AddStation("移动");
																		ping->PushMoretodo("驻守");
																	}
																}
															}

														}
														else if (units[n]->return_unit().unit_num == 8) {
															auto pingt = dynamic_cast<军械厂*>(units[n].get());
															if (pingt != nullptr) {
																if (pingt->equalHunams(units) && pingt->FindStation("等待")) {
																	MAPUNLOCK;
																	if (ping->SetWay(m, lked, end, 0)) {
																		ping->AddStation("参军");
																		ping->SetMaskname(pingt->return_unit().name);
																		pingt->sethumans();
																	}
																}
																else if (pingt->chargeHunams()) {
																	MAPUNLOCK;
																	if (ping->SetWay(m, lked, end, 0)) {
																		ping->AddStation("移动");
																		ping->PushMoretodo("驻扎");
																	}
																}
																else {
																	MAPUNLOCK;
																	if (ping->SetWay(m, lked, end, 0)) {
																		ping->AddStation("移动");
																		ping->PushMoretodo("驻守");
																	}
																}
															}
														}
														else if (units[n]->return_unit().unit_num == 9) {
															auto pingt = dynamic_cast<哨塔*>(units[n].get());
															if (pingt != nullptr)
																if (pingt->chargeHunams()) {
																	MAPUNLOCK;
																	if (ping->SetWay(m, lked, end, 0)) {
																		ping->AddStation("移动");
																		ping->PushMoretodo("驻扎");
																	}
																}
																else {
																	MAPUNLOCK;
																	if (ping->SetWay(m, lked, end, 0)) {
																		ping->AddStation("移动");
																		ping->PushMoretodo("驻守");
																	}
																}
														}
														else {
															MAPUNLOCK;
															if (ping->SetWay(m, lked, end, 0)) {
																ping->AddStation("移动");
																ping->PushMoretodo("驻守");
															}
														}
													}
												}
											}
										}
									}
									else {
										ping->ClearMoretodo();
										MAPUNLOCK;
										if (ping->SetWay(m, lked, end, 1)) {
											ping->AddStation("赴击");
											ping->PushMoretodo("攻击");
											ping->PushEnemyRBP(end);
										}
										else {
											if (chargeNeighboringRBP(unit.坐标, end)) {
												ping->PushMoretodo("攻击");
												ping->PushEnemyRBP(end);
											}
										}
									}
								}
								else {
									ping->ClearMoretodo();
									if (m[end.y][end.x].buildingmsg.downOfbuild && m[end.y][end.x].buildingmsg.frimask == unit.类功能.fri) {
										if (m[end.y][end.x].buildingmsg.WorkerHas == false) {
											MAPUNLOCK;
											if (ping->SetWay(m, lked, end, 0)) {
												ping->AddStation("赴役");
												MAPLOCK_GUARD;
												m[end.y][end.x].buildingmsg.WorkerHas = true;
											}
										}
									}
									else {
										MAPUNLOCK;
										if (ping->SetWay(m, lked, end, 0)) ping->AddStation("赴工");
									}
								}
								if (!ping->FindStation("驻扎")) ping->TidyingUp(m, units);
								break;
							}
						}
						else { units[i]->Goto(m, lked, end, units); }
					}
				}
			}
		}
	}
}
void UNIT::setbackhome(vector<vector<MAP>>& m, vector<vector<VRS>>& lked) {}
void UNIT::TidyingUp(vector<vector<MAP>>& m, vector<shared_ptr<UNIT>>& units) {}
//获取一个无单位坐标
RBP UNIT::GetEmptyRBP(vector<vector<MAP>>& m, vector<vector<VRS>>& lked) {
	vector<RBP>rbps = {};
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			MAPLOCK_GUARD;
			if (lked[i][j].visit && m[i][j].build_num == 0 && m[i][j].army_num == 0) {
				RBP r = { j,i,0 };
				rbps.emplace_back(r);
			}
		}
	}
	if (!rbps.empty()) {
		int num = rand() % rbps.size();
		return rbps[num];
	}
	else return {};
}
//模式1进入游戏建筑生成与分配平民
void UNIT::CreateCivilian(HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (Test_kind() == 2) {
		if (Test_mask() == 1 || Test_mask() == 2) {
			for (int i = 0; i < abs(unit.上限人力 - unit.人力); ++i) {
				Army a = 单位集[7];
				a.坐标 = unit.坐标;
				units.emplace_back(make_shared<平民>(a, 0, units, unit.类功能.fri));
				hcountry.总单位.armynum[7]++;
				hcountry.总人口.上限++;
				hcountry.总人口.总数++;
				hcountry.总人口.空闲++;
				sets.setGameStatic_get_civilian(unit.类功能.fri - 1, 1);
			}
		}
	}
}

void UNIT::Save(ofstream& ofs) {}
void UNIT::Load(ifstream& ifs) {}

Resource UNIT::returnRes() {
	if (unit.类功能.kind != "建筑") {
		return unit.产耗;
	}
	Resource Res = unit.产耗;
	if (FindStation("拆除")) {
		Res.食物 = abs(Res.食物 / 5);
		Res.木材 = abs(Res.木材 / 5);
		Res.石材 = abs(Res.石材 / 5);
		Res.贝壳 = abs(Res.贝壳 / 5);//以后记得改设置拆除是需要花钱的
		return Res;
	}
	if (unit.unit_num > 2 && unit.unit_num < 7) {
		if (unit.人力 == 0) return { 0,0,0,0 };
		else {
			Res.食物 = Res.食物 * unit.人力 / unit.上限人力;
			Res.木材 = Res.木材 * unit.人力 / unit.上限人力;
			Res.石材 = Res.石材 * unit.人力 / unit.上限人力;
			Res.贝壳 = Res.贝壳 * unit.人力 / unit.上限人力;
			return Res;
		}
	}
	else if (unit.unit_num == 9) {
		if (unit.人力 == 0) {
			Res.食物 = 0;
		}
		else {
			Res.食物 = Res.食物 * unit.人力 / unit.上限人力;
		}
		return Res;
	}
	else return Res;
	return { 0,0,0,0 };
}
void UNIT::命令(string order) {
	if (FindStation(order))return;
	AddStation(order);
}
//单位攻击相关
void UNIT::FindEnemy(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<shared_ptr<PLAYERMESSAGE>>& players) {
	unit.类功能.enemy_rbp.clear();
	for (int i = unit.坐标.y - unit.攻击距离; i <= unit.坐标.y + unit.攻击距离 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
		if (i < 0)continue;
		for (int j = unit.坐标.x - unit.攻击距离; j <= unit.坐标.x + unit.攻击距离 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
			if (j < 0)continue;
			MAPLOCK_GUARD;
			if ((m[i][j].army_num != 0 || m[i][j].build_num != 0) && !sets.testCampTrue(unit.类功能.fri, m[i][j].fri) && lked[i][j].visit) {
				unit.类功能.enemy_rbp.push_back({ j,i,0 });
				break;
			}
		}
	}
	if (!unit.类功能.enemy_rbp.empty())ChargeEnemy(m, players);
}
void UNIT::FindEnemy(vector<vector<MAP>>& m, bool nolked, vector<shared_ptr<PLAYERMESSAGE>>& players) {
	unit.类功能.enemy_rbp.clear();
	for (int i = unit.坐标.y - unit.攻击距离; i <= unit.坐标.y + unit.攻击距离 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
		if (i < 0)continue;
		for (int j = unit.坐标.x - unit.攻击距离; j <= unit.坐标.x + unit.攻击距离 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
			if (j < 0)continue;
			MAPLOCK_GUARD;
			if ((m[i][j].army_num != 0 || m[i][j].build_num != 0) && !sets.testCampTrue(unit.类功能.fri, m[i][j].fri)) {
				unit.类功能.enemy_rbp.push_back({ j,i,0 });
				break;
			}
		}
	}
	if (!unit.类功能.enemy_rbp.empty())ChargeEnemy(m, players);
}
bool UNIT::FindEnemy(vector<vector<MAP>>& m) {
	for (int i = unit.坐标.y - unit.攻击距离; i <= unit.坐标.y + unit.攻击距离 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
		if (i < 0)continue;
		for (int j = unit.坐标.x - unit.攻击距离; j <= unit.坐标.x + unit.攻击距离 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
			if (j < 0)continue;
			MAPLOCK_GUARD;
			if ((m[i][j].army_num != 0 || m[i][j].build_num != 0) && !sets.testCampTrue(unit.类功能.fri, m[i][j].fri)) {
				return true;
			}
		}
	}
	return false;
}
bool UNIT::FindEnemy(vector<vector<MAP>>& m, RBP rbp) {
	MAPLOCK_GUARD;
	if ((m[rbp.y][rbp.x].army_num != 0 || m[rbp.y][rbp.x].build_num != 0) && !sets.testCampTrue(unit.类功能.fri, m[rbp.y][rbp.x].fri)) {
		return true;
	}
	return false;
}
void UNIT::ChargeEnemy(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players) {
	vector<RBP>rbps = {};
	int num = 1;
	if (unit.类功能.kind == "建筑" && unit.unit_num == 9)num = unit.人力;
	while (num) {
		if (rand() % 5 < 2) {
			int valueMax = 0;
			int is = -1;
			for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
				MAPLOCK_GUARD;
				int value = m[unit.类功能.enemy_rbp[i].y][unit.类功能.enemy_rbp[i].x].build_num ? 单位价值集[m[unit.类功能.enemy_rbp[i].y][unit.类功能.enemy_rbp[i].x].build_num - 1] :
					m[unit.类功能.enemy_rbp[i].y][unit.类功能.enemy_rbp[i].x].army_num ? 单位价值集[BUILD_MAX + m[unit.类功能.enemy_rbp[i].y][unit.类功能.enemy_rbp[i].x].army_num - 1] : 0;
				if (value == 0) {
					if (is > i)is--;
					unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
					continue;
				}
				if (!valueMax || value > valueMax) {
					valueMax = value;
					is = i;
				}
			}
			if (is < 0)break;
			rbps.push_back(unit.类功能.enemy_rbp[is]);
			unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + is);
			num--;
		}
		else {
			int place = -1;
			int blood = INT_MAX;
			for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
				MAPLOCK_UNIQUE;
				if (m[unit.类功能.enemy_rbp[i].y][unit.类功能.enemy_rbp[i].x].fri == 0) {
					MAPUNLOCK;
					if (place > i)place--;
					unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
					continue;
				}
				MAPUNLOCK;
				for (int j = 0; j < players.size(); ++j) {
					MAPLOCK_UNIQUE;
					if (players[j]->returnfri() == m[unit.类功能.enemy_rbp[i].y][unit.类功能.enemy_rbp[i].x].fri) {
						int num = m[unit.类功能.enemy_rbp[i].y][unit.类功能.enemy_rbp[i].x].build_num ? 1 : m[unit.类功能.enemy_rbp[i].y][unit.类功能.enemy_rbp[i].x].army_num ? 2 : 0;
						MAPUNLOCK;
						int b = players[j]->Getunit_Blood(m, unit.类功能.enemy_rbp[i], num, unit.类功能.fri);
						if (b < blood) {
							blood = b;
							place = i;
						}
						break;
					}
					MAPUNLOCK;
				}
			}
			if (place < 0)break;
			rbps.push_back(unit.类功能.enemy_rbp[place]);
			unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + place);
			num--;
		}
	}
	unit.类功能.enemy_rbp = rbps;
}
bool UNIT::TestEnemyBlood(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, RBP rbp) {
	for (int i = 0; i < players.size(); ++i) {
		MAPLOCK_UNIQUE;
		if (players[i]->returnfri() == m[rbp.y][rbp.x].fri) {
			int kind = m[rbp.y][rbp.x].build_num ? 1 : m[rbp.y][rbp.x].army_num ? 2 : 0;
			MAPUNLOCK;
			if (players[i]->Getunit_Blood(m, rbp, kind, unit.类功能.fri, true) <= 0)return true;
		}
		else MAPUNLOCK;
	}
	return false;
}
void UNIT::getattack(vector<vector<MAP>>& m, int num, RBP place) {
	if (sets.returnSelfmask() == unit.类功能.fri) {
		if (Test_kind() == 1)sets.chatbar.PushChar(u8"单位受到攻击", 1, 0, unit.坐标);
		else sets.chatbar.PushChar(u8"建筑受到攻击", 1, 0, unit.坐标);
	}
	attackgm = numOfgame;
	{
		AttackMsg::GetAttack gt = {};
		gt.str = "-" + to_string(num);
		QueryPerformanceCounter(&gt.startCount);
		gt.place = unit.坐标;
		int vx = place.x - unit.坐标.x + 1;
		int vy = place.y - unit.坐标.y + 1;
		gt.draw = { vx,vy,0 };
		attackmsg.Drawattackvalue.emplace_back(gt);
	}
	Set_ImpackMask();
	unit.血量 -= num;
	if (unit.血量 <= 0) {
		if (sets.returnSelfmask() == unit.类功能.fri) {
			if (unit.unit_num == 8 && unit.类功能.kind == "单位" && FindStation("服役"))sets.chatbar.PushChar(u8"建造建筑的平民死了", 1, 0, unit.坐标);
		}
		MAPLOCK_GUARD;
		if (m[unit.坐标.y][unit.坐标.x].visit && chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT)) {
			if (Test_kind() == 1) {
				if (Test_mask() == 6 || Test_mask() == 7)musicer.playsound(25, unit.类功能.fri == sets.returnSelfmask());
				else {
					int num = rand() % 3 + 22;
					musicer.playsound(num, unit.类功能.fri == sets.returnSelfmask());
				}
			}
			else if (Test_kind() == 2) musicer.playsound(14, unit.类功能.fri == sets.returnSelfmask());
		}
		unit.类功能.whattodo.clear();
		unit.类功能.whattodo.emplace_back("删除");
	}
}
void UNIT::setActionnum() {}
//踩毁工地
void UNIT::AttackBuildingPlace(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players) {
	for (int i = 0; i < players.size(); ++i) {
		MAPLOCK_UNIQUE;
		if (players[i]->returnfri() == m[unit.坐标.y][unit.坐标.x].buildingmsg.frimask) {
			MAPUNLOCK;
			players[i]->BuildingPlaceLose(m, unit.坐标);
		}
		else MAPUNLOCK;
	}
}
//whattodo相关
bool UNIT::FindStation(string str) {
	for (string strs : unit.类功能.whattodo) {
		if (strs == str)return true;
	}
	return false;
}
void UNIT::AddStation(string str) {
	if (unit.类功能.fri == sets.returnSelfmask() && str == "升级")sets.chatbar.PushChar("建筑升级:" + 建筑集[unit.unit_num - 1].name, 1, 0, unit.坐标);
	for (string strs : unit.类功能.whattodo) {
		if (strs == str)return;
	}
	if (str != "待命") if (FindStation("待命")) DelStation("待命");
	if (unit.类功能.kind == "单位") {
		ClearWhattodo();
		if (str == "驻守") {
			unit.防御 += 1;
			unit.类功能.garrisoned = false;
		}
	}
	unit.类功能.whattodo.emplace_back(str);
	ChargeWhattodo();
}
void UNIT::DelStation(string str) {
	for (int i = 0; i < unit.类功能.whattodo.size(); ++i) {
		if (str == unit.类功能.whattodo[i]) {
			unit.类功能.whattodo.erase(unit.类功能.whattodo.begin() + i);
			if (str == "驻守")unit.防御 -= 1;
			break;
		}
	}
}
void UNIT::ChargeWhattodo() {
	string str = "";
	for (int i = unit.类功能.whattodo.size() - 1; i >= 0; --i) {
		if (i == unit.类功能.whattodo.size())continue;
		str = unit.类功能.whattodo[i];
		if (str == "待命" && unit.类功能.whattodo.size() > 1) {
			unit.类功能.whattodo.erase(unit.类功能.whattodo.begin() + i);
			continue;
		}
		for (int j = i - 1; j >= 0; --j) {
			if (unit.类功能.whattodo[j] == str) {
				unit.类功能.whattodo.erase(unit.类功能.whattodo.begin() + j);
			}
		}
	}
}
void UNIT::ClearWhattodo() {
	ClearMoretodo();
	if (FindStation("驻守"))unit.防御 -= 1;
	unit.类功能.whattodo.clear();
}
bool UNIT::StationEmpty() {
	if (FindStation("待命") || unit.类功能.whattodo.empty())return true;
	return false;
}

void UNIT::printstate(SDL_Renderer* rend, vector<vector<MAP>>& m) {
	if (!sets.returnsetmsg().print_state || sets.returnGamemsg().mode == 6)return;
	//FindStation("赴职")
	if (unit.类功能.kind == "建筑") {
		SDL_Rect rect = { sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE + SIZE / 4 * 2, sets.returnMapmsg().YD + (unit.坐标.y + sets.returnMapmsg().CPY) * SIZE, SIZE / 4, SIZE / 4 };
		if (rect.x > (sets.returnMapmsg().NW) * SIZE + 3 * OSIZE || rect.x + SIZE / 4 < 3 * OSIZE || rect.y + SIZE / 4 < 0 || rect.y > sets.returnMapmsg().NT * SIZE)return;
		int num = 0;
		for (string& str : unit.类功能.whattodo) {
			if (num >= 3)break;
			if (StationEmpty()) { Drawpng(rend, img_buildstate[1], rect); return; }
			if (str == "生产" || str == "单位训练") Drawpng(rend, img_buildstate[6], rect);
			else if (str == "升级") Drawpng(rend, img_buildstate[8], rect);
			else if (str == "维修") Drawpng(rend, img_buildstate[4], rect);
			else if (str == "拆除") Drawpng(rend, img_buildstate[3], rect);
			else if (str == "建造") Drawpng(rend, img_buildstate[2], rect);
			else if (str == "收起") Drawpng(rend, img_buildstate[5], rect);
			else if (str == "征兵" || str == "招工") Drawpng(rend, img_buildstate[7], rect);
			else if (str == "攻击") Drawpng(rend, img_buildstate[0], rect);
			else if (str == "等待") Drawpng(rend, img_buildstate[9], rect);
			else if (str == "待命") Drawpng(rend, img_buildstate[1], rect);
			rect.y += rect.h; num++;
		}
	}
	else if (unit.类功能.kind == "单位") {
		MAPLOCK_UNIQUE;
		if (m[unit.坐标.y][unit.坐标.x].mapmsg.drawunitstates >= 3) {
			MAPUNLOCK; 
			return;
		}
		SDL_Rect rect = { sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE + SIZE / 4 * 3, sets.returnMapmsg().YD + (unit.坐标.y + sets.returnMapmsg().CPY) * SIZE + SIZE / 4 * m[unit.坐标.y][unit.坐标.x].mapmsg.drawunitstates, SIZE / 4, SIZE / 4 };
		if (rect.x > (sets.returnMapmsg().NW) * SIZE + 3 * OSIZE || rect.x + SIZE / 4 < 3 * OSIZE || rect.y + SIZE / 4 < 0 || rect.y > sets.returnMapmsg().NT * SIZE) {
			MAPUNLOCK;
			return;
		}
		m[unit.坐标.y][unit.坐标.x].mapmsg.drawunitstates++;
		if (m[unit.坐标.y][unit.坐标.x].mapmsg.drawunitstates == 3) { 
			Drawpng(rend, img_buildstate[9], rect); 
			MAPUNLOCK; 
			return;
		}
		MAPUNLOCK;
		if (StationEmpty()) { Drawpng(rend, img_armystate[1], rect); return; }
		if (FindStation("休息")) Drawpng(rend, img_armystate[1], rect);
		else if (FindStation("采集")) Drawpng(rend, img_armystate[8], rect);
		else if (FindStation("移动"))Drawpng(rend, img_armystate[16], rect);
		else if (FindStation("驻守"))Drawpng(rend, img_armystate[7], rect);
		else if (FindStation("驻扎"))Drawpng(rend, img_armystate[21], rect);
		else if (FindStation("赴击"))Drawpng(rend, img_armystate[9], rect);
		else if (FindStation("攻击"))Drawpng(rend, img_armystate[0], rect);
		else if (FindStation("服役"))Drawpng(rend, img_armystate[19], rect);
		else if (FindStation("工作"))Drawpng(rend, img_armystate[22], rect);
		else if (FindStation("赴工"))Drawpng(rend, img_armystate[10], rect);
		else if (FindStation("赴职"))Drawpng(rend, img_armystate[14], rect);
		else if (FindStation("赴役"))Drawpng(rend, img_armystate[13], rect);
		else if (FindStation("回家"))Drawpng(rend, img_armystate[11], rect);
		else if (FindStation("探索"))Drawpng(rend, img_armystate[20], rect);
		else if (FindStation("施工"))Drawpng(rend, img_armystate[4], rect);
		else if (FindStation("建造主城"))Drawpng(rend, img_armystate[2], rect);
		else if (FindStation("建造民房"))Drawpng(rend, img_armystate[3], rect);
		else if (FindStation("会合") || FindStation("集合"))Drawpng(rend, img_armystate[15], rect);
		else if (FindStation("搬家"))Drawpng(rend, img_armystate[17], rect);
		else if (FindStation("逃跑"))Drawpng(rend, img_armystate[18], rect);
		else if (FindStation("遣散"))Drawpng(rend, img_armystate[5], rect);
		else if (FindStation("寻址"))Drawpng(rend, img_armystate[6], rect);
		else if (FindStation("赴址"))Drawpng(rend, img_armystate[12], rect);
	}
}
void UNIT::DrawPhoto(SDL_Renderer* rend) {
	SDL_Rect rect = { sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (unit.坐标.y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE };
	if (rect.x <= 3 * OSIZE - SIZE || rect.x >= (sets.returnMapmsg().NW) * SIZE + 3 * OSIZE || rect.y <= -SIZE || rect.y >= sets.returnMapmsg().NT * SIZE)return;
	if (unit.类功能.kind == "建筑") {
		if (unit.unit_num == 1) Drawpng(rend, img_build[0], rect);
		else if (unit.unit_num == 2) Drawpng(rend, img_build[unit.unit_num + unit.等级 - 2], rect);
		else if (unit.unit_num == 3) Drawpng(rend, img_build[6], rect);//实例处已重载
		else if (unit.unit_num == 4) Drawpng(rend, img_build[unit.unit_num + unit.等级 + 2], rect);
		else if (unit.unit_num == 5) Drawpng(rend, img_build[unit.unit_num + 5], rect);
		else if (unit.unit_num == 6) Drawpng(rend, img_build[unit.unit_num + 5], rect);
		else if (unit.unit_num == 7) Drawpng(rend, img_build[unit.unit_num + unit.等级 + 4], rect);
		else if (unit.unit_num == 8) Drawpng(rend, img_build[unit.unit_num + unit.等级 + 6], rect);
		else if (unit.unit_num == 9) Drawpng(rend, img_build[unit.unit_num + unit.等级 + 8], rect);
		Drawpng(rend, img_Flag[(unit.类功能.fri - 1) * 9 + (unit.unit_num - 1)], rect);
	}
	else if (unit.类功能.kind == "单位") {
		if (FindStation("休息") || FindStation("驻扎") || FindStation("工作") || FindStation("训练"))return;
		if (unit.unit_num == 1) {
			if (unit.类功能.fri == sets.returnSelfmask())Drawpng(rend, img_army_self[0], rect);
			else if (sets.testCampTrue(sets.returnSelfmask(), unit.类功能.fri))Drawpng(rend, img_army_friend[0], rect);
			else Drawpng(rend, img_army_enemy[0], rect);
		}
		else if (unit.unit_num == 2) {
			if (unit.类功能.fri == sets.returnSelfmask())Drawpng(rend, img_army_self[1], rect);
			else if (sets.testCampTrue(sets.returnSelfmask(), unit.类功能.fri))Drawpng(rend, img_army_friend[1], rect);
			else Drawpng(rend, img_army_enemy[1], rect);
		}
		else if (unit.unit_num == 3) {
			if (unit.类功能.fri == sets.returnSelfmask())Drawpng(rend, img_army_self[2], rect);
			else if (sets.testCampTrue(sets.returnSelfmask(), unit.类功能.fri))Drawpng(rend, img_army_friend[2], rect);
			else Drawpng(rend, img_army_enemy[2], rect);
		}
		else if (unit.unit_num == 4) {
			if (unit.类功能.fri == sets.returnSelfmask())Drawpng(rend, img_army_self[3], rect);
			else if (sets.testCampTrue(sets.returnSelfmask(), unit.类功能.fri))Drawpng(rend, img_army_friend[3], rect);
			else Drawpng(rend, img_army_enemy[3], rect);
		}
		else if (unit.unit_num == 5) {
			if (unit.类功能.fri == sets.returnSelfmask())Drawpng(rend, img_army_self[4], rect);
			else if (sets.testCampTrue(sets.returnSelfmask(), unit.类功能.fri))Drawpng(rend, img_army_friend[4], rect);
			else Drawpng(rend, img_army_enemy[4], rect);
		}
		else if (unit.unit_num == 6) {
			if (unit.类功能.fri == sets.returnSelfmask())Drawpng(rend, img_army_self[5], rect);
			else if (sets.testCampTrue(sets.returnSelfmask(), unit.类功能.fri))Drawpng(rend, img_army_friend[5], rect);
			else Drawpng(rend, img_army_enemy[5], rect);
		}
		else if (unit.unit_num == 7) {
			if (unit.类功能.fri == sets.returnSelfmask())Drawpng(rend, img_army_self[6], rect);
			else if (sets.testCampTrue(sets.returnSelfmask(), unit.类功能.fri))Drawpng(rend, img_army_friend[6], rect);
			else Drawpng(rend, img_army_enemy[6], rect);
		}
		else if (unit.unit_num == 8) {
			if (unit.类功能.fri == sets.returnSelfmask())Drawpng(rend, img_army_self[7], rect);
			else if (sets.testCampTrue(sets.returnSelfmask(), unit.类功能.fri))Drawpng(rend, img_army_friend[7], rect);
			else Drawpng(rend, img_army_enemy[7], rect);
		}
		else if (unit.unit_num == 9) {
			if (unit.类功能.fri == sets.returnSelfmask())Drawpng(rend, img_army_self[8], rect);
			else if (sets.testCampTrue(sets.returnSelfmask(), unit.类功能.fri))Drawpng(rend, img_army_friend[8], rect);
			else Drawpng(rend, img_army_enemy[8], rect);
		}
		else if (unit.unit_num == 10) {
			if (unit.类功能.fri == sets.returnSelfmask())Drawpng(rend, img_army_self[9], rect);
			else if (sets.testCampTrue(sets.returnSelfmask(), unit.类功能.fri))Drawpng(rend, img_army_friend[9], rect);
			else Drawpng(rend, img_army_enemy[9], rect);
		}
	}
}
void UNIT::DrawStates(SDL_Renderer* rend) {
	SDL_Rect rec = { sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE,sets.returnMapmsg().YD + (unit.坐标.y + sets.returnMapmsg().CPY) * SIZE ,0,0 };
	if (unit.类功能.kind == "建筑") {
		if (sets.returnsetmsg().print_color) {
			if (rec.x <= 3 * OSIZE - SIZE || rec.x >= (sets.returnMapmsg().NW) * SIZE + 3 * OSIZE || rec.y <= -SIZE || rec.y >= sets.returnMapmsg().NT * SIZE)return;
			Drawrect_change(rend, (SIZE / 20 > 0) ? (SIZE / 20) : (SIZE / 20 + 1), rec.x, rec.y, SIZE, SIZE, sets.returnColor(unit.类功能.fri));
		}
		if (sets.returnsetmsg().print_blood && sets.returnGamemsg().mode != 6) {//绘制血条
			SDL_Rect rect = { rec.x, rec.y ,SIZE / 2,SIZE / 8 };
			if (!(rect.x > (sets.returnMapmsg().NW) * SIZE + 3 * OSIZE || rect.x + rect.w < 3 * OSIZE || rect.y + rect.h < 0 || rect.y > sets.returnMapmsg().NT * SIZE)) {
				int num = (unit.血量 < 0 ? 0 : unit.血量) * 100 / unit.上限血量;
				rect.w = SIZE / 2 * (unit.血量 < 0 ? 0 : unit.血量) / unit.上限血量;
				if (num > 75) Drawrect(rend, rect, { 32,255,32,255 }, false);
				else if (num > 25)Drawrect(rend, rect, { 255,255,32,255 }, false);
				else Drawrect(rend, rect, { 255,32,32,255 }, false);
				if (SIZE >= OSIZE / 2) {
					rect.w = SIZE / 2;
					Drawrect(rend, rect, { 0,0,0,255 }, true);
				}
			}
		}
	}
	else if (unit.类功能.kind == "单位") {
		if (unit.上限血量 == 0) { AddStation("删除"); return; }
		if (FindStation("休息") || FindStation("驻扎") || FindStation("工作") || FindStation("训练"))return;
		if (sets.returnsetmsg().print_color) {
			if (rec.x <= 3 * OSIZE - SIZE || rec.x >= (sets.returnMapmsg().NW) * SIZE + 3 * OSIZE || rec.y <= -SIZE || rec.y >= sets.returnMapmsg().NT * SIZE)return;
			Drawrect_change(rend, (SIZE / 20 > 0) ? (SIZE / 20) : (SIZE / 20 + 1), rec.x, rec.y, SIZE, SIZE, sets.returnColor(unit.类功能.fri));
		}
		if (sets.returnsetmsg().print_blood && sets.returnGamemsg().mode != 6) {//绘制血条
			SDL_Rect rect = { rec.x, rec.y + SIZE / 8 ,SIZE / 2,SIZE / 8 };
			if (!(rect.x > (sets.returnMapmsg().NW) * SIZE + 3 * OSIZE || rect.x + rect.w < 3 * OSIZE || rect.y + rect.h < 0 || rect.y > sets.returnMapmsg().NT * SIZE)) {
				int num = (unit.血量 < 0 ? 0 : unit.血量) * 100 / unit.上限血量;
				rect.w = SIZE / 2 * (unit.血量 < 0 ? 0 : unit.血量) / unit.上限血量;
				if (num > 75) Drawrect(rend, rect, { 32,255,32,255 }, false);
				else if (num > 25)Drawrect(rend, rect, { 255,255,32,255 }, false);
				else Drawrect(rend, rect, { 255,32,32,255 }, false);
				if (SIZE >= OSIZE / 2) {
					rect.w = SIZE / 2;
					Drawrect(rend, rect, { 0,0,0,255 }, true);
				}
			}
		}
	}
	if (sets.returnsetmsg().print_attackvalue && !attackmsg.Drawattackvalue.empty()) {
		for (int i = attackmsg.Drawattackvalue.size() - 1; i >= 0; --i) {
			if (!attackmsg.Drawattackvalue[i].text) { SetTTFTexture(rend, sets.returnfont_O3(), &attackmsg.Drawattackvalue[i].text, attackmsg.Drawattackvalue[i].str, { 255,110,110,255 }); }
			if (!equalRBP(attackmsg.Drawattackvalue[i].place, unit.坐标)) {
				if (attackmsg.Drawattackvalue[i].text)SDL_DestroyTexture(attackmsg.Drawattackvalue[i].text);
				attackmsg.Drawattackvalue.erase(attackmsg.Drawattackvalue.begin() + i);
				continue;
			}
			LARGE_INTEGER Count = {};
			QueryPerformanceCounter(&Count);
			if ((Count.QuadPart - attackmsg.Drawattackvalue[i].startCount.QuadPart) * 1000 / F.QuadPart >= 1000) {
				if (attackmsg.Drawattackvalue[i].text)SDL_DestroyTexture(attackmsg.Drawattackvalue[i].text);
				attackmsg.Drawattackvalue.erase(attackmsg.Drawattackvalue.begin() + i);
				continue;
			}
			SDL_Rect rect = { sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (unit.坐标.y + sets.returnMapmsg().CPY) * SIZE, SIZE / 3, SIZE / 3 };
			rect.x += attackmsg.Drawattackvalue[i].draw.x * (SIZE / 3);
			rect.y += attackmsg.Drawattackvalue[i].draw.y * (SIZE / 3);
			Drawpng(rend, attackmsg.Drawattackvalue[i].text, rect);
		}
	}
}
//人机操作
bool UNIT::TestGameModeToFunc_ai() {
	if (sets.returnGamemsg().mode == 1 && sets.returnEdtmsg().isLockmap) {
		if (sets.returnEdtmsg().passmask < 12)return false;
		return true;
	}
	return true;
}
int UNIT::GetBuildingValues() { return 0; };
int UNIT::GetTrainMask() { return 0; }
void UNIT::GetUnitAttackGM(vector<HouseArea>& houserbp) {
	if (abs(attackgm - numOfgame) <= 2) {
		bool br = false;
		for (int i = 0; i < houserbp.size(); ++i) {
			for (RBP r : houserbp[i].msg.area) {
				if (equalRBP(r, unit.坐标)) {
					bool have = false;
					for (int n = 0; n < houserbp[i].def.amsg.size(); ++n) {
						if (equalRBP(unit.坐标, houserbp[i].def.amsg[n].place)) {
							houserbp[i].def.amsg[n].gm = attackgm;
							have = true;
							break;
						}
					}
					if (!have) {
						HouseArea::Defence::attackmsg am = {};
						am.gm = numOfgame;
						am.place = unit.坐标;
						houserbp[i].def.amsg.emplace_back(am);
					}
					br = true;
					break;
				}
			}
			if (br)break;
		}
	}
	else attackgm = 0;
}
void UNIT::ToAttack(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP rbp) {}
bool UNIT::SetWay(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP maskrbp, int mod) { return false; }

void UNIT::SetClass(int num) { unit.等级 = num; }
void UNIT::changeman(int man, bool armycoming) {
	if (!armycoming)unit.人力 += man;
	else unit.上限人力 += man;
}
Unit UNIT::return_unit() { return unit; }



主城::主城(ifstream& ifs) {
	Load(ifs);
	unit_am.unitnum = 1;
	unit_am.kind = 1;
}
主城::主城(Build b, int fri) {
	create(b, fri);
	unit.name = "主城";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 1;
	unit.上限人力 = b.人力;
	numOfgm = (sets.returnMapmsg().MAPSIZEX * sets.returnMapmsg().MAPSIZEY) / 2000;
	if (numOfgm < 4)numOfgm = 4;
}
主城::主城(Build b, int fri, int unitclass, HCountry& hcountry) {
	create(b, fri);
	unit.name = "主城";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 1;
	unit.上限人力 = b.人力;
	unit.人力 = 0;
	numOfgm = (sets.returnMapmsg().MAPSIZEX * sets.returnMapmsg().MAPSIZEY) / 2000;
	int num = unit.等级;
	while (unitclass > num) { UPGARDE::升级(hcountry); unitclass--; }
	if (numOfgm < 4)numOfgm = 4;
}
主城::主城(Build b, vector<string>manlist, int nowAllman, string name, int level, int fri) {
	create(b, fri);
	unit.name = name;
	unit_am.unitnum = unit.unit_num = 1;
	unit.等级 = level;
	unit.防御 += level / 3;
	for (int i = 1; i < level; ++i)unit.血量 *= 1.2;
	unit.上限血量 = unit.血量;
	unit.人力 = -nowAllman;
	住户登记表 = manlist;
}
void 主城::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver) {}
void 主城::收起(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, Mapmsg& mapmsg, vector<vector<bool>>& plants,
	HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<vector<bool>>& countryway) {
	if (numOfgame == unit.类功能.gm + 1) {
		if (!human_empty)chargeSelfHumanOfMaincity(m, lked, hcountry, units);
		if (PACK_UP::拆除(true)) {
			int human = 0;
			vector<string>listOfmove;
			for (int i = units.size() - 1; i >= 0; --i) {
				auto ping = dynamic_cast<平民*>(units[i].get());
				if (ping != nullptr)if (ping->return_unit().类功能.kind == "单位" && equalRBP(ping->returnROOT(), unit.坐标) &&
					equalRBP(ping->return_unit().坐标, unit.坐标) && (ping->FindStation("搬家") || ping->FindStation("休息"))) {
					human++;
					listOfmove.emplace_back(ping->return_unit().name);
					units.erase(units.begin() + i);
					hcountry.总单位.armynum[7]--;
				}
			}
			Army a = 单位集[8];
			a.坐标.x = unit.坐标.x;
			a.坐标.y = unit.坐标.y;
			a.坐标.num = 0;
			MAPLOCK_UNIQUE;
			m[a.坐标.y][a.坐标.x].armyvalue++;
			hcountry.总单位.armynum[8]++;
			hcountry.总人口.上限 -= listOfmove.size();
			hcountry.总人口.总数 -= listOfmove.size();
			hcountry.总人口.空闲 -= listOfmove.size();
			if (m[unit.坐标.y][unit.坐标.x].visit && chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT)) musicer.playsound(14, unit.类功能.fri == sets.returnSelfmask());
			MAPUNLOCK;
			units.emplace_back(make_shared<主城工程队>(a, end, human, 住户登记表, listOfmove, unit.name, unit.等级, unit.类功能.fri));
			sets.setGameStatic_train(unit.类功能.fri - 1, 1);
			ClearWhattodo();
			AddStation("删除");
			hcountry.主城坐标 = {};
			int place = 0;
			for (int i = houserbp.size() - 1; i >= 0; --i) {
				if (equalRBP(unit.坐标, houserbp[i].msg.house)) {
					houserbp.erase(houserbp.begin() + i);
					place = i;
					break;
				}
			}
			clearthehousearea(m, houserbp, plants, place, countryway);
		}
		else if (abs(unit.人力) < (3 + (unit.等级 - 1) * 2) / 2) { nowhuman = 0; chargeSelfHumanOfMaincity(m, lked, hcountry, units); }
		unit.类功能.gm++;
	}
}
void 主城::收起(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
	HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<vector<bool>>& countryway) {
	if (numOfgame == unit.类功能.gm + 1) {
		if (chargeSelfHuman_player(m, units)) {
			if (CLEAR::拆除()) {
				int human = 0;
				vector<string>listOfmove;
				for (int i = units.size() - 1; i >= 0; --i) {
					auto ping = dynamic_cast<平民*>(units[i].get());
					if (ping != nullptr)if (ping->return_unit().类功能.kind == "单位" && equalRBP(ping->returnROOT(), unit.坐标) &&
						equalRBP(ping->return_unit().坐标, unit.坐标) && (ping->FindStation("搬家") || ping->FindStation("休息"))) {
						human++;
						listOfmove.emplace_back(ping->return_unit().name);
						units.erase(units.begin() + i);
						hcountry.总单位.armynum[7]--;
					}
				}
				Army a = 单位集[8];
				a.坐标.x = unit.坐标.x;
				a.坐标.y = unit.坐标.y;
				a.坐标.num = 0;
				sets.chatbar.PushChar(u8"主城收起，组成了工程队:" + 单位集[8].name, 1, 0, a.坐标);
				if(chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT)) musicer.playsound(14, unit.类功能.fri == sets.returnSelfmask());
				MAPLOCK_UNIQUE;
				m[a.坐标.y][a.坐标.x].army_num = 9;
				m[a.坐标.y][a.坐标.x].armyvalue++;
				MAPUNLOCK;
				hcountry.总单位.armynum[8]++;
				hcountry.总人口.上限 -= listOfmove.size();
				hcountry.总人口.总数 -= listOfmove.size();
				hcountry.总人口.空闲 -= listOfmove.size();
				units.emplace_back(make_shared<主城工程队>(a, end, human, 住户登记表, listOfmove, unit.name, unit.等级, unit.类功能.fri));
				sets.setGameStatic_train(unit.类功能.fri - 1, 1);
				ClearWhattodo();
				AddStation("删除");
				hcountry.主城坐标 = {};
				int place = 0;
				for (int i = houserbp.size() - 1; i >= 0; --i) {
					if (equalRBP(unit.坐标, houserbp[i].msg.house)) {
						houserbp.erase(houserbp.begin() + i);
						place = i;
						break;
					}
				}
				clearthehousearea(m, houserbp, plants, place, countryway);
			}
		}
		unit.类功能.gm++;
	}
}
void 主城::CreateCivilian(HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	int value = 住户登记表.size();
	for (int i = 0; i < abs(unit.上限人力) - value; ++i) {
		unit.人力 -= 1;
		Army a = 单位集[7];
		a.坐标 = unit.坐标;
		units.emplace_back(make_shared<平民>(a, 0, units, unit.类功能.fri));
		hcountry.总单位.armynum[7]++;
		hcountry.总人口.上限++;
		hcountry.总人口.总数++;
		hcountry.总人口.空闲++;
		sets.setGameStatic_get_civilian(unit.类功能.fri - 1, 1);
	}
}
void 主城::Save(ofstream& ofs) {
	ofs.write((const char*)&unit_am, sizeof(unit_am));
	unit.Save(ofs);
	UPGARDE::Save_func(ofs);
	PACK_UP::Save_func(ofs);
	BUILDING::Save_func(ofs);
	TRAIN::Save_func(ofs);

	累计消耗.Save(ofs);
	ofs.write((const char*)&numOfgm, sizeof(numOfgm));

	size_t size = 住户登记表.size();
	ofs.write((const char*)&size, sizeof(size));
	for (const string& str : 住户登记表) {
		size = str.size();
		ofs.write((const char*)&size, sizeof(size));
		ofs.write(str.data(), size);
	}
}
void 主城::Load(ifstream& ifs) {
	unit.Load(ifs);
	UPGARDE::Load_func(ifs);
	PACK_UP::Load_func(ifs);
	BUILDING::Load_func(ifs);
	TRAIN::Load_func(ifs);

	累计消耗.Load(ifs);
	ifs.read((char*)&numOfgm, sizeof(numOfgm));

	size_t size;
	ifs.read((char*)&size, sizeof(size));
	住户登记表.resize(size);
	for (string& str : 住户登记表) {
		ifs.read((char*)&size, sizeof(size));
		str.resize(size);
		ifs.read(&str[0], size);
	}
}

bool 主城::TestGameModeToFunc(int func) {
	if (sets.returnGamemsg().mode == 1 && sets.returnEdtmsg().isLockmap) {
		if (func == 3) {
			if (sets.returnEdtmsg().passmask < 4) return false;
			else return true;
		}
		else if (func == 5) {
			if (sets.returnEdtmsg().passmask < 11) return false;
			else return true;
		}
		else if (func == 6) {
			if (sets.returnEdtmsg().passmask < 10) return false;
			else return true;
		}
	}
	return true;
}
void 主城::DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	rec.x += OSIZE / 20;
	DrawBasicMsg(rend, rec, top, down);
	if (msgs.funcs.empty())PushButtons(rend);
	for (int i = 1; i < msgs.funcs.size(); ++i) {
		if (msgs.funcs[i].texts.empty())msgs.funcs[i].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[i].buttons.size(); ++n) {
			if (msgs.funcs[i].buttons[n].secfunc != 0) break;
			if (msgs.funcs[i].buttons[n].HightLight)print_portion(rend, img_more_button[4], msgs.funcs[i].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[3], msgs.funcs[i].buttons[n].rect, top, down);
			msgs.funcs[i].buttons[n].rect.x = rec.x + OSIZE * n;
			msgs.funcs[i].buttons[n].rect.y = rec.y;
			SDL_Rect rect = msgs.funcs[i].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[i].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[i].texts[n], rect, top, down);
		}
		rec.y += msgs.funcs[i].buttons[0].rect.h;
		if (msgs.funcs[i].buttons[0].func == 1 && msgs.funcs[i].buttons[0].open) { vector<string>names = 住户登记表; DrawUnitDispatchMsg(rend, rec, top, down, names, hcountry, units, i); }
		else if (msgs.funcs[i].buttons[0].func == 2 && msgs.funcs[i].buttons[0].open) { DrawBuildingMsg(rend, rec, top, down, i); }
		else if (msgs.funcs[i].buttons[0].func == 3 && msgs.funcs[i].buttons[0].open) { DrawTrainMsg(rend, rec, top, down, i); }
		else if (msgs.funcs[i].buttons[0].func == 4 && msgs.funcs[i].buttons[0].open) { DrawFixMsg(rend, rec, top, down, i); }
		else if (msgs.funcs[i].buttons[0].func == 5 && msgs.funcs[i].buttons[0].open) { UPGARDE::DrawUpgardeMsg(rend, rec, top, down, i); }
		else if (msgs.funcs[i].buttons[0].func == 6 && msgs.funcs[i].buttons[0].open) { DrawPackupMsg(rend, rec, top, down); }
	}
	{
		if (msgs.funcs[0].texts.empty())msgs.funcs[0].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[0].buttons.size(); ++n) {
			if (msgs.funcs[0].buttons[n].HightLight)print_portion(rend, img_more_button[14], msgs.funcs[0].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[13], msgs.funcs[0].buttons[n].rect, top, down);
			SDL_Rect rect = msgs.funcs[0].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[0].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[0].texts[n], rect, top, down);
		}
	}
}
int 主城::TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect) {
	if (rbp.x > 3 * OSIZE) {
		if (rbp.num == 1) {
			if (msgs.build > 0) {
				MAPLOCK_UNIQUE;
				bool ps = false;
				if (!m[sets.returnURBP().y][sets.returnURBP().x].buildingmsg.downOfbuild) {
					if (m[sets.returnURBP().y][sets.returnURBP().x].visit == 1 &&
						m[sets.returnURBP().y][sets.returnURBP().x].build_num == 0 &&
						m[sets.returnURBP().y][sets.returnURBP().x].army_num == 0 &&
						((msgs.build == 2 || msgs.build == 3) && m[sets.returnURBP().y][sets.returnURBP().x].map_num == 1 ||
							msgs.build == 4 && m[sets.returnURBP().y][sets.returnURBP().x].map_num == 2 ||
							msgs.build == 5 && m[sets.returnURBP().y][sets.returnURBP().x].map_num == 3 && !m[sets.returnURBP().y][sets.returnURBP().x].mapmsg.D_Mountain && !m[sets.returnURBP().y][sets.returnURBP().x].mapmsg.R_Mountain ||
							msgs.build == 6 && m[sets.returnURBP().y][sets.returnURBP().x].map_num == 4 ||
							(msgs.build == 7 || msgs.build == 8 || msgs.build == 9) &&
							(m[sets.returnURBP().y][sets.returnURBP().x].map_num == 1 || m[sets.returnURBP().y][sets.returnURBP().x].map_num == 5))) {
						if (msgs.build == 2 && m[sets.returnURBP().y][sets.returnURBP().x].restriOfb2 == 1 ||
							msgs.build != 2 && m[sets.returnURBP().y][sets.returnURBP().x].restriOfbother == 1) {
							MAPUNLOCK;
							RBP rbp = sets.returnURBP();
							rbp.num = msgs.build;
							pushBuilding(m, hcountry, rbp, msgs.build, unit.类功能.fri);
							msgs.build = 0;
						}
						else { msgs.build = 0; ps = true; }
					}
					else { msgs.build = 0; ps = true; }
				}
				else { msgs.build = 0; ps = true; }
				if (ps)musicer.playsound(26);
				{ MAPUNLOCKED MAPUNLOCK; }
				for (int i = 0; i < msgs.funcs.size(); ++i)if (msgs.funcs[i].buttons[0].func == 2) {
					for (int j = 1; j < msgs.funcs[i].buttons.size(); ++j)msgs.funcs[i].buttons[j].open = false;
					break;
				}
			}
			else if (msgs.move) {
				for (int i = 0; i < msgs.funcs.size(); ++i)if (msgs.funcs[i].buttons[0].func == 1) {
					setunitMove(sets.returnURBP(), m, lked, 住户登记表, units, i);
					for (int j = 2; j < msgs.funcs[i].buttons.size(); ++j)msgs.funcs[i].buttons[j].open = false;
					break;
				}
				msgs.move = false;
			}
			else if (msgs.setmass) {
				for (int i = 0; i < msgs.funcs.size(); ++i)if (msgs.funcs[i].buttons[0].func == 3) {
					msgs.funcs[i].buttons[1].open = false;
					break;
				}
				ComingRBP = sets.returnURBP();
				msgs.setmass = false;
			}
		}
	}
	else if (equalRBPs(rbp, rect)) {
		if (rbp.num == 1) {
			for (int i = 0; i < msgs.funcs.size(); ++i) {
				for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
					if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect)) {
						musicer.playsound(1);
						if (msgs.funcs[i].buttons[j].func == -1) {
							ClearSecs();
							return 1;
						}
						else if (msgs.funcs[i].buttons[j].func == 1) {
							if (msgs.funcs[i].buttons[j].secfunc == 0) {
								if (j == 0) {
									msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
									if (!msgs.funcs[i].buttons[j].open) for (int n = 2; n < msgs.funcs[i].buttons.size(); ++n) msgs.funcs[i].buttons[n].open = false;
								}
								else if (j == 1) {
									for (int i = 0; i < units.size(); ++i) {
										for (int n = 0; n < 住户登记表.size(); ++n) {
											if (units[i]->Test_mask() == 8 && units[i]->Test_name(住户登记表[n]) && !units[i]->FindStation("训练") && !units[i]->FindStation("休息")) {
												if (units[i]->FindStation("工作")) {
													for (int j = 0; j < units.size(); ++j) {
														if (units[j]->Test_kind() == 2 && units[j]->Test_rbp(units[i]->return_unit().坐标) && units[j]->Test_name(units[i]->return_unit().other_id)) {
															units[j]->changeman(-1);
															if (units[j]->return_unit().人力 == 0) {
																units[j]->命令("待命");
																units[j]->DelStation("生产");
															}
															break;
														}
													}
												}
												else if (units[i]->FindStation("驻扎")) units[i]->TidyingUp(m, units);
												else if (units[i]->FindStation("赴职")) {
													for (int j = 0; j < units.size(); ++j) {
														if (units[j]->Test_kind() == 2 && units[j]->Test_name(units[i]->return_unit().other_id)) {
															if (units[j]->return_unit().人力 == 0) {
																units[j]->命令("待命");
																units[j]->DelStation("等待");
															}
															else {
																auto ping = dynamic_cast<RECRUIT*>(units[i].get());
																if (ping != nullptr)ping->setisRecruit();
															}
															break;
														}
													}
												}
												else if (units[i]->FindStation("服役") || units[i]->FindStation("赴役")) setFalseOfBuild(units[i]->return_unit().坐标);
												units[i]->setbackhome(m, lked);
											}
										}
									}
								}
							}
							else if (msgs.funcs[i].buttons[0].open) {
								for (int n = 2; n < msgs.funcs[i].buttons.size(); ++n) msgs.funcs[i].buttons[n].open = false;
								bool find = false;
								for (int m = 0; m < units.size(); ++m) {
									for (int n = 0; n < 住户登记表.size(); ++n) {
										if (units[m]->Test_name(住户登记表[n])) {
											find = true;
											break;
										}
									}
									if (find)break;
								}
								if (find) {
									msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
									if (msgs.funcs[i].buttons[j].open) {
										msgs.move = true;
										msgs.setmass = false;
										msgs.build = 0;
									}
									else msgs.move = false;
								}
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 2) {
							if (!hcountry.develop || FindStation("收起")) { musicer.playsound(26); msgs.funcs[i].buttons[0].open = false; BuildingClear(m, lked, hcountry, units); DestroyBuildingMsgRes(); }
							else {
								if (msgs.funcs[i].buttons[j].secfunc == 0) msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
								else if (msgs.funcs[i].buttons[0].open) {
									if (msgs.funcs[i].buttons[j].secfunc < 10) {
										if (建造点数 > 0) {
											for (int n = 1; n < msgs.funcs[i].buttons.size(); ++n) msgs.funcs[i].buttons[n].open = false;
											msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
											if (msgs.funcs[i].buttons[j].open) {
												msgs.build = msgs.funcs[i].buttons[j].secfunc;
												msgs.move = false;
												msgs.setmass = false;
											}
										}
									}
									else {
										int mask = msgs.funcs[i].buttons[j].secfunc % 10;
										BuildingErase(mask, m, lked, hcountry, units);
										if (待建列表.empty())DestroyBuildingMsgRes();
									}
								}
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 3) {
							if (!TestGameModeToFunc(3) || FindStation("收起")) { musicer.playsound(26); msgs.funcs[i].buttons[0].open = false; AQClear(m, lked, hcountry, units); DestroyTrainMsgRes(); }
							else {
								if (msgs.funcs[i].buttons[j].secfunc == 0) {
									msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
									if (j == 1 && msgs.funcs[i].buttons[j].open) {
										msgs.setmass = true;
										msgs.build = 0;
										msgs.move = false;
									}
								}
								else if (msgs.funcs[i].buttons[0].open) {
									if (msgs.funcs[i].buttons[j].secfunc < 10) {
										if (aq.empty()) {
											addTrain(msgs.funcs[i].buttons[j].secfunc);
											AddStation("等待");
										}
									}
									else { AQPop(hcountry, units); DestroyTrainMsgRes(); }
								}
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 4) {
							if (FindStation("收起")) { musicer.playsound(26); msgs.funcs[i].buttons[0].open = false; DelStation("维修"); DestroyFixMsgRes(); }
							else {
								msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
								if (msgs.funcs[i].buttons[0].open)AddStation("维修");
								else { DelStation("维修"); DestroyFixMsgRes(); }
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 5) {
							if (!TestGameModeToFunc(5) || !hcountry.develop || unit.等级 >= 10 || FindStation("等待") || FindStation("单位训练") || FindStation("收起")) {
								musicer.playsound(26); msgs.funcs[i].buttons[0].open = false; UPGARDE::upgardeStop(hcountry); UPGARDE::DestroyUpgardeMsgRes();
							}
							else {
								msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
								if (msgs.funcs[i].buttons[0].open)AddStation("升级");
								else { UPGARDE::upgardeStop(hcountry); UPGARDE::DestroyUpgardeMsgRes(); }
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 6) {
							if (!TestGameModeToFunc(6)) { musicer.playsound(26); msgs.funcs[i].buttons[0].open = false; pack_up_Stop(units); DestroyPackupMsgRes(); }
							else {
								msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
								if (msgs.funcs[i].buttons[0].open) {
									for (int m = 0; m < msgs.funcs.size(); ++m)for (int n = 0; n < msgs.funcs[m].buttons.size(); ++n)if (m != i && n != j)msgs.funcs[m].buttons[n].open = false;
									AddStation("收起");
									{
										if (FindStation("升级")) { UPGARDE::upgardeStop(hcountry); DestroyUpgardeMsgRes(); }
										if (FindStation("维修")) { DelStation("维修"); DestroyFixMsgRes(); }
										if (FindStation("建造")) { BUILDING::BuildingClear(m, lked, hcountry, units); DestroyBuildingMsgRes(); }
										if (FindStation("等待")) { DelStation("等待"); DestroyTrainMsgRes(); }
										if (FindStation("单位训练")) { TRAIN::AQClear(m, lked, hcountry, units); DestroyTrainMsgRes(); }
										for (int n = 1; n < msgs.funcs.size(); ++n) {
											if (n == i)continue;
											for (int m = 0; m < msgs.funcs[n].buttons.size(); ++m) {
												msgs.funcs[n].buttons[m].open = false;
												msgs.funcs[n].buttons[m].HightLight = false;
											}
										}
									}
								}
								else { pack_up_Stop(units); DestroyPackupMsgRes(); }
							}
						}
					}
				}
			}
		}
	}
	if (rbp.num == 2) {
		for (int i = 0; i < msgs.funcs.size(); ++i) {
			for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
				msgs.funcs[i].buttons[j].HightLight = false;
				if (msgs.funcs[i].buttons[j].open)msgs.funcs[i].buttons[j].HightLight = true;
				if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect))msgs.funcs[i].buttons[j].HightLight = true;
			}
		}
	}
	return 0;
}
void 主城::DestroyMsgRes() {
	for (int i = 0; i < msgs.simpletexts.size(); ++i)if (msgs.simpletexts[i])SDL_DestroyTexture(msgs.simpletexts[i]);
	for (int i = 0; i < msgs.texts.size(); ++i)if (msgs.texts[i])SDL_DestroyTexture(msgs.texts[i]);
	for (int i = 0; i < msgs.funcs.size(); ++i)
		for (int n = 0; n < msgs.funcs[i].texts.size(); ++n) if (msgs.funcs[i].texts[n])SDL_DestroyTexture(msgs.funcs[i].texts[n]);
	msgs = {};
	DestroyAttackMsgRes();
	DestroyBuildingMsgRes();
	DestroyTrainMsgRes();
	DestroyFixMsgRes();
	DestroyUpgardeMsgRes();
	DestroyPackupMsgRes();
	DestroyClearMsgRes();
}
void 主城::ClearMapMsg(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	MAPLOCK_UNIQUE;
	m[unit.坐标.y][unit.坐标.x].build_num = 0;
	if (m[unit.坐标.y][unit.坐标.x].army_num)return;
	m[unit.坐标.y][unit.坐标.x].fri = 0;
	if (!sets.testCampTrue(sets.returnSelfmask(), unit.类功能.fri))return;
	for (int i = unit.坐标.y - 1; i <= unit.坐标.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
		if (i < 0)continue;
		for (int j = unit.坐标.x - 1; j <= unit.坐标.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
			if (j < 0)continue;
			lked[i][j].visit = m[i][j].visit = 0;
		}
	}
	for (int i = unit.坐标.y - 4; i <= unit.坐标.y + 4 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
		if (i < 0)continue;
		for (int j = unit.坐标.x - 4; j <= unit.坐标.x + 4 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
			if (j < 0)continue;
			m[i][j].restriOfb2 = 0;
			m[i][j].restriOfbother = 0;
		}
	}
	MAPUNLOCK;
	BuildingClear(m, lked, hcountry, units);
}
void 主城::ClearAction(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (FindStation("升级")) { UPGARDE::upgardeStop(hcountry); }
	if (FindStation("维修")) { DelStation("维修"); }
	if (FindStation("建造")) { BUILDING::BuildingClear(m, lked, hcountry, units); }
	if (FindStation("等待")) { DelStation("等待"); }
	if (FindStation("单位训练")) { TRAIN::AQClear(m, lked, hcountry, units); }
	if (FindStation("收起")) { pack_up_Stop(units); }
}

bool 主城::chargeLivehumans() {
	if (unit.人力 != 0)return true;
	return false;
}

vector<string> 主城::returnlist() {
	return 住户登记表;
}
void 主城::setNameList(string name) {
	住户登记表.emplace_back(name);
}
bool 主城::popNameList(string name) {
	for (int i = 0; i < 住户登记表.size(); ++i) {
		if (住户登记表[i] == name) {
			住户登记表.erase(住户登记表.begin() + i);
			return true;
		}
	}
	return false;
}

bool 主城::chargeProblemOfClear(vector<vector<MAP>>& m, Mapmsg& mapmsg) {
	if (unit.上限血量 / unit.血量 >= 4) {//受到威胁时收起主城逃跑
		for (int i = unit.坐标.y - 2; i <= unit.坐标.y + 2 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = unit.坐标.x - 2; j <= unit.坐标.x + 2 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				MAPLOCK_GUARD;
				if (m[i][j].army_num != 0 && m[i][j].fri != unit.类功能.fri)return true;
			}
		}
	}

}
bool 主城::chargeRes(HCountry& hcountry, int num) {
	if (unit.等级 == 10)return false;
	if (hcountry.库存资源.食物 >= abs(unit.等级 * 生产消耗集[16].食物) &&
		hcountry.库存资源.木材 >= abs(unit.等级 * 生产消耗集[16].木材) &&
		hcountry.库存资源.石材 >= abs(unit.等级 * 生产消耗集[16].石材) &&
		hcountry.库存资源.贝壳 >= abs(unit.等级 * 生产消耗集[16].贝壳) &&
		numOfgame >= 10 + (unit.等级 + 1) + unit.等级 * num)return true;
	else return false;
}
void 主城::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	vector<vector<bool>>& plants, HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway) {
	if (unit.类功能.gm == numOfgame)return;
	//出生坐标 = unit.坐标
	if (TestGameModeToFunc_ai()) {
		if (待建列表.empty() && !FindStation("收起")) {
			chargeStatueOfMaincity(m, lked, houserbp, plants, mapmsg, hcountry, units);
		}
		if (FindStation("收起")) {
			收起(m, lked, houserbp, mapmsg, plants, hcountry, units, countryway);
			return;
		}
	}
	if (hcountry.develop) {
		FlashBuildingState(m, units);
		building(m, builded, lked, houserbp, plants, hcountry, mapmsg, units, true);
		if (!待建列表.empty() && !FindStation("建造"))AddStation("建造");
		building(m, builded, lked, houserbp, plants, hcountry, mapmsg, units, false);
		if (待建列表.empty() && FindStation("建造"))DelStation("建造");
		if ((chargeRes(hcountry, numOfgm) && (!FindStation("维修") && !FindStation("拆除"))) || FindStation("升级"))UPGARDE::升级(hcountry, units);
	}
	if ((unit.血量 * 3 <= unit.上限血量 && (!FindStation("升级") && !FindStation("拆除"))) || FindStation("维修")) FIX::维修(hcountry);
	{
		if (!aq.empty() && (FindStation("待命") || 当前人数 < 单位集[aq.front().armynum - 1].人力))AddStation("征兵");
		if (FindStation("征兵"))CONSCRIPTION::征兵(units, hcountry);
		if (FindStation("等待") && waitmans >= 单位集[aq.front().armynum - 1].人力)chargehuman(units, hcountry);
		if (FindStation("单位训练"))TRAIN::训练(m, builded, lked, mapmsg, hcountry, units, af);
	}
	if (FindStation("拆除"))CLEAR::拆除();
	if (unit.类功能.gm + 1 == numOfgame) {
		unit.类功能.gm++;
		建造点数 = 2;
	}
}
void 主城::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
	vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, SDL_Renderer* rend, TTF_Font* font, bool mask) {
	if (!aq.empty()) {
		if (FindStation("等待"))chargehuman(units, hcountry, true);
	}
	if (hcountry.develop) FlashBuildingState(m, units);
	if (unit.类功能.gm + 1 == numOfgame) {
		if (FindStation("收起")) {//这里做一个缺人的图标和一个有建造建筑不能收起的提示图标
			if (待建列表.empty() || chargeLivehumans())
				收起(m, lked, houserbp, plants, hcountry, units, countryway);
			return;
		}
		if (hcountry.develop) {
			if (!待建列表.empty())building(m, builded, lked, houserbp, plants, hcountry, units);
			if (FindStation("升级"))UPGARDE::升级(rend, font, hcountry, units);
		}
		if (FindStation("维修")) FIX::维修(hcountry);
		if (!aq.empty()) {
			if (FindStation("单位训练"))TRAIN::训练(m, builded, lked, hcountry, units, af);
		}
		unit.类功能.gm++;
	}
}



民房::民房(ifstream& ifs) {
	Load(ifs);
	unit_am.unitnum = 2;
	unit_am.kind = 1;
}
民房::民房(Build b, int fri) {
	create(b, fri);
	unit.name = "民房";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 2;
	unit.上限人力 = unit.人力 = b.人力;
}
民房::民房(Build b, int fri, int unitclass, HCountry& hcountry) {
	create(b, fri);
	unit.name = "民房";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 2;
	unit.上限人力 = b.人力;
	unit.人力 = 0;
	int num = unit.等级;
	while (unitclass > num) { UPGARDE::升级(hcountry); unitclass--; }
}
民房::民房(Build b, vector<string>manlist, int nowAllman, string name, int level, int fri) {
	create(b, fri);
	unit.name = name;
	unit.等级 = level;
	if (level % 3 == 0)unit.防御 += 1;
	unit_am.unitnum = unit.unit_num = 2;
	for (int i = 1; i < level; ++i)unit.血量 *= 1.2;
	unit.上限血量 = unit.血量;
	unit.人力 = -nowAllman;
	unit.上限人力 = -(5 + (level - 1) * 2);
	住户登记表 = manlist;
}
void 民房::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver) {}
void 民房::拆除(vector<shared_ptr<UNIT>>& units) {
	if (unit.类功能.gm + 1 == numOfgame) {
		unit.血量 -= 10;
		if (unit.血量 <= 0) {
			AddStation("删除");
			for (string str : 住户登记表) {
				for (int i = 0; i < units.size(); ++i) {
					if (str == units[i]->return_unit().name) {
						if (equalRBP(units[i]->return_unit().坐标, unit.坐标) && units[i]->FindStation("休息"))
							units[i]->命令("删除");
						break;
					}
				}
			}
		}
	}
}
void 民房::收起(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, Mapmsg& mapmsg,
	vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<vector<bool>>& countryway) {
	if (numOfgame == unit.类功能.gm + 1) {
		if (!human_empty)chargeSelfHuman(m, lked, hcountry, units);
		if (PACK_UP::拆除(true)) {
			int human = 0;
			vector<string>listOfmove;
			for (int i = units.size() - 1; i >= 0; --i) {
				auto ping = dynamic_cast<平民*>(units[i].get());
				if (ping != nullptr)if (ping->return_unit().类功能.kind == "单位" && equalRBP(ping->returnROOT(), unit.坐标) &&
					equalRBP(ping->return_unit().坐标, unit.坐标) && ping->FindStation("休息")) {
					human++;
					listOfmove.emplace_back(ping->return_unit().name);
					units.erase(units.begin() + i);
					hcountry.总单位.armynum[7]--;
				}
			}
			Army a = 单位集[9];
			a.坐标.x = unit.坐标.x;
			a.坐标.y = unit.坐标.y;
			a.坐标.num = 0;
			MAPLOCK_UNIQUE;
			m[a.坐标.y][a.坐标.x].armyvalue++;
			hcountry.总单位.armynum[9]++;
			hcountry.总人口.上限 -= listOfmove.size();
			hcountry.总人口.总数 -= listOfmove.size();
			hcountry.总人口.空闲 -= listOfmove.size();			
			if (m[unit.坐标.y][unit.坐标.x].visit && chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT)) musicer.playsound(14, unit.类功能.fri == sets.returnSelfmask());
			MAPUNLOCK;
			units.emplace_back(make_shared<民房工程队>(a, end, human, 住户登记表, listOfmove, unit.name, unit.等级, unit.类功能.fri));
			sets.setGameStatic_train(unit.类功能.fri - 1, 1);
			ClearWhattodo();
			AddStation("删除");
			int place = 0;
			for (int i = houserbp.size() - 1; i >= 0; --i) {
				if (equalRBP(unit.坐标, houserbp[i].msg.house)) {
					houserbp.erase(houserbp.begin() + i);
					place = i;
					break;
				}
			}
			clearthehousearea(m, houserbp, plants, place, countryway);
		}
		else if (unit.人力 == 0) chargeSelfHuman(m, lked, hcountry, units);
		unit.类功能.gm++;
	}
}
void 民房::收起(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
	HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<vector<bool>>& countryway) {
	if (numOfgame == unit.类功能.gm + 1) {
		if (chargeSelfHuman_player(m, units)) {
			if (CLEAR::拆除()) {
				int human = 0;
				vector<string>listOfmove;
				for (int i = units.size() - 1; i >= 0; --i) {
					auto ping = dynamic_cast<平民*>(units[i].get());
					if (ping != nullptr)if (ping->return_unit().类功能.kind == "单位" && equalRBP(ping->returnROOT(), unit.坐标) &&
						equalRBP(ping->return_unit().坐标, unit.坐标) && ping->FindStation("休息")) {
						human++;
						listOfmove.emplace_back(ping->return_unit().name);
						units.erase(units.begin() + i);
						hcountry.总单位.armynum[7]--;
					}
				}
				Army a = 单位集[9];
				a.坐标.x = unit.坐标.x;
				a.坐标.y = unit.坐标.y;
				a.坐标.num = 0;
				sets.chatbar.PushChar(u8"民房收起，组成了工程队:" + 单位集[9].name, 1, 0, a.坐标);
				if (chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT)) musicer.playsound(14, unit.类功能.fri == sets.returnSelfmask());
				MAPLOCK_UNIQUE;
				m[a.坐标.y][a.坐标.x].army_num = 10;
				m[a.坐标.y][a.坐标.x].armyvalue++;
				MAPUNLOCK;
				hcountry.总单位.armynum[9]++;
				hcountry.总人口.上限 -= listOfmove.size();
				hcountry.总人口.总数 -= listOfmove.size();
				hcountry.总人口.空闲 -= listOfmove.size();
				units.emplace_back(make_shared<民房工程队>(a, end, human, 住户登记表, listOfmove, unit.name, unit.等级, unit.类功能.fri));
				sets.setGameStatic_train(unit.类功能.fri - 1, 1);
				ClearWhattodo();
				AddStation("删除");
				int place = 0;
				for (int i = houserbp.size() - 1; i >= 0; --i) {
					if (equalRBP(unit.坐标, houserbp[i].msg.house)) {
						houserbp.erase(houserbp.begin() + i);
						place = i;
						break;
					}
				}
				clearthehousearea(m, houserbp, plants, place, countryway);
			}
		}
		unit.类功能.gm++;
	}
}
void 民房::CreateCivilian(HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	int value = 住户登记表.size();
	for (int i = 0; i < abs(unit.上限人力) - value; ++i) {
		unit.人力 -= 1;
		Army a = 单位集[7];
		a.坐标 = unit.坐标;
		units.emplace_back(make_shared<平民>(a, 0, units, unit.类功能.fri));
		hcountry.总单位.armynum[7]++;
		hcountry.总人口.上限++;
		hcountry.总人口.总数++;
		hcountry.总人口.空闲++;
		sets.setGameStatic_get_civilian(unit.类功能.fri - 1, 1);
	}
}
void 民房::Save(ofstream& ofs) {
	ofs.write((const char*)&unit_am, sizeof(unit_am));
	unit.Save(ofs);
	UPGARDE::Save_func(ofs);
	PACK_UP::Save_func(ofs);

	累计消耗.Save(ofs);

	size_t size = 住户登记表.size();
	ofs.write((const char*)&size, sizeof(size));
	for (const string& str : 住户登记表) {
		size = str.size();
		ofs.write((const char*)&size, sizeof(size));
		ofs.write(str.data(), size);
	}
}
void 民房::Load(ifstream& ifs) {
	unit.Load(ifs);
	UPGARDE::Load_func(ifs);
	PACK_UP::Load_func(ifs);

	累计消耗.Load(ifs);

	size_t size;
	ifs.read((char*)&size, sizeof(size));
	住户登记表.resize(size);
	for (string& str : 住户登记表) {
		ifs.read((char*)&size, sizeof(size));
		str.resize(size);
		ifs.read(&str[0], size);
	}
}

bool 民房::TestGameModeToFunc(int func) {
	if (sets.returnGamemsg().mode == 1 && sets.returnEdtmsg().isLockmap) {
		if (func == 4) {
			if (sets.returnEdtmsg().passmask < 3) return false;
			else return true;
		}
	}
	return true;
}
void 民房::DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	rec.x += OSIZE / 20;
	DrawBasicMsg(rend, rec, top, down);
	if (msgs.funcs.empty())PushButtons(rend);
	for (int i = 1; i < msgs.funcs.size(); ++i) {
		if (msgs.funcs[i].texts.empty())msgs.funcs[i].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[i].buttons.size(); ++n) {
			if (msgs.funcs[i].buttons[n].secfunc != 0) break;
			if (msgs.funcs[i].buttons[n].HightLight)print_portion(rend, img_more_button[4], msgs.funcs[i].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[3], msgs.funcs[i].buttons[n].rect, top, down);
			msgs.funcs[i].buttons[n].rect.x = rec.x + OSIZE * n;
			msgs.funcs[i].buttons[n].rect.y = rec.y;
			SDL_Rect rect = msgs.funcs[i].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[i].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[i].texts[n], rect, top, down);
		}
		rec.y += msgs.funcs[i].buttons[0].rect.h;
		if (msgs.funcs[i].buttons[0].func == 1 && msgs.funcs[i].buttons[0].open) { vector<string>names = 住户登记表; DrawUnitDispatchMsg(rend, rec, top, down, names, hcountry, units, i); }
		else if (msgs.funcs[i].buttons[0].func == 2 && msgs.funcs[i].buttons[0].open) { DrawFixMsg(rend, rec, top, down, i); }
		else if (msgs.funcs[i].buttons[0].func == 3 && msgs.funcs[i].buttons[0].open) { UPGARDE::DrawUpgardeMsg(rend, rec, top, down, i); }
		else if (msgs.funcs[i].buttons[0].func == 4 && msgs.funcs[i].buttons[0].open) { DrawPackupMsg(rend, rec, top, down); }
		else if (msgs.funcs[i].buttons[0].func == 5 && msgs.funcs[i].buttons[0].open) { DrawClearMsg(rend, rec, top, down); }
	}
	{
		if (msgs.funcs[0].texts.empty())msgs.funcs[0].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[0].buttons.size(); ++n) {
			if (msgs.funcs[0].buttons[n].HightLight)print_portion(rend, img_more_button[14], msgs.funcs[0].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[13], msgs.funcs[0].buttons[n].rect, top, down);
			SDL_Rect rect = msgs.funcs[0].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[0].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[0].texts[n], rect, top, down);
		}
	}
}
int 民房::TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect) {
	if (rbp.x > 3 * OSIZE) {
		if (rbp.num == 1) {
			if (msgs.move) {
				for (int i = 0; i < msgs.funcs.size(); ++i)if (msgs.funcs[i].buttons[0].func == 1) {
					setunitMove(sets.returnURBP(), m, lked, 住户登记表, units, i);
					for (int j = 2; j < msgs.funcs[i].buttons.size(); ++j)msgs.funcs[i].buttons[j].open = false;
					break;
				}
				msgs.move = false;
			}
		}
	}
	else if (equalRBPs(rbp, rect)) {
		if (rbp.num == 1) {
			for (int i = 0; i < msgs.funcs.size(); ++i) {
				for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
					if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect)) {
						musicer.playsound(1);
						if (msgs.funcs[i].buttons[j].func == -1) {
							ClearSecs();
							return 1;
						}
						else if (msgs.funcs[i].buttons[j].func == 1) {
							if (msgs.funcs[i].buttons[j].secfunc == 0) {
								if (j == 0) {
									msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
									if (!msgs.funcs[i].buttons[j].open) for (int n = 2; n < msgs.funcs[i].buttons.size(); ++n) msgs.funcs[i].buttons[n].open = false;
								}
								else if (j == 1) {
									for (int i = 0; i < units.size(); ++i) {
										for (int n = 0; n < 住户登记表.size(); ++n) {
											if (units[i]->Test_mask() == 8 && units[i]->Test_name(住户登记表[n]) && !units[i]->FindStation("训练") && !units[i]->FindStation("休息")) {
												if (units[i]->FindStation("工作")) {
													for (int j = 0; j < units.size(); ++j) {
														if (units[j]->Test_kind() == 2 && units[j]->Test_rbp(units[i]->return_unit().坐标) && units[j]->Test_name(units[i]->return_unit().other_id)) {
															units[j]->changeman(-1);
															if (units[j]->return_unit().人力 == 0) {
																units[j]->命令("待命");
																units[j]->DelStation("生产");
															}
															break;
														}
													}
												}
												else if (units[i]->FindStation("驻扎")) units[i]->TidyingUp(m, units);
												else if (units[i]->FindStation("赴职")) {
													for (int j = 0; j < units.size(); ++j) {
														if (units[j]->Test_kind() == 2 && units[j]->Test_name(units[i]->return_unit().other_id)) {
															if (units[j]->return_unit().人力 == 0) {
																units[j]->命令("待命");
																units[j]->DelStation("等待");
															}
															else {
																auto ping = dynamic_cast<RECRUIT*>(units[i].get());
																if (ping != nullptr)ping->setisRecruit();
															}
															break;
														}
													}
												}
												else if (units[i]->FindStation("服役") || units[i]->FindStation("赴役")) {
													for (int j = 0; j < units.size(); ++j) {
														if (units[j]->Test_kind() == 2 && units[j]->Test_mask() == 1) {
															auto ping = dynamic_cast<BUILDING*>(units[i].get());
															if (ping != nullptr)ping->setFalseOfBuild(units[i]->return_unit().坐标);
															break;
														}
													}
												}
												units[i]->setbackhome(m, lked);
											}
										}
									}
								}
							}
							else if (msgs.funcs[i].buttons[0].open) {
								for (int n = 2; n < msgs.funcs[i].buttons.size(); ++n) msgs.funcs[i].buttons[n].open = false;
								bool find = false;
								for (int m = 0; m < units.size(); ++m) {
									for (int n = 0; n < 住户登记表.size(); ++n) {
										if (units[m]->Test_name(住户登记表[n])) {
											find = true;
											break;
										}
									}
									if (find)break;
								}
								if (find) {
									msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
									if (msgs.funcs[i].buttons[j].open) {
										msgs.move = true;
										msgs.setmass = false;
										msgs.build = 0;
									}
									else msgs.move = false;
								}
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 2) {
							if (FindStation("收起") || FindStation("拆除")) { musicer.playsound(26); msgs.funcs[i].buttons[0].open = false; DelStation("维修"); DestroyFixMsgRes(); }
							else {
								msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
								if (msgs.funcs[i].buttons[0].open)AddStation("维修");
								else { DelStation("维修"); DestroyFixMsgRes(); }
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 3) {
							if (!hcountry.develop || FindStation("等待") || FindStation("单位训练") || FindStation("收起") || FindStation("拆除")) {
								musicer.playsound(26); msgs.funcs[i].buttons[0].open = false; UPGARDE::upgardeStop(hcountry); UPGARDE::DestroyUpgardeMsgRes();
							}
							else {
								msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
								if (msgs.funcs[i].buttons[0].open) {
									if (chargeRes(hcountry, true))AddStation("升级");
									else msgs.funcs[i].buttons[0].open = false;
								}
								else { UPGARDE::upgardeStop(hcountry); UPGARDE::DestroyUpgardeMsgRes(); }
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 4) {
							if (!TestGameModeToFunc(4)) { musicer.playsound(26); msgs.funcs[i].buttons[0].open = false; pack_up_Stop(units); DestroyPackupMsgRes(); }
							else {
								msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
								if (msgs.funcs[i].buttons[0].open) {
									for (int m = 0; m < msgs.funcs.size(); ++m)for (int n = 0; n < msgs.funcs[m].buttons.size(); ++n)if (m != i && n != j)msgs.funcs[m].buttons[n].open = false;
									AddStation("收起");
									{
										if (FindStation("升级")) { UPGARDE::upgardeStop(hcountry); DestroyUpgardeMsgRes(); }
										if (FindStation("维修")) { DelStation("维修"); DestroyFixMsgRes(); }
										if (FindStation("拆除")) { DelStation("拆除"); DestroyClearMsgRes(); }
									}
								}
								else { pack_up_Stop(units); DestroyPackupMsgRes(); }
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 5) {
							msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
							if (msgs.funcs[i].buttons[0].open) {
								for (int m = 0; m < msgs.funcs.size(); ++m)for (int n = 0; n < msgs.funcs[m].buttons.size(); ++n)if (m != i && n != j)msgs.funcs[m].buttons[n].open = false;
								AddStation("拆除");
								{
									if (FindStation("升级")) { UPGARDE::upgardeStop(hcountry); DestroyUpgardeMsgRes(); }
									if (FindStation("维修")) { DelStation("维修"); DestroyFixMsgRes(); }
									if (FindStation("收起")) { pack_up_Stop(units); DestroyPackupMsgRes(); }
								}
							}
							else { DelStation("拆除"); DestroyClearMsgRes(); }
						}
					}
				}
			}
		}
	}
	if (rbp.num == 2) {
		for (int i = 0; i < msgs.funcs.size(); ++i) {
			for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
				msgs.funcs[i].buttons[j].HightLight = false;
				if (msgs.funcs[i].buttons[j].open)msgs.funcs[i].buttons[j].HightLight = true;
				if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect))msgs.funcs[i].buttons[j].HightLight = true;
			}
		}
	}
	return 0;
}
void 民房::DestroyMsgRes() {
	for (int i = 0; i < msgs.simpletexts.size(); ++i)if (msgs.simpletexts[i])SDL_DestroyTexture(msgs.simpletexts[i]);
	for (int i = 0; i < msgs.texts.size(); ++i)if (msgs.texts[i])SDL_DestroyTexture(msgs.texts[i]);
	for (int i = 0; i < msgs.funcs.size(); ++i)
		for (int n = 0; n < msgs.funcs[i].texts.size(); ++n) if (msgs.funcs[i].texts[n])SDL_DestroyTexture(msgs.funcs[i].texts[n]);
	msgs = {};
	DestroyAttackMsgRes();
	DestroyFixMsgRes();
	DestroyUpgardeMsgRes();
	DestroyPackupMsgRes();
	DestroyClearMsgRes();
}
void 民房::ClearAction(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (FindStation("升级")) { UPGARDE::upgardeStop(hcountry); }
	if (FindStation("维修")) { DelStation("维修"); }
	if (FindStation("收起")) { pack_up_Stop(units); }
	if (FindStation("拆除")) { DelStation("拆除"); }
}

vector<string> 民房::returnlist() {
	return 住户登记表;
}
void 民房::setNameList(string name) {
	住户登记表.emplace_back(name);
}
bool 民房::popNameList(string name) {
	for (int i = 0; i < 住户登记表.size(); ++i) {
		if (住户登记表[i] == name) {
			住户登记表.erase(住户登记表.begin() + i);
			return true;
		}
	}
	return false;
}

void 民房::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	vector<vector<bool>>& plants, HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway) {
	if (unit.类功能.gm == numOfgame)return;
	if (TestGameModeToFunc_ai()) {
		if (!FindStation("收起"))chargeMapStatue(m, lked, houserbp, plants, mapmsg, hcountry, units);
		else {
			收起(m, lked, houserbp, mapmsg, plants, hcountry, units, countryway);
			return;
		}
	}
	if ((unit.血量 * 3 <= unit.上限血量 && (!FindStation("升级") && !FindStation("拆除"))) || FindStation("维修")) FIX::维修(hcountry);
	if (hcountry.develop && (chargeRes(hcountry) && (!FindStation("维修") && !FindStation("拆除"))) || FindStation("升级"))UPGARDE::升级(hcountry, units);
	if (FindStation("拆除"))CLEAR::拆除();
	if (unit.类功能.gm + 1 == numOfgame) {
		unit.类功能.gm++;
	}
}
void 民房::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, bool mask) {
	if (unit.类功能.gm + 1 == numOfgame) {
		if (FindStation("收起")) {//这里做一个缺人的图标和一个有建造建筑不能收起的提示图标
			收起(m, lked, houserbp, plants, hcountry, units, countryway);
			return;
		}
		if (FindStation("维修")) FIX::维修(hcountry);
		if (hcountry.develop && FindStation("升级"))UPGARDE::升级(hcountry, units);
		if (FindStation("拆除"))拆除(units);
		unit.类功能.gm++;
	}
}



农田::农田(ifstream& ifs) {
	Load(ifs);
	unit_am.unitnum = 3;
	unit_am.kind = 1;
}
农田::农田(Build b, int fri) {
	create(b, fri);
	unit.name = "农田";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 3;
	unit.上限人力 = b.人力;
	unit.人力 = 0;
}
农田::农田(Build b, int fri, int unitclass, HCountry& hcountry) {
	create(b, fri);
	unit.name = "农田";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 3;
	unit.上限人力 = b.人力;
	unit.人力 = 0;
}
void 农田::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver) {
	if (unit.人力 == 0 || !FindStation("生产"))return;
	Resource used = returnRes();
	hcountry.SetFood(used.食物 / 4);
	sets.setGameStatic_food(unit.类功能.fri - 1, used.食物 / 4);
	if (hcountry.库存资源.食物 > hcountry.资源库存上限.食物)hcountry.库存资源.食物 = hcountry.资源库存上限.食物;
	if (numOfgame % 4 == 1)seed = true;
}
void 农田::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver) {
	if (unit.人力 == 0 || !FindStation("生产"))return;
	if (numOfgame % 4 == 1)seed = true;
	if (seed && numOfgame % 4 == 3 && unit.类功能.gm == numOfgame) {
		Resource used = returnRes();
		{
			used.食物 > 0 ? hcountry.回合生产.食物 += used.食物 : used.食物 < 0 ? hcountry.回合消耗.食物 += used.食物 : 0;
		}
	}
}
void 农田::DrawPhoto(SDL_Renderer* rend) {
	SDL_Rect rect = { sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (unit.坐标.y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE };
	if (rect.x <= 3 * OSIZE - SIZE || rect.x >= (sets.returnMapmsg().NW) * SIZE + 3 * OSIZE || rect.y <= -SIZE || rect.y >= sets.returnMapmsg().NT * SIZE)return;
	if (seed) {
		if (numOfgame % 4 == 2)Drawpng(rend, img_build[5], rect);
		else if (numOfgame % 4 == 3)Drawpng(rend, img_build[4], rect);
		else Drawpng(rend, img_build[6], rect);
	}
	else Drawpng(rend, img_build[6], rect);
	Drawpng(rend, img_Flag[(unit.类功能.fri - 1) * 9 + (unit.unit_num - 1)], rect);
	if (numOfgame % 4 == 0)seed = false;
}
bool 农田::Stop_do(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (FindStation("等待") || FindStation("生产") || unit.人力 > 0) {
		for (int i = 0; i < units.size(); ++i) {
			if (units[i]->Test_kind() == 1 && units[i]->Test_rbp(unit.坐标) && FindStation("工作")) {
				units[i]->setbackhome(m, lked);
			}
		}
		if (unit.人力 == 0) ClearWhattodo();
	}
	return true;
}
void 农田::Save(ofstream& ofs) {
	ofs.write((const char*)&unit_am, sizeof(unit_am));
	unit.Save(ofs);
	RECRUIT::Save_func(ofs);
	累计消耗.Save(ofs);
	ofs.write((const char*)&seed, sizeof(seed));
}
void 农田::Load(ifstream& ifs) {
	unit.Load(ifs);
	RECRUIT::Load_func(ifs);
	累计消耗.Load(ifs);
	ifs.read((char*)&seed, sizeof(seed));
}

void 农田::DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	rec.x += OSIZE / 20;
	DrawBasicMsg(rend, rec, top, down);
	if (msgs.funcs.empty())PushButtons(rend);
	for (int i = 1; i < msgs.funcs.size(); ++i) {
		if (msgs.funcs[i].texts.empty())msgs.funcs[i].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[i].buttons.size(); ++n) {
			if (msgs.funcs[i].buttons[n].secfunc != 0) break;
			if (msgs.funcs[i].buttons[n].HightLight)print_portion(rend, img_more_button[4], msgs.funcs[i].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[3], msgs.funcs[i].buttons[n].rect, top, down);
			msgs.funcs[i].buttons[n].rect.x = rec.x + OSIZE * n;
			msgs.funcs[i].buttons[n].rect.y = rec.y;
			SDL_Rect rect = msgs.funcs[i].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[i].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[i].texts[n], rect, top, down);
		}
		rec.y += msgs.funcs[i].buttons[0].rect.h;
		if (msgs.funcs[i].buttons[0].func == 1 && msgs.funcs[i].buttons[0].open) {
			vector<string>names = {};
			for (int i = 0; i < units.size(); ++i)
				if (units[i]->Test_rbp(unit.坐标) && units[i]->Test_mask() == 8 && units[i]->FindStation("工作"))names.emplace_back(units[i]->return_unit().name);
			DrawUnitDispatchMsg(rend, rec, top, down, names, units, i);
		}
		else if (msgs.funcs[i].buttons[0].func == 2 && msgs.funcs[i].buttons[0].open) { DrawFixMsg(rend, rec, top, down, i); }
		else if (msgs.funcs[i].buttons[0].func == 3 && msgs.funcs[i].buttons[0].open) { DrawClearMsg(rend, rec, top, down); }
	}
	{
		if (msgs.funcs[0].texts.empty())msgs.funcs[0].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[0].buttons.size(); ++n) {
			if (msgs.funcs[0].buttons[n].HightLight)print_portion(rend, img_more_button[14], msgs.funcs[0].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[13], msgs.funcs[0].buttons[n].rect, top, down);
			SDL_Rect rect = msgs.funcs[0].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[0].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[0].texts[n], rect, top, down);
		}
	}
}
int 农田::TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect) {
	if (rbp.x > 3 * OSIZE) {
		if (rbp.num == 1) {
			if (msgs.move) {
				for (int i = 0; i < msgs.funcs.size(); ++i)if (msgs.funcs[i].buttons[0].func == 1) {
					vector<string>names = {};
					for (int i = 0; i < units.size(); ++i)
						if (units[i]->Test_rbp(unit.坐标) && units[i]->Test_mask() == 8 && units[i]->FindStation("工作"))names.emplace_back(units[i]->return_unit().name);
					setunitMove(sets.returnURBP(), m, lked, names, units, i);
					for (int j = 2; j < msgs.funcs[i].buttons.size(); ++j)msgs.funcs[i].buttons[j].open = false;
					break;
				}
				msgs.move = false;
			}
		}
	}
	else if (equalRBPs(rbp, rect)) {
		if (rbp.num == 1) {
			for (int i = 0; i < msgs.funcs.size(); ++i) {
				for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
					if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect)) {
						musicer.playsound(1);
						if (msgs.funcs[i].buttons[j].func == -1) {
							ClearSecs();
							return 1;
						}
						else if (msgs.funcs[i].buttons[j].func == 1) {
							if (msgs.funcs[i].buttons[j].secfunc == 0) {
								msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
								if (!msgs.funcs[i].buttons[j].open) for (int n = 2; n < msgs.funcs[i].buttons.size(); ++n) msgs.funcs[i].buttons[n].open = false;
							}
							else if (msgs.funcs[i].buttons[0].open) {
								for (int n = 1; n < msgs.funcs[i].buttons.size(); ++n) msgs.funcs[i].buttons[n].open = false;
								msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
								if (msgs.funcs[i].buttons[j].open) {
									msgs.move = true;
									msgs.setmass = false;
									msgs.build = 0;
								}
								else msgs.move = false;
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 2) {
							if (FindStation("拆除")) { musicer.playsound(26); msgs.funcs[i].buttons[0].open = false; DelStation("维修"); DestroyFixMsgRes(); }
							else {
								msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
								if (msgs.funcs[i].buttons[0].open)AddStation("维修");
								else { DelStation("维修"); DestroyFixMsgRes(); }
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 3) {
							msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
							if (msgs.funcs[i].buttons[0].open) {
								for (int m = 0; m < msgs.funcs.size(); ++m)for (int n = 0; n < msgs.funcs[m].buttons.size(); ++n)if (m != i && n != j)msgs.funcs[m].buttons[n].open = false;
								AddStation("拆除");
								{ if (FindStation("维修")) { DelStation("维修"); DestroyFixMsgRes(); } }
							}
							else { DelStation("拆除"); DestroyClearMsgRes(); }
						}
					}
				}
			}
		}
	}
	if (rbp.num == 2) {
		for (int i = 0; i < msgs.funcs.size(); ++i) {
			for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
				msgs.funcs[i].buttons[j].HightLight = false;
				if (msgs.funcs[i].buttons[j].open)msgs.funcs[i].buttons[j].HightLight = true;
				if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect))msgs.funcs[i].buttons[j].HightLight = true;
			}
		}
	}
	return 0;
}
void 农田::DestroyMsgRes() {
	for (int i = 0; i < msgs.simpletexts.size(); ++i)if (msgs.simpletexts[i])SDL_DestroyTexture(msgs.simpletexts[i]);
	for (int i = 0; i < msgs.texts.size(); ++i)if (msgs.texts[i])SDL_DestroyTexture(msgs.texts[i]);
	for (int i = 0; i < msgs.funcs.size(); ++i)
		for (int n = 0; n < msgs.funcs[i].texts.size(); ++n) if (msgs.funcs[i].texts[n])SDL_DestroyTexture(msgs.funcs[i].texts[n]);
	msgs = {};
	for (int i = 0; i < attackmsg.attacktexts.size(); ++i)if (attackmsg.attacktexts[i])SDL_DestroyTexture(attackmsg.attacktexts[i]);
	attackmsg = {};
	DestroyAttackMsgRes();
	DestroyFixMsgRes();
	DestroyClearMsgRes();
}
void 农田::ClearAction(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (FindStation("维修")) { DelStation("维修"); }
	if (FindStation("拆除")) { DelStation("拆除"); }
}
void 农田::ClearHumans(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	ClearAction(m, lked, hcountry, units);
	if (unit.人力) {
		for (int i = 0; i < units.size(); ++i) {
			if (units[i]->Test_kind() == 1 && units[i]->Test_mask() == 8 && units[i]->Test_rbp(unit.坐标) && units[i]->FindStation("工作")) {
				units[i]->setbackhome(m, lked);
				unit.人力--;
			}
			if (!unit.人力)break;
		}
	}
	unit.人力 = 0;
	ClearWhattodo();
}

void 农田::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	vector<vector<bool>>& plants, HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway) {
	if (unit.类功能.gm == numOfgame)return;
	if (FindStation("拆除")) { ClearHumans(m, lked, hcountry, units); AddStation("拆除"); CLEAR::拆除(); }
	else {
		if ((unit.血量 * 3 <= unit.上限血量 && !FindStation("拆除")) || FindStation("维修"))FIX::维修(hcountry);
		if (unit.人力 < unit.上限人力) {
			if (FindStation("待命") || FindStation("生产"))RECRUIT::招工(m, lked, hcountry, units);
		}
	}
	if (unit.类功能.gm + 1 == numOfgame) {
		unit.类功能.gm++;
	}
}
void 农田::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, bool mask) {
	if (unit.类功能.gm + 1 == numOfgame) {
		if (FindStation("维修"))FIX::维修(hcountry);
		if (unit.人力 == 0 && FindStation("拆除"))CLEAR::拆除();
		if (unit.人力 > 0 && FindStation("生产") && (seed && numOfgame % 4 == 3)) {
			Resource used = returnRes();
			hcountry.SetFood(used.食物);
		}
		unit.类功能.gm++;
	}
}



木匠坊::木匠坊(ifstream& ifs) {
	Load(ifs);
	unit_am.unitnum = 4;
	unit_am.kind = 1;
}
木匠坊::木匠坊(Build b, int fri) {
	create(b, fri);
	unit.name = "木匠坊";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 4;
	unit.上限人力 = b.人力;
	unit.人力 = 0;
}
木匠坊::木匠坊(Build b, int fri, int unitclass, HCountry& hcountry) {
	create(b, fri);
	unit.name = "木匠坊";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 4;
	unit.上限人力 = b.人力;
	unit.人力 = 0;
	int num = unit.等级;
	while (unitclass > num) { UPGARDE::升级(hcountry); unitclass--; }
}
void 木匠坊::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver) {
	if (unit.人力 == 0 || !FindStation("生产"))return;
	Resource used = returnRes();
	if ((hcountry.库存资源.食物 + hcountry.库存资源.贝壳) < abs(used.食物 + used.贝壳)) {
		hcountry.SetWood((used.木材 * (hcountry.库存资源.食物 + hcountry.库存资源.贝壳) / abs(used.食物 + used.贝壳)));
		hcountry.SetFood(used.食物);
		hcountry.SetMoney(used.贝壳);
	}
	else {
		hcountry.SetWood(used.木材);
		hcountry.SetFood(used.食物);
		hcountry.SetMoney(used.贝壳);
	}
}
void 木匠坊::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver) {
	if (unit.人力 == 0 || !FindStation("生产") || unit.类功能.gm + 1 == numOfgame)return;
	Resource used = returnRes();
	{
		unit.产耗.木材 > 0 ? hcountry.回合生产.木材 += unit.产耗.木材 : unit.产耗.木材 < 0 ? hcountry.回合消耗.木材 += unit.产耗.木材 : 0;
		unit.产耗.贝壳 > 0 ? hcountry.回合生产.贝壳 += unit.产耗.贝壳 : unit.产耗.贝壳 < 0 ? hcountry.回合消耗.贝壳 += unit.产耗.贝壳 : 0;
		unit.产耗.食物 > 0 ? hcountry.回合生产.食物 += unit.产耗.食物 : unit.产耗.食物 < 0 ? hcountry.回合消耗.食物 += unit.产耗.食物 : 0;
	}
}
bool 木匠坊::Stop_do(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (FindStation("等待") || FindStation("生产") || unit.人力 > 0) {
		for (int i = 0; i < units.size(); ++i) {
			if (units[i]->Test_kind() == 1 && units[i]->Test_rbp(unit.坐标) && FindStation("工作")) {
				units[i]->setbackhome(m, lked);
			}
		}
		if (unit.人力 == 0) ClearWhattodo();
	}
	return true;
}
void 木匠坊::Save(ofstream& ofs) {
	ofs.write((const char*)&unit_am, sizeof(unit_am));
	unit.Save(ofs);
	UPGARDE::Save_func(ofs);
	RECRUIT::Save_func(ofs);
	累计消耗.Save(ofs);
}
void 木匠坊::Load(ifstream& ifs) {
	unit.Load(ifs);
	UPGARDE::Load_func(ifs);
	RECRUIT::Load_func(ifs);
	累计消耗.Load(ifs);
}

void 木匠坊::DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	rec.x += OSIZE / 20;
	DrawBasicMsg(rend, rec, top, down);
	if (msgs.funcs.empty())PushButtons(rend);
	for (int i = 1; i < msgs.funcs.size(); ++i) {
		if (msgs.funcs[i].texts.empty())msgs.funcs[i].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[i].buttons.size(); ++n) {
			if (msgs.funcs[i].buttons[n].secfunc != 0) break;
			if (msgs.funcs[i].buttons[n].HightLight)print_portion(rend, img_more_button[4], msgs.funcs[i].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[3], msgs.funcs[i].buttons[n].rect, top, down);
			msgs.funcs[i].buttons[n].rect.x = rec.x + OSIZE * n;
			msgs.funcs[i].buttons[n].rect.y = rec.y;
			SDL_Rect rect = msgs.funcs[i].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[i].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[i].texts[n], rect, top, down);
		}
		rec.y += msgs.funcs[i].buttons[0].rect.h;
		if (msgs.funcs[i].buttons[0].func == 1 && msgs.funcs[i].buttons[0].open) {
			vector<string>names = {};
			for (int i = 0; i < units.size(); ++i)
				if (units[i]->Test_rbp(unit.坐标) && units[i]->Test_mask() == 8 && units[i]->FindStation("工作"))names.emplace_back(units[i]->return_unit().name);
			DrawUnitDispatchMsg(rend, rec, top, down, names, units, i);
		}
		else if (msgs.funcs[i].buttons[0].func == 2 && msgs.funcs[i].buttons[0].open) { DrawFixMsg(rend, rec, top, down, i); }
		else if (msgs.funcs[i].buttons[0].func == 3 && msgs.funcs[i].buttons[0].open) { UPGARDE::DrawUpgardeMsg(rend, rec, top, down, i); }
		else if (msgs.funcs[i].buttons[0].func == 4 && msgs.funcs[i].buttons[0].open) { DrawClearMsg(rend, rec, top, down); }
	}
	{
		if (msgs.funcs[0].texts.empty())msgs.funcs[0].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[0].buttons.size(); ++n) {
			if (msgs.funcs[0].buttons[n].HightLight)print_portion(rend, img_more_button[14], msgs.funcs[0].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[13], msgs.funcs[0].buttons[n].rect, top, down);
			SDL_Rect rect = msgs.funcs[0].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[0].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[0].texts[n], rect, top, down);
		}
	}
}
int 木匠坊::TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect) {
	if (rbp.x > 3 * OSIZE) {
		if (rbp.num == 1) {
			if (msgs.move) {
				for (int i = 0; i < msgs.funcs.size(); ++i)if (msgs.funcs[i].buttons[0].func == 1) {
					vector<string>names = {};
					for (int i = 0; i < units.size(); ++i)
						if (units[i]->Test_rbp(unit.坐标) && units[i]->Test_mask() == 8 && units[i]->FindStation("工作"))names.emplace_back(units[i]->return_unit().name);
					setunitMove(sets.returnURBP(), m, lked, names, units, i);
					for (int j = 2; j < msgs.funcs[i].buttons.size(); ++j)msgs.funcs[i].buttons[j].open = false;
					break;
				}
				msgs.move = false;
			}
		}
	}
	else if (equalRBPs(rbp, rect)) {
		if (rbp.num == 1) {
			for (int i = 0; i < msgs.funcs.size(); ++i) {
				for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
					if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect)) {
						musicer.playsound(1);
						if (msgs.funcs[i].buttons[j].func == -1) {
							ClearSecs();
							return 1;
						}
						else if (msgs.funcs[i].buttons[j].func == 1) {
							if (msgs.funcs[i].buttons[j].secfunc == 0) {
								msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
								if (!msgs.funcs[i].buttons[j].open) for (int n = 2; n < msgs.funcs[i].buttons.size(); ++n) msgs.funcs[i].buttons[n].open = false;
							}
							else  if (msgs.funcs[i].buttons[0].open) {
								for (int n = 1; n < msgs.funcs[i].buttons.size(); ++n) msgs.funcs[i].buttons[n].open = false;
								msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
								if (msgs.funcs[i].buttons[j].open) {
									msgs.move = true;
									msgs.setmass = false;
									msgs.build = 0;
								}
								else msgs.move = false;
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 2) {
							if (FindStation("拆除")) { musicer.playsound(26); msgs.funcs[i].buttons[0].open = false; DelStation("维修"); DestroyFixMsgRes(); }
							else {
								msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
								if (msgs.funcs[i].buttons[0].open)AddStation("维修");
								else { DelStation("维修"); DestroyFixMsgRes(); }
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 3) {
							if (!hcountry.develop || FindStation("拆除")) { musicer.playsound(26); msgs.funcs[i].buttons[0].open = false; UPGARDE::upgardeStop(hcountry); UPGARDE::DestroyUpgardeMsgRes(); }
							else {
								msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
								if (msgs.funcs[i].buttons[0].open) {
									if (chargeRes(hcountry, true))AddStation("升级");
									else msgs.funcs[i].buttons[0].open = false;
								}
								else { UPGARDE::upgardeStop(hcountry); UPGARDE::DestroyUpgardeMsgRes(); }
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 4) {
							msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
							if (msgs.funcs[i].buttons[0].open) {
								for (int m = 0; m < msgs.funcs.size(); ++m)for (int n = 0; n < msgs.funcs[m].buttons.size(); ++n)if (m != i && n != j)msgs.funcs[m].buttons[n].open = false;
								AddStation("拆除");
								{
									if (FindStation("升级")) { UPGARDE::upgardeStop(hcountry); DestroyUpgardeMsgRes(); }
									if (FindStation("维修")) { DelStation("维修"); DestroyFixMsgRes(); }
								}
							}
							else { DelStation("拆除"); DestroyClearMsgRes(); }
						}
					}
				}
			}
		}
	}
	if (rbp.num == 2) {
		for (int i = 0; i < msgs.funcs.size(); ++i) {
			for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
				msgs.funcs[i].buttons[j].HightLight = false;
				if (msgs.funcs[i].buttons[j].open)msgs.funcs[i].buttons[j].HightLight = true;
				if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect))msgs.funcs[i].buttons[j].HightLight = true;
			}
		}
	}
	return 0;
}
void 木匠坊::DestroyMsgRes() {
	for (int i = 0; i < msgs.simpletexts.size(); ++i)if (msgs.simpletexts[i])SDL_DestroyTexture(msgs.simpletexts[i]);
	for (int i = 0; i < msgs.texts.size(); ++i)if (msgs.texts[i])SDL_DestroyTexture(msgs.texts[i]);
	for (int i = 0; i < msgs.funcs.size(); ++i)
		for (int n = 0; n < msgs.funcs[i].texts.size(); ++n) if (msgs.funcs[i].texts[n])SDL_DestroyTexture(msgs.funcs[i].texts[n]);
	msgs = {};
	DestroyAttackMsgRes();
	DestroyFixMsgRes();
	DestroyUpgardeMsgRes();
	DestroyClearMsgRes();
}
void 木匠坊::ClearAction(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (FindStation("升级")) { UPGARDE::upgardeStop(hcountry); }
	if (FindStation("维修")) { DelStation("维修"); }
	if (FindStation("拆除")) { DelStation("拆除"); }
}
void 木匠坊::ClearHumans(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	ClearAction(m, lked, hcountry, units);
	if (unit.人力) {
		for (int i = 0; i < units.size(); ++i) {
			if (units[i]->Test_kind() == 1 && units[i]->Test_mask() == 8 && units[i]->Test_rbp(unit.坐标) && units[i]->FindStation("工作")) {
				units[i]->setbackhome(m, lked);
				unit.人力--;
			}
			if (!unit.人力)break;
		}
	}
	unit.人力 = 0;
	ClearWhattodo();
}

void 木匠坊::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	vector<vector<bool>>& plants, HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway) {
	if (unit.类功能.gm == numOfgame)return;
	if (FindStation("拆除")) { ClearHumans(m, lked, hcountry, units); AddStation("拆除"); CLEAR::拆除(); }
	else {
		if ((unit.血量 * 3 <= unit.上限血量 && (!FindStation("升级") && !FindStation("拆除"))) || FindStation("维修")) FIX::维修(hcountry);
		if (hcountry.develop && (chargeRes(hcountry) && (!FindStation("维修") && !FindStation("拆除"))) || FindStation("升级"))UPGARDE::升级(hcountry, units);
		if (unit.人力 < unit.上限人力) {
			if (FindStation("待命") || (FindStation("生产") && !isRecruit))RECRUIT::招工(m, lked, hcountry, units);
		}
	}
	if (unit.类功能.gm + 1 == numOfgame) {
		unit.类功能.gm++;
	}
}
void 木匠坊::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, bool mask) {
	if (unit.类功能.gm + 1 == numOfgame) {
		if (FindStation("维修"))FIX::维修(hcountry);
		if (hcountry.develop && FindStation("升级"))UPGARDE::升级(hcountry, units);
		if (unit.人力 == 0 && FindStation("拆除"))CLEAR::拆除();
		if (unit.人力 > 0 && FindStation("生产")) {
			Resource used = returnRes();
			if ((hcountry.库存资源.食物 + hcountry.库存资源.贝壳) < abs(used.食物 + used.贝壳)) {
				hcountry.SetWood((used.木材 * (hcountry.库存资源.食物 + hcountry.库存资源.贝壳) / abs(used.食物 + used.贝壳)));
				hcountry.SetFood(used.食物);
				hcountry.SetMoney(used.贝壳);
			}
			else {
				hcountry.SetWood(used.木材);
				hcountry.SetFood(used.食物);
				hcountry.SetMoney(used.贝壳);
			}
		}
		unit.类功能.gm++;
	}
}



采石场::采石场(ifstream& ifs) {
	Load(ifs);
	unit_am.unitnum = 5;
	unit_am.kind = 1;
}
采石场::采石场(Build b, int fri) {
	create(b, fri);
	unit.name = "采石场";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 5;
	unit.上限人力 = b.人力;
	unit.人力 = 0;
}
采石场::采石场(Build b, int fri, int unitclass, HCountry& hcountry) {
	create(b, fri);
	unit.name = "采石场";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 5;
	unit.上限人力 = b.人力;
	unit.人力 = 0;
	int num = unit.等级;
	while (unitclass > num) { UPGARDE::升级(hcountry); unitclass--; }
}
void 采石场::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver) {
	if (unit.人力 == 0 || !FindStation("生产"))return;
	Resource used = returnRes();
	if ((hcountry.库存资源.食物 + hcountry.库存资源.贝壳) < abs(used.食物 + used.贝壳)) {
		hcountry.SetStone((used.石材 * (hcountry.库存资源.食物 + hcountry.库存资源.贝壳) / abs(used.食物 + used.贝壳)));
		hcountry.SetFood(used.食物);
		hcountry.SetMoney(used.贝壳);
	}
	else {
		hcountry.SetStone(used.石材);
		hcountry.SetFood(used.食物);
		hcountry.SetMoney(used.贝壳);
	}
}
void 采石场::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver) {
	if (unit.人力 == 0 || !FindStation("生产") || unit.类功能.gm + 1 == numOfgame)return;
	Resource used = returnRes();
	{
		used.石材 > 0 ? hcountry.回合生产.石材 += used.石材 : used.石材 < 0 ? hcountry.回合消耗.石材 += used.石材 : 0;
		used.贝壳 > 0 ? hcountry.回合生产.贝壳 += used.贝壳 : used.贝壳 < 0 ? hcountry.回合消耗.贝壳 += used.贝壳 : 0;
		used.食物 > 0 ? hcountry.回合生产.食物 += used.食物 : used.食物 < 0 ? hcountry.回合消耗.食物 += used.食物 : 0;
	}

}
bool 采石场::Stop_do(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (FindStation("等待") || FindStation("生产") || unit.人力 > 0) {
		for (int i = 0; i < units.size(); ++i) {
			if (units[i]->Test_kind() == 1 && units[i]->Test_rbp(unit.坐标) && FindStation("工作")) {
				units[i]->setbackhome(m, lked);
			}
		}
		if (unit.人力 == 0) ClearWhattodo();
	}
	return true;
}
void 采石场::Save(ofstream& ofs) {
	ofs.write((const char*)&unit_am, sizeof(unit_am));
	unit.Save(ofs);
	UPGARDE::Save_func(ofs);
	RECRUIT::Save_func(ofs);
	累计消耗.Save(ofs);
}
void 采石场::Load(ifstream& ifs) {
	unit.Load(ifs);
	UPGARDE::Load_func(ifs);
	RECRUIT::Load_func(ifs);
	累计消耗.Load(ifs);
}

void 采石场::DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	rec.x += OSIZE / 20;
	DrawBasicMsg(rend, rec, top, down);
	if (msgs.funcs.empty())PushButtons(rend);
	for (int i = 1; i < msgs.funcs.size(); ++i) {
		if (msgs.funcs[i].texts.empty())msgs.funcs[i].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[i].buttons.size(); ++n) {
			if (msgs.funcs[i].buttons[n].secfunc != 0) break;
			if (msgs.funcs[i].buttons[n].HightLight)print_portion(rend, img_more_button[4], msgs.funcs[i].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[3], msgs.funcs[i].buttons[n].rect, top, down);
			msgs.funcs[i].buttons[n].rect.x = rec.x + OSIZE * n;
			msgs.funcs[i].buttons[n].rect.y = rec.y;
			SDL_Rect rect = msgs.funcs[i].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[i].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[i].texts[n], rect, top, down);
		}
		rec.y += msgs.funcs[i].buttons[0].rect.h;
		if (msgs.funcs[i].buttons[0].func == 1 && msgs.funcs[i].buttons[0].open) {
			vector<string>names = {};
			for (int i = 0; i < units.size(); ++i)
				if (units[i]->Test_rbp(unit.坐标) && units[i]->Test_mask() == 8 && units[i]->FindStation("工作"))names.emplace_back(units[i]->return_unit().name);
			DrawUnitDispatchMsg(rend, rec, top, down, names, units, i);
		}
		else if (msgs.funcs[i].buttons[0].func == 2 && msgs.funcs[i].buttons[0].open) { DrawFixMsg(rend, rec, top, down, i); }
		else if (msgs.funcs[i].buttons[0].func == 3 && msgs.funcs[i].buttons[0].open) { UPGARDE::DrawUpgardeMsg(rend, rec, top, down, i); }
		else if (msgs.funcs[i].buttons[0].func == 4 && msgs.funcs[i].buttons[0].open) { DrawClearMsg(rend, rec, top, down); }
	}
	{
		if (msgs.funcs[0].texts.empty())msgs.funcs[0].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[0].buttons.size(); ++n) {
			if (msgs.funcs[0].buttons[n].HightLight)print_portion(rend, img_more_button[14], msgs.funcs[0].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[13], msgs.funcs[0].buttons[n].rect, top, down);
			SDL_Rect rect = msgs.funcs[0].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[0].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[0].texts[n], rect, top, down);
		}
	}
}
int 采石场::TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect) {
	if (rbp.x > 3 * OSIZE) {
		if (rbp.num == 1) {
			if (msgs.move) {
				for (int i = 0; i < msgs.funcs.size(); ++i)if (msgs.funcs[i].buttons[0].func == 1) {
					vector<string>names = {};
					for (int i = 0; i < units.size(); ++i)
						if (units[i]->Test_rbp(unit.坐标) && units[i]->Test_mask() == 8 && units[i]->FindStation("工作"))names.emplace_back(units[i]->return_unit().name);
					setunitMove(sets.returnURBP(), m, lked, names, units, i);
					for (int j = 2; j < msgs.funcs[i].buttons.size(); ++j)msgs.funcs[i].buttons[j].open = false;
					break;
				}
				msgs.move = false;
			}
		}
	}
	else if (equalRBPs(rbp, rect)) {
		if (rbp.num == 1) {
			for (int i = 0; i < msgs.funcs.size(); ++i) {
				for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
					if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect)) {
						musicer.playsound(1);
						if (msgs.funcs[i].buttons[j].func == -1) {
							ClearSecs();
							return 1;
						}
						else if (msgs.funcs[i].buttons[j].func == 1) {
							if (msgs.funcs[i].buttons[j].secfunc == 0) {
								msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
								if (!msgs.funcs[i].buttons[j].open) for (int n = 2; n < msgs.funcs[i].buttons.size(); ++n) msgs.funcs[i].buttons[n].open = false;
							}
							else  if (msgs.funcs[i].buttons[0].open) {
								for (int n = 1; n < msgs.funcs[i].buttons.size(); ++n) msgs.funcs[i].buttons[n].open = false;
								msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
								if (msgs.funcs[i].buttons[j].open) {
									msgs.move = true;
									msgs.setmass = false;
									msgs.build = 0;
								}
								else msgs.move = false;
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 2) {
							if (FindStation("拆除")) { musicer.playsound(26); msgs.funcs[i].buttons[0].open = false; DelStation("维修"); DestroyFixMsgRes(); }
							else {
								msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
								if (msgs.funcs[i].buttons[0].open)AddStation("维修");
								else { DelStation("维修"); DestroyFixMsgRes(); }
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 3) {
							if (!hcountry.develop || FindStation("拆除")) { musicer.playsound(26); msgs.funcs[i].buttons[0].open = false; UPGARDE::upgardeStop(hcountry); UPGARDE::DestroyUpgardeMsgRes(); }
							else {
								msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
								if (msgs.funcs[i].buttons[0].open) {
									if (chargeRes(hcountry, true))AddStation("升级");
									else msgs.funcs[i].buttons[0].open = false;
								}
								else { UPGARDE::upgardeStop(hcountry); UPGARDE::DestroyUpgardeMsgRes(); }
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 4) {
							msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
							if (msgs.funcs[i].buttons[0].open) {
								for (int m = 0; m < msgs.funcs.size(); ++m)for (int n = 0; n < msgs.funcs[m].buttons.size(); ++n)if (m != i && n != j)msgs.funcs[m].buttons[n].open = false;
								AddStation("拆除");
								{
									if (FindStation("升级")) { UPGARDE::upgardeStop(hcountry); DestroyUpgardeMsgRes(); }
									if (FindStation("维修")) { DelStation("维修"); DestroyFixMsgRes(); }
								}
							}
							else { DelStation("拆除"); DestroyClearMsgRes(); }
						}
					}
				}
			}
		}
	}
	if (rbp.num == 2) {
		for (int i = 0; i < msgs.funcs.size(); ++i) {
			for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
				msgs.funcs[i].buttons[j].HightLight = false;
				if (msgs.funcs[i].buttons[j].open)msgs.funcs[i].buttons[j].HightLight = true;
				if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect))msgs.funcs[i].buttons[j].HightLight = true;
			}
		}
	}
	return 0;
}
void 采石场::DestroyMsgRes() {
	for (int i = 0; i < msgs.simpletexts.size(); ++i)if (msgs.simpletexts[i])SDL_DestroyTexture(msgs.simpletexts[i]);
	for (int i = 0; i < msgs.texts.size(); ++i)if (msgs.texts[i])SDL_DestroyTexture(msgs.texts[i]);
	for (int i = 0; i < msgs.funcs.size(); ++i)
		for (int n = 0; n < msgs.funcs[i].texts.size(); ++n) if (msgs.funcs[i].texts[n])SDL_DestroyTexture(msgs.funcs[i].texts[n]);
	msgs = {};
	DestroyAttackMsgRes();
	DestroyFixMsgRes();
	DestroyUpgardeMsgRes();
	DestroyClearMsgRes();
}
void 采石场::ClearAction(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (FindStation("升级")) { UPGARDE::upgardeStop(hcountry); }
	if (FindStation("维修")) { DelStation("维修"); }
	if (FindStation("拆除")) { DelStation("拆除"); }
}
void 采石场::ClearHumans(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	ClearAction(m, lked, hcountry, units);
	if (unit.人力) {
		for (int i = 0; i < units.size(); ++i) {
			if (units[i]->Test_kind() == 1 && units[i]->Test_mask() == 8 && units[i]->Test_rbp(unit.坐标) && units[i]->FindStation("工作")) {
				units[i]->setbackhome(m, lked);
				unit.人力--;
			}
			if (!unit.人力)break;
		}
	}
	unit.人力 = 0;
	ClearWhattodo();
}

void 采石场::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	vector<vector<bool>>& plants, HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway) {
	if (unit.类功能.gm == numOfgame)return;
	if (FindStation("拆除")) { ClearHumans(m, lked, hcountry, units); AddStation("拆除"); CLEAR::拆除(); }
	else {
		if ((unit.血量 * 3 <= unit.上限血量 && (!FindStation("升级") && !FindStation("拆除"))) || FindStation("维修")) FIX::维修(hcountry);
		if (hcountry.develop && (chargeRes(hcountry) && (!FindStation("维修") && !FindStation("拆除"))) || FindStation("升级"))UPGARDE::升级(hcountry, units);
		if (unit.人力 < unit.上限人力) {
			if (FindStation("待命") || (FindStation("生产") && !isRecruit))RECRUIT::招工(m, lked, hcountry, units);
		}
	}
	if (unit.类功能.gm + 1 == numOfgame) {
		unit.类功能.gm++;
	}
}
void 采石场::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, bool mask) {
	if (unit.类功能.gm + 1 == numOfgame) {
		if (FindStation("维修"))FIX::维修(hcountry);
		if (hcountry.develop && FindStation("升级"))UPGARDE::升级(hcountry, units);
		if (unit.人力 == 0 && FindStation("拆除"))CLEAR::拆除();
		if (unit.人力 > 0 && FindStation("生产")) {
			Resource used = returnRes();
			if ((hcountry.库存资源.食物 + hcountry.库存资源.贝壳) < abs(used.食物 + used.贝壳)) {
				hcountry.SetStone((used.石材 * (hcountry.库存资源.食物 + hcountry.库存资源.贝壳) / abs(used.食物 + used.贝壳)));
				hcountry.SetFood(used.食物);
				hcountry.SetMoney(used.贝壳);
			}
			else {
				hcountry.SetStone(used.石材);
				hcountry.SetFood(used.食物);
				hcountry.SetMoney(used.贝壳);
			}
		}
		unit.类功能.gm++;
	}
}



捕鱼坊::捕鱼坊(ifstream& ifs) {
	Load(ifs);
	unit_am.unitnum = 6;
	unit_am.kind = 1;
}
捕鱼坊::捕鱼坊(Build b, int fri) {
	create(b, fri);
	unit.name = "捕鱼坊";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 6;
	unit.上限人力 = b.人力;
	unit.人力 = 0;
}
捕鱼坊::捕鱼坊(Build b, int fri, int unitclass, HCountry& hcountry) {
	create(b, fri);
	unit.name = "捕鱼坊";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 6;
	unit.上限人力 = b.人力;
	unit.人力 = 0;
	int num = unit.等级;
	while (unitclass > num) { UPGARDE::升级(hcountry); unitclass--; }
}
void 捕鱼坊::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver) {
	if (unit.人力 == 0 || !FindStation("生产"))return;
	Resource used = returnRes();
	hcountry.SetFood(used.食物);
	hcountry.SetMoney(used.贝壳);
}
void 捕鱼坊::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver) {
	if (unit.人力 == 0 || !FindStation("生产") || unit.类功能.gm + 1 == numOfgame)return;
	Resource used = returnRes();
	{
		used.贝壳 > 0 ? hcountry.回合生产.贝壳 += used.贝壳 : used.贝壳 < 0 ? hcountry.回合消耗.贝壳 += used.贝壳 : 0;
		used.食物 > 0 ? hcountry.回合生产.食物 += used.食物 : used.食物 < 0 ? hcountry.回合消耗.食物 += used.食物 : 0;
	}
}
bool 捕鱼坊::Stop_do(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (FindStation("等待") || FindStation("生产") || unit.人力 > 0) {
		for (int i = 0; i < units.size(); ++i) {
			if (units[i]->Test_kind() == 1 && units[i]->Test_rbp(unit.坐标) && FindStation("工作")) {
				units[i]->setbackhome(m, lked);
			}
		}
		if (unit.人力 == 0) ClearWhattodo();
	}
	return true;
}
void 捕鱼坊::Save(ofstream& ofs) {
	ofs.write((const char*)&unit_am, sizeof(unit_am));
	unit.Save(ofs);
	UPGARDE::Save_func(ofs);
	RECRUIT::Save_func(ofs);
	累计消耗.Save(ofs);
}
void 捕鱼坊::Load(ifstream& ifs) {
	unit.Load(ifs);
	UPGARDE::Load_func(ifs);
	RECRUIT::Load_func(ifs);
	累计消耗.Load(ifs);
}

void 捕鱼坊::DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	rec.x += OSIZE / 20;
	DrawBasicMsg(rend, rec, top, down);
	if (msgs.funcs.empty())PushButtons(rend);
	for (int i = 1; i < msgs.funcs.size(); ++i) {
		if (msgs.funcs[i].texts.empty())msgs.funcs[i].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[i].buttons.size(); ++n) {
			if (msgs.funcs[i].buttons[n].secfunc != 0) break;
			if (msgs.funcs[i].buttons[n].HightLight)print_portion(rend, img_more_button[4], msgs.funcs[i].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[3], msgs.funcs[i].buttons[n].rect, top, down);
			msgs.funcs[i].buttons[n].rect.x = rec.x + OSIZE * n;
			msgs.funcs[i].buttons[n].rect.y = rec.y;
			SDL_Rect rect = msgs.funcs[i].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[i].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[i].texts[n], rect, top, down);
		}
		rec.y += msgs.funcs[i].buttons[0].rect.h;
		if (msgs.funcs[i].buttons[0].func == 1 && msgs.funcs[i].buttons[0].open) {
			vector<string>names = {};
			for (int i = 0; i < units.size(); ++i)
				if (units[i]->Test_rbp(unit.坐标) && units[i]->Test_mask() == 8 && units[i]->FindStation("工作"))names.emplace_back(units[i]->return_unit().name);
			DrawUnitDispatchMsg(rend, rec, top, down, names, units, i);
		}
		else if (msgs.funcs[i].buttons[0].func == 2 && msgs.funcs[i].buttons[0].open) { DrawFixMsg(rend, rec, top, down, i); }
		else if (msgs.funcs[i].buttons[0].func == 3 && msgs.funcs[i].buttons[0].open) { UPGARDE::DrawUpgardeMsg(rend, rec, top, down, i); }
		else if (msgs.funcs[i].buttons[0].func == 4 && msgs.funcs[i].buttons[0].open) { DrawClearMsg(rend, rec, top, down); }
	}
	{
		if (msgs.funcs[0].texts.empty())msgs.funcs[0].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[0].buttons.size(); ++n) {
			if (msgs.funcs[0].buttons[n].HightLight)print_portion(rend, img_more_button[14], msgs.funcs[0].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[13], msgs.funcs[0].buttons[n].rect, top, down);
			SDL_Rect rect = msgs.funcs[0].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[0].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[0].texts[n], rect, top, down);
		}
	}
}
int 捕鱼坊::TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect) {
	if (rbp.x > 3 * OSIZE) {
		if (rbp.num == 1) {
			if (msgs.move) {
				for (int i = 0; i < msgs.funcs.size(); ++i)if (msgs.funcs[i].buttons[0].func == 1) {
					vector<string>names = {};
					for (int i = 0; i < units.size(); ++i)
						if (units[i]->Test_rbp(unit.坐标) && units[i]->Test_mask() == 8 && units[i]->FindStation("工作"))names.emplace_back(units[i]->return_unit().name);
					setunitMove(sets.returnURBP(), m, lked, names, units, i);
					for (int j = 2; j < msgs.funcs[i].buttons.size(); ++j)msgs.funcs[i].buttons[j].open = false;
					break;
				}
				msgs.move = false;
			}
		}
	}
	else if (equalRBPs(rbp, rect)) {
		if (rbp.num == 1) {
			for (int i = 0; i < msgs.funcs.size(); ++i) {
				for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
					if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect)) {
						musicer.playsound(1);
						if (msgs.funcs[i].buttons[j].func == -1) {
							ClearSecs();
							return 1;
						}
						else if (msgs.funcs[i].buttons[j].func == 1) {
							if (msgs.funcs[i].buttons[j].secfunc == 0) {
								msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
								if (!msgs.funcs[i].buttons[j].open) for (int n = 2; n < msgs.funcs[i].buttons.size(); ++n) msgs.funcs[i].buttons[n].open = false;
							}
							else  if (msgs.funcs[i].buttons[0].open) {
								for (int n = 1; n < msgs.funcs[i].buttons.size(); ++n) msgs.funcs[i].buttons[n].open = false;
								msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
								if (msgs.funcs[i].buttons[j].open) {
									msgs.move = true;
									msgs.setmass = false;
									msgs.build = 0;
								}
								else msgs.move = false;
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 2) {
							if (FindStation("拆除")) { musicer.playsound(26); msgs.funcs[i].buttons[0].open = false; DelStation("维修"); DestroyFixMsgRes(); }
							else {
								msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
								if (msgs.funcs[i].buttons[0].open)AddStation("维修");
								else { DelStation("维修"); DestroyFixMsgRes(); }
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 3) {
							if (!hcountry.develop || FindStation("拆除")) { musicer.playsound(26); msgs.funcs[i].buttons[0].open = false; UPGARDE::upgardeStop(hcountry); UPGARDE::DestroyUpgardeMsgRes(); }
							else {
								msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
								if (msgs.funcs[i].buttons[0].open) {
									if (chargeRes(hcountry, true))AddStation("升级");
									else msgs.funcs[i].buttons[0].open = false;
								}
								else { UPGARDE::upgardeStop(hcountry); UPGARDE::DestroyUpgardeMsgRes(); }
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 4) {
							msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
							if (msgs.funcs[i].buttons[0].open) {
								for (int m = 0; m < msgs.funcs.size(); ++m)for (int n = 0; n < msgs.funcs[m].buttons.size(); ++n)if (m != i && n != j)msgs.funcs[m].buttons[n].open = false;
								AddStation("拆除");
								{
									if (FindStation("升级")) { UPGARDE::upgardeStop(hcountry); DestroyUpgardeMsgRes(); }
									if (FindStation("维修")) { DelStation("维修"); DestroyFixMsgRes(); }
								}
							}
							else { DelStation("拆除"); DestroyClearMsgRes(); }
						}
					}
				}
			}
		}
	}
	if (rbp.num == 2) {
		for (int i = 0; i < msgs.funcs.size(); ++i) {
			for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
				msgs.funcs[i].buttons[j].HightLight = false;
				if (msgs.funcs[i].buttons[j].open)msgs.funcs[i].buttons[j].HightLight = true;
				if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect))msgs.funcs[i].buttons[j].HightLight = true;
			}
		}
	}
	return 0;
}
void 捕鱼坊::DestroyMsgRes() {
	for (int i = 0; i < msgs.simpletexts.size(); ++i)if (msgs.simpletexts[i])SDL_DestroyTexture(msgs.simpletexts[i]);
	for (int i = 0; i < msgs.texts.size(); ++i)if (msgs.texts[i])SDL_DestroyTexture(msgs.texts[i]);
	for (int i = 0; i < msgs.funcs.size(); ++i)
		for (int n = 0; n < msgs.funcs[i].texts.size(); ++n) if (msgs.funcs[i].texts[n])SDL_DestroyTexture(msgs.funcs[i].texts[n]);
	msgs = {};
	DestroyAttackMsgRes();
	DestroyFixMsgRes();
	DestroyUpgardeMsgRes();
	DestroyClearMsgRes();
}
void 捕鱼坊::ClearAction(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (FindStation("升级")) { UPGARDE::upgardeStop(hcountry); }
	if (FindStation("维修")) { DelStation("维修"); }
	if (FindStation("拆除")) { DelStation("拆除"); }
}
void 捕鱼坊::ClearHumans(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	ClearAction(m, lked, hcountry, units);
	if (unit.人力) {
		for (int i = 0; i < units.size(); ++i) {
			if (units[i]->Test_kind() == 1 && units[i]->Test_mask() == 8 && units[i]->Test_rbp(unit.坐标) && units[i]->FindStation("工作")) {
				units[i]->setbackhome(m, lked);
				unit.人力--;
			}
			if (!unit.人力)break;
		}
	}
	unit.人力 = 0;
	ClearWhattodo();
}

void 捕鱼坊::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	vector<vector<bool>>& plants, HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway) {
	if (unit.类功能.gm == numOfgame)return;
	if (FindStation("拆除")) { ClearHumans(m, lked, hcountry, units); AddStation("拆除"); CLEAR::拆除(); }
	else {
		if ((unit.血量 * 3 <= unit.上限血量 && (!FindStation("升级") && !FindStation("拆除"))) || FindStation("维修")) FIX::维修(hcountry);
		if (hcountry.develop && (chargeRes(hcountry) && (!FindStation("维修") && !FindStation("拆除"))) || FindStation("升级"))UPGARDE::升级(hcountry, units);
		if (unit.人力 < unit.上限人力) {
			if (FindStation("待命") || (FindStation("生产") && !isRecruit))RECRUIT::招工(m, lked, hcountry, units);
		}
	}
	if (unit.类功能.gm + 1 == numOfgame) {
		unit.类功能.gm++;
	}
}
void 捕鱼坊::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, bool mask) {
	if (unit.类功能.gm + 1 == numOfgame) {
		if (FindStation("维修"))FIX::维修(hcountry);
		if (hcountry.develop && FindStation("升级"))UPGARDE::升级(hcountry, units);
		if (unit.人力 == 0 && FindStation("拆除"))CLEAR::拆除();
		if (unit.人力 > 0 && FindStation("生产")) {
			Resource used = returnRes();
			hcountry.SetFood(used.食物);
			hcountry.SetMoney(used.贝壳);
		}
		unit.类功能.gm++;
	}
}



兵营::兵营(ifstream& ifs) {
	Load(ifs);
	unit_am.unitnum = 7;
	unit_am.kind = 1;
	astar_find.setfri(unit.类功能.fri);
}
兵营::兵营(Build b, int fri) {
	create(b, fri);
	unit.name = "兵营";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 7;
	unit.上限人力 = b.人力;
	unit.人力 = 0;
	astar_find.setfri(unit.类功能.fri);
}
兵营::兵营(Build b, int fri, int unitclass, HCountry& hcountry) {
	create(b, fri);
	unit.name = "兵营";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 7;
	unit.上限人力 = b.人力;
	unit.人力 = 0;
	int num = unit.等级;
	while (unitclass > num) { UPGARDE::升级(hcountry); unitclass--; }
	astar_find.setfri(unit.类功能.fri);
}
void 兵营::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver) {
	if (FindStation("拆除"))return;
	hcountry.SetWood(unit.产耗.木材);
	hcountry.SetStone(unit.产耗.石材);
	hcountry.SetMoney(unit.产耗.贝壳);
}
void 兵营::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver) {
	if (FindStation("拆除"))return;
	if (unit.类功能.gm + 1 == numOfgame)return;
	unit.产耗.木材 > 0 ? hcountry.回合生产.木材 += unit.产耗.木材 : unit.产耗.木材 < 0 ? hcountry.回合消耗.木材 += unit.产耗.木材 : 0;
	unit.产耗.石材 > 0 ? hcountry.回合生产.石材 += unit.产耗.石材 : unit.产耗.石材 < 0 ? hcountry.回合消耗.石材 += unit.产耗.石材 : 0;
	unit.产耗.贝壳 > 0 ? hcountry.回合生产.贝壳 += unit.产耗.贝壳 : unit.产耗.贝壳 < 0 ? hcountry.回合消耗.贝壳 += unit.产耗.贝壳 : 0;
}
bool 兵营::Stop_do(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (!aq.empty())AQPop(hcountry, units);
	if (unit.人力 > 0) {
		for (int i = 0; i < units.size(); ++i) {
			if (units[i]->Test_kind() == 1 && units[i]->Test_rbp(unit.坐标) && FindStation("驻扎")) {
				if (units[i]->Test_mask() == 8) {
					units[i]->setbackhome(m, lked);
				}
				else {
					RBP rbp = GetEmptyRBP(m, lked);
					if (rbp.num != -1) {
						units[i]->TidyingUp(m, units);
						units[i]->Goto(m, lked, rbp, units);
					}
				}
			}
		}
	}
	if (unit.人力 == 0) {
		ClearWhattodo();
		return true;
	}
	else return false;
}
void 兵营::Save(ofstream& ofs) {
	ofs.write((const char*)&unit_am, sizeof(unit_am));
	unit.Save(ofs);
	UPGARDE::Save_func(ofs);
	TRAIN::Save_func(ofs);
	累计消耗.Save(ofs);
}
void 兵营::Load(ifstream& ifs) {
	unit.Load(ifs);
	UPGARDE::Load_func(ifs);
	TRAIN::Load_func(ifs);
	累计消耗.Load(ifs);
}

bool 兵营::TestGameModeToFunc(int func) {
	if (sets.returnGamemsg().mode == 1 && sets.returnEdtmsg().isLockmap) {
		if (func == 4) {
			if (sets.returnEdtmsg().passmask < 7) return false;
			else return true;
		}
	}
	return true;
}
void 兵营::DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	rec.x += OSIZE / 20;
	DrawBasicMsg(rend, rec, top, down);
	if (msgs.funcs.empty())PushButtons(rend);
	for (int i = 1; i < msgs.funcs.size(); ++i) {
		if (msgs.funcs[i].texts.empty())msgs.funcs[i].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[i].buttons.size(); ++n) {
			if (msgs.funcs[i].buttons[n].secfunc != 0) break;
			if (msgs.funcs[i].buttons[n].HightLight)print_portion(rend, img_more_button[4], msgs.funcs[i].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[3], msgs.funcs[i].buttons[n].rect, top, down);
			msgs.funcs[i].buttons[n].rect.x = rec.x + OSIZE * n;
			msgs.funcs[i].buttons[n].rect.y = rec.y;
			SDL_Rect rect = msgs.funcs[i].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[i].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[i].texts[n], rect, top, down);
		}
		rec.y += msgs.funcs[i].buttons[0].rect.h;
		if (msgs.funcs[i].buttons[0].func == 1 && msgs.funcs[i].buttons[0].open) {
			vector<string>names = {};
			for (int i = 0; i < units.size(); ++i)
				if (units[i]->Test_rbp(unit.坐标) && units[i]->Test_mask() <= 8 && units[i]->FindStation("驻扎"))names.emplace_back(units[i]->return_unit().name);
			DrawUnitDispatchMsg(rend, rec, top, down, names, units, i);
		}
		else if (msgs.funcs[i].buttons[0].func == 2 && msgs.funcs[i].buttons[0].open) { DrawTrainMsg(rend, rec, top, down, i); }
		else if (msgs.funcs[i].buttons[0].func == 3 && msgs.funcs[i].buttons[0].open) { DrawFixMsg(rend, rec, top, down, i); }
		else if (msgs.funcs[i].buttons[0].func == 4 && msgs.funcs[i].buttons[0].open) { UPGARDE::DrawUpgardeMsg(rend, rec, top, down, i); }
		else if (msgs.funcs[i].buttons[0].func == 5 && msgs.funcs[i].buttons[0].open) { DrawClearMsg(rend, rec, top, down); }
	}
	if (FindStation("攻击"))DrawAttackMsg(rend, rec, top, down);
	else DestroyAttackMsgRes();
	{
		if (msgs.funcs[0].texts.empty())msgs.funcs[0].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[0].buttons.size(); ++n) {
			if (msgs.funcs[0].buttons[n].HightLight)print_portion(rend, img_more_button[14], msgs.funcs[0].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[13], msgs.funcs[0].buttons[n].rect, top, down);
			SDL_Rect rect = msgs.funcs[0].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[0].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[0].texts[n], rect, top, down);
		}
	}
}
int 兵营::TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect) {
	if (rbp.x > 3 * OSIZE) {
		if (rbp.num == 1) {
			if (msgs.move) {
				for (int i = 0; i < msgs.funcs.size(); ++i)if (msgs.funcs[i].buttons[0].func == 1) {
					vector<string>names = {};
					for (int i = 0; i < units.size(); ++i)
						if (units[i]->Test_rbp(unit.坐标) && units[i]->Test_mask() <= 8 && units[i]->FindStation("驻扎"))names.emplace_back(units[i]->return_unit().name);
					setunitMove(sets.returnURBP(), m, lked, names, units, i);
					for (int j = 2; j < msgs.funcs[i].buttons.size(); ++j)msgs.funcs[i].buttons[j].open = false;
					break;
				}
				msgs.move = false;
			}
			else if (msgs.setmass) {
				for (int i = 0; i < msgs.funcs.size(); ++i)if (msgs.funcs[i].buttons[0].func == 2) {
					msgs.funcs[i].buttons[1].open = false;
					break;
				}
				ComingRBP = sets.returnURBP();
				msgs.setmass = false;
			}
		}
	}
	else if (equalRBPs(rbp, rect)) {
		if (rbp.num == 1) {
			for (int i = 0; i < msgs.funcs.size(); ++i) {
				for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
					if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect)) {
						musicer.playsound(1);
						if (msgs.funcs[i].buttons[j].func == -1) {
							ClearSecs();
							return 1;
						}
						else if (msgs.funcs[i].buttons[j].func == 1) {
							if (msgs.funcs[i].buttons[j].secfunc == 0) {
								msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
								if (!msgs.funcs[i].buttons[j].open) for (int n = 2; n < msgs.funcs[i].buttons.size(); ++n) msgs.funcs[i].buttons[n].open = false;
							}
							else  if (msgs.funcs[i].buttons[0].open) {
								for (int n = 1; n < msgs.funcs[i].buttons.size(); ++n) msgs.funcs[i].buttons[n].open = false;
								msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
								if (msgs.funcs[i].buttons[j].open) {
									msgs.move = true;
									msgs.setmass = false;
									msgs.build = 0;
								}
								else msgs.move = false;
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 2) {
							if (FindStation("拆除")) { musicer.playsound(26); msgs.funcs[i].buttons[0].open = false; AQClear(m, lked, hcountry, units); DestroyTrainMsgRes(); }
							else {
								if (msgs.funcs[i].buttons[j].secfunc == 0) {
									msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
									if (j == 1 && msgs.funcs[i].buttons[0].open) {
										msgs.setmass = true;
										msgs.build = 0;
										msgs.move = false;
									}
								}
								else if (msgs.funcs[i].buttons[0].open) {
									if (msgs.funcs[i].buttons[j].secfunc < 10) {
										if (aq.empty()) {
											addTrain(msgs.funcs[i].buttons[j].secfunc);
											AddStation("等待");
										}
									}
									else { AQPop(hcountry, units); DestroyTrainMsgRes(); }
								}
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 3) {
							if (FindStation("拆除")) { musicer.playsound(26); msgs.funcs[i].buttons[0].open = false; DelStation("维修"); DestroyFixMsgRes(); }
							else {
								msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
								if (msgs.funcs[i].buttons[0].open)AddStation("维修");
								else { DelStation("维修"); DestroyFixMsgRes(); }
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 4) {
							if (!TestGameModeToFunc(4) || !hcountry.develop || FindStation("等待") || FindStation("单位训练") || FindStation("拆除")) {
								musicer.playsound(26); msgs.funcs[i].buttons[0].open = false; UPGARDE::upgardeStop(hcountry); UPGARDE::DestroyUpgardeMsgRes();
							}
							else {
								msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
								if (msgs.funcs[i].buttons[0].open) {
									if (chargeRes(hcountry, true))AddStation("升级");
									else msgs.funcs[i].buttons[0].open = false;
								}
								else { UPGARDE::upgardeStop(hcountry); UPGARDE::DestroyUpgardeMsgRes(); }
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 5) {
							msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
							if (msgs.funcs[i].buttons[0].open) {
								for (int m = 0; m < msgs.funcs.size(); ++m)for (int n = 0; n < msgs.funcs[m].buttons.size(); ++n)if (m != i && n != j)msgs.funcs[m].buttons[n].open = false;
								AddStation("拆除");
								{
									if (FindStation("升级")) { UPGARDE::upgardeStop(hcountry); DestroyUpgardeMsgRes(); }
									if (FindStation("维修")) { DelStation("维修"); DestroyFixMsgRes(); }
									if (FindStation("等待")) { DelStation("等待"); DestroyTrainMsgRes(); }
									if (FindStation("单位训练")) { TRAIN::AQClear(m, lked, hcountry, units); DestroyTrainMsgRes(); }
									for (int n = 1; n < msgs.funcs.size(); ++n) {
										if (n == i)continue;
										for (int m = 0; m < msgs.funcs[n].buttons.size(); ++m) {
											msgs.funcs[n].buttons[m].open = false;
											msgs.funcs[n].buttons[m].HightLight = false;
										}
									}
								}
							}
							else { DelStation("拆除"); DestroyClearMsgRes(); }
						}
					}
				}
			}
		}
	}
	if (rbp.num == 2) {
		for (int i = 0; i < msgs.funcs.size(); ++i) {
			for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
				msgs.funcs[i].buttons[j].HightLight = false;
				if (msgs.funcs[i].buttons[j].open)msgs.funcs[i].buttons[j].HightLight = true;
				if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect))msgs.funcs[i].buttons[j].HightLight = true;
			}
		}
	}
	return 0;
}
void 兵营::DestroyMsgRes() {
	for (int i = 0; i < msgs.simpletexts.size(); ++i)if (msgs.simpletexts[i])SDL_DestroyTexture(msgs.simpletexts[i]);
	for (int i = 0; i < msgs.texts.size(); ++i)if (msgs.texts[i])SDL_DestroyTexture(msgs.texts[i]);
	for (int i = 0; i < msgs.funcs.size(); ++i)
		for (int n = 0; n < msgs.funcs[i].texts.size(); ++n) if (msgs.funcs[i].texts[n])SDL_DestroyTexture(msgs.funcs[i].texts[n]);
	msgs = {};
	DestroyAttackMsgRes();
	DestroyTrainMsgRes();
	DestroyFixMsgRes();
	DestroyUpgardeMsgRes();
	DestroyClearMsgRes();
}
void 兵营::ClearAction(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (FindStation("升级")) { UPGARDE::upgardeStop(hcountry); }
	if (FindStation("维修")) { DelStation("维修"); }
	if (FindStation("等待")) { DelStation("等待"); }
	if (FindStation("单位训练")) { TRAIN::AQClear(m, lked, hcountry, units); }
	if (FindStation("拆除")) { DelStation("拆除"); }
}
void 兵营::ClearHumans(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (!aq.empty()) TRAIN::AQClear(m, lked, hcountry, units);
	ClearAction(m, lked, hcountry, units);
	if (unit.人力) {
		for (int i = 0; i < units.size(); ++i) {
			if (units[i]->Test_kind() == 1 && units[i]->Test_mask() == 8 && units[i]->Test_rbp(unit.坐标) && units[i]->FindStation("驻扎")) {
				units[i]->setbackhome(m, lked);
				unit.人力--;
			}
			if (!unit.人力)break;
		}
	}
	unit.人力 = 0;
	ClearWhattodo();
}

bool 兵营::chargeHunams() {
	if (unit.人力 < unit.上限人力)return true;
	else return false;
}
void 兵营::setAttackmsg(int attack, int sround) {
	unit.攻击 += attack;
	if (unit.攻击距离 < sround) unit.攻击距离 = sround;
	unit.人力++;
}
void 兵营::clearAttackmsg(vector<shared_ptr<UNIT>>& units, string name) {
	int sround = 0;
	for (int i = 0; i < units.size(); ++i) {
		if (units[i]->Test_name(name)) {
			unit.攻击 -= units[i]->return_unit().攻击;
		}
	}
	for (int i = 0; i < units.size(); ++i) {
		if (units[i]->Test_rbp(unit.坐标) && units[i]->FindStation("驻扎") && !units[i]->Test_name(name)) {
			if (sround <= units[i]->return_unit().攻击距离)
				sround = units[i]->return_unit().攻击距离;
		}
	}
	unit.攻击距离 = sround;
	unit.人力--;
}

void 兵营::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
	HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players) {
	if (unit.类功能.gm == numOfgame)return;
	if (FindStation("拆除")) { ClearHumans(m, lked, hcountry, units); AddStation("拆除"); CLEAR::拆除(); }
	else {
		if (unit.人力) {
			FindEnemy(m, lked, players);
			if (!unit.类功能.enemy_rbp.empty()) {
				for (RBP rbp : unit.类功能.enemy_rbp) {
					battle.battleControl(m, { unit.类功能.fri,unit.name,rbp }, players);
				}
				unit.类功能.enemy_rbp.clear();
			}
		}
		if ((unit.血量 * 3 <= unit.上限血量 && (!FindStation("升级") && !FindStation("拆除"))) || FindStation("维修")) FIX::维修(hcountry);
		if (hcountry.develop && (chargeRes(hcountry) && (!FindStation("维修") && !FindStation("拆除"))) || FindStation("升级"))UPGARDE::升级(hcountry, units);
		if (!aq.empty()) {
			if (FindStation("待命") || 当前人数 < 单位集[aq.front().armynum - 1].人力)AddStation("征兵");
			if (FindStation("征兵"))CONSCRIPTION::征兵(units, hcountry);
			if (FindStation("等待") && waitmans >= 单位集[aq.front().armynum - 1].人力)chargehuman(units, hcountry);
			if (FindStation("单位训练"))TRAIN::训练(m, builded, lked, mapmsg, hcountry, units, af);
		}
	}
	if (unit.类功能.gm + 1 == numOfgame) {
		unit.类功能.gm++;
	}
}
void 兵营::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
	vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask) {
	if (!aq.empty()) {
		if (FindStation("等待"))chargehuman(units, hcountry, true);
	}
	if (unit.类功能.gm + 1 == numOfgame) {
		if (unit.人力) {
			FindEnemy(m, lked, players);
			if (!unit.类功能.enemy_rbp.empty()) {
				for (RBP rbp : unit.类功能.enemy_rbp) {
					battle.battleControl(m, { unit.类功能.fri,unit.name,rbp }, players);
				}
				unit.类功能.enemy_rbp.clear();
			}
		}
		if (FindStation("维修"))FIX::维修(hcountry);
		if (hcountry.develop && FindStation("升级"))UPGARDE::升级(hcountry, units);
		if (!aq.empty()) {
			if (FindStation("单位训练"))TRAIN::训练(m, builded, lked, hcountry, units, af);
		}
		else if (FindStation("拆除"))CLEAR::拆除();
		{
			hcountry.SetWood(unit.产耗.木材);
			hcountry.SetStone(unit.产耗.石材);
			hcountry.SetMoney(unit.产耗.贝壳);
		}
		unit.类功能.gm++;
	}

}



军械厂::军械厂(ifstream& ifs) {
	Load(ifs);
	unit_am.unitnum = 7;
	unit_am.kind = 1;
	astar_find.setfri(unit.类功能.fri);
}
军械厂::军械厂(Build b, int fri) {
	create(b, fri);
	unit.name = "军械厂";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 8;
	unit.上限人力 = b.人力;
	unit.人力 = 0;
	astar_find.setfri(unit.类功能.fri);
}
军械厂::军械厂(Build b, int fri, int unitclass, HCountry& hcountry) {
	create(b, fri);
	unit.name = "军械厂";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 8;
	unit.上限人力 = b.人力;
	unit.人力 = 0;
	int num = unit.等级;
	while (unitclass > num) { UPGARDE::升级(hcountry); unitclass--; }
	astar_find.setfri(unit.类功能.fri);
}
void 军械厂::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver) {
	if (FindStation("拆除"))return;
	hcountry.SetWood(unit.产耗.木材);
	hcountry.SetStone(unit.产耗.石材);
	hcountry.SetMoney(unit.产耗.贝壳);
}
void 军械厂::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver) {
	if (FindStation("拆除"))return;
	if (unit.类功能.gm + 1 == numOfgame)return;
	unit.产耗.木材 > 0 ? hcountry.回合生产.木材 += unit.产耗.木材 : unit.产耗.木材 < 0 ? hcountry.回合消耗.木材 += unit.产耗.木材 : 0;
	unit.产耗.石材 > 0 ? hcountry.回合生产.石材 += unit.产耗.石材 : unit.产耗.石材 < 0 ? hcountry.回合消耗.石材 += unit.产耗.石材 : 0;
	unit.产耗.贝壳 > 0 ? hcountry.回合生产.贝壳 += unit.产耗.贝壳 : unit.产耗.贝壳 < 0 ? hcountry.回合消耗.贝壳 += unit.产耗.贝壳 : 0;
}
bool 军械厂::Stop_do(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (!aq.empty())AQPop(hcountry, units);
	if (unit.人力 > 0) {
		for (int i = 0; i < units.size(); ++i) {
			if (units[i]->Test_kind() == 1 && units[i]->Test_rbp(unit.坐标) && FindStation("驻扎")) {
				if (units[i]->Test_mask() == 8) {
					units[i]->setbackhome(m, lked);
				}
				else {
					RBP rbp = GetEmptyRBP(m, lked);
					if (rbp.num != -1) {
						units[i]->TidyingUp(m, units);
						units[i]->Goto(m, lked, rbp, units);
					}
				}
			}
		}
	}
	if (unit.人力 == 0) {
		ClearWhattodo();
		return true;
	}
	else return false;
}
void 军械厂::Save(ofstream& ofs) {
	ofs.write((const char*)&unit_am, sizeof(unit_am));
	unit.Save(ofs);
	UPGARDE::Save_func(ofs);
	TRAIN::Save_func(ofs);
	累计消耗.Save(ofs);
}
void 军械厂::Load(ifstream& ifs) {
	unit.Load(ifs);
	UPGARDE::Load_func(ifs);
	TRAIN::Load_func(ifs);
	累计消耗.Load(ifs);
}

bool 军械厂::TestGameModeToFunc(int func) {
	if (sets.returnGamemsg().mode == 1 && sets.returnEdtmsg().isLockmap) {
		if (func == 4) {
			if (sets.returnEdtmsg().passmask < 7) return false;
			else return true;
		}
	}
	return true;
}
void 军械厂::DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	rec.x += OSIZE / 20;
	DrawBasicMsg(rend, rec, top, down);
	if (msgs.funcs.empty())PushButtons(rend);
	for (int i = 1; i < msgs.funcs.size(); ++i) {
		if (msgs.funcs[i].texts.empty())msgs.funcs[i].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[i].buttons.size(); ++n) {
			if (msgs.funcs[i].buttons[n].secfunc != 0) break;
			if (msgs.funcs[i].buttons[n].HightLight)print_portion(rend, img_more_button[4], msgs.funcs[i].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[3], msgs.funcs[i].buttons[n].rect, top, down);
			msgs.funcs[i].buttons[n].rect.x = rec.x + OSIZE * n;
			msgs.funcs[i].buttons[n].rect.y = rec.y;
			SDL_Rect rect = msgs.funcs[i].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[i].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[i].texts[n], rect, top, down);
		}
		rec.y += msgs.funcs[i].buttons[0].rect.h;
		if (msgs.funcs[i].buttons[0].func == 1 && msgs.funcs[i].buttons[0].open) {
			vector<string>names = {};
			for (int i = 0; i < units.size(); ++i)
				if (units[i]->Test_rbp(unit.坐标) && units[i]->Test_mask() <= 8 && units[i]->FindStation("驻扎"))names.emplace_back(units[i]->return_unit().name);
			DrawUnitDispatchMsg(rend, rec, top, down, names, units, i);
		}
		else if (msgs.funcs[i].buttons[0].func == 2 && msgs.funcs[i].buttons[0].open) { DrawTrainMsg(rend, rec, top, down, i); }
		else if (msgs.funcs[i].buttons[0].func == 3 && msgs.funcs[i].buttons[0].open) { DrawFixMsg(rend, rec, top, down, i); }
		else if (msgs.funcs[i].buttons[0].func == 4 && msgs.funcs[i].buttons[0].open) { UPGARDE::DrawUpgardeMsg(rend, rec, top, down, i); }
		else if (msgs.funcs[i].buttons[0].func == 5 && msgs.funcs[i].buttons[0].open) { DrawClearMsg(rend, rec, top, down); }
	}
	if (FindStation("攻击"))DrawAttackMsg(rend, rec, top, down);
	else DestroyAttackMsgRes();
	{
		if (msgs.funcs[0].texts.empty())msgs.funcs[0].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[0].buttons.size(); ++n) {
			if (msgs.funcs[0].buttons[n].HightLight)print_portion(rend, img_more_button[14], msgs.funcs[0].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[13], msgs.funcs[0].buttons[n].rect, top, down);
			SDL_Rect rect = msgs.funcs[0].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[0].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[0].texts[n], rect, top, down);
		}
	}
}
int 军械厂::TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect) {
	if (rbp.x > 3 * OSIZE) {
		if (rbp.num == 1) {
			if (msgs.move) {
				for (int i = 0; i < msgs.funcs.size(); ++i)if (msgs.funcs[i].buttons[0].func == 1) {
					vector<string>names = {};
					for (int i = 0; i < units.size(); ++i)
						if (units[i]->Test_rbp(unit.坐标) && units[i]->Test_mask() <= 8 && units[i]->FindStation("驻扎"))names.emplace_back(units[i]->return_unit().name);
					setunitMove(sets.returnURBP(), m, lked, names, units, i);
					for (int j = 2; j < msgs.funcs[i].buttons.size(); ++j)msgs.funcs[i].buttons[j].open = false;
					break;
				}
				msgs.move = false;
			}
			else if (msgs.setmass) {
				for (int i = 0; i < msgs.funcs.size(); ++i)if (msgs.funcs[i].buttons[0].func == 2) {
					msgs.funcs[i].buttons[1].open = false;
					break;
				}
				ComingRBP = sets.returnURBP();
				msgs.setmass = false;
			}
		}
	}
	else if (equalRBPs(rbp, rect)) {
		if (rbp.num == 1) {
			for (int i = 0; i < msgs.funcs.size(); ++i) {
				for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
					if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect)) {
						musicer.playsound(1);
						if (msgs.funcs[i].buttons[j].func == -1) {
							ClearSecs();
							return 1;
						}
						else if (msgs.funcs[i].buttons[j].func == 1) {
							if (msgs.funcs[i].buttons[j].secfunc == 0) {
								msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
								if (!msgs.funcs[i].buttons[j].open) for (int n = 2; n < msgs.funcs[i].buttons.size(); ++n) msgs.funcs[i].buttons[n].open = false;
							}
							else  if (msgs.funcs[i].buttons[0].open) {
								for (int n = 1; n < msgs.funcs[i].buttons.size(); ++n) msgs.funcs[i].buttons[n].open = false;
								msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
								if (msgs.funcs[i].buttons[j].open) {
									msgs.move = true;
									msgs.setmass = false;
									msgs.build = 0;
								}
								else msgs.move = false;
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 2) {
							if (FindStation("拆除")) { musicer.playsound(26); msgs.funcs[i].buttons[0].open = false; AQClear(m, lked, hcountry, units); DestroyTrainMsgRes(); }
							else {
								if (msgs.funcs[i].buttons[j].secfunc == 0) {
									msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
									if (j == 1 && msgs.funcs[i].buttons[0].open) {
										msgs.setmass = true;
										msgs.build = 0;
										msgs.move = false;
									}
								}
								else if (msgs.funcs[i].buttons[0].open) {
									if (msgs.funcs[i].buttons[j].secfunc < 10) {
										if (aq.empty()) {
											addTrain(msgs.funcs[i].buttons[j].secfunc);
											AddStation("等待");
										}
									}
									else { AQPop(hcountry, units); DestroyTrainMsgRes(); }
								}
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 3) {
							if (FindStation("拆除")) { musicer.playsound(26); msgs.funcs[i].buttons[0].open = false; DelStation("维修"); DestroyFixMsgRes(); }
							else {
								msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
								if (msgs.funcs[i].buttons[0].open)AddStation("维修");
								else { DelStation("维修"); DestroyFixMsgRes(); }
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 4) {
							if (!TestGameModeToFunc(4) || !hcountry.develop || FindStation("等待") || FindStation("单位训练") || FindStation("拆除")) {
								musicer.playsound(26); msgs.funcs[i].buttons[0].open = false; UPGARDE::upgardeStop(hcountry); UPGARDE::DestroyUpgardeMsgRes();
							}
							else {
								msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
								if (msgs.funcs[i].buttons[0].open) {
									if (chargeRes(hcountry, true))AddStation("升级");
									else msgs.funcs[i].buttons[0].open = false;
								}
								else { UPGARDE::upgardeStop(hcountry); UPGARDE::DestroyUpgardeMsgRes(); }
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 5) {
							msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
							if (msgs.funcs[i].buttons[0].open) {
								for (int m = 0; m < msgs.funcs.size(); ++m)for (int n = 0; n < msgs.funcs[m].buttons.size(); ++n)if (m != i && n != j)msgs.funcs[m].buttons[n].open = false;
								AddStation("拆除");
								{
									if (FindStation("升级")) { UPGARDE::upgardeStop(hcountry); DestroyUpgardeMsgRes(); }
									if (FindStation("维修")) { DelStation("维修"); DestroyFixMsgRes(); }
									if (FindStation("等待")) { DelStation("等待"); DestroyTrainMsgRes(); }
									if (FindStation("单位训练")) { TRAIN::AQClear(m, lked, hcountry, units); DestroyTrainMsgRes(); }
									for (int n = 1; n < msgs.funcs.size(); ++n) {
										if (n == i)continue;
										for (int m = 0; m < msgs.funcs[n].buttons.size(); ++m) {
											msgs.funcs[n].buttons[m].open = false;
											msgs.funcs[n].buttons[m].HightLight = false;
										}
									}
								}
							}
							else { DelStation("拆除"); DestroyClearMsgRes(); }
						}
					}
				}
			}
		}
	}
	if (rbp.num == 2) {
		for (int i = 0; i < msgs.funcs.size(); ++i) {
			for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
				msgs.funcs[i].buttons[j].HightLight = false;
				if (msgs.funcs[i].buttons[j].open)msgs.funcs[i].buttons[j].HightLight = true;
				if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect))msgs.funcs[i].buttons[j].HightLight = true;
			}
		}
	}
	return 0;
}
void 军械厂::DestroyMsgRes() {
	for (int i = 0; i < msgs.simpletexts.size(); ++i)if (msgs.simpletexts[i])SDL_DestroyTexture(msgs.simpletexts[i]);
	for (int i = 0; i < msgs.texts.size(); ++i)if (msgs.texts[i])SDL_DestroyTexture(msgs.texts[i]);
	for (int i = 0; i < msgs.funcs.size(); ++i)
		for (int n = 0; n < msgs.funcs[i].texts.size(); ++n) if (msgs.funcs[i].texts[n])SDL_DestroyTexture(msgs.funcs[i].texts[n]);
	msgs = {};
	DestroyAttackMsgRes();
	DestroyTrainMsgRes();
	DestroyFixMsgRes();
	DestroyUpgardeMsgRes();
	DestroyClearMsgRes();
}
void 军械厂::ClearAction(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (FindStation("升级")) { UPGARDE::upgardeStop(hcountry); }
	if (FindStation("维修")) { DelStation("维修"); }
	if (FindStation("等待")) { DelStation("等待"); }
	if (FindStation("单位训练")) { TRAIN::AQClear(m, lked, hcountry, units); }
	if (FindStation("拆除")) { DelStation("拆除"); }
}
void 军械厂::ClearHumans(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (!aq.empty()) TRAIN::AQClear(m, lked, hcountry, units);
	ClearAction(m, lked, hcountry, units);
	if (unit.人力) {
		for (int i = 0; i < units.size(); ++i) {
			if (units[i]->Test_kind() == 1 && units[i]->Test_mask() == 8 && units[i]->Test_rbp(unit.坐标) && units[i]->FindStation("驻扎")) {
				units[i]->setbackhome(m, lked);
				unit.人力--;
			}
			if (!unit.人力)break;
		}
	}
	unit.人力 = 0;
	ClearWhattodo();
}

bool 军械厂::chargeHunams() {
	if (unit.人力 < unit.上限人力)return true;
	else return false;
}
void 军械厂::setAttackmsg(int attack, int sround) {
	unit.攻击 += attack;
	if (unit.攻击距离 < sround) unit.攻击距离 = sround;
	unit.人力++;
}
void 军械厂::clearAttackmsg(vector<shared_ptr<UNIT>>& units, string name) {
	int sround = 0;
	for (int i = 0; i < units.size(); ++i) {
		if (units[i]->Test_name(name)) {
			unit.攻击 -= units[i]->return_unit().攻击;
		}
	}
	for (int i = 0; i < units.size(); ++i) {
		if (units[i]->Test_rbp(unit.坐标) && units[i]->FindStation("驻扎") && !units[i]->Test_name(name)) {
			if (sround <= units[i]->return_unit().攻击距离)
				sround = units[i]->return_unit().攻击距离;
		}
	}
	unit.攻击距离 = sround;
	unit.人力--;
}

void 军械厂::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
	HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players) {
	if (unit.类功能.gm == numOfgame)return;
	if (FindStation("拆除")) { ClearHumans(m, lked, hcountry, units); AddStation("拆除"); CLEAR::拆除(); }
	else {
		if (unit.人力) {
			FindEnemy(m, lked, players);
			if (!unit.类功能.enemy_rbp.empty()) {
				for (RBP rbp : unit.类功能.enemy_rbp) {
					battle.battleControl(m, { unit.类功能.fri,unit.name,rbp }, players);
				}
				unit.类功能.enemy_rbp.clear();
			}
		}
		if ((unit.血量 * 3 <= unit.上限血量 && (!FindStation("升级") && !FindStation("拆除"))) || FindStation("维修")) FIX::维修(hcountry);
		if (hcountry.develop && (chargeRes(hcountry) && (!FindStation("维修") && !FindStation("拆除"))) || FindStation("升级"))UPGARDE::升级(hcountry, units);
		if (!aq.empty()) {
			if (FindStation("待命") || 当前人数 < 单位集[aq.front().armynum - 1].人力) AddStation("征兵");
			if (FindStation("征兵"))CONSCRIPTION::征兵(units, hcountry);
			if (FindStation("等待") && waitmans >= 单位集[aq.front().armynum - 1].人力)chargehuman(units, hcountry);
			if (FindStation("单位训练"))TRAIN::训练(m, builded, lked, mapmsg, hcountry, units, af);
		}
	}
	if (unit.类功能.gm + 1 == numOfgame) {
		unit.类功能.gm++;
	}
}
void 军械厂::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
	vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask) {
	if (!aq.empty()) {
		if (FindStation("等待"))chargehuman(units, hcountry, true);
	}
	if (unit.类功能.gm + 1 == numOfgame) {
		if (unit.人力) {
			FindEnemy(m, lked, players);
			if (!unit.类功能.enemy_rbp.empty()) {
				for (RBP rbp : unit.类功能.enemy_rbp) {
					battle.battleControl(m, { unit.类功能.fri,unit.name,rbp }, players);
				}
				unit.类功能.enemy_rbp.clear();
			}
		}
		if (FindStation("维修"))FIX::维修(hcountry);
		if (hcountry.develop && FindStation("升级"))UPGARDE::升级(hcountry, units);
		if (!aq.empty()) {
			if (FindStation("单位训练"))TRAIN::训练(m, builded, lked, hcountry, units, af);
		}
		else if (FindStation("拆除"))CLEAR::拆除();
		{
			hcountry.SetWood(unit.产耗.木材);
			hcountry.SetStone(unit.产耗.石材);
			hcountry.SetMoney(unit.产耗.贝壳);
		}
		unit.类功能.gm++;
	}

}



哨塔::哨塔(ifstream& ifs) {
	Load(ifs);
	unit_am.unitnum = 9;
	unit_am.kind = 1;
	astar_find.setfri(unit.类功能.fri);
}
哨塔::哨塔(Build b, int fri) {
	create(b, fri);
	unit.name = "哨塔";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 9;
	unit.上限人力 = b.人力;
	unit.人力 = 0;
	astar_find.setfri(unit.类功能.fri);
}
哨塔::哨塔(Build b, int fri, int unitclass, HCountry& hcountry) {
	create(b, fri);
	unit.name = "哨塔";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 9;
	unit.上限人力 = b.人力;
	unit.人力 = 0;
	int num = unit.等级;
	while (unitclass > num) { UPGARDE::升级(hcountry); unitclass--; }
	astar_find.setfri(unit.类功能.fri);
}
void 哨塔::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver) {
	if (FindStation("拆除"))return;
	Resource used = returnRes();
	hcountry.SetFood(used.食物);
	hcountry.SetWood(used.木材);
	hcountry.SetStone(used.石材);
	hcountry.SetMoney(used.贝壳);
}
void 哨塔::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver) {
	if (FindStation("拆除"))return;
	if (unit.类功能.gm + 1 == numOfgame)return;
	Resource used = returnRes();
	used.木材 > 0 ? hcountry.回合生产.木材 += used.木材 : used.木材 < 0 ? hcountry.回合消耗.木材 += used.木材 : 0;
	used.石材 > 0 ? hcountry.回合生产.石材 += used.石材 : used.石材 < 0 ? hcountry.回合消耗.石材 += used.石材 : 0;
	used.贝壳 > 0 ? hcountry.回合生产.贝壳 += used.贝壳 : used.贝壳 < 0 ? hcountry.回合消耗.贝壳 += used.贝壳 : 0;
	used.食物 > 0 ? hcountry.回合生产.食物 += used.食物 : used.食物 < 0 ? hcountry.回合消耗.食物 += used.食物 : 0;
}
bool 哨塔::Stop_do(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (unit.人力 > 0) {
		for (int i = 0; i < units.size(); ++i) {
			if (units[i]->Test_kind() == 1 && units[i]->Test_rbp(unit.坐标) && FindStation("驻扎")) {
				if (units[i]->Test_mask() == 8) {
					units[i]->setbackhome(m, lked);
				}
				else {
					RBP rbp = GetEmptyRBP(m, lked);
					if (rbp.num != -1) {
						units[i]->TidyingUp(m, units);
						units[i]->Goto(m, lked, rbp, units);
					}
				}
			}
		}
	}
	if (unit.人力 == 0) {
		ClearWhattodo();
		return true;
	}
	else return false;
}
void 哨塔::Save(ofstream& ofs) {
	ofs.write((const char*)&unit_am, sizeof(unit_am));
	unit.Save(ofs);
	UPGARDE::Save_func(ofs);
	RECRUIT::Save_func(ofs);
	累计消耗.Save(ofs);
}
void 哨塔::Load(ifstream& ifs) {
	unit.Load(ifs);
	UPGARDE::Load_func(ifs);
	RECRUIT::Load_func(ifs);
	累计消耗.Load(ifs);
}

void 哨塔::DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	rec.x += OSIZE / 20;
	DrawBasicMsg(rend, rec, top, down);
	if (msgs.funcs.empty())PushButtons(rend);
	for (int i = 1; i < msgs.funcs.size(); ++i) {
		if (msgs.funcs[i].texts.empty())msgs.funcs[i].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[i].buttons.size(); ++n) {
			if (msgs.funcs[i].buttons[n].secfunc != 0) break;
			if (msgs.funcs[i].buttons[n].HightLight)print_portion(rend, img_more_button[4], msgs.funcs[i].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[3], msgs.funcs[i].buttons[n].rect, top, down);
			msgs.funcs[i].buttons[n].rect.x = rec.x + OSIZE * n;
			msgs.funcs[i].buttons[n].rect.y = rec.y;
			SDL_Rect rect = msgs.funcs[i].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[i].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[i].texts[n], rect, top, down);
		}
		rec.y += msgs.funcs[i].buttons[0].rect.h;
		if (msgs.funcs[i].buttons[0].func == 1 && msgs.funcs[i].buttons[0].open) {
			vector<string>names = {};
			for (int i = 0; i < units.size(); ++i)
				if (units[i]->Test_rbp(unit.坐标) && units[i]->Test_mask() <= 8 && units[i]->FindStation("驻扎"))names.emplace_back(units[i]->return_unit().name);
			DrawUnitDispatchMsg(rend, rec, top, down, names, units, i);
		}
		else if (msgs.funcs[i].buttons[0].func == 2 && msgs.funcs[i].buttons[0].open) { DrawFixMsg(rend, rec, top, down, i); }
		else if (msgs.funcs[i].buttons[0].func == 3 && msgs.funcs[i].buttons[0].open) { UPGARDE::DrawUpgardeMsg(rend, rec, top, down, i); }
		else if (msgs.funcs[i].buttons[0].func == 4 && msgs.funcs[i].buttons[0].open) { DrawClearMsg(rend, rec, top, down); }
	}
	if (FindStation("攻击"))DrawAttackMsg(rend, rec, top, down);
	else DestroyAttackMsgRes();
	{
		if (msgs.funcs[0].texts.empty())msgs.funcs[0].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[0].buttons.size(); ++n) {
			if (msgs.funcs[0].buttons[n].HightLight)print_portion(rend, img_more_button[14], msgs.funcs[0].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[13], msgs.funcs[0].buttons[n].rect, top, down);
			SDL_Rect rect = msgs.funcs[0].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[0].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[0].texts[n], rect, top, down);
		}
	}
}
int 哨塔::TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect) {
	if (rbp.x > 3 * OSIZE) {
		if (rbp.num == 1) {
			if (msgs.move) {
				for (int i = 0; i < msgs.funcs.size(); ++i)if (msgs.funcs[i].buttons[0].func == 1) {
					vector<string>names = {};
					for (int i = 0; i < units.size(); ++i)
						if (units[i]->Test_rbp(unit.坐标) && units[i]->Test_mask() <= 8 && units[i]->FindStation("驻扎"))names.emplace_back(units[i]->return_unit().name);
					setunitMove(sets.returnURBP(), m, lked, names, units, i);
					for (int j = 2; j < msgs.funcs[i].buttons.size(); ++j)msgs.funcs[i].buttons[j].open = false;
					break;
				}
				msgs.move = false;
			}
		}
	}
	else if (equalRBPs(rbp, rect)) {
		if (rbp.num == 1) {
			for (int i = 0; i < msgs.funcs.size(); ++i) {
				for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
					if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect)) {
						musicer.playsound(1);
						if (msgs.funcs[i].buttons[j].func == -1) {
							ClearSecs();
							return 1;
						}
						else if (msgs.funcs[i].buttons[j].func == 1) {
							if (msgs.funcs[i].buttons[j].secfunc == 0) {
								msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
								if (!msgs.funcs[i].buttons[j].open) for (int n = 2; n < msgs.funcs[i].buttons.size(); ++n) msgs.funcs[i].buttons[n].open = false;
							}
							else if (msgs.funcs[i].buttons[0].open) {
								for (int n = 1; n < msgs.funcs[i].buttons.size(); ++n) msgs.funcs[i].buttons[n].open = false;
								msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
								if (msgs.funcs[i].buttons[j].open) {
									msgs.move = true;
									msgs.setmass = false;
									msgs.build = 0;
								}
								else msgs.move = false;
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 2) {
							if (FindStation("拆除")) { musicer.playsound(26); msgs.funcs[i].buttons[0].open = false; DelStation("维修"); DestroyFixMsgRes(); }
							else {
								msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
								if (msgs.funcs[i].buttons[0].open)AddStation("维修");
								else { DelStation("维修"); DestroyFixMsgRes(); }
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 3) {
							if (!hcountry.develop || FindStation("拆除")) { musicer.playsound(26); msgs.funcs[i].buttons[0].open = false; UPGARDE::upgardeStop(hcountry); UPGARDE::DestroyUpgardeMsgRes(); }
							else {
								msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
								if (msgs.funcs[i].buttons[0].open) {
									if (chargeRes(hcountry, true))AddStation("升级");
									else msgs.funcs[i].buttons[0].open = false;
								}
								else { UPGARDE::upgardeStop(hcountry); UPGARDE::DestroyUpgardeMsgRes(); }
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 4) {
							msgs.funcs[i].buttons[0].open = !msgs.funcs[i].buttons[0].open;
							if (msgs.funcs[i].buttons[0].open) {
								for (int m = 0; m < msgs.funcs.size(); ++m)for (int n = 0; n < msgs.funcs[m].buttons.size(); ++n)if (m != i && n != j)msgs.funcs[m].buttons[n].open = false;
								AddStation("拆除");
								{
									if (FindStation("升级")) { UPGARDE::upgardeStop(hcountry); DestroyUpgardeMsgRes(); }
									if (FindStation("维修")) { DelStation("维修"); DestroyFixMsgRes(); }
								}
							}
							else { DelStation("拆除"); DestroyClearMsgRes(); }
						}
					}
				}
			}
		}
	}
	if (rbp.num == 2) {
		for (int i = 0; i < msgs.funcs.size(); ++i) {
			for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
				msgs.funcs[i].buttons[j].HightLight = false;
				if (msgs.funcs[i].buttons[j].open)msgs.funcs[i].buttons[j].HightLight = true;
				if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect))msgs.funcs[i].buttons[j].HightLight = true;
			}
		}
	}
	return 0;
}
void 哨塔::DestroyMsgRes() {
	for (int i = 0; i < msgs.simpletexts.size(); ++i)if (msgs.simpletexts[i])SDL_DestroyTexture(msgs.simpletexts[i]);
	for (int i = 0; i < msgs.texts.size(); ++i)if (msgs.texts[i])SDL_DestroyTexture(msgs.texts[i]);
	for (int i = 0; i < msgs.funcs.size(); ++i)
		for (int n = 0; n < msgs.funcs[i].texts.size(); ++n) if (msgs.funcs[i].texts[n])SDL_DestroyTexture(msgs.funcs[i].texts[n]);
	msgs = {};
	DestroyAttackMsgRes();
	DestroyFixMsgRes();
	DestroyUpgardeMsgRes();
	DestroyClearMsgRes();
}
void 哨塔::ClearAction(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (FindStation("升级")) { UPGARDE::upgardeStop(hcountry); }
	if (FindStation("维修")) { DelStation("维修"); }
	if (FindStation("拆除")) { DelStation("拆除"); }
}
void 哨塔::ClearHumans(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	ClearAction(m, lked, hcountry, units);
	if (unit.人力) {
		for (int i = 0; i < units.size(); ++i) {
			if (units[i]->Test_kind() == 1 && units[i]->Test_mask() == 8 && units[i]->Test_rbp(unit.坐标) && units[i]->FindStation("驻扎")) {
				units[i]->setbackhome(m, lked);
				unit.人力--;
			}
			if (!unit.人力)break;
		}
	}
	unit.人力 = 0;
	ClearWhattodo();
}

bool 哨塔::chargeHunams() {
	if (unit.人力 < unit.上限人力)return true;
	else return false;
}
void 哨塔::setAttackmsg(int attack) {
	unit.人力++;
	unit.攻击距离 = 2;
}
void 哨塔::clearAttackmsg(vector<shared_ptr<UNIT>>& units, string name) {
	unit.人力--;
	if (unit.人力 <= 0)unit.攻击距离 = 0;
}

void 哨塔::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
	HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players) {
	if (unit.类功能.gm == numOfgame)return;
	if (FindStation("拆除")) { ClearHumans(m, lked, hcountry, units); AddStation("拆除"); CLEAR::拆除(); }
	else {
		if (unit.人力) {
			FindEnemy(m, lked, players);
			if (!unit.类功能.enemy_rbp.empty()) {
				int strong = unit.人力;
				while (strong) {
					for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
						battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
						if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
							unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
						strong--;
					}
					if (unit.类功能.enemy_rbp.empty())break;
				}
				unit.类功能.enemy_rbp.clear();
			}
		}
		if ((unit.血量 * 3 <= unit.上限血量 && (!FindStation("升级") && !FindStation("拆除"))) || FindStation("维修")) FIX::维修(hcountry);
		if (hcountry.develop && (chargeRes(hcountry) && (!FindStation("维修") && !FindStation("拆除"))) || FindStation("升级"))UPGARDE::升级(hcountry, units);
	}
	if (unit.人力 == 0) GetRecruiting_Guards(m, lked, hcountry, units);
	else if (abs(attackgm - numOfgame) > 5)Dismiss_Guards(m, lked, hcountry, units);
	if (unit.类功能.gm + 1 == numOfgame) {
		unit.类功能.gm++;
	}
}
void 哨塔::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
	vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask) {
	if (unit.类功能.gm + 1 == numOfgame) {
		if (unit.人力) {
			FindEnemy(m, lked, players);
			if (!unit.类功能.enemy_rbp.empty()) {
				int strong = unit.人力;
				while (strong) {
					for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
						battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
						if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
							unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
						strong--;
					}
					if (unit.类功能.enemy_rbp.empty())break;
				}
				unit.类功能.enemy_rbp.clear();
			}
		}
		if (FindStation("维修"))FIX::维修(hcountry);
		if (hcountry.develop && FindStation("升级"))UPGARDE::升级(hcountry, units);
		if (FindStation("拆除"))CLEAR::拆除();
		{
			Resource used = returnRes();
			hcountry.SetFood(used.食物);
			hcountry.SetWood(used.木材);
			hcountry.SetStone(used.石材);
			hcountry.SetMoney(used.贝壳);
		}
		unit.类功能.gm++;
	}
}



平民::平民(ifstream& ifs) {
	Load(ifs);
	unit_am.unitnum = 8;
	unit_am.kind = 2;
	astar.setfri(unit.类功能.fri);
}
平民::平民(Army a, int mask, int fri) {
	create(a, fri);
	unit.name = "平民";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 8;
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
平民::平民(Army a, int mask, vector<shared_ptr<UNIT>>& units, int fri) {
	create(a, fri);
	unit.name = "平民";
	unit.name = createAname(unit.name);
	AddStation("休息");
	unit_am.unitnum = unit.unit_num = 8;
	根 = a.坐标;
	for (auto& u : units) {
		if (u->return_unit().类功能.kind == "建筑" && u->return_unit().unit_num <= 2 && equalRBP(u->return_unit().坐标, 根)) {
			if (u->return_unit().unit_num == 1) {
				auto ping = dynamic_cast<主城*>(u.get());
				if (ping != nullptr) {
					ping->setNameList(unit.name);
					home_id = ping->return_unit().name;
				}
				break;
			}
			else if (u->return_unit().unit_num == 2) {
				auto ping = dynamic_cast<民房*>(u.get());
				if (ping != nullptr) {
					ping->setNameList(unit.name);
					home_id = ping->return_unit().name;
				}
				break;
			}
		}
	}
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
平民::平民(Army a, int mask, string name, string home, int fri) {
	create(a, fri);
	unit.name = name;
	unit_am.unitnum = unit.unit_num = 8;
	AddStation("休息");
	根 = a.坐标;
	home_id = home;
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
void 平民::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver) {
	hcountry.SetFood(unit.产耗.食物);
	hcountry.SetMoney(unit.产耗.贝壳);
	if (FindStation("采集")) {
		MAPLOCK_GUARD;
		Resource haved = map_res[m[unit.坐标.y][unit.坐标.x].map_num - 1];
		if (m[unit.坐标.y][unit.坐标.x].mapmsg.D_Mountain)haved = map_res[4];
		hcountry.SetFood(haved.食物);
		hcountry.SetWood(haved.木材);
		hcountry.SetStone(haved.石材);
		hcountry.SetMoney(haved.贝壳);
	}
}
void 平民::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver) {
	if (unit.类功能.gm + 1 == numOfgame)return;
	Resource used = returnRes();
	if (FindStation("采集")) {
		MAPLOCK_GUARD;
		Resource haved = map_res[m[unit.坐标.y][unit.坐标.x].map_num - 1];
		if (m[unit.坐标.y][unit.坐标.x].mapmsg.D_Mountain)haved = map_res[4];
		used.食物 += haved.食物;
		used.木材 += haved.木材;
		used.石材 += haved.石材;
		used.贝壳 += haved.贝壳;
	}
	{
		used.木材 > 0 ? hcountry.回合生产.木材 += used.木材 : used.木材 < 0 ? hcountry.回合消耗.木材 += used.木材 : 0;
		used.石材 > 0 ? hcountry.回合生产.石材 += used.石材 : used.石材 < 0 ? hcountry.回合消耗.石材 += used.石材 : 0;
		used.贝壳 > 0 ? hcountry.回合生产.贝壳 += used.贝壳 : used.贝壳 < 0 ? hcountry.回合消耗.贝壳 += used.贝壳 : 0;
		used.食物 > 0 ? hcountry.回合生产.食物 += used.食物 : used.食物 < 0 ? hcountry.回合消耗.食物 += used.食物 : 0;
	}
}
void 平民::Goto(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP end, vector<shared_ptr<UNIT>>& units) {
	{
		MAPLOCK_UNIQUE;
		if (m[end.y][end.x].map_num == 6 || m[end.y][end.x].map_num == 0) {
			if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
			MAPUNLOCK;
			return;
		}
		if (equalRBP(unit.坐标, end)) {
			if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
			MAPUNLOCK;
			return;
		}
		if (FindStation("建造主城") || FindStation("服役") || FindStation("训练")) {
			if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
			MAPUNLOCK;
			return;
		}
		if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri)) {
			MAPUNLOCK;
			if (astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end).empty()) {
				if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
				return;
			}
		}
		{ MAPUNLOCKED MAPUNLOCK; }
	}
	MAPLOCK_UNIQUE;
	if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri) && ((m[end.y][end.x].army_num || (m[end.y][end.x].build_num && sets.returnSelfmask() != m[end.y][end.x].fri)))) {
		if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
		MAPUNLOCK;
		return;
	}
	int mask = 0;
	string oldid = unit.other_id;
	{
		if (FindStation("赴役")) mask = 1;
		if (FindStation("服役")) mask = 2;
		if (FindStation("驻扎")) mask = 3;
		if (FindStation("工作")) mask = 4;
		if (FindStation("休息")) mask = 5;
	}
	if (m[end.y][end.x].fri != 0) {
		if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri)) {
			for (int i = 0; i < units.size(); ++i) {
				if (units[i]->Test_rbp(end) && units[i]->Test_kind() == 2) {
					unit.类功能.moretodo.clear();
					if (units[i]->return_unit().unit_num == 1 || units[i]->return_unit().unit_num == 2) {
						bool backhome = false;
						if (units[i]->return_unit().unit_num == 1) {
							auto ping = dynamic_cast<主城*>(units[i].get());
							if (ping != nullptr) {
								if (ping->equalHunams(units) && ping->FindStation("等待")) {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("参军");
										unit.other_id = ping->return_unit().name;
										ping->sethumans();
									}
								}
								else {
									for (string str : ping->returnlist()) {
										if (str == unit.name) {
											backhome = true;
											break;
										}
									}
									if (backhome) {
										MAPUNLOCK;
										if (SetWay(m, lked, end, 0))AddStation("回家");
									}
									else {
										MAPUNLOCK;
										if (SetWay(m, lked, end, 0)) {
											AddStation("移动");
											unit.类功能.moretodo.emplace_back("驻守");
										}
									}
								}
							}
						}
						else if (units[i]->return_unit().unit_num == 2) {
							auto ping = dynamic_cast<民房*>(units[i].get());
							if (ping != nullptr) {
								for (string str : ping->returnlist()) {
									if (str == unit.name) {
										backhome = true;
										break;
									}
								}
								if (backhome) {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0))AddStation("回家");
								}
								else {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻守");
									}
								}
							}
						}
					}
					else if (units[i]->return_unit().unit_num == 3 || units[i]->return_unit().unit_num == 4 ||
						units[i]->return_unit().unit_num == 5 || units[i]->return_unit().unit_num == 6) {
						if (units[i]->return_unit().人力 < units[i]->return_unit().上限人力) {
							MAPUNLOCK;
							if (SetWay(m, lked, end, 0)) {
								AddStation("赴职");
								unit.other_id = units[i]->return_unit().name;
							}
						}
						else {
							MAPUNLOCK;
							if (SetWay(m, lked, end, 0)) {
								AddStation("移动");
								unit.类功能.moretodo.emplace_back("驻守");
							}
						}
					}
					else if (units[i]->return_unit().unit_num == 7 || units[i]->return_unit().unit_num == 8) {
						if (units[i]->return_unit().unit_num == 7) {
							auto ping = dynamic_cast<兵营*>(units[i].get());
							if (ping != nullptr) {
								if (ping->equalHunams(units) && ping->FindStation("等待")) {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("参军");
										unit.other_id = ping->return_unit().name;
										ping->sethumans();
									}
								}
								else if (ping->chargeHunams()) {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻扎");
									}
								}
								else {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻守");
									}
								}
							}
						}
						if (units[i]->return_unit().unit_num == 8) {
							auto ping = dynamic_cast<军械厂*>(units[i].get());
							if (ping != nullptr) {
								if (ping->equalHunams(units) && ping->FindStation("等待")) {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("参军");
										unit.other_id = ping->return_unit().name;
										ping->sethumans();
									}
								}
								else if (ping->chargeHunams()) {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻扎");
									}
								}
								else {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻守");
									}
								}
							}
						}
					}
					else if (units[i]->return_unit().unit_num == 9) {
						auto ping = dynamic_cast<哨塔*>(units[i].get());
						if (ping != nullptr)
							if (ping->chargeHunams()) {
								MAPUNLOCK;
								if (SetWay(m, lked, end, 0)) {
									AddStation("移动");
									unit.类功能.moretodo.emplace_back("驻扎");
								}
							}
							else {
								MAPUNLOCK;
								if (SetWay(m, lked, end, 0)) {
									AddStation("移动");
									unit.类功能.moretodo.emplace_back("驻守");
								}
							}
					}
					break;
				}
			}
		}
		else {
			unit.类功能.moretodo.clear();
			unit.类功能.enemy_rbp.clear();
			if (abs(end.x - unit.坐标.x) <= unit.攻击距离 && abs(end.y - unit.坐标.y) <= unit.攻击距离) {
				AddStation("攻击");
				unit.类功能.enemy_rbp.emplace_back(end);
			}
			else {
				MAPUNLOCK;
				if (SetWay(m, lked, end, 1)) {
					AddStation("赴击");
					unit.类功能.moretodo.emplace_back("攻击");
					unit.类功能.enemy_rbp.emplace_back(end);
				}
			}
		}
	}
	else {
		unit.类功能.moretodo.clear();
		if (m[end.y][end.x].buildingmsg.downOfbuild && m[end.y][end.x].buildingmsg.frimask == unit.类功能.fri) {
			if (m[end.y][end.x].buildingmsg.WorkerHas == false) {
				MAPUNLOCK;
				if (SetWay(m, lked, end, 0)) {
					AddStation("赴役");
					MAPLOCK_GUARD;
					m[end.y][end.x].buildingmsg.WorkerHas = true;
				}
			}
		}
		else {
			MAPUNLOCK; 
			if (SetWay(m, lked, end, 0)) AddStation("赴工");
		}
	}
	{
		if (mask == 1 && !FindStation("赴役")) {
			m[end.y][end.x].buildingmsg.WorkerHas = false;
		}
		if (mask == 2 && !FindStation("服役")) {
			for (int i = 0; i < units.size(); ++i) {
				if (units[i]->return_unit().unit_num == 1 && units[i]->return_unit().类功能.kind == "建筑") {
					auto ping = dynamic_cast<主城*>(units[i].get());
					if (ping != nullptr) {
						ping->setServiceLose(m, unit.坐标);
					}
					break;
				}
			}
		}
		if (mask == 3 && !FindStation("驻扎")) { STATIONED::TidyingUp(m, units); }
		if (mask == 4 && !FindStation("工作")) {
			for (int i = 0; i < units.size(); ++i) {
				if (units[i]->Test_kind() == 2 && units[i]->Test_rbp(unit.坐标) && units[i]->Test_name(oldid)) {
					units[i]->changeman(-1);
					if (units[i]->return_unit().人力 == 0) {
						units[i]->DelStation("生产");
						units[i]->AddStation("待命");
					}
					break;
				}
			}
		}
		if (mask == 5 && !FindStation("休息")) {
			for (int i = 0; i < units.size(); ++i) {
				if (units[i]->Test_kind() == 2 && units[i]->Test_name(home_id)) {
					units[i]->changeman(1);
					break;
				}
			}
		}
	}
	{ MAPUNLOCKED MAPUNLOCK; }
}
void 平民::Save(ofstream& ofs) {
	ofs.write((const char*)&unit_am, sizeof(unit_am));
	unit.Save(ofs);
	MOVE::Save_func(ofs);
	GATHER::Save_func(ofs);
	GARRISON::Save_func(ofs);
	BUILDING_MAJORCITY::Save_func(ofs);
	ofs.write((const char*)&is_buildedcity, sizeof(is_buildedcity));
	ofs.write((const char*)&nofity, sizeof(nofity));
}
void 平民::Load(ifstream& ifs) {
	unit.Load(ifs);
	MOVE::Load_func(ifs);
	GATHER::Load_func(ifs);
	GARRISON::Load_func(ifs);
	BUILDING_MAJORCITY::Load_func(ifs);
	ifs.read((char*)&is_buildedcity, sizeof(is_buildedcity));
	ifs.read((char*)&nofity, sizeof(nofity));
}

void 平民::DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	rec.x += OSIZE / 20;
	DrawBasicMsg(rend, rec, top, down);
	if (msgs.funcs.empty())PushButtons(rend);
	for (int i = 1; i < msgs.funcs.size(); ++i) {
		if (msgs.funcs[i].texts.empty())msgs.funcs[i].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[i].buttons.size(); ++n) {
			if (msgs.funcs[i].buttons[n].secfunc != 0) break;
			if (msgs.funcs[i].buttons[n].HightLight)print_portion(rend, img_more_button[4], msgs.funcs[i].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[3], msgs.funcs[i].buttons[n].rect, top, down);
			msgs.funcs[i].buttons[n].rect.x = rec.x + OSIZE * n;
			msgs.funcs[i].buttons[n].rect.y = rec.y;
			SDL_Rect rect = msgs.funcs[i].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[i].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[i].texts[n], rect, top, down);
		}
		rec.y += msgs.funcs[i].buttons[0].rect.h;
	}
	if (FindStation("攻击"))DrawAttackMsg(rend, rec, top, down);
	else DestroyAttackMsgRes();
	if (FindStation("移动") || FindStation("赴职") || FindStation("赴工") || FindStation("参军") || FindStation("赴击") ||
		FindStation("探索") || FindStation("赴役") || FindStation("回家") || FindStation("会和") || FindStation("离开"))DrawMoveMsg(rend, rec, top, down);
	else DestroyMoveMsgRes();
	if (FindStation("驻守"))DrawGarrisonMsg(rend, rec, top, down);
	else DestroyGarrisonMsgRes();
	if (FindStation("采集"))DrawGatherMsg(m, rend, rec, top, down);
	else DestroyGatherMsgRes();
	if (FindStation("建造主城"))DrawBuildingMajorMsg(rend, rec, top, down);
	else DestroyBuildingMajorMsgRes();
	{
		if (msgs.funcs[0].texts.empty())msgs.funcs[0].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[0].buttons.size(); ++n) {
			if (msgs.funcs[0].buttons[n].HightLight)print_portion(rend, img_more_button[14], msgs.funcs[0].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[13], msgs.funcs[0].buttons[n].rect, top, down);
			SDL_Rect rect = msgs.funcs[0].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[0].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[0].texts[n], rect, top, down);
		}
	}
}
int 平民::TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect) {
	if (rbp.x > 3 * OSIZE) {
		if (rbp.num == 1) {
			if (msgs.move) {
				Goto(m, lked, sets.returnURBP(), units);
				msgs.move = false;
				msgs.funcs[1].buttons[0].open = false;
			}
			if (msgs.attack) {
				if (chargeNeighboringRBP(unit.坐标, end)) {
					AddStation("攻击");
					unit.类功能.enemy_rbp.clear();
					unit.类功能.enemy_rbp.emplace_back(end);
				}
				else Goto(m, lked, sets.returnURBP(), units);
				msgs.attack = false;
				msgs.funcs[2].buttons[0].open = false;
			}
		}
	}
	else if (equalRBPs(rbp, rect)) {
		if (rbp.num == 1) {
			for (int i = 0; i < msgs.funcs.size(); ++i) {
				for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
					if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect)) {
						musicer.playsound(1);
						if (msgs.funcs[i].buttons[j].func == -1) {
							ClearSecs();
							return 1;
						}
						else if (msgs.funcs[i].buttons[j].func == 1) {
							msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
							msgs.move = msgs.funcs[i].buttons[j].open;
							if (msgs.move)msgs.attack = false;
						}
						else if (msgs.funcs[i].buttons[j].func == 2) {
							msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
							msgs.attack = msgs.funcs[i].buttons[j].open;
							if (msgs.attack)msgs.move = false;
						}
						else if (msgs.funcs[i].buttons[j].func == 3) {
							AddStation("驻守");
						}
						else if (msgs.funcs[i].buttons[j].func == 4) {
							AddStation("采集");
						}
					}
				}
			}
		}
	}
	if (rbp.num == 2) {
		for (int i = 0; i < msgs.funcs.size(); ++i) {
			for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
				msgs.funcs[i].buttons[j].HightLight = false;
				if (msgs.funcs[i].buttons[j].open)msgs.funcs[i].buttons[j].HightLight = true;
				if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect))msgs.funcs[i].buttons[j].HightLight = true;
			}
		}
	}
	return 0;
}
void 平民::DestroyMsgRes() {
	for (int i = 0; i < msgs.simpletexts.size(); ++i)if (msgs.simpletexts[i])SDL_DestroyTexture(msgs.simpletexts[i]);
	for (int i = 0; i < msgs.texts.size(); ++i)if (msgs.texts[i])SDL_DestroyTexture(msgs.texts[i]);
	for (int i = 0; i < msgs.funcs.size(); ++i)
		for (int n = 0; n < msgs.funcs[i].texts.size(); ++n) if (msgs.funcs[i].texts[n])SDL_DestroyTexture(msgs.funcs[i].texts[n]);
	msgs = {};
	DestroyAttackMsgRes();
	DestroyMoveMsgRes();
	DestroyGarrisonMsgRes();
	DestroyGatherMsgRes();
	DestroyBuildingMajorMsgRes();
}

void 平民::sethome(RBP rbp, string name) {
	根 = rbp;
	home_id = name;
}
void 平民::getAnewrbp(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	vector<RBP>places;
	for (int i = 根.y - 5; i <= 根.y + 5 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
		if (i < 0)continue;
		for (int j = 根.x - 5; j <= 根.x + 5 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
			if (j < 0)continue;
			if (chargeDistance(根, { j,i,0 }, 5, 2)) {
				RBP rbp = { j,i,0 };
				places.emplace_back(rbp);
			}
		}
	}
	while (!places.empty()) {
		int num = rand() % places.size();
		MAPLOCK_UNIQUE;
		if (m[places[num].y][places[num].x].fri == 0 && m[places[num].y][places[num].x].map_num != 6) {
			MAPUNLOCK;
			WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, places[num]);
			if (!WAY.empty()) {
				end = places[num];
				return;
			}
			else places.erase(places.begin() + num);
		}
		else places.erase(places.begin() + num);
	}
	RBP rbp = {};
	while (1) {
		rbp = chargeMaprbp(m, lked, houserbp, hcountry);
		if (astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp).empty())continue;
		else break;
	}
	命令("赴工", rbp);//赴工地点的特殊处理
	DelStation("会和");
	WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp);
}
void 平民::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
	HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players) {
	if (unit.类功能.gm == numOfgame)return;
	if (FindStation("离开")) {
		for (int i = 行动点数; i >= 0; --i) {
			移动(m, lked, houserbp, mapmsg, hcountry, units, players);
		}
		行动点数 = 单位集[unit.unit_num - 1].行动点数;
		return;
	}
	if (FindStation("会和")) {
		for (int i = unit.坐标.y - 5; i <= unit.坐标.y + 5 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = unit.坐标.x - 5; j <= unit.坐标.x + 5 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				if (!equalRBP(unit.坐标, 根) && equalRBP(根, { j,i,0 })) {
					MAPLOCK_UNIQUE;
					if ((m[根.y][根.x].army_num == 9 || m[根.y][根.x].army_num == 10) && m[根.y][根.x].fri == unit.类功能.fri) AddStation("驻守");
					else if ((m[根.y][根.x].build_num == 1 || m[根.y][根.x].build_num == 2) && m[根.y][根.x].fri == unit.类功能.fri) {
						MAPUNLOCK;
						setbackhome(m, lked);
					}
					{ MAPUNLOCKED MAPUNLOCK; }
				}
			}
		}
	}
	if (FindStation("驻守")) {
		MAPLOCK_UNIQUE;
		if (m[unit.坐标.y][unit.坐标.x].build_num == 9) {
			MAPUNLOCK;
			STATIONED::Stationed_Human(m, hcountry, units);
		}
		else MAPUNLOCK;
		GARRISON::驻守();
		for (int i = 0; i < units.size(); ++i)if (units[i]->Test_name(home_id)) { setbackhome(m, lked); }
	}
	if (!hcountry.countrybuilded[2] && hcountry.develop) {
		hcountry.countrybuilded[2] = true;
		vector<RBP>lv;
		for (int i = unit.坐标.y - 1; i <= unit.坐标.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = unit.坐标.x - 1; j <= unit.坐标.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				MAPLOCK_GUARD;
				if (m[i][j].army_num == 0 && (m[i][j].map_num == 1 || m[i][j].map_num == 5)) {
					RBP rbp = { j,i,0 };
					lv.emplace_back(rbp);
				}
			}
		}
		if (lv.empty())hcountry.countrybuilded[2] = false;
		else {
			bool b = false;
			for (RBP rbp : lv) {
				int sump = 0;
				int sumd = 0;
				for (int i = unit.坐标.y - 1; i <= unit.坐标.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
					if (i < 0)continue;
					for (int j = unit.坐标.x - 1; j <= unit.坐标.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
						if (j < 0)continue;
						MAPLOCK_GUARD;
						if ((m[i][j].map_num == 1 || m[i][j].map_num == 5) && m[i][j].build_num == 0)
							sump++;
						if (m[i][j].map_num == 5)sumd++;
					}
				}
				if (sump > 3 && sumd < 3) {
					命令("寻址", { rbp.x,rbp.y,0 }, "", m);
					WAY = astar.AStar_Search(m, lked, unit.坐标, { rbp.x,rbp.y,0 }, 0);
					b = true;
				}
			}
			if (!b)hcountry.countrybuilded[2] = false;
		}
	}
	if (FindStation("建造主城"))buildedcity(m, builded, lked, houserbp, plants, hcountry, units);
	if (FindStation("待命") || FindStation("休息")) GATHER::赴工(m, lked, houserbp, hcountry, mapmsg, units);
	if (FindStation("采集")) {
		if (!hcountry.countrybuilded[2]) { GATHER::赴工(m, lked, houserbp, hcountry, mapmsg, units); }
		else GATHER::chargeGatherRBP(m, lked, houserbp, hcountry);
	}
	if (FindStation("赴工") && equalRBP(unit.坐标, end))GATHER::采集(hcountry);
	if (FindStation("赴职") && equalRBP(unit.坐标, end))WORK::工作(m, hcountry, units);
	if (FindStation("参军") && equalRBP(unit.坐标, end))DRILL::训练(m, hcountry, units);
	if (FindStation("回家") && equalRBP(unit.坐标, end))BACKHOME::回家(m, lked, hcountry, units);
	if (FindStation("赴役") && equalRBP(unit.坐标, end))SERVICE::服役(m, hcountry, units);
	if (unit.类功能.gm + 1 == numOfgame) {
		if (行动点数) {
			FindEnemy(m, lked, players);
			if (!unit.类功能.enemy_rbp.empty()) {
				if (!FindStation("攻击")) AddStation("攻击");
				for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
					battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
					if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
				}
				行动点数 = 0;
			}
			else if (FindStation("攻击"))AddStation("驻守");
		}
		if (FindStation("移动") || FindStation("赴职") || FindStation("赴工") ||
			FindStation("寻址") || FindStation("逃跑") || FindStation("参军") ||
			FindStation("探索") || FindStation("赴役") || FindStation("回家") ||
			FindStation("会和") || FindStation("离开")) {
			if (WAY.empty() && end.num != -1) {
				WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
			}
			RBP rbp = unit.坐标;
			rbp.num = 行动点数;
			for (int i = 行动点数; i >= 0; --i) {
				bool br = 移动(m, lked, houserbp, mapmsg, hcountry, units, players);
				MAPLOCK_UNIQUE;
				if (i == rbp.num && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(15, unit.类功能.fri == sets.returnSelfmask());
				if (m[unit.坐标.y][unit.坐标.x].buildingmsg.downOfbuild && !sets.testCampTrue(m[unit.坐标.y][unit.坐标.x].buildingmsg.frimask, unit.类功能.fri)) {
					MAPUNLOCK;
					AttackBuildingPlace(m, players);
				}
				else MAPUNLOCK;
				if (br) {
					if (FindStation("赴工"))GATHER::采集(hcountry);
					else if (FindStation("赴职"))WORK::工作(m, hcountry, units);
					else if (FindStation("参军"))DRILL::训练(m, hcountry, units);
					else if (FindStation("赴役"))SERVICE::服役(m, hcountry, units);
					else if (FindStation("寻址") && !hcountry.countrybuilded[0]) buildingcity(m, hcountry, units);
					else if (FindStation("回家"))BACKHOME::回家(m, lked, hcountry, units);
					else if (FindStation("会和") && equalRBP(end, 根)) getAnewrbp(m, lked, houserbp, hcountry, units);
					else if (FindStation("逃跑")) setbackhome(m, lked);
					break;
				}
			}
		}
		行动点数 = 单位集[unit.unit_num - 1].行动点数;
		unit.类功能.gm++;
	}
}
void 平民::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
	vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask) {
	if (FindStation("离开")) {
		for (int i = 行动点数; i >= 0; --i) {
			移动(m, lked, hcountry, units, players);
		}
		行动点数 = 单位集[unit.unit_num - 1].行动点数;
		return;
	}
	if (!is_buildedcity) {
		for (int i = 0; i < units.size(); ++i) {
			if (units[i]->return_unit().unit_num == 1 && units[i]->return_unit().类功能.kind == "建筑") {
				is_buildedcity = true;
				nofity = false;
				break;
			}
		}
	}
	if (FindStation("待命") || WAY.empty()) { if (!unit.类功能.moretodo.empty()) AddStation(unit.类功能.moretodo[0]); }
	//如果有问题记得及时检查代码
	if (行动点数) {
		if (FindStation("攻击")) {
			if (!unit.类功能.enemy_rbp.empty() && FindEnemy(m, unit.类功能.enemy_rbp[0])) {
				for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
					if (abs(unit.类功能.enemy_rbp[i].x - unit.坐标.x) > unit.攻击距离 || abs(unit.类功能.enemy_rbp[i].y - unit.坐标.y) > unit.攻击距离) {
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
						continue;
					}
					battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
					if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
				}
				行动点数 = 0;
			}
			else {
				FindEnemy(m, lked, players);
				if (!unit.类功能.enemy_rbp.empty()) {
					for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
						if (abs(unit.类功能.enemy_rbp[i].x - unit.坐标.x) > unit.攻击距离 || abs(unit.类功能.enemy_rbp[i].y - unit.坐标.y) > unit.攻击距离) {
							unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
							continue;
						}
						battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
						if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
							unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
					}
					行动点数 = 0;
				}
			}
			if (unit.类功能.enemy_rbp.empty())AddStation("驻守");
		}
		if (FindStation("移动") || FindStation("赴职") || FindStation("赴工") ||
			FindStation("寻址") || FindStation("参军") ||
			FindStation("探索") || FindStation("赴役") || FindStation("回家") ||
			FindStation("会和") || FindStation("离开") || FindStation("赴击")) {
			if (WAY.empty())  WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);//这里寻路做一下功能区分
			RBP rbp = unit.坐标;
			rbp.num = 行动点数;
			for (int i = 行动点数; i >= 0; --i) {
				bool br = 移动(m, lked, hcountry, units, players);
				MAPLOCK_UNIQUE;
				if (i == rbp.num && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(15, unit.类功能.fri == sets.returnSelfmask());
				MAPUNLOCK;
				if (br) {
					if (!unit.类功能.moretodo.empty()) {
						if (unit.类功能.moretodo[0] == "驻扎") {
							if (m[unit.坐标.y][unit.坐标.x].build_num == 7 || m[unit.坐标.y][unit.坐标.x].build_num == 8 || m[unit.坐标.y][unit.坐标.x].build_num == 9)STATIONED::Stationed(m, hcountry, units);
							unit.类功能.moretodo.clear();
							break;
						}
					}
					if (FindStation("赴工"))GATHER::采集(hcountry, true);
					else if (FindStation("赴职"))WORK::工作(m, hcountry, units);
					else if (FindStation("参军"))DRILL::训练(m, hcountry, units, true);
					else if (FindStation("赴役"))SERVICE::服役(m, hcountry, units, true);
					else if (FindStation("回家"))BACKHOME::回家(m, lked, hcountry, units);
					else if (FindStation("会和") && equalRBP(end, 根)) getAnewrbp(m, lked, houserbp, hcountry, units);
					else if (FindStation("赴击")) {
						if (FindEnemy(m))AddStation("攻击");
						else AddStation("采集");
					}
					else AddStation("采集");
					break;
				}
			}
		}
	}
	if (unit.类功能.gm + 1 == numOfgame) {
		if (FindStation("会和")) {
			for (int i = unit.坐标.y - 5; i <= unit.坐标.y + 5 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
				if (i < 0)continue;
				for (int j = unit.坐标.x - 5; j <= unit.坐标.x + 5 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
					if (j < 0)continue;
					if (!equalRBP(unit.坐标, 根) && equalRBP(根, { j,i,0 })) {
						MAPLOCK_UNIQUE;
						if ((m[根.y][根.x].army_num == 9 || m[根.y][根.x].army_num == 10) && m[根.y][根.x].fri == unit.类功能.fri) {
							AddStation("驻守");
						}
						else if ((m[根.y][根.x].build_num == 1 || m[根.y][根.x].build_num == 2) && m[根.y][根.x].fri == unit.类功能.fri) {
							MAPUNLOCK;
							setbackhome(m, lked);
						}
						{ MAPUNLOCKED MAPUNLOCK; }
					}
				}
			}
		}
		if (FindStation("驻守")) {
			GARRISON::驻守();
			FindEnemy(m, lked, players);
			if (!unit.类功能.enemy_rbp.empty())
				AddStation("攻击");
		}
		if (FindStation("建造主城")) {
			MAPLOCK_UNIQUE;
			if ((m[unit.坐标.y][unit.坐标.x].map_num != 1 && m[unit.坐标.y][unit.坐标.x].map_num != 5) || !hcountry.develop || is_buildedcity) {
				AddStation("采集");
				musicer.playsound(26);
			}
			else {
				if (!nofity) {
					nofity = true;
					if (unit.类功能.fri == sets.returnSelfmask()) sets.chatbar.PushChar("建造建筑:主城", 1, 0, unit.坐标);
					if (m[unit.坐标.y][unit.坐标.x].visit) musicer.playsound(13, unit.类功能.fri == sets.returnSelfmask());
				}
				MAPUNLOCK;
				buildedcity(m, builded, lked, houserbp, plants, hcountry, units);
			}
			{ MAPUNLOCKED MAPUNLOCK; }
		}
		if (FindStation("赴工") && equalRBP(unit.坐标, end))GATHER::采集(hcountry, true);
		if (FindStation("赴职") && equalRBP(unit.坐标, end))WORK::工作(m, hcountry, units);
		if (FindStation("参军") && equalRBP(unit.坐标, end))DRILL::训练(m, hcountry, units, true);
		if (FindStation("回家") && equalRBP(unit.坐标, end))BACKHOME::回家(m, lked, hcountry, units);
		if (FindStation("赴役") && equalRBP(unit.坐标, end))SERVICE::服役(m, hcountry, units, true);

		hcountry.SetFood(unit.产耗.食物);
		hcountry.SetMoney(unit.产耗.贝壳);
		if (FindStation("采集")) {
			MAPLOCK_GUARD;
			Resource haved = map_res[m[unit.坐标.y][unit.坐标.x].map_num - 1];
			if (m[unit.坐标.y][unit.坐标.x].mapmsg.D_Mountain)haved = map_res[4];
			hcountry.SetFood(haved.食物);
			hcountry.SetWood(haved.木材);
			hcountry.SetStone(haved.石材);
			hcountry.SetMoney(haved.贝壳);
		}
		unit.类功能.gm++;
	}
}



民兵::民兵(ifstream& ifs) {
	Load(ifs);
	unit_am.unitnum = 1;
	unit_am.kind = 2;
	astar.setfri(unit.类功能.fri);
}
民兵::民兵(Army a, int mask, int fri) {
	create(a, fri);
	unit.name = "民兵";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 1;
	end = { 0,0,-1 };
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
民兵::民兵(Army a, int mask, vector<unitFmt>& af, int fri) {
	create(a, fri);
	unit.name = "民兵";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 1;
	teammask = mask;
	end = { 0,0,-1 };
	for (unitFmt& uf : af) {
		if (uf.teammask == mask) {
			unitmsg um = { unit.name,unit.unit_num,mask };
			uf.armymsg.emplace_back(um);
			uf.setted = true;
		}
	}
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
	if (mask == 0) AddStation("探索");
}
民兵::民兵(Army a, int mask, RBP endmask, int fri) {
	create(a, fri);
	unit.name = "民兵";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 1;
	end = endmask;
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
民兵::民兵(Army a, RBP endmask, int fri) {
	create(a, fri);
	unit.name = "民兵";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 1;
	if (endmask.num != -1) {
		end = endmask;
		AddStation("移动");
	}
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
民兵::民兵(Army a, vector<vector<MAP>>& m, RBP endmask, int fri, bool mode_two) {
	create(a, fri);
	unit.name = "民兵";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 1;
	end = endmask;
	AddStation("移动");
	astar.setfri(unit.类功能.fri);
	MAPLOCK_UNIQUE;
	m[unit.坐标.y][unit.坐标.x].fri = unit.类功能.fri;
	m[unit.坐标.y][unit.坐标.x].army_num = unit.unit_num;
	MAPUNLOCK;
	WAY = astar.AStar_Search_AllLook(unit.unit_num, m, unit.坐标, endmask);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
void 民兵::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver) {
	hcountry.SetFood(unit.产耗.食物);
	hcountry.SetMoney(unit.产耗.贝壳);
}
void 民兵::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver) {
	if (unit.类功能.gm + 1 == numOfgame)return;
	unit.产耗.贝壳 > 0 ? hcountry.回合生产.贝壳 += unit.产耗.贝壳 : unit.产耗.贝壳 < 0 ? hcountry.回合消耗.贝壳 += unit.产耗.贝壳 : 0;
	unit.产耗.食物 > 0 ? hcountry.回合生产.食物 += unit.产耗.食物 : unit.产耗.食物 < 0 ? hcountry.回合消耗.食物 += unit.产耗.食物 : 0;
}
void 民兵::Goto(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP end, vector<shared_ptr<UNIT>>& units) {
	{
		MAPLOCK_UNIQUE;
		if (m[end.y][end.x].map_num == 6 || m[end.y][end.x].map_num == 0) {
			if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
			MAPUNLOCK;
			return;
		}
		if (equalRBP(unit.坐标, end)) {
			if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
			MAPUNLOCK;
			return;
		}
		if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri)) {
			MAPUNLOCK;
			if (astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end).empty()) {
				if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
				return;
			}
		}
		{ MAPUNLOCKED MAPUNLOCK; }
	}
	MAPLOCK_UNIQUE;
	if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri) && ((m[end.y][end.x].army_num || (m[end.y][end.x].build_num && sets.returnSelfmask() != m[end.y][end.x].fri)))) {
		if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
		MAPUNLOCK;
		return;
	}
	int mask = 0;
	if (FindStation("驻扎"))mask = 1;
	if (m[end.y][end.x].fri != 0) {
		if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri)) {
			for (int i = 0; i < units.size(); ++i) {
				if (units[i]->Test_rbp(end) && units[i]->Test_kind() == 2) {
					unit.类功能.moretodo.clear();
					if (units[i]->return_unit().unit_num == 7 || units[i]->return_unit().unit_num == 8) {
						if (units[i]->return_unit().unit_num == 7) {
							auto ping = dynamic_cast<兵营*>(units[i].get());
							if (ping != nullptr) {
								if (ping->chargeHunams()) {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻扎");
									}
								}
								else {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻守");
									}
								}
							}
						}
						if (units[i]->return_unit().unit_num == 8) {
							auto ping = dynamic_cast<军械厂*>(units[i].get());
							if (ping != nullptr) {
								if (ping->chargeHunams()) {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻扎");
									}
								}
								else {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻守");
									}
								}
							}
						}
					}
					else {
						MAPUNLOCK;
						if (SetWay(m, lked, end, 0)) {
							AddStation("移动");
							unit.类功能.moretodo.emplace_back("驻守");
						}
					}
					break;
				}
			}
		}
		else {
			unit.类功能.moretodo.clear();
			unit.类功能.enemy_rbp.clear();
			if (abs(end.x - unit.坐标.x) <= unit.攻击距离 && abs(end.y - unit.坐标.y) <= unit.攻击距离) {
				AddStation("攻击");
				unit.类功能.enemy_rbp.emplace_back(end);
			}
			else {
				MAPUNLOCK;
				if (SetWay(m, lked, end, 1)) {
					AddStation("赴击");
					unit.类功能.moretodo.emplace_back("攻击");
					unit.类功能.enemy_rbp.emplace_back(end);
				}
			}
		}
	}
	else {
		unit.类功能.moretodo.clear();
		MAPUNLOCK;
		if (SetWay(m, lked, end, 0)) {
			AddStation("移动");
			unit.类功能.moretodo.emplace_back("驻守");
		}
	}
	if (mask && !FindStation("驻扎"))STATIONED::TidyingUp(m, units);
	{ MAPUNLOCKED MAPUNLOCK; }
}
int 民兵::Test_teammask() { return teammask; }
void 民兵::Save(ofstream& ofs) {
	ofs.write((const char*)&unit_am, sizeof(unit_am));
	unit.Save(ofs);
	MOVE::Save_func(ofs);
	GARRISON::Save_func(ofs);
	ofs.write((const char*)&teammask, sizeof(teammask));
	ofs.write((const char*)&defmask, sizeof(defmask));
}
void 民兵::Load(ifstream& ifs) {
	unit.Load(ifs);
	MOVE::Load_func(ifs);
	GARRISON::Load_func(ifs);
	ifs.read((char*)&teammask, sizeof(teammask));
	ifs.read((char*)&defmask, sizeof(defmask));
}

void 民兵::DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	rec.x += OSIZE / 20;
	DrawBasicMsg(rend, rec, top, down);
	if (msgs.funcs.empty())PushButtons(rend);
	for (int i = 1; i < msgs.funcs.size(); ++i) {
		if (msgs.funcs[i].texts.empty())msgs.funcs[i].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[i].buttons.size(); ++n) {
			if (msgs.funcs[i].buttons[n].secfunc != 0) break;
			if (msgs.funcs[i].buttons[n].HightLight)print_portion(rend, img_more_button[4], msgs.funcs[i].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[3], msgs.funcs[i].buttons[n].rect, top, down);
			msgs.funcs[i].buttons[n].rect.x = rec.x + OSIZE * n;
			msgs.funcs[i].buttons[n].rect.y = rec.y;
			SDL_Rect rect = msgs.funcs[i].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[i].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[i].texts[n], rect, top, down);
		}
		rec.y += msgs.funcs[i].buttons[0].rect.h;
	}
	if (FindStation("攻击"))DrawAttackMsg(rend, rec, top, down);
	else DestroyAttackMsgRes();
	if (FindStation("移动") || FindStation("探索") || FindStation("赴击"))DrawMoveMsg(rend, rec, top, down);
	else DestroyMoveMsgRes();
	if (FindStation("驻守"))DrawGarrisonMsg(rend, rec, top, down);
	else DestroyGarrisonMsgRes();
	{
		if (msgs.funcs[0].texts.empty())msgs.funcs[0].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[0].buttons.size(); ++n) {
			if (msgs.funcs[0].buttons[n].HightLight)print_portion(rend, img_more_button[14], msgs.funcs[0].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[13], msgs.funcs[0].buttons[n].rect, top, down);
			SDL_Rect rect = msgs.funcs[0].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[0].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[0].texts[n], rect, top, down);
		}
	}
}
int 民兵::TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect) {
	if (rbp.x > 3 * OSIZE) {
		if (rbp.num == 1) {
			if (msgs.move) {
				Goto(m, lked, sets.returnURBP(), units);
				msgs.move = false;
				msgs.funcs[1].buttons[0].open = false;
			}
			if (msgs.attack) {
				if (chargeNeighboringRBP(unit.坐标, end)) {
					AddStation("攻击");
					unit.类功能.enemy_rbp.clear();
					unit.类功能.enemy_rbp.emplace_back(end);
				}
				else Goto(m, lked, sets.returnURBP(), units);
				msgs.attack = false;
				msgs.funcs[3].buttons[0].open = false;
			}
		}
	}
	else if (equalRBPs(rbp, rect)) {
		if (rbp.num == 1) {
			for (int i = 0; i < msgs.funcs.size(); ++i) {
				for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
					if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect)) {
						musicer.playsound(1);
						if (msgs.funcs[i].buttons[j].func == -1) {
							ClearSecs();
							return 1;
						}
						else if (msgs.funcs[i].buttons[j].func == 1) {
							msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
							msgs.move = msgs.funcs[i].buttons[j].open;
							if (msgs.move)msgs.attack = false;
						}
						else if (msgs.funcs[i].buttons[j].func == 2) {
							AddStation("探索");
						}
						else if (msgs.funcs[i].buttons[j].func == 3) {
							msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
							msgs.attack = msgs.funcs[i].buttons[j].open;
							if (msgs.attack)msgs.move = false;
						}
						else if (msgs.funcs[i].buttons[j].func == 4) {
							AddStation("驻守");
						}
						else if (msgs.funcs[i].buttons[j].func == 5) {
							AddStation("遣散");
						}
					}
				}
			}
		}
	}
	if (rbp.num == 2) {
		for (int i = 0; i < msgs.funcs.size(); ++i) {
			for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
				msgs.funcs[i].buttons[j].HightLight = false;
				if (msgs.funcs[i].buttons[j].open)msgs.funcs[i].buttons[j].HightLight = true;
				if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect))msgs.funcs[i].buttons[j].HightLight = true;
			}
		}
	}
	return 0;
}
void 民兵::DestroyMsgRes() {
	for (int i = 0; i < msgs.simpletexts.size(); ++i)if (msgs.simpletexts[i])SDL_DestroyTexture(msgs.simpletexts[i]);
	for (int i = 0; i < msgs.texts.size(); ++i)if (msgs.texts[i])SDL_DestroyTexture(msgs.texts[i]);
	for (int i = 0; i < msgs.funcs.size(); ++i)
		for (int n = 0; n < msgs.funcs[i].texts.size(); ++n) if (msgs.funcs[i].texts[n])SDL_DestroyTexture(msgs.funcs[i].texts[n]);
	msgs = {};
	DestroyAttackMsgRes();
	DestroyMoveMsgRes();
	DestroyGarrisonMsgRes();
}

void 民兵::FindLookingWay(vector<vector<MAP>>& m, vector<vector<VRS>>& lked) {
	vector<vector<bool>> visited(sets.returnMapmsg().MAPSIZEY, vector<bool>(sets.returnMapmsg().MAPSIZEX, false));
	for (int i = 0; i < lked.size(); ++i) {
		for (int j = 0; j < lked[i].size(); ++j) {
			if (LookingPlaces.size() > 5)return;
			MAPLOCK_UNIQUE;
			if (!lked[i][j].vised && !visited[i][j] && m[i][j].map_num != 0 && m[i][j].map_num != 6) {
				visited[i][j] = true;
				RBP rbp = { j,i,0 };
				int num = 0;
				vector<RBP>rbps = {};
				rbps.emplace_back(rbp);
				while (!rbps.empty()) {
					for (int k = rbps[0].y - 1; k <= rbps[0].y + 1 && k < sets.returnMapmsg().MAPSIZEY; ++k) {
						if (k < 0)continue;
						for (int l = rbps[0].x - 1; l <= rbps[0].x + 1 && l < sets.returnMapmsg().MAPSIZEX; ++l) {
							if (l < 0)continue;
							if (visited[k][l])continue;
							if (m[k][l].map_num == 0 || m[k][l].map_num == 6)continue;
							visited[k][l] = true;
							if (!lked[k][l].vised) {
								RBP r = { l,k,0 };
								rbps.emplace_back(r);
								rbp.x += l;
								rbp.y += k;
							}
						}
					}
					rbps.erase(rbps.begin());
					num++;
				}
				rbp.x /= num;
				rbp.y /= num;
				if (rbp.x < 0 || rbp.y < 0 || rbp.x >= sets.returnMapmsg().MAPSIZEX || rbp.y >= sets.returnMapmsg().MAPSIZEY ||
					m[rbp.y][rbp.x].map_num == 0 || m[rbp.y][rbp.x].map_num == 6) {
					rbp = { j,i,0 };
					LookingPlaces.emplace_back(rbp);
				}
				else {
					MAPUNLOCK;
					if(astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp).empty()) {
						rbp = { j,i,0 };
						LookingPlaces.emplace_back(rbp);
					}
					else LookingPlaces.emplace_back(rbp);
				}
			}
			{ MAPUNLOCKED MAPUNLOCK; }
		}
	}
}

RBP 民兵::chargeMaprbp(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry) {//给外出的平民设置一个目的地坐标
	RBP rbp = { 0,0,-1 };
	ASTAR as;
	int num = 0;
	while (num <= 10) {
		num++;
		rbp.x = rand() % sets.returnMapmsg().MAPSIZEX;
		rbp.y = rand() % sets.returnMapmsg().MAPSIZEY;
		MAPLOCK_UNIQUE;
		if (m[rbp.y][rbp.x].map_num == 6)continue;
		if (m[rbp.y][rbp.x].fri != 0)continue;
		MAPUNLOCK;
		if (as.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp).empty()) continue;
		bool b = false;
		for (int i = rbp.y - 2; i <= rbp.y + 2 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = rbp.x - 2; j <= rbp.x + 2 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				MAPLOCK_GUARD;
				if (m[i][j].build_num != 0) {
					b = true;
					break;
				}
			}
			if (b)break;
		}
		if (b)continue;
		rbp.num = 0;
		break;
	}
	return rbp;
}
void 民兵::Decision(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, Mapmsg& msg) {
	if (unit.类功能.gm == numOfgame)return;
	if (unit.类功能.gm + 1 == numOfgame) {
		if (FindStation("待命")) {
			RBP target = {};
			target.num = INT_MAX;
			if (msg.emsg.empty())return;
			for (const acAndValue& acv : msg.emsg[rand() % msg.emsg.size()].acv) {
				if (acv.value < target.num) {
					target = acv.ac;
					target.num = acv.value;
				}
			}
			if (target.num != -1) {
				AddStation("移动");
				end = target;
				WAY = astar.AStar_Search_AllLook(unit.unit_num, m, unit.坐标, end);
			}
		}
		if (行动点数) {
			FindEnemy(m, true, players);
			if (!unit.类功能.enemy_rbp.empty()) {
				for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
					battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
					if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i])) {
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
					}
				}
				行动点数 = 0;
			}
			else {
				RBP target = {};
				target.num = INT_MAX;
				if (msg.emsg.empty())return;
				for (const acAndValue& acv : msg.emsg[rand() % msg.emsg.size()].acv) {
					if (acv.value < target.num) {
						target = acv.ac;
						target.num = acv.value;
					}
				}
				if (target.num != -1) {
					AddStation("移动");
					end = target;
					WAY = astar.AStar_Search_AllLook(unit.unit_num, m, unit.坐标, end);
				}
				else AddStation("待命");
			}
		}
		if (FindStation("移动")) {
			RBP rbp = unit.坐标;
			rbp.num = 行动点数;
			for (int i = 行动点数; i >= 0; --i) {
				移动(m, players);
				MAPLOCK_GUARD;
				if (i == rbp.num && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(15, unit.类功能.fri == sets.returnSelfmask());
			}
		}
		行动点数 = 单位集[unit.unit_num - 1].行动点数;
		unit.类功能.gm++;
	}
}
void 民兵::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
	HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players) {
	if (unit.类功能.gm == numOfgame)return;
	if (FindStation("驻守")) {
		MAPLOCK_UNIQUE;
		if (m[unit.坐标.y][unit.坐标.x].build_num == 7 || m[unit.坐标.y][unit.坐标.x].build_num == 8) {
			MAPUNLOCK;
			STATIONED::Stationed(m, hcountry, units);
		}
		else MAPUNLOCK;
		GARRISON::驻守();
	}
	if (teammask) {
		if (!FindStation("攻击") && !FindStation("移动") && !FindStation("巡逻") || (!FindStation("驻守") && unit.血量 < unit.上限血量)) {
			if(FindStation("驻扎")) TidyingUp(m, units);
			if (unit.血量 < unit.上限血量)AddStation("驻守");
			else {
				int team = 0;
				RBP to = {};
				for (int uf = 0; uf < af.size();++uf) {
					if (af[uf].armymsg.empty())continue;
					for (int i = 0; i < af[uf].armymsg.size(); ++i) {
						if (af[uf].armymsg[i].name == unit.name) {
							team = uf;
							if (af[uf].kind == "防守") {
								int def = defmask + 1;
								while (def != defmask) {
									if (def >= af[uf].目的坐标.size())def = 0;
									if (!astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, af[uf].目的坐标[def]).empty()) {
										to = af[uf].目的坐标[def];
										to.num = 2;
										defmask = def;
										break;
									}
									def++;
								}
							}
							else if (af[uf].kind == "进攻") {
								if (af[uf].目的坐标.empty()) {
									if (af[uf].集合坐标.num != -1 && getDistance(unit.坐标, af[uf].集合坐标) > 2 &&
										!astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, af[uf].集合坐标).empty())to = af[uf].集合坐标;
								}
								else {
									for (RBP& rbp : af[uf].目的坐标) {
										if (!astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp).empty()) {
											to = rbp;
											break;
										}
									}
								}
							}
							break;
						}
					}
					if (team) break;
				}
				if (to.num == -1) {
					if (team) {
						for (int i = 0; i < af[team].armymsg.size(); ++i) {
							if (af[team].armymsg[i].name == unit.name) {
								af[team].armymsg.erase(af[team].armymsg.begin() + i);
								break;
							}
						}
					}
					RBP target = {};
					target.num = INT_MAX;
					if (mapmsg.emsg.empty())return;
					vector<int>masks = {};
					for (int i = 0; i < mapmsg.emsg.size(); ++i)masks.emplace_back(i);
					while (!masks.empty()) {
						int num = rand() % masks.size();
						if (mapmsg.emsg[masks[num]].acv.empty()) {
							masks.erase(masks.begin() + num);
							continue;
						}
						for (const acAndValue& acv : mapmsg.emsg[num].acv) {
							RBP rbp = acv.ac;
							if (acv.value < target.num && acv.value && !astar.AStar_Search_ToAttack_AI(0, m, lked, hcountry.主城坐标, rbp).empty()) {
								target = rbp;
								target.num = acv.value;
							}
						}
						if (target.num != INT_MAX) {
							AddStation("移动");
							end = target;
							WAY = astar.AStar_Search_ToAttack_AI(unit.unit_num, m, lked, unit.坐标, end);
							break;
						}
						else {
							masks.erase(masks.begin() + num);
							continue;
						}
					}
				}
				else {
					if (to.num == 2) AddStation("巡逻");
					else AddStation("移动");
					end = to;
					WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
				}
			}
		}
		else {
			if (FindStation("巡逻")) {
				if (!hcountry.defence.empty()) {
					vector<RBP>rbps = {};
					int cnt = INT_MAX;
					for (RBP& rbp : hcountry.defence) {
						int num = getDistance(rbp, unit.坐标);
						if (num < cnt) {
							cnt = num;
							rbps.emplace_back(rbp);
						}
					}
					while (!rbps.empty()) {
						if (!astar.AStar_Search_ToAttack_AI(unit.unit_num, m, lked, unit.坐标, rbps[0]).empty()) {
							AddStation("移动");
							end = rbps[0];
							WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
							break;
						}
						rbps.erase(rbps.begin());
					}
				}
				else if (equalRBP(end, unit.坐标) || WAY.empty()) {
					int team = 0;
					RBP to = {};
					for (int uf = 0; uf < af.size(); ++uf) {
						if (af[uf].armymsg.empty())continue;
						for (int i = 0; i < af[uf].armymsg.size(); ++i) {
							if (af[uf].armymsg[i].name == unit.name) {
								team = uf;
								if (af[uf].kind == "防守") {
									int def = defmask + 1;
									while (def != defmask) {
										if (def >= af[uf].目的坐标.size())def = 0;
										if (!astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, af[uf].目的坐标[def]).empty()) {
											to = af[uf].目的坐标[def];
											defmask = def;
											break;
										}
										def++;
									}
								}
								else AddStation("驻守");
								break;
							}
						}
						if (team) break;
					}
					if (to.num != -1) {
						end = to;
						WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
					}
				}
			}
		}
	}
	else {
		if (!FindStation("探索")) {
			if (LookingPlaces.empty()) {
				LookingPlaces.clear();
				FindLookingWay(m, lked);
			}
			if (!LookingPlaces.empty()) {
				AddStation("探索");
				end = LookingPlaces[0];
				WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
				LookingPlaces.erase(LookingPlaces.begin());
			}
			else {
				hcountry.总单位.maxarmynum[0] = 0;
				AddStation("遣散");
				return;
			}
		}
		else if (FindStation("探索")) {
			if (WAY.empty()) {
				if (LookingPlaces.empty()) {
					LookingPlaces.clear();
					FindLookingWay(m, lked);
				}
				if (!LookingPlaces.empty()) {
					end = LookingPlaces[0];
					WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
					LookingPlaces.erase(LookingPlaces.begin());
				}
				else {
					hcountry.总单位.maxarmynum[0] = 0;
					AddStation("遣散");
					return;
				}
			}

		}
	}
	if (unit.类功能.gm + 1 == numOfgame) {
		if (FindStation("探索")) unit.类功能.gmt++;
		else if (行动点数 && !FindStation("驻扎")) {
			FindEnemy(m, lked, players);
			if (!unit.类功能.enemy_rbp.empty()) {
				if (!FindStation("攻击")) AddStation("攻击");
				for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
					battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
					if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
				}
				行动点数 = 0;
			}
			else if (FindStation("攻击"))AddStation("驻守");
		}
		if (FindStation("移动") || FindStation("巡逻") || FindStation("追击") ||
			FindStation("逃跑") || FindStation("探索") || FindStation("集合")) {
			RBP rbp = unit.坐标;
			rbp.num = 行动点数;
			for (int i = 行动点数; i >= 0; --i) {
				bool br = 移动(m, lked, houserbp, mapmsg, hcountry, units, players);
				MAPLOCK_GUARD;
				if (i == rbp.num && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(15, unit.类功能.fri == sets.returnSelfmask());
				if (br) {
					if (FindStation("逃跑"))AddStation("驻守");
					break;
				}
				if (!FindStation("移动") && !FindStation("巡逻") && !FindStation("集合") &&
					!FindStation("追击") && !FindStation("逃跑") && !FindStation("探索")) {
					AddStation("驻守");
					break;
				}
			}
		}
		行动点数 = 单位集[unit.unit_num - 1].行动点数;
		unit.类功能.gm++;
	}
}
void 民兵::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
	vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask) {
	if (FindStation("待命")) {
		if (!unit.类功能.moretodo.empty()) AddStation(unit.类功能.moretodo[0]);
		else AddStation("驻守");
	}
	if (行动点数) {
		if (FindStation("攻击")) {
			if (!unit.类功能.enemy_rbp.empty() && FindEnemy(m, unit.类功能.enemy_rbp[0])) {
				for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
					if (abs(unit.类功能.enemy_rbp[i].x - unit.坐标.x) > unit.攻击距离 || abs(unit.类功能.enemy_rbp[i].y - unit.坐标.y) > unit.攻击距离) {
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
						continue;
					}
					battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
					if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
				}
				行动点数 = 0;
			}
			else {
				FindEnemy(m, lked, players);
				if (!unit.类功能.enemy_rbp.empty()) {
					for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
						if (abs(unit.类功能.enemy_rbp[i].x - unit.坐标.x) > unit.攻击距离 || abs(unit.类功能.enemy_rbp[i].y - unit.坐标.y) > unit.攻击距离) {
							unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
							continue;
						}
						battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
						if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
							unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
					}
					行动点数 = 0;
				}
			}
			if (unit.类功能.enemy_rbp.empty())AddStation("驻守");
		}
		if (FindStation("移动") || FindStation("巡逻") || FindStation("追击") ||
			FindStation("逃跑") || FindStation("探索") ||
			FindStation("集合") || FindStation("赴击")) {
			RBP rbp = unit.坐标;
			rbp.num = 行动点数;
			for (int i = 行动点数; i >= 0; --i) {
				bool br = 移动(m, lked, hcountry, units, players);
				MAPLOCK_UNIQUE;
				if (i == rbp.num && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(15, unit.类功能.fri == sets.returnSelfmask());
				MAPUNLOCK;
				if (br) {
					if (!unit.类功能.moretodo.empty()) {
						if (unit.类功能.moretodo[0] == "驻扎") {
							if (m[unit.坐标.y][unit.坐标.x].build_num == 7 || m[unit.坐标.y][unit.坐标.x].build_num == 8)STATIONED::Stationed(m, hcountry, units);
							unit.类功能.moretodo.clear();
							break;
						}
					}
					if (FindStation("探索")) {
						while (1) {
							end.x = rand() % sets.returnMapmsg().MAPSIZEX;
							end.y = rand() % sets.returnMapmsg().MAPSIZEY;
							end.num = 0;
							if (astar.AStar_Search(m, lked, unit.坐标, end, 0).empty()) continue;
							MAPLOCK_GUARD;
							if (m[end.y][end.x].map_num == 6)continue;
							if (abs(unit.坐标.x - end.x) <= 1 && abs(unit.坐标.y - end.y) <= 1)continue;
							break;
						}
					}
					else if (FindStation("赴击")) {
						if (FindEnemy(m))AddStation("攻击");
						else AddStation("驻守");
					}
					else AddStation("驻守");
					break;
				}
				if (!FindStation("移动") && !FindStation("巡逻") && !FindStation("追击") &&
					!FindStation("逃跑") && !FindStation("探索") && !FindStation("集合") && !FindStation("赴击"))
					break;
			}
		}
	}
	if (unit.类功能.gm + 1 == numOfgame) {
		if (FindStation("驻守")) {
			GARRISON::驻守();
			FindEnemy(m, lked, players);
			if (!unit.类功能.enemy_rbp.empty()) AddStation("攻击");
		}
		if (FindStation("探索")) {
			if (LookingPlaces.empty()) {
				LookingPlaces.clear();
				FindLookingWay(m, lked);
				if (!LookingPlaces.empty()) {
					AddStation("探索");
					end = LookingPlaces[0];
					WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
					LookingPlaces.erase(LookingPlaces.begin());
				}
				else { AddStation("驻守"); }
			}
			else if (WAY.empty()) {
				if (LookingPlaces.empty()) {
					LookingPlaces.clear();
					FindLookingWay(m, lked);
				}
				if (!LookingPlaces.empty()) {
					end = LookingPlaces[0];
					WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
					LookingPlaces.erase(LookingPlaces.begin());
				}
				else { AddStation("驻守"); }
			}
		}
		hcountry.SetFood(unit.产耗.食物);
		hcountry.SetMoney(unit.产耗.贝壳);
		unit.类功能.gm++;
	}
}



士兵::士兵(ifstream& ifs) {
	Load(ifs);
	unit_am.unitnum = 2;
	unit_am.kind = 2;
	astar.setfri(unit.类功能.fri);
}
士兵::士兵(Army a, int mask, int fri) {
	create(a, fri);
	unit.name = "士兵";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 2;
	end = { 0,0,-1 };
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
士兵::士兵(Army a, int mask, vector<unitFmt>& af, int fri) {
	create(a, fri);
	unit.name = "士兵";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 2;
	end = { 0,0,-1 };
	teammask = mask;
	for (unitFmt& uf : af) {
		if (uf.teammask == mask) {
			unitmsg um = { unit.name,unit.unit_num,mask };
			uf.armymsg.emplace_back(um);
			uf.setted = true;
		}
	}
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
士兵::士兵(Army a, int mask, RBP endmask, int fri) {
	create(a, fri);
	unit.name = "士兵";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 2;
	end = endmask;
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
士兵::士兵(Army a, RBP endmask, int fri) {
	create(a, fri);
	unit.name = "士兵";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 2;
	if (endmask.num != -1) {
		end = endmask;
		AddStation("移动");
	}
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
士兵::士兵(Army a, vector<vector<MAP>>& m, RBP endmask, int fri, bool mode_two) {
	create(a, fri);
	unit.name = "士兵";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 2;
	end = endmask;
	AddStation("移动");
	astar.setfri(unit.类功能.fri);
	MAPLOCK_UNIQUE;
	m[unit.坐标.y][unit.坐标.x].fri = unit.类功能.fri;
	m[unit.坐标.y][unit.坐标.x].army_num = unit.unit_num;
	MAPUNLOCK;
	WAY = astar.AStar_Search_AllLook(unit.unit_num, m, unit.坐标, endmask);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
void 士兵::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver) {
	hcountry.SetFood(unit.产耗.食物);
	hcountry.SetMoney(unit.产耗.贝壳);
}
void 士兵::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver) {
	if (unit.类功能.gm + 1 == numOfgame)return;
	unit.产耗.贝壳 > 0 ? hcountry.回合生产.贝壳 += unit.产耗.贝壳 : unit.产耗.贝壳 < 0 ? hcountry.回合消耗.贝壳 += unit.产耗.贝壳 : 0;
	unit.产耗.食物 > 0 ? hcountry.回合生产.食物 += unit.产耗.食物 : unit.产耗.食物 < 0 ? hcountry.回合消耗.食物 += unit.产耗.食物 : 0;
}
void 士兵::Goto(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP end, vector<shared_ptr<UNIT>>& units) {
	{
		MAPLOCK_UNIQUE;
		if (m[end.y][end.x].map_num == 6 || m[end.y][end.x].map_num == 0) {
			if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
			MAPUNLOCK;
			return;
		}
		if (equalRBP(unit.坐标, end)) {
			if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
			MAPUNLOCK;
			return;
		}
		if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri)) {
			MAPUNLOCK;
			if (astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end).empty()) {
				if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
				return;
			}
		}
		{ MAPUNLOCKED MAPUNLOCK; }
	}
	MAPLOCK_UNIQUE;	
	if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri) && ((m[end.y][end.x].army_num || (m[end.y][end.x].build_num && sets.returnSelfmask() != m[end.y][end.x].fri)))) {
		if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
		MAPUNLOCK;
		return;
	}
	int mask = 0;
	if (FindStation("驻扎"))mask = 1;
	if (m[end.y][end.x].fri != 0) {
		if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri)) {
			for (int i = 0; i < units.size(); ++i) {
				if (units[i]->Test_rbp(end) && units[i]->Test_kind() == 2) {
					unit.类功能.moretodo.clear();
					if (units[i]->return_unit().unit_num == 7 || units[i]->return_unit().unit_num == 8) {
						if (units[i]->return_unit().unit_num == 7) {
							auto ping = dynamic_cast<兵营*>(units[i].get());
							if (ping != nullptr) {
								if (ping->chargeHunams()) {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻扎");
									}
								}
								else {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻守");
									}
								}
							}
						}
						if (units[i]->return_unit().unit_num == 8) {
							auto ping = dynamic_cast<军械厂*>(units[i].get());
							if (ping != nullptr) {
								if (ping->chargeHunams()) {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻扎");
									}
								}
								else {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻守");
									}
								}
							}
						}
					}
					else {
						MAPUNLOCK;
						if (SetWay(m, lked, end, 0)) {
							AddStation("移动");
							unit.类功能.moretodo.emplace_back("驻守");
						}
					}
					break;
				}
			}
		}
		else {
			unit.类功能.moretodo.clear();
			unit.类功能.enemy_rbp.clear();
			if (abs(end.x - unit.坐标.x) <= unit.攻击距离 && abs(end.y - unit.坐标.y) <= unit.攻击距离) {
				AddStation("攻击");
				unit.类功能.enemy_rbp.emplace_back(end);
			}
			else {
				MAPUNLOCK;
				if (SetWay(m, lked, end, 1)) {
					AddStation("赴击");
					unit.类功能.moretodo.emplace_back("攻击");
					unit.类功能.enemy_rbp.emplace_back(end);
				}
			}
		}
	}
	else {
		unit.类功能.moretodo.clear();
		MAPUNLOCK;
		if (SetWay(m, lked, end, 0)) {
			AddStation("移动");
			unit.类功能.moretodo.emplace_back("驻守");
		}
	}
	if (mask && !FindStation("驻扎"))STATIONED::TidyingUp(m, units);
	{ MAPUNLOCKED MAPUNLOCK; }
}
int 士兵::Test_teammask() { return teammask; }
void 士兵::Save(ofstream& ofs) {
	ofs.write((const char*)&unit_am, sizeof(unit_am));
	unit.Save(ofs);
	MOVE::Save_func(ofs);
	GARRISON::Save_func(ofs);
	ofs.write((const char*)&teammask, sizeof(teammask));
	ofs.write((const char*)&defmask, sizeof(defmask));
}
void 士兵::Load(ifstream& ifs) {
	unit.Load(ifs);
	MOVE::Load_func(ifs);
	GARRISON::Load_func(ifs);
	ifs.read((char*)&teammask, sizeof(teammask));
	ifs.read((char*)&defmask, sizeof(defmask));
}

void 士兵::DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	rec.x += OSIZE / 20;
	DrawBasicMsg(rend, rec, top, down);
	if (msgs.funcs.empty())PushButtons(rend);
	for (int i = 1; i < msgs.funcs.size(); ++i) {
		if (msgs.funcs[i].texts.empty())msgs.funcs[i].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[i].buttons.size(); ++n) {
			if (msgs.funcs[i].buttons[n].secfunc != 0) break;
			if (msgs.funcs[i].buttons[n].HightLight)print_portion(rend, img_more_button[4], msgs.funcs[i].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[3], msgs.funcs[i].buttons[n].rect, top, down);
			msgs.funcs[i].buttons[n].rect.x = rec.x + OSIZE * n;
			msgs.funcs[i].buttons[n].rect.y = rec.y;
			SDL_Rect rect = msgs.funcs[i].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[i].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[i].texts[n], rect, top, down);
		}
		rec.y += msgs.funcs[i].buttons[0].rect.h;
	}
	if (FindStation("攻击"))DrawAttackMsg(rend, rec, top, down);
	else DestroyAttackMsgRes();
	if (FindStation("移动") || FindStation("赴击"))DrawMoveMsg(rend, rec, top, down);
	else DestroyMoveMsgRes();
	if (FindStation("驻守"))DrawGarrisonMsg(rend, rec, top, down);
	else DestroyGarrisonMsgRes();
	{
		if (msgs.funcs[0].texts.empty())msgs.funcs[0].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[0].buttons.size(); ++n) {
			if (msgs.funcs[0].buttons[n].HightLight)print_portion(rend, img_more_button[14], msgs.funcs[0].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[13], msgs.funcs[0].buttons[n].rect, top, down);
			SDL_Rect rect = msgs.funcs[0].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[0].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[0].texts[n], rect, top, down);
		}
	}
}
int 士兵::TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect) {
	if (rbp.x > 3 * OSIZE) {
		if (rbp.num == 1) {
			if (msgs.move) {
				Goto(m, lked, sets.returnURBP(), units);
				msgs.move = false;
				msgs.funcs[1].buttons[0].open = false;
			}
			if (msgs.attack) {
				if (chargeNeighboringRBP(unit.坐标, end)) {
					AddStation("攻击");
					unit.类功能.enemy_rbp.clear();
					unit.类功能.enemy_rbp.emplace_back(end);
				}
				else Goto(m, lked, sets.returnURBP(), units);
				msgs.attack = false;
				msgs.funcs[2].buttons[0].open = false;
			}
		}
	}
	else if (equalRBPs(rbp, rect)) {
		if (rbp.num == 1) {
			for (int i = 0; i < msgs.funcs.size(); ++i) {
				for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
					if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect)) {
						musicer.playsound(1);
						if (msgs.funcs[i].buttons[j].func == -1) {
							ClearSecs();
							return 1;
						}
						else if (msgs.funcs[i].buttons[j].func == 1) {
							msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
							msgs.move = msgs.funcs[i].buttons[j].open;
							if (msgs.move)msgs.attack = false;
						}
						else if (msgs.funcs[i].buttons[j].func == 2) {
							msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
							msgs.attack = msgs.funcs[i].buttons[j].open;
							if (msgs.attack)msgs.move = false;
						}
						else if (msgs.funcs[i].buttons[j].func == 3) {
							AddStation("驻守");
						}
						else if (msgs.funcs[i].buttons[j].func == 4) {
							AddStation("遣散");
						}
					}
				}
			}
		}
	}
	if (rbp.num == 2) {
		for (int i = 0; i < msgs.funcs.size(); ++i) {
			for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
				msgs.funcs[i].buttons[j].HightLight = false;
				if (msgs.funcs[i].buttons[j].open)msgs.funcs[i].buttons[j].HightLight = true;
				if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect))msgs.funcs[i].buttons[j].HightLight = true;
			}
		}
	}
	return 0;
}
void 士兵::DestroyMsgRes() {
	for (int i = 0; i < msgs.simpletexts.size(); ++i)if (msgs.simpletexts[i])SDL_DestroyTexture(msgs.simpletexts[i]);
	for (int i = 0; i < msgs.texts.size(); ++i)if (msgs.texts[i])SDL_DestroyTexture(msgs.texts[i]);
	for (int i = 0; i < msgs.funcs.size(); ++i)
		for (int n = 0; n < msgs.funcs[i].texts.size(); ++n) if (msgs.funcs[i].texts[n])SDL_DestroyTexture(msgs.funcs[i].texts[n]);
	msgs = {};
	DestroyAttackMsgRes();
	DestroyMoveMsgRes();
	DestroyGarrisonMsgRes();
}

RBP 士兵::chargeMaprbp(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry) {//给外出的平民设置一个目的地坐标
	RBP rbp = { 0,0,-1 };
	ASTAR as;
	int num = 0;
	while (num <= 10) {
		num++;
		rbp.x = rand() % sets.returnMapmsg().MAPSIZEX;
		rbp.y = rand() % sets.returnMapmsg().MAPSIZEY;
		MAPLOCK_UNIQUE;
		if (m[rbp.y][rbp.x].map_num == 6)continue;
		if (m[rbp.y][rbp.x].fri != 0)continue;
		MAPUNLOCK;
		if (as.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp).empty()) continue;
		bool b = false;
		for (int i = rbp.y - 2; i <= rbp.y + 2 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = rbp.x - 2; j <= rbp.x + 2 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				if (m[i][j].build_num != 0) {
					b = true;
					break;
				}
			}
			if (b)break;
		}
		if (b)continue;
		rbp.num = 0;
		break;
	}
	return rbp;
}
void 士兵::Decision(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, Mapmsg& msg) {
	if (unit.类功能.gm == numOfgame)return;
	if (unit.类功能.gm + 1 == numOfgame) {
		if (FindStation("待命")) {
			RBP target = {};
			target.num = INT_MAX;
			if (msg.emsg.empty())return;
			for (const acAndValue& acv : msg.emsg[rand() % msg.emsg.size()].acv) {
				if (acv.value < target.num) {
					target = acv.ac;
					target.num = acv.value;
				}
			}
			if (target.num != -1) {
				AddStation("移动");
				end = target;
				WAY = astar.AStar_Search_AllLook(unit.unit_num, m, unit.坐标, end);
			}
		}
		if (行动点数) {
			FindEnemy(m, true, players);
			if (!unit.类功能.enemy_rbp.empty()) {
				for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
					battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
					if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i])) {
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
					}
				}
				行动点数 = 0;
			}
			else {
				RBP target = {};
				target.num = INT_MAX;
				if (msg.emsg.empty())return;
				for (const acAndValue& acv : msg.emsg[rand() % msg.emsg.size()].acv) {
					if (acv.value < target.num) {
						target = acv.ac;
						target.num = acv.value;
					}
				}
				if (target.num != -1) {
					AddStation("移动");
					end = target;
					WAY = astar.AStar_Search_AllLook(unit.unit_num, m, unit.坐标, end);
				}
				else AddStation("待命");
			}
		}
		if (FindStation("移动")) {
			RBP rbp = unit.坐标;
			rbp.num = 行动点数;
			for (int i = 行动点数; i >= 0; --i) {
				移动(m, players);
				MAPLOCK_GUARD;
				if (i == rbp.num && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(15, unit.类功能.fri == sets.returnSelfmask());
			}
		}
		行动点数 = 单位集[unit.unit_num - 1].行动点数;
		unit.类功能.gm++;
	}
}
void 士兵::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
	HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players) {
	if (unit.类功能.gm == numOfgame)return;
	if (FindStation("驻守")) {
		MAPLOCK_UNIQUE;
		if (m[unit.坐标.y][unit.坐标.x].build_num == 7 || m[unit.坐标.y][unit.坐标.x].build_num == 8) {
			MAPUNLOCK;
			STATIONED::Stationed(m, hcountry, units);
		}
		else MAPUNLOCK;
		GARRISON::驻守();
	}
	{
		if (!FindStation("攻击") && !FindStation("移动") && !FindStation("巡逻") || (!FindStation("驻守") && unit.血量 < unit.上限血量)) {
			if (FindStation("驻扎")) TidyingUp(m, units);
			if (unit.血量 < unit.上限血量)AddStation("驻守");
			else {
				int team = 0;
				RBP to = {};
				for (int uf = 0; uf < af.size(); ++uf) {
					if (af[uf].armymsg.empty())continue;
					for (int i = 0; i < af[uf].armymsg.size(); ++i) {
						if (af[uf].armymsg[i].name == unit.name) {
							team = uf;
							if (af[uf].kind == "防守") {
								int def = defmask + 1;
								while (def != defmask) {
									if (def >= af[uf].目的坐标.size())def = 0;
									if (!astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, af[uf].目的坐标[def]).empty()) {
										to = af[uf].目的坐标[def];
										to.num = 2;
										defmask = def;
										break;
									}
									def++;
								}
							}
							else if (af[uf].kind == "进攻") {
								if (af[uf].目的坐标.empty()) {
									if (af[uf].集合坐标.num != -1 && getDistance(unit.坐标, af[uf].集合坐标) > 2 &&
										!astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, af[uf].集合坐标).empty())to = af[uf].集合坐标;
								}
								else {
									for (RBP& rbp : af[uf].目的坐标) {
										if (!astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp).empty()) {
											to = rbp;
											break;
										}
									}
								}
							}
							break;
						}
					}
					if (team) break;
				}
				if (to.num == -1) {
					if (team) {
						for (int i = 0; i < af[team].armymsg.size(); ++i) {
							if (af[team].armymsg[i].name == unit.name) {
								af[team].armymsg.erase(af[team].armymsg.begin() + i);
								break;
							}
						}
					}
					RBP target = {};
					target.num = INT_MAX;
					if (mapmsg.emsg.empty())return;
					vector<int>masks = {};
					for (int i = 0; i < mapmsg.emsg.size(); ++i)masks.emplace_back(i);
					while (!masks.empty()) {
						int num = rand() % masks.size();
						if (mapmsg.emsg[masks[num]].acv.empty()) {
							masks.erase(masks.begin() + num);
							continue;
						}
						for (const acAndValue& acv : mapmsg.emsg[num].acv) {
							RBP rbp = acv.ac;
							if (acv.value < target.num && acv.value && !astar.AStar_Search_ToAttack_AI(0, m, lked, hcountry.主城坐标, rbp).empty()) {
								target = rbp;
								target.num = acv.value;
							}
						}
						if (target.num != INT_MAX) {
							AddStation("移动");
							end = target;
							WAY = astar.AStar_Search_ToAttack_AI(unit.unit_num, m, lked, unit.坐标, end);
							break;
						}
						else {
							masks.erase(masks.begin() + num);
							continue;
						}
					}
				}
				else {
					if (to.num == 2) AddStation("巡逻");
					else AddStation("移动");
					end = to;
					WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
				}
			}
		}
		else {
			if (FindStation("巡逻")) {
				if (!hcountry.defence.empty()) {
					vector<RBP>rbps = {};
					int cnt = INT_MAX;
					for (RBP& rbp : hcountry.defence) {
						int num = getDistance(rbp, unit.坐标);
						if (num < cnt) {
							cnt = num;
							rbps.emplace_back(rbp);
						}
					}
					while (!rbps.empty()) {
						if (!astar.AStar_Search_ToAttack_AI(unit.unit_num, m, lked, unit.坐标, rbps[0]).empty()) {
							AddStation("移动");
							end = rbps[0];
							WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
							break;
						}
						rbps.erase(rbps.begin());
					}
				}
				else if (equalRBP(end, unit.坐标) || WAY.empty()) {
					int team = 0;
					RBP to = {};
					for (int uf = 0; uf < af.size(); ++uf) {
						if (af[uf].armymsg.empty())continue;
						for (int i = 0; i < af[uf].armymsg.size(); ++i) {
							if (af[uf].armymsg[i].name == unit.name) {
								team = uf;
								if (af[uf].kind == "防守") {
									int def = defmask + 1;
									while (def != defmask) {
										if (def >= af[uf].目的坐标.size())def = 0;
										if (!astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, af[uf].目的坐标[def]).empty()) {
											to = af[uf].目的坐标[def];
											defmask = def;
											break;
										}
										def++;
									}
								}
								else AddStation("驻守");
								break;
							}
						}
						if (team) break;
					}
					if (to.num != -1) {
						end = to;
						WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
					}
				}
			}
		}
	}
	if (unit.类功能.gm + 1 == numOfgame) {
		if (行动点数 && !FindStation("驻扎")) {
			FindEnemy(m, lked, players);
			if (!unit.类功能.enemy_rbp.empty()) {
				if (!FindStation("攻击")) AddStation("攻击");
				for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
					battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
					if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
				}
				行动点数 = 0;
			}
			else if (FindStation("攻击"))AddStation("驻守");
		}
		if (FindStation("移动") || FindStation("巡逻") || FindStation("集合") ||
			FindStation("追击") || FindStation("逃跑")) {
			RBP rbp = unit.坐标;
			rbp.num = 行动点数;
			for (int i = 行动点数; i >= 0; --i) {
				bool br = 移动(m, lked, houserbp, mapmsg, hcountry, units, players);
				MAPLOCK_GUARD;
				if (i == rbp.num && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(15, unit.类功能.fri == sets.returnSelfmask());
				if (br) {
					if (FindStation("逃跑"))AddStation("驻守");
					break;
				}
				if (!FindStation("移动") && !FindStation("巡逻") && !FindStation("集合") &&
					!FindStation("追击") && !FindStation("逃跑")) {
					AddStation("驻守");
					break;
				}
			}
		}
		行动点数 = 单位集[unit.unit_num - 1].行动点数;
		unit.类功能.gm++;
	}
}
void 士兵::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
	vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask) {
	if (FindStation("待命")) {
		if (!unit.类功能.moretodo.empty()) AddStation(unit.类功能.moretodo[0]);
		else AddStation("驻守");
	}
	if (行动点数) {
		if (FindStation("攻击")) {
			if (!unit.类功能.enemy_rbp.empty() && FindEnemy(m, unit.类功能.enemy_rbp[0])) {
				for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
					if (abs(unit.类功能.enemy_rbp[i].x - unit.坐标.x) > unit.攻击距离 || abs(unit.类功能.enemy_rbp[i].y - unit.坐标.y) > unit.攻击距离) {
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
						continue;
					}
					battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
					if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
				}
				行动点数 = 0;
			}
			else {
				FindEnemy(m, lked, players);
				if (!unit.类功能.enemy_rbp.empty()) {
					for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
						if (abs(unit.类功能.enemy_rbp[i].x - unit.坐标.x) > unit.攻击距离 || abs(unit.类功能.enemy_rbp[i].y - unit.坐标.y) > unit.攻击距离) {
							unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
							continue;
						}
						battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
						if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
							unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
					}
					行动点数 = 0;
				}
			}
			if (unit.类功能.enemy_rbp.empty())AddStation("驻守");
		}
		if (FindStation("移动") || FindStation("巡逻") || FindStation("集合") ||
			FindStation("追击")  || FindStation("赴击")) {
			RBP rbp = unit.坐标;
			rbp.num = 行动点数;
			for (int i = 行动点数; i >= 0; --i) {
				bool br = 移动(m, lked, hcountry, units, players);
				MAPLOCK_UNIQUE;
				if (i == rbp.num && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(15, unit.类功能.fri == sets.returnSelfmask());
				MAPUNLOCK;
				if (br) {
					if (!unit.类功能.moretodo.empty()) {
						if (unit.类功能.moretodo[0] == "驻扎") {
							if (m[unit.坐标.y][unit.坐标.x].build_num == 7 || m[unit.坐标.y][unit.坐标.x].build_num == 8)STATIONED::Stationed(m, hcountry, units);
							unit.类功能.moretodo.clear();
							break;
						}
					}
					if (FindStation("赴击")) {
						if (FindEnemy(m))AddStation("攻击");
						else AddStation("驻守");
					}
					else AddStation("驻守");
					break;
				}
				if (!FindStation("移动") && !FindStation("巡逻") && !FindStation("集合") &&
					!FindStation("追击") && !FindStation("赴击"))
					break;
			}
		}
	}
	if (unit.类功能.gm + 1 == numOfgame) {
		if (FindStation("驻守")) {
			GARRISON::驻守();
			FindEnemy(m, lked, players);
			if (!unit.类功能.enemy_rbp.empty())
				AddStation("攻击");
		}
		hcountry.SetFood(unit.产耗.食物);
		hcountry.SetMoney(unit.产耗.贝壳);
		unit.类功能.gm++;
	}
}



骑兵::骑兵(ifstream& ifs) {
	Load(ifs);
	unit_am.unitnum = 3;
	unit_am.kind = 2;
	astar.setfri(unit.类功能.fri);
}
骑兵::骑兵(Army a, int mask, int fri) {
	create(a, fri);
	unit.name = "骑兵";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 3;
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
	end = { 0,0,-1 };
	astar.setfri(unit.类功能.fri);
}
骑兵::骑兵(Army a, int mask, vector<unitFmt>& af, int fri) {
	create(a, fri);
	unit.name = "骑兵";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 3;
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
	end = { 0,0,-1 };
	teammask = mask;
	for (unitFmt& uf : af) {
		if (uf.teammask == mask) {
			unitmsg um = { unit.name,unit.unit_num,mask };
			uf.armymsg.emplace_back(um);
			uf.setted = true;
		}
	}
	astar.setfri(unit.类功能.fri);
}
骑兵::骑兵(Army a, int mask, RBP endmask, int fri) {
	create(a, fri);
	unit.name = "骑兵";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 3;
	end = endmask;
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
骑兵::骑兵(Army a, RBP endmask, int fri) {
	create(a, fri);
	unit.name = "骑兵";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 3;
	if (endmask.num != -1) {
		end = endmask;
		AddStation("移动");
	}
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
骑兵::骑兵(Army a, vector<vector<MAP>>& m, RBP endmask, int fri, bool mode_two) {
	create(a, fri);
	unit.name = "骑兵";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 3;
	end = endmask;
	AddStation("移动");
	astar.setfri(unit.类功能.fri);
	MAPLOCK_UNIQUE;
	m[unit.坐标.y][unit.坐标.x].fri = unit.类功能.fri;
	m[unit.坐标.y][unit.坐标.x].army_num = unit.unit_num;
	MAPUNLOCK;
	WAY = astar.AStar_Search_AllLook(unit.unit_num, m, unit.坐标, endmask);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
void 骑兵::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver) {
	hcountry.SetFood(unit.产耗.食物);
	hcountry.SetMoney(unit.产耗.贝壳);
}
void 骑兵::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver) {
	if (unit.类功能.gm + 1 == numOfgame)return;
	unit.产耗.贝壳 > 0 ? hcountry.回合生产.贝壳 += unit.产耗.贝壳 : unit.产耗.贝壳 < 0 ? hcountry.回合消耗.贝壳 += unit.产耗.贝壳 : 0;
	unit.产耗.食物 > 0 ? hcountry.回合生产.食物 += unit.产耗.食物 : unit.产耗.食物 < 0 ? hcountry.回合消耗.食物 += unit.产耗.食物 : 0;
}
void 骑兵::Goto(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP end, vector<shared_ptr<UNIT>>& units) {
	{
		MAPLOCK_UNIQUE;
		if (m[end.y][end.x].map_num == 6 || m[end.y][end.x].map_num == 0) {
			if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
			MAPUNLOCK;
			return;
		}
		if (equalRBP(unit.坐标, end)) {
			if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
			MAPUNLOCK;
			return;
		}
		if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri)) {
			MAPUNLOCK;
			if (astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end).empty()) {
				if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
				return;
			}
		}
		{ MAPUNLOCKED MAPUNLOCK; }
	}
	MAPLOCK_UNIQUE;	
	if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri) && ((m[end.y][end.x].army_num || (m[end.y][end.x].build_num && sets.returnSelfmask() != m[end.y][end.x].fri)))) {
		if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
		MAPUNLOCK;
		return;
	}
	int mask = 0;
	if (FindStation("驻扎"))mask = 1;
	if (m[end.y][end.x].fri != 0) {
		if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri)) {
			for (int i = 0; i < units.size(); ++i) {
				if (units[i]->Test_rbp(end) && units[i]->Test_kind() == 2) {
					unit.类功能.moretodo.clear();
					if (units[i]->return_unit().unit_num == 7 || units[i]->return_unit().unit_num == 8) {
						if (units[i]->return_unit().unit_num == 7) {
							auto ping = dynamic_cast<兵营*>(units[i].get());
							if (ping != nullptr) {
								if (ping->chargeHunams()) {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻扎");
									}
								}
								else {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻守");
									}
								}
							}
						}
						if (units[i]->return_unit().unit_num == 8) {
							auto ping = dynamic_cast<军械厂*>(units[i].get());
							if (ping != nullptr) {
								if (ping->chargeHunams()) {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻扎");
									}
								}
								else {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻守");
									}
								}
							}
						}
					}
					else {
						MAPUNLOCK;
						if (SetWay(m, lked, end, 0)) {
							AddStation("移动");
							unit.类功能.moretodo.emplace_back("驻守");
						}
					}
					break;
				}
			}
		}
		else {
			unit.类功能.moretodo.clear();
			unit.类功能.enemy_rbp.clear();
			if (abs(end.x - unit.坐标.x) <= unit.攻击距离 && abs(end.y - unit.坐标.y) <= unit.攻击距离) {
				AddStation("攻击");
				unit.类功能.enemy_rbp.emplace_back(end);
			}
			else {
				MAPUNLOCK;
				if (SetWay(m, lked, end, 1)) {
					AddStation("赴击");
					unit.类功能.moretodo.emplace_back("攻击");
					unit.类功能.enemy_rbp.emplace_back(end);
				}
			}
		}
	}
	else {
		unit.类功能.moretodo.clear();
		MAPUNLOCK;
		if (SetWay(m, lked, end, 0)) {
			AddStation("移动");
			unit.类功能.moretodo.emplace_back("驻守");
		}
	}
	if (mask && !FindStation("驻扎"))STATIONED::TidyingUp(m, units);
	{ MAPUNLOCKED MAPUNLOCK; }
}
int 骑兵::Test_teammask() { return teammask; }
void 骑兵::Save(ofstream& ofs) {
	ofs.write((const char*)&unit_am, sizeof(unit_am));
	unit.Save(ofs);
	MOVE::Save_func(ofs);
	GARRISON::Save_func(ofs);
	ofs.write((const char*)&teammask, sizeof(teammask));
	ofs.write((const char*)&defmask, sizeof(defmask));
}
void 骑兵::Load(ifstream& ifs) {
	unit.Load(ifs);
	MOVE::Load_func(ifs);
	GARRISON::Load_func(ifs);
	ifs.read((char*)&teammask, sizeof(teammask));
	ifs.read((char*)&defmask, sizeof(defmask));
}

void 骑兵::DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	rec.x += OSIZE / 20;
	DrawBasicMsg(rend, rec, top, down);
	if (msgs.funcs.empty())PushButtons(rend);
	for (int i = 1; i < msgs.funcs.size(); ++i) {
		if (msgs.funcs[i].texts.empty())msgs.funcs[i].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[i].buttons.size(); ++n) {
			if (msgs.funcs[i].buttons[n].secfunc != 0) break;
			if (msgs.funcs[i].buttons[n].HightLight)print_portion(rend, img_more_button[4], msgs.funcs[i].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[3], msgs.funcs[i].buttons[n].rect, top, down);
			msgs.funcs[i].buttons[n].rect.x = rec.x + OSIZE * n;
			msgs.funcs[i].buttons[n].rect.y = rec.y;
			SDL_Rect rect = msgs.funcs[i].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[i].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[i].texts[n], rect, top, down);
		}
		rec.y += msgs.funcs[i].buttons[0].rect.h;
	}
	if (FindStation("攻击"))DrawAttackMsg(rend, rec, top, down);
	else DestroyAttackMsgRes();
	if (FindStation("移动") || FindStation("赴击"))DrawMoveMsg(rend, rec, top, down);
	else DestroyMoveMsgRes();
	if (FindStation("驻守"))DrawGarrisonMsg(rend, rec, top, down);
	else DestroyGarrisonMsgRes();
	{
		if (msgs.funcs[0].texts.empty())msgs.funcs[0].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[0].buttons.size(); ++n) {
			if (msgs.funcs[0].buttons[n].HightLight)print_portion(rend, img_more_button[14], msgs.funcs[0].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[13], msgs.funcs[0].buttons[n].rect, top, down);
			SDL_Rect rect = msgs.funcs[0].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[0].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[0].texts[n], rect, top, down);
		}
	}
}
int 骑兵::TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect) {
	if (rbp.x > 3 * OSIZE) {
		if (rbp.num == 1) {
			if (msgs.move) {
				Goto(m, lked, sets.returnURBP(), units);
				msgs.move = false;
				msgs.funcs[1].buttons[0].open = false;
			}
			if (msgs.attack) {
				if (chargeNeighboringRBP(unit.坐标, end)) {
					AddStation("攻击");
					unit.类功能.enemy_rbp.clear();
					unit.类功能.enemy_rbp.emplace_back(end);
				}
				else Goto(m, lked, sets.returnURBP(), units);
				msgs.attack = false;
				msgs.funcs[2].buttons[0].open = false;
			}
		}
	}
	else if (equalRBPs(rbp, rect)) {
		if (rbp.num == 1) {
			for (int i = 0; i < msgs.funcs.size(); ++i) {
				for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
					if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect)) {
						musicer.playsound(1);
						if (msgs.funcs[i].buttons[j].func == -1) {
							ClearSecs();
							return 1;
						}
						else if (msgs.funcs[i].buttons[j].func == 1) {
							msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
							msgs.move = msgs.funcs[i].buttons[j].open;
							if (msgs.move)msgs.attack = false;
						}
						else if (msgs.funcs[i].buttons[j].func == 2) {
							msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
							msgs.attack = msgs.funcs[i].buttons[j].open;
							if (msgs.attack)msgs.move = false;
						}
						else if (msgs.funcs[i].buttons[j].func == 3) {
							AddStation("驻守");
						}
						else if (msgs.funcs[i].buttons[j].func == 4) {
							AddStation("遣散");
						}
					}
				}
			}
		}
	}
	if (rbp.num == 2) {
		for (int i = 0; i < msgs.funcs.size(); ++i) {
			for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
				msgs.funcs[i].buttons[j].HightLight = false;
				if (msgs.funcs[i].buttons[j].open)msgs.funcs[i].buttons[j].HightLight = true;
				if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect))msgs.funcs[i].buttons[j].HightLight = true;
			}
		}
	}
	return 0;
}
void 骑兵::DestroyMsgRes() {
	for (int i = 0; i < msgs.simpletexts.size(); ++i)if (msgs.simpletexts[i])SDL_DestroyTexture(msgs.simpletexts[i]);
	for (int i = 0; i < msgs.texts.size(); ++i)if (msgs.texts[i])SDL_DestroyTexture(msgs.texts[i]);
	for (int i = 0; i < msgs.funcs.size(); ++i)
		for (int n = 0; n < msgs.funcs[i].texts.size(); ++n) if (msgs.funcs[i].texts[n])SDL_DestroyTexture(msgs.funcs[i].texts[n]);
	msgs = {};
	DestroyAttackMsgRes();
	DestroyMoveMsgRes();
	DestroyGarrisonMsgRes();
}

RBP 骑兵::chargeMaprbp(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry) {
	RBP rbp = { 0,0,-1 };
	ASTAR as;
	int num = 0;
	while (num <= 10) {
		num++;
		rbp.x = rand() % sets.returnMapmsg().MAPSIZEX;
		rbp.y = rand() % sets.returnMapmsg().MAPSIZEY;
		MAPLOCK_UNIQUE;
		if (m[rbp.y][rbp.x].map_num == 6)continue;
		if (m[rbp.y][rbp.x].fri != 0)continue;
		MAPUNLOCK;
		if (as.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp).empty()) continue;
		bool b = false;
		for (int i = rbp.y - 2; i <= rbp.y + 2 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = rbp.x - 2; j <= rbp.x + 2 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				MAPLOCK_GUARD;
				if (m[i][j].build_num != 0) {
					b = true;
					break;
				}
			}
			if (b)break;
		}
		if (b)continue;
		rbp.num = 0;
		break;
	}
	return rbp;
}
void 骑兵::Decision(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, Mapmsg& msg) {
	if (unit.类功能.gm == numOfgame)return;
	if (unit.类功能.gm + 1 == numOfgame) {
		if (FindStation("待命")) {
			RBP target = {};
			target.num = INT_MAX;
			if (msg.emsg.empty())return;
			for (const acAndValue& acv : msg.emsg[rand() % msg.emsg.size()].acv) {
				if (acv.value < target.num) {
					target = acv.ac;
					target.num = acv.value;
				}
			}
			if (target.num != -1) {
				AddStation("移动");
				end = target;
				WAY = astar.AStar_Search_AllLook(unit.unit_num, m, unit.坐标, end);
			}
		}
		if (行动点数) {
			FindEnemy(m, true, players);
			if (!unit.类功能.enemy_rbp.empty()) {
				for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
					battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
					if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
				}
				行动点数 = 0;
			}
			else {
				RBP target = {};
				target.num = INT_MAX;
				if (msg.emsg.empty())return;
				for (const acAndValue& acv : msg.emsg[rand() % msg.emsg.size()].acv) {
					if (acv.value < target.num) {
						target = acv.ac;
						target.num = acv.value;
					}
				}
				if (target.num != -1) {
					AddStation("移动");
					end = target;
					WAY = astar.AStar_Search_AllLook(unit.unit_num, m, unit.坐标, end);
				}
				else AddStation("待命");
			}
		}
		if (FindStation("移动")) {
			RBP rbp = unit.坐标;
			rbp.num = 行动点数;
			for (int i = 行动点数; i >= 0; --i) {
				移动(m, players);
				MAPLOCK_GUARD;
				if (i == rbp.num && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(16, unit.类功能.fri == sets.returnSelfmask());
			}
		}
		行动点数 = 单位集[unit.unit_num - 1].行动点数;
		unit.类功能.gm++;
	}
}
void 骑兵::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
	HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players) {
	if (unit.类功能.gm == numOfgame)return;
	if (FindStation("驻守")) {
		MAPLOCK_UNIQUE;
		if (m[unit.坐标.y][unit.坐标.x].build_num == 7 || m[unit.坐标.y][unit.坐标.x].build_num == 8) {
			MAPUNLOCK;
			STATIONED::Stationed(m, hcountry, units);
		}
		else MAPUNLOCK;
		GARRISON::驻守();
	}
	{
		if (!FindStation("攻击") && !FindStation("移动") && !FindStation("巡逻") || (!FindStation("驻守") && unit.血量 < unit.上限血量)) {
			if (FindStation("驻扎")) TidyingUp(m, units);
			if (unit.血量 < unit.上限血量)AddStation("驻守");
			else {
				int team = 0;
				RBP to = {};
				for (int uf = 0; uf < af.size(); ++uf) {
					if (af[uf].armymsg.empty())continue;
					for (int i = 0; i < af[uf].armymsg.size(); ++i) {
						if (af[uf].armymsg[i].name == unit.name) {
							team = uf;
							if (af[uf].kind == "防守") {
								int def = defmask + 1;
								while (def != defmask) {
									if (def >= af[uf].目的坐标.size())def = 0;
									if (!astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, af[uf].目的坐标[def]).empty()) {
										to = af[uf].目的坐标[def];
										to.num = 2;
										defmask = def;
										break;
									}
									def++;
								}
							}
							else if (af[uf].kind == "进攻") {
								if (af[uf].目的坐标.empty()) {
									if (af[uf].集合坐标.num != -1 && getDistance(unit.坐标, af[uf].集合坐标) > 2 &&
										!astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, af[uf].集合坐标).empty())to = af[uf].集合坐标;
								}
								else {
									for (RBP& rbp : af[uf].目的坐标) {
										if (!astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp).empty()) {
											to = rbp;
											break;
										}
									}
								}
							}
							break;
						}
					}
					if (team) break;
				}
				if (to.num == -1) {
					if (team) {
						for (int i = 0; i < af[team].armymsg.size(); ++i) {
							if (af[team].armymsg[i].name == unit.name) {
								af[team].armymsg.erase(af[team].armymsg.begin() + i);
								break;
							}
						}
					}
					RBP target = {};
					target.num = INT_MAX;
					if (mapmsg.emsg.empty())return;
					vector<int>masks = {};
					for (int i = 0; i < mapmsg.emsg.size(); ++i)masks.emplace_back(i);
					while (!masks.empty()) {
						int num = rand() % masks.size();
						if (mapmsg.emsg[masks[num]].acv.empty()) {
							masks.erase(masks.begin() + num);
							continue;
						}
						for (const acAndValue& acv : mapmsg.emsg[num].acv) {
							RBP rbp = acv.ac;
							if (acv.value < target.num && acv.value && !astar.AStar_Search_ToAttack_AI(0, m, lked, hcountry.主城坐标, rbp).empty()) {
								target = rbp;
								target.num = acv.value;
							}
						}
						if (target.num != INT_MAX) {
							AddStation("移动");
							end = target;
							WAY = astar.AStar_Search_ToAttack_AI(unit.unit_num, m, lked, unit.坐标, end);
							break;
						}
						else {
							masks.erase(masks.begin() + num);
							continue;
						}
					}
				}
				else {
					if (to.num == 2) AddStation("巡逻");
					else AddStation("移动");
					end = to;
					WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
				}
			}
		}
		else {
			if (FindStation("巡逻")) {
				if (!hcountry.defence.empty()) {
					vector<RBP>rbps = {};
					int cnt = INT_MAX;
					for (RBP& rbp : hcountry.defence) {
						int num = getDistance(rbp, unit.坐标);
						if (num < cnt) {
							cnt = num;
							rbps.emplace_back(rbp);
						}
					}
					while (!rbps.empty()) {
						if (!astar.AStar_Search_ToAttack_AI(unit.unit_num, m, lked, unit.坐标, rbps[0]).empty()) {
							AddStation("移动");
							end = rbps[0];
							WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
							break;
						}
						rbps.erase(rbps.begin());
					}
				}
				else if (equalRBP(end, unit.坐标) || WAY.empty()) {
					int team = 0;
					RBP to = {};
					for (int uf = 0; uf < af.size(); ++uf) {
						if (af[uf].armymsg.empty())continue;
						for (int i = 0; i < af[uf].armymsg.size(); ++i) {
							if (af[uf].armymsg[i].name == unit.name) {
								team = uf;
								if (af[uf].kind == "防守") {
									int def = defmask + 1;
									while (def != defmask) {
										if (def >= af[uf].目的坐标.size())def = 0;
										if (!astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, af[uf].目的坐标[def]).empty()) {
											to = af[uf].目的坐标[def];
											defmask = def;
											break;
										}
										def++;
									}
								}
								else AddStation("驻守");
								break;
							}
						}
						if (team) break;
					}
					if (to.num != -1) {
						end = to;
						WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
					}
				}
			}
		}
	}
	if (FindStation("移动") && WAY.empty())AddStation("遣散");
	if (unit.类功能.gm + 1 == numOfgame) {
		if (行动点数 && !FindStation("驻扎")) {
			FindEnemy(m, lked, players);
			if (!unit.类功能.enemy_rbp.empty()) {
				if (!FindStation("攻击")) AddStation("攻击");
				for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
					battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
					if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
				}
				行动点数 = 0;
			}
			else if (FindStation("攻击"))AddStation("驻守");
		}
		if (FindStation("移动") || FindStation("巡逻") || FindStation("集合") ||
			FindStation("追击") || FindStation("逃跑")) {
			RBP rbp = unit.坐标;
			rbp.num = 行动点数;
			for (int i = 行动点数; i >= 0; --i) {
				bool br = 移动(m, lked, houserbp, mapmsg, hcountry, units, players);
				MAPLOCK_GUARD;
				if (i == rbp.num && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(16, unit.类功能.fri == sets.returnSelfmask());
				if (br) {
					if (FindStation("逃跑"))AddStation("驻守");
					break;
				}
				if (!FindStation("移动") && !FindStation("巡逻") && !FindStation("集合") &&
					!FindStation("追击") && !FindStation("逃跑")) {
					AddStation("驻守");
					break;
				}
			}
		}
		行动点数 = 单位集[unit.unit_num - 1].行动点数;
		unit.类功能.gm++;
	}
}
void 骑兵::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
	vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask) {
	if (FindStation("待命")) {
		if (!unit.类功能.moretodo.empty()) AddStation(unit.类功能.moretodo[0]);
		else AddStation("驻守");
	}
	if (行动点数) {
		if (FindStation("攻击")) {
			if (!unit.类功能.enemy_rbp.empty() && FindEnemy(m, unit.类功能.enemy_rbp[0])) {
				for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
					if (abs(unit.类功能.enemy_rbp[i].x - unit.坐标.x) > unit.攻击距离 || abs(unit.类功能.enemy_rbp[i].y - unit.坐标.y) > unit.攻击距离) {
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
						continue;
					}
					battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
					if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
				}
				行动点数 = 0;
			}
			else {
				FindEnemy(m, lked, players);
				if (!unit.类功能.enemy_rbp.empty()) {
					for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
						if (abs(unit.类功能.enemy_rbp[i].x - unit.坐标.x) > unit.攻击距离 || abs(unit.类功能.enemy_rbp[i].y - unit.坐标.y) > unit.攻击距离) {
							unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
							continue;
						}
						battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
						if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
							unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
					}
					行动点数 = 0;
				}
			}
			if (unit.类功能.enemy_rbp.empty())AddStation("驻守");
		}
		if (FindStation("移动") || FindStation("巡逻") || FindStation("集合") ||
			FindStation("追击") || FindStation("逃跑") || FindStation("赴击")) {
			RBP rbp = unit.坐标;
			rbp.num = 行动点数;
			for (int i = 行动点数; i >= 0; --i) {
				bool br = 移动(m, lked, hcountry, units, players);
				MAPLOCK_UNIQUE;
				if (i == rbp.num && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(16, unit.类功能.fri == sets.returnSelfmask());
				MAPUNLOCK;
				if (br) {
					if (!unit.类功能.moretodo.empty()) {
						if (unit.类功能.moretodo[0] == "驻扎") {
							if (m[unit.坐标.y][unit.坐标.x].build_num == 7 || m[unit.坐标.y][unit.坐标.x].build_num == 8)STATIONED::Stationed(m, hcountry, units);
							unit.类功能.moretodo.clear();
							break;
						}
					}
					if (FindStation("赴击")) {
						if (FindEnemy(m))AddStation("攻击");
						else AddStation("驻守");
					}
					else AddStation("驻守");
					break;
				}
				if (!FindStation("移动") && !FindStation("巡逻") && !FindStation("集合") &&
					!FindStation("追击") && !FindStation("逃跑") && !FindStation("赴击"))
					break;
			}
		}
	}
	if (unit.类功能.gm + 1 == numOfgame) {
		if (FindStation("驻守")) {
			GARRISON::驻守();
			FindEnemy(m, lked, players);
			if (!unit.类功能.enemy_rbp.empty())
				AddStation("攻击");
		}
		hcountry.SetFood(unit.产耗.食物);
		hcountry.SetMoney(unit.产耗.贝壳);
		unit.类功能.gm++;
	}
}



弓兵::弓兵(ifstream& ifs) {
	Load(ifs);
	unit_am.unitnum = 4;
	unit_am.kind = 2;
	astar.setfri(unit.类功能.fri);
}
弓兵::弓兵(Army a, int mask, int fri) {
	create(a, fri);
	unit.name = "弓兵";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 4;
	end = { 0,0,-1 };
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
弓兵::弓兵(Army a, int mask, vector<unitFmt>& af, int fri) {
	create(a, fri);
	unit.name = "弓兵";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 4;
	end = { 0,0,-1 };
	teammask = mask;
	for (unitFmt& uf : af) {
		if (uf.teammask == mask) {
			unitmsg um = { unit.name,unit.unit_num,mask };
			uf.armymsg.emplace_back(um);
			uf.setted = true;
		}
	}
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
弓兵::弓兵(Army a, int mask, RBP endmask, int fri) {
	create(a, fri);
	unit.name = "弓兵";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 4;
	end = endmask;
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
弓兵::弓兵(Army a, RBP endmask, int fri) {
	create(a, fri);
	unit.name = "弓兵";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 4;
	if (endmask.num != -1) {
		end = endmask;
		AddStation("移动");
	}
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
弓兵::弓兵(Army a, vector<vector<MAP>>& m, RBP endmask, int fri, bool mode_two) {
	create(a, fri);
	unit.name = "弓兵";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 4;
	end = endmask;
	AddStation("移动");
	astar.setfri(unit.类功能.fri);
	MAPLOCK_UNIQUE;
	m[unit.坐标.y][unit.坐标.x].fri = unit.类功能.fri;
	m[unit.坐标.y][unit.坐标.x].army_num = unit.unit_num;
	MAPUNLOCK;
	WAY = astar.AStar_Search_AllLook(unit.unit_num, m, unit.坐标, endmask);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
void 弓兵::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver) {
	hcountry.SetFood(unit.产耗.食物);
	hcountry.SetMoney(unit.产耗.贝壳);
}
void 弓兵::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver) {
	if (unit.类功能.gm + 1 == numOfgame)return;
	unit.产耗.贝壳 > 0 ? hcountry.回合生产.贝壳 += unit.产耗.贝壳 : unit.产耗.贝壳 < 0 ? hcountry.回合消耗.贝壳 += unit.产耗.贝壳 : 0;
	unit.产耗.食物 > 0 ? hcountry.回合生产.食物 += unit.产耗.食物 : unit.产耗.食物 < 0 ? hcountry.回合消耗.食物 += unit.产耗.食物 : 0;
}
void 弓兵::Goto(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP end, vector<shared_ptr<UNIT>>& units) {
	{
		MAPLOCK_UNIQUE;
		if (m[end.y][end.x].map_num == 6 || m[end.y][end.x].map_num == 0) {
			if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
			MAPUNLOCK;
			return;
		}
		if (equalRBP(unit.坐标, end)) {
			if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
			MAPUNLOCK;
			return;
		}
		if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri)) {
			MAPUNLOCK;
			if (astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end).empty()) {
				if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
				return;
			}
		}
		{ MAPUNLOCKED MAPUNLOCK; }
	}
	MAPLOCK_UNIQUE;	
	if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri) && ((m[end.y][end.x].army_num || (m[end.y][end.x].build_num && sets.returnSelfmask() != m[end.y][end.x].fri)))) {
		if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
		MAPUNLOCK;
		return;
	}
	int mask = 0;
	if (FindStation("驻扎"))mask = 1;
	if (m[end.y][end.x].fri != 0) {
		if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri)) {
			for (int i = 0; i < units.size(); ++i) {
				if (units[i]->Test_rbp(end) && units[i]->Test_kind() == 2) {
					unit.类功能.moretodo.clear();
					if (units[i]->return_unit().unit_num == 7 || units[i]->return_unit().unit_num == 8) {
						if (units[i]->return_unit().unit_num == 7) {
							auto ping = dynamic_cast<兵营*>(units[i].get());
							if (ping != nullptr) {
								if (ping->chargeHunams()) {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻扎");
									}
								}
								else {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻守");
									}
								}
							}
						}
						if (units[i]->return_unit().unit_num == 8) {
							auto ping = dynamic_cast<军械厂*>(units[i].get());
							if (ping != nullptr) {
								if (ping->chargeHunams()) {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻扎");
									}
								}
								else {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻守");
									}
								}
							}
						}
					}
					else {
						MAPUNLOCK;
						if (SetWay(m, lked, end, 0)) {
							AddStation("移动");
							unit.类功能.moretodo.emplace_back("驻守");
						}
					}
					break;
				}
			}
		}
		else {
			unit.类功能.moretodo.clear();
			unit.类功能.enemy_rbp.clear();
			if (abs(end.x - unit.坐标.x) <= unit.攻击距离 && abs(end.y - unit.坐标.y) <= unit.攻击距离) {
				AddStation("攻击");
				unit.类功能.enemy_rbp.emplace_back(end);
			}
			else {
				MAPUNLOCK;
				if (SetWay(m, lked, end, 1)) {
					AddStation("赴击");
					unit.类功能.moretodo.emplace_back("攻击");
					unit.类功能.enemy_rbp.emplace_back(end);
				}
			}
		}
	}
	else {
		unit.类功能.moretodo.clear();
		MAPUNLOCK;
		if (SetWay(m, lked, end, 0)) {
			AddStation("移动");
			unit.类功能.moretodo.emplace_back("驻守");
		}
	}
	if (mask && !FindStation("驻扎"))STATIONED::TidyingUp(m, units);
	{ MAPUNLOCKED MAPUNLOCK; }
}
int 弓兵::Test_teammask() { return teammask; }
void 弓兵::Save(ofstream& ofs) {
	ofs.write((const char*)&unit_am, sizeof(unit_am));
	unit.Save(ofs);
	MOVE::Save_func(ofs);
	GARRISON::Save_func(ofs);
	ofs.write((const char*)&teammask, sizeof(teammask));
	ofs.write((const char*)&defmask, sizeof(defmask));
}
void 弓兵::Load(ifstream& ifs) {
	unit.Load(ifs);
	MOVE::Load_func(ifs);
	GARRISON::Load_func(ifs);
	ifs.read((char*)&teammask, sizeof(teammask));
	ifs.read((char*)&defmask, sizeof(defmask));
}

void 弓兵::DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	rec.x += OSIZE / 20;
	DrawBasicMsg(rend, rec, top, down);
	if (msgs.funcs.empty())PushButtons(rend);
	for (int i = 1; i < msgs.funcs.size(); ++i) {
		if (msgs.funcs[i].texts.empty())msgs.funcs[i].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[i].buttons.size(); ++n) {
			if (msgs.funcs[i].buttons[n].secfunc != 0) break;
			if (msgs.funcs[i].buttons[n].HightLight)print_portion(rend, img_more_button[4], msgs.funcs[i].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[3], msgs.funcs[i].buttons[n].rect, top, down);
			msgs.funcs[i].buttons[n].rect.x = rec.x + OSIZE * n;
			msgs.funcs[i].buttons[n].rect.y = rec.y;
			SDL_Rect rect = msgs.funcs[i].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[i].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[i].texts[n], rect, top, down);
		}
		rec.y += msgs.funcs[i].buttons[0].rect.h;
	}
	if (FindStation("攻击"))DrawAttackMsg(rend, rec, top, down);
	else DestroyAttackMsgRes();
	if (FindStation("移动") || FindStation("赴击"))DrawMoveMsg(rend, rec, top, down);
	else DestroyMoveMsgRes();
	if (FindStation("驻守"))DrawGarrisonMsg(rend, rec, top, down);
	else DestroyGarrisonMsgRes();
	{
		if (msgs.funcs[0].texts.empty())msgs.funcs[0].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[0].buttons.size(); ++n) {
			if (msgs.funcs[0].buttons[n].HightLight)print_portion(rend, img_more_button[14], msgs.funcs[0].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[13], msgs.funcs[0].buttons[n].rect, top, down);
			SDL_Rect rect = msgs.funcs[0].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[0].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[0].texts[n], rect, top, down);
		}
	}
}
int 弓兵::TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect) {
	if (rbp.x > 3 * OSIZE) {
		if (rbp.num == 1) {
			if (msgs.move) {
				Goto(m, lked, sets.returnURBP(), units);
				msgs.move = false;
				msgs.funcs[1].buttons[0].open = false;
			}
			if (msgs.attack) {
				if (chargeNeighboringRBP(unit.坐标, end)) {
					AddStation("攻击");
					unit.类功能.enemy_rbp.clear();
					unit.类功能.enemy_rbp.emplace_back(end);
				}
				else Goto(m, lked, sets.returnURBP(), units);
				msgs.attack = false;
				msgs.funcs[2].buttons[0].open = false;
			}
		}
	}
	else if (equalRBPs(rbp, rect)) {
		if (rbp.num == 1) {
			for (int i = 0; i < msgs.funcs.size(); ++i) {
				for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
					if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect)) {
						musicer.playsound(1);
						if (msgs.funcs[i].buttons[j].func == -1) {
							ClearSecs();
							return 1;
						}
						else if (msgs.funcs[i].buttons[j].func == 1) {
							msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
							msgs.move = msgs.funcs[i].buttons[j].open;
							if (msgs.move)msgs.attack = false;
						}
						else if (msgs.funcs[i].buttons[j].func == 2) {
							msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
							msgs.attack = msgs.funcs[i].buttons[j].open;
							if (msgs.attack)msgs.move = false;
						}
						else if (msgs.funcs[i].buttons[j].func == 3) {
							AddStation("驻守");
						}
						else if (msgs.funcs[i].buttons[j].func == 4) {
							AddStation("遣散");
						}
					}
				}
			}
		}
	}
	if (rbp.num == 2) {
		for (int i = 0; i < msgs.funcs.size(); ++i) {
			for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
				msgs.funcs[i].buttons[j].HightLight = false;
				if (msgs.funcs[i].buttons[j].open)msgs.funcs[i].buttons[j].HightLight = true;
				if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect))msgs.funcs[i].buttons[j].HightLight = true;
			}
		}
	}
	return 0;
}
void 弓兵::DestroyMsgRes() {
	for (int i = 0; i < msgs.simpletexts.size(); ++i)if (msgs.simpletexts[i])SDL_DestroyTexture(msgs.simpletexts[i]);
	for (int i = 0; i < msgs.texts.size(); ++i)if (msgs.texts[i])SDL_DestroyTexture(msgs.texts[i]);
	for (int i = 0; i < msgs.funcs.size(); ++i)
		for (int n = 0; n < msgs.funcs[i].texts.size(); ++n) if (msgs.funcs[i].texts[n])SDL_DestroyTexture(msgs.funcs[i].texts[n]);
	msgs = {};
	DestroyAttackMsgRes();
	DestroyMoveMsgRes();
	DestroyGarrisonMsgRes();
}

RBP 弓兵::chargeMaprbp(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry) {
	RBP rbp = { 0,0,-1 };
	ASTAR as;
	int num = 0;
	while (num <= 10) {
		num++;
		rbp.x = rand() % sets.returnMapmsg().MAPSIZEX;
		rbp.y = rand() % sets.returnMapmsg().MAPSIZEY;
		MAPLOCK_UNIQUE;
		if (m[rbp.y][rbp.x].map_num == 6)continue;
		if (m[rbp.y][rbp.x].fri != 0)continue;
		MAPUNLOCK;
		if (as.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp).empty()) continue;
		bool b = false;
		for (int i = rbp.y - 2; i <= rbp.y + 2 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = rbp.x - 2; j <= rbp.x + 2 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				MAPLOCK_GUARD;
				if (m[i][j].build_num != 0) {
					b = true;
					break;
				}
			}
			if (b)break;
		}
		if (b)continue;
		rbp.num = 0;
		break;
	}
	return rbp;
}
void 弓兵::Decision(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, Mapmsg& msg) {
	if (unit.类功能.gm == numOfgame)return;
	if (unit.类功能.gm + 1 == numOfgame) {
		if (FindStation("待命")) {
			RBP target = {};
			target.num = INT_MAX;
			if (msg.emsg.empty())return;
			for (const acAndValue& acv : msg.emsg[rand() % msg.emsg.size()].acv) {
				if (acv.value < target.num) {
					target = acv.ac;
					target.num = acv.value;
				}
			}
			if (target.num != -1) {
				AddStation("移动");
				end = target;
				WAY = astar.AStar_Search_AllLook(unit.unit_num, m, unit.坐标, end);
			}
		}
		if (行动点数) {
			FindEnemy(m, true, players);
			if (!unit.类功能.enemy_rbp.empty()) {
				for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
					battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
					if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
				}
				行动点数 = 0;
			}
			else {
				RBP target = {};
				target.num = INT_MAX;
				if (msg.emsg.empty())return;
				for (const acAndValue& acv : msg.emsg[rand() % msg.emsg.size()].acv) {
					if (acv.value < target.num) {
						target = acv.ac;
						target.num = acv.value;
					}
				}
				if (target.num != -1) {
					AddStation("移动");
					end = target;
					WAY = astar.AStar_Search_AllLook(unit.unit_num, m, unit.坐标, end);
				}
				else AddStation("待命");
			}
		}
		if (FindStation("移动")) {
			RBP rbp = unit.坐标;
			rbp.num = 行动点数;
			for (int i = 行动点数; i >= 0; --i) {
				移动(m, players);
				MAPLOCK_GUARD;
				if (i == rbp.num && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(15, unit.类功能.fri == sets.returnSelfmask());
			}
		}
		行动点数 = 单位集[unit.unit_num - 1].行动点数;
		unit.类功能.gm++;
	}
}
void 弓兵::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
	HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players) {
	if (unit.类功能.gm == numOfgame)return;
	if (FindStation("驻守")) {
		MAPLOCK_UNIQUE;
		if (m[unit.坐标.y][unit.坐标.x].build_num == 7 || m[unit.坐标.y][unit.坐标.x].build_num == 8) {
			MAPUNLOCK;
			STATIONED::Stationed(m, hcountry, units);
		}
		else MAPUNLOCK;
		GARRISON::驻守();
	}
	{
		if (!FindStation("攻击") && !FindStation("移动") && !FindStation("巡逻") || (!FindStation("驻守") && unit.血量 < unit.上限血量)) {
			if (FindStation("驻扎")) TidyingUp(m, units);
			if (unit.血量 < unit.上限血量)AddStation("驻守");
			else {
				int team = 0;
				RBP to = {};
				for (int uf = 0; uf < af.size(); ++uf) {
					if (af[uf].armymsg.empty())continue;
					for (int i = 0; i < af[uf].armymsg.size(); ++i) {
						if (af[uf].armymsg[i].name == unit.name) {
							team = uf;
							if (af[uf].kind == "防守") {
								int def = defmask + 1;
								while (def != defmask) {
									if (def >= af[uf].目的坐标.size())def = 0;
									if (!astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, af[uf].目的坐标[def]).empty()) {
										to = af[uf].目的坐标[def];
										to.num = 2;
										defmask = def;
										break;
									}
									def++;
								}
							}
							else if (af[uf].kind == "进攻") {
								if (af[uf].目的坐标.empty()) {
									if (af[uf].集合坐标.num != -1 && getDistance(unit.坐标, af[uf].集合坐标) > 2 &&
										!astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, af[uf].集合坐标).empty())to = af[uf].集合坐标;
								}
								else {
									for (RBP& rbp : af[uf].目的坐标) {
										if (!astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp).empty()) {
											to = rbp;
											break;
										}
									}
								}
							}
							break;
						}
					}
					if (team) break;
				}
				if (to.num == -1) {
					if (team) {
						for (int i = 0; i < af[team].armymsg.size(); ++i) {
							if (af[team].armymsg[i].name == unit.name) {
								af[team].armymsg.erase(af[team].armymsg.begin() + i);
								break;
							}
						}
					}
					RBP target = {};
					target.num = INT_MAX;
					if (mapmsg.emsg.empty())return;
					vector<int>masks = {};
					for (int i = 0; i < mapmsg.emsg.size(); ++i)masks.emplace_back(i);
					while (!masks.empty()) {
						int num = rand() % masks.size();
						if (mapmsg.emsg[masks[num]].acv.empty()) {
							masks.erase(masks.begin() + num);
							continue;
						}
						for (const acAndValue& acv : mapmsg.emsg[num].acv) {
							RBP rbp = acv.ac;
							if (acv.value < target.num && acv.value && !astar.AStar_Search_ToAttack_AI(0, m, lked, hcountry.主城坐标, rbp).empty()) {
								target = rbp;
								target.num = acv.value;
							}
						}
						if (target.num != INT_MAX) {
							AddStation("移动");
							end = target;
							WAY = astar.AStar_Search_ToAttack_AI(unit.unit_num, m, lked, unit.坐标, end);
							break;
						}
						else {
							masks.erase(masks.begin() + num);
							continue;
						}
					}
				}
				else {
					if (to.num == 2) AddStation("巡逻");
					else AddStation("移动");
					end = to;
					WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
				}
			}
		}
		else {
			if (FindStation("巡逻")) {
				if (!hcountry.defence.empty()) {
					vector<RBP>rbps = {};
					int cnt = INT_MAX;
					for (RBP& rbp : hcountry.defence) {
						int num = getDistance(rbp, unit.坐标);
						if (num < cnt) {
							cnt = num;
							rbps.emplace_back(rbp);
						}
					}
					while (!rbps.empty()) {
						if (!astar.AStar_Search_ToAttack_AI(unit.unit_num, m, lked, unit.坐标, rbps[0]).empty()) {
							AddStation("移动");
							end = rbps[0];
							WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
							break;
						}
						rbps.erase(rbps.begin());
					}
				}
				else if (equalRBP(end, unit.坐标) || WAY.empty()) {
					int team = 0;
					RBP to = {};
					for (int uf = 0; uf < af.size(); ++uf) {
						if (af[uf].armymsg.empty())continue;
						for (int i = 0; i < af[uf].armymsg.size(); ++i) {
							if (af[uf].armymsg[i].name == unit.name) {
								team = uf;
								if (af[uf].kind == "防守") {
									int def = defmask + 1;
									while (def != defmask) {
										if (def >= af[uf].目的坐标.size())def = 0;
										if (!astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, af[uf].目的坐标[def]).empty()) {
											to = af[uf].目的坐标[def];
											defmask = def;
											break;
										}
										def++;
									}
								}
								else AddStation("驻守");
								break;
							}
						}
						if (team) break;
					}
					if (to.num != -1) {
						end = to;
						WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
					}
				}
			}
		}
	}
	if (unit.类功能.gm + 1 == numOfgame) {
		if (行动点数 && !FindStation("驻扎")) {
			FindEnemy(m, lked, players);
			if (!unit.类功能.enemy_rbp.empty()) {
				if (!FindStation("攻击")) AddStation("攻击");
				for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
					battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
					if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
				}
				行动点数 = 0;
			}
			else if (FindStation("攻击"))AddStation("驻守");
		}
		if (FindStation("移动") || FindStation("巡逻") || FindStation("集合") ||
			FindStation("追击") || FindStation("逃跑")) {
			RBP rbp = unit.坐标;
			rbp.num = 行动点数;
			for (int i = 行动点数; i >= 0; --i) {
				bool br = 移动(m, lked, houserbp, mapmsg, hcountry, units, players);
				MAPLOCK_GUARD;
				if (i == rbp.num && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(15, unit.类功能.fri == sets.returnSelfmask());
				if (br) {
					if (FindStation("逃跑"))AddStation("驻守");
					break;
				}
				if (!FindStation("移动") && !FindStation("巡逻") && !FindStation("集合") &&
					!FindStation("追击") && !FindStation("逃跑")) {
					AddStation("驻守");
					break;
				}
			}
		}
		行动点数 = 单位集[unit.unit_num - 1].行动点数;
		unit.类功能.gm++;
	}
}
void 弓兵::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
	vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask) {
	if (FindStation("待命")) {
		if (!unit.类功能.moretodo.empty()) AddStation(unit.类功能.moretodo[0]);
		else AddStation("驻守");
	}
	if (行动点数) {
		if (FindStation("攻击")) {
			if (!unit.类功能.enemy_rbp.empty() && FindEnemy(m, unit.类功能.enemy_rbp[0])) {
				for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
					if (abs(unit.类功能.enemy_rbp[i].x - unit.坐标.x) > unit.攻击距离 || abs(unit.类功能.enemy_rbp[i].y - unit.坐标.y) > unit.攻击距离) {
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
						continue;
					}
					battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
					if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
				}
				行动点数 = 0;
			}
			else {
				FindEnemy(m, lked, players);
				if (!unit.类功能.enemy_rbp.empty()) {
					for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
						if (abs(unit.类功能.enemy_rbp[i].x - unit.坐标.x) > unit.攻击距离 || abs(unit.类功能.enemy_rbp[i].y - unit.坐标.y) > unit.攻击距离) {
							unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
							continue;
						}
						battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
						if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
							unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
					}
					行动点数 = 0;
				}
			}
			if (unit.类功能.enemy_rbp.empty())AddStation("驻守");
		}
		if (FindStation("移动") || FindStation("巡逻") || FindStation("集合") ||
			FindStation("追击") || FindStation("逃跑") || FindStation("赴击")) {
			RBP rbp = unit.坐标;
			rbp.num = 行动点数;
			for (int i = 行动点数; i >= 0; --i) {
				bool br = 移动(m, lked, hcountry, units, players);
				MAPLOCK_UNIQUE;
				if (i == rbp.num && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(15, unit.类功能.fri == sets.returnSelfmask());
				MAPUNLOCK;
				if (br) {
					if (!unit.类功能.moretodo.empty()) {
						if (unit.类功能.moretodo[0] == "驻扎") {
							if (m[unit.坐标.y][unit.坐标.x].build_num == 7 || m[unit.坐标.y][unit.坐标.x].build_num == 8)STATIONED::Stationed(m, hcountry, units);
							unit.类功能.moretodo.clear();
							break;
						}
					}
					if (FindStation("赴击")) {
						if (FindEnemy(m))AddStation("攻击");
						else AddStation("驻守");
					}
					else AddStation("驻守");
					break;
				}
				if (!FindStation("移动") && !FindStation("巡逻") && !FindStation("集合") &&
					!FindStation("追击") && !FindStation("逃跑") && !FindStation("赴击"))
					break;
			}
		}
	}
	if (unit.类功能.gm + 1 == numOfgame) {
		if (FindStation("驻守")) {
			GARRISON::驻守();
			FindEnemy(m, lked, players);
			if (!unit.类功能.enemy_rbp.empty())
				AddStation("攻击");
		}
		hcountry.SetFood(unit.产耗.食物);
		hcountry.SetMoney(unit.产耗.贝壳);
		unit.类功能.gm++;
	}
}



工程队::工程队(ifstream& ifs) {
	Load(ifs);
	unit_am.unitnum = 5;
	unit_am.kind = 2;
	astar.setfri(unit.类功能.fri);
}
工程队::工程队(Army a, int mask, int fri) {
	create(a, fri);
	unit.name = "工程队";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 5;
	end = { 0,0,-1 };
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
工程队::工程队(Army a, int mask, vector<unitFmt>& af, int fri) {
	create(a, fri);
	unit.name = "工程队";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 5;
	end = { 0,0,-1 };
	for (unitFmt& uf : af) {
		if (uf.teammask == mask) {
			unitmsg um = { unit.name,unit.unit_num,mask };
			uf.armymsg.emplace_back(um);
		}
	}
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
工程队::工程队(Army a, int mask, RBP endmask, int fri) {
	create(a, fri);
	unit.name = "工程队";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 5;
	end = endmask;
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
工程队::工程队(Army a, RBP endmask, int fri) {
	create(a, fri);
	unit.name = "工程队";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 5;
	if (endmask.num != -1) {
		end = endmask;
		AddStation("移动");
	}
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
void 工程队::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver) {
	hcountry.SetFood(unit.产耗.食物);
	hcountry.SetMoney(unit.产耗.贝壳);
}
void 工程队::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver) {
	if (unit.类功能.gm + 1 == numOfgame)return;
	unit.产耗.贝壳 > 0 ? hcountry.回合生产.贝壳 += unit.产耗.贝壳 : unit.产耗.贝壳 < 0 ? hcountry.回合消耗.贝壳 += unit.产耗.贝壳 : 0;
	unit.产耗.食物 > 0 ? hcountry.回合生产.食物 += unit.产耗.食物 : unit.产耗.食物 < 0 ? hcountry.回合消耗.食物 += unit.产耗.食物 : 0;
}
void 工程队::Goto(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP end, vector<shared_ptr<UNIT>>& units) {
	{
		MAPLOCK_UNIQUE;
		if (m[end.y][end.x].map_num == 6 || m[end.y][end.x].map_num == 0) {
			if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
			MAPUNLOCK;
			return;
		}
		if (equalRBP(unit.坐标, end)) {
			if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
			MAPUNLOCK;
			return;
		}
		if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri)) {
			MAPUNLOCK;
			if (astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end).empty()) {
				if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
				return;
			}
		}
		if (m[end.y][end.x].fri != 0) {
			MAPUNLOCK;
			if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri)) {
				if ((m[end.y][end.x].army_num || (m[end.y][end.x].build_num && sets.returnSelfmask() != m[end.y][end.x].fri))) {
					if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
					return;
				}
			}
			else {
				if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
				return;
			}
		}
		{ MAPUNLOCKED MAPUNLOCK; }
	}
	MAPLOCK_UNIQUE;
	int mask = 0;
	if (FindStation("驻扎"))mask = 1;
	if (m[end.y][end.x].fri != 0) {
		if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri)) {
			for (int i = 0; i < units.size(); ++i) {
				if (units[i]->Test_rbp(end) && units[i]->Test_kind() == 2) {
					unit.类功能.moretodo.clear();
					MAPUNLOCK;
					if (SetWay(m, lked, end, 0)) {
						AddStation("移动");
						unit.类功能.moretodo.emplace_back("驻守");
					}
					break;
				}
			}
		}
	}
	else {
		unit.类功能.moretodo.clear();
		MAPUNLOCK;
		if (SetWay(m, lked, end, 0)) {
			AddStation("移动");
			unit.类功能.moretodo.emplace_back("驻守");
		}
	}
	if (mask && !FindStation("驻扎"))STATIONED::TidyingUp(m, units);
	{ MAPUNLOCKED MAPUNLOCK; }
}
void 工程队::Save(ofstream& ofs) {
	ofs.write((const char*)&unit_am, sizeof(unit_am));
	unit.Save(ofs);
	MOVE::Save_func(ofs);
	CONSTRUCTION::Save_func(ofs);
	GARRISON::Save_func(ofs); 
	ofs.write((const char*)&nofity, sizeof(nofity));
}
void 工程队::Load(ifstream& ifs) {
	unit.Load(ifs);
	MOVE::Load_func(ifs);
	CONSTRUCTION::Load_func(ifs);
	GARRISON::Load_func(ifs);
	ifs.read((char*)&nofity, sizeof(nofity));
}

void 工程队::DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	rec.x += OSIZE / 20;
	DrawBasicMsg(rend, rec, top, down);
	if (msgs.funcs.empty())PushButtons(rend);
	for (int i = 1; i < msgs.funcs.size(); ++i) {
		if (msgs.funcs[i].texts.empty())msgs.funcs[i].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[i].buttons.size(); ++n) {
			if (msgs.funcs[i].buttons[n].secfunc != 0) break;
			if (msgs.funcs[i].buttons[n].HightLight)print_portion(rend, img_more_button[4], msgs.funcs[i].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[3], msgs.funcs[i].buttons[n].rect, top, down);
			msgs.funcs[i].buttons[n].rect.x = rec.x + OSIZE * n;
			msgs.funcs[i].buttons[n].rect.y = rec.y;
			SDL_Rect rect = msgs.funcs[i].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[i].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[i].texts[n], rect, top, down);
		}
		rec.y += msgs.funcs[i].buttons[0].rect.h;
		if (msgs.funcs[i].buttons[0].func == 2 && msgs.funcs[i].buttons[0].open) DrawConstructionMsg(rend, rec, top, down, i);
	}
	if (FindStation("移动") || FindStation("赴击"))DrawMoveMsg(rend, rec, top, down);
	else DestroyMoveMsgRes();
	if (FindStation("驻守"))DrawGarrisonMsg(rend, rec, top, down);
	else DestroyGarrisonMsgRes();
	{
		if (msgs.funcs[0].texts.empty())msgs.funcs[0].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[0].buttons.size(); ++n) {
			if (msgs.funcs[0].buttons[n].HightLight)print_portion(rend, img_more_button[14], msgs.funcs[0].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[13], msgs.funcs[0].buttons[n].rect, top, down);
			SDL_Rect rect = msgs.funcs[0].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[0].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[0].texts[n], rect, top, down);
		}
	}
}
int 工程队::TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect) {
	if (rbp.x > 3 * OSIZE) {
		if (rbp.num == 1) {
			if (msgs.move) {
				Goto(m, lked, sets.returnURBP(), units);
				path.clear();
				msgs.move = false;
				msgs.funcs[1].buttons[0].open = false;
			}
			if (msgs.construction) {
				PushConstructionRBP(m, sets.returnURBP());
				if (!path.empty()) {
					while (!path.empty()) {
						if (WAY.empty() && !FindStation("施工") && SetWay(m, lked, path[0])) {
							AddStation("移动");
							break;
						}
						else if (WAY.empty() && !FindStation("施工")) { path.erase(path.begin()); }
						else break;
					}
				}
			}
		}
	}
	else if (equalRBPs(rbp, rect)) {
		if (rbp.num == 1) {
			for (int i = 0; i < msgs.funcs.size(); ++i) {
				for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
					if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect)) {
						musicer.playsound(1);
						if (msgs.funcs[i].buttons[j].func == -1) {
							ClearSecs();
							return 1;
						}
						else if (msgs.funcs[i].buttons[j].func == 1) {
							msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
							msgs.move = msgs.funcs[i].buttons[j].open;
							if (msgs.move) {
								msgs.construction = 0;
								work[0] = work[1] = work[2] = 0;
								path = {};
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 2) {
							if (msgs.funcs[i].buttons[j].secfunc == 0) {
								msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
								msgs.construction = false;
							}
							else if (msgs.funcs[i].buttons[0].open) {
								for (int n = 1; n < msgs.funcs[i].buttons.size(); ++n) { if (n != j)msgs.funcs[i].buttons[n].open = false; }
								msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
								if (msgs.funcs[i].buttons[j].open) {
									work[0] = msgs.construction = j;
									work[1] = work[2] = 0;
									path = {};
									DelStation("施工");
									msgs.move = false;
								}
								else { msgs.construction = 0; }
							}
						}
						else if (msgs.funcs[i].buttons[j].func == 3) {
							AddStation("遣散");
						}
					}
				}
			}
		}
	}
	if (rbp.num == 2) {
		for (int i = 0; i < msgs.funcs.size(); ++i) {
			for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
				msgs.funcs[i].buttons[j].HightLight = false;
				if (msgs.funcs[i].buttons[j].open)msgs.funcs[i].buttons[j].HightLight = true;
				if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect))msgs.funcs[i].buttons[j].HightLight = true;
			}
		}
	}
	return 0;
}
void 工程队::DestroyMsgRes() {
	for (int i = 0; i < msgs.simpletexts.size(); ++i)if (msgs.simpletexts[i])SDL_DestroyTexture(msgs.simpletexts[i]);
	for (int i = 0; i < msgs.texts.size(); ++i)if (msgs.texts[i])SDL_DestroyTexture(msgs.texts[i]);
	for (int i = 0; i < msgs.funcs.size(); ++i)
		for (int n = 0; n < msgs.funcs[i].texts.size(); ++n) if (msgs.funcs[i].texts[n])SDL_DestroyTexture(msgs.funcs[i].texts[n]);
	msgs = {};
	DestroyAttackMsgRes();
	DestroyWorkMsgRes();
	DestroyMoveMsgRes();
	DestroyGarrisonMsgRes();
}

RBP 工程队::chargeMaprbp(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry) {
	RBP rbp = { 0,0,-1 };
	ASTAR as;
	int num = 0;
	while (num <= 10) {
		num++;
		rbp.x = rand() % sets.returnMapmsg().MAPSIZEX;
		rbp.y = rand() % sets.returnMapmsg().MAPSIZEY;
		MAPLOCK_UNIQUE;
		if (m[rbp.y][rbp.x].map_num == 6)continue;
		if (m[rbp.y][rbp.x].fri != 0)continue;
		MAPUNLOCK;
		if (as.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp).empty()) continue;
		bool b = false;
		for (int i = rbp.y - 2; i <= rbp.y + 2 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = rbp.x - 2; j <= rbp.x + 2 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				MAPLOCK_GUARD;
				if (m[i][j].build_num != 0) {
					b = true;
					break;
				}
			}
			if (b)break;
		}
		if (b)continue;
		rbp.num = 0;
		break;
	}
	return rbp;
}
void 工程队::Decision(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	vector<vector<bool>>& plants, HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players) {
	if (unit.类功能.gm == numOfgame)return;
	if (FindStation("驻守")) GARRISON::驻守();
	if (unit.血量 * 3 <= unit.上限血量)命令("逃跑");
	if (FindStation("待命") || FindStation("驻守"))chargestatus(m, lked, houserbp, mapmsg, hcountry, units, countryway);
	if (FindStation("待命") && work[1] == 0) {
		MAPLOCK_UNIQUE;
		if (m[unit.坐标.y][unit.坐标.x].build_num == 1 || m[unit.坐标.y][unit.坐标.x].build_num == 2 || m[unit.坐标.y][unit.坐标.x].map_num == 4) {
			MAPUNLOCK;
			RBP rbp = chargeMaprbp(m, lked, hcountry);
			命令("移动", rbp);
			WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp);
		}
	}
	if (unit.类功能.gm + 1 == numOfgame) {
		if (FindStation("施工")) {
			RBP rbp = unit.坐标;
			for (int i = 0; i < 4; ++i) {
				CONSTRUCTION::施工(m, rivers, lked, houserbp, mapmsg, hcountry, units, countryway, players);
				MAPLOCK_GUARD;
				if (!nofity && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT)) {
					musicer.playsound(15);
					nofity = true;
				}
			}
		}
		if (FindStation("移动") || FindStation("巡逻") || FindStation("集合") ||
			FindStation("追击") || FindStation("逃跑")) {
			RBP rbp = unit.坐标;
			rbp.num = 行动点数;
			for (int i = 0; i < 4; ++i) {
				移动(m, lked, houserbp, mapmsg, hcountry, units, players);
				MAPLOCK_GUARD;
				if (i == rbp.num && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(15, unit.类功能.fri == sets.returnSelfmask());
				if (!FindStation("移动") && !FindStation("巡逻") && !FindStation("集合") &&
					!FindStation("追击") && !FindStation("逃跑"))
					break;
			}
		}
		行动点数 = 单位集[unit.unit_num - 1].行动点数;
		unit.类功能.gm++;
		nofity = false;
	}
}
void 工程队::Decision(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask) {
	if (FindStation("待命")) {
		if (!unit.类功能.moretodo.empty()) { AddStation(unit.类功能.moretodo[0]); DelStation("待命"); }
	}
	if (行动点数) {
		if (FindStation("施工")) {
			RBP rbp = unit.坐标;
			for (int i = 0; i < 2; ++i) {
				CONSTRUCTION::施工(m, rivers, lked, hcountry, units, players);
				MAPLOCK_GUARD;
				if (!nofity && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT)) {
					musicer.playsound(15);
					nofity = true;
				}
				if (!FindStation("施工"))break;
			}
		}
		if (FindStation("移动") || FindStation("巡逻") || FindStation("集合") ||
			FindStation("追击") || FindStation("逃跑")) {
			RBP rbp = unit.坐标;
			rbp.num = 行动点数;
			for (int i = 0; i < 4; ++i) {
				移动(m, lked, hcountry, units, players);
				MAPLOCK_GUARD;
				if (i == rbp.num && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(15, unit.类功能.fri == sets.returnSelfmask());
				if (!FindStation("移动") && !FindStation("巡逻") && !FindStation("集合") &&
					!FindStation("追击") && !FindStation("逃跑"))
					break;
			}
		}
	}
	if (unit.类功能.gm + 1 == numOfgame) {
		if (FindStation("驻守")) GARRISON::驻守();
		hcountry.SetFood(unit.产耗.食物);
		hcountry.SetMoney(unit.产耗.贝壳);
		unit.类功能.gm++;
		nofity = false;
	}
}



攻城椎::攻城椎(ifstream& ifs) {
	Load(ifs);
	unit_am.unitnum = 6;
	unit_am.kind = 2;
	astar.setfri(unit.类功能.fri);
}
攻城椎::攻城椎(Army a, int mask, int fri) {
	create(a, fri);
	unit.name = "攻城椎";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 6;
	end = { 0,0,-1 };
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
攻城椎::攻城椎(Army a, int mask, vector<unitFmt>& af, int fri) {
	create(a, fri);
	unit.name = "攻城椎";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 6;
	end = { 0,0,-1 };
	teammask = mask;
	for (unitFmt& uf : af) {
		if (uf.teammask == mask) {
			unitmsg um = { unit.name,unit.unit_num,mask };
			uf.armymsg.emplace_back(um);
			uf.setted = true;
		}
	}
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
攻城椎::攻城椎(Army a, int mask, RBP endmask, int fri) {
	create(a, fri);
	unit.name = "攻城椎";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 6;
	end = endmask;
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
攻城椎::攻城椎(Army a, RBP endmask, int fri) {
	create(a, fri);
	unit.name = "攻城椎";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 6;
	if (endmask.num != -1) {
		end = endmask;
		AddStation("移动");
	}
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
攻城椎::攻城椎(Army a, vector<vector<MAP>>& m, RBP endmask, int fri, bool mode_two) {
	create(a, fri);
	unit.name = "攻城椎";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 6;
	end = endmask;
	AddStation("移动");
	astar.setfri(unit.类功能.fri);
	MAPLOCK_UNIQUE;
	m[unit.坐标.y][unit.坐标.x].fri = unit.类功能.fri;
	m[unit.坐标.y][unit.坐标.x].army_num = unit.unit_num;
	MAPUNLOCK;
	WAY = astar.AStar_Search_AllLook(unit.unit_num, m, unit.坐标, endmask);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
void 攻城椎::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver) {
	hcountry.SetFood(unit.产耗.食物);
	hcountry.SetWood(unit.产耗.木材);
	hcountry.SetMoney(unit.产耗.贝壳);
}
void 攻城椎::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver) {
	if (unit.类功能.gm + 1 == numOfgame)return;
	unit.产耗.木材 > 0 ? hcountry.回合生产.木材 += unit.产耗.木材 : unit.产耗.木材 < 0 ? hcountry.回合消耗.木材 += unit.产耗.木材 : 0;
	unit.产耗.贝壳 > 0 ? hcountry.回合生产.贝壳 += unit.产耗.贝壳 : unit.产耗.贝壳 < 0 ? hcountry.回合消耗.贝壳 += unit.产耗.贝壳 : 0;
	unit.产耗.食物 > 0 ? hcountry.回合生产.食物 += unit.产耗.食物 : unit.产耗.食物 < 0 ? hcountry.回合消耗.食物 += unit.产耗.食物 : 0;
}
void 攻城椎::Goto(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP end, vector<shared_ptr<UNIT>>& units) {
	{
		MAPLOCK_UNIQUE;
		if (m[end.y][end.x].map_num == 6 || m[end.y][end.x].map_num == 0) {
			if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
			MAPUNLOCK;
			return;
		}
		if (equalRBP(unit.坐标, end)) {
			if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
			MAPUNLOCK;
			return;
		}
		if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri)) {
			MAPUNLOCK;
			if (astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end).empty()) {
				if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
				return;
			}
		}
		{ MAPUNLOCKED MAPUNLOCK; }
	}
	MAPLOCK_UNIQUE;
	if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri) && ((m[end.y][end.x].army_num || (m[end.y][end.x].build_num && sets.returnSelfmask() != m[end.y][end.x].fri)))) {
		if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
		MAPUNLOCK;
		return;
	}
	int mask = 0;
	if (FindStation("驻扎"))mask = 1;
	if (m[end.y][end.x].fri != 0) {
		if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri)) {
			for (int i = 0; i < units.size(); ++i) {
				if (units[i]->Test_rbp(end) && units[i]->Test_kind() == 2) {
					unit.类功能.moretodo.clear();
					if (units[i]->return_unit().unit_num == 7 || units[i]->return_unit().unit_num == 8) {
						if (units[i]->return_unit().unit_num == 7) {
							auto ping = dynamic_cast<兵营*>(units[i].get());
							if (ping != nullptr) {
								if (ping->chargeHunams()) {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻扎");
									}
								}
								else {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻守");
									}
								}
							}
						}
						if (units[i]->return_unit().unit_num == 8) {
							auto ping = dynamic_cast<军械厂*>(units[i].get());
							if (ping != nullptr) {
								if (ping->chargeHunams()) {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻扎");
									}
								}
								else {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻守");
									}
								}
							}
						}
					}
					else {
						MAPUNLOCK;
						if (SetWay(m, lked, end, 0)) {
							AddStation("移动");
							unit.类功能.moretodo.emplace_back("驻守");
						}
					}
					break;
				}
			}
		}
		else {
			unit.类功能.moretodo.clear();
			unit.类功能.enemy_rbp.clear();
			if (abs(end.x - unit.坐标.x) <= unit.攻击距离 && abs(end.y - unit.坐标.y) <= unit.攻击距离) {
				AddStation("攻击");
				unit.类功能.enemy_rbp.emplace_back(end);
			}
			else {
				MAPUNLOCK;
				if (SetWay(m, lked, end, 1)) {
					AddStation("赴击");
					unit.类功能.moretodo.emplace_back("攻击");
					unit.类功能.enemy_rbp.emplace_back(end);
				}
			}
		}
	}
	else {
		unit.类功能.moretodo.clear();
		MAPUNLOCK;
		if (SetWay(m, lked, end, 0)) {
			AddStation("移动");
			unit.类功能.moretodo.emplace_back("驻守");
		}
	}
	if (mask && !FindStation("驻扎"))STATIONED::TidyingUp(m, units);
	{ MAPUNLOCKED MAPUNLOCK; }
}
int 攻城椎::Test_teammask() { return teammask; }
void 攻城椎::Save(ofstream& ofs) {
	ofs.write((const char*)&unit_am, sizeof(unit_am));
	unit.Save(ofs);
	MOVE::Save_func(ofs);
	GARRISON::Save_func(ofs);
	ofs.write((const char*)&teammask, sizeof(teammask));
	ofs.write((const char*)&defmask, sizeof(defmask));
}
void 攻城椎::Load(ifstream& ifs) {
	unit.Load(ifs);
	MOVE::Load_func(ifs);
	GARRISON::Load_func(ifs);
	ifs.read((char*)&teammask, sizeof(teammask));
	ifs.read((char*)&defmask, sizeof(defmask));
}

void 攻城椎::DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	rec.x += OSIZE / 20;
	DrawBasicMsg(rend, rec, top, down);
	if (msgs.funcs.empty())PushButtons(rend);
	for (int i = 1; i < msgs.funcs.size(); ++i) {
		if (msgs.funcs[i].texts.empty())msgs.funcs[i].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[i].buttons.size(); ++n) {
			if (msgs.funcs[i].buttons[n].secfunc != 0) break;
			if (msgs.funcs[i].buttons[n].HightLight)print_portion(rend, img_more_button[4], msgs.funcs[i].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[3], msgs.funcs[i].buttons[n].rect, top, down);
			msgs.funcs[i].buttons[n].rect.x = rec.x + OSIZE * n;
			msgs.funcs[i].buttons[n].rect.y = rec.y;
			SDL_Rect rect = msgs.funcs[i].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[i].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[i].texts[n], rect, top, down);
		}
		rec.y += msgs.funcs[i].buttons[0].rect.h;
	}
	if (FindStation("攻击"))DrawAttackMsg(rend, rec, top, down);
	else DestroyAttackMsgRes();
	if (FindStation("移动") || FindStation("赴击"))DrawMoveMsg(rend, rec, top, down);
	else DestroyMoveMsgRes();
	if (FindStation("驻守"))DrawGarrisonMsg(rend, rec, top, down);
	else DestroyGarrisonMsgRes();
	{
		if (msgs.funcs[0].texts.empty())msgs.funcs[0].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[0].buttons.size(); ++n) {
			if (msgs.funcs[0].buttons[n].HightLight)print_portion(rend, img_more_button[14], msgs.funcs[0].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[13], msgs.funcs[0].buttons[n].rect, top, down);
			SDL_Rect rect = msgs.funcs[0].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[0].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[0].texts[n], rect, top, down);
		}
	}
}
int 攻城椎::TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect) {
	if (rbp.x > 3 * OSIZE) {
		if (rbp.num == 1) {
			if (msgs.move) {
				Goto(m, lked, sets.returnURBP(), units);
				msgs.move = false;
				msgs.funcs[1].buttons[0].open = false;
			}
			if (msgs.attack) {
				if (chargeNeighboringRBP(unit.坐标, end)) {
					AddStation("攻击");
					unit.类功能.enemy_rbp.clear();
					unit.类功能.enemy_rbp.emplace_back(end);
				}
				else Goto(m, lked, sets.returnURBP(), units);
				msgs.attack = false;
				msgs.funcs[2].buttons[0].open = false;
			}
		}
	}
	else if (equalRBPs(rbp, rect)) {
		if (rbp.num == 1) {
			for (int i = 0; i < msgs.funcs.size(); ++i) {
				for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
					if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect)) {
						musicer.playsound(1);
						if (msgs.funcs[i].buttons[j].func == -1) {
							ClearSecs();
							return 1;
						}
						else if (msgs.funcs[i].buttons[j].func == 1) {
							msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
							msgs.move = msgs.funcs[i].buttons[j].open;
							if (msgs.move)msgs.attack = false;
						}
						else if (msgs.funcs[i].buttons[j].func == 2) {
							msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
							msgs.attack = msgs.funcs[i].buttons[j].open;
							if (msgs.attack)msgs.move = false;
						}
						else if (msgs.funcs[i].buttons[j].func == 3) {
							AddStation("驻守");
						}
						else if (msgs.funcs[i].buttons[j].func == 4) {
							AddStation("遣散");
						}
					}
				}
			}
		}
	}
	if (rbp.num == 2) {
		for (int i = 0; i < msgs.funcs.size(); ++i) {
			for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
				msgs.funcs[i].buttons[j].HightLight = false;
				if (msgs.funcs[i].buttons[j].open)msgs.funcs[i].buttons[j].HightLight = true;
				if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect))msgs.funcs[i].buttons[j].HightLight = true;
			}
		}
	}
	return 0;
}
void 攻城椎::DestroyMsgRes() {
	for (int i = 0; i < msgs.simpletexts.size(); ++i)if (msgs.simpletexts[i])SDL_DestroyTexture(msgs.simpletexts[i]);
	for (int i = 0; i < msgs.texts.size(); ++i)if (msgs.texts[i])SDL_DestroyTexture(msgs.texts[i]);
	for (int i = 0; i < msgs.funcs.size(); ++i)
		for (int n = 0; n < msgs.funcs[i].texts.size(); ++n) if (msgs.funcs[i].texts[n])SDL_DestroyTexture(msgs.funcs[i].texts[n]);
	msgs = {};
	DestroyAttackMsgRes();
	DestroyMoveMsgRes();
	DestroyGarrisonMsgRes();
}

RBP 攻城椎::chargeMaprbp(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry) {
	RBP rbp = { 0,0,-1 };
	ASTAR as;
	int num = 0;
	while (num <= 10) {
		num++;
		rbp.x = rand() % sets.returnMapmsg().MAPSIZEX;
		rbp.y = rand() % sets.returnMapmsg().MAPSIZEY;
		MAPLOCK_UNIQUE;
		if (m[rbp.y][rbp.x].map_num == 6)continue;
		if (m[rbp.y][rbp.x].fri != 0)continue;
		MAPUNLOCK;
		if (as.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp).empty()) continue;
		bool b = false;
		for (int i = rbp.y - 2; i <= rbp.y + 2 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = rbp.x - 2; j <= rbp.x + 2 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				MAPLOCK_GUARD;
				if (m[i][j].build_num != 0) {
					b = true;
					break;
				}
			}
			if (b)break;
		}
		if (b)continue;
		rbp.num = 0;
		break;
	}
	return rbp;
}
void 攻城椎::Decision(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, Mapmsg& msg) {
	if (unit.类功能.gm == numOfgame)return;
	if (unit.类功能.gm + 1 == numOfgame) {
		if (FindStation("待命")) {
			RBP target = {};
			target.num = INT_MAX;
			if (msg.emsg.empty())return;
			for (const acAndValue& acv : msg.emsg[rand() % msg.emsg.size()].acv) {
				if (acv.value < target.num) {
					target = acv.ac;
					target.num = acv.value;
				}
			}
			if (target.num != -1) {
				AddStation("移动");
				end = target;
				WAY = astar.AStar_Search_AllLook(unit.unit_num, m, unit.坐标, end);
			}
		}
		if (行动点数) {
			FindEnemy(m, true, players);
			if (!unit.类功能.enemy_rbp.empty()) {
				for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
					battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
					if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
				}
				行动点数 = 0;
			}
			else {
				RBP target = {};
				target.num = INT_MAX;
				if (msg.emsg.empty())return;
				for (const acAndValue& acv : msg.emsg[rand() % msg.emsg.size()].acv) {
					if (acv.value < target.num) {
						target = acv.ac;
						target.num = acv.value;
					}
				}
				if (target.num != -1) {
					AddStation("移动");
					end = target;
					WAY = astar.AStar_Search_AllLook(unit.unit_num, m, unit.坐标, end);
				}
				else AddStation("待命");
			}
		}
		if (FindStation("移动")) {
			RBP rbp = unit.坐标;
			rbp.num = 行动点数;
			for (int i = 行动点数; i >= 0; --i) {
				移动(m, players);
				MAPLOCK_GUARD;
				if (i == rbp.num && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(17, unit.类功能.fri == sets.returnSelfmask());
			}
		}
		行动点数 = 单位集[unit.unit_num - 1].行动点数;
		unit.类功能.gm++;
	}
}
void 攻城椎::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
	HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players) {
	if (unit.类功能.gm == numOfgame)return;
	if (FindStation("驻守")) {
		MAPLOCK_UNIQUE;
		if (m[unit.坐标.y][unit.坐标.x].build_num == 7 || m[unit.坐标.y][unit.坐标.x].build_num == 8) {
			MAPUNLOCK;
			STATIONED::Stationed(m, hcountry, units);
		}
		else MAPUNLOCK;
		GARRISON::驻守();
	}
	{
		if (!FindStation("攻击") && !FindStation("移动") && !FindStation("巡逻") || (!FindStation("驻守") && unit.血量 < unit.上限血量)) {
			if (FindStation("驻扎")) TidyingUp(m, units);
			if (unit.血量 < unit.上限血量)AddStation("驻守");
			else {
				int team = 0;
				RBP to = {};
				for (int uf = 0; uf < af.size(); ++uf) {
					if (af[uf].armymsg.empty())continue;
					for (int i = 0; i < af[uf].armymsg.size(); ++i) {
						if (af[uf].armymsg[i].name == unit.name) {
							team = uf;
							if (af[uf].kind == "防守") {
								int def = defmask + 1;
								while (def != defmask) {
									if (def >= af[uf].目的坐标.size())def = 0;
									if (!astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, af[uf].目的坐标[def]).empty()) {
										to = af[uf].目的坐标[def];
										to.num = 2;
										defmask = def;
										break;
									}
									def++;
								}
							}
							else if (af[uf].kind == "进攻") {
								if (af[uf].目的坐标.empty()) {
									if (af[uf].集合坐标.num != -1 && getDistance(unit.坐标, af[uf].集合坐标) > 2 &&
										!astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, af[uf].集合坐标).empty())to = af[uf].集合坐标;
								}
								else {
									for (RBP& rbp : af[uf].目的坐标) {
										if (!astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp).empty()) {
											to = rbp;
											break;
										}
									}
								}
							}
							break;
						}
					}
					if (team) break;
				}
				if (to.num == -1) {
					if (team) {
						for (int i = 0; i < af[team].armymsg.size(); ++i) {
							if (af[team].armymsg[i].name == unit.name) {
								af[team].armymsg.erase(af[team].armymsg.begin() + i);
								break;
							}
						}
					}
					RBP target = {};
					target.num = INT_MAX;
					if (mapmsg.emsg.empty())return;
					vector<int>masks = {};
					for (int i = 0; i < mapmsg.emsg.size(); ++i)masks.emplace_back(i);
					while (!masks.empty()) {
						int num = rand() % masks.size();
						if (mapmsg.emsg[masks[num]].acv.empty()) {
							masks.erase(masks.begin() + num);
							continue;
						}
						for (const acAndValue& acv : mapmsg.emsg[num].acv) {
							RBP rbp = acv.ac;
							if (acv.value < target.num && acv.value && !astar.AStar_Search_ToAttack_AI(0, m, lked, hcountry.主城坐标, rbp).empty()) {
								target = rbp;
								target.num = acv.value;
							}
						}
						if (target.num != INT_MAX) {
							AddStation("移动");
							end = target;
							WAY = astar.AStar_Search_ToAttack_AI(unit.unit_num, m, lked, unit.坐标, end);
							break;
						}
						else {
							masks.erase(masks.begin() + num);
							continue;
						}
					}
				}
				else {
					if (to.num == 2) AddStation("巡逻");
					else AddStation("移动");
					end = to;
					WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
				}
			}
		}
		else {
			if (FindStation("巡逻")) {
				if (!hcountry.defence.empty()) {
					vector<RBP>rbps = {};
					int cnt = INT_MAX;
					for (RBP& rbp : hcountry.defence) {
						int num = getDistance(rbp, unit.坐标);
						if (num < cnt) {
							cnt = num;
							rbps.emplace_back(rbp);
						}
					}
					while (!rbps.empty()) {
						if (!astar.AStar_Search_ToAttack_AI(unit.unit_num, m, lked, unit.坐标, rbps[0]).empty()) {
							AddStation("移动");
							end = rbps[0];
							WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
							break;
						}
						rbps.erase(rbps.begin());
					}
				}
				else if (equalRBP(end, unit.坐标) || WAY.empty()) {
					int team = 0;
					RBP to = {};
					for (int uf = 0; uf < af.size(); ++uf) {
						if (af[uf].armymsg.empty())continue;
						for (int i = 0; i < af[uf].armymsg.size(); ++i) {
							if (af[uf].armymsg[i].name == unit.name) {
								team = uf;
								if (af[uf].kind == "防守") {
									int def = defmask + 1;
									while (def != defmask) {
										if (def >= af[uf].目的坐标.size())def = 0;
										if (!astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, af[uf].目的坐标[def]).empty()) {
											to = af[uf].目的坐标[def];
											defmask = def;
											break;
										}
										def++;
									}
								}
								else AddStation("驻守");
								break;
							}
						}
						if (team) break;
					}
					if (to.num != -1) {
						end = to;
						WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
					}
				}
			}
		}
	}
	if (FindStation("移动") && WAY.empty())AddStation("遣散");
	if (unit.类功能.gm + 1 == numOfgame) {
		if (行动点数 && !FindStation("驻扎")) {
			FindEnemy(m, lked, players);
			if (!unit.类功能.enemy_rbp.empty()) {
				if (!FindStation("攻击")) AddStation("攻击");
				for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
					battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
					if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
				}
				行动点数 = 0;
			}
			else if (FindStation("攻击"))AddStation("驻守");
		}
		if (FindStation("移动") || FindStation("巡逻") || FindStation("集合") ||
			FindStation("追击") || FindStation("逃跑")) {
			RBP rbp = unit.坐标;
			rbp.num = 行动点数;
			for (int i = 行动点数; i >= 0; --i) {
				bool br = 移动(m, lked, houserbp, mapmsg, hcountry, units, players);
				MAPLOCK_GUARD;
				if (i == rbp.num && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(17, unit.类功能.fri == sets.returnSelfmask());
				if (br) {
					if (FindStation("逃跑"))AddStation("驻守");
					break;
				}
				if (!FindStation("移动") && !FindStation("巡逻") && !FindStation("集合") &&
					!FindStation("追击") && !FindStation("逃跑")) {
					AddStation("驻守");
					break;
				}
			}
		}
		行动点数 = 单位集[unit.unit_num - 1].行动点数;
		unit.类功能.gm++;
	}
}
void 攻城椎::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
	vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask) {
	if (FindStation("待命")) {
		if (!unit.类功能.moretodo.empty()) AddStation(unit.类功能.moretodo[0]);
		else AddStation("驻守");
	}
	if (行动点数) {
		if (FindStation("攻击")) {
			if (!unit.类功能.enemy_rbp.empty() && FindEnemy(m, unit.类功能.enemy_rbp[0])) {
				for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
					if (abs(unit.类功能.enemy_rbp[i].x - unit.坐标.x) > unit.攻击距离 || abs(unit.类功能.enemy_rbp[i].y - unit.坐标.y) > unit.攻击距离) {
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
						continue;
					}
					battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
					if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
				}
				行动点数 = 0;
			}
			else {
				FindEnemy(m, lked, players);
				if (!unit.类功能.enemy_rbp.empty()) {
					for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
						if (abs(unit.类功能.enemy_rbp[i].x - unit.坐标.x) > unit.攻击距离 || abs(unit.类功能.enemy_rbp[i].y - unit.坐标.y) > unit.攻击距离) {
							unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
							continue;
						}
						battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
						if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
							unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
					}
					行动点数 = 0;
				}
			}
			if (unit.类功能.enemy_rbp.empty())AddStation("驻守");
		}
		if (FindStation("移动") || FindStation("巡逻") || FindStation("集合") ||
			FindStation("追击")  || FindStation("赴击")) {
			RBP rbp = unit.坐标;
			rbp.num = 行动点数;
			for (int i = 行动点数; i >= 0; --i) {
				bool br = 移动(m, lked, hcountry, units, players);
				MAPLOCK_UNIQUE;
				if (i == rbp.num && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(17, unit.类功能.fri == sets.returnSelfmask());
				MAPUNLOCK;
				if (br) {
					if (!unit.类功能.moretodo.empty()) {
						if (unit.类功能.moretodo[0] == "驻扎") {
							if (m[unit.坐标.y][unit.坐标.x].build_num == 7 || m[unit.坐标.y][unit.坐标.x].build_num == 8)STATIONED::Stationed(m, hcountry, units);
							unit.类功能.moretodo.clear();
							break;
						}
					}
					if (FindStation("赴击")) {
						if (FindEnemy(m))AddStation("攻击");
						else AddStation("驻守");
					}
					else AddStation("驻守");
					break;
				}
				if (!FindStation("移动") && !FindStation("巡逻") && !FindStation("集合") &&
					!FindStation("追击")  && !FindStation("赴击"))
					break;
			}
		}
	}
	if (unit.类功能.gm + 1 == numOfgame) {
		if (FindStation("驻守")) {
			GARRISON::驻守();
			FindEnemy(m, lked, players);
			if (!unit.类功能.enemy_rbp.empty())
				AddStation("攻击");
		}
		hcountry.SetFood(unit.产耗.食物);
		hcountry.SetWood(unit.产耗.木材);
		hcountry.SetMoney(unit.产耗.贝壳);
		unit.类功能.gm++;
	}
}



攻城投石车::攻城投石车(ifstream& ifs) {
	Load(ifs);
	unit_am.unitnum = 7;
	unit_am.kind = 2;
	astar.setfri(unit.类功能.fri);
}
攻城投石车::攻城投石车(Army a, int mask, int fri) {
	create(a, fri);
	unit.name = "攻城投石车";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 7;
	end = { 0,0,-1 };
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
攻城投石车::攻城投石车(Army a, int mask, vector<unitFmt>& af, int fri) {
	create(a, fri);
	unit.name = "攻城投石车";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 7;
	end = { 0,0,-1 };
	teammask = mask;
	for (unitFmt& uf : af) {
		if (uf.teammask == mask) {
			unitmsg um = { unit.name,unit.unit_num,mask };
			uf.armymsg.emplace_back(um);
			uf.setted = true;
		}
	}
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
攻城投石车::攻城投石车(Army a, int mask, RBP endmask, int fri) {
	create(a, fri);
	unit.name = "攻城投石车";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 7;
	end = endmask;
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
攻城投石车::攻城投石车(Army a, RBP endmask, int fri) {
	create(a, fri);
	unit.name = "攻城投石车";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 7;
	if (endmask.num != -1) {
		end = endmask;
		AddStation("移动");
	}
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
攻城投石车::攻城投石车(Army a, vector<vector<MAP>>& m, RBP endmask, int fri, bool mode_two) {
	create(a, fri);
	unit.name = "攻城投石车";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 7;
	end = endmask;
	AddStation("移动");
	astar.setfri(unit.类功能.fri);
	MAPLOCK_UNIQUE;
	m[unit.坐标.y][unit.坐标.x].fri = unit.类功能.fri;
	m[unit.坐标.y][unit.坐标.x].army_num = unit.unit_num;
	MAPUNLOCK;
	WAY = astar.AStar_Search_AllLook(unit.unit_num, m, unit.坐标, endmask);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
void 攻城投石车::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver) {
	hcountry.SetFood(unit.产耗.食物);
	hcountry.SetWood(unit.产耗.木材);
	hcountry.SetStone(unit.产耗.石材);
	hcountry.SetMoney(unit.产耗.贝壳);
}
void 攻城投石车::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver) {
	if (unit.类功能.gm + 1 == numOfgame)return;
	unit.产耗.木材 > 0 ? hcountry.回合生产.木材 += unit.产耗.木材 : unit.产耗.木材 < 0 ? hcountry.回合消耗.木材 += unit.产耗.木材 : 0;
	unit.产耗.石材 > 0 ? hcountry.回合生产.石材 += unit.产耗.石材 : unit.产耗.石材 < 0 ? hcountry.回合消耗.石材 += unit.产耗.石材 : 0;
	unit.产耗.贝壳 > 0 ? hcountry.回合生产.贝壳 += unit.产耗.贝壳 : unit.产耗.贝壳 < 0 ? hcountry.回合消耗.贝壳 += unit.产耗.贝壳 : 0;
	unit.产耗.食物 > 0 ? hcountry.回合生产.食物 += unit.产耗.食物 : unit.产耗.食物 < 0 ? hcountry.回合消耗.食物 += unit.产耗.食物 : 0;
}
void 攻城投石车::Goto(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP end, vector<shared_ptr<UNIT>>& units) {
	{
		MAPLOCK_UNIQUE;
		if (m[end.y][end.x].map_num == 6 || m[end.y][end.x].map_num == 0) {
			if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
			MAPUNLOCK;
			return;
		}
		if (equalRBP(unit.坐标, end)) {
			if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
			MAPUNLOCK;
			return;
		}
		if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri)) {
			MAPUNLOCK;
			if (astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end).empty()) {
				if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
				return;
			}
		}
		{ MAPUNLOCKED MAPUNLOCK; }
	}
	MAPLOCK_UNIQUE;
	if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri) && ((m[end.y][end.x].army_num || (m[end.y][end.x].build_num && sets.returnSelfmask() != m[end.y][end.x].fri)))) {
		if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
		MAPUNLOCK;
		return;
	}
	int mask = 0;
	if (FindStation("驻扎"))mask = 1;
	if (m[end.y][end.x].fri != 0) {
		if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri)) {
			for (int i = 0; i < units.size(); ++i) {
				if (units[i]->Test_rbp(end) && units[i]->Test_kind() == 2) {
					unit.类功能.moretodo.clear();
					if (units[i]->return_unit().unit_num == 7 || units[i]->return_unit().unit_num == 8) {
						if (units[i]->return_unit().unit_num == 7) {
							auto ping = dynamic_cast<兵营*>(units[i].get());
							if (ping != nullptr) {
								if (ping->chargeHunams()) {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻扎");
									}
								}
								else {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻守");
									}
								}
							}
						}
						if (units[i]->return_unit().unit_num == 8) {
							auto ping = dynamic_cast<军械厂*>(units[i].get());
							if (ping != nullptr) {
								if (ping->chargeHunams()) {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻扎");
									}
								}
								else {
									MAPUNLOCK;
									if (SetWay(m, lked, end, 0)) {
										AddStation("移动");
										unit.类功能.moretodo.emplace_back("驻守");
									}
								}
							}
						}
					}
					else {
						MAPUNLOCK;
						if (SetWay(m, lked, end, 0)) {
							AddStation("移动");
							unit.类功能.moretodo.emplace_back("驻守");
						}
					}
					break;
				}
			}
		}
		else {
			unit.类功能.moretodo.clear();
			unit.类功能.enemy_rbp.clear();
			if (abs(end.x - unit.坐标.x) <= unit.攻击距离 && abs(end.y - unit.坐标.y) <= unit.攻击距离) {
				AddStation("攻击");
				unit.类功能.enemy_rbp.emplace_back(end);
			}
			else {
				MAPUNLOCK;
				if (SetWay(m, lked, end, 1)) {
					AddStation("赴击");
					unit.类功能.moretodo.emplace_back("攻击");
					unit.类功能.enemy_rbp.emplace_back(end);
				}
			}
		}
	}
	else {
		unit.类功能.moretodo.clear();
		MAPUNLOCK;
		if (SetWay(m, lked, end, 0)) {
			AddStation("移动");
			unit.类功能.moretodo.emplace_back("驻守");
		}
	}
	if (mask && !FindStation("驻扎"))STATIONED::TidyingUp(m, units);
	{ MAPUNLOCKED MAPUNLOCK; }
}
int 攻城投石车::Test_teammask() { return teammask; }
void 攻城投石车::Save(ofstream& ofs) {
	ofs.write((const char*)&unit_am, sizeof(unit_am));
	unit.Save(ofs);
	MOVE::Save_func(ofs);
	GARRISON::Save_func(ofs);
	ofs.write((const char*)&teammask, sizeof(teammask));
	ofs.write((const char*)&defmask, sizeof(defmask));
}
void 攻城投石车::Load(ifstream& ifs) {
	unit.Load(ifs);
	MOVE::Load_func(ifs);
	GARRISON::Load_func(ifs);
	ifs.read((char*)&teammask, sizeof(teammask));
	ifs.read((char*)&defmask, sizeof(defmask));
}

void 攻城投石车::DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	rec.x += OSIZE / 20;
	DrawBasicMsg(rend, rec, top, down);
	if (msgs.funcs.empty())PushButtons(rend);
	for (int i = 1; i < msgs.funcs.size(); ++i) {
		if (msgs.funcs[i].texts.empty())msgs.funcs[i].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[i].buttons.size(); ++n) {
			if (msgs.funcs[i].buttons[n].secfunc != 0) break;
			if (msgs.funcs[i].buttons[n].HightLight)print_portion(rend, img_more_button[4], msgs.funcs[i].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[3], msgs.funcs[i].buttons[n].rect, top, down);
			msgs.funcs[i].buttons[n].rect.x = rec.x + OSIZE * n;
			msgs.funcs[i].buttons[n].rect.y = rec.y;
			SDL_Rect rect = msgs.funcs[i].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[i].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[i].texts[n], rect, top, down);
		}
		rec.y += msgs.funcs[i].buttons[0].rect.h;
	}
	if (FindStation("攻击"))DrawAttackMsg(rend, rec, top, down);
	else DestroyAttackMsgRes();
	if (FindStation("移动") || FindStation("赴击"))DrawMoveMsg(rend, rec, top, down);
	else DestroyMoveMsgRes();
	if (FindStation("驻守"))DrawGarrisonMsg(rend, rec, top, down);
	else DestroyGarrisonMsgRes();
	{
		if (msgs.funcs[0].texts.empty())msgs.funcs[0].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[0].buttons.size(); ++n) {
			if (msgs.funcs[0].buttons[n].HightLight)print_portion(rend, img_more_button[14], msgs.funcs[0].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[13], msgs.funcs[0].buttons[n].rect, top, down);
			SDL_Rect rect = msgs.funcs[0].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[0].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[0].texts[n], rect, top, down);
		}
	}
}
int 攻城投石车::TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect) {
	if (rbp.x > 3 * OSIZE) {
		if (rbp.num == 1) {
			if (msgs.move) {
				Goto(m, lked, sets.returnURBP(), units);
				msgs.move = false;
				msgs.funcs[1].buttons[0].open = false;
			}
			if (msgs.attack) {
				if (chargeNeighboringRBP(unit.坐标, end)) {
					AddStation("攻击");
					unit.类功能.enemy_rbp.clear();
					unit.类功能.enemy_rbp.emplace_back(end);
				}
				else Goto(m, lked, sets.returnURBP(), units);
				msgs.attack = false;
				msgs.funcs[2].buttons[0].open = false;
			}
		}
	}
	else if (equalRBPs(rbp, rect)) {
		if (rbp.num == 1) {
			for (int i = 0; i < msgs.funcs.size(); ++i) {
				for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
					if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect)) {
						musicer.playsound(1);
						if (msgs.funcs[i].buttons[j].func == -1) {
							ClearSecs();
							return 1;
						}
						else if (msgs.funcs[i].buttons[j].func == 1) {
							msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
							msgs.move = msgs.funcs[i].buttons[j].open;
							if (msgs.move)msgs.attack = false;
						}
						else if (msgs.funcs[i].buttons[j].func == 2) {
							msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
							msgs.attack = msgs.funcs[i].buttons[j].open;
							if (msgs.attack)msgs.move = false;
						}
						else if (msgs.funcs[i].buttons[j].func == 3) {
							AddStation("驻守");
						}
						else if (msgs.funcs[i].buttons[j].func == 4) {
							AddStation("遣散");
						}
					}
				}
			}
		}
	}
	if (rbp.num == 2) {
		for (int i = 0; i < msgs.funcs.size(); ++i) {
			for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
				msgs.funcs[i].buttons[j].HightLight = false;
				if (msgs.funcs[i].buttons[j].open)msgs.funcs[i].buttons[j].HightLight = true;
				if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect))msgs.funcs[i].buttons[j].HightLight = true;
			}
		}
	}
	return 0;
}
void 攻城投石车::DestroyMsgRes() {
	for (int i = 0; i < msgs.simpletexts.size(); ++i)if (msgs.simpletexts[i])SDL_DestroyTexture(msgs.simpletexts[i]);
	for (int i = 0; i < msgs.texts.size(); ++i)if (msgs.texts[i])SDL_DestroyTexture(msgs.texts[i]);
	for (int i = 0; i < msgs.funcs.size(); ++i)
		for (int n = 0; n < msgs.funcs[i].texts.size(); ++n) if (msgs.funcs[i].texts[n])SDL_DestroyTexture(msgs.funcs[i].texts[n]);
	msgs = {};
	DestroyAttackMsgRes();
	DestroyMoveMsgRes();
	DestroyGarrisonMsgRes();
}

RBP 攻城投石车::chargeMaprbp(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry) {
	RBP rbp = { 0,0,-1 };
	ASTAR as;
	int num = 0;
	while (num <= 10) {
		num++;
		rbp.x = rand() % sets.returnMapmsg().MAPSIZEX;
		rbp.y = rand() % sets.returnMapmsg().MAPSIZEY;
		MAPLOCK_UNIQUE;
		if (m[rbp.y][rbp.x].map_num == 6)continue;
		if (m[rbp.y][rbp.x].fri != 0)continue;
		MAPUNLOCK;
		if (as.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp).empty()) continue;
		bool b = false;
		for (int i = rbp.y - 2; i <= rbp.y + 2 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = rbp.x - 2; j <= rbp.x + 2 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				MAPLOCK_GUARD;
				if (m[i][j].build_num != 0) {
					b = true;
					break;
				}
			}
			if (b)break;
		}
		if (b)continue;
		rbp.num = 0;
		break;
	}
	return rbp;
}
void 攻城投石车::Decision(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, Mapmsg& msg) {
	if (unit.类功能.gm == numOfgame)return;
	if (unit.类功能.gm + 1 == numOfgame) {
		if (FindStation("待命")) {
			RBP target = {};
			target.num = INT_MAX;
			if (msg.emsg.empty())return;
			for (const acAndValue& acv : msg.emsg[rand() % msg.emsg.size()].acv) {
				if (acv.value < target.num) {
					target = acv.ac;
					target.num = acv.value;
				}
			}
			if (target.num != -1) {
				AddStation("移动");
				end = target;
				WAY = astar.AStar_Search_AllLook(unit.unit_num, m, unit.坐标, end);
			}
		}
		if (行动点数) {
			FindEnemy(m, true, players);
			if (!unit.类功能.enemy_rbp.empty()) {
				for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
					battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
					if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
				}
				行动点数 = 0;
			}
			else {
				RBP target = {};
				target.num = INT_MAX;
				if (msg.emsg.empty())return;
				for (const acAndValue& acv : msg.emsg[rand() % msg.emsg.size()].acv) {
					if (acv.value < target.num) {
						target = acv.ac;
						target.num = acv.value;
					}
				}
				if (target.num != -1) {
					AddStation("移动");
					end = target;
					WAY = astar.AStar_Search_AllLook(unit.unit_num, m, unit.坐标, end);
				}
				else AddStation("待命");
			}
		}
		if (FindStation("移动")) {
			RBP rbp = unit.坐标;
			rbp.num = 行动点数;
			for (int i = 行动点数; i >= 0; --i) {
				移动(m, players);
				MAPLOCK_GUARD;
				if (i == rbp.num && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(17, unit.类功能.fri == sets.returnSelfmask());
			}
		}
		行动点数 = 单位集[unit.unit_num - 1].行动点数;
		unit.类功能.gm++;
	}
}
void 攻城投石车::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
	HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players) {
	if (unit.类功能.gm == numOfgame)return;
	if (FindStation("驻守")) {
		MAPLOCK_UNIQUE;
		if (m[unit.坐标.y][unit.坐标.x].build_num == 7 || m[unit.坐标.y][unit.坐标.x].build_num == 8) {
			MAPUNLOCK;
			STATIONED::Stationed(m, hcountry, units);
		}
		else MAPUNLOCK;
		GARRISON::驻守();
	}
	{
		if (!FindStation("攻击") && !FindStation("移动") && !FindStation("巡逻") || (!FindStation("驻守") && unit.血量 < unit.上限血量)) {
			if (FindStation("驻扎")) TidyingUp(m, units);
			if (unit.血量 < unit.上限血量)AddStation("驻守");
			else {
				int team = 0;
				RBP to = {};
				for (int uf = 0; uf < af.size(); ++uf) {
					if (af[uf].armymsg.empty())continue;
					for (int i = 0; i < af[uf].armymsg.size(); ++i) {
						if (af[uf].armymsg[i].name == unit.name) {
							team = uf;
							if (af[uf].kind == "防守") {
								int def = defmask + 1;
								while (def != defmask) {
									if (def >= af[uf].目的坐标.size())def = 0;
									if (!astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, af[uf].目的坐标[def]).empty()) {
										to = af[uf].目的坐标[def];
										to.num = 2;
										defmask = def;
										break;
									}
									def++;
								}
							}
							else if (af[uf].kind == "进攻") {
								if (af[uf].目的坐标.empty()) {
									if (af[uf].集合坐标.num != -1 && getDistance(unit.坐标, af[uf].集合坐标) > 2 &&
										!astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, af[uf].集合坐标).empty())to = af[uf].集合坐标;
								}
								else {
									for (RBP& rbp : af[uf].目的坐标) {
										if (!astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp).empty()) {
											to = rbp;
											break;
										}
									}
								}
							}
							break;
						}
					}
					if (team) break;
				}
				if (to.num == -1) {
					if (team) {
						for (int i = 0; i < af[team].armymsg.size(); ++i) {
							if (af[team].armymsg[i].name == unit.name) {
								af[team].armymsg.erase(af[team].armymsg.begin() + i);
								break;
							}
						}
					}
					RBP target = {};
					target.num = INT_MAX;
					if (mapmsg.emsg.empty())return;
					vector<int>masks = {};
					for (int i = 0; i < mapmsg.emsg.size(); ++i)masks.emplace_back(i);
					while (!masks.empty()) {
						int num = rand() % masks.size();
						if (mapmsg.emsg[masks[num]].acv.empty()) {
							masks.erase(masks.begin() + num);
							continue;
						}
						for (const acAndValue& acv : mapmsg.emsg[num].acv) {//打了小的打大的
							RBP rbp = acv.ac;
							if (acv.value < target.num && acv.value && !astar.AStar_Search_ToAttack_AI(0, m, lked, hcountry.主城坐标, rbp).empty()) {
								target = rbp;
								target.num = acv.value;
							}
						}
						if (target.num != INT_MAX) {
							AddStation("移动");
							end = target;
							WAY = astar.AStar_Search_ToAttack_AI(unit.unit_num, m, lked, unit.坐标, end);
							break;
						}
						else {
							masks.erase(masks.begin() + num);
							continue;
						}
					}
				}
				else {
					if (to.num == 2) AddStation("巡逻");
					else AddStation("移动");
					end = to;
					WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
				}
			}
		}
		else {
			if (FindStation("巡逻")) {
				if (!hcountry.defence.empty()) {
					vector<RBP>rbps = {};
					int cnt = INT_MAX;
					for (RBP& rbp : hcountry.defence) {
						int num = getDistance(rbp, unit.坐标);
						if (num < cnt) {
							cnt = num;
							rbps.emplace_back(rbp);
						}
					}
					while (!rbps.empty()) {
						if (!astar.AStar_Search_ToAttack_AI(unit.unit_num, m, lked, unit.坐标, rbps[0]).empty()) {
							AddStation("移动");
							end = rbps[0];
							WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
							break;
						}
						rbps.erase(rbps.begin());
					}
				}
				else if (equalRBP(end, unit.坐标) || WAY.empty()) {
					int team = 0;
					RBP to = {};
					for (int uf = 0; uf < af.size(); ++uf) {
						if (af[uf].armymsg.empty())continue;
						for (int i = 0; i < af[uf].armymsg.size(); ++i) {
							if (af[uf].armymsg[i].name == unit.name) {
								team = uf;
								if (af[uf].kind == "防守") {
									int def = defmask + 1;
									while (def != defmask) {
										if (def >= af[uf].目的坐标.size())def = 0;
										if (!astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, af[uf].目的坐标[def]).empty()) {
											to = af[uf].目的坐标[def];
											defmask = def;
											break;
										}
										def++;
									}
								}
								else AddStation("驻守");
								break;
							}
						}
						if (team) break;
					}
					if (to.num != -1) {
						end = to;
						WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
					}
				}
			}
		}
	}
	if (FindStation("移动") && WAY.empty())AddStation("遣散");
	if (unit.类功能.gm + 1 == numOfgame) {
		if (行动点数 && !FindStation("驻扎")) {
			FindEnemy(m, lked, players);
			if (!unit.类功能.enemy_rbp.empty()) {
				if (!FindStation("攻击")) AddStation("攻击");
				for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
					battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
					if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
				}
				行动点数 = 0;
			}
			else if (FindStation("攻击"))AddStation("驻守");
		}
		if (FindStation("移动") || FindStation("巡逻") || FindStation("集合") ||
			FindStation("追击") || FindStation("逃跑")) {
			RBP rbp = unit.坐标;
			rbp.num = 行动点数;
			for (int i = 行动点数; i >= 0; --i) {
				bool br = 移动(m, lked, houserbp, mapmsg, hcountry, units, players);
				MAPLOCK_GUARD;
				if (i == rbp.num && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(17, unit.类功能.fri == sets.returnSelfmask());
				if (br) {
					if (FindStation("逃跑"))AddStation("驻守");
					break;
				}
				if (!FindStation("移动") && !FindStation("巡逻") && !FindStation("集合") &&
					!FindStation("追击") && !FindStation("逃跑")) {
					AddStation("驻守");
					break;
				}
			}
		}
		行动点数 = 单位集[unit.unit_num - 1].行动点数;
		unit.类功能.gm++;
	}
}
void 攻城投石车::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
	vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask) {
	if (FindStation("待命")) {
		if (!unit.类功能.moretodo.empty()) AddStation(unit.类功能.moretodo[0]);
		else AddStation("驻守");
	}
	if (行动点数) {
		if (FindStation("攻击")) {
			if (!unit.类功能.enemy_rbp.empty() && FindEnemy(m, unit.类功能.enemy_rbp[0])) {
				for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
					if (abs(unit.类功能.enemy_rbp[i].x - unit.坐标.x) > unit.攻击距离 || abs(unit.类功能.enemy_rbp[i].y - unit.坐标.y) > unit.攻击距离) {
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
						continue;
					}
					battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
					if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
				}
				行动点数 = 0;
			}
			else {
				FindEnemy(m, lked, players);
				if (!unit.类功能.enemy_rbp.empty()) {
					for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
						if (abs(unit.类功能.enemy_rbp[i].x - unit.坐标.x) > unit.攻击距离 || abs(unit.类功能.enemy_rbp[i].y - unit.坐标.y) > unit.攻击距离) {
							unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
							continue;
						}
						battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
						if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
							unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
					}
					行动点数 = 0;
				}
			}
			if (unit.类功能.enemy_rbp.empty())AddStation("驻守");
		}
		if (FindStation("移动") || FindStation("巡逻") || FindStation("集合") ||
			FindStation("追击") || FindStation("逃跑") || FindStation("赴击")) {
			RBP rbp = unit.坐标;
			rbp.num = 行动点数;
			for (int i = 行动点数; i >= 0; --i) {
				bool br = 移动(m, lked, hcountry, units, players);
				MAPLOCK_UNIQUE;
				if (i == rbp.num && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(17, unit.类功能.fri == sets.returnSelfmask());
				MAPUNLOCK;
				if (br) {
					if (!unit.类功能.moretodo.empty()) {
						if (unit.类功能.moretodo[0] == "驻扎") {
							if (m[unit.坐标.y][unit.坐标.x].build_num == 7 || m[unit.坐标.y][unit.坐标.x].build_num == 8)STATIONED::Stationed(m, hcountry, units);
							unit.类功能.moretodo.clear();
							break;
						}
					}
					if (FindStation("赴击")) {
						if (FindEnemy(m))AddStation("攻击");
						else AddStation("驻守");
					}
					else AddStation("驻守");
					break;
				}
				if (!FindStation("移动") && !FindStation("巡逻") && !FindStation("集合") &&
					!FindStation("追击") && !FindStation("逃跑") && !FindStation("赴击"))
					break;
			}
		}
	}
	if (unit.类功能.gm + 1 == numOfgame) {
		if (FindStation("驻守")) {
			GARRISON::驻守();
			FindEnemy(m, lked, players);
			if (!unit.类功能.enemy_rbp.empty())
				AddStation("攻击");
		}
		hcountry.SetFood(unit.产耗.食物);
		hcountry.SetWood(unit.产耗.木材);
		hcountry.SetStone(unit.产耗.石材);
		hcountry.SetMoney(unit.产耗.贝壳);
		unit.类功能.gm++;
	}
}



主城工程队::主城工程队(ifstream& ifs) {
	Load(ifs);
	unit_am.unitnum = 9;
	unit_am.kind = 2;
	astar.setfri(unit.类功能.fri);
}
主城工程队::主城工程队(Army a, int mask, int fri) {
	create(a, fri);
	unit.name = "主城工程队";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 9;
	end = { 0,0,-1 };
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
主城工程队::主城工程队(Army a, RBP endmask, int humannum, int fri) {
	create(a, fri);
	OLDRBP = unit.坐标;
	unit.name = "主城工程队";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 9;
	end = endmask;
	unit.人力 = humannum;
	unit.上限血量 = unit.血量 = 单位集[7].血量 * unit.人力;
	unit.攻击 = 单位集[7].攻击;
	unit.防御 = 单位集[7].防御;
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
主城工程队::主城工程队(Army a, RBP endmask, int humannum, vector<string>listOfman, vector<string>listOfmove, string name, int level, int fri) {
	create(a, fri);
	OLDRBP = unit.坐标;
	unit.name = "主城工程队";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 9;
	end = endmask;
	end.num = 0;
	unit.人力 = humannum;
	unit.上限血量 = unit.血量 = 单位集[7].血量 * unit.人力;
	unit.攻击 = 单位集[7].攻击;
	unit.防御 = 单位集[7].防御;
	住户登记表 = listOfman;
	行队登记表 = listOfmove;
	hm.等级 = level;
	hm.name = name;
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
void 主城工程队::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver) {
	hcountry.SetFood(unit.产耗.食物);
	hcountry.SetMoney(unit.产耗.贝壳);
}
void 主城工程队::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver) {
	if (unit.类功能.gm + 1 == numOfgame)return;
	unit.产耗.贝壳 > 0 ? hcountry.回合生产.贝壳 += unit.产耗.贝壳 : unit.产耗.贝壳 < 0 ? hcountry.回合消耗.贝壳 += unit.产耗.贝壳 : 0;
	unit.产耗.食物 > 0 ? hcountry.回合生产.食物 += unit.产耗.食物 : unit.产耗.食物 < 0 ? hcountry.回合消耗.食物 += unit.产耗.食物 : 0;
}
bool 主城工程队::建造主城(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (numOfBuildingCity == 建筑集[0].建造回合数) {
		MAPLOCK_UNIQUE;
		m[unit.坐标.y][unit.坐标.x].build_num = 1;
		m[unit.坐标.y][unit.坐标.x].fri = unit.类功能.fri;
		m[unit.坐标.y][unit.坐标.x].buildingmsg.downOfbuild = false;
		MAPUNLOCK;
		for (int j = unit.坐标.y - 1; j <= unit.坐标.y + 1 && j < sets.returnMapmsg().MAPSIZEY; ++j) {
			if (j < 0)continue;
			for (int k = unit.坐标.x - 1; k <= unit.坐标.x + 1 && k < sets.returnMapmsg().MAPSIZEX; ++k) {
				if (k < 0)continue;
				builded[j][k].humanhouse = true;
				builded[j][k].otherbuild = true;
				lked[j][k].visit = true;
				lked[j][k].vised = true;
			}
		}
		HouseArea H;
		H.msg.house = unit.坐标;
		houserbp.emplace_back(H);
		pushOfhouse(m, unit.坐标, houserbp, plants);
		int num = 1;
		Build b = 建筑集[num - 1];
		b.坐标.x = unit.坐标.x;
		b.坐标.y = unit.坐标.y;
		b.坐标.num = 0;
		if (unit.类功能.fri == sets.returnSelfmask()) {
			sets.chatbar.PushChar(u8"建筑建造完成:" + 建筑集[num - 1].name, 1, 0, b.坐标);
			musicer.playsound(8);
		}		
		units.emplace_back(make_shared<主城>(b, 住户登记表, 行队登记表.size(), hm.name, hm.等级, unit.类功能.fri));
		hcountry.资源库存上限.食物 += 20 + (hm.等级 - 1) * 10;
		hcountry.资源库存上限.木材 += 20 + (hm.等级 - 1) * 10;
		hcountry.资源库存上限.石材 += 20 + (hm.等级 - 1) * 10;
		hcountry.资源库存上限.贝壳 += 20 + (hm.等级 - 1) * 10;
		sets.setGameStatic_build(unit.类功能.fri - 1, 1);
		for (string name : 行队登记表) {
			Army a = 单位集[7];
			a.坐标 = b.坐标;
			units.emplace_back(make_shared<平民>(a, 0, name, hm.name, unit.类功能.fri));
			hcountry.总单位.armynum[7]++;
			hcountry.总人口.上限++;
			hcountry.总人口.总数++;
			hcountry.总人口.空闲++;
			sets.setGameStatic_get_civilian(unit.类功能.fri - 1, 1);
		}
		hcountry.总建筑.buildnum[num - 1]++;
		hcountry.主城坐标 = b.坐标;
		if (unit.类功能.fri == sets.returnSelfmask())sets.setMaincityRBP(b.坐标);
		numOfBuildingCity = 0;
		nofity = false;
		AddStation("删除");
		return true;
	}
	else if (unit.类功能.gm + 1 == numOfgame) {
		numOfBuildingCity++;
		return false;
	}
}
void 主城工程队::Goto(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP end, vector<shared_ptr<UNIT>>& units) {
	{
		MAPLOCK_UNIQUE;
		if (m[end.y][end.x].map_num == 6 || m[end.y][end.x].map_num == 0) {
			if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
			MAPUNLOCK;
			return;
		}
		if (equalRBP(unit.坐标, end)) {
			if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
			MAPUNLOCK;
			return;
		}
		if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri)) {
			MAPUNLOCK;
			if (astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end).empty()) {
				if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
				return;
			}
		}
		if (FindStation("建造主城")) {
			if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
			MAPUNLOCK;
			return;
		}
		{ MAPUNLOCKED MAPUNLOCK; }
	}
	MAPLOCK_UNIQUE;
	if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri) && ((m[end.y][end.x].army_num || (m[end.y][end.x].build_num && sets.returnSelfmask() != m[end.y][end.x].fri)))) {
		if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
		MAPUNLOCK;
		return;
	}
	if (m[end.y][end.x].fri != 0) {
		if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri)) {
			for (int i = 0; i < units.size(); ++i) {
				if (units[i]->Test_rbp(end) && units[i]->Test_kind() == 2) {
					unit.类功能.moretodo.clear();
					MAPUNLOCK;
					if (SetWay(m, lked, end, 0)) {
						AddStation("移动");
						if (units[i]->Test_mask() == 7) {
							auto ping = dynamic_cast<兵营*>(units[i].get());
							if (ping)
								if (ping->chargeHunams()) {
									unit.类功能.moretodo.emplace_back("驻扎");
									break;
								}
						}
						else if (units[i]->Test_mask() == 8) {
							auto ping = dynamic_cast<军械厂*>(units[i].get());
							if (ping)
								if (ping->chargeHunams()) {
									unit.类功能.moretodo.emplace_back("驻扎");
									break;
								}
						}
						unit.类功能.moretodo.emplace_back("驻守");
					}
					break;
				}
			}
		}
		else {
			unit.类功能.moretodo.clear();
			unit.类功能.enemy_rbp.clear();
			if (abs(end.x - unit.坐标.x) <= unit.攻击距离 && abs(end.y - unit.坐标.y) <= unit.攻击距离) {
				AddStation("攻击");
				unit.类功能.enemy_rbp.emplace_back(end);
			}
			else {
				MAPUNLOCK;
				if (SetWay(m, lked, end, 1)) {
					AddStation("赴击");
					unit.类功能.moretodo.emplace_back("攻击");
					unit.类功能.enemy_rbp.emplace_back(end);
				}
			}
		}
	}
	else {
		unit.类功能.moretodo.clear();
		MAPUNLOCK;
		if (SetWay(m, lked, end, 0)) {
			AddStation("移动");
			unit.类功能.moretodo.emplace_back("驻守");
		}
	}
	{ MAPUNLOCKED MAPUNLOCK; }
}
void 主城工程队::Save(ofstream& ofs) {
	ofs.write((const char*)&unit_am, sizeof(unit_am));
	unit.Save(ofs);
	MOVE::Save_func(ofs);
	GARRISON::Save_func(ofs);
	BUILDING_MAJORCITY::Save_func(ofs);
	OLDRBP.Save(ofs);

	size_t size = 住户登记表.size();
	ofs.write((const char*)&size, sizeof(size));
	for (const string& str : 住户登记表) {
		size = str.size();
		ofs.write((const char*)&size, sizeof(size));
		ofs.write(str.data(), size);
	}
	size = 行队登记表.size();
	ofs.write((const char*)&size, sizeof(size));
	for (const string& str : 行队登记表) {
		size = str.size();
		ofs.write((const char*)&size, sizeof(size));
		ofs.write(str.data(), size);
	}
	hm.Save(ofs);
	ofs.write((const char*)&nofity, sizeof(nofity));
}
void 主城工程队::Load(ifstream& ifs) {
	unit.Load(ifs);
	MOVE::Load_func(ifs);
	GARRISON::Load_func(ifs);
	BUILDING_MAJORCITY::Load_func(ifs);
	OLDRBP.Load(ifs);

	size_t size;
	ifs.read((char*)&size, sizeof(size));
	住户登记表.resize(size);
	for (string& str : 住户登记表) {
		ifs.read((char*)&size, sizeof(size));
		str.resize(size);
		ifs.read(&str[0], size);
	}
	ifs.read((char*)&size, sizeof(size));
	行队登记表.resize(size);
	for (string& str : 行队登记表) {
		ifs.read((char*)&size, sizeof(size));
		str.resize(size);
		ifs.read(&str[0], size);
	}
	hm.Load(ifs);
	ifs.read((char*)&nofity, sizeof(nofity));
}

void 主城工程队::DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	rec.x += OSIZE / 20;
	DrawBasicMsg(rend, rec, top, down);
	if (msgs.funcs.empty())PushButtons(rend);
	for (int i = 1; i < msgs.funcs.size(); ++i) {
		if (msgs.funcs[i].texts.empty())msgs.funcs[i].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[i].buttons.size(); ++n) {
			if (msgs.funcs[i].buttons[n].secfunc != 0) break;
			if (msgs.funcs[i].buttons[n].HightLight)print_portion(rend, img_more_button[4], msgs.funcs[i].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[3], msgs.funcs[i].buttons[n].rect, top, down);
			msgs.funcs[i].buttons[n].rect.x = rec.x + OSIZE * n;
			msgs.funcs[i].buttons[n].rect.y = rec.y;
			SDL_Rect rect = msgs.funcs[i].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[i].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[i].texts[n], rect, top, down);
		}
		rec.y += msgs.funcs[i].buttons[0].rect.h;
	}
	if (FindStation("攻击"))DrawAttackMsg(rend, rec, top, down);
	else DestroyAttackMsgRes();
	if (FindStation("移动") || FindStation("赴击"))DrawMoveMsg(rend, rec, top, down);
	else DestroyMoveMsgRes();
	if (FindStation("驻守"))DrawGarrisonMsg(rend, rec, top, down);
	else DestroyGarrisonMsgRes();
	if (FindStation("建造主城"))DrawBuildingMajorMsg(rend, rec, top, down);
	else DestroyBuildingMajorMsgRes();
	{
		if (msgs.funcs[0].texts.empty())msgs.funcs[0].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[0].buttons.size(); ++n) {
			if (msgs.funcs[0].buttons[n].HightLight)print_portion(rend, img_more_button[14], msgs.funcs[0].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[13], msgs.funcs[0].buttons[n].rect, top, down);
			SDL_Rect rect = msgs.funcs[0].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[0].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[0].texts[n], rect, top, down);
		}
	}
}
int 主城工程队::TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect) {
	if (rbp.x > 3 * OSIZE) {
		if (rbp.num == 1) {
			if (msgs.move) {
				Goto(m, lked, sets.returnURBP(), units);
				msgs.move = false;
				msgs.funcs[1].buttons[0].open = false;
			}
			if (msgs.attack) {
				if (chargeNeighboringRBP(unit.坐标, end)) {
					AddStation("攻击");
					unit.类功能.enemy_rbp.clear();
					unit.类功能.enemy_rbp.emplace_back(end);
				}
				else Goto(m, lked, sets.returnURBP(), units);
				msgs.attack = false;
				msgs.funcs[2].buttons[0].open = false;
			}
		}
	}
	else if (equalRBPs(rbp, rect)) {
		if (rbp.num == 1) {
			for (int i = 0; i < msgs.funcs.size(); ++i) {
				for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
					if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect)) {
						musicer.playsound(1);
						if (msgs.funcs[i].buttons[j].func == -1) {
							ClearSecs();
							return 1;
						}
						else if (msgs.funcs[i].buttons[j].func == 1) {
							msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
							msgs.move = msgs.funcs[i].buttons[j].open;
							if (msgs.move)msgs.attack = false;
						}
						else if (msgs.funcs[i].buttons[j].func == 2) {
							msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
							msgs.attack = msgs.funcs[i].buttons[j].open;
							if (msgs.attack)msgs.move = false;
						}
						else if (msgs.funcs[i].buttons[j].func == 3) {
							AddStation("驻守");
						}
						else if (msgs.funcs[i].buttons[j].func == 4) {
							AddStation("建造主城");
						}
					}
				}
			}
		}
	}
	if (rbp.num == 2) {
		for (int i = 0; i < msgs.funcs.size(); ++i) {
			for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
				msgs.funcs[i].buttons[j].HightLight = false;
				if (msgs.funcs[i].buttons[j].open)msgs.funcs[i].buttons[j].HightLight = true;
				if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect))msgs.funcs[i].buttons[j].HightLight = true;
			}
		}
	}
	return 0;
}
void 主城工程队::DestroyMsgRes() {
	for (int i = 0; i < msgs.simpletexts.size(); ++i)if (msgs.simpletexts[i])SDL_DestroyTexture(msgs.simpletexts[i]);
	for (int i = 0; i < msgs.texts.size(); ++i)if (msgs.texts[i])SDL_DestroyTexture(msgs.texts[i]);
	for (int i = 0; i < msgs.funcs.size(); ++i)
		for (int n = 0; n < msgs.funcs[i].texts.size(); ++n) if (msgs.funcs[i].texts[n])SDL_DestroyTexture(msgs.funcs[i].texts[n]);
	msgs = {};
	DestroyAttackMsgRes();
	DestroyBuildingMajorMsgRes();
	DestroyMoveMsgRes();
	DestroyGarrisonMsgRes();
}

vector<string> 主城工程队::returnlist() {
	return 住户登记表;
}
bool 主城工程队::popNameList(string name) {
	for (int i = 0; i < 住户登记表.size(); ++i) {
		if (住户登记表[i] == name) {
			住户登记表.erase(住户登记表.begin() + i);
			return true;
		}
	}
	return false;
}
string 主城工程队::returnNAME() {
	return hm.name;
}
void 主城工程队::PushCivilianToRanlist(string name) {
	行队登记表.emplace_back(name);
}
int 主城工程队::GetNowHumans() { return 行队登记表.size(); }

bool 主城工程队::chargeRBP(vector<vector<MAP>>& m, vector<vector<bool>>& plants, RBP rbp) {
	int num = 0;
	for (int i = rbp.y - 3; i <= rbp.y + 3 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
		if (i < 0)continue;
		for (int j = rbp.x - 3; j <= rbp.x + 3 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
			if (j < 0)continue;
			MAPLOCK_GUARD;
			if (m[i][j].build_num != 0 || (m[i][j].army_num != 0 && m[i][j].fri != unit.类功能.fri) || m[i][j].buildingmsg.downOfbuild)return false;
		}
	}
	return true;
}
void 主城工程队::chargeEndplace(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants) {
	MAPLOCK_UNIQUE;
	if (((m[end.y][end.x].map_num != 1 && m[end.y][end.x].map_num != 5) || m[end.y][end.x].buildingmsg.downOfbuild ||
		(m[end.y][end.x].fri != 0) && !equalRBP(unit.坐标, end))) {
		MAPUNLOCK;
		vector<int>houses;
		for (int i = end.y - 8; i <= end.y + 8 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = end.x - 8; i <= end.x + 8 && i < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				for (int k = 0; k < houserbp.size(); ++k) {
					if (equalRBP(houserbp[k].msg.house, { j,i,0 })) houses.emplace_back(k);
				}
			}
		}
		bool br = false;
		while (!houses.empty()) {
			int num = rand() % houses.size();
			vector<RBP>places = houserbp[houses[num]].msg.area;
			while (!places.empty()) {
				int numt = rand() % places.size();
				MAPLOCK_UNIQUE;
				if ((m[places[numt].y][places[numt].x].map_num == 1 || m[places[numt].y][places[numt].x].map_num == 5) &&
					m[places[numt].y][places[numt].x].fri == 0 && !m[places[numt].y][places[numt].x].buildingmsg.downOfbuild) {
					MAPUNLOCK;
					end = places[numt];
					AddStation("移动");
					WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
					br = true;
					break;
				}
				else {
					places.erase(places.begin() + numt);
				}
				{ MAPUNLOCKED MAPUNLOCK; }
			}
			if (br)break;
			houses.erase(houses.begin() + num);
		}
		br = false;
		for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				MAPLOCK_UNIQUE;
				if ((m[i][j].map_num == 1 || m[i][j].map_num == 5) && m[i][j].fri == 0 && !m[i][j].buildingmsg.downOfbuild) {
					MAPUNLOCK;
					if (chargeRBP(m, plants, { j,i,0 })) {
						end = { j,i,0 };
						AddStation("移动");
						WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
						br = true;
						break;
					}
				}
				{ MAPUNLOCKED MAPUNLOCK; }
			}
			if (br)break;
		}
	}
	{ MAPUNLOCKED MAPUNLOCK; }
}
void 主城工程队::chargeSelfStatus(vector<vector<MAP>>& m, HCountry& hcountry) {
	if (unit.血量 < unit.上限血量) {
		if (unit.血量 <= 0) {
			MAPLOCK_GUARD;
			m[unit.坐标.y][unit.坐标.x].army_num = 0;
			if (m[unit.坐标.y][unit.坐标.x].build_num == 0)m[unit.坐标.y][unit.坐标.x].fri = 0;
			AddStation("删除");
			return;
		}
		else if (unit.血量 + 单位集[7].血量 > unit.上限血量)return;
		else {
			int num = 0;
			num = (unit.上限血量 - unit.血量) / 单位集[7].血量;
			for (int i = 0; i < num; ++i) {
				string mask = 行队登记表[行队登记表.size() - 1];
				行队登记表.pop_back();
				for (int j = 0; j < 住户登记表.size(); ++j) {
					if (住户登记表[j] == mask) {
						住户登记表.erase(住户登记表.begin() + j);
						break;
					}
				}
				unit.上限血量 -= num * 单位集[7].血量;
				unit.上限人力 = unit.人力 -= num;
			}
			if (unit.人力 * 3 <= 9) {
				unit.攻击 = unit.人力 * 3;
			}
		}
	}
}
void 主城工程队::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
	HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players) {
	if (unit.类功能.gm == numOfgame)return;
	chargeSelfStatus(m, hcountry);
	if (FindStation("待命")) {
		AddStation("移动");
		WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
	}
	if (FindStation("驻守")) GARRISON::驻守();
	if (FindStation("建造主城")) 建造主城(m, builded, lked, houserbp, plants, hcountry, units);
	if (unit.类功能.gm + 1 == numOfgame) {
		if (行动点数) {
			FindEnemy(m, lked, players);
			if (!unit.类功能.enemy_rbp.empty()) {
				for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
					battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
					if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
				}
				行动点数 = 0;
			}
		}
		if (FindStation("移动")) {
			chargeEndplace(m, lked, houserbp, plants);
			RBP rbp = unit.坐标;
			rbp.num = 行动点数;
			for (int i = 行动点数; i >= 0; --i) {
				bool br = 移动(m, lked, houserbp, mapmsg, hcountry, units, players);
				MAPLOCK_GUARD;
				if (i == rbp.num && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(15, unit.类功能.fri == sets.returnSelfmask());
				if (br) {
					AddStation("建造主城");
					break;
				}
			}
		}
		行动点数 = 单位集[unit.unit_num - 1].行动点数;
		unit.类功能.gm++;
	}
}
void 主城工程队::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
	vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask) {
	chargeSelfStatus(m, hcountry);
	if (FindStation("待命")) {
		if (!unit.类功能.moretodo.empty()) AddStation(unit.类功能.moretodo[0]);
		else AddStation("驻守");
	}
	if (行动点数) {
		if (FindStation("攻击")) {
			if (!unit.类功能.enemy_rbp.empty() && FindEnemy(m, unit.类功能.enemy_rbp[0])) {
				for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
					if (abs(unit.类功能.enemy_rbp[i].x - unit.坐标.x) > unit.攻击距离 || abs(unit.类功能.enemy_rbp[i].y - unit.坐标.y) > unit.攻击距离) {
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
						continue;
					}
					battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
					if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
				}
				行动点数 = 0;
			}
			else {
				FindEnemy(m, lked, players);
				if (!unit.类功能.enemy_rbp.empty()) {
					for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
						if (abs(unit.类功能.enemy_rbp[i].x - unit.坐标.x) > unit.攻击距离 || abs(unit.类功能.enemy_rbp[i].y - unit.坐标.y) > unit.攻击距离) {
							unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
							continue;
						}
						battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
						if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
							unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
					}
					行动点数 = 0;
				}
			}
			if (unit.类功能.enemy_rbp.empty())AddStation("驻守");
		}
		if (FindStation("移动") || FindStation("赴击")) {
			RBP rbp = unit.坐标;
			rbp.num = 行动点数;
			for (int i = 行动点数; i >= 0; --i) {
				bool br = 移动(m, lked, hcountry, units, players);
				MAPLOCK_UNIQUE;
				if (i == rbp.num && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(15, unit.类功能.fri == sets.returnSelfmask());
				MAPUNLOCK;
				if (br) {
					if (FindStation("赴击")) {
						if (FindEnemy(m))AddStation("攻击");
						else AddStation("驻守");
					}
					else AddStation("待命");
					break;
				}
			}
		}
	}
	if (unit.类功能.gm + 1 == numOfgame) {
		if (FindStation("驻守")) {
			GARRISON::驻守();
			FindEnemy(m, lked, players);
			if (!unit.类功能.enemy_rbp.empty())
				AddStation("攻击");
		}
		if (FindStation("建造主城")) {
			MAPLOCK_UNIQUE;
			if (m[unit.坐标.y][unit.坐标.x].map_num != 1 && m[unit.坐标.y][unit.坐标.x].map_num != 5) {
				AddStation("待命");
				musicer.playsound(26);
			}
			else {
				if (!nofity) {
					nofity = true;
					if (unit.类功能.fri == sets.returnSelfmask()) sets.chatbar.PushChar("建造建筑:主城", 1, 0, unit.坐标);
					if (m[unit.坐标.y][unit.坐标.x].visit) musicer.playsound(13, unit.类功能.fri == sets.returnSelfmask());
				}
				MAPUNLOCK;
				建造主城(m, builded, lked, houserbp, plants, hcountry, units);
			}
			{ MAPUNLOCKED MAPUNLOCK; }
		}
		hcountry.SetFood(unit.产耗.食物);
		hcountry.SetMoney(unit.产耗.贝壳);
		unit.类功能.gm++;
	}
}



民房工程队::民房工程队(ifstream& ifs) {
	Load(ifs);
	unit_am.unitnum = 10;
	unit_am.kind = 2;
	astar.setfri(unit.类功能.fri);
}
民房工程队::民房工程队(Army a, int mask, int fri) {
	create(a, fri);
	unit.name = "民房工程队";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 10;
	end = { 0,0,-1 };
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
民房工程队::民房工程队(Army a, RBP endmask, int humannum, int fri) {
	create(a, fri);
	OLDRBP = unit.坐标;
	unit.name = "民房工程队";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 10;
	end = endmask;
	unit.人力 = humannum;
	unit.上限血量 = unit.血量 = 单位集[7].血量 * unit.人力;
	unit.攻击 = 单位集[7].攻击;
	unit.防御 = 单位集[7].防御;
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
民房工程队::民房工程队(Army a, RBP endmask, int humannum, vector<string>listOfman, vector<string>listOfmove, string name, int level, int fri) {
	create(a, fri);
	OLDRBP = unit.坐标;
	unit.name = "民房工程队";
	unit.name = createAname(unit.name);
	unit_am.unitnum = unit.unit_num = 10;
	hm.whytoact = endmask.num;
	end = endmask;
	end.num = 0;
	unit.人力 = humannum;
	unit.上限血量 = unit.血量 = 单位集[7].血量 * unit.人力;
	unit.攻击 = 单位集[7].攻击;
	unit.防御 = 单位集[7].防御;
	住户登记表 = listOfman;
	行队登记表 = listOfmove;
	hm.等级 = level;
	hm.name = name;
	astar.setfri(unit.类功能.fri);
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
void 民房工程队::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver) {
	hcountry.SetFood(unit.产耗.食物);
	hcountry.SetMoney(unit.产耗.贝壳);
}
void 民房工程队::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver) {
	if (unit.类功能.gm + 1 == numOfgame)return;
	unit.产耗.贝壳 > 0 ? hcountry.回合生产.贝壳 += unit.产耗.贝壳 : unit.产耗.贝壳 < 0 ? hcountry.回合消耗.贝壳 += unit.产耗.贝壳 : 0;
	unit.产耗.食物 > 0 ? hcountry.回合生产.食物 += unit.产耗.食物 : unit.产耗.食物 < 0 ? hcountry.回合消耗.食物 += unit.产耗.食物 : 0;
}
bool 民房工程队::建造民房(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (numOfBuildingCivihouse == 建筑集[1].建造回合数) {
		MAPLOCK_UNIQUE;
		m[unit.坐标.y][unit.坐标.x].build_num = 2;
		m[unit.坐标.y][unit.坐标.x].fri = unit.类功能.fri;
		m[unit.坐标.y][unit.坐标.x].buildingmsg.downOfbuild = false;
		MAPUNLOCK;
		for (int j = unit.坐标.y - 1; j <= unit.坐标.y + 1 && j < sets.returnMapmsg().MAPSIZEY; ++j) {
			if (j < 0)continue;
			for (int k = unit.坐标.x - 1; k <= unit.坐标.x + 1 && k < sets.returnMapmsg().MAPSIZEX; ++k) {
				if (k < 0)continue;
				builded[j][k].humanhouse = true;
				builded[j][k].otherbuild = true;
				lked[j][k].visit = true;
				lked[j][k].vised = true;
			}
		}
		HouseArea H;
		H.msg.house = unit.坐标;
		houserbp.emplace_back(H);
		pushOfhouse(m, unit.坐标, houserbp, plants);
		int num = 2;
		Build b = 建筑集[num - 1];
		b.坐标.x = unit.坐标.x;
		b.坐标.y = unit.坐标.y;
		b.坐标.num = 0;
		if (unit.类功能.fri == sets.returnSelfmask()) {
			sets.chatbar.PushChar(u8"建筑建造完成:" + 建筑集[num - 1].name, 1, 0, b.坐标);
			musicer.playsound(8);
		}
		units.emplace_back(make_shared<民房>(b, 住户登记表, 行队登记表.size(), hm.name, hm.等级, unit.类功能.fri));
		sets.setGameStatic_build(unit.类功能.fri - 1, 1);
		hcountry.资源库存上限.木材 += (20 + (hm.等级 - 1) * 5);
		hcountry.资源库存上限.石材 += (20 + (hm.等级 - 1) * 5);
		hcountry.资源库存上限.贝壳 += (20 + (hm.等级 - 1) * 5);
		hcountry.资源库存上限.食物 += (20 + (hm.等级 - 1) * 5);
		for (string name : 行队登记表) {
			Army a = 单位集[7];
			a.坐标 = b.坐标;
			units.emplace_back(make_shared<平民>(a, 0, name, hm.name, unit.类功能.fri));
			hcountry.总单位.armynum[7]++;
			hcountry.总人口.上限++;
			hcountry.总人口.总数++;
			hcountry.总人口.空闲++;
			sets.setGameStatic_get_civilian(unit.类功能.fri - 1, 1);
		}
		hcountry.总建筑.buildnum[num - 1]++;
		numOfBuildingCivihouse = 0;
		nofity = false;
		AddStation("删除");
		return true;
	}
	else if (unit.类功能.gm + 1 == numOfgame) {
		numOfBuildingCivihouse++;
		return false;
	}
}
void 民房工程队::Goto(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP end, vector<shared_ptr<UNIT>>& units) {
	{
		MAPLOCK_UNIQUE;
		if (m[end.y][end.x].map_num == 6 || m[end.y][end.x].map_num == 0) {
			if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
			MAPUNLOCK;
			return;
		}
		if (equalRBP(unit.坐标, end)) {
			if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
			MAPUNLOCK;
			return;
		}
		if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri)) {
			MAPUNLOCK;
			if (astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end).empty()) {
				if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
				return;
			}
		}
		if (FindStation("建造民房")) {
			if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
			MAPUNLOCK;
			return;
		}
		{ MAPUNLOCKED MAPUNLOCK; }
	}
	MAPLOCK_UNIQUE;
	if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri) && ((m[end.y][end.x].army_num || (m[end.y][end.x].build_num && sets.returnSelfmask() != m[end.y][end.x].fri)))) {
		if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
		MAPUNLOCK;
		return;
	}
	if (m[end.y][end.x].fri != 0) {
		if (sets.testCampTrue(unit.类功能.fri, m[end.y][end.x].fri)) {
			for (int i = 0; i < units.size(); ++i) {
				if (units[i]->Test_rbp(end) && units[i]->Test_kind() == 2) {
					unit.类功能.moretodo.clear();
					MAPUNLOCK;
					if (SetWay(m, lked, end, 0)) {
						AddStation("移动");
						if (units[i]->Test_mask() == 7) {
							auto ping = dynamic_cast<兵营*>(units[i].get());
							if (ping)
								if (ping->chargeHunams()) {
									unit.类功能.moretodo.emplace_back("驻扎");
									break;
								}
						}
						else if (units[i]->Test_mask() == 8) {
							auto ping = dynamic_cast<军械厂*>(units[i].get());
							if (ping)
								if (ping->chargeHunams()) {
									unit.类功能.moretodo.emplace_back("驻扎");
									break;
								}
						}
						unit.类功能.moretodo.emplace_back("驻守");
					}
					break;
				}
			}
		}
		else {
			unit.类功能.moretodo.clear();
			unit.类功能.enemy_rbp.clear();
			if (abs(end.x - unit.坐标.x) <= unit.攻击距离 && abs(end.y - unit.坐标.y) <= unit.攻击距离) {
				AddStation("攻击");
				unit.类功能.enemy_rbp.emplace_back(end);
			}
			else {
				MAPUNLOCK;
				if (SetWay(m, lked, end, 1)) {
					AddStation("赴击");
					unit.类功能.moretodo.emplace_back("攻击");
					unit.类功能.enemy_rbp.emplace_back(end);
				}
			}
		}
	}
	else {
		unit.类功能.moretodo.clear();
		MAPUNLOCK;
		if (SetWay(m, lked, end, 0)) {
			AddStation("移动");
			unit.类功能.moretodo.emplace_back("驻守");
		}
	}
	{ MAPUNLOCKED MAPUNLOCK; }
}
void 民房工程队::Save(ofstream& ofs) {
	ofs.write((const char*)&unit_am, sizeof(unit_am));
	unit.Save(ofs);
	MOVE::Save_func(ofs);
	GARRISON::Save_func(ofs);
	BUILDING_MAJORCITY::Save_func(ofs);
	OLDRBP.Save(ofs);

	size_t size = 住户登记表.size();
	ofs.write((const char*)&size, sizeof(size));
	for (const string& str : 住户登记表) {
		size = str.size();
		ofs.write((const char*)&size, sizeof(size));
		ofs.write(str.data(), size);
	}
	size = 行队登记表.size();
	ofs.write((const char*)&size, sizeof(size));
	for (const string& str : 行队登记表) {
		size = str.size();
		ofs.write((const char*)&size, sizeof(size));
		ofs.write(str.data(), size);
	}
	hm.Save(ofs);
	ofs.write((const char*)&nofity, sizeof(nofity));
}
void 民房工程队::Load(ifstream& ifs) {
	unit.Load(ifs);
	MOVE::Load_func(ifs);
	GARRISON::Load_func(ifs);
	BUILDING_MAJORCITY::Load_func(ifs);
	OLDRBP.Load(ifs);

	size_t size;
	ifs.read((char*)&size, sizeof(size));
	住户登记表.resize(size);
	for (string& str : 住户登记表) {
		ifs.read((char*)&size, sizeof(size));
		str.resize(size);
		ifs.read(&str[0], size);
	}
	ifs.read((char*)&size, sizeof(size));
	行队登记表.resize(size);
	for (string& str : 行队登记表) {
		ifs.read((char*)&size, sizeof(size));
		str.resize(size);
		ifs.read(&str[0], size);
	}
	hm.Load(ifs);
	ifs.read((char*)&nofity, sizeof(nofity));
}

void 民房工程队::DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	rec.x += OSIZE / 20;
	DrawBasicMsg(rend, rec, top, down);
	if (msgs.funcs.empty())PushButtons(rend);
	for (int i = 1; i < msgs.funcs.size(); ++i) {
		if (msgs.funcs[i].texts.empty())msgs.funcs[i].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[i].buttons.size(); ++n) {
			if (msgs.funcs[i].buttons[n].secfunc != 0) break;
			if (msgs.funcs[i].buttons[n].HightLight)print_portion(rend, img_more_button[4], msgs.funcs[i].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[3], msgs.funcs[i].buttons[n].rect, top, down);
			msgs.funcs[i].buttons[n].rect.x = rec.x + OSIZE * n;
			msgs.funcs[i].buttons[n].rect.y = rec.y;
			SDL_Rect rect = msgs.funcs[i].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[i].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[i].texts[n], rect, top, down);
		}
		rec.y += msgs.funcs[i].buttons[0].rect.h;
	}
	if (FindStation("攻击"))DrawAttackMsg(rend, rec, top, down);
	else DestroyAttackMsgRes();
	if (FindStation("移动") || FindStation("赴击"))DrawMoveMsg(rend, rec, top, down);
	else DestroyMoveMsgRes();
	if (FindStation("驻守"))DrawGarrisonMsg(rend, rec, top, down);
	else DestroyGarrisonMsgRes();
	if (FindStation("建造民房"))DrawBuildingMajorMsg(rend, rec, top, down);
	else DestroyBuildingMajorMsgRes();
	{
		if (msgs.funcs[0].texts.empty())msgs.funcs[0].Flash(rend, sets.returnfont_O5());
		for (int n = 0; n < msgs.funcs[0].buttons.size(); ++n) {
			if (msgs.funcs[0].buttons[n].HightLight)print_portion(rend, img_more_button[14], msgs.funcs[0].buttons[n].rect, top, down);
			else print_portion(rend, img_more_button[13], msgs.funcs[0].buttons[n].rect, top, down);
			SDL_Rect rect = msgs.funcs[0].buttons[n].rect;
			int w = 0, h = 0;
			SDL_QueryTexture(msgs.funcs[0].texts[n], NULL, NULL, &w, &h);
			rect.x += (rect.w - w) / 2;
			rect.y += (rect.h - h) / 2;
			rect.w = w; rect.h = h;
			print_portion(rend, msgs.funcs[0].texts[n], rect, top, down);
		}
	}
}
int 民房工程队::TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect) {
	if (rbp.x > 3 * OSIZE) {
		if (rbp.num == 1) {
			if (msgs.move) {
				Goto(m, lked, sets.returnURBP(), units);
				msgs.move = false;
				msgs.funcs[1].buttons[0].open = false;
			}
			if (msgs.attack) {
				if (chargeNeighboringRBP(unit.坐标, end)) {
					AddStation("攻击");
					unit.类功能.enemy_rbp.clear();
					unit.类功能.enemy_rbp.emplace_back(end);
				}
				else Goto(m, lked, sets.returnURBP(), units);
				msgs.attack = false;
				msgs.funcs[2].buttons[0].open = false;
			}
		}
	}
	else if (equalRBPs(rbp, rect)) {
		if (rbp.num == 1) {
			for (int i = 0; i < msgs.funcs.size(); ++i) {
				for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
					if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect)) {
						musicer.playsound(1);
						if (msgs.funcs[i].buttons[j].func == -1) {
							ClearSecs();
							return 1;
						}
						else if (msgs.funcs[i].buttons[j].func == 1) {
							msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
							msgs.move = msgs.funcs[i].buttons[j].open;
							if (msgs.move)msgs.attack = false;
						}
						else if (msgs.funcs[i].buttons[j].func == 2) {
							msgs.funcs[i].buttons[j].open = !msgs.funcs[i].buttons[j].open;
							msgs.attack = msgs.funcs[i].buttons[j].open;
							if (msgs.attack)msgs.move = false;
						}
						else if (msgs.funcs[i].buttons[j].func == 3) {
							AddStation("驻守");
						}
						else if (msgs.funcs[i].buttons[j].func == 4) {
							AddStation("建造民房");
						}
					}
				}
			}
		}
	}
	if (rbp.num == 2) {
		for (int i = 0; i < msgs.funcs.size(); ++i) {
			for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
				msgs.funcs[i].buttons[j].HightLight = false;
				if (msgs.funcs[i].buttons[j].open)msgs.funcs[i].buttons[j].HightLight = true;
				if (equalRBPs(rbp, msgs.funcs[i].buttons[j].rect))msgs.funcs[i].buttons[j].HightLight = true;
			}
		}
	}
	return 0;
}
void 民房工程队::DestroyMsgRes() {
	for (int i = 0; i < msgs.simpletexts.size(); ++i)if (msgs.simpletexts[i])SDL_DestroyTexture(msgs.simpletexts[i]);
	for (int i = 0; i < msgs.texts.size(); ++i)if (msgs.texts[i])SDL_DestroyTexture(msgs.texts[i]);
	for (int i = 0; i < msgs.funcs.size(); ++i)
		for (int n = 0; n < msgs.funcs[i].texts.size(); ++n) if (msgs.funcs[i].texts[n])SDL_DestroyTexture(msgs.funcs[i].texts[n]);
	msgs = {};
	DestroyAttackMsgRes();
	DestroyBuildingMajorMsgRes();
	DestroyMoveMsgRes();
	DestroyGarrisonMsgRes();
}

vector<string> 民房工程队::returnlist() {
	return 住户登记表;
}
bool 民房工程队::popNameList(string name) {
	for (int i = 0; i < 住户登记表.size(); ++i) {
		if (住户登记表[i] == name) {
			住户登记表.erase(住户登记表.begin() + i);
			return true;
		}
	}
	return false;
}
string 民房工程队::returnNAME() {
	return hm.name;
}
void 民房工程队::PushCivilianToRanlist(string name) {
	行队登记表.emplace_back(name);
}
int 民房工程队::GetNowHumans() { return 行队登记表.size(); }

bool 民房工程队::chargeRBP(vector<vector<MAP>>& m, vector<vector<bool>>& plants, RBP rbp, int min_num, int kind) {
	int num = 0;
	for (int i = rbp.y - 3; i <= rbp.y + 3 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
		if (i < 0)continue;
		for (int j = rbp.x - 3; j <= rbp.x + 3 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
			if (j < 0)continue;
			if (plants[i][j])continue;
			MAPLOCK_GUARD;
			if (m[i][j].build_num != 0 || (m[i][j].army_num != 0 && m[i][j].fri != unit.类功能.fri) || m[i][j].buildingmsg.downOfbuild)return false;
			if (chargeDistance(rbp, { j,i,0 }, 2, 0)) {
				if ((m[i][j].army_num == 9 || m[i][j].army_num == 10) && m[i][j].fri == unit.类功能.fri)return false;
				if (m[i][j].map_num == kind) {
					num++;
				}
			}
		}
	}
	if (num > min_num) return true;
	return false;
}
void 民房工程队::chargeEndplace(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<vector<bool>>& plants) {
	MAPLOCK_UNIQUE;
	if ((m[end.y][end.x].map_num != 1 || m[end.y][end.x].buildingmsg.downOfbuild || (m[end.y][end.x].fri != 0) && !equalRBP(unit.坐标, end))) {
		MAPUNLOCK;
		bool br = false;
		for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				MAPLOCK_UNIQUE;
				if (m[i][j].map_num == 1 && m[i][j].fri == 0 && !m[i][j].buildingmsg.downOfbuild && !plants[i][j]) {
					MAPUNLOCK;
					if (chargeRBP(m, plants, { j,i,0 }, hm.whytoact <= 2 ? 4 : hm.whytoact == 3 ? 3 : 2, hm.whytoact)) {
						end = { j,i,0 };
						AddStation("移动");
						WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
						br = true;
						break;
					}
				}
				{ MAPUNLOCKED MAPUNLOCK; }
			}
			if (br)break;
		}
	}
	{ MAPUNLOCKED MAPUNLOCK; }
}
void 民房工程队::chargeSelfStatus(vector<vector<MAP>>& m, HCountry& hcountry) {
	if (unit.血量 < unit.上限血量) {
		if (unit.血量 <= 0) {
			MAPLOCK_GUARD;
			m[unit.坐标.y][unit.坐标.x].army_num = 0;
			if (m[unit.坐标.y][unit.坐标.x].build_num == 0)m[unit.坐标.y][unit.坐标.x].fri = 0;
			AddStation("删除");
			return;
		}
		else if (unit.血量 + 单位集[7].血量 > unit.上限血量)return;
		else {
			int num = 0;
			num = (unit.上限血量 - unit.血量) / 单位集[7].血量;
			for (int i = 0; i < num; ++i) {
				string mask = 行队登记表[行队登记表.size() - 1];
				行队登记表.pop_back();
				for (int j = 0; j < 住户登记表.size(); ++j) {
					if (住户登记表[j] == mask) {
						住户登记表.erase(住户登记表.begin() + j);
						break;
					}
				}
				unit.上限血量 -= num * 单位集[7].血量;
				unit.上限人力 = unit.人力 -= num;
			}
			if (unit.人力 * 3 <= 9) {
				unit.攻击 = unit.人力 * 3;
			}
		}
	}
}
void 民房工程队::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
	HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players) {
	if (unit.类功能.gm == numOfgame)return;
	chargeSelfStatus(m, hcountry);
	if (FindStation("待命")) {
		AddStation("移动");
		WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
	}
	if (FindStation("驻守")) GARRISON::驻守();
	if (FindStation("建造民房")) 建造民房(m, builded, lked, houserbp, plants, hcountry, units);
	if (unit.类功能.gm + 1 == numOfgame) {
		if (行动点数) {
			FindEnemy(m, lked, players);
			if (!unit.类功能.enemy_rbp.empty()) {
				for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
					battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
					if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
				}
				行动点数 = 0;
			}
		}
		if (FindStation("移动")) {
			chargeEndplace(m, lked, plants);
			RBP rbp = unit.坐标;
			rbp.num = 行动点数;
			for (int i = 行动点数; i >= 0; --i) {
				bool br = 移动(m, lked, houserbp, mapmsg, hcountry, units, players);
				MAPLOCK_GUARD;
				if (i == rbp.num && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(15, unit.类功能.fri == sets.returnSelfmask());
				if (br) {
					AddStation("建造民房");
					break;
				}
			}
		}
		行动点数 = 单位集[unit.unit_num - 1].行动点数;
		unit.类功能.gm++;
	}
}
void 民房工程队::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
	vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask) {
	chargeSelfStatus(m, hcountry);
	if (FindStation("待命")) {
		if (!unit.类功能.moretodo.empty()) AddStation(unit.类功能.moretodo[0]);
		else AddStation("驻守");
	}
	if (行动点数) {
		if (FindStation("攻击")) {
			if (!unit.类功能.enemy_rbp.empty() && FindEnemy(m, unit.类功能.enemy_rbp[0])) {
				for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
					if (abs(unit.类功能.enemy_rbp[i].x - unit.坐标.x) > unit.攻击距离 || abs(unit.类功能.enemy_rbp[i].y - unit.坐标.y) > unit.攻击距离) {
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
						continue;
					}
					battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
					if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
						unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
				}
				行动点数 = 0;
			}
			else {
				FindEnemy(m, lked, players);
				if (!unit.类功能.enemy_rbp.empty()) {
					for (int i = unit.类功能.enemy_rbp.size() - 1; i >= 0; --i) {
						if (abs(unit.类功能.enemy_rbp[i].x - unit.坐标.x) > unit.攻击距离 || abs(unit.类功能.enemy_rbp[i].y - unit.坐标.y) > unit.攻击距离) {
							unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
							continue;
						}
						battle.battleControl(m, { unit.类功能.fri,unit.name,unit.类功能.enemy_rbp[i] }, players);
						if (TestEnemyBlood(m, players, unit.类功能.enemy_rbp[i]))
							unit.类功能.enemy_rbp.erase(unit.类功能.enemy_rbp.begin() + i);
					}
					行动点数 = 0;
				}
			}
			if (unit.类功能.enemy_rbp.empty())AddStation("驻守");
		}
		if (FindStation("移动") || FindStation("赴击")) {
			RBP rbp = unit.坐标;
			rbp.num = 行动点数;
			for (int i = 行动点数; i >= 0; --i) {
				bool br = 移动(m, lked, hcountry, units, players);
				MAPLOCK_UNIQUE;
				if (i == rbp.num && !equalRBP(rbp, unit.坐标) && m[unit.坐标.y][unit.坐标.x].visit &&
					chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(15, unit.类功能.fri == sets.returnSelfmask());
				MAPUNLOCK;
				if (br) {
					if (FindStation("赴击")) {
						if (FindEnemy(m))AddStation("攻击");
						else AddStation("驻守");
					}
					else AddStation("待命");
					break;
				}
			}
		}
	}
	if (unit.类功能.gm + 1 == numOfgame) {
		if (FindStation("驻守")) {
			GARRISON::驻守();
			FindEnemy(m, lked, players);
			if (!unit.类功能.enemy_rbp.empty()) AddStation("攻击");
		}
		if (FindStation("建造民房")) {
			MAPLOCK_UNIQUE;
			if (m[unit.坐标.y][unit.坐标.x].map_num != 1) {
				AddStation("待命");
				musicer.playsound(26);
			}
			else {
				if (!nofity) {
					nofity = true;
					if (unit.类功能.fri == sets.returnSelfmask()) sets.chatbar.PushChar("建造建筑:民房", 1, 0, unit.坐标);
					if (m[unit.坐标.y][unit.坐标.x].visit) musicer.playsound(13, unit.类功能.fri == sets.returnSelfmask());
				}
				MAPUNLOCK;
				建造民房(m, builded, lked, houserbp, plants, hcountry, units);
			}
			{ MAPUNLOCKED MAPUNLOCK; }
		}
		hcountry.SetFood(unit.产耗.食物);
		hcountry.SetMoney(unit.产耗.贝壳);
		unit.类功能.gm++;
	}
}



