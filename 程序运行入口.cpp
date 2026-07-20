#pragma once
#define SDL_MAIN_HANDLED
#undef main
#include"全局链接器.h"
#include"纹理加载器.h"
#include"游戏执行器.h"
#include"主页显示器.h"
using namespace std;

#include <shlwapi.h>
#pragma comment(lib, "shlwapi.lib")

string GetExeDir() {
	char buf[MAX_PATH] = { 0 };
	GetModuleFileNameA(NULL, buf, MAX_PATH); // 拿到exe全路径(xxx.exe)
	PathRemoveFileSpecA(buf); // 删掉exe文件名，只剩目录
	return std::string(buf);
}

//int main() {//Debug调试用
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine, int nCmdShwo) {//Release正式版用

	string exePath = GetExeDir();
	fs::current_path(exePath);

	SDL_version v;
	SDL_GetVersion(&v);
	QueryPerformanceFrequency(&F);
	QueryPerformanceCounter(&startCount);
	
	filecontroller.LoadSettings();
	if (sets.TestGameOpen()) {
		if (SDL_Init(SDL_INIT_VIDEO) < 0 || !(IMG_Init(IMG_INIT_PNG)) || TTF_Init() < 0) {
			SDL_Log("msg:", SDL_GetError());
			return 0;
		}
		SDL_Rect rect = { (scx - 4 * OSIZE) / 2, (scy - 2 * OSIZE) / 2,4 * OSIZE,2 * OSIZE };
		SDL_Window* winr = SDL_CreateWindow("Error", rect.x, rect.y, rect.w, rect.h, 0);
		SDL_Renderer* rendr = SDL_CreateRenderer(winr, -1, SDL_RENDERER_SOFTWARE);
		if (winr == nullptr || rendr == nullptr) return 0;
		SDL_SetRenderDrawBlendMode(rendr, SDL_BLENDMODE_BLEND);
		string str = "检测到您已经开启了一个游戏窗口进行游戏，请勿再次创建新窗口";
		vector<string>strs = textedt.CatStrings_utf8(str, 3 * OSIZE, OSIZE / 5);
		strs.emplace_back("若检测错误，请将");
		strs.emplace_back("./gamefiles/gamesettings/settings.sav");
		strs.emplace_back("删除再重试");
		strs.emplace_back("注意请勿同时运行多个exe程序");
		TTF_Font* font = nullptr;
		CreateTheFont(&font, OSIZE / 5);
		vector<SDL_Texture*>texts = {};
		for (string str : strs) {
			if (str.empty())continue;
			SDL_Texture* text = nullptr;
			SetTTFTexture(rendr, font, &text, str, { 255,255,255,255 });
			texts.emplace_back(text);
		}
		rect = { OSIZE / 5,OSIZE / 4,0,0 };
		{
			SDL_RenderClear(rendr);
			for (int i = 0; i < texts.size(); ++i) {
				SDL_QueryTexture(texts[i], NULL, NULL, &rect.w, &rect.h);
				Drawpng(rendr, texts[i], rect);
				rect.y += rect.h + 1;
			}
			SDL_RenderPresent(rendr);
		}
		SDL_Event event;
		while (1) {
			SDL_Delay(100);
			if (SDL_PollEvent(&event)) {
				if (event.type == SDL_QUIT) break;
				else if (event.type == SDL_KEYDOWN)break;
				else if (event.type == SDL_MOUSEBUTTONDOWN)break;
			}
		}
		return 0;
	}
	sets.SetGameOpen();
	filecontroller.SaveSettings();
	filecontroller.LoadGameLocks();

	textedt.OpenHint();
	SDL_SetHint(SDL_HINT_IME_SUPPORT_EXTENDED_TEXT, "1");

	//游戏窗口
	if (SDL_Init(SDL_INIT_VIDEO) < 0 || !(IMG_Init(IMG_INIT_PNG)) || TTF_Init() < 0) {
		SDL_Log("msg:", SDL_GetError());
		return 0;
	}
	SDL_Window* win = nullptr;
	if (sets.returnsetmsg().win_mod == 0) win = SDL_CreateWindow("Rise of Kingdom", 0, scy / 22, sets.returnsetmsg().winw, sets.returnsetmsg().winh, 
		sets.returnsetmsg().win_Flag ? SDL_WINDOW_BORDERLESS : sets.returnsetmsg().win_changed_size ? SDL_WINDOW_RESIZABLE : 0);//scx, scy, 0);//
	else if (sets.returnsetmsg().win_mod == 1)win = SDL_CreateWindow("Rise of Kingdom", 0, scy / 22, scx, scy, 0);
	else if (sets.returnsetmsg().win_mod == 2)win = SDL_CreateWindow("Rise of Kingdom", 0, scy / 22, scx / 10 * 9, scy / 10 * 9,
		sets.returnsetmsg().win_Flag ? SDL_WINDOW_BORDERLESS : sets.returnsetmsg().win_changed_size ? SDL_WINDOW_RESIZABLE : 0);
	else if (sets.returnsetmsg().win_mod == 3)win = SDL_CreateWindow("Rise of Kingdom", 0, scy / 22, scx / 2, scy / 2,
		sets.returnsetmsg().win_Flag ? SDL_WINDOW_BORDERLESS : sets.returnsetmsg().win_changed_size ? SDL_WINDOW_RESIZABLE : 0);
	if (win == NULL) {
		cout << SDL_GetError() << endl;
		return 0;
	}
	SDL_Renderer* rend;
	if (sets.returnsetmsg().GPUused) {
		if(sets.returnsetmsg().VSused)rend = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
		else rend = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);
	}
	else rend = SDL_CreateRenderer(win, -1, SDL_RENDERER_SOFTWARE);
	if (rend == NULL) {
		cout << SDL_GetError() << endl;
		return 0;
	}
	SDL_SetRenderDrawBlendMode(rend, SDL_BLENDMODE_BLEND);

	SDL_Putpng putpng;//加载图片资源
	putpng.LoadPNG(rend);
	if (putpng.ChargePNG()) {
		SDL_Log("failed:%s", SDL_GetError());
		//这里做一个资源加载错误窗口
		return 0;
	}
	if (!musicer.InitPlay_Sound())return 0;
	canvas.setCanvas(rend, scx, scy);

	filecontroller.setFile_Accessor();
	musicer.PlayMusic();

	sets.set_settings(&win, &rend);

	HomePrinting homeprint(rend);
	while (homeprint.printMAINmenu(win, rend) > 0) {
		if (sets.returnGamemsg().mode == 6) {
			MAP_EDITOR editorer(rend);
			editorer.Editorer(win, rend);
		}
		else GAMING gamecoming(win, rend);
	}
	//GAMING gamecoming(win, rend);

	sets.DelGameOpen();
	filecontroller.SaveSettings();
	filecontroller.SaveGameLocks();
	putpng.DestoryPNG();
	musicer.DestoryMusiceRes();
	sets.DestorySettingsRes();
	canvas.DesRes();
	SDL_DestroyRenderer(rend);
	SDL_DestroyWindow(win);
	SDL_Quit();

	return 0;
}