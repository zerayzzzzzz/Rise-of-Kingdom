#pragma once
#include"全局链接器.h"


void CHATBAR::print_portion(SDL_Renderer* rend, SDL_Texture* tex, SDL_Rect texrect, int alpha) {
	if (charconer.open) {
		if (texrect.y + texrect.h< charconer.Drawplace_Open.y || texrect.y>charconer.Drawplace_Open.y + charconer.Drawplace_Open.h)return;
		if (texrect.y < charconer.Drawplace_Open.y) {
			int w = 0, h = 0;
			SDL_QueryTexture(tex, NULL, NULL, &w, &h);
			SDL_Rect rects = { 0,charconer.Drawplace_Open.y - texrect.y,w,h * (texrect.y + texrect.h - charconer.Drawplace_Open.y) / texrect.h };
			SDL_Rect rectt = { texrect.x,charconer.Drawplace_Open.y, texrect.w,texrect.y + texrect.h - charconer.Drawplace_Open.y };
			Drawpng(rend, tex, rects, rectt);
		}
		else if (texrect.y + texrect.h > charconer.Drawplace_Open.y + charconer.Drawplace_Open.h) {
			int w = 0, h = 0;
			SDL_QueryTexture(tex, NULL, NULL, &w, &h);
			SDL_Rect rects = { 0,0,w,h * ((charconer.Drawplace_Open.y + charconer.Drawplace_Open.h) - texrect.y) / texrect.h };
			SDL_Rect rectt = { texrect.x,texrect.y, texrect.w,(charconer.Drawplace_Open.y + charconer.Drawplace_Open.h) - texrect.y };
			Drawpng(rend, tex, rects, rectt);
		}
		else Drawpng(rend, tex, texrect);
	}
	else {
		if (texrect.y + texrect.h<charconer.Drawplace_Close.y || texrect.y>charconer.Drawplace_Close.y + charconer.Drawplace_Close.h)return;
		if (texrect.y < charconer.Drawplace_Close.y) {
			int w = 0, h = 0;
			SDL_QueryTexture(tex, NULL, NULL, &w, &h);
			SDL_Rect rects = { 0,charconer.Drawplace_Close.y - texrect.y,w,h * (texrect.y + texrect.h - charconer.Drawplace_Close.y) / texrect.h };
			SDL_Rect rectt = { texrect.x,charconer.Drawplace_Close.y, texrect.w,texrect.y + texrect.h - charconer.Drawplace_Close.y };
			Drawpng(rend, tex, rects, rectt);
		}
		else if (texrect.y + texrect.h > charconer.Drawplace_Close.y + charconer.Drawplace_Close.h) {
			int w = 0, h = 0;
			SDL_QueryTexture(tex, NULL, NULL, &w, &h);
			SDL_Rect rects = { 0,0,w,h * ((charconer.Drawplace_Close.y + charconer.Drawplace_Close.h) - texrect.y) / texrect.h };
			SDL_Rect rectt = { texrect.x,texrect.y, texrect.w,(charconer.Drawplace_Close.y + charconer.Drawplace_Close.h) - texrect.y };
			Drawpng(rend, tex, rects, rectt);
		}
		else Drawpng(rend, tex, texrect);
	}
}

void CHATBAR::SetSlidingbar(int allH) {
	charconer.slidingbar.setBKWinmsg({ 3 * OSIZE - OSIZE / 3,6 * OSIZE + OSIZE / 3,0 }, OSIZE / 3, Drawtexts.msg.rect.h, { 0,0,0,255 });
	charconer.slidingbar.setLWinmsg({ 3 * OSIZE - OSIZE / 3,6 * OSIZE + OSIZE / 3,0 }, OSIZE / 3, Drawtexts.msg.rect.h * Drawtexts.msg.rect.h / allH, { 255, 255, 255, 255 });
	charconer.slidingbar.SetLwinToDown();
	charconer.slidingbar.sethave();
}
int CHATBAR::GetCharsSize(int num) {
	if (num == 1) return Drawtexts.remindsum;
	else if (num == 2)  return Drawtexts.selfsum;
	else if (num == 3)  return Drawtexts.chatsum;
}
int CHATBAR::GetCharsSize_Gamenum(int num) {
	int value = 0;
	if (num == 1 && !remtexts.empty()) {
		for (int i = remtexts.size() - 1; i >= 0; --i)
			if (remtexts[i].gamenum == numOfgame)value += remtexts[i].content.size();
			else break;
	}
	else if (num == 2 && !selfchattexts.empty()) {
		for (int i = selfchattexts.size() - 1; i >= 0; --i)
			if (selfchattexts[i].gamenum == numOfgame)value += selfchattexts[i].content.size();
			else break;
	}
	else if (num == 3 && !chattexts.empty()) {
		for (int i = chattexts.size() - 1; i >= 0; --i)
			if (chattexts[i].gamenum == numOfgame)value += chattexts[i].content.size();
			else break;
	}
	return value;
}
void CHATBAR::TestChatGamenumMask(int num) {
	if (num == 1) {
		if (!remtexts.empty() && numOfgame != remtexts[remtexts.size() - 1].gamenum || remtexts.empty()) {
			for (int i = remtexts.size() - 1; i >= 0; --i) if (numOfgame - remtexts[i].gamenum >= 6) {
				Drawtexts.remindsum -= remtexts[i].content.size();
				remtexts.erase(remtexts.begin() + i);
			}
			remindmsg text;
			text.gamenum = numOfgame;
			text.place = { -1,-1,-1 };
			text.content.emplace_back(u8"回合" + to_string(numOfgame));
			Drawtexts.remindsum += 1;
			remtexts.emplace_back(text);
		}
	}
	else if (num == 2) {
		if (!selfchattexts.empty() && numOfgame != selfchattexts[selfchattexts.size() - 1].gamenum || selfchattexts.empty()) {
			remindmsg text;
			text.gamenum = numOfgame;
			text.place = { -1,-1,-1 };
			text.content.emplace_back(u8"回合" + to_string(numOfgame));
			Drawtexts.selfsum += 1;
			selfchattexts.emplace_back(text);
		}
	}
	else if (num == 3) {
		if (!chattexts.empty() && numOfgame != chattexts[chattexts.size() - 1].gamenum || chattexts.empty()) {
			charmsg text;
			text.gamenum = numOfgame;
			text.place = { -1,-1,-1 };
			text.content.emplace_back(u8"回合" + to_string(numOfgame));
			Drawtexts.chatsum += 1;
			chattexts.emplace_back(text);
		}
	}
}
void CHATBAR::SetPrintNum(int& num) {//初始化聊天框信息绘制头位置
	if (charconer.func == 1) {
		if (Drawtexts.remindsum * Drawtexts.msg.fontsize <= Drawtexts.msg.rect.h) {
			num = 0;
			if (charconer.slidingbar.returnhave())charconer.slidingbar.clearmsg();
		}
		else {
			if (!charconer.slidingbar.returnhave())SetSlidingbar(Drawtexts.remindsum * Drawtexts.msg.fontsize);
			int value = charconer.slidingbar.returnPrintPlace({ Drawtexts.msg.rect.x,Drawtexts.msg.rect.y,0 }, Drawtexts.remindsum * Drawtexts.msg.fontsize).y;
			if (value + Drawtexts.remindsum * Drawtexts.msg.fontsize < Drawtexts.msg.rect.y + Drawtexts.msg.rect.h)value = Drawtexts.msg.rect.y + Drawtexts.msg.rect.h - Drawtexts.remindsum * Drawtexts.msg.fontsize;
			num = (Drawtexts.msg.rect.y - value) / Drawtexts.msg.fontsize;
		}
	}
	else if (charconer.func == 2) {
		if (Drawtexts.selfsum * Drawtexts.msg.fontsize <= Drawtexts.msg.rect.h) {
			num = 0;
			if (charconer.slidingbar.returnhave())charconer.slidingbar.clearmsg();
		}
		else {
			if (!charconer.slidingbar.returnhave())SetSlidingbar(Drawtexts.selfsum * Drawtexts.msg.fontsize);
			int value = charconer.slidingbar.returnPrintPlace({ Drawtexts.msg.rect.x,Drawtexts.msg.rect.y,0 }, Drawtexts.selfsum * Drawtexts.msg.fontsize).y;
			if (value + Drawtexts.selfsum * Drawtexts.msg.fontsize < Drawtexts.msg.rect.y + Drawtexts.msg.rect.h)value = Drawtexts.msg.rect.y + Drawtexts.msg.rect.h - Drawtexts.selfsum * Drawtexts.msg.fontsize;
			num = (Drawtexts.msg.rect.y - value) / Drawtexts.msg.fontsize;
		}
	}
	else if (charconer.func == 3) {
		if (Drawtexts.chatsum * Drawtexts.msg.fontsize <= Drawtexts.msg.rect.h) {
			num = 0;
			if (charconer.slidingbar.returnhave())charconer.slidingbar.clearmsg();
		}
		else {
			if (!charconer.slidingbar.returnhave())SetSlidingbar(Drawtexts.chatsum * Drawtexts.msg.fontsize);
			int value = charconer.slidingbar.returnPrintPlace({ Drawtexts.msg.rect.x,Drawtexts.msg.rect.y,0 }, Drawtexts.chatsum * Drawtexts.msg.fontsize).y;
			if (value + Drawtexts.chatsum * Drawtexts.msg.fontsize < Drawtexts.msg.rect.y + Drawtexts.msg.rect.h)value = Drawtexts.msg.rect.y + Drawtexts.msg.rect.h - Drawtexts.chatsum * Drawtexts.msg.fontsize;
			num = (Drawtexts.msg.rect.y - value) / Drawtexts.msg.fontsize;
		}
	}
}
int CHATBAR::GetPrintTopY() {//获取聊天框绘制顶端y坐标
	int value = 0;
	if (charconer.func == 1) {
		value = charconer.slidingbar.returnPrintPlace({ Drawtexts.msg.rect.x,Drawtexts.msg.rect.y,0 }, Drawtexts.remindsum * Drawtexts.msg.fontsize).y;
		if (value + Drawtexts.remindsum * Drawtexts.msg.fontsize < Drawtexts.msg.rect.y + Drawtexts.msg.rect.h)value = Drawtexts.msg.rect.y + Drawtexts.msg.rect.h - Drawtexts.remindsum * Drawtexts.msg.fontsize;
	}
	else if (charconer.func == 2) {
		value = charconer.slidingbar.returnPrintPlace({ Drawtexts.msg.rect.x,Drawtexts.msg.rect.y,0 }, Drawtexts.selfsum * Drawtexts.msg.fontsize).y;
		if (value + Drawtexts.selfsum * Drawtexts.msg.fontsize < Drawtexts.msg.rect.y + Drawtexts.msg.rect.h)value = Drawtexts.msg.rect.y + Drawtexts.msg.rect.h - Drawtexts.selfsum * Drawtexts.msg.fontsize;
	}
	else if (charconer.func == 3) {
		value = charconer.slidingbar.returnPrintPlace({ Drawtexts.msg.rect.x,Drawtexts.msg.rect.y,0 }, Drawtexts.chatsum * Drawtexts.msg.fontsize).y;
		if (value + Drawtexts.chatsum * Drawtexts.msg.fontsize < Drawtexts.msg.rect.y + Drawtexts.msg.rect.h)value = Drawtexts.msg.rect.y + Drawtexts.msg.rect.h - Drawtexts.chatsum * Drawtexts.msg.fontsize;
	}
	return value;
}
void CHATBAR::TestDrawallChatnumMask(int& mask, int& value) {
	if (charconer.func == 1) {
		for (int i = remtexts.size() - 1; i >= 0; --i) {
			if (remtexts[i].gamenum == numOfgame) {
				value += remtexts[i].content.size();
				mask = i;
			}
			else break;
		}
		if (value * Drawtexts.msg.fontsize <= Drawtexts.msg.rect.h) {
			if (charconer.slidingbar.returnhave())charconer.slidingbar.clearmsg();
		}
		else {
			if (!charconer.slidingbar.returnhave())SetSlidingbar(value * Drawtexts.msg.fontsize);
		}
	}
	else if (charconer.func == 2) {
		for (int i = selfchattexts.size() - 1; i >= 0; --i) {
			if (selfchattexts[i].gamenum == numOfgame) {
				value += selfchattexts[i].content.size();
				mask = i;
			}
			else break;
		}
		if (value * Drawtexts.msg.fontsize <= Drawtexts.msg.rect.h) {
			if (charconer.slidingbar.returnhave())charconer.slidingbar.clearmsg();
		}
		else {
			if (!charconer.slidingbar.returnhave())SetSlidingbar(value * Drawtexts.msg.fontsize);
		}
	}
	else if (charconer.func == 3) {
		for (int i = chattexts.size() - 1; i >= 0; --i) {
			if (chattexts[i].gamenum == numOfgame) {
				value += chattexts[i].content.size();
				mask = i;
			}
			else break;
		}
		if (value * Drawtexts.msg.fontsize <= Drawtexts.msg.rect.h) {
			if (charconer.slidingbar.returnhave())charconer.slidingbar.clearmsg();
		}
		else {
			if (!charconer.slidingbar.returnhave())SetSlidingbar(value * Drawtexts.msg.fontsize);
		}
	}
}

void CHATBAR::FlashChats(SDL_Renderer* rend) {
	headmsg = {};
	if (charconer.open) {
		if (charconer.Drawall) {
			int num = 0;//标记在总行数中的位置
			SetPrintNum(num);
			SDL_Rect rect = { 0,Drawtexts.msg.rect.y,0,0 };
			if (num > 0) num--;
			if (charconer.slidingbar.returnhave()) {
				rect.y -= rect.y - (GetPrintTopY() + num * Drawtexts.msg.fontsize);
				if (num > 0)rect.y -= (OSIZE / 3 - OSIZE / 5);
			}
			int value = num;//标记段落
			int count = 0;//标记段落中的行数
			bool br = false;
			if (charconer.func == 1 && !remtexts.empty() && num < remtexts.size()) {
				while (remtexts[value].mask > num) {
					value--;
					if (remtexts[value].mask < num) {
						while (remtexts[value].mask + count < num)count++;
						br = true;
						break;
					}
				}
				for (int i = value; i < remtexts.size(); ++i) {
					if (i == value) {
						headmsg.have = true;
						headmsg.content = value;
						headmsg.length = rect.y;
						headmsg.value = num;
						headmsg.content_value = count;
					}
					if (rect.y > Drawtexts.msg.rect.y + Drawtexts.msg.rect.h)break;
					if (br) {
						for (int j = count; j < remtexts[i].content.size(); ++j) {
							if (rect.y > Drawtexts.msg.rect.y + Drawtexts.msg.rect.h)break;
							UpdateTTFTexture(sets.returnfont_O5(), &Drawtexts.msg.text, remtexts[i].content[j], { 0,0,0,255 });
							SDL_QueryTexture(Drawtexts.msg.text, NULL, NULL, &rect.w, &rect.h);
							print_portion(rend, Drawtexts.msg.text, rect);
							rect.y += Drawtexts.msg.fontsize;
						}
						br = false;
					}
					else {
						for (int j = 0; j < remtexts[i].content.size(); ++j) {
							if (rect.y > Drawtexts.msg.rect.y + Drawtexts.msg.rect.h)break;
							UpdateTTFTexture(sets.returnfont_O5(), &Drawtexts.msg.text, remtexts[i].content[j], { 0,0,0,255 });
							SDL_QueryTexture(Drawtexts.msg.text, NULL, NULL, &rect.w, &rect.h);
							print_portion(rend, Drawtexts.msg.text, rect);
							rect.y += Drawtexts.msg.fontsize;
						}
					}
				}
			}
			else if (charconer.func == 2 && !selfchattexts.empty() && num < selfchattexts.size()) {
				while (selfchattexts[value].mask > num) {
					value--;
					if (selfchattexts[value].mask < num) {
						while (selfchattexts[value].mask + count < num)count++;
						br = true;
						break;
					}
				}
				for (int i = value; i < selfchattexts.size(); ++i) {
					if (i == value) {
						headmsg.have = true;
						headmsg.content = value;
						headmsg.length = rect.y;
						headmsg.value = num;
						headmsg.content_value = count;
					}
					if (rect.y > Drawtexts.msg.rect.y + Drawtexts.msg.rect.h)break;
					if (br) {
						for (int j = count; j < selfchattexts[i].content.size(); ++j) {
							if (rect.y > Drawtexts.msg.rect.y + Drawtexts.msg.rect.h)break;
							UpdateTTFTexture(sets.returnfont_O5(), &Drawtexts.msg.text, selfchattexts[i].content[j], { 0,0,0,255 });
							SDL_QueryTexture(Drawtexts.msg.text, NULL, NULL, &rect.w, &rect.h);
							print_portion(rend, Drawtexts.msg.text, rect);
							rect.y += Drawtexts.msg.fontsize;
						}
						br = false;
					}
					else {
						for (int j = 0; j < selfchattexts[i].content.size(); ++j) {
							if (rect.y > Drawtexts.msg.rect.y + Drawtexts.msg.rect.h)break;
							UpdateTTFTexture(sets.returnfont_O5(), &Drawtexts.msg.text, selfchattexts[i].content[j], { 0,0,0,255 });
							SDL_QueryTexture(Drawtexts.msg.text, NULL, NULL, &rect.w, &rect.h);
							print_portion(rend, Drawtexts.msg.text, rect);
							rect.y += Drawtexts.msg.fontsize;
						}
					}
				}
			}
			else if (charconer.func == 3 && !chattexts.empty() && num < chattexts.size()) {
				while (chattexts[value].mask > num) {
					value--;
					if (chattexts[value].mask < num) {
						while (chattexts[value].mask + count < num)count++;
						br = true;
						break;
					}
				}
				for (int i = value; i < chattexts.size(); ++i) {
					if (i == value) {
						headmsg.have = true;
						headmsg.content = value;
						headmsg.length = rect.y;
						headmsg.value = num;
						headmsg.content_value = count;
					}
					if (rect.y > Drawtexts.msg.rect.y + Drawtexts.msg.rect.h)break;
					if (br) {
						for (int j = count; j < chattexts[i].content.size(); ++j) {
							if (rect.y > Drawtexts.msg.rect.y + Drawtexts.msg.rect.h)break;
							UpdateTTFTexture(sets.returnfont_O5(), &Drawtexts.msg.text, chattexts[i].content[j], { 0,0,0,255 });
							SDL_QueryTexture(Drawtexts.msg.text, NULL, NULL, &rect.w, &rect.h);
							print_portion(rend, Drawtexts.msg.text, rect);
							rect.y += Drawtexts.msg.fontsize;
						}
						br = false;
					}
					else {
						for (int j = 0; j < chattexts[i].content.size(); ++j) {
							if (rect.y > Drawtexts.msg.rect.y + Drawtexts.msg.rect.h)break;
							UpdateTTFTexture(sets.returnfont_O5(), &Drawtexts.msg.text, chattexts[i].content[j], { 0,0,0,255 });
							SDL_QueryTexture(Drawtexts.msg.text, NULL, NULL, &rect.w, &rect.h);
							print_portion(rend, Drawtexts.msg.text, rect);
							rect.y += Drawtexts.msg.fontsize;
						}
					}
				}
			}
		}
		else {
			int mask = -1;
			int value = 0;
			TestDrawallChatnumMask(mask, value);
			if (mask == -1)return;
			SDL_Rect rect = Drawtexts.msg.rect;
			if (charconer.slidingbar.returnhave()) {
				rect.y = charconer.slidingbar.returnPrintPlace({ Drawtexts.msg.rect.x, Drawtexts.msg.rect.y,0 }, value * Drawtexts.msg.fontsize).y;
				rect.y -= (OSIZE / 3 - OSIZE / 5);
			}
			if (charconer.func == 1 && !remtexts.empty()) {
				for (int i = mask; i < remtexts.size(); ++i) {
					if (i == mask) {
						headmsg.have = true;
						headmsg.length = rect.y;
						headmsg.content = mask;
					}
					if (rect.y > Drawtexts.msg.rect.y + Drawtexts.msg.rect.h)break;
					for (int j = 0; j < remtexts[i].content.size(); ++j) {
						if (rect.y + rect.h < Drawtexts.msg.rect.y) {
							rect.y += Drawtexts.msg.fontsize;
							continue;
						}
						if (rect.y > Drawtexts.msg.rect.y + Drawtexts.msg.rect.h)break;
						UpdateTTFTexture(sets.returnfont_O5(), &Drawtexts.msg.text, remtexts[i].content[j], { 0,0,0,255 });
						SDL_QueryTexture(Drawtexts.msg.text, NULL, NULL, &rect.w, &rect.h);
						print_portion(rend, Drawtexts.msg.text, rect);
						rect.y += Drawtexts.msg.fontsize;
					}
				}
			}
			else if (charconer.func == 2 && !selfchattexts.empty()) {
				for (int i = mask; i < selfchattexts.size(); ++i) {
					if (i == mask) {
						headmsg.have = true;
						headmsg.length = rect.y;
						headmsg.content = mask;
					}
					if (rect.y > Drawtexts.msg.rect.y + Drawtexts.msg.rect.h)break;
					for (int j = 0; j < selfchattexts[i].content.size(); ++j) {
						if (rect.y + rect.h < Drawtexts.msg.rect.y) {
							rect.y += Drawtexts.msg.fontsize;
							continue;
						}
						if (rect.y > Drawtexts.msg.rect.y + Drawtexts.msg.rect.h)break;
						UpdateTTFTexture(sets.returnfont_O5(), &Drawtexts.msg.text, selfchattexts[i].content[j], { 0,0,0,255 });
						SDL_QueryTexture(Drawtexts.msg.text, NULL, NULL, &rect.w, &rect.h);
						print_portion(rend, Drawtexts.msg.text, rect);
						rect.y += Drawtexts.msg.fontsize;
					}
				}
			}
			else if (charconer.func == 3 && !chattexts.empty()) {
				for (int i = mask; i < chattexts.size(); ++i) {
					if (i == mask) {
						headmsg.have = true;
						headmsg.length = rect.y;
						headmsg.content = mask;
					}
					if (rect.y > Drawtexts.msg.rect.y + Drawtexts.msg.rect.h)break;
					for (int j = 0; j < chattexts[i].content.size(); ++j) {
						if (rect.y + rect.h < Drawtexts.msg.rect.y) {
							rect.y += Drawtexts.msg.fontsize;
							continue;
						}
						if (rect.y > Drawtexts.msg.rect.y + Drawtexts.msg.rect.h)break;
						UpdateTTFTexture(sets.returnfont_O5(), &Drawtexts.msg.text, chattexts[i].content[j], { 0,0,0,255 });
						SDL_QueryTexture(Drawtexts.msg.text, NULL, NULL, &rect.w, &rect.h);
						print_portion(rend, Drawtexts.msg.text, rect);
						rect.y += Drawtexts.msg.fontsize;
					}
				}
			}
		}
	}
	else {
		SDL_Rect rect = { 0,10 * OSIZE - Drawtexts.msg.fontsize,0,0 };
		if (charconer.func == 1 && !remtexts.empty()) {
			int gamemask = remtexts[remtexts.size() - 1].gamenum;
			for (int i = remtexts.size() - 1; i >= 0; --i) {
				if (rect.y < 10 * OSIZE - 4 * Drawtexts.msg.fontsize)break;
				if (gamemask == remtexts[i].gamenum) {
					for (int j = remtexts[i].content.size() - 1; j >= 0; --j) {
						if (rect.y < 10 * OSIZE - 4 * Drawtexts.msg.fontsize)break;
						UpdateTTFTexture(sets.returnfont_O5(), &Drawtexts.msg.text, remtexts[i].content[j], { 0,0,0,255 });
						SDL_QueryTexture(Drawtexts.msg.text, NULL, NULL, &rect.w, &rect.h);
						print_portion(rend, Drawtexts.msg.text, rect);
						rect.y -= Drawtexts.msg.fontsize;
					}
				}
				else break;
			}
		}
		else if (charconer.func == 2 && !selfchattexts.empty()) {
			int gamemask = selfchattexts[selfchattexts.size() - 1].gamenum;
			for (int i = selfchattexts.size() - 1; i >= 0; --i) {
				if (rect.y < 10 * OSIZE - 4 * Drawtexts.msg.fontsize)break;
				if (gamemask == selfchattexts[i].gamenum) {
					for (int j = selfchattexts[i].content.size() - 1; j >= 0; --j) {
						if (rect.y < 10 * OSIZE - 4 * Drawtexts.msg.fontsize)break;
						UpdateTTFTexture(sets.returnfont_O5(), &Drawtexts.msg.text, selfchattexts[i].content[j], { 0,0,0,255 });
						SDL_QueryTexture(Drawtexts.msg.text, NULL, NULL, &rect.w, &rect.h);
						print_portion(rend, Drawtexts.msg.text, rect);
						rect.y -= Drawtexts.msg.fontsize;
					}
				}
				else break;
			}
		}
		else if (charconer.func == 3 && !chattexts.empty()) {
			int gamemask = chattexts[chattexts.size() - 1].gamenum;
			for (int i = chattexts.size() - 1; i >= 0; --i) {
				if (rect.y < 10 * OSIZE - 4 * Drawtexts.msg.fontsize)break;
				if (gamemask == chattexts[i].gamenum) {
					for (int j = chattexts[i].content.size() - 1; j >= 0; --j) {
						if (rect.y < 10 * OSIZE - 4 * Drawtexts.msg.fontsize)break;
						UpdateTTFTexture(sets.returnfont_O5(), &Drawtexts.msg.text, chattexts[i].content[j], { 0,0,0,255 });
						SDL_QueryTexture(Drawtexts.msg.text, NULL, NULL, &rect.w, &rect.h);
						print_portion(rend, Drawtexts.msg.text, rect);
						rect.y -= Drawtexts.msg.fontsize;
					}
				}
				else break;
			}
		}
	}
}

void CHATBAR::TestRBPInChatmsg(RBP rbp, int mod) {
	drawlight = {};
	if (!headmsg.have)return;
	SDL_Rect rect = { 0,0,3 * OSIZE - OSIZE / 3,0 };
	bool tested = false;
	int cont = headmsg.content;
	rect.y = headmsg.length;
	if (charconer.func == 1) {
		if (headmsg.content_value != -1)rect.h = Drawtexts.msg.fontsize * (remtexts[cont].content.size() - headmsg.content_value);
		else rect.h = Drawtexts.msg.fontsize * remtexts[cont].content.size();
		while (rect.y < Drawtexts.msg.rect.y + Drawtexts.msg.rect.h) {
			if (rect.y + rect.h < Drawtexts.msg.rect.y) {
				cont++;
				rect.y += rect.h;
				rect.h = Drawtexts.msg.fontsize * remtexts[cont].content.size();
				continue;
			}
			if (equalRBPs(rbp, rect)) {
				if (remtexts[cont].place.num != -1) {
					if (mod == 2) {
						drawlight.have = true;
						drawlight.rect = rect;
					}
					else if (mod == 1) {
						sets.setDifValueRBP({ sets.returnMapmsg().MAPSIZEX < sets.returnMapmsg().NW ? sets.returnMapmsg().NW - sets.returnMapmsg().MAPSIZEX : 0,
						sets.returnMapmsg().MAPSIZEY < sets.returnMapmsg().NT ? sets.returnMapmsg().NT - sets.returnMapmsg().MAPSIZEY : 0,0 });
						sets.setWinSizeRBP();
						sets.setDRBP({ 3 * OSIZE,0,0 });
						sets.setNRBP({});
						sets.setURBP({});
						RBP place = remtexts[cont].place;
						place.x -= 1;
						place.y -= 1;
						sets.setMapmessage(place);
					}
				}
				break;
			}
			cont++;
			if (cont == remtexts.size())break;
			rect.y += rect.h;
			rect.h = Drawtexts.msg.fontsize * remtexts[cont].content.size();
		}
	}
	else if (charconer.func == 2) {
		if (headmsg.content_value != -1)rect.h = Drawtexts.msg.fontsize * (selfchattexts[cont].content.size() - headmsg.content_value);
		else rect.h = Drawtexts.msg.fontsize * selfchattexts[cont].content.size();
		while (rect.y < Drawtexts.msg.rect.y + Drawtexts.msg.rect.h) {
			if (rect.y + rect.h < Drawtexts.msg.rect.y) {
				cont++;
				rect.y += rect.h;
				rect.h = Drawtexts.msg.fontsize * selfchattexts[cont].content.size();
				continue;
			}
			if (equalRBPs(rbp, rect)) {
				if (selfchattexts[cont].place.num != -1) {
					if (mod == 2) {
						drawlight.have = true;
						drawlight.rect = rect;
					}
					else if (mod == 1) {
						sets.setDifValueRBP({ sets.returnMapmsg().MAPSIZEX < sets.returnMapmsg().NW ? sets.returnMapmsg().NW - sets.returnMapmsg().MAPSIZEX : 0,
						sets.returnMapmsg().MAPSIZEY < sets.returnMapmsg().NT ? sets.returnMapmsg().NT - sets.returnMapmsg().MAPSIZEY : 0,0 });
						sets.setWinSizeRBP();
						sets.setDRBP({ 3 * OSIZE,0,0 });
						sets.setNRBP({});
						sets.setURBP({});
						RBP place = selfchattexts[cont].place;
						place.x -= 1;
						place.y -= 1;
						sets.setMapmessage(place);
					}
				}
				break;
			}
			cont++;
			if (cont == selfchattexts.size())break;
			rect.y += rect.h;
			rect.h = Drawtexts.msg.fontsize * selfchattexts[cont].content.size();
		}
	}
	else if (charconer.func == 3) {
		if (headmsg.content_value != -1)rect.h = Drawtexts.msg.fontsize * (chattexts[cont].content.size() - headmsg.content_value);
		else rect.h = Drawtexts.msg.fontsize * chattexts[cont].content.size();
		while (rect.y < Drawtexts.msg.rect.y + Drawtexts.msg.rect.h) {
			if (rect.y + rect.h < Drawtexts.msg.rect.y) {
				cont++;
				rect.y += rect.h;
				rect.h = Drawtexts.msg.fontsize * chattexts[cont].content.size();
				continue;
			}
			if (equalRBPs(rbp, rect)) {
				if (chattexts[cont].place.num != -1) {
					if (mod == 2) {
						drawlight.have = true;
						drawlight.rect = rect;
					}
					else if (mod == 1) {
						sets.setDifValueRBP({ sets.returnMapmsg().MAPSIZEX < sets.returnMapmsg().NW ? sets.returnMapmsg().NW - sets.returnMapmsg().MAPSIZEX : 0,
						sets.returnMapmsg().MAPSIZEY < sets.returnMapmsg().NT ? sets.returnMapmsg().NT - sets.returnMapmsg().MAPSIZEY : 0,0 });
						sets.setWinSizeRBP();
						sets.setDRBP({ 3 * OSIZE,0,0 });
						sets.setNRBP({});
						sets.setURBP({});
						RBP place = chattexts[cont].place;
						place.x -= 1;
						place.y -= 1;
						sets.setMapmessage(place);
					}
				}
				break;
			}
			cont++;
			if (cont == chattexts.size())break;
			rect.y += rect.h;
			rect.h = Drawtexts.msg.fontsize * chattexts[cont].content.size();
		}
	}
}
void CHATBAR::SetChatMsg(SDL_Renderer* rend) {
	Drawtexts.msg.text = SDL_CreateTexture(rend, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, (int)(2 * OSIZE + OSIZE / 3 * 2), Drawtexts.msg.fontsize);
	SDL_SetTextureBlendMode(Drawtexts.msg.text, SDL_BLENDMODE_BLEND);
}

//检测聊天框功能按钮
void CHATBAR::TestCharbarFuncs(SDL_Renderer* rend, RBP rbp, int wheel) {
	if (charconer.open && charconer.slidingbar.returnhave() && wheel && equalRBPs(rbp, Drawtexts.msg.rect)) {
		std::lock_guard<std::mutex>lock(Lock);
		charconer.slidingbar.setDTH_b2(wheel);
		if (charconer.open && equalRBPs(rbp, Drawtexts.msg.rect)) TestRBPInChatmsg(rbp, 2);
		return;
	}
	if (rbp.num == 1) {
		if (rbp.x > 3 * OSIZE && charconer.funcmod) {
			musicer.playsound(4);
			int mod = charconer.func;
			if (mod == 1) mod = 2;
			RBP r = { sets.returnURBP().x + 1,sets.returnURBP().y + 1,0 };
			if (charconer.funcmod == 1) {
				r.num = 1;
				PushChar("进攻坐标:(" + to_string(r.x) + "," + to_string(r.y) + ")", mod, 1, r);
			}
			else if (charconer.funcmod == 2) {
				r.num = 2;
				PushChar("防守坐标:(" + to_string(r.x) + "," + to_string(r.y) + ")", mod, 1, r);
			}
			else if (charconer.funcmod == 3) PushChar("标记坐标:(" + to_string(r.x) + "," + to_string(r.y) + ")", mod, 1, r);
		}
		if (charconer.open) {
			std::lock_guard<std::mutex>lock(Lock);
			if (rbp.y > 6 * OSIZE && rbp.y < 6 * OSIZE + OSIZE / 3) {
				if (rbp.x > 0 && rbp.x <= OSIZE / 3) {
					musicer.playsound(1);
					if (charconer.funcmod == 1)charconer.funcmod = 0;
					else charconer.funcmod = 1;
				}
				else if (rbp.x > OSIZE / 3 && rbp.x <= OSIZE / 3 * 2) {
					musicer.playsound(1);
					if (charconer.funcmod == 2)charconer.funcmod = 0;
					else charconer.funcmod = 2;
				}
				else if (rbp.x > OSIZE / 3 * 2 && rbp.x <= OSIZE / 3 * 3) {
					musicer.playsound(1);
					if (charconer.funcmod == 3)charconer.funcmod = 0;
					else charconer.funcmod = 3;
				}
				if (rbp.x > 3 * OSIZE - OSIZE / 3 * 5 && rbp.x <= 3 * OSIZE - OSIZE / 3 * 4) {
					musicer.playsound(1);
					charconer.Drawall = !charconer.Drawall;
					charconer.slidingbar.clearmsg();
				}
				else if (rbp.x > 3 * OSIZE - OSIZE / 3 * 4 && rbp.x <= 3 * OSIZE - OSIZE / 3 * 3) {
					musicer.playsound(1);
					charconer.SetFunc(1);
					if (!charconer.slidingbar.returnhave()) {
						int value = GetCharsSize(charconer.func);
						if (value * Drawtexts.msg.fontsize > Drawtexts.msg.rect.h) SetSlidingbar(value * Drawtexts.msg.fontsize);
					}
				}
				else if (rbp.x > 3 * OSIZE - OSIZE / 3 * 3 && rbp.x <= 3 * OSIZE - OSIZE / 3 * 2) {
					musicer.playsound(1);
					charconer.SetFunc(2);
					if (!charconer.slidingbar.returnhave()) {
						int value = GetCharsSize(charconer.func);
						if (value * Drawtexts.msg.fontsize > Drawtexts.msg.rect.h) SetSlidingbar(value * Drawtexts.msg.fontsize);
					}
				}
				else if (rbp.x > 3 * OSIZE - OSIZE / 3 * 2 && rbp.x <= 3 * OSIZE - OSIZE / 3) {
					musicer.playsound(1);
					charconer.SetFunc(3);
					if (!charconer.slidingbar.returnhave()) {
						int value = GetCharsSize(charconer.func);
						if (value * Drawtexts.msg.fontsize > Drawtexts.msg.rect.h) SetSlidingbar(value * Drawtexts.msg.fontsize);
					}
				}
				else if (rbp.x > 3 * OSIZE - OSIZE / 3 && rbp.x <= 3 * OSIZE) {
					musicer.playsound(1);
					charconer.open = !charconer.open;
					charconer.slidingbar.clearmsg();
				}
			}
			if (equalRBPs(rbp, Drawtexts.msg.rect)) {
				musicer.playsound(1);
				TestRBPInChatmsg(rbp, 1);
			}
			if (charconer.func == 2 || charconer.func == 3) {
				if (equalRBPs(rbp, { 0,10 * OSIZE - OSIZE / 3,3 * OSIZE,OSIZE / 3 })) {
					musicer.playsound(1);
					charconer.print_in = true;
					textedt.SetInputBegin(1);
				}
				else if (charconer.print_in) {
					charconer.print_in = false;
					textedt.StopInput();
					textedt.ClearInput();
				}
			}
			if (charconer.slidingbar.returnhave() && charconer.slidingbar.chargeMouserbp(rbp)) charconer.mousemove = true;
		}
		else {
			std::lock_guard<std::mutex>lock(Lock);
			if (rbp.y > 9 * OSIZE && rbp.y < 9 * OSIZE + OSIZE / 3) {
				if (rbp.x > 0 && rbp.x <= OSIZE / 3) {
					musicer.playsound(1);
					if (charconer.funcmod == 1)charconer.funcmod = 0;
					else charconer.funcmod = 1;
				}
				else if (rbp.x > OSIZE / 3 && rbp.x <= OSIZE / 3 * 2) {
					musicer.playsound(1);
					if (charconer.funcmod == 2)charconer.funcmod = 0;
					else charconer.funcmod = 2;
				}
				else if (rbp.x > OSIZE / 3 * 2 && rbp.x <= OSIZE / 3 * 3) {
					musicer.playsound(1);
					if (charconer.funcmod == 3)charconer.funcmod = 0;
					else charconer.funcmod = 3;
				}
				if (rbp.x > 3 * OSIZE - OSIZE / 3 * 4 && rbp.x <= 3 * OSIZE - OSIZE / 3 * 3) {
					musicer.playsound(1);
					charconer.SetFunc(1);
				}
				else if (rbp.x > 3 * OSIZE - OSIZE / 3 * 3 && rbp.x <= 3 * OSIZE - OSIZE / 3 * 2) {
					musicer.playsound(1);
					charconer.SetFunc(2);
				}
				else if (rbp.x > 3 * OSIZE - OSIZE / 3 * 2 && rbp.x <= 3 * OSIZE - OSIZE / 3) {
					musicer.playsound(1);
					charconer.SetFunc(3);
				}
				else if (rbp.x > 3 * OSIZE - OSIZE / 3 && rbp.x <= 3 * OSIZE) {
					musicer.playsound(1);
					charconer.open = !charconer.open;
					charconer.Drawall = true;
					if (!charconer.slidingbar.returnhave()) {
						int value = GetCharsSize(charconer.func);
						if (value * Drawtexts.msg.fontsize > Drawtexts.msg.rect.h) {
							SetSlidingbar(value * Drawtexts.msg.fontsize);
							charconer.slidingbar.SetLwinToDown();
						}
					}
				}
			}
		}
	}
	else if (rbp.num == 2) {
		std::lock_guard<std::mutex>lock(Lock);
		if (charconer.mousemove) {
			charconer.slidingbar.setDTH(true, rbp.y);
		}
		if (charconer.open && equalRBPs(rbp, Drawtexts.msg.rect)) TestRBPInChatmsg(rbp, 2);
		else drawlight = {};
	}
	else if (rbp.num == 3) {
		std::lock_guard<std::mutex>lock(Lock);
		if (charconer.mousemove) {
			charconer.slidingbar.setDTH(false);
			charconer.mousemove = !charconer.mousemove;
		}
	}
}
//绘制聊天框
void CHATBAR::DrawChats(SDL_Renderer* rend) {
	std::lock_guard<std::mutex>lock(Lock);
	SDL_Rect rect = { 0,9 * OSIZE,OSIZE / 3,OSIZE / 3 };
	SDL_Rect recs = { 0,9 * OSIZE,OSIZE / 3,OSIZE / 3 };
	if (charconer.open) {
		rect.x = 3 * OSIZE - OSIZE / 3 * 5;
		recs.y = rect.y = 6 * OSIZE;
		if (charconer.funcmod == 1)Drawpng(rend, ChatbarFuncsButton[1], recs);
		else Drawpng(rend, ChatbarFuncsButton[0], recs);
		recs.x += OSIZE / 3;
		if (charconer.funcmod == 2)Drawpng(rend, ChatbarFuncsButton[3], recs);
		else Drawpng(rend, ChatbarFuncsButton[2], recs);
		recs.x += OSIZE / 3;
		if (charconer.funcmod == 3)Drawpng(rend, ChatbarFuncsButton[5], recs);
		else Drawpng(rend, ChatbarFuncsButton[4], recs);

		if (charconer.Drawall)Drawpng(rend, RemindPhoto[9], rect);
		else Drawpng(rend, RemindPhoto[8], rect);
		rect.x += OSIZE / 3;
		if (charconer.func == 1)Drawpng(rend, RemindPhoto[3], rect);
		else Drawpng(rend, RemindPhoto[2], rect);
		rect.x += OSIZE / 3;
		if (charconer.func == 2)Drawpng(rend, RemindPhoto[5], rect);
		else Drawpng(rend, RemindPhoto[4], rect);
		rect.x += OSIZE / 3;
		if (charconer.func == 3)Drawpng(rend, RemindPhoto[7], rect);
		else Drawpng(rend, RemindPhoto[6], rect);
		rect.x += OSIZE / 3;
		Drawpng(rend, RemindPhoto[0], rect);
		charconer.slidingbar.DrawSlidingbar(rend);
		if (drawlight.have) print_portion(rend, img_LightBK, drawlight.rect);
		if (charconer.func != 1) Drawline(rend, OSIZE / 4, { 0,10 * OSIZE - OSIZE / 8,0 }, { 3 * OSIZE ,10 * OSIZE - OSIZE / 8,0 }, { 0,0,0,255 });
	}
	else {
		if (charconer.funcmod == 1)Drawpng(rend, ChatbarFuncsButton[1], recs);
		else Drawpng(rend, ChatbarFuncsButton[0], recs);
		recs.x += OSIZE / 3;
		if (charconer.funcmod == 2)Drawpng(rend, ChatbarFuncsButton[3], recs);
		else Drawpng(rend, ChatbarFuncsButton[2], recs);
		recs.x += OSIZE / 3;
		if (charconer.funcmod == 3)Drawpng(rend, ChatbarFuncsButton[5], recs);
		else Drawpng(rend, ChatbarFuncsButton[4], recs);

		rect.x = 3 * OSIZE - OSIZE / 3 * 4;
		if (charconer.func == 1)Drawpng(rend, RemindPhoto[3], rect);
		else Drawpng(rend, RemindPhoto[2], rect);
		rect.x += OSIZE / 3;
		if (charconer.func == 2)Drawpng(rend, RemindPhoto[5], rect);
		else Drawpng(rend, RemindPhoto[4], rect);
		rect.x += OSIZE / 3;
		if (charconer.func == 3)Drawpng(rend, RemindPhoto[7], rect);
		else Drawpng(rend, RemindPhoto[6], rect);
		rect.x += OSIZE / 3;
		Drawpng(rend, RemindPhoto[1], rect);
		SDL_Rect rects = { 0,OSIZE / 3 - OSIZE / 5,Drawtexts.msg.rect.w,OSIZE - OSIZE / 3 };
		rect = { 0,9 * OSIZE + OSIZE / 3,Drawtexts.msg.rect.w,OSIZE / 3 * 2 };
	}
	FlashChats(rend);
}
//将聊天内容添加到数组中(玩家聊天输入与消息提示输入)
RBP CHATBAR::TestRBPInString(string str) {
	RBP rbp = {};
	bool left = false;
	bool muddle = false;
	bool right = false;
	string x = {}, y = {};
	for (char& c : str) {
		if (left) {
			if ((c == ')') && muddle) { right = true; break; }
			if (c == ',') {
				if (muddle) { x.clear(); y.clear(); break; }
				else { muddle = true; continue; }
			}
			if (!muddle) {
				if (c >= '0' && c <= '9')x += c;
				else { x.clear(); break; }
			}
			else {
				if (c >= '0' && c <= '9')y += c;
				else { y.clear(); break; }
			}
		}
		if (c == '(') { left = true; continue; }
	}
	if (right) {
		if (!x.empty() && !y.empty()) {
			rbp.x = stoi(UTG(x));
			rbp.y = stoi(UTG(y));
			rbp.num = 0;
			if (rbp.x < 1 || rbp.x > sets.returnMapmsg().MAPSIZEX || rbp.y < 1 || rbp.y > sets.returnMapmsg().MAPSIZEY) rbp.num = -1;
		}
	}
	return rbp;
}
void CHATBAR::GetChars() {
	std::lock_guard<std::mutex>lock(Lock);
	string str = textedt.returnTextstr();
	textedt.ClearInput();
	if (str.empty())return;
	str = u8"[您]:" + str;
	if (charconer.func == 2) {
		TestChatGamenumMask(charconer.func);
		remindmsg rm;
		rm.place = TestRBPInString(str);
		rm.content = textedt.CatStrings_utf8(str, Drawtexts.msg.rect.w, Drawtexts.msg.fontsize);
		rm.gamenum = numOfgame;
		if (!selfchattexts.empty()) rm.mask = selfchattexts[selfchattexts.size() - 1].mask + selfchattexts[selfchattexts.size() - 1].content.size();
		else rm.mask = 0;
		selfchattexts.emplace_back(rm);
		if (selfchattexts.size() > 5000)selfchattexts.pop_back();
		Drawtexts.selfsum += rm.content.size();
		if (charconer.func == 2) {
			if (charconer.Drawall) {
				if (!charconer.slidingbar.returnhave()) {
					if (Drawtexts.selfsum * Drawtexts.msg.fontsize > Drawtexts.msg.rect.h) SetSlidingbar(Drawtexts.selfsum * Drawtexts.msg.fontsize);
				}
				else {
					charconer.slidingbar.setLWinhigh(Drawtexts.msg.rect.h * Drawtexts.msg.rect.h / (Drawtexts.selfsum * Drawtexts.msg.fontsize));
					charconer.slidingbar.SetLwinToDown();
				}
			}
			else {
				int a = 0, b = 0;
				TestDrawallChatnumMask(a, b);
				charconer.slidingbar.setLWinhigh(Drawtexts.msg.rect.h * Drawtexts.msg.rect.h / (b * Drawtexts.msg.fontsize));
				charconer.slidingbar.SetLwinToDown();
			}
		}
	}
	else if (charconer.func == 3) {
		TestChatGamenumMask(charconer.func);
		charmsg cm;
		cm.place = TestRBPInString(str);
		cm.content = textedt.CatStrings_utf8(str, Drawtexts.msg.rect.w, Drawtexts.msg.fontsize);
		cm.frimask = 1;
		cm.gamenum = numOfgame;
		if (!chattexts.empty()) cm.mask = chattexts[chattexts.size() - 1].mask + chattexts[chattexts.size() - 1].content.size();
		else cm.mask = 0;
		chattexts.emplace_back(cm);
		if (chattexts.size() > 5000)chattexts.pop_back();
		Drawtexts.chatsum += cm.content.size();
		if (charconer.func == 3) {
			if (charconer.Drawall) {
				if (!charconer.slidingbar.returnhave()) {
					if (Drawtexts.chatsum * Drawtexts.msg.fontsize > Drawtexts.msg.rect.h) SetSlidingbar(Drawtexts.chatsum * Drawtexts.msg.fontsize);
				}
				else {
					charconer.slidingbar.setLWinhigh(Drawtexts.msg.rect.h * Drawtexts.msg.rect.h / (Drawtexts.chatsum * Drawtexts.msg.fontsize));
					charconer.slidingbar.SetLwinToDown();
				}
			}
			else {
				int a = 0, b = 0;
				TestDrawallChatnumMask(a, b);
				charconer.slidingbar.setLWinhigh(Drawtexts.msg.rect.h * Drawtexts.msg.rect.h / (b * Drawtexts.msg.fontsize));
				charconer.slidingbar.SetLwinToDown();
			}
		}
	}
}
void CHATBAR::PushChar(string str, int mod, int frimask, RBP rbp) {
	std::lock_guard<std::mutex>lock(Lock);
	if (mod == 1) {
		TestChatGamenumMask(mod);
		str = u8"[c]:" + str;
		remindmsg rm;
		rm.content = textedt.CatStrings_utf8(str, Drawtexts.msg.rect.w, Drawtexts.msg.fontsize);
		rm.place = rbp;
		rm.gamenum = numOfgame;
		if (!remtexts.empty()) rm.mask = remtexts[remtexts.size() - 1].mask + remtexts[remtexts.size() - 1].content.size();
		else rm.mask = 0;
		remtexts.emplace_back(rm);
		Drawtexts.remindsum += rm.content.size();
		if (charconer.func == 1) {
			if (charconer.Drawall) {
				if (!charconer.slidingbar.returnhave()) {
					if (Drawtexts.remindsum * Drawtexts.msg.fontsize > Drawtexts.msg.rect.h) SetSlidingbar(Drawtexts.remindsum * Drawtexts.msg.fontsize);
				}
				else {
					charconer.slidingbar.setLWinhigh(Drawtexts.msg.rect.h * Drawtexts.msg.rect.h / (Drawtexts.remindsum * Drawtexts.msg.fontsize));
					charconer.slidingbar.SetLwinToDown();
				}
			}
			else {
				int a = 0, b = 0;
				TestDrawallChatnumMask(a, b);
				if (b) charconer.slidingbar.setLWinhigh(Drawtexts.msg.rect.h * Drawtexts.msg.rect.h / (b * Drawtexts.msg.fontsize));
				charconer.slidingbar.SetLwinToDown();
			}
		}
	}
	else if (mod == 2) {
		TestChatGamenumMask(mod);
		str = u8"[您]:" + str;
		remindmsg rm;
		rm.place = TestRBPInString(str);
		rm.content = textedt.CatStrings_utf8(str, Drawtexts.msg.rect.w, Drawtexts.msg.fontsize);
		rm.gamenum = numOfgame;
		if (!selfchattexts.empty()) rm.mask = selfchattexts[selfchattexts.size() - 1].mask + selfchattexts[selfchattexts.size() - 1].content.size();
		else rm.mask = 0;
		selfchattexts.emplace_back(rm);
		if (selfchattexts.size() > 5000)selfchattexts.pop_back();
		Drawtexts.selfsum += rm.content.size();
		if (charconer.func == 2) {
			if (charconer.Drawall) {
				if (!charconer.slidingbar.returnhave()) {
					if (Drawtexts.selfsum * Drawtexts.msg.fontsize > Drawtexts.msg.rect.h) SetSlidingbar(Drawtexts.selfsum * Drawtexts.msg.fontsize);
				}
				else {
					charconer.slidingbar.setLWinhigh(Drawtexts.msg.rect.h * Drawtexts.msg.rect.h / (Drawtexts.selfsum * Drawtexts.msg.fontsize));
					charconer.slidingbar.SetLwinToDown();
				}
			}
			else {
				int a = 0, b = 0;
				TestDrawallChatnumMask(a, b);
				if (b) charconer.slidingbar.setLWinhigh(Drawtexts.msg.rect.h * Drawtexts.msg.rect.h / (b * Drawtexts.msg.fontsize));
				charconer.slidingbar.SetLwinToDown();
			}
		}
	}
	else if (mod == 3) {
		TestChatGamenumMask(mod);
		str = u8"[p" + to_string(frimask) + u8"]:" + str;
		charmsg cm;
		cm.content = textedt.CatStrings_utf8(str, Drawtexts.msg.rect.w, Drawtexts.msg.fontsize);
		cm.frimask = frimask;
		cm.place = rbp;
		cm.gamenum = numOfgame;
		if (!chattexts.empty()) cm.mask = chattexts[chattexts.size() - 1].mask + chattexts[chattexts.size() - 1].content.size();
		else cm.mask = 0;
		chattexts.emplace_back(cm);
		if (chattexts.size() > 5000)chattexts.pop_back();
		Drawtexts.chatsum += cm.content.size();
		if (charconer.func == 3) {
			if (charconer.Drawall) {
				if (!charconer.slidingbar.returnhave()) {
					if (Drawtexts.chatsum * Drawtexts.msg.fontsize > Drawtexts.msg.rect.h) SetSlidingbar(Drawtexts.chatsum * Drawtexts.msg.fontsize);
				}
				else {
					charconer.slidingbar.setLWinhigh(Drawtexts.msg.rect.h * Drawtexts.msg.rect.h / (Drawtexts.chatsum * Drawtexts.msg.fontsize));
					charconer.slidingbar.SetLwinToDown();
				}
			}
			else {
				int a = 0, b = 0;
				TestDrawallChatnumMask(a, b);
				if (b) charconer.slidingbar.setLWinhigh(Drawtexts.msg.rect.h * Drawtexts.msg.rect.h / (b * Drawtexts.msg.fontsize));
				charconer.slidingbar.SetLwinToDown();
			}
		}
	}
}
//跳转游戏画面到事件发生位置
void CHATBAR::JumpToPlace(int num) {

}

bool CHATBAR::TestCharbarOpen() {
	return charconer.open;
}
bool CHATBAR::TestCharbarInput() {
	return charconer.print_in;
}

vector<RBP> CHATBAR::GetToPlaces() {
	vector<RBP>masks = {};
	for (int i = chattexts.size() - 1; i >= 0; --i) {
		if (chattexts[i].gamenum == numOfgame) {
			if (chattexts[i].frimask == sets.returnSelfmask() && chattexts[i].place.num != -1) {
				if (chattexts[i].place.num > 0)masks.emplace_back(chattexts[i].place);
			}
		}
		else break;
	}
	return masks;
}

void CHATBAR::DestroyChatMsgs() {
	if (Drawtexts.msg.text)SDL_DestroyTexture(Drawtexts.msg.text);
	remtexts.clear();
	selfchattexts.clear();
	chattexts.clear();
	charconer.ClearInput();
	charconer = {};
	headmsg = {};
	Drawtexts = {};
}

void CHATBAR::SaveChats(ofstream& ofs) {
	size_t size = remtexts.size();
	ofs.write((const char*)&size, sizeof(size));
	for (const remindmsg& rem : remtexts) rem.Save(ofs);

	size = selfchattexts.size();
	ofs.write((const char*)&size, sizeof(size));
	for (const remindmsg& sel : selfchattexts) sel.Save(ofs);

	size = chattexts.size();
	ofs.write((const char*)&size, sizeof(size));
	for (const charmsg& cht : chattexts) cht.Save(ofs);

	Drawtexts.Save(ofs);
}
void CHATBAR::LoadChats(ifstream& ifs) {
	size_t size;
	ifs.read((char*)&size, sizeof(size));
	remtexts.resize(size);
	for (remindmsg& rem : remtexts) rem.Load(ifs);

	ifs.read((char*)&size, sizeof(size));
	selfchattexts.resize(size);
	for (remindmsg& sel : selfchattexts) sel.Load(ifs);

	ifs.read((char*)&size, sizeof(size));
	chattexts.resize(size);
	for (charmsg& cht : chattexts) cht.Load(ifs);

	Drawtexts.Load(ifs);
}
