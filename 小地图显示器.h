#pragma once
#include"全局链接器.h"
#include"函数接口.h"
#include"侧边滑动栏.h"

class MINI_Map {
private:
	//小地图相关变量
	double littleMapN = 0;
	double largelittleMapN_draw = 0;
	int LMSXN = 0, LMSYN = 0;
	int CPXN = 0, CPYN = 0;
	int LCPX = 0, LCPY = 0;
	int LXD = 0, LYD = 0;
	int LNX = 0, LNY = 0;//用于计算LXD、LYD
	RBP 转换坐标;
	double LCMN = 0;
	int nowMLSmax = 0;
	bool LMmove = false;
	bool KeepNomove = true, changeMapOfmouse = false, warningMsg = true, IsLookingallofMap = false;
	int Drawmod = 1;
	SLIDING_BAR_WINDOW slidingbar;
	bool mousemove = false; 
	LARGE_INTEGER lstartCount, lendCount, lF;

	SDL_Texture* FuncButtons[15];
	SDL_Texture* UnitMasks[6];

	bool lib = false;
	bool looked = false;
	int warningnum = 11;
public:
	MINI_Map() {}
	MINI_Map(SDL_Renderer* rend);
	void Set_minimap_msg(SDL_Renderer* rend);
	//绘制小地图
	//小地图侧标按键功能实现
	void functionOfLMap(RBP rbp, int num);
	//绘制警示效果
	void printWarningOfLMap(int num, SDL_Renderer* rend);
	//绘制小地图
	void printLMap(vector<vector<MAP>>& m, SDL_Renderer* rend, vector<vector<RBP>>rivers);
	void printLMap(vector<vector<MAP>>& m, SDL_Renderer* rend, vector<vector<RBP>>rivers, bool edition);

	//对外接口
	//状态栏按钮坐标与小地图显示大小更新
	void UpdateMinimapDisplay();
	//对外接口的条件判断
	void MINIMAPFuncs(RBP rbp);
	//拖动小地图以移动视角
	void setCameraMove(RBP rbp);
	void SetCameraMessage(RBP rbp);
	void testLDRBP();
	void Set_minimap_msgAgain();

	bool getSlidingBar_have();
	double getlittleMapN();
	double getlargelittleMapN_draw();
	int getLMSXN();
	int getLMSYN();
	int getCPXN();
	int getCPYN();
	int getLCPX();
	int getLCPY();
	int getLXD();
	int getLYD();
	int getLNX();
	int getLNY();
	double getLCMN();
	int getnowMLSmax();
	bool getLMmove();
	bool getKeepNomove();
	bool getchangeMapOfmouse();
	bool getwarningMsg();
	bool getIsLookingallofMap();
	bool getIsLargeMinimap();
	int getwarningnum();
	bool getMousemove();
	bool getMousetoButtonStatu(RBP rbp);
	void setlittleMapN(double d);
	void setLMSXN(int num);
	void setLMSYN(int num);
	void setCPXN(int num);
	void setCPYN(int num);
	void setLCPX(int num);
	void setLCPY(int num);
	void setLXD(int num);
	void setLYD(int num);
	void setLNX(int num);
	void setLNY(int num);
	void setLCMN(double num);
	void setnowMLSmax(int num);
	void setLMmove(bool num);
	void setKeepNomove(bool num);
	void setchangeMapOfmouse(bool num);
	void setwarningMsg(bool num);
	void setIsLookingallofMap(bool num);
	void setwarningnum(int num);
	void setMousemove(bool b);
	void setslidingbarprint(bool b, int y = 0);

	void DestroyRecourse();
};