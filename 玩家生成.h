#pragma once
#include"全局链接器.h"
#include"单位功能接口.h"
using namespace std;

class PLAYER :public PLAYERMESSAGE {
protected:
	bool contDown = false;//标记单回合只执行一次的事件
	struct UnitControll {
		int cmod = 0;//单位操作模式 1仅对区块内的单位进行操作  2仅对区块内的建筑进行操作  0识别区块内所有单位，按先单位后建筑优先操作单位，若无单位则操作建筑
		bool choice = false;//选中状态
		bool cfunc = 0;//记录选取的功能标识
		RBP unitplace = {};//单位坐标
		string unitname = {};//单位名称

		vector<RBP>HighLight = {};
	}user;
public:
	//初始化玩家数据
	PLAYER(ifstream& ifs, bool buildnot = false);
	PLAYER(vector<vector<MAP>>& m, int ID, int fri);
	PLAYER(vector<vector<MAP>>& m, int ID, int fri, RBP brithplace);
	PLAYER(vector<vector<MAP>>& m, int ID, int fri, bool Creation);
	//外部调用
	void TestClick(vector<vector<MAP>>& m, RBP rbp, int wheel = 0, int funckey = 0);

	int TestChoiceMode();
	bool TestUnitChoice();
	void TestFuncSecClick();
	void SetChoiceMode(int num);
	void ClearClickTest();
	//选取的单位高亮（颜色框选）//若为单位则显示单位可行动区块
	bool TestHeavyUnit(vector<vector<MAP>>& m, RBP begin, RBP end);
	void TestHighLightRBP(vector<vector<MAP>>& m, RBP rbp, int price, int mask);
	void DrawHighLight_Unit(vector<vector<MAP>>& m, SDL_Renderer* rend);

	void SetHumansToWork(vector<vector<MAP>>& m, bool& s);
	void GetWorkers(vector<vector<MAP>>& m, bool& s);

	void play(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers, vector<shared_ptr<PLAYERMESSAGE>>& players, SDL_Renderer* rend);

	void printmsg(SDL_Renderer* rend, bool close = false)override;
	void FlashMags(vector<vector<MAP>>& m, int num) override;

	RBP setGatherrbp(vector<vector<MAP>>& m);
	void setcontDown(bool is);

	//对外接口
	void addGamenum();
	void addUnitActionnum();
	void FlashMsg(vector<vector<MAP>>& m);
	void FlashHighLightRBP();
	//绘制所有单位相关路径
	void DrawUnitWays(SDL_Renderer* rend);

	void setpushBuildmsgOfunit(vector<vector<MAP>>& m, RBP rbp, int buildnum, int fri);
	void setBuildingnum();
	void setHCountry_build(int num);

	void ClearResource(vector<vector<MAP>>& m) override;
};