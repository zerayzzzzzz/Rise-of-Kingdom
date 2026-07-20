#pragma once
#include"全局链接器.h"

//建筑 
struct Build {
	string name;
	RBP 坐标;
	int 上限血量;
	int 血量;
	int 攻击;
	int 防御;
	int 人力;
	int 等级;
	int 建造回合数;
	Resource 产出;
};
//单位
struct Army {
	string name;
	RBP 坐标;
	int 血量;
	int 上限血量;
	int 防御;
	int 攻击;
	int 行动点数;
	int 人力;
	int 攻击距离;
	int 训练回合数;
	Resource 消耗;
};

extern Resource 生产消耗集[18];
extern Build 建筑集[9];
extern Army 单位集[10];
extern float 单位价值集[23];
extern enum STATUS;

struct DeadManMsg {
	string home = {};
	string name = {};
	int cnt = 0;//死亡回合计时
};
struct TrainManMsg {
	string name = {};
	string home = {};
	string unit = {};
};

struct SUM_build {
	int buildnum[9] = { 0 };//千位往上三位为规定建筑最大建造数
	int sum = 0;
	void Save(ofstream& ofs) const {
		ofs.write((const char*)&buildnum, sizeof(buildnum));
		ofs.write((const char*)&sum, sizeof(sum));
	}
	void Load(ifstream& ifs) {
		ifs.read((char*)&buildnum, sizeof(buildnum));
		ifs.read((char*)&sum, sizeof(sum));
	}
};
struct SUM_army {
	int armynum[10] = { 0 };
	int maxarmynum[4] = { 0 };//下述四变量的类最值
	int sum = 0;
	void Save(ofstream& ofs) const {
		ofs.write((const char*)&armynum, sizeof(armynum));
		ofs.write((const char*)&maxarmynum, sizeof(maxarmynum));
		ofs.write((const char*)&sum, sizeof(sum));
	}
	void Load(ifstream& ifs) {
		ifs.read((char*)&armynum, sizeof(armynum));
		ifs.read((char*)&maxarmynum, sizeof(maxarmynum));
		ifs.read((char*)&sum, sizeof(sum));
	}
};
struct SUM_man {
	int 空闲 = 0;
	int 劳作 = 0;
	int 劳作上限 = 0;
	int 总数 = 0;
	int 上限 = 0;
	int humanmax = 0;
	void Save(ofstream& ofs) const {
		ofs.write((const char*)&空闲, sizeof(空闲));
		ofs.write((const char*)&劳作, sizeof(劳作));
		ofs.write((const char*)&劳作上限, sizeof(劳作上限));
		ofs.write((const char*)&总数, sizeof(总数));
		ofs.write((const char*)&上限, sizeof(上限));
		ofs.write((const char*)&humanmax, sizeof(humanmax));
	}
	void Load(ifstream& ifs) {
		ifs.read((char*)&空闲, sizeof(空闲));
		ifs.read((char*)&劳作, sizeof(劳作));
		ifs.read((char*)&劳作上限, sizeof(劳作上限));
		ifs.read((char*)&总数, sizeof(总数));
		ifs.read((char*)&上限, sizeof(上限));
		ifs.read((char*)&humanmax, sizeof(humanmax));
	}
};

struct HCountry {
	Resource 库存资源 = { 100,100,100,100 };
	Resource 回合消耗 = { 0,0,0,0 };
	Resource 回合生产 = { 0,0,0,0 };
	Resource 修正资源 = { 0,0,0,0 };
	Resource 资源库存上限 = { 150,150,150,150 };
	SUM_army 总单位;
	SUM_build 总建筑;
	SUM_man 总人口;
	int mode = 0;
	int explore = 0;
	int FriendMask = 0;
	bool develop = true;
	vector<DeadManMsg>deadmans = {};
	vector<TrainManMsg>trainedman = {};
	vector<RBP>defence = {};//攻击基地的敌方单位坐标集

	bool countrybuilded[3] = { false };//0表示是否建造过主城、1表示主城是否在地图中、2表示是否有单位在执行“建造主城”
	bool buildedcity = false;
	int 实时血量 = 100;
	int 建造点数 = 2;
	int 主城等级 = 1;
	RBP 主城坐标 = {};

	void SetFood(int value) {
		if (value >= 0) {
			库存资源.食物 += value;
			回合生产.食物 += value;
			if (库存资源.食物 > 资源库存上限.食物) {
				int num = value - (库存资源.食物 - 资源库存上限.食物);
				sets.setGameStatic_food(FriendMask - 1, num);
				库存资源.食物 = 资源库存上限.食物;
			}
			else sets.setGameStatic_food(FriendMask - 1, value);
		}
		else {
			库存资源.食物 += value;
			回合消耗.食物 += value;
			if (库存资源.食物 < 0) {
				int num = abs(value - 库存资源.食物);
				sets.setGameStatic_food(FriendMask - 1, num);
				库存资源.食物 = 0;
			}
			else sets.setGameStatic_usedfood(FriendMask - 1,value);
		}
	}
	void SetWood(int value) {
		if (value >= 0) {
			库存资源.木材 += value;
			回合生产.木材 += value;
			if (库存资源.木材 > 资源库存上限.木材) {
				int num = value - (库存资源.木材 - 资源库存上限.木材);
				sets.setGameStatic_wood(FriendMask - 1, num);
				库存资源.木材 = 资源库存上限.木材;
			}
			else sets.setGameStatic_wood(FriendMask - 1, value);
		}
		else {
			库存资源.木材 += value;
			回合消耗.木材 += value;
			if (库存资源.木材 < 0) {
				int num = abs(value - 库存资源.木材);
				sets.setGameStatic_wood(FriendMask - 1, num);
				库存资源.木材 = 0;
			}
			else sets.setGameStatic_usedwood(FriendMask - 1, value);
		}
	}
	void SetStone(int value) {
		if (value >= 0) {
			库存资源.石材 += value;
			回合生产.石材 += value;
			if (库存资源.石材 > 资源库存上限.石材) {
				int num = value - (库存资源.石材 - 资源库存上限.石材);
				sets.setGameStatic_stone(FriendMask - 1, num);
				库存资源.石材 = 资源库存上限.石材;
			}
			else sets.setGameStatic_stone(FriendMask - 1, value);
		}
		else {
			库存资源.石材 += value;
			回合消耗.石材 += value;
			if (库存资源.石材 < 0) {
				int num = abs(value - 库存资源.石材);
				sets.setGameStatic_stone(FriendMask - 1, num);
				库存资源.石材 = 0;
			}
			else sets.setGameStatic_usedstone(FriendMask - 1, value);
		}
	}
	void SetMoney(int value) {
		if (value >= 0) {
			库存资源.贝壳 += value;
			回合生产.贝壳 += value;
			if (库存资源.贝壳 > 资源库存上限.贝壳) {
				int num = value - (库存资源.贝壳 - 资源库存上限.贝壳);
				sets.setGameStatic_money(FriendMask - 1, num);
				库存资源.贝壳 = 资源库存上限.贝壳;
			}
			else sets.setGameStatic_money(FriendMask - 1, value);
		}
		else {
			库存资源.贝壳 += value;
			回合消耗.贝壳 += value;
			if (库存资源.贝壳 < 0) {
				int num = abs(value - 库存资源.贝壳);
				sets.setGameStatic_money(FriendMask - 1, num);
				库存资源.贝壳 = 0;
			}
			else sets.setGameStatic_usedmoney(FriendMask - 1, value);
		}
	}
	void SetReses() {
		if (sets.returnGamemsg().mode == 1) {
			资源库存上限.食物 = 资源库存上限.木材 = 资源库存上限.石材 = 资源库存上限.贝壳 = 150;
			库存资源.食物 = sets.returnEdtmsg().res.食物;
			if (资源库存上限.食物 < 150)资源库存上限.食物 = 150;
			else if (资源库存上限.食物 < 库存资源.食物)资源库存上限.食物 = 库存资源.食物;
			库存资源.木材 = sets.returnEdtmsg().res.木材;
			if (资源库存上限.木材 < 150)资源库存上限.木材 = 150;
			else if (资源库存上限.木材 < 库存资源.木材)资源库存上限.木材 = 库存资源.木材;
			库存资源.石材 = sets.returnEdtmsg().res.石材;
			if (资源库存上限.石材 < 150)资源库存上限.石材 = 150;
			else if (资源库存上限.石材 < 库存资源.石材)资源库存上限.石材 = 库存资源.石材;
			库存资源.贝壳 = sets.returnEdtmsg().res.贝壳;
			if (资源库存上限.贝壳 < 150)资源库存上限.贝壳 = 150;
			else if (资源库存上限.贝壳 < 库存资源.贝壳)资源库存上限.贝壳 = 库存资源.贝壳;
			for (int i = 0; i < sets.returnEdtmsg().wins.size(); ++i) {
				if (sets.returnEdtmsg().wins[i].kind == 11) { if (sets.returnEdtmsg().wins[i].value > 资源库存上限.食物)资源库存上限.食物 = sets.returnEdtmsg().wins[i].value; }
				else if (sets.returnEdtmsg().wins[i].kind == 12) { if (sets.returnEdtmsg().wins[i].value > 资源库存上限.木材)资源库存上限.木材 = sets.returnEdtmsg().wins[i].value; }
				else if (sets.returnEdtmsg().wins[i].kind == 13) { if (sets.returnEdtmsg().wins[i].value > 资源库存上限.石材)资源库存上限.石材 = sets.returnEdtmsg().wins[i].value; }
				else if (sets.returnEdtmsg().wins[i].kind == 14) { if (sets.returnEdtmsg().wins[i].value > 资源库存上限.贝壳)资源库存上限.贝壳 = sets.returnEdtmsg().wins[i].value; }
			}
		}
	}

	void Save(ofstream& ofs) const {
		库存资源.Save(ofs);
		回合消耗.Save(ofs); 
		回合生产.Save(ofs);
		修正资源.Save(ofs); 
		资源库存上限.Save(ofs);
		总单位.Save(ofs);
		总建筑.Save(ofs);
		总人口.Save(ofs);
		ofs.write((const char*)&mode, sizeof(mode));
		ofs.write((const char*)&explore, sizeof(explore));
		ofs.write((const char*)&FriendMask, sizeof(FriendMask));
		ofs.write((const char*)&countrybuilded, sizeof(countrybuilded));
		ofs.write((const char*)&实时血量, sizeof(实时血量));
		ofs.write((const char*)&建造点数, sizeof(建造点数));
		ofs.write((const char*)&主城等级, sizeof(主城等级));
		主城坐标.Save(ofs);
		ofs.write((const char*)&develop, sizeof(develop));
	}
	void Load(ifstream& ifs) {
		库存资源.Load(ifs);
		回合消耗.Load(ifs);
		回合生产.Load(ifs);
		修正资源.Load(ifs);
		资源库存上限.Load(ifs);
		总单位.Load(ifs);
		总建筑.Load(ifs);
		总人口.Load(ifs);
		ifs.read((char*)&mode, sizeof(mode));
		ifs.read((char*)&explore, sizeof(explore));
		ifs.read((char*)&FriendMask, sizeof(FriendMask));
		ifs.read((char*)&countrybuilded, sizeof(countrybuilded));
		ifs.read((char*)&实时血量, sizeof(实时血量));
		ifs.read((char*)&建造点数, sizeof(建造点数));
		ifs.read((char*)&主城等级, sizeof(主城等级));
		主城坐标.Load(ifs);
		if (FriendMask == 1)sets.setMaincityRBP(主城坐标);
		ifs.read((char*)&develop, sizeof(develop));
	}

};
//HCOUNTRY所需数据类型
struct CSC {
	bool otherbuild = false;
	bool humanhouse = false;
	void Save(ofstream& ofs) const {
		ofs.write((const char*)&otherbuild, sizeof(otherbuild));
		ofs.write((const char*)&humanhouse, sizeof(humanhouse));
	}
	void Load(ifstream& ifs) {
		ifs.read((char*)&otherbuild, sizeof(otherbuild));
		ifs.read((char*)&humanhouse, sizeof(humanhouse));
	}
};
struct VRS {
	bool visit = false;
	bool vised = false;
	void Save(ofstream& ofs) const {
		ofs.write((const char*)&visit, sizeof(visit));
		ofs.write((const char*)&vised, sizeof(vised));
	}
	void Load(ifstream& ifs) {
		ifs.read((char*)&visit, sizeof(visit));
		ifs.read((char*)&vised, sizeof(vised));
	}
};
struct acAndValue {
	RBP ac;//大致方向
	double value = 0;//该坐标价值
	double dangerlevel = 0;//该坐标威胁等级
	void Save(ofstream& ofs) const {
		ac.Save(ofs);
		ofs.write((const char*)&value, sizeof(value));
		ofs.write((const char*)&dangerlevel, sizeof(dangerlevel));
	}
	void Load(ifstream& ifs) {
		ac.Load(ifs);
		ifs.read((char*)&value, sizeof(value));
		ifs.read((char*)&dangerlevel, sizeof(dangerlevel));
	}
};
struct EIM {
	int fri = 0;
	int light_army = 0;//轻型单位
	int middle_army = 0;//中型单位
	int heavy_army = 0;//重型单位
	int house_build = 0;//民房
	int eco_build = 0;//经济建筑
	int mal_build = 0;//军事建筑
	int dif_build = 0;//哨塔
	vector<acAndValue> acv;//敌方大致方位与价值集
	void Save(ofstream& ofs) const {
		ofs.write((const char*)&fri, sizeof(fri));
		ofs.write((const char*)&light_army, sizeof(light_army));
		ofs.write((const char*)&middle_army, sizeof(middle_army));
		ofs.write((const char*)&heavy_army, sizeof(heavy_army));
		ofs.write((const char*)&house_build, sizeof(house_build));
		ofs.write((const char*)&eco_build, sizeof(eco_build));
		ofs.write((const char*)&mal_build, sizeof(mal_build));
		ofs.write((const char*)&dif_build, sizeof(dif_build));
		size_t size = acv.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const acAndValue& av : acv) av.Save(ofs);
	}
	void Load(ifstream& ifs) {
		ifs.read((char*)&fri, sizeof(fri));
		ifs.read((char*)&light_army, sizeof(light_army));
		ifs.read((char*)&middle_army, sizeof(middle_army));
		ifs.read((char*)&heavy_army, sizeof(heavy_army));
		ifs.read((char*)&house_build, sizeof(house_build));
		ifs.read((char*)&eco_build, sizeof(eco_build));
		ifs.read((char*)&mal_build, sizeof(mal_build));
		ifs.read((char*)&dif_build, sizeof(dif_build));
		size_t size ;
		ifs.read((char*)&size, sizeof(size));
		acv.resize(size);
		for (acAndValue& av : acv)av.Load(ifs);
	}
};
struct Mapmsg {
	vector<EIM>emsg = {};
	vector<RBP>P = {};
	vector<RBP>F = {};
	vector<RBP>M = {};
	vector<RBP>R = {};
	void Save(ofstream& ofs) const {
		size_t size = emsg.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const EIM& eim : emsg) eim.Save(ofs);
		size = P.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const RBP& rbp : P) rbp.Save(ofs);
		size = F.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const RBP& rbp : F) rbp.Save(ofs);
		size = M.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const RBP& rbp : M) rbp.Save(ofs);
		size = R.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const RBP& rbp : R) rbp.Save(ofs);

	}
	void Load(ifstream& ifs) {
		size_t size;
		ifs.read((char*)&size, sizeof(size));
		emsg.resize(size);
		for (EIM& eim : emsg) eim.Load(ifs);

		ifs.read((char*)&size, sizeof(size));
		P.resize(size);
		for (RBP& rbp : P) rbp.Load(ifs);

		ifs.read((char*)&size, sizeof(size));
		F.resize(size);
		for (RBP& rbp : F)  rbp.Load(ifs);

		ifs.read((char*)&size, sizeof(size));
		M.resize(size);
		for (RBP& rbp : M) rbp.Load(ifs);

		ifs.read((char*)&size, sizeof(size));
		R.resize(size);
		for (RBP& rbp : R) rbp.Load(ifs);

	}

};
struct HouseArea {
	struct HouseMsg {
		RBP house;
		vector<RBP>area;
		int timer = 0;//回合计时

		int housekind = 0;//1食物产地 2木材产地 3石材产地 4贝壳产地 5军事基地 6防御关口

		int build = 0;//该民居建筑范围内其余建筑总数
		char packup = false;//该民居允许收起转移
		int areavalues[5] = {};//该建筑范围内的地形种类数量
		void Save(ofstream& ofs) const {
			ofs.write((const char*)&house, sizeof(house));
			size_t size = area.size();
			ofs.write((const char*)&size, sizeof(size));
			for (const RBP& rbp : area) ofs.write((const char*)&rbp, sizeof(rbp));
			ofs.write((const char*)&build, sizeof(build));
			ofs.write((const char*)&timer, sizeof(timer));
			ofs.write((const char*)&housekind, sizeof(housekind));
			ofs.write((const char*)&packup, sizeof(packup));
			ofs.write((const char*)&areavalues, sizeof(areavalues));
		}
		void Load(ifstream& ifs) {
			ifs.read((char*)&house, sizeof(house));
			size_t size;
			ifs.read((char*)&size, sizeof(size));
			area.resize(size);
			for (RBP& rbp : area) ifs.read((char*)&rbp, sizeof(rbp));
			ifs.read((char*)&build, sizeof(build));
			ifs.read((char*)&timer, sizeof(timer));
			ifs.read((char*)&housekind, sizeof(housekind));
			ifs.read((char*)&packup, sizeof(packup));
			ifs.read((char*)&areavalues, sizeof(areavalues));
		}
	}msg;
	struct Defence {//防守力量信息
		int dbuilding = 0;//防御塔数量
		int tbuilding = 0;//兵营军械厂/可驻扎建筑数量
		int armys[3] = {};//将单位分为三类存储数量
		int value = 0;//防守力量权值

		struct attackmsg {
			RBP place = {};
			int gm = 0;
		};
		vector<attackmsg>amsg = {};//标记受到攻击的回合数
		void Save(ofstream& ofs) const {
			size_t size = amsg.size();
			ofs.write((const char*)&size, sizeof(size));
			for (const attackmsg& rbp : amsg) ofs.write((const char*)&rbp, sizeof(rbp));
			ofs.write((const char*)&dbuilding, sizeof(dbuilding));
			ofs.write((const char*)&tbuilding, sizeof(tbuilding));
			ofs.write((const char*)&armys, sizeof(armys));
			ofs.write((const char*)&value, sizeof(value));
		}
		void Load(ifstream& ifs) {
			size_t size;
			ifs.read((char*)&size, sizeof(size));
			amsg.resize(size);
			for (attackmsg& rbp : amsg) ifs.read((char*)&rbp, sizeof(rbp));
			ifs.read((char*)&dbuilding, sizeof(dbuilding));
			ifs.read((char*)&tbuilding, sizeof(tbuilding));
			ifs.read((char*)&armys, sizeof(armys));
			ifs.read((char*)&value, sizeof(value));
		}
	}def;
	//根据hcountry汇总总资源生产消耗情况建造生产建筑
	//根据生产资源情况建造军事训练建筑
	//根据建筑群重要性建造哨塔
	//根据所有建筑群建筑数量和区块价值信息判断是否可收起转移：缺少资源项正好范围内有超三分之一是符合建造相应生产建筑的区块类型/建筑数量以达到区块数的一半，这两种情况不能收起

	void FlashMsg() {
		msg.build = msg.areavalues[0] = msg.areavalues[1] = msg.areavalues[2] = msg.areavalues[3] = msg.areavalues[4] = 0;
		def.dbuilding = def.tbuilding = def.armys[0] = def.armys[1] = def.armys[2] = def.value = 0;
		for (int i = def.amsg.size() - 1; i >= 0; --i) if (abs(def.amsg[i].gm - numOfgame) > 2) def.amsg.erase(def.amsg.begin() + i);
	}
	bool Test_inarea(RBP rbp) {
		for (RBP r : msg.area)if (equalRBP(r, rbp))return true;
		return false;
	}
	int GetKind() { return msg.housekind; }
	void Save(ofstream& ofs) const{
		msg.Save(ofs);
		def.Save(ofs);
	}
	void Load(ifstream& ifs) {
		msg.Load(ifs);
		def.Load(ifs);
	}
};
struct unitmsg {
	string name = "";
	int armynum = 0;
	int teammask = 0;
	void Save(ofstream& ofs) const {
		size_t size = name.size();
		ofs.write((const char*)&size, sizeof(size));
		ofs.write(name.data(), size);
		ofs.write((const char*)&armynum, sizeof(armynum));
	}
	void Load(ifstream& ifs) {
		size_t size;
		ifs.read((char*)&size, sizeof(size));
		name.resize(size);
		ifs.read(&name[0], size);
		ifs.read((char*)&armynum, sizeof(armynum));
		string str = {};
		ifs.read((char*)&size, sizeof(size));
		str.resize(size);
		ifs.read(&str[0], size);
	}
};
struct unitmsgOfreturn {
	int fri = 0;
	string name = "";
	int place = 0;
	void Save(ofstream& ofs) const {
		ofs.write((const char*)&fri, sizeof(fri));
		size_t size = name.size();
		ofs.write((const char*)&size, sizeof(size));
		ofs.write(name.data(), size);
		ofs.write((const char*)&place, sizeof(place));
	}
	void Load(ifstream& ifs) {
		ifs.read((char*)&fri, sizeof(fri));
		size_t size;
		ifs.read((char*)&size, sizeof(size));
		name.resize(size);
		ifs.read(&name[0], size);
		ifs.read((char*)&place, sizeof(place));
	}
};
struct unitFmt {
	int teammask = 0;
	vector<unitmsg> armymsg;
	bool setted = false;
	string kind = "";
	double value = 0;
	vector<int>arrlist;
	RBP 集合坐标 = {};
	vector<RBP>目的坐标 = {};//巡逻路线、进攻方向、驻守坐标等
	void Save(ofstream& ofs) const {
		ofs.write((const char*)&teammask, sizeof(teammask));
		size_t size = armymsg.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const unitmsg& um : armymsg) um.Save(ofs);

		ofs.write((const char*)&setted, sizeof(setted));

		size = kind.size();
		ofs.write((const char*)&size, sizeof(size));
		ofs.write(kind.data(), size);

		ofs.write((const char*)&value, sizeof(value));

		size = arrlist.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const int& i : arrlist) ofs.write((const char*)&i, sizeof(i));

		集合坐标.Save(ofs);

		size = 目的坐标.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const RBP& rbp : 目的坐标) rbp.Save(ofs);
	}
	void Load(ifstream& ifs) {
		ifs.read((char*)&teammask, sizeof(teammask));
		size_t size;
		ifs.read((char*)&size, sizeof(size));
		armymsg.resize(size);
		for (unitmsg& um : armymsg) um.Load(ifs);

		ifs.read((char*)&setted, sizeof(setted));

		ifs.read((char*)&size, sizeof(size));
		kind.resize(size);
		ifs.read(&kind[0], size);

		ifs.read((char*)&value, sizeof(value));

		ifs.read((char*)&size, sizeof(size));
		arrlist.resize(size);
		for (int& i : arrlist) ifs.read((char*)&i, sizeof(i));

		集合坐标.Load(ifs);

		ifs.read((char*)&size, sizeof(size));
		目的坐标.resize(size);
		for (RBP& rbp : 目的坐标) rbp.Load(ifs);
	}
};
struct UnitTrainList {
	vector<vector<int>> armylist = {
		{1,1,1},
		{1,1,2},
		{1,2,2,2},
		{1,1,2,2},
		{1,1,1,2},
		{2,2,4,4,4},
		{2,2,2,4,4},
		{2,2,2,2,2},
		{2,3,3,4,4},
		{2,2,3,3,4,4},
		{3,3,3,4,4,4},
		{2,2,2,3,3,3},
		{2,2,3,3,3,3},
		{3,3,3,3,3,3},
		{2,3,3,4,4,6},
		{3,3,3,3,3,6},
		{2,2,2,2,2,2,2,7},
		{2,2,2,2,2,4,4,7},
		{2,2,2,2,2,2,2,6},
		{2,2,2,2,4,4,6,7},
		{2,2,3,3,4,4,6,7},
		{2,2,2,3,3,3,6,7},
		{3,3,3,3,3,6,7,7} };
	vector<vector<int>> attacklist = {
		{1,1,1},
		{1,1,2},
		{1,2,2},
		{2,2,2},
		{2,2,4},
		{3,3,3},
		{1,2,2,2},
		{1,1,2,2},
		{1,1,1,2},
		{2,2,4,4},
		{3,3,3,3},
		{2,2,2,2},
		{6,2,4},
		{6,2,2},
		{6,4,4},
		{2,2,7},
		{2,4,7} };
	vector<vector<int>>defendmanslist = {
		{1,1},
		{1,2},
		{2,2},
		{3,3},
		{1,2,4},
		{2,4,4},
		{2,2,2},
		{3,3,3},
		{6,2,4},
		{6,2,2},
		{6,4,4},
		{2,2,7},
		{2,4,7} };
	int lenght[5] = { 3,4,5,6,8 };//单组数量
	int place[5][2] = { {0,2},{2,3},{5,4},{9,7},{16,7} };//位置与数量
	int att_b8 = 12;
	int def_b8 = 8;
};
struct enemymsg {
	int hp = 0;
	RBP rbp = {};
	int enemynum = 0;
	void Save(ofstream& ofs) const {
		ofs.write((const char*)&hp, sizeof(hp));
		rbp.Save(ofs);
		ofs.write((const char*)&enemynum, sizeof(enemynum));
	}
	void Load(ifstream& ifs) {
		ifs.read((char*)&hp, sizeof(hp));
		rbp.Load(ifs);
		ifs.read((char*)&enemynum, sizeof(enemynum));
	}
};
struct buildingmsg {
	RBP rbp;
	Resource 累计建造消耗 = {};
	int num = 0;
	bool hasWorker[2] = { false };
	int waitnum = 0;
	bool stop[2] = { false };//人机用//第一个表示资源不足终止建造、第二个表示有一个建筑重新开始建造时其它暂停的建筑终止锁死（在有新建筑建造好前不在进行招工）
	string timemask = {};
	void Save(ofstream& ofs) const {
		rbp.Save(ofs);
		累计建造消耗.Save(ofs);
		ofs.write((const char*)&num, sizeof(num));
		ofs.write((const char*)&hasWorker, sizeof(hasWorker));
		ofs.write((const char*)&waitnum, sizeof(waitnum));
		ofs.write((const char*)&stop, sizeof(stop));
		size_t size = timemask.size();
		ofs.write((const char*)&size, sizeof(size));
		ofs.write(timemask.data(), size);
	}
	void Load(ifstream& ifs) {
		rbp.Load(ifs);
		累计建造消耗.Load(ifs);
		ifs.read((char*)&num, sizeof(num));
		ifs.read((char*)&hasWorker, sizeof(hasWorker));
		ifs.read((char*)&waitnum, sizeof(waitnum));
		ifs.read((char*)&stop, sizeof(stop));
		size_t size;
		ifs.read((char*)&size, sizeof(size));
		timemask.resize(size);
		ifs.read(&timemask[0], size);
	}
};

struct unit_archivedmsg {
	int kind = 0;
	int unitnum = 0;
	int unitclass = 1;
};

bool equalRBP(RBP source_rbp, RBP target_rbp);
string createAname(string name);
int getDistance(RBP source_rbp, RBP target_rbp);
bool chargeDistance(RBP source_rbp, RBP target_rbp, int length_d, int length_s);
class ASTAR {//A*寻路
protected:
	// A* 算法节点（包含父节点索引，用于回溯路径）
	struct AStarNode {
		int x, y;          // 坐标
		int g;             // 起点到当前节点的代价
		int h;             // 预估代价（曼哈顿距离优化，适应8方向）
		vector<RBP>parent; // 父节点坐标

		// 优先队列排序规则：f = g + h 越小越优先
		bool operator<(const AStarNode& other) const {
			return (g + h) > (other.g + other.h);
		}
		AStarNode(int nx, int ny, int ng, int nh, RBP rbp) {
			x = nx;
			y = ny;
			g = ng;
			h = nh;
			parent.push_back(rbp);
		}
		void print() {
			for (int i = 0; i < parent.size(); ++i) {
				if (i == 0)cout<< UTG("当前路径：");
				cout<< UTG("-") << parent[i].x<< UTG("，") << parent[i].y<< UTG("-");
			}
		}
	};
	
	// 计算8方向曼哈顿距离（优化预估代价h）
	int calculateH(int x1, int y1, int x2, int y2);

	int SameH(int x1, int y1, int x2, int y2);

	bool TestGround(RBP rbp, RBP rbpt);

	bool TestHeavyUnit(vector<vector<MAP>>& m, RBP begin, RBP end);

	int fri = 0;
public:
	void setfri(int frit);
	// A* 算法核心：寻找最短路径//没加关于未探索区块的处理
	vector<RBP> AStar_Search(int mask, vector<vector<MAP>>& m, vector<vector<VRS>> lked, RBP start, RBP end);
	vector<RBP> AStar_Search_ToAttack(int mask, vector<vector<MAP>>& m, vector<vector<VRS>> lked, RBP start, RBP end);
	vector<RBP> AStar_Search_ToAttack_AI(int mask, vector<vector<MAP>>& m, vector<vector<VRS>> lked, RBP start, RBP& end);

	vector<RBP> AStar_Search(vector<vector<MAP>>& m, vector<vector<VRS>> lked, RBP start, RBP end, int func);
	//河流寻路
	vector<RBP> AStar_Search(vector<vector<MAP>>& m, RBP start, RBP end);
	//全视野单位寻路
	vector<RBP> AStar_Search_AllLook(int mask, vector<vector<MAP>>& m, RBP start, RBP& end);
	vector<RBP> AStar_Search_FindWay(int mask, vector<vector<MAP>>& m, vector<vector<VRS>> lked, RBP start, RBP end);
};
class PLAYERMESSAGE;

struct Func {
	string kind = "";
	bool resToact = false;//资源供应不足导致属性下降
	int gm = 0;//回合计数
	int gmt = 0;
	int fri = 0;
	vector<string> whattodo = {};
	vector<string>moretodo = {};//玩家功能：whattodo集
	vector<RBP>enemy_rbp = {};//单位功能：检测到攻击范围内所有敌人
	bool garrisoned = false;
	struct funcsControl {
		bool is = false;
		RBP hand = {};//状态激活后的窗口左上角坐标
		bool secondcontrol = false;
	}funcsControl;
	void Save(ofstream& ofs) const {
		size_t size = kind.size();
		ofs.write((const char*)&size, sizeof(size));
		ofs.write(kind.data(), size);

		ofs.write((const char*)&resToact, sizeof(resToact));
		ofs.write((const char*)&gm, sizeof(gm));
		ofs.write((const char*)&gmt, sizeof(gmt));
		ofs.write((const char*)&fri, sizeof(fri));
		ofs.write((const char*)&garrisoned, sizeof(garrisoned));

		size = whattodo.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const string& str : whattodo) {
			size_t sizes = str.size();
			ofs.write((const char*)&sizes, sizeof(sizes));
			ofs.write(str.data(), sizes);
		}

		size = moretodo.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const string& str : moretodo) {
			size_t sizes = str.size();
			ofs.write((const char*)&sizes, sizeof(sizes));
			ofs.write(str.data(), sizes);
		}

		size = enemy_rbp.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const RBP& rbp : enemy_rbp) rbp.Save(ofs);
	}
	void Load(ifstream& ifs) {
		size_t size;
		ifs.read((char*)&size, sizeof(size));
		kind.resize(size);
		ifs.read(&kind[0], size);

		ifs.read((char*)&resToact, sizeof(resToact));
		ifs.read((char*)&gm, sizeof(gm));
		ifs.read((char*)&gmt, sizeof(gmt));
		ifs.read((char*)&fri, sizeof(fri));
		ifs.read((char*)&garrisoned, sizeof(garrisoned));

		ifs.read((char*)&size, sizeof(size));
		whattodo.resize(size);
		for (string& str : whattodo) {
			size_t sizes;
			ifs.read((char*)&sizes, sizeof(sizes));
			str.resize(sizes);
			ifs.read(&str[0], sizes);
		}

		ifs.read((char*)&size, sizeof(size));
		moretodo.resize(size);
		for (string& str : moretodo) {
			size_t sizes;
			ifs.read((char*)&sizes, sizeof(sizes));
			str.resize(sizes);
			ifs.read(&str[0], sizes);
		}

		ifs.read((char*)&size, sizeof(size));
		enemy_rbp.resize(size);
		for (RBP& rbp : enemy_rbp) rbp.Load(ifs);
	}

};
struct Unit {
	string name = "";
	string other_id = "";
	int unit_num = 0;
	RBP 坐标 = { 0,0,0 };
	int 血量 = 0;
	int 上限血量 = 0;
	int 防御 = 0;
	int 攻击 = 0;
	int 攻击距离 = 0;
	int 人力 = 0;//个位为建筑中正在工作的人数，十位为工作上限人数
	int 上限人力 = 0;
	int 等级 = 0;
	Resource 产耗 = { 0,0,0,0 };
	Func 类功能;
	void Save(ofstream& ofs) const {
		size_t size = name.size();
		ofs.write((const char*)&size, sizeof(size));
		ofs.write(name.data(), size);

		size = other_id.size();
		ofs.write((const char*)&size, sizeof(size));
		ofs.write(other_id.data(), size);

		ofs.write((const char*)&unit_num, sizeof(unit_num));
		坐标.Save(ofs);

		ofs.write((const char*)&血量, sizeof(血量));
		ofs.write((const char*)&上限血量, sizeof(上限血量));
		ofs.write((const char*)&防御, sizeof(防御));
		ofs.write((const char*)&攻击, sizeof(攻击));
		ofs.write((const char*)&攻击距离, sizeof(攻击距离));
		ofs.write((const char*)&人力, sizeof(人力));
		ofs.write((const char*)&上限人力, sizeof(上限人力));
		ofs.write((const char*)&等级, sizeof(等级));
		产耗.Save(ofs);
		类功能.Save(ofs);
	}
	void Load(ifstream& ifs) {
		size_t size;
		ifs.read((char*)&size, sizeof(size));
		name.resize(size);
		ifs.read(&name[0], size);

		ifs.read((char*)&size, sizeof(size));
		other_id.resize(size);
		ifs.read(&other_id[0], size);

		ifs.read((char*)&unit_num, sizeof(unit_num));
		坐标.Load(ifs);

		ifs.read((char*)&血量, sizeof(血量));
		ifs.read((char*)&上限血量, sizeof(上限血量));
		ifs.read((char*)&防御, sizeof(防御));
		ifs.read((char*)&攻击, sizeof(攻击));
		ifs.read((char*)&攻击距离, sizeof(攻击距离));
		ifs.read((char*)&人力, sizeof(人力));
		ifs.read((char*)&上限人力, sizeof(上限人力));
		ifs.read((char*)&等级, sizeof(等级));
		产耗.Load(ifs);
		类功能.Load(ifs);
	}
};
class UNIT {//单位基类//删除时记得把同一区块的单位全删了（建筑和其中的单位）
protected:
	Unit unit;
	unit_archivedmsg unit_am = {};
	struct statemsg {
		vector<SDL_Texture*>texts = {};
		vector<string>textstrs = {};
		struct buttonmsg {
			SDL_Rect rect = {};
			bool open = false;
			int func = 0;//主功能标识
			int secfunc = 0;//副功能表示
			bool HightLight = false;
		};
		vector<buttonmsg>buttons = {};
		void SetTTFTexture(SDL_Renderer* rend, TTF_Font* font, SDL_Texture** text, string str) {
			SDL_Color sc = { 0,0,0,255 };
			SDL_Surface* surt = TTF_RenderUTF8_Blended(font, str.c_str(), sc);
			if (!surt) {
				SDL_Log("failmsg:%s", SDL_GetError());
				return;
			}
			*text = SDL_CreateTextureFromSurface(rend, surt);
			if (!*text) {
				SDL_Log("failmsg:%s", SDL_GetError());
				SDL_FreeSurface(surt);
				return;
			}
			SDL_FreeSurface(surt);
		}
		void push(SDL_Rect rect, int func, int secfunc) {
			buttonmsg bm;
			bm.func = func;
			bm.rect = rect;
			bm.secfunc = secfunc;
			buttons.emplace_back(bm);
		}
		void insert(int value, SDL_Rect rect, int func, int secfunc) {
			buttonmsg bm;
			bm.func = func;
			bm.rect = rect;
			bm.secfunc = secfunc;
			buttons.insert(buttons.begin() + value, bm);
		}
		void Flash(SDL_Renderer* rend, TTF_Font* font) {
			for (int i = 0; i < textstrs.size(); ++i) {
				if (textstrs[i].empty())continue;
				SDL_Texture* text = nullptr;
				SetTTFTexture(rend, font, &text, textstrs[i]);
				texts.emplace_back(text);
			}
		}
		void Destroy() { for (int i = 0; i < texts.size(); ++i) if (texts[i])SDL_DestroyTexture(texts[i]); }
	};
	struct messages {
		vector<SDL_Texture*>simpletexts = {};
		vector<SDL_Texture*>texts = {};
		struct Tests {
			string name = {};
			RBP place = {};
			string home = {};
			RBP homeplace = {};
			int actionvalue = 0;
			int 等级 = 0;
			int 血量 = 0, 上限血量 = 0;
			int 攻击 = 0, 防御 = 0;
			int 人力 = 0;
			int 食物 = 0;
			int 木材 = 0;
			int 石材 = 0;
			int 贝壳 = 0;
			string state = "";
		}Tests;
		vector<statemsg>funcs = {};
		bool move = false;//单位移动
		int build = 0;//建造建筑选址
		bool setmass = false;//设置集结点
		int construction = false;//施工
		bool attack = false;//攻击
	}msgs;
	struct AttackMsg {
		vector<SDL_Texture*>attacktexts = {};
		struct Attack {
			vector<RBP>rbps = {};
		}attackmsg;
		struct GetAttack {
			SDL_Texture* text = nullptr;
			string str = {};
			LARGE_INTEGER startCount = {};
			RBP place = {};
			RBP draw = {};
		};
		vector<GetAttack>Drawattackvalue = {};
	}attackmsg;
	bool chargeFri(vector<vector<MAP>>& m, RBP rbp);
	string getAllWhattodo();
	string getnameStringOfBuilding(int num);
	string getnameStringOfArmy(int num);
	int getnamesize(string str);
	string GetSimpleName(string name);
	string GetShortName(string name);

	void print_portion(SDL_Renderer* rend, SDL_Texture* tex, SDL_Rect texrect, int top, int down);
public: 
	UNIT() {}
	UNIT(vector<vector<MAP>>& m, RBP rbp, int unitnum, int unitclass, int fri, string kind);
	//初始化，刷新和绘制简略信息
	void SetDrawSimpleMsg(SDL_Renderer* rend);
	virtual void TestDrawMsg(SDL_Renderer* rend, int mod = 0);
	void DrawSimpleMsg(SDL_Renderer* rend, SDL_Rect rec, int top, int down);
	//初始化刷新与绘制基础数值与详细信息
	virtual void SetDrawBasicMsg(SDL_Renderer* rend);
	void DrawBasicMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down);
	virtual void DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
	//绘制攻击信息
	void SetDrawAttackMsg(SDL_Renderer* rend);
	void TestDrawAttackMsg(SDL_Renderer* rend);
	void DrawAttackMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down);
	void DestroyAttackMsgRes();

	//初始化按钮
	void PushButtons(SDL_Renderer* rend);
	//检测按钮
	virtual int TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect);
	//释放信息资源
	virtual void DestroyMsgRes();
	virtual void ClearMapMsg(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
	virtual void ClearAction(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
	virtual void ClearHumans(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
	//快捷查找
	int Test_kind();
	int Test_mask();
	bool Test_rbp(RBP rbp);
	bool Test_name(string name);
	bool Test_fri(int other);
	virtual int Test_teammask();
	virtual bool Stop_do(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
	virtual int Get_MoveValue();
	virtual bool Get_ImpackMask();
	virtual void Set_ImpackMask();
	virtual string returnHI();
	//检测是否在详情页进行了游戏画面操作（快捷操作禁止判断）
	bool TestSecClick();
	void ClearSecs();
	//绘制游戏画面上的相关操做
	virtual void DrawDoStates(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
	virtual void DrawWay(SDL_Renderer* rend);

	void ClearMoretodo();
	void PushMoretodo(string str);
	void PushEnemyRBP(RBP rbp);
	void SetMaskname(string str);
	virtual void SetHouseMsg(string homeid, RBP houserbp);
	//玩家操作
	virtual void Goto(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP end, vector<shared_ptr<UNIT>>& units);
	virtual void setbackhome(vector<vector<MAP>>& m, vector<vector<VRS>>& lked);
	virtual void TidyingUp(vector<vector<MAP>>& m, vector<shared_ptr<UNIT>>& units);
	//获取一个无单位坐标
	RBP GetEmptyRBP(vector<vector<MAP>>& m, vector<vector<VRS>>& lked);
	//模式1进入游戏建筑生成与分配平民
	virtual void CreateCivilian(HCountry& hcountry, vector<shared_ptr<UNIT>>& units);

	virtual void Save(ofstream& ofs);
	virtual void Load(ifstream& ifs);

	virtual ~UNIT() = default;
	virtual Resource returnRes();
	void 命令(string order);

	void FindEnemy(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<shared_ptr<PLAYERMESSAGE>>& players);
	void FindEnemy(vector<vector<MAP>>& m, bool nolked, vector<shared_ptr<PLAYERMESSAGE>>& players);
	bool FindEnemy(vector<vector<MAP>>& m);
	bool FindEnemy(vector<vector<MAP>>& m, RBP rbp);
	void ChargeEnemy(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players);
	bool TestEnemyBlood(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, RBP rbp);
	void getattack(vector<vector<MAP>>& m, int num, RBP place);
	virtual void setActionnum();
	//踩毁工地
	void AttackBuildingPlace(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players);

	//whattodo相关
	bool FindStation(string str);
	void AddStation(string str);
	void DelStation(string str);
	void ChargeWhattodo();
	void ClearWhattodo();
	bool StationEmpty();

	virtual void printstate(SDL_Renderer* rend, vector<vector<MAP>>& m);
	virtual void DrawPhoto(SDL_Renderer* rend);
	virtual void DrawStates(SDL_Renderer* rend);

	//人机操作
	bool TestGameModeToFunc_ai();
	virtual int GetBuildingValues();
	virtual int GetTrainMask();
	int attackgm = 0;
	void GetUnitAttackGM(vector<HouseArea>& houserbp);
	virtual void ToAttack(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP rbp);//实际定义在MOVE，用于对人机单位的外部目的地设置
	virtual bool SetWay(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP maskrbp, int mod = 0);

	void SetClass(int num);
	void changeman(int man, bool armycoming = false);
	Unit return_unit();
};

class GETNEWHOUSERBP {
private:
	bool chargeRBP(vector<vector<MAP>>& m, RBP rbp, RBP end);
public :
	void pushOfhouse(vector<vector<MAP>>& m, RBP r, vector<HouseArea>& houserbp, vector<vector<bool>>& plants);
};
class CLEARHOUSERBO_AREA :virtual public GETNEWHOUSERBP {//收起
public:
	virtual ~CLEARHOUSERBO_AREA() = default;
	virtual void clearthehousearea(vector<vector<MAP>>& m, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, int place, vector<vector<bool>>& countryway);
};

class UPGARDE:virtual public UNIT {//升级
private:
	Resource 累计资源 = { 0,0,0,0 };
	struct UpgardeMsg {
		struct UPGARDE_Message {
			int sumgm = 0;
			int nowgm = 0;
			int 食物 = 0;
			int 木材 = 0;
			int 石材 = 0;
			int 贝壳 = 0;
		}upgardemsg;
		vector<SDL_Texture*>texts;
	}upgardemsg;
protected:
	bool used_res(HCountry& hcountry);
public:
	virtual ~UPGARDE() = default;
	virtual void 升级(HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
	virtual void 升级(HCountry& hcountry);
	virtual void 升级(SDL_Renderer* rend, TTF_Font* font, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
	void upgardeStop(HCountry& hcountry);
	virtual bool chargeRes(HCountry& hcountry);
	virtual bool chargeRes(HCountry& hcountry, bool player);

	void SetDrawUpgardeMsg(SDL_Renderer* rend);
	void TestDrawUpgardeMsg(SDL_Renderer* rend);
	void DrawUpgardeMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down, int mask);
	void DestroyUpgardeMsgRes();

	void Save_func(ofstream& ofs) const;
	void Load_func(ifstream& ifs);

};
class FIX :virtual public UNIT {//维修//血量回满时可能会有资源浪费，记得改一下
protected:
	int used_res(HCountry& hcountry);
	struct FixMsg {
		vector<SDL_Texture*>texts = {};
		struct FIX_Message {
			bool com = false;//回合标记
			int 食物 = 0;
			int 木材 = 0;
			int 石材 = 0;
			int 贝壳 = 0;
		}fixmsg;
	}fixmsg;

public:
	virtual ~FIX() = default;
	virtual void 维修(HCountry& hcountry);
	virtual void 维修(SDL_Renderer* rend, TTF_Font* font, HCountry& hcountry);

	void SetDrawFixMsg(SDL_Renderer* rend);
	void TestDrawFixMsg(SDL_Renderer* rend);
	void DrawFixMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down, int mask);
	void DestroyFixMsgRes();

};
class TRAIN :virtual public UNIT {//训练
protected:
	queue<unitmsg>aq;
	int 已训回合 = 0;
	int 当前人数 = 0;//当前征得平民数量
	int waitmans = 0;
	Resource 累计资源 = { 0 };
	RBP ComingRBP = {};//单位训练完成后的集结坐标
	struct MTH {
		string unitname = "";
		string homename = "";
		void Save_func(ofstream& ofs) const {
			size_t size = unitname.size();
			ofs.write((const char*)&size, sizeof(size));
			ofs.write(unitname.data(), size);
			size = homename.size();
			ofs.write((const char*)&size, sizeof(size));
			ofs.write(homename.data(), size);
		}
		void Load(ifstream& ifs) {
			size_t size;
			ifs.read((char*)&size, sizeof(size));
			unitname.resize(size);
			ifs.read(&unitname[0], size);
			ifs.read((char*)&size, sizeof(size));
			homename.resize(size);
			ifs.read(&homename[0], size);
		}
	};
	vector<MTH>mantohouse;
	struct TrainMsg {
		struct Train {
			int 玩家方实到人数 = 0;
			int 已训回合 = 0;
			int 食物 = 0;
			int 木材 = 0;
			int 石材 = 0;
			int 贝壳 = 0;
			bool isTraining = false;
		}trainmsg;
		vector<SDL_Texture*>texts = {};
		int textvalue = 0;
	}trainmsg;
public:
	virtual ~TRAIN() = default;
	virtual void 训练(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked,
		Mapmsg& mapmsg, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af);
	virtual void 训练(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked,
		HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af);

	void SetDrawTrainMsg(SDL_Renderer* rend, int mask);
	void TestDrawTrainMsg(SDL_Renderer* rend, int mask);
	void DrawTrainMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down, int mask);
	//单位训练详情绘制相关
	void SetDrawTrainUnitMsg(SDL_Renderer* rend, int mask);
	void TestDrawTrainUnitMsg(SDL_Renderer* rend, int mask);
	void DrawTrainUnitMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down, int mask);
	void DestroyTrainMsgRes();

	void chargehuman(vector<shared_ptr<UNIT>>& units, HCountry& hcountry, bool player = false);
	void addTrain(unitmsg um);
	void addTrain(int unitmask);
	bool used_res(HCountry& hcountry);
	int returnAQ();
	int GetTrainMask() override;
	void AQClear(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
	void AQPop(HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
	//绘制单位坐标到集结点的直线路径
	void DrawWay(SDL_Renderer* rend)override;
	//平民终点行为判断
	bool equalHunams(vector<shared_ptr<UNIT>>& units);
	void sethumans();
	void delhumans();
	void sethumansOfplayer();

	void setComingRBP(RBP rbp);

	void Save_func(ofstream& ofs) const;
	void Load_func(ifstream& ifs);

};
class CLEAR :virtual public UNIT {//拆除或遣散
private:
	vector<SDL_Texture*>texts;
public:
	virtual ~CLEAR() = default;
	virtual bool 拆除();
	virtual void 拆除(vector<shared_ptr<UNIT>>& units);

	void SetDrawClearMsg(SDL_Renderer* rend);
	void DrawClearMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down);
	void DestroyClearMsgRes();
};
class CONSCRIPTION :virtual public TRAIN {//征兵
public:
	virtual ~CONSCRIPTION() = default;
	virtual void 征兵(vector<shared_ptr<UNIT>>units, HCountry& hcountry);
};
class RECRUIT :virtual public UNIT {//招工
protected:
	bool isRecruit = false;
public:
	virtual ~RECRUIT() = default;
	void 招工(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
	void chargehuman(vector<vector<MAP>>& m, vector<shared_ptr<UNIT>>& units);

	void setisRecruit();

	void Save_func(ofstream& ofs) const;
	void Load_func(ifstream& ifs);

};
class PACK_UP :virtual public CLEAR {//收起
protected:
	struct ResP {
		int P = 0;
		int F = 0;
		int M = 0;
		int R = 0;
	};
	ResP rp;
	RBP end = {};
	int nowhuman = 0;
	bool human_empty = false;
	bool noAgain = false;
	//int waitOfpackup = 0;
	int cntOfpackupMaincity = 0;
	//检测该坐标的相邻坐标中相同区块的个数
	bool chargeRBP(vector<vector<MAP>>& m, vector<shared_ptr<UNIT>>& units, RBP rbp, int min_num, int kind);
	//遍历各个不相交住房聚落并得出其中心坐标
	bool chargeRBP(vector<vector<MAP>>& m, vector<vector<bool>> plants, vector<RBP>& ValueAndRBP, bool Is);
	//遍历住房分配坐标检测主城当前坐标是否和选定聚落中心坐标相通，是true
	bool chargeRBP(vector<vector<MAP>>& m, vector<vector<bool>> plants, RBP rbp, RBP end);
	//在中心坐标附近寻不到合适坐标时进行更仔细的搜索
	vector<RBP> chargeRBP(vector<vector<MAP>>& m, vector<vector<bool>> plants, RBP rbp);

	struct PackupMsg {
		struct PACK_UP_Message {
			int 当前人数 = 0;
			bool have = false;
		}packupmsg;
		vector<SDL_Texture*>texts = {};
	}packupmsg;
protected:
	bool chargeStation(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, bool warning = false);
	void chargeMapStatue(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, Mapmsg& mapmsg, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
	void chargeStatueOfMaincity(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, Mapmsg& mapmsg, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
	void chargeSelfHuman(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
	void chargeSelfHumanOfMaincity(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
	bool chargeSelfHuman_player(vector<vector<MAP>>& m, vector<shared_ptr<UNIT>>& units);
public:
	virtual ~PACK_UP() = default;
	virtual void 收起(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, Mapmsg& mapmsg,
		vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<vector<bool>>& countryway);
	virtual void 收起(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<vector<bool>>& countryway);
	bool 拆除(bool b);

	void pack_up_Stop(vector<shared_ptr<UNIT>>& units);

	void SetDrawPackupMsg(SDL_Renderer* rend);
	void TestDrawPackupMsg(SDL_Renderer* rend);
	void DrawPackupMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down);
	void DestroyPackupMsgRes();

	RBP returnEND();
	void SetPackup(RBP rbp);

	void Save_func(ofstream& ofs) const;
	void Load_func(ifstream& ifs);

};
class AMULET :virtual public UNIT {
public:
	ASTAR astar_find;
	void GetRecruiting_Guards(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, bool all = false);

	void Dismiss_Guards(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
};

class MOVE :virtual public UNIT {//移动
protected:
	ASTAR astar;
	RBP 根;
	string home_id = "";
	int 行动点数 = 0;
	RBP end = {};
	vector<RBP>WAY;
	int Lookedothernum = 0;
	struct MoveMsg {
		vector<SDL_Texture*>texts = {};
		struct MOVEST_Message {
			string name;
			RBP end;
		}movemsg;
	}movemsg;

	bool ImpackMask = false;//骑兵在平原冲锋伤害增加标识

	RBP 逃跑坐标(vector<vector<MAP>>& m);
	virtual void looking(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, Mapmsg& lm);
public:
	virtual ~MOVE() = default;
	int Get_MoveValue()override;
	void SetDrawBasicMsg(SDL_Renderer* rend) override;
	void TestDrawMsg(SDL_Renderer* rend, int mod = 0)override;

	bool 移动(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players);
	virtual bool 移动(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, Mapmsg& mapmsg, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<shared_ptr<PLAYERMESSAGE>>& players);
	virtual bool 移动(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<shared_ptr<PLAYERMESSAGE>>& players);
	virtual void printWay(SDL_Renderer* rend);
	//绘制路径
	void DrawWay(SDL_Renderer* rend)override;
	bool chargeWAY(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP rbp);
	void 命令(string order, RBP rbp = {}, string id = "", vector<vector<MAP>> m = {});
	bool SetWay(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP maskrbp, int mod = 0) override;
	void setbackhome(vector<vector<MAP>>& m, vector<vector<VRS>>& lked) override;
	void SetHouseMsg(string homeid, RBP houserbp) override;
	void setActionnum()override;
	bool Get_ImpackMask() override;
	void Set_ImpackMask() override;
	void ToAttack(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP rbp) override;

	void SetDrawMoveMsg(SDL_Renderer* rend);
	void TestDrawMoveMsg(SDL_Renderer* rend);
	void DrawMoveMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down);
	void DestroyMoveMsgRes();

	RBP returnEND();
	RBP returnROOT();
	string returnHI()override;

	void Save_func(ofstream& ofs) const;
	void Load_func(ifstream& ifs);

};
class CONSTRUCTION :virtual public MOVE {//施工
protected:
	int work[3] = { 0,0,0 };
		//索引0表示任务种类（民房间修路1、单区块改变地形2、挖运河3、种树围城4、沙漠围城5(还没做)、修建全图通道6等）
		//索引1表示当前需要做的任务（山地修路、平原种树等）
		//索引2表示施工进度
	vector<RBP>path;
	struct ConstructionMsg {
		vector<SDL_Texture*>texts = {};
		struct ConsMsg {
			string kind = {};//任务种类
			int workvalue = 0;//任务进度
			int sumvalue = 0;
			int pathnum = 0;//施工执行总数
		}consmsg;
	}consmsg;

	void 任务(int _work, int cont);
	void 命令(string order, RBP rbp = {}, string id = "", vector<RBP>way = {});
	//在子类中直接引入重载的“命令函数”  using CONSTRUCTION::命令;  即可
public:
	virtual ~CONSTRUCTION() = default;
	void DrawWay(SDL_Renderer* rend)override;

	void printWay(SDL_Renderer* rend);
	void printWay(vector<RBP>way, SDL_Renderer* rend);

	void SetDrawConstructionMsg(SDL_Renderer* rend, int mask);
	void DrawConstructionMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down, int mask);

	void SetDrawWorkMsg(SDL_Renderer* rend);
	void TestDrawWorkMsg(SDL_Renderer* rend);
	void DrawWorkMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down);
	void DestroyWorkMsgRes();

	bool 移动(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, Mapmsg& mapmsg, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<shared_ptr<PLAYERMESSAGE>>& players)override;
	bool 移动(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<shared_ptr<PLAYERMESSAGE>>& players)override;
	virtual bool 施工(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, Mapmsg& lm,
		HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players);
	virtual void chargestatus(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		Mapmsg& lm, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<vector<bool>>& countryway);

	//玩家操作工程队重做一下
	void PushConstructionRBP(vector<vector<MAP>>& m, RBP rbp);
	virtual bool 施工(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<shared_ptr<PLAYERMESSAGE>>& players);

	vector<RBP>& returnPath();

	void Save_func(ofstream& ofs) const;
	void Load_func(ifstream& ifs);

};
class GARRISON :virtual public MOVE {//驻守
private:
	bool ed = false;
	bool first = false;
	int Gnum = 0;
	struct GarrisonMsg {
		vector<SDL_Texture*>texts = {};
		struct GARRISON_Message {
			bool ed;
		}garrisonmsg;
	}garrisonmsg;
public:
	virtual ~GARRISON() = default;
	virtual bool 驻守();

	void SetDrawGarrisonMsg(SDL_Renderer* rend);
	void TestDrawGarrisonMsg(SDL_Renderer* rend);
	void DrawGarrisonMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down);
	void DestroyGarrisonMsgRes();

	void Save_func(ofstream& ofs) const;
	void Load_func(ifstream& ifs);
};
class GATHER :virtual public MOVE {//采集
private:
	vector<SDL_Texture*>texts;
	vector<RBP>gather_rbp = {};
public:
	virtual ~GATHER() = default;
	virtual void 采集(HCountry& hcountry, bool player = false);
	void chargeGatherRBP(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, HCountry& hcountry);

	void looking(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, Mapmsg& lm)override;

	int chargeAIresource(HCountry& hcountry);
	int TestMinRes(HCountry& hcountry);
	void TestNowRBP(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry);
	RBP chargeMaprbp(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, HCountry& hcountry, Mapmsg& mapmsg);
	RBP chargeMaprbp(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, HCountry& hcountry);
	RBP chargeMaprbp(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, HCountry& hcountry, bool AIHumansFindTrueRBP);

	void 赴工(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units);

	void SetDrawGatherMsg(vector<vector<MAP>>& m, SDL_Renderer* rend);
	void DrawGatherMsg(vector<vector<MAP>>& m, SDL_Renderer* rend, SDL_Rect& rec, int top, int down);
	void DestroyGatherMsgRes();

	void Save_func(ofstream& ofs) const;
	void Load_func(ifstream& ifs);
};
class WORK :virtual public MOVE {//工作
public:
	virtual ~WORK() = default;
	virtual void 工作(vector<vector<MAP>>& m, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
};
class SERVICE :virtual public MOVE {//服役
private:
public:
	virtual ~SERVICE() = default;
	virtual void 服役(vector<vector<MAP>>& m, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
	virtual void 服役(vector<vector<MAP>>& m, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, bool player);

};
class BACKHOME :virtual public MOVE {
public:
	virtual ~BACKHOME() = default;
	virtual void 回家(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
};
class DRILL :virtual public MOVE {//训练
public:
	virtual ~DRILL() = default;
	virtual void 训练(vector<vector<MAP>>& m, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, bool player = false);

};
class BUILDING_MAJORCITY :virtual public UNIT, virtual public GETNEWHOUSERBP {
protected:
	int numOfBuildingCity = 0;
	int numOfBuildingCivihouse = 0;
	struct MajorcityMsg {
		struct MajorMsg {
			int value = 0;
		}buildmajormsg;
		vector<SDL_Texture*>texts = {};
	}buildmajormsg;
public:
	virtual ~BUILDING_MAJORCITY() = default;
	void buildedcity(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
	void buildingcity(vector<vector<MAP>>& m, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);

	virtual bool 建造民房(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);

	virtual bool 建造主城(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);

	void SetDrawBuildingMajorMsg(SDL_Renderer* rend);
	void TestDrawBuildingMajorMsg(SDL_Renderer* rend);
	void DrawBuildingMajorMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down);
	void DestroyBuildingMajorMsgRes();

	void Save_func(ofstream& ofs) const;
	void Load_func(ifstream& ifs);
};
class STATIONED :virtual public MOVE {//单位驻扎
public :
	void Stationed(vector<vector<MAP>>& m, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
	void Stationed_Human(vector<vector<MAP>>& m, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
	void TidyingUp(vector<vector<MAP>>& m, vector<shared_ptr<UNIT>>& units)override;
};

// 战场态势评估器
class BATTLESITUATIONASSESSOR {
private:
	// 权重系数（可根据游戏平衡调整）
	struct Weights {
		double enemyThreat = 0.6;     // 敌军威胁权重
		double resourcePressure = 0.4; // 资源压力权重
		double defenseStrength = 0.3;  // 己方防御权重（负相关）
		double maxDefenseValue = 50.0; // 最大防御值（用于归一化）
		Resource maxResourceValue = { 0,0,0,0 }; // 最大资源值
	};
	Weights weights;
public:
	// 资源结构
	struct Resources {
		double food;
		double wood;
		double stone;
		double shell;
		double foodRate;  // 食物产出-消耗
		double woodRate;
		double stoneRate;
		double shellRate;
	};
	// 防御结构
	struct DefenseInfo {
		double defenseTowersValue;
		double garrisonUnitsValue;
		double attackSquadsValue;
	};
	// 敌军分布点
	struct EnemyPosition {
		int x, y;       // 位置
		double value;      // 该点价值（1=单个单位，更高=更多单位）//
		double threatLevel; // 威胁等级（可根据距离调整）
	};
	// 态势评估结果
	struct SituationResult {
		double value;                    // 态势值(0-100)
		std::string level;               // 态势等级
		std::string strategy;            // 战略建议
	};
	// 计算态势值
	SituationResult assessSituation(
		const std::vector<EnemyPosition>& enemyPositions,//敌军分布点
		int enemyTowers,//敌军防御塔数
		const Resources& myResources,//资源结构
		const DefenseInfo& myDefense);
	//重置参数
	void setmsg(Resource mrv);
private:
	// 计算敌军威胁
	double calculateEnemyThreat(const std::vector<EnemyPosition>& positions, int enemyTowers);
	// 计算资源压力
	double calculateResourcePressure(const Resources& res);
	// 计算己方防御强度
	double calculateDefenseStrength(const DefenseInfo& defense);
	// 归一化态势值到0-100
	double normalizeSituation(double rawValue);
	// 根据态势值确定策略和兵种
	void determineStrategy(SituationResult& result);
};
//基础信息显示
class BASICMESSAGEBOX {
private:
	vector<SDL_Texture*> Basicmsg = {};
	vector<SDL_Texture*> Humansmsg = {};
	vector<SDL_Texture*> Recoursemsg = {};
	SDL_Texture* UnitTitle = nullptr;
	vector<SDL_Texture*> Buildings = {};
	vector<SDL_Texture*> Armys = {};
	struct TTF_Basicmsg {
		RBP cityrbp = {};
		int citylevel = 0;
		int buildingnum = 0;
		int man[4] = { 0 };
		string res[12] = {};
		int numOfgame = 0;

		int buildnum[10] = { 0 };
		int armynum[10] = { 0 };
	}TTF_Basicmsg;

	string GetFormatValueString(int num);
public:
	void SetBasicmsg(SDL_Renderer* rend, HCountry& hcountry, string name);
	void ChargeBasicmsg(SDL_Renderer* rend, HCountry& hcountry);
	void PrintBasicmsg(SDL_Renderer* rend, HCountry& hcountry, string name);
	void DestroyBasicmsg();

	void SetUnitsmsg(SDL_Renderer* rend, HCountry& hcountry);
	void ChargeUnitsmsg(SDL_Renderer* rend, HCountry& hcountry);
	void PrintUnitsmsg(SDL_Renderer* rend, HCountry& hcountry, bool close = false);
	void DestroyUnitsmsg();

};
//玩家基类
class PLAYERMESSAGE :public BATTLESITUATIONASSESSOR, public BASICMESSAGEBOX {
protected:
	int playerID = 0;//与友军标识fri不同,但是目前传入的数值是一样的
	string playerKIND = "待定";
	int kind = 0;//玩家类型  1真人 2人机  用于读档判断
	bool playerDid = false;
	std::mutex Lock;
	HCountry hcountry;
	vector<shared_ptr<UNIT>>unitContainer;
	vector<HouseArea>住房坐标;
	vector<vector<bool>>分配区块;
	vector<vector<bool>>公道;
	vector<vector<CSC>>建造范围;
	vector<vector<VRS>>可视范围;
	//编队暂时不做存档
	vector<unitFmt>单位编队;
	int gm = 0;
	struct UnitMessages {
		bool open = false;//
		int lightmask = -1;
		RBP place = {};
		vector<string>names = {};
		SDL_Rect rect = { 0,3 * OSIZE,3 * OSIZE - OSIZE / 4,6 * OSIZE };
		int top = 3 * OSIZE;//绘制单位列表的顶部y坐标
		int delvalues = 0;//保存绘制函数中删除的names列表头元素个数
		struct slid {
			bool mouse_move = false;
			SLIDING_BAR_WINDOW slidingbar;
		}slid;
		struct Unit_Only {
			bool open = false;
			string name = {};
			struct slid {
				int all = 0;
				bool mouse_move = false;
				SLIDING_BAR_WINDOW slidingbar;
			}slid;
		}munit;
	}munits;

	struct JoinState {
		vector<RBP>rbps = {};
		RBP joinrbp = {};
		bool can = false;
	}joinstate;
public:
	virtual~PLAYERMESSAGE() = default;
	//初始化玩家数据
	virtual void createNewPlayer(vector<vector<MAP>>& m, SDL_Renderer* rend);
	void setBuildingNum(int diflevel);
	RBP RandomBrithPlace(vector<vector<MAP>>& m);
	void InGame(vector<vector<MAP>>& m, RBP rbp);

	void SetLookingMap(vector<vector<MAP>>& m);
	void SetBuildingMap(vector<vector<MAP>>& m);

	virtual void play(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers, vector<shared_ptr<PLAYERMESSAGE>>& players, SDL_Renderer* rend, int& ID);
	//刷新数据
	virtual void printmsg(SDL_Renderer* rend, bool close = false);
	virtual void FlashMags(vector<vector<MAP>>& m, int num);
	void refreshHousenum(vector<vector<MAP>>& m);
	void printhumans();
	//模式1单位信息读取结束后将平民分配民房
	void SetHouse();

	void FlashResurgence();
	void ResurgenceCivilian();
	void ArmyDismiss(string name);
	void ArmyDeadToResurgence(string name);
	void DelUnit(vector<vector<MAP>>& m);

	RBP GetTrueRBP(vector<vector<MAP>>& m);
	void AddUnitsInBegin(vector<vector<MAP>>& m);

	//对外接口
	void printUnitFmtMsg();
	void printGoing(SDL_Renderer* rend);
	void printHouseArea(SDL_Renderer* rend);
	void printConstructionPath(SDL_Renderer* rend);
	//工地被毁
	void BuildingPlaceLose(vector<vector<MAP>>& m, RBP rbp);

	//显示区块内单位信息
	void print_portion(SDL_Renderer* rend, SDL_Texture* tex, SDL_Rect texrect);
	void SetMoreSlidingbar();
	void SetOnlySlidingbar(int all);
	void TestClick_munit(RBP rbp, int wheel = 0);
	void TestClick_Choisecunit(SDL_Renderer* rend, vector<vector<MAP>>& m, RBP rbp, int wheel = 0);
	bool TestUnitMessageOpen();
	bool TestUnitOnlyOpen();
	void TestDrawUnitMessages(vector<vector<MAP>>& m, RBP rbp);
	//手动删除单位
	void Del_ChoiceUnit(vector<vector<MAP>>& m);
	//绘制信息
	void DrawUnitMessages(SDL_Renderer* rend, vector<vector<MAP>>& m);
	void DrawOneUnitMsg(SDL_Renderer* rend, vector<vector<MAP>>& m);
	void DrawUnitDoMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, RBP rbp);
	void DestroyUnitMessageRes();
	//根据聊天栏展开情况修改绘制相关数值
	void ChangeDrawSize(bool is);

	bool FindUnit_player(RBP rbp);
	//刷新地图中每区块单位数量
	void TestMapUnitValue(vector<vector<MAP>>& m);
	//目前只做单区块单个单位(不同类型)
	vector<unitmsgOfreturn> getUnitAttacking(RBP rbp);
	bool UnitAttack(vector<vector<MAP>>& m, unitmsgOfreturn ur, int attacknum, RBP place, bool func_other = false);
	void UnitAttack(vector<vector<MAP>>& m, RBP rbp, bool func1_attack, RBP place, string name, int attacknum, bool func2_other = false);

	void setID(int ID);
	void setKIND(string kind);

	bool return_changeID();
	string returnKIND();
	int returnfri();
	bool returnplayerDid();
	int returngm();
	//单位攻击相关接口
	UNIT* getAttackToUnit(vector<vector<MAP>>& m, RBP rbp, bool isbuild);
	UNIT* getUnit(string name);

	//用于遭遇战
	//判断区块状态
	bool TestCallPlace(RBP rbp);
	int Getunit_Blood(vector<vector<MAP>>& m, RBP rbp, int kind, int fri, bool attackedtest = false);

	//绘制单位贴图
	void DrawUnitPhoto(SDL_Renderer* rend, vector<vector<MAP>>& m);

	//地图编辑器模式相关
	bool JoinGame(vector<vector<MAP>>& m, RBP rbp, bool createmode = false);
	bool TestJoinRBP(SDL_Renderer* rend, vector<vector<MAP>>& m, RBP rbp);
	void DrawJoinRBP(SDL_Renderer* rend, vector<vector<MAP>>& m, RBP rbp);
	bool returnCan();
	bool TestMaincity();
	void CreateUnit(vector<vector<MAP>>& m, RBP rbp, int unitkind, int unitnum, int unitclass = 1);
	void DelUnit(vector<vector<MAP>>& m, RBP rbp);
	RBP returnBrithPlace();
	bool TestUnits();
	int GetChoiceUnits(int kind, int mask);
	vector<string>GetPlayerMsg();

	void TestGameGoing(int& num);
	//判断游戏结束条件的输出接口
	int returnMainCityGread();
	int returnBuildValue();
	int returnHumanValue();
	bool TestMainCityExist();
	bool TestBuildingExist();
	bool TestArmyExist();
	void SetPlayerDead();
	int returnUnitsValue();

	Resource returnCountryRes();
	int returnRealHumanValue();
	bool TestHouseExist();
	bool TestGetMapBlocks(vector<vector<MAP>>& m);
	bool TestResLose();

	virtual void Save(ofstream& ofs, bool buildnot = false) const;
	virtual void Load(ifstream& ifs, bool buildnot = false);

	virtual void ClearResource(vector<vector<MAP>>& m);
};


class CREATEB :virtual public UNIT {
public:
	virtual ~CREATEB() = default;
	void create(Build b, int fri);
};
class CREATEA :virtual public UNIT {
public:
	virtual ~CREATEA() = default;
	void create(Army a, int fri);
};
class BEMACHINE :virtual public UNIT {	
public:
	virtual ~BEMACHINE() = default;
	virtual void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
		HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players);
	virtual void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway);
	virtual bool Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, RBP place);
	virtual void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, bool mask = false);
	virtual void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
		vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask = false);
	virtual void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
		vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, SDL_Renderer* rend, TTF_Font* font, bool mask = false);
	virtual void Decision(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, Mapmsg& msg);
	//工程队用
	virtual void Decision(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players);
	virtual void Decision(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask = false);
};
class RESOURCEUSER :virtual public UNIT {
public:
	virtual ~RESOURCEUSER() = default;
	virtual void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver = 0);
	virtual void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver = 0);
};
class BUILDING :virtual public UNIT, public GETNEWHOUSERBP {
protected:
	int 建造点数 = 2;
	vector<buildingmsg>待建列表;
	int maxbuildnum = 0;//人机标记一个聚落内建造建筑最大数量
	int cnt = 0;//标记chargebuild选取待建造建筑时用cnt记录列表为空的回合数，是强制建造建筑的一个判断条件
	void set_mbn(vector<HouseArea>& houserbp);

	struct _buildmsg {
		string name = "";
		int 食物 = 0;
		int 木材 = 0;
		int 石材 = 0;
		int 贝壳 = 0;
		int 建造回合 = 0;
		bool hasWorker = false;
		string timemask = {};
		vector<SDL_Texture*>msgtexts;
	};
	struct BuildingMsg {
		vector<_buildmsg>buildmsgs = {};
		int textvalue = 0;//记录DrawBuildingMsg的选项个数
		struct Building {
			int buildnums = 0;
		}buildingmsg;
	}buildmsgs;

	string setstring_to_u8(int num);
public:
	virtual ~BUILDING() = default;
	bool TestGarde(int mask);
	bool TestMilitary(HCountry& hcountry);
	bool TestCanBuild(HCountry& hcountry);
	vector<int> chargebuild(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked,
		vector<HouseArea>& houserbp, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
	bool chargeBIresource(int num, bool func, HCountry& hcountry, buildingmsg& bm);
	bool chargeResRecruit(HCountry& hcountry);
	int building(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, bool buildingb);
	void building(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
	bool 建造招工(vector<vector<MAP>>& m, RBP rbp, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, int buildingnum);
	void setTrueOfBuild(RBP rbp, bool player = false);
	void setFalseOfBuild(RBP rbp);

	void set建造点数();
	bool pushBuilding(vector<vector<MAP>>& m, HCountry& hcountry, RBP rbp, int buildnum, int fri);
	int return待建列表();

	int GetBuildingValues()override;
	int GetBuildingMask(RBP rbp);
	int GetBuildingMask(int mask);

	void setServiceLose(vector<vector<MAP>>& m, RBP rbp);
	void setBuildingLose(vector<vector<MAP>>& m, RBP rbp, vector<vector<VRS>>& lked, vector<shared_ptr<UNIT>>& units);
	void FlashBuildingState(vector<vector<MAP>>& m, vector<shared_ptr<UNIT>>& units);

	void BuildingErase(RBP place, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
	void BuildingErase(int mask, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
	void BuildingClear(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
	
	void SetDrawBasicMsg(SDL_Renderer* rend)override;
	void TestDrawMsg(SDL_Renderer* rend, int mod = 0)override;

	void SetDrawBuildingMsg(SDL_Renderer* rend, int mask);
	void TestDrawBuildingMsg(SDL_Renderer* rend, int mask);
	void DrawBuildingMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down, int mask);
	//建筑建造详情绘制相关
	void SetDrawBuildingBuildsMsg(SDL_Renderer* rend, int mask);
	void TestDrawBuildingBuildsMsg(SDL_Renderer* rend, int mask);
	void DrawBuildingBuildsMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down, int mask);
	void DestroyBuildingMsgRes();

	virtual void DrawStates(SDL_Renderer* rend);

	void Save_func(ofstream& ofs) const;
	void Load_func(ifstream& ifs);

};
class UNITDISPATCH :virtual public UNIT {
protected:
	vector<string> namestrs = {};
	int listmask = -1;
	int clockOfcontinue = 0;
public:
	virtual ~UNITDISPATCH() = default;

	void SetDrawUnitDispatchMsg(SDL_Renderer* rend, vector<string>names, vector<shared_ptr<UNIT>>& units, int mask);
	void TestDrawUnitDispatchMsg(SDL_Renderer* rend, vector<string>names, vector<shared_ptr<UNIT>>& units, int mask);
	void DrawUnitDispatchMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down, vector<string>names, vector<shared_ptr<UNIT>>& units, int mask);
	
	void SetDrawUnitDispatchMsg(SDL_Renderer* rend, vector<string>names, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, int mask);
	void TestDrawUnitDispatchMsg(SDL_Renderer* rend, vector<string>names, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, int mask);
	void DrawUnitDispatchMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down, vector<string>names, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, int mask);

	void setunitMove(RBP place, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<string>names, vector<shared_ptr<UNIT>>& units, int mask);
};


class 主城 :public UPGARDE, public FIX, public PACK_UP, public BEMACHINE, public BUILDING, public CREATEB, public CONSCRIPTION, public RESOURCEUSER, public CLEARHOUSERBO_AREA, public UNITDISPATCH {
private://升级、维修、建造、训练、征兵、收起
	Resource 累计消耗 = { 0,0,0,0 };
	int numOfgm = 0;
	vector<string>住户登记表 = {};
public:
	主城(ifstream& ifs);
	主城(Build b, int fri);
	主城(Build b, int fri, int unitclass, HCountry& hcountry);
	主城(Build b, vector<string>manlist, int nowAllman, string name, int level, int fri);
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver = 0)override;
	void 收起(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, Mapmsg& mapmsg, vector<vector<bool>>& plants,
		HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<vector<bool>>& countryway) override;
	void 收起(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
		HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<vector<bool>>& countryway)override;
	void CreateCivilian(HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	void Save(ofstream& ofs)override;
	void Load(ifstream& ifs)override;

	bool TestGameModeToFunc(int func);
	void DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	int TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect)override;
	void DestroyMsgRes() override;
	void ClearMapMsg(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) override;
	void ClearAction(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) override;

	bool chargeLivehumans();

	vector<string> returnlist();
	void setNameList(string name);
	bool popNameList(string name);

	bool chargeProblemOfClear(vector<vector<MAP>>& m, Mapmsg& mapmsg);
	bool chargeRes(HCountry& hcountry, int num);
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway) override;
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
		vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, SDL_Renderer* rend, TTF_Font* font, bool mask = false)override;

};
class 民房 :public UPGARDE, public FIX, public PACK_UP, public BEMACHINE, public CREATEB, public RESOURCEUSER, public CLEARHOUSERBO_AREA, public UNITDISPATCH {
private://升级、维修、拆除
	Resource 累计消耗 = { 0,0,0,0 };
	vector<string>住户登记表 = {};
public:
	民房(ifstream& ifs);
	民房(Build b, int fri);
	民房(Build b, int fri, int unitclass, HCountry& hcountry);
	民房(Build b, vector<string>manlist, int nowAllman, string name, int level, int fri);
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver = 0)override;
	void 拆除(vector<shared_ptr<UNIT>>& units)override;
	void 收起(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, Mapmsg& mapmsg, vector<vector<bool>>& plants,
		HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<vector<bool>>& countryway) override;
	void 收起(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
		HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<vector<bool>>& countryway);
	void CreateCivilian(HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	void Save(ofstream& ofs)override;
	void Load(ifstream& ifs)override;

	bool TestGameModeToFunc(int func);
	void DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	int TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect)override;
	void DestroyMsgRes() override;
	void ClearAction(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) override;

	vector<string> returnlist();
	void setNameList(string name);
	bool popNameList(string name);

	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway) override;
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, bool mask = false)override;
};
class 农田 :public FIX, public CLEAR, public BEMACHINE, public CREATEB, public RECRUIT, public RESOURCEUSER, public UNITDISPATCH {
private://维修、拆除、招工
	Resource 累计消耗 = { 0,0,0,0 };
	bool seed = false;
public:
	农田(ifstream& ifs);
	农田(Build b, int fri);
	农田(Build b, int fri, int unitclass, HCountry& hcountry);
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver = 0)override;
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver = 0)override;
	void DrawPhoto(SDL_Renderer* rend)override;
	bool Stop_do(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	void Save(ofstream& ofs)override;
	void Load(ifstream& ifs)override;

	void DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	int TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect)override;
	void DestroyMsgRes() override;
	void ClearAction(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) override;
	void ClearHumans(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) override;

	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway) override;
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, bool mask = false)override;
};
class 木匠坊 :public UPGARDE, public FIX, public CLEAR, public BEMACHINE, public CREATEB, public RECRUIT, public RESOURCEUSER, public UNITDISPATCH {
private:
	Resource 累计消耗 = { 0,0,0,0 };
public:
	木匠坊(ifstream& ifs);
	木匠坊(Build b, int fri);
	木匠坊(Build b, int fri, int unitclass, HCountry& hcountry);
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver = 0)override;
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver = 0)override;
	bool Stop_do(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	void Save(ofstream& ofs)override;
	void Load(ifstream& ifs)override;

	void DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	int TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect)override;
	void DestroyMsgRes() override;
	void ClearAction(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) override;
	void ClearHumans(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) override;

	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway) override;
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, bool mask = false)override ;

};
class 采石场 :public UPGARDE, public FIX, public CLEAR, public BEMACHINE, public CREATEB, public RECRUIT, public RESOURCEUSER, public UNITDISPATCH {
private:
	Resource 累计消耗 = { 0,0,0,0 };
public:
	采石场(ifstream& ifs);
	采石场(Build b, int fri);
	采石场(Build b, int fri, int unitclass, HCountry& hcountry);
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver = 0)override;
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver = 0)override;
	bool Stop_do(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	void Save(ofstream& ofs)override;
	void Load(ifstream& ifs)override;

	void DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	int TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect)override;
	void DestroyMsgRes() override;
	void ClearAction(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) override;
	void ClearHumans(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) override;

	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway) override;
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, bool mask = false)override;

};
class 捕鱼坊 :public UPGARDE, public FIX, public CLEAR, public BEMACHINE, public CREATEB, public RECRUIT, public RESOURCEUSER, public UNITDISPATCH {
private:
	Resource 累计消耗 = { 0,0,0,0 };
public:
	捕鱼坊(ifstream& ifs);
	捕鱼坊(Build b, int fri);
	捕鱼坊(Build b, int fri, int unitclass, HCountry& hcountry);
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver = 0)override;
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver = 0)override;
	bool Stop_do(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	void Save(ofstream& ofs)override;
	void Load(ifstream& ifs)override;

	void DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	int TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect)override;
	void DestroyMsgRes() override;
	void ClearAction(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) override;
	void ClearHumans(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) override;

	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway) override;
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, bool mask = false)override;

};
class 兵营 :public UPGARDE, public FIX, public CLEAR, public BEMACHINE, public CREATEB, public CONSCRIPTION, public RESOURCEUSER, public UNITDISPATCH, public AMULET {
private://升级、维修、部署、拆除、征兵、训练//部署先不做了
	Resource 累计消耗 = { 0,0,0,0 };
public:
	兵营(ifstream& ifs);
	兵营(Build b, int fri);
	兵营(Build b, int fri, int unitclass, HCountry& hcountry);
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver = 0)override;
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver = 0)override;
	bool Stop_do(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	void Save(ofstream& ofs)override;
	void Load(ifstream& ifs)override;

	bool TestGameModeToFunc(int func);
	void DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	int TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect)override;
	void DestroyMsgRes() override;
	void ClearAction(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) override;
	void ClearHumans(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) override;

	bool chargeHunams();
	void setAttackmsg(int attack, int sround);
	void clearAttackmsg(vector<shared_ptr<UNIT>>& units, string name);

	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
		HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players) override;
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
		vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask = false)override;

};
class 军械厂 :public UPGARDE, public FIX, public CLEAR, public BEMACHINE, public CREATEB, public CONSCRIPTION, public RESOURCEUSER, public UNITDISPATCH, public AMULET {
private:
	Resource 累计消耗 = { 0,0,0,0 };
public:
	军械厂(ifstream& ifs);
	军械厂(Build b, int fri);
	军械厂(Build b, int fri, int unitclass, HCountry& hcountry);
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver = 0)override;
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver = 0)override;
	bool Stop_do(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	void Save(ofstream& ofs)override;
	void Load(ifstream& ifs)override;

	bool TestGameModeToFunc(int func);
	void DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	int TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect)override;
	void DestroyMsgRes() override;
	void ClearAction(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) override;
	void ClearHumans(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) override;

	bool chargeHunams();
	void setAttackmsg(int attack, int sround);
	void clearAttackmsg(vector<shared_ptr<UNIT>>& units, string name);

	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
		HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players) override;
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
		vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask = false)override;

};
class 哨塔 :public UPGARDE, public FIX, public CLEAR, public BEMACHINE, public CREATEB, public RECRUIT, public RESOURCEUSER, public UNITDISPATCH, public AMULET {
private://升级、维修、拆除、招工（部署）//招工先不做了
	Resource 累计消耗 = { 0,0,0,0 };
public:
	哨塔(ifstream& ifs);
	哨塔(Build b, int fri);
	哨塔(Build b, int fri, int unitclass, HCountry& hcountry);
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver = 0)override;
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver = 0)override;
	bool Stop_do(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	void Save(ofstream& ofs)override;
	void Load(ifstream& ifs)override;

	void DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	int TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect)override;
	void DestroyMsgRes() override;
	void ClearAction(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) override;
	void ClearHumans(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) override;

	bool chargeHunams();
	void setAttackmsg(int attack);
	void clearAttackmsg(vector<shared_ptr<UNIT>>& units, string name);

	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
		HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players) override;
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
		vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask = false)override;

};

class 平民 :public GATHER, public WORK, public GARRISON, public CLEAR, public BEMACHINE, public CREATEA,
	public BUILDING_MAJORCITY, public RESOURCEUSER, public DRILL, public SERVICE, public BACKHOME, public STATIONED {
private://移动、赴工、采集、赴职、工作、赴役、服役、驻守、遣散、攻击、寻址、建造主城、会和（去与工程队会和）、搬家
	bool is_buildedcity = false;
	bool nofity = false;
public:
	//玩家操作系统平民做一个自动匹配参军
	//建造完成时设置回家移动没有限制
	using MOVE::移动;
	using MOVE::命令;
	平民(ifstream& ifs);
	平民(Army a, int mask, int fri);
	平民(Army a, int mask, vector<shared_ptr<UNIT>>& units, int fri);
	平民(Army a, int mask, string name, string home, int fri);
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver = 0)override;
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver = 0)override;
	void Goto(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP end, vector<shared_ptr<UNIT>>& units) override;
	void Save(ofstream& ofs)override;
	void Load(ifstream& ifs)override;

	void DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	int TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect)override;
	void DestroyMsgRes() override;

	void sethome(RBP rbp, string name);
	void getAnewrbp(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, HCountry& hcountry, vector<shared_ptr<UNIT>>& units);
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
		HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players)override;
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
		vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask = false)override;
};
class 民兵 :public GARRISON, public CLEAR, public BEMACHINE, public CREATEA, public RESOURCEUSER, public STATIONED {
private://攻击、驻守、遣散、移动、逃跑、追击、探索、编队成员集合
	int teammask = 0;
	int defmask = 0;
	vector<RBP>LookingPlaces = {};
public:
	using MOVE::移动;
	using MOVE::命令;
	民兵(ifstream& ifs);
	民兵(Army a, int mask, int fri);
	民兵(Army a, int mask, vector<unitFmt>& af, int fri);
	民兵(Army a, int mask, RBP endmask, int fri);
	民兵(Army a, RBP endmask, int fri);
	民兵(Army a, vector<vector<MAP>>& m, RBP endmask, int fri, bool mode_two);
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver = 0)override;
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver = 0)override;
	void Goto(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP end, vector<shared_ptr<UNIT>>& units) override;
	int Test_teammask()override;
	void Save(ofstream& ofs)override;
	void Load(ifstream& ifs)override;

	void DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	int TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect)override;
	void DestroyMsgRes() override;

	void FindLookingWay(vector<vector<MAP>>& m, vector<vector<VRS>>& lked);

	RBP chargeMaprbp(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry);
	void Decision(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, Mapmsg& msg);
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
		HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players)override;
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
		vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask = false)override;
};
class 士兵 :public GARRISON, public CLEAR, public BEMACHINE, public CREATEA, public RESOURCEUSER, public STATIONED {
private://驻守、攻击、遣散、移动、追击、逃跑、
	int teammask = 0;
	int defmask = 0;
public:
	using MOVE::移动;
	using MOVE::命令;
	士兵(ifstream& ifs);
	士兵(Army a, int mask, int fri);
	士兵(Army a, int mask, vector<unitFmt>& af, int fri);
	士兵(Army a, int mask, RBP endmask, int fri);
	士兵(Army a, RBP endmask, int fri);
	士兵(Army a, vector<vector<MAP>>& m, RBP endmask, int fri, bool mode_two);
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver = 0)override;
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver = 0)override;
	void Goto(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP end, vector<shared_ptr<UNIT>>& units) override;
	int Test_teammask()override;
	void Save(ofstream& ofs)override;
	void Load(ifstream& ifs)override;

	void DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	int TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect)override;
	void DestroyMsgRes() override;

	RBP chargeMaprbp(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry);
	void Decision(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, Mapmsg& msg);
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
		HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players)override;
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
		vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask = false)override;
};
class 骑兵 :public GARRISON, public CLEAR, public BEMACHINE, public CREATEA, public RESOURCEUSER, public STATIONED {
private:
	int teammask = 0;
	int defmask = 0;
public:
	using MOVE::移动;
	using MOVE::命令;
	骑兵(ifstream& ifs);
	骑兵(Army a, int mask, int fri);
	骑兵(Army a, int mask, vector<unitFmt>& af, int fri);
	骑兵(Army a, int mask, RBP endmask, int fri);
	骑兵(Army a, RBP endmask, int fri);
	骑兵(Army a, vector<vector<MAP>>& m, RBP endmask, int fri, bool mode_two);
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver = 0)override;
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver = 0)override;
	void Goto(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP end, vector<shared_ptr<UNIT>>& units) override;
	int Test_teammask()override;
	void Save(ofstream& ofs)override;
	void Load(ifstream& ifs)override;

	void DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	int TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect)override;
	void DestroyMsgRes() override;

	RBP chargeMaprbp(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry);
	void Decision(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, Mapmsg& msg);
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
		HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players)override;
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
		vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask = false)override;
};
class 弓兵 :public GARRISON, public CLEAR, public BEMACHINE, public CREATEA, public RESOURCEUSER, public STATIONED {
private:
	int teammask = 0;
	int defmask = 0;
public:
	using MOVE::移动;
	using MOVE::命令;
	弓兵(ifstream& ifs);
	弓兵(Army a, int mask, int fri);
	弓兵(Army a, int mask, vector<unitFmt>& af, int fri);
	弓兵(Army a, int mask, RBP endmask, int fri);
	弓兵(Army a, RBP endmask, int fri);
	弓兵(Army a, vector<vector<MAP>>& m, RBP endmask, int fri, bool mode_two);
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver = 0)override;
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver = 0)override;
	void Goto(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP end, vector<shared_ptr<UNIT>>& units) override;
	int Test_teammask()override;
	void Save(ofstream& ofs)override;
	void Load(ifstream& ifs)override;

	void DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	int TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect)override;
	void DestroyMsgRes() override;

	RBP chargeMaprbp(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry);
	void Decision(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, Mapmsg& msg);
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
		HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players)override;
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
		vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask = false)override;
};
class 工程队 :public CONSTRUCTION, public GARRISON, public CLEAR, public BEMACHINE, public CREATEA, public RESOURCEUSER, public STATIONED, public UNITDISPATCH {
private://施工、移动、攻击、驻守、遣散、逃跑
	bool nofity = false;
public:
	using CONSTRUCTION::移动;
	using CONSTRUCTION::命令;
	工程队(ifstream& ifs);
	工程队(Army a, int mask, int fri);
	工程队(Army a, int mask, vector<unitFmt>& af, int fri);
	工程队(Army a, int mask, RBP endmask, int fri);
	工程队(Army a, RBP endmask, int fri);
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver = 0)override;
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver = 0)override;
	void Goto(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP end, vector<shared_ptr<UNIT>>& units) override;
	void Save(ofstream& ofs)override;
	void Load(ifstream& ifs)override;

	void DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	int TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect)override;
	void DestroyMsgRes() override;

	RBP chargeMaprbp(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry);
	void Decision(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players)override;
	void Decision(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask = false)override;
};
class 攻城椎 :public GARRISON, public CLEAR, public BEMACHINE, public CREATEA, public RESOURCEUSER, public STATIONED, public UNITDISPATCH {
private:
	int teammask = 0;
	int defmask = 0;
public:
	using MOVE::移动;
	using MOVE::命令;
	攻城椎(ifstream& ifs);
	攻城椎(Army a, int mask, int fri);
	攻城椎(Army a, int mask, vector<unitFmt>& af, int fri);
	攻城椎(Army a, int mask, RBP endmask, int fri);
	攻城椎(Army a, RBP endmask, int fri);
	攻城椎(Army a, vector<vector<MAP>>& m, RBP endmask, int fri, bool mode_two);
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver = 0)override;
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver = 0)override;
	void Goto(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP end, vector<shared_ptr<UNIT>>& units) override;
	int Test_teammask()override;
	void Save(ofstream& ofs)override;
	void Load(ifstream& ifs)override;

	void DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	int TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect)override;
	void DestroyMsgRes() override;

	RBP chargeMaprbp(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry);
	void Decision(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, Mapmsg& msg);
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
		HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players)override;
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
		vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask = false)override;
};
class 攻城投石车 :public GARRISON, public CLEAR, public BEMACHINE, public CREATEA, public RESOURCEUSER, public STATIONED, public UNITDISPATCH {
private:
	int teammask = 0;
	int defmask = 0;
public:
	using MOVE::移动;
	using MOVE::命令;
	攻城投石车(ifstream& ifs);
	攻城投石车(Army a, int mask, int fri);
	攻城投石车(Army a, int mask, vector<unitFmt>& af, int fri);
	攻城投石车(Army a, int mask, RBP endmask, int fri);
	攻城投石车(Army a, RBP endmask, int fri);
	攻城投石车(Army a, vector<vector<MAP>>& m, RBP endmask, int fri, bool mode_two);
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver = 0)override;
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver = 0)override;
	void Goto(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP end, vector<shared_ptr<UNIT>>& units) override;
	int Test_teammask()override;
	void Save(ofstream& ofs)override;
	void Load(ifstream& ifs)override;

	void DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	int TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect)override;
	void DestroyMsgRes() override;
	
	RBP chargeMaprbp(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry);
	void Decision(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, Mapmsg& msg);
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
		HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players)override;
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
		vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask = false)override;
};
class 主城工程队 :public GARRISON, public CLEAR, public BEMACHINE, public CREATEA, public RESOURCEUSER, public BUILDING_MAJORCITY, public UNITDISPATCH {
private://建造主城、驻守、攻击、移动、遣散、赴址
	RBP OLDRBP = {};
	vector<string>行队登记表 = {};
	vector<string>住户登记表 = {};
	struct housemsg {
		string name = "";
		int 等级 = 0;
		int whytoact = 0;
		void Save(ofstream& ofs) {
			ofs.write((const char*)&等级, sizeof(等级));
			ofs.write((const char*)&whytoact, sizeof(whytoact));
			size_t size = name.size();
			ofs.write((const char*)&size, sizeof(size));
			ofs.write(name.data(), size);
		}
		void Load(ifstream& ifs) {
			ifs.read((char*)&等级, sizeof(等级));
			ifs.read((char*)&whytoact, sizeof(whytoact));
			size_t size;
			ifs.read((char*)&size, sizeof(size));
			name.resize(size);
			ifs.read(&name[0], size);
		}
	};
	housemsg hm = {};
	bool nofity = false;
public:
	using MOVE::移动;
	using MOVE::命令;
	主城工程队(ifstream& ifs);
	主城工程队(Army a, int mask, int fri);
	主城工程队(Army a, RBP endmask, int humannum, int fri);
	主城工程队(Army a, RBP endmask, int humannum, vector<string>listOfman, vector<string>listOfmove, string name, int level, int fri);
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver = 0)override;
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver = 0)override;
	bool 建造主城(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) override;
	void Goto(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP end, vector<shared_ptr<UNIT>>& units) override;
	void Save(ofstream& ofs)override;
	void Load(ifstream& ifs)override;

	void DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	int TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect)override;
	void DestroyMsgRes() override;

	vector<string> returnlist();
	bool popNameList(string name);
	string returnNAME();
	void PushCivilianToRanlist(string name);
	int GetNowHumans();

	bool chargeRBP(vector<vector<MAP>>& m, vector<vector<bool>>& plants, RBP rbp);
	void chargeEndplace(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants);
	void chargeSelfStatus(vector<vector<MAP>>& m, HCountry& hcountry);
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
		HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players)override;
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
		vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask = false)override;
};
class 民房工程队 :public GARRISON, public CLEAR, public BEMACHINE, public CREATEA, public RESOURCEUSER, public BUILDING_MAJORCITY, public UNITDISPATCH {
private://建造民房、驻守、攻击、移动、遣散、赴址
	RBP OLDRBP = {};
	vector<string>行队登记表 = {};
	vector<string>住户登记表 = {};
	struct housemsg {
		string name = "";
		int 等级 = 0;
		int whytoact = 0;
		void Save(ofstream& ofs) {
			ofs.write((const char*)&等级, sizeof(等级));
			ofs.write((const char*)&whytoact, sizeof(whytoact));
			size_t size = name.size();
			ofs.write((const char*)&size, sizeof(size));
			ofs.write(name.data(), size);
		}
		void Load(ifstream& ifs) {
			ifs.read((char*)&等级, sizeof(等级));
			ifs.read((char*)&whytoact, sizeof(whytoact));
			size_t size;
			ifs.read((char*)&size, sizeof(size));
			name.resize(size);
			ifs.read(&name[0], size);
		}
	};
	housemsg hm = {};
	bool nofity = false;
public:
	using MOVE::移动;
	using MOVE::命令;
	民房工程队(ifstream& ifs);
	民房工程队(Army a, int mask, int fri);
	民房工程队(Army a, RBP endmask, int humannum, int fri);
	民房工程队(Army a, RBP endmask, int humannum, vector<string>listOfman, vector<string>listOfmove, string name, int level, int fri);
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver = 0)override;
	void used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver = 0)override;
	bool 建造民房(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
		vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) override;
	void Goto(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP end, vector<shared_ptr<UNIT>>& units) override;
	void Save(ofstream& ofs)override;
	void Load(ifstream& ifs)override;

	void DrawAllMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, SDL_Rect& rec, int top, int down, HCountry& hcountry, vector<shared_ptr<UNIT>>& units)override;
	int TestFuncClick(RBP rbp, SDL_Renderer* rend, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, SDL_Rect rect)override;
	void DestroyMsgRes() override;

	vector<string> returnlist();
	bool popNameList(string name);
	string returnNAME();
	void PushCivilianToRanlist(string name);
	int GetNowHumans();

	bool chargeRBP(vector<vector<MAP>>& m, vector<vector<bool>>& plants, RBP rbp, int min_num, int kind);
	void chargeEndplace(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<vector<bool>>& plants);
	void chargeSelfStatus(vector<vector<MAP>>& m, HCountry& hcountry);
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
		HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players)override;
	void Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
		vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask = false)override;
};




struct unitmsgOfBC {
	int player_id = 0;
	string name = "";
	RBP rbp = {};
};
class BATTLECONTROLLED {
private:
	int getAttackValue(UNIT* unit, UNIT* unitenemy);
public:
	void battleControl(vector<vector<MAP>>& m, unitmsgOfBC um, vector<shared_ptr<PLAYERMESSAGE>>& players);
};
extern BATTLECONTROLLED battle;

