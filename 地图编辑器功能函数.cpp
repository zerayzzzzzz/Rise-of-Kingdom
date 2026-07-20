#pragma once
#include"全局链接器.h"


void EDT_MENU::print_portion(SDL_Renderer* rend, SDL_Texture* tex, SDL_Rect texrect) {
	if (texrect.y + texrect.h<drawrect.y + OSIZE / 5 || texrect.y>drawrect.y + drawrect.h - OSIZE / 5)return;
	if (texrect.y < drawrect.y + OSIZE / 5) {
		int w = 0, h = 0;
		SDL_QueryTexture(tex, NULL, NULL, &w, &h);
		SDL_Rect rects = { 0,drawrect.y + OSIZE / 5 - texrect.y,w,h * (texrect.y + texrect.h - (drawrect.y + OSIZE / 5)) / texrect.h };
		SDL_Rect rectt = { texrect.x,drawrect.y + OSIZE / 5, texrect.w,texrect.y + texrect.h - (drawrect.y + OSIZE / 5) };
		Drawpng(rend, tex, rects, rectt);
	}
	else if (texrect.y + texrect.h > drawrect.y + drawrect.h - OSIZE / 5) {
		int w = 0, h = 0;
		SDL_QueryTexture(tex, NULL, NULL, &w, &h);
		SDL_Rect rects = { 0,0,w,h * ((drawrect.y + drawrect.h - OSIZE / 5) - texrect.y - 5) / texrect.h };
		SDL_Rect rectt = { texrect.x,texrect.y, texrect.w,(drawrect.y + drawrect.h - OSIZE / 5) - texrect.y - 5 };
		Drawpng(rend, tex, rects, rectt);
	}
	else Drawpng(rend, tex, texrect);
}
void EDT_MENU::setSlidingbar(int all) {
	slidingbar.setBKWinmsg({ drawrect.x + drawrect.w - OSIZE / 4,drawrect.y + OSIZE / 20,0 }, OSIZE / 5, (drawrect.h - OSIZE / 10), { 0,0,0,255 });
	slidingbar.setLWinmsg({ drawrect.x + drawrect.w - OSIZE / 4,drawrect.y + OSIZE / 20,0 }, OSIZE / 5, (drawrect.h - OSIZE / 10) * (drawrect.h - OSIZE / 5 * 2) / all, { 255,255,255,255 });
	slidingbar.sethave();
}
void EDT_MENU::Setmenu(SDL_Renderer* rend) {
	vector<string>strs = { u8"地图名称:",
		u8"作者:",
		u8"版本:",
		u8"注释:",
		u8"地图尺寸:(" + to_string(sets.returnMapmsg().MAPSIZEX) + u8"," + to_string(sets.returnMapmsg().MAPSIZEY) + u8")",
		u8"区块统计:",
		u8"有效面积:" };
	for (int i = 0; i < strs.size(); ++i) {
		content c = {};
		c.option = i + 1;
		c.strs.emplace_back(strs[i]);
		SDL_Texture* text = nullptr;
		SetTTFTexture(rend, sets.returnfont_O4(), &text, strs[i], { 0,0,0,255 });
		c.texts.emplace_back(text);
		texts.emplace_back(c);
	}
	SetButtonTexts(rend);
}
void EDT_MENU::SetButtonTexts(SDL_Renderer* rend) {
	vector<string>strs = {};
	{//选项按钮
		if (!mod_sec)strs = { u8"返回",u8"保存",u8"另存" };
		else strs = { u8"返回",u8"保存" };
		SDL_Rect rect = { drawrect.x + drawrect.w - OSIZE,drawrect.y + drawrect.h - OSIZE / 2 * strs.size(),OSIZE,OSIZE / 2 };
		for (int i = 0; i < strs.size(); ++i) {
			if (strs[i].empty())continue;
			buttonmsg bm = {};
			bm.func = 1;
			bm.option = i + 1;
			bm.rect = rect;
			bm.str = strs[i];
			rect.y += rect.h;
			SDL_Texture* text = nullptr;
			SetTTFTexture(rend, sets.returnfont_O3(), &text, strs[i], { 0,0,0,255 });
			bm.buttontext = text;
			buttons.emplace_back(bm);
		}
		strs = {};
	}
	{//初始资源额度
		for (int i = 0; i < 4; ++i) {
			buttonmsg bm = {};
			bm.func = 8;
			bm.option = i + 1;
			bm.value = 100;
			SDL_Texture* text = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &text, to_string(bm.value), { 0,0,0,255 });
			bm.buttontext = text;
			buttons.emplace_back(bm);
		}
	}
	{//胜利条件
		strs = { u8"发展:收集食物",u8"发展:收集木材",u8"发展:收集石材",u8"发展:收集贝壳",u8"发展人口:平民数量达",u8"发展基建:建筑数量达",
			u8"军事:占领地图区块超2/3",u8"军事:摧毁所有民居",u8"军事:摧毁所有建筑",u8"军事:防守回合" };
		for (int i = 0; i < strs.size(); ++i) {
			if (strs[i].empty())continue;
			buttonmsg bm = {};
			bm.func = 9;
			bm.option = i + 1;
			bm.str = strs[i];
			SDL_Texture* text = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i], { 0,0,0,255 });
			bm.buttontext = text;
			buttons.emplace_back(bm);
		}
		strs = {};
	}
	{//失败条件
		strs = { u8"任一资源项负增长且库存耗尽",u8"民居全部损毁或拆除(主城与民房)" };
		for (int i = 0; i < strs.size(); ++i) {
			if (strs[i].empty())continue;
			buttonmsg bm = {};
			bm.func = 10;
			bm.option = i + 1;
			bm.str = strs[i];
			SDL_Texture* text = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i], { 0,0,0,255 });
			bm.buttontext = text;
			buttons.emplace_back(bm);
		}
		strs = {};
	}
	{//发展设置
		strs = { u8"人机允许发展",u8"玩家允许发展" };
		for (int i = 0; i < strs.size(); ++i) {
			if (strs[i].empty())continue;
			buttonmsg bm = {};
			bm.func = 11;
			bm.option = i + 1;
			bm.str = strs[i];
			SDL_Texture* text = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i], { 0,0,0,255 });
			bm.buttontext = text;
			buttons.emplace_back(bm);
		}
		strs = {};
	}
}
void EDT_MENU::FlashTexts(SDL_Renderer* rend, vector<vector<string>>strs, int kind) {
	if (kind == 1) {
		if (texts.size() > strs.size()) {
			for (int i = texts.size() - 1; i >= 7; --i) {
				for (int n = 0; n < texts[i].texts.size(); ++n) if (texts[i].texts[n])SDL_DestroyTexture(texts[i].texts[n]);
				texts.pop_back();
			}
		}
		for (int i = 0; i < strs.size(); ++i) {
			if (strs[i].empty())continue;
			if (i == 7) {
				if (texts.size() == strs.size()) {
					texts[i].strs = strs[i];
					for (int n = 0; n < texts[i].texts.size(); ++n) if (texts[i].texts[n])SDL_DestroyTexture(texts[i].texts[n]);
					texts[i].texts.clear();
					for (int n = 0; n < texts[i].strs.size(); ++n) {
						if (texts[i].strs[n].empty())continue;
						SDL_Texture* text = nullptr;
						SetTTFTexture(rend, sets.returnfont_O4(), &text, texts[i].strs[n], { 0,0,0,255 });
						texts[i].texts.emplace_back(text);
					}
				}
				else {
					while (texts.size() + 1 > strs.size()) {
						for (int n = 0; n < texts[texts.size() - 1].texts.size(); ++n) if (texts[i].texts[n])SDL_DestroyTexture(texts[texts.size() - 1].texts[n]);
						texts.pop_back();
					}
					content c = {};
					c.option = i + 1;
					c.strs = strs[i];
					for (int n = 0; n < c.strs.size(); ++n) {
						if (c.strs[n].empty())continue;
						SDL_Texture* text = nullptr;
						SetTTFTexture(rend, sets.returnfont_O4(), &text, c.strs[n], { 0,0,0,255 });
						c.texts.emplace_back(text);
					}
					texts.emplace_back(c);
				}
			}
		}
	}
	else if (kind == 2) {
		if (texts.size() < 12) {
			for (int i = texts.size() - 1; i >= 7; --i) {
				for (int n = 0; n < texts[i].texts.size(); ++n) if (texts[i].texts[n])SDL_DestroyTexture(texts[i].texts[n]);
				texts.pop_back();
			}
			vector<vector<string>>strst = {
				{u8"初始资源额度:",u8"食物",u8"木材",u8"石材",u8"贝壳"},
				{u8"胜利条件:"},
				{u8"附加失败条件(不对人机作用):"},
				{u8"发展设置(建造与升级):"},
				{u8"玩家数据统计:"} };
			for (int i = 0; i < strst.size(); ++i) {
				content c = {};
				c.option = i + 8;
				c.strs = strst[i];
				for (int j = 0; j < strst[i].size(); ++j) {
					SDL_Texture* text = nullptr;
					SetTTFTexture(rend, sets.returnfont_O4(), &text, strst[i][j], { 0,0,0,255 });
					c.texts.emplace_back(text);
				}
				texts.emplace_back(c);
			}
			content c = {};
			c.option = 12;
			for (int i = 7; i < strs.size(); ++i) for (int j = 0; j < strs[i].size(); ++j) c.strs.emplace_back(strs[i][j]);
			for (int n = 0; n < c.strs.size(); ++n) {
				if (c.strs[n].empty())continue;
				SDL_Texture* text = nullptr;
				SetTTFTexture(rend, sets.returnfont_O4(), &text, c.strs[n], { 0,0,0,255 });
				c.texts.emplace_back(text);
			}
			texts.emplace_back(c);
		}
		else {
			if (texts.size() == 12) {
				texts[11].strs.clear();
				for (int i = 7; i < strs.size(); ++i) for (int j = 0; j < strs[i].size(); ++j) texts[11].strs.emplace_back(strs[i][j]);
				for (int n = 0; n < texts[11].texts.size(); ++n) if (texts[11].texts[n])SDL_DestroyTexture(texts[11].texts[n]);
				for (int n = 0; n < texts[11].strs.size(); ++n) {
					if (texts[11].strs[n].empty())continue;
					SDL_Texture* text = nullptr;
					SetTTFTexture(rend, sets.returnfont_O4(), &text, texts[11].strs[n], { 0,0,0,255 });
					texts[11].texts.emplace_back(text);
				}
			}
			else {
				for (int i = texts.size() - 1; i >= 7; --i) {
					for (int n = 0; n < texts[i].texts.size(); ++n) if (texts[i].texts[n])SDL_DestroyTexture(texts[i].texts[n]);
					texts.pop_back();
				}
				FlashTexts(rend, strs, kind);
			}
		}
	}
	for (int i = 0; i < strs.size(); ++i) {
		if (strs[i].empty())continue;
		if (i == 6) {
			for (int n = 0; n < texts[i].texts.size(); ++n) if (texts[i].texts[n])SDL_DestroyTexture(texts[i].texts[n]);
			texts[i].texts.clear();
			while (texts[i].strs.size() > 1)texts[i].strs.pop_back();
			texts[i].strs.emplace_back(strs[i][0]);
			for (int n = 0; n < texts[i].strs.size(); ++n) {
				if (texts[i].strs[n].empty())continue;
				SDL_Texture* text = nullptr;
				SetTTFTexture(rend, sets.returnfont_O4(), &text, texts[i].strs[n], { 0,0,0,255 });
				texts[i].texts.emplace_back(text);
			}
		}
		else if (i == 5) {
			for (int n = 0; n < texts[i].texts.size(); ++n) if (texts[i].texts[n])SDL_DestroyTexture(texts[i].texts[n]);
			texts[i].texts.clear();
			while (texts[i].strs.size() > 1)texts[i].strs.pop_back();
			for (string& str : strs[i])texts[i].strs.emplace_back(str);
			for (int n = 0; n < texts[i].strs.size(); ++n) {
				if (texts[i].strs[n].empty())continue;
				SDL_Texture* text = nullptr;
				SetTTFTexture(rend, sets.returnfont_O4(), &text, texts[i].strs[n], { 0,0,0,255 });
				texts[i].texts.emplace_back(text);
			}
		}
	}
}

//绘制游戏功能选项
void EDT_MENU::printFUNCTIONmessage(SDL_Renderer* rend) {
	SDL_Rect rect = { 0,2.5 * OSIZE,3 * OSIZE,OSIZE / 2 };
	Drawpng(rend, img_15, rect);
	rect.w = OSIZE / 2;
	if (highlightbuttons.msgSave) Drawpng(rend, FuncsButton[7], rect);
	else Drawpng(rend, FuncsButton[6], rect);
	rect.x += OSIZE / 2;
	if (highlightbuttons.Sets) Drawpng(rend, FuncsButton[9], rect);
	else Drawpng(rend, FuncsButton[8], rect);
	rect.x += OSIZE / 2;
	if (highlightbuttons.Quit) Drawpng(rend, FuncsButton[11], rect);
	else Drawpng(rend, FuncsButton[10], rect);
}

void EDT_MENU::Drawmenu(SDL_Renderer* rend) {
	Drawpng(rend, img_10, drawrect);
	int y = 0;
	SDL_Rect rect = { drawrect.x + OSIZE / 5,drawrect.y + OSIZE / 5,0,0 };
	if (slidingbar.returnhave()) y = rect.y = slidingbar.returnPrintPlace({ drawrect.x + OSIZE / 5,drawrect.y + OSIZE / 5,0 }, SlidH).y;
	else y = rect.y;
	for (int i = 0; i < 7; ++i) {
		bool ded = false;
		if (i == 0 || i == 1 || i == 2 || i == 3) texts[i].rect = { rect.x,rect.y,5 * OSIZE,static_cast<int>((OSIZE / 4 + 1) * texts[i].strs.size()) };
		for (int j = 0; j < texts[i].texts.size(); ++j) {
			if (rect.y + OSIZE / 4 <= drawrect.y + OSIZE / 5 || rect.y >= drawrect.y + drawrect.h - OSIZE / 5) {
				rect.y += OSIZE / 4 + 1;
				continue;
			}
			if ((i == 0 || i == 1 || i == 2 || i == 3) && j >= 1 && !ded) {
				SDL_Rect rects = { rect.x,rect.y,5 * OSIZE,(OSIZE / 4 + 2) * (texts[i].strs.size() - j) };
				if (rects.y<drawrect.y + OSIZE / 5 && rects.y + rects.h>drawrect.y + OSIZE / 5) {
					rects.h = rects.y + rects.h - (drawrect.y + OSIZE / 5);
					rects.y = drawrect.y + OSIZE / 5;
				}
				else if (rects.y<drawrect.y + drawrect.h - OSIZE / 5 && rects.y + rects.h>drawrect.y + drawrect.h - OSIZE / 5) {
					rects.h = drawrect.y + drawrect.h - OSIZE / 5 - rects.y;
				}
				Drawrect(rend, rects, { 0,0,0,255 }, false);
				ded = true;
			}
			SDL_QueryTexture(texts[i].texts[j], NULL, NULL, &rect.w, &rect.h);
			print_portion(rend, texts[i].texts[j], rect);
			rect.y += rect.h + 1;
		}
	}
	if (texts.size() == 8) {
		for (int j = 0; j < texts[7].texts.size(); ++j) {
			if (rect.y + OSIZE / 4 < drawrect.y + OSIZE / 5 || rect.y > drawrect.y + drawrect.h - OSIZE / 5) {
				rect.y += OSIZE / 4 + 1;
				continue;
			}
			SDL_QueryTexture(texts[7].texts[j], NULL, NULL, &rect.w, &rect.h);
			print_portion(rend, texts[7].texts[j], rect);
			rect.y += rect.h + 1;
		}
	}
	else {
		for (int i = 7; i < texts.size(); ++i) {
			for (int j = 0; j < texts[i].texts.size(); ++j) {
				SDL_QueryTexture(texts[i].texts[j], NULL, NULL, &rect.w, &rect.h);
				if (i + 1 == 8 && j > 0) {
					for (int n = 0; n < buttons.size(); ++n) {
						if (buttons[n].func == i + 1 && buttons[n].option == j) {
							buttons[n].rect = { rect.x + rect.w + OSIZE / 10,rect.y,2 * OSIZE,rect.h };
							if (rect.y + OSIZE / 4 >= drawrect.y + OSIZE / 5 || rect.y <= drawrect.y + drawrect.h - OSIZE / 5) {
								if (buttons[n].open || buttons[n].light)print_portion(rend, img_more_button[4], buttons[n].rect);
								else print_portion(rend, img_more_button[3], buttons[n].rect);
								SDL_Rect rect = buttons[n].rect;
								SDL_QueryTexture(buttons[n].buttontext, NULL, NULL, &rect.w, &rect.h);
								rect.x += (buttons[n].rect.w - rect.w) / 2;
								rect.y += (buttons[n].rect.h - rect.h) / 2;
								print_portion(rend, buttons[n].buttontext, rect);
							}
							break;
						}
					}
				}
				if (rect.y + OSIZE / 4 < drawrect.y + OSIZE / 5 || rect.y > drawrect.y + drawrect.h - OSIZE / 5) {
					rect.y += rect.h + 1;
					continue;
				}
				print_portion(rend, texts[i].texts[j], rect);
				if (j == 0)rect.y += rect.h + OSIZE / 20;
				else rect.y += rect.h + 1;
			}
			if (i + 1 == 9 || i + 1 == 10 || i + 1 == 11) {
				for (int n = 0; n < buttons.size(); ++n) {
					if (buttons[n].func == i + 1) {
						buttons[n].rect = { rect.x,rect.y,4 * OSIZE,rect.h };
						if (rect.y + OSIZE / 4 >= drawrect.y + OSIZE / 5 || rect.y <= drawrect.y + drawrect.h - OSIZE / 5) {
							if (buttons[n].open || buttons[n].light)print_portion(rend, img_more_button[4], buttons[n].rect);
							else print_portion(rend, img_more_button[3], buttons[n].rect);
							SDL_Rect rect = buttons[n].rect;
							SDL_QueryTexture(buttons[n].buttontext, NULL, NULL, &rect.w, &rect.h);
							rect.x += (buttons[n].rect.w - rect.w) / 2;
							rect.y += (buttons[n].rect.h - rect.h) / 2;
							print_portion(rend, buttons[n].buttontext, rect);
						}
						rect.y += rect.h + 1;
					}
				}
			}
			rect.y += OSIZE / 20;
		}
	}
	if (!slidingbar.returnhave()) { if (rect.y - y > drawrect.h - OSIZE / 5 * 2) { setSlidingbar(rect.y - y); SlidH = rect.y - y; } }
	else { if (SlidH != rect.y - y) { SlidH = rect.y - y; slidingbar.setLWinhigh((drawrect.h - OSIZE / 10) * (drawrect.h - OSIZE / 5 * 2) / SlidH); } }
	for (int i = 0; i < buttons.size(); ++i) {
		if (buttons[i].func == 1) {
			if (!slidingbar.returnhave()) {
				if (buttons[i].open || buttons[i].light)Drawpng(rend, img_more_button[4], buttons[i].rect);
				else Drawpng(rend, img_more_button[3], buttons[i].rect);
				Drawprint_Quick(rend, buttons[i].buttontext, buttons[i].rect);
			}
			else {
				SDL_Rect rec = buttons[i].rect;
				rec.x -= OSIZE / 4;
				if (buttons[i].open || buttons[i].light)Drawpng(rend, img_more_button[4], rec);
				else Drawpng(rend, img_more_button[3], rec);
				Drawprint_Quick(rend, buttons[i].buttontext, rec);
			}
		}
	}
	if (slidingbar.returnhave())slidingbar.DrawSlidingbar(rend);
}
void EDT_MENU::printASKmessage(SDL_Renderer* rend) {
	SDL_Event event;
	SDL_Rect rect = { (scx - 4 * OSIZE) / 2 ,(scy - 3 * OSIZE) / 2 ,4 * OSIZE,3 * OSIZE };
	SDL_Rect rectYes = { rect.x + OSIZE / 2,rect.y + OSIZE / 2 * 3,OSIZE,OSIZE / 4 * 3 };
	SDL_Rect rectNo = { rect.x + OSIZE / 2 * 5,rect.y + OSIZE / 2 * 3,OSIZE,OSIZE / 4 * 3 };
	bool y = false, n = false;
	while (1) {
		canvas.SetRenderTargetToCanvas(rend);
		if (SDL_PollEvent(&event)) {
			mouse_rbp = { event.button.x,event.button.y ,0 };
			sets.get_TrueRetio_rbp(mouse_rbp);
			if (event.type == SDL_MOUSEBUTTONDOWN) {
				if (event.button.button == 1) {
					if (equalRBPs(mouse_rbp, rectYes)) {
						musicer.playsound(1);
						sets.setGameLeave(true);
						break;
					}
					else if (equalRBPs(mouse_rbp, rectNo)) {
						musicer.playsound(1);
						break;
					}
				}
			}
			else if (event.type == SDL_MOUSEMOTION) {
				if (equalRBPs(mouse_rbp, rectYes)) y = true;
				else if (equalRBPs(mouse_rbp, rectNo)) n = true;
				else y = n = false;
			}
		}

		Drawpng(rend, img_9, rect);
		Drawprint(rend, sets.returnfont_O2(), u8"退出编辑", rect.x + rect.w / 2 - OSIZE, rect.y + OSIZE / 4, { 0,0,0,255 });
		Drawprint(rend, sets.returnfont_O5(), u8"退出前请确保数据已保存", rect.x + rect.w / 2 - OSIZE / 5 * 11 / 2, rect.y + OSIZE / 3 * 2 + OSIZE / 4, { 0,0,0,255 });

		if (!y) Drawpng(rend, img_more_button[3], rectYes);
		else Drawpng(rend, img_more_button[4], rectYes);
		Drawprint(rend, sets.returnfont_O2(), u8"是", rectYes, { 0,0,0,255 });

		if (!n) Drawpng(rend, img_more_button[3], rectNo);
		else Drawpng(rend, img_more_button[4], rectNo);
		Drawprint(rend, sets.returnfont_O2(), u8"否", rectNo, { 0,0,0,255 });

		canvas.SetRenderTargetToRend(rend);
		canvas.render_scaled_keep_ratio(rend);
		SDL_RenderPresent(rend);
	}
}

int EDT_MENU::TestClick(RBP rbp, int wheel) {
	if (wheel) {
		slidingbar.setDTH_b2(wheel);
		return 0;
	}
	for (int i = 0; i < buttons.size(); ++i)buttons[i].light = false;
	if (rbp.num == 1) {
		if (equalRBPs(rbp, drawrect)) {
			if (slidingbar.returnhave() && slidingbar.chargeMouserbp(rbp)) {
				musicer.playsound(1);
				mousemove = true;
			}
			else {
				for (int i = 0; i < buttons.size(); ++i) {
					if (buttons[i].func == 1) {
						if (slidingbar.returnhave()) {
							SDL_Rect rect = buttons[i].rect;
							rect.x -= OSIZE / 4;
							if (equalRBPs(rbp, rect)) { musicer.playsound(1); return buttons[i].option; }
						}
						else { if (equalRBPs(rbp, buttons[i].rect)) { musicer.playsound(1); return buttons[i].option; } }
					}
					else if (equalRBPs(rbp, buttons[i].rect)) {
						musicer.playsound(1);
						if (buttons[i].func == 8 || buttons[i].func == 9 || buttons[i].func == 10 || buttons[i].func == 11) {
							buttons[i].open = !buttons[i].open;
							if (buttons[i].func == 8) {
								if (!buttons[i].open && buttons[i].value) buttons[i].open = true;
								input = {};
								input.input = buttons[i].func * 10 + buttons[i].option - 1;
								input.text = to_string(buttons[i].value);
							}
							if (buttons[i].func == 9) {
								if (buttons[i].option == 8) {
									for (int n = 0; n < buttons.size(); ++n)if (buttons[n].func == 9 && buttons[n].option == 9) {
										if (buttons[n].open)buttons[n].open = false;
										break;
									}
								}
								else if (buttons[i].option == 9) {
									for (int n = 0; n < buttons.size(); ++n)if (buttons[n].func == 9 && buttons[n].option == 8) {
										if (buttons[n].open)buttons[n].open = false;
										break;
									}
								}
								if (!buttons[i].open && buttons[i].value) buttons[i].open = true;
								if (buttons[i].option == 1 || buttons[i].option == 2 || buttons[i].option == 3 || buttons[i].option == 4 ||
									buttons[i].option == 5 || buttons[i].option == 6 || buttons[i].option == 10) {
									input = {};
									input.input = buttons[i].func * 10 + buttons[i].option - 1;
									input.text = to_string(buttons[i].value);
								}
							}
						}
						break;
					}
				}
				for (int i = 0; i < 4; ++i) {
					if (equalRBPs(rbp, texts[i].rect)) {
						input = {};
						input.input = i + 1;
						break;
					}
				}
			}
		}
	}
	else if (rbp.num == 2) {
		if (slidingbar.returnhave() && mousemove) slidingbar.setDTH(true, rbp.y);
		if (equalRBPs(rbp, drawrect)) {
			for (int i = 0; i < buttons.size(); ++i) buttons[i].light = false;
			for (int i = 0; i < buttons.size(); ++i) {
				if (buttons[i].func == 1) {
					if (slidingbar.returnhave()) {
						SDL_Rect rect = buttons[i].rect;
						rect.x -= OSIZE / 4;
						if (equalRBPs(rbp, rect)) { buttons[i].light = true; break; }
					}
					else { if (equalRBPs(rbp, buttons[i].rect)) { buttons[i].light = true; break; } }
				}
				else { if (equalRBPs(rbp, buttons[i].rect)) { buttons[i].light = true; break; } }
			}
		}
	}
	else if (rbp.num == 3) {
		if (slidingbar.returnhave() && mousemove) { mousemove = false; slidingbar.setDTH(false); }
	}
	return 0;
}

void EDT_MENU::BackInputString(SDL_Renderer* rend) {
	if (input.input < 10) {
		if (texts[input.input - 1].strs.size() == 1) { input = {}; return; }
		textedt.BackChars_utf8(texts[input.input - 1].strs[texts[input.input - 1].strs.size() - 1]);

		if (texts[input.input - 1].strs[texts[input.input - 1].strs.size() - 1].empty()) {
			texts[input.input - 1].strs.pop_back();
			if (texts[input.input - 1].strs.size() == 1) texts[input.input - 1].strs.emplace_back("");
			if (texts[input.input - 1].texts.size() == 1)return;
			SDL_DestroyTexture(texts[input.input - 1].texts[texts[input.input - 1].texts.size() - 1]);
			texts[input.input - 1].texts.erase(texts[input.input - 1].texts.begin() + texts[input.input - 1].texts.size() - 1);
		}
		else {
			if (texts[input.input - 1].texts.size() == 1)return;
			if (texts[input.input - 1].strs[1].empty())return;
			SDL_DestroyTexture(texts[input.input - 1].texts[texts[input.input - 1].texts.size() - 1]);
			SetTTFTexture(rend, sets.returnfont_O4(), &texts[input.input - 1].texts[texts[input.input - 1].texts.size() - 1], texts[input.input - 1].strs[texts[input.input - 1].strs.size() - 1], { 255,255,255,255 });
		}

		SDL_Rect rect = texts[input.input - 1].rect;
		rect.y += (OSIZE / 4 + 2) * texts[input.input - 1].texts.size();
		textedt.SetHintRect(rect);
	}
	else {
		textedt.BackChars_utf8(input.text);
		if (input.text.empty()) {
			for (int i = 0; i < buttons.size(); ++i) {
				if (buttons[i].func == input.input / 10 && buttons[i].option == input.input % 10 + 1) {
					if (buttons[i].buttontext)SDL_DestroyTexture(buttons[i].buttontext);
					buttons[i].value = 0;
					buttons[i].open = false;
					input = {};
					if (buttons[i].func == 8) SetTTFTexture(rend, sets.returnfont_O5(), &buttons[i].buttontext, to_string(buttons[i].value), { 0,0,0,255 });
					else if (buttons[i].func == 9) SetTTFTexture(rend, sets.returnfont_O5(), &buttons[i].buttontext, buttons[i].str + u8" " + to_string(buttons[i].value), { 0,0,0,255 });
					break;
				}
			}
		}
		else {
			for (int i = 0; i < buttons.size(); ++i) {
				if (buttons[i].func == input.input / 10 && buttons[i].option == input.input % 10 + 1) {
					if (buttons[i].buttontext)SDL_DestroyTexture(buttons[i].buttontext);
					buttons[i].value = stoi(input.text);
					SetTTFTexture(rend, sets.returnfont_O5(), &buttons[i].buttontext, buttons[i].str + u8" " + to_string(buttons[i].value), { 0,0,0,255 });
					break;
				}
			}
		}
	}
}
void EDT_MENU::InputString(SDL_Renderer* rend, string str) {
	if (input.input < 10) {
		if (texts[input.input - 1].strs.size() == 1) texts[input.input - 1].strs.emplace_back("");
		texts[input.input - 1].strs[texts[input.input - 1].strs.size() - 1] += str;
		if (texts[input.input - 1].strs[texts[input.input - 1].strs.size() - 1].empty())return;

		vector<string>strs = textedt.CatStrings_utf8(texts[input.input - 1].strs[texts[input.input - 1].strs.size() - 1], 5 * OSIZE, OSIZE / 4);
		texts[input.input - 1].strs[texts[input.input - 1].strs.size() - 1] = strs[0];
		if (input.input == 4) { if (texts[input.input - 1].strs.size() == 9 && strs.size() > 1) while (strs.size() > 1)strs.pop_back(); }
		else { if (texts[input.input - 1].strs.size() == 2 && strs.size() > 1) while (strs.size() > 1)strs.pop_back(); }

		for (int i = 1; i < strs.size(); ++i) texts[input.input - 1].strs.emplace_back(strs[i]);

		for (int i = texts[input.input - 1].texts.size() - 1; i >= 1; --i) {
			if (texts[input.input - 1].texts[i])SDL_DestroyTexture(texts[input.input - 1].texts[i]);
			texts[input.input - 1].texts.erase(texts[input.input - 1].texts.begin() + i);
		}
		for (int i = 1; i < texts[input.input - 1].strs.size(); ++i) {
			if (texts[input.input - 1].strs[i].empty())continue;
			SDL_Texture* text = nullptr;
			while (!text) SetTTFTexture(rend, sets.returnfont_O4(), &text, texts[input.input - 1].strs[i], { 255,255,255,255 });
			texts[input.input - 1].texts.emplace_back(text);
		}

		SDL_Rect rect = texts[input.input - 1].rect;
		rect.y += (OSIZE / 4) * strs.size();
		textedt.SetHintRect(rect);
	}
	else {
		for (int i = str.size() - 1; i >= 0; --i) { if (str[i] < '0' || str[i] > '9') str.erase(str.begin() + i); }
		if (str.empty())return;
		input.text += str;
		while (!input.text.empty() && input.text[0] == '0')input.text.erase(input.text.begin());
		if (input.input / 10 == 8) {
			while (input.text.size() > 8) input.text.pop_back();
			for (int i = 0; i < buttons.size(); ++i) {
				if (buttons[i].func == 8 && buttons[i].option == input.input % 10 + 1) {
					if (buttons[i].buttontext)SDL_DestroyTexture(buttons[i].buttontext);
					buttons[i].value = stoi(input.text);
					SetTTFTexture(rend, sets.returnfont_O5(), &buttons[i].buttontext, to_string(buttons[i].value), { 0,0,0,255 });
					break;
				}
			}
		}
		else if (input.input / 10 == 9) {
			while (input.text.size() > 10) input.text.pop_back();
			for (int i = 0; i < buttons.size(); ++i) {
				if (buttons[i].func == 9 && buttons[i].option == input.input % 10 + 1) {
					if (buttons[i].buttontext)SDL_DestroyTexture(buttons[i].buttontext);
					buttons[i].value = stoi(input.text);
					SetTTFTexture(rend, sets.returnfont_O5(), &buttons[i].buttontext, buttons[i].str + u8" " + to_string(buttons[i].value), { 0,0,0,255 });
					break;
				}
			}
		}
	}
}
int EDT_MENU::TestInput() { return input.input; }
void EDT_MENU::ClearInput() {
	input = {};
}

void EDT_MENU::setSavename(string& name, int mod) {
	if (mod == 3) {
		bool changed = false;
		for (int i = 0; i < names.size(); ++i)if (texts[0].strs[1] == names[i].name) {
			if (names[i].value == 0)name = texts[0].strs[1];
			else name = texts[0].strs[1] + "_" + to_string(names[i].value);
			names[i].value++;
			changed = true;
			break;
		}
		if (!changed) {
			name = texts[0].strs[1];
			EDT_MENU::Name n = {};
			n.name = texts[0].strs[1];
			n.value = 1;
			names.emplace_back(n);
		}
	}
	else if (mod == 2) {
		if (texts[0].strs.size() > 1 && !texts[0].strs[1].empty()) {
			name = texts[0].strs[1];
			bool changed = false;
			for (int i = 0; i < names.size(); ++i)if (texts[0].strs[1] == names[i].name) {
				changed = true;
				break;
			}
			if (!changed) {
				EDT_MENU::Name n = {};
				n.name = texts[0].strs[1];
				n.value = 1;
				names.emplace_back(n);
			}
		}
	}
}
void EDT_MENU::setSaveState() {
	string str = "";
	for (int i = 1; i < texts[3].strs.size(); ++i) {
		str += texts[3].strs[i];
	}
	sets.setEdtstate(str);
}
void EDT_MENU::GetBeginName(SDL_Renderer* rend, string name) {
	if (texts[0].strs.size() == 1) {
		texts[0].strs.emplace_back(name);
		Name n;
		n.name = name;
		n.value = 1;
		names.emplace_back(n);
		SDL_Texture* text = nullptr;
		SetTTFTexture(rend, sets.returnfont_O4(), &text, texts[0].strs[1], { 255,255,255,255 });
		texts[0].texts.emplace_back(text);
	}
}

void EDT_MENU::setPrint(int mod) {
	print = mod;
	if (mod == 2)sets.setPrintState(true);
	if (mod == 0)slidingbar.clearmsg();
}
int EDT_MENU::returnPrint() {
	return print;
}
bool EDT_MENU::returnseted() {
	return seted;
}

void EDT_MENU::Set_SetsEdtMsg(vector<vector<int>>camps) {
	if (texts[1].strs.size() > 1)sets.setEdtAuther(texts[1].strs[1]);
	if (texts[2].strs.size() > 1)sets.setEdtVersion(texts[2].strs[1]);
	setSaveState();
	if (texts[6].strs.size() > 1) {
		string str = texts[6].strs[1];
		for (int i = 0; i < 2; ++i)if (str[0] == u8' ')str.erase(str.begin());
		sets.setEdtMapretio(str);
	}
	if (texts.size() > 8) {
		{//胜利条件
			vector<winmsg>wm = {};
			for (int i = 0; i < buttons.size(); ++i) {
				if (buttons[i].func == 9 || buttons[i].func == 10) {
					if (buttons[i].open) {
						winmsg wmt = {};
						if (buttons[i].func == 9) {
							wmt.kind = buttons[i].option + 10;
							if (buttons[i].option == 1 || buttons[i].option == 2 || buttons[i].option == 3 || buttons[i].option == 4 ||
								buttons[i].option == 5 || buttons[i].option == 6 || buttons[i].option == 10) {
								wmt.need = true;
								wmt.value = buttons[i].value;
							}
						}
						else wmt.kind = -buttons[i].option;
						wm.emplace_back(wmt);
					}
				}
			}
			sets.setEdtWins(wm);
		}
		{//初始资源
			Resource res = {};
			for (int i = 0; i < buttons.size(); ++i) {
				if (buttons[i].func == 8) {
					if (buttons[i].option == 1)res.食物 = buttons[i].value;
					else if (buttons[i].option == 2)res.木材 = buttons[i].value;
					else if (buttons[i].option == 3)res.石材 = buttons[i].value;
					else if (buttons[i].option == 4)res.贝壳 = buttons[i].value;
				}
			}
			sets.setEdtRes(res);
		}
		{//人机条件
			for (int i = 0; i < buttons.size(); ++i) {
				if (buttons[i].func == 11) {
					if (buttons[i].option == 1)sets.setEdtAiBAU(buttons[i].open);
					else if (buttons[i].option == 2)sets.setEdtPlayerBAU(buttons[i].open);
				}
			}
		}
		{//阵营（仅两个阵营，玩家与人机，所有人机整编为同一阵营）
			vector<vector<int>>ct = { {},{} };
			for (int i = 0; i < camps.size(); ++i) {
				for (int j = 0; j < camps[i].size(); ++j) {
					if (camps[i][j] == 1)ct[0].emplace_back(1);
					else ct[1].emplace_back(camps[i][j]);
				}
			}
			sets.setEdtCamp(ct);
		}
	}
	else sets.setEdtCamp(camps);
	int num = 0;
	for (int i = 0; i < camps.size(); ++i)for (int j = 0; j < camps[i].size(); ++j)num++;
	sets.setEdtPlayers(num);
}
void EDT_MENU::Get_SetsEdiMsg(SDL_Renderer* rend, Editor_MapMessage em) {
	mod_sec = true;
	Setmenu(rend);
	GetBeginName(rend, em.name);
	if (!em.auther.empty()) {
		if (texts[1].strs.size() > 1) {
			texts[1].strs[1] = em.auther;
			if (texts[1].texts[1])SDL_DestroyTexture(texts[1].texts[1]);
			texts[1].texts[1] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O4(), &texts[1].texts[1], texts[1].strs[1], { 255,255,255,255 });
		}
		else {
			texts[1].strs.emplace_back(em.auther);
			SDL_Texture* text = nullptr;
			SetTTFTexture(rend, sets.returnfont_O4(), &text, texts[1].strs[1], { 255,255,255,255 });
			texts[1].texts.emplace_back(text);
		}
	}
	if (!em.version.empty()) {
		if (texts[2].strs.size() > 1) {
			texts[2].strs[1] = em.version;
			if (texts[2].texts[1])SDL_DestroyTexture(texts[2].texts[1]);
			texts[2].texts[1] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O4(), &texts[2].texts[1], texts[2].strs[1], { 255,255,255,255 });
		}
		else {
			texts[2].strs.emplace_back(em.version);
			SDL_Texture* text = nullptr;
			SetTTFTexture(rend, sets.returnfont_O4(), &text, texts[2].strs[1], { 255,255,255,255 });
			texts[2].texts.emplace_back(text);
		}
	}
	{
		vector<string>strs = textedt.CatStrings_utf8(em.state, 5 * OSIZE, OSIZE / 4);
		for (string& str : strs) {
			if (str.empty())continue;
			texts[3].strs.emplace_back(str);
			SDL_Texture* text = nullptr;
			SetTTFTexture(rend, sets.returnfont_O4(), &text, str, { 255,255,255,255 });
			texts[3].texts.emplace_back(text);
		}
	}
	{//胜利条件
		for (int i = 0; i < buttons.size(); ++i) {
			if (buttons[i].func == 9) {
				for (int n = 0; n < em.wins.size(); ++n) {
					if (em.wins[n].kind - 10 == buttons[i].option) {
						buttons[i].open = true;
						if (buttons[i].option == 1 || buttons[i].option == 2 || buttons[i].option == 3 || buttons[i].option == 4 ||
							buttons[i].option == 5 || buttons[i].option == 6 || buttons[i].option == 10) {
							buttons[i].value = em.wins[n].value;
							if (buttons[i].buttontext)SDL_DestroyTexture(buttons[i].buttontext);
							buttons[i].buttontext = nullptr;
							SetTTFTexture(rend, sets.returnfont_O5(), &buttons[i].buttontext, buttons[i].str + to_string(buttons[i].value), { 0,0,0,255 });
						}
						break;
					}
				}
			}
			else if (buttons[i].func == 10) {
				for (int n = 0; n < em.wins.size(); ++n) {
					if (em.wins[n].kind == -buttons[i].option) {
						buttons[i].open = true;
						break;
					}
				}
			}
		}
	}
	{//初始资源
		Resource res = {};
		for (int i = 0; i < buttons.size(); ++i) {
			if (buttons[i].func == 8) {
				if (buttons[i].option == 1) buttons[i].value = em.res.食物;
				else if (buttons[i].option == 2) buttons[i].value = em.res.木材;
				else if (buttons[i].option == 3) buttons[i].value = em.res.石材;
				else if (buttons[i].option == 4) buttons[i].value = em.res.贝壳;
				if (buttons[i].value != 100) {
					buttons[i].open = true;
					if (buttons[i].buttontext)SDL_DestroyTexture(buttons[i].buttontext);
					buttons[i].buttontext = nullptr;
					SetTTFTexture(rend, sets.returnfont_O5(), &buttons[i].buttontext, to_string(buttons[i].value), { 0,0,0,255 });
				}
			}
		}
	}
	{//人机条件（就一条）
		for (int i = 0; i < buttons.size(); ++i) {
			if (buttons[i].func == 11) {
				if (buttons[i].option == 1)buttons[i].open = em.aiBuildandUpgarde;
				else if (buttons[i].option == 2)buttons[i].open = em.playerBuildandUpgarde;
			}
		}
	}
}
void EDT_MENU::DestroyRes() {
	for (int i = 0; i < texts.size(); ++i)
		for (int j = 0; j < texts[i].texts.size(); ++j)
			if (texts[i].texts[j])SDL_DestroyTexture(texts[i].texts[j]);
	for (int i = 0; i < buttons.size(); ++i) if (buttons[i].buttontext)SDL_DestroyTexture(buttons[i].buttontext);
	texts.clear();
	buttons.clear();
	seted = false;
}




//编辑器
void MAP_EDITOR::SetUnits_name(SDL_Renderer* rend, TTF_Font* font) {
	vector<string>strs = { u8"平原",u8"森林", u8"山地", u8"河流", u8"沙漠", u8"海洋",
		u8"主城", u8"民房", u8"农田", u8"木匠坊", u8"采石场", u8"捕鱼坊", u8"兵营", u8"军械厂", u8"哨塔",
		u8"民兵", u8"士兵", u8"骑兵", u8"弓兵", u8"工程队", u8"攻城椎", u8"攻城投石车", u8"平民", u8"主城工程队", u8"民房工程队" };
	for (int i = 0; i < strs.size(); ++i) {
		if (strs[i].empty())continue;
		SDL_Texture* text = nullptr;
		while (!text) SetTTFTexture(rend, font, &text, strs[i]);
		Units_name.emplace_back(text);
	}

}
void MAP_EDITOR::SetFuncs_name(SDL_Renderer* rend, TTF_Font* font) {
	vector<string>strs = { u8"保存",u8"选项", u8"退出", u8"铺设", u8"擦除", u8"添加玩家",u8"玩家列表",
		u8"单格绘制",u8"滑动绘制",u8"范围绘制",u8"覆盖绘制",u8"单格擦除",u8"滑动擦除",u8"范围擦除",
		u8"建筑",u8"单位",u8"手动生成",u8"自动设置",u8"全部",u8"仅单位",u8"返回" };
	for (int i = 0; i < strs.size(); ++i) {
		if (strs[i].empty())continue;
		SDL_Texture* text = nullptr;
		while (!text) SetTTFTexture(rend, font, &text, strs[i]);
		Funcs_name.emplace_back(text);
	}

}
void MAP_EDITOR::SetMapMsg() {
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		vector<MAP> map;
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			MAP ma;
			ma.map_num = 0;
			map.emplace_back(ma);
		}
		m.emplace_back(map);
	}
}
int MAP_EDITOR::GetPlayerMask() {
	vector<bool> have(8, true);
	int num = 0;
	for (int i = 0; i < players.size(); ++i) {
		have[players[i]->returnfri() - 1] = false;
	}
	for (int i = 0; i < have.size(); ++i) {
		if (have[i]) {
			num = i + 1;
			break;
		}
	}
	return num;
}
void MAP_EDITOR::AddPlayer(SDL_Renderer* rend) {
	if (players.size() >= 8) {
		state.addplayer = false;
		return;
	}
	int num = GetPlayerMask();
	SDL_Texture* text = nullptr;
	while (!text) SetTTFTexture(rend, sets.returnfont_O4(), &text, u8"玩家" + to_string(num));
	players_name.emplace_back(text);

	if (num == 1) {
		sets.setSelf(num);
		players.emplace_back(make_shared<PLAYER>(m, num, num, true));
	}
	else players.emplace_back(make_shared<PLAYER_AI>(m, num, num, true));
	vector<int>pmask = { num };
	playersMask.emplace_back(pmask);
}
void MAP_EDITOR::AddPlayer_sec(RBP rbp) {
	if (rbp.num != -1) {
		if (!players[players.size() - 1]->JoinGame(m, rbp)) {
			DelPlayer(players.size() - 1);
			return;
		}
	}
	else {
		if (!players[players.size() - 1]->JoinGame(m, rbp, true)) {
			DelPlayer(players.size() - 1);
			return;
		}
	}

}
void MAP_EDITOR::DelPlayer(int num) {
	if (players_name[num])SDL_DestroyTexture(players_name[num]);
	players_name.erase(players_name.begin() + num);
	players[num]->ClearResource(m);
	for (int i = 0; i < playersMask.size(); ++i) {
		bool br = false;
		for (int j = 0; j < playersMask[i].size(); ++j) {
			if (num + 1 == playersMask[i][j]) {
				br = true;
				playersMask[i].erase(playersMask[i].begin() + j);
				break;
			}
		}
		if (playersMask[i].empty())playersMask.erase(playersMask.begin() + i);
		if (br)break;
	}
	sets.PlayerFail(num + 1);
	if (players[num]->returnfri() == 1)sets.setSelf(0);
	players.erase(players.begin() + num);
}
//绘制地图格子
void MAP_EDITOR::DrawMapGirds(SDL_Renderer* rend) {
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			if (sets.returnMapmsg().XD + (j + sets.returnMapmsg().CPX) * SIZE <= 3 * OSIZE - SIZE || sets.returnMapmsg().XD + (j + sets.returnMapmsg().CPX) * SIZE >= (sets.returnMapmsg().NW) * SIZE + 3 * OSIZE)continue;
			if (sets.returnMapmsg().YD + (i + sets.returnMapmsg().CPY) * SIZE <= -SIZE || sets.returnMapmsg().YD + (i + sets.returnMapmsg().CPY) * SIZE >= sets.returnMapmsg().NT * SIZE)continue;
			SDL_SetRenderDrawColor(rend, 145, 145, 145, 128);
			SDL_Rect rect = { sets.returnMapmsg().XD + (j + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (i + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE };
			SDL_RenderFillRect(rend, &rect);
			Drawrect_change(rend, 1, sets.returnMapmsg().XD + (j + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (i + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE, { 10,10,10,255 });
		}
	}
}
void MAP_EDITOR::DrawMap(vector<vector<MAP>>& m, SDL_Renderer* rend) {
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			if (!m[i][j].map_num)continue;
			if (sets.returnMapmsg().XD + (j + sets.returnMapmsg().CPX) * SIZE <= 3 * OSIZE - SIZE || sets.returnMapmsg().XD + (j + sets.returnMapmsg().CPX) * SIZE >= (sets.returnMapmsg().NW) * SIZE + 3 * OSIZE)continue;
			if (sets.returnMapmsg().YD + (i + sets.returnMapmsg().CPY) * SIZE <= -SIZE || sets.returnMapmsg().YD + (i + sets.returnMapmsg().CPY) * SIZE >= sets.returnMapmsg().NT * SIZE)continue;
			if (m[i][j].map_num == 4) {
				Drawpng(rend, img_map[0], sets.returnMapmsg().XD + (j + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (i + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE);
				Drawpng(rend, img_Rivers[0], sets.returnMapmsg().XD + (j + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (i + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE);
			}
			else if (m[i][j].map_num == 3) {
				if (m[i][j].mapmsg.D_Mountain) Drawpng(rend, img_Mountain[8], sets.returnMapmsg().XD + (j + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (i + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE);
				else if (m[i][j].mapmsg.mountainkind != 0) {
					Drawpng(rend, img_map[0], sets.returnMapmsg().XD + (j + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (i + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE);
					Drawpng(rend, img_Mountain[m[i][j].mapmsg.mountainkind - 1], sets.returnMapmsg().XD + (j + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (i + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE);
				}
				else Drawpng(rend, img_map[m[i][j].map_num - 1], sets.returnMapmsg().XD + (j + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (i + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE);
			}
			else Drawpng(rend, img_map[m[i][j].map_num - 1], sets.returnMapmsg().XD + (j + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (i + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE);
			if (m[i][j].mapmsg.emcped) for (int n = 0; n < 4; ++n) if (m[i][j].mapmsg.emcp[n] != -1)
				Drawpng(rend, img_BlackCompensation[m[i][j].mapmsg.emcp[n]], sets.returnMapmsg().XD + (j + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (i + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE);
			if (m[i][j].mapmsg.printriver) for (int n : m[i][j].mapmsg.riverps)
				Drawpng(rend, img_Rivers[n], sets.returnMapmsg().XD + (j + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (i + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE);
			if (m[i][j].buildingmsg.downOfbuild)Drawpng(rend, img_build[21], sets.returnMapmsg().XD + (j + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (i + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE);
		}
	}//绘制地图
	for (int i = 0; i < players.size(); ++i) players[i]->DrawUnitPhoto(rend, m);
}

void MAP_EDITOR::DrawCreateFunctions(SDL_Renderer* rend) {
	SDL_Rect rect = { 0, 3 * OSIZE, OSIZE, OSIZE / 2 };
	if (state.creation)Drawpng(rend, img_more_button[4], rect);
	else Drawpng(rend, img_more_button[3], rect);
	Drawprint_Quick(rend, Funcs_name[3], rect);
	rect.x += OSIZE;
	if (state.deleting)Drawpng(rend, img_more_button[4], rect);
	else Drawpng(rend, img_more_button[3], rect);
	Drawprint_Quick(rend, Funcs_name[4], rect);
	rect.x += OSIZE;
	if (state.addplayer)Drawpng(rend, img_more_button[4], rect);
	else Drawpng(rend, img_more_button[3], rect);
	Drawprint_Quick(rend, Funcs_name[5], rect);
}
void MAP_EDITOR::DrawPlayerList(SDL_Renderer* rend) {
	SDL_Rect rect = { 0, 3.5 * OSIZE, 3 * OSIZE / 2 , OSIZE / 2 };
	if (state.addplayer)rect.y += OSIZE / 2;
	Drawpng(rend, img_8, rect);
	Drawprint_Quick(rend, Funcs_name[6], rect);
	rect.y += OSIZE / 2;
	rect.h = OSIZE / 3;
	int num = players.size();
	if (state.addplayer)num -= 1;
	for (int i = 0; i < num; ++i) {
		if (state.choicedplayer == i)Drawpng(rend, img_more_button[4], rect);
		else Drawpng(rend, img_more_button[3], rect);
		Drawprint_Quick(rend, players_name[i], rect);
		rect.x = rect.w;
		rect.w = rect.h;
		Drawpng(rend, stopButton, rect);
		rect.x = 0;
		rect.w = 3 * OSIZE / 2;
		rect.y += OSIZE / 3;
	}
}

void MAP_EDITOR::DrawHint(SDL_Renderer* rend, RBP rbp) {//在屏幕中间或者鼠标坐标处绘制一些提示信息

}

void MAP_EDITOR::DrawTerrainMenu(SDL_Renderer* rend) {
	SDL_Rect rect = { 0, 3.5 * OSIZE, OSIZE, OSIZE / 2 };
	if (state.creation) {
		if (state.editTerrain.mode == 1)Drawpng(rend, img_more_button[4], rect);
		else Drawpng(rend, img_more_button[3], rect);
		Drawprint_Quick(rend, Funcs_name[7], rect);
		rect.x += OSIZE;
		if (state.editTerrain.mode == 2)Drawpng(rend, img_more_button[4], rect);
		else Drawpng(rend, img_more_button[3], rect);
		Drawprint_Quick(rend, Funcs_name[8], rect);
		rect.x += OSIZE;
		if (state.editTerrain.mode == 3)Drawpng(rend, img_more_button[4], rect);
		else Drawpng(rend, img_more_button[3], rect);
		Drawprint_Quick(rend, Funcs_name[9], rect);
		rect.x = 0;
		rect.y += OSIZE / 2;
		if (state.editTerrain.coverDraw_mask)Drawpng(rend, img_more_button[4], rect);
		else Drawpng(rend, img_more_button[3], rect);
		Drawprint_Quick(rend, Funcs_name[10], rect);
		rect.x = 0;
		rect.y += OSIZE / 2;
		rect.h = OSIZE;
		for (int i = 0; i < 6; ++i) {
			Drawpng(rend, img_map[i], rect);
			if (i + 1 == state.editTerrain.choiceTerrain)Drawpng(rend, img_1, rect);
			rect.x += OSIZE;
			if (i == 2) {
				rect.x = 0;
				rect.y += OSIZE;
			}
		}
	}
	else if (state.deleting) {
		if (state.editTerrain.mode == 1)Drawpng(rend, img_more_button[4], rect);
		else Drawpng(rend, img_more_button[3], rect);
		Drawprint_Quick(rend, Funcs_name[11], rect);
		rect.x += OSIZE;
		if (state.editTerrain.mode == 2)Drawpng(rend, img_more_button[4], rect);
		else Drawpng(rend, img_more_button[3], rect);
		Drawprint_Quick(rend, Funcs_name[12], rect);
		rect.x += OSIZE;
		if (state.editTerrain.mode == 3)Drawpng(rend, img_more_button[4], rect);
		else Drawpng(rend, img_more_button[3], rect);
		Drawprint_Quick(rend, Funcs_name[13], rect);
		rect.x = 0;
		rect.y += OSIZE / 2;
		if (state.editTerrain.del_mod == 1)Drawpng(rend, img_more_button[4], rect);
		else Drawpng(rend, img_more_button[3], rect);
		Drawprint_Quick(rend, Funcs_name[18], rect);
		rect.x += OSIZE;
		if (state.editTerrain.del_mod == 2)Drawpng(rend, img_more_button[4], rect);
		else Drawpng(rend, img_more_button[3], rect);
		Drawprint_Quick(rend, Funcs_name[19], rect);
	}
}
void MAP_EDITOR::DrawUnitsMenu(SDL_Renderer* rend) {
	SDL_Rect rect = { 0, 3.5 * OSIZE, OSIZE, OSIZE / 2 };
	if (state.editUnits.choiceUnit == 1)Drawpng(rend, img_more_button[4], rect);
	else Drawpng(rend, img_more_button[3], rect);
	Drawprint_Quick(rend, Funcs_name[14], rect);
	rect.x += OSIZE;
	if (state.editUnits.choiceUnit == 2)Drawpng(rend, img_more_button[4], rect);
	else Drawpng(rend, img_more_button[3], rect);
	Drawprint_Quick(rend, Funcs_name[15], rect);
	rect.x += OSIZE;
	Drawpng(rend, img_more_button[3], rect);
	Drawprint_Quick(rend, Funcs_name[20], rect);
	rect.x = 0;
	rect.y += OSIZE / 2;
	rect.w = rect.h = 2.75 * OSIZE / 3;
	if (state.editUnits.choiceUnit == 1) {
		if (!state.editUnits.slidingbar.returnhave()) {
			state.editUnits.slidingbar.setBKWinmsg({ 3 * OSIZE - OSIZE / 4,4 * OSIZE,0 }, OSIZE / 4, (sets.returnMapmsg().num_t - 4) * OSIZE, { 0,0,0,255 });
			state.editUnits.slidingbar.setLWinmsg({ 3 * OSIZE - OSIZE / 4,4 * OSIZE,0 }, OSIZE / 4, pow((sets.returnMapmsg().num_t - 4), 2) * OSIZE / (BUILD_MAX * 2.75 / 3), { 255,255,255,255 });
			state.editUnits.slidingbar.sethave();
		}
		state.editUnits.slidingbar.DrawSlidingbar(rend);
		rect.y = state.editUnits.slidingbar.returnPrintPlace({ 0,4 * OSIZE,0 }, BUILD_MAX * OSIZE * 2.75 / 3).y;
		int mask = 0;
		for (int i = 0; i < 21; ++i) {
			if (i == 4 || i == 5)continue;
			if (rect.y >= 4 * OSIZE - (2.75 * OSIZE / 3) && rect.y < 4 * OSIZE) {
				SDL_Rect rects = { 0,4 * OSIZE - rect.y,rect.w, 0 };
				SDL_QueryTexture(img_build[i], NULL, NULL, &rects.w, &rects.h);
				rects.y = rects.w - rects.w * (rect.y - 4 * OSIZE + (2.75 * OSIZE / 3)) / (2.75 * OSIZE / 3);
				rects.h = rects.h * (rect.y - 4 * OSIZE + (2.75 * OSIZE / 3)) / (2.75 * OSIZE / 3);
				SDL_Rect rectt = { rect.x,4 * OSIZE,rect.w, rect.y - 4 * OSIZE + (2.75 * OSIZE / 3) };
				Drawpng(rend, img_build[i], rects, rectt);
				{
					int num = 0;
					for (int j = 0; j < BUILD_MAX; ++j) {
						if (state.editUnits.unitmask - 1 == j) {
							if (j == 2)num += 2;
							break;
						}
						if (j == 1 || j == 2 || j == 3 || j == 6 || j == 7 || j == 8) {
							if (state.editUnits.unitmask - 1 > j)num += 2;
						}
						num++;
					}
					SDL_QueryTexture(img_1, NULL, NULL, &rects.w, &rects.h);
					rects.y = rects.w - rects.w * (rect.y - 4 * OSIZE + (2.75 * OSIZE / 3)) / (2.75 * OSIZE / 3);
					rects.h = rects.h * (rect.y - 4 * OSIZE + (2.75 * OSIZE / 3)) / (2.75 * OSIZE / 3);
					if (i == num)Drawpng(rend, img_1, rects, rectt);
				}
			}
			else if (rect.y >= 4 * OSIZE) {
				Drawpng(rend, img_build[i], rect);
				int num = state.editUnits.unitclass - 1;
				for (int j = 0; j < BUILD_MAX; ++j) {
					if (state.editUnits.unitmask - 1 == j) {
						if (j == 2)num += 2;
						break;
					}
					if (j == 1 || j == 2 || j == 3 || j == 6 || j == 7 || j == 8) {
						if (state.editUnits.unitmask - 1 > j)num += 2;
					}
					num++;
				}
				if (i == num) Drawpng(rend, img_1, rect);
			}
			rect.x += 2.75 * OSIZE / 3;
			if (mask < state.editUnits.LineFeed.size() && i == state.editUnits.LineFeed[mask]) {
				rect.x = 0;
				rect.y += 2.75 * OSIZE / 3;
				mask++;
			}
		}
	}
	else if (state.editUnits.choiceUnit == 2) {
		for (int i = 0; i < 10; ++i) {
			Drawpng(rend, img_army_friend[i], rect);
			if (state.editUnits.unitmask == i + 1)Drawpng(rend, img_1, rect);
			rect.x += OSIZE;
			if (i % 3 == 2) {
				rect.x = 0;
				rect.y += OSIZE;
			}
		}
	}
}
void MAP_EDITOR::DrawJoinPlayersMenu(SDL_Renderer* rend) {
	SDL_Rect rect = { 0, 3.5 * OSIZE, OSIZE, OSIZE / 2 };
	if (state.editUnits.createplayer_mode == 1)Drawpng(rend, img_more_button[4], rect);
	else Drawpng(rend, img_more_button[3], rect);
	Drawprint_Quick(rend, Funcs_name[16], rect);
	rect.x += OSIZE;
	if (state.editUnits.createplayer_mode == 2)Drawpng(rend, img_more_button[4], rect);
	else Drawpng(rend, img_more_button[3], rect);
	Drawprint_Quick(rend, Funcs_name[17], rect);
}

RBP MAP_EDITOR::TestRBPLeftTop(RBP f, RBP s) {
	RBP rbp = {};
	rbp.x = f.x >= s.x ? s.x : f.x;
	rbp.y = f.y >= s.y ? s.y : f.y;
	rbp.num = 0;
	return rbp;
}
RBP MAP_EDITOR::TestRBPRightDown(RBP f, RBP s) {
	RBP rbp = {};
	rbp.x = f.x >= s.x ? s.x : f.x;
	rbp.y = f.y >= s.y ? s.y : f.y;
	rbp.num = 0;
	return rbp;
}
SDL_Rect MAP_EDITOR::TestRectSize(RBP f, RBP s) {
	SDL_Rect rect = {};
	rect.x = f.x >= s.x ? s.x : f.x;
	rect.y = f.y >= s.y ? s.y : f.y;
	rect.w += abs(f.x - s.x);
	rect.h += abs(f.y - s.y);
	return rect;
}
void MAP_EDITOR::DrawSetTerrainState(SDL_Renderer* rend, int mode) {
	if (mode == 1 && state.editTerrain.begin.num != -1 && m[state.editTerrain.begin.y][state.editTerrain.begin.x].map_num != state.editTerrain.choiceTerrain) {
		if (state.editTerrain.coverDraw_mask) 
			m[state.editTerrain.begin.y][state.editTerrain.begin.x].map_num = state.editTerrain.choiceTerrain;
		else if (!m[state.editTerrain.begin.y][state.editTerrain.begin.x].map_num && state.editTerrain.begin.num != -1) 
			m[state.editTerrain.begin.y][state.editTerrain.begin.x].map_num = state.editTerrain.choiceTerrain;
	}
	else if (mode == 2 && state.editTerrain.begin.num != -1) {
		SDL_Rect rect = TestRectSize(state.editTerrain.begin, state.editTerrain.end);
		for (int i = rect.y; i <= rect.y + rect.h; ++i) {
			for (int j = rect.x; j <= rect.x + rect.w; ++j) {
				if (state.editTerrain.coverDraw_mask)
					Drawpng(rend, img_3, { sets.returnMapmsg().XD + (j + sets.returnMapmsg().CPX) * SIZE,
					sets.returnMapmsg().YD + (i + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE });
				else {
					if (m[i][j].map_num == 0)Drawpng(rend, img_3, { sets.returnMapmsg().XD + (j + sets.returnMapmsg().CPX) * SIZE,
					sets.returnMapmsg().YD + (i + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE });
					else Drawpng(rend, img_4, { sets.returnMapmsg().XD + (j + sets.returnMapmsg().CPX) * SIZE,
						sets.returnMapmsg().YD + (i + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE });
				}
			}
		}
	}
	else if (mode == 3 && state.editTerrain.begin.num != -1) {
		musicer.playsound(10);
		SDL_Rect rect = TestRectSize(state.editTerrain.begin, state.editTerrain.end);
		for (int i = rect.y; i <= rect.y + rect.h; ++i) {
			for (int j = rect.x; j <= rect.x + rect.w; ++j) {
				if (state.editTerrain.coverDraw_mask)
					m[i][j].map_num = state.editTerrain.choiceTerrain;
				else if (!m[i][j].map_num)
					m[i][j].map_num = state.editTerrain.choiceTerrain;
			}
		}
	}
	else if (mode == 0) {
		if (state.editTerrain.coverDraw_mask) {
			musicer.playsound(10);
			m[state.editTerrain.begin.y][state.editTerrain.begin.x].map_num = state.editTerrain.choiceTerrain;
		}
		else if (!m[state.editTerrain.begin.y][state.editTerrain.begin.x].map_num && state.editTerrain.begin.num != -1) {
			musicer.playsound(10);
			m[state.editTerrain.begin.y][state.editTerrain.begin.x].map_num = state.editTerrain.choiceTerrain;
		}
	}
}
void MAP_EDITOR::DrawDelTerrainState(SDL_Renderer* rend, int mode) {
	if (mode == 1 && state.editTerrain.begin.num != -1) {
		if (m[state.editTerrain.begin.y][state.editTerrain.begin.x].map_num && state.editTerrain.begin.num != -1) {
			for (int i = 0; i < players.size(); ++i) {
				if (m[state.editTerrain.begin.y][state.editTerrain.begin.x].fri == players[i]->returnfri()) {
					players[i]->DelUnit(m, state.editTerrain.begin);
					break;
				}
			}
			if (state.editTerrain.del_mod == 1) m[state.editTerrain.begin.y][state.editTerrain.begin.x].map_num = 0;
		}
	}
	else if (mode == 2 && state.editTerrain.begin.num != -1) {
		SDL_Rect rect = TestRectSize(state.editTerrain.begin, state.editTerrain.end);
		for (int i = rect.y; i <= rect.y + rect.h; ++i) {
			for (int j = rect.x; j <= rect.x + rect.w; ++j) {
				Drawpng(rend, img_4, { sets.returnMapmsg().XD + (j + sets.returnMapmsg().CPX) * SIZE,
					sets.returnMapmsg().YD + (i + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE });
			}
		}
	}
	else if (mode == 3 && state.editTerrain.begin.num != -1) {
		musicer.playsound(11);
		SDL_Rect rect = TestRectSize(state.editTerrain.begin, state.editTerrain.end);
		for (int i = rect.y; i <= rect.y + rect.h; ++i) {
			for (int j = rect.x; j <= rect.x + rect.w; ++j) {
				for (int k = 0; k < players.size(); ++k) {
					if (m[i][j].fri == players[k]->returnfri()) {
						players[k]->DelUnit(m, { j,i,0 });
						break;
					}
				}
				if (state.editTerrain.del_mod == 1) m[i][j].map_num = 0;
			}
		}
	}
	else if (mode == 0) {
		if (m[state.editTerrain.begin.y][state.editTerrain.begin.x].map_num && state.editTerrain.begin.num != -1) {
			musicer.playsound(11);
			for (int i = 0; i < players.size(); ++i) {
				if (m[state.editTerrain.begin.y][state.editTerrain.begin.x].fri == players[i]->returnfri()) {
					players[i]->DelUnit(m, state.editTerrain.begin);
					break;
				}
			}
			if (state.editTerrain.del_mod == 1) m[state.editTerrain.begin.y][state.editTerrain.begin.x].map_num = 0;
		}
	}
	for (int i = players.size() - 1; i >= 0; --i) {
		if (!players[i]->returnCan())players.erase(players.begin() + i);
	}
}
void MAP_EDITOR::DrawSetUnitsState(SDL_Renderer* rend, int mode) {
	if (m[state.editUnits.addrbp.y][state.editUnits.addrbp.x].map_num == 6 || m[state.editUnits.addrbp.y][state.editUnits.addrbp.x].map_num == 0 ||
		(m[state.editUnits.addrbp.y][state.editUnits.addrbp.x].fri && state.editUnits.playerMask != m[state.editUnits.addrbp.y][state.editUnits.addrbp.x].fri)) {
		Drawpng(rend, img_4, { sets.returnMapmsg().XD + (state.editUnits.addrbp.x + sets.returnMapmsg().CPX) * SIZE,
					sets.returnMapmsg().YD + (state.editUnits.addrbp.y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE });
		return;
	}
	else if (state.editUnits.choiceUnit == 1 &&
		((state.editUnits.unitmask == 1 && m[state.editUnits.addrbp.y][state.editUnits.addrbp.x].map_num != 1 &&
			m[state.editUnits.addrbp.y][state.editUnits.addrbp.x].map_num != 5) ||
			(state.editUnits.unitmask == 2 && m[state.editUnits.addrbp.y][state.editUnits.addrbp.x].map_num != 1) ||
			(state.editUnits.unitmask == 3 && m[state.editUnits.addrbp.y][state.editUnits.addrbp.x].map_num != 1) ||
			(state.editUnits.unitmask == 4 && m[state.editUnits.addrbp.y][state.editUnits.addrbp.x].map_num != 2) ||
			(state.editUnits.unitmask == 5 && (m[state.editUnits.addrbp.y][state.editUnits.addrbp.x].map_num != 3 || m[state.editUnits.addrbp.y][state.editUnits.addrbp.x].mapmsg.D_Mountain || m[state.editUnits.addrbp.y][state.editUnits.addrbp.x].mapmsg.R_Mountain)) ||
			(state.editUnits.unitmask == 6 && m[state.editUnits.addrbp.y][state.editUnits.addrbp.x].map_num != 4) ||
			((state.editUnits.unitmask == 7 || state.editUnits.unitmask == 8 || state.editUnits.unitmask == 9) &&
				(m[state.editUnits.addrbp.y][state.editUnits.addrbp.x].map_num != 1 &&
					m[state.editUnits.addrbp.y][state.editUnits.addrbp.x].map_num != 5)))) {
		Drawpng(rend, img_4, { sets.returnMapmsg().XD + (state.editUnits.addrbp.x + sets.returnMapmsg().CPX) * SIZE,
					sets.returnMapmsg().YD + (state.editUnits.addrbp.y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE });
		return;
	}
	else {
		if (state.editUnits.choiceUnit == 1 && state.editUnits.unitmask == 1) {
			for (int i = 0; i < players.size(); ++i) {
				if (state.choicedplayer + 1 == players[i]->returnfri() && players[i]->TestMaincity()) {
					Drawpng(rend, img_4, { sets.returnMapmsg().XD + (state.editUnits.addrbp.x + sets.returnMapmsg().CPX) * SIZE,
						sets.returnMapmsg().YD + (state.editUnits.addrbp.y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE });
					return;
				}
			}
		}
	}
	if (mode == 1) {
		if (state.editUnits.choiceUnit == 1 && m[state.editUnits.addrbp.y][state.editUnits.addrbp.x].build_num == 0) {
			musicer.playsound(10);
			for (int i = 0; i < players.size(); ++i) {
				if (state.choicedplayer + 1 == players[i]->returnfri()) {
					players[i]->CreateUnit(m, state.editUnits.addrbp, 1, state.editUnits.unitmask, state.editUnits.unitclass);
				}
			}
		}
		else if (state.editUnits.choiceUnit == 2 && m[state.editUnits.addrbp.y][state.editUnits.addrbp.x].army_num == 0) {
			musicer.playsound(10);
			for (int i = 0; i < players.size(); ++i) {
				if (state.choicedplayer + 1 == players[i]->returnfri()) {
					players[i]->CreateUnit(m, state.editUnits.addrbp, 2, state.editUnits.unitmask, state.editUnits.unitclass);
				}
			}
		}
	}
	else if (mode == 2) {
		if (state.editUnits.choiceUnit == 1 && m[state.editUnits.addrbp.y][state.editUnits.addrbp.x].build_num == 0 ||
			state.editUnits.choiceUnit == 2 && m[state.editUnits.addrbp.y][state.editUnits.addrbp.x].army_num == 0)
			Drawpng(rend, img_3, { sets.returnMapmsg().XD + (state.editUnits.addrbp.x + sets.returnMapmsg().CPX) * SIZE,
					sets.returnMapmsg().YD + (state.editUnits.addrbp.y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE });
		else Drawpng(rend, img_4, { sets.returnMapmsg().XD + (state.editUnits.addrbp.x + sets.returnMapmsg().CPX) * SIZE,
					sets.returnMapmsg().YD + (state.editUnits.addrbp.y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE });
	}
}

void MAP_EDITOR::TestClick(SDL_Renderer* rend, RBP rbp) {
	if (rbp.num == 1) {
		if (rbp.x <= 3 * OSIZE) {//功能实现
			if (rbp.x >= 0 && rbp.x < OSIZE / 2 && rbp.y >= 2.5 * OSIZE && rbp.y < 3 * OSIZE) { musicer.playsound(1); overmenu.setPrint(1); setOverMenu(rend); }//保存
			else if (rbp.x >= OSIZE / 2 && rbp.x < OSIZE && rbp.y > 2.5 * OSIZE && rbp.y < 3 * OSIZE) { musicer.playsound(2); overmenu.setPrint(2); }//设置
			else if (rbp.x >= OSIZE && rbp.x < OSIZE / 2 * 3 && rbp.y > 2.5 * OSIZE && rbp.y < 3 * OSIZE) { musicer.playsound(2); overmenu.printASKmessage(rend); TestMapBlock(); }//退出
			else if (rbp.x >= 0 && rbp.x < OSIZE && rbp.y >= 3 * OSIZE && rbp.y < 3.5 * OSIZE) {
				musicer.playsound(1);
				state.creation = !state.creation;
				if (state.creation) {
					state.deleting = false;
					state.addplayer = false;
					if (!players.empty() && !players[players.size() - 1]->returnCan())DelPlayer(players.size() - 1);
					state.choicedplayer = -1;
					state.editTerrain = {};
					state.editTerrain.mode = 1;
					state.editTerrain.choiceTerrain = 1;
					state.editUnits.choiceUnit = 0;
					state.editUnits.mouse_move = false;
					state.editUnits.unitmask = 0;
				}
			}
			else if (rbp.x >= OSIZE && rbp.x < 2 * OSIZE && rbp.y >= 3 * OSIZE && rbp.y < 3.5 * OSIZE) {
				musicer.playsound(1);
				state.deleting = !state.deleting;
				if (state.deleting) {
					state.creation = false;
					state.addplayer = false;
					if (!players.empty() && !players[players.size() - 1]->returnCan())DelPlayer(players.size() - 1);
					state.choicedplayer = -1;
					state.editTerrain = {};
					state.editTerrain.mode = 1;
					state.editUnits.choiceUnit = 0;
					state.editUnits.mouse_move = false;
					state.editUnits.unitmask = 0;
				}
			}
			else if (rbp.x >= 2 * OSIZE && rbp.x < 3 * OSIZE && rbp.y >= 3 * OSIZE && rbp.y < 3.5 * OSIZE) {
				musicer.playsound(1);
				state.addplayer = !state.addplayer;
				if (!players.empty() && !players[players.size() - 1]->returnCan())DelPlayer(players.size() - 1);
				if (state.addplayer) {
					state.choicedplayer = -1;
					state.creation = false;
					state.deleting = false;
					state.editTerrain = {};
					state.editUnits.choiceUnit = 0;
					state.editUnits.mouse_move = false;
					state.editUnits.unitmask = 0;
					AddPlayer(rend);
				}
			}
			if (state.creation || state.deleting) {
				bool ps = true;
				if (rbp.x >= 0 && rbp.x < OSIZE && rbp.y >= 3.5 * OSIZE && rbp.y < 4 * OSIZE)
					state.editTerrain.mode = 1;
				else if (rbp.x >= OSIZE && rbp.x < 2 * OSIZE && rbp.y >= 3.5 * OSIZE && rbp.y < 4 * OSIZE)
					state.editTerrain.mode = 2;
				else if (rbp.x >= 2 * OSIZE && rbp.x < 3 * OSIZE && rbp.y >= 3.5 * OSIZE && rbp.y < 4 * OSIZE)
					state.editTerrain.mode = 3;
				else if (rbp.y >= 4 * OSIZE && rbp.y < 4.5 * OSIZE) {
					if (rbp.x >= 0 && rbp.x < OSIZE && state.creation) {
						state.editTerrain.coverDraw_mask = !state.editTerrain.coverDraw_mask;
					}
					else if (state.deleting) {
						if (rbp.x >= 0 && rbp.x < OSIZE)state.editTerrain.del_mod = 1;
						else if (rbp.x >= OSIZE && rbp.x < 2 * OSIZE)state.editTerrain.del_mod = 2;
						else ps = false;
					}
					else ps = false;

				}
				else if (!state.deleting) {
					if (rbp.y >= 4.5 * OSIZE && rbp.y < 5.5 * OSIZE && rbp.x >= 0 && rbp.x < OSIZE) state.editTerrain.choiceTerrain = 1;
					else if (rbp.y >= 4.5 * OSIZE && rbp.y < 5.5 * OSIZE && rbp.x >= OSIZE && rbp.x < 2 * OSIZE) state.editTerrain.choiceTerrain = 2;
					else if (rbp.y >= 4.5 * OSIZE && rbp.y < 5.5 * OSIZE && rbp.x >= 2 * OSIZE && rbp.x < 3 * OSIZE) state.editTerrain.choiceTerrain = 3;
					else if (rbp.y >= 5.5 * OSIZE && rbp.y < 6.5 * OSIZE && rbp.x >= 0 && rbp.x < OSIZE) state.editTerrain.choiceTerrain = 4;
					else if (rbp.y >= 5.5 * OSIZE && rbp.y < 6.5 * OSIZE && rbp.x >= OSIZE && rbp.x < 2 * OSIZE) state.editTerrain.choiceTerrain = 5;
					else if (rbp.y >= 5.5 * OSIZE && rbp.y < 6.5 * OSIZE && rbp.x >= 2 * OSIZE && rbp.x < 3 * OSIZE) state.editTerrain.choiceTerrain = 6;
					else ps = false;
				}
				else ps = false;
				if (ps)musicer.playsound(1);
			}
			else if (state.addplayer) {
				if (rbp.x >= 0 && rbp.x < OSIZE && rbp.y >= 3.5 * OSIZE && rbp.y < 4 * OSIZE) {
					musicer.playsound(1);
					state.editUnits.createplayer_mode = 1;
				}
				else if (rbp.x >= OSIZE && rbp.x < 2 * OSIZE && rbp.y >= 3.5 * OSIZE && rbp.y < 4 * OSIZE) {
					musicer.playsound(1);
					AddPlayer_sec();
					state.addplayer = false;
					if (!players.empty() && !players[players.size() - 1]->returnCan())DelPlayer(players.size() - 1);
				}
			}
			else if (state.choicedplayer >= 0) {
				if (rbp.y >= 3.5 * OSIZE && rbp.y < 4 * OSIZE) {
					if (rbp.x < 3 * OSIZE)musicer.playsound(1);
					if (rbp.x >= 0 && rbp.x < OSIZE) state.editUnits.choiceUnit = 1;
					else if (rbp.x >= OSIZE && rbp.x < 2 * OSIZE) state.editUnits.choiceUnit = 2;
					else if (rbp.x >= 2 * OSIZE && rbp.x < 3 * OSIZE) { state.choicedplayer = -1; state.editUnits.playerMask = 0; state.editUnits.choiceUnit = 0; }
				}
				else if (rbp.x >= 0 && rbp.x < 2.75 * OSIZE && rbp.y >= 4 * OSIZE && rbp.y <= sets.returnMapmsg().num_t * OSIZE) {
					if (state.editUnits.choiceUnit == 1) {
						for (int i = 0; i < BUILD_MAX; ++i) {
							if (rbp.y < state.editUnits.slidingbar.returnPrintPlace({ 0,4 * OSIZE,0 }, BUILD_MAX * OSIZE * 2.75 / 3).y + 2.75 * OSIZE * (i + 1) / 3) {
								musicer.playsound(1);
								if (i == 1 || i == 3 || i == 6 || i == 7 || i == 8) {
									if (rbp.x >= 0 && rbp.x < OSIZE) state.editUnits.unitclass = 1;
									else if (rbp.x >= OSIZE && rbp.x < 2 * OSIZE) state.editUnits.unitclass = 2;
									else if (rbp.x >= 2 * OSIZE && rbp.x < 3 * OSIZE) state.editUnits.unitclass = 3;
								}
								else if (rbp.x > 2.75 * OSIZE / 3)break;
								else state.editUnits.unitclass = 1;
								state.editUnits.unitmask = i + 1;
								state.editUnits.mouse_move = true;
								break;
							}
						}
					}
					else if (state.editUnits.choiceUnit == 2) {
						if (rbp.y >= 4 * OSIZE && rbp.y <= 5 * OSIZE) {
							musicer.playsound(1);
							if (rbp.x >= 0 && rbp.x < OSIZE) {
								state.editUnits.unitmask = 1;
								state.editUnits.mouse_move = true;
							}
							else if (rbp.x >= OSIZE && rbp.x < 2 * OSIZE) {
								state.editUnits.unitmask = 2;
								state.editUnits.mouse_move = true;
							}
							else if (rbp.x >= 2 * OSIZE && rbp.x < 3 * OSIZE) {
								state.editUnits.unitmask = 3;
								state.editUnits.mouse_move = true;
							}
						}
						else if (rbp.y >= 5 * OSIZE && rbp.y <= 6 * OSIZE) {
							musicer.playsound(1);
							if (rbp.x >= 0 && rbp.x < OSIZE) {
								state.editUnits.unitmask = 4;
								state.editUnits.mouse_move = true;
							}
							else if (rbp.x >= OSIZE && rbp.x < 2 * OSIZE) {
								state.editUnits.unitmask = 5;
								state.editUnits.mouse_move = true;
							}
							else if (rbp.x >= 2 * OSIZE && rbp.x < 3 * OSIZE) {
								state.editUnits.unitmask = 6;
								state.editUnits.mouse_move = true;
							}
						}
						else if (rbp.y >= 6 * OSIZE && rbp.y <= 7 * OSIZE) {
							musicer.playsound(1);
							if (rbp.x >= 0 && rbp.x < OSIZE) {
								state.editUnits.unitmask = 7;
								state.editUnits.mouse_move = true;
							}
							else if (rbp.x >= OSIZE && rbp.x < 2 * OSIZE) {
								state.editUnits.unitmask = 8;
								state.editUnits.mouse_move = true;
							}
							else if (rbp.x >= 2 * OSIZE && rbp.x < 3 * OSIZE) {
								state.editUnits.unitmask = 9;
								state.editUnits.mouse_move = true;
							}
						}
						else if (rbp.y >= 7 * OSIZE && rbp.y <= 8 * OSIZE) {
							if (rbp.x >= 0 && rbp.x < OSIZE) {
								musicer.playsound(1);
								state.editUnits.unitmask = 10;
								state.editUnits.mouse_move = true;
							}
						}
					}
				}
				else if (state.editUnits.slidingbar.chargeMouserbp(rbp)) {
					musicer.playsound(1);
					state.editUnits.slidingbar_move = true;
				}
			}
			else {
				if (rbp.x >= 0 && rbp.x < 3 * OSIZE / 2 + OSIZE / 3 && rbp.y >= 4 * OSIZE && rbp.y < 4 * OSIZE + players.size() * OSIZE / 3) {
					musicer.playsound(1);
					int num = (rbp.y - 4 * OSIZE) / (OSIZE / 3);
					if (rbp.x >= 3 * OSIZE / 2 && rbp.x <= 3 * OSIZE / 2 + OSIZE / 3) {
						DelPlayer(num);
						state.choicedplayer = -1;
						state.editUnits.playerMask = 0;
						state.editUnits.choiceUnit = 0;
					}
					else {
						for (int i = 0; i < players.size(); ++i) { if (i == num) { state.editUnits.playerMask = players[i]->returnfri(); break; } }
						state.choicedplayer = num;
						state.editUnits.choiceUnit = 1;
						state.editUnits.unitmask = 0;
					}
					state.creation = false;
					state.deleting = false;
					state.addplayer = false;
					if (!players.empty() && !players[players.size() - 1]->returnCan())DelPlayer(players.size() - 1);
					state.editTerrain = {};
				}
			}
		}
		else {
			if (state.creation) {
				musicer.playsound(1);
				state.editTerrain.mouse_move = true;
				state.editTerrain.begin = { sets.returnMapmsg().NXU ,sets.returnMapmsg().NYU ,0 };
				if (state.editTerrain.mode == 1) {
					DrawSetTerrainState(rend, 0);
					state.editTerrain.begin = {};
					state.editTerrain.mouse_move = false;
				}
				else if (state.editTerrain.mode == 3) {
					state.editTerrain.end = state.editTerrain.begin;
				}
			}
			else if (state.deleting) {
				musicer.playsound(1);
				state.editTerrain.mouse_move = true;
				state.editTerrain.begin = { sets.returnMapmsg().NXU ,sets.returnMapmsg().NYU ,0 };
				if (state.editTerrain.mode == 1) {
					DrawDelTerrainState(rend, 0);
					state.editTerrain.begin = {};
					state.editTerrain.mouse_move = false;
				}
				else if (state.editTerrain.mode == 3) {
					state.editTerrain.end = state.editTerrain.begin;
				}
			}
			else if (state.addplayer) {
				if (state.editUnits.createplayer_mode == 1) {
					musicer.playsound(1);
					AddPlayer_sec({ sets.returnMapmsg().NXU,sets.returnMapmsg().NYU, 0 });
					state.addplayer = false;
				}
			}
			else if (state.choicedplayer >= 0) {
				if (state.editUnits.mouse_move) {
					musicer.playsound(1);
					DrawSetUnitsState(rend, 1);
				}
			}
		}
	}
	else if (rbp.num == 2) {
		if (rbp.x > 3 * OSIZE) {
			if (state.creation) {
				if (state.editTerrain.mouse_move) {
					if (state.editTerrain.mode == 3) {
						state.editTerrain.end = { sets.returnMapmsg().NXU ,sets.returnMapmsg().NYU ,0 };
					}
					else if (state.editTerrain.mode == 2) {
						state.editTerrain.begin = { sets.returnMapmsg().NXU ,sets.returnMapmsg().NYU ,0 };
					}
				}
			}
			else if (state.deleting) {
				if (state.editTerrain.mouse_move) {
					if (state.editTerrain.mode == 3) {
						state.editTerrain.end = { sets.returnMapmsg().NXU ,sets.returnMapmsg().NYU ,0 };
					}
					else if (state.editTerrain.mode == 2) {
						state.editTerrain.begin = { sets.returnMapmsg().NXU ,sets.returnMapmsg().NYU ,0 };
					}
				}
			}
			else if (state.addplayer) {
				if (state.editUnits.createplayer_mode == 1) {
					players[players.size() - 1]->TestJoinRBP(rend, m, { sets.returnMapmsg().NXU,sets.returnMapmsg().NYU, 0 });
				}
			}
			else if (state.choicedplayer >= 0) {
				state.editUnits.addrbp = sets.returnURBP();
			}
		}
		if (state.choicedplayer >= 0) {
			if (state.editUnits.choiceUnit == 1 && state.editUnits.slidingbar_move)
				state.editUnits.slidingbar.setDTH(true, rbp.y);
		}
	}
	else if (rbp.num == 3) {
		if (state.creation) {
			if (state.editTerrain.mouse_move) {
				state.editTerrain.mouse_move = false;
				if (state.editTerrain.mode == 3) {
					state.editTerrain.end = { sets.returnMapmsg().NXU ,sets.returnMapmsg().NYU ,0 };
					DrawSetTerrainState(rend, 3);
				}
			}
			if (state.editTerrain.mode == 2) musicer.playsound(10);
			state.editTerrain.begin = {};
			state.editTerrain.end = {};
		}
		else if (state.deleting) {
			if (state.editTerrain.mouse_move) {
				state.editTerrain.mouse_move = false;
				if (state.editTerrain.mode == 3) {
					state.editTerrain.end = { sets.returnMapmsg().NXU ,sets.returnMapmsg().NYU ,0 };
					DrawDelTerrainState(rend, 3);
				}
			}
			if (state.editTerrain.mode == 2) musicer.playsound(11);
			state.editTerrain.begin = {};
			state.editTerrain.end = {};
		}
		else if (state.choicedplayer >= 0) {
			state.editUnits.slidingbar.setDTH(false);
			state.editUnits.slidingbar_move = false;
		}
	}
}

vector<vector<RBP>> MAP_EDITOR::TestRiversWay(vector<RBP>head) {
	vector<vector<RBP>> ways = {};
	vector<vector<bool>> vis(sets.returnMapmsg().MAPSIZEY, vector<bool>(sets.returnMapmsg().MAPSIZEX, false));
	while (!head.empty()) {
		bool brall = false;
		vector<RBP>rbps = {};
		RBP rbp = head[0];
		head.erase(head.begin());
		bool h = false, t = false;
		vector<RBP>p = {};
		{//在河流端点位置找到山地或海洋充当头尾，若无，就该端点为头或尾
			for (int i = rbp.y - 1; i <= rbp.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
				if (i < 0)continue;
				for (int j = rbp.x - 1; j <= rbp.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
					if (j < 0)continue;
					if (equalRBP({ j,i,0 }, rbp))continue;
					if (m[i][j].map_num == 3 && m[i][j].build_num == 0 || m[i][j].map_num == 6) p.push_back({ j,i,0 });
				}
			}
			if (!p.empty()) {//记得加锐角转弯避免条件
				int num = rand() % p.size();
				rbps.emplace_back(p[num]);
				if (m[p[num].y][p[num].x].map_num == 3)h = true;
				else t = true;
			}
			rbps.emplace_back(rbp);
			vis[rbp.y][rbp.x] = true;
			p.clear();
		}
		do {//在河流过程中随机挑选未经过的方向做河流路径
			p.clear();
			for (int i = rbp.y - 1; i <= rbp.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
				if (i < 0)continue;
				for (int j = rbp.x - 1; j <= rbp.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
					if (j < 0)continue;
					if (equalRBP({ j,i,0 }, rbp))continue;
					if (m[i][j].map_num == 4 && !vis[i][j]) {
						p.push_back({ j,i,0 });
						vis[i][j] = true;
					}
				}
			}
			if (!p.empty()) {
				int num = rand() % p.size();
				rbps.emplace_back(p[num]);
				rbp = p[num];
			}
		} while (p.size() >= 1);
		{//寻找河流另一个端点的头/尾
			for (int n = 0; n < head.size(); ++n) {
				if (equalRBP(head[n], rbp)) {
					head.erase(head.begin() + n);
					break;
				}
			}
			p.clear();
			for (int i = rbp.y - 1; i <= rbp.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
				if (i < 0)continue;
				for (int j = rbp.x - 1; j <= rbp.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
					if (j < 0)continue;
					if (equalRBP({ j,i,0 }, rbp))continue;
					if (m[i][j].map_num == 3 && m[i][j].build_num == 0 || m[i][j].map_num == 6) p.push_back({ j,i,0 });
				}
			}
			while (!p.empty()) {//记得加锐角转弯避免条件
				int num = rand() % p.size();
				if ((h && m[p[num].y][p[num].x].map_num == 3) || (t && m[p[num].y][p[num].x].map_num == 6)) {
					p.erase(p.begin() + num);
					continue;
				}
				rbps.emplace_back(p[num]);
				if (m[p[num].y][p[num].x].map_num == 3)h = true;
				else t = true;
			}
		}
		ways.emplace_back(rbps);
		for (int i = 0; i < vis.size(); ++i) for (int j = 0; j < vis[i].size(); ++j) vis[i][j] = false;
	}
	return ways;
}
void MAP_EDITOR::ClearMapmsg() {
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			m[i][j].mapmsg.emcped = false;
			for (int n = 0; n < 4; ++n)m[i][j].mapmsg.emcp[n] = -1;
			m[i][j].mapmsg.riversIpoint = false;
			m[i][j].mapmsg.printriver = false;
			m[i][j].mapmsg.riverps.clear();
			m[i][j].mapmsg.D_Mountain = false;
			m[i][j].mapmsg.R_Mountain = false;
			m[i][j].mapmsg.mountainkind = 0;
		}
	}
}
void MAP_EDITOR::ClearMapUnitmask() {
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			m[i][j].army_num = 0;
			m[i][j].build_num = 0;
		}
	}
}
void MAP_EDITOR::TestMapBlock() {
	ClearMapmsg();
	vector<RBP>rivershead = {};
	rivers.clear();
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			if (m[i][j].map_num == 4) {
				int num = 0;
				for (int k = i - 1; k <= i + 1 && k < sets.returnMapmsg().MAPSIZEY; ++k) {
					if (k < 0)continue;
					for (int l = j - 1; l <= j + 1 && l < sets.returnMapmsg().MAPSIZEX; ++l) {
						if (l < 0)continue;
						if (equalRBP({ l,k,0 }, { j,i,0 }))continue;
						if (m[k][l].map_num == 4)num++;
					}
				}
				if (num <= 1) {
					RBP rbp = { j,i,0 };
					rivershead.emplace_back(rbp);
				}
			}
		}
	}
	rivers = TestRiversWay(rivershead);
	for (int i = 0; i < rivers.size(); ++i) {
		if (m[rivers[i][0].y][rivers[i][0].x].map_num == 3)m[rivers[i][0].y][rivers[i][0].x].mapmsg.R_Mountain = true;
		else if (m[rivers[i][rivers[i].size() - 1].y][rivers[i][rivers[i].size() - 1].x].map_num == 3)m[rivers[i][rivers[i].size() - 1].y][rivers[i][rivers[i].size() - 1].x].mapmsg.R_Mountain = true;
	}
	mapcreater.setMapmsg(m, rivers);
	mapcreater.SetMapPrice(m);
}

void MAP_EDITOR::GetMapnum() {
	for (int i = 0; i < 6; ++i) mapnum[i] = 0;
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			if (m[i][j].map_num) mapnum[m[i][j].map_num - 1]++;
		}
	}
}
void MAP_EDITOR::GetPlayersBrithplace() {
	brithplace.clear();
	for (int i = 0; i < players.size(); ++i) {
		if (players[i]->returnUnitsValue() > 0) {
			RBP rbp = players[i]->returnBrithPlace();
			brithplace.emplace_back(rbp);
		}
	}
}
void MAP_EDITOR::setOverMenu(SDL_Renderer* rend) {
	GetMapnum();
	GetPlayersBrithplace();
	vector<vector<string>>strs = {};
	for (int i = 0; i < 7; ++i) {
		vector<string>str = {};
		if (i == 0 || i == 1 || i == 2 || i == 3 || i == 4)strs.emplace_back(str);
		else {
			if (i == 6) {
				string strt = {};
				int value = 0;
				for (int n = 0; n < 6; ++n)value += mapnum[n];
				double redio = 0.0;
				if (value) redio = value * 100 / (sets.returnMapmsg().MAPSIZEX * sets.returnMapmsg().MAPSIZEY);
				char buf[32];
				snprintf(buf, sizeof(buf), "%.2f", redio);
				string bft(buf);
				strt = u8"    " + to_string(value) + u8"|" + GTU(bft) + u8"%|";
				if (value) redio = (value - mapnum[5]) * 100 / value;
				char buft[32];
				snprintf(buft, sizeof(buft), "%.2f", redio);
				string bfts(buft);
				strt += GTU(bfts) + u8"%";
				str.emplace_back(strt);
				strs.emplace_back(str);
			}
			else {
				str = { u8"    平原：" + to_string(mapnum[0]) + u8"  森林：" + to_string(mapnum[1]) + u8"  山地：" + to_string(mapnum[2])  ,
				u8"    河流：" + to_string(mapnum[3]) + u8"  沙漠：" + to_string(mapnum[4]) + u8"  海洋：" + to_string(mapnum[5]) };
				strs.emplace_back(str);
			}
		}
	}
	int kind = 0;
	if (TestPlayers()) {
		//玩家数据统计
		for (int i = 0; i < players.size(); ++i)strs.emplace_back(players[i]->GetPlayerMsg());
		kind = 2;
	}
	else {
		vector<string>str = { u8"玩家出生点：" + to_string(brithplace.size()) };
		string strt = {};
		for (int i = 0; i < brithplace.size(); ++i) {
			if ((i + 1) % 4 == 1)strt += u8"    ";
			strt += u8"(" + to_string(brithplace[i].x + 1) + u8"," + to_string(brithplace[i].y + 1) + u8")  ";
			if ((i + 1) % 4 == 0) {
				str.emplace_back(strt);
				strt = "";
			}
		}
		if (!strt.empty()) str.emplace_back(strt);
		strs.emplace_back(str);
		kind = 1;
	}
	overmenu.FlashTexts(rend, strs, kind);
}

bool MAP_EDITOR::TestPlayers() {
	for (int i = 0; i < players.size(); ++i) {
		if (players[i]->TestUnits())return true;
	}
	return false;
}
MAP_EDITOR::MAP_EDITOR(SDL_Renderer* rend) {
	sets.setWinSizeRBP();
	sets.setDRBP({ 3 * OSIZE,0,0 });
	sets.setNRBP({});
	sets.setURBP({});
	SIZE = OSIZE;
	sets.setMapmessage();
	minimap.Set_minimap_msg(rend);
	SetUnits_name(rend, sets.returnfont_O4());
	SetFuncs_name(rend, sets.returnfont_O4());
	SetMapMsg();
	sets.setEdtname(sets.GetCurrentDateTime());
	Game_savename = sets.returnEdtmsg().name;
	overmenu.Setmenu(rend);
	overmenu.GetBeginName(rend, Game_savename);
}
MAP_EDITOR::MAP_EDITOR(SDL_Renderer* rend, string filepath) {
	{//读取设置配置信息
		ifstream ifs(UTG(filepath + "/edtsettings.sav"), ios::binary);
		sets.LoadEdtsettings(ifs);
		ifs.close();
	}
	{//读取地图配置信息
		ifstream ifs(UTG(filepath + "/mapmsgs.sav"), ios::binary);
		sets.LoadMapmsg(ifs);
		ifs.close();
	}
	{//读取地图信息
		m.clear();
		ifstream ifs(UTG(filepath + "/map.sav"), ios::binary);
		for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
			vector<MAP>a = {};
			for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
				MAP p;
				p.Load(ifs);
				a.emplace_back(p);
			}
			m.emplace_back(a);
		}
		ifs.close();
	}
	if (sets.returnEdtmsg().mapkind == 2) {//读取玩家信息
		players.clear();
		int num = 0;
		for (int i = 0; i < sets.returnEdtmsg().players; ++i) {
			if (i + 1 == 1) sets.setSelf(1);
			SDL_Texture* text = nullptr;
			while (!text) SetTTFTexture(rend, sets.returnfont_O4(), &text, u8"玩家" + to_string(i + 1));
			players_name.emplace_back(text);
			ifstream ifs(UTG(filepath + "/player" + to_string(i + 1) + ".sav"), ios::binary);
			int num = 0;
			ifs.read((char*)&num, sizeof(num));
			if (num == 1) { players.emplace_back(make_shared<PLAYER>(ifs, true)); }
			else if (num == 2) { players.emplace_back(make_shared<PLAYER_AI>(ifs, true)); }
			ifs.close();
		}
		vector<int>vec = {};
		for (int n = 0; n < players.size(); ++n) {
			if (n == 0) {
				vec.emplace_back(n + 1);
				playersMask.emplace_back(vec);
				vec = {};
			}
			else vec.emplace_back(n + 1);
		}
		if (!vec.empty()) playersMask.emplace_back(vec);
	} 
	{
		sets.setWinSizeRBP();
		sets.setDRBP({ 3 * OSIZE,0,0 });
		sets.setNRBP({});
		sets.setURBP({});
		sets.setMapmessage();
	}
	minimap.Set_minimap_msg(rend);
	SetUnits_name(rend, sets.returnfont_O4());
	SetFuncs_name(rend, sets.returnfont_O4());
	Game_savename = sets.returnEdtmsg().name;
	overmenu.Get_SetsEdiMsg(rend, sets.returnEdtmsg());
}

void MAP_EDITOR::SetMap() {
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			m[i][j].map_num = 4;
			if (i == 0 && j == 0 || i == 0 && j == sets.returnMapmsg().MAPSIZEX - 1 ||
				i == sets.returnMapmsg().MAPSIZEY - 1 && j == 0 ||
				i == sets.returnMapmsg().MAPSIZEY - 1 && j == sets.returnMapmsg().MAPSIZEX - 1)
				m[i][j].map_num = 3;
		}
	}
}

void MAP_EDITOR::Editorer(SDL_Window* win, SDL_Renderer* rend) {
	while (1) {
		QueryPerformanceCounter(&endCount);
		startCount = endCount;
		canvas.SetRenderTargetToCanvas(rend);
		SDL_GetMouseState(&mouse_rbp.x, &mouse_rbp.y);
		sets.get_TrueRetio_rbp(mouse_rbp);
		if (SDL_PollEvent(&event)) {
			NXN = mouse_rbp.x, NYN = mouse_rbp.y;
			switch (event.type) {
			case SDL_QUIT: {
				sets.ClearGameset();
				sets.hintbar.clear();
				sets.setQuitGameState(true);
				for (int i = 0; i < Units_name.size(); ++i) if (Units_name[i]) SDL_DestroyTexture(Units_name[i]);
				for (int i = 0; i < Funcs_name.size(); ++i)if (Funcs_name[i]) SDL_DestroyTexture(Funcs_name[i]);
				for (int i = 0; i < players_name.size(); ++i)if (players_name[i]) SDL_DestroyTexture(players_name[i]);
				for (int i = 0; i < players.size(); ++i)players[i]->ClearResource(m);
				players.clear();
				minimap.DestroyRecourse();
				overmenu.DestroyRes();
				return;
			}
			case SDL_WINDOWEVENT: {
				if (event.window.event == SDL_WINDOWEVENT_LEAVE) {
					minimap.setLMmove(false);
					mouse_move = false;
					sets.setNRBP({});
					state.editTerrain.mouse_move = false;
					state.editTerrain.begin = {};
					state.editTerrain.end = {};
				}
				else if (event.window.event == SDL_WINDOWEVENT_RESIZED) {
					int w = 0, h = 0;
					SDL_GetWindowSize(win, &w, &h);
					sets.setWinSize(w, h);
				}
				break;
			}
			case SDL_MOUSEWHEEL: {
				if (overmenu.returnPrint()) {
					if (overmenu.returnPrint() == 1) { overmenu.TestClick(mouse_rbp, event.wheel.y * 8); }
					else if (overmenu.returnPrint() == 2) { sets.TestClickRBP(mouse_rbp, event.wheel.y * 10); }
				}
				else if (sets.returnPrintState()) { sets.TestClickRBP(mouse_rbp, event.wheel.y * 10); }
				else if (NXN > 3 * OSIZE && !minimap.getIsLookingallofMap()) {
					SIZE += event.wheel.y * 5;
					int num = 0;
					if (SIZE > 1.25 * OSIZE) SIZE = 1.25 * OSIZE;
					else if (SIZE < sets.returnMapmsg().LSIZE)SIZE = sets.returnMapmsg().LSIZE;
					sets.setMapmessageAgain(SIZE - sets.returnMapmsg().DSIZE);
					minimap.Set_minimap_msgAgain();
				}
				break;
			}
			case SDL_KEYDOWN: {
				if (event.key.keysym.sym == SDLK_ESCAPE && overmenu.returnPrint() == 0) { overmenu.printASKmessage(rend); }
				if (event.key.keysym.sym == SDLK_RETURN) {
					if (overmenu.TestInput()) {
						overmenu.ClearInput();
						SDL_FlushEvent(SDL_TEXTEDITING);
						SDL_FlushEvent(SDL_TEXTINPUT);
					}
				}
				else if (event.key.keysym.sym == SDLK_BACKSPACE) {
					if (overmenu.TestInput()) overmenu.BackInputString(rend);
				}
				else if (event.key.keysym.sym == SDLK_F1) {
					if (!sets.drawmsgs.have) { 
						musicer.playsound(2);
						sets.drawmsgs.set(rend, sets.returnfont_O5(),sets.returnSetmsg(), sets.returnGameset(),sets.returnTimer());
						sets.setMapmessageAgain(-1);
						minimap.Set_minimap_msgAgain();
					}
					else { 
						sets.PopTimemsg("刷新数据");
						sets.drawmsgs.clear();
						sets.drawmsgs.slidclear();
						sets.setMapmessageAgain(-1);
						minimap.Set_minimap_msgAgain();
					}
				}
				break;
			}
			case SDL_TEXTEDITING: {
				break;
			}
			case SDL_TEXTINPUT: {
				if (overmenu.TestInput()) {
					overmenu.InputString(rend, event.text.text);
					SDL_FlushEvent(SDL_TEXTEDITING);
					SDL_FlushEvent(SDL_TEXTINPUT);
				}
				break;
			}
			case SDL_MOUSEBUTTONDOWN: {
				if (sets.hintbar.test())sets.hintbar.clear();
				mouse_rbp = { event.button.x,event.button.y ,1 };
				sets.get_TrueRetio_rbp(mouse_rbp);
				if (overmenu.returnPrint()) {
					if (overmenu.returnPrint() == 1) {
						if (event.button.button == 1) {
							int num = overmenu.TestClick(mouse_rbp);
							if (num == 1) {
								musicer.playsound(1);
								overmenu.setPrint(0);
							}
							else if (num == 2) {
								musicer.playsound(1);
								TestMapBlock();
								string oldname = Game_savename;
								overmenu.setSavename(Game_savename, num);
								sets.setEdtname(Game_savename);
								if (TestPlayers())sets.setEdtkind(2);
								else { sets.setEdtkind(1); ClearMapUnitmask(); }
								sets.setEdtMapnums(mapnum);
								sets.setEdtBrithRBP(brithplace);
								overmenu.Set_SetsEdtMsg(playersMask);
								filecontroller.SaveCustomMap(m, players, sets.returnEdtmsg().name, oldname);
								sets.hintbar.set(rend, "地图文件保存成功");
							}
							else if (num == 3) {
								musicer.playsound(1);
								TestMapBlock();
								overmenu.setSavename(Game_savename, num);
								if (TestPlayers())sets.setEdtkind(2);
								else sets.setEdtkind(1); ClearMapUnitmask();
								sets.setEdtMapnums(mapnum);
								sets.setEdtBrithRBP(brithplace);
								overmenu.Set_SetsEdtMsg(playersMask);
								filecontroller.SaveCustomMap(m, players, Game_savename);
								sets.hintbar.set(rend, "地图文件已另存");
							}
							break;
						}
					}
					else if (overmenu.returnPrint() == 2) {
						sets.TestClickRBP(mouse_rbp);
						if (!sets.returnPrintState()) overmenu.setPrint(0);
					}
				}
				else {
					RBP mouse_rbpt = mouse_rbp;
					sets.get_CorrectWin_rbp(mouse_rbpt);
					sets.setURBP({ (mouse_rbpt.x - sets.returnMapmsg().XD - sets.returnMapmsg().CPX * SIZE) / SIZE ,
						(mouse_rbpt.y - sets.returnMapmsg().YD - sets.returnMapmsg().CPY * SIZE) / SIZE ,0 });
					if (event.button.button == 1) {
						if (sets.drawmsgs.have && sets.drawmsgs.shave() && sets.drawmsgs.slid.slidingbar.chargeMouserbp(mouse_rbp)) { musicer.playsound(1); sets.drawmsgs.cmove(true); }
						minimap.MINIMAPFuncs({ mouse_rbp.x,mouse_rbp.y,0 });//小地图功能按键条件判断代码块
						if (!minimap.getIsLookingallofMap())TestClick(rend, mouse_rbp);
						break;
					}
					else if (event.button.button == 3) {
						if (mouse_rbp.x >= 0 && mouse_rbp.x < 3 * OSIZE - OSIZE / 4 && mouse_rbp.y >= 0 && mouse_rbp.y <= 2.5 * OSIZE && !minimap.getKeepNomove()) {
							minimap.setCameraMove({ mouse_rbp.x,mouse_rbp.y,0 });
							break;
						}
						if (NXN > 3 * OSIZE)mouse_move = true;
						break;
					}
				}
				break;
			}
			case SDL_MOUSEMOTION: {
				mouse_rbp = { event.motion.x,event.motion.y ,2 };
				sets.get_TrueRetio_rbp(mouse_rbp);
				if (sets.drawmsgs.have && sets.drawmsgs.shave() && sets.drawmsgs.mmove())sets.drawmsgs.smove(mouse_rbp.y);
				else if (overmenu.returnPrint()) {
					if (overmenu.returnPrint() == 1)overmenu.TestClick(mouse_rbp);
					else if (overmenu.returnPrint() == 2)sets.TestClickRBP(mouse_rbp);
				}
				else {
					RBP mouse_rbpt = mouse_rbp;
					sets.get_CorrectWin_rbp(mouse_rbpt);
					sets.setURBP({ (mouse_rbpt.x - sets.returnMapmsg().XD - sets.returnMapmsg().CPX * SIZE) / SIZE ,
						(mouse_rbpt.y - sets.returnMapmsg().YD - sets.returnMapmsg().CPY * SIZE) / SIZE ,0 });
					minimap.SetCameraMessage({ mouse_rbp.x,mouse_rbp.y,0 });//小地图视角拖动
					if (!minimap.getIsLookingallofMap())TestClick(rend, mouse_rbp);
					if (mouse_move && !minimap.getIsLookingallofMap()) {//地图拖动
						if (sets.returnMapmsg().NX == 0 || sets.returnMapmsg().NY == 0) {
							sets.setNRBP({ mouse_rbp.x, mouse_rbp.y,0 });
						}
						else {
							sets.setDRBP({ sets.returnMapmsg().XD + mouse_rbp.x - sets.returnMapmsg().NX ,sets.returnMapmsg().YD + mouse_rbp.y - sets.returnMapmsg().NY,0 });
							sets.setNRBP({ mouse_rbp.x, mouse_rbp.y,0 });
						}
						sets.testDRBP();
					}
					if (minimap.getMousemove()) {
						minimap.setslidingbarprint(true, mouse_rbp.y);
						minimap.UpdateMinimapDisplay();
					}
					if (mouse_rbp.x >= 0 && mouse_rbp.x <= OSIZE / 2 && mouse_rbp.y >= 2.5 * OSIZE && mouse_rbp.y <= 3 * OSIZE) {
						overmenu.highlightbuttons = {};
						overmenu.highlightbuttons.msgSave = true;
					}
					else if (mouse_rbp.x >= OSIZE / 2 && mouse_rbp.x <= OSIZE && mouse_rbp.y > 2.5 * OSIZE && mouse_rbp.y <= 3 * OSIZE) {
						overmenu.highlightbuttons = {};
						overmenu.highlightbuttons.Sets = true;
					}
					else if (mouse_rbp.x >= OSIZE && mouse_rbp.x <= OSIZE / 2 * 3 && mouse_rbp.y > 2.5 * OSIZE && mouse_rbp.y <= 3 * OSIZE) {
						overmenu.highlightbuttons = {};
						overmenu.highlightbuttons.Quit = true;
					}
					else overmenu.highlightbuttons = {};
				}
				break;
			}
			case SDL_MOUSEBUTTONUP: {
				mouse_rbp = { event.button.x,event.button.y ,3 };
				sets.get_TrueRetio_rbp(mouse_rbp);
				if (sets.drawmsgs.have && sets.drawmsgs.mmove())sets.drawmsgs.cmove(false);
				else if (overmenu.returnPrint()) {
					if (overmenu.returnPrint() == 1)overmenu.TestClick(mouse_rbp);
					else if (overmenu.returnPrint() == 2)sets.TestClickRBP(mouse_rbp);
				}
				else {
					RBP mouse_rbpt = mouse_rbp;
					sets.get_CorrectWin_rbp(mouse_rbpt);
					sets.setURBP({ (mouse_rbpt.x - sets.returnMapmsg().XD - sets.returnMapmsg().CPX * SIZE) / SIZE ,
						(mouse_rbpt.y - sets.returnMapmsg().YD - sets.returnMapmsg().CPY * SIZE) / SIZE ,0 });
					if (event.button.button == 1) {
						if (!minimap.getIsLookingallofMap())TestClick(rend, mouse_rbp);
						if (minimap.getMousemove()) {
							minimap.setslidingbarprint(false);
							minimap.setMousemove(false);
						}
						//对话框点击判断
						//地图光标显示
						_choice = true;
						if (NXN >= 0 && NXN <= 3 * OSIZE)_choice = false;
						break;
					}
					else if (event.button.button == 3) {
						minimap.setLMmove(false);
						mouse_move = false;
						sets.setNRBP({});
					}
				}
				break;
			}
			}
		}
		SDL_RenderClear(rend);

		DrawMapGirds(rend);
		DrawMap(m, rend);

		if (state.creation && state.editTerrain.mode == 3) DrawSetTerrainState(rend, 2);
		Drawpng(rend, img_bk, 0, 0, 3 * OSIZE, scy);
		if (state.creation || state.deleting) {
			DrawTerrainMenu(rend);
			if (state.editTerrain.mode == 3) { if (state.deleting) DrawDelTerrainState(rend, 2); }
			else if (state.editTerrain.mode == 2) {
				if (state.creation) DrawSetTerrainState(rend, 1);
				else DrawDelTerrainState(rend, 1);
			}
		}
		else if (state.addplayer || !state.creation && !state.deleting && state.choicedplayer < 0) {
			if (state.addplayer) {
				if (state.editUnits.createplayer_mode == 1) {
					players[players.size() - 1]->DrawJoinRBP(rend, m, { mouse_rbp.x, mouse_rbp.y, 0 });
				}
				DrawJoinPlayersMenu(rend);
			}
			DrawPlayerList(rend);
		}
		else if (state.choicedplayer >= 0) {
			DrawUnitsMenu(rend);
			if (state.editUnits.mouse_move && !state.editUnits.slidingbar_move && NXN > 3 * OSIZE) DrawSetUnitsState(rend, 2);
		}

		minimap.printLMap(m, rend, rivers, true);
		overmenu.printFUNCTIONmessage(rend);
		DrawCreateFunctions(rend);

		if (!minimap.getIsLookingallofMap()) { sets.updateFPS(rend, sets.returnfont_O5(), 3 * OSIZE, OSIZE / 5); }
		if (sets.returnGameLeave()) break;
		if (overmenu.returnPrint() == 1) overmenu.Drawmenu(rend);
		else if (overmenu.returnPrint() == 2) sets.printSettings(rend);
		if (sets.hintbar.test())sets.hintbar.draw(rend);
		if (sets.drawmsgs.have)sets.drawmsgs.draw(rend);

		canvas.SetRenderTargetToRend(rend);
		canvas.render_scaled_keep_ratio(rend);
		SDL_RenderPresent(rend);
		if (sets.setTimemsg(1000, "刷新地图")) TestMapBlock();
		if (sets.drawmsgs.have && sets.setTimemsg(300, "刷新数据")) { sets.drawmsgs.clear(); sets.drawmsgs.set(rend, sets.returnfont_O5(),sets.returnSetmsg(), sets.returnGameset(),sets.returnTimer()); }
		if (sets.returnfps_set() > 10) {
			while ((endCount.QuadPart - startCount.QuadPart) * 10000 / F.QuadPart < sets.returnfps_sec()) {
				QueryPerformanceCounter(&endCount);
			}
		}
	}
	sets.ClearGameset();
	sets.hintbar.clear();
	for (int i = 0; i < Units_name.size(); ++i) if (Units_name[i]) SDL_DestroyTexture(Units_name[i]);
	for (int i = 0; i < Funcs_name.size(); ++i)if (Funcs_name[i]) SDL_DestroyTexture(Funcs_name[i]);
	for (int i = 0; i < players_name.size(); ++i)if (players_name[i]) SDL_DestroyTexture(players_name[i]);
	for (int i = 0; i < players.size(); ++i)players[i]->ClearResource(m);
	players.clear();
	minimap.DestroyRecourse();
	overmenu.DestroyRes();
}
