#pragma once
using namespace std;

void printFUNCTIONmessage(SDL_Renderer* rend);

void putARMYimage(int i, int j, int x, int y, vector<vector<MAP>>& m, SDL_Renderer* rend);
void putunitimage(int i, int j, int x, int y, vector<vector<Draw_map>>& m, SDL_Renderer* rend, int size);

void Drawpng(SDL_Renderer* rend, SDL_Texture* tex, int x, int y, int w, int h, int alpha = -1);
void Drawpng(SDL_Renderer* rend, SDL_Texture* tex, SDL_Rect rect, int alpha);
void Drawpng(SDL_Renderer* rend, SDL_Texture* tex, SDL_Rect rect);
void Drawpng(SDL_Renderer* rend, SDL_Texture* tex, SDL_Rect rect, SDL_Rect rectt);
SDL_Color easyxTosdl(COLORREF color);
void Drawrect(SDL_Renderer* rend, int x, int y, int w, int h, COLORREF ec, bool boolean = false);
void Drawrect(SDL_Renderer* rend, int x, int y, int w, int h, SDL_Color sc, bool boolean = false);
void Drawrect(SDL_Renderer* rend, RBP start, RBP end, SDL_Color sc, bool boolean = false);
void Drawrect(SDL_Renderer* rend, int x, int y, int w, int h, Uint8 r, Uint8 g, Uint8 b, Uint8 a, bool boolean = false);
void Drawrect(SDL_Renderer* rend, SDL_Rect rect, SDL_Color sc, bool boolean = false);
void CreateTheFont(TTF_Font** font, int size);
void Drawprint(SDL_Renderer* rend, TTF_Font* font, string str, int x, int y, SDL_Color color);
void Drawprint(SDL_Renderer* rend, TTF_Font* font, string str, SDL_Rect rect, SDL_Color color);
void Drawprint(SDL_Renderer* rend, string str, int size, int x, int y, int r, int b, int g, bool br = true);
void Drawprints(SDL_Renderer* rend, vector<string> str, int size, int intervalx, int numx, int intervaly, int x, int y, int r, int b, int g);
void Drawprints(SDL_Renderer* rend, vector<string> str, int size, int intervalx, int intervaly, double numy, int x, int y, int r, int b, int g);
void Drawline(SDL_Renderer* rend, int size, RBP start, RBP end, SDL_Color color);
void Drawrect_change(SDL_Renderer* rend, int size, int x, int y, int w, int h, SDL_Color color);

void Drawrect(SDL_Renderer* rend, DRBP start, DRBP end, SDL_Color sc, bool boolean, bool booleant);
void Drawline(SDL_Renderer* rend, int size, DRBP start, DRBP end, SDL_Color color, bool boolean);

bool equalRBPs(RBP rbp, SDL_Rect rect);
void Drawprint_Quick(SDL_Renderer* rend, SDL_Texture* text, int x, int y);
void Drawprint_Quick(SDL_Renderer* rend, SDL_Texture* text, SDL_Rect rect);
void Drawprint_Quick(SDL_Renderer* rend, SDL_Texture* text, SDL_Rect rect, int alpha);
void Drawprint_Quick(SDL_Renderer* rend, SDL_Texture* text, SDL_Rect texrect, float value, bool top, int alpha = 255);
void SetTTFTexture(SDL_Renderer* rend, TTF_Font* font, SDL_Texture** text, string str);
void SetTTFTexture(SDL_Renderer* rend, TTF_Font* font, SDL_Texture** text, string str, SDL_Color color);
void UpdateTTFTexture(TTF_Font* font, SDL_Texture** text, string str, SDL_Color color);

bool chargeRBP_interval(RBP rbp, RBP LTrbp, int w, int h);
bool chargeNeighboringRBP(RBP rbp, RBP mask);
bool TestRBPsDistance_Large(RBP r1, RBP r2, int largevalue);

string GBKtoU8(string str);
string U8toGBK(string str);
wstring GBKtoWCHARS(string str);
string WCHARStoGBK(wstring str);
wstring U8toWCHARS(string str);
string WCHARStoU8(wstring str);
