#pragma once
#include<iostream>
#include<chrono>
#include<queue>
#include<string>
#include"全局链接器.h"
using namespace std;
using namespace chrono;

class FPS {
private:
	//帧率计算相关
	steady_clock::time_point lastTime = steady_clock::now();
	queue<double>flashTime;
	const int MAXOfflash = 50;
	int fps = 0.0;
	int nowfps = 0;
	float stop_seconds = 0.0;
public:
	void updateFPS(SDL_Renderer* rend, TTF_Font* font, int x, int y, SDL_Color color = { 0,0,0,255 });
	int GetFPS();

	void setstop_seconds(float sec);
	float returnstop_seconds();
};