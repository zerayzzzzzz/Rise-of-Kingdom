#pragma once
#include"主页显示器.h"

HomePrinting::HomePrinting(SDL_Renderer* rend) {
	gamesets.set_settings(rend);
	getFileNames.setGFMmsg(filecontroller.returnMf(), "", true);
}
//绘制背景板
void HomePrinting::Setmp() {
	filecontroller.LoadBKMap(drawm, mp, getFileNames.getAntoneFilename());
	mp.movex = abs(sin(3.14 / 5));
	mp.movey = abs(cos(3.14 / 5));
	mp.dlt = {};
}
void HomePrinting::Flishmp() {
	mp.dlt.x -= (mp.movex * 90 / sets.returnFPS());
	mp.dlt.y -= (mp.movey * 90 / sets.returnFPS());
	if (mp.dlt.x > 0) {
		mp.dlt.x = 0;
		mp.movex = -mp.movex;
	}
	else if (mp.dlt.x < (mp.num_w + 2 - mp.x) * OSIZE) {
		mp.dlt.x = (mp.num_w + 2 - mp.x) * OSIZE;
		mp.movex = -mp.movex;
	}
	if (mp.dlt.y > 0) {
		mp.dlt.y = 0;
		mp.movey = -mp.movey;
	}
	else if (mp.dlt.y < (mp.num_t + 2 - mp.y) * OSIZE) {
		mp.dlt.y = (mp.num_t + 2 - mp.y) * OSIZE;
		mp.movey = -mp.movey;
	}
}
void HomePrinting::DrawBK(SDL_Renderer* rend) {
	if (drawm.empty() || drawm[0].empty())return;
	Flishmp();
	for (int i = 0; i < mp.num_t + 2; ++i) {
		for (int j = 0; j < mp.num_w + 2; ++j) {
			if (drawm[i - (mp.dlt.y / OSIZE)][j - (mp.dlt.x / OSIZE)].map_num == 0)continue;
			if (drawm[i - (mp.dlt.y / OSIZE)][j - (mp.dlt.x / OSIZE)].map_num == 4) Drawpng(rend, img_map[0], (j + 3) * OSIZE + static_cast<int>(mp.dlt.x) % OSIZE, i * OSIZE + static_cast<int>(mp.dlt.y) % OSIZE, OSIZE, OSIZE);
			else if (drawm[i - (mp.dlt.y / OSIZE)][j - (mp.dlt.x / OSIZE)].map_num == 3) {
				if (drawm[i - (mp.dlt.y / OSIZE)][j - (mp.dlt.x / OSIZE)].mapmsg.D_Mountain) Drawpng(rend, img_Mountain[8], (j + 3) * OSIZE + static_cast<int>(mp.dlt.x) % OSIZE, i * OSIZE + static_cast<int>(mp.dlt.y) % OSIZE, OSIZE, OSIZE);
				else if (drawm[i - (mp.dlt.y / OSIZE)][j - (mp.dlt.x / OSIZE)].mapmsg.mountainkind != 0) {
					Drawpng(rend, img_map[0], (j + 3) * OSIZE + static_cast<int>(mp.dlt.x) % OSIZE, i * OSIZE + static_cast<int>(mp.dlt.y) % OSIZE, OSIZE, OSIZE);
					Drawpng(rend, img_Mountain[drawm[i - (mp.dlt.y / OSIZE)][j - (mp.dlt.x / OSIZE)].mapmsg.mountainkind - 1], (j + 3) * OSIZE + static_cast<int>(mp.dlt.x) % OSIZE, i * OSIZE + static_cast<int>(mp.dlt.y) % OSIZE, OSIZE, OSIZE);
				}
				else Drawpng(rend, img_map[drawm[i - (mp.dlt.y / OSIZE)][j - (mp.dlt.x / OSIZE)].map_num - 1], (j + 3) * OSIZE + static_cast<int>(mp.dlt.x) % OSIZE, i * OSIZE + static_cast<int>(mp.dlt.y) % OSIZE, OSIZE, OSIZE);
			}
			else Drawpng(rend, img_map[drawm[i - (mp.dlt.y / OSIZE)][j - (mp.dlt.x / OSIZE)].map_num - 1], (j + 3) * OSIZE + static_cast<int>(mp.dlt.x) % OSIZE, i * OSIZE + static_cast<int>(mp.dlt.y) % OSIZE, OSIZE, OSIZE);
			if (drawm[i - (mp.dlt.y / OSIZE)][j - (mp.dlt.x / OSIZE)].mapmsg.emcped) for (int n = 0; n < 4; ++n) if (drawm[i - (mp.dlt.y / OSIZE)][j - (mp.dlt.x / OSIZE)].mapmsg.emcp[n] != -1)
				Drawpng(rend, img_BlackCompensation[drawm[i - (mp.dlt.y / OSIZE)][j - (mp.dlt.x / OSIZE)].mapmsg.emcp[n]], (j + 3) * OSIZE + static_cast<int>(mp.dlt.x) % OSIZE, i * OSIZE + static_cast<int>(mp.dlt.y) % OSIZE, OSIZE, OSIZE);
			if (drawm[i - (mp.dlt.y / OSIZE)][j - (mp.dlt.x / OSIZE)].mapmsg.printriver) for (int n : drawm[i - (mp.dlt.y / OSIZE)][j - (mp.dlt.x / OSIZE)].mapmsg.riverps)
				Drawpng(rend, img_Rivers[n], (j + 3) * OSIZE + static_cast<int>(mp.dlt.x) % OSIZE, i * OSIZE + static_cast<int>(mp.dlt.y) % OSIZE, OSIZE, OSIZE);
			if (drawm[i - (mp.dlt.y / OSIZE)][j - (mp.dlt.x / OSIZE)].mapmsg.printbridge) for (int n : drawm[i - (mp.dlt.y / OSIZE)][j - (mp.dlt.x / OSIZE)].mapmsg.bridgeps)
				Drawpng(rend, img_Bridge[n], (j + 3) * OSIZE + static_cast<int>(mp.dlt.x) % OSIZE, i * OSIZE + static_cast<int>(mp.dlt.y) % OSIZE, OSIZE, OSIZE);

			if (drawm[i - (mp.dlt.y / OSIZE)][j - (mp.dlt.x / OSIZE)].fri != 0) putunitimage(i - (mp.dlt.y / OSIZE), j - (mp.dlt.x / OSIZE), (j + 3) * OSIZE + static_cast<int>(mp.dlt.x) % OSIZE, i * OSIZE + static_cast<int>(mp.dlt.y) % OSIZE, drawm, rend, OSIZE);
		}
	}
}
//主界面显示
int HomePrinting::printMAINmenu(SDL_Window* win, SDL_Renderer* rend) {
	Setmp();
	SDL_Event event;
	while (1) {
		QueryPerformanceCounter(&endCount);
		startCount = endCount;
		if (sets.returnQuitGameState())return -1;

		canvas.SetRenderTargetToCanvas(rend);
		if (SDL_PollEvent(&event)) {
			if (event.type == SDL_QUIT) { return -1; }
			else if (event.type == SDL_WINDOWEVENT) {
				if (event.window.event == SDL_WINDOWEVENT_RESIZED) {
					int w = 0, h = 0;
					SDL_GetWindowSize(win, &w, &h);
					sets.setWinSize(w, h);
				}
			}
			else if (event.type == SDL_MOUSEWHEEL) {
				SDL_GetMouseState(&mouse.x, &mouse.y);
				sets.get_TrueRetio_rbp(mouse);
				if (gamesets.returnPrintState()) gamesets.TestClickRBP(rend, mouse, event.wheel.y * 10);
				else if (sets.returnPrintState()) { sets.TestClickRBP(mouse, event.wheel.y * 10); }
			}
			else if (event.type == SDL_KEYDOWN) {
				if (event.key.keysym.sym == SDLK_ESCAPE) return -1;
				if (event.key.keysym.sym == SDLK_RETURN) {
					if (gamesets.returnInputState()) {
						gamesets.enterstring(rend);
						SDL_FlushEvent(SDL_TEXTEDITING);
						SDL_FlushEvent(SDL_TEXTINPUT);
						gamesets.setInputState(false);
					}
				}
				else if (event.key.keysym.sym == SDLK_BACKSPACE) {
					if (gamesets.returnInputState()) gamesets.backstring(rend);
				}
				else if (event.key.keysym.sym == SDLK_l)sets.SetLocks(2, 0);
				else if (event.key.keysym.sym == SDLK_F1) {
					if (!sets.drawmsgs.have) { 
						musicer.playsound(2);
						sets.drawmsgs.set(rend, sets.returnfont_O5(),sets.returnSetmsg(), sets.returnGameset(),sets.returnTimer());

					}
					else { sets.PopTimemsg("刷新数据"); sets.drawmsgs.clear(); sets.drawmsgs.slidclear(); }
				}
			}
			else if (event.type == SDL_TEXTINPUT) {
				if (gamesets.returnInputState()) {
					gamesets.inputstring(event.text.text);
					gamesets.enterstring(rend);
					SDL_FlushEvent(SDL_TEXTINPUT);
				}
			}
			else if (event.type == SDL_MOUSEBUTTONDOWN) {
				if (sets.hintbar.test())sets.hintbar.clear();
				if (event.button.button == 1) {
					mouse.x = event.button.x;
					mouse.y = event.button.y;
					mouse.num = 1;
					sets.get_TrueRetio_rbp(mouse);
					if (sets.returnPrintState()) { sets.TestClickRBP(mouse); }
					else if (gamesets.returnPrintState()) { gamesets.TestClickRBP(rend, mouse); }
					else if (mouse.x < 3 * OSIZE) {
						if (mouse.y >= 2 * OSIZE && mouse.y < 3 * OSIZE) {
							if (!gamesets.returnPrintState()) {
								musicer.playsound(2);
								gamesets.setPrintState(true);
							}
						}
						else if (mouse.y >= 3 * OSIZE && mouse.y < 4 * OSIZE) {
							if (!sets.returnPrintState()) {
								musicer.playsound(2);
								sets.setPrintState(true);
							}
						}
						else if (mouse.y >= 4 * OSIZE && mouse.y < 5 * OSIZE) {
							sets.setQuitGameState(true);
							return -1;
						}
					}
					else if(sets.drawmsgs.have && sets.drawmsgs.shave() && sets.drawmsgs.slid.slidingbar.chargeMouserbp(mouse)) { musicer.playsound(1); sets.drawmsgs.cmove(true); }
				}
			}
			else if (event.type == SDL_MOUSEMOTION) {
				mouse.x = event.button.x;
				mouse.y = event.button.y;
				mouse.num = 2;
				sets.get_TrueRetio_rbp(mouse);
				if (sets.drawmsgs.have && sets.drawmsgs.shave() && sets.drawmsgs.mmove())sets.drawmsgs.smove(mouse.y);
				else if (sets.returnPrintState()) {
					sets.TestClickRBP(mouse);
				}
				else if (gamesets.returnPrintState()) {
					gamesets.TestClickRBP(rend, mouse);
				}
			}
			else if (event.type == SDL_MOUSEBUTTONUP) {
				if (event.button.button == 1) {
					mouse.x = event.button.x;
					mouse.y = event.button.y;
					mouse.num = 3;
					sets.get_TrueRetio_rbp(mouse);
					if (sets.drawmsgs.have && sets.drawmsgs.mmove())sets.drawmsgs.cmove(false);
					else if (sets.returnPrintState()) {
						sets.TestClickRBP(mouse);
					}
					else if (gamesets.returnPrintState()) {
						gamesets.TestClickRBP(rend, mouse);
					}
				}
			} 
		}

		SDL_RenderClear(rend);
		DrawBK(rend);
		{
			Drawpng(rend, img_bk, 0, 0, 3 * OSIZE, scy);
			Drawpng(rend, img_gamename, 0, 0, 3 * OSIZE, 1.6 * OSIZE);
			Drawpng(rend, img_choicebk1, 0, 2 * OSIZE, 3 * OSIZE, OSIZE);
			Drawprint(rend, u8"开始", OSIZE / 2, OSIZE, 2 * OSIZE + OSIZE / 4, 0, 0, 0);
			Drawpng(rend, img_choicebk1, 0, 3 * OSIZE, 3 * OSIZE, OSIZE);
			Drawprint(rend, u8"选项", OSIZE / 2, OSIZE, 3 * OSIZE + OSIZE / 4, 0, 0, 0);
			Drawpng(rend, img_choicebk1, 0, 4 * OSIZE, 3 * OSIZE, OSIZE);
			Drawprint(rend, u8"退出", OSIZE / 2, OSIZE, 4 * OSIZE + OSIZE / 4, 0, 0, 0);
			sets.updateFPS(rend, sets.returnfont_O4(), 3 * OSIZE, 0);
		}
		if (sets.returnPrintState()) sets.printSettings(rend);
		if (gamesets.returnPrintState()) gamesets.printSettings(rend);
		if (sets.hintbar.test())sets.hintbar.draw(rend);
		if (sets.drawmsgs.have)sets.drawmsgs.draw(rend);
		//用于检测鼠标坐标转换逻辑
		Drawrect_change(rend, 12, mouse.x - 6, mouse.y - 6, 12, 12, { 255,255,255,255 });

		canvas.SetRenderTargetToRend(rend);
		canvas.render_scaled_keep_ratio(rend);

		SDL_RenderPresent(rend);
		if (sets.returnfps_set() > 10) {
			while ((endCount.QuadPart - startCount.QuadPart) * 10000 / F.QuadPart < sets.returnfps_sec())
				QueryPerformanceCounter(&endCount);
		}
		if (sets.drawmsgs.have && sets.setTimemsg(300, "刷新数据")) { sets.drawmsgs.clear(); sets.drawmsgs.set(rend, sets.returnfont_O5(),sets.returnSetmsg(), sets.returnGameset(),sets.returnTimer()); }

		if (sets.returnGameComing()) {
			sets.hintbar.clear();
			if (sets.returnGamemsg().mode == 2 || sets.returnGamemsg().mode == 3 || sets.returnGamemsg().mode == 6) {
				if (sets.returnGamemsg().mode_CreateMap != 3) {
					Map_Message mapmsg;
					mapmsg.MAPSIZEX = sets.returnGamemsg().MAPX;
					mapmsg.MAPSIZEY = sets.returnGamemsg().MAPY;
					sets.setMap_Messagemsg(mapmsg);
				}
				if (sets.returnGamemsg().mode != 6) sets.setGameOver_Mask(sets.returnGamemsg().WinCondition);
			}
			sets.setGameComing(false);
			gamesets.ClearGameSettings(rend);
			drawm.clear();
			{
				canvas.SetRenderTargetToCanvas(rend);
				SDL_SetRenderDrawColor(rend, 0, 0, 0, 255);
				SDL_RenderClear(rend);
				Drawprint(rend, sets.returnfont_O3(), "游戏加载中，请耐心等待", { (scx - 3 * OSIZE) / 2, (scy - OSIZE) / 2, 4 * OSIZE, OSIZE }, { 255,255,255,255 });
				canvas.SetRenderTargetToRend(rend);
				canvas.render_scaled_keep_ratio(rend);
				SDL_RenderPresent(rend);
			}
			return 1;
		}
	}
}
