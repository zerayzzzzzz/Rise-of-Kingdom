#pragma once
#include"总包含.h"
#include"全局链接器.h"

class LOGIC_CANVAS {
private:
	SDL_Texture* canvas = nullptr;
public:
	// 创建一个纹理当画布
	void setCanvas(SDL_Renderer* rend, int w, int h);
	//把渲染目标设为画布
	void SetRenderTargetToCanvas(SDL_Renderer* rend, SDL_Color color = { 0,0,0,255 });
	//渲染目标切回屏幕
	void SetRenderTargetToRend(SDL_Renderer* rend);

	// 把 canvas 等比缩放渲染到当前窗口，不拉伸、不变形
	void render_scaled_keep_ratio(SDL_Renderer* rend);

	SDL_Texture* returnCanvas();

	void DesRes();
};

