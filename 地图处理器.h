#pragma once
#include"全局链接器.h"

class MAP_PROCESSOE {
private:
	ASTAR astar_fr;

	unsigned int getSrandSeed();

	int returnBlock(MAP m);
	//决定地图元素的行动代价
	void priceOfMAP(vector<vector<MAP>>& m, bool yes = false);
	//检查离山顶最近的海岸//如果在规定范围内找不到将随机赋值并输出
	RBP charge6size3(vector<vector<MAP>>& m, RBP rbp_m, bool ok = false);
	//创建地图
	void CreateMap(vector<vector<MAP>>& m, int num);
	//修整地图地形
	void G_M(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers);

	void getMapKind(vector<vector<MAP>>& m);
public:
	void CusCreateMap(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers, int num);

	void SetMapPrice(vector<vector<MAP>>& m);
	void setMapmsg(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers);

	void setMapemcp(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers);
	void setOnceMapemcp(vector<vector<MAP>>& m, RBP crbp, vector<vector<RBP>>& rivers);
	void setMapRivers(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers);
};

