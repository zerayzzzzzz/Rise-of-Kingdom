#pragma once
#include"全局链接器.h"
#include"纹理加载器.h"
using namespace std;

static int idOftime = 0;
//给新生成的单位起名
string createAname(string name) {
    auto nowtime = chrono::system_clock::now();
    auto timeOfunixpoint = chrono::duration_cast<chrono::milliseconds>(nowtime.time_since_epoch()).count();
    idOftime++;
    if (idOftime > 999)idOftime = 0;//这个应该没什么问题，我目前想不到有什么操作能在一毫秒之内同时创建1000个单位
    return name + "_" + to_string(timeOfunixpoint) + "_" + to_string(idOftime);
}
//获得两坐标点间的位置
int getDistance(RBP source_rbp, RBP target_rbp) {
    return abs(source_rbp.x - target_rbp.x) + abs(source_rbp.y - target_rbp.y);
}
//判断两点间距是否在一个自定义区间内
bool chargeDistance(RBP source_rbp, RBP target_rbp, int length_d, int length_s) {
    if (abs(source_rbp.x - target_rbp.x) >= length_s && abs(source_rbp.x - target_rbp.x) <= length_d &&
        abs(source_rbp.y - target_rbp.y) >= length_s && abs(source_rbp.y - target_rbp.y) <= length_d)return true;
    else return false;
}
//判断两坐标是否相同
bool equalRBP(RBP source_rbp, RBP target_rbp) {
    if (source_rbp.x == target_rbp.x && source_rbp.y == target_rbp.y)return true;
    else return false;
}
//判断一个坐标是否在规定区间内
bool chargeRBP_interval(RBP rbp, RBP LTrbp, int w, int h) {
	if (rbp.x >= LTrbp.x && rbp.x <= LTrbp.x + w && rbp.y >= LTrbp.y && rbp.y <= LTrbp.y + h)return true;
	return false;
}
//检测该坐标的相邻坐标中相同区块的个数
bool chargeRBP(vector<vector<MAP>>& m, RBP rbp, int min_num, int kind) {
	vector<vector<bool>>visedt(sets.returnMapmsg().MAPSIZEY, vector<bool>(sets.returnMapmsg().MAPSIZEX, false));
	queue<RBP>charge_rbp;
	charge_rbp.push(rbp);
	visedt[rbp.y][rbp.x] = true;
	int num = 0;
	while (!charge_rbp.empty()) {
		RBP r = charge_rbp.front();
		charge_rbp.pop();
		for (int i = r.y - 1; i <= r.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = r.x - 1; j <= r.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				if (visedt[i][j])continue;
				if (m[i][j].map_num == kind) {
					charge_rbp.push({ j,i,0 });
					visedt[i][j] = true;
					num++;
					if (num >= min_num)return true;
				}
			}
		}
	}
	return false;
}
//检测该坐标是否与目标坐标相邻
bool chargeNeighboringRBP(RBP rbp, RBP mask) {
	if (abs(rbp.x - mask.x) <= 1 && abs(rbp.y - mask.y) <= 1 && !equalRBP(rbp, mask))return true;
	return false;
}
//检测两坐标间距是否大于一个数值
bool TestRBPsDistance_Large(RBP r1, RBP r2, int largevalue) {
	if (abs(r1.x - r2.x) >= largevalue || abs(r1.y - r2.y) >= largevalue)return true;
	return false;
}

//绘制兵种
void putARMYimage(int i, int j, int x, int y, vector<vector<MAP>>& m, SDL_Renderer* rend) {
	if (m[i][j].army_num == 1) {
		if (m[i][j].fri > 0)Drawpng(rend, img_army_friend[0], x, y, OSIZE, OSIZE);
		else Drawpng(rend, img_army_enemy[0], x, y, OSIZE, OSIZE);
	}
	else if (m[i][j].army_num == 2) {
		if (m[i][j].fri > 0)Drawpng(rend, img_army_friend[1], x, y, OSIZE, OSIZE);
		else Drawpng(rend, img_army_enemy[1], x, y, OSIZE, OSIZE);
	}
	else if (m[i][j].army_num == 3) {
		if (m[i][j].fri > 0)Drawpng(rend, img_army_friend[2], x, y, OSIZE, OSIZE);
		else Drawpng(rend, img_army_enemy[2], x, y, OSIZE, OSIZE);
	}
	else if (m[i][j].army_num == 4) {
		if (m[i][j].fri > 0)Drawpng(rend, img_army_friend[3], x, y, OSIZE, OSIZE);
		else Drawpng(rend, img_army_enemy[3], x, y, OSIZE, OSIZE);
	}
	else if (m[i][j].army_num == 5) {
		if (m[i][j].fri > 0)Drawpng(rend, img_army_friend[4], x, y, OSIZE, OSIZE);
		else Drawpng(rend, img_army_enemy[4], x, y, OSIZE, OSIZE);
	}
	else if (m[i][j].army_num == 6) {
		if (m[i][j].fri > 0)Drawpng(rend, img_army_friend[5], x, y, OSIZE, OSIZE);
		else Drawpng(rend, img_army_enemy[5], x, y, OSIZE, OSIZE);
	}
	else if (m[i][j].army_num == 7) {
		if (m[i][j].fri > 0)Drawpng(rend, img_army_friend[6], x, y, OSIZE, OSIZE);
		else Drawpng(rend, img_army_enemy[6], x, y, OSIZE, OSIZE);
	}
	else if (m[i][j].army_num == 8) {
		if (m[i][j].fri > 0)Drawpng(rend, img_army_friend[7], x, y, OSIZE, OSIZE);
		else Drawpng(rend, img_army_enemy[7], x, y, OSIZE, OSIZE);
	}
	else if (m[i][j].army_num == 9) {
		if (m[i][j].fri > 0)Drawpng(rend, img_army_friend[8], x, y, OSIZE, OSIZE);
		else Drawpng(rend, img_army_enemy[8], x, y, OSIZE, OSIZE);
	}
	else if (m[i][j].army_num == 10) {
		if (m[i][j].fri > 0)Drawpng(rend, img_army_friend[9], x, y, OSIZE, OSIZE);
		else Drawpng(rend, img_army_enemy[9], x, y, OSIZE, OSIZE);
	}
	else return;
}
void putunitimage(int i, int j, int x, int y, vector<vector<Draw_map>>& m, SDL_Renderer* rend, int size) {
	if (m[i][j].build_num == 1) Drawpng(rend, img_build[0], x, y, size, size);
	else if (m[i][j].build_num == 2) Drawpng(rend, img_build[2], x, y, size, size);
	else if (m[i][j].build_num == 3) Drawpng(rend, img_build[5], x, y, size, size);
	else if (m[i][j].build_num == 4) Drawpng(rend, img_build[8], x, y, size, size);
	else if (m[i][j].build_num == 5) Drawpng(rend, img_build[10], x, y, size, size);
	else if (m[i][j].build_num == 6) Drawpng(rend, img_build[11], x, y, size, size);
	else if (m[i][j].build_num == 7) Drawpng(rend, img_build[14], x, y, size, size);
	else if (m[i][j].build_num == 8) Drawpng(rend, img_build[17], x, y, size, size);
	else if (m[i][j].build_num == 9) Drawpng(rend, img_build[20], x, y, size, size);
	//if (m[i][j].build_num != 0) Drawpng(rend, img_Flag[(unit.类功能.fri - 1) * 9 + (unit.unit_num - 1)], sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (unit.坐标.y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE);
	if (m[i][j].army_num == 1) {
		if (m[i][j].fri == 1)Drawpng(rend, img_army_self[0], x, y, size, size);
		else Drawpng(rend, img_army_enemy[0], x, y, size, size);
	}
	else if (m[i][j].army_num == 2) {
		if (m[i][j].fri == 1)Drawpng(rend, img_army_self[1], x, y, size, size);
		else Drawpng(rend, img_army_enemy[1], x, y, size, size);
	}
	else if (m[i][j].army_num == 3) {
		if (m[i][j].fri == 1)Drawpng(rend, img_army_self[2], x, y, size, size);
		else Drawpng(rend, img_army_enemy[2], x, y, size, size);
	}
	else if (m[i][j].army_num == 4) {
		if (m[i][j].fri == 1)Drawpng(rend, img_army_self[3], x, y, size, size);
		else Drawpng(rend, img_army_enemy[3], x, y, size, size);
	}
	else if (m[i][j].army_num == 5) {
		if (m[i][j].fri == 1)Drawpng(rend, img_army_self[4], x, y, size, size);
		else Drawpng(rend, img_army_enemy[4], x, y, size, size);
	}
	else if (m[i][j].army_num == 6) {
		if (m[i][j].fri == 1)Drawpng(rend, img_army_self[5], x, y, size, size);
		else Drawpng(rend, img_army_enemy[5], x, y, size, size);
	}
	else if (m[i][j].army_num == 7) {
		if (m[i][j].fri == 1)Drawpng(rend, img_army_self[6], x, y, size, size);
		else Drawpng(rend, img_army_enemy[6], x, y, size, size);
	}
	else if (m[i][j].army_num == 8) {
		if (m[i][j].fri == 1)Drawpng(rend, img_army_self[7], x, y, size, size);
		else Drawpng(rend, img_army_enemy[7], x, y, size, size);
	}
	else if (m[i][j].army_num == 9) {
		if (m[i][j].fri == 1)Drawpng(rend, img_army_self[8], x, y, size, size);
		else Drawpng(rend, img_army_enemy[8], x, y, size, size);
	}
	else if (m[i][j].army_num == 10) {
		if (m[i][j].fri == 1)Drawpng(rend, img_army_self[9], x, y, size, size);
		else Drawpng(rend, img_army_enemy[9], x, y, size, size);
	}
	else return;
}
//SDL绘制png图片
void Drawpng(SDL_Renderer* rend, SDL_Texture* tex, int x, int y, int w, int h, int alpha) {
	if (!rend || !tex) {
		//SDL_Log("failed:%s", SDL_GetError());
		return;
	}
	SDL_Rect rect = { x,y,w,h };
	if (alpha >= 0) {
		SDL_SetTextureAlphaMod(tex, alpha);
		SDL_RenderCopy(rend, tex, nullptr, &rect);
		SDL_SetTextureAlphaMod(tex, 255);
	}
	else SDL_RenderCopy(rend, tex, nullptr, &rect);
}
void Drawpng(SDL_Renderer* rend, SDL_Texture* tex, SDL_Rect rect, int alpha) {
	if (!rend || !tex) return;
	SDL_SetTextureAlphaMod(tex, alpha);
	SDL_RenderCopy(rend, tex, nullptr, &rect);
	SDL_SetTextureAlphaMod(tex, 255);
}
void Drawpng(SDL_Renderer* rend, SDL_Texture* tex, SDL_Rect rect) {
	if (!rend || !tex) {
		//SDL_Log("failed:%s", SDL_GetError());
		return;
	}
	SDL_RenderCopy(rend, tex, nullptr, &rect);
}
void Drawpng(SDL_Renderer* rend, SDL_Texture* tex, SDL_Rect rect, SDL_Rect rectt) {
	if (!rend || !tex) {
		//SDL_Log("failed:%s", SDL_GetError());
		return;
	}
	SDL_RenderCopy(rend, tex, &rect, &rectt);
}
//easyx颜色枚举转换SDL_Color
SDL_Color easyxTosdl(COLORREF color) {
	SDL_Color sdlc;
	sdlc.r = GetRValue(color);
	sdlc.g = GetGValue(color);
	sdlc.b = GetBValue(color);
	sdlc.a = 255;
	return sdlc;
}
//绘制矩形
void Drawrect(SDL_Renderer* rend, int x, int y, int w, int h, COLORREF ec, bool boolean) {
	SDL_Color SDLc = easyxTosdl(ec);
	SDL_SetRenderDrawColor(rend, SDLc.r, SDLc.g, SDLc.b, SDLc.a);
	SDL_Rect rect = { x,y,w,h };
	if (boolean)SDL_RenderDrawRect(rend, &rect);
	else SDL_RenderFillRect(rend, &rect);
	SDL_SetRenderDrawColor(rend, 0, 0, 0, 0);
}
void Drawrect(SDL_Renderer* rend, int x, int y, int w, int h, SDL_Color sc, bool boolean) {
	SDL_SetRenderDrawColor(rend, sc.r, sc.g, sc.b, sc.a);
	SDL_Rect rect = { x,y,w,h };
	if (boolean)SDL_RenderDrawRect(rend, &rect);
	else SDL_RenderFillRect(rend, &rect);
	SDL_SetRenderDrawColor(rend, 0, 0, 0, 0);
}
void Drawrect(SDL_Renderer* rend, RBP start, RBP end, SDL_Color sc, bool boolean) {
	SDL_SetRenderDrawColor(rend, sc.r, sc.g, sc.b, sc.a);
	SDL_Rect rect = { start.x,start.y,end.x - start.x,end.y - start.y };
	if (boolean)SDL_RenderDrawRect(rend, &rect);
	else SDL_RenderFillRect(rend, &rect);
	SDL_SetRenderDrawColor(rend, 0, 0, 0, 0);
}
void Drawrect(SDL_Renderer* rend, int x, int y, int w, int h, Uint8 r, Uint8 g, Uint8 b, Uint8 a, bool boolean) {
	SDL_SetRenderDrawColor(rend, r, g, b, a);
	SDL_Rect rect = { x,y,w,h };
	if (boolean)SDL_RenderDrawRect(rend, &rect);
	else SDL_RenderFillRect(rend, &rect);
	SDL_SetRenderDrawColor(rend, 0, 0, 0, 0);
}
void Drawrect(SDL_Renderer* rend, SDL_Rect rect, SDL_Color sc, bool boolean) {
	SDL_SetRenderDrawColor(rend, sc.r, sc.g, sc.b, sc.a);
	if (boolean)SDL_RenderDrawRect(rend, &rect);
	else SDL_RenderFillRect(rend, &rect);
	SDL_SetRenderDrawColor(rend, 0, 0, 0, 0);
}
//初始化Font
void CreateTheFont(TTF_Font** font, int size) {
	*font = TTF_OpenFont("TTFs\\simsun.ttf", size);
	if (!*font) *font = TTF_OpenFont("TTFs\\SIMYOU.ttf", size);
	if (!*font) *font = TTF_OpenFont("TTFs\\STXINGKA.ttf", size);
	if (!*font) *font = TTF_OpenFont("TTFs\\ALGER.ttf", size);
	if (!*font) {
		SDL_Log("failed:%s", TTF_GetError());
		return;
	}
	TTF_SetFontStyle(*font, TTF_STYLE_NORMAL);
}
//渲染文字
void Drawprint(SDL_Renderer* rend, TTF_Font* font, string str, int x, int y, SDL_Color color) {
	SDL_Surface* surt = TTF_RenderUTF8_Blended(font, str.c_str(), color);
	if (!surt) {
		SDL_Log("failmsg:%s", SDL_GetError());
		return;
	}
	SDL_Texture* text = SDL_CreateTextureFromSurface(rend, surt);
	if (!text) {
		SDL_Log("failmsg:%s", SDL_GetError());
		SDL_FreeSurface(surt);
		return;
	}
	SDL_FreeSurface(surt);
	SDL_Rect rect = { x,y };
	SDL_QueryTexture(text, NULL, NULL, &rect.w, &rect.h);
	SDL_RenderCopy(rend, text, NULL, &rect);
	SDL_DestroyTexture(text);
}
void Drawprint(SDL_Renderer* rend, TTF_Font* font, string str, SDL_Rect rect, SDL_Color color) {
	SDL_Surface* surt = TTF_RenderUTF8_Blended(font, str.c_str(), color);
	if (!surt) {
		SDL_Log("failmsg:%s", SDL_GetError());
		return;
	}
	SDL_Texture* text = SDL_CreateTextureFromSurface(rend, surt);
	if (!text) {
		SDL_Log("failmsg:%s", SDL_GetError());
		SDL_FreeSurface(surt);
		return;
	}
	SDL_FreeSurface(surt);
	int w = 0, h = 0;
	SDL_QueryTexture(text, NULL, NULL, &w, &h);
	rect.x = rect.x + (rect.w - w) / 2;
	rect.y = rect.y + (rect.h - h) / 2;
	rect.w = w;
	rect.h = h;
	SDL_RenderCopy(rend, text, NULL, &rect);
	SDL_DestroyTexture(text);
}
void Drawprint(SDL_Renderer* rend, string str, int size, int x, int y, int r, int b, int g, bool br) {
	TTF_Font* font = TTF_OpenFont("TTFs\\STXINGKA.ttf", size);
	if (!font) font = TTF_OpenFont("TTFs\\SIMYOU.ttf", size);
	if (!font) font = TTF_OpenFont("TTFs\\simsun.ttf", size);
	if (!font) font = TTF_OpenFont("TTFs\\ALGER.ttf", size);
	if (!font) {
		SDL_Log("failed:%s", SDL_GetError());
		return;
	}
	SDL_Color sdlc = { r,b,g,255 };
	SDL_Surface* surt = TTF_RenderUTF8_Blended(font, str.c_str(), sdlc);
	if (!surt) {
		SDL_Log("failmsg:%s", SDL_GetError());
		TTF_CloseFont(font);
		return;
	}
	SDL_Texture* text = SDL_CreateTextureFromSurface(rend, surt);
	if (!text) {
		SDL_Log("failmsg:%s", SDL_GetError());
		SDL_FreeSurface(surt);
		TTF_CloseFont(font);
		return;
	}
	SDL_FreeSurface(surt);
	if (br)SDL_SetRenderDrawColor(rend, r, g, b, 255);
	SDL_Rect rect = { x,y };
	SDL_QueryTexture(text, NULL, NULL, &rect.w, &rect.h);
	SDL_RenderCopy(rend, text, NULL, &rect);
	SDL_DestroyTexture(text);
	TTF_CloseFont(font);
}
void Drawprints(SDL_Renderer* rend, vector<string> str, int size, int intervalx, int numx, int intervaly, int x, int y, int r, int b, int g) {
	SDL_SetRenderDrawColor(rend, r, g, b, 255);
	int cnt = 0;
	int cntt = 0;
	for (int i = 0; i < str.size(); ++i) {
		if (cnt == numx) {
			cnt = 0;
			cntt++;
		}
		Drawprint(rend, str[i], size, x + intervalx * cnt, y + intervaly * cntt, r, g, b, false);
		cnt++;
	}
}
void Drawprints(SDL_Renderer* rend, vector<string> str, int size, int intervalx, int intervaly, double numy, int x, int y, int r, int b, int g) {
	SDL_SetRenderDrawColor(rend, r, g, b, 255);
	int cnt = 0;
	int cntt = 0;
	for (int i = 0; i < str.size(); ++i) {
		if (cnt == numy) {
			cnt = 0;
			cntt++;
		}
		Drawprint(rend, str[i], size, x + intervalx * cntt, y + intervaly * cnt, r, g, b, false);
		cnt++;
	}
}
//绘制可控粗细线条
void Drawline(SDL_Renderer* rend, int size, RBP start, RBP end, SDL_Color color) {
	SDL_SetRenderDrawColor(rend, color.r, color.g, color.b, color.a);
	if (!rend) {
		SDL_SetRenderDrawColor(rend, 0, 0, 0, 0);
		return;
	}
	// 最小尺寸处理
	if (size <= 1) {
		SDL_RenderDrawLine(rend, start.x, start.y, end.x, end.y);
		SDL_SetRenderDrawColor(rend, 0, 0, 0, 0);
		return;
	}

	// 向量与长度
	double dx = (double)end.x - (double)start.x;
	double dy = (double)end.y - (double)start.y;
	double len = sqrt(dx * dx + dy * dy);

	// 零长度（起点==终点）用正方形/点填充
	if (len < 1e-6) {
		int half = size / 2;
		SDL_Rect r = { start.x - half, start.y - half, size, size };
		SDL_RenderFillRect(rend, &r);
		SDL_SetRenderDrawColor(rend, 0, 0, 0, 0);
		return;
	}

	// 计算单位法向（垂直于线段、长度为1）
	double nx = -dy / len;
	double ny = dx / len;

	// 对称偏移绘制多条平行线以模拟线宽
	int half = size / 2;
	for (int off = -half; off <= half; ++off) {
		double ox = nx * (double)off;
		double oy = ny * (double)off;
		int sx = (int)std::lround(start.x + ox);
		int sy = (int)std::lround(start.y + oy);
		int ex = (int)std::lround(end.x + ox);
		int ey = (int)std::lround(end.y + oy);
		SDL_RenderDrawLine(rend, sx, sy, ex, ey);
	}

	// 对于偶数宽度，可在外侧再补一条以更接近目标宽度
	if ((size % 2) == 0) {
		double ox = nx * (double)(half + 1);
		double oy = ny * (double)(half + 1);
		int sx = (int)std::lround(start.x + ox);
		int sy = (int)std::lround(start.y + oy);
		int ex = (int)std::lround(end.x + ox);
		int ey = (int)std::lround(end.y + oy);
		SDL_RenderDrawLine(rend, sx, sy, ex, ey);
	}

	SDL_SetRenderDrawColor(rend, 0, 0, 0, 0);
}
//绘制可控粗细矩形方框
void Drawrect_change(SDL_Renderer* rend, int size, int x, int y, int w, int h, SDL_Color color) {
	SDL_SetRenderDrawColor(rend, color.r, color.g, color.b, color.a);
	SDL_Rect rect = { x,y,w,h };
	for (int i = 0; i < size; ++i) {
		rect.x++;
		rect.y++;
		rect.w -= 2;
		rect.h -= 2;
		if (rect.w <= 0 || rect.h <= 0)return;
		SDL_RenderDrawRect(rend, &rect);
	}
	SDL_SetRenderDrawColor(rend, 0, 0, 0, 0);
}

void Drawrect(SDL_Renderer* rend, DRBP start, DRBP end, SDL_Color sc, bool boolean, bool booleant) {
	SDL_SetRenderDrawColor(rend, sc.r, sc.g, sc.b, sc.a);
	SDL_Rect rect = { start.x,start.y,end.x - start.x,end.y - start.y };
	if (booleant)SDL_RenderDrawRect(rend, &rect);
	else SDL_RenderFillRect(rend, &rect);
	SDL_SetRenderDrawColor(rend, 0, 0, 0, 0);
}
void Drawline(SDL_Renderer* rend, int size, DRBP start, DRBP end, SDL_Color color, bool boolean) {
	SDL_SetRenderDrawColor(rend, color.r, color.g, color.b, color.a);
	int count = size;
	double cx = start.x - end.x;
	double cy = start.y - end.y;
	double cl = sqrt(fabs(cx) * fabs(cx) + fabs(cy) * fabs(cy));
	double st = asin(cy / cl);
	SDL_RenderDrawLine(rend, start.x, start.y, end.x, end.y);
	count--;
	double tx = sin(st);
	double ty = cos(st);
	while (count > 0) {
		SDL_RenderDrawLine(rend, start.x + tx, start.y + ty, end.x + tx, end.y + ty);
		SDL_RenderDrawLine(rend, start.x - tx, start.y - ty, end.x - tx, end.y - ty);
		tx += sin(st);
		ty += cos(st);
		count -= 2;
	}
	SDL_SetRenderDrawColor(rend, 0, 0, 0, 0);
}
//绘制游戏功能选项
void printFUNCTIONmessage(SDL_Renderer* rend) {
	SDL_Rect rect = { 0,2.5 * OSIZE,3 * OSIZE,OSIZE / 2 };
	Drawpng(rend, img_15, rect);
	rect.w = OSIZE / 2;
	Drawpng(rend, FuncsButton[0], rect);
	rect.x += OSIZE / 2;
	Drawpng(rend, FuncsButton[2], rect);
}

bool equalRBPs(RBP rbp, SDL_Rect rect) {
	if (rbp.x > rect.x && rbp.y > rect.y && rbp.x < rect.x + rect.w && rbp.y < rect.y + rect.h)return true;
	return false;
}
void Drawprint_Quick(SDL_Renderer* rend, SDL_Texture* text, int x, int y) {
	SDL_Rect rect = { x,y };
	SDL_QueryTexture(text, NULL, NULL, &rect.w, &rect.h);
	if (SDL_RenderCopy(rend, text, NULL, &rect) != 0) {
		SDL_Log("failed:not print");
	}
}
void Drawprint_Quick(SDL_Renderer* rend, SDL_Texture* text, SDL_Rect rect) {
	int w = 0, h = 0;
	SDL_QueryTexture(text, NULL, NULL, &w, &h);
	rect.x = rect.x + (rect.w - w) / 2;
	rect.y = rect.y + (rect.h - h) / 2;
	rect.w = w, rect.h = h;
	if (SDL_RenderCopy(rend, text, NULL, &rect) != 0) {
		SDL_Log("failed:not print");
	}
}
void Drawprint_Quick(SDL_Renderer* rend, SDL_Texture* text, SDL_Rect rect, int alpha) {//居中
	int w = 0, h = 0;
	SDL_QueryTexture(text, NULL, NULL, &w, &h);
	rect.x = rect.x + (rect.w - w) / 2;
	rect.y = rect.y + (rect.h - h) / 2;
	rect.w = w, rect.h = h;
	SDL_SetTextureAlphaMod(text, alpha);
	SDL_RenderCopy(rend, text, nullptr, &rect);
	SDL_SetTextureAlphaMod(text, 255);
}
void Drawprint_Quick(SDL_Renderer* rend, SDL_Texture* text, SDL_Rect texrect, float value, bool top, int alpha) {
	SDL_Rect rect = {};
	int w = 0, h = 0;
	SDL_QueryTexture(text, NULL, NULL, &w, &h);
	if (top) {
		rect.x = texrect.x + (texrect.w - w) / 2;
		rect.w = texrect.w;
		rect.y = texrect.y + texrect.h * value;
		rect.h = texrect.h * (1 - value);
	}
	else {
		rect.x = texrect.x + (texrect.w - w) / 2;
		rect.w = texrect.w;
		rect.y = texrect.y;
		rect.h = texrect.h * value;
	}
	if (alpha != 255) {
		SDL_SetTextureAlphaMod(text, alpha);
		SDL_RenderCopy(rend, text, &rect, &rect);
		SDL_SetTextureAlphaMod(text, 255);
	}
	else SDL_RenderCopy(rend, text, &rect, &rect);
}
void SetTTFTexture(SDL_Renderer* rend, TTF_Font* font, SDL_Texture** text, string str) {
	SDL_Color sc = { 0,0,0,255 };
	SDL_Surface* surt = TTF_RenderUTF8_Blended(font, str.c_str(), sc);
	if (!surt) {
		SDL_Log("failmsg:%s", SDL_GetError());
		return;
	}
	*text = SDL_CreateTextureFromSurface(rend, surt);
	if (!*text) {
		SDL_Log("failmsg:%s", SDL_GetError());
		SDL_FreeSurface(surt);
		return;
	}
	SDL_FreeSurface(surt);
}
void SetTTFTexture(SDL_Renderer* rend, TTF_Font* font, SDL_Texture** text, string str, SDL_Color color) {
	SDL_Surface* surt = TTF_RenderUTF8_Blended(font, str.c_str(), color);
	if (!surt) {
		SDL_Log("failmsg:%s", SDL_GetError());
		return;
	}
	*text = SDL_CreateTextureFromSurface(rend, surt);
	if (!*text) {
		SDL_Log("failmsg:%s", SDL_GetError());
		SDL_FreeSurface(surt);
		return;
	}
	SDL_FreeSurface(surt);
}
void UpdateTTFTexture(TTF_Font* font, SDL_Texture** text, string str, SDL_Color color) {
	int w, h;
	SDL_QueryTexture(*text, nullptr, nullptr, &w, &h);
	{
		void* pixels = 0;;
		int pitch = 0;
		SDL_LockTexture(*text, nullptr, &pixels, &pitch);
		for (int y = 0; y < h; y++) {
			Uint32* row = (Uint32*)((Uint8*)pixels + y * pitch);
			memset(row, 0, w * 4);
		}
		SDL_UnlockTexture(*text);
	}
	if (str.empty())return;
	SDL_Surface* surf = TTF_RenderUTF8_Blended(font, str.c_str(), color);
	if (surf) {
		Uint32 format;
		SDL_QueryTexture(*text, &format, nullptr, nullptr, nullptr);
		SDL_Surface* tmpSurf = SDL_CreateRGBSurfaceWithFormat(0, surf->w, surf->h, SDL_BITSPERPIXEL(format), format);
		if (tmpSurf)
		{
			SDL_BlitSurface(surf, nullptr, tmpSurf, nullptr);
			SDL_Rect updateRect = { 0,0,tmpSurf->w,tmpSurf->h };
			SDL_UpdateTexture(*text, &updateRect, tmpSurf->pixels, tmpSurf->pitch);
			SDL_FreeSurface(tmpSurf);
		}
		SDL_FreeSurface(surf);
	}
}


HWND DrawWinFileController::GetSDLWindowHandle(SDL_Window* win) {
	SDL_SysWMinfo info;
	SDL_VERSION(&info.version);
	if (SDL_GetWindowWMInfo(win, &info)) return info.info.win.window;
	return NULL;
}
HWND DrawWinFileController::GetSdlHwnd(SDL_Window* win) {
	SDL_SysWMinfo info;
	SDL_VERSION(&info.version);
	if (!SDL_GetWindowWMInfo(win, &info)) return nullptr;
	return info.info.win.window;
}
string DrawWinFileController::DrawWindowsFileController(HWND ownerWnd, const wchar_t* filter)
{
	wchar_t buf[MAX_PATH] = { 0 };
	OPENFILENAMEW ofn = { 0 };

	ofn.lStructSize = sizeof(OPENFILENAMEW);
	ofn.hwndOwner = ownerWnd;
	ofn.lpstrFile = buf;
	ofn.nMaxFile = MAX_PATH;
	ofn.lpstrFilter = filter;
	ofn.nFilterIndex = 1;
	ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;

	// 弹出文件选择框
	if (GetOpenFileNameW(&ofn))
	{
		return LTU(buf);
	}
	return "";
}
string DrawWinFileController::SelectFolder_Modern(SDL_Window* sdlWin, const wchar_t* title)
{
	HRESULT hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
	bool comInitOk = SUCCEEDED(hr);

	IFileOpenDialog* pFolderDlg = nullptr;
	IShellItem* pItem = nullptr;
	wchar_t* pPath = nullptr;
	std::string retPath;

	hr = CoCreateInstance(CLSID_FileOpenDialog, NULL, CLSCTX_INPROC_SERVER, IID_IFileOpenDialog, (void**)&pFolderDlg);
	if (SUCCEEDED(hr))
	{
		DWORD opts = 0;
		pFolderDlg->GetOptions(&opts);
		pFolderDlg->SetOptions(opts | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM);
		pFolderDlg->SetTitle(title);

		HWND hWnd = GetSdlHwnd(sdlWin);
		hr = pFolderDlg->Show(hWnd);

		if (SUCCEEDED(hr))
		{
			hr = pFolderDlg->GetResult(&pItem);
			if (SUCCEEDED(hr))
			{
				hr = pItem->GetDisplayName(SIGDN_FILESYSPATH, &pPath);
				if (SUCCEEDED(hr))
				{
					retPath = LTU(pPath);
				}
			}
		}
	}
	// 倒序释放，先字符串、再IShellItem、再对话框
	if (pPath) CoTaskMemFree(pPath);
	if (pItem) pItem->Release();
	if (pFolderDlg) pFolderDlg->Release();
	// 初始化和卸载成对
	if (comInitOk) CoUninitialize();

	return retPath;
}

void LOGIC_CANVAS::setCanvas(SDL_Renderer* rend, int w, int h) {
	canvas = SDL_CreateTexture(
		rend,
		SDL_PIXELFORMAT_RGBA8888,
		SDL_TEXTUREACCESS_TARGET,  // 关键：可以当渲染目标
		w, h
	);
	SDL_SetTextureBlendMode(canvas, SDL_BLENDMODE_BLEND);
}
//把渲染目标设为画布
void LOGIC_CANVAS::SetRenderTargetToCanvas(SDL_Renderer* rend, SDL_Color color) {
	SDL_SetRenderTarget(rend, canvas);
	SDL_SetRenderDrawColor(rend, color.r, color.g, color.b, color.a);
}
//渲染目标切回屏幕
void LOGIC_CANVAS::SetRenderTargetToRend(SDL_Renderer* rend) { SDL_SetRenderTarget(rend, NULL); }
// 把 canvas 等比缩放渲染到当前窗口，不拉伸、不变形
void LOGIC_CANVAS::render_scaled_keep_ratio(SDL_Renderer* rend) {
	int win_w, win_h;
	SDL_GetRendererOutputSize(rend, &win_w, &win_h);

	int logic_w, logic_h;
	SDL_QueryTexture(canvas, NULL, NULL, &logic_w, &logic_h);
	// 计算等比缩放后的宽高
	float scale_w = (float)win_w / logic_w;
	float scale_h = (float)win_h / logic_h;
	float scale = scale_w < scale_h ? scale_w : scale_h;

	int draw_w = (int)(logic_w * scale);
	int draw_h = (int)(logic_h * scale);

	// 居中
	int x = (win_w - draw_w) / 2;
	int y = (win_h - draw_h) / 2;

	SDL_Rect dst = { x, y, draw_w, draw_h };
	SDL_RenderCopy(rend, canvas, NULL, &dst);
}
SDL_Texture* LOGIC_CANVAS::returnCanvas() { return canvas; }
void LOGIC_CANVAS::DesRes() { if (canvas)SDL_DestroyTexture(canvas); }

StaticLock& StaticLock::GetLock() {
	static StaticLock lock;
	return lock;
}

Mix_Chunk* PLAY_SOUND::LoadSound(const std::string& wavPath) {
	Mix_Chunk* sound = Mix_LoadWAV(wavPath.c_str());
	if (!sound)
	{
		std::cout << "音效加载失败 " << wavPath << " ：" << Mix_GetError() << std::endl;
		return nullptr;
	}
	// 设置该音效音量 0~128，128最大
	Mix_VolumeChunk(sound, 96);
	return sound;
}

void PLAY_SOUND::playbgm() {
	LARGE_INTEGER startCount, endCount, F;
	QueryPerformanceFrequency(&F);
	QueryPerformanceCounter(&startCount);
	QueryPerformanceCounter(&endCount);
	while (!PlayBGMStatus.is_break && !sets.returnQuitGameState()) {
		if (!PlayBGMStatus.first && !bgm) {
			PlayBGMStatus.first = true;
			while (!bgm && !getMusics.getFileNames().empty() && !sets.returnQuitGameState()) bgm = Mix_LoadMUS(getMusics.getAntoneFilename().c_str());
			Mix_PlayMusic(bgm, 1);
		}
		if (SetStatus.changed) {
			SetStatus.changed = false;
			if (SetStatus.stop_bgm) {
				if (bgm) {
					Mix_FreeMusic(bgm);
					bgm = NULL;
				}
			}
			else {
				while (!bgm && !getMusics.getFileNames().empty() && !sets.returnQuitGameState()) bgm = Mix_LoadMUS(getMusics.getAntoneFilename().c_str());
				Mix_PlayMusic(bgm, 1);
			}
		}
		if (SetStatus.stop_bgm)continue;
		if (PlayBGMStatus.changed) {
			PlayBGMStatus.changed = false;
			if (PlayBGMStatus.menu) {
				getMusics.setGFMmsg(sets.returnsetmsg().music_path, "", true);
				if (bgm) {
					Mix_FreeMusic(bgm);
					bgm = NULL;
				}
				while (!bgm && !getMusics.getFileNames().empty() && !sets.returnQuitGameState()) bgm = Mix_LoadMUS(getMusics.getAntoneFilename().c_str());
				Mix_PlayMusic(bgm, 1);
				PlayBGMStatus.menu = false;
			}
			if (PlayBGMStatus.playing) {
				getMusics.setGFMmsg(sets.returnsetmsg().music_path, "", true);
				if (bgm) {
					Mix_FreeMusic(bgm);
					bgm = NULL;
				}
				while (!bgm && !getMusics.getFileNames().empty() && !sets.returnQuitGameState()) bgm = Mix_LoadMUS(getMusics.getAntoneFilename().c_str());
				Mix_PlayMusic(bgm, 1);
				PlayBGMStatus.playing = false;
			}
		}
		if (Mix_PlayingMusic() == 0) {
			QueryPerformanceCounter(&mendCount);
			if (bgm) {
				Mix_FreeMusic(bgm);
				bgm = NULL;
				mstartCount = mendCount;
			}
			if (!bgm && (mendCount.QuadPart - mstartCount.QuadPart) / mF.QuadPart > 20) {
				while (!bgm && !getMusics.getFileNames().empty() && !sets.returnQuitGameState()) bgm = Mix_LoadMUS(getMusics.getAntoneFilename().c_str());
				Mix_PlayMusic(bgm, 1);
				mstartCount = mendCount;
			}
		}
	}
}
bool PLAY_SOUND::InitPlay_Sound() {
	if (SDL_Init(SDL_INIT_AUDIO) < 0) {
		//SDL_Log("msg:", SDL_GetError());
		//这里给个画面提醒，以后再做一下重新初始化的操作
		return false;
	}
	// 初始化Mixer
	// 采样率44100, 默认格式, 2声道, 缓冲区2048
	if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 1024) < 0) {
		std::cerr << "Mixer初始化失败: " << Mix_GetError() << std::endl;
		return false;
	}
	QueryPerformanceFrequency(&mF);
	QueryPerformanceCounter(&mstartCount);
	filecontroller.Create_Directory(sets.returnsetmsg().music_path);
	getMusics.setGFMmsg(sets.returnsetmsg().music_path, "", true);
	// 分配8个音效通道（同时播放8个短音效）
	Mix_AllocateChannels(48);
	vector<string>strs = { "./GameSound/Click.wav",
		"./GameSound/ClickFeedback.wav",
		"./GameSound/GameBegin.wav",
		"./GameSound/Notify.wav",
		"./GameSound/NewCard.wav",
		"./GameSound/Win.wav" ,
		"./GameSound/Fail.wav",
		"./GameSound/OK1.wav",
		"./GameSound/OK2.wav",
		"./GameSound/Put.wav",
		"./GameSound/Clear.wav" ,
		"./GameSound/FindEnemy.wav",
		"./GameSound/Build.wav",
		"./GameSound/BuildingLose.wav",
		"./GameSound/Move.wav",
		"./GameSound/HorseMove.wav" ,
		"./GameSound/MechineMove.wav",
		"./GameSound/Attack.wav",
		"./GameSound/ArrowAttack.wav",
		"./GameSound/StrikeAttack.wav",
		"./GameSound/ThrowStone.wav" ,
		"./GameSound/Scream1.wav",
		"./GameSound/Scream2.wav",
		"./GameSound/Scream3.wav",
		"./GameSound/MechineLose.wav",
		"./GameSound/ClickFail.wav" };
	for (string str : strs) {
		Mix_Chunk* sound = LoadSound(UTG(str));
		if (!sound) return false;
		sounds.emplace_back(sound);
	}
	return true;
}
void PLAY_SOUND::PlayMusic() { PlayBGMStatus.audio_thread = thread(&PLAY_SOUND::playbgm, this); }
void PLAY_SOUND::playsound(int mask, int id) {
	if (sets.returnsetmsg().sound_open) return;
	/*1  点击       2  点击反馈   3  游戏开始   4  通知       5  新关卡
	  6  胜利       7  失败       8  完成1      9  完成2      10 放置
	  11 清除       12 发现敌人   13 建造建筑   14 建筑拆毁   15 移动
	  16 骑兵移动   17 器械移动   18 攻击       19 射箭       20 撞击
	  21 投石       22 尖叫1      23 尖叫2      24 尖叫3      25 器械损坏*/
	if(!testsound.sounds.empty()){
		for (int i = testsound.sounds.size() - 1; i >= 0; --i) {
			if (Mix_Playing(testsound.sounds[i].chunk) == 0) {
				testsound.nums[testsound.sounds[i].kind - 1]--;
				testsound.sounds.erase(testsound.sounds.begin() + i);
			}
		}
		if (testsound.nums[mask - 1] >= 3) {
			for (int i = 0; i < testsound.sounds.size(); ++i) {
				if (testsound.sounds[i].kind == mask && Mix_Playing(testsound.sounds[i].chunk)) {
					testsound.nums[testsound.sounds[i].kind - 1]--;
					Mix_HaltChannel(testsound.sounds[i].chunk);
					testsound.sounds.erase(testsound.sounds.begin() + i);
					break;
				}
			}
		}
	}
	int channel=Mix_PlayChannel(-1, sounds[mask - 1], 0);
	if (channel == -1) {
		Mix_HaltChannel(0);
		Mix_PlayChannel(0, sounds[mask - 1], 0);
		channel = 0;
	}
	TestSound::soundmsg sm = { mask,channel };
	testsound.sounds.emplace_back(sm); 
	testsound.nums[mask - 1]++;

	float baseVol = (id == 1) ? PLAYER_VOL : AI_VOL;
	if (id != 1)baseVol += static_cast<float>(rand()) / (RAND_MAX) * 0.2 * 2 - 0.2;
	int channelVol = (int)(baseVol * sets.returnsetmsg().soundValue * 128 / 100);

	Mix_Volume(channel, channelVol);
}

void PLAY_SOUND::setSetStatus_stop_bgm(bool changed) {
	SetStatus.stop_bgm = changed;
	SetStatus.changed = true;
}
void PLAY_SOUND::setSetStatus_stop_sound(bool changed) { Mix_HaltChannel(-1); }
void PLAY_SOUND::setPlayBGMStatus_menu() {
	PlayBGMStatus.menu = true;
	PlayBGMStatus.changed = true;
}
void PLAY_SOUND::setPlayBGMStatus_playing() {
	PlayBGMStatus.playing = true;
	PlayBGMStatus.changed = true;
}
void PLAY_SOUND::setValue_bgm(int num) { Mix_VolumeMusic(num); }
void PLAY_SOUND::setValue_sound(int num) { Mix_Volume(-1, num); }

void PLAY_SOUND::SetReadMusicPath(string str) { getMusics.setGFMmsg(str, ".mp3", true); }

string PLAY_SOUND::return_playingMusic() { return getMusics.getNowFilename(); }

void PLAY_SOUND::DestoryMusiceRes() {
	PlayBGMStatus.is_break = true;
	if (PlayBGMStatus.audio_thread.joinable()) PlayBGMStatus.audio_thread.join();
	for (int i = 0; i < sounds.size(); ++i)if (sounds[i])Mix_FreeChunk(sounds[i]);
	Mix_FreeMusic(bgm);
	Mix_CloseAudio();
}

//字符编码转换
string GBKtoU8(string str) {
	auto conv = UniConv::GetInstance();
	auto result = conv->ConvertEncodingFast(str, "GBK", "UTF-8");
	if (result.IsSuccess()) return result.GetValue();
	else return "";
}
string U8toGBK(string str) {
	auto conv = UniConv::GetInstance();
	auto result = conv->ConvertEncodingFast(str, "UTF-8", "GBK");
	if (result.IsSuccess()) return result.GetValue();
	else return "";
}
wstring GBKtoWCHARS(string str) {
	auto conv = UniConv::GetInstance();
	auto result = conv->ConvertEncodingFast(str, "GBK", "UTF-16LE");
	std::wstring wstr((wchar_t*)result.GetValue().data(), result.GetValue().size() / 2);
	if (result.IsSuccess()) return wstr;
	else return L"";
}
string WCHARStoGBK(wstring str) {
	auto conv = UniConv::GetInstance();
	auto result = conv->ConvertEncodingFast(std::string((char*)str.data(), str.size() * 2), "UTF-16LE", "GBK");
	if (result.IsSuccess()) return result.GetValue();
	else return "";
}
wstring U8toWCHARS(string str) {
	auto conv = UniConv::GetInstance();
	auto result = conv->ConvertEncodingFast(str, "UTF-8", "UTF-16LE");
	std::wstring wstr((wchar_t*)result.GetValue().data(), result.GetValue().size() / 2);
	if (result.IsSuccess()) return wstr;
	else return L"";
}
string WCHARStoU8(wstring str) {
	auto conv = UniConv::GetInstance();
	auto result = conv->ConvertEncodingFast(std::string((char*)str.data(), str.size() * 2), "UTF-16LE", "UTF-8");
	if (result.IsSuccess()) return result.GetValue();
	else return "";
}



bool TEXTEDITOR::isUtf8Start(uint8_t c) { return (c & 0xC0) != 0x80; }
//back退字符
void TEXTEDITOR::BackChars_utf8(string& strs) {
	if (strs.empty())return;
	for (int i = strs.size() - 1; i >= 0; --i) {
		uint8_t c = static_cast<uint8_t>(strs[i]);
		if (c >= 0x80 && c <= 0xBF)strs.pop_back();
		else if (c >= 0xC0 && c <= 0xDF || c >= 0xE0 && c <= 0xEF || c >= 0xF0 && c <= 0xF7) {
			strs.pop_back();
			break;
		}
		else {
			strs.pop_back();
			break;
		}
	}
}
void TEXTEDITOR::BackChars_gbk(string& strs) {
	if (strs.empty())return;
	if (strs.size() == 1) {
		strs.pop_back();
		return;
	}
	else {
		uint8_t c = static_cast<uint8_t>(strs[strs.size() - 2]);
		if (c >= 0x81 && c <= 0xFE) {
			strs.pop_back();
			strs.pop_back();
			return;
		}
		else {
			strs.pop_back();
			return;
		}
	}
}
//分割字符串
vector<string> TEXTEDITOR::CatStrings_utf8(const string& str, int value, int width) {
	vector<string> parts;
	if (str.empty() || value <= 0 || width <= 0) return parts;
	size_t maxChars = static_cast<size_t>(value / width);
	if (maxChars == 0) { parts.push_back(str); return parts; }
	size_t n = str.size();
	// 收集每个UTF-8字符的起始字节索引
	vector<int>sub = { 0 };
	vector<size_t> starts;
	int num = 0;
	starts.reserve(n / 2 + 1);
	for (size_t i = 0; i < n; ++i) {
		unsigned char c = static_cast<unsigned char>(str[i]);
		if (c >= 0xC0 && c <= 0xDF || c >= 0xE0 && c <= 0xEF || c >= 0xF0 && c <= 0xF7) num += 2;
		else if (!(c >= 0x80 && c <= 0xBF)) num++;
		if (num > maxChars * 2) {
			sub.push_back(i);
			num = num - maxChars * 2;
		}
	}
	sub.emplace_back(n);
	if (sub.size() == 1) {
		parts.push_back(str);
		return parts;
	}
	// 按 maxChars 个字符一组切分（最后一组到字符串末尾）
	for (int i = 0; i < sub.size() - 1; ++i) {
		parts.emplace_back(str.substr(sub[i], sub[i + 1]/* - 1*/ - sub[i]));
	}
	return parts;
}

void TEXTEDITOR::SetInputBegin(int num) {
	textedt.inputmod = num;
	if (num == 1) {
		textedt.Drawrect.x = 0;
		textedt.Drawrect.y = 10 * OSIZE - OSIZE / 4;
		textedt.Drawrect.w = 3 * OSIZE;
		textedt.Drawrect.h = OSIZE / 4;
	}
}
void TEXTEDITOR::AddChars(SDL_Renderer* rend, string str) {
	textedt.textstr += str;
	SetTTFTexture(rend, sets.returnfont_O5(), &textedt.text, textedt.textstr, { 255,255,255,255 });
}
void TEXTEDITOR::BackChar(SDL_Renderer* rend) {
	BackChars_utf8(textedt.textstr);
	if (!textedt.textstr.empty()) SetTTFTexture(rend, sets.returnfont_O5(), &textedt.text, textedt.textstr, { 255,255,255,255 });
	else SDL_DestroyTexture(textedt.text);
}
void TEXTEDITOR::PrintStr(SDL_Renderer* rend) {
	if (!textedt.text) {
		if (!textedt.textstr.empty()) SetTTFTexture(rend, sets.returnfont_O5(), &textedt.text, textedt.textstr, { 255,255,255,255 });
		else return;
	}
	if (textedt.inputmod == 1) {
		int w = 0;
		SDL_QueryTexture(textedt.text, NULL, NULL, &w, NULL);
		if (w > textedt.Drawrect.w) textedt.Drawrect.x = textedt.Drawrect.w - w;
		else textedt.Drawrect.x = 0;
		Drawprint_Quick(rend, textedt.text, textedt.Drawrect.x, textedt.Drawrect.y);
	}
}
string TEXTEDITOR::returnTextstr() { return textedt.textstr; }
//这里记得做一下释放
void TEXTEDITOR::ClearInput() {
	textedt.textstr = {};
	if (textedt.text)SDL_DestroyTexture(textedt.text);
}
void TEXTEDITOR::StopInput() {
	textedt.inputmod = 0;
	textedt.Drawrect = {};
}
//控制sdl窗口显示输入法
void TEXTEDITOR::OpenHint() { SDL_SetHint(SDL_HINT_IME_SHOW_UI, "1"); }
void TEXTEDITOR::SetHintRect(SDL_Rect rect) { SDL_SetTextInputRect(&rect); }
void TEXTEDITOR::OpenPrintIn() { SDL_StartTextInput(); }
void TEXTEDITOR::StopPrintIn() { SDL_StopTextInput(); }



void HINT_BAR::clear() {
	for (int i = 0; i < text.size(); ++i) if (text[i]) SDL_DestroyTexture(text[i]);
	text.clear();
	rect = {};
	have = false;
	end = start;
}
void HINT_BAR::set(SDL_Renderer* rend, string str) {
	if (!str.empty()) {
		vector<string>strs = {};
		strs = textedt.CatStrings_utf8(str, 4 * OSIZE, OSIZE / 4);
		for (string& str : strs) {
			if (str.empty())continue;
			SDL_Texture* tex = nullptr;
			SetTTFTexture(rend, sets.returnfont_O4(), &tex, str);
			text.emplace_back(tex);
		}
		if (!text.empty()) {
			have = true;
			QueryPerformanceCounter(&start);
			if (text.size() == 1) {
				SDL_QueryTexture(text[0], NULL, NULL, &rect.w, &rect.h);
				rect = { static_cast<int>(scx - (rect.w + OSIZE / 2)) / 2 ,(scy - (rect.h + OSIZE / 2)) / 2 ,rect.w + OSIZE / 2,rect.h + OSIZE / 2 };
			}
			else {
				int h = text.size() * OSIZE / 4 + OSIZE / 2;
				rect = { static_cast<int>(scx - 4.5 * OSIZE) / 2 ,(scy - h) / 2 ,static_cast<int>(4.5 * OSIZE),h };
			}
		}
	}
}
void HINT_BAR::draw(SDL_Renderer* rend) {
	if (have) {
		Drawpng(rend, img_9, rect);
		SDL_Rect rec = rect;
		rec.x += OSIZE / 4;
		rec.y += OSIZE / 4;
		rec.w -= OSIZE / 2;
		rec.h = OSIZE / 4;
		for (int i = 0; i < text.size(); ++i) {
			Drawpng(rend, text[i], rec);
			rec.y += rec.h;
		}
		QueryPerformanceCounter(&end);
		if ((end.QuadPart - start.QuadPart) / F.QuadPart > 2) { clear(); }
	}
}
bool HINT_BAR::test() { return have; }



void GET_FILE_MESSAGES::getDirectory(string dir) {
	for (const auto& entry : fs::directory_iterator(dir)) {
		if (entry.is_directory()/*//是否是文件夹*/&& filecontroller.TestDir_exist(GTU(dir + '/' + entry.path().filename().string()))) {
			string path = dir + '/' + GTU(entry.path().filename().string());
			if(filecontroller.TestDir_exist(path)) filenames.emplace_back(entry.path().filename().string());//含后缀
		}
	}
}
void GET_FILE_MESSAGES::setFileNames() { 
	for (int i = filenames.size() - 1; i >= 1; --i) { if (!sets.returnGameLocks().PassLocks[i - 1])filenames.erase(filenames.begin() + i); }
}
void GET_FILE_MESSAGES::getFileNames_andtail(string diretory) {
	for (const auto& entry : fs::directory_iterator(diretory)) {
		if (entry.is_regular_file()/*是否是文件*/ && filecontroller.TestFile_exist(GTU(diretory + '/' + entry.path().filename().string()))) {
			filenames.emplace_back(entry.path().filename().string());//含后缀
		}
	}
}
void GET_FILE_MESSAGES::getFileNames_notail(string diretory) {
	for (const auto& entry : fs::directory_iterator(diretory)) {
		if (entry.is_regular_file() && filecontroller.TestFile_exist(GTU(diretory + '/' + entry.path().filename().string()))) {
			filenames.emplace_back(entry.path().stem().string());//不含后缀
		}
	}
}
void GET_FILE_MESSAGES::getFileNames_testandtail(string diretory, string tail) {
	for (const auto& entry : fs::directory_iterator(diretory)) {
		if (entry.is_regular_file() && filecontroller.TestFile_exist(GTU(diretory + '/' + entry.path().filename().string()))) {
			auto ext = entry.path().extension().string();//仅后缀
			if (ext == tail) filenames.emplace_back(entry.path().filename().string());
		}
	}
}
void GET_FILE_MESSAGES::getFileNames_testnotail(string diretory, string tail) {
	for (const auto& entry : fs::directory_iterator(diretory)) {
		if (entry.is_regular_file() && filecontroller.TestFile_exist(GTU(diretory + '/' + entry.path().filename().string()))) {
			auto ext = entry.path().extension().string();//仅后缀
			if (ext == tail) filenames.emplace_back(entry.path().stem().string());
		}
	}
}
void GET_FILE_MESSAGES::testDirFormat(string& dir) {
	bool just = false;
	bool against = false;
	for (char c : dir) {
		if (c == '/') {
			just = true;
			break;
		}
		else if (c == '\\') {
			against = true;
			break;
		}
	}
	if (dir[dir.size() - 1] != '/' && dir[dir.size() - 1] != '\\') {
		if (just) {
			dir = dir + '/';
		}
		else if (against) {
			dir = dir + '\\';
		}
	}
}
void GET_FILE_MESSAGES::testCacheFormat(string& cache) {
	for (int i = cache.size() - 1; i >= 0; --i) {
		if (cache[i] == '.') {
			cache.pop_back();
			break;
		}
		cache.pop_back();
	}
}
GET_FILE_MESSAGES::GET_FILE_MESSAGES(string dir, string tail, bool get_tail) {
	filenames = {};
	dir = UTG(dir);
	if (get_tail) {
		if (tail.empty())getFileNames_andtail(dir);
		else getFileNames_testandtail(dir, tail);
	}
	else {
		if (tail.empty())getFileNames_notail(dir);
		else getFileNames_testnotail(dir, tail);
	}
	haveTail = get_tail;
	diretory = dir;
	testDirFormat(diretory);
	cachename = "";
}

void GET_FILE_MESSAGES::setGFMmsg(string dir, string tail, bool get_tail) {
	filenames.clear();
	dir = UTG(dir);
	if (get_tail) {
		if (tail.empty())getFileNames_andtail(dir);
		else getFileNames_testandtail(dir, tail);
	}
	else {
		if (tail.empty())getFileNames_notail(dir);
		else getFileNames_testnotail(dir, tail);
	}
	haveTail = get_tail;
	diretory = dir;
	testDirFormat(diretory);
	cachename = "";
}
void GET_FILE_MESSAGES::setGDMmsg(string dir) {
	dir = UTG(dir);
	filenames = {};
	getDirectory(dir);
	diretory = dir;
	testDirFormat(diretory);
	cachename = "";
}

vector<string> GET_FILE_MESSAGES::getFileNames() { return filenames; }
vector<string> GET_FILE_MESSAGES::getFilesPath() {
	vector<string>filepaths = {};
	for (string str : filenames) {
		string strt = diretory + str;
		filepaths.emplace_back((strt));
	}
	return filepaths;
}
string GET_FILE_MESSAGES::getAntoneFilename() {
	if (filenames.empty())return {};
	srand((unsigned int)time(NULL));
	cachename = (filenames[rand() % filenames.size()]);
	string str = (diretory + cachename);
	if (haveTail)testCacheFormat(cachename);
	return (str);
}
string GET_FILE_MESSAGES::getNowFilename() { return (cachename); }

void GET_FILE_MESSAGES::Clearmsg() {
	filenames = {};
	diretory = {};
	cachename = {};
	haveTail = false;
}


void SDL_Putpng::LoadPNG(SDL_Renderer* rend) {
	if (!rend)return;
	img_RegardTo = IMG_LoadTexture(rend, "MenuPhotoRes/Talls/RegardTo.png");
	img_Operation = IMG_LoadTexture(rend, "MenuPhotoRes/Talls/Operation.png");
	img_UI = IMG_LoadTexture(rend, "MenuPhotoRes/Talls/UI.png");
	img_Block = IMG_LoadTexture(rend, "MenuPhotoRes/Talls/Block.png");
	img_Resource = IMG_LoadTexture(rend, "MenuPhotoRes/Talls/Resource.png");
	img_Building = IMG_LoadTexture(rend, "MenuPhotoRes/Talls/Building.png");
	img_Unit = IMG_LoadTexture(rend, "MenuPhotoRes/Talls/Unit.png");
	img_Ruler = IMG_LoadTexture(rend, "MenuPhotoRes/Talls/Ruler.png");
	img_LightBK = IMG_LoadTexture(rend, "MenuPhotoRes/BackGround_Light.png");
	FuncsButton[0] = IMG_LoadTexture(rend, "MenuPhotoRes/FuncButtons/GameContinue.png");
	FuncsButton[1] = IMG_LoadTexture(rend, "MenuPhotoRes/FuncButtons/GameContinue_Light.png");
	FuncsButton[2] = IMG_LoadTexture(rend, "MenuPhotoRes/FuncButtons/Option.png");
	FuncsButton[3] = IMG_LoadTexture(rend, "MenuPhotoRes/FuncButtons/Option_Light.png");
	FuncsButton[4] = IMG_LoadTexture(rend, "MenuPhotoRes/FuncButtons/Drawmsg.png");
	FuncsButton[5] = IMG_LoadTexture(rend, "MenuPhotoRes/FuncButtons/Drawmsg_Light.png");
	FuncsButton[6] = IMG_LoadTexture(rend, "MenuPhotoRes/FuncButtons/Save.png");
	FuncsButton[7] = IMG_LoadTexture(rend, "MenuPhotoRes/FuncButtons/Save_Light.png");
	FuncsButton[8] = IMG_LoadTexture(rend, "MenuPhotoRes/FuncButtons/Sets.png");
	FuncsButton[9] = IMG_LoadTexture(rend, "MenuPhotoRes/FuncButtons/Sets_Light.png");
	FuncsButton[10] = IMG_LoadTexture(rend, "MenuPhotoRes/FuncButtons/Quit.png");
	FuncsButton[11] = IMG_LoadTexture(rend, "MenuPhotoRes/FuncButtons/Quit_Light.png");
	FuncsButton[12] = IMG_LoadTexture(rend, "MenuPhotoRes/FuncButtons/ModChange.png");
	FuncsButton[13] = IMG_LoadTexture(rend, "MenuPhotoRes/FuncButtons/ModChange_Light.png");
	FuncsButton[14] = IMG_LoadTexture(rend, "MenuPhotoRes/FuncButtons/ModChange_Unuse.png");
	HighLight = IMG_LoadTexture(rend, "MenuPhotoRes/HighLight_BackGround.png");
	stopButton = IMG_LoadTexture(rend, "MenuPhotoRes/StopButton.png");
	img_main = IMG_LoadTexture(rend, "GamePhotoRes/d19ab95654b8a9b1e04eca215ff3de2.png");
	img_bk = IMG_LoadTexture(rend, "MenuPhotoRes/MenuNeeds/SumBK.png");
	img_choicebk1 = IMG_LoadTexture(rend, "MenuPhotoRes/MenuNeeds/MiniChoiseBK.png");
	img_choicebk2 = IMG_LoadTexture(rend, "MenuPhotoRes/MenuNeeds/MiniChoiseBK.png");
	img_choicebk3 = IMG_LoadTexture(rend, "MenuPhotoRes/MenuNeeds/MiniChoiseBK.png");
	img_gamename = IMG_LoadTexture(rend, "MenuPhotoRes/MenuNeeds/GameNamePrint.png");
	//加载界面交互图片
	menu = IMG_LoadTexture(rend, "MenuPhotoRes/BuildingMenu.png");
	img_6 = IMG_LoadTexture(rend, "MenuPhotoRes/BasicMessageBK.png");
	img_7 = IMG_LoadTexture(rend, "MenuPhotoRes/ABMessageBK.png");
	img_8 = IMG_LoadTexture(rend, "MenuPhotoRes/GameFuncCBK.png");
	img_9 = IMG_LoadTexture(rend, "MenuPhotoRes/BuildFuncCBK.png");
	img_10 = IMG_LoadTexture(rend, "MenuPhotoRes/BuildFuncCBK.png");
	img_15 = IMG_LoadTexture(rend, "MenuPhotoRes/BuildChoises/MenuUpBK.png");
	img_16 = IMG_LoadTexture(rend, "MenuPhotoRes/BuildChoises/MenuUpBK.png");
	RemindPhoto[0] = IMG_LoadTexture(rend, "MenuPhotoRes/MessageWins/MsgOpenButton.png");
	RemindPhoto[1] = IMG_LoadTexture(rend, "MenuPhotoRes/MessageWins/MsgCloseButton.png");
	RemindPhoto[2] = IMG_LoadTexture(rend, "MenuPhotoRes/MessageWins/LightMsgButton.png");
	RemindPhoto[3] = IMG_LoadTexture(rend, "MenuPhotoRes/MessageWins/LightMsgButtonDown.png");
	RemindPhoto[4] = IMG_LoadTexture(rend, "MenuPhotoRes/MessageWins/SelfTalkButton.png");
	RemindPhoto[5] = IMG_LoadTexture(rend, "MenuPhotoRes/MessageWins/SelfTalkButtonDown.png");
	RemindPhoto[6] = IMG_LoadTexture(rend, "MenuPhotoRes/MessageWins/MansTalkButton.png");
	RemindPhoto[7] = IMG_LoadTexture(rend, "MenuPhotoRes/MessageWins/MansTalkButtonDown.png");
	RemindPhoto[8] = IMG_LoadTexture(rend, "MenuPhotoRes/MessageWins/PrintNowMsgButton.png");
	RemindPhoto[9] = IMG_LoadTexture(rend, "MenuPhotoRes/MessageWins/PrintAllMsgButton.png");
	img_map[0] = IMG_LoadTexture(rend, "GamePhotoRes/Plain.png");
	img_map[1] = IMG_LoadTexture(rend, "GamePhotoRes/Forest.png");
	img_map[2] = IMG_LoadTexture(rend, "GamePhotoRes/Mountain.png");
	img_map[3] = IMG_LoadTexture(rend, "GamePhotoRes/Rain.png");
	img_map[4] = IMG_LoadTexture(rend, "GamePhotoRes/Desert.png");
	img_map[5] = IMG_LoadTexture(rend, "GamePhotoRes/Ocean.png");

	img_Mountain[0] = IMG_LoadTexture(rend, "GamePhotoRes/MountainBlend_RiverLeftTop.png");
	img_Mountain[1] = IMG_LoadTexture(rend, "GamePhotoRes/MountainBlend_RiverTop.png");
	img_Mountain[2] = IMG_LoadTexture(rend, "GamePhotoRes/MountainBlend_RiverRightTop.png");
	img_Mountain[3] = IMG_LoadTexture(rend, "GamePhotoRes/MountainBlend_RiverRight.png");
	img_Mountain[4] = IMG_LoadTexture(rend, "GamePhotoRes/MountainBlend_RiverRightDown.png");
	img_Mountain[5] = IMG_LoadTexture(rend, "GamePhotoRes/MountainBlend_RiverDown.png");
	img_Mountain[6] = IMG_LoadTexture(rend, "GamePhotoRes/MountainBlend_RiverLeftDown.png");
	img_Mountain[7] = IMG_LoadTexture(rend, "GamePhotoRes/MountainBlend_RiverLeft.png");
	img_Mountain[8] = IMG_LoadTexture(rend, "GamePhotoRes/Mountain_D.png");

	img_Bridge[0] = IMG_LoadTexture(rend, "GamePhotoRes/BridgeRes/Bridge_LeftTop.png");
	img_Bridge[1] = IMG_LoadTexture(rend, "GamePhotoRes/BridgeRes/Bridge_Top.png");
	img_Bridge[2] = IMG_LoadTexture(rend, "GamePhotoRes/BridgeRes/Bridge_RightTop.png");
	img_Bridge[3] = IMG_LoadTexture(rend, "GamePhotoRes/BridgeRes/Bridge_Right.png");
	img_Bridge[4] = IMG_LoadTexture(rend, "GamePhotoRes/BridgeRes/Bridge_RightDown.png");
	img_Bridge[5] = IMG_LoadTexture(rend, "GamePhotoRes/BridgeRes/Bridge_Down.png");
	img_Bridge[6] = IMG_LoadTexture(rend, "GamePhotoRes/BridgeRes/Bridge_LeftDown.png");
	img_Bridge[7] = IMG_LoadTexture(rend, "GamePhotoRes/BridgeRes/Bridge_Left.png");

	img_BlackCompensation[0] = IMG_LoadTexture(rend, "GamePhotoRes/EMCompensation/Plain_LT.png");
	img_BlackCompensation[1] = IMG_LoadTexture(rend, "GamePhotoRes/EMCompensation/Plain_LD.png");
	img_BlackCompensation[2] = IMG_LoadTexture(rend, "GamePhotoRes/EMCompensation/Plain_RT.png");
	img_BlackCompensation[3] = IMG_LoadTexture(rend, "GamePhotoRes/EMCompensation/Plain_RD.png");
	img_BlackCompensation[4] = IMG_LoadTexture(rend, "GamePhotoRes/EMCompensation/Desert_LT.png");
	img_BlackCompensation[5] = IMG_LoadTexture(rend, "GamePhotoRes/EMCompensation/Desert_LD.png");
	img_BlackCompensation[6] = IMG_LoadTexture(rend, "GamePhotoRes/EMCompensation/Desert_RT.png");
	img_BlackCompensation[7] = IMG_LoadTexture(rend, "GamePhotoRes/EMCompensation/Desert_RD.png");
	img_BlackCompensation[8] = IMG_LoadTexture(rend, "GamePhotoRes/EMCompensation/Ocean_LT.png");
	img_BlackCompensation[9] = IMG_LoadTexture(rend, "GamePhotoRes/EMCompensation/Ocean_LD.png");
	img_BlackCompensation[10] = IMG_LoadTexture(rend, "GamePhotoRes/EMCompensation/Ocean_RT.png");
	img_BlackCompensation[11] = IMG_LoadTexture(rend, "GamePhotoRes/EMCompensation/Ocean_RD.png");

	img_Rivers[0] = IMG_LoadTexture(rend, "GamePhotoRes/RainRes/R_Button.png");
	img_Rivers[1] = IMG_LoadTexture(rend, "GamePhotoRes/RainRes/R_Top.png");
	img_Rivers[2] = IMG_LoadTexture(rend, "GamePhotoRes/RainRes/R_Left.png");
	img_Rivers[3] = IMG_LoadTexture(rend, "GamePhotoRes/RainRes/R_Down.png");
	img_Rivers[4] = IMG_LoadTexture(rend, "GamePhotoRes/RainRes/R_Right.png");
	img_Rivers[5] = IMG_LoadTexture(rend, "GamePhotoRes/RainRes/R_LeftTop.png");
	img_Rivers[6] = IMG_LoadTexture(rend, "GamePhotoRes/RainRes/R_LeftDown.png");
	img_Rivers[7] = IMG_LoadTexture(rend, "GamePhotoRes/RainRes/R_RightTop.png");
	img_Rivers[8] = IMG_LoadTexture(rend, "GamePhotoRes/RainRes/R_RightDown.png");
	img_Rivers[9] = IMG_LoadTexture(rend, "GamePhotoRes/RainRes/R_LeftTopcp.png");
	img_Rivers[10] = IMG_LoadTexture(rend, "GamePhotoRes/RainRes/R_LeftDowncp.png");
	img_Rivers[11] = IMG_LoadTexture(rend, "GamePhotoRes/RainRes/R_RightTopcp.png");
	img_Rivers[12] = IMG_LoadTexture(rend, "GamePhotoRes/RainRes/R_RightDowncp.png");
	img_Rivers[13] = IMG_LoadTexture(rend, "GamePhotoRes/RainRes/R_Tail.png");

	img_Flag[0] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Green_MainCity.png");
	img_Flag[1] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Green_CiviHouse.png");
	img_Flag[2] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Green_FarmLand.png");
	img_Flag[3] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Green_WoodHouse.png");
	img_Flag[4] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Green_StoneHouse.png");
	img_Flag[5] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Green_FishHouse.png");
	img_Flag[6] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Green_Arsenal.png");
	img_Flag[7] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Green_Barracks.png");
	img_Flag[8] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Green_WatchTower.png");

	img_Flag[9] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Red_MainCity.png");
	img_Flag[10] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Red_CiviHouse.png");
	img_Flag[11] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Red_FarmLand.png");
	img_Flag[12] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Red_WoodHouse.png");
	img_Flag[13] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Red_StoneHouse.png");
	img_Flag[14] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Red_FishHouse.png");
	img_Flag[15] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Red_Arsenal.png");
	img_Flag[16] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Red_Barracks.png");
	img_Flag[17] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Red_WatchTower.png");

	img_Flag[18] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Yellow_MainCity.png");
	img_Flag[19] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Yellow_CiviHouse.png");
	img_Flag[20] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Yellow_FarmLand.png");
	img_Flag[21] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Yellow_WoodHouse.png");
	img_Flag[22] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Yellow_StoneHouse.png");
	img_Flag[23] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Yellow_FishHouse.png");
	img_Flag[24] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Yellow_Arsenal.png");
	img_Flag[25] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Yellow_Barracks.png");
	img_Flag[26] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Yellow_WatchTower.png");

	img_Flag[27] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/DGreen_MainCity.png");
	img_Flag[28] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/DGreen_CiviHouse.png");
	img_Flag[29] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/DGreen_FarmLand.png");
	img_Flag[30] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/DGreen_WoodHouse.png");
	img_Flag[31] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/DGreen_StoneHouse.png");
	img_Flag[32] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/DGreen_FishHouse.png");
	img_Flag[33] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/DGreen_Arsenal.png");
	img_Flag[34] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/DGreen_Barracks.png");
	img_Flag[35] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/DGreen_WatchTower.png");

	img_Flag[36] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Cyan_MainCity.png");
	img_Flag[37] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Cyan_CiviHouse.png");
	img_Flag[38] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Cyan_FarmLand.png");
	img_Flag[39] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Cyan_WoodHouse.png");
	img_Flag[40] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Cyan_StoneHouse.png");
	img_Flag[41] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Cyan_FishHouse.png");
	img_Flag[42] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Cyan_Arsenal.png");
	img_Flag[43] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Cyan_Barracks.png");
	img_Flag[44] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Cyan_WatchTower.png");

	img_Flag[45] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Blue_MainCity.png");
	img_Flag[46] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Blue_CiviHouse.png");
	img_Flag[47] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Blue_FarmLand.png");
	img_Flag[48] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Blue_WoodHouse.png");
	img_Flag[49] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Blue_StoneHouse.png");
	img_Flag[50] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Blue_FishHouse.png");
	img_Flag[51] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Blue_Arsenal.png");
	img_Flag[52] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Blue_Barracks.png");
	img_Flag[53] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Blue_WatchTower.png");

	img_Flag[54] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Purple_MainCity.png");
	img_Flag[55] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Purple_CiviHouse.png");
	img_Flag[56] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Purple_FarmLand.png");
	img_Flag[57] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Purple_WoodHouse.png");
	img_Flag[58] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Purple_StoneHouse.png");
	img_Flag[59] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Purple_FishHouse.png");
	img_Flag[60] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Purple_Arsenal.png");
	img_Flag[61] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Purple_Barracks.png");
	img_Flag[62] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Purple_WatchTower.png");

	img_Flag[63] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Pink_MainCity.png");
	img_Flag[64] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Pink_CiviHouse.png");
	img_Flag[65] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Pink_FarmLand.png");
	img_Flag[66] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Pink_WoodHouse.png");
	img_Flag[67] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Pink_StoneHouse.png");
	img_Flag[68] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Pink_FishHouse.png");
	img_Flag[69] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Pink_Arsenal.png");
	img_Flag[70] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Pink_Barracks.png");
	img_Flag[71] = IMG_LoadTexture(rend, "GamePhotoRes/FlagRes/Pink_WatchTower.png");
	//加载建筑图片
	img_build[0] = IMG_LoadTexture(rend, "GamePhotoRes/BuildRes/MainCity.png");
	img_build[1] = IMG_LoadTexture(rend, "GamePhotoRes/BuildRes/CiviHouse1.png");
	img_build[2] = IMG_LoadTexture(rend, "GamePhotoRes/BuildRes/CiviHouse2.png");
	img_build[3] = IMG_LoadTexture(rend, "GamePhotoRes/BuildRes/CiviHouse3.png");
	img_build[4] = IMG_LoadTexture(rend, "GamePhotoRes/BuildRes/FarmLand1.png");
	img_build[5] = IMG_LoadTexture(rend, "GamePhotoRes/BuildRes/FarmLand2.png");
	img_build[6] = IMG_LoadTexture(rend, "GamePhotoRes/BuildRes/FarmLand3.png");
	img_build[7] = IMG_LoadTexture(rend, "GamePhotoRes/BuildRes/WoodHouse1.png");
	img_build[8] = IMG_LoadTexture(rend, "GamePhotoRes/BuildRes/WoodHouse2.png");
	img_build[9] = IMG_LoadTexture(rend, "GamePhotoRes/BuildRes/WoodHouse3.png");
	img_build[10] = IMG_LoadTexture(rend, "GamePhotoRes/BuildRes/StoneHouse.png");
	img_build[11] = IMG_LoadTexture(rend, "GamePhotoRes/BuildRes/FishHouse.png");
	img_build[12] = IMG_LoadTexture(rend, "GamePhotoRes/BuildRes/Barracks1.png");
	img_build[13] = IMG_LoadTexture(rend, "GamePhotoRes/BuildRes/Barracks2.png");
	img_build[14] = IMG_LoadTexture(rend, "GamePhotoRes/BuildRes/Barracks3.png");
	img_build[15] = IMG_LoadTexture(rend, "GamePhotoRes/BuildRes/Arsenal1.png");
	img_build[16] = IMG_LoadTexture(rend, "GamePhotoRes/BuildRes/Arsenal2.png");
	img_build[17] = IMG_LoadTexture(rend, "GamePhotoRes/BuildRes/Arsenal3.png");
	img_build[18] = IMG_LoadTexture(rend, "GamePhotoRes/BuildRes/WatchTower1.png");
	img_build[19] = IMG_LoadTexture(rend, "GamePhotoRes/BuildRes/WatchTower2.png");
	img_build[20] = IMG_LoadTexture(rend, "GamePhotoRes/BuildRes/WatchTower3.png");
	img_build[21] = IMG_LoadTexture(rend, "GamePhotoRes/BuildRes/Work.png");
	//加载建造限制范围图片
	Restri[0] = IMG_LoadTexture(rend, "MenuPhotoRes/BuildingEnds/EndTop.png");
	Restri[1] = IMG_LoadTexture(rend, "MenuPhotoRes/BuildingEnds/EndLeft.png");
	Restri[2] = IMG_LoadTexture(rend, "MenuPhotoRes/BuildingEnds/EndDown.png");
	Restri[3] = IMG_LoadTexture(rend, "MenuPhotoRes/BuildingEnds/EndRight.png");
	//加载界面交互图片
	img_1 = IMG_LoadTexture(rend, "MenuPhotoRes/LightMask.png");
	img_3 = IMG_LoadTexture(rend, "MenuPhotoRes/BuildChoiseStateY.png");
	img_4 = IMG_LoadTexture(rend, "MenuPhotoRes/BuildChoiseStateN.png");
	img_11 = IMG_LoadTexture(rend, "MenuPhotoRes/MapFog.png");
	img_13 = IMG_LoadTexture(rend, "MenuPhotoRes/StopMask.png");
	img_14 = IMG_LoadTexture(rend, "MenuPhotoRes/EnemyMask.png");
	//加载兵种图片
	img_army_self[0] = IMG_LoadTexture(rend, "GamePhotoRes/SelfUnitRes/m.png");
	img_army_self[1] = IMG_LoadTexture(rend, "GamePhotoRes/SelfUnitRes/s.png");
	img_army_self[2] = IMG_LoadTexture(rend, "GamePhotoRes/SelfUnitRes/q.png");
	img_army_self[3] = IMG_LoadTexture(rend, "GamePhotoRes/SelfUnitRes/g.png");
	img_army_self[4] = IMG_LoadTexture(rend, "GamePhotoRes/SelfUnitRes/e.png");
	img_army_self[5] = IMG_LoadTexture(rend, "GamePhotoRes/SelfUnitRes/z.png");
	img_army_self[6] = IMG_LoadTexture(rend, "GamePhotoRes/SelfUnitRes/t.png");
	img_army_self[7] = IMG_LoadTexture(rend, "GamePhotoRes/SelfUnitRes/c.png");
	img_army_self[8] = IMG_LoadTexture(rend, "GamePhotoRes/SelfUnitRes/mce.png");
	img_army_self[9] = IMG_LoadTexture(rend, "GamePhotoRes/SelfUnitRes/che.png");
	img_army_friend[0] = IMG_LoadTexture(rend, "GamePhotoRes/FriendUnitRes/fm.png");
	img_army_friend[1] = IMG_LoadTexture(rend, "GamePhotoRes/FriendUnitRes/fs.png");
	img_army_friend[2] = IMG_LoadTexture(rend, "GamePhotoRes/FriendUnitRes/fq.png");
	img_army_friend[3] = IMG_LoadTexture(rend, "GamePhotoRes/FriendUnitRes/fg.png");
	img_army_friend[4] = IMG_LoadTexture(rend, "GamePhotoRes/FriendUnitRes/fe.png");
	img_army_friend[5] = IMG_LoadTexture(rend, "GamePhotoRes/FriendUnitRes/fz.png");
	img_army_friend[6] = IMG_LoadTexture(rend, "GamePhotoRes/FriendUnitRes/ft.png");
	img_army_friend[7] = IMG_LoadTexture(rend, "GamePhotoRes/FriendUnitRes/fc.png");
	img_army_friend[8] = IMG_LoadTexture(rend, "GamePhotoRes/FriendUnitRes/fmce.png");
	img_army_friend[9] = IMG_LoadTexture(rend, "GamePhotoRes/FriendUnitRes/fche.png");
	img_army_enemy[0] = IMG_LoadTexture(rend, "GamePhotoRes/EnemyRes/em.png");
	img_army_enemy[1] = IMG_LoadTexture(rend, "GamePhotoRes/EnemyRes/es.png");
	img_army_enemy[2] = IMG_LoadTexture(rend, "GamePhotoRes/EnemyRes/eq.png");
	img_army_enemy[3] = IMG_LoadTexture(rend, "GamePhotoRes/EnemyRes/eg.png");
	img_army_enemy[4] = IMG_LoadTexture(rend, "GamePhotoRes/EnemyRes/ee.png");
	img_army_enemy[5] = IMG_LoadTexture(rend, "GamePhotoRes/EnemyRes/ez.png");
	img_army_enemy[6] = IMG_LoadTexture(rend, "GamePhotoRes/EnemyRes/et.png");
	img_army_enemy[7] = IMG_LoadTexture(rend, "GamePhotoRes/EnemyRes/ec.png");
	img_army_enemy[8] = IMG_LoadTexture(rend, "GamePhotoRes/EnemyRes/emce.png");
	img_army_enemy[9] = IMG_LoadTexture(rend, "GamePhotoRes/EnemyRes/eche.png");
	//加载单位状态图标
	img_armystate[0] = IMG_LoadTexture(rend, "GamePhotoRes/UnitStateRes/Attack.png");
	img_armystate[1] = IMG_LoadTexture(rend, "GamePhotoRes/UnitStateRes/Sleep.png");
	img_armystate[2] = IMG_LoadTexture(rend, "GamePhotoRes/UnitStateRes/BuildCity.png");
	img_armystate[3] = IMG_LoadTexture(rend, "GamePhotoRes/UnitStateRes/BuildHouse.png");
	img_armystate[4] = IMG_LoadTexture(rend, "GamePhotoRes/UnitStateRes/Contruction.png");
	img_armystate[5] = IMG_LoadTexture(rend, "GamePhotoRes/UnitStateRes/Dismiss.png");
	img_armystate[6] = IMG_LoadTexture(rend, "GamePhotoRes/UnitStateRes/FindPlace.png");
	img_armystate[7] = IMG_LoadTexture(rend, "GamePhotoRes/UnitStateRes/Garrison.png");
	img_armystate[8] = IMG_LoadTexture(rend, "GamePhotoRes/UnitStateRes/Gather.png");
	img_armystate[9] = IMG_LoadTexture(rend, "GamePhotoRes/UnitStateRes/GoAttack.png");
	img_armystate[10] = IMG_LoadTexture(rend, "GamePhotoRes/UnitStateRes/GoGather.png");
	img_armystate[11] = IMG_LoadTexture(rend, "GamePhotoRes/UnitStateRes/GoHome.png");
	img_armystate[12] = IMG_LoadTexture(rend, "GamePhotoRes/UnitStateRes/GoPlace.png");
	img_armystate[13] = IMG_LoadTexture(rend, "GamePhotoRes/UnitStateRes/GoService.png");
	img_armystate[14] = IMG_LoadTexture(rend, "GamePhotoRes/UnitStateRes/GoWork.png");
	img_armystate[15] = IMG_LoadTexture(rend, "GamePhotoRes/UnitStateRes/Meet.png");
	img_armystate[16] = IMG_LoadTexture(rend, "GamePhotoRes/UnitStateRes/Move.png");
	img_armystate[17] = IMG_LoadTexture(rend, "GamePhotoRes/UnitStateRes/MoveHouse.png");
	img_armystate[18] = IMG_LoadTexture(rend, "GamePhotoRes/UnitStateRes/Run.png");
	img_armystate[19] = IMG_LoadTexture(rend, "GamePhotoRes/UnitStateRes/Service.png");
	img_armystate[20] = IMG_LoadTexture(rend, "GamePhotoRes/UnitStateRes/SpyOn.png");
	img_armystate[21] = IMG_LoadTexture(rend, "GamePhotoRes/UnitStateRes/Stationed.png");
	img_armystate[22] = IMG_LoadTexture(rend, "GamePhotoRes/UnitStateRes/Work.png");
	//加载建筑状态图标
	img_buildstate[0] = IMG_LoadTexture(rend, "GamePhotoRes/BuildStateRes/Attack.png");
	img_buildstate[1] = IMG_LoadTexture(rend, "GamePhotoRes/BuildStateRes/Await.png");
	img_buildstate[2] = IMG_LoadTexture(rend, "GamePhotoRes/BuildStateRes/Building.png");
	img_buildstate[3] = IMG_LoadTexture(rend, "GamePhotoRes/BuildStateRes/DisBuild.png");
	img_buildstate[4] = IMG_LoadTexture(rend, "GamePhotoRes/BuildStateRes/Fix.png");
	img_buildstate[5] = IMG_LoadTexture(rend, "GamePhotoRes/BuildStateRes/PackUp.png");
	img_buildstate[6] = IMG_LoadTexture(rend, "GamePhotoRes/BuildStateRes/Production.png");
	img_buildstate[7] = IMG_LoadTexture(rend, "GamePhotoRes/BuildStateRes/Recruit.png");
	img_buildstate[8] = IMG_LoadTexture(rend, "GamePhotoRes/BuildStateRes/Upgarde.png");
	img_buildstate[9] = IMG_LoadTexture(rend, "GamePhotoRes/BuildStateRes/Wait.png");
	//加载按钮图片
	img_more_button[0] = IMG_LoadTexture(rend, "MenuPhotoRes/ButtonPhotos/ClickButtonFalse.png");
	img_more_button[1] = IMG_LoadTexture(rend, "MenuPhotoRes/ButtonPhotos/ClickButtonTrue.png");
	img_more_button[2] = IMG_LoadTexture(rend, "MenuPhotoRes/ButtonPhotos/ClickButtonUnused.png");
	img_more_button[3] = IMG_LoadTexture(rend, "MenuPhotoRes/ButtonPhotos/MoreValueButton_Only.png");
	img_more_button[4] = IMG_LoadTexture(rend, "MenuPhotoRes/ButtonPhotos/MoreValueButton_Light.png");
	img_more_button[5] = IMG_LoadTexture(rend, "MenuPhotoRes/ButtonPhotos/MoreValueButton_Unused.png");
	img_more_button[6] = IMG_LoadTexture(rend, "MenuPhotoRes/ButtonPhotos/SizeChangeButtonBK(X).png");
	img_more_button[7] = IMG_LoadTexture(rend, "MenuPhotoRes/ButtonPhotos/SizeChangeValue(X).png");
	img_more_button[8] = IMG_LoadTexture(rend, "MenuPhotoRes/ButtonPhotos/SizeChangeLittleButton(X).png");
	img_more_button[9] = IMG_LoadTexture(rend, "MenuPhotoRes/ButtonPhotos/SizeChangeLittleButtonDown(X).png");
	img_more_button[10] = IMG_LoadTexture(rend, "MenuPhotoRes/ButtonPhotos/AddButton.png");
	img_more_button[11] = IMG_LoadTexture(rend, "MenuPhotoRes/ButtonPhotos/StopButton.png");
	img_more_button[12] = IMG_LoadTexture(rend, "MenuPhotoRes/ButtonPhotos/DelButton.png");
	img_more_button[13] = IMG_LoadTexture(rend, "MenuPhotoRes/ButtonPhotos/ClickButton_1H2W.png");
	img_more_button[14] = IMG_LoadTexture(rend, "MenuPhotoRes/ButtonPhotos/ClickButton_1H2WDown.png");
	img_more_button[15] = IMG_LoadTexture(rend, "MenuPhotoRes/ButtonPhotos/MessageBackGroundButton.png");
	img_more_button[16] = IMG_LoadTexture(rend, "MenuPhotoRes/ButtonPhotos/MessageBackGroundButton_Light.png");
	img_more_button[17] = IMG_LoadTexture(rend, "MenuPhotoRes/ButtonPhotos/StopButton_Light.png");
	ChatbarFuncsButton[0] = IMG_LoadTexture(rend, "MenuPhotoRes/ChatBarFuncsButton/Attack.png");
	ChatbarFuncsButton[1] = IMG_LoadTexture(rend, "MenuPhotoRes/ChatBarFuncsButton/Attack_Light.png");
	ChatbarFuncsButton[2] = IMG_LoadTexture(rend, "MenuPhotoRes/ChatBarFuncsButton/Garrison.png");
	ChatbarFuncsButton[3] = IMG_LoadTexture(rend, "MenuPhotoRes/ChatBarFuncsButton/Garrison_Light.png");
	ChatbarFuncsButton[4] = IMG_LoadTexture(rend, "MenuPhotoRes/ChatBarFuncsButton/Mask.png");
	ChatbarFuncsButton[5] = IMG_LoadTexture(rend, "MenuPhotoRes/ChatBarFuncsButton/Mask_Light.png");
}
bool SDL_Putpng::ChargePNG() {
	if (!img_Operation) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_UI) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Block) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Resource) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Building) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Unit) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Ruler) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_RegardTo) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_LightBK) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!FuncsButton[0]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!FuncsButton[1]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!FuncsButton[2]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!FuncsButton[3]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!FuncsButton[4]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!FuncsButton[5]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!FuncsButton[6]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!FuncsButton[7]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!FuncsButton[8]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!FuncsButton[9]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!FuncsButton[10]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!FuncsButton[11]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!FuncsButton[12]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!FuncsButton[13]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!FuncsButton[14]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!HighLight) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!stopButton) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_main) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_bk) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_choicebk1) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_choicebk2) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_choicebk3) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_gamename) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!menu) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_6) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_7) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_8) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_9) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_10) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_15) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_16) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!RemindPhoto[0]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!RemindPhoto[1]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!RemindPhoto[2]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!RemindPhoto[3]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!RemindPhoto[4]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!RemindPhoto[5]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!RemindPhoto[6]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!RemindPhoto[7]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!RemindPhoto[8]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!RemindPhoto[9]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_map[0]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_map[1]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_map[2]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_map[3]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_map[4]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_map[5]) { SDL_Log("failed:%s", SDL_GetError()); return true; }

	if (!img_Mountain[0]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Mountain[1]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Mountain[2]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Mountain[3]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Mountain[4]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Mountain[5]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Mountain[6]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Mountain[7]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Mountain[8]) { SDL_Log("failed:%s", SDL_GetError()); return true; }

	if (!img_Bridge[0]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Bridge[1]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Bridge[2]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Bridge[3]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Bridge[4]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Bridge[5]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Bridge[6]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Bridge[7]) { SDL_Log("failed:%s", SDL_GetError()); return true; }

	if (!img_BlackCompensation[0]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_BlackCompensation[1]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_BlackCompensation[2]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_BlackCompensation[3]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_BlackCompensation[4]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_BlackCompensation[5]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_BlackCompensation[6]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_BlackCompensation[7]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_BlackCompensation[8]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_BlackCompensation[9]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_BlackCompensation[10]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_BlackCompensation[11]) { SDL_Log("failed:%s", SDL_GetError()); return true; }

	if (!img_Rivers[0]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Rivers[1]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Rivers[2]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Rivers[3]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Rivers[4]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Rivers[5]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Rivers[6]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Rivers[7]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Rivers[8]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Rivers[9]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Rivers[10]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Rivers[11]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Rivers[12]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_Rivers[13]) { SDL_Log("failed:%s", SDL_GetError()); return true; }

	for (int i = 0; i < 72; ++i) if (!img_Flag[i]) { SDL_Log("failed:%s", SDL_GetError()); return true; }

	if (!img_build[0]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_build[1]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_build[2]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_build[3]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_build[4]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_build[5]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_build[6]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_build[7]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_build[8]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_build[9]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_build[10]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_build[11]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_build[12]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_build[13]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_build[14]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_build[15]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_build[16]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_build[17]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_build[18]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_build[19]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_build[20]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_build[21]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!Restri[0]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!Restri[1]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!Restri[2]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!Restri[3]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_1) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_3) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_4) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_11) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_13) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_14) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_self[0]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_self[1]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_self[2]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_self[3]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_self[4]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_self[5]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_self[6]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_self[7]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_self[8]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_self[9]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_friend[0]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_friend[1]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_friend[2]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_friend[3]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_friend[4]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_friend[5]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_friend[6]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_friend[7]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_friend[8]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_friend[9]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_enemy[0]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_enemy[1]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_enemy[2]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_enemy[3]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_enemy[4]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_enemy[5]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_enemy[6]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_enemy[7]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_enemy[8]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_army_enemy[9]) { SDL_Log("failed:%s", SDL_GetError()); return true; }

	for (int i = 0; i < 23; ++i) { if (!img_armystate[i]) { SDL_Log("failed:%s", SDL_GetError()); return true; } }
	for (int i = 0; i < 10; ++i) { if (!img_buildstate[i]) { SDL_Log("failed:%s", SDL_GetError()); return true; } }

	if (!img_more_button[0]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_more_button[1]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_more_button[2]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_more_button[3]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_more_button[4]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_more_button[5]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_more_button[6]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_more_button[7]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_more_button[8]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_more_button[9]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_more_button[10]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_more_button[11]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_more_button[12]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_more_button[13]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_more_button[14]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_more_button[15]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_more_button[16]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!img_more_button[17]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!ChatbarFuncsButton[0]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!ChatbarFuncsButton[1]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!ChatbarFuncsButton[2]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!ChatbarFuncsButton[3]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!ChatbarFuncsButton[4]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	if (!ChatbarFuncsButton[5]) { SDL_Log("failed:%s", SDL_GetError()); return true; }
	return false;
}
void SDL_Putpng::DestoryPNG() {
	SDL_DestroyTexture(img_Operation);
	SDL_DestroyTexture(img_UI);
	SDL_DestroyTexture(img_Block);
	SDL_DestroyTexture(img_Resource);
	SDL_DestroyTexture(img_Building);
	SDL_DestroyTexture(img_Unit);
	SDL_DestroyTexture(img_Ruler);
	SDL_DestroyTexture(img_RegardTo);
	SDL_DestroyTexture(img_LightBK);
	SDL_DestroyTexture(FuncsButton[0]);
	SDL_DestroyTexture(FuncsButton[1]);
	SDL_DestroyTexture(FuncsButton[2]);
	SDL_DestroyTexture(FuncsButton[3]);
	SDL_DestroyTexture(FuncsButton[4]);
	SDL_DestroyTexture(FuncsButton[5]);
	SDL_DestroyTexture(FuncsButton[6]);
	SDL_DestroyTexture(FuncsButton[7]);
	SDL_DestroyTexture(FuncsButton[8]);
	SDL_DestroyTexture(FuncsButton[9]);
	SDL_DestroyTexture(FuncsButton[10]);
	SDL_DestroyTexture(FuncsButton[11]);
	SDL_DestroyTexture(FuncsButton[12]);
	SDL_DestroyTexture(FuncsButton[13]);
	SDL_DestroyTexture(FuncsButton[14]);
	SDL_DestroyTexture(HighLight);
	SDL_DestroyTexture(stopButton);
	SDL_DestroyTexture(img_main);
	SDL_DestroyTexture(img_bk);
	SDL_DestroyTexture(img_choicebk1);
	SDL_DestroyTexture(img_choicebk2);
	SDL_DestroyTexture(img_choicebk3);
	SDL_DestroyTexture(img_gamename);
	SDL_DestroyTexture(menu);
	SDL_DestroyTexture(img_6);
	SDL_DestroyTexture(img_7);
	SDL_DestroyTexture(img_8);
	SDL_DestroyTexture(img_9);
	SDL_DestroyTexture(img_10);
	SDL_DestroyTexture(img_15);
	SDL_DestroyTexture(img_16);
	SDL_DestroyTexture(RemindPhoto[0]);
	SDL_DestroyTexture(RemindPhoto[1]);
	SDL_DestroyTexture(RemindPhoto[2]);
	SDL_DestroyTexture(RemindPhoto[3]);
	SDL_DestroyTexture(RemindPhoto[4]);
	SDL_DestroyTexture(RemindPhoto[5]);
	SDL_DestroyTexture(RemindPhoto[6]);
	SDL_DestroyTexture(RemindPhoto[7]);
	SDL_DestroyTexture(RemindPhoto[8]);
	SDL_DestroyTexture(RemindPhoto[9]);
	SDL_DestroyTexture(img_map[0]);
	SDL_DestroyTexture(img_map[1]);
	SDL_DestroyTexture(img_map[2]);
	SDL_DestroyTexture(img_map[3]);
	SDL_DestroyTexture(img_map[4]);
	SDL_DestroyTexture(img_map[5]);
	SDL_DestroyTexture(img_Mountain[0]);
	SDL_DestroyTexture(img_Mountain[1]);
	SDL_DestroyTexture(img_Mountain[2]);
	SDL_DestroyTexture(img_Mountain[3]);
	SDL_DestroyTexture(img_Mountain[4]);
	SDL_DestroyTexture(img_Mountain[5]);
	SDL_DestroyTexture(img_Mountain[6]);
	SDL_DestroyTexture(img_Mountain[7]);
	SDL_DestroyTexture(img_Mountain[8]);

	SDL_DestroyTexture(img_Bridge[0]);
	SDL_DestroyTexture(img_Bridge[1]);
	SDL_DestroyTexture(img_Bridge[2]);
	SDL_DestroyTexture(img_Bridge[3]);
	SDL_DestroyTexture(img_Bridge[4]);
	SDL_DestroyTexture(img_Bridge[5]);
	SDL_DestroyTexture(img_Bridge[6]);
	SDL_DestroyTexture(img_Bridge[7]);

	SDL_DestroyTexture(img_BlackCompensation[0]);
	SDL_DestroyTexture(img_BlackCompensation[1]);
	SDL_DestroyTexture(img_BlackCompensation[2]);
	SDL_DestroyTexture(img_BlackCompensation[3]);
	SDL_DestroyTexture(img_BlackCompensation[4]);
	SDL_DestroyTexture(img_BlackCompensation[5]);
	SDL_DestroyTexture(img_BlackCompensation[6]);
	SDL_DestroyTexture(img_BlackCompensation[7]);
	SDL_DestroyTexture(img_BlackCompensation[8]);
	SDL_DestroyTexture(img_BlackCompensation[9]);
	SDL_DestroyTexture(img_BlackCompensation[10]);
	SDL_DestroyTexture(img_BlackCompensation[11]);

	SDL_DestroyTexture(img_Rivers[0]);
	SDL_DestroyTexture(img_Rivers[1]);
	SDL_DestroyTexture(img_Rivers[2]);
	SDL_DestroyTexture(img_Rivers[3]);
	SDL_DestroyTexture(img_Rivers[4]);
	SDL_DestroyTexture(img_Rivers[5]);
	SDL_DestroyTexture(img_Rivers[6]);
	SDL_DestroyTexture(img_Rivers[7]);
	SDL_DestroyTexture(img_Rivers[8]);
	SDL_DestroyTexture(img_Rivers[9]);
	SDL_DestroyTexture(img_Rivers[10]);
	SDL_DestroyTexture(img_Rivers[11]);
	SDL_DestroyTexture(img_Rivers[12]);
	SDL_DestroyTexture(img_Rivers[13]);

	for (int i = 0; i < 72; ++i) if (img_Flag[i]) SDL_DestroyTexture(img_Flag[i]);

	SDL_DestroyTexture(img_build[0]);
	SDL_DestroyTexture(img_build[1]);
	SDL_DestroyTexture(img_build[2]);
	SDL_DestroyTexture(img_build[3]);
	SDL_DestroyTexture(img_build[4]);
	SDL_DestroyTexture(img_build[5]);
	SDL_DestroyTexture(img_build[6]);
	SDL_DestroyTexture(img_build[7]);
	SDL_DestroyTexture(img_build[8]);
	SDL_DestroyTexture(img_build[9]);
	SDL_DestroyTexture(img_build[10]);
	SDL_DestroyTexture(img_build[11]);
	SDL_DestroyTexture(img_build[12]);
	SDL_DestroyTexture(img_build[13]);
	SDL_DestroyTexture(img_build[14]);
	SDL_DestroyTexture(img_build[15]);
	SDL_DestroyTexture(img_build[16]);
	SDL_DestroyTexture(img_build[17]);
	SDL_DestroyTexture(img_build[18]);
	SDL_DestroyTexture(img_build[19]);
	SDL_DestroyTexture(img_build[20]);
	SDL_DestroyTexture(img_build[21]);
	SDL_DestroyTexture(Restri[0]);
	SDL_DestroyTexture(Restri[1]);
	SDL_DestroyTexture(Restri[2]);
	SDL_DestroyTexture(Restri[3]);
	SDL_DestroyTexture(img_1);
	SDL_DestroyTexture(img_3);
	SDL_DestroyTexture(img_4);
	SDL_DestroyTexture(img_11);
	SDL_DestroyTexture(img_13);
	SDL_DestroyTexture(img_14);
	SDL_DestroyTexture(img_army_self[0]);
	SDL_DestroyTexture(img_army_self[1]);
	SDL_DestroyTexture(img_army_self[2]);
	SDL_DestroyTexture(img_army_self[3]);
	SDL_DestroyTexture(img_army_self[4]);
	SDL_DestroyTexture(img_army_self[5]);
	SDL_DestroyTexture(img_army_self[6]);
	SDL_DestroyTexture(img_army_self[7]);
	SDL_DestroyTexture(img_army_self[8]);
	SDL_DestroyTexture(img_army_self[9]);
	SDL_DestroyTexture(img_army_friend[0]);
	SDL_DestroyTexture(img_army_friend[1]);
	SDL_DestroyTexture(img_army_friend[2]);
	SDL_DestroyTexture(img_army_friend[3]);
	SDL_DestroyTexture(img_army_friend[4]);
	SDL_DestroyTexture(img_army_friend[5]);
	SDL_DestroyTexture(img_army_friend[6]);
	SDL_DestroyTexture(img_army_friend[7]);
	SDL_DestroyTexture(img_army_friend[8]);
	SDL_DestroyTexture(img_army_friend[9]);
	SDL_DestroyTexture(img_army_enemy[0]);
	SDL_DestroyTexture(img_army_enemy[1]);
	SDL_DestroyTexture(img_army_enemy[2]);
	SDL_DestroyTexture(img_army_enemy[3]);
	SDL_DestroyTexture(img_army_enemy[4]);
	SDL_DestroyTexture(img_army_enemy[5]);
	SDL_DestroyTexture(img_army_enemy[6]);
	SDL_DestroyTexture(img_army_enemy[7]);
	SDL_DestroyTexture(img_army_enemy[8]);
	SDL_DestroyTexture(img_army_enemy[9]);

	for (int i = 0; i < 23; ++i)if (img_armystate[i])SDL_DestroyTexture(img_armystate[i]);
	for (int i = 0; i < 10; ++i)if (img_buildstate[i])SDL_DestroyTexture(img_buildstate[i]);

	SDL_DestroyTexture(img_more_button[0]);
	SDL_DestroyTexture(img_more_button[1]);
	SDL_DestroyTexture(img_more_button[2]);
	SDL_DestroyTexture(img_more_button[3]);
	SDL_DestroyTexture(img_more_button[4]);
	SDL_DestroyTexture(img_more_button[5]);
	SDL_DestroyTexture(img_more_button[6]);
	SDL_DestroyTexture(img_more_button[7]);
	SDL_DestroyTexture(img_more_button[8]);
	SDL_DestroyTexture(img_more_button[9]);
	SDL_DestroyTexture(img_more_button[10]);
	SDL_DestroyTexture(img_more_button[11]);
	SDL_DestroyTexture(img_more_button[12]);
	SDL_DestroyTexture(img_more_button[13]);
	SDL_DestroyTexture(img_more_button[14]);
	SDL_DestroyTexture(img_more_button[15]);
	SDL_DestroyTexture(img_more_button[16]);
	SDL_DestroyTexture(img_more_button[17]);
	SDL_DestroyTexture(ChatbarFuncsButton[0]);
	SDL_DestroyTexture(ChatbarFuncsButton[1]);
	SDL_DestroyTexture(ChatbarFuncsButton[2]);
	SDL_DestroyTexture(ChatbarFuncsButton[3]);
	SDL_DestroyTexture(ChatbarFuncsButton[4]);
	SDL_DestroyTexture(ChatbarFuncsButton[5]);
}


void FPS::updateFPS(SDL_Renderer* rend, TTF_Font* font, int x, int y, SDL_Color color) {
	auto now = steady_clock::now();
	double timeOfmul = duration_cast<duration<double>>(now - lastTime).count();
	nowfps = (int)(1 / timeOfmul);
	lastTime = now;
	flashTime.push(timeOfmul);
	if (flashTime.size() > MAXOfflash)flashTime.pop();
	double newfps = 0.0;
	queue<double>smallft = flashTime;
	while (!smallft.empty()) {
		newfps += smallft.front();
		smallft.pop();
	}
	fps = flashTime.size() / newfps;
	Drawprint(rend, font, u8"FPS:" + to_string(fps), x, y, color);
}
int FPS::GetFPS() { return nowfps; }
void FPS::setstop_seconds(float sec) { stop_seconds = sec; }
float FPS::returnstop_seconds() { return stop_seconds; }
