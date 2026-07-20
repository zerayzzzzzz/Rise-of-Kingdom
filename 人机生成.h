#pragma once
#include"全局链接器.h"
using namespace std;

//全图感知接口
class FULLIMAGEFEEL {
public:
	//全图感知//有一些坐标汇总处理还是有些问题
	RBP retsummaprOfdtc(int num, RBP rbp, vector<vector<MAP>>& m, vector<HouseArea>& 住房坐标, vector<vector<VRS>>& 可视范围, HCountry& hcountry, vector<vector<bool>>& vis);
	RBP retsummaprOfvic(int num, RBP rbp, vector<vector<MAP>>& m, vector<HouseArea>& 住房坐标, vector<vector<VRS>>& 可视范围, HCountry& hcountry, vector<vector<bool>>& vis);
	acAndValue retsumemsg(int num, RBP rbp, vector<vector<MAP>>& m, vector<vector<VRS>>& 可视范围, Mapmsg& 全图记忆, HCountry& hcountry, vector<vector<bool>>& vis, int fri);
	void lookingMap(vector<vector<MAP>>& m, vector<HouseArea>& 住房坐标, vector<vector<VRS>>& 可视范围, Mapmsg& 全图记忆, HCountry& hcountry, int fri);
	//遭遇战统计玩家建筑群坐标
	RBP GetEnemyBuildingsRBP(vector<vector<MAP>>& m, RBP rbp, vector<vector<bool>>& vis, int fri);
	void lookingMap(vector<vector<MAP>>& m, Mapmsg& msg, int fri);
};
//遭遇战单位管理玩家类生成单位功能实现
class CALL_ENEMY {
private:
	UnitTrainList unitCallList;
	int GameLevel = sets.returnGamemsg().GameLevel;
	int GameStage = 1;
	RBP GetTargetRBP(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, int fri);
public:
	void CallUnit(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<shared_ptr<PLAYERMESSAGE>>& players, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, Mapmsg& msg, int fri);

	void SaveGS(ofstream& ofs)const;
	void LoadGS(ifstream& ifs);
};
//单位训练接口
class TRAINARMYS {
protected:
	queue<unitmsg>待训列表;
	UnitTrainList ut;
	int maxexp = 0;//最大侦察兵（民兵）数量
	int maxeng = 0;//最大工程队数量
	int numOftrain = 0;
	bool trainning = false;//当前列表正在训练一个编队的单位，在训练完成之前不能加入新编队
public:
	double ButtleState(vector<vector<VRS>>& lked, Mapmsg& mapmsg, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& uf);
	void choiceut(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, Mapmsg& mapmsg, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& uf);
	void choiceutOfexp(HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
	void chioceutOfeng(HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& uf);
	void locattast(vector<shared_ptr<UNIT>>& units);

	void Train(HCountry& hcountry, vector<shared_ptr<UNIT>>& units);

	void Save(ofstream& ofs) const;
	void Load(ifstream& ifs);
};

class PLAYER_AI :public PLAYERMESSAGE, public FULLIMAGEFEEL, public CALL_ENEMY,public TRAINARMYS {
protected:
	Mapmsg 全图记忆;
	int gamekind = 0;//标识游戏模式下的不同ai类型（遭遇战/对战）
public:
	//初始化玩家数据
	PLAYER_AI(ifstream& ifs, bool buildnot = false);
	PLAYER_AI(vector<vector<MAP>>& m, int ID, int fri);
	PLAYER_AI(vector<vector<MAP>>& m, int ID, int fri, RBP brithplace);
	PLAYER_AI(vector<vector<MAP>>& m, int ID, int fri, bool Creation);
	PLAYER_AI(int ID, int fri);
	void createNewPlayer(vector<vector<MAP>>& m, SDL_Renderer* rend)override;
	//外部调用
	void play(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers, vector<shared_ptr<PLAYERMESSAGE>>& players, SDL_Renderer* rend, int& ID)override;
	//正常人机对战人机
	void play(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers, vector<shared_ptr<PLAYERMESSAGE>>& players, int& ID);
	//关卡对战不可发展人机
	void play(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, int& ID);
	//遭遇战等不可发展且无建筑人机
	void play(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, int& ID, bool nocity);

	void printmsg(SDL_Renderer* rend, bool close = false)override;
	void FlashMags(vector<vector<MAP>>& m, int num) override;
	void TestTeamsStation(vector<vector<MAP>>& m, vector<shared_ptr<UNIT>>& units);
	void TestDelTeam(vector<shared_ptr<UNIT>>& units);

	vector<RBP> GetSroundRBPs(vector<vector<MAP>>& m);
	RBP setGatherrbp(vector<vector<MAP>>& m, RBP old);



	//对外接口
	int returnGameKind();

	void Save(ofstream& ofs, bool buildnot = false) const override;
	void Load(ifstream& ifs, bool buildnot = false) override;

	void ClearResource(vector<vector<MAP>>& m) override;
};