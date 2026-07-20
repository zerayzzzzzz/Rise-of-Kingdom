#pragma once
#include"游戏执行器.h"


void GAMEOVER_MENU::print_portion(SDL_Renderer* rend, SDL_Texture* tex, SDL_Rect texrect) {
	if (texrect.y + texrect.h<Endrect.y + OSIZE / 5 || texrect.y>Endrect.y + Endrect.h - OSIZE / 5)return;
	if (texrect.y < Endrect.y + OSIZE / 5) {
		int w = 0, h = 0;
		SDL_QueryTexture(tex, NULL, NULL, &w, &h);
		SDL_Rect rects = { 0,Endrect.y + OSIZE / 5 - texrect.y,w,h * (texrect.y + texrect.h - (Endrect.y + OSIZE / 5)) / texrect.h };
		SDL_Rect rectt = { texrect.x,Endrect.y + OSIZE / 5, texrect.w,texrect.y + texrect.h - (Endrect.y + OSIZE / 5) };
		Drawpng(rend, tex, rects, rectt);
	}
	else if (texrect.y + texrect.h > Endrect.y + Endrect.h - OSIZE / 5) {
		int w = 0, h = 0;
		SDL_QueryTexture(tex, NULL, NULL, &w, &h);
		SDL_Rect rects = { 0,0,w,h * ((Endrect.y + Endrect.h - OSIZE / 5) - texrect.y - 5) / texrect.h };
		SDL_Rect rectt = { texrect.x,texrect.y, texrect.w,(Endrect.y + Endrect.h - OSIZE / 5) - texrect.y - 5 };
		Drawpng(rend, tex, rects, rectt);
	}
	else Drawpng(rend, tex, texrect);
}
void GAMEOVER_MENU::setSlidingbar(int all) {
	slidingbar.setBKWinmsg({ Endrect.x + Endrect.w - OSIZE / 4,Endrect.y + OSIZE / 20,0 }, OSIZE / 5, (Endrect.h - OSIZE / 10), { 0,0,0,255 });
	slidingbar.setLWinmsg({ Endrect.x + Endrect.w - OSIZE / 4,Endrect.y + OSIZE / 20,0 }, OSIZE / 5, (Endrect.h - OSIZE / 10) * (Endrect.h - OSIZE / 5 * 2) / all, { 255,255,255,255 });
	slidingbar.sethave();
}

void GAMEOVER_MENU::setThemestrs(SDL_Renderer* rend) {
	{
		string strt = u8"游戏结束";//1
		SDL_Texture* text = nullptr;
		while (!text)SetTTFTexture(rend, sets.returnfont_O2(), &text, strt, { 0,0,0,255 });
		Themetexts.emplace_back(text);
	}
	vector<string>strs = { u8"你输了",u8"你的阵营落败了，你输了",u8"你达成了所有胜利条件，你赢了",u8"你的阵营坚持到了最后，你赢了",
		u8"游戏时间：" + sets.returnContinueTime(),u8"游戏回合：" + to_string(numOfgame),u8"胜利条件：" };
	if (sets.returnGamemsg().mode == 1) {
		bool is = false;
		for (int i = 0; i < sets.returnEdtmsg().wins.size(); ++i) {
			if (sets.returnEdtmsg().wins[i].kind > 0) {
				string str = {};
				if (sets.returnEdtmsg().wins[i].kind == 11) str = u8"收集食物 ";
				else if (sets.returnEdtmsg().wins[i].kind == 12) str = u8"收集木材 ";
				else if (sets.returnEdtmsg().wins[i].kind == 13) str = u8"收集石材 ";
				else if (sets.returnEdtmsg().wins[i].kind == 14) str = u8"收集贝壳 ";
				else if (sets.returnEdtmsg().wins[i].kind == 15) str = u8"平民数量达 ";
				else if (sets.returnEdtmsg().wins[i].kind == 16) str = u8"建筑数量达 ";
				else if (sets.returnEdtmsg().wins[i].kind == 17) str = u8"占领地图区块超2/3";
				else if (sets.returnEdtmsg().wins[i].kind == 18) str = u8"摧毁所有民居";
				else if (sets.returnEdtmsg().wins[i].kind == 19) str = u8"摧毁所有建筑";
				else if (sets.returnEdtmsg().wins[i].kind == 20) str = u8"防守回合 ";
				if (sets.returnEdtmsg().wins[i].need) {
					if (sets.returnEdtmsg().wins[i].kind == 11 || sets.returnEdtmsg().wins[i].kind == 12 || sets.returnEdtmsg().wins[i].kind == 13 ||
						sets.returnEdtmsg().wins[i].kind == 14 || sets.returnEdtmsg().wins[i].kind == 15 ||
						sets.returnEdtmsg().wins[i].kind == 16 || sets.returnEdtmsg().wins[i].kind == 20)str += to_string(sets.returnEdtmsg().wins[i].value);
				}
				is = true;
				strs.emplace_back(u8"  " + str);
			}
		}
		if (!is) { strs.emplace_back(u8"无"); }
		is = false;
		strs.emplace_back(u8"附加失败条件:");
		for (int i = 0; i < sets.returnEdtmsg().wins.size(); ++i) {
			if (sets.returnEdtmsg().wins[i].kind < 0) {
				string str = {};
				if (sets.returnEdtmsg().wins[i].kind == -1) str = u8"任一资源项负增长且库存耗尽";
				else if (sets.returnEdtmsg().wins[i].kind == -2) str = u8"民居(主城与民房)全部损毁拆除";
				is = true;
				strs.emplace_back(u8"  " + str);
			}
		}
		if (!is) { strs.pop_back(); }
		if (sets.returnEdtmsg().aiBuildandUpgarde)strs.emplace_back(u8"允许人机发展");
		else strs.emplace_back(u8"禁止人机发展");
		if (sets.returnEdtmsg().playerBuildandUpgarde)strs.emplace_back(u8"允许玩家发展");
		else strs.emplace_back(u8"禁止玩家发展");
	}
	else if (sets.returnGamemsg().mode == 2) {
		for (int i : sets.returnGamemsg().WinCondition) {
			if (i == 1)strs.emplace_back(u8"    主城升至10级");
			else if (i == 2)strs.emplace_back(u8"    建筑数量突破60");
			else if (i == 3)strs.emplace_back(u8"    平民数量突破300");
			else if (i == 4)strs.emplace_back(u8"    坚持200回合");
		}
		if (sets.returnGamemsg().WinCondition.empty())strs.emplace_back(u8"  无尽模式");
	}
	else if (sets.returnGamemsg().mode == 3) {
		for (int i : sets.returnGamemsg().WinCondition) {
			if (i == 1)strs.emplace_back(u8"    摧毁所有敌对方主城");
			else if (i == 2)strs.emplace_back(u8"    摧毁敌对方所有建筑");
			else if (i == 3)strs.emplace_back(u8"    消灭敌对方所有单位");
		}
	}
	strs.emplace_back(u8"数据统计");
	for (string str : strs) {
		if (str.empty())continue;
		SDL_Texture* text = nullptr;
		while (!text)SetTTFTexture(rend, sets.returnfont_O4(), &text, str, { 0,0,0,255 });
		Themetexts.emplace_back(text);
	}
}
void GAMEOVER_MENU::setStaticstrs(SDL_Renderer* rend) {
	for (int n = 0; n < sets.returnPlayerAndCamp().camp.size(); ++n) {
		for (int m = 0; m < sets.returnPlayerAndCamp().camp[n].size(); ++m) {
			if (sets.returnGamemsg().mode == 2 && !sets.testCampTrue(sets.returnPlayerAndCamp().camp[n][m], sets.returnSelfmask()))continue;
			if (sets.returnGamemsg().mode == 1 && !sets.testCampTrue(sets.returnPlayerAndCamp().camp[n][m], sets.returnSelfmask()) && sets.returnEdtmsg().ModetwoCont) continue;
			Game_Statistics gm = sets.returnPlayersStatic(sets.returnPlayerAndCamp().camp[n][m] - 1);//18
			vector<string>strs = { u8"玩家" + to_string(sets.returnPlayerAndCamp().camp[n][m]) + (string)(sets.returnPlayerAndCamp().camp[n][m] == sets.returnSelfmask() ? u8"(您)" : u8""),
				u8"建造建筑：" + to_string(gm.build),u8"建筑拆除/被毁：" + to_string(gm.losebuild),u8"单位训练：" + to_string(gm.train),u8"单位遣散/死亡：" + to_string(gm.deadunit) ,u8"平民入住：" + to_string(gm.get_civilian),
				u8"平民离开/死亡：" + to_string(gm.dead_civilian) ,u8"摧毁敌方建筑：" + to_string(gm.des_building) ,u8"击杀敌方单位：" + to_string(gm.kill_unit),
				u8"获取食物：" + to_string(gm.get_food),u8"消耗食物：" + to_string(gm.used_food) ,u8"获取木材：" + to_string(gm.get_wood) ,u8"消耗木材：" + to_string(gm.used_wood),
				u8"获取石材：" + to_string(gm.get_stone) ,u8"消耗石材：" + to_string(gm.used_stone) ,u8"获取贝壳：" + to_string(gm.get_money),u8"消耗贝壳：" + to_string(gm.used_money),u8"环境改造：" + to_string(gm.tran_environment) };
			for (string str : strs) {
				if (str.empty())continue;
				SDL_Texture* text = nullptr;
				while (!text)SetTTFTexture(rend, sets.returnfont_O4(), &text, str, { 0,0,0,255 });
				statictexts.emplace_back(text);
			}
			playermasks.emplace_back(sets.returnPlayerAndCamp().camp[n][m]);
		}
	}
}
void GAMEOVER_MENU::SetMessage(SDL_Renderer* rend) {
	setThemestrs(rend);
	setStaticstrs(rend);
	buttons.Return = { Endrect.x + Endrect.w - OSIZE, Endrect.y + Endrect.h - OSIZE / 2 ,OSIZE,OSIZE / 2 };
}
//绘制游戏功能选项
void GAMEOVER_MENU::printFUNCTIONmessage(SDL_Renderer* rend) {
	SDL_Rect rect = { 0,2.5 * OSIZE,3 * OSIZE,OSIZE / 2 };
	Drawpng(rend, img_15, rect);
	rect.w = OSIZE / 2;
	if (highlightbuttons.gameContinue) Drawpng(rend, FuncsButton[1], rect);
	else Drawpng(rend, FuncsButton[0], rect);
	rect.x += OSIZE / 2;
	if (highlightbuttons.stopMenu) Drawpng(rend, FuncsButton[3], rect);
	else Drawpng(rend, FuncsButton[2], rect);
	rect.x += OSIZE / 2;
	if (highlightbuttons.drawMsg) Drawpng(rend, FuncsButton[5], rect);
	else Drawpng(rend, FuncsButton[4], rect);
}

void GAMEOVER_MENU::printGameStopmsg(SDL_Renderer* rend) {
	SDL_Rect rect = Stoprect;
	Drawpng(rend, img_9, rect);
	Drawprint(rend, sets.returnfont_O2(), u8"游戏选项", rect.x + rect.w / 2 - OSIZE, rect.y + OSIZE / 8, { 0,0,0,255 });
	rect.y += OSIZE / 4 * 3;
	if (highlightbuttons.Continue) Drawpng(rend, img_more_button[4], { rect.x + rect.w / 2 - OSIZE / 2, rect.y,OSIZE,OSIZE / 2 });
	else Drawpng(rend, img_more_button[3], { rect.x + rect.w / 2 - OSIZE / 2, rect.y,OSIZE,OSIZE / 2 });
	Drawprint(rend, sets.returnfont_O3(), u8"继续", rect.x + rect.w / 2 - OSIZE / 3, rect.y + OSIZE / 12, { 0,0,0,255 });
	rect.y += OSIZE / 4 * 3;
	if (highlightbuttons.Sets) Drawpng(rend, img_more_button[4], { rect.x + rect.w / 2 - OSIZE / 2, rect.y,OSIZE,OSIZE / 2 });
	else Drawpng(rend, img_more_button[3], { rect.x + rect.w / 2 - OSIZE / 2, rect.y,OSIZE,OSIZE / 2 });
	Drawprint(rend, sets.returnfont_O3(), u8"设置", rect.x + rect.w / 2 - OSIZE / 3, rect.y + OSIZE / 12, { 0,0,0,255 });
	rect.y += OSIZE / 4 * 3;
	if (highlightbuttons.Quit) Drawpng(rend, img_more_button[4], { rect.x + rect.w / 2 - OSIZE / 2, rect.y,OSIZE,OSIZE / 2 });
	else Drawpng(rend, img_more_button[3], { rect.x + rect.w / 2 - OSIZE / 2, rect.y,OSIZE,OSIZE / 2 });
	Drawprint(rend, sets.returnfont_O3(), u8"退出", rect.x + rect.w / 2 - OSIZE / 3, rect.y + OSIZE / 12, { 0,0,0,255 });
}
void GAMEOVER_MENU::printGAMEOVERmessage(SDL_Renderer* rend) {
	Drawpng(rend, img_9, Endrect);
	if (sets.returnGameFail()) {
		SDL_Rect rect = Endrect;
		rect.x += OSIZE / 5;
		int y = 0;
		if (slidingbar.returnhave()) rect.y = slidingbar.returnPrintPlace({ Endrect.x + OSIZE / 5,Endrect.y + OSIZE / 5,0 }, SlidH).y;
		else y = rect.y += OSIZE / 5;
		int w = 0, h = 0;
		for (int i = 0; i < Themetexts.size(); ++i) {
			if (i == 3 || i == 4)continue;
			if ((sets.returnGamemsg().mode == 1 || sets.returnGamemsg().mode == 2) && i == 2)continue;
			else if (sets.returnGamemsg().mode == 3 && i == 1)continue;
			SDL_QueryTexture(Themetexts[i], NULL, NULL, &w, &h);
			if (i == 0) {
				print_portion(rend, Themetexts[i], { Endrect.x + Endrect.w / 2 - OSIZE,rect.y,w,h });
				rect.y += h + OSIZE / 4;
			}
			else {
				print_portion(rend, Themetexts[i], { rect.x,rect.y,w,h });
				rect.y += h + 2;
			}
		}
		for (int num : playermasks) {
			rect.y += OSIZE / 4;
			for (int i = (num - 1) * 18; i < num * 18; ++i) {
				SDL_QueryTexture(statictexts[i], NULL, NULL, &w, &h);
				if (i % 18 == 0) {
					print_portion(rend, statictexts[i], { rect.x,rect.y,w,h });
					rect.y += h + 2;
				}
				if (i % 18 != 0) {
					if (i % 2 == 0) {
						print_portion(rend, statictexts[i], { rect.x + (int)(2.4 * OSIZE) ,rect.y,w,h });
						rect.y += h + 2;
					}
					else if (i % 2 == 1) {
						print_portion(rend, statictexts[i], { rect.x,rect.y,w,h });
					}
				}
			}
			rect.y += h + 2;
		}
		if (!slidingbar.returnhave()) if (rect.y - y > Endrect.h - OSIZE / 5 * 2) {
			setSlidingbar(rect.y - y);
			SlidH = rect.y - y;
		}

		if (!slidingbar.returnhave()) {
			if (highlightbuttons.overQuit) Drawpng(rend, img_more_button[4], buttons.Return);
			else Drawpng(rend, img_more_button[3], buttons.Return);
			Drawprint(rend, sets.returnfont_O3(), u8"退出", buttons.Return, { 0,0,0,255 });
		}
		else {
			SDL_Rect rec = buttons.Return;
			rec.x -= OSIZE / 4;
			if (highlightbuttons.overQuit) Drawpng(rend, img_more_button[4], rec);
			else Drawpng(rend, img_more_button[3], rec);
			Drawprint(rend, sets.returnfont_O3(), u8"退出", rec, { 0,0,0,255 });
		}
	}
	if (sets.returnGameWin()) {
		SDL_Rect rect = Endrect;
		rect.x += OSIZE / 5;
		int y = 0;
		if (slidingbar.returnhave()) rect.y = slidingbar.returnPrintPlace({ Endrect.x + OSIZE / 5,Endrect.y + OSIZE / 5,0 }, SlidH).y;
		else y = rect.y += OSIZE / 5;
		int w = 0, h = 0;
		for (int i = 0; i < Themetexts.size(); ++i) {
			if (i == 1 || i == 2)continue;
			if ((sets.returnGamemsg().mode == 1 || sets.returnGamemsg().mode == 2) && i == 4)continue;
			else if (sets.returnGamemsg().mode == 3 && i == 3)continue;
			SDL_QueryTexture(Themetexts[i], NULL, NULL, &w, &h);
			if (i == 0) {
				print_portion(rend, Themetexts[i], { Endrect.x + Endrect.w / 2 - OSIZE,rect.y,w,h });
				rect.y += h + OSIZE / 4;
			}
			else {
				print_portion(rend, Themetexts[i], { rect.x,rect.y,w,h });
				rect.y += h + 2;
			}
		}
		for (int num : playermasks) {
			rect.y += OSIZE / 4;
			for (int i = (num - 1) * 18; i < num * 18; ++i) {
				SDL_QueryTexture(statictexts[i], NULL, NULL, &w, &h);
				if (i % 18 == 0) {
					print_portion(rend, statictexts[i], { rect.x,rect.y,w,h });
					rect.y += h + 2;
				}
				if (i % 18 != 0) {
					if (i % 2 == 0) {
						print_portion(rend, statictexts[i], { rect.x + (int)(2.4 * OSIZE) ,rect.y,w,h });
						rect.y += h + 2;
					}
					else if (i % 2 == 1) {
						print_portion(rend, statictexts[i], { rect.x,rect.y,w,h });
					}
				}
			}
			rect.y += h + 2;
		}
		if (!slidingbar.returnhave()) if (rect.y - y > Endrect.h - OSIZE / 5 * 2) {
			setSlidingbar(rect.y - y);
			SlidH = rect.y - y;
		}

		if (!slidingbar.returnhave()) {
			if (highlightbuttons.overQuit) Drawpng(rend, img_more_button[4], buttons.Return);
			else Drawpng(rend, img_more_button[3], buttons.Return);
			Drawprint(rend, sets.returnfont_O3(), u8"退出", buttons.Return, { 0,0,0,255 });
		}
		else {
			SDL_Rect rec = buttons.Return;
			rec.x -= OSIZE / 4;
			if (highlightbuttons.overQuit) Drawpng(rend, img_more_button[4], rec);
			else Drawpng(rend, img_more_button[3], rec);
			Drawprint(rend, sets.returnfont_O3(), u8"退出", rec, { 0,0,0,255 });
		}
	}
	if (slidingbar.returnhave())slidingbar.DrawSlidingbar(rend);
}
void GAMEOVER_MENU::printASKmessage(SDL_Renderer* rend) {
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
		Drawprint(rend, sets.returnfont_O2(), u8"退出游戏", rect.x + rect.w / 2 - OSIZE, rect.y + OSIZE / 4, { 0,0,0,255 });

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
void GAMEOVER_MENU::printGamemessage(SDL_Renderer* rend) {
	Drawpng(rend, img_9, Endrect);
	SDL_Rect rect = Endrect;
	rect.x += OSIZE / 5;
	int y = 0;
	if (slidingbar.returnhave()) rect.y = slidingbar.returnPrintPlace({ Endrect.x + OSIZE / 5,Endrect.y + OSIZE / 5,0 }, SlidH).y;
	else y = rect.y += OSIZE / 5;
	int w = 0, h = 0;
	for (int i = 5; i < Themetexts.size(); ++i) {
		SDL_QueryTexture(Themetexts[i], NULL, NULL, &w, &h);
		print_portion(rend, Themetexts[i], { rect.x,rect.y,w,h });
		rect.y += h + 2;
	}
	for (int num : playermasks) {
		if (sets.testCampTrue(sets.returnSelfmask(), num)) {
			rect.y += OSIZE / 4;
			for (int i = (num - 1) * 18; i < num * 18; ++i) {
				SDL_QueryTexture(statictexts[i], NULL, NULL, &w, &h);
				if (i % 18 == 0) {
					print_portion(rend, statictexts[i], { rect.x,rect.y,w,h });
					rect.y += h + 2;
				}
				if (i % 18 != 0) {
					if (i % 2 == 0) {
						print_portion(rend, statictexts[i], { rect.x + (int)(2.4 * OSIZE) ,rect.y,w,h });
						rect.y += h + 2;
					}
					else if (i % 2 == 1) {
						print_portion(rend, statictexts[i], { rect.x,rect.y,w,h });
					}
				}
			}
			rect.y += h + 2;
		}
	}
	if (!slidingbar.returnhave()) if (rect.y - y > Endrect.h - OSIZE / 5 * 2) {
		setSlidingbar(rect.y - y);
		SlidH = rect.y - y;
	}

	if (!slidingbar.returnhave()) {
		if (highlightbuttons.msgClose) Drawpng(rend, img_more_button[4], buttons.Return);
		else Drawpng(rend, img_more_button[3], buttons.Return);
		Drawprint(rend, sets.returnfont_O3(), u8"返回", buttons.Return, { 0,0,0,255 });
	}
	else {
		SDL_Rect rec = buttons.Return;
		rec.x -= OSIZE / 4;
		if (highlightbuttons.msgClose) Drawpng(rend, img_more_button[4], rec);
		else Drawpng(rend, img_more_button[3], rec);
		Drawprint(rend, sets.returnfont_O3(), u8"返回", rec, { 0,0,0,255 });
	}
	if (slidingbar.returnhave())slidingbar.DrawSlidingbar(rend);
}

void GAMEOVER_MENU::FlashThemetexts(SDL_Renderer* rend) {
	SDL_DestroyTexture(Themetexts[5]);
	Themetexts[5] = nullptr;
	SetTTFTexture(rend, sets.returnfont_O4(), &Themetexts[5], u8"游戏时间：" + sets.returnContinueTime(), { 0,0,0,255 });
	SDL_DestroyTexture(Themetexts[6]);
	Themetexts[6] = nullptr;
	SetTTFTexture(rend, sets.returnfont_O4(), &Themetexts[6], u8"游戏回合：" + to_string(numOfgame), { 0,0,0,255 });
	if (sets.returnGamemsg().mode == 1) {
		vector<string>strs = {};
		bool is = false;
		for (int i = 0; i < sets.returnGameOvermsg().winmasks.size(); ++i) {
			string str = {};
			if (sets.returnGameOvermsg().winmasks[i] == 11) str = u8"收集食物 ";
			else if (sets.returnGameOvermsg().winmasks[i] == 12) str = u8"收集木材 ";
			else if (sets.returnGameOvermsg().winmasks[i] == 13) str = u8"收集石材 ";
			else if (sets.returnGameOvermsg().winmasks[i] == 14) str = u8"收集贝壳 ";
			else if (sets.returnGameOvermsg().winmasks[i] == 15) str = u8"平民数量达 ";
			else if (sets.returnGameOvermsg().winmasks[i] == 16) str = u8"建筑数量达 ";
			else if (sets.returnGameOvermsg().winmasks[i] == 17) str = u8"占领地图区块超2/3";
			else if (sets.returnGameOvermsg().winmasks[i] == 18) str = u8"摧毁所有民居";
			else if (sets.returnGameOvermsg().winmasks[i] == 19) str = u8"摧毁所有建筑";
			else if (sets.returnGameOvermsg().winmasks[i] == 20) str = u8"防守回合 ";
			if (sets.returnGameOvermsg().winmasks[i] != 17 && sets.returnGameOvermsg().winmasks[i] != 18 && sets.returnGameOvermsg().winmasks[i] != 19) {
				for (int n = 0; n < sets.returnEdtmsg().wins.size(); ++n)
					if (sets.returnEdtmsg().wins[n].kind == sets.returnGameOvermsg().winmasks[i]) {
						str += to_string(sets.returnEdtmsg().wins[n].value);
						break;
					}
			}
			if (sets.returnGameOvermsg().winCond[i])str += u8"(已完成)";
			is = true;
			strs.emplace_back(u8"  " + str);
		}
		if (!is) { strs.emplace_back(u8"无"); }
		is = false;
		strs.emplace_back(u8"附加失败条件:");
		for (int i = 0; i < sets.returnEdtmsg().wins.size(); ++i) {
			if (sets.returnEdtmsg().wins[i].kind < 0) {
				string str = {};
				if (sets.returnEdtmsg().wins[i].kind == -1) str = u8"任一资源项负增长且库存耗尽";
				else if (sets.returnEdtmsg().wins[i].kind == -2) str = u8"民居(主城与民房)全部损毁拆除";
				is = true;
				strs.emplace_back(u8"  " + str);
			}
		}
		if (!is) { strs.pop_back(); }
		if (sets.returnEdtmsg().aiBuildandUpgarde)strs.emplace_back(u8"允许人机发展");
		else strs.emplace_back(u8"禁止人机发展");
		if (sets.returnEdtmsg().playerBuildandUpgarde)strs.emplace_back(u8"允许玩家发展");
		else strs.emplace_back(u8"禁止玩家发展");
		strs.emplace_back(u8"数据统计");
		for (int i = 0; i < strs.size(); ++i) {
			SDL_DestroyTexture(Themetexts[Themetexts.size() - 1]);
			Themetexts.pop_back();
		}
		for (string str : strs) {
			if (str.empty())continue;
			SDL_Texture* text = nullptr;
			while (!text)SetTTFTexture(rend, sets.returnfont_O4(), &text, str, { 0,0,0,255 });
			Themetexts.emplace_back(text);
		}
	}
	else if (sets.returnGamemsg().mode == 2 && !sets.returnGamemsg().WinCondition.empty()) {
		vector<string>strs = {};
		for (int i : sets.returnGamemsg().WinCondition) {
			if (i == 1) {
				if (sets.returnWinCond_State(i))strs.emplace_back(u8"    主城升至10级(已完成)");
				else strs.emplace_back(u8"    主城升至10级");
			}
			else if (i == 2) {
				if (sets.returnWinCond_State(i))strs.emplace_back(u8"    建筑数量突破60(已完成)");
				else strs.emplace_back(u8"    建筑数量突破60");
			}
			else if (i == 3) {
				if (sets.returnWinCond_State(i))strs.emplace_back(u8"    平民数量突破300(已完成)");
				else strs.emplace_back(u8"    平民数量突破300");
			}
			else if (i == 4) {
				if (sets.returnWinCond_State(i))strs.emplace_back(u8"    坚持200回合(已完成)");
				else strs.emplace_back(u8"    坚持200回合");
			}
		}
		strs.emplace_back(u8"数据统计");
		for (int i = 0; i < strs.size(); ++i) {
			SDL_DestroyTexture(Themetexts[Themetexts.size() - 1]);
			Themetexts.pop_back();
		}
		for (string str : strs) {
			if (str.empty())continue;
			SDL_Texture* text = nullptr;
			while (!text)SetTTFTexture(rend, sets.returnfont_O4(), &text, str, { 0,0,0,255 });
			Themetexts.emplace_back(text);
		}
	}
}
void GAMEOVER_MENU::FlashStatictexts(SDL_Renderer* rend, vector<shared_ptr<PLAYERMESSAGE>>& players) {
	playermasks.clear();
	int mask = 0;
	for (int n = 0; n < sets.returnPlayerAndCamp().camp.size(); ++n) {
		for (int m = 0; m < sets.returnPlayerAndCamp().camp[n].size(); ++m) {
			if (sets.returnGamemsg().mode == 2 && !sets.testCampTrue(sets.returnPlayerAndCamp().camp[n][m], sets.returnSelfmask()))continue;
			if (sets.returnGamemsg().mode == 1 && !sets.testCampTrue(sets.returnPlayerAndCamp().camp[n][m], sets.returnSelfmask()) && sets.returnEdtmsg().ModetwoCont) continue;
			Game_Statistics gm = sets.returnPlayersStatic(sets.returnPlayerAndCamp().camp[n][m] - 1);//18
			vector<string>strs = { u8"玩家" + to_string(sets.returnPlayerAndCamp().camp[n][m]) + (string)(sets.returnPlayerAndCamp().camp[n][m] == sets.returnSelfmask() ? u8"(您)" : u8""),
				u8"建造建筑：" + to_string(gm.build),u8"建筑拆除/被毁：" + to_string(gm.losebuild),u8"单位训练：" + to_string(gm.train),u8"单位遣散/死亡：" + to_string(gm.deadunit) ,u8"平民入住：" + to_string(gm.get_civilian),
				u8"平民离开/死亡：" + to_string(gm.dead_civilian) ,u8"摧毁敌方建筑：" + to_string(gm.des_building) ,u8"击杀敌方单位：" + to_string(gm.kill_unit),
				u8"获取食物：" + to_string(gm.get_food),u8"消耗食物：" + to_string(gm.used_food) ,u8"获取木材：" + to_string(gm.get_wood) ,u8"消耗木材：" + to_string(gm.used_wood),
				u8"获取石材：" + to_string(gm.get_stone) ,u8"消耗石材：" + to_string(gm.used_stone) ,u8"获取贝壳：" + to_string(gm.get_money),u8"消耗贝壳：" + to_string(gm.used_money) ,u8"环境改造：" + to_string(gm.tran_environment) };
			for (int i = 0; i < players.size(); ++i) {
				if (sets.testCampTrue(players[i]->returnfri(), sets.returnSelfmask()) && players[i]->returnfri() == sets.returnPlayerAndCamp().camp[n][m]) {
					if (players[i]->returnplayerDid())strs[0] += "(战败)";
					break;
				}
			}
			for (string str : strs) {
				if (str.empty()) {
					mask++;
					continue;
				}
				SDL_DestroyTexture(statictexts[mask]);
				statictexts[mask] = nullptr;
				SetTTFTexture(rend, sets.returnfont_O4(), &statictexts[mask], str, { 0,0,0,255 });
				mask++;
			}
			playermasks.emplace_back(sets.returnPlayerAndCamp().camp[n][m]);
		}
	}
}

void GAMEOVER_MENU::TestClick(SDL_Renderer* rend, RBP rbp, int wheel) {
	if (wheel) { slidingbar.setDTH_b2(wheel * 8); return; }
	if (rbp.num == 1) {
		if (print == 1) {
			if (equalRBPs(rbp, { Stoprect.x + Stoprect.w / 2 - OSIZE / 2, Stoprect.y + OSIZE / 4 * 3,OSIZE,OSIZE / 2 })) {
				musicer.playsound(1);
				print = 0;
			}
			else if (equalRBPs(rbp, { Stoprect.x + Stoprect.w / 2 - OSIZE / 2, Stoprect.y + OSIZE / 4 * 6,OSIZE,OSIZE / 2 })) {
				musicer.playsound(2);
				printproject = 1;
				sets.setPrintState(true);
			}
			else if (equalRBPs(rbp, { Stoprect.x + Stoprect.w / 2 - OSIZE / 2, Stoprect.y + OSIZE / 4 * 9,OSIZE,OSIZE / 2 })) {
				musicer.playsound(2);
				printASKmessage(rend);
			}
		}
		else if (print == 2) {
			if (slidingbar.returnhave()) {
				SDL_Rect rec = buttons.Return;
				rec.x -= OSIZE / 4;
				if (equalRBPs(rbp, rec)) {
					musicer.playsound(1);
					away = true;
				}
				else if (slidingbar.chargeMouserbp(rbp)) {
					musicer.playsound(1);
					mousemove = true;
				}
			}
			else {
				if (equalRBPs(rbp, buttons.Return)) {
					musicer.playsound(1);
					away = true;
				}
			}
		}
		else if (print == 3) {
			if (slidingbar.returnhave()) {
				SDL_Rect rec = buttons.Return;
				rec.x -= OSIZE / 4;
				if (equalRBPs(rbp, rec)) { musicer.playsound(1); print = 0; slidingbar.clearmsg(); }
				if (slidingbar.chargeMouserbp(rbp)) {
					musicer.playsound(1);
					mousemove = true;
				}
			}
			else {
				if (equalRBPs(rbp, buttons.Return)) { musicer.playsound(1); print = 0; slidingbar.clearmsg(); }
			}
		}
	}
	else if (rbp.num == 2) {
		if (print == 2) {
			if (slidingbar.returnhave()) {
				if (mousemove)slidingbar.setDTH(true, rbp.y);
				SDL_Rect rec = buttons.Return;
				rec.x -= OSIZE / 4;
				if (equalRBPs(rbp, rec)) { highlightbuttons = {}; highlightbuttons.overQuit = true; }
				else highlightbuttons = {};
			}
			else {
				if (equalRBPs(rbp, buttons.Return)) { highlightbuttons = {}; highlightbuttons.overQuit = true; }
				else highlightbuttons = {};
			}
		}
		else if (print == 3) {
			if (slidingbar.returnhave()) {
				if (mousemove)slidingbar.setDTH(true, rbp.y);
				SDL_Rect rec = buttons.Return;
				rec.x -= OSIZE / 4;
				if (equalRBPs(rbp, rec)) { highlightbuttons = {}; highlightbuttons.msgClose = true; }
				else if (highlightbuttons.drawMsg) highlightbuttons.drawMsg = false;
				else highlightbuttons = {};
			}
			else {
				if (equalRBPs(rbp, buttons.Return)) { highlightbuttons = {}; highlightbuttons.msgClose = true; }
				else if (highlightbuttons.drawMsg) highlightbuttons.drawMsg = false;
				else highlightbuttons = {};
			}
		}
		else if (print == 1) {
			if (equalRBPs(rbp, { Stoprect.x + Stoprect.w / 2 - OSIZE / 2, Stoprect.y + OSIZE / 4 * 3,OSIZE,OSIZE / 2 })) {
				highlightbuttons = {};
				highlightbuttons.Continue = true;
			}
			else if (equalRBPs(rbp, { Stoprect.x + Stoprect.w / 2 - OSIZE / 2, Stoprect.y + OSIZE / 4 * 6,OSIZE,OSIZE / 2 })) {
				highlightbuttons = {};
				highlightbuttons.Sets = true;
			}
			else if (equalRBPs(rbp, { Stoprect.x + Stoprect.w / 2 - OSIZE / 2, Stoprect.y + OSIZE / 4 * 9,OSIZE,OSIZE / 2 })) {
				highlightbuttons = {};
				highlightbuttons.Quit = true;
			}
			else highlightbuttons = {};
		}
	}
	else if (rbp.num == 3) {
		if (print == 2 || print == 3) {
			if (slidingbar.returnhave() && mousemove) { mousemove = false; slidingbar.setDTH(false); }
		}
	}
}

void GAMEOVER_MENU::SetPrint(SDL_Renderer* rend, vector<shared_ptr<PLAYERMESSAGE>>& players, int mod) {
	print = mod;
	if (mod == 2) {
		FlashThemetexts(rend);
		FlashStatictexts(rend, players);
		sets.setEndTime();
	}
	else if (mod == 3) {
		FlashThemetexts(rend);
		FlashStatictexts(rend, players);
	}
}
int GAMEOVER_MENU::returnPrint() {
	return print;
}
void GAMEOVER_MENU::SetPrintProject() {
	printproject = 0;
}
int GAMEOVER_MENU::returnPrintProject() {
	return printproject;
}
void GAMEOVER_MENU::SetAway(bool y) {
	away = y;
}
bool GAMEOVER_MENU::returnAway() {
	return away;
}

void GAMEOVER_MENU::DesRes() {
	for (int i = 0; i < statictexts.size(); ++i)if (statictexts[i]) SDL_DestroyTexture(statictexts[i]);
	for (int i = 0; i < Themetexts.size(); ++i)if (Themetexts[i]) SDL_DestroyTexture(Themetexts[i]);
}



void GAMING::SetTTFprint(SDL_Renderer* rend) {
	SetTTFTexture(rend, sets.returnfont_O4(), &text[0], u8"光标坐标:(" + to_string((NXN - sets.returnMapmsg().XD - sets.returnMapmsg().CPX * SIZE) / SIZE + 1)
		+ u8"," + to_string((NYN - sets.returnMapmsg().YD - sets.returnMapmsg().CPY * SIZE) / SIZE + 1) + u8")", { 255,255,255,255 });
	SetTTFTexture(rend, sets.returnfont_O4(), &text[1], u8"地图种子:" + to_string(sets.returnGamemsg().seed), { 255,255,255,255 });
	SetTTFTexture(rend, sets.returnfont_O4(), &text[2], u8"地图元素数量统计:", { 255,255,255,255 });
	SetTTFTexture(rend, sets.returnfont_O4(), &text[3], u8"总数:" + to_string(sets.returnMapmsg().MAPSIZEX * sets.returnMapmsg().MAPSIZEY), { 255,255,255,255 });
	SetTTFTexture(rend, sets.returnfont_O4(), &text[4], u8"平原:" + to_string(sets.returnMapKind(0)), { 255,255,255,255 });
	SetTTFTexture(rend, sets.returnfont_O4(), &text[5], u8"森林:" + to_string(sets.returnMapKind(1)), { 255,255,255,255 });
	SetTTFTexture(rend, sets.returnfont_O4(), &text[6], u8"山地:" + to_string(sets.returnMapKind(2)), { 255,255,255,255 });
	SetTTFTexture(rend, sets.returnfont_O4(), &text[7], u8"河流:" + to_string(sets.returnMapKind(3)), { 255,255,255,255 });
	SetTTFTexture(rend, sets.returnfont_O4(), &text[8], u8"沙漠:" + to_string(sets.returnMapKind(4)), { 255,255,255,255 });
	SetTTFTexture(rend, sets.returnfont_O4(), &text[9], u8"海洋:" + to_string(sets.returnMapKind(5)), { 255,255,255,255 });
	SetTTFTexture(rend, sets.returnfont_O4(), &text[10], u8"区块信息显示格式:", { 255,255,255,255 });
	SetTTFTexture(rend, sets.returnfont_O4(), &text[11], u8"区块类型/建筑类型", { 255,255,255,255 });
	SetTTFTexture(rend, sets.returnfont_O4(), &text[12], u8"区块代价/兵种类型", { 255,255,255,255 });
	SetTTFTexture(rend, sets.returnfont_O4(), &text[13], u8"视野状态/阵营标识", { 255,255,255,255 });
}
void GAMING::ChargeTTF(SDL_Renderer* rend) {
	if (TTF_Message.mousepx != (NXN - sets.returnMapmsg().XD - sets.returnMapmsg().CPX * SIZE) / SIZE + 1 || TTF_Message.mousepy != (NYN - sets.returnMapmsg().YD - sets.returnMapmsg().CPY * SIZE) / SIZE + 1) {
		TTF_Message.mousepx = (NXN - sets.returnMapmsg().XD - sets.returnMapmsg().CPX * SIZE) / SIZE + 1;
		TTF_Message.mousepy = (NYN - sets.returnMapmsg().YD - sets.returnMapmsg().CPY * SIZE) / SIZE + 1;
		SDL_DestroyTexture(text[0]);
		text[0] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O4(), &text[0], u8"光标坐标:(" + to_string((NXN - sets.returnMapmsg().XD - sets.returnMapmsg().CPX * SIZE) / SIZE + 1)
			+ u8"," + to_string((NYN - sets.returnMapmsg().YD - sets.returnMapmsg().CPY * SIZE) / SIZE + 1) + u8")", { 255,255,255,255 });
	}
	if (TTF_Message.mknum[0] != sets.returnMapKind(0)) {
		TTF_Message.mknum[0] = sets.returnMapKind(0);
		SDL_DestroyTexture(text[4]);
		text[4] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O4(), &text[4], u8"平原:" + to_string(sets.returnMapKind(0)), { 255,255,255,255 });
	}
	if (TTF_Message.mknum[1] != sets.returnMapKind(1)) {
		TTF_Message.mknum[1] = sets.returnMapKind(1);
		SDL_DestroyTexture(text[5]);
		text[5] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O4(), &text[5], u8"森林:" + to_string(sets.returnMapKind(1)), { 255,255,255,255 });
	}
	if (TTF_Message.mknum[2] != sets.returnMapKind(2)) {
		TTF_Message.mknum[2] = sets.returnMapKind(2);
		SDL_DestroyTexture(text[6]);
		text[6] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O4(), &text[6], u8"山地:" + to_string(sets.returnMapKind(2)), { 255,255,255,255 });
	}
	if (TTF_Message.mknum[3] != sets.returnMapKind(3)) {
		TTF_Message.mknum[3] = sets.returnMapKind(3);
		SDL_DestroyTexture(text[7]);
		text[7] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O4(), &text[7], u8"河流:" + to_string(sets.returnMapKind(3)), { 255,255,255,255 });
	}
	if (TTF_Message.mknum[4] != sets.returnMapKind(4)) {
		TTF_Message.mknum[4] = sets.returnMapKind(4);
		SDL_DestroyTexture(text[8]);
		text[8] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O4(), &text[8], u8"沙漠:" + to_string(sets.returnMapKind(4)), { 255,255,255,255 });
	}
	if (TTF_Message.mknum[5] != sets.returnMapKind(5)) {
		TTF_Message.mknum[5] = sets.returnMapKind(5);
		SDL_DestroyTexture(text[9]);
		text[9] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O4(), &text[9], u8"海洋:" + to_string(sets.returnMapKind(5)), { 255,255,255,255 });
	}
}

void GAMING::changeMAPmessage(int wheel) {
	sets.setDifValueRBP({ sets.returnMapmsg().MAPSIZEX < sets.returnMapmsg().NW ? sets.returnMapmsg().NW - sets.returnMapmsg().MAPSIZEX : 0,
			sets.returnMapmsg().MAPSIZEY < sets.returnMapmsg().NT ? sets.returnMapmsg().NT - sets.returnMapmsg().MAPSIZEY : 0,0 });
	sets.setWinSizeRBP();
	sets.setDRBP({ 3 * OSIZE,0,0 });
	sets.setNRBP({});
	sets.setURBP({});
	SIZE = OSIZE;
	sets.setMapmessage();
	return;
}

void GAMING::SetNumttf(SDL_Renderer* rend) {
	for (int i = 0; i < 15; ++i) {
		SetTTFTexture(rend, sets.returnfont_O4(), &numbers[i], to_string(i), { 0,0,0,255 });
	}
}
void GAMING::Drawprints_little(SDL_Renderer* rend, vector<string> str, int x, int y) {//该功能极对口，慎搬运使用
	int wnum = 0;
	int tnum = 0;
	for (string s : str) {
		int num = stoi(s);
		if (num >= 0 && num < 15)Drawprint_Quick(rend, numbers[num], x + OSIZE / 5 * 2 * wnum, y + OSIZE / 4 * tnum);
		else Drawprint(rend, sets.returnfont_O5(), "-", { x + OSIZE / 5 * 2 * wnum, y + OSIZE / 4 * tnum,OSIZE / 5 * 2,OSIZE / 5 }, { 0,0,0,255 });
		tnum++;
		if (tnum == 3) {
			wnum++;
			tnum = 0;
		}
	}
}

GAMING::GAMING(SDL_Window* win, SDL_Renderer* rend) {
	//游戏开始
	{
		{
			if (sets.returnGamemsg().mode == 1) {
				Game_savename = sets.GetCurrentDateTime();
				filecontroller.LoadCustomMap(m, playersContainer, GTU(sets.returnGamemsg().arname), playernums);
				if (!sets.returnEdtmsg().isLockmap)sets.setGame_Name(Game_savename);
				sets.setGameOver_Mask({});
			}
			else if (sets.returnGamemsg().mode == 2) {
				Game_savename = sets.GetCurrentDateTime();
				if (sets.returnGamemsg().mode_CreateMap == 3) {
					filecontroller.LoadCustomMap(m, playersContainer, sets.returnGamemsg().arname, playernums);
					sets.setGame_Name(Game_savename);
				}
				else {
					mapcreater.CusCreateMap(m, rivers, 0);//CreateMap();//地图生成模式设置
					sets.PushAGameStatistic();
					playersContainer.emplace_back(make_shared<PLAYER>(m, playernums, playernums));
					playernums++;
					playersContainer.emplace_back(make_shared<PLAYER_AI>(playernums, playernums));
					{
						Player_Camp camp;
						for (int i = 0; i < playersContainer.size(); ++i) {
							camp.Playernums.emplace_back(playersContainer[i]->returnfri());
							vector<int>vec = { playersContainer[i]->returnfri() };
							camp.camp.emplace_back(vec);
						}
						sets.setPlayerAndCamp(camp);
						sets.setSelf(1);
					}
				}
			}
			else if (sets.returnGamemsg().mode == 3) {
				Game_savename = sets.GetCurrentDateTime();
				if (sets.returnGamemsg().mode_CreateMap == 3) {
					filecontroller.LoadCustomMap(m, playersContainer, sets.returnGamemsg().arname, playernums);
					sets.setGame_Name(Game_savename);
				}
				else {
					mapcreater.CusCreateMap(m, rivers, 0); //CreateMap();//地图生成模式设置
					for (int i = 1; i <= sets.returnPlayerAndCamp().Playernums.size(); ++i) {
						sets.PushAGameStatistic();
						if (sets.returnPlayerAndCamp().self_mask == i) {
							playersContainer.emplace_back(make_shared<PLAYER>(m, i, i));
						}
						else {
							playersContainer.emplace_back(make_shared<PLAYER_AI>(m, i, i));
						}
					}
					playernums = sets.returnPlayerAndCamp().Playernums.size();
				}
			}
			else if (sets.returnGamemsg().mode == 4) {
				Game_savename = sets.returnGamemsg().arname;
				filecontroller.LoadGame(m, playersContainer, Game_savename, playernums);
			}
		}
		SetTTFprint(rend);
		SetNumttf(rend);
		if (sets.returnGamemsg().mode != 1) changeMAPmessage(0);
		minimap.Set_minimap_msg(rend);
		sets.setStartTime();
		menu.SetMessage(rend);
		musicer.setPlayBGMStatus_playing();
		sets.chatbar.SetChatMsg(rend);
	}
	musicer.playsound(3);
	bool r = false;

	while (1) {
		if (sets.returnQuitGameState())break;
		QueryPerformanceCounter(&endCount);
		startCount = endCount;

		MousePlace = { 0,0,-1 };
		ChargeTTF(rend);
		canvas.SetRenderTargetToCanvas(rend);
		SDL_GetMouseState(&mouse_rbp.x, &mouse_rbp.y);
		sets.get_TrueRetio_rbp(mouse_rbp);
		while (SDL_PollEvent(&event_m)) {
			bool br = false;
			NXN = mouse_rbp.x, NYN = mouse_rbp.y;
			switch (event_m.type) {
			case SDL_QUIT: {
				while (1) {
					if (AIok && !r) {
						sets.ClearGameset();
						sets.setQuitGameState(true);
						for (int i = 0; i < 14; ++i) SDL_DestroyTexture(text[i]);
						musicer.setPlayBGMStatus_menu();
						for (int i = 0; i < playersContainer.size(); ++i)playersContainer[i]->ClearResource(m);
						playersContainer.clear();
						minimap.DestroyRecourse();
						menu.DesRes();
						sets.chatbar.DestroyChatMsgs();
						return;
					}
					else SDL_Delay(20);
				}
			}
			case SDL_WINDOWEVENT: {
				if (event_m.window.event == SDL_WINDOWEVENT_LEAVE) {
					minimap.setLMmove(false);
					mouse_move = false;
					sets.setNRBP({});
					_choice = false;
				}
				else if (event_m.window.event == SDL_WINDOWEVENT_RESIZED) {
					int w = 0, h = 0;
					SDL_GetWindowSize(win, &w, &h);
					sets.setWinSize(w, h);
				}
				break;
			}
			case SDL_MOUSEWHEEL: {
				SDL_GetMouseState(&mouse_rbp.x, &mouse_rbp.y);
				sets.get_TrueRetio_rbp(mouse_rbp);
				if (menu.returnPrint()) {
					if (menu.returnPrint() == 2 || menu.returnPrint() == 3)menu.TestClick(rend, mouse_rbp, event_m.wheel.y * 5);
					else if (menu.returnPrintProject() == 1) { sets.TestClickRBP(mouse_rbp, event_m.wheel.y * 10); }
				}
				else if (mouse_rbp.x <= 3 * OSIZE) {
					for (int i = 0; i < playersContainer.size(); ++i)if (playersContainer[i]->TestUnitMessageOpen()) {
						if (playersContainer[i]->TestUnitOnlyOpen())playersContainer[i]->TestClick_Choisecunit(rend, m, mouse_rbp, event_m.wheel.y);
						else playersContainer[i]->TestClick_munit(mouse_rbp, event_m.wheel.y);
						break;
					}
					sets.chatbar.TestCharbarFuncs(rend, mouse_rbp, event_m.wheel.y * 5);
				}
				else {
					if (mouse_rbp.x > 3 * OSIZE && !minimap.getIsLookingallofMap()) {
						SIZE += event_m.wheel.y * 5;
						int num = 0;
						if (SIZE > sets.returnMapmsg().MSIZE) SIZE = sets.returnMapmsg().MSIZE;
						else if (SIZE < sets.returnMapmsg().LSIZE)SIZE = sets.returnMapmsg().LSIZE;
						sets.setMapmessageAgain(SIZE - sets.returnMapmsg().DSIZE);
						minimap.Set_minimap_msgAgain();
					}
				}
				break;
			}
			case SDL_KEYDOWN: {
				if (event_m.key.keysym.sym == SDLK_ESCAPE) {
					if (menu.returnPrint() != 1) { musicer.playsound(2); menu.SetPrint(rend, playersContainer, 1); }
					else { menu.SetPrint(rend, playersContainer, 0); }
				}
				else if (event_m.key.keysym.sym == SDLK_TAB) {
					printmsgOfMap = !printmsgOfMap;
					if (sets.returnsetmsg().print_way)print_way = !print_way;
					else print_way = false;
					//for (int i = 0; i < playersContainer.size(); ++i) { playersContainer[i]->printhumans(); }
				}
				else if (event_m.key.keysym.sym == SDLK_RETURN) {
					if (sets.chatbar.TestCharbarInput()) {
						sets.chatbar.GetChars();
						SDL_FlushEvent(SDL_TEXTEDITING);
						SDL_FlushEvent(SDL_TEXTINPUT);
					}
				}
				else if (event_m.key.keysym.sym == SDLK_BACKSPACE) {
					if (sets.chatbar.TestCharbarInput()) textedt.BackChar(rend);
				}
				//else if (event_m.key.keysym.sym == SDLK_e) {
				//	for (int i = 0; i < playersContainer.size(); ++i) {
				//		playersContainer[i]->Del_ChoiceUnit(m);
				//	}
				//}
				else if (event_m.key.keysym.sym == SDLK_r) {
					for (int i = 0; i < playersContainer.size(); ++i) {
						if (playersContainer[i]->returnfri() == sets.returnSelfmask()) {
							auto ping = dynamic_cast<PLAYER*>(playersContainer[i].get());
							if (ping && !r) {
								ping->GetWorkers(m, r);
								r = true;
							}
							break;
						}
					}
				}
				else if (event_m.key.keysym.sym == SDLK_F1) { 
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
				{
					//以下为玩家操作模式设置
					bool choice = false;
					for (int i = 0; i < playersContainer.size(); ++i)
						if (playersContainer[i]->returnfri() == sets.returnSelfmask()) {
							auto ping = dynamic_cast<PLAYER*>(playersContainer[i].get());
							if (ping) {
								if (ping->TestUnitChoice())choice = true;
								break;
							}
						}
					if (choice) {
						for (int i = 0; i < playersContainer.size(); ++i) {
							if (playersContainer[i]->returnKIND() == "玩家") {
								auto ping = dynamic_cast<PLAYER*>(playersContainer[i].get());
								if (ping != nullptr) {
									if (event_m.key.keysym.sym == SDLK_1) ping->TestClick(m, mouse_rbp, 0, 1);
									else if (event_m.key.keysym.sym == SDLK_2) ping->TestClick(m, mouse_rbp, 0, 2);
									else if (event_m.key.keysym.sym == SDLK_3) ping->TestClick(m, mouse_rbp, 0, 3);
									else if (event_m.key.keysym.sym == SDLK_4) ping->TestClick(m, mouse_rbp, 0, 4);
								}
								break;
							}
						}
					}
					else {
						if (event_m.key.keysym.sym == SDLK_1) {
							for (int i = 0; i < playersContainer.size(); ++i) {
								if (playersContainer[i]->returnKIND() == "玩家") {
									auto ping = dynamic_cast<PLAYER*>(playersContainer[i].get());
									if (ping != nullptr) ping->SetChoiceMode(1);
									break;
								}
							}
						}
						else if (event_m.key.keysym.sym == SDLK_2) {
							for (int i = 0; i < playersContainer.size(); ++i) {
								if (playersContainer[i]->returnKIND() == "玩家") {
									auto ping = dynamic_cast<PLAYER*>(playersContainer[i].get());
									if (ping != nullptr) ping->SetChoiceMode(2);
									break;
								}
							}
						}
						else if (event_m.key.keysym.sym == SDLK_3) {
							for (int i = 0; i < playersContainer.size(); ++i) {
								if (playersContainer[i]->returnKIND() == "玩家") {
									auto ping = dynamic_cast<PLAYER*>(playersContainer[i].get());
									if (ping != nullptr) ping->SetChoiceMode(0);
									break;
								}
							}
						}
					}
					if (event_m.key.keysym.sym == SDLK_q) {
						for (int i = 0; i < playersContainer.size(); ++i) {
							if (playersContainer[i]->returnKIND() == "玩家") {
								auto ping = dynamic_cast<PLAYER*>(playersContainer[i].get());
								if (ping != nullptr) if (ping->TestUnitChoice())ping->ClearClickTest();
								break;
							}
						}
					}
				}
				break;
			}
			case SDL_TEXTEDITING: {
				if (sets.chatbar.TestCharbarInput()) {

				}
				break;
			}
			case SDL_TEXTINPUT: {
				if (!menu.returnPrint()) {
					if (sets.chatbar.TestCharbarInput()) {
						textedt.AddChars(rend, event_m.text.text);
						SDL_FlushEvent(SDL_TEXTEDITING);
						SDL_FlushEvent(SDL_TEXTINPUT);
					}
				}
				break;
			}
			case SDL_MOUSEBUTTONDOWN: {
				mouse_rbp = { event_m.button.x,event_m.button.y ,1 };
				sets.get_TrueRetio_rbp(mouse_rbp);
				if (menu.returnPrint()) {
					if (!menu.returnPrintProject())menu.TestClick(rend, mouse_rbp);
					else if (menu.returnPrintProject() == 1) {
						sets.TestClickRBP(mouse_rbp);
						if (!sets.returnPrintState())menu.SetPrintProject();
					}
				}
				else {
					RBP mouse_rbpt = mouse_rbp;
					sets.get_CorrectWin_rbp(mouse_rbpt);
					sets.setURBP({ (mouse_rbpt.x - sets.returnMapmsg().XD - sets.returnMapmsg().CPX * SIZE) / SIZE ,
						(mouse_rbpt.y - sets.returnMapmsg().YD - sets.returnMapmsg().CPY * SIZE) / SIZE ,0 });
					if (event_m.button.button == 1) {
						if (sets.drawmsgs.have && sets.drawmsgs.shave() && sets.drawmsgs.slid.slidingbar.chargeMouserbp(mouse_rbp)) { musicer.playsound(1); sets.drawmsgs.cmove(true); }
						minimap.MINIMAPFuncs({ mouse_rbp.x,mouse_rbp.y,0 });//小地图功能按键条件判断代码块
						sets.chatbar.TestCharbarFuncs(rend, mouse_rbp);//聊天栏功能按键条件判断
						for (int i = 0; i < playersContainer.size(); ++i) {
							if (sets.returnSelfmask() == playersContainer[i]->returnfri()) {
								auto ping = dynamic_cast<PLAYER*>(playersContainer[i].get());
								if (ping != nullptr) ping->TestFuncSecClick();
							}
							if (playersContainer[i]->TestUnitMessageOpen()) {
								if (sets.returnSelfmask() == playersContainer[i]->returnfri()) {
									if (playersContainer[i]->TestUnitOnlyOpen())playersContainer[i]->TestClick_Choisecunit(rend, m, mouse_rbp);
									else playersContainer[i]->TestClick_munit(mouse_rbp);
								}
								break;
							}
						}
						if (mouse_rbp.x >= 3 * OSIZE) {
							MAPLOCK_UNIQUE;
							if (m[sets.returnURBP().y][sets.returnURBP().x].army_num != 0 || m[sets.returnURBP().y][sets.returnURBP().x].build_num != 0) {
								MAPUNLOCK;
								for (int i = 0; i < playersContainer.size(); ++i) playersContainer[i]->TestDrawUnitMessages(m, sets.returnURBP());
							}
							else MAPUNLOCK;
							for (int i = 0; i < playersContainer.size(); ++i) {
								if (sets.returnSelfmask() == playersContainer[i]->returnfri()) {
									auto ping = dynamic_cast<PLAYER*>(playersContainer[i].get());
									if (ping != nullptr) {
										ping->TestClick(m, mouse_rbp);
									}
									break;
								}
							}
							for (int i = 0; i < playersContainer.size(); ++i) {
								if (playersContainer[i]->TestUnitMessageOpen()) {
									playersContainer[i]->TestDrawUnitMessages(m, sets.returnURBP());
									break;
								}
							}
						}
						if (mouse_rbp.x < 3 * OSIZE) {//功能实现
							if (NXN >= 0 && NXN <= OSIZE / 2 && NYN >= 2.5 * OSIZE && NYN <= 3 * OSIZE && AIok && !r && Player_cont) {
								for (int i = 0; i < playersContainer.size(); ++i) {
									if (playersContainer[i]->returnfri() == sets.returnSelfmask()) {
										auto ping = dynamic_cast<PLAYER*>(playersContainer[i].get());
										if (ping != nullptr) {
											if (ping->returngm() + 1 == numOfgame) {
												musicer.playsound(1);
												Player_cont = false;
												br = true;
												AIok = false;
												AILock = true;
												nowplaying++;//点击下一回合，玩家回合结束，所有玩家均执行完毕则完全进入下一回合
												if (sets.returnGamemsg().mode == 3 || sets.returnPlayersStaticValue() > 1)sets.chatbar.PushChar(u8"等待其他玩家操作", 1, 0, {});
												ping->addUnitActionnum();
												ping->addGamenum();
												ping->setBuildingnum();
												ping->FlashMsg(m);
												ping->FlashHighLightRBP();
												_choice = false;
											}
										}
									}
								}
							}//回合计数
							if (NXN >= OSIZE / 2 && NXN <= OSIZE && NYN > 2.5 * OSIZE && NYN <= 3 * OSIZE) {
								musicer.playsound(2);
								menu.SetPrint(rend, playersContainer, 1);
							}
							if (NXN >= OSIZE && NXN <= OSIZE / 2 * 3 && NYN > 2.5 * OSIZE && NYN <= 3 * OSIZE) {
								musicer.playsound(2);
								menu.SetPrint(rend, playersContainer, 3);
							}

						}
						break;
					}
					else if (event_m.button.button == 3) {
						if (mouse_rbp.x >= 0 && mouse_rbp.x < 3 * OSIZE - OSIZE / 4 && mouse_rbp.y >= 0 && mouse_rbp.y <= 2.5 * OSIZE && !minimap.getKeepNomove()) {
							minimap.setCameraMove({ mouse_rbp.x,mouse_rbp.y,0 });
							break;
						}
						if (mouse_rbp.x >= 3 * OSIZE) {
							sets.setNRBP({ mouse_rbp.x ,mouse_rbp.y ,0 });
							_choice = false;//地图元素光标显示
							mouse_move = true;
						}
						break;
					}
				}
				break;
			}
			case SDL_MOUSEMOTION: {
				mouse_rbp = { event_m.button.x,event_m.button.y ,2 };
				sets.get_TrueRetio_rbp(mouse_rbp);
				if (sets.drawmsgs.have && sets.drawmsgs.shave() && sets.drawmsgs.mmove())sets.drawmsgs.smove(mouse_rbp.y); 
				else if (menu.returnPrint()) {
					if (!menu.returnPrintProject())menu.TestClick(rend, mouse_rbp);
					else if (menu.returnPrintProject() == 1)sets.TestClickRBP(mouse_rbp);
				}
				else {
					RBP mouse_rbpt = mouse_rbp;
					sets.get_CorrectWin_rbp(mouse_rbpt);
					sets.setURBP({ (mouse_rbpt.x - sets.returnMapmsg().XD - sets.returnMapmsg().CPX * SIZE) / SIZE ,
						(mouse_rbpt.y - sets.returnMapmsg().YD - sets.returnMapmsg().CPY * SIZE) / SIZE ,0 });
					minimap.SetCameraMessage({ mouse_rbp.x,mouse_rbp.y,0 });//小地图视角拖动
					sets.chatbar.TestCharbarFuncs(rend, mouse_rbp);
					for (int i = 0; i < playersContainer.size(); ++i)
						if (playersContainer[i]->TestUnitMessageOpen() && sets.returnSelfmask() == playersContainer[i]->returnfri()) {
							if (playersContainer[i]->TestUnitOnlyOpen())playersContainer[i]->TestClick_Choisecunit(rend, m, mouse_rbp);
							else playersContainer[i]->TestClick_munit(mouse_rbp);
							break;
						}
					if (mouse_move && !minimap.getIsLookingallofMap()) {//地图拖动
						if (sets.returnMapmsg().NX == 0 || sets.returnMapmsg().NY == 0) { sets.setNRBP({ mouse_rbp.x, mouse_rbp.y,0 }); }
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
					if (mouse_rbp.x >= 0 && mouse_rbp.x <= OSIZE / 2 && mouse_rbp.y >= 2.5 * OSIZE && mouse_rbp.y <= 3 * OSIZE && AIok) {
						menu.highlightbuttons = {};
						menu.highlightbuttons.gameContinue = true;
					}
					else if (mouse_rbp.x >= OSIZE / 2 && mouse_rbp.x <= OSIZE && mouse_rbp.y > 2.5 * OSIZE && mouse_rbp.y <= 3 * OSIZE) {
						menu.highlightbuttons = {};
						menu.highlightbuttons.stopMenu = true;
					}
					else if (mouse_rbp.x >= OSIZE && mouse_rbp.x <= OSIZE / 2 * 3 && mouse_rbp.y > 2.5 * OSIZE && mouse_rbp.y <= 3 * OSIZE) {
						menu.highlightbuttons = {};
						menu.highlightbuttons.drawMsg = true;
					}
					else menu.highlightbuttons = {};
				}
				break;
			}
			case SDL_MOUSEBUTTONUP: {
				mouse_rbp = { event_m.button.x,event_m.button.y ,3 };
				sets.get_TrueRetio_rbp(mouse_rbp);
				if (sets.drawmsgs.have && sets.drawmsgs.mmove())sets.drawmsgs.cmove(false);
				else if (menu.returnPrint()) {
					if (!menu.returnPrintProject())menu.TestClick(rend, mouse_rbp);
					else if (menu.returnPrintProject() == 1) sets.TestClickRBP(mouse_rbp);
				}
				else {
					RBP mouse_rbpt = mouse_rbp;
					sets.get_CorrectWin_rbp(mouse_rbpt);
					sets.setURBP({ (mouse_rbpt.x - sets.returnMapmsg().XD - sets.returnMapmsg().CPX * SIZE) / SIZE ,
						(mouse_rbpt.y - sets.returnMapmsg().YD - sets.returnMapmsg().CPY * SIZE) / SIZE ,0 });
					if (event_m.button.button == 1) {
						sets.chatbar.TestCharbarFuncs(rend, mouse_rbp);
						for (int i = 0; i < playersContainer.size(); ++i)
							if (playersContainer[i]->TestUnitMessageOpen() && sets.returnSelfmask() == playersContainer[i]->returnfri()) {
								if (playersContainer[i]->TestUnitOnlyOpen())playersContainer[i]->TestClick_Choisecunit(rend, m, mouse_rbp);
								else playersContainer[i]->TestClick_munit(mouse_rbp);
								break;
							}
						//单位信息显示框滑动判断
						if (minimap.getMousemove()) {
							minimap.setslidingbarprint(false);
							minimap.setMousemove(false);
						}
						//地图光标显示
						_choice = true;
						if (NXN >= 0 && NXN <= 3 * OSIZE && NYN >= 9 * OSIZE && NYN <= sets.returnMapmsg().num_t * OSIZE)_choice = false;
						if (NXN <= 3 * OSIZE && NYN >= 6 * OSIZE && NYN <= 9 * OSIZE)_choice = false;
						break;
					}
					else if (event_m.button.button == 3) {
						mouse_move = false;
						minimap.setLMmove(false);
						sets.setNRBP({});
					}
				}
				break;
			}
			}
			if (br)break;
		}
		{ //键盘操作
			SDL_PumpEvents();
			const Uint8* keys = SDL_GetKeyboardState(NULL);
			bool w = keys[SDL_SCANCODE_W];
			bool a = keys[SDL_SCANCODE_A];
			bool s = keys[SDL_SCANCODE_S];
			bool d = keys[SDL_SCANCODE_D];
			int x = 0, y = 0;
			if (w)y += OSIZE / 10; if (a)x += OSIZE / 10; if (s)y -= OSIZE / 10; if (d)x -= OSIZE / 10;
			if (x && y) {
				float length = sqrtf(x * x + y * y);
				x = (int)(x / length * (OSIZE / 10));
				y = (int)(y / length * (OSIZE / 10));
			}
			sets.setDRBP({ sets.returnMapmsg().XD + x,sets.returnMapmsg().YD + y,0 });
			sets.testDRBP();
		}
		//进入下一回合，重置当前轮到的玩家ID
		if (nowplaying > playernums) { nowplaying = 1; numOfgame++; }
		visited(m);
		SDL_RenderClear(rend);

		PrintMap(m, rend);

		{//玩家操作相关绘制
			for (int i = 0; i < playersContainer.size(); ++i) {
				if (sets.returnSelfmask() == playersContainer[i]->returnfri()) {
					auto ping = dynamic_cast<PLAYER*>(playersContainer[i].get());
					if (ping) if (ping->TestUnitChoice()) ping->DrawHighLight_Unit(m, rend);
					playersContainer[i]->DrawUnitDoMsg(rend, m, sets.returnURBP());
					if (ping) if (print_way) ping->DrawUnitWays(rend);
					break;
				}
			}
		}
		//光标
		if (_choice && !minimap.getIsLookingallofMap()) if (mouse_rbp.x > 3 * OSIZE)
			Drawpng(rend, img_1, sets.returnMapmsg().XD + (sets.returnURBP().x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (sets.returnURBP().y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE);

		if (!minimap.getIsLookingallofMap() && !menu.returnPrint()) {
			string str;
			if (NXN / OSIZE >= 3) Drawprint_Quick(rend, text[0], 3 * OSIZE, 0);
			sets.updateFPS(rend, sets.returnfont_O4(), 3 * OSIZE, OSIZE / 4, { 255,255,255,255 });
			if (printmsgOfMap) {
				if (OSIZE <= SIZE && sets.returnsetmsg().print_mag)printMappriceMsg(m, rend);
				Drawprint_Quick(rend, text[1], 3 * OSIZE, OSIZE / 4 * 2);
				Drawprint_Quick(rend, text[2], 3 * OSIZE, OSIZE / 4 * 3);
				Drawprint_Quick(rend, text[3], 3 * OSIZE, OSIZE / 4 * 4);
				Drawprint_Quick(rend, text[4], 3 * OSIZE, OSIZE / 4 * 5);
				Drawprint_Quick(rend, text[5], 3 * OSIZE, OSIZE / 4 * 6);
				Drawprint_Quick(rend, text[6], 3 * OSIZE, OSIZE / 4 * 7);
				Drawprint_Quick(rend, text[7], 3 * OSIZE, OSIZE / 4 * 8);
				Drawprint_Quick(rend, text[8], 3 * OSIZE, OSIZE / 4 * 9);
				Drawprint_Quick(rend, text[9], 3 * OSIZE, OSIZE / 4 * 10);
				if (sets.returnsetmsg().print_mag) {
					Drawprint_Quick(rend, text[10], 3 * OSIZE, OSIZE / 4 * 11);
					Drawprint_Quick(rend, text[11], 3 * OSIZE, OSIZE / 4 * 12);
					Drawprint_Quick(rend, text[12], 3 * OSIZE, OSIZE / 4 * 13);
					Drawprint_Quick(rend, text[13], 3 * OSIZE, OSIZE / 4 * 14);
				}
				if (!playersContainer.empty() && playersContainer[0]->returnKIND() == "人机")playersContainer[0]->printHouseArea(rend);
				if (!playersContainer.empty()) playersContainer[0]->printConstructionPath(rend);
			}
		}

		if (!(sets.returnGameFail() || sets.returnGameWin() || sets.returnGameLeave())) {
			if (AILock) {
				AILock = false;
				ThreadAIPlaying();
			}
			else if (AIok && !r) {
				for (int i = 0; i < playersContainer.size(); ++i) {
					if (playersContainer[i]->returnplayerDid()) {
						if (playersContainer[i]->returnfri() == sets.returnSelfmask())Player_cont = true;
						continue;
					}
					if (playersContainer[i]->returnKIND() == "玩家" && playersContainer[i]->returnfri() == sets.returnSelfmask()) {
						auto ping = dynamic_cast<PLAYER*>(playersContainer[i].get());
						if (ping != nullptr) {
							ping->play(m, rivers, playersContainer, rend);
							Player_cont = true;
						}
					}
				}
			}
		}

		Drawpng(rend, img_bk, 0, 0, 3 * OSIZE, scy);
		minimap.printLMap(m, rend, rivers);
		menu.printFUNCTIONmessage(rend);
		{
			bool print = false;
			for (int i = 0; i < playersContainer.size(); ++i) {
				if (playersContainer[i]->TestUnitMessageOpen()) {
					if (playersContainer[i]->TestUnitOnlyOpen())playersContainer[i]->DrawOneUnitMsg(rend, m);
					else playersContainer[i]->DrawUnitMessages(rend, m);
					print = true;
					break;
				}
			}
			if (!print && !playersContainer.empty()) {
				for (int i = 0; i < playersContainer.size(); ++i) {
					if (sets.returnSelfmask()== playersContainer[i]->returnfri()) {
						playersContainer[i]->printmsg(rend, sets.chatbar.TestCharbarOpen());
						break;
					}
				}
			}
		}
		sets.chatbar.DrawChats(rend);
		textedt.PrintStr(rend);

		if (menu.returnPrint() == 1)menu.printGameStopmsg(rend);
		else if (menu.returnPrint() == 2)menu.printGAMEOVERmessage(rend);
		else if (menu.returnPrint() == 3)menu.printGamemessage(rend);
		if (sets.returnPrintState())sets.printSettings(rend);
		if (sets.drawmsgs.have)sets.drawmsgs.draw(rend);
		//用于检测鼠标坐标转换逻辑
		Drawrect_change(rend, 12, mouse_rbp.x - 6, mouse_rbp.y - 6, 12, 12, { 255,255,255,255 });
		//Drawline(rend, 2, { 3*OSIZE+sets.returnMapmsg().NW*SIZE+sets.returnMapmsg().RX,0,0}, { 3 * OSIZE + sets.returnMapmsg().NW * SIZE + sets.returnMapmsg().RX,sets.returnMapmsg().num_t * OSIZE,0}, {255,255,255,255});

		canvas.SetRenderTargetToRend(rend);
		canvas.render_scaled_keep_ratio(rend);
		SDL_RenderPresent(rend);
		if (sets.returnGameFail() || sets.returnGameWin()) {
			if (menu.returnAway() && AIok && !r)break;
			if (!menu.returnPrint()) { 
				if (sets.returnGameFail())musicer.playsound(7);
				else if(sets.returnGameWin())musicer.playsound(6);
				menu.SetPrint(rend, playersContainer, 2);
			}
		}
		if (sets.returnGameLeave()) {
			if (AIok && !r) {
				if (sets.returnsetmsg().vol_save && sets.returnGamemsg().mode != 1) filecontroller.SaveGame(m, playersContainer, Game_savename, true);
				sets.ClearGameset();
				numOfgame = 1;
				for (int i = 0; i < 14; ++i) SDL_DestroyTexture(text[i]);
				musicer.setPlayBGMStatus_menu();
				for (int i = 0; i < playersContainer.size(); ++i)playersContainer[i]->ClearResource(m);
				playersContainer.clear();
				minimap.DestroyRecourse();
				menu.DesRes();
				sets.chatbar.DestroyChatMsgs();
				sets.PopTimemsg("刷新人数");
				sets.PopTimemsg("条件判断");
				sets.PopTimemsg("定时存档");
				return;
			}
		}
		if (sets.returnfps_set() > 10) { while ((endCount.QuadPart - startCount.QuadPart) * 10000 / F.QuadPart < sets.returnfps_sec()) { QueryPerformanceCounter(&endCount); } }
		{//数据刷新
			if (sets.returnsetmsg().vol_save && !sets.returnEdtmsg().isLockmap && sets.setTimemsg(60000 * sets.returnsetmsg().savetime, "定时存档"))
				filecontroller.SaveGame(m, playersContainer, Game_savename, true);
			if (sets.setTimemsg(100, "刷新人数")) TestUnitValue();
			if (!(sets.returnGameFail() || sets.returnGameWin()) && sets.setTimemsg(1000, "结束判断"))sets.TestGameCondition(m, playersContainer);
			if (sets.drawmsgs.have && sets.setTimemsg(300, "刷新数据")) { sets.drawmsgs.clear(); sets.drawmsgs.set(rend, sets.returnfont_O5(),sets.returnSetmsg(), sets.returnGameset(),sets.returnTimer()); }
		}
	}
	sets.setGameTime(numOfgame);
	if (!sets.returnEdtmsg().isLockmap) { filecontroller.SaveRecord(m, to_string(sets.returnStartTime())); }
	else { 
		if (sets.returnGameWin()) {
			if (!sets.returnGameLocks().PassLocks[sets.returnEdtmsg().passmask - 1])sets.hintbar.set(rend, "新的关卡解锁了");
		}
		filecontroller.SaveLockMapPlaymsg();
	}
	numOfgame = 1;
	sets.ClearGameset();
	for (int i = 0; i < playersContainer.size(); ++i)playersContainer[i]->ClearResource(m);
	playersContainer.clear();
	for (int i = 0; i < 14; ++i) SDL_DestroyTexture(text[i]);
	minimap.DestroyRecourse();
	musicer.setPlayBGMStatus_menu();
	menu.DesRes();
	sets.chatbar.DestroyChatMsgs();
	sets.PopTimemsg("刷新人数");
	sets.PopTimemsg("条件判断");
	sets.PopTimemsg("刷新数据");
	sets.PopTimemsg("定时存档");
}

void GAMING::AIPlaying() {
	for (int i = 0; i < playersContainer.size(); ++i) {
		if (playersContainer[i]->returnplayerDid()) {
			playersContainer[i]->TestGameGoing(nowplaying);
			continue;
		}
		if (playersContainer[i]->returnKIND() == "人机") {
			auto ping = dynamic_cast<PLAYER_AI*>(playersContainer[i].get());
			if (ping) {
				if (sets.returnGamemsg().mode == 3)ping->play(m, rivers, playersContainer, nowplaying);
				else if (sets.returnGamemsg().mode == 2)ping->play(m, playersContainer, nowplaying, true);
				else if (sets.returnGamemsg().mode == 1) {
					if (ping->returnGameKind() == 1)ping->play(m, rivers, playersContainer, nowplaying);
					else if (ping->returnGameKind() == 2)ping->play(m, playersContainer, nowplaying, true);
					else if (ping->returnGameKind() == 4)ping->play(m, playersContainer, nowplaying);
				}
			}
		}
	}
	if(sets.returnGamemsg().mode == 3 || sets.returnPlayersStaticValue() > 1)sets.chatbar.PushChar(u8"你的回合开始了", 1, 0, {});
	musicer.playsound(9);
	AIok = true;
}
void GAMING::ThreadAIPlaying() {
	thread(&GAMING::AIPlaying, this).detach();
}

void GAMING::PrintMap(vector<vector<MAP>>& m, SDL_Renderer* rend) {
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			MAPLOCK_GUARD;
			if (!m[i][j].map_num)continue;
			m[i][j].mapmsg.drawunitstates = 0;
			int x = sets.returnMapmsg().XD + (j + sets.returnMapmsg().CPX) * SIZE;
			int y = sets.returnMapmsg().YD + (i + sets.returnMapmsg().CPY) * SIZE;
			if (x <= 3 * OSIZE - SIZE || x >= (sets.returnMapmsg().NW) * SIZE + 3 * OSIZE)continue;
			if (y <= -SIZE || y >= sets.returnMapmsg().NT * SIZE)continue;
			if (sets.returnGamemsg().WarFog == 3) {
				if (m[i][j].visit == 0) {
					if (m[i][j].vised)
						Drawpng(rend, img_map[m[i][j].map_num - 1], x, y, SIZE, SIZE, 127);
					continue;
				}
			}
			else if (sets.returnGamemsg().WarFog == 2) {
				if (m[i][j].visit == 0) {
					Drawpng(rend, img_map[m[i][j].map_num - 1], x, y, SIZE, SIZE, 127);
					continue;
				}
			}
			if (m[i][j].map_num == 4) Drawpng(rend, img_map[0], x, y, SIZE, SIZE);
			else if (m[i][j].map_num == 3) {
				if (m[i][j].mapmsg.D_Mountain) Drawpng(rend, img_Mountain[8], x, y, SIZE, SIZE);
				else if (m[i][j].mapmsg.mountainkind != 0) {
					Drawpng(rend, img_map[0], x, y, SIZE, SIZE);
					Drawpng(rend, img_Mountain[m[i][j].mapmsg.mountainkind - 1], x, y, SIZE, SIZE);
				}
				else Drawpng(rend, img_map[m[i][j].map_num - 1], x, y, SIZE, SIZE);
			}
			else Drawpng(rend, img_map[m[i][j].map_num - 1], x, y, SIZE, SIZE);
			if (m[i][j].mapmsg.emcped) for (int n = 0; n < 4; ++n) if (m[i][j].mapmsg.emcp[n] != -1)
				Drawpng(rend, img_BlackCompensation[m[i][j].mapmsg.emcp[n]], x, y, SIZE, SIZE);
			if (m[i][j].mapmsg.printriver) for (int n : m[i][j].mapmsg.riverps)
				Drawpng(rend, img_Rivers[n], x, y, SIZE, SIZE);
			if (m[i][j].mapmsg.printbridge) for (int n : m[i][j].mapmsg.bridgeps)
				Drawpng(rend, img_Bridge[n], x, y, SIZE, SIZE);
			if (m[i][j].buildingmsg.downOfbuild)Drawpng(rend, img_build[21], x, y, SIZE, SIZE);
		}
	}//绘制地图
	for (int i = 0; i < playersContainer.size(); ++i) { playersContainer[i]->DrawUnitPhoto(rend, m); }
}
void GAMING::PrintRiver(vector<vector<MAP>>& m, SDL_Renderer* rend) {
	vector<RBP>Ipoint = {};
	for (int i = 0; i < rivers.size(); ++i) {
		for (int j = 0; j < rivers[i].size(); ++j) {
			MAPLOCK_GUARD;
			int x = sets.returnMapmsg().XD + (rivers[i][j].x + sets.returnMapmsg().CPX) * SIZE;
			int y = sets.returnMapmsg().YD + (rivers[i][j].y + sets.returnMapmsg().CPY) * SIZE;
			if ((j == rivers[i].size() - 1 || j == 0)) {
				if (m[rivers[i][j].y][rivers[i][j].x].map_num == 3) {
					if (m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind == 0) {
						int linex = 0, liney = 0;
						if (j == rivers[i].size() - 1) {
							linex = rivers[i][j].x - rivers[i][j - 1].x;
							liney = rivers[i][j].y - rivers[i][j - 1].y;
							if (linex == 1 && liney == 1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 1;
							else if (linex == 0 && liney == 1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 2;
							else if (linex == -1 && liney == 1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 3;
							else if (linex == -1 && liney == 0)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 4;
							else if (linex == -1 && liney == -1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 5;
							else if (linex == 0 && liney == -1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 6;
							else if (linex == 1 && liney == -1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 7;
							else if (linex == 1 && liney == 0)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 8;
						}
						else {
							linex = rivers[i][j].x - rivers[i][j + 1].x;
							liney = rivers[i][j].y - rivers[i][j + 1].y;
							if (linex == 1 && liney == 1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 1;
							else if (linex == 0 && liney == 1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 2;
							else if (linex == -1 && liney == 1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 3;
							else if (linex == -1 && liney == 0)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 4;
							else if (linex == -1 && liney == -1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 5;
							else if (linex == 0 && liney == -1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 6;
							else if (linex == 1 && liney == -1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 7;
							else if (linex == 1 && liney == 0)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 8;
						}
					}
					Drawpng(rend, img_Mountain[m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind - 1], x, y, SIZE, SIZE);
				}
				else if (m[rivers[i][j].y][rivers[i][j].x].map_num != 6) {
					if (m[rivers[i][j].y][rivers[i][j].x].map_num != 6) {
						Drawpng(rend, img_map[m[rivers[i][j].y][rivers[i][j].x].map_num - 1], x, y, SIZE, SIZE);
						int linex = 0, liney = 0;
						if (j == rivers[i].size() - 1) {
							linex = rivers[i][j].x - rivers[i][j - 1].x;
							liney = rivers[i][j].y - rivers[i][j - 1].y;
						}
						else {
							linex = rivers[i][j].x - rivers[i][j + 1].x;
							liney = rivers[i][j].y - rivers[i][j + 1].y;
						}
						if (linex > 0) {
							if (liney > 0) {//左上
								Drawpng(rend, img_Rivers[5], x, y, SIZE, SIZE);
								if (m[rivers[i][j].y - 1][rivers[i][j].x].map_num != 6)
									Drawpng(rend, img_Rivers[10], x, sets.returnMapmsg().YD + (rivers[i][j].y - 1 + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE);
								if (m[rivers[i][j].y - 1][rivers[i][j].x].map_num != 6)
									Drawpng(rend, img_Rivers[11], sets.returnMapmsg().XD + (rivers[i][j].x - 1 + sets.returnMapmsg().CPX) * SIZE, y, SIZE, SIZE);
							}
							else if (liney < 0) {//左下
								Drawpng(rend, img_Rivers[6], x, y, SIZE, SIZE);
								if (m[rivers[i][j].y + 1][rivers[i][j].x].map_num != 6)
									Drawpng(rend, img_Rivers[9], x, sets.returnMapmsg().YD + (rivers[i][j].y + 1 + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE);
								if (m[rivers[i][j].y][rivers[i][j].x - 1].map_num != 6)
									Drawpng(rend, img_Rivers[12], sets.returnMapmsg().XD + (rivers[i][j].x - 1 + sets.returnMapmsg().CPX) * SIZE, y, SIZE, SIZE);
							}
							else {//左
								Drawpng(rend, img_Rivers[2], x, y, SIZE, SIZE);
							}
						}
						else if (linex < 0) {
							if (liney > 0) {//右上
								Drawpng(rend, img_Rivers[7], x, y, SIZE, SIZE);
								if (m[rivers[i][j].y][rivers[i][j].x + 1].map_num != 6)
									Drawpng(rend, img_Rivers[9], sets.returnMapmsg().XD + (rivers[i][j].x + 1 + sets.returnMapmsg().CPX) * SIZE, y, SIZE, SIZE);
								if (m[rivers[i][j].y - 1][rivers[i][j].x].map_num != 6)
									Drawpng(rend, img_Rivers[12], x, sets.returnMapmsg().YD + (rivers[i][j].y - 1 + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE);
							}
							else if (liney < 0) {//右下
								Drawpng(rend, img_Rivers[8], x, y, SIZE, SIZE);
								if (m[rivers[i][j].y][rivers[i][j].x + 1].map_num != 6)
									Drawpng(rend, img_Rivers[10], sets.returnMapmsg().XD + (rivers[i][j].x + 1 + sets.returnMapmsg().CPX) * SIZE, y, SIZE, SIZE);
								if (m[rivers[i][j].y + 1][rivers[i][j].x].map_num != 6)
									Drawpng(rend, img_Rivers[11], x, sets.returnMapmsg().YD + (rivers[i][j].y + 1 + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE);
							}
							else {//右
								Drawpng(rend, img_Rivers[4], x, y, SIZE, SIZE);
							}
						}
						else {
							if (liney > 0) {//上
								Drawpng(rend, img_Rivers[1], x, y, SIZE, SIZE);
							}
							else if (liney < 0) {//下
								Drawpng(rend, img_Rivers[3], x, y, SIZE, SIZE);
							}
						}
					}
				}
			}
			else if (m[rivers[i][j].y][rivers[i][j].x].map_num == 4) {
				if (m[rivers[i][j].y][rivers[i][j].x].mapmsg.riversIpoint) {
					bool br = false;
					if (!Ipoint.empty()) {
						for (RBP rbp : Ipoint) {
							if (equalRBP(rbp, rivers[i][j])) {
								br = true;
								break;
							}
						}
					}
					if (!br) {
						Drawpng(rend, img_Rivers[0], x, y, SIZE, SIZE);
						Ipoint.emplace_back(rivers[i][j]);
					}
				}
				else Drawpng(rend, img_Rivers[0], x, y, SIZE, SIZE);
				int linex = 0, liney = 0;
				int num = 0;
				while (num < 2) {
					if (num == 0 /*&& j != 0*/) {
						linex = rivers[i][j].x - rivers[i][j - 1].x;
						liney = rivers[i][j].y - rivers[i][j - 1].y;
					}
					else if (num == 1 /*&& j != rivers[i].size() - 1*/) {
						linex = rivers[i][j].x - rivers[i][j + 1].x;
						liney = rivers[i][j].y - rivers[i][j + 1].y;
					}
					if (linex > 0) {
						if (liney > 0) {//左上
							Drawpng(rend, img_Rivers[5], x, y, SIZE, SIZE);
							if (m[rivers[i][j].y - 1][rivers[i][j].x].map_num != 6)
								Drawpng(rend, img_Rivers[10], x, sets.returnMapmsg().YD + (rivers[i][j].y - 1 + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE);
							if (m[rivers[i][j].y - 1][rivers[i][j].x].map_num != 6)
								Drawpng(rend, img_Rivers[11], sets.returnMapmsg().XD + (rivers[i][j].x - 1 + sets.returnMapmsg().CPX) * SIZE, y, SIZE, SIZE);
						}
						else if (liney < 0) {//左下
							Drawpng(rend, img_Rivers[6], x, y, SIZE, SIZE);
							if (m[rivers[i][j].y + 1][rivers[i][j].x].map_num != 6)
								Drawpng(rend, img_Rivers[9], x, sets.returnMapmsg().YD + (rivers[i][j].y + 1 + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE);
							if (m[rivers[i][j].y][rivers[i][j].x - 1].map_num != 6)
								Drawpng(rend, img_Rivers[12], sets.returnMapmsg().XD + (rivers[i][j].x - 1 + sets.returnMapmsg().CPX) * SIZE, y, SIZE, SIZE);
						}
						else {//左
							Drawpng(rend, img_Rivers[2], x, y, SIZE, SIZE);
						}
					}
					else if (linex < 0) {
						if (liney > 0) {//右上
							Drawpng(rend, img_Rivers[7], x, y, SIZE, SIZE);
							if (m[rivers[i][j].y][rivers[i][j].x + 1].map_num != 6)
								Drawpng(rend, img_Rivers[9], sets.returnMapmsg().XD + (rivers[i][j].x + 1 + sets.returnMapmsg().CPX) * SIZE, y, SIZE, SIZE);
							if (m[rivers[i][j].y - 1][rivers[i][j].x].map_num != 6)
								Drawpng(rend, img_Rivers[12], x, sets.returnMapmsg().YD + (rivers[i][j].y - 1 + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE);
						}
						else if (liney < 0) {//右下
							Drawpng(rend, img_Rivers[8], x, y, SIZE, SIZE);
							if (m[rivers[i][j].y][rivers[i][j].x + 1].map_num != 6)
								Drawpng(rend, img_Rivers[10], sets.returnMapmsg().XD + (rivers[i][j].x + 1 + sets.returnMapmsg().CPX) * SIZE, y, SIZE, SIZE);
							if (m[rivers[i][j].y + 1][rivers[i][j].x].map_num != 6)
								Drawpng(rend, img_Rivers[11], x, sets.returnMapmsg().YD + (rivers[i][j].y + 1 + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE);
						}
						else {//右
							Drawpng(rend, img_Rivers[4], x, y, SIZE, SIZE);
						}
					}
					else {
						if (liney > 0) {//上
							Drawpng(rend, img_Rivers[1], x, y, SIZE, SIZE);
						}
						else if (liney < 0) {//下
							Drawpng(rend, img_Rivers[3], x, y, SIZE, SIZE);
						}
					}
					num++;
				}
			}
		}
	}
}
void GAMING::printRivers(SDL_Renderer* rend, vector<RBP> WAY) {
	if (WAY.empty())return;
	if (sets.returnMapmsg().XD + (WAY[WAY.size() - 1].x + sets.returnMapmsg().CPX) * SIZE >= 3 * OSIZE - SIZE)
		Drawrect_change(rend, SIZE / 10, sets.returnMapmsg().XD + (WAY[WAY.size() - 1].x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (WAY[WAY.size() - 1].y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE, { 255,255,255,255 });
	if (sets.returnMapmsg().XD + (WAY[0].x + sets.returnMapmsg().CPX) * SIZE >= 3 * OSIZE - SIZE)
		Drawrect_change(rend, SIZE / 10, sets.returnMapmsg().XD + (WAY[0].x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (WAY[0].y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE, { 255,255,255,255 });
	for (int i = WAY.size() - 1; i >= 1; --i) {
		if (sets.returnMapmsg().XD + (WAY[i].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2 >= 3 * OSIZE - SIZE && sets.returnMapmsg().XD + (WAY[i - 1].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2 >= 3 * OSIZE - SIZE)
			Drawline(rend, SIZE / 10, { sets.returnMapmsg().XD + (WAY[i].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2, sets.returnMapmsg().YD + (WAY[i].y + sets.returnMapmsg().CPY) * SIZE + SIZE / 2 },
				{ sets.returnMapmsg().XD + (WAY[i - 1].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2,sets.returnMapmsg().YD + (WAY[i - 1].y + sets.returnMapmsg().CPY) * SIZE + SIZE / 2 }, { 0,255,0,255 });
	}
}
//检查地图区块单位数量
void GAMING::TestUnitValue() {
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i)
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			MAPLOCK_GUARD;
			m[i][j].armyvalue = 0;
		}
	for (int i = 0; i < playersContainer.size(); ++i)
		playersContainer[i]->TestMapUnitValue(m);
}
//绘制可选显示信息
void GAMING::printMappriceMsg(vector<vector<MAP>>& m, SDL_Renderer* rend) {
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			MAPLOCK_GUARD;
			if (!m[i][j].visit && sets.returnGamemsg().WarFog > 1)continue;
			int x = sets.returnMapmsg().XD + (j + sets.returnMapmsg().CPX) * SIZE;
			int y = sets.returnMapmsg().YD + (i + sets.returnMapmsg().CPY) * SIZE;
			if (x <= 3 * OSIZE - SIZE || x >= (sets.returnMapmsg().NW) * SIZE + 3 * OSIZE)continue;
			if (y <= -SIZE || y >= sets.returnMapmsg().NT * SIZE)continue;
			vector<string>str = { to_string(m[i][j].map_num) ,to_string(m[i][j].price) ,to_string(m[i][j].vised) ,
				to_string(m[i][j].build_num) ,to_string(m[i][j].army_num) ,to_string(m[i][j].fri) };
			Drawprints_little(rend, str, x, y + SIZE / 4);
		}
	}
}
//将坐标周围区块显现
void GAMING::visited(vector<vector<MAP>>& m) {
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			MAPLOCK_GUARD;
			m[i][j].visit = 0;
			m[i][j].restriOfb2 = 0;
			m[i][j].restriOfbother = 0;
		}
	}
	if (numOfgame == 1 && sets.returnGamemsg().mode != 1) {
		for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
			for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
				MAPLOCK_GUARD;
				if (sets.testCampTrue(m[i][j].fri, sets.returnSelfmask())) {
					for (int k = i - 1; k <= i + 1 && k < sets.returnMapmsg().MAPSIZEY; ++k) {
						if (k < 0)continue;
						for (int l = j - 1; l <= j + 1 && l < sets.returnMapmsg().MAPSIZEX; ++l) {
							if (l < 0)continue;
							m[k][l].visit = m[k][l].vised = true;
						}
					}
				}
			}
		}
	}
	else {
		for (int i = 0; i < playersContainer.size(); ++i) {
			if (playersContainer[i]->returnfri() == sets.returnSelfmask())playersContainer[i]->SetBuildingMap(m);
			if (sets.testCampTrue(playersContainer[i]->returnfri(), sets.returnSelfmask()))playersContainer[i]->SetLookingMap(m);
		}
	}
}
