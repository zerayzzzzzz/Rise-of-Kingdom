#pragma once
#include"全局链接器.h"


void MORE_BUTTONS_ANDSETTING::SLID::SetSlid(int allH) {
	slidingbar.setBKWinmsg({ drawrect.x + 6 * OSIZE - OSIZE / 6,drawrect.y,0 }, OSIZE / 8, drawrect.h, { 0,0,0,255 });
	slidingbar.setLWinmsg({ drawrect.x + 6 * OSIZE - OSIZE / 6,drawrect.y,0 }, OSIZE / 8, drawrect.h * drawrect.h / allH, { 255, 255, 255, 255 });
	slidingbar.sethave();
}
void MORE_BUTTONS_ANDSETTING::SLID::SetMsg() {
	mask = 1;
	SDL_Rect recs = {};
	SDL_QueryTexture(img_Operation, NULL, NULL, &recs.w, &recs.h);
	int h = drawrect.w * recs.h / recs.w;
	if (!slidingbar.returnhave() && h > drawrect.h)SetSlid(h);
	pngrect = recs;
	retio = (float)drawrect.w / (float)recs.w;
}
void MORE_BUTTONS_ANDSETTING::SLID::ClearSlid() {
	slidingbar.clearmsg();
	mouse_move = false;
	mask = 0;
	pngrect = {};
}
void MORE_BUTTONS_ANDSETTING::SLID::print_portion(SDL_Renderer* rend, SDL_Texture* tex) {
	if (slidingbar.returnhave()) {
		SDL_Rect drawpng = pngrect;
		drawpng.h = drawrect.h / retio;
		drawpng.y = (drawrect.y - slidingbar.returnPrintPlace({ drawrect.x,drawrect.y,0 }, pngrect.h * retio).y) / retio;
		Drawpng(rend, tex, drawpng, drawrect);
	}
	else {
		SDL_Rect draw = drawrect;
		draw.h = pngrect.h * retio;
		Drawpng(rend, tex, draw);
	}
}

void MORE_BUTTONS_ANDSETTING::SetActions::set(SDL_Renderer* rend, TTF_Font* font_2, TTF_Font* font_3, SDL_Rect _drawrect, SDL_Rect _yes, SDL_Rect _no, SDL_Rect _text, SDL_Rect _option) {
	SetTests(rend, font_2, font_3);
	drawrect = _drawrect;
	yes = _yes;
	no = _no;
	text = _text;
	option = _option;
}
void MORE_BUTTONS_ANDSETTING::SetActions::SetTests(SDL_Renderer* rend, TTF_Font* font_2, TTF_Font* font_3) {
	DestroyRes();
	vector<string>strs = { u8"确认",u8"是",u8"否" };
	for (int i = 0; i < strs.size(); ++i) {
		if (strs[i].empty())continue;
		SDL_Texture* text = nullptr;
		if (i == 0)SetTTFTexture(rend, font_2, &text, strs[i]);
		else SetTTFTexture(rend, font_3, &text, strs[i]);
		texts.emplace_back(text);
	}
}
void MORE_BUTTONS_ANDSETTING::SetActions::ClearStation() { mod_Flash = 0; flash_music_path = sec_warnning = y = n = false; }
void MORE_BUTTONS_ANDSETTING::SetActions::DestroyRes() { for (int i = 0; i < texts.size(); ++i)if (texts[i])SDL_DestroyTexture(texts[i]); texts.clear(); }
void MORE_BUTTONS_ANDSETTING::SetActions::DrawSecAffirmPanel(SDL_Renderer* rend, TTF_Font* font_4) {
	Drawpng(rend, img_9, drawrect);
	if (y)Drawpng(rend, img_more_button[4], yes);
	else Drawpng(rend, img_more_button[3], yes);
	if (n)Drawpng(rend, img_more_button[4], no);
	else Drawpng(rend, img_more_button[3], no);
	for (int i = 0; i < texts.size(); ++i) {
		if (i == 0)Drawprint_Quick(rend, texts[i], text);
		else if (i == 1)Drawprint_Quick(rend, texts[i], yes);
		else if (i == 2)Drawprint_Quick(rend, texts[i], no);
	}
	if (mod_Flash == 1)Drawprint(rend, font_4, "重置关卡进度", option, { 0,0,0,255 });
	else if (mod_Flash == 2)Drawprint(rend, font_4, "清空游戏记录", option, { 0,0,0,255 });
	else if (mod_Flash == 3)Drawprint(rend, font_4, "重置所有设置", option, { 0,0,0,255 });
}
int MORE_BUTTONS_ANDSETTING::SetActions::TestClick(RBP rbp) {
	y = n = false;
	if (rbp.num == 1) {
		musicer.playsound(1);
		if (equalRBPs(rbp, yes))return 1;
		else if (equalRBPs(rbp, no))return 2;
	}
	else if (rbp.num == 2) {
		if (equalRBPs(rbp, yes))y = true;
		else if (equalRBPs(rbp, no))n = true;
	}
	return 0;
}

void MORE_BUTTONS_ANDSETTING::setbutton(SDL_Renderer* rend, TTF_Font* font_O3, TTF_Font* font_O4, TTF_Font* font_O5, buttonmessage bm) {
	ButtonMessage BM;
	for (int i = 0; i < bm.strs.size(); ++i) {
		if (!bm.strs[i].empty()) {
			for (int j = 0; j < bm.strs[i].size(); ++j) {
				if (bm.strs[i][j].empty()) continue;
				SDL_Texture* text = nullptr;
				while (!text) {
					if (i == 0) SetTTFTexture(rend, font_O3, &text, bm.strs[i][j]);
					else if (i == 1) SetTTFTexture(rend, font_O5, &text, bm.strs[i][j]);
					else  SetTTFTexture(rend, font_O4, &text, bm.strs[i][j]);
				}
				if (i == 0)BM.text = text;
				else if (i == 1)BM.text_other.emplace_back(text);
				else if (i == 2)BM.text_option.emplace_back(text);
			}
		}
	}
	BM.message.funcstate = bm.funcstate;
	BM.message.function = bm.funckind;
	BM.message.buttonkind = bm.buttonkind;
	buttonmsg.emplace_back(BM);
}
void MORE_BUTTONS_ANDSETTING::SetButtonsRects(SDL_Rect rec, settings_msg& sm) {
	SDL_Rect rect = rec;
	string kind = "";
	for (int i = 0; i < buttonmsg.size(); ++i) {
		if (kind != buttonmsg[i].message.function) {
			rect = rec;
			rect.x += OSIZE / 10;
			rect.y += OSIZE / 10;
			kind = buttonmsg[i].message.function;
		}
		int w = 0, h = 0;
		SDL_QueryTexture(buttonmsg[i].text, NULL, NULL, &w, &h);
		rect.w = w; rect.h = h;
		buttonmsg[i].text_rect = rect;
		if (kind == "画面") {
			if (buttonmsg[i].message.buttonkind == 1)buttonmsg[i].button_rect = { rect.x + w + OSIZE / 10,rect.y + (h - OSIZE / 4) / 2,OSIZE / 4,OSIZE / 4 };
			else if (buttonmsg[i].message.buttonkind == 3)buttonmsg[i].button_rect = { rect.x + w + OSIZE / 10,rect.y + (h - OSIZE / 4) / 2,OSIZE,OSIZE / 4 };
		}
		else if (kind == "音频") {
			if (buttonmsg[i].message.buttonkind == 2) {
				buttonmsg[i].button_rect = { rect.x + w + OSIZE / 10,rect.y + (h - OSIZE / 4) / 2,2 * OSIZE,OSIZE / 4 };
				if (buttonmsg[i].message.funcstate == 1) {
					buttonmsg[i].lbutton_rect = { rect.x + w + OSIZE / 10 + (buttonmsg[i].button_rect.w - OSIZE / 4) * sm.musicValue / 100,
					rect.y + (h - OSIZE / 4) / 2 ,OSIZE / 4 ,OSIZE / 4 };
				}
				else if (buttonmsg[i].message.funcstate == 3) {
					buttonmsg[i].lbutton_rect = { rect.x + w + OSIZE / 10 + (buttonmsg[i].button_rect.w - OSIZE / 4) * sm.soundValue / 100,
					rect.y + (h - OSIZE / 4) / 2 ,OSIZE / 4 ,OSIZE / 4 };
				}
			}
			else if (buttonmsg[i].message.buttonkind == 1) buttonmsg[i].button_rect = { rect.x + w + OSIZE / 10,rect.y + (h - OSIZE / 4) / 2,OSIZE / 4,OSIZE / 4 };
		}
		else if (kind == "游戏") {
			buttonmsg[i].button_rect = { rect.x + w + OSIZE / 10,rect.y + (h - OSIZE / 4) / 2,OSIZE / 4,OSIZE / 4 };
		}
		else if (kind == "配置") {
			if (buttonmsg[i].message.buttonkind == 3)buttonmsg[i].button_rect = { rect.x + w + OSIZE / 10,rect.y + (h - OSIZE / 4) / 2,OSIZE,OSIZE / 4 };
			else if (buttonmsg[i].message.buttonkind == 4)buttonmsg[i].button_rect = { buttonmsg[i].text_rect.x,buttonmsg[i].text_rect.y,2 * OSIZE,OSIZE / 3 };
			else if (buttonmsg[i].message.buttonkind == 5) {
				buttonmsg[i].button_rect = { rect.x + OSIZE / 4 * 2,rect.y + (int)((OSIZE / 5 + 1) * buttonmsg[i].text_other.size()) + 2 + h + 2,(int)(6.5 * OSIZE) ,OSIZE / 4 };
				rect.y += OSIZE / 3;
			}
		}
		else if (kind == "教程") {
			buttonmsg[i].button_rect = buttonmsg[i].text_rect;
			buttonmsg[i].button_rect.w = buttonmsg[i].text_rect.w = OSIZE;
		}
		rect.y += h + 2;
		if (!buttonmsg[i].text_other.empty()) {
			if (buttonmsg[i].text_other.size() == 1) {
				buttonmsg[i].text_other_rect = { rect.x + OSIZE / 4 * 2,rect.y ,0,0 };
				SDL_QueryTexture(buttonmsg[i].text_other[0], NULL, NULL, NULL, &h);
				h += 1;
			}
			else {
				for (int i = 0; i < buttonmsg[i].text_other.size(); ++i) {
					if (i == 1) {
						SDL_QueryTexture(buttonmsg[i].text_other[i], NULL, NULL, NULL, &h);
						h = (h + 1) * buttonmsg[i].text_other.size();
						break;
					}
					if (i == 0)buttonmsg[i].text_other_rect = { rect.x + OSIZE / 4 * 2,rect.y ,0,0 };
				}
			}
			if (kind == "配置" && buttonmsg[i].message.buttonkind == 5)buttonmsg[i].text_other_rect = { rect.x + OSIZE / 4 * 2,buttonmsg[i].text_rect.y + OSIZE / 3 + 2,0,0 };
		}
		else h = 0;
		rect.y += h + 2;
	}
}
void MORE_BUTTONS_ANDSETTING::SetButtonsStation(settings_msg& sm) {
	for (int i = 0; i < buttonmsg.size(); ++i) {
		if (buttonmsg[i].message.function == "画面") {
			if (buttonmsg[i].message.funcstate == 1) {
				buttonmsg[i].clicked.value = sm.win_mod;
				if (buttonmsg[i].clicked.value == 1) {
					if (sm.win_Flag) {
						for (int n = 0; n < buttonmsg.size(); ++n) {
							if (buttonmsg[n].message.function == "画面" && buttonmsg[n].message.funcstate == 3) {
								buttonmsg[n].clicked.stop = true;
								buttonmsg[n].clicked.open = false;
								for (int j = 0; j < buttonmsg.size(); ++j) {
									if (buttonmsg[j].message.function == "画面" && buttonmsg[j].message.funcstate == 2) {
										buttonmsg[j].clicked.stop = true;
										buttonmsg[j].clicked.open = false;
										break;
									}
								}
								break;
							}
						}
					}
				}
			}
			else if (buttonmsg[i].message.funcstate == 2) {
				buttonmsg[i].clicked.open = sm.win_changed_size;
			}
			else if (buttonmsg[i].message.funcstate == 3) {
				buttonmsg[i].clicked.open = sm.win_Flag;
				if (buttonmsg[i].clicked.open) {
					for (int n = 0; n < buttonmsg.size(); ++n) {
						if (buttonmsg[n].message.function == "画面" && buttonmsg[n].message.funcstate == 2) {
							buttonmsg[n].clicked.stop = true;
							buttonmsg[n].clicked.open = false;
							break;
						}
					}
				}
				else {
					for (int n = 0; n < buttonmsg.size(); ++n) {
						if (buttonmsg[n].message.function == "画面" && buttonmsg[n].message.funcstate == 2) {
							buttonmsg[n].clicked.stop = false;
							break;
						}
					}
				}
			}
			else if (buttonmsg[i].message.funcstate == 4) {
				buttonmsg[i].clicked.open = sm.GPUused;
				if (buttonmsg[i].clicked.open) {
					for (int n = 0; n < buttonmsg.size(); ++n) {
						if (buttonmsg[n].message.function == "画面" && buttonmsg[n].message.funcstate == 6) {
							buttonmsg[n].clicked.stop = false;
							buttonmsg[n].clicked.open = true;
							for (int j = 0; j < buttonmsg.size(); ++j) {
								if (buttonmsg[j].message.function == "画面" && buttonmsg[j].message.funcstate == 5) {
									buttonmsg[j].clicked.stop_value = 6;
									if (buttonmsg[j].clicked.value == buttonmsg[j].clicked.stop_value) {
										buttonmsg[j].clicked.value = 5;
									}
									break;
								}
							}
							break;
						}
					}
				}
				else {
					for (int i = 0; i < buttonmsg.size(); ++i) {
						if (buttonmsg[i].message.function == "画面" && buttonmsg[i].message.funcstate == 6) {
							buttonmsg[i].clicked.stop = true;
							buttonmsg[i].clicked.open = false;
							for (int j = 0; j < buttonmsg.size(); ++j) {
								if (buttonmsg[j].message.function == "画面" && buttonmsg[j].message.funcstate == 5) {
									buttonmsg[j].clicked.stop_value = 5;
									if (sm.fps == buttonmsg[j].clicked.stop_value) {
										for (int k = 0; k < buttonmsg.size(); ++k) {
											if (buttonmsg[k].message.function == "画面" && buttonmsg[k].message.funcstate == 5) {
												buttonmsg[k].clicked.value = 6;
												break;
											}
										}
									}
									break;
								}
							}
							break;
						}
					}
				}
			}
			else if (buttonmsg[i].message.funcstate == 5) {
				if (sm.fps == 60) buttonmsg[i].clicked.value = 1;
				else if (sm.fps == 90) buttonmsg[i].clicked.value = 2;
				else if (sm.fps == 120) buttonmsg[i].clicked.value = 3;
				else if (sm.fps == 180) buttonmsg[i].clicked.value = 4;
				else if (sm.fps == 5) buttonmsg[i].clicked.value = 5;
				else if (sm.fps == 6) buttonmsg[i].clicked.value = 6;
			}
			else if (buttonmsg[i].message.funcstate == 6) {
				buttonmsg[i].clicked.open = sm.VSused;
				if (buttonmsg[i].clicked.open) {
					for (int n = 0; n < buttonmsg.size(); ++n) {
						if (buttonmsg[n].message.function == "画面" && buttonmsg[n].message.funcstate == 5) {
							buttonmsg[n].clicked.stop_value = 6;
							if (buttonmsg[n].clicked.value == buttonmsg[n].clicked.stop_value || buttonmsg[n].clicked.value == 0) {
								buttonmsg[n].clicked.value = 5;
							}
							break;
						}
					}
				}
				else {
					for (int n = 0; n < buttonmsg.size(); ++n) {
						if (buttonmsg[n].message.function == "画面" && buttonmsg[n].message.funcstate == 5) {
							buttonmsg[n].clicked.stop_value = 5;
							if (sm.fps == buttonmsg[n].clicked.stop_value) {
								for (int j = 0; j < buttonmsg.size(); ++j) {
									if (buttonmsg[j].message.function == "画面" && buttonmsg[j].message.funcstate == 5) {
										buttonmsg[j].clicked.value = 6;
										break;
									}
								}
							}
							break;
						}
					}
				}
			}
		}
		else if (buttonmsg[i].message.function == "音频") {
			if (buttonmsg[i].message.funcstate == 1) {
				int value = 0;
				value = sm.musicValue * 128 / 100;
				musicer.setValue_bgm(value);
			}
			else if (buttonmsg[i].message.funcstate == 2) {
				buttonmsg[i].othermsg.kind = 1;
			}
			else if (buttonmsg[i].message.funcstate == 3) {
				int value = 0;
				value = sm.soundValue * 128 / 100;
				musicer.setValue_sound(value);
			}
			else if (buttonmsg[i].message.funcstate == 4) {
				buttonmsg[i].clicked.open = sm.music_open;
				musicer.setSetStatus_stop_bgm(sm.music_open);
			}
			else if (buttonmsg[i].message.funcstate == 5) {
				buttonmsg[i].clicked.open = sm.sound_open;
				musicer.setSetStatus_stop_sound(sm.sound_open);
			}
		}
		else if (buttonmsg[i].message.function == "游戏") {
			if (buttonmsg[i].message.funcstate == 1) { buttonmsg[i].clicked.open = sm.vol_save; }
			else if (buttonmsg[i].message.funcstate == 2) { buttonmsg[i].clicked.open = sm.print_blood; }
			else if (buttonmsg[i].message.funcstate == 3) { buttonmsg[i].clicked.open = sm.print_attackvalue; }
			else if (buttonmsg[i].message.funcstate == 4) { buttonmsg[i].clicked.open = sm.print_color; }
			else if (buttonmsg[i].message.funcstate == 5) { buttonmsg[i].clicked.open = sm.print_state; }
			else if (buttonmsg[i].message.funcstate == 6) { buttonmsg[i].clicked.open = sm.print_way; }
			else if (buttonmsg[i].message.funcstate == 7) { buttonmsg[i].clicked.open = sm.print_mag; }
		}
		else if (buttonmsg[i].message.function == "配置") {
			if (buttonmsg[i].message.funcstate == 2) {
				if (sm.savetime == 1) buttonmsg[i].clicked.value = 1;
				else if (sm.savetime == 5) buttonmsg[i].clicked.value = 2;
				else if (sm.savetime == 10) buttonmsg[i].clicked.value = 3;
				else if (sm.savetime == 15) buttonmsg[i].clicked.value = 4;
			}
		}
		else if (buttonmsg[i].message.function == "教程") {
			if (buttonmsg[i].message.funcstate == 1)buttonmsg[i].clicked.open = true;
		}
	}
}
void MORE_BUTTONS_ANDSETTING::test_playingMusic(SDL_Renderer* rend, TTF_Font* font_O4, ButtonMessage& bm) {
	if (Mix_PlayingMusic() && !musicer.return_playingMusic().empty()) {
		if (bm.othermsg.playingMusic.empty() || bm.othermsg.playingMusic != musicer.return_playingMusic()) {
			bm.othermsg.playingMusic = musicer.return_playingMusic();
			if (bm.othermsg.playingMusic.size() > 20) { while (bm.othermsg.playingMusic.size() > 17) bm.othermsg.playingMusic.pop_back(); bm.othermsg.playingMusic += "..."; }
			SDL_DestroyTexture(bm.othermsg.text_music);
			bm.othermsg.text_music = nullptr;
			while (!bm.othermsg.text_music)SetTTFTexture(rend, font_O4, &bm.othermsg.text_music, bm.othermsg.playingMusic);
		}
	}
	else {
		if (!bm.othermsg.playingMusic.empty()) {
			bm.othermsg.playingMusic = "";
			SDL_DestroyTexture(bm.othermsg.text_music);
			bm.othermsg.text_music = nullptr;
			while (!bm.othermsg.text_music)SetTTFTexture(rend, font_O4, &bm.othermsg.text_music, "......");
		}
	}
}
void MORE_BUTTONS_ANDSETTING::FlashMucisPath(SDL_Renderer* rend, TTF_Font* font_O4, settings_msg& sm) {
	for (int i = 0; i < buttonmsg.size(); ++i) {
		if (buttonmsg[i].message.function == "配置" && buttonmsg[i].message.funcstate == 1) {
			for (int n = 0; n < buttonmsg[i].text_option.size(); ++n)if (buttonmsg[i].text_option[n])SDL_DestroyTexture(buttonmsg[i].text_option[n]);
			buttonmsg[i].text_option.clear();
			SDL_Texture* text = nullptr;
			string str = sm.music_path;
			if (str.size() > 45) { while (str.size() > 42) str.pop_back(); str += "..."; }
			SetTTFTexture(rend, font_O4, &text, str);
			buttonmsg[i].text_option.emplace_back(text);
		}
	}
}
void MORE_BUTTONS_ANDSETTING::ClearSetStation(SDL_Window** win, settings_msg& sm) {
	{//画面
		SDL_SetWindowFullscreen(*win, 0);
		SDL_SetWindowSize(*win, GetSystemMetrics(SM_CXSCREEN) / 10 * 9, GetSystemMetrics(SM_CYSCREEN) / 10 * 9);
		SDL_SetWindowResizable(*win, SDL_FALSE);
		Uint32 flags = SDL_GetWindowFlags(*win);
		SDL_SetWindowBordered(*win, SDL_TRUE);
	}
	{//音频
		for (int i = 0; i < buttonmsg.size(); ++i) {
			if (buttonmsg[i].message.function == "音频") {
				if (buttonmsg[i].message.funcstate == 1) {
					buttonmsg[i].lbutton_rect = { buttonmsg[i].button_rect.x + (buttonmsg[i].button_rect.w - OSIZE / 4) * sm.musicValue / 100,
					buttonmsg[i].button_rect.y ,OSIZE / 4 ,OSIZE / 4 };
				}
				else if (buttonmsg[i].message.funcstate == 3) {
					buttonmsg[i].lbutton_rect = { buttonmsg[i].button_rect.x + (buttonmsg[i].button_rect.w - OSIZE / 4) * sm.musicValue / 100,
					buttonmsg[i].button_rect.y ,OSIZE / 4 ,OSIZE / 4 };
					break;
				}
			}
		}
		int value_bgm = sm.musicValue * 128 / 100;
		musicer.setValue_bgm(value_bgm);
		int value_sound = sm.soundValue * 128 / 100;
		musicer.setValue_sound(value_sound);
		musicer.setSetStatus_stop_bgm(sm.music_open);
		musicer.setSetStatus_stop_sound(sm.sound_open);
	}
	{
		musicer.setSetStatus_stop_bgm(true);
		musicer.SetReadMusicPath(sm.music_path);
		musicer.setSetStatus_stop_bgm(false);
	}
}

void MORE_BUTTONS_ANDSETTING::printbuttons(SDL_Renderer* rend, TTF_Font* font_O4, string strkind) {
	for (int i = 0; i < buttonmsg.size(); ++i) {
		if (buttonmsg[i].message.function == strkind) {
			{
				if (buttonmsg[i].message.buttonkind == 1) {
					if (buttonmsg[i].clicked.stop)Drawpng(rend, img_more_button[2], buttonmsg[i].button_rect);
					else if (buttonmsg[i].clicked.open)Drawpng(rend, img_more_button[1], buttonmsg[i].button_rect);
					else if (!buttonmsg[i].clicked.open)Drawpng(rend, img_more_button[0], buttonmsg[i].button_rect);
				}
				if (buttonmsg[i].message.buttonkind == 2) {
					Drawpng(rend, img_more_button[6], buttonmsg[i].button_rect);
					SDL_Rect rect = buttonmsg[i].button_rect;
					rect.x = rect.x + rect.w * 6 / 160;
					rect.y = rect.y + rect.h * 6 / 32;
					rect.w = buttonmsg[i].lbutton_rect.x - buttonmsg[i].button_rect.x;
					rect.h = rect.h * 20 / 32;
					Drawpng(rend, img_more_button[7], rect);
					if (buttonmsg[i].clicked.open)Drawpng(rend, img_more_button[9], buttonmsg[i].lbutton_rect);
					else Drawpng(rend, img_more_button[8], buttonmsg[i].lbutton_rect);
				}
				if (buttonmsg[i].message.buttonkind == 5 && buttonmsg[i].text_option.empty()) {
					if (buttonmsg[i].clicked.open)Drawpng(rend, img_more_button[4], buttonmsg[i].button_rect);
					else Drawpng(rend, img_more_button[3], buttonmsg[i].button_rect);
				}
				if (buttonmsg[i].message.buttonkind == 6) {
					if (buttonmsg[i].clicked.open)Drawpng(rend, img_more_button[4], buttonmsg[i].button_rect);
					else Drawpng(rend, img_more_button[3], buttonmsg[i].button_rect);
				}
			}
			if (buttonmsg[i].text) {
				if (buttonmsg[i].message.buttonkind == 4) {
					if (buttonmsg[i].clicked.open)Drawpng(rend, img_more_button[4], buttonmsg[i].button_rect);
					else Drawpng(rend, img_more_button[3], buttonmsg[i].button_rect);
					Drawprint_Quick(rend, buttonmsg[i].text, buttonmsg[i].text_rect);
				}
				else {
					if (buttonmsg[i].message.function == "教程")Drawprint_Quick(rend, buttonmsg[i].text, buttonmsg[i].text_rect);
					else Drawprint_Quick(rend, buttonmsg[i].text, buttonmsg[i].text_rect.x, buttonmsg[i].text_rect.y);
				}
			}
			if (!buttonmsg[i].text_other.empty()) {
				SDL_Rect rect = buttonmsg[i].text_other_rect;
				int high = 0;
				SDL_QueryTexture(buttonmsg[i].text_other[0], NULL, NULL, NULL, &high);
				for (int j = 0; j < buttonmsg[i].text_other.size(); ++j) {
					Drawprint_Quick(rend, buttonmsg[i].text_other[j], rect.x, rect.y);
					rect.y += high;
				}
			}
			if (!buttonmsg[i].text_option.empty()) {
				if (buttonmsg[i].message.function == "配置" && buttonmsg[i].message.funcstate == 1) {
					SDL_Rect rect = buttonmsg[i].button_rect;
					if (buttonmsg[i].clicked.open)Drawpng(rend, img_more_button[4], buttonmsg[i].button_rect);
					else Drawpng(rend, img_more_button[3], buttonmsg[i].button_rect);
					Drawprint_Quick(rend, buttonmsg[i].text_option[0], rect);
				}
				else {
					for (int j = 0; j < buttonmsg[i].text_option.size(); ++j) {
						SDL_Rect rect = buttonmsg[i].button_rect;
						rect.x += j * OSIZE;
						if (j == buttonmsg[i].clicked.stop_value - 1)
							Drawpng(rend, img_more_button[5], rect);
						else if (buttonmsg[i].clicked.value == j + 1)Drawpng(rend, img_more_button[4], rect);
						else Drawpng(rend, img_more_button[3], rect);
						Drawprint_Quick(rend, buttonmsg[i].text_option[j], rect);
					}
				}
			}
			if (buttonmsg[i].othermsg.kind == 1) {
				test_playingMusic(rend, font_O4, buttonmsg[i]);
				int w = 0, h = 0;
				int ws = 0, hs = 0;
				SDL_QueryTexture(buttonmsg[i].text, NULL, NULL, &w, &h);
				if (buttonmsg[i].othermsg.text_music) SDL_QueryTexture(buttonmsg[i].othermsg.text_music, NULL, NULL, &ws, &hs);
				SDL_Rect rect = buttonmsg[i].text_rect;
				rect.x += w;
				if (hs == 0) rect.y += (h - OSIZE / 4) / 2;
				else rect.y += (h - hs) / 2;
				rect.w = 3 * OSIZE;
				rect.h = OSIZE / 4;
				if (!buttonmsg[i].othermsg.playingMusic.empty())Drawpng(rend, img_more_button[4], rect);
				else Drawpng(rend, img_more_button[3], rect);
				if (buttonmsg[i].othermsg.text_music) Drawprint_Quick(rend, buttonmsg[i].othermsg.text_music, rect);
			}
		}
	}
	if (strkind == "教程")DrawTrains(rend);
}
void MORE_BUTTONS_ANDSETTING::DrawTrains(SDL_Renderer* rend) {
	if (slid.mask == 1) { slid.print_portion(rend, img_Operation); }
	else if (slid.mask == 2) { slid.print_portion(rend, img_UI); }
	else if (slid.mask == 3) { slid.print_portion(rend, img_Resource); }
	else if (slid.mask == 4) { slid.print_portion(rend, img_Block); }
	else if (slid.mask == 5) { slid.print_portion(rend, img_Building); }
	else if (slid.mask == 6) { slid.print_portion(rend, img_Unit); }
	else if (slid.mask == 7) { slid.print_portion(rend, img_Ruler); }
	if (slid.slidingbar.returnhave())slid.slidingbar.DrawSlidingbar(rend);
}

void MORE_BUTTONS_ANDSETTING::testbuttons(SDL_Window** win, string kind, RBP rbp, settings_msg& sm, int event, int wheel) {
	if (kind == "教程" && slid.slidingbar.returnhave()) {
		if (wheel) { slid.slidingbar.setDTH_b2(wheel); return; }
		else if (event == 1 && slid.slidingbar.chargeMouserbp(rbp)) { musicer.playsound(1); slid.mouse_move = true; return; }
		else if (event == 2 && slid.mouse_move) { slid.slidingbar.setDTH(true, rbp.y); return; }
		else if (event == 3 && slid.mouse_move) { slid.slidingbar.setDTH(false); slid.mouse_move = false; return; }
	}
	int value = -1;
	for (int i = 0; i < buttonmsg.size(); ++i) { if (buttonmsg[i].message.buttonkind == 4 || buttonmsg[i].message.buttonkind == 5)buttonmsg[i].clicked.open = false; }
	if (kind != "教程") {
		for (int i = 0; i < buttonmsg.size(); ++i) {
			if (buttonmsg[i].message.buttonkind == 6) {
				buttonmsg[i].clicked.open = false;
				if (buttonmsg[i].message.funcstate == 1)buttonmsg[i].clicked.open = true;
			}
		}
	}
	for (int i = 0; i < buttonmsg.size(); ++i) {
		if (buttonmsg[i].message.function == kind) {
			if (buttonmsg[i].clicked.stop) continue;
			if (slidingbar.returnhave()) {
				if (event == 2 && slidingbar.returnmask() == i) {
					if (!slidingbar.chargeMouseY(rbp.x))return;
					if (buttonmsg[i].clicked.open && buttonmsg[i].message.buttonkind == 2) {
						value = i;
						break;
					}
				}
			}
			else {
				SDL_Rect rect = buttonmsg[i].button_rect;
				if (buttonmsg[i].message.buttonkind == 3)
					rect.w = buttonmsg[i].text_option.size() * OSIZE;
				if (equalRBPs(rbp, rect)) {
					value = i;
					break;
				}
			}
		}
	}
	if (value < 0)return;
	if (buttonmsg[value].message.function == "画面" && event == 1) {
		musicer.playsound(1);
		if (buttonmsg[value].message.funcstate == 1) {//窗口
			int num = (rbp.x - buttonmsg[value].button_rect.x) / OSIZE + 1;
			if (buttonmsg[value].clicked.value != num) {
				if (num == 1) {
					SDL_SetWindowFullscreen(*win, SDL_WINDOW_FULLSCREEN_DESKTOP);
					{
						if (!sm.win_Flag) {
							for (int i = 0; i < buttonmsg.size(); ++i) {
								if (buttonmsg[i].message.function == "画面" && buttonmsg[i].message.funcstate == 3) {
									buttonmsg[i].clicked.stop = true;
									buttonmsg[i].clicked.open = true;
									sm.win_Flag = true;
									Uint32 flags = SDL_GetWindowFlags(*win);
									SDL_SetWindowBordered(*win, SDL_FALSE);
									for (int j = 0; j < buttonmsg.size(); ++j) {
										if (buttonmsg[j].message.function == "画面" && buttonmsg[j].message.funcstate == 2) {
											buttonmsg[j].clicked.stop = true;
											buttonmsg[j].clicked.open = false;
											sm.win_changed_size = false;
											break;
										}
									}
									break;
								}
							}
						}
					}
					sm.win_mod = 1;
					sm.clicked_retio = 10;
				}
				else if (num == 2) {
					SDL_SetWindowFullscreen(*win, 0);
					SDL_SetWindowSize(*win, GetSystemMetrics(SM_CXSCREEN) / 10 * 9, GetSystemMetrics(SM_CYSCREEN) / 10 * 9);
					{
						if (sm.win_mod == 1 && sm.win_Flag) {
							for (int i = 0; i < buttonmsg.size(); ++i) {
								if (buttonmsg[i].message.function == "画面" && buttonmsg[i].message.funcstate == 3) {
									buttonmsg[i].clicked.stop = false;
									buttonmsg[i].clicked.open = false;
									sm.win_Flag = false;
									for (int j = 0; j < buttonmsg.size(); ++j) {
										if (buttonmsg[j].message.function == "画面" && buttonmsg[j].message.funcstate == 2) {
											buttonmsg[j].clicked.stop = false;
											break;
										}
									}
									Uint32 flags = SDL_GetWindowFlags(*win);
									SDL_SetWindowBordered(*win, SDL_TRUE);
									break;
								}
							}
						}
					}
					sm.win_mod = 2;
					sm.clicked_retio = 9;
				}
				else if (num == 3) {
					SDL_SetWindowFullscreen(*win, 0);
					SDL_SetWindowSize(*win, GetSystemMetrics(SM_CXSCREEN) / 2, GetSystemMetrics(SM_CYSCREEN) / 2);
					{
						if (sm.win_mod == 1 && sm.win_Flag) {
							for (int i = 0; i < buttonmsg.size(); ++i) {
								if (buttonmsg[i].message.function == "画面" && buttonmsg[i].message.funcstate == 3) {
									buttonmsg[i].clicked.stop = false;
									buttonmsg[i].clicked.open = false;
									sm.win_Flag = false;
									for (int j = 0; j < buttonmsg.size(); ++j) {
										if (buttonmsg[j].message.function == "画面" && buttonmsg[j].message.funcstate == 2) {
											buttonmsg[j].clicked.stop = false;
											break;
										}
									}
									Uint32 flags = SDL_GetWindowFlags(*win);
									SDL_SetWindowBordered(*win, SDL_TRUE);
									break;
								}
							}
						}
					}
					sm.win_mod = 3;
					sm.clicked_retio = 5;
				}
				buttonmsg[value].clicked.value = num;
			}
		}
		else if (buttonmsg[value].message.funcstate == 2) {//调大小
			buttonmsg[value].clicked.open = !buttonmsg[value].clicked.open;
			sm.win_changed_size = buttonmsg[value].clicked.open;
			if (buttonmsg[value].clicked.open) {
				SDL_SetWindowResizable(*win, SDL_TRUE);
				for (int i = 0; i < buttonmsg.size(); ++i) {
					if (buttonmsg[i].message.function == "画面" && buttonmsg[i].message.funcstate == 1) {
						buttonmsg[i].clicked.open = false;
						buttonmsg[i].clicked.value = 0;
						sm.win_mod = 0;
						sm.clicked_retio = 0;
						break;
					}
				}
			}
			else { SDL_SetWindowResizable(*win, SDL_FALSE); }
		}
		else if (buttonmsg[value].message.funcstate == 3) {//去上框
			buttonmsg[value].clicked.open = !buttonmsg[value].clicked.open;
			sm.win_Flag = buttonmsg[value].clicked.open;
			if (buttonmsg[value].clicked.open) {//去掉
				for (int i = 0; i < buttonmsg.size(); ++i) {
					if (buttonmsg[i].message.function == "画面" && buttonmsg[i].message.funcstate == 2) {
						buttonmsg[i].clicked.stop = true;
						buttonmsg[i].clicked.open = false;
						if (sm.win_changed_size)SDL_SetWindowResizable(*win, SDL_FALSE);
						sm.win_changed_size = false;
						break;
					}
				}
				Uint32 flags = SDL_GetWindowFlags(*win);
				SDL_SetWindowBordered(*win, SDL_FALSE);
			}
			else {//恢复
				for (int i = 0; i < buttonmsg.size(); ++i) {
					if (buttonmsg[i].message.function == "画面" && buttonmsg[i].message.funcstate == 2) {
						buttonmsg[i].clicked.stop = false;
						break;
					}
				}
				Uint32 flags = SDL_GetWindowFlags(*win);
				SDL_SetWindowBordered(*win, SDL_TRUE);
			}
		}
		else if (buttonmsg[value].message.funcstate == 4) {//硬件加速
			buttonmsg[value].clicked.open = !buttonmsg[value].clicked.open;
			if (buttonmsg[value].clicked.open) {
				sm.GPUused = true;
				//提示游戏重启生效
				{
					sm.VSused = true;
					for (int i = 0; i < buttonmsg.size(); ++i) {
						if (buttonmsg[i].message.function == "画面" && buttonmsg[i].message.funcstate == 6) {
							buttonmsg[i].clicked.stop = false;
							buttonmsg[i].clicked.open = true;
							for (int j = 0; j < buttonmsg.size(); ++j) {
								if (buttonmsg[j].message.function == "画面" && buttonmsg[j].message.funcstate == 5) {
									buttonmsg[j].clicked.stop_value = 6;
									if (buttonmsg[j].clicked.value == buttonmsg[j].clicked.stop_value) {
										buttonmsg[j].clicked.value = 5;
										sm.fps = 5;
									}
									break;
								}
							}
							break;
						}
					}
				}
			}
			else {
				sm.GPUused = false;
				{
					sm.VSused = false;
					for (int i = 0; i < buttonmsg.size(); ++i) {
						if (buttonmsg[i].message.function == "画面" && buttonmsg[i].message.funcstate == 6) {
							buttonmsg[i].clicked.stop = true;
							buttonmsg[i].clicked.open = false;
							for (int j = 0; j < buttonmsg.size(); ++j) {
								if (buttonmsg[j].message.function == "画面" && buttonmsg[j].message.funcstate == 5) {
									buttonmsg[j].clicked.stop_value = 5;
									if (sm.fps == buttonmsg[j].clicked.stop_value) {
										for (int k = 0; k < buttonmsg.size(); ++k) {
											if (buttonmsg[k].message.function == "画面" && buttonmsg[k].message.funcstate == 5) {
												buttonmsg[k].clicked.value = 6;
												sm.fps = 6;
												break;
											}
										}
									}
									break;
								}
							}
							break;
						}
					}
				}
			}
		}
		else if (buttonmsg[value].message.funcstate == 5) {//帧率
			int num = (rbp.x - buttonmsg[value].button_rect.x) / OSIZE + 1;
			if (buttonmsg[value].clicked.value != num && buttonmsg[value].clicked.stop_value != num) {
				if (num == 1) sm.fps = 60;
				else if (num == 2) sm.fps = 90;
				else if (num == 3) sm.fps = 120;
				else if (num == 4) sm.fps = 180;
				else if (num == 5) sm.fps = 5;
				else if (num == 6) sm.fps = 6;//游戏重启生效
				buttonmsg[value].clicked.value = num;
			}
		}
		else if (buttonmsg[value].message.funcstate == 6) {//垂直同步
			buttonmsg[value].clicked.open = !buttonmsg[value].clicked.open;
			if (buttonmsg[value].clicked.open) {
				sm.VSused = true;
				for (int i = 0; i < buttonmsg.size(); ++i) {
					if (buttonmsg[i].message.function == "画面" && buttonmsg[i].message.funcstate == 5) {
						buttonmsg[i].clicked.stop_value = 6;
						if (buttonmsg[i].clicked.value == buttonmsg[i].clicked.stop_value) {
							buttonmsg[i].clicked.value = 5;
							sm.fps = 5;
						}
						break;
					}
				}
			}
			else {
				sm.VSused = false;
				for (int i = 0; i < buttonmsg.size(); ++i) {
					if (buttonmsg[i].message.function == "画面" && buttonmsg[i].message.funcstate == 5) {
						buttonmsg[i].clicked.stop_value = 5;
						if (sm.fps == buttonmsg[i].clicked.stop_value) {
							for (int j = 0; j < buttonmsg.size(); ++j) {
								if (buttonmsg[j].message.function == "画面" && buttonmsg[j].message.funcstate == 5) {
									buttonmsg[j].clicked.value = 6;
									sm.fps = 6;
									break;
								}
							}
						}
						break;
					}
				}
			}
		}
		filecontroller.SaveSettings();
	}
	else if (buttonmsg[value].message.function == "音频") {
		if (event == 1) musicer.playsound(1);
		if (buttonmsg[value].message.funcstate == 1) {
			if (event == 1 && equalRBPs(rbp, buttonmsg[value].lbutton_rect) && !buttonmsg[value].clicked.open) {
				slidingbar.setBKWinmsg({ buttonmsg[value].button_rect.y,buttonmsg[value].button_rect.x,0 },
					buttonmsg[value].button_rect.h, buttonmsg[value].button_rect.w, { 255,255,255,255 });
				slidingbar.setLWinmsg({ buttonmsg[value].lbutton_rect.y,buttonmsg[value].lbutton_rect.x,0 },
					buttonmsg[value].lbutton_rect.h, buttonmsg[value].lbutton_rect.w, { 0,0,0,255 });
				slidingbar.sethave();
				slidingbar.setmask(value);
				buttonmsg[value].clicked.open = true;
			}
			else if (event == 2 && slidingbar.returnhave() && buttonmsg[value].clicked.open) {
				slidingbar.setDTH(true, rbp.x);
				int value_bgm = 0;
				slidingbar.getRetio(value_bgm);
				buttonmsg[value].lbutton_rect.x = slidingbar.getLwinRBP().x;
				musicer.setValue_bgm(value_bgm);
				sm.musicValue = value_bgm * 100 / 128;
			}
		}
		else if (buttonmsg[value].message.funcstate == 3) {
			if (event == 1 && equalRBPs(rbp, buttonmsg[value].lbutton_rect) && !buttonmsg[value].clicked.open) {
				slidingbar.setBKWinmsg({ buttonmsg[value].button_rect.y,buttonmsg[value].button_rect.x,0 },
					buttonmsg[value].button_rect.h, buttonmsg[value].button_rect.w, { 255,255,255,255 });
				slidingbar.setLWinmsg({ buttonmsg[value].lbutton_rect.y,buttonmsg[value].lbutton_rect.x,0 },
					buttonmsg[value].lbutton_rect.h, buttonmsg[value].lbutton_rect.w, { 0,0,0,255 });
				slidingbar.sethave();
				slidingbar.setmask(value);
				buttonmsg[value].clicked.open = true;
			}
			else if (event == 2 && slidingbar.returnhave() && buttonmsg[value].clicked.open) {
				slidingbar.setDTH(true, rbp.x);
				int value_sound = 0;
				slidingbar.getRetio(value_sound);
				buttonmsg[value].lbutton_rect.x = slidingbar.getLwinRBP().x;
				musicer.setValue_sound(value_sound);
				sm.soundValue = value_sound * 100 / 128;
			}
		}
		else if (buttonmsg[value].message.funcstate == 4 && event == 1) {
			buttonmsg[value].clicked.open = !buttonmsg[value].clicked.open;
			musicer.setSetStatus_stop_bgm(buttonmsg[value].clicked.open);
			sm.music_open = buttonmsg[value].clicked.open;
		}
		else if (buttonmsg[value].message.funcstate == 5 && event == 1) {
			buttonmsg[value].clicked.open = !buttonmsg[value].clicked.open;
			musicer.setSetStatus_stop_sound(buttonmsg[value].clicked.open);
			sm.sound_open = buttonmsg[value].clicked.open;
		}
		filecontroller.SaveSettings();
	}
	else if (buttonmsg[value].message.function == "游戏" && event == 1) {
		musicer.playsound(1);
		if (buttonmsg[value].message.funcstate == 1) {
			buttonmsg[value].clicked.open = !buttonmsg[value].clicked.open;
			sm.vol_save = buttonmsg[value].clicked.open;
		}
		else if (buttonmsg[value].message.funcstate == 2) {
			buttonmsg[value].clicked.open = !buttonmsg[value].clicked.open;
			sm.print_blood = buttonmsg[value].clicked.open;
		}
		else if (buttonmsg[value].message.funcstate == 3) {
			buttonmsg[value].clicked.open = !buttonmsg[value].clicked.open;
			sm.print_attackvalue = buttonmsg[value].clicked.open;
		}
		else if (buttonmsg[value].message.funcstate == 4) {
			buttonmsg[value].clicked.open = !buttonmsg[value].clicked.open;
			sm.print_color = buttonmsg[value].clicked.open;
		}
		else if (buttonmsg[value].message.funcstate == 5) {
			buttonmsg[value].clicked.open = !buttonmsg[value].clicked.open;
			sm.print_state = buttonmsg[value].clicked.open;
		}
		else if (buttonmsg[value].message.funcstate == 6) {
			buttonmsg[value].clicked.open = !buttonmsg[value].clicked.open;
			sm.print_way = buttonmsg[value].clicked.open;
		}
		else if (buttonmsg[value].message.funcstate == 7) {
			buttonmsg[value].clicked.open = !buttonmsg[value].clicked.open;
			sm.print_mag = buttonmsg[value].clicked.open;
		}
		filecontroller.SaveSettings();
	}
	else if (buttonmsg[value].message.function == "配置") {
		if (event == 1) {
			if (buttonmsg[value].message.funcstate == 1) {
				musicer.playsound(1);
				DrawWinFileController DWFC;
				string path = DWFC.SelectFolder_Modern(*win);
				if (!path.empty()) {
					musicer.setSetStatus_stop_bgm(true);
					musicer.SetReadMusicPath(path);
					sm.music_path = path;
					setaction.flash_music_path = true;
					musicer.setSetStatus_stop_bgm(false);
					sm.music_open = false;
				}
			}
			else if (buttonmsg[value].message.funcstate == 2) {
				musicer.playsound(1);
				int num = (rbp.x - buttonmsg[value].button_rect.x) / OSIZE + 1;
				if (buttonmsg[value].clicked.value != num && buttonmsg[value].clicked.stop_value != num) {
					if (num == 1) sm.savetime = 1;
					else if (num == 2) sm.savetime = 5;
					else if (num == 3) sm.savetime = 10;
					else if (num == 4) sm.savetime = 15;
					buttonmsg[value].clicked.value = num;
				}
			}
			else {
				musicer.playsound(2);
				setaction.sec_warnning = true;
				setaction.mod_Flash = buttonmsg[value].message.funcstate - 2;
			}
			filecontroller.SaveSettings();
		}
		else if (event == 2 && (buttonmsg[value].message.buttonkind == 4 || buttonmsg[value].message.buttonkind == 5))buttonmsg[value].clicked.open = true;
	}
	else if (buttonmsg[value].message.function == "教程" && event == 1) {
		for (int i = 0; i < buttonmsg.size(); ++i) { if (buttonmsg[i].message.buttonkind == 6)buttonmsg[i].clicked.open = false; }
		buttonmsg[value].clicked.open = true;
		if (slid.mask != buttonmsg[value].message.funcstate) {
			musicer.playsound(2);
			slid.ClearSlid();
			slid.mask = buttonmsg[value].message.funcstate;
			SDL_Rect recs = {};
			if (slid.mask == 1) { SDL_QueryTexture(img_Operation, NULL, NULL, &recs.w, &recs.h); }
			else if (slid.mask == 2) { SDL_QueryTexture(img_UI, NULL, NULL, &recs.w, &recs.h); }
			else if (slid.mask == 3) { SDL_QueryTexture(img_Resource, NULL, NULL, &recs.w, &recs.h); }
			else if (slid.mask == 4) { SDL_QueryTexture(img_Block, NULL, NULL, &recs.w, &recs.h); }
			else if (slid.mask == 5) { SDL_QueryTexture(img_Building, NULL, NULL, &recs.w, &recs.h); }
			else if (slid.mask == 6) { SDL_QueryTexture(img_Unit, NULL, NULL, &recs.w, &recs.h); }
			else if (slid.mask == 7) { SDL_QueryTexture(img_Ruler, NULL, NULL, &recs.w, &recs.h); }
			int h = slid.drawrect.w * recs.h / recs.w;
			if (!slid.slidingbar.returnhave() && h > slid.drawrect.h)slid.SetSlid(h);
			slid.pngrect = recs;
			slid.retio = (float)slid.drawrect.w / (float)recs.w;
		}
	}
}
void MORE_BUTTONS_ANDSETTING::stop_musicerbuttons_status() {
	if (slidingbar.returnhave()) {
		for (int i = 0; i < buttonmsg.size(); ++i) {
			if (slidingbar.returnmask() == i) {
				buttonmsg[i].clicked.open = false;
				slidingbar.clearmsg();
			}
		}
	}
}

void MORE_BUTTONS_ANDSETTING::DestoryButtonsRes() {
	for (int i = 0; i < buttonmsg.size(); ++i) {
		if (buttonmsg[i].text)SDL_DestroyTexture(buttonmsg[i].text);
		for (int j = 0; j < buttonmsg[i].text_other.size(); ++j) if (buttonmsg[i].text_other[j])SDL_DestroyTexture(buttonmsg[i].text_other[j]);
		buttonmsg[i].text_other.clear();
		if (buttonmsg[i].othermsg.text_music)SDL_DestroyTexture(buttonmsg[i].othermsg.text_music);
		for (int j = 0; j < buttonmsg[i].text_option.size(); ++j) if (buttonmsg[i].text_option[j])SDL_DestroyTexture(buttonmsg[i].text_option[j]);
		buttonmsg[i].text_option.clear();
	}
	setaction.DestroyRes();
}




void SETTINGS::DrawMsgs::set(SDL_Renderer* rend, TTF_Font* font, settings_msg& setmsg, SETTINGS::GameSets& gameset, SETTINGS::Timer& timer) {
	vector<string>strs = { "显示与地图参数信息：",
		"scx,y:屏幕像素:(" + to_string(scx) + "," + to_string(scy) + ")",
		"OSIZE:固定区块尺寸:"+to_string(OSIZE),
		"SIZE:缩放区块尺寸:"+to_string(SIZE),
		"MX:x轴总块数:" + to_string(gameset.Mapmsg.MAPSIZEX),
		"MY:y轴总块数:" + to_string(gameset.Mapmsg.MAPSIZEY),
		"dVOX:" + to_string(gameset.Mapmsg.difValueOfX),
		"dVOY:" + to_string(gameset.Mapmsg.difValueOfY),
		"出生坐标:(" + to_string(gameset.Mapmsg.出生坐标.x + 1) + "," + to_string(gameset.Mapmsg.出生坐标.y + 1) + "," + to_string(gameset.Mapmsg.出生坐标.num) + ")",
		"主城坐标:(" + to_string(gameset.Mapmsg.主城坐标.x + 1) + "," + to_string(gameset.Mapmsg.主城坐标.y + 1) + "," + to_string(gameset.Mapmsg.主城坐标.num) + ")",
		"缩放坐标:(" + to_string(gameset.Mapmsg.缩放坐标.x + 1) + "," + to_string(gameset.Mapmsg.缩放坐标.y + 1) + "," + to_string(gameset.Mapmsg.缩放坐标.num) + ")",
		"CPX,Y:绘制原点:(" + to_string(gameset.Mapmsg.CPX) + "," + to_string(gameset.Mapmsg.CPY) + ")",
		"cS:滚轮致元素大小变化量:" + to_string(gameset.Mapmsg.changedSize),
		"DS:缩放区块尺寸当前值:" + to_string(gameset.Mapmsg.DSIZE),
		"LS:缩放区块尺寸最小值:" + to_string(gameset.Mapmsg.LSIZE),
		"MS:缩放区块尺寸最大值:" + to_string(gameset.Mapmsg.MSIZE),
		"RX:x轴OS倍数的余数:" + to_string(gameset.Mapmsg.RX),
		"RY:y轴OS倍数的余数:" + to_string(gameset.Mapmsg.RY),
		"XD:地图拖动X偏移量:" + to_string(gameset.Mapmsg.XD),
		"YD:地图拖动Y偏移量:" + to_string(gameset.Mapmsg.YD),
		"NX:(辅助XD):" + to_string(gameset.Mapmsg.NX),
		"NY:(辅助YD):" + to_string(gameset.Mapmsg.NY),
		"nw:x轴绘制块数量:" + to_string(gameset.Mapmsg.num_w),
		"nt:y轴绘制块数量:" + to_string(gameset.Mapmsg.num_t),
		"NW:x轴缩放绘制块数量:" + to_string(gameset.Mapmsg.NW),
		"NT:y轴缩放绘制块数量:" + to_string(gameset.Mapmsg.NT),
		"NX,YU:事件换算坐标:(" + to_string(gameset.Mapmsg.NXU + 1) + "," + to_string(gameset.Mapmsg.NYU + 1) + ")",
		"____________________________"
	};
	{
		strs.emplace_back("设置参数信息：");
		strs.emplace_back("win_mod:窗口尺寸模式:" + to_string(setmsg.win_mod));
		strs.emplace_back("winw,h:窗口尺寸:(" + to_string(setmsg.winw) + "," + to_string(setmsg.winh) + ")");
		strs.emplace_back("c_r:点击映射倍数:" + to_string(setmsg.clicked_retio));
		strs.emplace_back("win_c_s:窗口可调整:" + string(setmsg.win_changed_size ? "true" : "false"));
		strs.emplace_back("win_F:关闭边框:" + string(setmsg.win_Flag ? "true" : "false"));
		strs.emplace_back("fps:帧率模式:" + to_string(setmsg.fps));
		strs.emplace_back("Gu:硬件加速:" + string(setmsg.GPUused ? "true" : "false"));
		strs.emplace_back("Vu:垂直同步:" + string(setmsg.VSused ? "true" : "false"));
		strs.emplace_back("mo:音乐开关:" + string(setmsg.music_open ? "true" : "false"));
		strs.emplace_back("so:音效开关:" + string(setmsg.sound_open ? "true" : "false"));
		strs.emplace_back("mV:音乐音量:" + to_string(setmsg.musicValue));
		strs.emplace_back("sV:音效音量:" + to_string(setmsg.soundValue));
		strs.emplace_back("m_p:音乐读取路径:");
		strs.emplace_back(setmsg.music_path);
		strs.emplace_back("v_s:自动存档开关:" + string(setmsg.vol_save ? "true" : "false"));
		strs.emplace_back("p_b:显示血量开关:" + string(setmsg.print_blood ? "true" : "false"));
		strs.emplace_back("p_a:显示伤害数字开关:" + string(setmsg.print_attackvalue ? "true" : "false"));
		strs.emplace_back("p_c:显示阵营颜色开关:" + string(setmsg.print_color ? "true" : "false"));
		strs.emplace_back("p_s:显示单位状态开关:" + string(setmsg.print_state ? "true" : "false"));
		strs.emplace_back("p_w:显示单位路径开关:" + string(setmsg.print_way ? "true" : "false"));
		strs.emplace_back("p_m:显示区块信息开关:" + string(setmsg.print_mag ? "true" : "false"));
		strs.emplace_back("st:自动存档模式:" + to_string(setmsg.savetime));
		strs.emplace_back("____________________________");
	}
	{
		strs.emplace_back("玩家与阵营信息：");
		strs.emplace_back("s_m:己方标识:" + to_string(gameset.camp.self_mask));
		strs.emplace_back("Ps:玩家数:" + to_string(gameset.camp.Playernums.size()));
		strs.emplace_back("camp:阵营信息:");
		for (int i = 0; i < gameset.camp.camp.size(); ++i) {
			string strt = { to_string(i + 1) + ":" };
			for (int j = 0; j < gameset.camp.camp[i].size(); ++j) {
				strt += to_string(gameset.camp.camp[i][j]) + " ";
			}
			strs.emplace_back(strt);
		}
		strs.emplace_back("____________________________");
	}
	{
		strs.emplace_back("游戏模式信息：");
		strs.emplace_back("mode:游戏模式:" + to_string(gameset.gamemsg.mode));
		strs.emplace_back("arname:地图(文件)名称:");
		strs.emplace_back(GTU(gameset.gamemsg.arname));
		strs.emplace_back("name:存档(保存使用)名称:");
		strs.emplace_back(GTU(gameset.gamemsg.name));
		strs.emplace_back("MX,MY:地图尺寸:(" + to_string(gameset.gamemsg.MAPX) + "," + to_string(gameset.gamemsg.MAPY) + ")");
		strs.emplace_back("m_CM:地图生成模式:" + to_string(gameset.gamemsg.mode_CreateMap));
		strs.emplace_back("seed:随机种子:" + to_string(gameset.gamemsg.seed));
		strs.emplace_back("GL:遭遇战难度等级:" + to_string(gameset.gamemsg.GameLevel));
		strs.emplace_back("WF:战争迷雾等级:" + to_string(gameset.gamemsg.WarFog));
		strs.emplace_back("BP:出生点模式:" + to_string(gameset.gamemsg.BrithPlace));
		string strt = "胜利条件:";
		for (int i : gameset.gamemsg.WinCondition)strt += (string)(to_string(i) + " ");
		strs.emplace_back(strt);
		if (gameset.gamemsg.mode == 2) {
			for (int i : gameset.gamemsg.WinCondition) {
				if (i == 1)strs.emplace_back(to_string(i) + ".主城升至10级");
				else if (i == 2)strs.emplace_back(to_string(i) + ".建筑数量突破60");
				else if (i == 3)strs.emplace_back(to_string(i) + ".平民数量突破300");
				else if (i == 4)strs.emplace_back(to_string(i) + ".坚持200回合");
			}
			if (gameset.gamemsg.WinCondition.empty())strs.emplace_back("无尽模式");
		}
		else if (gameset.gamemsg.mode == 3) {
			for (int i : gameset.gamemsg.WinCondition) {
				if (i == 1)strs.emplace_back(to_string(i + 4) + ".摧毁所有敌对方主城");
				else if (i == 2)strs.emplace_back(to_string(i + 4) + ".摧毁敌对方所有建筑");
				else if (i == 3)strs.emplace_back(to_string(i + 4) + ".消灭敌对方所有单位");
			}
		}
		strs.emplace_back("____________________________");
	}
	{
		strs.emplace_back("地图编辑与关卡信息：");
		strs.emplace_back("name:地图(文件)名称:");
		strs.emplace_back(gameset.edtmsg.name);
		strs.emplace_back("auther:作者:");
		strs.emplace_back(gameset.edtmsg.auther);
		strs.emplace_back("version:版本:");
		strs.emplace_back(gameset.edtmsg.version);
		strs.emplace_back("state:备注:");
		vector<string>strt = textedt.CatStrings_utf8(gameset.edtmsg.state, 3 * OSIZE - OSIZE / 5, OSIZE / 5);
		for (string& str : strt)strs.emplace_back(str);
		strs.emplace_back("mretio:区块比例:");
		strs.emplace_back(gameset.edtmsg.mapretio);
		strs.emplace_back("mapnum:区块数量:");
		strs.emplace_back(to_string(gameset.edtmsg.mapnum[0]) + " " + to_string(gameset.edtmsg.mapnum[1]) + " " + to_string(gameset.edtmsg.mapnum[2])+" "+ to_string(gameset.edtmsg.mapnum[3]) + " " + 
			to_string(gameset.edtmsg.mapnum[4]) + " " + to_string(gameset.edtmsg.mapnum[5]));
		strs.emplace_back("mapkind:地图种类:" + to_string(gameset.edtmsg.mapkind));
		strs.emplace_back("bp:内置地图玩家出生坐标:");
		string str = {};
		for (int i = 0; i < gameset.edtmsg.brithplace.size(); ++i) {
			RBP r = gameset.edtmsg.brithplace[i];
			str += "(" + to_string(r.x) + "," + to_string(r.y) + ") ";
			if ((i + 1) % 3 == 0) {
				strs.emplace_back(str);
				str.clear();
			}
		}
		strs.emplace_back("players:玩家数量:" + to_string(gameset.edtmsg.players));

		strs.emplace_back("isLm:关卡地图:" + string(gameset.edtmsg.isLockmap ? "true" : "false"));
		strs.emplace_back("passmask:关卡标识:" + to_string(gameset.edtmsg.passmask));
		strs.emplace_back("MtC:有纯进攻人机:" + string(gameset.edtmsg.ModetwoCont ? "true" : "false"));

		strs.emplace_back("res:初始资源:");
		strs.emplace_back(to_string(gameset.edtmsg.res.食物) + " " + to_string(gameset.edtmsg.res.木材) + " " +
			to_string(gameset.edtmsg.res.石材) + " " + to_string(gameset.edtmsg.res.贝壳));
		strs.emplace_back("wins:游戏结束条件:");
		str = {};
		for (int i = 0; i < gameset.edtmsg.wins.size(); ++i) {
			str += "kind:" + to_string(gameset.edtmsg.wins[i].kind) + " need:" + to_string((int)gameset.edtmsg.wins[i].need) + " val:" + to_string(gameset.edtmsg.wins[i].value);
			strs.emplace_back(str);
			str.clear();
		}
		strs.emplace_back(u8"胜利条件:");
		bool is = false;
		for (int i = 0; i < gameset.edtmsg.wins.size(); ++i) {
			if (gameset.edtmsg.wins[i].kind > 0) {
				string str = {};
				if (gameset.edtmsg.wins[i].kind == 11) str = "收集食物 ";
				else if (gameset.edtmsg.wins[i].kind == 12) str = "收集木材 ";
				else if (gameset.edtmsg.wins[i].kind == 13) str = "收集石材 ";
				else if (gameset.edtmsg.wins[i].kind == 14) str = "收集贝壳 ";
				else if (gameset.edtmsg.wins[i].kind == 15) str = "平民数量达 ";
				else if (gameset.edtmsg.wins[i].kind == 16) str = "建筑数量达 ";
				else if (gameset.edtmsg.wins[i].kind == 17) str = "占领地图区块超2/3";
				else if (gameset.edtmsg.wins[i].kind == 18) str = "摧毁所有民居";
				else if (gameset.edtmsg.wins[i].kind == 19) str = "摧毁所有建筑";
				else if (gameset.edtmsg.wins[i].kind == 20) str = "防守回合 ";
				if (gameset.edtmsg.wins[i].need) {
					if (gameset.edtmsg.wins[i].kind == 11 || gameset.edtmsg.wins[i].kind == 12 || gameset.edtmsg.wins[i].kind == 13 ||
						gameset.edtmsg.wins[i].kind == 14 || gameset.edtmsg.wins[i].kind == 15 ||
						gameset.edtmsg.wins[i].kind == 16 || gameset.edtmsg.wins[i].kind == 20)str += to_string(gameset.edtmsg.wins[i].value);
				}
				is = true;
				strs.emplace_back(str);
			}
		}
		if (!is) { strs.emplace_back(u8"无"); }
		is = false;
		strs.emplace_back(u8"附加失败条件:");
		for (int i = 0; i < gameset.edtmsg.wins.size(); ++i) {
			if (gameset.edtmsg.wins[i].kind < 0) {
				string str = {};
				if (gameset.edtmsg.wins[i].kind == -1) str = "任一资源负增长且库存耗尽";
				else if (gameset.edtmsg.wins[i].kind == -2) str = "主城与民房全部损毁拆除";
				is = true;
				strs.emplace_back(str);
			}
		}
		if (!is) { strs.emplace_back(u8"无"); }

		strs.emplace_back("aiBU:人机发展:" + string(gameset.edtmsg.aiBuildandUpgarde ? "true" : "false"));
		strs.emplace_back("prBU:玩家发展:" + string(gameset.edtmsg.playerBuildandUpgarde ? "true" : "false"));

		strs.emplace_back("open:是否已通关:" + string(gameset.edtmsg.playmsg.open ? "true" : "false"));
		strs.emplace_back("w_c:通关次数:" + to_string(gameset.edtmsg.playmsg.win_count));
		strs.emplace_back("f_wt:首次通关时间:");
		strs.emplace_back(gameset.edtmsg.playmsg.first_wintime);
		strs.emplace_back("f_w_pt:首次通关用时:");
		strs.emplace_back(gameset.edtmsg.playmsg.frist_win_playtime);
		strs.emplace_back("f_ub:首次通关总回合:" + to_string(gameset.edtmsg.playmsg.first_usebout));
		strs.emplace_back("q_wt:最快通关时间:");
		strs.emplace_back(gameset.edtmsg.playmsg.quick_wintime);
		strs.emplace_back("q_w_pt:最快通关用时:");
		strs.emplace_back(gameset.edtmsg.playmsg.quick_win_playtime);
		strs.emplace_back("q_ub:最快通关总回合:" + to_string(gameset.edtmsg.playmsg.quick_usebout));
		strs.emplace_back("____________________________");
	}
	{
		strs.emplace_back("游戏结束条件判断信息：");
		strs.emplace_back("wm_C:胜利条件与完成状态：");
		string str = {};
		for (int i = 0; i < gameset.overmsg.winmasks.size(); ++i) {
			str += "  " + to_string(gameset.overmsg.winmasks[i]) + "--" + (string)(gameset.overmsg.winCond[i] ? "true" : "false");
			strs.emplace_back(str);
			str.clear();
		}
		strs.emplace_back("fm:失败条件标识：");
		for (int i = 0; i < gameset.overmsg.failmasks.size(); ++i)str += to_string(gameset.overmsg.failmasks[i]) + " ";
		strs.emplace_back(str);
		strs.emplace_back("____________________________");
	}
	{
		lock_guard<mutex>lock(timer.Lock);
		strs.emplace_back("计时更新项信息：");
		string str = {};
		for (int i = 0; i < timer.timers.size(); ++i) {
			str += timer.timers[i].mask + "  ";
			QueryPerformanceCounter(&timer.timers[i].endCount);
			str += "已计时：" + to_string((timer.timers[i].endCount.QuadPart - timer.timers[i].startCount.QuadPart) * 1000 / timer.F.QuadPart) + "ms";
			strs.emplace_back(str);
			str.clear();
		}
		strs.emplace_back("____________________________");
	}
	for (string& str : strs) {
		if (str.empty())continue;
		SDL_Texture* text = nullptr;
		SetTTFTexture(rend, font, &text, str);
		texts.emplace_back(text);
	}
	have = true;
	if (slid.allH < (int)((texts.size() * OSIZE / 5) * 1.1)) {
		slid = {};
		slid.allH = (int)((texts.size() * OSIZE / 5) * 1.1);
		if (slid.allH > (sets.returnMapmsg().NT * SIZE + sets.returnMapmsg().RY)) {
			slid.slidingbar.setBKWinmsg({ scx - OSIZE / 5 ,0,0 }, OSIZE / 5, (sets.returnMapmsg().NT * SIZE + sets.returnMapmsg().RY), { 0,0,0,255 });
			int h = (sets.returnMapmsg().NT * SIZE + sets.returnMapmsg().RY) * (sets.returnMapmsg().NT * SIZE + sets.returnMapmsg().RY) / slid.allH;
			slid.slidingbar.setLWinmsg({ scx - OSIZE / 5 ,0,0 }, OSIZE / 5, h , { 255,255,255,255 });
			slid.slidingbar.sethave();
		}
	}
	else if((int)((texts.size() * OSIZE / 5) * 1.1) <= (sets.returnMapmsg().NT * SIZE + sets.returnMapmsg().RY))slid = {};
}
void SETTINGS::DrawMsgs::clear() {
	for (int i = 0; i < texts.size(); ++i)if (texts[i])SDL_DestroyTexture(texts[i]);
	texts.clear();
	have = false;
}
void SETTINGS::DrawMsgs::slidclear() { slid = {}; }
bool SETTINGS::DrawMsgs::shave() { return slid.slidingbar.returnhave(); }
void SETTINGS::DrawMsgs::cmove(bool d) {
	slid.mousemove = d;
	if (!d) slid.slidingbar.setDTH(false);
}
bool SETTINGS::DrawMsgs::mmove() { return slid.mousemove; }
void SETTINGS::DrawMsgs::smove(int y) { slid.slidingbar.setDTH(true, y); }
void SETTINGS::DrawMsgs::print_portion_x(SDL_Renderer* rend, SDL_Texture* text, SDL_Rect rect) {
	if (rect.w > 3 * OSIZE - OSIZE / 5) {
		rect.w = 3 * OSIZE - OSIZE / 5;
		SDL_Rect rec = rect;
		rec.x = rec.y = 0;
		Drawpng(rend, text, rec, rect);
	}
	else Drawprint_Quick(rend, text, rect);
}
void SETTINGS::DrawMsgs::draw(SDL_Renderer* rend) {
	Drawpng(rend, img_6, { scx-3*OSIZE,0,3 * OSIZE,sets.returnMapmsg().NT * SIZE + sets.returnMapmsg().RY });
	SDL_Rect rect = { scx - 3 * OSIZE,0,0,0 };
	if (slid.slidingbar.returnhave()) rect.y = slid.slidingbar.returnPrintPlace({ 0,0,0 }, slid.allH).y;
	for (int i = 0; i < texts.size(); ++i) {
		SDL_QueryTexture(texts[i], NULL, NULL, &rect.w, &rect.h);
		if (rect.y + OSIZE / 5 < 0 || rect.y > 10 * OSIZE) {
			rect.y += rect.h;
			continue;
		}
		print_portion_x(rend, texts[i], rect);
		rect.y += rect.h;
	}
	if(slid.slidingbar.returnhave()) slid.slidingbar.DrawSlidingbar(rend);
}



void SETTINGS::Create_Font(TTF_Font** font, int size) {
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
void SETTINGS::SetTests(SDL_Renderer* rend) {
	vector<string>strs = { u8"画面",u8"音频",u8"游戏",u8"配置",u8"教程",u8"关于" };
	for (int i = 0; i < strs.size(); ++i) {
		if (strs[i].empty())continue;
		SDL_Texture* text = nullptr;
		while (!text) SetTTFTexture(rend, font_O3, &text, strs[i]);
		texts.emplace_back(text);
	}
}
void SETTINGS::SetButtons(SDL_Renderer* rend, TTF_Font* font) {
	vector<vector<vector<string>>>strs;
	{
		strs = { {{u8"窗口设置"},{},{u8"全屏",u8"九分屏",u8"半屏"}},
			{{u8"窗口可调整大小"},{},{}},
			{{u8"无边框窗口"},{},{}},
			{{u8"硬件加速"},{u8"(重启游戏后操作生效)"},{}},
			{{u8"帧率"},{u8"跟随屏幕即帧率上限为屏幕刷新率"},{u8"60",u8"90",u8"120",u8"180",u8"跟随屏幕",u8"无上限"}},
			{{ u8"垂直同步" },{u8"(重启游戏后操作生效)"}, {}} };
		for (int i = 0; i < strs.size(); ++i) {
			int buttonkind = (strs[i][2].size() > 1 ? 3 : 1);
			buttonmessage bm = { strs[i],
				i + 1,
				"画面",
				buttonkind };
			buttons.setbutton(rend, font_O3, font_O4, font_O5, bm);
		}
	}
	{
		strs = { {{u8"背景音乐音量"},{},{}},
			{{u8"正在播放---"},{},{}},
			{{u8"音效音量"},{},{}},
			{{u8"关闭背景音乐"},{},{}},
			{{u8"关闭音效"},{},{}} };
		for (int i = 0; i < strs.size(); ++i) {
			int buttonkind = (i == 0 || i == 2) ? 2 : (i == 3 || i == 4) ? 1 : 0;
			buttonmessage bm = { strs[i],
				i + 1,
				"音频",
				buttonkind };
			buttons.setbutton(rend, font_O3, font_O4, font_O5, bm);
		}
	}
	{
		strs = { {{u8"自动存档"},{u8"游戏过程中将覆盖保存游戏进度，未完成的游戏退出时自动保存"},{}},
			{{u8"显示单位血量"},{},{}},
			{{u8"显示伤害数字"},{},{}},
			{{u8"显示单位阵营颜色框"},{},{}},
			{{u8"显示单位状态图标"},{},{}},
			{{u8"Tab显示单位路径"},{},{}},
			{{u8"Tab显示区块信息"},{u8"功能开启后信息仅在画面原大小及放大情况下显示"},{}} };
		for (int i = 0; i < strs.size(); ++i) {
			buttonmessage bm = { strs[i],
				i + 1,
				"游戏",
				1 };
			buttons.setbutton(rend, font_O3, font_O4, font_O5, bm);
		}
	}
	{
		strs = {
			{{u8"选择背景音乐读取路径"},{u8"游戏将通过自定义路径读取并播放音乐",u8"注意，请确保文件路径为全英文"},{}},
			{{u8"自动存档间隔"},{},{u8"1分钟",u8"5分钟",u8"10分钟",u8"15分钟"}} ,
			{{u8"重置关卡进度"},{},{}},
			{{u8"清空游戏记录"},{},{}},
			{{u8"重置所有设置"},{},{}} };
		for (int i = 0; i < strs.size(); ++i) {
			buttonmessage bm = { strs[i],
				i + 1,
				"配置",
				0 };
			if (i == 2 || i == 3 || i == 4)bm.buttonkind = 4;
			else if (i == 0)bm.buttonkind = 5;
			else if (i == 1)bm.buttonkind = 3;
			buttons.setbutton(rend, font_O3, font_O4, font_O5, bm);
		}
	}
	{
		strs = {
			{{u8"操作"},{},{}},
			{{u8"界面"},{},{}},
			{{u8"资源"},{},{}},
			{{u8"地形"},{},{}},
			{{u8"建筑"},{},{}},
			{{u8"单位"},{},{}},
			{{u8"规则"},{},{}} };
		for (int i = 0; i < strs.size(); ++i) {
			buttonmessage bm = { strs[i],
				i + 1,
				"教程",
				6 };
			buttons.setbutton(rend, font_O3, font_O4, font_O5, bm);
		}
	}
}
bool SETTINGS::equalRBPandRect(RBP rbp, SDL_Rect rect) {
	if (rbp.x > rect.x && rbp.y > rect.y && rbp.x < rect.x + rect.w && rbp.y < rect.y + rect.h)return true;
	return false;
}
void SETTINGS::set_settings(SDL_Window** _win, SDL_Renderer** _rend) {
	set_rect = { (scx - 9 * OSIZE) / 2 ,(scy - 7 * OSIZE) / 2 ,9 * OSIZE,7 * OSIZE };
	Create_Font(&font_O2, OSIZE / 2);
	Create_Font(&font_O3, OSIZE / 3);
	Create_Font(&font_O4, OSIZE / 4);
	Create_Font(&font_O5, OSIZE / 5);
	SetTests(*_rend);
	SetButtons(*_rend, font_O4);
	SDL_Rect recs = { (scx - 4 * OSIZE) / 2 ,(scy - 3 * OSIZE) / 2 ,4 * OSIZE,3 * OSIZE };
	buttons.setaction.set(*_rend, font_O2, font_O3, recs,
		{ recs.x + 2 * OSIZE / 3,recs.y + 5 * OSIZE / 3,OSIZE,OSIZE / 3 * 2 },
		{ recs.x + recs.w - 5 * OSIZE / 3,recs.y + 5 * OSIZE / 3,OSIZE,OSIZE / 3 * 2 },
		{ recs.x + 3 * OSIZE / 2,recs.y + OSIZE / 2,OSIZE,OSIZE / 2 },
		{ recs.x + 5 * OSIZE / 4,recs.y + OSIZE + OSIZE / 5 ,3 * OSIZE / 2,OSIZE / 4 });
	buttons.SetButtonsRects({ set_rect.x + 5 * OSIZE / 3,set_rect.y,0,0 }, setmsg);
	buttons.SetButtonsStation(setmsg);
	buttons.FlashMucisPath(*_rend, font_O4, setmsg);
	buttons.slid.drawrect = { set_rect.x + 3 * OSIZE,set_rect.y + OSIZE / 10,(int)(5.5 * OSIZE),7 * OSIZE - OSIZE / 5 };
	if (setmsg.fps > 10)get_StopSeconds(10);
	background = IMG_LoadTexture(*_rend, "MenuPhotoRes/FunctionPrintBackground.png");
	win = _win;
	rend = _rend;
	QueryPerformanceFrequency(&timer.F);
}
void SETTINGS::ClearSettings() {
	setmsg = {};
	buttons.FlashMucisPath(*rend, font_O4, setmsg);
	buttons.SetButtonsStation(setmsg);
	buttons.ClearSetStation(win, setmsg);
	filecontroller.SaveSettings();
}

void SETTINGS::printSettings(SDL_Renderer* rend) {
	Drawpng(rend, background, set_rect);
	SDL_Rect rect = { set_rect.x,set_rect.y,5 * OSIZE / 3,OSIZE };
	for (int i = 0; i < texts.size(); ++i) {
		if (i == 0 && kind == "画面" || i == 1 && kind == "音频" || i == 2 && kind == "游戏" ||
			i == 3 && kind == "配置" || i == 4 && kind == "教程" || i == 5 && kind == "关于")
			Drawpng(rend, img_more_button[4], rect);
		else Drawpng(rend, img_more_button[3], rect);
		Drawprint_Quick(rend, texts[i], rect);
		rect.y += OSIZE;
	}
	Drawline(rend, 5, { set_rect.x + 5 * OSIZE / 3,set_rect.y + 2,0 },
		{ set_rect.x + 5 * OSIZE / 3,set_rect.y + set_rect.h - 2,0 }, { 0,0,0,255 });
	if (kind == "关于") {
		SDL_Rect recs = { set_rect.x + 5 * OSIZE / 3 + OSIZE / 5,set_rect.y + OSIZE / 5,6.5 * OSIZE,6.5 * OSIZE };
		Drawpng(rend, img_RegardTo, recs);
	}
	else buttons.printbuttons(rend, font_O4, kind);
	if (buttons.setaction.sec_warnning)buttons.setaction.DrawSecAffirmPanel(rend, font_O4);
}

void SETTINGS::TestClick(SDL_Renderer* rend) {
	RBP mouse;
	SDL_Event event;
	while (1) {
		canvas.SetRenderTargetToCanvas(rend);
		SDL_RenderClear(rend);

		QueryPerformanceCounter(&endCount);
		startCount = endCount;

		if (SDL_PollEvent(&event)) {
			mouse.x = event.button.x;
			mouse.y = event.button.y;
			if (event.type == SDL_QUIT) {
				QuitGame = true;
				return;
			}
			else if (event.type == SDL_KEYDOWN) {
				if (event.key.keysym.sym == SDLK_ESCAPE) return;
			}
			else if (event.type == SDL_MOUSEBUTTONDOWN) {
				if (event.button.button == 1) {
					mouse.num = 1;
					get_TrueRetio_rbp(mouse);
					if (!equalRBPandRect(mouse, set_rect)) {
						kind = "画面";
						return;
					}
					TestClickRBP(mouse);
				}
			}
			else if (event.type == SDL_MOUSEMOTION) {
				mouse.num = 2;
				get_TrueRetio_rbp(mouse);
				TestClickRBP(mouse);
			}
			else if (event.type == SDL_MOUSEBUTTONUP) {
				if (event.button.button == 1) {
					mouse.num = 3;
					get_TrueRetio_rbp(mouse);
					TestClickRBP(mouse);
				}
			}
		}
		printSettings(rend);
		canvas.SetRenderTargetToRend(rend);
		canvas.render_scaled_keep_ratio(rend);
		SDL_RenderPresent(rend);
		if (setmsg.fps > 10) {
			while ((endCount.QuadPart - startCount.QuadPart) * 10000 / F.QuadPart < set_fps.returnstop_seconds())
				QueryPerformanceCounter(&endCount);
		}
	}
}
void SETTINGS::TestClickRBP(RBP rbp, int wheel) {
	if (buttons.setaction.sec_warnning) {
		int value = buttons.setaction.TestClick(rbp);
		if (value) {
			if (value == 1) {
				if (buttons.setaction.mod_Flash == 1)filecontroller.FlashLockMapsMsg();
				else if (buttons.setaction.mod_Flash == 2)filecontroller.DeleteRecords();
				else if (buttons.setaction.mod_Flash == 3)ClearSettings();
			}
			buttons.setaction.ClearStation();
		}
		return;
	}
	if (rbp.num == 3)buttons.stop_musicerbuttons_status();
	if (equalRBPandRect(rbp, set_rect)) {
		if (rbp.x <= set_rect.x + 2 * OSIZE && rbp.num == 1) {
			string str = kind;
			if (rbp.y <= set_rect.y + OSIZE) kind = "画面";
			else if (rbp.y <= set_rect.y + 2 * OSIZE) kind = "音频";
			else if (rbp.y <= set_rect.y + 3 * OSIZE) kind = "游戏";
			else if (rbp.y <= set_rect.y + 4 * OSIZE) kind = "配置";
			else if (rbp.y <= set_rect.y + 5 * OSIZE) { buttons.slid.ClearSlid(); buttons.slid.SetMsg(); kind = "教程"; }
			else if (rbp.y <= set_rect.y + 6 * OSIZE) kind = "关于";
			if (str != kind) musicer.playsound(2);
		}
		else {
			buttons.testbuttons(win, kind, rbp, setmsg, rbp.num, wheel);
			if (buttons.setaction.flash_music_path) {
				buttons.FlashMucisPath(*rend, font_O4, setmsg);
				buttons.setaction.flash_music_path = false;
			}
			if (setmsg.fps > 10)get_StopSeconds(10);
		}
	}
	else {
		if (buttons.slid.mouse_move) buttons.testbuttons(win, kind, rbp, setmsg, rbp.num, wheel);
		buttons.stop_musicerbuttons_status();
		if (rbp.num == 1) setPrintState(false);
	}
}
//设置菜单唤醒和输出唤醒状态
void SETTINGS::setPrintState(bool state) {
	print = state;
	if (!print)kind = "画面";
}
bool SETTINGS::returnPrintState() { return print; }
//游戏结束和输出结束状态
void SETTINGS::setQuitGameState(bool state) { QuitGame = state; }
bool SETTINGS::returnQuitGameState() { return QuitGame; }
//设置游戏地图参数
void SETTINGS::setMap_Messagemsg(Map_Message map_msg) {
	gameset.Mapmsg = map_msg;
	gameset.Mapmsg.NW = gameset.Mapmsg.num_w - 3;
	gameset.Mapmsg.NT = gameset.Mapmsg.num_t;
	setLSize();
}
Map_Message SETTINGS::returnMapmsg() { return gameset.Mapmsg; }
void SETTINGS::setMapMaxsize(RBP rbp) {
	gameset.Mapmsg.MAPSIZEX = rbp.x;
	gameset.Mapmsg.MAPSIZEY = rbp.y;
}
void SETTINGS::setMapmessage(RBP rbp) {
	if (drawmsgs.have) {
		gameset.Mapmsg.RX = (scx - 6 * OSIZE) % SIZE ? ((scx - 6 * OSIZE) / SIZE + 1) * SIZE - (scx - 6 * OSIZE) : 0;
		gameset.Mapmsg.NW = (scx - 6 * OSIZE) % SIZE ? (scx - 6 * OSIZE) / SIZE + 1 : (scx - 6 * OSIZE) / SIZE;
	}
	else {
		gameset.Mapmsg.RX = (scx - 3 * OSIZE) % SIZE ? ((scx - 3 * OSIZE) / SIZE + 1) * SIZE - (scx - 3 * OSIZE) : 0;
		gameset.Mapmsg.NW = (scx - 3 * OSIZE) % SIZE ? (scx - 3 * OSIZE) / SIZE + 1 : (scx - 3 * OSIZE) / SIZE;
	}
	gameset.Mapmsg.RY = scy % SIZE ? (scy / SIZE + 1) * SIZE - scy : 0;
	gameset.Mapmsg.NT = scy % SIZE ? scy / SIZE + 1 : scy / SIZE;
	if (rbp.num != -1) {
		gameset.Mapmsg.CPX = (rbp.x >= gameset.Mapmsg.MAPSIZEX - gameset.Mapmsg.NW / 2) ? (gameset.Mapmsg.NW - gameset.Mapmsg.MAPSIZEX) :
			(rbp.x <= gameset.Mapmsg.NW / 2 - 1) ? 0 : (gameset.Mapmsg.NW / 2 - 1 - rbp.x);
		gameset.Mapmsg.CPY = (rbp.y >= gameset.Mapmsg.MAPSIZEY - gameset.Mapmsg.NT / 2) ? (gameset.Mapmsg.NT - gameset.Mapmsg.MAPSIZEY) :
			(rbp.y <= gameset.Mapmsg.NT / 2 - 1) ? 0 : (gameset.Mapmsg.NT / 2 - 1 - rbp.y);
	}
	else if (gameset.Mapmsg.主城坐标.num < 0) {
		gameset.Mapmsg.CPX = (gameset.Mapmsg.出生坐标.x >= gameset.Mapmsg.MAPSIZEX - gameset.Mapmsg.NW / 2) ? (gameset.Mapmsg.NW - gameset.Mapmsg.MAPSIZEX) :
			(gameset.Mapmsg.出生坐标.x <= gameset.Mapmsg.NW / 2 - 1) ? 0 : (gameset.Mapmsg.NW / 2 - 1 - gameset.Mapmsg.出生坐标.x);
		gameset.Mapmsg.CPY = (gameset.Mapmsg.出生坐标.y >= gameset.Mapmsg.MAPSIZEY - gameset.Mapmsg.NT / 2) ? (gameset.Mapmsg.NT - gameset.Mapmsg.MAPSIZEY) :
			(gameset.Mapmsg.出生坐标.y <= gameset.Mapmsg.NT / 2 - 1) ? 0 : (gameset.Mapmsg.NT / 2 - 1 - gameset.Mapmsg.出生坐标.y);
	}
	else {
		gameset.Mapmsg.CPX = (gameset.Mapmsg.主城坐标.x >= gameset.Mapmsg.MAPSIZEX - gameset.Mapmsg.NW / 2) ? (gameset.Mapmsg.NW - gameset.Mapmsg.MAPSIZEX) :
			(gameset.Mapmsg.主城坐标.x <= gameset.Mapmsg.NW / 2 - 1) ? 0 : (gameset.Mapmsg.NW / 2 - 1 - gameset.Mapmsg.主城坐标.x);
		gameset.Mapmsg.CPY = (gameset.Mapmsg.主城坐标.y >= gameset.Mapmsg.MAPSIZEY - gameset.Mapmsg.NT / 2) ? (gameset.Mapmsg.NT - gameset.Mapmsg.MAPSIZEY) :
			(gameset.Mapmsg.主城坐标.y <= gameset.Mapmsg.NT / 2 - 1) ? 0 : (gameset.Mapmsg.NT / 2 - 1 - gameset.Mapmsg.主城坐标.y);
	}
	get_CSize_rbp(gameset.Mapmsg.XD, gameset.Mapmsg.YD);
	testDRBP();
	gameset.Mapmsg.DSIZE = SIZE;
}
void SETTINGS::setMapmessageAgain(int changedSize) {
	if (gameset.Mapmsg.DSIZE == SIZE && changedSize != -1)return;
	if (drawmsgs.have) {
		gameset.Mapmsg.NW = (scx - 6 * OSIZE) % SIZE ? (scx - 6 * OSIZE) / SIZE + 1 : (scx - 6 * OSIZE) / SIZE;
		if (gameset.Mapmsg.NW > gameset.Mapmsg.MAPSIZEX) {
			gameset.Mapmsg.NW = gameset.Mapmsg.MAPSIZEX;
			SIZE = (scx - 6 * OSIZE) / gameset.Mapmsg.NW;
			while (SIZE * gameset.Mapmsg.NW < scx - 6 * OSIZE)SIZE++;
			gameset.Mapmsg.LSIZE = SIZE;
		}
		gameset.Mapmsg.RX = (scx - 6 * OSIZE) % SIZE ? (((scx - 6 * OSIZE) / SIZE + 1) * SIZE - (scx - 6 * OSIZE)) : 0;
	}
	else {
		gameset.Mapmsg.NW = (scx - 3 * OSIZE) % SIZE ? (scx - 3 * OSIZE) / SIZE + 1 : (scx - 3 * OSIZE) / SIZE;
		if (gameset.Mapmsg.NW > gameset.Mapmsg.MAPSIZEX) {
			gameset.Mapmsg.NW = gameset.Mapmsg.MAPSIZEX;
			SIZE = (scx - 3 * OSIZE) / gameset.Mapmsg.NW;
			while (SIZE * gameset.Mapmsg.NW < scx - 3 * OSIZE)SIZE++;
			gameset.Mapmsg.LSIZE = SIZE;
		}
		gameset.Mapmsg.RX = (scx - 3 * OSIZE) % SIZE ? (((scx - 3 * OSIZE) / SIZE + 1) * SIZE - (scx - 3 * OSIZE)) : 0;
	}
	gameset.Mapmsg.NT = scy % SIZE ? scy / SIZE + 1 : scy / SIZE;
	if (gameset.Mapmsg.NT > gameset.Mapmsg.MAPSIZEY) {
		gameset.Mapmsg.NT = gameset.Mapmsg.MAPSIZEY;
		SIZE = scy / gameset.Mapmsg.NT;
		while (SIZE * gameset.Mapmsg.NT < scy)SIZE++;
		gameset.Mapmsg.LSIZE = SIZE;
	}
	gameset.Mapmsg.RY = scy % SIZE ? (scy / SIZE + 1) * SIZE - scy : 0;

	gameset.Mapmsg.CPX = (gameset.Mapmsg.缩放坐标.x >= gameset.Mapmsg.MAPSIZEX - gameset.Mapmsg.NW / 2) ? (gameset.Mapmsg.NW - gameset.Mapmsg.MAPSIZEX) :
		(gameset.Mapmsg.缩放坐标.x <= gameset.Mapmsg.NW / 2 - 1) ? 0 : (gameset.Mapmsg.NW / 2 - 1 - gameset.Mapmsg.缩放坐标.x);
	gameset.Mapmsg.CPY = (gameset.Mapmsg.缩放坐标.y >= gameset.Mapmsg.MAPSIZEY - gameset.Mapmsg.NT / 2) ? (gameset.Mapmsg.NT - gameset.Mapmsg.MAPSIZEY) :
		(gameset.Mapmsg.缩放坐标.y <= gameset.Mapmsg.NT / 2 - 1) ? 0 : (gameset.Mapmsg.NT / 2 - 1 - gameset.Mapmsg.缩放坐标.y);
	gameset.Mapmsg.changedSize = changedSize;
	gameset.Mapmsg.XD = gameset.Mapmsg.YD = 0;
	testDRBP();
	gameset.Mapmsg.DSIZE = SIZE;
}
void SETTINGS::setDifValueRBP(RBP rbp) {
	gameset.Mapmsg.difValueOfX = rbp.x;
	gameset.Mapmsg.difValueOfY = rbp.y;
}
void SETTINGS::setBirthRBP(RBP rbp) {
	gameset.Mapmsg.出生坐标 = rbp;
	setRedioRBP(gameset.Mapmsg.出生坐标);
}
void SETTINGS::setRedioRBP(RBP rbp) {
	gameset.Mapmsg.缩放坐标 = rbp;
}
void SETTINGS::setMaincityRBP(RBP rbp) {
	gameset.Mapmsg.主城坐标 = rbp;
	setDRBP({});
	gameset.Mapmsg.CPX = (gameset.Mapmsg.主城坐标.x >= gameset.Mapmsg.MAPSIZEX - gameset.Mapmsg.NW / 2) ? (gameset.Mapmsg.NW - gameset.Mapmsg.MAPSIZEX) :
		(gameset.Mapmsg.主城坐标.x <= gameset.Mapmsg.NW / 2 - 1) ? 0 : (gameset.Mapmsg.NW / 2 - 1 - gameset.Mapmsg.主城坐标.x);
	gameset.Mapmsg.CPY = (gameset.Mapmsg.主城坐标.y >= gameset.Mapmsg.MAPSIZEY - gameset.Mapmsg.NT / 2) ? (gameset.Mapmsg.NT - gameset.Mapmsg.MAPSIZEY) :
		(gameset.Mapmsg.主城坐标.y <= gameset.Mapmsg.NT / 2 - 1) ? 0 : (gameset.Mapmsg.NT / 2 - 1 - gameset.Mapmsg.主城坐标.y);
}
void SETTINGS::setCPRBP(RBP rbp) {
	gameset.Mapmsg.CPX = rbp.x;
	gameset.Mapmsg.CPY = rbp.y;
}
void SETTINGS::setDRBP(RBP rbp) {
	gameset.Mapmsg.XD = rbp.x;
	gameset.Mapmsg.YD = rbp.y;
	gameset.Mapmsg.缩放坐标.x = -gameset.Mapmsg.CPX - gameset.Mapmsg.XD / SIZE + gameset.Mapmsg.NW / 2 - 1;
	gameset.Mapmsg.缩放坐标.y = -gameset.Mapmsg.CPY - gameset.Mapmsg.YD / SIZE + gameset.Mapmsg.NT / 2 - 1;
}
void SETTINGS::setNRBP(RBP rbp) {
	gameset.Mapmsg.NX = rbp.x;
	gameset.Mapmsg.NY = rbp.y;
}
void SETTINGS::setURBP(RBP rbp) {
	gameset.Mapmsg.NXU = rbp.x;
	gameset.Mapmsg.NYU = rbp.y;
}
void SETTINGS::setWinSizeRBP() {
	gameset.Mapmsg.num_t > gameset.Mapmsg.MAPSIZEY ? gameset.Mapmsg.num_t = gameset.Mapmsg.MAPSIZEY : 0;
	gameset.Mapmsg.num_w > gameset.Mapmsg.MAPSIZEX ? gameset.Mapmsg.num_w = gameset.Mapmsg.MAPSIZEX : 0;
}
void SETTINGS::setNWinSize(RBP rbp) {
	gameset.Mapmsg.NW = rbp.x;
	gameset.Mapmsg.NT = rbp.y;
}
void SETTINGS::setLSize() {
	gameset.Mapmsg.LSIZE = (scx - 3 * OSIZE) / gameset.Mapmsg.MAPSIZEX + 1 > scy / gameset.Mapmsg.MAPSIZEY + 1 ?
		(scx - 3 * OSIZE) / gameset.Mapmsg.MAPSIZEX + 1 : scy / gameset.Mapmsg.MAPSIZEY + 1;
	if (gameset.Mapmsg.LSIZE * 4 < OSIZE)gameset.Mapmsg.LSIZE = OSIZE / 4;
}
void SETTINGS::testDRBP() {
	if (drawmsgs.have) {
		if (scx - 6 * OSIZE < returnMapmsg().MAPSIZEX * SIZE) {
			if (returnMapmsg().XD < -(returnMapmsg().MAPSIZEX * SIZE + returnMapmsg().RX) + (-returnMapmsg().CPX + returnMapmsg().NW) * SIZE + 3 * OSIZE) {
				setDRBP({ -(returnMapmsg().MAPSIZEX * SIZE + returnMapmsg().RX) + (-returnMapmsg().CPX + returnMapmsg().NW) * SIZE + 3 * OSIZE ,returnMapmsg().YD,0 });
			}
			else if (returnMapmsg().XD > -returnMapmsg().CPX * SIZE + 3 * OSIZE) {
				setDRBP({ -returnMapmsg().CPX * SIZE + 3 * OSIZE ,returnMapmsg().YD,0 });
			}
		}
		else {
			setDRBP({ 3 * OSIZE ,returnMapmsg().YD,0 });
			SIZE = (scx - 3 * OSIZE) / returnMapmsg().MAPSIZEX;
		}
	}
	else {
		if (scx - 3 * OSIZE < returnMapmsg().MAPSIZEX * SIZE) {
			if (returnMapmsg().XD < -(returnMapmsg().MAPSIZEX * SIZE + returnMapmsg().RX) + (-returnMapmsg().CPX + returnMapmsg().NW) * SIZE + 3 * OSIZE) {
				setDRBP({ -(returnMapmsg().MAPSIZEX * SIZE + returnMapmsg().RX) + (-returnMapmsg().CPX + returnMapmsg().NW) * SIZE + 3 * OSIZE ,returnMapmsg().YD,0 });
			}
			else if (returnMapmsg().XD > -returnMapmsg().CPX * SIZE + 3 * OSIZE) {
				setDRBP({ -returnMapmsg().CPX * SIZE + 3 * OSIZE ,returnMapmsg().YD,0 });
			}
		}
		else {
			setDRBP({ 3 * OSIZE ,returnMapmsg().YD,0 });
			SIZE = (scx - 3 * OSIZE) / returnMapmsg().MAPSIZEX;
		}
	}
	if (scy < returnMapmsg().MAPSIZEY * SIZE) {
		if (returnMapmsg().YD < -(returnMapmsg().MAPSIZEY * SIZE + returnMapmsg().RY) + (-returnMapmsg().CPY + returnMapmsg().NT) * SIZE) {
			setDRBP({ returnMapmsg().XD , -(returnMapmsg().MAPSIZEY * SIZE + returnMapmsg().RY) + (-returnMapmsg().CPY + returnMapmsg().NT) * SIZE,0 });
		}
		else if (returnMapmsg().YD > -returnMapmsg().CPY * SIZE) {
			setDRBP({ returnMapmsg().XD ,-returnMapmsg().CPY * SIZE,0 });
		}
	}
	else {
		setDRBP({ returnMapmsg().XD ,0,0 });
		SIZE = scy / returnMapmsg().MAPSIZEY;
	}
}
RBP SETTINGS::returnURBP(int num) {
	return { gameset.Mapmsg.NXU,gameset.Mapmsg.NYU,num };
}
void SETTINGS::clear_Now_Mapmsg() {
	gameset.Mapmsg = {};
	SIZE = OSIZE;
}

void SETTINGS::SaveMapmsg(ofstream& ofs) { gameset.Mapmsg.Save(ofs); }
void SETTINGS::LoadMapmsg(ifstream& ifs) { gameset.Mapmsg.Load(ifs); }
//设置玩家数量与阵营
void SETTINGS::setSelf(int mask) { gameset.camp.self_mask = mask; }
void SETTINGS::setPlayerAndCamp(Player_Camp pc) { gameset.camp = pc; }
void SETTINGS::setPlayernums(int num) { for (int i = 0; i < num; ++i)gameset.camp.Playernums.emplace_back(num); }
void SETTINGS::setCampmsg(vector<vector<int>>camp) { gameset.camp.camp = camp; }
bool SETTINGS::setCampmsg(int c1, int c2, bool ally) {
	if (gameset.camp.camp.size() < c1)return false;
	if (ally) {
		bool have = false;
		for (int i = 0; i < gameset.camp.camp[c1 - 1].size(); ++i) {
			if (gameset.camp.camp[c1 - 1][i] == c2) {
				have = true;
				break;
			}
		}
		if (!have)gameset.camp.camp[c1 - 1].emplace_back(c2);
	}
	else {
		int num = -1;
		for (int i = 0; i < gameset.camp.camp[c1 - 1].size(); ++i) {
			if (gameset.camp.camp[c1 - 1][i] == c2) {
				num = i;
				break;
			}
		}
		if (num >= 0)gameset.camp.camp[c1 - 1].erase(gameset.camp.camp[c1 - 1].begin() + num);
	}
	return true;
}
bool SETTINGS::testCampTrue(int c1, int c2) {
	if (gameset.camp.camp.empty())return false;
	int ccamp = -1;
	for (int i = 0; i < gameset.camp.camp.size(); ++i) {
		for (int j = 0; j < gameset.camp.camp[i].size(); ++j) {
			if (c1 == gameset.camp.camp[i][j]) {
				ccamp = i;
				break;
			}
		}
		if (ccamp >= 0)break;
	}
	if (ccamp < 0)return false;
	for (int i = 0; i < gameset.camp.camp[ccamp].size(); ++i) {
		if (gameset.camp.camp[ccamp][i] == c2)return true;
	}
	return false;
}
void SETTINGS::PlayerFail(int num) {
	if (gameset.camp.Playernums.size() >= num)gameset.camp.Playernums.erase(gameset.camp.Playernums.begin() + (num - 1));
	for (int i = gameset.camp.camp.size() - 1; i >= 0; --i) {
		if (gameset.camp.camp.empty())break;
		for (int j = 0; j < gameset.camp.camp[i].size(); ++j) {
			if (gameset.camp.camp[i][j] == num) {
				gameset.camp.camp[i].erase(gameset.camp.camp[i].begin() + j);
				break;
			}
		}
		if (i == num - 1)gameset.camp.camp.erase(gameset.camp.camp.begin() + i);
	}
}
int SETTINGS::returnPlayernums() { return gameset.camp.Playernums.size(); }
int SETTINGS::returnCampnums() { return gameset.camp.camp.size(); }
int SETTINGS::returnCampmember_nums(int num) { return gameset.camp.camp[num - 1].size(); }
int SETTINGS::returnSelfmask() { return gameset.camp.self_mask; }
int SETTINGS::returnSelfCampMask() {
	for (int i = 0; i < gameset.camp.camp.size(); ++i) {
		for (int j = 0; j < gameset.camp.camp[i].size(); ++j) {
			if (gameset.camp.camp[i][j] == gameset.camp.self_mask)return i;
		}
	}
}
void SETTINGS::ClearPlayerandCamp() { gameset.camp = {}; }
Player_Camp SETTINGS::returnPlayerAndCamp() { return gameset.camp; }
//设置游戏模式相关参数
void SETTINGS::setGameMode(int mod) { gameset.gamemsg.mode = mod; }
void SETTINGS::setArchiveName(string name) { gameset.gamemsg.arname = name; }
void SETTINGS::setGame_Name(string name) { gameset.gamemsg.name = name; }
void SETTINGS::setGame_MapcreateMode(int mod) { gameset.gamemsg.mode_CreateMap = mod; }
void SETTINGS::setGame_Seed(int seed) { gameset.gamemsg.seed = seed; }
void SETTINGS::setGame_MapX(int x) { gameset.gamemsg.MAPX = x; }
void SETTINGS::setGame_MapY(int y) { gameset.gamemsg.MAPY = y; }
void SETTINGS::setGame_Level(int lev) { gameset.gamemsg.GameLevel = lev; }
void SETTINGS::setGame_Fog(int mod) { gameset.gamemsg.WarFog = mod; }
void SETTINGS::setGame_Brithplace(int mod) { gameset.gamemsg.BrithPlace = mod; }
void SETTINGS::setGame_Wincond(vector<int>cond) { gameset.gamemsg.WinCondition = cond; }
void SETTINGS::setGamemsg(Gamemode_Message gm) { gameset.gamemsg = gm; }
void SETTINGS::ClearGamemsg() { gameset.gamemsg = {}; }
Gamemode_Message SETTINGS::returnGamemsg() { return gameset.gamemsg; }
//游戏结束条件判断
void SETTINGS::setGameOver_Mask(vector<int>mask) {
	if (gameset.gamemsg.mode == 1) {
		for (int i = 0; i < gameset.edtmsg.wins.size(); ++i) {
			if (gameset.edtmsg.wins[i].kind >= 0) {
				gameset.overmsg.winmasks.emplace_back(gameset.edtmsg.wins[i].kind);
				gameset.overmsg.winCond.emplace_back(false);
			}
			else gameset.overmsg.failmasks.emplace_back(gameset.edtmsg.wins[i].kind);
		}
	}
	else if (gameset.gamemsg.mode == 2) {
		for (int i : mask) {
			gameset.overmsg.winmasks.emplace_back(i);
			gameset.overmsg.winCond.emplace_back(false);
		}
	}
	else if (gameset.gamemsg.mode == 3) {
		for (int i : mask) {
			gameset.overmsg.winmasks.emplace_back(i + 4);
			gameset.overmsg.winCond.emplace_back(false);
		}
	}
}
void SETTINGS::TestGameCondition(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players) {
	if (sets.returnGamemsg().mode == 1) {
		for (int i = 0; i < players.size(); ++i) {
			if (players[i]->returnfri() == gameset.camp.self_mask) {
				bool have = false;
				for (int n = 0; n < gameset.overmsg.failmasks.size(); ++n) {
					if (gameset.overmsg.failmasks[n] == -1) {
						if (players[i]->TestResLose()) {
							gameset.overmsg.GameFail = true;
							return;
						}
						have = true;
					}
					else if (gameset.overmsg.failmasks[n] == -2) {
						if (!players[i]->TestHouseExist()) {
							gameset.overmsg.GameFail = true;
							return;
						}
						have = true;
					}
				}
				if (!have) {
					if (returnPlayersStaticValue() == 1 && !players[i]->TestMainCityExist()) {
						gameset.overmsg.GameFail = true;
						return;
					}
					else if (returnPlayersStaticValue() > 1 && !players[i]->TestBuildingExist()) {
						gameset.overmsg.GameFail = true;
						return;
					}
				}
			}
		}
		for (int i = 0; i < players.size(); ++i) {
			if (players[i]->returnfri() == gameset.camp.self_mask) {
				for (int n = 0; n < gameset.overmsg.winmasks.size(); ++n) {
					if (gameset.overmsg.winmasks[n] == 11) {
						int value = 0;
						for (int e = 0; e < gameset.edtmsg.wins.size(); ++e) {
							if (gameset.edtmsg.wins[e].kind == gameset.overmsg.winmasks[n]) {
								value = gameset.edtmsg.wins[e].value;
								break;
							}
						}
						if (players[i]->returnCountryRes().食物 >= value)gameset.overmsg.winCond[n] = true;
						else gameset.overmsg.winCond[n] = false;
					}
					else if (gameset.overmsg.winmasks[n] == 12) {
						int value = 0;
						for (int e = 0; e < gameset.edtmsg.wins.size(); ++e) {
							if (gameset.edtmsg.wins[e].kind == gameset.overmsg.winmasks[n]) {
								value = gameset.edtmsg.wins[e].value;
								break;
							}
						}
						if (players[i]->returnCountryRes().木材 >= value)gameset.overmsg.winCond[n] = true;
						else gameset.overmsg.winCond[n] = false;
					}
					else if (gameset.overmsg.winmasks[n] == 13) {
						int value = 0;
						for (int e = 0; e < gameset.edtmsg.wins.size(); ++e) {
							if (gameset.edtmsg.wins[e].kind == gameset.overmsg.winmasks[n]) {
								value = gameset.edtmsg.wins[e].value;
								break;
							}
						}
						if (players[i]->returnCountryRes().石材 >= value)gameset.overmsg.winCond[n] = true;
						else gameset.overmsg.winCond[n] = false;
					}
					else if (gameset.overmsg.winmasks[n] == 14) {
						int value = 0;
						for (int e = 0; e < gameset.edtmsg.wins.size(); ++e) {
							if (gameset.edtmsg.wins[e].kind == gameset.overmsg.winmasks[n]) {
								value = gameset.edtmsg.wins[e].value;
								break;
							}
						}
						if (players[i]->returnCountryRes().贝壳 >= value)gameset.overmsg.winCond[n] = true;
						else gameset.overmsg.winCond[n] = false;
					}
					else if (gameset.overmsg.winmasks[n] == 15) {
						int value = 0;
						for (int e = 0; e < gameset.edtmsg.wins.size(); ++e) {
							if (gameset.edtmsg.wins[e].kind == gameset.overmsg.winmasks[n]) {
								value = gameset.edtmsg.wins[e].value;
								break;
							}
						}
						if (players[i]->returnRealHumanValue() >= value)gameset.overmsg.winCond[n] = true;
						else gameset.overmsg.winCond[n] = false;
					}
					else if (gameset.overmsg.winmasks[n] == 16) {
						int value = 0;
						for (int e = 0; e < gameset.edtmsg.wins.size(); ++e) {
							if (gameset.edtmsg.wins[e].kind == gameset.overmsg.winmasks[n]) {
								value = gameset.edtmsg.wins[e].value;
								break;
							}
						}
						if (players[i]->returnBuildValue() >= value)gameset.overmsg.winCond[n] = true;
						else gameset.overmsg.winCond[n] = false;
					}
					else if (gameset.overmsg.winmasks[n] == 17) {
						if (players[i]->TestGetMapBlocks(m))gameset.overmsg.winCond[n] = true;
						else gameset.overmsg.winCond[n] = false;
					}
					else if (gameset.overmsg.winmasks[n] == 20) {
						int value = 0;
						for (int e = 0; e < gameset.edtmsg.wins.size(); ++e) {
							if (gameset.edtmsg.wins[e].kind == gameset.overmsg.winmasks[n]) {
								value = gameset.edtmsg.wins[e].value;
								break;
							}
						}
						if (numOfgame >= value)gameset.overmsg.winCond[n] = true;
					}
				}
			}
		}
		for (int i = 0; i < players.size(); ++i) {
			for (int n = 0; n < gameset.overmsg.winmasks.size(); ++n) {
				if (gameset.overmsg.winmasks[n] == 18) {
					if (!players[i]->TestHouseExist()) {
						players[i]->ClearResource(m);
						players[i]->SetPlayerDead();
					}
				}
				else if (gameset.overmsg.winmasks[n] == 19) {
					if (!players[i]->TestBuildingExist()) {
						players[i]->SetPlayerDead();
					}
				}
			}
		}
		bool playwin = true;
		for (int n = 0; n < players.size(); ++n) {
			if (players[n]->returnfri() == gameset.camp.self_mask) {
				if (players[n]->returnplayerDid()) {
					gameset.overmsg.GameFail = true;
					return;
				}
			}
			else if (!players[n]->returnplayerDid()) {
				playwin = false;
				break;
			}
		}
		bool br = true;
		for (int i = 0; i < gameset.overmsg.winCond.size(); ++i) { if (!(gameset.overmsg.winmasks[i] == 18 || gameset.overmsg.winmasks[i] == 19) && !gameset.overmsg.winCond[i]) { br = false; break; } }
		for (int i = 0; i < gameset.overmsg.winmasks.size(); ++i) { if ((gameset.overmsg.winmasks[i] == 18 || gameset.overmsg.winmasks[i] == 19) && !playwin) { br = false; break; } }
		if (br) { gameset.overmsg.GameWin = true; return; }
		return;
	}
	else if (sets.returnGamemsg().mode == 2) {
		if (gameset.overmsg.winmasks.empty()) {
			for (int i = 0; i < players.size(); ++i) {
				if (players[i]->returnfri() == gameset.camp.self_mask) {
					if (!players[i]->TestMainCityExist()) gameset.overmsg.GameFail = true;
					break;
				}
			}
			return;
		}
		for (int i = 0; i < players.size(); ++i) {
			if (players[i]->returnfri() == gameset.camp.self_mask) {
				for (int n = 0; n < gameset.overmsg.winmasks.size(); ++n) {
					if (!gameset.overmsg.winCond[n]) {
						if (gameset.overmsg.winmasks[n] == 1) {
							if (players[i]->returnMainCityGread() == 10)gameset.overmsg.winCond[n] = true;
						}
						else if (gameset.overmsg.winmasks[n] == 2) {
							if (players[i]->returnBuildValue() >= 60)gameset.overmsg.winCond[n] = true;
							else gameset.overmsg.winCond[n] = false;
						}
						else if (gameset.overmsg.winmasks[n] == 3) {
							if (players[i]->returnHumanValue() >= 300) gameset.overmsg.winCond[n] = true;
							else gameset.overmsg.winCond[n] = false;
						}
						else if (gameset.overmsg.winmasks[n] == 4) {
							if (numOfgame > 200)gameset.overmsg.winCond[n] = true;
							else gameset.overmsg.winCond[n] = false;
						}
					}
				}
			}
		}
		bool br = true;
		for (int i = 0; i < gameset.overmsg.winCond.size(); ++i) {
			if (!gameset.overmsg.winCond[i]) {
				br = false;
				break;
			}
		}
		if (br) {
			gameset.overmsg.GameWin = true;
			return;
		}
		for (int i = 0; i < players.size(); ++i) {
			if (players[i]->returnfri() == gameset.camp.self_mask) {
				if (!players[i]->TestMainCityExist()) {
					gameset.overmsg.GameFail = true;
					return;
				}
			}
		}
	}
	else if (sets.returnGamemsg().mode == 3) {
		for (int i = 0; i < players.size(); ++i) {
			for (int n = 0; n < gameset.overmsg.winmasks.size(); ++n) {
				if (!gameset.overmsg.winCond[n]) {
					if (gameset.overmsg.winmasks[n] == 5) {
						if (!players[i]->TestMainCityExist())players[i]->SetPlayerDead();
					}
					else if (gameset.overmsg.winmasks[n] == 6) {
						if (!players[i]->TestBuildingExist())players[i]->SetPlayerDead();
					}
					else if (gameset.overmsg.winmasks[n] == 7) {
						if (!players[i]->TestArmyExist())players[i]->SetPlayerDead();
					}
				}
			}
		}
		bool fail = true;
		for (int i : gameset.camp.camp[returnSelfCampMask()]) {
			for (int n = 0; n < players.size(); ++n) {
				if (players[n]->returnfri() == i) {
					if (!players[n]->returnplayerDid()) {
						fail = false;
						break;
					}
				}
			}
			if (!fail)break;
		}
		if (fail) {
			gameset.overmsg.GameFail = true;
			return;
		}
		bool win = true;
		for (int i = 0; i < players.size(); ++i) {
			if (!testCampTrue(returnSelfmask(), players[i]->returnfri())) {
				if (!players[i]->returnplayerDid()) {
					win = false;
					return;
				}
			}
		}
		if (win)gameset.overmsg.GameWin = true;
	}
}
vector<bool> SETTINGS::returnWinCond() { return gameset.overmsg.winCond; }
bool SETTINGS::returnWinCond_State(int num) {
	for (int i = 0; i < gameset.overmsg.winmasks.size(); ++i) {
		if (num == gameset.overmsg.winmasks[i])return gameset.overmsg.winCond[i];
	}
}
bool SETTINGS::returnGameFail() { return gameset.overmsg.GameFail; }
bool SETTINGS::returnGameWin() { return gameset.overmsg.GameWin; }
GameOver_Message SETTINGS::returnGameOvermsg() { return gameset.overmsg; }
//游戏统计数据设置
void SETTINGS::PushAGameStatistic() {
	Game_Statistics gs;
	gameset.playersStatics.emplace_back(gs);
}
void SETTINGS::setGameStatic_build(int num, int value) {
	if (num >= gameset.playersStatics.size())return;
	gameset.playersStatics[num].build += value;
}
void SETTINGS::setGameStatic_losebuild(int num, int value) {
	if (num >= gameset.playersStatics.size())return;
	gameset.playersStatics[num].losebuild += value;
}
void SETTINGS::setGameStatic_train(int num, int value) {
	if (num >= gameset.playersStatics.size())return;
	gameset.playersStatics[num].train += value;
}
void SETTINGS::setGameStatic_deadunit(int num, int value) {
	if (num >= gameset.playersStatics.size())return;
	gameset.playersStatics[num].deadunit += value;
}
void SETTINGS::setGameStatic_des_building(int num, int value) {
	if (num >= gameset.playersStatics.size())return;
	gameset.playersStatics[num].des_building += value;
}
void SETTINGS::setGameStatic_kill_unit(int num, int value) {
	if (num >= gameset.playersStatics.size())return;
	gameset.playersStatics[num].kill_unit += value;
}
void SETTINGS::setGameStatic_get_civilian(int num, int value) {
	if (num >= gameset.playersStatics.size())return;
	gameset.playersStatics[num].get_civilian += value;
}
void SETTINGS::setGameStatic_dead_civilian(int num, int value) {
	if (num >= gameset.playersStatics.size())return;
	gameset.playersStatics[num].dead_civilian += value;
}
void SETTINGS::setGameStatic_tran_environment(int num, int value) {
	if (num >= gameset.playersStatics.size())return;
	gameset.playersStatics[num].tran_environment += value;
}
void SETTINGS::setGameStatic_food(int num, int value) {
	if (num >= gameset.playersStatics.size())return;
	gameset.playersStatics[num].get_food += value;
}
void SETTINGS::setGameStatic_wood(int num, int value) {
	if (num >= gameset.playersStatics.size())return;
	gameset.playersStatics[num].get_wood += value;
}
void SETTINGS::setGameStatic_stone(int num, int value) {
	if (num >= gameset.playersStatics.size())return;
	gameset.playersStatics[num].get_stone += value;
}
void SETTINGS::setGameStatic_money(int num, int value) {
	if (num >= gameset.playersStatics.size())return;
	gameset.playersStatics[num].get_money += value;
}
void SETTINGS::setGameStatic_usedfood(int num, int value) {
	if (num >= gameset.playersStatics.size())return;
	gameset.playersStatics[num].used_food += abs(value);
}
void SETTINGS::setGameStatic_usedwood(int num, int value) {
	if (num >= gameset.playersStatics.size())return;
	gameset.playersStatics[num].used_wood += abs(value);
}
void SETTINGS::setGameStatic_usedstone(int num, int value) {
	if (num >= gameset.playersStatics.size())return;
	gameset.playersStatics[num].used_stone += abs(value);
}
void SETTINGS::setGameStatic_usedmoney(int num, int value) {
	if (num >= gameset.playersStatics.size())return;
	gameset.playersStatics[num].used_money += abs(value);
}
Game_Statistics SETTINGS::returnPlayersStatic(int num) { return gameset.playersStatics[num]; }
int SETTINGS::returnPlayersStaticValue() { return gameset.playersStatics.size(); }
//设置游戏开始与结束时间
void SETTINGS::setStartTime() { gameset.start = time(nullptr); }
void SETTINGS::setEndTime() { gameset.end = time(nullptr); }
string SETTINGS::returnContinueTime() {
	string str = u8"";
	time_t end = time(nullptr);
	long long t = (long long)difftime(end, gameset.start);
	str = u8" " + to_string(t / 3600) + u8"时 " + to_string((t % 3600) / 60) + u8"分 " + to_string(t % 60) + u8"秒";
	return str;
}
string SETTINGS::returnPlayTime() {
	string str = u8"";
	long long t = (long long)difftime(gameset.end, gameset.start);
	str = u8" " + to_string(t / 3600) + u8"时 " + to_string((t % 3600) / 60) + u8"分 " + to_string(t % 60) + u8"秒";
	return str;
}
time_t SETTINGS::returnStartTime() { return gameset.start; }
//设置离开游戏参数
void SETTINGS::setGameLeave(bool b) { gameset.gameleave = b; }
bool SETTINGS::returnGameLeave() { return gameset.gameleave; }
//设置地图编辑器相关参数
void SETTINGS::setEdtname(string name) { gameset.edtmsg.name = name; }
void SETTINGS::setEdtstate(string state) { gameset.edtmsg.state = state; }
void SETTINGS::setEdtBrithRBP(vector<RBP>rbp) { gameset.edtmsg.brithplace = rbp; }
void SETTINGS::delEdtBrithRBP(RBP rbp) {
	for (int i = 0; i < gameset.edtmsg.brithplace.size(); ++i) {
		if (equalRBP(rbp, gameset.edtmsg.brithplace[i])) {
			gameset.edtmsg.brithplace.erase(gameset.edtmsg.brithplace.begin() + i);
			break;
		}
	}
}
void SETTINGS::setEdtCamp(vector<vector<int>>camp) { gameset.edtmsg.playersMask = camp; }
void SETTINGS::setEdtPlayers(int num) { gameset.edtmsg.players = num; }
void SETTINGS::setEdtkind(int k) { gameset.edtmsg.mapkind = k; }
void SETTINGS::setEdtAuther(string str) { gameset.edtmsg.auther = str; }
void SETTINGS::setEdtVersion(string str) { gameset.edtmsg.version = str; }
void SETTINGS::setEdtWins(vector<winmsg>vec) { gameset.edtmsg.wins = vec; }
void SETTINGS::setEdtAiBAU(bool is) { gameset.edtmsg.aiBuildandUpgarde = is; }
void SETTINGS::setEdtPlayerBAU(bool is) { gameset.edtmsg.playerBuildandUpgarde = is; }
void SETTINGS::setEdtRes(Resource res) { gameset.edtmsg.res = res; }
void SETTINGS::setEdtMapretio(string str) { gameset.edtmsg.mapretio = str; }
void SETTINGS::setEdtMapnums(int mapnum[6]) { for (int i = 0; i < 6; ++i)gameset.edtmsg.mapnum[i] = mapnum[i]; }
void SETTINGS::setEdtmsg(Editor_MapMessage em) { gameset.edtmsg = em; }
void SETTINGS::setEdtLockmsg(bool is) { gameset.edtmsg.isLockmap = is; }
void SETTINGS::setEdtPassmask(int num) { gameset.edtmsg.passmask = num; }
void SETTINGS::setEdtMTC(bool is) { gameset.edtmsg.ModetwoCont = is; }
void SETTINGS::setEdtPlaymsg(string datetime, string playtime) {
	if (gameset.edtmsg.playmsg.win_count == 0) {
		gameset.edtmsg.playmsg.open = true;
		gameset.edtmsg.playmsg.first_usebout = gameset.edtmsg.playmsg.quick_usebout = numOfgame;
		gameset.edtmsg.playmsg.first_wintime = gameset.edtmsg.playmsg.quick_wintime = datetime;
		gameset.edtmsg.playmsg.frist_win_playtime = gameset.edtmsg.playmsg.quick_win_playtime = playtime;
	}
	else if (gameset.edtmsg.playmsg.quick_usebout > numOfgame) {
		gameset.edtmsg.playmsg.quick_usebout = numOfgame;
		gameset.edtmsg.playmsg.quick_wintime = datetime;
		gameset.edtmsg.playmsg.quick_win_playtime = playtime;
	}
	gameset.edtmsg.playmsg.win_count++;
	if (!gameset.edtmsg.playmsg.open)gameset.edtmsg.playmsg.open = true;
}
Editor_MapMessage SETTINGS::returnEdtmsg() { return gameset.edtmsg; }
void SETTINGS::SaveEdtsettings(ofstream& ofs) {//保存之前提前设置好显示信息文本
	gameset.edtmsg.texts.clear();
	vector<string>strt = {};
	{
		string str = gameset.edtmsg.name;
		if (gameset.edtmsg.name.empty())str += u8"未知地图名称";
		else {
			strt = textedt.CatStrings_utf8(gameset.edtmsg.name, 3.8 * OSIZE, OSIZE / 4);
			for (string str : strt)gameset.edtmsg.texts.emplace_back(str);
			strt.clear();
		}
	}
	if (!gameset.edtmsg.state.empty()) {
		string str = u8"  " + gameset.edtmsg.state;
		strt = textedt.CatStrings_utf8(str, 3.8 * OSIZE, OSIZE / 4);
		for (string strb : strt)gameset.edtmsg.texts.emplace_back(strb);
		strt.clear();
	}
	gameset.edtmsg.texts.emplace_back(u8"______________________________");
	if (gameset.edtmsg.playmsg.open) {
		gameset.edtmsg.texts.emplace_back(u8"通关次数:" + to_string(gameset.edtmsg.playmsg.win_count));
		gameset.edtmsg.texts.emplace_back(u8"首次通关日期:");
		gameset.edtmsg.texts.emplace_back(gameset.edtmsg.playmsg.first_wintime);
		gameset.edtmsg.texts.emplace_back(u8"首次通关用时:" + gameset.edtmsg.playmsg.frist_win_playtime);
		gameset.edtmsg.texts.emplace_back(u8"首次通关用总回合:" + to_string(gameset.edtmsg.playmsg.first_usebout));
		gameset.edtmsg.texts.emplace_back(u8"最快通关日期");
		gameset.edtmsg.texts.emplace_back(gameset.edtmsg.playmsg.quick_wintime);
		gameset.edtmsg.texts.emplace_back(u8"最快通关用时:" + gameset.edtmsg.playmsg.quick_win_playtime);
		gameset.edtmsg.texts.emplace_back(u8"最快通关用总回合:" + to_string(gameset.edtmsg.playmsg.quick_usebout));
		gameset.edtmsg.texts.emplace_back(u8"______________________________");
	}
	gameset.edtmsg.texts.emplace_back(u8"地图尺寸:(" + to_string(gameset.Mapmsg.MAPSIZEX) + u8"*" + to_string(gameset.Mapmsg.MAPSIZEY) + u8")");
	{
		gameset.edtmsg.texts.emplace_back(u8"区块统计:");
		string str = u8"  平原:" + to_string(gameset.edtmsg.mapnum[0]) + u8" 森林:" + to_string(gameset.edtmsg.mapnum[1]) + u8" 山地:" + to_string(gameset.edtmsg.mapnum[2]);
		gameset.edtmsg.texts.emplace_back(str);
		str = u8"  河流:" + to_string(gameset.edtmsg.mapnum[3]) + u8" 沙漠:" + to_string(gameset.edtmsg.mapnum[4]) + u8" 海洋:" + to_string(gameset.edtmsg.mapnum[5]);
		gameset.edtmsg.texts.emplace_back(str);
	}
	{
		gameset.edtmsg.texts.emplace_back(u8"有效面积:");
		strt = textedt.CatStrings_utf8(gameset.edtmsg.mapretio, 3.8 * OSIZE, OSIZE / 4);
		for (string strb : strt)gameset.edtmsg.texts.emplace_back(strb);
		strt.clear();
	}
	if (gameset.edtmsg.mapkind == 2) {
		gameset.edtmsg.texts.emplace_back(u8"初始资源额度:");
		gameset.edtmsg.texts.emplace_back(u8"  食物 " + to_string(gameset.edtmsg.res.食物) + u8" 木材" + to_string(gameset.edtmsg.res.木材));
		gameset.edtmsg.texts.emplace_back(u8"  石材 " + to_string(gameset.edtmsg.res.石材) + u8" 贝壳" + to_string(gameset.edtmsg.res.贝壳));
		gameset.edtmsg.texts.emplace_back(u8"胜利条件:");
		bool is = false;
		for (int i = 0; i < gameset.edtmsg.wins.size(); ++i) {
			if (gameset.edtmsg.wins[i].kind > 0) {
				string str = {};
				if (gameset.edtmsg.wins[i].kind == 11) str = u8"收集食物 ";
				else if (gameset.edtmsg.wins[i].kind == 12) str = u8"收集木材 ";
				else if (gameset.edtmsg.wins[i].kind == 13) str = u8"收集石材 ";
				else if (gameset.edtmsg.wins[i].kind == 14) str = u8"收集贝壳 ";
				else if (gameset.edtmsg.wins[i].kind == 15) str = u8"平民数量达 ";
				else if (gameset.edtmsg.wins[i].kind == 16) str = u8"建筑数量达 ";
				else if (gameset.edtmsg.wins[i].kind == 17) str = u8"占领地图区块超2/3";
				else if (gameset.edtmsg.wins[i].kind == 18) str = u8"摧毁所有民居";
				else if (gameset.edtmsg.wins[i].kind == 19) str = u8"摧毁所有建筑";
				else if (gameset.edtmsg.wins[i].kind == 20) str = u8"防守回合 ";
				if (gameset.edtmsg.wins[i].need) {
					if (gameset.edtmsg.wins[i].kind == 11 || gameset.edtmsg.wins[i].kind == 12 || gameset.edtmsg.wins[i].kind == 13 ||
						gameset.edtmsg.wins[i].kind == 14 || gameset.edtmsg.wins[i].kind == 15 ||
						gameset.edtmsg.wins[i].kind == 16 || gameset.edtmsg.wins[i].kind == 20)str += to_string(gameset.edtmsg.wins[i].value);
				}
				is = true;
				gameset.edtmsg.texts.emplace_back(u8"  " + str);
			}
		}
		if (!is) { gameset.edtmsg.texts.pop_back(); }
		is = false;
		gameset.edtmsg.texts.emplace_back(u8"附加失败条件(不对人机作用):");
		for (int i = 0; i < gameset.edtmsg.wins.size(); ++i) {
			if (gameset.edtmsg.wins[i].kind < 0) {
				string str = {};
				if (gameset.edtmsg.wins[i].kind == -1) str = u8"任一资源项负增长且库存耗尽";
				else if (gameset.edtmsg.wins[i].kind == -2) str = u8"民居(主城与民房)全部损毁拆除";
				is = true;
				gameset.edtmsg.texts.emplace_back(u8"  " + str);
			}
		}
		if (!is) { gameset.edtmsg.texts.pop_back(); }
		if (gameset.edtmsg.aiBuildandUpgarde)gameset.edtmsg.texts.emplace_back(u8"允许人机发展");
		else gameset.edtmsg.texts.emplace_back(u8"禁止人机发展");
		if (gameset.edtmsg.playerBuildandUpgarde)gameset.edtmsg.texts.emplace_back(u8"允许玩家发展");
		else gameset.edtmsg.texts.emplace_back(u8"禁止玩家发展");
	}
	else {
		gameset.edtmsg.texts.emplace_back(u8"玩家出生点：" + to_string(gameset.edtmsg.brithplace.size()));
		string strt = {};
		for (int i = 0; i < gameset.edtmsg.brithplace.size(); ++i) {
			if ((i + 1) % 4 == 1)strt += u8"  ";
			strt += u8"(" + to_string(gameset.edtmsg.brithplace[i].x + 1) + u8"," + to_string(gameset.edtmsg.brithplace[i].y + 1) + u8")  ";
			if ((i + 1) % 4 == 0) {
				gameset.edtmsg.texts.emplace_back(strt);
				strt = "";
			}
		}
		if (!strt.empty()) gameset.edtmsg.texts.emplace_back(strt);
	}
	{
		gameset.edtmsg.texts.emplace_back(u8"作者:");
		string str = u8"  " + gameset.edtmsg.auther;
		if (gameset.edtmsg.auther.empty()) {
			gameset.edtmsg.texts.pop_back();
			str = u8"未知地图作者";
			gameset.edtmsg.texts.emplace_back(str);
		}
		else {
			strt = textedt.CatStrings_utf8(str, 3.8 * OSIZE, OSIZE / 4);
			for (string strb : strt)gameset.edtmsg.texts.emplace_back(strb);
			strt.clear();
		}
	}
	{
		gameset.edtmsg.texts.emplace_back(u8"版本:");
		string str = u8"  " + gameset.edtmsg.version;
		if (gameset.edtmsg.version.empty()) {
			gameset.edtmsg.texts.pop_back();
			str = u8"未知地图版本";
			gameset.edtmsg.texts.emplace_back(str);
		}
		else {
			strt = textedt.CatStrings_utf8(str, 3.8 * OSIZE, OSIZE / 4);
			for (string strb : strt)gameset.edtmsg.texts.emplace_back(strb);
			strt.clear();
		}
		gameset.edtmsg.texts.emplace_back(u8"______________________________");
	}
	gameset.edtmsg.Save(ofs);
}
void SETTINGS::LoadEdtsettings(ifstream& ifs) { gameset.edtmsg.Load(ifs); }
//设置地图区块数量
void SETTINGS::setMapKind(int num, int value) { gameset.MapKind[num] = value; }
void SETTINGS::setMapKind_O(int num, bool add ) {
	if (add) {
		if (gameset.Mapmsg.MAPSIZEX * gameset.Mapmsg.MAPSIZEY > gameset.MapKind[num])gameset.MapKind[num]++;
	}
	else {
		if (gameset.MapKind[num] > 0)gameset.MapKind[num]--;
	}
}
int SETTINGS::returnMapKind(int num) { return gameset.MapKind[num]; }
//返回游戏回合数
void SETTINGS::setGameTime(int num) { gameset.numOfgame = num; }
int SETTINGS::returnGameTime() { return gameset.numOfgame; }
//进入游戏变量设置
void SETTINGS::setGameComing(bool com) { gameset.Come = com; }
bool SETTINGS::returnGameComing() { return gameset.Come; }
//游戏对局设置操作
void SETTINGS::ClearGameset() {
	gameset.camp = {};
	gameset.Come = false;
	gameset.gamemsg = {};
	gameset.Mapmsg = {};
	gameset.numOfgame = 1;
	SIZE = OSIZE;
	gameset.edtmsg = {};
	gameset.overmsg = {};
	gameset.gameleave = false;
	for (int i = 0; i < 6; ++i)gameset.MapKind[i] = 0;
	gameset.playersStatics = {};
	gameset.end = 0;
	gameset.start = 0;
}
void SETTINGS::SaveGamesettings(ofstream& ofs) {
	gameset.gamemsg.Save(ofs);
	gameset.Mapmsg.Save(ofs);
	gameset.camp.Save(ofs);
	gameset.edtmsg.Save(ofs);
	gameset.numOfgame = numOfgame;
	ofs.write((const char*)&gameset.numOfgame, sizeof(gameset.numOfgame));
	ofs.write((const char*)&SIZE, sizeof(SIZE));
	gameset.overmsg.Save(ofs);
	ofs.write((const char*)&gameset.MapKind, sizeof(gameset.MapKind));
	ofs.write((const char*)&gameset.end, sizeof(gameset.end));
	ofs.write((const char*)&gameset.start, sizeof(gameset.start));

	size_t size = gameset.playersStatics.size();
	ofs.write((const char*)&size, sizeof(size));
	for (const Game_Statistics& i : gameset.playersStatics) i.Save(ofs);
	chatbar.SaveChats(ofs);
}
void SETTINGS::LoadGamesettings(ifstream& ifs) {
	gameset.gamemsg.Load(ifs);
	gameset.Mapmsg.Load(ifs);
	gameset.camp.Load(ifs);
	gameset.edtmsg.Load(ifs);
	ifs.read((char*)&gameset.numOfgame, sizeof(gameset.numOfgame));
	numOfgame = gameset.numOfgame;
	ifs.read((char*)&SIZE, sizeof(SIZE));
	gameset.overmsg.Load(ifs);
	ifs.read((char*)&gameset.MapKind, sizeof(gameset.MapKind));
	ifs.read((char*)&gameset.end, sizeof(gameset.end));
	ifs.read((char*)&gameset.start, sizeof(gameset.start));

	size_t size;
	ifs.read((char*)&size, sizeof(size));
	gameset.playersStatics.resize(size);
	for (Game_Statistics& i : gameset.playersStatics) i.Load(ifs);
	chatbar.LoadChats(ifs);
}
//计时器
bool SETTINGS::setTimemsg(int time, string mask) {//time单位ms
	lock_guard<mutex>lock(timer.Lock);
	for (int i = 0; i < timer.timers.size(); ++i) {
		if (timer.timers[i].mask == mask) {
			QueryPerformanceCounter(&timer.timers[i].endCount);
			if ((timer.timers[i].endCount.QuadPart - timer.timers[i].startCount.QuadPart) * 1000 / timer.F.QuadPart > time) {
				timer.timers.erase(timer.timers.begin() + i);
				return true;
			}
			return false;
		}
	}
	Timer::clock tc;
	tc.mask = mask;
	tc.timing = true;
	QueryPerformanceCounter(&tc.startCount);
	timer.timers.emplace_back(tc);
	return false;
}
void SETTINGS::PopTimemsg(string str) {
	lock_guard<mutex>lock(timer.Lock);
	for (int i = 0; i < timer.timers.size(); ++i) {
		if (str == timer.timers[i].mask) {
			timer.timers.erase(timer.timers.begin() + i);
			break;
		}
	}
}
//获取当前时间
string SETTINGS::GetCurrentDateTime() {
	//获取当前时间
	time_t now = time(nullptr);//1970~总秒数
	tm t;
	localtime_s(&t, &now);//翻译成年月日时分秒...结构体tm  月份从0开始，年份从1900开始算
	std::stringstream ss;
	//格式化拼接
	ss << std::setfill('0') << std::setw(4) << t.tm_year + 1900 << UTG("-") <<//setw4输出宽度为4字符  setfill位数不够自动用0补
		std::setw(2) << t.tm_mon + 1 << UTG("-") <<
		std::setw(2) << t.tm_mday << UTG("_") <<
		std::setw(2) << t.tm_hour << UTG("-") <<
		std::setw(2) << t.tm_min << UTG("-") <<
		std::setw(2) << t.tm_sec;
	return ss.str();
}
string SETTINGS::GetAssignTime(time_t onetime) {
	//获取当前时间
	time_t now = onetime;//1970~总秒数
	tm t;
	localtime_s(&t, &now);//翻译成年月日时分秒...结构体tm  月份从0开始，年份从1900开始算
	std::stringstream ss;
	//格式化拼接
	ss << std::setfill('0') << std::setw(4) << t.tm_year + 1900 << UTG("年") <<//setw4输出宽度为4字符  setfill位数不够自动用0补
		std::setw(2) << t.tm_mon + 1 << UTG("月") <<
		std::setw(2) << t.tm_mday << UTG("日") <<
		std::setw(2) << t.tm_hour << UTG("时") <<
		std::setw(2) << t.tm_min << UTG("分");
	return ss.str();
}
string SETTINGS::GetAssignTime_D(time_t onetime) {
	//获取当前时间
	time_t now = onetime;//1970~总秒数
	tm t;
	localtime_s(&t, &now);//翻译成年月日时分秒...结构体tm  月份从0开始，年份从1900开始算
	std::stringstream ss;
	//格式化拼接
	ss << std::setfill('0') << std::setw(4) << t.tm_year + 1900 << UTG("年") <<//setw4输出宽度为4字符  setfill位数不够自动用0补
		std::setw(2) << t.tm_mon + 1 << UTG("月") <<
		std::setw(2) << t.tm_mday << UTG("日");
	return ss.str();
}
//获取阵营颜色标识
SDL_Color SETTINGS::returnColor(int mask) { return colors.pcs[mask - 1]; }

void SETTINGS::get_CSize_rbp(int& x, int& y) {
	x = x * (SIZE - gameset.Mapmsg.changedSize) / SIZE;
	y = y * (SIZE - gameset.Mapmsg.changedSize) / SIZE;
}
void SETTINGS::get_CorrectWin_rbp(RBP& rbp) {
	if (rbp.x <= 3 * OSIZE)rbp.x = 3 * OSIZE + 1;
	else if (rbp.x >= 3 * OSIZE + sets.returnMapmsg().NW * SIZE + sets.returnMapmsg().RX)rbp.x = 3 * OSIZE + sets.returnMapmsg().NW * SIZE + sets.returnMapmsg().RX - 1;
	if (rbp.y < 0)rbp.y = 0;
	else if (rbp.y >= sets.returnMapmsg().NT * SIZE + sets.returnMapmsg().RY)rbp.y = sets.returnMapmsg().NT * SIZE + sets.returnMapmsg().RY - 1;
}
void SETTINGS::get_TrueRetio_rbp(RBP& rbp) {
	if (setmsg.clicked_retio > 0) {
		rbp.x = rbp.x * 10 / setmsg.clicked_retio;
		rbp.y = rbp.y * 10 / setmsg.clicked_retio;
	}
	else {
		int winw = 0, winh = 0;
		SDL_GetWindowSize(*win, &winw, &winh);
		int rendx = 0, rendy = 0;
		SDL_GetRendererOutputSize(*rend, &rendx, &rendy);
		if ((double)winh / winw > (double)rendy / rendx) {
			int redioh = rendy * winw / rendx;
			rbp.x = rbp.x * rendx / winw;
			rbp.y -= (winh - redioh) / 2;
			if (rbp.y < 0)rbp.y = 0;
			else if (rbp.y > (winh - (winh - redioh) / 2))rbp.y = rendy;
			else rbp.y = rbp.y * rendx / winw;
		}
		else if ((double)winh / winw < (double)rendy / rendx) {
			int rediow = rendx * winh / rendy;
			rbp.y = rbp.y * rendy / winh;
			rbp.x -= (winw - rediow) / 2;
			if (rbp.x < 0)rbp.x = 0;
			else if (rbp.x > (winw - (winw - rediow) / 2))rbp.x = rendx;
			else rbp.x = rbp.x * rendy / winh;
		}
		else {
			rbp.x = rbp.x * rendx / winw;
			rbp.y = rbp.y * rendy / winh;
		}
	}
}
void SETTINGS::get_TrueRetio_rbp(int& x, int& y) {
	x = x * 10 / setmsg.clicked_retio;
	y = y * 10 / setmsg.clicked_retio;
	if (setmsg.clicked_retio > 0) {
		x = x * 10 / setmsg.clicked_retio;
		y = y * 10 / setmsg.clicked_retio;
	}
	else {
		int winw = 0, winh = 0;
		SDL_GetWindowSize(*win, &winw, &winh);
		int rendx = 0, rendy = 0;
		SDL_GetRendererOutputSize(*rend, &rendx, &rendy);
		if ((double)winh / winw > (double)rendy / rendx) {
			int redioh = rendy * winw / rendx;
			x = x * rendx / winw;
			y -= (winh - redioh) / 2;
			if (y < 0)y = 0;
			else if (y > (winh - (winh - redioh) / 2))y = rendy;
			else y = y * rendx / winw;
		}
		else if ((double)winh / winw < (double)rendy / rendx) {
			int rediow = rendx * winh / rendy;
			y = y * rendy / winh;
			x -= (winw - rediow) / 2;
			if (x < 0)x = 0;
			else if (x > (winw - (winw - rediow) / 2))x = rendx;
			else x = x * rendy / winh;
		}
		else {
			x = x * scx / winw;
			y = y * scy / winh;
		}
	}
}
void SETTINGS::get_StopSeconds(int multiple) {
	float sec = 1000 * multiple / setmsg.fps;
	set_fps.setstop_seconds(sec);
}
//设置窗口大小
void SETTINGS::setWinSize(int w, int h) {
	setmsg.winw = w;
	setmsg.winh = h;
}
SDL_Window* SETTINGS::returnWin() { return *win; }

TTF_Font* SETTINGS::returnfont_O2() { return font_O2; }
TTF_Font* SETTINGS::returnfont_O3() { return font_O3; }
TTF_Font* SETTINGS::returnfont_O4() { return font_O4; }
TTF_Font* SETTINGS::returnfont_O5() { return font_O5; }
int SETTINGS::returnfps_set() { return setmsg.fps; }
float SETTINGS::returnfps_sec() { return set_fps.returnstop_seconds(); }
settings_msg SETTINGS::returnsetmsg() { return setmsg; }
settings_msg& SETTINGS::returnSetmsg() { return setmsg; }
void SETTINGS::updateFPS(SDL_Renderer* rend, TTF_Font* font, int x, int y, SDL_Color color) { set_fps.updateFPS(rend, font, x, y, color); }
int SETTINGS::returnFPS() { return set_fps.GetFPS(); }

void SETTINGS::SaveSettings(ofstream& ofs) { setmsg.Save(ofs); }
void SETTINGS::LoadSettings(ifstream& ifs) { setmsg.Load(ifs); }

void SETTINGS::SetLocks(int mod, int mask) {//mod为1，mask应为关卡号;mod为2，mask可传任何值（其它所有模式全部解锁）
	if (mod == 1) { if (!gamelocks.PassLocks[mask - 1]) musicer.playsound(5); gamelocks.PassLocks[mask - 1] = true; }
	else if (mod == 2) { for (int i = 0; i < 5; ++i)gamelocks.GameModLocks[i] = true; }
	filecontroller.SaveGameLocks();
}
void SETTINGS::SaveLocks(ofstream& ofs) { gamelocks.Save(ofs); }
void SETTINGS::LoadLocks(ifstream& ifs) { gamelocks.Load(ifs); }
SETTINGS::GameLocks SETTINGS::returnGameLocks() { return gamelocks; }

SETTINGS::GameSets& SETTINGS::returnGameset() { return gameset; }
SETTINGS::Timer& SETTINGS::returnTimer() { return timer; }

void SETTINGS::SetGameOpen() { setmsg.GameopenSum++; }
bool SETTINGS::TestGameOpen() { return setmsg.GameopenSum; }
void SETTINGS::DelGameOpen() { setmsg.GameopenSum--; }

void SETTINGS::DestorySettingsRes() {
	win = nullptr;
	rend = nullptr;
	if (font_O2) {
		TTF_CloseFont(font_O2);
		font_O2 = nullptr;
	}
	if (font_O3) {
		TTF_CloseFont(font_O3);
		font_O3 = nullptr;
	}
	if (font_O4) {
		TTF_CloseFont(font_O4);
		font_O4 = nullptr;
	}
	if (font_O5) {
		TTF_CloseFont(font_O5);
		font_O5 = nullptr;
	}
	if (background)SDL_DestroyTexture(background);
	for (int i = 0; i < texts.size(); ++i) {
		if (texts[i])SDL_DestroyTexture(texts[i]);
	}
	buttons.DestoryButtonsRes();
}
