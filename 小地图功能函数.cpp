#pragma once
#include"全局链接器.h"


MINI_Map::MINI_Map(SDL_Renderer* rend) {
	if (sets.returnMapmsg().MAPSIZEX != sets.returnMapmsg().MAPSIZEY)
		littleMapN = (sets.returnMapmsg().MAPSIZEX > sets.returnMapmsg().MAPSIZEY ? 2.5 / sets.returnMapmsg().MAPSIZEX : 2.5 / sets.returnMapmsg().MAPSIZEY);
	else littleMapN = 2.5 / sets.returnMapmsg().MAPSIZEX;
	LCMN = littleMapN;
	nowMLSmax = ((sets.returnMapmsg().MAPSIZEX > sets.returnMapmsg().MAPSIZEY) ? sets.returnMapmsg().MAPSIZEX : sets.returnMapmsg().MAPSIZEY);
	LMSXN = sets.returnMapmsg().MAPSIZEX;
	LMSYN = sets.returnMapmsg().MAPSIZEY;
	slidingbar.setBKWinmsg({ 3 * OSIZE - OSIZE / 4, OSIZE / 4 * 3,0 }, OSIZE / 4, OSIZE / 4, { 255,255,255,255 });
	slidingbar.setLWinmsg({ 3 * OSIZE - OSIZE / 4, 2 * OSIZE - OSIZE / 4 * 2,0 }, OSIZE / 4, OSIZE / 4, { 0,0,0,255 });
	slidingbar.sethave();
	QueryPerformanceFrequency(&lF);
	QueryPerformanceCounter(&lstartCount);
	{
		CPXN = -(sets.returnMapmsg().XD - 3 * OSIZE + (sets.returnMapmsg().CPX - 3) * SIZE) / SIZE + sets.returnMapmsg().num_w / 2 - 1;
		CPYN = -(sets.returnMapmsg().YD + (sets.returnMapmsg().CPY) * SIZE) / SIZE + sets.returnMapmsg().num_t / 2 - 1;
	}
	{
		FuncButtons[0] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/LookLockButton.png");
		FuncButtons[1] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/LookLockButtonDown.png");
		FuncButtons[2] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/MapSizeChangeButton.png");
		FuncButtons[3] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/MapSizeChangeLittleButton.png");
		FuncButtons[4] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/MapSizeChangeLittleButtonDown.png");
		FuncButtons[5] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/BackHomeButton.png");
		FuncButtons[6] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/LookChangeButton.png");
		FuncButtons[7] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/LookChangeButtonDown.png");
		FuncButtons[8] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/WarningButton.png");
		FuncButtons[9] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/WarningButtonDown.png");
		FuncButtons[10] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/OpenMapButton.png");
		FuncButtons[11] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/CloseMapButton.png");
		FuncButtons[12] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/FuncBK.png");
		FuncButtons[13] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/DrawMod_Team.png");
		FuncButtons[14] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/DrawMod_Self.png");

		UnitMasks[0] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/UnitMasks/SelfMask_building.png");
		UnitMasks[1] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/UnitMasks/SelfMask_army.png");
		UnitMasks[2] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/UnitMasks/FriendMask_building.png");
		UnitMasks[3] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/UnitMasks/FriendMask_army.png");
		UnitMasks[4] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/UnitMasks/EnemyMask_building.png");
		UnitMasks[5] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/UnitMasks/EnemyMask_army.png");
	}
}
void MINI_Map::Set_minimap_msg(SDL_Renderer* rend) {
	if (sets.returnMapmsg().MAPSIZEX != sets.returnMapmsg().MAPSIZEY)
		littleMapN = (sets.returnMapmsg().MAPSIZEX > sets.returnMapmsg().MAPSIZEY ?
			(2.5 * OSIZE) / (sets.returnMapmsg().MAPSIZEX * SIZE) : (2.5 * OSIZE) / (sets.returnMapmsg().MAPSIZEY * SIZE));
	else littleMapN = (2.5 * OSIZE) / (sets.returnMapmsg().MAPSIZEX * SIZE);
	nowMLSmax = ((sets.returnMapmsg().MAPSIZEX > sets.returnMapmsg().MAPSIZEY) ? sets.returnMapmsg().MAPSIZEX : sets.returnMapmsg().MAPSIZEY);
	LMSXN = sets.returnMapmsg().MAPSIZEX;
	LMSYN = sets.returnMapmsg().MAPSIZEY;
	slidingbar.setBKWinmsg({ 3 * OSIZE - OSIZE / 4, OSIZE / 4 * 3,0 }, OSIZE / 4, OSIZE, { 255,255,255,255 });
	slidingbar.setLWinmsg({ 3 * OSIZE - OSIZE / 4, 2 * OSIZE - OSIZE / 4 * 2 ,0 }, OSIZE / 4, OSIZE / 4, { 0,0,0,255 });
	slidingbar.sethave();
	QueryPerformanceFrequency(&lF);
	QueryPerformanceCounter(&lstartCount);
	{
		CPXN = -(sets.returnMapmsg().XD - 3 * OSIZE + (sets.returnMapmsg().CPX) * SIZE) / SIZE + sets.returnMapmsg().NW / 2 - 1;
		CPYN = -(sets.returnMapmsg().YD + (sets.returnMapmsg().CPY) * SIZE) / SIZE + sets.returnMapmsg().NT / 2 - 1;
	}
	if (!FuncButtons[0]) {
		FuncButtons[0] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/LookLockButton.png");
		FuncButtons[1] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/LookLockButtonDown.png");
		FuncButtons[2] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/MapSizeChangeButton.png");
		FuncButtons[3] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/MapSizeChangeLittleButton.png");
		FuncButtons[4] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/MapSizeChangeLittleButtonDown.png");
		FuncButtons[5] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/BackHomeButton.png");
		FuncButtons[6] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/LookChangeButton.png");
		FuncButtons[7] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/LookChangeButtonDown.png");
		FuncButtons[8] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/WarningButton.png");
		FuncButtons[9] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/WarningButtonDown.png");
		FuncButtons[10] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/OpenMapButton.png");
		FuncButtons[11] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/CloseMapButton.png");
		FuncButtons[12] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/FuncBK.png");
		FuncButtons[13] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/DrawMod_Team.png");
		FuncButtons[14] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/DrawMod_Self.png");

		UnitMasks[0] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/UnitMasks/SelfMask_building.png");
		UnitMasks[1] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/UnitMasks/SelfMask_army.png");
		UnitMasks[2] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/UnitMasks/FriendMask_building.png");
		UnitMasks[3] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/UnitMasks/FriendMask_army.png");
		UnitMasks[4] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/UnitMasks/EnemyMask_building.png");
		UnitMasks[5] = IMG_LoadTexture(rend, "MenuPhotoRes/MiniMapNeeds/UnitMasks/EnemyMask_army.png");
	}
}
//绘制小地图
//小地图侧标按键功能实现
void MINI_Map::functionOfLMap(RBP rbp, int num) {
	if (num == 2) {//小地图视野转到主城
		if (sets.returnMapmsg().主城坐标.num == -1) {
			CPXN = sets.returnMapmsg().出生坐标.x;
			CPYN = sets.returnMapmsg().出生坐标.y;
		}
		else {
			CPXN = sets.returnMapmsg().主城坐标.x;
			CPYN = sets.returnMapmsg().主城坐标.y;
		}
		LCPX = (CPXN >= sets.returnMapmsg().MAPSIZEX - LMSXN / 2) ? (LMSXN - sets.returnMapmsg().MAPSIZEX) : (CPXN <= LMSXN / 2 - 1) ? 0 : (LMSXN / 2 - 1 - CPXN);
		LCPY = (CPYN >= sets.returnMapmsg().MAPSIZEY - LMSYN / 2) ? (LMSYN - sets.returnMapmsg().MAPSIZEY) : (CPYN <= LMSYN / 2 - 1) ? 0 : (LMSYN / 2 - 1 - CPYN);
		LXD = 0;
		LYD = 0;
		return;
	}
	else if (num == 3) {//点击小地图界面实现大地图视角切换
		if (rbp.x >= 0 && rbp.x < 3 * OSIZE - OSIZE / 4 && rbp.y >= 0 && rbp.y <= 2.5 * OSIZE && !IsLookingallofMap) {
			if (nowMLSmax < ((sets.returnMapmsg().MAPSIZEX > sets.returnMapmsg().MAPSIZEY) ? sets.returnMapmsg().MAPSIZEX : sets.returnMapmsg().MAPSIZEY)) {
				转换坐标.x = rbp.x / largelittleMapN_draw / SIZE - (LXD + LCPX * SIZE) / SIZE;
				转换坐标.y = rbp.y / largelittleMapN_draw / SIZE - (LYD + LCPY * SIZE) / SIZE;
			}
			else {
				if (rbp.x < OSIZE / 4 || rbp.x > 3 * OSIZE - OSIZE / 4 || rbp.y > 2.5 * OSIZE)return;
				转换坐标.x = (rbp.x - OSIZE / 4) / littleMapN / SIZE;
				转换坐标.y = rbp.y / littleMapN / SIZE;
			}
			int cpx = (转换坐标.x >= sets.returnMapmsg().MAPSIZEX - (sets.returnMapmsg().NW) / 2) ? (sets.returnMapmsg().NW - sets.returnMapmsg().MAPSIZEX) : (转换坐标.x <= (sets.returnMapmsg().NW) / 2 - 1) ? 0 : (sets.returnMapmsg().NW / 2 - 1 - 转换坐标.x);
			int cpy = (转换坐标.y >= sets.returnMapmsg().MAPSIZEY - sets.returnMapmsg().NT / 2) ? (sets.returnMapmsg().NT - sets.returnMapmsg().MAPSIZEY) : (转换坐标.y <= sets.returnMapmsg().NT / 2 - 1) ? 0 : (sets.returnMapmsg().NT / 2 - 1 - 转换坐标.y);
			sets.setCPRBP({ cpx,cpy,0 });
			sets.setDRBP({ 3 * OSIZE ,0,0 });
			sets.setNRBP({});
		}
		else if (rbp.x > 3 * OSIZE && rbp.x < 3 * OSIZE + sets.returnMapmsg().MAPSIZEX * SIZE * LCMN && IsLookingallofMap) {
			转换坐标.x = (rbp.x - 3 * OSIZE) / LCMN / SIZE;
			转换坐标.y = rbp.y / LCMN / SIZE;
			int cpx = (转换坐标.x >= sets.returnMapmsg().MAPSIZEX - (sets.returnMapmsg().NW) / 2) ? (sets.returnMapmsg().NW - sets.returnMapmsg().MAPSIZEX) : (转换坐标.x <= (sets.returnMapmsg().NW) / 2 - 1) ? 0 : (sets.returnMapmsg().NW / 2 - 1 - 转换坐标.x);
			int cpy = (转换坐标.y >= sets.returnMapmsg().MAPSIZEY - sets.returnMapmsg().NT / 2) ? (sets.returnMapmsg().NT - sets.returnMapmsg().MAPSIZEY) : (转换坐标.y <= sets.returnMapmsg().NT / 2 - 1) ? 0 : (sets.returnMapmsg().NT / 2 - 1 - 转换坐标.y);
			sets.setCPRBP({ cpx,cpy,0 });
			sets.setDRBP({ 3 * OSIZE ,0,0 });
			sets.setNRBP({});
			IsLookingallofMap = false;
			functionOfLMap(rbp, 5);
		}
		return;
	}
	else if (num == 4) {
		LCMN = (double)sets.returnMapmsg().NT / ((sets.returnMapmsg().MAPSIZEX > sets.returnMapmsg().MAPSIZEY) ? sets.returnMapmsg().MAPSIZEX : sets.returnMapmsg().MAPSIZEY);
		return;
	}
	else if (num == 5) {
		if (nowMLSmax == ((sets.returnMapmsg().MAPSIZEX > sets.returnMapmsg().MAPSIZEY) ? sets.returnMapmsg().MAPSIZEX : sets.returnMapmsg().MAPSIZEY))LCMN = 2.5 / nowMLSmax;
		else LCMN = (2.75 * OSIZE) / (nowMLSmax * SIZE);
		return;
	}
}
//绘制警示效果
void MINI_Map::printWarningOfLMap(int num, SDL_Renderer* rend) {
	if (warningMsg && warningnum <= 10) {
		if (lib) {
			if (num == 1) { Drawrect_change(rend, 2, OSIZE / 4, 0, 3 * OSIZE - OSIZE / 2, 2 * OSIZE + OSIZE / 2, { 255,0,0,255 }); }//小地图
			else if (num == 2) { Drawrect_change(rend, 2, 0, 0, 3 * OSIZE - OSIZE / 4, 2 * OSIZE + OSIZE / 2, { 255,0,0,255 }); }//放大的小地图
			else if (num == 3) { Drawrect_change(rend, 2, 3 * OSIZE, 0, sets.returnMapmsg().NT * SIZE, sets.returnMapmsg().NT * SIZE, { 255,0,0,255 }); }//展开的地图
		}
		QueryPerformanceCounter(&lendCount);
		if ((lendCount.QuadPart - lstartCount.QuadPart) * 1000 / lF.QuadPart >= 300) {
			lstartCount = lendCount;
			lib = !lib;
			warningnum++;
		}
	}
	else lib = false;
}
//绘制小地图
void MINI_Map::printLMap(vector<vector<MAP>>& m, SDL_Renderer* rend, vector<vector<RBP>>rivers) {
	Drawline(rend, 3 * OSIZE, { 15 * OSIZE / 10,0 }, { 15 * OSIZE / 10,25 * OSIZE / 10 }, { 0,0,0,255 });
	if (IsLookingallofMap) {
		Drawrect_change(rend, sets.returnMapmsg().NT * SIZE / 2, 3 * OSIZE, 0, (sets.returnMapmsg().NW) * SIZE + 3 * OSIZE, sets.returnMapmsg().NT * SIZE, { 0,0,0,255 });
		int cnt = 0;
		for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
			for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
				MAPLOCK_GUARD;
				if (!m[i][j].map_num)continue;
				if (sets.returnGamemsg().WarFog == 3 && !m[i][j].vised)continue;
				SDL_Rect rect = { j * SIZE * LCMN + 3 * OSIZE, i * SIZE * LCMN, SIZE * LCMN + 1, SIZE * LCMN + 1 };
				if (m[i][j].map_num == 4) Drawpng(rend, img_map[0], rect);
				else if (m[i][j].map_num == 3) {
					if (m[i][j].mapmsg.D_Mountain) Drawpng(rend, img_Mountain[8], rect);
					else if (m[i][j].mapmsg.mountainkind != 0) {
						Drawpng(rend, img_map[0], rect);
						Drawpng(rend, img_Mountain[m[i][j].mapmsg.mountainkind - 1], rect);
					}
					else Drawpng(rend, img_map[m[i][j].map_num - 1], rect);
				}
				else Drawpng(rend, img_map[m[i][j].map_num - 1], rect);
				if (m[i][j].mapmsg.printriver) for (int n : m[i][j].mapmsg.riverps)
					Drawpng(rend, img_Rivers[n], rect);
				if (m[i][j].mapmsg.printbridge) for (int n : m[i][j].mapmsg.bridgeps)
					Drawpng(rend, img_Bridge[n], rect);
				if (Drawmod == 1) {
					if (m[i][j].fri == sets.returnSelfmask()) {
						if (m[i][j].build_num != 0)
							Drawpng(rend, UnitMasks[0], rect);
						else if (m[i][j].army_num != 0)
							Drawpng(rend, UnitMasks[1], rect);
					}
					else if (sets.testCampTrue(sets.returnSelfmask(), m[i][j].fri)) {
						if (m[i][j].build_num != 0)
							Drawpng(rend, UnitMasks[2], rect);
						else if (m[i][j].army_num != 0)
							Drawpng(rend, UnitMasks[3], rect);
					}
					else if (m[i][j].fri) {
						if (sets.returnGamemsg().WarFog == 1 || sets.returnGamemsg().WarFog > 1 && m[i][j].visit) {
							cnt = 1;
							if (looked) {
								musicer.playsound(12);
								sets.chatbar.PushChar("发现敌方单位", 1, 0, { j,i,0 });
								looked = false;
								warningnum = 0;
							}
							if (m[i][j].build_num != 0)
								Drawpng(rend, UnitMasks[4], rect);
							else if (m[i][j].army_num != 0)
								Drawpng(rend, UnitMasks[5], rect);
						}
					}
				}
				else if (Drawmod == 2) {
					if (m[i][j].fri) {
						if (!sets.testCampTrue(m[i][j].fri, sets.returnSelfmask())) {
							if (sets.returnGamemsg().WarFog == 1 || sets.returnGamemsg().WarFog > 1 && m[i][j].visit) {
								cnt = 1;
								if (looked) {
									musicer.playsound(12);
									sets.chatbar.PushChar("发现敌方单位", 1, 0, { j,i,0 });
									looked = false;
									warningnum = 0;
								}
								Drawrect(rend, rect, sets.returnColor(m[i][j].fri));
							}
						}
						else Drawrect(rend, rect, sets.returnColor(m[i][j].fri));
					}
				}
			}
		}
		if (cnt == 0)looked = true;
		SDL_SetRenderDrawColor(rend, 255, 255, 255, 255);
		Drawrect_change(rend, 2, -(sets.returnMapmsg().XD + (sets.returnMapmsg().CPX * SIZE) - 3 * OSIZE) * LCMN + 3 * OSIZE,
			-(sets.returnMapmsg().YD + (sets.returnMapmsg().CPY) * SIZE) * LCMN, (sets.returnMapmsg().NW) * SIZE * LCMN, sets.returnMapmsg().NT * SIZE * LCMN, { 255,255,255,255 });
		printWarningOfLMap(3, rend);
	}
	else if (nowMLSmax < ((sets.returnMapmsg().MAPSIZEX > sets.returnMapmsg().MAPSIZEY) ? sets.returnMapmsg().MAPSIZEX : sets.returnMapmsg().MAPSIZEY)) {
		int cnt = 0;
		for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
			for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
				MAPLOCK_GUARD;
				if (!m[i][j].map_num)continue;
				if ((LXD + (j + LCPX) * OSIZE) * largelittleMapN_draw <= -OSIZE || (LXD + (j + LCPX) * OSIZE) * largelittleMapN_draw >= 2.75 * OSIZE)continue;
				if ((LYD + (i + LCPY) * OSIZE) * largelittleMapN_draw <= -OSIZE || (LYD + (i + LCPY) * OSIZE) * largelittleMapN_draw >= 2.5 * OSIZE)continue;
				if (sets.returnGamemsg().WarFog == 3 && !m[i][j].vised)continue;
				SDL_Rect rect = { (LXD + (j + LCPX) * OSIZE) * largelittleMapN_draw, (LYD + (i + LCPY) * OSIZE) * largelittleMapN_draw, OSIZE * largelittleMapN_draw + 1, OSIZE * largelittleMapN_draw + 1 };
				if (m[i][j].map_num == 4) Drawpng(rend, img_map[0], rect);
				else if (m[i][j].map_num == 3) {
					if (m[i][j].mapmsg.D_Mountain) Drawpng(rend, img_Mountain[8], rect);
					else if (m[i][j].mapmsg.mountainkind != 0) {
						Drawpng(rend, img_map[0], rect);
						Drawpng(rend, img_Mountain[m[i][j].mapmsg.mountainkind - 1], rect);
					}
					else Drawpng(rend, img_map[m[i][j].map_num - 1], rect);
				}
				else Drawpng(rend, img_map[m[i][j].map_num - 1], rect);
				if (m[i][j].mapmsg.printriver) for (int n : m[i][j].mapmsg.riverps)
					Drawpng(rend, img_Rivers[n], rect);
				if (m[i][j].mapmsg.printbridge) for (int n : m[i][j].mapmsg.bridgeps)
					Drawpng(rend, img_Bridge[n], rect);
				if (Drawmod==1) {
					if (m[i][j].fri == sets.returnSelfmask()) {
						if (m[i][j].build_num != 0)
							Drawpng(rend, UnitMasks[0], rect);
						else if (m[i][j].army_num != 0)
							Drawpng(rend, UnitMasks[1], rect);
					}
					else if (sets.testCampTrue(sets.returnSelfmask(), m[i][j].fri)) {
						if (m[i][j].build_num != 0)
							Drawpng(rend, UnitMasks[2], rect);
						else if (m[i][j].army_num != 0)
							Drawpng(rend, UnitMasks[3], rect);
					}
					else if (m[i][j].fri) {
						if (sets.returnGamemsg().WarFog == 1 || sets.returnGamemsg().WarFog > 1 && m[i][j].visit) {
							cnt = 1;
							if (looked) {
								musicer.playsound(12);
								sets.chatbar.PushChar("发现敌方单位", 1, 0, { j,i,0 });
								looked = false;
								warningnum = 0;
							}
							if (m[i][j].build_num != 0)
								Drawpng(rend, UnitMasks[4], rect);
							else if (m[i][j].army_num != 0)
								Drawpng(rend, UnitMasks[5], rect);
						}
					}
				}
				else if(Drawmod == 2) {
					if (m[i][j].fri) {
						if (!sets.testCampTrue(m[i][j].fri, sets.returnSelfmask())) {
							if (sets.returnGamemsg().WarFog == 1 || sets.returnGamemsg().WarFog > 1 && m[i][j].visit) {
								cnt = 1;
								if (looked) {
									musicer.playsound(12);
									sets.chatbar.PushChar("发现敌方单位", 1, 0, { j,i,0 });
									looked = false;
									warningnum = 0;
								}
								Drawrect(rend, rect, sets.returnColor(m[i][j].fri));
							}
						}
						else Drawrect(rend, rect, sets.returnColor(m[i][j].fri));
					}
				}
			}
		}
		if (cnt == 0)looked = true;
		{
			//地图放大会导致视野方框滑到小地图外，这里记得做一下处理
			int LTx = ((LXD + LCPX * OSIZE - (sets.returnMapmsg().XD - 3 * OSIZE + (sets.returnMapmsg().CPX) * SIZE) / SIZE * OSIZE) * largelittleMapN_draw) < 0 ?
				0 : ((LXD + LCPX * OSIZE - (sets.returnMapmsg().XD - 3 * OSIZE + (sets.returnMapmsg().CPX) * SIZE) / SIZE * OSIZE) * largelittleMapN_draw) > 2.75 * OSIZE ?
				2.75 * OSIZE : ((LXD + LCPX * OSIZE - (sets.returnMapmsg().XD - 3 * OSIZE + (sets.returnMapmsg().CPX) * SIZE) / SIZE * OSIZE) * largelittleMapN_draw),
				LTy = ((LYD + LCPY * OSIZE - (sets.returnMapmsg().YD + (sets.returnMapmsg().CPY) * SIZE) / SIZE * OSIZE) * largelittleMapN_draw) < 0 ? 0 :
				((LYD + LCPY * OSIZE - (sets.returnMapmsg().YD + (sets.returnMapmsg().CPY) * SIZE) / SIZE * OSIZE) * largelittleMapN_draw) > 2.5 * OSIZE ?
				2.5 * OSIZE : ((LYD + LCPY * OSIZE - (sets.returnMapmsg().YD + (sets.returnMapmsg().CPY) * SIZE) / SIZE * OSIZE) * largelittleMapN_draw),
				RDx = ((LXD + LCPX * OSIZE - (sets.returnMapmsg().XD - 3 * OSIZE + (sets.returnMapmsg().CPX - sets.returnMapmsg().NW) * SIZE) / SIZE * OSIZE) * largelittleMapN_draw) < 0 ?
				0 : ((LXD + LCPX * OSIZE - (sets.returnMapmsg().XD - 3 * OSIZE + (sets.returnMapmsg().CPX - sets.returnMapmsg().NW) * SIZE) / SIZE * OSIZE) * largelittleMapN_draw) > 2.75 * OSIZE ?
				2.75 * OSIZE : ((LXD + LCPX * OSIZE - (sets.returnMapmsg().XD - 3 * OSIZE + (sets.returnMapmsg().CPX - sets.returnMapmsg().NW) * SIZE) / SIZE * OSIZE) * largelittleMapN_draw),
				RDy = ((LYD + LCPY * OSIZE - (sets.returnMapmsg().YD + (sets.returnMapmsg().CPY - sets.returnMapmsg().NT) * SIZE) / SIZE * OSIZE) * largelittleMapN_draw) < 0 ?
				0 : ((LYD + LCPY * OSIZE - (sets.returnMapmsg().YD + (sets.returnMapmsg().CPY - sets.returnMapmsg().NT) * SIZE) / SIZE * OSIZE) * largelittleMapN_draw) > 2.5 * OSIZE ?
				2.5 * OSIZE : ((LYD + LCPY * OSIZE - (sets.returnMapmsg().YD + (sets.returnMapmsg().CPY - sets.returnMapmsg().NT) * SIZE) / SIZE * OSIZE) * largelittleMapN_draw);
			Drawrect(rend, { LTx,LTy }, { RDx,RDy }, { 255,255,255,255 }, true);
			printWarningOfLMap(2, rend);
		}
	}
	else {
		int cnt = 0;
		for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
			for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
				MAPLOCK_GUARD;
				if (!m[i][j].map_num)continue;
				if (sets.returnGamemsg().WarFog == 3 && !m[i][j].vised)continue;
				SDL_Rect rect = { (j * SIZE) * littleMapN + OSIZE / 4, (i * SIZE) * littleMapN, SIZE * littleMapN + 1, SIZE * littleMapN + 1 };
				if (m[i][j].map_num == 4) Drawpng(rend, img_map[0], rect);
				else if (m[i][j].map_num == 3) {
					if (m[i][j].mapmsg.D_Mountain) Drawpng(rend, img_Mountain[8], rect);
					else if (m[i][j].mapmsg.mountainkind != 0) {
						Drawpng(rend, img_map[0], rect);
						Drawpng(rend, img_Mountain[m[i][j].mapmsg.mountainkind - 1], rect);
					}
					else Drawpng(rend, img_map[m[i][j].map_num - 1], rect);
				}
				else Drawpng(rend, img_map[m[i][j].map_num - 1], rect);
				if (m[i][j].mapmsg.printriver) for (int n : m[i][j].mapmsg.riverps)
					Drawpng(rend, img_Rivers[n], rect);
				if (m[i][j].mapmsg.printbridge) for (int n : m[i][j].mapmsg.bridgeps)
					Drawpng(rend, img_Bridge[n], rect);
				if (Drawmod == 1) {
					if (m[i][j].fri == sets.returnSelfmask()) {
						if (m[i][j].build_num != 0)
							Drawpng(rend, UnitMasks[0], rect);
						else if (m[i][j].army_num != 0)
							Drawpng(rend, UnitMasks[1], rect);
					}
					else if (sets.testCampTrue(sets.returnSelfmask(), m[i][j].fri)) {
						if (m[i][j].build_num != 0)
							Drawpng(rend, UnitMasks[2], rect);
						else if (m[i][j].army_num != 0)
							Drawpng(rend, UnitMasks[3], rect);
					}
					else if (m[i][j].fri) {
						if (sets.returnGamemsg().WarFog == 1 || sets.returnGamemsg().WarFog > 1 && m[i][j].visit) {
							cnt = 1;
							if (looked) {
								musicer.playsound(12);
								sets.chatbar.PushChar("发现敌方单位", 1, 0, { j,i,0 });
								looked = false;
								warningnum = 0;
							}
							if (m[i][j].build_num != 0)
								Drawpng(rend, UnitMasks[4], rect);
							else if (m[i][j].army_num != 0)
								Drawpng(rend, UnitMasks[5], rect);
						}
					}
				}
				else if (Drawmod == 2) {
					if (m[i][j].fri) {
						if (!sets.testCampTrue(m[i][j].fri, sets.returnSelfmask())) {
							if (sets.returnGamemsg().WarFog == 1 || sets.returnGamemsg().WarFog > 1 && m[i][j].visit) {
								cnt = 1;
								if (looked) {
									musicer.playsound(12);
									sets.chatbar.PushChar("发现敌方单位", 1, 0, { j,i,0 });
									looked = false;
									warningnum = 0;
								}
								Drawrect(rend, rect, sets.returnColor(m[i][j].fri));
							}
						}
						else Drawrect(rend, rect, sets.returnColor(m[i][j].fri));
					}
				}
			}
		}
		if (cnt == 0)looked = true;
		Drawrect_change(rend, 2, -(sets.returnMapmsg().XD + (sets.returnMapmsg().CPX * SIZE - 3 * OSIZE)) * littleMapN + OSIZE / 4, -(sets.returnMapmsg().YD + (sets.returnMapmsg().CPY) * SIZE) * littleMapN,
			(sets.returnMapmsg().NW) * SIZE * littleMapN, sets.returnMapmsg().NT * SIZE * littleMapN, { 255,255,255,255 });
		printWarningOfLMap(1, rend);
	}
	{//绘制小地图功能图标
		Drawpng(rend, img_6, { 3 * OSIZE - OSIZE / 4,0,OSIZE / 4,3 * OSIZE - OSIZE / 2 });
		if (IsLookingallofMap) Drawpng(rend, FuncButtons[11], 3 * OSIZE - OSIZE / 4, 2 * OSIZE + OSIZE / 4, OSIZE / 4, OSIZE / 4);
		else Drawpng(rend, FuncButtons[10], 3 * OSIZE - OSIZE / 4, 2 * OSIZE + OSIZE / 4, OSIZE / 4, OSIZE / 4);

		if (Drawmod == 1)Drawpng(rend, FuncButtons[14], 3 * OSIZE - OSIZE / 4, 2 * OSIZE, OSIZE / 4, OSIZE / 4);
		else Drawpng(rend, FuncButtons[13], 3 * OSIZE - OSIZE / 4, 2 * OSIZE, OSIZE / 4, OSIZE / 4);

		if (KeepNomove) Drawpng(rend, FuncButtons[0], 3 * OSIZE - OSIZE / 4, 2 * OSIZE - OSIZE / 4, OSIZE / 4, OSIZE / 4);
		else Drawpng(rend, FuncButtons[1], 3 * OSIZE - OSIZE / 4, 2 * OSIZE - OSIZE / 4, OSIZE / 4, OSIZE / 4);

		Drawpng(rend, FuncButtons[2], 3 * OSIZE - OSIZE / 4, OSIZE / 4 * 3, OSIZE / 4, OSIZE);
		if (getMousemove()) Drawpng(rend, FuncButtons[4], 3 * OSIZE - OSIZE / 4, slidingbar.getLwinRBP().x, OSIZE / 4, OSIZE / 4);
		else Drawpng(rend, FuncButtons[3], 3 * OSIZE - OSIZE / 4, slidingbar.getLwinRBP().x, OSIZE / 4, OSIZE / 4);

		Drawpng(rend, FuncButtons[5], 3 * OSIZE - OSIZE / 4, OSIZE / 4 * 2, OSIZE / 4, OSIZE / 4);

		if (changeMapOfmouse) Drawpng(rend, FuncButtons[7], 3 * OSIZE - OSIZE / 4, OSIZE / 4, OSIZE / 4, OSIZE / 4);
		else Drawpng(rend, FuncButtons[6], 3 * OSIZE - OSIZE / 4, OSIZE / 4, OSIZE / 4, OSIZE / 4);

		if (warningMsg) Drawpng(rend, FuncButtons[9], 3 * OSIZE - OSIZE / 4, 0, OSIZE / 4, OSIZE / 4);
		else Drawpng(rend, FuncButtons[8], 3 * OSIZE - OSIZE / 4, 0, OSIZE / 4, OSIZE / 4);
	}
}
void MINI_Map::printLMap(vector<vector<MAP>>& m, SDL_Renderer* rend, vector<vector<RBP>>rivers, bool edition) {//地图编辑器模式
	Drawline(rend, 3 * OSIZE, { 15 * OSIZE / 10,0 }, { 15 * OSIZE / 10,25 * OSIZE / 10 }, { 0,0,0,255 });
	if (IsLookingallofMap) {
		Drawrect_change(rend, sets.returnMapmsg().NT * SIZE / 2, 3 * OSIZE, 0, (sets.returnMapmsg().NW) * SIZE + 3 * OSIZE, sets.returnMapmsg().NT * SIZE, { 0,0,0,255 });
		int cnt = 0;
		for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
			for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (!m[i][j].map_num)continue;
				if (sets.returnGamemsg().WarFog == 3 && !m[i][j].vised)continue;
				SDL_Rect rect = { j * SIZE * LCMN + 3 * OSIZE, i * SIZE * LCMN, SIZE * LCMN + 1, SIZE * LCMN + 1 };
				if (m[i][j].map_num == 4) Drawpng(rend, img_map[0], rect);
				else if (m[i][j].map_num == 3) {
					if (m[i][j].mapmsg.D_Mountain) Drawpng(rend, img_Mountain[8], rect);
					else if (m[i][j].mapmsg.mountainkind != 0) {
						Drawpng(rend, img_map[0], rect);
						Drawpng(rend, img_Mountain[m[i][j].mapmsg.mountainkind - 1], rect);
					}
					else Drawpng(rend, img_map[m[i][j].map_num - 1], rect);
				}
				else Drawpng(rend, img_map[m[i][j].map_num - 1], rect);
				if (m[i][j].mapmsg.printriver) for (int n : m[i][j].mapmsg.riverps)
					Drawpng(rend, img_Rivers[n], rect);
				if (m[i][j].mapmsg.printbridge) for (int n : m[i][j].mapmsg.bridgeps)
					Drawpng(rend, img_Bridge[n], rect);
				if (Drawmod == 1) {
					if (m[i][j].fri == sets.returnSelfmask()) {
						if (m[i][j].build_num != 0)
							Drawpng(rend, UnitMasks[0], rect);
						else if (m[i][j].army_num != 0)
							Drawpng(rend, UnitMasks[1], rect);
					}
					else if (sets.testCampTrue(sets.returnSelfmask(), m[i][j].fri)) {
						if (m[i][j].build_num != 0)
							Drawpng(rend, UnitMasks[2], rect);
						else if (m[i][j].army_num != 0)
							Drawpng(rend, UnitMasks[3], rect);
					}
					else if (m[i][j].fri) {
						if (m[i][j].build_num != 0)
							Drawpng(rend, UnitMasks[4], rect);
						else if (m[i][j].army_num != 0)
							Drawpng(rend, UnitMasks[5], rect);
					}
				}
				else if (Drawmod == 2) {
					if (m[i][j].fri) Drawrect(rend, rect, sets.returnColor(m[i][j].fri));
				}
			}
		}
		if (cnt == 0)looked = true;
		SDL_SetRenderDrawColor(rend, 255, 255, 255, 255);
		Drawrect_change(rend, 2, -(sets.returnMapmsg().XD + (sets.returnMapmsg().CPX * SIZE) - 3 * OSIZE) * LCMN + 3 * OSIZE,
			-(sets.returnMapmsg().YD + (sets.returnMapmsg().CPY) * SIZE) * LCMN, (sets.returnMapmsg().NW) * SIZE * LCMN, sets.returnMapmsg().NT * SIZE * LCMN, { 255,255,255,255 });
		printWarningOfLMap(3, rend);
	}
	else if (nowMLSmax < ((sets.returnMapmsg().MAPSIZEX > sets.returnMapmsg().MAPSIZEY) ? sets.returnMapmsg().MAPSIZEX : sets.returnMapmsg().MAPSIZEY)) {
		int cnt = 0;
		for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
			for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (!m[i][j].map_num)continue;
				if ((LXD + (j + LCPX) * OSIZE) * largelittleMapN_draw <= -OSIZE || (LXD + (j + LCPX) * OSIZE) * largelittleMapN_draw >= 2.75 * OSIZE)continue;
				if ((LYD + (i + LCPY) * OSIZE) * largelittleMapN_draw <= -OSIZE || (LYD + (i + LCPY) * OSIZE) * largelittleMapN_draw >= 2.5 * OSIZE)continue;
				if (sets.returnGamemsg().WarFog == 3 && !m[i][j].vised)continue;
				SDL_Rect rect = { (LXD + (j + LCPX) * OSIZE) * largelittleMapN_draw, (LYD + (i + LCPY) * OSIZE) * largelittleMapN_draw, OSIZE * largelittleMapN_draw + 1, OSIZE * largelittleMapN_draw + 1 };
				if (m[i][j].map_num == 4) Drawpng(rend, img_map[0], rect);
				else if (m[i][j].map_num == 3) {
					if (m[i][j].mapmsg.D_Mountain) Drawpng(rend, img_Mountain[8], rect);
					else if (m[i][j].mapmsg.mountainkind != 0) {
						Drawpng(rend, img_map[0], rect);
						Drawpng(rend, img_Mountain[m[i][j].mapmsg.mountainkind - 1], rect);
					}
					else Drawpng(rend, img_map[m[i][j].map_num - 1], rect);
				}
				else Drawpng(rend, img_map[m[i][j].map_num - 1], rect);
				if (m[i][j].mapmsg.printriver) for (int n : m[i][j].mapmsg.riverps)
					Drawpng(rend, img_Rivers[n], rect);
				if (m[i][j].mapmsg.printbridge) for (int n : m[i][j].mapmsg.bridgeps)
					Drawpng(rend, img_Bridge[n], rect);
				if (Drawmod == 1) {
					if (m[i][j].fri == sets.returnSelfmask()) {
						if (m[i][j].build_num != 0)
							Drawpng(rend, UnitMasks[0], rect);
						else if (m[i][j].army_num != 0)
							Drawpng(rend, UnitMasks[1], rect);
					}
					else if (sets.testCampTrue(sets.returnSelfmask(), m[i][j].fri)) {
						if (m[i][j].build_num != 0)
							Drawpng(rend, UnitMasks[2], rect);
						else if (m[i][j].army_num != 0)
							Drawpng(rend, UnitMasks[3], rect);
					}
					else if (m[i][j].fri) {
						if (m[i][j].build_num != 0)
							Drawpng(rend, UnitMasks[4], rect);
						else if (m[i][j].army_num != 0)
							Drawpng(rend, UnitMasks[5], rect);
					}
				}
				else if (Drawmod == 2) {
					if (m[i][j].fri) Drawrect(rend, rect, sets.returnColor(m[i][j].fri));
				}
			}
		}
		if (cnt == 0)looked = true;
		{
			//地图放大会导致视野方框滑到小地图外，这里记得做一下处理
			int LTx = ((LXD + LCPX * OSIZE - (sets.returnMapmsg().XD - 3 * OSIZE + (sets.returnMapmsg().CPX) * SIZE) / SIZE * OSIZE) * largelittleMapN_draw) < 0 ?
				0 : ((LXD + LCPX * OSIZE - (sets.returnMapmsg().XD - 3 * OSIZE + (sets.returnMapmsg().CPX) * SIZE) / SIZE * OSIZE) * largelittleMapN_draw) > 2.75 * OSIZE ?
				2.75 * OSIZE : ((LXD + LCPX * OSIZE - (sets.returnMapmsg().XD - 3 * OSIZE + (sets.returnMapmsg().CPX) * SIZE) / SIZE * OSIZE) * largelittleMapN_draw),
				LTy = ((LYD + LCPY * OSIZE - (sets.returnMapmsg().YD + (sets.returnMapmsg().CPY) * SIZE) / SIZE * OSIZE) * largelittleMapN_draw) < 0 ? 0 :
				((LYD + LCPY * OSIZE - (sets.returnMapmsg().YD + (sets.returnMapmsg().CPY) * SIZE) / SIZE * OSIZE) * largelittleMapN_draw) > 2.5 * OSIZE ?
				2.5 * OSIZE : ((LYD + LCPY * OSIZE - (sets.returnMapmsg().YD + (sets.returnMapmsg().CPY) * SIZE) / SIZE * OSIZE) * largelittleMapN_draw),
				RDx = ((LXD + LCPX * OSIZE - (sets.returnMapmsg().XD - 3 * OSIZE + (sets.returnMapmsg().CPX - sets.returnMapmsg().NW) * SIZE) / SIZE * OSIZE) * largelittleMapN_draw) < 0 ?
				0 : ((LXD + LCPX * OSIZE - (sets.returnMapmsg().XD - 3 * OSIZE + (sets.returnMapmsg().CPX - sets.returnMapmsg().NW) * SIZE) / SIZE * OSIZE) * largelittleMapN_draw) > 2.75 * OSIZE ?
				2.75 * OSIZE : ((LXD + LCPX * OSIZE - (sets.returnMapmsg().XD - 3 * OSIZE + (sets.returnMapmsg().CPX - sets.returnMapmsg().NW) * SIZE) / SIZE * OSIZE) * largelittleMapN_draw),
				RDy = ((LYD + LCPY * OSIZE - (sets.returnMapmsg().YD + (sets.returnMapmsg().CPY - sets.returnMapmsg().NT) * SIZE) / SIZE * OSIZE) * largelittleMapN_draw) < 0 ?
				0 : ((LYD + LCPY * OSIZE - (sets.returnMapmsg().YD + (sets.returnMapmsg().CPY - sets.returnMapmsg().NT) * SIZE) / SIZE * OSIZE) * largelittleMapN_draw) > 2.5 * OSIZE ?
				2.5 * OSIZE : ((LYD + LCPY * OSIZE - (sets.returnMapmsg().YD + (sets.returnMapmsg().CPY - sets.returnMapmsg().NT) * SIZE) / SIZE * OSIZE) * largelittleMapN_draw);
			Drawrect(rend, { LTx,LTy }, { RDx,RDy }, { 255,255,255,255 }, true);
			printWarningOfLMap(2, rend);
		}
	}
	else {
		int cnt = 0;
		for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
			for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (!m[i][j].map_num)continue;
				if (sets.returnGamemsg().WarFog == 3 && !m[i][j].vised)continue;
				SDL_Rect rect = { (j * SIZE) * littleMapN + OSIZE / 4, (i * SIZE) * littleMapN, SIZE * littleMapN + 1, SIZE * littleMapN + 1 };
				if (m[i][j].map_num == 4) Drawpng(rend, img_map[0], rect);
				else if (m[i][j].map_num == 3) {
					if (m[i][j].mapmsg.D_Mountain) Drawpng(rend, img_Mountain[8], rect);
					else if (m[i][j].mapmsg.mountainkind != 0) {
						Drawpng(rend, img_map[0], rect);
						Drawpng(rend, img_Mountain[m[i][j].mapmsg.mountainkind - 1], rect);
					}
					else Drawpng(rend, img_map[m[i][j].map_num - 1], rect);
				}
				else Drawpng(rend, img_map[m[i][j].map_num - 1], rect);
				if (m[i][j].mapmsg.printriver) for (int n : m[i][j].mapmsg.riverps)
					Drawpng(rend, img_Rivers[n], rect);
				if (m[i][j].mapmsg.printbridge) for (int n : m[i][j].mapmsg.bridgeps)
					Drawpng(rend, img_Bridge[n], rect);
				if (Drawmod == 1) {
					if (m[i][j].fri == sets.returnSelfmask()) {
						if (m[i][j].build_num != 0)
							Drawpng(rend, UnitMasks[0], rect);
						else if (m[i][j].army_num != 0)
							Drawpng(rend, UnitMasks[1], rect);
					}
					else if (sets.testCampTrue(sets.returnSelfmask(), m[i][j].fri)) {
						if (m[i][j].build_num != 0)
							Drawpng(rend, UnitMasks[2], rect);
						else if (m[i][j].army_num != 0)
							Drawpng(rend, UnitMasks[3], rect);
					}
					else if (m[i][j].fri) {
						if (m[i][j].build_num != 0)
							Drawpng(rend, UnitMasks[4], rect);
						else if (m[i][j].army_num != 0)
							Drawpng(rend, UnitMasks[5], rect);
					}
				}
				else if (Drawmod == 2) {
					if (m[i][j].fri) Drawrect(rend, rect, sets.returnColor(m[i][j].fri));
				}
			}
		}
		if (cnt == 0)looked = true;
		Drawrect_change(rend, 2, -(sets.returnMapmsg().XD + (sets.returnMapmsg().CPX * SIZE - 3 * OSIZE)) * littleMapN + OSIZE / 4, -(sets.returnMapmsg().YD + (sets.returnMapmsg().CPY) * SIZE) * littleMapN,
			(sets.returnMapmsg().NW) * SIZE * littleMapN, sets.returnMapmsg().NT * SIZE * littleMapN, { 255,255,255,255 });
		printWarningOfLMap(1, rend);
	}
	{//绘制小地图功能图标
		Drawpng(rend, img_6, { 3 * OSIZE - OSIZE / 4,0,OSIZE / 4,3 * OSIZE - OSIZE / 2 });
		if (IsLookingallofMap) Drawpng(rend, FuncButtons[11], 3 * OSIZE - OSIZE / 4, 2 * OSIZE + OSIZE / 4, OSIZE / 4, OSIZE / 4);
		else Drawpng(rend, FuncButtons[10], 3 * OSIZE - OSIZE / 4, 2 * OSIZE + OSIZE / 4, OSIZE / 4, OSIZE / 4);

		if (Drawmod == 1)Drawpng(rend, FuncButtons[14], 3 * OSIZE - OSIZE / 4, 2 * OSIZE, OSIZE / 4, OSIZE / 4);
		else Drawpng(rend, FuncButtons[13], 3 * OSIZE - OSIZE / 4, 2 * OSIZE, OSIZE / 4, OSIZE / 4);

		if (KeepNomove) Drawpng(rend, FuncButtons[0], 3 * OSIZE - OSIZE / 4, 2 * OSIZE - OSIZE / 4, OSIZE / 4, OSIZE / 4);
		else Drawpng(rend, FuncButtons[1], 3 * OSIZE - OSIZE / 4, 2 * OSIZE - OSIZE / 4, OSIZE / 4, OSIZE / 4);

		Drawpng(rend, FuncButtons[2], 3 * OSIZE - OSIZE / 4, OSIZE / 4 * 3, OSIZE / 4, OSIZE);
		if (getMousemove()) Drawpng(rend, FuncButtons[4], 3 * OSIZE - OSIZE / 4, slidingbar.getLwinRBP().x, OSIZE / 4, OSIZE / 4);
		else Drawpng(rend, FuncButtons[3], 3 * OSIZE - OSIZE / 4, slidingbar.getLwinRBP().x, OSIZE / 4, OSIZE / 4);

		Drawpng(rend, FuncButtons[5], 3 * OSIZE - OSIZE / 4, OSIZE / 4 * 2, OSIZE / 4, OSIZE / 4);

		if (changeMapOfmouse) Drawpng(rend, FuncButtons[7], 3 * OSIZE - OSIZE / 4, OSIZE / 4, OSIZE / 4, OSIZE / 4);
		else Drawpng(rend, FuncButtons[6], 3 * OSIZE - OSIZE / 4, OSIZE / 4, OSIZE / 4, OSIZE / 4);

		if (warningMsg) Drawpng(rend, FuncButtons[9], 3 * OSIZE - OSIZE / 4, 0, OSIZE / 4, OSIZE / 4);
		else Drawpng(rend, FuncButtons[8], 3 * OSIZE - OSIZE / 4, 0, OSIZE / 4, OSIZE / 4);
	}
}

//对外接口
//状态栏按钮坐标与小地图显示大小更新
void MINI_Map::UpdateMinimapDisplay() {
	int min = 20, max = ((sets.returnMapmsg().MAPSIZEX > sets.returnMapmsg().MAPSIZEY) ? sets.returnMapmsg().MAPSIZEX : sets.returnMapmsg().MAPSIZEY);
	if (max <= min) {
		//设置提醒状态栏不可用
		return;
	}
	int answer = (slidingbar.getLwinRBP().x - (OSIZE / 4 * 3)) * (max - min) / (OSIZE / 4 * 3) + min;
	int num = nowMLSmax - answer;
	if (num == 0)return;
	LMSXN -= num;
	LMSYN -= num;
	nowMLSmax -= num;
	if (num > 0) {
		LMSXN > LMSYN ? LMSYN += num : LMSXN < LMSYN ? LMSXN += num : 0;
		if (nowMLSmax < 20)nowMLSmax = 20;
	}
	else {
		LMSXN > sets.returnMapmsg().MAPSIZEX ? LMSXN = sets.returnMapmsg().MAPSIZEX : LMSYN > sets.returnMapmsg().MAPSIZEY ? LMSYN = sets.returnMapmsg().MAPSIZEY : 0;
		if (nowMLSmax > ((sets.returnMapmsg().MAPSIZEX > sets.returnMapmsg().MAPSIZEY) ? sets.returnMapmsg().MAPSIZEX : sets.returnMapmsg().MAPSIZEY)) {
			nowMLSmax = ((sets.returnMapmsg().MAPSIZEX > sets.returnMapmsg().MAPSIZEY) ? sets.returnMapmsg().MAPSIZEX : sets.returnMapmsg().MAPSIZEY);
			LMSXN = sets.returnMapmsg().MAPSIZEX;
			LMSYN = sets.returnMapmsg().MAPSIZEY;
			CPXN = 0, CPYN = 0;
			LCPX = 0, LCPY = 0;
			LXD = 0, LYD = 0;
			LNX = 0, LNY = 0;
			LMmove = false;
			return;
		}
	}
	{
		CPXN = -(sets.returnMapmsg().XD - 3 * OSIZE + (sets.returnMapmsg().CPX) * OSIZE) / OSIZE + sets.returnMapmsg().NW / 2 - 1;
		CPYN = -(sets.returnMapmsg().YD + (sets.returnMapmsg().CPY) * OSIZE) / OSIZE + sets.returnMapmsg().NT / 2 - 1;
		LXD = 0;
		LYD = 0;
		LNX = 0;
		LNY = 0;
	}
	LCPX = (CPXN >= sets.returnMapmsg().MAPSIZEX - LMSXN / 2) ? (LMSXN - sets.returnMapmsg().MAPSIZEX) : (CPXN <= LMSXN / 2 - 1) ? 0 : (LMSXN / 2 - 1 - CPXN);
	LCPY = (CPYN >= sets.returnMapmsg().MAPSIZEY - LMSYN / 2) ? (LMSYN - sets.returnMapmsg().MAPSIZEY) : (CPYN <= LMSYN / 2 - 1) ? 0 : (LMSYN / 2 - 1 - CPYN);
	largelittleMapN_draw = (2.75 * OSIZE) / (nowMLSmax * OSIZE);
}
//对外接口的条件判断
void MINI_Map::MINIMAPFuncs(RBP rbp) {
	if (rbp.x >= 3 * OSIZE - OSIZE / 4 && rbp.x <= 3 * OSIZE) {
		if (rbp.y > 2 * OSIZE + OSIZE / 4 && rbp.y <= 2 * OSIZE + OSIZE / 2) {//显示全图与关闭全图显示
			musicer.playsound(1);
			if (getIsLookingallofMap()) {
				functionOfLMap(rbp, 5);
				setIsLookingallofMap(false);
			}
			else {
				functionOfLMap(rbp, 4);
				setIsLookingallofMap(true);
			}
		}
		else if (rbp.y > 2 * OSIZE && rbp.y <= 2 * OSIZE + OSIZE / 4) {//功能锁
			musicer.playsound(1);
			if (Drawmod == 1)Drawmod = 2;
			else Drawmod = 1;
		}
		else if (rbp.y > 2 * OSIZE - OSIZE / 4 && rbp.y <= 2 * OSIZE) {//功能锁
			musicer.playsound(1);
			if (getKeepNomove()) { setKeepNomove(false); }
			else {
				setKeepNomove(true);
				setchangeMapOfmouse(false);
			}
		}
		else if (getMousetoButtonStatu({ rbp.x ,rbp.y,0 })) {//调整小地图视野范围
			musicer.playsound(1);
			if (!getKeepNomove() && !getIsLookingallofMap()) {
				setMousemove(true);
			}
		}
		else if (rbp.y > OSIZE / 4 * 2 && rbp.y <= OSIZE / 4 * 3) {//快捷返回主城视角开关
			musicer.playsound(1);
			if (!getKeepNomove() && !getIsLookingallofMap()) functionOfLMap(rbp, 2);
		}
		else if (rbp.y > OSIZE / 4 && rbp.y <= OSIZE / 4 * 2) {//地图视角转换开关
			musicer.playsound(1);
			if (!getKeepNomove()) {
				setchangeMapOfmouse(!getchangeMapOfmouse());
			}
		}
		else if (rbp.y > 0 && rbp.y <= OSIZE / 4) {//警示开关
			musicer.playsound(1);
			setwarningMsg(!getwarningMsg());
		}
	}
	else if (getchangeMapOfmouse()) {
		musicer.playsound(1);
		functionOfLMap(rbp, 3);
	}
}
//拖动小地图以移动视角
void MINI_Map::setCameraMove(RBP rbp) {//初始化小地图移动
	setLNX(rbp.x);
	setLNY(rbp.y);
	setLMmove(true);
}
void MINI_Map::SetCameraMessage(RBP rbp) {//鼠标移动过程中更新视角信息
	if (getLMmove() && rbp.x >= 0 && rbp.x < 3 * OSIZE - OSIZE / 4 && rbp.y >= 0 && rbp.y <= 2.5 * OSIZE && !getKeepNomove()) {
		if (sets.returnMapmsg().MAPSIZEX * OSIZE * largelittleMapN_draw > 2.75 * OSIZE) {
			setLXD(getLXD() + (rbp.x - getLNX()) / largelittleMapN_draw);
			setLNX(rbp.x);
		}
		if (sets.returnMapmsg().MAPSIZEY * OSIZE * largelittleMapN_draw > 2.5 * OSIZE) {
			setLYD(getLYD() + (rbp.y - getLNY()) / largelittleMapN_draw);
			setLNY(rbp.y);
		}
		testLDRBP();
	}
}
void MINI_Map::testLDRBP() {
	if ((getLXD() + (sets.returnMapmsg().MAPSIZEX - getLMSXN() + getLCPX()) * OSIZE) * largelittleMapN_draw < 0)
		setLXD(-(sets.returnMapmsg().MAPSIZEX - getLMSXN() + getLCPX()) * OSIZE);
	else if ((getLXD() + getLCPX() * OSIZE) * largelittleMapN_draw > 0)
		setLXD(-getLCPX() * OSIZE);
	if ((getLYD() + (sets.returnMapmsg().MAPSIZEY - getLMSYN() + getLCPY()) * OSIZE) * largelittleMapN_draw + OSIZE / 4 < 0)
		setLYD(-OSIZE / 4 / largelittleMapN_draw - (sets.returnMapmsg().MAPSIZEY - getLMSYN() + getLCPY()) * OSIZE);
	else if ((getLYD() + getLCPY() * OSIZE) * largelittleMapN_draw > 0)
		setLYD(-getLCPY() * OSIZE);
}
void MINI_Map::Set_minimap_msgAgain() {
	if (sets.returnMapmsg().MAPSIZEX != sets.returnMapmsg().MAPSIZEY)
		littleMapN = (sets.returnMapmsg().MAPSIZEX > sets.returnMapmsg().MAPSIZEY) ?
		(2.5 * OSIZE) / (sets.returnMapmsg().MAPSIZEX * SIZE) : (2.5 * OSIZE) / (sets.returnMapmsg().MAPSIZEY * SIZE);
	else littleMapN = (2.5 * OSIZE) / (sets.returnMapmsg().MAPSIZEX * SIZE);
}

bool MINI_Map::getSlidingBar_have() { return slidingbar.returnhave(); }
double MINI_Map::getlittleMapN() { return littleMapN; }
double MINI_Map::getlargelittleMapN_draw() { return largelittleMapN_draw; }
int MINI_Map::getLMSXN() { return LMSXN; }
int MINI_Map::getLMSYN() { return LMSYN; }
int MINI_Map::getCPXN() { return CPXN; }
int MINI_Map::getCPYN() { return CPYN; }
int MINI_Map::getLCPX() { return LCPX; }
int MINI_Map::getLCPY() { return LCPY; }
int MINI_Map::getLXD() { return LXD; }
int MINI_Map::getLYD() { return LYD; }
int MINI_Map::getLNX() { return LNX; }
int MINI_Map::getLNY() { return LNY; }
double MINI_Map::getLCMN() { return LCMN; }
int MINI_Map::getnowMLSmax() { return nowMLSmax; }
bool MINI_Map::getLMmove() { return LMmove; }
bool MINI_Map::getKeepNomove() { return KeepNomove; }
bool MINI_Map::getchangeMapOfmouse() { return changeMapOfmouse; }
bool MINI_Map::getwarningMsg() { return warningMsg; }
bool MINI_Map::getIsLookingallofMap() { return IsLookingallofMap; }
bool MINI_Map::getIsLargeMinimap() {
	if (nowMLSmax < ((sets.returnMapmsg().MAPSIZEX > sets.returnMapmsg().MAPSIZEY) ? sets.returnMapmsg().MAPSIZEX : sets.returnMapmsg().MAPSIZEY))return true;
	return false;
}
int MINI_Map::getwarningnum() { return warningnum; }
bool MINI_Map::getMousemove() { return mousemove; }
bool MINI_Map::getMousetoButtonStatu(RBP rbp) {
	if (slidingbar.chargeMouserbp(rbp))return true;
	return false;
}
void MINI_Map::setlittleMapN(double d) { littleMapN = d; }
void MINI_Map::setLMSXN(int num) { LMSXN = num; }
void MINI_Map::setLMSYN(int num) { LMSYN = num; }
void MINI_Map::setCPXN(int num) { CPXN = num; }
void MINI_Map::setCPYN(int num) { CPYN = num; }
void MINI_Map::setLCPX(int num) { LCPX = num; }
void MINI_Map::setLCPY(int num) { LCPY = num; }
void MINI_Map::setLXD(int num) { LXD = num; }
void MINI_Map::setLYD(int num) { LYD = num; }
void MINI_Map::setLNX(int num) { LNX = num; }
void MINI_Map::setLNY(int num) { LNY = num; }
void MINI_Map::setLCMN(double num) { LCMN = num; }
void MINI_Map::setnowMLSmax(int num) { nowMLSmax = num; }
void MINI_Map::setLMmove(bool num) { LMmove = num; }
void MINI_Map::setKeepNomove(bool num) { KeepNomove = num; }
void MINI_Map::setchangeMapOfmouse(bool num) { changeMapOfmouse = num; }
void MINI_Map::setwarningMsg(bool num) { warningMsg = num; }
void MINI_Map::setIsLookingallofMap(bool num) { IsLookingallofMap = num; }
void MINI_Map::setwarningnum(int num) { warningnum = num; }
void MINI_Map::setMousemove(bool b) { mousemove = b; }
void MINI_Map::setslidingbarprint(bool b, int y) { slidingbar.setDTH(b, y); }

void MINI_Map::DestroyRecourse() {
	for (int i = 0; i < 15; ++i) if (FuncButtons[i]) SDL_DestroyTexture(FuncButtons[i]);
	for (int i = 0; i < 6; ++i) if (UnitMasks[i]) SDL_DestroyTexture(UnitMasks[i]);
}
