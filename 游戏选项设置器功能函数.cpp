#pragma once
#include"全局链接器.h"


void MAPBROWSE::testDRBP() {
	if (scx < MX * SIZE) {
		if (XD < -(MX * SIZE + RX) + (-rbp.x + W) * SIZE) {
			XD = -(MX * SIZE + RX) + (-rbp.x + W) * SIZE;
		}
		else if (XD > -rbp.x * SIZE) {
			XD = -rbp.x * SIZE;
		}
	}
	else {
		XD = -rbp.x * SIZE;
		SIZE = scx / MX;
		RX = (scx) % SIZE ? ((scx) / SIZE + 1) * SIZE - (scx) : 0;
		RY = scy % SIZE ? (scy / SIZE + 1) * SIZE - scy : 0;
		H = scy % SIZE ? scy / SIZE + 1 : scy / SIZE;
		W = (scx) % SIZE ? (scx) / SIZE + 1 : (scx) / SIZE;
		YD = YD * (changedsize) / SIZE;
		changedsize = SIZE;
	}
	if (scy < MY * SIZE) {
		if (YD < -(MY * SIZE + RY) + (-rbp.y + H) * SIZE) {
			YD = -(MY * SIZE + RY) + (-rbp.y + H) * SIZE;
		}
		else if (YD > -rbp.y * SIZE) {
			YD = -rbp.y * SIZE;
		}
	}
	else {
		YD = -rbp.y * SIZE;
		SIZE = scy / MY;
		RX = (scx) % SIZE ? ((scx) / SIZE + 1) * SIZE - (scx) : 0;
		RY = scy % SIZE ? (scy / SIZE + 1) * SIZE - scy : 0;
		H = scy % SIZE ? scy / SIZE + 1 : scy / SIZE;
		W = (scx) % SIZE ? (scx) / SIZE + 1 : (scx) / SIZE;
		XD = XD * (changedsize) / SIZE;
		changedsize = SIZE;
	}
}
void MAPBROWSE::printmap(vector<vector<Draw_map>>m, SDL_Renderer* rend, bool vised) {
	MX = m[0].size();
	MY = m.size();
	rbp.x = -(MX - W) / 2;
	rbp.y = -(MY - H) / 2;
	LSIZE = scx / MX + 1 > scy / MY + 1 ? scx / MX + 1 : scy / MY + 1;
	if (LSIZE * 4 < OSIZE) LSIZE = OSIZE / 4;
	while (1) {
		QueryPerformanceCounter(&endCount);
		startCount = endCount;
		SDL_GetMouseState(&mouse_rbp.x, &mouse_rbp.y);
		sets.get_TrueRetio_rbp(mouse_rbp);
		canvas.SetRenderTargetToCanvas(rend);
		if (SDL_PollEvent(&event)) {
			switch (event.type) {
			case SDL_QUIT: {
				sets.ClearGameset();
				sets.setQuitGameState(true);
				return;
			}
			case SDL_WINDOWEVENT: {
				if (event.window.event == SDL_WINDOWEVENT_LEAVE) mouse_move = false;
				break;
			}
			case SDL_MOUSEWHEEL: {
				SIZE += event.wheel.y * 5;
				int num = 0;
				if (SIZE > 1.25 * OSIZE) SIZE = 1.25 * OSIZE;
				else if (SIZE < LSIZE)SIZE = LSIZE;
				RX = (scx) % SIZE ? ((scx) / SIZE + 1) * SIZE - (scx) : 0;
				RY = scy % SIZE ? (scy / SIZE + 1) * SIZE - scy : 0;
				H = scy % SIZE ? scy / SIZE + 1 : scy / SIZE;
				W = (scx) % SIZE ? (scx) / SIZE + 1 : (scx) / SIZE;
				XD = XD * (changedsize) / SIZE;
				YD = YD * (changedsize) / SIZE;
				changedsize = SIZE;
				testDRBP();
				break;
			}
			case SDL_KEYDOWN: {
				if (event.key.keysym.sym == SDLK_ESCAPE) {
					sets.ClearGameset();
					return;
				}
				break;
			}
			case SDL_MOUSEBUTTONDOWN: {
				mouse_rbp = { event.button.x,event.button.y ,1 };
				sets.get_TrueRetio_rbp(mouse_rbp);
				if (event.button.button == 3) mouse_move = true;
				break;
			}
			case SDL_MOUSEMOTION: {
				mouse_rbp = { event.button.x,event.button.y ,2 };
				sets.get_TrueRetio_rbp(mouse_rbp);
				if (mouse_move) {//地图拖动
					if (NX == 0 || NY == 0) {
						NX = mouse_rbp.x; NY = mouse_rbp.y;
					}
					else {
						XD += mouse_rbp.x - NX; YD += mouse_rbp.y - NY;
						NX = mouse_rbp.x; NY = mouse_rbp.y;
					}
					testDRBP();
				}
				break;
			}
			case SDL_MOUSEBUTTONUP: {
				mouse_rbp = { event.button.x,event.button.y ,3 };
				sets.get_TrueRetio_rbp(mouse_rbp);
				if (event.button.button == 3) {
					mouse_move = false;
					NX = 0; NY = 0;
				}
				break;
			}
			}
		}

		SDL_RenderClear(rend);
		for (int i = 0; i < MY; ++i) {
			for (int j = 0; j < MX; ++j) {
				if (vised && !m[i][j].vised)continue;
				if (!m[i][j].map_num)continue;
				if (XD + (j + rbp.x) * SIZE <= -SIZE || XD + (j + rbp.x) * SIZE >= W * SIZE)continue;
				if (YD + (i + rbp.y) * SIZE <= -SIZE || YD + (i + rbp.y) * SIZE >= H * SIZE)continue;
				if (m[i][j].map_num == 4) Drawpng(rend, img_map[0], XD + (j + rbp.x) * SIZE, YD + (i + rbp.y) * SIZE, SIZE, SIZE);
				else if (m[i][j].map_num == 3) {
					if (m[i][j].mapmsg.D_Mountain) Drawpng(rend, img_Mountain[8], XD + (j + rbp.x) * SIZE, YD + (i + rbp.y) * SIZE, SIZE, SIZE);
					else if (m[i][j].mapmsg.mountainkind != 0) {
						Drawpng(rend, img_map[0], XD + (j + rbp.x) * SIZE, YD + (i + rbp.y) * SIZE, SIZE, SIZE);
						Drawpng(rend, img_Mountain[m[i][j].mapmsg.mountainkind - 1], XD + (j + rbp.x) * SIZE, YD + (i + rbp.y) * SIZE, SIZE, SIZE);
					}
					else Drawpng(rend, img_map[m[i][j].map_num - 1], XD + (j + rbp.x) * SIZE, YD + (i + rbp.y) * SIZE, SIZE, SIZE);
				}
				else Drawpng(rend, img_map[m[i][j].map_num - 1], XD + (j + rbp.x) * SIZE, YD + (i + rbp.y) * SIZE, SIZE, SIZE);
				if (m[i][j].mapmsg.emcped) for (int n = 0; n < 4; ++n) if (m[i][j].mapmsg.emcp[n] != -1)
					Drawpng(rend, img_BlackCompensation[m[i][j].mapmsg.emcp[n]], XD + (j + rbp.x) * SIZE, YD + (i + rbp.y) * SIZE, SIZE, SIZE);
				if (m[i][j].mapmsg.printriver) for (int n : m[i][j].mapmsg.riverps)
					Drawpng(rend, img_Rivers[n], XD + (j + rbp.x) * SIZE, YD + (i + rbp.y) * SIZE, SIZE, SIZE);
				if (m[i][j].mapmsg.printbridge) for (int n : m[i][j].mapmsg.bridgeps)
					Drawpng(rend, img_Bridge[n], XD + (j + rbp.x) * SIZE, YD + (i + rbp.y) * SIZE, SIZE, SIZE);
				if (m[i][j].fri != 0) putunitimage(i, j, XD + (j + rbp.x) * SIZE, YD + (i + rbp.y) * SIZE, m, rend, SIZE);
			}
		}

		Drawprint(rend, sets.returnfont_O4(), u8"(" + to_string((mouse_rbp.x - XD - rbp.x * SIZE) / SIZE + 1) + u8"," + to_string((mouse_rbp.y - YD - rbp.y * SIZE) / SIZE + 1) + u8")", 0, 0, { 255,255,255,255 });
		sets.updateFPS(rend, sets.returnfont_O4(), 0, OSIZE / 4, { 255,255,255,255 });
		Drawprint(rend, sets.returnfont_O4(), "按ESC退出", 0, OSIZE / 2, { 255,255,255,255 });

		canvas.SetRenderTargetToRend(rend);
		canvas.render_scaled_keep_ratio(rend);
		SDL_RenderPresent(rend);
		if (sets.returnfps_set() > 10) {
			while ((endCount.QuadPart - startCount.QuadPart) * 10000 / F.QuadPart < sets.returnfps_sec())
				QueryPerformanceCounter(&endCount);
		}
	}
}



void MORE_BUTTONS_ANDGAMESET::SetButtonsSettings(SDL_Renderer* rend, RBP head, string str) {
	Revise.DrawHead = head;
	Revise.funcname = str;
	vector<string>strs = { u8"1",u8"2", u8"3", u8"4", u8"5", u8"6", u8"7", u8"8" };
	for (int i = 0; i < strs.size(); ++i) {
		if (strs[i].empty())continue;
		SDL_Texture* text = nullptr;
		while (!text) SetTTFTexture(rend, sets.returnfont_O4(), &text, strs[i]);
		pac.nums[i] = text;
	}
	for (int i = 0; i < pac.playersname.size(); ++i) {
		if (pac.playersname[i].empty())continue;
		SDL_Texture* text = nullptr;
		while (!text) SetTTFTexture(rend, sets.returnfont_O4(), &text, pac.playersname[i]);
		pac.names[i] = text;
	}
}

void MORE_BUTTONS_ANDGAMESET::InitAllButton(SDL_Renderer* rend) {
	for (int i = 0; i < buttonmsg.size(); ++i)
		InitButtonClicked(rend, buttonmsg[i]);
}
void MORE_BUTTONS_ANDGAMESET::InitButtonClicked(SDL_Renderer* rend, ButtonMessage& BM) {
	BM.clicked.open = false;
	BM.button_rect.h = OSIZE / 4;
	if (BM.message.funcstate == 2) {
		BM.clicked.value = 1;
		BM.message.mbs[0].option = -1;
		BM.message.mbs[0].func = 4;
		BM.message.mbs[0].open = false;
		BM.message.mbs[0].text_str = {};
		if (BM.message.mbs[0].text)SDL_DestroyTexture(BM.message.mbs[0].text);
		SDL_Texture* text = nullptr;
		while (!text) SetTTFTexture(rend, sets.returnfont_O4(), &text, u8"种子号", { 0,0,0,255 });
		BM.message.mbs[0].text = text;
	}
	else if (BM.message.funcstate == 3) {
		BM.clicked.value = 1;
		BM.clicked.stop = false;
		BM.message.mbs[0].option = -1;
		BM.message.mbs[0].func = 4;
		BM.message.mbs[0].open = false;
		BM.message.mbs[0].text_str = {};
		if (BM.message.mbs[0].text)SDL_DestroyTexture(BM.message.mbs[0].text);
		SDL_Texture* text = nullptr;
		while (!text) SetTTFTexture(rend, sets.returnfont_O4(), &text, u8"长", { 0,0,0,255 });
		BM.message.mbs[0].text = text;

		BM.message.mbs[1].option = -1;
		BM.message.mbs[1].func = 4;
		BM.message.mbs[1].open = false;
		BM.message.mbs[1].text_str = {};
		if (BM.message.mbs[1].text)SDL_DestroyTexture(BM.message.mbs[1].text);
		SDL_Texture* texts = nullptr;
		while (!texts) SetTTFTexture(rend, sets.returnfont_O4(), &texts, u8"宽", { 0,0,0,255 });
		BM.message.mbs[1].text = texts;
	}
	else if (BM.message.funcstate == 4) {
		BM.clicked.value = 1;
	}
	else if (BM.message.funcstate == 5) {
		BM.clicked.value = 3;
	}
	else if (BM.message.funcstate == 6) {
		BM.clicked.value = 1;
		BM.clicked.stop_value = 2;
	}
	else if (BM.message.funcstate == 7) {
		pac.players = 2;
		pac.DrawOrder = { {1},{2} };
		BM.text_option.clear();
		BM.text_option.emplace_back(pac.names[0]);
		BM.text_option.emplace_back(pac.names[1]);
		morebuttonsmsg mbsm = {};
		mbsm.option = -1;
		mbsm.func = 1;
		BM.message.mbs.emplace_back(mbsm);
		morebuttonsmsg mbsms = {};
		mbsms.option = -1;
		mbsms.func = 1;
		BM.message.mbs.emplace_back(mbsms);
	}
	else if (BM.message.funcstate == 8) {
		for (int i = 0; i < BM.message.mbs.size(); ++i)
			BM.message.mbs[i].open = false;
	}
	else if (BM.message.funcstate == 9) {
		for (int i = 0; i < BM.message.mbs.size(); ++i)
			BM.message.mbs[i].open = false;
		BM.message.mbs[0].open = true;
	}
}
void MORE_BUTTONS_ANDGAMESET::setbutton(SDL_Renderer* rend, TTF_Font* font_O3, TTF_Font* font_O4, TTF_Font* font_O5, int interval, bmsg_gameset bm) {
	ButtonMessage BM;
	for (int i = 0; i < bm.strs.size(); ++i) {
		if (!bm.strs[i].empty()) {
			for (int j = 0; j < bm.strs[i].size(); ++j) {
				if (bm.strs[i][j].empty()) continue;
				if (i == 1) {
					vector<SDL_Texture*> texts = {};
					vector<string> vecstrs = textedt.CatStrings_utf8(bm.strs[i][j], 20 * OSIZE / 6, OSIZE / 5);
					for (int k = 0; k < vecstrs.size(); ++k) {
						SDL_Texture* text = nullptr;
						while (!text) {
							SetTTFTexture(rend, font_O5, &text, vecstrs[k]);
						}
						texts.emplace_back(text);
					}
					BM.text_other.emplace_back(texts);
				}
				else {
					SDL_Texture* text = nullptr;
					while (!text) {
						if (i == 0) SetTTFTexture(rend, font_O3, &text, bm.strs[i][j]);
						else  if (i == 2) SetTTFTexture(rend, font_O4, &text, bm.strs[i][j]);
					}
					if (i == 0) BM.text = text;
					else if (i == 2) BM.text_option.emplace_back(text);
				}
			}
		}
	}
	BM.message.funcstate = bm.funcstate;
	BM.message.function = bm.funckind;
	{
		if (BM.message.funcstate == 1) BM.message.buttonkind = 0;
		else if (BM.message.funcstate == 2) {
			BM.message.buttonkind = 1;
			morebuttonsmsg mbsm = {};
			mbsm.option = -1;
			mbsm.func = 4;
			SDL_Texture* text = nullptr;
			while (!text) SetTTFTexture(rend, font_O4, &text, u8"种子号", { 255,255,255,255 });
			mbsm.text = text;
			BM.message.mbs.emplace_back(mbsm);
		}
		else if (BM.message.funcstate == 3) {
			BM.message.buttonkind = 1;
			morebuttonsmsg mbsm = {};
			mbsm.option = -1;
			mbsm.func = 4;
			SDL_Texture* text = nullptr;
			while (!text) SetTTFTexture(rend, font_O4, &text, u8"长", { 255,255,255,255 });
			mbsm.text = text;
			BM.message.mbs.emplace_back(mbsm);

			morebuttonsmsg mbsms = {};
			mbsms.option = -1;
			mbsms.func = 4;
			SDL_Texture* texts = nullptr;
			while (!texts) SetTTFTexture(rend, font_O4, &texts, u8"宽", { 255,255,255,255 });
			mbsms.text = texts;
			BM.message.mbs.emplace_back(mbsms);
		}
		else if (BM.message.funcstate == 4) BM.message.buttonkind = 2;
		else if (BM.message.funcstate == 5) BM.message.buttonkind = 1;
		else if (BM.message.funcstate == 6) BM.message.buttonkind = 1;
		else if (BM.message.funcstate == 7) {
			for (int i = 0; i < 2; ++i) {
				SDL_Texture* text = nullptr;
				while (!text) SetTTFTexture(rend, font_O4, &text, pac.playersname[i]);
				BM.text_option.emplace_back(text);
			}
			BM.message.buttonkind = 4;
			morebuttonsmsg mbsm = {};
			mbsm.option = -1;
			mbsm.func = 1;
			BM.message.mbs.emplace_back(mbsm);
			morebuttonsmsg mbsms = {};
			mbsms.option = -1;
			mbsms.func = 1;
			BM.message.mbs.emplace_back(mbsms);
		}
		else if (BM.message.funcstate == 8) {
			BM.message.buttonkind = 3;
			for (int i = 0; i < BM.text_option.size(); ++i) {
				morebuttonsmsg mbsm = {};
				mbsm.option = i + 1;
				mbsm.func = 3;
				BM.message.mbs.emplace_back(mbsm);
			}
		}
		else if (BM.message.funcstate == 9) {
			BM.message.buttonkind = 3;
			for (int i = 0; i < BM.text_option.size(); ++i) {
				morebuttonsmsg mbsm = {};
				mbsm.option = i + 1;
				mbsm.func = 3;
				BM.message.mbs.emplace_back(mbsm);
			}
		}
		InitButtonClicked(rend, BM);
	}
	buttonmsg.emplace_back(BM);
}
void MORE_BUTTONS_ANDGAMESET::setmap(SDL_Renderer* rend, int num, string filename, bool insert) {
	filename = GTU(filename);
	DrawMaps::DrawMapMessage dm;
	dm.filevalue = num;
	vector<string>strs = {};
	filecontroller.LoadGameMap(dm.map, strs, dm.camp, filename);
	if (!dm.map.empty()) dm.littleMapN = (double)(3 * OSIZE) / ((dm.map.size() >= dm.map[0].size() ? dm.map.size() : dm.map[0].size()) * OSIZE);
	for (int i = 0; i < strs.size(); ++i) {
		if (strs[i].empty())continue;
		SDL_Texture* text = nullptr;
		while (!text) SetTTFTexture(rend, sets.returnfont_O4(), &text, strs[i]);
		dm.texts.emplace_back(text);
	}
	if (!insert)drawmaps.maps.emplace_back(dm);
	else drawmaps.maps.insert(drawmaps.maps.begin(), dm);
}
void MORE_BUTTONS_ANDGAMESET::setcusmap(SDL_Renderer* rend, int num, string filename, bool insert, bool pass) {
	filename = GTU(filename);
	DrawMaps::DrawCusMapMessage dcm;
	dcm.filevalue = num;
	vector<string>strs = {};
	if (Revise.funcname == "自制关卡" || Revise.funcname == "关卡" || pass) dcm.em.mapkind = 2;
	else dcm.em.mapkind = 1;
	filecontroller.LoadCustomDrawmap(dcm.map, strs, dcm.em, filename, (Revise.funcname == "关卡"));
	if (!dcm.map.empty()) dcm.littleMapN = (double)(3 * OSIZE) / ((dcm.map.size() >= dcm.map[0].size() ? dcm.map.size() : dcm.map[0].size()) * OSIZE);
	for (int i = 0; i < strs.size(); ++i) {
		if (strs[i].empty())continue;
		if (!dcm.listvalue && strs[i] == u8"______________________________")dcm.listvalue = i;
		SDL_Texture* text = nullptr;
		while (!text) SetTTFTexture(rend, sets.returnfont_O4(), &text, strs[i]);
		dcm.texts.emplace_back(text);
	}
	if (!insert)drawmaps.cusmaps.emplace_back(dcm);
	else drawmaps.cusmaps.insert(drawmaps.cusmaps.begin(), dcm);
}
void MORE_BUTTONS_ANDGAMESET::setrecordmap(SDL_Renderer* rend, int num, string filename, bool insert) {
	filename = GTU(filename);
	DrawMaps::DrawRecordMessage drm;
	drm.filevalue = num;
	vector<string>strs = {};
	filecontroller.LoadRecord(drm.map, strs, filename);
	if (!drm.map.empty()) drm.littleMapN = (double)(3 * OSIZE) / ((drm.map.size() >= drm.map[0].size() ? drm.map.size() : drm.map[0].size()) * OSIZE);
	for (int i = 0; i < strs.size(); ++i) {
		if (strs[i].empty())continue;
		SDL_Texture* text = nullptr;
		while (!text) SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
		drm.texts.emplace_back(text);
		if (i < 4) {
			SDL_Texture* text = nullptr;
			while (!text) SetTTFTexture(rend, sets.returnfont_O4(), &text, strs[i]);
			drm.front.emplace_back(text);
		}
	}
	if (!insert)drawmaps.record.records.emplace_back(drm);
	else drawmaps.record.records.insert(drawmaps.record.records.begin(), drm);
}
void MORE_BUTTONS_ANDGAMESET::setModeTextSlidingbar() {
	slid.slidingbar.setBKWinmsg({ Revise.DrawHead.x + OSIZE / 10 + 23 * OSIZE / 6,Revise.DrawHead.y + OSIZE / 10,0 }, OSIZE / 8, 7 * OSIZE - OSIZE / 5, { 0,0,0,255 });
	slid.slidingbar.setLWinmsg({ Revise.DrawHead.x + OSIZE / 10 + 23 * OSIZE / 6,Revise.DrawHead.y + OSIZE / 10,0 }, OSIZE / 8, (7 * OSIZE - OSIZE / 5) * (7 * OSIZE - OSIZE / 5) / (Revise.Tail_y - Revise.DrawHead.y), { 255, 255, 255, 255 });
	slid.slidingbar.sethave();
}
void MORE_BUTTONS_ANDGAMESET::setDrawMapSlidingbar() {
	drawmaps.slid.slidingbar.setBKWinmsg({ Revise.DrawHead.x + OSIZE / 15 + 85 * OSIZE / 12,Revise.DrawHead.y + OSIZE / 10,0 }, OSIZE / 8, 7 * OSIZE - OSIZE / 5, { 0,0,0,255 });
	drawmaps.slid.slidingbar.setLWinmsg({ Revise.DrawHead.x + OSIZE / 15 + 85 * OSIZE / 12,Revise.DrawHead.y + OSIZE / 10,0 }, OSIZE / 8, (7 * OSIZE - OSIZE / 5) * (7 * OSIZE - OSIZE / 5) / (3.25 * OSIZE * drawmaps.names.size() - OSIZE / 5), { 255, 255, 255, 255 });
	drawmaps.slid.slidingbar.sethave();
}
void MORE_BUTTONS_ANDGAMESET::setRecordTextSlidingbar() {
	int num = 0;
	for (int i = 0; i < drawmaps.record.records.size(); ++i) {
		if (drawmaps.record.records[i].open) {
			num = drawmaps.record.records[i].texts.size();
			break;
		}
	}
	drawmaps.record.slid.slidingbar.setBKWinmsg({ Revise.DrawHead.x + OSIZE / 15 + 85 * OSIZE / 12,Revise.DrawHead.y + OSIZE / 10,0 }, OSIZE / 8, 7 * OSIZE - OSIZE / 5, { 0,0,0,255 });
	drawmaps.record.slid.slidingbar.setLWinmsg({ Revise.DrawHead.x + OSIZE / 15 + 85 * OSIZE / 12,Revise.DrawHead.y + OSIZE / 10,0 }, OSIZE / 8, (7 * OSIZE - OSIZE / 5) * (7 * OSIZE - OSIZE / 5) / (num * (OSIZE / 5 + 2)), { 255, 255, 255, 255 });
	drawmaps.record.slid.slidingbar.sethave();
}
void MORE_BUTTONS_ANDGAMESET::setMapControlllerSlidingbar(int all) {
	drawmaps.mapcontroller.slid.slidingbar.setBKWinmsg({ Revise.DrawHead.x + OSIZE / 15 + 85 * OSIZE / 12,Revise.DrawHead.y + OSIZE / 10,0 }, OSIZE / 8, 7 * OSIZE - OSIZE / 5, { 0,0,0,255 });
	drawmaps.mapcontroller.slid.slidingbar.setLWinmsg({ Revise.DrawHead.x + OSIZE / 15 + 85 * OSIZE / 12,Revise.DrawHead.y + OSIZE / 10,0 }, OSIZE / 8, (7 * OSIZE - OSIZE / 5) * (7 * OSIZE - OSIZE / 5) / all, { 255, 255, 255, 255 });
	drawmaps.mapcontroller.slid.slidingbar.sethave();
}
void MORE_BUTTONS_ANDGAMESET::setMapSizeTexture() {

}

int MORE_BUTTONS_ANDGAMESET::GetKindValue() {
	if (Revise.funcname == "自制关卡" || Revise.funcname == "关卡")return 1;
	else if (Revise.funcname == "遭遇战")return 2;
	else if (Revise.funcname == "人机对战")return 3;
	else if (Revise.funcname == "读档")return 4;
	else if (Revise.funcname == "联机模式")return 5;
	else if (Revise.funcname == "地图编辑器")return 6;
}
void MORE_BUTTONS_ANDGAMESET::SetButtonsRect(RBP head) {
	SDL_Rect place = { head.x,head.y,0,0 };
	int w = 0, h = 0;
	for (int i = 0; i < buttonmsg.size(); ++i) {
		if (FindKind_E(buttonmsg[i].message.function, Revise.funcname)) {
			if (Revise.funcname == "关卡" && buttonmsg[i].message.funcstate == 1)continue;
			if (buttonmsg[i].message.funcstate == 10) {
				if (Revise.funcname == "读档") {
					if (drawmaps.maps.empty())buttonmsg[i].text_rect = {};
					else {
						bool op = false;
						for (int j = 0; j < drawmaps.maps.size(); ++j) {
							if (drawmaps.maps[j].open) {
								op = true;
								drawmaps.maps[j].rect = place;
								break;
							}
						}
						if (op) buttonmsg[i].text_rect = { place.x + 17 * OSIZE / 6,Revise.DrawHead.y + 6 * OSIZE ,OSIZE,OSIZE / 2 };
						else  buttonmsg[i].text_rect = {};
					}
				}
				else if (Revise.funcname == "联机模式" || Revise.funcname == "地图编辑器") buttonmsg[i].text_rect = { place.x + 17 * OSIZE / 6,Revise.DrawHead.y + 6 * OSIZE ,OSIZE,OSIZE / 2 };
				else if (Revise.funcname == "自制关卡" || Revise.funcname == "关卡") {
					if (drawmaps.cusmaps.empty())buttonmsg[i].text_rect = {};
					bool op = false;
					for (int j = 0; j < drawmaps.cusmaps.size(); ++j) {
						if (drawmaps.cusmaps[j].open) {
							op = true;
							drawmaps.cusmaps[j].rect = place;
							place.y += (OSIZE / 4 + 1) * drawmaps.cusmaps[j].texts.size();
							break;
						}
					}
					if (op) {
						if (place.y + OSIZE / 4 + 1 < Revise.DrawHead.y + 6 * OSIZE) buttonmsg[i].text_rect = { place.x + 17 * OSIZE / 6,Revise.DrawHead.y + 6 * OSIZE,OSIZE,OSIZE / 2 };
						else buttonmsg[i].text_rect = { place.x + 17 * OSIZE / 6,place.y + OSIZE / 4,OSIZE,OSIZE / 2 };
						place.y += 3 * OSIZE / 4;
					}
					else buttonmsg[i].text_rect = {};
				}
				else {
					buttonmsg[i].text_rect = { place.x + 17 * OSIZE / 6,place.y + OSIZE / 4,OSIZE,OSIZE / 2 };
					place.y += 3 * OSIZE / 4;
				}
			}
			else buttonmsg[i].text_rect = place;
			SDL_QueryTexture(buttonmsg[i].text, NULL, NULL, &w, &h);
			if (!buttonmsg[i].text_option.empty()) {
				if (buttonmsg[i].message.funcstate >= 2 && buttonmsg[i].message.funcstate <= 6) {
					if (buttonmsg[i].message.funcstate != 4) {
						if (buttonmsg[i].clicked.open) {
							buttonmsg[i].button_rect = { place.x + w + 2,place.y + (h - OSIZE / 4) / 2,OSIZE,OSIZE / 4 * static_cast<int>(buttonmsg[i].text_option.size() + 1) };
						}
						else buttonmsg[i].button_rect = { place.x + w + 2,place.y + (h - OSIZE / 4) / 2,OSIZE,OSIZE / 4 };
					}
					else {//4
						buttonmsg[i].button_rect = { place.x + 2,place.y + 1 + h ,OSIZE * static_cast<int>(buttonmsg[i].text_option.size()),OSIZE / 4 };
						place.y += OSIZE / 4 + 1;
					}
					place.y += 1 + h;
					if (buttonmsg[i].message.funcstate == 2 && buttonmsg[i].clicked.value == 2) {
						buttonmsg[i].message.mbs[0].mb_rect =
						{ place.x + OSIZE / 3,place.y,2 * OSIZE,OSIZE / 4 };
						place.y += OSIZE / 4 + 1;
					}
					if (buttonmsg[i].message.funcstate == 3 && buttonmsg[i].clicked.value == 5) {
						buttonmsg[i].message.mbs[0].mb_rect =
						{ place.x + OSIZE / 3,place.y,OSIZE,OSIZE / 4 };
						buttonmsg[i].message.mbs[1].mb_rect =
						{ place.x + OSIZE / 3 + OSIZE + 2,place.y,OSIZE,OSIZE / 4 };
						place.y += OSIZE / 4 + 1;
					}
				}
				else if (buttonmsg[i].message.funcstate > 6 && buttonmsg[i].message.funcstate <= 9) {
					place.y += 1 + h;
					if (buttonmsg[i].message.funcstate == 8 || buttonmsg[i].message.funcstate == 9)
						buttonmsg[i].button_rect = { place.x,place.y,3 * OSIZE,OSIZE / 4 * static_cast<int>(buttonmsg[i].text_option.size()) };
					else {
						pac.rect = { place.x,place.y,OSIZE / 4,OSIZE / 4 };
						buttonmsg[i].button_rect = { place.x + OSIZE / 4,place.y,3 * OSIZE - OSIZE / 4,OSIZE / 4 * static_cast<int>(buttonmsg[i].text_option.size()) };
					}
					if (buttonmsg[i].message.funcstate == 8 || buttonmsg[i].message.funcstate == 9) {
						for (int j = 0; j < buttonmsg[i].message.mbs.size(); ++j) {
							buttonmsg[i].message.mbs[j].mb_rect = { place.x + 3 * OSIZE + 1,place.y + 1,OSIZE / 4 - 2,OSIZE / 4 - 2 };
							place.y += OSIZE / 4;
						}
					}
					if (buttonmsg[i].message.funcstate == 7) {
						buttonmsg[i].message.mbs[0].mb_rect = { place.x + w + 2,place.y - 1 - h + (h - OSIZE / 4) / 2,OSIZE / 4,OSIZE / 4 };
						buttonmsg[i].message.mbs[1].mb_rect = { place.x + w + 2 + OSIZE / 4 + 2,place.y - 1 - h + (h - OSIZE / 4) / 2,OSIZE / 4,OSIZE / 4 };
						place.y += OSIZE / 4 * static_cast<int>(buttonmsg[i].text_option.size()) + 1;
					}
					place.y += 1;
				}
			}
			place.y += 1;
			if (buttonmsg[i].message.funcstate == 1)place.y += h;
			if (!buttonmsg[i].text_other.empty()) {
				buttonmsg[i].text_other_rect = { place.x + OSIZE / 3,place.y,0,0 };
				SDL_QueryTexture(buttonmsg[i].text_other[0][0], NULL, NULL, NULL, &h);
				int num = 0;
				{
					num = buttonmsg[i].clicked.value - 1;
					if (buttonmsg[i].message.funcstate == 1)num = GetKindValue() - 1;
					else if (buttonmsg[i].message.funcstate == 3)num += 1;
					else if (buttonmsg[i].message.funcstate == 4)num = 0;
				}
				if (Revise.funcname != "关卡") place.y += h * buttonmsg[i].text_other[num].size() + 2;
			}
			place.y += 2;
			if (i == 2 && (Revise.funcname == "遭遇战" || Revise.funcname == "人机对战") && buttonmsg[i - 1].clicked.value == 3) {
				for (int i = 0; i < drawmaps.cusmaps.size(); ++i) {
					if (drawmaps.cusmaps[i].open) {
						place.y += OSIZE / 10;
						drawmaps.cusmaps[i].rect = place;
						place.y += (OSIZE / 4) * drawmaps.cusmaps[i].texts.size() + OSIZE / 4;
						break;
					}
				}
			}
		}
	}
	if (head.num != 2) {//1 滑动栏调整按键坐标  2 按键选项调出输入栏调整按键坐标  3 玩家栏增加刷新滑动栏
		place.y += OSIZE / 10;
		if (head.num == 3) {
			Revise.Tail_y = place.y - slid.print_y;
			if (Revise.Tail_y - Revise.DrawHead.y >= (7 * OSIZE - OSIZE / 5)) {
				if (!slid.slidingbar.returnhave())setModeTextSlidingbar();
				else {
					slid.slidingbar.setLWinhigh((7 * OSIZE - OSIZE / 5) * (7 * OSIZE - OSIZE / 5) / (Revise.Tail_y - Revise.DrawHead.y));
					slid.slidingbar.TestLWinY(Revise.Tail_y - Revise.DrawHead.y, abs(slid.print_y));
				}
			}
			else {
				slid.slidingbar.clearmsg();
				Revise.Tail_y = 0;
				slid.print_y = 0;
				slid.keep = false;
			}
		}
		else {
			if (!slid.keep) {
				Revise.Tail_y = place.y;
				slid.keep = true;
			}
			if (!slid.slidingbar.returnhave() && Revise.Tail_y - Revise.DrawHead.y >= (7 * OSIZE - OSIZE / 5))setModeTextSlidingbar();
			else if (head.num != 1) {
				slid.slidingbar.clearmsg();
				Revise.Tail_y = 0;
				slid.print_y = 0;
				slid.keep = false;
			}
		}
	}
}
void MORE_BUTTONS_ANDGAMESET::SetDrawmapValueAndRect(SDL_Renderer* rend) {
	if ((Revise.funcname == "读档" || (Revise.funcname == "地图编辑器" && drawmaps.mapcontroller.open)) && drawmaps.names.empty()) {
		drawmaps.getFileNames.setGDMmsg(filecontroller.returnAf());
		vector<string>strs = drawmaps.getFileNames.getFileNames();
		drawmaps.names.clear();
		for (int i = strs.size() - 1; i >= 0; --i)drawmaps.names.emplace_back(strs[i]);
		if (!drawmaps.UnitMasks[0]) drawmaps.UnitMasks[0] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/UnitMasks/SelfMask_building.png");
		if (!drawmaps.UnitMasks[1]) drawmaps.UnitMasks[1] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/UnitMasks/SelfMask_army.png");
		if (!drawmaps.UnitMasks[2]) drawmaps.UnitMasks[2] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/UnitMasks/FriendMask_building.png");
		if (!drawmaps.UnitMasks[3]) drawmaps.UnitMasks[3] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/UnitMasks/FriendMask_army.png");
		if (!drawmaps.UnitMasks[4]) drawmaps.UnitMasks[4] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/UnitMasks/EnemyMask_building.png");
		if (!drawmaps.UnitMasks[5]) drawmaps.UnitMasks[5] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/UnitMasks/EnemyMask_army.png");
	}
	if (drawmaps.names.size() != drawmaps.getFileNames.getFileNames().size()) {
		vector<string>strs = drawmaps.getFileNames.getFileNames();
		drawmaps.names.clear();
		for (int i = strs.size() - 1; i >= 0; --i)drawmaps.names.emplace_back(strs[i]);
	}
	if (drawmaps.names.size() <= 2) {
		if (drawmaps.slid.slidingbar.returnhave())drawmaps.slid.slidingbar.clearmsg();
		if (!drawmaps.maps.empty()) {
			for (int i = 0; i < drawmaps.maps.size(); ++i) {
				for (int j = 0; j < drawmaps.maps[i].texts.size(); ++j)
					if (drawmaps.maps[i].texts[j])SDL_DestroyTexture(drawmaps.maps[i].texts[j]);
			}
			drawmaps.maps.clear();
		}
		for (int i = 0; i < drawmaps.names.size(); ++i)
			setmap(rend, i, drawmaps.names[i], false);
		for (int i = 0; i < drawmaps.maps.size(); ++i) {
			drawmaps.maps[i].draw = { Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12,Revise.DrawHead.y + OSIZE / 10 + (int)(3.25 * OSIZE) * drawmaps.maps[i].filevalue,drawmaps.maps[i].draw.w,3 * OSIZE };
			if (drawmaps.mapcontroller.open)drawmaps.maps[i].rect = { Revise.DrawHead.x + OSIZE / 10 ,drawmaps.maps[i].draw.y,0,0 };
			else drawmaps.maps[i].rect = { Revise.DrawHead.x + OSIZE / 10 ,Revise.DrawHead.y + OSIZE / 10 + OSIZE,0,0 };
			if (i == 0 && !drawmaps.mapcontroller.open)drawmaps.maps[i].open = true;
		}
	}
	else {
		if (drawmaps.slid.slidingbar.returnhave()) {
			for (int i = drawmaps.maps.size() - 1; i >= 0; --i) {
				drawmaps.maps[i].draw = { Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12, drawmaps.slid.slidingbar.returnPrintPlace({ Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12,
					Revise.DrawHead.y + OSIZE / 10 ,0},drawmaps.names.size() * (int)(3.3 * OSIZE)).y + drawmaps.maps[i].filevalue * (int)(3.25 * OSIZE),drawmaps.maps[i].draw.w,3 * OSIZE };
				if (drawmaps.maps[i].draw.y + 3.25 * OSIZE <= Revise.DrawHead.y + OSIZE / 10 || drawmaps.maps[i].draw.y >= Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10) {
					for (int j = 0; j < drawmaps.maps[i].texts.size(); ++j)
						if (drawmaps.maps[i].texts[j])SDL_DestroyTexture(drawmaps.maps[i].texts[j]);
					drawmaps.maps.erase(drawmaps.maps.begin() + i);
				}
			}
			for (int i = 0; i < drawmaps.names.size(); ++i) {
				bool b = false;
				for (int j = 0; j < drawmaps.maps.size(); ++j) {
					if (drawmaps.maps[j].filevalue == i) {
						b = true;
						break;
					}
				}
				if (b)continue;
				bool br = false;
				if (!drawmaps.maps.empty() && drawmaps.maps[0].filevalue - 1 == i) {
					if (drawmaps.maps[0].draw.y > Revise.DrawHead.y + OSIZE / 10)br = true;
				}
				else if (!drawmaps.maps.empty() && drawmaps.maps[drawmaps.maps.size() - 1].filevalue + 1 == i) {
					if (drawmaps.maps[drawmaps.maps.size() - 1].draw.y + 3.25 * OSIZE < Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10)br = true;
					else break;
				}
				if (br) {
					bool ins = false;
					if (!drawmaps.maps.empty() && drawmaps.maps[0].filevalue > i)ins = true;
					setmap(rend, i, drawmaps.names[i], ins);
				}
			}
			if (!drawmaps.mapcontroller.open) {
				int num = 0;
				for (int i = 0; i < drawmaps.maps.size(); ++i) {
					drawmaps.maps[i].draw = { Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12, drawmaps.slid.slidingbar.returnPrintPlace({ Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12,
						Revise.DrawHead.y + OSIZE / 10 ,0},drawmaps.names.size() * (int)(3.3 * OSIZE)).y + drawmaps.maps[i].filevalue * (int)(3.25 * OSIZE),drawmaps.maps[i].draw.w,3 * OSIZE };
					if (drawmaps.mapcontroller.open)drawmaps.maps[i].rect = { Revise.DrawHead.x + OSIZE / 10 ,drawmaps.maps[i].draw.y,0,0 };
					else drawmaps.maps[i].rect = { Revise.DrawHead.x + OSIZE / 10 ,Revise.DrawHead.y + OSIZE / 10 + OSIZE,0,0 };
					if (drawmaps.maps[i].open)num = 1;
					if (num != 1)num = 2;
				}
				if (num == 2)drawmaps.maps[0].open = true;
			}
			else {
				for (int i = 0; i < drawmaps.maps.size(); ++i) {
					drawmaps.maps[i].draw = { Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12, drawmaps.slid.slidingbar.returnPrintPlace({ Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12,
						Revise.DrawHead.y + OSIZE / 10 ,0},drawmaps.names.size() * (int)(3.3 * OSIZE)).y + drawmaps.maps[i].filevalue * (int)(3.25 * OSIZE),drawmaps.maps[i].draw.w,3 * OSIZE };
					if (drawmaps.mapcontroller.open)drawmaps.maps[i].rect = { Revise.DrawHead.x + OSIZE / 10 ,drawmaps.maps[i].draw.y,0,0 };
					else drawmaps.maps[i].rect = { Revise.DrawHead.x + OSIZE / 10 ,Revise.DrawHead.y + OSIZE / 10 + OSIZE,0,0 };
				}
			}
		}
		else {
			if (!drawmaps.maps.empty()) {
				for (int i = 0; i < drawmaps.maps.size(); ++i) {
					for (int j = 0; j < drawmaps.maps[i].texts.size(); ++j)
						if (drawmaps.maps[i].texts[j])SDL_DestroyTexture(drawmaps.maps[i].texts[j]);
				}
				drawmaps.maps.clear();
			}
			for (int i = 0; i < drawmaps.names.size(); ++i) {
				setmap(rend, i, drawmaps.names[i], false);
			}
			for (int i = 0; i < drawmaps.maps.size(); ++i) {
				drawmaps.maps[i].draw = { Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12,Revise.DrawHead.y + OSIZE / 10 + (int)(3.25 * OSIZE) * drawmaps.maps[i].filevalue,drawmaps.maps[i].draw.w,3 * OSIZE };
				if (drawmaps.mapcontroller.open)drawmaps.maps[i].rect = { Revise.DrawHead.x + OSIZE / 10 ,drawmaps.maps[i].draw.y,0,0 };
				else drawmaps.maps[i].rect = { Revise.DrawHead.x + OSIZE / 10 ,Revise.DrawHead.y + OSIZE / 10 + OSIZE,0,0 };
				if (i == 0 && !drawmaps.mapcontroller.open)drawmaps.maps[i].open = true;
			}
			setDrawMapSlidingbar();
		}
	}
}
void MORE_BUTTONS_ANDGAMESET::SetCusDrawmapValueAndRect(SDL_Renderer* rend) {
	if ((Revise.funcname == "遭遇战" || Revise.funcname == "人机对战" || (Revise.funcname == "地图编辑器" && drawmaps.mapcontroller.open)) && drawmaps.names.empty()) {
		if (Revise.funcname == "地图编辑器" && drawmaps.mapcontroller.mod == 3)drawmaps.getFileNames.setGDMmsg(filecontroller.returnPf());
		else drawmaps.getFileNames.setGDMmsg(filecontroller.returnCf());
		drawmaps.names = drawmaps.getFileNames.getFileNames();
	}
	else if (Revise.funcname == "自制关卡" && drawmaps.names.empty()) {
		drawmaps.getFileNames.setGDMmsg(filecontroller.returnPf());
		drawmaps.names = drawmaps.getFileNames.getFileNames();
	}
	else if (Revise.funcname == "关卡" && drawmaps.names.empty()) {
		drawmaps.getFileNames.setGDMmsg(filecontroller.returnLf());
		drawmaps.getFileNames.setFileNames();
		drawmaps.names = drawmaps.getFileNames.getFileNames();
	}
	if (drawmaps.names.size() != drawmaps.getFileNames.getFileNames().size())
		drawmaps.names = drawmaps.getFileNames.getFileNames();
	if (drawmaps.names.size() <= 2) {
		if (drawmaps.slid.slidingbar.returnhave())drawmaps.slid.slidingbar.clearmsg();
		if (!drawmaps.cusmaps.empty()) {
			for (int i = 0; i < drawmaps.maps.size(); ++i) {
				for (int j = 0; j < drawmaps.cusmaps[i].texts.size(); ++j)
					if (drawmaps.maps[i].texts[j])SDL_DestroyTexture(drawmaps.cusmaps[i].texts[j]);
			}
			drawmaps.cusmaps.clear();
		}
		for (int i = 0; i < drawmaps.names.size(); ++i)
			setcusmap(rend, i, drawmaps.names[i], false, (Revise.funcname == "地图编辑器" && drawmaps.mapcontroller.mod == 3));
		for (int i = 0; i < drawmaps.cusmaps.size(); ++i) {
			drawmaps.cusmaps[i].draw = { Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12,Revise.DrawHead.y + OSIZE / 10 + (int)(3.25 * OSIZE) * drawmaps.cusmaps[i].filevalue,drawmaps.cusmaps[i].draw.w,3 * OSIZE };
			if (drawmaps.mapcontroller.open)drawmaps.cusmaps[i].rect = { Revise.DrawHead.x + OSIZE / 10 ,drawmaps.cusmaps[i].draw.y,0,0 };
			else {
				if (Revise.funcname == "关卡") { drawmaps.cusmaps[i].rect = { Revise.DrawHead.x + OSIZE / 10 ,Revise.DrawHead.y + OSIZE / 10,0,0 }; }
				else { drawmaps.cusmaps[i].rect = { Revise.DrawHead.x + OSIZE / 10 ,Revise.DrawHead.y + OSIZE / 10 + OSIZE,0,0 }; }
			}
			if (i == 0 && !drawmaps.mapcontroller.open)drawmaps.cusmaps[i].open = true;
		}
	}
	else {
		if (drawmaps.slid.slidingbar.returnhave()) {
			for (int i = drawmaps.cusmaps.size() - 1; i >= 0; --i) {
				drawmaps.cusmaps[i].draw = { Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12, drawmaps.slid.slidingbar.returnPrintPlace({ Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12,
					Revise.DrawHead.y + OSIZE / 10 ,0},drawmaps.names.size() * (int)(3.25 * OSIZE)).y + drawmaps.cusmaps[i].filevalue * (int)(3.25 * OSIZE),drawmaps.cusmaps[i].draw.w,3 * OSIZE };
				if (drawmaps.cusmaps[i].draw.y + 3.25 * OSIZE <= Revise.DrawHead.y + OSIZE / 10 || drawmaps.cusmaps[i].draw.y >= Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10) {
					for (int j = 0; j < drawmaps.cusmaps[i].texts.size(); ++j)
						if (drawmaps.cusmaps[i].texts[j])SDL_DestroyTexture(drawmaps.cusmaps[i].texts[j]);
					drawmaps.cusmaps.erase(drawmaps.cusmaps.begin() + i);
				}
			}
			for (int i = 0; i < drawmaps.names.size(); ++i) {
				bool b = false;
				for (int j = 0; j < drawmaps.cusmaps.size(); ++j) {
					if (drawmaps.cusmaps[j].filevalue == i) {
						b = true;
						break;
					}
				}
				if (b)continue;
				bool br = false;
				if (!drawmaps.cusmaps.empty() && drawmaps.cusmaps[0].filevalue - 1 == i) {
					if (drawmaps.cusmaps[0].draw.y > Revise.DrawHead.y + OSIZE / 10)br = true;
				}
				else if (!drawmaps.cusmaps.empty() && drawmaps.cusmaps[drawmaps.cusmaps.size() - 1].filevalue + 1 == i) {
					if (drawmaps.cusmaps[drawmaps.cusmaps.size() - 1].draw.y + 3.25 * OSIZE < Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10)br = true;
					else break;
				}
				if (br) {
					bool ins = false;
					if (!drawmaps.cusmaps.empty() && drawmaps.cusmaps[0].filevalue > i)ins = true;
					setcusmap(rend, i, drawmaps.names[i], ins, (Revise.funcname == "地图编辑器" && drawmaps.mapcontroller.mod == 3));
				}
			}
			if (!drawmaps.mapcontroller.open) {
				int num = 0;
				for (int i = 0; i < drawmaps.cusmaps.size(); ++i) {
					drawmaps.cusmaps[i].draw = { Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12, drawmaps.slid.slidingbar.returnPrintPlace({ Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12,
						Revise.DrawHead.y + OSIZE / 10 ,0},drawmaps.names.size() * (int)(3.25 * OSIZE)).y + drawmaps.cusmaps[i].filevalue * (int)(3.25 * OSIZE),drawmaps.cusmaps[i].draw.w,3 * OSIZE };
					if (drawmaps.mapcontroller.open)drawmaps.cusmaps[i].rect = { Revise.DrawHead.x + OSIZE / 10 ,drawmaps.cusmaps[i].draw.y,0,0 };
					else {
						if (Revise.funcname == "关卡") { drawmaps.cusmaps[i].rect = { Revise.DrawHead.x + OSIZE / 10 ,Revise.DrawHead.y + OSIZE / 10,0,0 }; }
						else { drawmaps.cusmaps[i].rect = { Revise.DrawHead.x + OSIZE / 10 ,Revise.DrawHead.y + OSIZE / 10 + OSIZE,0,0 }; }
					}
					if (drawmaps.cusmaps[i].open)num = 1;
					if (num != 1)num = 2;
				}
				if (num == 2)drawmaps.cusmaps[0].open = true;
			}
			else {
				for (int i = 0; i < drawmaps.cusmaps.size(); ++i) {
					drawmaps.cusmaps[i].draw = { Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12, drawmaps.slid.slidingbar.returnPrintPlace({ Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12,
						Revise.DrawHead.y + OSIZE / 10 ,0},drawmaps.names.size() * (int)(3.25 * OSIZE)).y + drawmaps.cusmaps[i].filevalue * (int)(3.25 * OSIZE),drawmaps.cusmaps[i].draw.w,3 * OSIZE };
					if (drawmaps.mapcontroller.open)drawmaps.cusmaps[i].rect = { Revise.DrawHead.x + OSIZE / 10 ,drawmaps.cusmaps[i].draw.y,0,0 };
					else {
						if (Revise.funcname == "关卡") { drawmaps.cusmaps[i].rect = { Revise.DrawHead.x + OSIZE / 10 ,Revise.DrawHead.y + OSIZE / 10,0,0 }; }
						else { drawmaps.cusmaps[i].rect = { Revise.DrawHead.x + OSIZE / 10 ,Revise.DrawHead.y + OSIZE / 10 + OSIZE,0,0 }; }
					}
				}
			}
		}
		else {
			if (!drawmaps.cusmaps.empty()) {
				for (int i = 0; i < drawmaps.cusmaps.size(); ++i) {
					for (int j = 0; j < drawmaps.cusmaps[i].texts.size(); ++j)
						if (drawmaps.cusmaps[i].texts[j])SDL_DestroyTexture(drawmaps.cusmaps[i].texts[j]);
				}
				drawmaps.cusmaps.clear();
			}
			for (int i = 0; i < drawmaps.names.size(); ++i) {
				setcusmap(rend, i, drawmaps.names[i], false, (Revise.funcname == "地图编辑器" && drawmaps.mapcontroller.mod == 3));
			}
			for (int i = 0; i < drawmaps.cusmaps.size(); ++i) {
				drawmaps.cusmaps[i].draw = { Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12,Revise.DrawHead.y + OSIZE / 10 + (int)(3.25 * OSIZE) * drawmaps.cusmaps[i].filevalue,drawmaps.cusmaps[i].draw.w,3 * OSIZE };
				if (drawmaps.mapcontroller.open)drawmaps.cusmaps[i].rect = { Revise.DrawHead.x + OSIZE / 10 ,drawmaps.cusmaps[i].draw.y,0,0 };
				else {
					if (Revise.funcname == "关卡") { drawmaps.cusmaps[i].rect = { Revise.DrawHead.x + OSIZE / 10 ,Revise.DrawHead.y + OSIZE / 10,0,0 }; }
					else { drawmaps.cusmaps[i].rect = { Revise.DrawHead.x + OSIZE / 10 ,Revise.DrawHead.y + OSIZE / 10 + OSIZE,0,0 }; }
				}
				if (i == 0 && !drawmaps.mapcontroller.open)drawmaps.cusmaps[i].open = true;
			}
			setDrawMapSlidingbar();
		}
	}
}
void MORE_BUTTONS_ANDGAMESET::SetRecordDrawmapValueAndRect(SDL_Renderer* rend) {
	if ((Revise.funcname == "记录") && drawmaps.names.empty()) {
		drawmaps.getFileNames.setGDMmsg(filecontroller.returnRf());
		vector<string>strs = drawmaps.getFileNames.getFileNames();
		drawmaps.names.clear();
		for (int i = strs.size() - 1; i >= 0; --i)drawmaps.names.emplace_back(strs[i]);
	}
	if (drawmaps.names.size() != drawmaps.getFileNames.getFileNames().size()) {
		vector<string>strs = drawmaps.getFileNames.getFileNames();
		drawmaps.names.clear();
		for (int i = strs.size() - 1; i >= 0; --i)drawmaps.names.emplace_back(strs[i]);
	}
	if (drawmaps.names.size() <= 2) {
		if (drawmaps.slid.slidingbar.returnhave())drawmaps.slid.slidingbar.clearmsg();
		if (!drawmaps.record.records.empty()) {
			for (int i = 0; i < drawmaps.maps.size(); ++i) {
				for (int j = 0; j < drawmaps.record.records[i].texts.size(); ++j)
					if (drawmaps.record.records[i].texts[j])SDL_DestroyTexture(drawmaps.record.records[i].texts[j]);
				for (int j = 0; j < drawmaps.record.records[i].front.size(); ++j)
					if (drawmaps.record.records[i].front[j])SDL_DestroyTexture(drawmaps.record.records[i].texts[j]);
			}
			drawmaps.record.records.clear();
		}
		for (int i = 0; i < drawmaps.names.size(); ++i)
			setrecordmap(rend, i, drawmaps.names[i], false);
		for (int i = 0; i < drawmaps.record.records.size(); ++i) {
			drawmaps.record.records[i].draw = { Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12,Revise.DrawHead.y + OSIZE / 10 + (int)(3.25 * OSIZE) * drawmaps.record.records[i].filevalue,drawmaps.record.records[i].draw.w,3 * OSIZE };
			drawmaps.record.records[i].rect = { Revise.DrawHead.x + OSIZE / 10,drawmaps.record.records[i].draw.y,0,0 };
		}
	}
	else {
		if (drawmaps.slid.slidingbar.returnhave()) {
			for (int i = drawmaps.record.records.size() - 1; i >= 0; --i) {
				drawmaps.record.records[i].draw = { Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12, drawmaps.slid.slidingbar.returnPrintPlace({ Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12,
					Revise.DrawHead.y + OSIZE / 10 ,0},drawmaps.names.size() * (int)(3.3 * OSIZE)).y + drawmaps.record.records[i].filevalue * (int)(3.25 * OSIZE),drawmaps.record.records[i].draw.w,3 * OSIZE };
				if (drawmaps.record.records[i].draw.y + 3.25 * OSIZE <= Revise.DrawHead.y + OSIZE / 10 || drawmaps.record.records[i].draw.y >= Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10) {
					for (int j = 0; j < drawmaps.record.records[i].texts.size(); ++j)
						if (drawmaps.record.records[i].texts[j])SDL_DestroyTexture(drawmaps.record.records[i].texts[j]);
					for (int j = 0; j < drawmaps.record.records[i].front.size(); ++j)
						if (drawmaps.record.records[i].front[j])SDL_DestroyTexture(drawmaps.record.records[i].texts[j]);
					drawmaps.record.records.erase(drawmaps.record.records.begin() + i);
				}
			}
			for (int i = 0; i < drawmaps.names.size(); ++i) {
				bool b = false;
				for (int j = 0; j < drawmaps.record.records.size(); ++j) {
					if (drawmaps.record.records[j].filevalue == i) {
						b = true;
						break;
					}
				}
				if (b)continue;
				bool br = false;
				if (!drawmaps.record.records.empty() && drawmaps.record.records[0].filevalue - 1 == i) {
					if (drawmaps.record.records[0].draw.y > Revise.DrawHead.y + OSIZE / 10)br = true;
				}
				else if (!drawmaps.record.records.empty() && drawmaps.record.records[drawmaps.record.records.size() - 1].filevalue + 1 == i) {
					if (drawmaps.record.records[drawmaps.record.records.size() - 1].draw.y + 3.25 * OSIZE < Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10)br = true;
					else break;
				}
				if (br) {
					bool ins = false;
					if (!drawmaps.record.records.empty() && drawmaps.record.records[0].filevalue > i)ins = true;
					setrecordmap(rend, i, drawmaps.names[i], ins);
				}
			}
			int num = 0;
			for (int i = 0; i < drawmaps.record.records.size(); ++i) {
				if (!drawmaps.record.records[i].open) {
					drawmaps.record.records[i].draw = { Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12, drawmaps.slid.slidingbar.returnPrintPlace({ Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12,
					Revise.DrawHead.y + OSIZE / 10 ,0},drawmaps.names.size() * (int)(3.3 * OSIZE)).y + drawmaps.record.records[i].filevalue * (int)(3.25 * OSIZE),drawmaps.record.records[i].draw.w,3 * OSIZE };
					drawmaps.record.records[i].rect = { Revise.DrawHead.x + OSIZE / 10,drawmaps.record.records[i].draw.y,0,0 };
				}
			}
		}
		else {
			if (!drawmaps.record.records.empty()) {
				for (int i = 0; i < drawmaps.record.records.size(); ++i) {
					for (int j = 0; j < drawmaps.record.records[i].texts.size(); ++j)
						if (drawmaps.record.records[i].texts[j])SDL_DestroyTexture(drawmaps.record.records[i].texts[j]);
					for (int j = 0; j < drawmaps.record.records[i].front.size(); ++j)
						if (drawmaps.record.records[i].front[j])SDL_DestroyTexture(drawmaps.record.records[i].texts[j]);
				}
				drawmaps.record.records.clear();
			}
			for (int i = 0; i < drawmaps.names.size(); ++i) {
				setrecordmap(rend, i, drawmaps.names[i], false);
			}
			for (int i = 0; i < drawmaps.record.records.size(); ++i) {
				drawmaps.record.records[i].draw = { Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12,Revise.DrawHead.y + OSIZE / 10 + (int)(3.25 * OSIZE) * drawmaps.record.records[i].filevalue,drawmaps.record.records[i].draw.w,3 * OSIZE };
				drawmaps.record.records[i].rect = { Revise.DrawHead.x + OSIZE / 10,drawmaps.record.records[i].draw.y,0,0 };
			}
			setDrawMapSlidingbar();
		}
	}
}
bool MORE_BUTTONS_ANDGAMESET::FindKind_E(vector<string>strs, string kind) {
	for (int i = 0; i < strs.size(); ++i)
		if (strs[i] == kind) return true;
	return false;
}
bool MORE_BUTTONS_ANDGAMESET::FindKind(vector<string>strs, string kind, RBP head) {
	for (int i = 0; i < strs.size(); ++i) {
		if (strs[i] == kind) {
			if (Revise.funcname != kind || (!equalRBP(Revise.DrawHead, head) && head.num != -1)) {
				if (Revise.funcname != kind) {
					slid.keep = false;
					slid.print_y = 0;
					slid.slidingbar.clearmsg();
				}
				Revise.funcname = kind;
				Revise.DrawHead = head;
				SetButtonsRect({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 + slid.print_y,0 });
			}
			return true;
		}
	}
	return false;
}
void MORE_BUTTONS_ANDGAMESET::print_portion(SDL_Renderer* rend, SDL_Texture* tex, SDL_Rect texrect, bool center, int alpha) {
	if (texrect.y + texrect.h<Revise.DrawHead.y + OSIZE / 10 || texrect.y>Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10)return;
	if (texrect.y < Revise.DrawHead.y + OSIZE / 10) {
		if (!center) {
			int w = 0, h = 0;
			SDL_QueryTexture(tex, NULL, NULL, &w, &h);
			SDL_Rect rects = { 0,Revise.DrawHead.y + OSIZE / 10 - texrect.y,w,h * (texrect.y + texrect.h - (Revise.DrawHead.y + OSIZE / 10)) / texrect.h };
			SDL_Rect rectt = { texrect.x,Revise.DrawHead.y + OSIZE / 10, texrect.w,texrect.y + texrect.h - (Revise.DrawHead.y + OSIZE / 10) };
			Drawpng(rend, tex, rects, rectt);
		}
		else {
			int w = 0, h = 0;
			SDL_QueryTexture(tex, NULL, NULL, &w, &h);
			texrect.x = texrect.x + (texrect.w - w) / 2;
			texrect.y = texrect.y + (texrect.h - h) / 2;
			texrect.w = w, texrect.h = h;
			if (texrect.y >= Revise.DrawHead.y + OSIZE / 10)print_portion(rend, tex, texrect);
			else {
				int w = 0, h = 0;
				SDL_QueryTexture(tex, NULL, NULL, &w, &h);
				SDL_Rect rects = { 0,Revise.DrawHead.y + OSIZE / 10 - texrect.y,w,h * (texrect.y + texrect.h - (Revise.DrawHead.y + OSIZE / 10)) / texrect.h };
				SDL_Rect rectt = { texrect.x,Revise.DrawHead.y + OSIZE / 10, texrect.w,texrect.y + texrect.h - (Revise.DrawHead.y + OSIZE / 10) };
				Drawpng(rend, tex, rects, rectt);
			}
		}
	}
	else if (texrect.y + texrect.h > Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10) {
		if (!center) {
			int w = 0, h = 0;
			SDL_QueryTexture(tex, NULL, NULL, &w, &h);
			SDL_Rect rects = { 0,0,w,h * ((Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10) - texrect.y) / texrect.h };
			SDL_Rect rectt = { texrect.x,texrect.y, texrect.w,(Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10) - texrect.y };
			Drawpng(rend, tex, rects, rectt);
		}
		else {
			int w = 0, h = 0;
			SDL_QueryTexture(tex, NULL, NULL, &w, &h);
			texrect.x = texrect.x + (texrect.w - w) / 2;
			texrect.y = texrect.y + (texrect.h - h) / 2;
			texrect.w = w, texrect.h = h;
			if (texrect.y + texrect.h <= Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10) print_portion(rend, tex, texrect);
			else {
				int w = 0, h = 0;
				SDL_QueryTexture(tex, NULL, NULL, &w, &h);
				SDL_Rect rects = { 0,0,w,h * ((Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10) - texrect.y) / texrect.h };
				SDL_Rect rectt = { texrect.x,texrect.y, texrect.w,(Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10) - texrect.y };
				Drawpng(rend, tex, rects, rectt);
			}
		}
	}
	else {
		if (!center)Drawpng(rend, tex, texrect);
		else {
			if (alpha < 255)Drawprint_Quick(rend, tex, texrect, alpha);
			else Drawprint_Quick(rend, tex, texrect);
		}
	}
}
void MORE_BUTTONS_ANDGAMESET::printminimap(SDL_Renderer* rend, int num) {
	if (!drawmaps.maps.empty()) {
		SDL_Rect rects = {};
		SDL_SetRenderDrawColor(rend, 0, 0, 0, 255);
		rects = drawmaps.maps[num].draw;
		if (!(rects.y + rects.h<Revise.DrawHead.y + OSIZE / 10 || rects.y>Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10)) {
			rects.h = rects.w = 3 * OSIZE;
			if (rects.y < Revise.DrawHead.y + OSIZE / 10) {
				rects.h = rects.h - (Revise.DrawHead.y + OSIZE / 10 - rects.y);
				rects.y = Revise.DrawHead.y + OSIZE / 10;
			}
			else if (rects.y + rects.h > Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10)
				rects.h = Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10 - rects.y;
			SDL_RenderFillRect(rend, &rects);
		}
		for (int i = 0; i < drawmaps.maps[num].map.size(); ++i) {
			for (int j = 0; j < drawmaps.maps[num].map[i].size(); ++j) {
				if (drawmaps.maps[num].map[i][j].map_num == 0)continue;
				if ((int)(drawmaps.maps[num].draw.y + OSIZE * i * drawmaps.maps[num].littleMapN) + (int)(OSIZE * drawmaps.maps[num].littleMapN) + 1 < Revise.DrawHead.y ||
					(int)(drawmaps.maps[num].draw.y + OSIZE * i * drawmaps.maps[num].littleMapN) > Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10) continue;
				if (drawmaps.maps[num].map[i][j].vised) {
					if (drawmaps.maps[num].map[i][j].map_num == 4) print_portion(rend, img_map[0], { (int)(drawmaps.maps[num].draw.x + OSIZE * j * drawmaps.maps[num].littleMapN), (int)(drawmaps.maps[num].draw.y + OSIZE * i * drawmaps.maps[num].littleMapN), (int)(OSIZE * drawmaps.maps[num].littleMapN) + 1,(int)(OSIZE * drawmaps.maps[num].littleMapN) + 1 });
					else if (drawmaps.maps[num].map[i][j].map_num == 3) {
						if (drawmaps.maps[num].map[i][j].mapmsg.D_Mountain) print_portion(rend, img_Mountain[8], { (int)(drawmaps.maps[num].draw.x + OSIZE * j * drawmaps.maps[num].littleMapN), (int)(drawmaps.maps[num].draw.y + OSIZE * i * drawmaps.maps[num].littleMapN), (int)(OSIZE * drawmaps.maps[num].littleMapN) + 1,(int)(OSIZE * drawmaps.maps[num].littleMapN) + 1 });
						else if (drawmaps.maps[num].map[i][j].mapmsg.mountainkind != 0) {
							print_portion(rend, img_map[0], { (int)(drawmaps.maps[num].draw.x + OSIZE * j * drawmaps.maps[num].littleMapN), (int)(drawmaps.maps[num].draw.y + OSIZE * i * drawmaps.maps[num].littleMapN), (int)(OSIZE * drawmaps.maps[num].littleMapN) + 1,(int)(OSIZE * drawmaps.maps[num].littleMapN) + 1 });
							print_portion(rend, img_Mountain[drawmaps.maps[num].map[i][j].mapmsg.mountainkind - 1], { (int)(drawmaps.maps[num].draw.x + OSIZE * j * drawmaps.maps[num].littleMapN), (int)(drawmaps.maps[num].draw.y + OSIZE * i * drawmaps.maps[num].littleMapN), (int)(OSIZE * drawmaps.maps[num].littleMapN) + 1,(int)(OSIZE * drawmaps.maps[num].littleMapN) + 1 });
						}
						else  print_portion(rend, img_map[drawmaps.maps[num].map[i][j].map_num - 1], { (int)(drawmaps.maps[num].draw.x + OSIZE * j * drawmaps.maps[num].littleMapN), (int)(drawmaps.maps[num].draw.y + OSIZE * i * drawmaps.maps[num].littleMapN), (int)(OSIZE * drawmaps.maps[num].littleMapN) + 1,(int)(OSIZE * drawmaps.maps[num].littleMapN) + 1 });
					}
					else  print_portion(rend, img_map[drawmaps.maps[num].map[i][j].map_num - 1], { (int)(drawmaps.maps[num].draw.x + OSIZE * j * drawmaps.maps[num].littleMapN), (int)(drawmaps.maps[num].draw.y + OSIZE * i * drawmaps.maps[num].littleMapN), (int)(OSIZE * drawmaps.maps[num].littleMapN) + 1,(int)(OSIZE * drawmaps.maps[num].littleMapN) + 1 });
					if (drawmaps.maps[num].map[i][j].mapmsg.printriver) for (int n : drawmaps.maps[num].map[i][j].mapmsg.riverps)
						print_portion(rend, img_Rivers[n], { (int)(drawmaps.maps[num].draw.x + OSIZE * j * drawmaps.maps[num].littleMapN), (int)(drawmaps.maps[num].draw.y + OSIZE * i * drawmaps.maps[num].littleMapN), (int)(OSIZE * drawmaps.maps[num].littleMapN) + 1,(int)(OSIZE * drawmaps.maps[num].littleMapN) + 1 });
					if (drawmaps.maps[num].map[i][j].mapmsg.printbridge) for (int n : drawmaps.maps[num].map[i][j].mapmsg.bridgeps)
						print_portion(rend, img_Bridge[n], { (int)(drawmaps.maps[num].draw.x + OSIZE * j * drawmaps.maps[num].littleMapN), (int)(drawmaps.maps[num].draw.y + OSIZE * i * drawmaps.maps[num].littleMapN), (int)(OSIZE * drawmaps.maps[num].littleMapN) + 1,(int)(OSIZE * drawmaps.maps[num].littleMapN) + 1 });
					if (drawmaps.maps[num].map[i][j].fri != 0) {
						if (drawmaps.maps[num].TestFri(drawmaps.maps[num].map[i][j].fri) == 1) {
							if (drawmaps.maps[num].map[i][j].build_num != 0)
								print_portion(rend, drawmaps.UnitMasks[0], { (int)(drawmaps.maps[num].draw.x + OSIZE * j * drawmaps.maps[num].littleMapN), (int)(drawmaps.maps[num].draw.y + OSIZE * i * drawmaps.maps[num].littleMapN),(int)(OSIZE * drawmaps.maps[num].littleMapN) + 1,(int)(OSIZE * drawmaps.maps[num].littleMapN) + 1 });
							else if (drawmaps.maps[num].map[i][j].army_num != 0)
								print_portion(rend, drawmaps.UnitMasks[1], { (int)(drawmaps.maps[num].draw.x + OSIZE * j * drawmaps.maps[num].littleMapN), (int)(drawmaps.maps[num].draw.y + OSIZE * i * drawmaps.maps[num].littleMapN), (int)(OSIZE * drawmaps.maps[num].littleMapN) + 1,(int)(OSIZE * drawmaps.maps[num].littleMapN) + 1 });
						}
						else if (drawmaps.maps[num].TestFri(drawmaps.maps[num].map[i][j].fri) == 2) {
							if (drawmaps.maps[num].map[i][j].build_num != 0)
								print_portion(rend, drawmaps.UnitMasks[2], { (int)(drawmaps.maps[num].draw.x + OSIZE * j * drawmaps.maps[num].littleMapN), (int)(drawmaps.maps[num].draw.y + OSIZE * i * drawmaps.maps[num].littleMapN), (int)(OSIZE * drawmaps.maps[num].littleMapN) + 1,(int)(OSIZE * drawmaps.maps[num].littleMapN) + 1 });
							else if (drawmaps.maps[num].map[i][j].army_num != 0)
								print_portion(rend, drawmaps.UnitMasks[3], { (int)(drawmaps.maps[num].draw.x + OSIZE * j * drawmaps.maps[num].littleMapN), (int)(drawmaps.maps[num].draw.y + OSIZE * i * drawmaps.maps[num].littleMapN), (int)(OSIZE * drawmaps.maps[num].littleMapN) + 1,(int)(OSIZE * drawmaps.maps[num].littleMapN) + 1 });
						}
						else {
							if (drawmaps.maps[num].map[i][j].build_num != 0)//这里设置的是圆形
								print_portion(rend, drawmaps.UnitMasks[4], { (int)(drawmaps.maps[num].draw.x + OSIZE * j * drawmaps.maps[num].littleMapN), (int)(drawmaps.maps[num].draw.y + OSIZE * i * drawmaps.maps[num].littleMapN), (int)(OSIZE * drawmaps.maps[num].littleMapN) + 1,(int)(OSIZE * drawmaps.maps[num].littleMapN) + 1 });
							else if (drawmaps.maps[num].map[i][j].army_num != 0)
								print_portion(rend, drawmaps.UnitMasks[5], { (int)(drawmaps.maps[num].draw.x + OSIZE * j * drawmaps.maps[num].littleMapN), (int)(drawmaps.maps[num].draw.y + OSIZE * i * drawmaps.maps[num].littleMapN), (int)(OSIZE * drawmaps.maps[num].littleMapN) + 1,(int)(OSIZE * drawmaps.maps[num].littleMapN) + 1 });
						}
					}
				}
			}
		}
		if (drawmaps.maps[num].open) {
			SDL_Rect rect = drawmaps.maps[num].draw;
			rect.h = rect.w = 3 * OSIZE;
			if (!(rect.y + rect.h<Revise.DrawHead.y + OSIZE / 10 || rect.y>Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10)) {
				if (rect.y < Revise.DrawHead.y + OSIZE / 10) {
					rect.h = rect.h - (Revise.DrawHead.y + OSIZE / 10 - rect.y);
					rect.y = Revise.DrawHead.y + OSIZE / 10;
				}
				else if (rect.y + rect.h > Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10)
					rect.h = Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10 - rect.y;
				Drawrect(rend, rect, { 255,255,255,255 }, true);
			}
		}
	}
	else if (!drawmaps.cusmaps.empty()) {
		SDL_Rect rects = {};
		SDL_SetRenderDrawColor(rend, 0, 0, 0, 255);
		rects = drawmaps.cusmaps[num].draw;
		if (!(rects.y + rects.h<Revise.DrawHead.y + OSIZE / 10 || rects.y>Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10)) {
			rects.h = rects.w = 3 * OSIZE;
			if (rects.y < Revise.DrawHead.y + OSIZE / 10) {
				rects.h = rects.h - (Revise.DrawHead.y + OSIZE / 10 - rects.y);
				rects.y = Revise.DrawHead.y + OSIZE / 10;
			}
			else if (rects.y + rects.h + 5 > Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10)
				rects.h = Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10 - rects.y - 5;
			SDL_RenderFillRect(rend, &rects);
		}
		for (int i = 0; i < drawmaps.cusmaps[num].map.size(); ++i) {
			for (int j = 0; j < drawmaps.cusmaps[num].map[i].size(); ++j) {
				if (drawmaps.cusmaps[num].map[i][j].map_num == 0)continue;
				if ((int)(drawmaps.cusmaps[num].draw.y + OSIZE * i * drawmaps.cusmaps[num].littleMapN) + (int)(OSIZE * drawmaps.cusmaps[num].littleMapN) + 1 < Revise.DrawHead.y ||
					(int)(drawmaps.cusmaps[num].draw.y + OSIZE * i * drawmaps.cusmaps[num].littleMapN) > Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10) continue;
				if (drawmaps.cusmaps[num].map[i][j].map_num == 4) print_portion(rend, img_map[0], { (int)(drawmaps.cusmaps[num].draw.x + OSIZE * j * drawmaps.cusmaps[num].littleMapN), (int)(drawmaps.cusmaps[num].draw.y + OSIZE * i * drawmaps.cusmaps[num].littleMapN), (int)(OSIZE * drawmaps.cusmaps[num].littleMapN) + 1,(int)(OSIZE * drawmaps.cusmaps[num].littleMapN) + 1 });
				else if (drawmaps.cusmaps[num].map[i][j].map_num == 3) {
					if (drawmaps.cusmaps[num].map[i][j].mapmsg.D_Mountain) print_portion(rend, img_Mountain[8], { (int)(drawmaps.cusmaps[num].draw.x + OSIZE * j * drawmaps.cusmaps[num].littleMapN), (int)(drawmaps.cusmaps[num].draw.y + OSIZE * i * drawmaps.cusmaps[num].littleMapN), (int)(OSIZE * drawmaps.cusmaps[num].littleMapN) + 1,(int)(OSIZE * drawmaps.cusmaps[num].littleMapN) + 1 });
					else if (drawmaps.cusmaps[num].map[i][j].mapmsg.mountainkind != 0) {
						print_portion(rend, img_map[0], { (int)(drawmaps.cusmaps[num].draw.x + OSIZE * j * drawmaps.cusmaps[num].littleMapN), (int)(drawmaps.cusmaps[num].draw.y + OSIZE * i * drawmaps.cusmaps[num].littleMapN), (int)(OSIZE * drawmaps.cusmaps[num].littleMapN) + 1,(int)(OSIZE * drawmaps.cusmaps[num].littleMapN) + 1 });
						print_portion(rend, img_Mountain[drawmaps.cusmaps[num].map[i][j].mapmsg.mountainkind - 1], { (int)(drawmaps.cusmaps[num].draw.x + OSIZE * j * drawmaps.cusmaps[num].littleMapN), (int)(drawmaps.cusmaps[num].draw.y + OSIZE * i * drawmaps.cusmaps[num].littleMapN), (int)(OSIZE * drawmaps.cusmaps[num].littleMapN) + 1,(int)(OSIZE * drawmaps.cusmaps[num].littleMapN) + 1 });
					}
					else  print_portion(rend, img_map[drawmaps.cusmaps[num].map[i][j].map_num - 1], { (int)(drawmaps.cusmaps[num].draw.x + OSIZE * j * drawmaps.cusmaps[num].littleMapN), (int)(drawmaps.cusmaps[num].draw.y + OSIZE * i * drawmaps.cusmaps[num].littleMapN), (int)(OSIZE * drawmaps.cusmaps[num].littleMapN) + 1,(int)(OSIZE * drawmaps.cusmaps[num].littleMapN) + 1 });
				}
				else  print_portion(rend, img_map[drawmaps.cusmaps[num].map[i][j].map_num - 1], { (int)(drawmaps.cusmaps[num].draw.x + OSIZE * j * drawmaps.cusmaps[num].littleMapN), (int)(drawmaps.cusmaps[num].draw.y + OSIZE * i * drawmaps.cusmaps[num].littleMapN), (int)(OSIZE * drawmaps.cusmaps[num].littleMapN) + 1,(int)(OSIZE * drawmaps.cusmaps[num].littleMapN) + 1 });
				if (drawmaps.cusmaps[num].map[i][j].mapmsg.printriver) for (int n : drawmaps.cusmaps[num].map[i][j].mapmsg.riverps)
					print_portion(rend, img_Rivers[n], { (int)(drawmaps.cusmaps[num].draw.x + OSIZE * j * drawmaps.cusmaps[num].littleMapN), (int)(drawmaps.cusmaps[num].draw.y + OSIZE * i * drawmaps.cusmaps[num].littleMapN), (int)(OSIZE * drawmaps.cusmaps[num].littleMapN) + 1,(int)(OSIZE * drawmaps.cusmaps[num].littleMapN) + 1 });
				if (drawmaps.cusmaps[num].map[i][j].mapmsg.printbridge) for (int n : drawmaps.cusmaps[num].map[i][j].mapmsg.bridgeps)
					print_portion(rend, img_Bridge[n], { (int)(drawmaps.cusmaps[num].draw.x + OSIZE * j * drawmaps.cusmaps[num].littleMapN), (int)(drawmaps.cusmaps[num].draw.y + OSIZE * i * drawmaps.cusmaps[num].littleMapN), (int)(OSIZE * drawmaps.cusmaps[num].littleMapN) + 1,(int)(OSIZE * drawmaps.cusmaps[num].littleMapN) + 1 });
				if (drawmaps.cusmaps[num].map[i][j].fri != 0) {
					if (drawmaps.cusmaps[num].map[i][j].fri == 1) {
						if (drawmaps.cusmaps[num].map[i][j].build_num != 0)
							print_portion(rend, drawmaps.UnitMasks[0], { (int)(drawmaps.cusmaps[num].draw.x + OSIZE * j * drawmaps.cusmaps[num].littleMapN), (int)(drawmaps.cusmaps[num].draw.y + OSIZE * i * drawmaps.cusmaps[num].littleMapN),(int)(OSIZE * drawmaps.cusmaps[num].littleMapN) + 1,(int)(OSIZE * drawmaps.cusmaps[num].littleMapN) + 1 });
						else if (drawmaps.cusmaps[num].map[i][j].army_num != 0)
							print_portion(rend, drawmaps.UnitMasks[1], { (int)(drawmaps.cusmaps[num].draw.x + OSIZE * j * drawmaps.cusmaps[num].littleMapN), (int)(drawmaps.cusmaps[num].draw.y + OSIZE * i * drawmaps.cusmaps[num].littleMapN), (int)(OSIZE * drawmaps.cusmaps[num].littleMapN) + 1,(int)(OSIZE * drawmaps.cusmaps[num].littleMapN) + 1 });
					}
					else {
						if (drawmaps.cusmaps[num].map[i][j].build_num != 0)//这里设置的是圆形
							print_portion(rend, drawmaps.UnitMasks[4], { (int)(drawmaps.cusmaps[num].draw.x + OSIZE * j * drawmaps.cusmaps[num].littleMapN), (int)(drawmaps.cusmaps[num].draw.y + OSIZE * i * drawmaps.cusmaps[num].littleMapN), (int)(OSIZE * drawmaps.cusmaps[num].littleMapN) + 1,(int)(OSIZE * drawmaps.cusmaps[num].littleMapN) + 1 });
						else if (drawmaps.cusmaps[num].map[i][j].army_num != 0)
							print_portion(rend, drawmaps.UnitMasks[5], { (int)(drawmaps.cusmaps[num].draw.x + OSIZE * j * drawmaps.cusmaps[num].littleMapN), (int)(drawmaps.cusmaps[num].draw.y + OSIZE * i * drawmaps.cusmaps[num].littleMapN), (int)(OSIZE * drawmaps.cusmaps[num].littleMapN) + 1,(int)(OSIZE * drawmaps.cusmaps[num].littleMapN) + 1 });
					}
				}
			}
		}
		if (drawmaps.cusmaps[num].open) {
			SDL_Rect rect = drawmaps.cusmaps[num].draw;
			rect.h = rect.w = 3 * OSIZE;
			if (!(rect.y + rect.h<Revise.DrawHead.y + OSIZE / 10 || rect.y>Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10)) {
				if (rect.y < Revise.DrawHead.y + OSIZE / 10) {
					rect.h = rect.h - (Revise.DrawHead.y + OSIZE / 10 - rect.y);
					rect.y = Revise.DrawHead.y + OSIZE / 10;
				}
				else if (rect.y + rect.h > Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10)
					rect.h = Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10 - rect.y;
				Drawrect(rend, rect, { 255,255,255,255 }, true);
			}
		}
	}
	else if (!drawmaps.record.records.empty()) {
		SDL_Rect rects = {};
		SDL_SetRenderDrawColor(rend, 0, 0, 0, 255);
		rects = drawmaps.record.records[num].draw;
		if (!(rects.y + rects.h<Revise.DrawHead.y + OSIZE / 10 || rects.y>Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10)) {
			rects.h = rects.w = 3 * OSIZE;
			if (rects.y < Revise.DrawHead.y + OSIZE / 10) {
				rects.h = rects.h - (Revise.DrawHead.y + OSIZE / 10 - rects.y);
				rects.y = Revise.DrawHead.y + OSIZE / 10;
			}
			else if (rects.y + rects.h > Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10)
				rects.h = Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10 - rects.y;
			SDL_RenderFillRect(rend, &rects);
		}
		for (int i = 0; i < drawmaps.record.records[num].map.size(); ++i) {
			for (int j = 0; j < drawmaps.record.records[num].map[i].size(); ++j) {
				if (drawmaps.record.records[num].map[i][j].map_num == 0 || !drawmaps.record.records[num].map[i][j].vised)continue;
				if ((int)(drawmaps.record.records[num].draw.y + OSIZE * i * drawmaps.record.records[num].littleMapN) + (int)(OSIZE * drawmaps.record.records[num].littleMapN) + 1 < Revise.DrawHead.y ||
					(int)(drawmaps.record.records[num].draw.y + OSIZE * i * drawmaps.record.records[num].littleMapN) > Revise.DrawHead.y + 7 * OSIZE - OSIZE / 10) continue;
				if (drawmaps.record.records[num].map[i][j].map_num == 4) print_portion(rend, img_map[0], { (int)(drawmaps.record.records[num].draw.x + OSIZE * j * drawmaps.record.records[num].littleMapN), (int)(drawmaps.record.records[num].draw.y + OSIZE * i * drawmaps.record.records[num].littleMapN), (int)(OSIZE * drawmaps.record.records[num].littleMapN) + 1,(int)(OSIZE * drawmaps.record.records[num].littleMapN) + 1 });
				else if (drawmaps.record.records[num].map[i][j].map_num == 3) {
					if (drawmaps.record.records[num].map[i][j].mapmsg.D_Mountain) print_portion(rend, img_Mountain[8], { (int)(drawmaps.record.records[num].draw.x + OSIZE * j * drawmaps.record.records[num].littleMapN), (int)(drawmaps.record.records[num].draw.y + OSIZE * i * drawmaps.record.records[num].littleMapN), (int)(OSIZE * drawmaps.record.records[num].littleMapN) + 1,(int)(OSIZE * drawmaps.record.records[num].littleMapN) + 1 });
					else if (drawmaps.record.records[num].map[i][j].mapmsg.mountainkind != 0) {
						print_portion(rend, img_map[0], { (int)(drawmaps.record.records[num].draw.x + OSIZE * j * drawmaps.record.records[num].littleMapN), (int)(drawmaps.record.records[num].draw.y + OSIZE * i * drawmaps.record.records[num].littleMapN), (int)(OSIZE * drawmaps.record.records[num].littleMapN) + 1,(int)(OSIZE * drawmaps.record.records[num].littleMapN) + 1 });
						print_portion(rend, img_Mountain[drawmaps.record.records[num].map[i][j].mapmsg.mountainkind - 1], { (int)(drawmaps.record.records[num].draw.x + OSIZE * j * drawmaps.record.records[num].littleMapN), (int)(drawmaps.record.records[num].draw.y + OSIZE * i * drawmaps.record.records[num].littleMapN), (int)(OSIZE * drawmaps.record.records[num].littleMapN) + 1,(int)(OSIZE * drawmaps.record.records[num].littleMapN) + 1 });
					}
					else  print_portion(rend, img_map[drawmaps.record.records[num].map[i][j].map_num - 1], { (int)(drawmaps.record.records[num].draw.x + OSIZE * j * drawmaps.record.records[num].littleMapN), (int)(drawmaps.record.records[num].draw.y + OSIZE * i * drawmaps.record.records[num].littleMapN), (int)(OSIZE * drawmaps.record.records[num].littleMapN) + 1,(int)(OSIZE * drawmaps.record.records[num].littleMapN) + 1 });
				}
				else  print_portion(rend, img_map[drawmaps.record.records[num].map[i][j].map_num - 1], { (int)(drawmaps.record.records[num].draw.x + OSIZE * j * drawmaps.record.records[num].littleMapN), (int)(drawmaps.record.records[num].draw.y + OSIZE * i * drawmaps.record.records[num].littleMapN), (int)(OSIZE * drawmaps.record.records[num].littleMapN) + 1,(int)(OSIZE * drawmaps.record.records[num].littleMapN) + 1 });
				if (drawmaps.record.records[num].map[i][j].mapmsg.printriver) for (int n : drawmaps.record.records[num].map[i][j].mapmsg.riverps)
					print_portion(rend, img_Rivers[n], { (int)(drawmaps.record.records[num].draw.x + OSIZE * j * drawmaps.record.records[num].littleMapN), (int)(drawmaps.record.records[num].draw.y + OSIZE * i * drawmaps.record.records[num].littleMapN), (int)(OSIZE * drawmaps.record.records[num].littleMapN) + 1,(int)(OSIZE * drawmaps.record.records[num].littleMapN) + 1 });
				if (drawmaps.record.records[num].map[i][j].mapmsg.printbridge) for (int n : drawmaps.record.records[num].map[i][j].mapmsg.bridgeps)
					print_portion(rend, img_Bridge[n], { (int)(drawmaps.record.records[num].draw.x + OSIZE * j * drawmaps.record.records[num].littleMapN), (int)(drawmaps.record.records[num].draw.y + OSIZE * i * drawmaps.record.records[num].littleMapN), (int)(OSIZE * drawmaps.record.records[num].littleMapN) + 1,(int)(OSIZE * drawmaps.record.records[num].littleMapN) + 1 });
				if (drawmaps.record.records[num].map[i][j].fri != 0) {
					if (drawmaps.record.records[num].map[i][j].fri == 1) {
						if (drawmaps.record.records[num].map[i][j].build_num != 0)
							print_portion(rend, drawmaps.UnitMasks[0], { (int)(drawmaps.record.records[num].draw.x + OSIZE * j * drawmaps.record.records[num].littleMapN), (int)(drawmaps.record.records[num].draw.y + OSIZE * i * drawmaps.record.records[num].littleMapN),(int)(OSIZE * drawmaps.record.records[num].littleMapN) + 1,(int)(OSIZE * drawmaps.record.records[num].littleMapN) + 1 });
						else if (drawmaps.record.records[num].map[i][j].army_num != 0)
							print_portion(rend, drawmaps.UnitMasks[1], { (int)(drawmaps.record.records[num].draw.x + OSIZE * j * drawmaps.record.records[num].littleMapN), (int)(drawmaps.record.records[num].draw.y + OSIZE * i * drawmaps.record.records[num].littleMapN), (int)(OSIZE * drawmaps.record.records[num].littleMapN) + 1,(int)(OSIZE * drawmaps.record.records[num].littleMapN) + 1 });
					}
					else {
						if (drawmaps.record.records[num].map[i][j].build_num != 0)//这里设置的是圆形
							print_portion(rend, drawmaps.UnitMasks[4], { (int)(drawmaps.record.records[num].draw.x + OSIZE * j * drawmaps.record.records[num].littleMapN), (int)(drawmaps.record.records[num].draw.y + OSIZE * i * drawmaps.record.records[num].littleMapN), (int)(OSIZE * drawmaps.record.records[num].littleMapN) + 1,(int)(OSIZE * drawmaps.record.records[num].littleMapN) + 1 });
						else if (drawmaps.record.records[num].map[i][j].army_num != 0)
							print_portion(rend, drawmaps.UnitMasks[5], { (int)(drawmaps.record.records[num].draw.x + OSIZE * j * drawmaps.record.records[num].littleMapN), (int)(drawmaps.record.records[num].draw.y + OSIZE * i * drawmaps.record.records[num].littleMapN), (int)(OSIZE * drawmaps.record.records[num].littleMapN) + 1,(int)(OSIZE * drawmaps.record.records[num].littleMapN) + 1 });
					}
				}
			}
		}
	}
}
void MORE_BUTTONS_ANDGAMESET::printmapedt(SDL_Renderer* rend) {
	if (drawmaps.mapcontroller.open) {
		SDL_Rect rec = { Revise.DrawHead.x - OSIZE / 3 * 5,Revise.DrawHead.y,OSIZE / 3 * 5,OSIZE };
		if (drawmaps.mapcontroller.mod == 1) Drawpng(rend, img_more_button[4], rec);
		else Drawpng(rend, img_more_button[3], rec);
		Drawprint(rend, sets.returnfont_O3(), u8"存档地图", rec, { 0,0,0,255 });
		rec.y += OSIZE;
		if (drawmaps.mapcontroller.mod == 2) Drawpng(rend, img_more_button[4], rec);
		else Drawpng(rend, img_more_button[3], rec);
		Drawprint(rend, sets.returnfont_O3(), u8"自制地图", rec, { 0,0,0,255 });
		rec.y += OSIZE;
		if (drawmaps.mapcontroller.mod == 3) Drawpng(rend, img_more_button[4], rec);
		else Drawpng(rend, img_more_button[3], rec);
		Drawprint(rend, sets.returnfont_O3(), u8"自制战役", rec, { 0,0,0,255 });
		rec = { Revise.DrawHead.x - OSIZE / 3 * 4,Revise.DrawHead.y + 3 * OSIZE + OSIZE / 4,OSIZE,OSIZE / 2 };
		if (drawmaps.mapcontroller.drawlight.back) Drawpng(rend, img_more_button[4], rec);
		else Drawpng(rend, img_more_button[3], rec);
		Drawprint(rend, sets.returnfont_O4(), u8"返回", rec, { 0,0,0,255 });
		if (drawmaps.mapcontroller.mod == 1) {
			if (drawmaps.getFileNames.getFileNames().empty() || drawmaps.names.size() != drawmaps.getFileNames.getFileNames().size()) SetDrawmapValueAndRect(rend);
			if (drawmaps.mapcontroller.mapclickopen != -1) {
				for (int i = 0; i < drawmaps.maps.size(); ++i) {
					if (drawmaps.maps[i].open) {
						SDL_Rect rect = drawmaps.maps[i].rect;
						for (int j = 0; j < drawmaps.maps[i].texts.size(); ++j) {
							SDL_QueryTexture(drawmaps.maps[i].texts[j], NULL, NULL, &rect.w, &rect.h);
							print_portion(rend, drawmaps.maps[i].texts[j], rect);
							rect.y += OSIZE / 4 + 2;
						}
						printminimap(rend, i);
					}
				}
				if (!drawmaps.mapcontroller.drawlight.del)Drawpng(rend, img_more_button[3], { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 5 * OSIZE + OSIZE / 4,SIZE,SIZE / 2 });
				else Drawpng(rend, img_more_button[4], { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 5 * OSIZE + OSIZE / 4,SIZE,SIZE / 2 });
				Drawprint(rend, sets.returnfont_O3(), u8"删除", { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 5 * OSIZE + OSIZE / 4,SIZE,SIZE / 2 }, { 0,0,0,255 });
				if (!drawmaps.mapcontroller.drawlight.ret)Drawpng(rend, img_more_button[3], { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 6 * OSIZE,SIZE,SIZE / 2 });
				else Drawpng(rend, img_more_button[4], { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 6 * OSIZE,SIZE,SIZE / 2 });
				Drawprint(rend, sets.returnfont_O3(), u8"返回", { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 6 * OSIZE,SIZE,SIZE / 2 }, { 0,0,0,255 });
				Drawpng(rend, img_more_button[3], { drawmaps.maps[drawmaps.mapcontroller.mapclickopen].draw.x, drawmaps.maps[drawmaps.mapcontroller.mapclickopen].draw.y + drawmaps.maps[drawmaps.mapcontroller.mapclickopen].draw.h + 2,OSIZE / 2 * 3,OSIZE / 4 });
				Drawprint(rend, sets.returnfont_O4(), u8"双击浏览地图", { drawmaps.maps[drawmaps.mapcontroller.mapclickopen].draw.x, drawmaps.maps[drawmaps.mapcontroller.mapclickopen].draw.y + drawmaps.maps[drawmaps.mapcontroller.mapclickopen].draw.h + 2,OSIZE / 2 * 3,OSIZE / 4 }, { 0,0,0,255 });
				if (drawmaps.mapcontroller.slid.slidingbar.returnhave())drawmaps.mapcontroller.slid.slidingbar.DrawSlidingbar(rend);
			}
			else {
				for (int i = 0; i < drawmaps.maps.size(); ++i) {
					SDL_Rect rect = drawmaps.maps[i].rect;
					if (i != 0 && drawmaps.maps[i].rect.y > Revise.DrawHead.y && drawmaps.maps[i].rect.y < Revise.DrawHead.y + 7 * OSIZE)
						Drawline(rend, 3, { rect.x - OSIZE / 10,rect.y - OSIZE / 10,0 }, { rect.x - OSIZE / 10 + OSIZE * 4,rect.y - OSIZE / 10,0 }, { 0,0,0,255 });
					for (int j = 0; j < drawmaps.maps[i].texts.size(); ++j) {
						if (j >= 4)break;
						SDL_QueryTexture(drawmaps.maps[i].texts[j], NULL, NULL, &rect.w, &rect.h);
						print_portion(rend, drawmaps.maps[i].texts[j], rect);
						rect.y += OSIZE / 4 + 2;
					}
					if (drawmaps.maps[i].draw.y + 3 * OSIZE > Revise.DrawHead.y && drawmaps.maps[i].draw.y < Revise.DrawHead.y + 7 * OSIZE)
						printminimap(rend, i);
				}
				if (drawmaps.slid.slidingbar.returnhave())drawmaps.slid.slidingbar.DrawSlidingbar(rend);
			}
		}
		else if (drawmaps.mapcontroller.mod == 2) {
			if (drawmaps.getFileNames.getFileNames().empty() || drawmaps.names.size() != drawmaps.getFileNames.getFileNames().size()) SetCusDrawmapValueAndRect(rend);
			if (drawmaps.mapcontroller.cusclickopen != -1) {
				for (int i = 0; i < drawmaps.cusmaps.size(); ++i) {
					if (drawmaps.cusmaps[i].open) {
						if (drawmaps.cusmaps[i].SlidH == 0 && drawmaps.mapcontroller.slid.slidingbar.returnhave()) drawmaps.mapcontroller.slid.slidingbar.clearmsg();
						int y = 0;
						SDL_Rect rect = drawmaps.cusmaps[i].rect;
						if (drawmaps.mapcontroller.slid.slidingbar.returnhave())y = rect.y = drawmaps.mapcontroller.slid.slidingbar.returnPrintPlace({ rect.x,rect.y,0 }, drawmaps.cusmaps[i].SlidH).y;
						else y = rect.y;
						for (int j = 0; j < drawmaps.cusmaps[i].texts.size(); ++j) {
							SDL_QueryTexture(drawmaps.cusmaps[i].texts[j], NULL, NULL, &rect.w, &rect.h);
							print_portion(rend, drawmaps.cusmaps[i].texts[j], rect);
							rect.y += OSIZE / 4 + 1;
						}
						if (!drawmaps.mapcontroller.slid.slidingbar.returnhave() && rect.y - y > 7 * OSIZE - OSIZE / 5) {
							setMapControlllerSlidingbar(rect.y - y);
							drawmaps.cusmaps[i].SlidH = rect.y - y;
						}
						printminimap(rend, i);
					}
				}
				if (!drawmaps.mapcontroller.drawlight.edt)Drawpng(rend, img_more_button[3], { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 4 * OSIZE + OSIZE / 2,SIZE,SIZE / 2 });
				else Drawpng(rend, img_more_button[4], { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 4 * OSIZE + OSIZE / 2,SIZE,SIZE / 2 });
				Drawprint(rend, sets.returnfont_O3(), u8"编辑", { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 4 * OSIZE + OSIZE / 2,SIZE,SIZE / 2 }, { 0,0,0,255 });
				if (!drawmaps.mapcontroller.drawlight.del)Drawpng(rend, img_more_button[3], { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 5 * OSIZE + OSIZE / 4,SIZE,SIZE / 2 });
				else Drawpng(rend, img_more_button[4], { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 5 * OSIZE + OSIZE / 4,SIZE,SIZE / 2 });
				Drawprint(rend, sets.returnfont_O3(), u8"删除", { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 5 * OSIZE + OSIZE / 4,SIZE,SIZE / 2 }, { 0,0,0,255 });
				if (!drawmaps.mapcontroller.drawlight.ret)Drawpng(rend, img_more_button[3], { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 6 * OSIZE,SIZE,SIZE / 2 });
				else Drawpng(rend, img_more_button[4], { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 6 * OSIZE,SIZE,SIZE / 2 });
				Drawprint(rend, sets.returnfont_O3(), u8"返回", { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 6 * OSIZE,SIZE,SIZE / 2 }, { 0,0,0,255 });
				Drawpng(rend, img_more_button[3], { drawmaps.cusmaps[drawmaps.mapcontroller.cusclickopen].draw.x, drawmaps.cusmaps[drawmaps.mapcontroller.cusclickopen].draw.y + drawmaps.cusmaps[drawmaps.mapcontroller.cusclickopen].draw.h + 2,OSIZE / 2 * 3,OSIZE / 4 });
				Drawprint(rend, sets.returnfont_O4(), u8"双击浏览地图", { drawmaps.cusmaps[drawmaps.mapcontroller.cusclickopen].draw.x, drawmaps.cusmaps[drawmaps.mapcontroller.cusclickopen].draw.y + drawmaps.cusmaps[drawmaps.mapcontroller.cusclickopen].draw.h + 2,OSIZE / 2 * 3,OSIZE / 4 }, { 0,0,0,255 });
				if (drawmaps.mapcontroller.slid.slidingbar.returnhave())drawmaps.mapcontroller.slid.slidingbar.DrawSlidingbar(rend);
			}
			else {
				for (int i = 0; i < drawmaps.cusmaps.size(); ++i) {
					SDL_Rect rect = drawmaps.cusmaps[i].rect;
					if (i != 0 && drawmaps.cusmaps[i].rect.y > Revise.DrawHead.y && drawmaps.cusmaps[i].rect.y < Revise.DrawHead.y + 7 * OSIZE)
						Drawline(rend, 3, { rect.x - OSIZE / 10,rect.y - OSIZE / 10,0 }, { rect.x - OSIZE / 10 + OSIZE * 4,rect.y - OSIZE / 10,0 }, { 0,0,0,255 });
					for (int j = 0; j < drawmaps.cusmaps[i].texts.size(); ++j) {
						if (j >= drawmaps.cusmaps[i].listvalue)break;
						SDL_QueryTexture(drawmaps.cusmaps[i].texts[j], NULL, NULL, &rect.w, &rect.h);
						print_portion(rend, drawmaps.cusmaps[i].texts[j], rect);
						rect.y += OSIZE / 4 + 1;
					}
					if (drawmaps.cusmaps[i].draw.y + 3 * OSIZE > Revise.DrawHead.y && drawmaps.cusmaps[i].draw.y < Revise.DrawHead.y + 7 * OSIZE)
						printminimap(rend, i);
				}
				if (drawmaps.slid.slidingbar.returnhave())drawmaps.slid.slidingbar.DrawSlidingbar(rend);
			}
		}
		else if (drawmaps.mapcontroller.mod == 3) {
			if (drawmaps.getFileNames.getFileNames().empty() || drawmaps.names.size() != drawmaps.getFileNames.getFileNames().size()) SetCusDrawmapValueAndRect(rend);
			if (drawmaps.mapcontroller.cusclickopen != -1) {
				for (int i = 0; i < drawmaps.cusmaps.size(); ++i) {
					if (drawmaps.cusmaps[i].open) {
						if (drawmaps.cusmaps[i].SlidH == 0 && drawmaps.mapcontroller.slid.slidingbar.returnhave()) drawmaps.mapcontroller.slid.slidingbar.clearmsg();
						int y = 0;
						SDL_Rect rect = drawmaps.cusmaps[i].rect;
						if (drawmaps.mapcontroller.slid.slidingbar.returnhave())y = rect.y = drawmaps.mapcontroller.slid.slidingbar.returnPrintPlace({ rect.x,rect.y,0 }, drawmaps.cusmaps[i].SlidH).y;
						else y = rect.y;
						for (int j = 0; j < drawmaps.cusmaps[i].texts.size(); ++j) {
							SDL_QueryTexture(drawmaps.cusmaps[i].texts[j], NULL, NULL, &rect.w, &rect.h);
							print_portion(rend, drawmaps.cusmaps[i].texts[j], rect);
							rect.y += OSIZE / 4 + 1;
						}
						if (!drawmaps.mapcontroller.slid.slidingbar.returnhave() && rect.y - y > 7 * OSIZE - OSIZE / 5) {
							setMapControlllerSlidingbar(rect.y - y);
							drawmaps.cusmaps[i].SlidH = rect.y - y;
						}
						printminimap(rend, i);
					}
				}
				if (!drawmaps.mapcontroller.drawlight.edt)Drawpng(rend, img_more_button[3], { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 4 * OSIZE + OSIZE / 2,SIZE,SIZE / 2 });
				else Drawpng(rend, img_more_button[4], { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 4 * OSIZE + OSIZE / 2,SIZE,SIZE / 2 });
				Drawprint(rend, sets.returnfont_O3(), u8"编辑", { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 4 * OSIZE + OSIZE / 2,SIZE,SIZE / 2 }, { 0,0,0,255 });
				if (!drawmaps.mapcontroller.drawlight.del)Drawpng(rend, img_more_button[3], { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 5 * OSIZE + OSIZE / 4,SIZE,SIZE / 2 });
				else Drawpng(rend, img_more_button[4], { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 5 * OSIZE + OSIZE / 4,SIZE,SIZE / 2 });
				Drawprint(rend, sets.returnfont_O3(), u8"删除", { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 5 * OSIZE + OSIZE / 4,SIZE,SIZE / 2 }, { 0,0,0,255 });
				if (!drawmaps.mapcontroller.drawlight.ret)Drawpng(rend, img_more_button[3], { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 6 * OSIZE,SIZE,SIZE / 2 });
				else Drawpng(rend, img_more_button[4], { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 6 * OSIZE,SIZE,SIZE / 2 });
				Drawprint(rend, sets.returnfont_O3(), u8"返回", { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 6 * OSIZE,SIZE,SIZE / 2 }, { 0,0,0,255 });
				Drawpng(rend, img_more_button[3], { drawmaps.cusmaps[drawmaps.mapcontroller.cusclickopen].draw.x, drawmaps.cusmaps[drawmaps.mapcontroller.cusclickopen].draw.y + drawmaps.cusmaps[drawmaps.mapcontroller.cusclickopen].draw.h + 2,OSIZE / 2 * 3,OSIZE / 4 });
				Drawprint(rend, sets.returnfont_O4(), u8"双击浏览地图", { drawmaps.cusmaps[drawmaps.mapcontroller.cusclickopen].draw.x, drawmaps.cusmaps[drawmaps.mapcontroller.cusclickopen].draw.y + drawmaps.cusmaps[drawmaps.mapcontroller.cusclickopen].draw.h + 2,OSIZE / 2 * 3,OSIZE / 4 }, { 0,0,0,255 });
				if (drawmaps.mapcontroller.slid.slidingbar.returnhave())drawmaps.mapcontroller.slid.slidingbar.DrawSlidingbar(rend);
			}
			else {
				for (int i = 0; i < drawmaps.cusmaps.size(); ++i) {
					SDL_Rect rect = drawmaps.cusmaps[i].rect;
					if (i != 0 && drawmaps.cusmaps[i].rect.y > Revise.DrawHead.y && drawmaps.cusmaps[i].rect.y < Revise.DrawHead.y + 7 * OSIZE)
						Drawline(rend, 3, { rect.x - OSIZE / 10,rect.y - OSIZE / 10,0 }, { rect.x - OSIZE / 10 + OSIZE * 4,rect.y - OSIZE / 10,0 }, { 0,0,0,255 });
					for (int j = 0; j < drawmaps.cusmaps[i].texts.size(); ++j) {
						if (j >= drawmaps.cusmaps[i].listvalue)break;
						SDL_QueryTexture(drawmaps.cusmaps[i].texts[j], NULL, NULL, &rect.w, &rect.h);
						print_portion(rend, drawmaps.cusmaps[i].texts[j], rect);
						rect.y += OSIZE / 4 + 1;
					}
					if (drawmaps.cusmaps[i].draw.y + 3 * OSIZE > Revise.DrawHead.y && drawmaps.cusmaps[i].draw.y < Revise.DrawHead.y + 7 * OSIZE)
						printminimap(rend, i);
				}
				if (drawmaps.slid.slidingbar.returnhave())drawmaps.slid.slidingbar.DrawSlidingbar(rend);
			}
		}
		return;
	}
}
void MORE_BUTTONS_ANDGAMESET::printbuttons(SDL_Renderer* rend, TTF_Font* font_O4, string strkind, RBP head) {
	if (strkind != Revise.funcname) DestoryMapsRes();
	if (strkind == "记录") {
		if (strkind != Revise.funcname)Revise.funcname = strkind;
		if (drawmaps.getFileNames.getFileNames().empty() || drawmaps.names.size() != drawmaps.getFileNames.getFileNames().size()) {
			SetRecordDrawmapValueAndRect(rend);
		}
		if (drawmaps.record.clickopen != -1) {
			for (int i = 0; i < drawmaps.record.records.size(); ++i) {
				if (drawmaps.record.records[i].open) {
					SDL_Rect rect = drawmaps.record.records[i].rect;
					for (int j = 0; j < drawmaps.record.records[i].texts.size(); ++j) {
						SDL_QueryTexture(drawmaps.record.records[i].texts[j], NULL, NULL, &rect.w, &rect.h);
						print_portion(rend, drawmaps.record.records[i].texts[j], rect);
						rect.y += OSIZE / 5 + 2;
					}
					printminimap(rend, i);
				}
			}
			if (!drawmaps.record.ret)Drawpng(rend, img_more_button[3], { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 6 * OSIZE,SIZE,SIZE / 2 });
			else Drawpng(rend, img_more_button[4], { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 6 * OSIZE,SIZE,SIZE / 2 });
			Drawprint(rend, sets.returnfont_O3(), u8"返回", { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 6 * OSIZE,SIZE,SIZE / 2 }, { 0,0,0,255 });
			Drawpng(rend, img_more_button[3], { drawmaps.record.records[drawmaps.record.clickopen].draw.x, drawmaps.record.records[drawmaps.record.clickopen].draw.y + drawmaps.record.records[drawmaps.record.clickopen].draw.h + 2,OSIZE / 2 * 3,OSIZE / 4 });
			Drawprint(rend, sets.returnfont_O4(), u8"双击浏览地图", { drawmaps.record.records[drawmaps.record.clickopen].draw.x, drawmaps.record.records[drawmaps.record.clickopen].draw.y + drawmaps.record.records[drawmaps.record.clickopen].draw.h + 2,OSIZE / 2 * 3,OSIZE / 4 }, { 0,0,0,255 });
			if (drawmaps.record.slid.slidingbar.returnhave())drawmaps.record.slid.slidingbar.DrawSlidingbar(rend);
		}
		else {
			for (int i = 0; i < drawmaps.record.records.size(); ++i) {
				SDL_Rect rect = drawmaps.record.records[i].rect;
				if (i != 0 && drawmaps.record.records[i].rect.y > Revise.DrawHead.y && drawmaps.record.records[i].rect.y < Revise.DrawHead.y + 7 * OSIZE)
					Drawline(rend, 3, { rect.x - OSIZE / 10,rect.y - OSIZE / 10,0 }, { rect.x - OSIZE / 10 + OSIZE * 4,rect.y - OSIZE / 10,0 }, { 0,0,0,255 });
				for (int j = 0; j < drawmaps.record.records[i].front.size(); ++j) {
					SDL_QueryTexture(drawmaps.record.records[i].front[j], NULL, NULL, &rect.w, &rect.h);
					print_portion(rend, drawmaps.record.records[i].front[j], rect);
					rect.y += OSIZE / 5 + 2;
				}
				if (drawmaps.record.records[i].draw.y + 3 * OSIZE > Revise.DrawHead.y && drawmaps.record.records[i].draw.y < Revise.DrawHead.y + 7 * OSIZE)
					printminimap(rend, i);
			}
			if (drawmaps.slid.slidingbar.returnhave())drawmaps.slid.slidingbar.DrawSlidingbar(rend);
		}
		return;
	}
	for (int i = 0; i < buttonmsg.size(); ++i) {
		if (FindKind(buttonmsg[i].message.function, strkind, head)) {
			if (buttonmsg[i].message.funcstate == 3 && (Revise.funcname == "遭遇战" || Revise.funcname == "人机对战") && buttonmsg[i - 1].clicked.value == 3) {
				if (drawmaps.getFileNames.getFileNames().empty() || drawmaps.names.size() != drawmaps.getFileNames.getFileNames().size()) {
					SetCusDrawmapValueAndRect(rend);
					SetButtonsRect({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 + slid.print_y,3 });
				}
				for (int i = 0; i < drawmaps.cusmaps.size(); ++i) {
					if (drawmaps.cusmaps[i].open) {
						SDL_Rect rect = drawmaps.cusmaps[i].rect;
						for (int j = 0; j < drawmaps.cusmaps[i].texts.size(); ++j) {
							SDL_QueryTexture(drawmaps.cusmaps[i].texts[j], NULL, NULL, &rect.w, &rect.h);
							print_portion(rend, drawmaps.cusmaps[i].texts[j], rect);
							rect.y += OSIZE / 4 + 1;
						}
					}
					if (drawmaps.cusmaps[i].draw.y + 3 * OSIZE > Revise.DrawHead.y && drawmaps.cusmaps[i].draw.y < Revise.DrawHead.y + 7 * OSIZE)
						printminimap(rend, i);
				}
			}
			if (buttonmsg[i].text) {
				if (buttonmsg[i].message.funcstate == 10) {
					bool print = true;
					if (Revise.funcname == "读档") {
						if (drawmaps.getFileNames.getFileNames().empty() || drawmaps.names.size() != drawmaps.getFileNames.getFileNames().size()) {
							SetDrawmapValueAndRect(rend);
							SetButtonsRect({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 + slid.print_y,3 });
						}
						for (int i = 0; i < drawmaps.maps.size(); ++i) {
							if (drawmaps.maps[i].open) {
								SDL_Rect rect = drawmaps.maps[i].rect;
								for (int j = 0; j < drawmaps.maps[i].texts.size(); ++j) {
									SDL_QueryTexture(drawmaps.maps[i].texts[j], NULL, NULL, &rect.w, &rect.h);
									print_portion(rend, drawmaps.maps[i].texts[j], rect);
									rect.y += OSIZE / 4 + 1;
								}
							}
							if (drawmaps.maps[i].draw.y + 3 * OSIZE > Revise.DrawHead.y && drawmaps.maps[i].draw.y < Revise.DrawHead.y + 7 * OSIZE)
								printminimap(rend, i);
						}
						if (drawmaps.names.empty())print = false;
					}
					else if ((Revise.funcname == "遭遇战" || Revise.funcname == "人机对战") && buttonmsg[i - 1].clicked.value == 3 || Revise.funcname == "自制关卡" || Revise.funcname == "关卡") {
						if (!drawmaps.cusmaps.empty()) {
							for (int i = 0; i < drawmaps.cusmaps.size(); ++i) {
								if (drawmaps.cusmaps[i].open) {
									print = true;
									break;
								}
							}
						}
						else print = false;
					}
					if (print) {
						if (buttonmsg[i].clicked.open)print_portion(rend, img_more_button[14], buttonmsg[i].text_rect);
						else print_portion(rend, img_more_button[13], buttonmsg[i].text_rect);
						print_portion(rend, buttonmsg[i].text, buttonmsg[i].text_rect, true);
					}
				}
				else {
					if (Revise.funcname != "关卡") {
						SDL_Rect rect = buttonmsg[i].text_rect;
						SDL_QueryTexture(buttonmsg[i].text, NULL, NULL, &rect.w, &rect.h);
						print_portion(rend, buttonmsg[i].text, rect);
					}
				}
				if (buttonmsg[i].message.funcstate == 1 && (Revise.funcname == "自制关卡" || Revise.funcname == "关卡")) {
					if (drawmaps.getFileNames.getFileNames().empty() || drawmaps.names.size() != drawmaps.getFileNames.getFileNames().size()) {
						SetCusDrawmapValueAndRect(rend);
						SetButtonsRect({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 + slid.print_y,3 });
					}
					for (int n = 0; n < drawmaps.cusmaps.size(); ++n) {
						if (drawmaps.cusmaps[n].open) {
							SDL_Rect rect = buttonmsg[i].text_rect;
							if (Revise.funcname == "自制关卡") {
								SDL_QueryTexture(buttonmsg[i].text, NULL, NULL, NULL, &rect.h);
								rect.y += rect.h + 1 + OSIZE / 5 + 2;//这种写法渲染参数调整时需要关注
							}
							else rect = drawmaps.cusmaps[n].rect;
							for (int j = 0; j < drawmaps.cusmaps[n].texts.size(); ++j) {
								SDL_QueryTexture(drawmaps.cusmaps[n].texts[j], NULL, NULL, &rect.w, &rect.h);
								print_portion(rend, drawmaps.cusmaps[n].texts[j], rect);
								rect.y += OSIZE / 4 + 1;
							}
						}
						if (drawmaps.cusmaps[n].draw.y + 3 * OSIZE > Revise.DrawHead.y && drawmaps.cusmaps[n].draw.y < Revise.DrawHead.y + 7 * OSIZE)
							printminimap(rend, n);
					}
				}
			}
			if (!buttonmsg[i].text_other.empty()) {
				SDL_Rect rect = buttonmsg[i].text_other_rect;
				int high = 0;
				SDL_QueryTexture(buttonmsg[i].text_other[0][0], NULL, NULL, NULL, &high);
				int num = 0;
				{
					num = buttonmsg[i].clicked.value - 1;
					if (buttonmsg[i].message.funcstate == 1)num = GetKindValue() - 1;
					else if (buttonmsg[i].message.funcstate == 4)num = 0;
				}
				if (strkind != "关卡") {
					for (int j = 0; j < buttonmsg[i].text_other[num].size(); ++j) {
						if (buttonmsg[i].message.funcstate == 3) {
							SDL_QueryTexture(buttonmsg[i].text_other[0][0], NULL, NULL, &rect.w, &rect.h);
							print_portion(rend, buttonmsg[i].text_other[0][0], rect);
							int w = 0;
							SDL_QueryTexture(buttonmsg[i].text_other[0][0], NULL, NULL, &w, NULL);
							SDL_QueryTexture(buttonmsg[i].text_other[num + 1][j], NULL, NULL, &rect.w, &rect.h);
							print_portion(rend, buttonmsg[i].text_other[num + 1][j], { rect.x + w,rect.y,rect.w,rect.h });
						}
						else {
							SDL_QueryTexture(buttonmsg[i].text_other[num][j], NULL, NULL, &rect.w, &rect.h);
							print_portion(rend, buttonmsg[i].text_other[num][j], rect);
						}
						rect.y += high;
					}
				}
				if ((buttonmsg[i].message.funcstate == 2 && buttonmsg[i].clicked.value == 2)) {
					if (Input.button == buttonmsg[i].message.funcstate)print_portion(rend, img_more_button[4], buttonmsg[i].message.mbs[0].mb_rect);
					else print_portion(rend, img_more_button[3], buttonmsg[i].message.mbs[0].mb_rect);
					if (buttonmsg[i].message.mbs[0].text_str.empty()) print_portion(rend, buttonmsg[i].message.mbs[0].text, buttonmsg[i].message.mbs[0].mb_rect, true, 168);
					else print_portion(rend, buttonmsg[i].message.mbs[0].text, buttonmsg[i].message.mbs[0].mb_rect, true);
				}
				if ((buttonmsg[i].message.funcstate == 3 && buttonmsg[i].clicked.value == 5)) {
					if (Input.button == buttonmsg[i].message.funcstate && Input.mbsvalue == 0)print_portion(rend, img_more_button[4], buttonmsg[i].message.mbs[0].mb_rect);
					else print_portion(rend, img_more_button[3], buttonmsg[i].message.mbs[0].mb_rect);
					if (buttonmsg[i].message.mbs[0].text_str.empty())print_portion(rend, buttonmsg[i].message.mbs[0].text, buttonmsg[i].message.mbs[0].mb_rect, true, 168);
					else print_portion(rend, buttonmsg[i].message.mbs[0].text, buttonmsg[i].message.mbs[0].mb_rect, true);
					if (Input.button == buttonmsg[i].message.funcstate && Input.mbsvalue == 1)print_portion(rend, img_more_button[4], buttonmsg[i].message.mbs[1].mb_rect);
					else print_portion(rend, img_more_button[3], buttonmsg[i].message.mbs[1].mb_rect);
					if (buttonmsg[i].message.mbs[1].text_str.empty())print_portion(rend, buttonmsg[i].message.mbs[1].text, buttonmsg[i].message.mbs[1].mb_rect, true, 168);
					else print_portion(rend, buttonmsg[i].message.mbs[1].text, buttonmsg[i].message.mbs[1].mb_rect, true);
				}
			}
			if (!buttonmsg[i].text_option.empty()) {
				if (buttonmsg[i].message.funcstate == 4) {
					for (int j = 0; j < buttonmsg[i].text_option.size(); ++j) {
						SDL_Rect rect = buttonmsg[i].button_rect;
						rect.w = OSIZE;
						rect.x += j * OSIZE;
						if (j == buttonmsg[i].clicked.stop_value - 1)
							print_portion(rend, img_more_button[5], rect);
						else if (buttonmsg[i].clicked.value == j + 1)print_portion(rend, img_more_button[4], rect);
						else print_portion(rend, img_more_button[3], rect);
						print_portion(rend, buttonmsg[i].text_option[j], rect, true);
					}
				}
				else if (buttonmsg[i].message.funcstate <= 6) {
					SDL_Rect rect = buttonmsg[i].button_rect;
					rect.h = OSIZE / 4;
					if (buttonmsg[i].clicked.stop)print_portion(rend, img_more_button[5], rect);
					else print_portion(rend, img_more_button[4], rect);
					print_portion(rend, buttonmsg[i].text_option[buttonmsg[i].clicked.value - 1], rect, true);
				}
				else {
					for (int j = 0; j < buttonmsg[i].text_option.size(); ++j) {
						SDL_Rect rect = buttonmsg[i].button_rect;
						rect.h = OSIZE / 4;
						rect.y += j * OSIZE / 4;
						if (buttonmsg[i].message.funcstate == 7) {
							if (!(pac.value && buttonmsg[i].clicked.value - 1 == j)) {
								print_portion(rend, img_more_button[3], rect);
								print_portion(rend, buttonmsg[i].text_option[j], rect, true);
							}
						}
						if (buttonmsg[i].message.funcstate == 8 || buttonmsg[i].message.funcstate == 9) {
							print_portion(rend, img_more_button[3], rect);
							print_portion(rend, buttonmsg[i].text_option[j], rect, true);
							if (buttonmsg[i].message.mbs[j].stop)print_portion(rend, img_more_button[2], { buttonmsg[i].message.mbs[j].mb_rect.x,buttonmsg[i].message.mbs[j].mb_rect.y,OSIZE / 5,OSIZE / 5 });
							else if (buttonmsg[i].message.mbs[j].open)print_portion(rend, img_more_button[1], { buttonmsg[i].message.mbs[j].mb_rect.x,buttonmsg[i].message.mbs[j].mb_rect.y,OSIZE / 5,OSIZE / 5 });
							else if (!buttonmsg[i].message.mbs[j].open)print_portion(rend, img_more_button[0], { buttonmsg[i].message.mbs[j].mb_rect.x,buttonmsg[i].message.mbs[j].mb_rect.y,OSIZE / 5,OSIZE / 5 });
						}
					}
					if (buttonmsg[i].message.funcstate == 7) {
						print_portion(rend, img_more_button[10], { buttonmsg[i].message.mbs[0].mb_rect.x,buttonmsg[i].message.mbs[0].mb_rect.y,OSIZE / 4,OSIZE / 4 });
						print_portion(rend, img_more_button[12], { buttonmsg[i].message.mbs[1].mb_rect.x,buttonmsg[i].message.mbs[1].mb_rect.y,OSIZE / 4,OSIZE / 4 });
						SDL_Rect rect = pac.rect;
						for (int n = 0; n < pac.DrawOrder.size(); ++n) {
							rect.h = OSIZE / 4 * pac.DrawOrder[n].size();
							Drawrect_change(rend, 2, rect.x, rect.y, rect.w, rect.h, { 0,0,0,255 });
							print_portion(rend, pac.nums[n], rect, true);
							rect.y += rect.h;
						}
					}
				}
			}
			else {
				if (buttonmsg[i].message.funcstate == 7) {
					print_portion(rend, img_more_button[10], buttonmsg[i].message.mbs[0].mb_rect);
					print_portion(rend, img_more_button[12], buttonmsg[i].message.mbs[1].mb_rect);
				}
			}
		}
	}
	if (strkind == "地图编辑器") {
		SDL_Rect rect = { (int)(Revise.DrawHead.x + 9 * OSIZE - OSIZE / 4 * 13 - OSIZE / 8 * 7),(int)(Revise.DrawHead.y + 3.5 * OSIZE - OSIZE / 8 * 3),OSIZE / 2 * 3,OSIZE / 4 * 3 };
		if (drawmaps.mapcontroller.drawlight.open)Drawpng(rend, img_more_button[4], rect);
		else Drawpng(rend, img_more_button[3], rect);
		Drawprint(rend, sets.returnfont_O4(), u8"地图管理器", rect, { 0,0,0,255 });
	}
	if (pac.rbp.num != -1) {
		SDL_Rect rect = { pac.rbp.x - pac.DDraw.x,pac.rbp.y - pac.DDraw.y,2.75 * OSIZE + OSIZE / 5,OSIZE / 4 + OSIZE / 10 };
		print_portion(rend, img_more_button[3], rect);
		print_portion(rend, buttonmsg[pac.value].text_option[buttonmsg[pac.value].clicked.value - 1], rect, true);
	}
	if (slid.slidingbar.returnhave())slid.slidingbar.DrawSlidingbar(rend);
	if ((strkind == "关卡" || strkind == "自制关卡" || strkind == "读档" || strkind == "遭遇战" || strkind == "人机对战") && drawmaps.slid.slidingbar.returnhave())drawmaps.slid.slidingbar.DrawSlidingbar(rend);
	for (int i = 0; i < buttonmsg.size(); ++i) {
		if (FindKind(buttonmsg[i].message.function, strkind)) {
			if (buttonmsg[i].clicked.open && (buttonmsg[i].message.funcstate >= 2 && buttonmsg[i].message.funcstate <= 6 && buttonmsg[i].message.funcstate != 4)) {
				for (int j = 0; j < buttonmsg[i].text_option.size(); ++j) {
					SDL_Rect rect = buttonmsg[i].button_rect;
					rect.h = OSIZE / 4;
					rect.y += (j + 1) * OSIZE / 4;
					if (j == buttonmsg[i].clicked.stop_value - 1)print_portion(rend, img_more_button[5], rect);
					else if (buttonmsg[i].clicked.value == j + 1)print_portion(rend, img_more_button[4], rect);
					else print_portion(rend, img_more_button[3], rect);
					print_portion(rend, buttonmsg[i].text_option[j], rect, true);
				}
				break;
			}
		}
	}
}

void MORE_BUTTONS_ANDGAMESET::TestButtons(SDL_Renderer* rend, string kind, RBP rbp, bool& input, int event) {
	if (event == 1) {
		if (slid.slidingbar.chargeMouserbp(rbp)) {
			musicer.playsound(1);
			slid.mouse_move = true;
		}
		else if (drawmaps.record.slid.slidingbar.chargeMouserbp(rbp)) {
			musicer.playsound(1);
			drawmaps.record.slid.mouse_move = true;
		}
		else if (drawmaps.slid.slidingbar.chargeMouserbp(rbp)) {
			musicer.playsound(1);
			drawmaps.slid.mouse_move = true;
		}
		else {
			if (Revise.funcname == "地图编辑器") {
				if (!drawmaps.mapcontroller.open) {
					SDL_Rect rect = { (int)(Revise.DrawHead.x + 9 * OSIZE - OSIZE / 4 * 13 - OSIZE / 8 * 7),(int)(Revise.DrawHead.y + 3.5 * OSIZE - OSIZE / 8 * 3),OSIZE / 2 * 3,OSIZE / 4 * 3 };
					if (equalRBPs(rbp, rect)) {
						musicer.playsound(2);
						drawmaps.mapcontroller.open = true;
						drawmaps.mapcontroller.mod = 1;
					}
				}
				else {
					if (equalRBPs(rbp, { Revise.DrawHead.x - OSIZE / 3 * 5,Revise.DrawHead.y,OSIZE / 3 * 5,7 * OSIZE })) {
						if (rbp.y <= Revise.DrawHead.y + OSIZE && drawmaps.mapcontroller.mod != 1) {
							musicer.playsound(2);
							DestoryMapsRes();
							drawmaps.mapcontroller.mod = 1;
							drawmaps.mapcontroller.open = true;
						}
						else if (rbp.y <= Revise.DrawHead.y + 2 * OSIZE && drawmaps.mapcontroller.mod != 2) {
							musicer.playsound(2);
							DestoryMapsRes();
							drawmaps.mapcontroller.mod = 2;
							drawmaps.mapcontroller.open = true;
						}
						else if (rbp.y <= Revise.DrawHead.y + 3 * OSIZE && drawmaps.mapcontroller.mod != 3) {
							musicer.playsound(2);
							DestoryMapsRes();
							drawmaps.mapcontroller.mod = 3;
							drawmaps.mapcontroller.open = true;
						}
						else if (equalRBPs(rbp, { Revise.DrawHead.x - OSIZE / 3 * 4,Revise.DrawHead.y + 3 * OSIZE + OSIZE / 4,OSIZE,OSIZE / 2 })) {
							musicer.playsound(2);
							DestoryMapsRes();
						}
					}
					else if (equalRBPs(rbp, { Revise.DrawHead.x,Revise.DrawHead.y,9 * OSIZE - OSIZE / 3 * 5,7 * OSIZE })) {
						if (drawmaps.mapcontroller.mod == 1) {
							if (drawmaps.mapcontroller.slid.slidingbar.chargeMouserbp(rbp)) {
								musicer.playsound(1);
								drawmaps.mapcontroller.slid.mouse_move = true;
							}
							else if (drawmaps.mapcontroller.mapclickopen == -1) {
								drawmaps.mapcontroller.slid.slidingbar.clearmsg();
								bool br = false;
								for (int i = 0; i < drawmaps.maps.size(); ++i) {
									drawmaps.maps[i].open = false;
									SDL_Rect rect = drawmaps.maps[i].rect;
									rect.w += 9 * OSIZE - OSIZE / 4 - OSIZE / 3 * 5;
									rect.h = drawmaps.maps[i].draw.h;
									if (equalRBPs(rbp, rect)) {
										musicer.playsound(1);
										br = true;
										drawmaps.maps[i].open = true;
										drawmaps.mapcontroller.mapclickopen = i;
										drawmaps.maps[i].draw = { Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12,Revise.DrawHead.y + OSIZE / 10,drawmaps.maps[i].draw.w,3 * OSIZE };
										drawmaps.maps[i].rect = { Revise.DrawHead.x + OSIZE / 10,drawmaps.maps[i].draw.y,0,0 };
									}
								}
							}
							else {
								if (equalRBPs(rbp, { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 6 * OSIZE,SIZE,SIZE / 2 })) {
									musicer.playsound(1);
									for (int i = 0; i < drawmaps.maps.size(); ++i) drawmaps.maps[i].open = false;
									drawmaps.mapcontroller.mapclickopen = -1;
									SetDrawmapValueAndRect(rend);
								}
								else if (equalRBPs(rbp, { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 5 * OSIZE + OSIZE / 4,SIZE,SIZE / 2 })) {
									musicer.playsound(1);
									string str = filecontroller.returnAf() + drawmaps.names[drawmaps.maps[drawmaps.mapcontroller.mapclickopen].filevalue];
									filecontroller.Delete_Directory(str);
									drawmaps.mapcontroller.mapclickopen = -1;
									if (drawmaps.names.size() - 1 > 2) {
										drawmaps.slid.slidingbar.setLWinhigh((7 * OSIZE - OSIZE / 5) * (7 * OSIZE - OSIZE / 5) / (3.25 * OSIZE * (drawmaps.names.size() - 1) - OSIZE / 5));
										drawmaps.slid.slidingbar.TestLWinY((3.25 * OSIZE * (drawmaps.names.size() - 1) - OSIZE / 5),
											abs(Revise.DrawHead.y + OSIZE / 10 - drawmaps.slid.slidingbar.returnPrintPlace({ 0,Revise.DrawHead.y + OSIZE / 10,0 }, (3.25 * OSIZE * (drawmaps.names.size() - 1) - OSIZE / 5)).y));
									}
									else drawmaps.slid.slidingbar.clearmsg();
									drawmaps.names.clear();
									SetDrawmapValueAndRect(rend);
								}
								if (equalRBPs(rbp, { Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12,Revise.DrawHead.y + OSIZE / 10,3 * OSIZE,3 * OSIZE })) {
									musicer.playsound(1);
									if (!drawmaps.mapcontroller.drawlight.sec)drawmaps.mapcontroller.drawlight.sec = true;
									else {
										MAPBROWSE mb;
										mb.printmap(drawmaps.maps[drawmaps.mapcontroller.mapclickopen].map, rend, true);
										drawmaps.mapcontroller.drawlight.sec = false;
									}
								}
								else drawmaps.mapcontroller.drawlight.sec = false;
							}
						}
						else if (drawmaps.mapcontroller.mod == 2) {
							if (drawmaps.mapcontroller.slid.slidingbar.chargeMouserbp(rbp)) {
								musicer.playsound(1);
								drawmaps.mapcontroller.slid.mouse_move = true;
							}
							else if (drawmaps.mapcontroller.cusclickopen == -1) {
								drawmaps.mapcontroller.slid.slidingbar.clearmsg();
								bool br = false;
								for (int i = 0; i < drawmaps.cusmaps.size(); ++i) {
									drawmaps.cusmaps[i].open = false;
									SDL_Rect rect = drawmaps.cusmaps[i].rect;
									rect.w += 9 * OSIZE - OSIZE / 4 - OSIZE / 3 * 5;
									rect.h = drawmaps.cusmaps[i].draw.h;
									if (equalRBPs(rbp, rect)) {
										musicer.playsound(1);
										br = true;
										drawmaps.cusmaps[i].open = true;
										drawmaps.mapcontroller.cusclickopen = i;
										drawmaps.cusmaps[i].draw = { Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12,Revise.DrawHead.y + OSIZE / 10,drawmaps.cusmaps[i].draw.w,3 * OSIZE };
										drawmaps.cusmaps[i].rect = { Revise.DrawHead.x + OSIZE / 10,drawmaps.cusmaps[i].draw.y,0,0 };
									}
								}
							}
							else {
								if (equalRBPs(rbp, { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 6 * OSIZE,SIZE,SIZE / 2 })) {
									musicer.playsound(1);
									for (int i = 0; i < drawmaps.cusmaps.size(); ++i) drawmaps.cusmaps[i].open = false;
									drawmaps.mapcontroller.cusclickopen = -1;
									SetCusDrawmapValueAndRect(rend);
								}
								else if (equalRBPs(rbp, { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 5 * OSIZE + OSIZE / 4,SIZE,SIZE / 2 })) {
									musicer.playsound(1);
									string str = filecontroller.returnCf() + drawmaps.names[drawmaps.cusmaps[drawmaps.mapcontroller.cusclickopen].filevalue];
									filecontroller.Delete_Directory(str);
									drawmaps.mapcontroller.cusclickopen = -1;
									if (drawmaps.names.size() - 1 > 2) {
										drawmaps.slid.slidingbar.setLWinhigh((7 * OSIZE - OSIZE / 5) * (7 * OSIZE - OSIZE / 5) / (3.25 * OSIZE * (drawmaps.names.size() - 1) - OSIZE / 5));
										drawmaps.slid.slidingbar.TestLWinY((3.25 * OSIZE * (drawmaps.names.size() - 1) - OSIZE / 5),
											abs(Revise.DrawHead.y + OSIZE / 10 - drawmaps.slid.slidingbar.returnPrintPlace({ 0,Revise.DrawHead.y + OSIZE / 10,0 }, (3.25 * OSIZE * (drawmaps.names.size() - 1) - OSIZE / 5)).y));
									}
									drawmaps.names.clear();
									SetCusDrawmapValueAndRect(rend);
								}
								else if (equalRBPs(rbp, { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 4 * OSIZE + OSIZE / 2,SIZE,SIZE / 2 })) {
									musicer.playsound(1);
									string str = filecontroller.returnCf() + drawmaps.names[drawmaps.cusmaps[drawmaps.mapcontroller.cusclickopen].filevalue];
									str = GTU(str);
									sets.setGameMode(6);
									MAP_EDITOR editorer(rend, str);
									editorer.Editorer(sets.returnWin(), rend);
									DestoryMapsRes();
									drawmaps.mapcontroller.open = true;
									drawmaps.mapcontroller.mod = 2;
								}
								if (equalRBPs(rbp, { Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12,Revise.DrawHead.y + OSIZE / 10,3 * OSIZE,3 * OSIZE })) {
									musicer.playsound(1);
									if (!drawmaps.mapcontroller.drawlight.sec)drawmaps.mapcontroller.drawlight.sec = true;
									else {
										MAPBROWSE mb;
										mb.printmap(drawmaps.cusmaps[drawmaps.mapcontroller.cusclickopen].map, rend);
										drawmaps.mapcontroller.drawlight.sec = false;
									}
								}
								else drawmaps.mapcontroller.drawlight.sec = false;
							}
						}
						else if (drawmaps.mapcontroller.mod == 3) {
							if (drawmaps.mapcontroller.slid.slidingbar.chargeMouserbp(rbp)) {
								musicer.playsound(1);
								drawmaps.mapcontroller.slid.mouse_move = true;
							}
							else if (drawmaps.mapcontroller.cusclickopen == -1) {
								drawmaps.mapcontroller.slid.slidingbar.clearmsg();
								bool br = false;
								for (int i = 0; i < drawmaps.cusmaps.size(); ++i) {
									drawmaps.cusmaps[i].open = false;
									SDL_Rect rect = drawmaps.cusmaps[i].rect;
									rect.w += 9 * OSIZE - OSIZE / 4 - OSIZE / 3 * 5;
									rect.h = drawmaps.cusmaps[i].draw.h;
									if (equalRBPs(rbp, rect)) {
										musicer.playsound(1);
										br = true;
										drawmaps.cusmaps[i].open = true;
										drawmaps.mapcontroller.cusclickopen = i;
										drawmaps.cusmaps[i].draw = { Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12,Revise.DrawHead.y + OSIZE / 10,drawmaps.cusmaps[i].draw.w,3 * OSIZE };
										drawmaps.cusmaps[i].rect = { Revise.DrawHead.x + OSIZE / 10,drawmaps.cusmaps[i].draw.y,0,0 };
									}
								}
							}
							else {
								if (equalRBPs(rbp, { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 6 * OSIZE,SIZE,SIZE / 2 })) {
									musicer.playsound(1);
									for (int i = 0; i < drawmaps.cusmaps.size(); ++i) drawmaps.cusmaps[i].open = false;
									drawmaps.mapcontroller.cusclickopen = -1;
									SetCusDrawmapValueAndRect(rend);
								}
								else if (equalRBPs(rbp, { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 5 * OSIZE + OSIZE / 4,SIZE,SIZE / 2 })) {
									musicer.playsound(1);
									string str = filecontroller.returnPf() + drawmaps.names[drawmaps.cusmaps[drawmaps.mapcontroller.cusclickopen].filevalue];
									filecontroller.Delete_Directory(UTG(str));
									drawmaps.mapcontroller.cusclickopen = -1;
									if (drawmaps.names.size() - 1 > 2) {
										drawmaps.slid.slidingbar.setLWinhigh((7 * OSIZE - OSIZE / 5) * (7 * OSIZE - OSIZE / 5) / (3.25 * OSIZE * (drawmaps.names.size() - 1) - OSIZE / 5));
										drawmaps.slid.slidingbar.TestLWinY((3.25 * OSIZE * (drawmaps.names.size() - 1) - OSIZE / 5),
											abs(Revise.DrawHead.y + OSIZE / 10 - drawmaps.slid.slidingbar.returnPrintPlace({ 0,Revise.DrawHead.y + OSIZE / 10,0 }, (3.25 * OSIZE * (drawmaps.names.size() - 1) - OSIZE / 5)).y));
									}
									drawmaps.names.clear();
									SetCusDrawmapValueAndRect(rend);
								}
								else if (equalRBPs(rbp, { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 4 * OSIZE + OSIZE / 2,SIZE,SIZE / 2 })) {
									musicer.playsound(1);
									string str = filecontroller.returnPf() + drawmaps.names[drawmaps.cusmaps[drawmaps.mapcontroller.cusclickopen].filevalue];
									str = GTU(str);
									sets.setGameMode(6);
									MAP_EDITOR editorer(rend, str);
									editorer.Editorer(sets.returnWin(), rend);
									DestoryMapsRes();
									drawmaps.mapcontroller.open = true;
									drawmaps.mapcontroller.mod = 3;
								}
								if (equalRBPs(rbp, { Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12,Revise.DrawHead.y + OSIZE / 10,3 * OSIZE,3 * OSIZE })) {
									musicer.playsound(1);
									if (!drawmaps.mapcontroller.drawlight.sec)drawmaps.mapcontroller.drawlight.sec = true;
									else {
										MAPBROWSE mb;
										mb.printmap(drawmaps.cusmaps[drawmaps.mapcontroller.cusclickopen].map, rend);
										drawmaps.mapcontroller.drawlight.sec = false;
									}
								}
								else drawmaps.mapcontroller.drawlight.sec = false;
							}
						}
					}
					return;
				}
			}
			if (Revise.funcname == "记录") {
				if (!drawmaps.record.records.empty()) {
					if (drawmaps.record.clickopen == -1) {
						bool br = false;
						for (int i = 0; i < drawmaps.record.records.size(); ++i) {
							drawmaps.record.records[i].open = false;
							SDL_Rect rect = drawmaps.record.records[i].rect;
							rect.w += 9 * OSIZE - OSIZE / 4 - OSIZE / 3 * 5;
							rect.h = drawmaps.record.records[i].draw.h;
							if (equalRBPs(rbp, rect)) {
								musicer.playsound(1);
								br = true;
								drawmaps.record.records[i].open = true;
								drawmaps.record.clickopen = i;
								drawmaps.record.records[i].draw = { Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12,Revise.DrawHead.y + OSIZE / 10,drawmaps.record.records[i].draw.w,3 * OSIZE };
								drawmaps.record.records[i].rect = { Revise.DrawHead.x + OSIZE / 10,drawmaps.record.records[i].draw.y,0,0 };
								if (drawmaps.record.records[i].texts.size() * (OSIZE / 5 + 2) > 7 * OSIZE - OSIZE / 5)setRecordTextSlidingbar();
							}
						}
					}
					else {
						if (equalRBPs(rbp, { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 6 * OSIZE,SIZE,SIZE / 2 })) {
							musicer.playsound(1);
							for (int i = 0; i < drawmaps.record.records.size(); ++i) drawmaps.record.records[i].open = false;
							drawmaps.record.clickopen = -1;
							drawmaps.record.ret = false;
							drawmaps.record.slid.keep = false;
							drawmaps.record.slid.mouse_move = false;
							drawmaps.record.slid.slidingbar.clearmsg();
							SetRecordDrawmapValueAndRect(rend);
						}
						if (equalRBPs(rbp, { Revise.DrawHead.x + OSIZE / 20 + 49 * OSIZE / 12,Revise.DrawHead.y + OSIZE / 10,3 * OSIZE,3 * OSIZE })) {
							musicer.playsound(1);
							if (!drawmaps.record.sec)drawmaps.record.sec = true;
							else {
								MAPBROWSE mb;
								mb.printmap(drawmaps.record.records[drawmaps.record.clickopen].map, rend);
								drawmaps.record.sec = false;
							}
						}
						else drawmaps.record.sec = false;
					}
				}
				return;
			}
			if (rbp.x > Revise.DrawHead.x + 49 * OSIZE / 12) {
				if (!drawmaps.maps.empty()) {
					bool br = false;
					for (int i = 0; i < drawmaps.maps.size(); ++i) {
						drawmaps.maps[i].open = false;
						SDL_Rect rect = drawmaps.maps[i].draw;
						rect.w = rect.h;
						if (equalRBPs(rbp, rect)) {
							musicer.playsound(1);
							br = true;
							drawmaps.maps[i].open = true;
						}
					}
					if (!br)drawmaps.maps[0].open = true;
				}
				else if (!drawmaps.cusmaps.empty()) {
					bool br = false;
					for (int i = 0; i < drawmaps.cusmaps.size(); ++i) {
						drawmaps.cusmaps[i].open = false;
						SDL_Rect rect = drawmaps.cusmaps[i].draw;
						rect.w = rect.h;
						if (equalRBPs(rbp, rect)) {
							musicer.playsound(1);
							br = true;
							drawmaps.cusmaps[i].open = true;
							SetButtonsRect({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 + slid.print_y,3 });
						}
					}
					if (!br)drawmaps.cusmaps[0].open = true;
				}
			}
			else {
				int value = -1;
				int secvalue = -1;
				for (int i = 0; i < buttonmsg.size(); ++i) {
					if (FindKind_E(buttonmsg[i].message.function, kind)) {
						if (buttonmsg[i].message.funcstate == 10 && equalRBPs(rbp, buttonmsg[i].text_rect)) {
							value = i;
							break;
						}
						else if (equalRBPs(rbp, buttonmsg[i].button_rect)) {
							value = i;
							break;
						}
						else {
							for (int j = 0; j < buttonmsg[i].message.mbs.size(); ++j) {
								if (equalRBPs(rbp, buttonmsg[i].message.mbs[j].mb_rect)) {
									secvalue = j;
									value = i;
									break;
								}
							}
							if (secvalue > -1)break;
						}
					}
				}
				if (value == -1) {
					for (int i = 0; i < buttonmsg.size(); ++i)
						if (buttonmsg[i].clicked.open) {
							buttonmsg[i].clicked.open = false;
							if (buttonmsg[i].message.funcstate == 2 && buttonmsg[i].message.funcstate == 3 &&
								buttonmsg[i].message.funcstate == 5 && buttonmsg[i].message.funcstate == 6)
								buttonmsg[i].button_rect.h = OSIZE / 4;
						}
				}
				else {
					if (buttonmsg[value].message.funcstate != 2 && buttonmsg[value].message.funcstate != 3 &&
						buttonmsg[value].message.funcstate != 5 && buttonmsg[value].message.funcstate != 6) {
						for (int i = 0; i < buttonmsg.size(); ++i)
							if (buttonmsg[i].clicked.open) {
								buttonmsg[i].clicked.open = false;
								buttonmsg[i].button_rect.h = OSIZE / 4;
							}
						input = false;
						Input.text = "";
						SDL_FlushEvent(SDL_TEXTEDITING);
						SDL_FlushEvent(SDL_TEXTINPUT);
					}
					musicer.playsound(1);
					if (buttonmsg[value].message.funcstate == 2) {
						if (secvalue != -1) {
							input = true;
							Input.text = "";
							SDL_FlushEvent(SDL_TEXTEDITING);
							SDL_FlushEvent(SDL_TEXTINPUT);
							Input.button = 2;
							Input.mbsvalue = secvalue;
						}
						else {
							input = false;
							if (!buttonmsg[value].clicked.open) {
								for (int i = 0; i < buttonmsg.size(); ++i)
									if (buttonmsg[i].clicked.open && i != value) {
										buttonmsg[i].clicked.open = false;
										buttonmsg[i].button_rect.h = OSIZE / 4;
									}
								buttonmsg[value].clicked.open = true;
								buttonmsg[value].button_rect.h = OSIZE / 4 * static_cast<int>(buttonmsg[value].text_option.size() + 1);
								return;
							}
							if (buttonmsg[value].clicked.open) {
								buttonmsg[value].clicked.open = false;
								for (int i = 0; i <= buttonmsg[value].text_option.size(); ++i) {
									if (rbp.y >= buttonmsg[value].button_rect.y + buttonmsg[value].button_rect.h - OSIZE / 4 * (i + 1)) {
										if (i == buttonmsg[value].text_option.size()) break;
										else {
											int num = buttonmsg[value].clicked.value;
											buttonmsg[value].clicked.value = buttonmsg[value].text_option.size() - i;
											for (int j = 0; j < buttonmsg.size(); ++j) {
												if (buttonmsg[j].message.funcstate == 3) {
													if (buttonmsg[value].clicked.value == 3) {
														buttonmsg[j].clicked.stop = true;
														if (buttonmsg[j].clicked.value == 5) {
															buttonmsg[j].clicked.value = 1;
															buttonmsg[j].message.mbs[0].option = -1;
															buttonmsg[j].message.mbs[0].func = 4;
															buttonmsg[j].message.mbs[0].open = false;
															buttonmsg[j].message.mbs[0].text_str = {};
															if (buttonmsg[j].message.mbs[0].text)SDL_DestroyTexture(buttonmsg[j].message.mbs[0].text);
															SDL_Texture* text = nullptr;
															while (!text) SetTTFTexture(rend, sets.returnfont_O4(), &text, u8"长", { 255,255,255,255 });
															buttonmsg[j].message.mbs[0].text = text;

															buttonmsg[j].message.mbs[1].option = -1;
															buttonmsg[j].message.mbs[1].func = 4;
															buttonmsg[j].message.mbs[1].open = false;
															buttonmsg[j].message.mbs[1].text_str = {};
															if (buttonmsg[j].message.mbs[1].text)SDL_DestroyTexture(buttonmsg[j].message.mbs[1].text);
															SDL_Texture* texts = nullptr;
															while (!texts) SetTTFTexture(rend, sets.returnfont_O4(), &texts, u8"宽", { 255,255,255,255 });
															buttonmsg[j].message.mbs[1].text = texts;
														}
													}
													else buttonmsg[j].clicked.stop = false;
												}
												if (buttonmsg[j].message.funcstate == 6) {
													if (buttonmsg[value].clicked.value != 3) {
														buttonmsg[j].clicked.stop_value = 2;
														if (buttonmsg[j].clicked.value == 2)buttonmsg[j].clicked.value = 1;
													}
													else buttonmsg[j].clicked.stop_value = 0;
												}
											}
											if (buttonmsg[value].clicked.value != 2) {
												buttonmsg[value].message.mbs[0].option = -1;
												buttonmsg[value].message.mbs[0].func = 4;
												buttonmsg[value].message.mbs[0].open = false;
												buttonmsg[value].message.mbs[0].text_str = {};
												if (buttonmsg[value].message.mbs[0].text)SDL_DestroyTexture(buttonmsg[value].message.mbs[0].text);
												SDL_Texture* text = nullptr;
												while (!text) SetTTFTexture(rend, sets.returnfont_O4(), &text, u8"种子号", { 255,255,255,255 });
												buttonmsg[value].message.mbs[0].text = text;
											}
											if (buttonmsg[value].clicked.value == 2 || num == 2)SetButtonsRect({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 + slid.print_y,3 });
											else {
												if (slid.slidingbar.returnhave()) {
													slid.print_y = slid.slidingbar.returnPrintPlace({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10,0 }, (Revise.Tail_y - Revise.DrawHead.y)).y - Revise.DrawHead.y - OSIZE / 10;
													SetButtonsRect({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 + slid.print_y,2 });
												}
												else SetButtonsRect({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 + slid.print_y,2 });
											}
											break;
										}
									}
								}
								buttonmsg[value].button_rect.h = OSIZE / 4;
							}
						}
					}
					else if (buttonmsg[value].message.funcstate == 3) {
						if (buttonmsg[value].clicked.stop)return;
						if (secvalue != -1) {
							input = true;
							Input.text = "";
							SDL_FlushEvent(SDL_TEXTEDITING);
							SDL_FlushEvent(SDL_TEXTINPUT);
							Input.button = 3;
							Input.mbsvalue = secvalue;
						}
						else {
							input = false;
							if (!buttonmsg[value].clicked.open) {
								for (int i = 0; i < buttonmsg.size(); ++i)
									if (buttonmsg[i].clicked.open && i != value) {
										buttonmsg[i].clicked.open = false;
										buttonmsg[i].button_rect.h = OSIZE / 4;
									}
								buttonmsg[value].clicked.open = true;
								buttonmsg[value].button_rect.h = OSIZE / 4 * static_cast<int>(buttonmsg[value].text_option.size() + 1);
								return;
							}
							if (buttonmsg[value].clicked.open) {
								buttonmsg[value].clicked.open = false;
								for (int i = 0; i <= buttonmsg[value].text_option.size(); ++i) {
									if (rbp.y >= buttonmsg[value].button_rect.y + buttonmsg[value].button_rect.h - OSIZE / 4 * (i + 1)) {
										if (i == buttonmsg[value].text_option.size()) break;
										else {
											int num = buttonmsg[value].clicked.value;
											buttonmsg[value].clicked.value = buttonmsg[value].text_option.size() - i;
											if (buttonmsg[value].clicked.value == 5 || num == 5)SetButtonsRect({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 + slid.print_y,3 });
											else {
												if (slid.slidingbar.returnhave()) {
													slid.print_y = slid.slidingbar.returnPrintPlace({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10,0 }, (Revise.Tail_y - Revise.DrawHead.y)).y - Revise.DrawHead.y - OSIZE / 10;
													SetButtonsRect({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 + slid.print_y,2 });
												}
												else SetButtonsRect({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 + slid.print_y,2 });
											}
											break;
										}
									}
								}
								buttonmsg[value].button_rect.h = OSIZE / 4;
								{
									int n = 0;
									for (int num = 0; num < buttonmsg.size(); ++num) {
										if (buttonmsg[num].message.funcstate == 7) {
											n = num;
											break;
										}
									}
									if (buttonmsg[value].clicked.value != 5) {
										while (pac.players > buttonmsg[value].clicked.value * 2) {
											pac.players--;
											int delplace = 0;
											int delvalue = 0;
											for (int i = 0; i < pac.DrawOrder.size(); ++i) {
												for (int j = 0; j < pac.DrawOrder[i].size(); ++j) {
													if (pac.DrawOrder[i][j] > delvalue) {
														delvalue = pac.DrawOrder[i][j];
														delplace = 0;
														for (int k = 0; k < i; ++k) delplace += pac.DrawOrder[k].size();
														delplace += j;
													}
												}
											}
											bool br = false;
											br = false;
											for (int i = pac.DrawOrder.size() - 1; i >= 0; --i) {
												for (int j = pac.DrawOrder[i].size() - 1; j >= 0; --j) {
													if (pac.DrawOrder[i][j] == pac.players + 1) {
														pac.DrawOrder[i].erase(pac.DrawOrder[i].begin() + j);
														br = true;
														break;
													}
												}
												if (br) {
													if (pac.DrawOrder[i].empty())pac.DrawOrder.erase(pac.DrawOrder.begin() + i);
													break;
												}
											}
											SDL_DestroyTexture(buttonmsg[n].text_option[delplace]);
											buttonmsg[n].text_option.erase(buttonmsg[n].text_option.begin() + delplace);
											if (pac.DrawOrder.size() < 2) {
												int num = pac.DrawOrder[0][pac.DrawOrder[0].size() - 1];
												pac.DrawOrder[0].erase(pac.DrawOrder[0].begin() + pac.DrawOrder[0].size() - 1);
												vector<int>o = { num };
												pac.DrawOrder.emplace_back(o);
											}
											SetButtonsRect({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 + slid.print_y,3 });
										}
									}
								}
							}
						}
					}
					else if (buttonmsg[value].message.funcstate == 4) {
						for (int i = 0; i < buttonmsg[value].text_option.size(); ++i) {
							if (rbp.x <= buttonmsg[value].button_rect.x + OSIZE * (i + 1) && buttonmsg[value].clicked.value != i + 1) {
								buttonmsg[value].clicked.value = i + 1;
								if (slid.slidingbar.returnhave()) {
									slid.print_y = slid.slidingbar.returnPrintPlace({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10,0 }, (Revise.Tail_y - Revise.DrawHead.y)).y - Revise.DrawHead.y - OSIZE / 10;
									SetButtonsRect({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 + slid.print_y,2 });
								}
								else SetButtonsRect({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 + slid.print_y,2 });
								break;
							}
						}
					}
					else if (buttonmsg[value].message.funcstate == 5) {
						if (!buttonmsg[value].clicked.open) {
							for (int i = 0; i < buttonmsg.size(); ++i)
								if (buttonmsg[i].clicked.open && i != value) {
									buttonmsg[i].clicked.open = false;
									buttonmsg[i].button_rect.h = OSIZE / 4;
								}
							buttonmsg[value].clicked.open = true;
							buttonmsg[value].button_rect.h = OSIZE / 4 * static_cast<int>(buttonmsg[value].text_option.size() + 1);
							return;
						}
						if (buttonmsg[value].clicked.open) {
							buttonmsg[value].clicked.open = false;
							for (int i = 0; i <= buttonmsg[value].text_option.size(); ++i) {
								if (rbp.y >= buttonmsg[value].button_rect.y + buttonmsg[value].button_rect.h - OSIZE / 4 * (i + 1)) {
									if (i == buttonmsg[value].text_option.size()) break;
									else {
										buttonmsg[value].clicked.value = buttonmsg[value].text_option.size() - i;
										if (slid.slidingbar.returnhave()) {
											slid.print_y = slid.slidingbar.returnPrintPlace({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10,0 }, (Revise.Tail_y - Revise.DrawHead.y)).y - Revise.DrawHead.y - OSIZE / 10;
											SetButtonsRect({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 + slid.print_y,2 });
										}
										else SetButtonsRect({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 + slid.print_y,2 });
										break;
									}
								}
							}
							buttonmsg[value].button_rect.h = OSIZE / 4;
						}
					}
					else if (buttonmsg[value].message.funcstate == 6) {
						if (!buttonmsg[value].clicked.open) {
							for (int i = 0; i < buttonmsg.size(); ++i)
								if (buttonmsg[i].clicked.open && i != value) {
									buttonmsg[i].clicked.open = false;
									buttonmsg[i].button_rect.h = OSIZE / 4;
								}
							buttonmsg[value].clicked.open = true;
							buttonmsg[value].button_rect.h = OSIZE / 4 * static_cast<int>(buttonmsg[value].text_option.size() + 1);
							return;
						}
						if (buttonmsg[value].clicked.open) {
							buttonmsg[value].clicked.open = false;
							for (int i = 0; i <= buttonmsg[value].text_option.size(); ++i) {
								if (rbp.y >= buttonmsg[value].button_rect.y + buttonmsg[value].button_rect.h - OSIZE / 4 * (i + 1)) {
									if (i == buttonmsg[value].text_option.size()) break;
									else {
										buttonmsg[value].clicked.value = buttonmsg[value].text_option.size() - i;
										if (buttonmsg[value].clicked.stop_value == buttonmsg[value].clicked.value) {
											buttonmsg[value].clicked.value = 1;
											buttonmsg[value].clicked.open = true;
											return;
										}
										if (slid.slidingbar.returnhave()) {
											slid.print_y = slid.slidingbar.returnPrintPlace({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 ,0 }, (Revise.Tail_y - Revise.DrawHead.y)).y - Revise.DrawHead.y - OSIZE / 10;
											SetButtonsRect({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 + slid.print_y,2 });
										}
										else SetButtonsRect({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 + slid.print_y,2 });
										break;
									}
								}
							}
							buttonmsg[value].button_rect.h = OSIZE / 4;
						}
					}
					else if (buttonmsg[value].message.funcstate == 7) {
						if (secvalue == 0 && pac.players < 8) {
							for (int i = 0; i < buttonmsg.size(); ++i) {
								if (buttonmsg[i].message.funcstate == 3 && !buttonmsg[i].clicked.stop) {
									if (buttonmsg[i].clicked.value <= 4) {
										if (pac.players >= 2 * buttonmsg[i].clicked.value)return;
									}
									else if (buttonmsg[i].clicked.value == 5) {
										int num = buttonmsg[i].message.mbs[0].option * buttonmsg[i].message.mbs[1].option;
										num /= 1000;
										if (pac.players >= 2 + num)return;
									}
								}
							}
							pac.players++;
							pac.DrawOrder.push_back({ static_cast<int>(pac.players) });
							SDL_Texture* text = nullptr;
							while (!text) SetTTFTexture(rend, sets.returnfont_O4(), &text, pac.playersname[pac.players - 1]);
							buttonmsg[value].text_option.emplace_back(text);
							SetButtonsRect({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 + slid.print_y,3 });
						}
						else if (secvalue == 1 && pac.players > 2) {
							pac.players--;
							int delplace = 0;
							int delvalue = 0;
							for (int i = 0; i < pac.DrawOrder.size(); ++i) {
								for (int j = 0; j < pac.DrawOrder[i].size(); ++j) {
									if (pac.DrawOrder[i][j] > delvalue) {
										delvalue = pac.DrawOrder[i][j];
										delplace = 0;
										for (int k = 0; k < i; ++k) delplace += pac.DrawOrder[k].size();
										delplace += j;
									}
								}
							}
							bool br = false;
							br = false;
							for (int i = pac.DrawOrder.size() - 1; i >= 0; --i) {
								for (int j = pac.DrawOrder[i].size() - 1; j >= 0; --j) {
									if (pac.DrawOrder[i][j] == pac.players + 1) {
										pac.DrawOrder[i].erase(pac.DrawOrder[i].begin() + j);
										br = true;
										break;
									}
								}
								if (br) {
									if (pac.DrawOrder[i].empty())pac.DrawOrder.erase(pac.DrawOrder.begin() + i);
									break;
								}
							}
							SDL_DestroyTexture(buttonmsg[value].text_option[delplace]);
							buttonmsg[value].text_option.erase(buttonmsg[value].text_option.begin() + delplace);
							if (pac.DrawOrder.size() < 2) {
								int num = pac.DrawOrder[0][pac.DrawOrder[0].size() - 1];
								pac.DrawOrder[0].erase(pac.DrawOrder[0].begin() + pac.DrawOrder[0].size() - 1);
								vector<int>o = { num };
								pac.DrawOrder.emplace_back(o);
							}
							SetButtonsRect({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 + slid.print_y,3 });
						}
						else if (secvalue == -1) {
							for (int i = 0; i <= buttonmsg[value].text_option.size(); ++i) {
								if (rbp.y >= buttonmsg[value].button_rect.y + buttonmsg[value].button_rect.h - OSIZE / 4 * (i + 1)) {
									if (i == buttonmsg[value].text_option.size()) break;
									else {
										buttonmsg[value].clicked.value = buttonmsg[value].text_option.size() - i;
										pac.value = value;
										pac.DDraw = { rbp.x - buttonmsg[value].button_rect.x + OSIZE / 10 ,rbp.y - (buttonmsg[value].button_rect.y + buttonmsg[value].button_rect.h - OSIZE / 4 * (i + 1)) + OSIZE / 20,0 };
										pac.rbp = rbp;
										break;
									}
								}
							}
							if (pac.DrawOrder.size() <= 2) {
								int num = 0;
								for (int i = 0; i < pac.DrawOrder.size(); ++i) {
									for (int j = 0; j < pac.DrawOrder[i].size(); ++j) {
										if (pac.DrawOrder[i].size() < 2 && num + 1 == buttonmsg[value].clicked.value) {
											buttonmsg[value].clicked.value = 0;
											pac.value = 0;
											pac.DDraw = {};
											pac.rbp = {};
											return;
										}
										num++;
									}
								}
							}
						}
					}
					else if (buttonmsg[value].message.funcstate == 8) {
						if (secvalue == -1)return;
						buttonmsg[value].message.mbs[secvalue].open = !buttonmsg[value].message.mbs[secvalue].open;
					}
					else if (buttonmsg[value].message.funcstate == 9) {
						if (secvalue == -1)return;
						for (int i = 0; i < buttonmsg[value].message.mbs.size(); ++i) {
							buttonmsg[value].message.mbs[i].open = false;
						}
						buttonmsg[value].message.mbs[secvalue].open = !buttonmsg[value].message.mbs[secvalue].open;
						bool br = false;
						for (int i = 0; i < buttonmsg[value].message.mbs.size(); ++i) {
							if (buttonmsg[value].message.mbs[i].open) {
								br = true;
								break;
							}
						}
						if (!br)buttonmsg[value].message.mbs[0].open = true;
					}
					else if (buttonmsg[value].message.funcstate == 10) {
						if (GetKindValue() != 1 && GetKindValue() != 2 && GetKindValue() != 3 && GetKindValue() != 4 && GetKindValue() != 6)return;
						sets.setGameComing(true);
						sets.setGameMode(GetKindValue());
						if (GetKindValue() == 4) {
							for (int i = 0; i < drawmaps.maps.size(); ++i) {
								if (drawmaps.maps[i].open) {
									sets.setArchiveName(drawmaps.names[drawmaps.maps[i].filevalue]);
									break;
								}
							}
						}
						else {
							if ((Revise.funcname == "遭遇战" || Revise.funcname == "人机对战") && buttonmsg[1].clicked.value == 3) {
								if (drawmaps.cusmaps.empty()) {
									sets.setGameComing(false);
									sets.setGameMode(0);
									//提醒
									return;
								}
								for (int i = 0; i < drawmaps.cusmaps.size(); ++i) {
									if (drawmaps.cusmaps[i].open) {
										sets.setArchiveName(drawmaps.names[drawmaps.cusmaps[i].filevalue]);
										sets.setEdtkind(drawmaps.cusmaps[i].em.mapkind);
										break;
									}
								}
							}
							else if (Revise.funcname == "自制关卡" || Revise.funcname == "关卡") {
								if (drawmaps.cusmaps.empty()) {
									sets.setGameComing(false);
									sets.setGameMode(0);
									//提醒
									return;
								}
								for (int i = 0; i < drawmaps.cusmaps.size(); ++i) {
									if (drawmaps.cusmaps[i].open) {
										sets.setArchiveName(drawmaps.names[drawmaps.cusmaps[i].filevalue]);
										sets.setEdtkind(drawmaps.cusmaps[i].em.mapkind);
										if (Revise.funcname == "关卡") {
											sets.setEdtLockmsg(true);
											sets.setEdtPassmask(drawmaps.cusmaps[i].filevalue + 1);
										}
										sets.setGame_Fog(3);
										return;
									}
								}
							}
							for (int i = 0; i < buttonmsg.size(); ++i) {
								if (FindKind_E(buttonmsg[i].message.function, kind)) {
									if (buttonmsg[i].message.funcstate == 2) {
										if (buttonmsg[i].clicked.value == 2 && buttonmsg[i].message.mbs[0].option == -1) {
											sets.setGame_MapcreateMode(1);
											for (int j = 0; j < buttonmsg.size(); ++j) {
												if (buttonmsg[j].message.funcstate == 3) {
													buttonmsg[j].clicked.stop = false;
													if (buttonmsg[j].clicked.value == 5) {
														buttonmsg[j].message.mbs[0].option = -1;
														buttonmsg[j].message.mbs[0].func = 4;
														buttonmsg[j].message.mbs[0].open = false;
														buttonmsg[j].message.mbs[0].text_str = {};
														if (buttonmsg[j].message.mbs[0].text)SDL_DestroyTexture(buttonmsg[j].message.mbs[0].text);
														SDL_Texture* text = nullptr;
														while (!text) SetTTFTexture(rend, sets.returnfont_O4(), &text, u8"长", { 255,255,255,255 });
														buttonmsg[j].message.mbs[0].text = text;

														buttonmsg[j].message.mbs[1].option = -1;
														buttonmsg[j].message.mbs[1].func = 4;
														buttonmsg[j].message.mbs[1].open = false;
														buttonmsg[j].message.mbs[1].text_str = {};
														if (buttonmsg[j].message.mbs[1].text)SDL_DestroyTexture(buttonmsg[j].message.mbs[1].text);
														SDL_Texture* texts = nullptr;
														while (!texts) SetTTFTexture(rend, sets.returnfont_O4(), &texts, u8"宽", { 255,255,255,255 });
														buttonmsg[j].message.mbs[1].text = texts;
													}
													buttonmsg[j].clicked.value = 2;
													break;
												}
											}
										}
										else {
											sets.setGame_MapcreateMode(buttonmsg[i].clicked.value);
											if (buttonmsg[i].clicked.value == 2)sets.setGame_Seed(buttonmsg[i].message.mbs[0].option);
										}
									}
									else if (buttonmsg[i].message.funcstate == 3) {
										if (!buttonmsg[i].clicked.stop) {
											if (buttonmsg[i].clicked.value == 1) {
												sets.setGame_MapX(40);
												sets.setGame_MapY(40);
											}
											else if (buttonmsg[i].clicked.value == 2) {
												sets.setGame_MapX(60);
												sets.setGame_MapY(60);
											}
											else if (buttonmsg[i].clicked.value == 3) {
												sets.setGame_MapX(80);
												sets.setGame_MapY(80);
											}
											else if (buttonmsg[i].clicked.value == 4) {
												sets.setGame_MapX(100);
												sets.setGame_MapY(100);
											}
											else if (buttonmsg[i].clicked.value == 5) {
												if (buttonmsg[i].message.mbs[0].option > 30) sets.setGame_MapX(buttonmsg[i].message.mbs[0].option);
												else sets.setGame_MapX(30);
												if (buttonmsg[i].message.mbs[1].option > 30)sets.setGame_MapY(buttonmsg[i].message.mbs[1].option);
												else sets.setGame_MapY(30);
											}
										}
									}
									else if (buttonmsg[i].message.funcstate == 4) {
										sets.setGame_Level(buttonmsg[i].clicked.value);
									}
									else if (buttonmsg[i].message.funcstate == 5) {
										sets.setGame_Fog(buttonmsg[i].clicked.value);
									}
									else if (buttonmsg[i].message.funcstate == 6) {
										sets.setGame_Brithplace(buttonmsg[i].clicked.value);
									}
									else if (buttonmsg[i].message.funcstate == 7) {
										Player_Camp pc;
										for (int j = 1; j <= pac.players; ++j)pc.Playernums.emplace_back(j);
										pc.camp = pac.DrawOrder;
										sets.setPlayerAndCamp(pc);
										sets.setSelf(1);
									}
									else if (buttonmsg[i].message.funcstate == 8 || buttonmsg[i].message.funcstate == 9) {
										vector<int>wins = {};
										for (int j = 0; j < buttonmsg[i].message.mbs.size(); ++j) {
											if (buttonmsg[i].message.mbs[j].open)wins.emplace_back(buttonmsg[i].message.mbs[j].option);
										}
										sets.setGame_Wincond(wins);
									}
								}
							}
						}
					}
				}
			}
		}
	}
	else if (event == 2) {
		if (drawmaps.record.clickopen != -1 && equalRBPs(rbp, { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 6 * OSIZE,SIZE,SIZE / 2 }))drawmaps.record.ret = true;
		else drawmaps.record.ret = false;
		{
			if ((drawmaps.mapcontroller.mapclickopen != -1 || drawmaps.mapcontroller.cusclickopen != -1) && equalRBPs(rbp, { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 6 * OSIZE,SIZE,SIZE / 2 }))drawmaps.mapcontroller.drawlight.ret = true;
			else drawmaps.mapcontroller.drawlight.ret = false;
			if ((drawmaps.mapcontroller.mapclickopen != -1 || drawmaps.mapcontroller.cusclickopen != -1) && equalRBPs(rbp, { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 5 * OSIZE + OSIZE / 4,SIZE,SIZE / 2 }))drawmaps.mapcontroller.drawlight.del = true;
			else drawmaps.mapcontroller.drawlight.del = false;
			if ((drawmaps.mapcontroller.mapclickopen != -1 || drawmaps.mapcontroller.cusclickopen != -1) && equalRBPs(rbp, { Revise.DrawHead.x + 9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 2 * 3,Revise.DrawHead.y + 4 * OSIZE + OSIZE / 2,SIZE,SIZE / 2 }))drawmaps.mapcontroller.drawlight.edt = true;
			else drawmaps.mapcontroller.drawlight.edt = false;
			if (!drawmaps.mapcontroller.open && equalRBPs(rbp, { (int)(Revise.DrawHead.x + 9 * OSIZE - OSIZE / 4 * 13 - OSIZE / 8 * 7),(int)(Revise.DrawHead.y + 3.5 * OSIZE - OSIZE / 8 * 3),OSIZE / 2 * 3,OSIZE / 4 * 3 }))drawmaps.mapcontroller.drawlight.open = true;
			else drawmaps.mapcontroller.drawlight.open = false;
			if (drawmaps.mapcontroller.open && equalRBPs(rbp, { Revise.DrawHead.x - OSIZE / 3 * 4,Revise.DrawHead.y + 3 * OSIZE + OSIZE / 4,OSIZE,OSIZE / 2 }))drawmaps.mapcontroller.drawlight.back = true;
			else drawmaps.mapcontroller.drawlight.back = false;
		}
		for (int i = 0; i < buttonmsg.size(); ++i) {
			if (buttonmsg[i].message.funcstate == 10) {
				buttonmsg[i].clicked.open = false;
				if (equalRBPs(rbp, buttonmsg[i].text_rect))
					buttonmsg[i].clicked.open = true;
				break;
			}
		}
		if (slid.mouse_move) {
			slid.slidingbar.setDTH(true, rbp.y);
			slid.print_y = slid.slidingbar.returnPrintPlace({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 ,0 }, (Revise.Tail_y - Revise.DrawHead.y/* + 2 * OSIZE*/)).y - Revise.DrawHead.y - OSIZE / 10;
			SetButtonsRect({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 + slid.print_y,1 });
		}
		else if (drawmaps.mapcontroller.slid.mouse_move) drawmaps.mapcontroller.slid.slidingbar.setDTH(true, rbp.y);
		else if (drawmaps.record.slid.mouse_move) {
			drawmaps.record.slid.slidingbar.setDTH(true, rbp.y);
			for (int i = 0; i < drawmaps.record.records.size(); ++i) {
				if (drawmaps.record.records[i].open) {
					drawmaps.record.records[i].rect.y = drawmaps.record.slid.slidingbar.returnPrintPlace({ 0,Revise.DrawHead.y + OSIZE / 10 ,0 }, drawmaps.record.records[i].texts.size() * (OSIZE / 5 + 2)).y;
					break;
				}
			}
		}
		else if (drawmaps.slid.mouse_move) {
			drawmaps.slid.slidingbar.setDTH(true, rbp.y);
			if (!drawmaps.maps.empty()) SetDrawmapValueAndRect(rend);
			else if (!drawmaps.cusmaps.empty()) SetCusDrawmapValueAndRect(rend);
			else if (!drawmaps.record.records.empty()) SetRecordDrawmapValueAndRect(rend);
		}
		else if (pac.value != 0) {
			pac.rbp = rbp;
		}
		if (chargeInputMapSize) {
			chargeInputMapSize = false;
			int value = 0;
			for (int i = 0; i < buttonmsg.size(); ++i) if (buttonmsg[i].message.funcstate == 3) {
				value = i;
				break;
			}
			int n = 0;
			for (int num = 0; num < buttonmsg.size(); ++num) if (buttonmsg[num].message.funcstate == 7) {
				n = num;
				break;
			}
			while (pac.players > (buttonmsg[value].message.mbs[0].option * buttonmsg[value].message.mbs[1].option) / 1000 + 2 && pac.players > 2) {
				pac.players--;
				int delplace = 0;
				int delvalue = 0;
				for (int i = 0; i < pac.DrawOrder.size(); ++i) {
					for (int j = 0; j < pac.DrawOrder[i].size(); ++j) {
						if (pac.DrawOrder[i][j] > delvalue) {
							delvalue = pac.DrawOrder[i][j];
							delplace = 0;
							for (int k = 0; k < i; ++k) delplace += pac.DrawOrder[k].size();
							delplace += j;
						}
					}
				}
				bool br = false;
				br = false;
				for (int i = pac.DrawOrder.size() - 1; i >= 0; --i) {
					for (int j = pac.DrawOrder[i].size() - 1; j >= 0; --j) {
						if (pac.DrawOrder[i][j] == pac.players + 1) {
							pac.DrawOrder[i].erase(pac.DrawOrder[i].begin() + j);
							br = true;
							break;
						}
					}
					if (br) {
						if (pac.DrawOrder[i].empty())pac.DrawOrder.erase(pac.DrawOrder.begin() + i);
						break;
					}
				}
				SDL_DestroyTexture(buttonmsg[n].text_option[delplace]);
				buttonmsg[n].text_option.erase(buttonmsg[n].text_option.begin() + delplace);
				if (pac.DrawOrder.size() < 2) {
					int num = pac.DrawOrder[0][pac.DrawOrder[0].size() - 1];
					pac.DrawOrder[0].erase(pac.DrawOrder[0].begin() + pac.DrawOrder[0].size() - 1);
					vector<int>o = { num };
					pac.DrawOrder.emplace_back(o);
				}
				SetButtonsRect({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 + slid.print_y,3 });
			}
		}
	}
	else if (event == 3) {
		if (slid.mouse_move) {
			slid.slidingbar.setDTH(false);
			slid.mouse_move = false;
		}
		else if (drawmaps.mapcontroller.slid.mouse_move) {
			drawmaps.mapcontroller.slid.slidingbar.setDTH(false);
			drawmaps.mapcontroller.slid.mouse_move = false;
		}
		else if (drawmaps.record.slid.mouse_move) {
			drawmaps.record.slid.slidingbar.setDTH(false);
			drawmaps.record.slid.mouse_move = false;
		}
		else if (drawmaps.slid.mouse_move) {
			drawmaps.slid.slidingbar.setDTH(false);
			drawmaps.slid.mouse_move = false;
		}
		else if (pac.value != 0) {
			pac.rbp.num = -1;
			int value = 0;
			if (equalRBPs(rbp, buttonmsg[pac.value].button_rect)) {
				for (int i = 0; i <= buttonmsg[pac.value].text_option.size(); ++i) {
					if (rbp.y >= buttonmsg[pac.value].button_rect.y + buttonmsg[pac.value].button_rect.h - OSIZE / 4 * (i + 1)) {
						if (i == buttonmsg[pac.value].text_option.size()) break;
						else {
							value = buttonmsg[pac.value].text_option.size() - i;
							break;
						}
					}
				}
				if (value != buttonmsg[pac.value].clicked.value) {
					int num = 0;
					int insert = 0;
					bool br = false;
					for (int i = 0; i < pac.DrawOrder.size(); ++i) {
						for (int j = 0; j < pac.DrawOrder[i].size(); ++j) {
							if (num + 1 == buttonmsg[pac.value].clicked.value) {
								num = 0;
								insert = pac.DrawOrder[i][j];
								pac.DrawOrder[i][j] = 0;
								br = true;
								break;
							}
							num++;
						}
						if (br)break;
					}
					br = false;
					for (int i = 0; i < pac.DrawOrder.size(); ++i) {
						for (int j = 0; j < pac.DrawOrder[i].size(); ++j) {
							if (num + 1 == value) {
								value = num - j + pac.DrawOrder[i].size();
								pac.DrawOrder[i].emplace_back(insert);
								br = true;
								break;
							}
							num++;
						}
						if (br)break;
					}
					br = false;
					for (int i = pac.DrawOrder.size() - 1; i >= 0; --i) {
						for (int j = pac.DrawOrder[i].size() - 1; j >= 0; --j) {
							if (pac.DrawOrder[i][j] == 0) {
								pac.DrawOrder[i].erase(pac.DrawOrder[i].begin() + j);
								br = true;
								break;
							}
						}
						if (br) {
							if (pac.DrawOrder[i].empty())pac.DrawOrder.erase(pac.DrawOrder.begin() + i);
							break;
						}
					}
					buttonmsg[pac.value].text_option.insert(buttonmsg[pac.value].text_option.begin() + value/* - 1*/, buttonmsg[pac.value].text_option[buttonmsg[pac.value].clicked.value - 1]);
					if (value > buttonmsg[pac.value].clicked.value) buttonmsg[pac.value].text_option.erase(buttonmsg[pac.value].text_option.begin() + buttonmsg[pac.value].clicked.value - 1);
					else buttonmsg[pac.value].text_option.erase(buttonmsg[pac.value].text_option.begin() + buttonmsg[pac.value].clicked.value);
					buttonmsg[pac.value].clicked.value = 0;
					pac.value = 0;
					SetButtonsRect({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 + slid.print_y,2 });
				}
				else {
					buttonmsg[pac.value].clicked.value = 0;
					pac.value = 0;
				}
			}
			else {
				int value = 0;
				int num = 0;
				bool br = false;
				for (int i = 0; i < pac.DrawOrder.size(); ++i) {
					for (int j = 0; j < pac.DrawOrder[i].size(); ++j) {
						if (num + 1 == buttonmsg[pac.value].clicked.value) {
							value = pac.DrawOrder[i][j];
							br = true;
							break;
						}
						num++;
					}
					if (br)break;
				}
				br = false;
				for (int i = pac.DrawOrder.size() - 1; i >= 0; --i) {
					for (int j = pac.DrawOrder[i].size() - 1; j >= 0; --j) {
						if (pac.DrawOrder[i][j] == value) {
							pac.DrawOrder[i].erase(pac.DrawOrder[i].begin() + j);
							br = true;
							break;
						}
					}
					if (br) {
						if (pac.DrawOrder[i].empty())pac.DrawOrder.erase(pac.DrawOrder.begin() + i);
						break;
					}
				}
				vector<int>o = { value };
				pac.DrawOrder.emplace_back(o);
				buttonmsg[pac.value].text_option.emplace_back(buttonmsg[pac.value].text_option[buttonmsg[pac.value].clicked.value - 1]);
				buttonmsg[pac.value].text_option.erase(buttonmsg[pac.value].text_option.begin() + buttonmsg[pac.value].clicked.value - 1);
				buttonmsg[pac.value].clicked.value = 0;
				pac.value = 0;
				SetButtonsRect({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 + slid.print_y,2 });
			}
		}
	}
}
void MORE_BUTTONS_ANDGAMESET::SlidWheel(SDL_Renderer* rend, RBP rbp, int wheel) {
	if (slid.slidingbar.returnhave() && equalRBPs(rbp, { Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10,49 * OSIZE / 12,7 * OSIZE - OSIZE / 5 })) {
		slid.slidingbar.setDTH_b2(wheel);
		slid.print_y = slid.slidingbar.returnPrintPlace({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10,0 }, (Revise.Tail_y - Revise.DrawHead.y)).y - Revise.DrawHead.y - OSIZE / 10;
		SetButtonsRect({ Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10 + slid.print_y,1 });
	}
	if (drawmaps.record.slid.slidingbar.returnhave() && equalRBPs(rbp, { Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10,9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 5,7 * OSIZE - OSIZE / 5 })) {
		drawmaps.record.slid.slidingbar.setDTH_b2(wheel);
		for (int i = 0; i < drawmaps.record.records.size(); ++i) {
			if (drawmaps.record.records[i].open) {
				drawmaps.record.records[i].rect.y = drawmaps.record.slid.slidingbar.returnPrintPlace({ 0,Revise.DrawHead.y + OSIZE / 10 ,0 }, drawmaps.record.records[i].texts.size() * (OSIZE / 5 + 2)).y;
				break;
			}
		}
	}
	else if (drawmaps.record.clickopen == -1) {
		if (drawmaps.slid.slidingbar.returnhave()) {
			if (!drawmaps.record.records.empty() && equalRBPs(rbp, { Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10,9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 5,7 * OSIZE - OSIZE / 5 })) {
				drawmaps.slid.slidingbar.setDTH_b2(wheel);
				SetRecordDrawmapValueAndRect(rend);
			}
			else if (drawmaps.mapcontroller.open && drawmaps.mapcontroller.cusclickopen == -1 && equalRBPs(rbp, { Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10,9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 5,7 * OSIZE - OSIZE / 5 })) {
				drawmaps.slid.slidingbar.setDTH_b2(wheel);
				if (!drawmaps.maps.empty())SetDrawmapValueAndRect(rend);
				else if (!drawmaps.cusmaps.empty()) SetCusDrawmapValueAndRect(rend);
			}
			else if (drawmaps.mapcontroller.cusclickopen == -1 && equalRBPs(rbp, { Revise.DrawHead.x + 49 * OSIZE / 12,Revise.DrawHead.y + OSIZE / 10,3 * OSIZE + OSIZE / 4,7 * OSIZE - OSIZE / 5 })) {
				drawmaps.slid.slidingbar.setDTH_b2(wheel);
				if (!drawmaps.maps.empty())SetDrawmapValueAndRect(rend);
				else if (!drawmaps.cusmaps.empty()) SetCusDrawmapValueAndRect(rend);
			}
		}
	}
	if (drawmaps.mapcontroller.slid.slidingbar.returnhave() && equalRBPs(rbp, { Revise.DrawHead.x + OSIZE / 10,Revise.DrawHead.y + OSIZE / 10,9 * OSIZE - OSIZE / 3 * 5 - OSIZE / 5,7 * OSIZE - OSIZE / 5 })) {
		drawmaps.mapcontroller.slid.slidingbar.setDTH_b2(wheel);
	}
}

void MORE_BUTTONS_ANDGAMESET::SetInputString(string str) {
	Input.text += str;
	for (int i = Input.text.size() - 1; i >= 0; --i) {
		if (Input.text[i] < '0' || Input.text[i] > '9') {
			Input.text.erase(Input.text.begin() + i);
		}
	}
	while (!Input.text.empty() && Input.text[0] == '0') Input.text.erase(Input.text.begin());
	if (Input.button == 2) {
		while (Input.text.size() > 8)Input.text.erase(Input.text.begin());
	}
	else if (Input.button == 3) {
		while (Input.text.size() > 4)Input.text.erase(Input.text.begin());
	}
}
void MORE_BUTTONS_ANDGAMESET::BackInputString(SDL_Renderer* rend) {
	if (!Input.text.empty()) {
		Input.text.erase(Input.text.begin() + Input.text.size() - 1);
		for (int i = 0; i < buttonmsg.size(); ++i) {
			if (buttonmsg[i].message.funcstate == Input.button) {
				buttonmsg[i].message.mbs[Input.mbsvalue].text_str = Input.text;
				if (!buttonmsg[i].message.mbs[Input.mbsvalue].text_str.empty()) {
					SDL_Texture* text = nullptr;
					while (!text) SetTTFTexture(rend, sets.returnfont_O5(), &text, buttonmsg[i].message.mbs[Input.mbsvalue].text_str, { 0,0,0,255 });
					buttonmsg[i].message.mbs[Input.mbsvalue].text = text;
					buttonmsg[i].message.mbs[Input.mbsvalue].option = stoi(buttonmsg[i].message.mbs[Input.mbsvalue].text_str);
				}
				else {
					if (buttonmsg[i].message.funcstate == 2) {
						SDL_Texture* text = nullptr;
						while (!text) SetTTFTexture(rend, sets.returnfont_O5(), &text, u8"种子号", { 0,0,0,255 });
						buttonmsg[i].message.mbs[Input.mbsvalue].text = text;
						buttonmsg[i].message.mbs[Input.mbsvalue].option = -1;
					}
					else if (buttonmsg[i].message.funcstate == 3) {
						SDL_Texture* text = nullptr;
						while (!text) SetTTFTexture(rend, sets.returnfont_O5(), &text, (string)(Input.mbsvalue == 0 ? u8"长" : u8"宽"), { 0,0,0,255 });
						buttonmsg[i].message.mbs[Input.mbsvalue].text = text;
						buttonmsg[i].message.mbs[Input.mbsvalue].option = -1;
					}
				}
			}
		}
	}
}
void MORE_BUTTONS_ANDGAMESET::EnterString(SDL_Renderer* rend) {
	if (Input.text.empty())return;
	for (int i = 0; i < buttonmsg.size(); ++i) {
		if (buttonmsg[i].message.funcstate == Input.button) {
			buttonmsg[i].message.mbs[Input.mbsvalue].text_str = Input.text;
			SDL_Texture* text = nullptr;
			while (!text) SetTTFTexture(rend, sets.returnfont_O5(), &text, buttonmsg[i].message.mbs[Input.mbsvalue].text_str, { 0,0,0,255 });
			buttonmsg[i].message.mbs[Input.mbsvalue].text = text;
			buttonmsg[i].message.mbs[Input.mbsvalue].option = stoi(buttonmsg[i].message.mbs[Input.mbsvalue].text_str);
			if (Input.button == 3 && buttonmsg[i].message.mbs[0].option > 0 && buttonmsg[i].message.mbs[1].option > 0)chargeInputMapSize = true;
		}
	}
}

bool MORE_BUTTONS_ANDGAMESET::IsSlidingbar_move() {
	if (slid.mouse_move || drawmaps.slid.mouse_move || drawmaps.record.slid.mouse_move || drawmaps.mapcontroller.slid.mouse_move)return true;
	return false;
}

int MORE_BUTTONS_ANDGAMESET::TestRecordClickopen() {
	return drawmaps.record.clickopen;
}
bool MORE_BUTTONS_ANDGAMESET::TestMapsEdtopen() {
	return drawmaps.mapcontroller.open;
}
bool MORE_BUTTONS_ANDGAMESET::TestMapsEdtClickopen() {
	if (drawmaps.mapcontroller.cusclickopen != -1 || drawmaps.mapcontroller.mapclickopen != -1)return true;
	else return false;
}

void MORE_BUTTONS_ANDGAMESET::ClearReviseFunckind() {
	Revise.funcname = "";
}
void MORE_BUTTONS_ANDGAMESET::ClearMsg() {
	slid.keep = false;
	slid.mouse_move = false;
	slid.print_y = 0;
	slid.slidingbar.clearmsg();
	pac.DDraw = {};
	pac.rbp = {};
	pac.rect = {};
	pac.DrawOrder = { {1},{2} };
	pac.players = 2;
	pac.value = {};
	Revise.DrawHead = {};
	Revise.funcname = {};
	Revise.Tail_y = 0;
	Input.text = {};
	Input.button = -1;
	Input.mbsvalue = -1;
}
void MORE_BUTTONS_ANDGAMESET::DestoryButtonsRes() {
	for (int i = 0; i < buttonmsg.size(); ++i) {
		if (buttonmsg[i].text)SDL_DestroyTexture(buttonmsg[i].text);
		for (int j = 0; j < buttonmsg[i].text_other.size(); ++j)
			for (int k = 0; k < buttonmsg[i].text_other[j].size(); ++k)
				if (buttonmsg[i].text_other[j][k])SDL_DestroyTexture(buttonmsg[i].text_other[j][k]);
		for (int j = 0; j < buttonmsg[i].text_option.size(); ++j)
			if (buttonmsg[i].text_option[j])SDL_DestroyTexture(buttonmsg[i].text_option[j]);
		for (int j = 0; j < buttonmsg[i].message.mbs.size(); ++j)
			if (buttonmsg[i].message.mbs[j].text)SDL_DestroyTexture(buttonmsg[i].message.mbs[j].text);
	}
	buttonmsg.clear();
	for (int i = 0; i < pac.playersname.size(); ++i) {
		if (pac.names[i])SDL_DestroyTexture(pac.names[i]);
		if (pac.nums[i])SDL_DestroyTexture(pac.nums[i]);
	}
}
void MORE_BUTTONS_ANDGAMESET::DestoryMapsRes() {
	for (int i = 0; i < drawmaps.maps.size(); ++i) for (int j = 0; j < drawmaps.maps[i].texts.size(); ++j)
		if (drawmaps.maps[i].texts[j])SDL_DestroyTexture(drawmaps.maps[i].texts[j]);
	drawmaps.maps.clear();
	for (int i = 0; i < drawmaps.cusmaps.size(); ++i) for (int j = 0; j < drawmaps.cusmaps[i].texts.size(); ++j)
		if (drawmaps.cusmaps[i].texts[j])SDL_DestroyTexture(drawmaps.cusmaps[i].texts[j]);
	drawmaps.cusmaps.clear();
	for (int i = 0; i < drawmaps.record.records.size(); ++i) {
		for (int j = 0; j < drawmaps.record.records[i].texts.size(); ++j)
			if (drawmaps.record.records[i].texts[j])SDL_DestroyTexture(drawmaps.record.records[i].texts[j]);
		for (int j = 0; j < drawmaps.record.records[i].front.size(); ++j)
			if (drawmaps.record.records[i].front[j])SDL_DestroyTexture(drawmaps.record.records[i].front[j]);
	}
	drawmaps.record.records.clear();
	for (int i = 0; i < 6; ++i)
		if (drawmaps.UnitMasks[i])SDL_DestroyTexture(drawmaps.UnitMasks[i]);
	drawmaps.names = {};
	drawmaps.getFileNames.Clearmsg();
	drawmaps.slid.keep = false;
	drawmaps.slid.mouse_move = false;
	drawmaps.slid.print_y = 0;
	drawmaps.slid.slidingbar.clearmsg();
	drawmaps.record.clickopen = -1;
	drawmaps.record.slid.keep = false;
	drawmaps.record.slid.mouse_move = false;
	drawmaps.record.slid.slidingbar.clearmsg();
	drawmaps.mapcontroller = {};
}




void GAMESETTINGS::SetTests(SDL_Renderer* rend) {
	vector<string>strs = { u8"关卡",u8"自制关卡",u8"遭遇战",u8"人机对战",u8"读档",u8"联机模式",u8"地图编辑器",u8"记录" };
	for (int i = 0; i < strs.size(); ++i) {
		if (strs[i].empty())continue;
		SDL_Texture* text = nullptr;
		while (!text) SetTTFTexture(rend, sets.returnfont_O3(), &text, strs[i]);
		texts.emplace_back(text);
	}
}
void GAMESETTINGS::SetButtons(SDL_Renderer* rend, TTF_Font* font) {
	vector<vector<vector<string>>>strs;
	strs = { {{u8"模式介绍"},{u8"游玩自制的地图",u8"经营自己的王国，自30回合起将会有不断的敌人来进攻",
			u8"自己或与AI队友一起与AI玩家进行对战",u8"读取你曾经未进行完保存的游戏",u8"召唤兄弟一起玩",
			u8"进行自定义地图编辑与玩家阵营设置，完成后可保存为不同模式地图（可在内置/自定义地图项选择进入）"},{}},

			{{u8"地图生成模式"},{u8"地图将随机生成",u8"地图将根据种子生成",u8"将使用选定的内置/自定义地图  地图尺寸设置功能禁用"},{u8"随机",u8"种子",u8"内置地图"}},

			{{u8"地图尺寸"},{u8"设置地图大小尺寸：",u8"40*40",u8"60*60",u8"80*80",u8"100*100",u8"--*--"},{u8"小",u8"中",u8"大",u8"超大",u8"自定义"}},

			{{u8"难度等级"},{u8"选取数字越大，三十回合后的进攻程度越高（每个阶段提前 10*难度等级 回合）"},{u8"1",u8"2",u8"3"}},

			{{u8"战争迷雾"},{u8"游戏全局无迷雾遮挡，可完整观察全图地形与敌方形势",u8"可完整观察全图地形，但仅在己方单位附近区块可观察到敌方单位",
			u8"仅己方单位探索区块可显示地图地形，仅己方单位附近区块可观察到敌方单位"},{u8"无",u8"轻度",u8"完全"}},

			{{ u8"玩家出生点" },{u8"开局位置随机，但半径6区块的方形范围内不会与其它玩家重合",u8"按地图内设出生点开局"}, {u8"随机",u8"固定"}},

			{{ u8"玩家与阵营" },{}, {}} ,

			{ { u8"胜利条件" },{}, {u8"主城升至10级",u8"建筑数量突破60",u8"平民数量突破300",u8"坚持200回合"}},

			{ { u8"胜利条件" },{}, {u8"摧毁所有敌对方主城",u8"摧毁敌对方所有建筑",u8"消灭敌对方所有单位"}},

			{ {u8"开始"},{},{}} };
	for (int i = 0; i < strs.size(); ++i) {
		vector<string>str = {};
		if (i == 0) str = { "关卡","自制关卡","遭遇战","人机对战","读档","联机模式","地图编辑器" };
		else if (i == 1)str = { "遭遇战","人机对战" };
		else if (i == 2)str = { "遭遇战","人机对战","地图编辑器" };
		else if (i == 3)str = { "遭遇战" };
		else if (i == 4)str = { "遭遇战","人机对战" };
		else if (i == 5)str = { "遭遇战","人机对战" };
		else if (i == 6)str = { "人机对战" };
		else if (i == 7)str = { "遭遇战" };
		else if (i == 8)str = { "人机对战" };
		else if (i == 9)str = { "关卡","自制关卡","遭遇战","人机对战","读档","联机模式","地图编辑器" };
		bmsg_gameset bm = { strs[i],i + 1,str };
		buttons.setbutton(rend, sets.returnfont_O3(), sets.returnfont_O4(), sets.returnfont_O5(), 17 * OSIZE / 6, bm);
	}
}

bool GAMESETTINGS::equalRBPandRect(RBP rbp, SDL_Rect rect) {
	if (rbp.x > rect.x && rbp.y > rect.y && rbp.x < rect.x + rect.w && rbp.y < rect.y + rect.h)return true;
	return false;
}
void GAMESETTINGS::set_settings(SDL_Renderer* rend) {
	gameset_rect = { (scx - 9 * OSIZE) / 2 ,(scy - 7 * OSIZE) / 2 ,9 * OSIZE,7 * OSIZE };
	SetTests(rend);
	SetButtons(rend, sets.returnfont_O4());
	background = IMG_LoadTexture(rend, "MenuPhotoRes/FunctionPrintBackground.png");
	buttons.SetButtonsSettings(rend, { gameset_rect.x + 5 * OSIZE / 3 + 2 + 2,gameset_rect.y + 5 + 2,0 }, kind);
}

void GAMESETTINGS::printSettings(SDL_Renderer* rend) {
	Drawpng(rend, background, gameset_rect);
	SDL_Rect rect = { gameset_rect.x,gameset_rect.y,5 * OSIZE / 3,OSIZE };
	if (!buttons.TestMapsEdtopen()) {
		for (int i = 0; i < 7; ++i) {
			if (i == 0) {
				if (kind == "关卡" || kind == "自制关卡")Drawpng(rend, img_more_button[4], rect);
				else Drawpng(rend, img_more_button[3], rect);
			}
			else if (i == 1) {
				if (sets.returnGameLocks().GameModLocks[1]) {
					if (kind == "遭遇战")Drawpng(rend, img_more_button[4], rect);
					else Drawpng(rend, img_more_button[3], rect);
				}
				else Drawpng(rend, img_more_button[5], rect);
			}
			else if (i == 2) {
				if (sets.returnGameLocks().GameModLocks[2]) {
					if (kind == "人机对战")Drawpng(rend, img_more_button[4], rect);
					else Drawpng(rend, img_more_button[3], rect);
				}
				else Drawpng(rend, img_more_button[5], rect);
			}
			else if (i == 3) {
				if (sets.returnGameLocks().GameModLocks[3]) {
					if (kind == "读档")Drawpng(rend, img_more_button[4], rect);
					else Drawpng(rend, img_more_button[3], rect);
				}
				else Drawpng(rend, img_more_button[5], rect);
			}
			else if (i == 4) Drawpng(rend, img_more_button[5], rect);
			else if (i == 5) {
				if (sets.returnGameLocks().GameModLocks[4]) {
					if (kind == "地图编辑器")Drawpng(rend, img_more_button[4], rect);
					else Drawpng(rend, img_more_button[3], rect);
				}
				else Drawpng(rend, img_more_button[5], rect);
			}
			else if (i == 6) {
				if (kind == "记录")Drawpng(rend, img_more_button[4], rect);
				else Drawpng(rend, img_more_button[3], rect);
			}
			if (i == 0) {
				if (kind != "自制关卡")Drawprint_Quick(rend, texts[i], rect);
				else Drawprint_Quick(rend, texts[i + 1], rect);
				SDL_Rect rec = rect;
				rec.x += rec.w - OSIZE / 3;
				rec.w = rec.h = OSIZE / 3;
				if (sets.returnGameLocks().GameModLocks[0]) {
					if (changemod) Drawpng(rend, FuncsButton[13], rec);
					else Drawpng(rend, FuncsButton[12], rec);
				}
				else Drawpng(rend, FuncsButton[14], rec);
			}
			else Drawprint_Quick(rend, texts[i + 1], rect);
			rect.y += OSIZE;
		}
	}
	Drawline(rend, 5, { gameset_rect.x + 5 * OSIZE / 3,gameset_rect.y + 2,0 },
		{ gameset_rect.x + 5 * OSIZE / 3,gameset_rect.y + gameset_rect.h - 4,0 }, { 100,100,100,255 });
	if (buttons.TestRecordClickopen() == -1 && !buttons.TestMapsEdtClickopen()) Drawline(rend, 5, { gameset_rect.x + 5 * OSIZE + 3 * OSIZE / 4,gameset_rect.y + 2,0 },
		{ gameset_rect.x + 5 * OSIZE + 3 * OSIZE / 4,gameset_rect.y + gameset_rect.h - 4,0 }, { 100,100,100,255 });
	if (!buttons.TestMapsEdtopen())buttons.printbuttons(rend, sets.returnfont_O4(), kind, { gameset_rect.x + 5 * OSIZE / 3,gameset_rect.y,0 });
	else buttons.printmapedt(rend);
}

void GAMESETTINGS::TestClickRBP(SDL_Renderer* rend, RBP rbp, int wheel) {
	if (wheel)buttons.SlidWheel(rend, rbp, wheel);
	if (equalRBPandRect(rbp, gameset_rect)) {
		if (rbp.x <= gameset_rect.x + 5 * OSIZE / 3 && rbp.num == 1 && !buttons.TestMapsEdtopen()) {
			string str = kind;
			if (rbp.y > gameset_rect.y && rbp.y <= gameset_rect.y + OSIZE) {
				if (kind != "关卡" && kind != "自制关卡") kind = "关卡";
				else {
					if (equalRBPandRect(rbp, { gameset_rect.x + 4 * OSIZE / 3,gameset_rect.y,OSIZE / 3,OSIZE / 3 })) {
						if (sets.returnGameLocks().GameModLocks[0]) {
							if (kind == "关卡")kind = "自制关卡";
							else kind = "关卡";
						}
						else {
							musicer.playsound(26); 
							sets.hintbar.set(rend, "通关关卡4后解锁");
						}
					}
				}
				buttons.InitAllButton(rend);
			}
			else if (rbp.y > gameset_rect.y + OSIZE && rbp.y <= gameset_rect.y + 2 * OSIZE && kind != "遭遇战") {
				if (sets.returnGameLocks().GameModLocks[1]) {
					kind = "遭遇战";
					buttons.InitAllButton(rend);
				}
				else {
					musicer.playsound(26);
					sets.hintbar.set(rend, "通关关卡4后解锁");
				}
			}
			else if (rbp.y > gameset_rect.y + 2 * OSIZE && rbp.y <= gameset_rect.y + 3 * OSIZE && kind != "人机对战") {
				if (sets.returnGameLocks().GameModLocks[2]) {
					kind = "人机对战";
					buttons.InitAllButton(rend);
				}
				else {
					musicer.playsound(26);
					sets.hintbar.set(rend, "通关关卡4后解锁");
				}
			}
			else if (rbp.y > gameset_rect.y + 3 * OSIZE && rbp.y <= gameset_rect.y + 4 * OSIZE && kind != "读档") {
				if (sets.returnGameLocks().GameModLocks[3]) {
					kind = "读档";
					buttons.InitAllButton(rend);
				}
				else {
					musicer.playsound(26);
					sets.hintbar.set(rend, "通关关卡4后解锁");
				}
			}
			else if (rbp.y > gameset_rect.y + 4 * OSIZE && rbp.y <= gameset_rect.y + 5 * OSIZE) { 
				musicer.playsound(26);
				if (!sets.returnGameLocks().GameModLocks[0]) sets.hintbar.set(rend, "通关关卡4后解锁");
				else sets.hintbar.set(rend, "未完工，敬请期待");
			}
			else if (rbp.y > gameset_rect.y + 5 * OSIZE && rbp.y <= gameset_rect.y + 6 * OSIZE && kind != "地图编辑器") {
				if (sets.returnGameLocks().GameModLocks[4]) {
					kind = "地图编辑器";
					buttons.InitAllButton(rend);
				}
				else {
					musicer.playsound(26);
					sets.hintbar.set(rend, "通关关卡4后解锁");
				}
			}
			else if (rbp.y > gameset_rect.y + 6 * OSIZE && rbp.y <= gameset_rect.y + 7 * OSIZE) kind = "记录";
			if (str != kind) musicer.playsound(2);
		}
		else buttons.TestButtons(rend, kind, rbp, input, rbp.num);
		if (equalRBPandRect(rbp, { gameset_rect.x + 4 * OSIZE / 3,gameset_rect.y,OSIZE / 3,OSIZE / 3 }))changemod = true;
		else changemod = false;
	}
	else {
		if (rbp.num == 1) {
			setPrintState(false);
			buttons.InitAllButton(rend);
			buttons.ClearReviseFunckind();
			buttons.DestoryMapsRes();
		}
		else {
			if (buttons.IsSlidingbar_move())buttons.TestButtons(rend, kind, rbp, input, rbp.num);
		}
	}
}
//设置菜单唤醒和输出唤醒状态
void GAMESETTINGS::setPrintState(bool state) {
	print = state;
	if (!print)kind = "关卡";
}
bool GAMESETTINGS::returnPrintState() {
	return print;
}
//检测输入状态
void GAMESETTINGS::setInputState(bool state) {
	input = state;
	SDL_FlushEvent(SDL_TEXTEDITING);
	SDL_FlushEvent(SDL_TEXTINPUT);
}
bool GAMESETTINGS::returnInputState() {
	return input;
}
//初始化游戏模式选项界面
void GAMESETTINGS::ClearGameSettings(SDL_Renderer* rend) {
	buttons.InitAllButton(rend);
	setPrintState(false);
	buttons.DestoryMapsRes();
	buttons.DestoryMapsRes();
	input = false;
	buttons.ClearMsg();
}

void GAMESETTINGS::inputstring(string str) {
	buttons.SetInputString(str);
}
void GAMESETTINGS::backstring(SDL_Renderer* rend) {
	buttons.BackInputString(rend);
}
void GAMESETTINGS::enterstring(SDL_Renderer* rend) {
	buttons.EnterString(rend);
}

void GAMESETTINGS::DestorySettingsRes() {
	if (background)SDL_DestroyTexture(background);
	for (int i = 0; i < texts.size(); ++i) {
		if (texts[i])SDL_DestroyTexture(texts[i]);
	}
	buttons.DestoryButtonsRes();
	buttons.DestoryMapsRes();
}
