#pragma once
#include"全局链接器.h"

unsigned int MAP_PROCESSOE::getSrandSeed() {
	time_t t = time(NULL);
	unsigned long long seed = (unsigned int)t;
	seed *= 971;
	seed %= 100000000;
	MAPSEED = seed;
	sets.setGame_Seed(seed);
	return seed;
}

int MAP_PROCESSOE::returnBlock(MAP m) {
	if (m.map_num == 5 || m.mapmsg.D_Mountain)return 5;
	else if (m.map_num == 6)return 6;
	else return 1;
}
//决定地图元素的行动代价
void MAP_PROCESSOE::priceOfMAP(vector<vector<MAP>>& m, bool yes) {
	vector<vector<bool>> visited(sets.returnMapmsg().MAPSIZEY, vector<bool>(sets.returnMapmsg().MAPSIZEX, false));
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i)
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j)
			m[i][j].price = 0;
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			if (m[i][j].map_num == 0)continue;
			m[i][j].price += priceOfmap[m[i][j].map_num - 1];
			if (m[i][j].map_num == 3) {
				visited[i][j] = true;
				for (int k = i - 1; k <= i + 1 && k < sets.returnMapmsg().MAPSIZEY; ++k) {
					if (k < 0)k = 0;
					for (int l = j - 1; l <= j + 1 && l < sets.returnMapmsg().MAPSIZEX; ++l) {
						if (l < 0)l = 0;
						if (visited[k][l])continue;
						if (m[k][l].map_num != 3 && m[k][l].map_num != 6) {
							m[k][l].price += 1;
							visited[k][l] = true;
						}
					}
				}
			}
		}
	}
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i)
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j)
			visited[i][j] = false;
	if (yes) {
		int numx = sets.returnMapmsg().MAPSIZEX <= 10 ? 5 : sets.returnMapmsg().MAPSIZEX <= 20 ? 10 : sets.returnMapmsg().MAPSIZEX <= 30 ? 15 : sets.returnMapmsg().MAPSIZEX <= 40 ? 20 : sets.returnMapmsg().MAPSIZEX <= 50 ? 25 : 30;
		int numy = sets.returnMapmsg().MAPSIZEY <= 10 ? 5 : sets.returnMapmsg().MAPSIZEY <= 20 ? 10 : sets.returnMapmsg().MAPSIZEY <= 30 ? 15 : sets.returnMapmsg().MAPSIZEY <= 40 ? 20 : sets.returnMapmsg().MAPSIZEY <= 50 ? 25 : 30;
		int i = 0;
		while (i < numx * numy) {
			RBP rbp = { 0,0,0 };
			rbp.x = rand() % sets.returnMapmsg().MAPSIZEX;
			rbp.y = rand() % sets.returnMapmsg().MAPSIZEY;
			if (m[rbp.y][rbp.x].price == 0)continue;
			m[rbp.y][rbp.x].price = 0;
			++i;
		}
	}
}
//检查离山顶最近的海岸//如果在规定范围内找不到将随机赋值并输出
RBP MAP_PROCESSOE::charge6size3(vector<vector<MAP>>& m, RBP rbp_m, bool ok) {
	ASTAR astar;
	if (ok) {
		while (1) {
			RBP rbp;
			rbp.x = rand() % 40 - 20 + rbp_m.x;
			rbp.y = rand() % 40 - 20 + rbp_m.y;
			if (rbp.x < 0 || rbp.x >= sets.returnMapmsg().MAPSIZEX || rbp.y < 0 ||
				rbp.y >= sets.returnMapmsg().MAPSIZEY || m[rbp.y][rbp.x].map_num == 3 ||
				m[rbp.y][rbp.x].map_num == 6 || astar.AStar_Search(m, rbp_m, rbp).empty())continue;
			else return rbp;
		}
	}
	else {
		vector<RBP>v;
		int numx = sets.returnMapmsg().MAPSIZEX <= 50 ? sets.returnMapmsg().MAPSIZEX * 2 / 5 : 20;
		int numy = sets.returnMapmsg().MAPSIZEY <= 50 ? sets.returnMapmsg().MAPSIZEY * 2 / 5 : 20;
		int i = (numx + numy) / 2;
		for (int j = rbp_m.y - i; j <= rbp_m.y + i && j < sets.returnMapmsg().MAPSIZEY; ++j) {
			if (j < 0)j = 0;
			for (int k = rbp_m.x - i; k <= rbp_m.x + i && k < sets.returnMapmsg().MAPSIZEX; ++k) {
				if (k < 0)k = 0;
				visitt[j][k] = true;
			}
		}
		++i;
		while (i <= numx + numy && i > (numx + numy) / 2) {
			for (int j = rbp_m.y - i; j <= rbp_m.y + i && j < sets.returnMapmsg().MAPSIZEY; ++j) {
				if (j < 0)j = 0;
				for (int k = rbp_m.x - i; k <= rbp_m.x + i && k < sets.returnMapmsg().MAPSIZEX; ++k) {
					if (k < 0)k = 0;
					if (visitt[j][k])continue;
					if (m[j][k].map_num == 6) {
						v.push_back({ k,j,0 });
						visitt[j][k] = true;
					}
				}
			}
			++i;
			if (!v.empty()) {
				for (int j = v.size() - 1; j >= 0; --j) {
					if (abs(rbp_m.x - v[j].x) + abs(rbp_m.y - v[j].y) < (numx + numy) / 3 ||
						astar.AStar_Search(m, rbp_m, v[j]).empty())v.erase(v.begin() + j);
				}
			}
			if (!v.empty()) i += numx + numy;
		}
		return v.empty() ? charge6size3(m, rbp_m, true) : v[rand() % v.size()];
	}
}
//创建地图
void MAP_PROCESSOE::CreateMap(vector<vector<MAP>>& m, int num) {
	visitt.clear();
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		vector<MAP> map;
		vector<bool>vis;
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			MAP ma;
			if (num == 0) {
				int num = rand() % 10;
				if (num < 3) ma.map_num = 1;
				else if (num < 6) ma.map_num = 2;
				else if (num < 7) ma.map_num = 3;
				else if (num < 8) ma.map_num = 4;
				else if (num < 9) ma.map_num = 5;
				else ma.map_num = 6;
			}
			else if (num == 1)ma.map_num = 1;
			else if (num == 2)ma.map_num = 2;
			else if (num == 3)ma.map_num = 3;
			else if (num == 4)ma.map_num = 4;
			else if (num == 5)ma.map_num = 5;
			else if (num == 6)ma.map_num = 6;
			bool v = false;
			map.emplace_back(ma);
			vis.emplace_back(v);
		}
		m.emplace_back(map);
		visitt.emplace_back(vis);
	}
}
//修整地图地形
void MAP_PROCESSOE::G_M(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers) {
	int numOfM, numOfS, numOfD, Maxnum;
	int RM, RS, RD, RF;
	int MaxnumOfM, MaxnumOfS, MaxnumOfD;
	int nOM, nOS, nOD, nOR = 0, nOF;
	{
		int n = sets.returnMapmsg().MAPSIZEX * sets.returnMapmsg().MAPSIZEY;
		int num = rand() % 4 + 2;
		Maxnum = n / 3 + rand() % (n / 5) - (n / 10);
		numOfM = rand() % 4 + 2;
		while (1) {
			numOfS = rand() % 4 + 2;
			if (numOfS == 5 && numOfM == 5)continue;
			break;
		}
		numOfD = (10 - numOfM - numOfS);
		RM = MaxnumOfM = Maxnum * numOfM / 10;
		RS = MaxnumOfS = Maxnum * numOfS / 10;
		RD = MaxnumOfD = Maxnum * numOfD / 10;
		if (n <= 1000) {
			nOM = rand() % 2 + 1;
			nOS = rand() % 2 + 1;
			nOD = rand() % 2 + 1;
			nOF = rand() % 2 + 2;
		}
		else if (n < 10000) {
			nOM = rand() % ((n / 1000) + 2) + 1;
			nOS = rand() % ((n / 1000) + 2) + 1;
			nOD = rand() % ((n / 1000) + 2) + 1;
			nOF = rand() % (((n / 1000) + 8) / 3) + 2;
		}
		else {
			nOM = rand() % 10 + 1;
			nOS = rand() % 10 + 1;
			nOD = rand() % 10 + 1;
			nOF = rand() % 6 + 2;
		}
	}
	LARGE_INTEGER startcnt, endcnt, F;
	QueryPerformanceFrequency(&F);
	vector<RBP>山地, 山地2, 沙漠, 海洋;
	cout << UTG("检测") << endl;
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			if (m[i][j].map_num == 3) {
				RBP rbp = { j,i,0 };
				山地.push_back(rbp);
			}
			else if (m[i][j].map_num == 5) {
				RBP rbp = { j,i,0 };
				沙漠.push_back(rbp);
			}
			else if (m[i][j].map_num == 6) {
				RBP rbp = { j,i,0 };
				海洋.push_back(rbp);
			}
			m[i][j].map_num = 1;
		}
	}
	//山地元素生成
	cout << UTG("山地") << endl;
	for (int i = 0; i < nOM; ) {
		if (山地.size() == 0)break;
		int num = rand() % 山地.size();
		if (山地[num].num == 1)continue;
		if (m[山地[num].y][山地[num].x].map_num == 3) {
			山地.erase(山地.begin() + num);
			continue;
		}
		++i;
		vector<RBP>坐标集;
		坐标集.push_back(山地[num]);
		山地2.push_back(山地[num]);
		m[山地[num].y][山地[num].x].map_num = 3;
		山地[num].num = 1;
		int size = MaxnumOfM / nOM + rand() % (MaxnumOfM / 5) - (MaxnumOfM / 10);
		if (i == nOM && size != RM)size = RM;
		RM -= size;
		QueryPerformanceCounter(&startcnt);
		for (; size >= 0;) {
			RBP rbp;
			rbp.x = rand() % sets.returnMapmsg().MAPSIZEX;
			rbp.y = rand() % sets.returnMapmsg().MAPSIZEY;
			for (auto& r : 坐标集) {
				if ((abs(rbp.x - r.x) + abs(rbp.y - r.y)) == 1 || (abs(rbp.x - r.x) + abs(rbp.y - r.y)) == 2) {
					if (abs(rbp.x - r.x) == 2 || abs(rbp.y - r.y) == 2)continue;
					else if (m[rbp.y][rbp.x].map_num != 3) {
						坐标集.push_back(rbp);
						m[rbp.y][rbp.x].map_num = 3;
						size--;
						break;
					}
					else continue;
				}
			}
			QueryPerformanceCounter(&endcnt);
			if ((endcnt.QuadPart - startcnt.QuadPart) / F.QuadPart > 2) {
				endcnt.QuadPart = 0;
				startcnt.QuadPart = 0;
				break;
			}
		}
	}
	//海洋元素生成
	cout << UTG("海洋") << endl;
	for (int i = 0; i < nOS; ) {
		if (海洋.size() == 0)break;
		int num = rand() % 海洋.size();
		if (m[海洋[num].y][海洋[num].x].map_num == 6 || m[海洋[num].y][海洋[num].x].map_num == 3) {
			海洋.erase(海洋.begin() + num);
			continue;
		}
		++i;
		vector<RBP>坐标集;
		坐标集.push_back(海洋[num]);
		m[海洋[num].y][海洋[num].x].map_num = 6;
		海洋.erase(海洋.begin() + num);
		int Num = 0, size;
		size = MaxnumOfS / nOS + rand() % (MaxnumOfS / 5) - (MaxnumOfS / 10);
		if (i == nOS && size != RS)size = RS;
		RS -= size;
		QueryPerformanceCounter(&startcnt);
		for (; size >= 0;) {
			RBP rbp;
			rbp.x = rand() % sets.returnMapmsg().MAPSIZEX;
			rbp.y = rand() % sets.returnMapmsg().MAPSIZEY;
			for (auto& r : 坐标集) {
				if ((abs(rbp.x - r.x) + abs(rbp.y - r.y)) == 1 || (abs(rbp.x - r.x) + abs(rbp.y - r.y)) == 2) {
					if (abs(rbp.x - r.x) == 2 || abs(rbp.y - r.y) == 2)continue;
					if (m[rbp.y][rbp.x].map_num != 3 && m[rbp.y][rbp.x].map_num != 6) {
						坐标集.push_back(rbp);
						m[rbp.y][rbp.x].map_num = 6;
						size--;
						break;
					}
					else continue;
				}
			}
			QueryPerformanceCounter(&endcnt);
			if ((endcnt.QuadPart - startcnt.QuadPart) / F.QuadPart > 2) {
				endcnt.QuadPart = 0;
				startcnt.QuadPart = 0;
				break;
			}
		}
	}
	//沙漠元素生成
	cout << UTG("沙漠") << endl;
	for (int i = 0; i < nOD; ) {
		if (沙漠.size() == 0)break;
		int num = rand() % 沙漠.size();
		if (m[沙漠[num].y][沙漠[num].x].map_num == 5 || m[沙漠[num].y][沙漠[num].x].map_num == 3 ||
			m[沙漠[num].y][沙漠[num].x].map_num == 4 || m[沙漠[num].y][沙漠[num].x].map_num == 6) {
			沙漠.erase(沙漠.begin() + num);
			continue;
		}
		++i;
		vector<RBP>坐标集;
		坐标集.push_back(沙漠[num]);
		m[沙漠[num].y][沙漠[num].x].map_num = 5;
		沙漠.erase(沙漠.begin() + num);
		int size = MaxnumOfD / nOD + rand() % (MaxnumOfD / 5) - (MaxnumOfD / 10), Num = 0;
		if (i == nOD && size != RD)size = RD;
		RD -= size;
		QueryPerformanceCounter(&startcnt);
		for (; size >= 0;) {
			RBP rbp;
			rbp.x = rand() % sets.returnMapmsg().MAPSIZEX;
			rbp.y = rand() % sets.returnMapmsg().MAPSIZEY;
			int mask = 0;
			for (int i = rbp.y - 1; i < rbp.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
				if (i < 0)continue;
				for (int j = rbp.x - 1; j < rbp.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
					if (j < 0)continue;
					if (m[i][j].map_num == 6 || m[i][j].map_num == 4)mask = 1;
				}
			}
			if (mask == 1) continue;
			for (auto& r : 坐标集) {
				if ((abs(rbp.x - r.x) + abs(rbp.y - r.y)) == 1 || (abs(rbp.x - r.x) + abs(rbp.y - r.y)) == 2) {
					if (abs(rbp.x - r.x) == 2 || abs(rbp.y - r.y) == 2)continue;
					else if (m[rbp.y][rbp.x].map_num != 3 && m[rbp.y][rbp.x].map_num != 5) {
						坐标集.push_back(rbp);
						m[rbp.y][rbp.x].map_num = 5;
						size--;
						break;
					}
					else continue;
				}
			}
			QueryPerformanceCounter(&endcnt);
			if ((endcnt.QuadPart - startcnt.QuadPart) / F.QuadPart > 2) {
				endcnt.QuadPart = 0;
				startcnt.QuadPart = 0;
				break;
			}
		}
	}
	//森林元素生成
	cout << UTG("森林") << endl;
	{
		int num = 0;
		for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
			for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (m[i][j].map_num == 1)num++;
			}
		}
		num = num / 2;
		RF = num;
		vector<RBP>坐标集;
		while (1) {
			RBP rbp = {};
			rbp.x = rand() % sets.returnMapmsg().MAPSIZEX;
			rbp.y = rand() % sets.returnMapmsg().MAPSIZEY;
			if (m[rbp.y][rbp.x].map_num == 1) {
				m[rbp.y][rbp.x].map_num = 2;
				RF--;
				num--;
				坐标集.push_back(rbp);
			}
			if (坐标集.size() == nOF)break;
		}
		while (RF > num / 3) {
			QueryPerformanceCounter(&startcnt);
			RBP rbp;
			rbp.x = rand() % sets.returnMapmsg().MAPSIZEX;
			rbp.y = rand() % sets.returnMapmsg().MAPSIZEY;
			if (m[rbp.y][rbp.x].map_num != 1) continue;
			for (auto& r : 坐标集) {
				if ((abs(rbp.x - r.x) + abs(rbp.y - r.y)) == 1 || (abs(rbp.x - r.x) + abs(rbp.y - r.y)) == 2) {
					if (abs(rbp.x - r.x) == 2 || abs(rbp.y - r.y) == 2)continue;
					int a = 0;
					for (int i = rbp.y - 2; i < sets.returnMapmsg().MAPSIZEY && i <= rbp.y + 2; ++i) {
						if (i < 0)continue;
						for (int j = rbp.x - 2; j < sets.returnMapmsg().MAPSIZEX && j <= rbp.x + 2; ++j) {
							if (j < 0)continue;
							if (m[i][j].map_num == 5)a = 1;
						}
					}
					if (a == 1)continue;
					坐标集.push_back(rbp);
					m[rbp.y][rbp.x].map_num = 2;
					RF--;
					break;
				}
			}
			QueryPerformanceCounter(&endcnt);
			if ((endcnt.QuadPart - startcnt.QuadPart) / F.QuadPart > 2) {
				endcnt.QuadPart = 0;
				startcnt.QuadPart = 0;
				break;
			}
		}
		num = RF;
		for (; num >= 0;) {
			RBP rbp;
			rbp.x = rand() % sets.returnMapmsg().MAPSIZEX;
			rbp.y = rand() % sets.returnMapmsg().MAPSIZEY;
			int a = 0;
			for (int i = rbp.y - 2; i < sets.returnMapmsg().MAPSIZEY && i <= rbp.y + 2; ++i) {
				if (i < 0)continue;
				for (int j = rbp.x - 2; j < sets.returnMapmsg().MAPSIZEX && j <= rbp.x + 2; ++j) {
					if (j < 0)continue;
					if (m[i][j].map_num == 5)a = 1;
				}
			}
			if (a == 1)continue;
			if (m[rbp.y][rbp.x].map_num == 1) {
				m[rbp.y][rbp.x].map_num = 2;
				num--;
			}
		}
	}
	//给地图元素赋值
	priceOfMAP(m, true);
	//河流元素生成
	cout << UTG("河流") << endl;
	for (RBP rbp : 山地2) {
		RBP end = charge6size3(m, rbp);
		vector<RBP>way = astar_fr.AStar_Search(m, rbp, end);
		if (!way.empty()) {
			for (int i = 0; i < way.size(); ++i)
				if (m[way[i].y][way[i].x].map_num != 6 && !equalRBP(way[i], rbp))
					m[way[i].y][way[i].x].map_num = 4;
			rivers.emplace_back(way);
			m[rbp.y][rbp.x].mapmsg.R_Mountain = true;
		}
	}
	priceOfMAP(m);
	cout << UTG("细节") << endl;
	setMapmsg(m, rivers);
	cout << UTG("完成") << endl;
}

void MAP_PROCESSOE::getMapKind(vector<vector<MAP>>& m) {
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			if (m[i][j].map_num == 1)sets.setMapKind_O(0);
			else if (m[i][j].map_num == 2)sets.setMapKind_O(1);
			else if (m[i][j].map_num == 3)sets.setMapKind_O(2);
			else if (m[i][j].map_num == 4)sets.setMapKind_O(3);
			else if (m[i][j].map_num == 5)sets.setMapKind_O(4);
			else if (m[i][j].map_num == 6)sets.setMapKind_O(5);
		}
	}
}
void MAP_PROCESSOE::CusCreateMap(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers, int num) {
	if (sets.returnGamemsg().mode_CreateMap == 1) {
		getSrandSeed();
		srand(sets.returnGamemsg().seed);
	}
	else if (sets.returnGamemsg().mode_CreateMap == 2) {
		srand(sets.returnGamemsg().seed);
	}
	if (num == 0) {
		CreateMap(m, 0);
		G_M(m, rivers);
	}
	else if (num > 0) {
		AllMapKindOne = true;
		CreateMap(m, num);
		priceOfMAP(m);
	}
	getMapKind(m);
	srand((unsigned int)time(NULL));
}

void MAP_PROCESSOE::SetMapPrice(vector<vector<MAP>>& m) { priceOfMAP(m); }
void MAP_PROCESSOE::setMapmsg(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers) {
	//沙漠包围的山地修改为沙丘
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			if (m[i][j].map_num == 3) {
				int num = 0;
				for (int k = i - 1; k <= i + 1 && k < sets.returnMapmsg().MAPSIZEY; ++k) {
					if (k < 0)continue;
					for (int l = j - 1; l <= j + 1 && l < sets.returnMapmsg().MAPSIZEX; ++l) {
						if (l < 0)continue;
						if (equalRBP({ i,j,0 }, { k,l,0 }))continue;
						if (m[k][l].map_num == 5)num++;
					}
				}
				if (num >= 5)m[i][j].mapmsg.D_Mountain = true;
			}
		}
	}
	//设置地图区块角的圆润
	int arr[4] = { 0,2,3,1 };
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			vector<RBP>rbps = {};
			RBP rbp = { j - 1,i - 1,1 };
			bool b = true;
			while (!equalRBP({ j - 1,i - 1,0 }, { rbp.x,rbp.y,0 }) || b) {
				if (rbp.x >= sets.returnMapmsg().MAPSIZEX || rbp.y >= sets.returnMapmsg().MAPSIZEY || rbp.x < 0 || rbp.y < 0) {
					RBP rbpt = rbp;
					rbpt.num = -1;
					rbps.emplace_back(rbpt);
				}
				else rbps.emplace_back(rbp);
				if (b)b = !b;
				if (rbp.num == 1) {
					rbp.x++;
					if (rbp.x == j + 1)rbp.num = 2;
				}
				else if (rbp.num == 2) {
					rbp.y++;
					if (rbp.y == i + 1)rbp.num = 3;
				}
				else if (rbp.num == 3) {
					rbp.x--;
					if (rbp.x == j - 1)rbp.num = 4;
				}
				else if (rbp.num == 4) {
					rbp.y--;
					if (rbp.y == i - 1)rbp.num = 1;
				}
			}
			rbps.insert(rbps.begin(), rbps[rbps.size() - 1]);
			for (int n = 0; n < rbps.size(); ++n) {
				if (n % 2 == 1) {
					if (rbps[n].num == -1)continue;
					if (returnBlock(m[i][j]) != returnBlock(m[rbps[n].y][rbps[n].x]) && returnBlock(m[rbps[n].y][rbps[n].x]) != 0 &&
						returnBlock(m[rbps[n].y][rbps[n].x]) == returnBlock(m[rbps[n - 1].y][rbps[n - 1].x]) &&
						returnBlock(m[rbps[n].y][rbps[n].x]) == returnBlock(m[rbps[n + 1].y][rbps[n + 1].x])) {
						if (returnBlock(m[i][j]) == 6) {
							if (m[rbps[n].y][rbps[n].x].map_num != 4) {
								if (returnBlock(m[rbps[n].y][rbps[n].x]) == 5) m[i][j].mapmsg.emcp[n / 2] = arr[n / 2] + 4;
								else if (returnBlock(m[rbps[n].y][rbps[n].x]) == 1) m[i][j].mapmsg.emcp[n / 2] = arr[n / 2];
							}
							else {
								bool br = false;
								for (int k = 0; k < rivers.size(); ++k) {
									if (!rivers[k].empty() && (equalRBP(rivers[k][0], { j,i,0 }) || equalRBP(rivers[k][rivers[k].size() - 1], { j,i,0 }))) {
										br = true;
										break;
									}
								}
								if (!br) {
									if (returnBlock(m[rbps[n].y][rbps[n].x]) == 5) m[i][j].mapmsg.emcp[n / 2] = arr[n / 2] + 4;
									else if (returnBlock(m[rbps[n].y][rbps[n].x]) == 1) m[i][j].mapmsg.emcp[n / 2] = arr[n / 2];
								}
							}
						}
						else if (returnBlock(m[i][j]) == 5) {
							if (returnBlock(m[rbps[n].y][rbps[n].x]) == 6) m[i][j].mapmsg.emcp[n / 2] = arr[n / 2] + 8;
							else if (returnBlock(m[rbps[n].y][rbps[n].x]) == 1) m[i][j].mapmsg.emcp[n / 2] = arr[n / 2];
						}
						else if (returnBlock(m[i][j]) == 1) {
							if (returnBlock(m[rbps[n].y][rbps[n].x]) == 5) m[i][j].mapmsg.emcp[n / 2] = arr[n / 2] + 4;
							else if (returnBlock(m[rbps[n].y][rbps[n].x]) == 6) m[i][j].mapmsg.emcp[n / 2] = arr[n / 2] + 8;
						}
					}
				}
			}
			if (i < sets.returnMapmsg().MAPSIZEY - 1 && j < sets.returnMapmsg().MAPSIZEX - 1) {
				if (returnBlock(m[i][j]) == returnBlock(m[i + 1][j + 1]) && returnBlock(m[i][j]) && returnBlock(m[i][j]) != returnBlock(m[i][j + 1]) && returnBlock(m[i][j]) != returnBlock(m[i + 1][j])) {
					if (returnBlock(m[i][j]) == 1) {
						m[i + 1][j].mapmsg.emcp[1] = arr[1];
						m[i][j + 1].mapmsg.emcp[3] = arr[3];
					}
					else if (returnBlock(m[i][j]) == 5 && returnBlock(m[i + 1][j]) != 1) {
						m[i + 1][j].mapmsg.emcp[1] = arr[1] + 4;
						m[i][j + 1].mapmsg.emcp[3] = arr[3] + 4;
					}
				}
				if (returnBlock(m[i + 1][j]) == returnBlock(m[i][j + 1]) && returnBlock(m[i + 1][j]) && returnBlock(m[i + 1][j]) != returnBlock(m[i][j]) && returnBlock(m[i + 1][j]) != returnBlock(m[i + 1][j + 1])) {
					if (returnBlock(m[i + 1][j]) == 1) {
						m[i][j].mapmsg.emcp[2] = arr[2];
						m[i + 1][j + 1].mapmsg.emcp[0] = arr[0];
					}
					else if (returnBlock(m[i + 1][j]) == 5 && returnBlock(m[i][j]) != 1) {
						m[i][j].mapmsg.emcp[2] = arr[2] + 4;
						m[i + 1][j + 1].mapmsg.emcp[0] = arr[0] + 4;
					}
				}
				if (returnBlock(m[i][j]) == returnBlock(m[i + 1][j + 1]) && returnBlock(m[i][j]) && returnBlock(m[i][j]) != returnBlock(m[i][j + 1]) && returnBlock(m[i][j + 1]) != returnBlock(m[i + 1][j])) {
					if (returnBlock(m[i][j]) == 6) {
						if (returnBlock(m[i + 1][j]) != 6 && returnBlock(m[i][j + 1]) != 6) {
							m[i][j].mapmsg.emcp[2] = arr[2];
							m[i + 1][j + 1].mapmsg.emcp[0] = arr[0];
							if (returnBlock(m[i][j + 1]) == 1)m[i + 1][j].mapmsg.emcp[1] = arr[1];
							else if (returnBlock(m[i + 1][j]) == 1)m[i][j + 1].mapmsg.emcp[3] = arr[3];
						}
					}
					else if (returnBlock(m[i][j]) == 5) {
						if (returnBlock(m[i + 1][j]) != 5 && returnBlock(m[i][j + 1]) != 5) {
							m[i][j].mapmsg.emcp[2] = arr[2];
							m[i + 1][j + 1].mapmsg.emcp[0] = arr[0];
							if (returnBlock(m[i][j + 1]) == 1)m[i + 1][j].mapmsg.emcp[1] = arr[1];
							else if (returnBlock(m[i + 1][j]) == 1)m[i][j + 1].mapmsg.emcp[3] = arr[3];
						}
					}
				}
				if (returnBlock(m[i + 1][j]) == returnBlock(m[i][j + 1]) && returnBlock(m[i + 1][j]) && returnBlock(m[i][j]) != returnBlock(m[i][j + 1]) && returnBlock(m[i][j]) != returnBlock(m[i + 1][j + 1])) {
					if (returnBlock(m[i + 1][j]) == 6) {
						if (returnBlock(m[i][j]) != 6 && returnBlock(m[i + 1][j + 1]) != 6) {
							m[i + 1][j].mapmsg.emcp[1] = arr[1];
							m[i][j + 1].mapmsg.emcp[3] = arr[3];
							if (returnBlock(m[i][j]) == 1)m[i + 1][j + 1].mapmsg.emcp[0] = arr[0];
							else if (returnBlock(m[i + 1][j + 1]) == 1)m[i][j].mapmsg.emcp[2] = arr[2];
						}
					}
					else if (returnBlock(m[i + 1][j]) == 5) {
						if (returnBlock(m[i][j]) != 5 && returnBlock(m[i + 1][j + 1]) != 5) {
							m[i + 1][j].mapmsg.emcp[1] = arr[1];
							m[i][j + 1].mapmsg.emcp[3] = arr[3];
							if (returnBlock(m[i][j]) == 1)m[i + 1][j + 1].mapmsg.emcp[0] = arr[0];
							else if (returnBlock(m[i + 1][j + 1]) == 1)m[i][j].mapmsg.emcp[2] = arr[2];
						}
					}
				}
			}
			for (int n = 0; n < 4; ++n) if (m[i][j].mapmsg.emcp[n] > -1 && !m[i][j].mapmsg.emcped) m[i][j].mapmsg.emcped = true;
		}
	}
	//设置河流交汇点
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			if (m[i][j].map_num == 4) {
				int num = 0;
				for (int k = i - 1; k <= i + 1 && k < sets.returnMapmsg().MAPSIZEY; ++k) {
					if (k < 0)continue;
					for (int l = j - 1; l <= j + 1 && l < sets.returnMapmsg().MAPSIZEX; ++l) {
						if (l < 0)continue;
						if (equalRBP({ l,k,0 }, { j,i,0 }))continue;
						if (m[k][l].map_num == 4)num++;
					}
				}
				if (num >= 3)m[i][j].mapmsg.riversIpoint = true;
			}
		}
	}
	//预设河流绘制图片
	{
		vector<RBP>Ipoint = {};
		for (int i = 0; i < rivers.size(); ++i) {
			for (int j = 0; j < rivers[i].size(); ++j) {
				if ((j == rivers[i].size() - 1 || j == 0)) {
					if (m[rivers[i][j].y][rivers[i][j].x].map_num == 3) {
						if (m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind == 0) {
							int linex = 0, liney = 0;
							if (j == rivers[i].size() - 1) {
								linex = rivers[i][j].x - rivers[i][j - 1].x;
								liney = rivers[i][j].y - rivers[i][j - 1].y;
								if (linex == 1 && liney == 1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 1;
								else if (linex == 0 && liney == 1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 2;
								else if (linex == -1 && liney == 1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 3;
								else if (linex == -1 && liney == 0)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 4;
								else if (linex == -1 && liney == -1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 5;
								else if (linex == 0 && liney == -1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 6;
								else if (linex == 1 && liney == -1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 7;
								else if (linex == 1 && liney == 0)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 8;
							}
							else {
								linex = rivers[i][j].x - rivers[i][j + 1].x;
								liney = rivers[i][j].y - rivers[i][j + 1].y;
								if (linex == 1 && liney == 1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 1;
								else if (linex == 0 && liney == 1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 2;
								else if (linex == -1 && liney == 1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 3;
								else if (linex == -1 && liney == 0)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 4;
								else if (linex == -1 && liney == -1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 5;
								else if (linex == 0 && liney == -1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 6;
								else if (linex == 1 && liney == -1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 7;
								else if (linex == 1 && liney == 0)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 8;
							}
						}
					}
					else if (m[rivers[i][j].y][rivers[i][j].x].map_num != 6) {
						if (m[rivers[i][j].y][rivers[i][j].x].map_num != 6) {
							m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(13);
							if (rivers[i].size() == 1)continue;
							int linex = 0, liney = 0;
							if (j == rivers[i].size() - 1) {
								linex = rivers[i][j].x - rivers[i][j - 1].x;
								liney = rivers[i][j].y - rivers[i][j - 1].y;
							}
							else {
								linex = rivers[i][j].x - rivers[i][j + 1].x;
								liney = rivers[i][j].y - rivers[i][j + 1].y;
							}
							if (linex > 0) {
								if (liney > 0) {//左上
									m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(5);
									if (m[rivers[i][j].y - 1][rivers[i][j].x].map_num != 6) m[rivers[i][j].y - 1][rivers[i][j].x].mapmsg.riverps.emplace_back(10);
									if (m[rivers[i][j].y][rivers[i][j].x - 1].map_num != 6) m[rivers[i][j].y][rivers[i][j].x - 1].mapmsg.riverps.emplace_back(11);
								}
								else if (liney < 0) {//左下
									m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(6);
									if (m[rivers[i][j].y + 1][rivers[i][j].x].map_num != 6) m[rivers[i][j].y + 1][rivers[i][j].x].mapmsg.riverps.emplace_back(9);
									if (m[rivers[i][j].y][rivers[i][j].x - 1].map_num != 6) m[rivers[i][j].y][rivers[i][j].x - 1].mapmsg.riverps.emplace_back(12);
								}
								else {//左
									m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(2);
								}
							}
							else if (linex < 0) {
								if (liney > 0) {//右上
									m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(7);
									if (m[rivers[i][j].y][rivers[i][j].x + 1].map_num != 6) m[rivers[i][j].y][rivers[i][j].x + 1].mapmsg.riverps.emplace_back(9);
									if (m[rivers[i][j].y - 1][rivers[i][j].x].map_num != 6) m[rivers[i][j].y - 1][rivers[i][j].x].mapmsg.riverps.emplace_back(12);
								}
								else if (liney < 0) {//右下
									m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(8);
									if (m[rivers[i][j].y][rivers[i][j].x + 1].map_num != 6) m[rivers[i][j].y][rivers[i][j].x + 1].mapmsg.riverps.emplace_back(10);
									if (m[rivers[i][j].y + 1][rivers[i][j].x].map_num != 6) m[rivers[i][j].y + 1][rivers[i][j].x].mapmsg.riverps.emplace_back(11);
								}
								else {//右
									m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(4);
								}
							}
							else {
								if (liney > 0) {//上
									m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(1);
								}
								else if (liney < 0) {//下
									m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(3);
								}
							}
						}
					}
				}
				else if (m[rivers[i][j].y][rivers[i][j].x].map_num == 4) {
					if (m[rivers[i][j].y][rivers[i][j].x].mapmsg.riversIpoint) {
						bool br = false;
						if (!Ipoint.empty()) {
							for (RBP rbp : Ipoint) {
								if (equalRBP(rbp, rivers[i][j])) {
									br = true;
									break;
								}
							}
						}
						if (!br) {
							m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(0);
							Ipoint.emplace_back(rivers[i][j]);
						}
					}
					else m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(0);
					int linex = 0, liney = 0;
					int num = 0;
					while (num < 2) {
						if (num == 0 /*&& j != 0*/) {
							linex = rivers[i][j].x - rivers[i][j - 1].x;
							liney = rivers[i][j].y - rivers[i][j - 1].y;
						}
						else if (num == 1 /*&& j != rivers[i].size() - 1*/) {
							linex = rivers[i][j].x - rivers[i][j + 1].x;
							liney = rivers[i][j].y - rivers[i][j + 1].y;
						}
						if (linex > 0) {
							if (liney > 0) {//左上
								m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(5);
								if (m[rivers[i][j].y - 1][rivers[i][j].x].map_num != 6) m[rivers[i][j].y - 1][rivers[i][j].x].mapmsg.riverps.emplace_back(10);
								if (m[rivers[i][j].y][rivers[i][j].x - 1].map_num != 6) m[rivers[i][j].y][rivers[i][j].x - 1].mapmsg.riverps.emplace_back(11);
							}
							else if (liney < 0) {//左下
								m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(6);
								if (m[rivers[i][j].y + 1][rivers[i][j].x].map_num != 6) m[rivers[i][j].y + 1][rivers[i][j].x].mapmsg.riverps.emplace_back(9);
								if (m[rivers[i][j].y][rivers[i][j].x - 1].map_num != 6) m[rivers[i][j].y][rivers[i][j].x - 1].mapmsg.riverps.emplace_back(12);
							}
							else {//左
								m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(2);
							}
						}
						else if (linex < 0) {
							if (liney > 0) {//右上
								m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(7);
								if (m[rivers[i][j].y][rivers[i][j].x + 1].map_num != 6) m[rivers[i][j].y][rivers[i][j].x + 1].mapmsg.riverps.emplace_back(9);
								if (m[rivers[i][j].y - 1][rivers[i][j].x].map_num != 6) m[rivers[i][j].y - 1][rivers[i][j].x].mapmsg.riverps.emplace_back(12);
							}
							else if (liney < 0) {//右下
								m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(8);
								if (m[rivers[i][j].y][rivers[i][j].x + 1].map_num != 6) m[rivers[i][j].y][rivers[i][j].x + 1].mapmsg.riverps.emplace_back(10);
								if (m[rivers[i][j].y + 1][rivers[i][j].x].map_num != 6) m[rivers[i][j].y + 1][rivers[i][j].x].mapmsg.riverps.emplace_back(11);
							}
							else {//右
								m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(4);
							}
						}
						else {
							if (liney > 0) {//上
								m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(1);
							}
							else if (liney < 0) {//下
								m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(3);
							}
						}
						num++;
					}
				}
			}
		}
		for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
			for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (!m[i][j].mapmsg.riverps.empty())m[i][j].mapmsg.printriver = true;
			}
		}
	}
}

void MAP_PROCESSOE::setMapemcp(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers) {
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			m[i][j].mapmsg.emcped = false;
			for (int n = 0; n < 4; ++n)m[i][j].mapmsg.emcp[i] = -1;
		}
	}
	int arr[4] = { 0,2,3,1 };
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			vector<RBP>rbps = {};
			RBP rbp = { j - 1,i - 1,1 };
			bool b = true;
			while (!equalRBP({ j - 1,i - 1,0 }, { rbp.x,rbp.y,0 }) || b) {
				if (rbp.x >= sets.returnMapmsg().MAPSIZEX || rbp.y >= sets.returnMapmsg().MAPSIZEY || rbp.x < 0 || rbp.y < 0) {
					RBP rbpt = rbp;
					rbpt.num = -1;
					rbps.emplace_back(rbpt);
				}
				else rbps.emplace_back(rbp);
				if (b)b = !b;
				if (rbp.num == 1) {
					rbp.x++;
					if (rbp.x == j + 1)rbp.num = 2;
				}
				else if (rbp.num == 2) {
					rbp.y++;
					if (rbp.y == i + 1)rbp.num = 3;
				}
				else if (rbp.num == 3) {
					rbp.x--;
					if (rbp.x == j - 1)rbp.num = 4;
				}
				else if (rbp.num == 4) {
					rbp.y--;
					if (rbp.y == i - 1)rbp.num = 1;
				}
			}
			rbps.insert(rbps.begin(), rbps[rbps.size() - 1]);
			for (int n = 0; n < rbps.size(); ++n) {
				if (n % 2 == 1) {
					if (rbps[n].num == -1)continue;
					if (returnBlock(m[i][j]) != returnBlock(m[rbps[n].y][rbps[n].x]) && returnBlock(m[rbps[n].y][rbps[n].x]) != 0 &&
						returnBlock(m[rbps[n].y][rbps[n].x]) == returnBlock(m[rbps[n - 1].y][rbps[n - 1].x]) &&
						returnBlock(m[rbps[n].y][rbps[n].x]) == returnBlock(m[rbps[n + 1].y][rbps[n + 1].x])) {
						if (returnBlock(m[i][j]) == 6) {
							if (m[rbps[n].y][rbps[n].x].map_num != 4) {
								if (returnBlock(m[rbps[n].y][rbps[n].x]) == 5) m[i][j].mapmsg.emcp[n / 2] = arr[n / 2] + 4;
								else if (returnBlock(m[rbps[n].y][rbps[n].x]) == 1) m[i][j].mapmsg.emcp[n / 2] = arr[n / 2];
							}
							else {
								bool br = false;
								for (int k = 0; k < rivers.size(); ++k) {
									if (!rivers[k].empty() && (equalRBP(rivers[k][0], { j,i,0 }) || equalRBP(rivers[k][rivers[k].size() - 1], { j,i,0 }))) {
										br = true;
										break;
									}
								}
								if (!br) {
									if (returnBlock(m[rbps[n].y][rbps[n].x]) == 5) m[i][j].mapmsg.emcp[n / 2] = arr[n / 2] + 4;
									else if (returnBlock(m[rbps[n].y][rbps[n].x]) == 1) m[i][j].mapmsg.emcp[n / 2] = arr[n / 2];
								}
							}
						}
						else if (returnBlock(m[i][j]) == 5) {
							if (returnBlock(m[rbps[n].y][rbps[n].x]) == 6) m[i][j].mapmsg.emcp[n / 2] = arr[n / 2] + 8;
							else if (returnBlock(m[rbps[n].y][rbps[n].x]) == 1) m[i][j].mapmsg.emcp[n / 2] = arr[n / 2];
						}
						else if (returnBlock(m[i][j]) == 1) {
							if (returnBlock(m[rbps[n].y][rbps[n].x]) == 5) m[i][j].mapmsg.emcp[n / 2] = arr[n / 2] + 4;
							else if (returnBlock(m[rbps[n].y][rbps[n].x]) == 6) m[i][j].mapmsg.emcp[n / 2] = arr[n / 2] + 8;
						}
					}
				}
			}
			if (i < sets.returnMapmsg().MAPSIZEY - 1 && j < sets.returnMapmsg().MAPSIZEX - 1) {
				if (returnBlock(m[i][j]) == returnBlock(m[i + 1][j + 1]) && returnBlock(m[i][j]) && returnBlock(m[i][j]) != returnBlock(m[i][j + 1]) && returnBlock(m[i][j]) != returnBlock(m[i + 1][j])) {
					if (returnBlock(m[i][j]) == 1) {
						m[i + 1][j].mapmsg.emcp[1] = arr[1];
						m[i][j + 1].mapmsg.emcp[3] = arr[3];
					}
					else if (returnBlock(m[i][j]) == 5 && returnBlock(m[i + 1][j]) != 1) {
						m[i + 1][j].mapmsg.emcp[1] = arr[1] + 4;
						m[i][j + 1].mapmsg.emcp[3] = arr[3] + 4;
					}
				}
				if (returnBlock(m[i + 1][j]) == returnBlock(m[i][j + 1]) && returnBlock(m[i + 1][j]) && returnBlock(m[i + 1][j]) != returnBlock(m[i][j]) && returnBlock(m[i + 1][j]) != returnBlock(m[i + 1][j + 1])) {
					if (returnBlock(m[i + 1][j]) == 1) {
						m[i][j].mapmsg.emcp[2] = arr[2];
						m[i + 1][j + 1].mapmsg.emcp[0] = arr[0];
					}
					else if (returnBlock(m[i + 1][j]) == 5 && returnBlock(m[i][j]) != 1) {
						m[i][j].mapmsg.emcp[2] = arr[2] + 4;
						m[i + 1][j + 1].mapmsg.emcp[0] = arr[0] + 4;
					}
				}
				if (returnBlock(m[i][j]) == returnBlock(m[i + 1][j + 1]) && returnBlock(m[i][j]) && returnBlock(m[i][j]) != returnBlock(m[i][j + 1]) && returnBlock(m[i][j + 1]) != returnBlock(m[i + 1][j])) {
					if (returnBlock(m[i][j]) == 6) {
						if (returnBlock(m[i + 1][j]) != 6 && returnBlock(m[i][j + 1]) != 6) {
							m[i][j].mapmsg.emcp[2] = arr[2];
							m[i + 1][j + 1].mapmsg.emcp[0] = arr[0];
							if (returnBlock(m[i][j + 1]) == 1)m[i + 1][j].mapmsg.emcp[1] = arr[1];
							else if (returnBlock(m[i + 1][j]) == 1)m[i][j + 1].mapmsg.emcp[3] = arr[3];
						}
					}
					else if (returnBlock(m[i][j]) == 5) {
						if (returnBlock(m[i + 1][j]) != 5 && returnBlock(m[i][j + 1]) != 5) {
							m[i][j].mapmsg.emcp[2] = arr[2];
							m[i + 1][j + 1].mapmsg.emcp[0] = arr[0];
							if (returnBlock(m[i][j + 1]) == 1)m[i + 1][j].mapmsg.emcp[1] = arr[1];
							else if (returnBlock(m[i + 1][j]) == 1)m[i][j + 1].mapmsg.emcp[3] = arr[3];
						}
					}
				}
				if (returnBlock(m[i + 1][j]) == returnBlock(m[i][j + 1]) && returnBlock(m[i + 1][j]) && returnBlock(m[i][j]) != returnBlock(m[i][j + 1]) && returnBlock(m[i][j]) != returnBlock(m[i + 1][j + 1])) {
					if (returnBlock(m[i + 1][j]) == 6) {
						if (returnBlock(m[i][j]) != 6 && returnBlock(m[i + 1][j + 1]) != 6) {
							m[i + 1][j].mapmsg.emcp[1] = arr[1];
							m[i][j + 1].mapmsg.emcp[3] = arr[3];
							if (returnBlock(m[i][j]) == 1)m[i + 1][j + 1].mapmsg.emcp[0] = arr[0];
							else if (returnBlock(m[i + 1][j + 1]) == 1)m[i][j].mapmsg.emcp[2] = arr[2];
						}
					}
					else if (returnBlock(m[i + 1][j]) == 5) {
						if (returnBlock(m[i][j]) != 5 && returnBlock(m[i + 1][j + 1]) != 5) {
							m[i + 1][j].mapmsg.emcp[1] = arr[1];
							m[i][j + 1].mapmsg.emcp[3] = arr[3];
							if (returnBlock(m[i][j]) == 1)m[i + 1][j + 1].mapmsg.emcp[0] = arr[0];
							else if (returnBlock(m[i + 1][j + 1]) == 1)m[i][j].mapmsg.emcp[2] = arr[2];
						}
					}
				}
			}
			for (int n = 0; n < 4; ++n) if (m[i][j].mapmsg.emcp[n] > -1 && !m[i][j].mapmsg.emcped) m[i][j].mapmsg.emcped = true;
		}
	}
}
void MAP_PROCESSOE::setOnceMapemcp(vector<vector<MAP>>& m, RBP crbp, vector<vector<RBP>>& rivers) {
	MAPLOCK_UNIQUE;
	m[crbp.y][crbp.x].mapmsg.emcped = false;
	for (int n = 0; n < 4; ++n)m[crbp.y][crbp.x].mapmsg.emcp[n] = -1;
	MAPUNLOCK;
	int arr[4] = { 0,2,3,1 };
	{
		vector<RBP>rbps = {};
		RBP rbp = { crbp.x - 1,crbp.y - 1,1 };
		bool b = true;
		while (!equalRBP({ crbp.x - 1,crbp.y - 1,0 }, { rbp.x,rbp.y,0 }) || b) {
			if (rbp.x >= sets.returnMapmsg().MAPSIZEX || rbp.y >= sets.returnMapmsg().MAPSIZEY || rbp.x < 0 || rbp.y < 0) {
				RBP rbpt = rbp;
				rbpt.num = -1;
				rbps.emplace_back(rbpt);
			}
			else rbps.emplace_back(rbp);
			if (b)b = !b;
			if (rbp.num == 1) {
				rbp.x++;
				if (rbp.x == crbp.x + 1)rbp.num = 2;
			}
			else if (rbp.num == 2) {
				rbp.y++;
				if (rbp.y == crbp.y + 1)rbp.num = 3;
			}
			else if (rbp.num == 3) {
				rbp.x--;
				if (rbp.x == crbp.x - 1)rbp.num = 4;
			}
			else if (rbp.num == 4) {
				rbp.y--;
				if (rbp.y == crbp.y - 1)rbp.num = 1;
			}
		}
		rbps.insert(rbps.begin(), rbps[rbps.size() - 1]);
		for (int n = 0; n < rbps.size(); ++n) {
			if (n % 2 == 1) {
				if (rbps[n].num == -1)continue;
				MAPLOCK_GUARD;
				if (returnBlock(m[crbp.y][crbp.x]) != returnBlock(m[rbps[n].y][rbps[n].x]) && returnBlock(m[crbp.y][crbp.x]) != 0 &&
					returnBlock(m[rbps[n].y][rbps[n].x]) == returnBlock(m[rbps[n - 1].y][rbps[n - 1].x]) &&
					returnBlock(m[rbps[n].y][rbps[n].x]) == returnBlock(m[rbps[n + 1].y][rbps[n + 1].x])) {
					if (returnBlock(m[crbp.y][crbp.x]) == 6) {
						if (m[rbps[n].y][rbps[n].x].map_num != 4) {
							if (returnBlock(m[rbps[n].y][rbps[n].x]) == 5) m[crbp.y][crbp.x].mapmsg.emcp[n / 2] = arr[n / 2] + 4;
							else if (returnBlock(m[rbps[n].y][rbps[n].x]) == 1) m[crbp.y][crbp.x].mapmsg.emcp[n / 2] = arr[n / 2];
						}
						else {
							bool br = false;
							for (int k = 0; k < rivers.size(); ++k) {
								if (!rivers[k].empty() && (equalRBP(rivers[k][0], { crbp.x,crbp.y,0 }) || equalRBP(rivers[k][rivers[k].size() - 1], { crbp.x,crbp.y,0 }))) {
									br = true;
									break;
								}
							}
							if (!br) {
								if (returnBlock(m[rbps[n].y][rbps[n].x]) == 5) m[crbp.y][crbp.x].mapmsg.emcp[n / 2] = arr[n / 2] + 4;
								else if (returnBlock(m[rbps[n].y][rbps[n].x]) == 1) m[crbp.y][crbp.x].mapmsg.emcp[n / 2] = arr[n / 2];
							}
						}
					}
					else if (returnBlock(m[crbp.y][crbp.x]) == 5) {
						if (returnBlock(m[rbps[n].y][rbps[n].x]) == 6) m[crbp.y][crbp.x].mapmsg.emcp[n / 2] = arr[n / 2] + 8;
						else if (returnBlock(m[rbps[n].y][rbps[n].x]) == 1) m[crbp.y][crbp.x].mapmsg.emcp[n / 2] = arr[n / 2];
					}
					else if (returnBlock(m[crbp.y][crbp.x]) == 1) {
						if (returnBlock(m[rbps[n].y][rbps[n].x]) == 5) m[crbp.y][crbp.x].mapmsg.emcp[n / 2] = arr[n / 2] + 4;
						else if (returnBlock(m[rbps[n].y][rbps[n].x]) == 6) m[crbp.y][crbp.x].mapmsg.emcp[n / 2] = arr[n / 2] + 8;
					}
				}
			}
		}
		rbps.clear();
		rbps = { {crbp.x - 1,crbp.y - 1,0},{crbp.x,crbp.y - 1,0},{crbp.x - 1,crbp.y,0},{crbp.x,crbp.y,0} };
		for (RBP rbp : rbps) {
			if (rbp.x < 0 || rbp.y < 0 || rbp.x >= sets.returnMapmsg().MAPSIZEX || rbp.y >= sets.returnMapmsg().MAPSIZEY)continue;
			MAPLOCK_GUARD;
			if (returnBlock(m[rbp.y][rbp.x]) == returnBlock(m[rbp.y + 1][rbp.x + 1]) && returnBlock(m[rbp.y][rbp.x]) && returnBlock(m[rbp.y][rbp.x]) != returnBlock(m[rbp.y][rbp.x + 1]) && returnBlock(m[rbp.y][rbp.x]) != returnBlock(m[rbp.y + 1][rbp.x])) {
				if (returnBlock(m[rbp.y][rbp.x]) == 1) {
					m[rbp.y + 1][rbp.x].mapmsg.emcp[1] = arr[1];
					m[rbp.y][rbp.x + 1].mapmsg.emcp[3] = arr[3];
				}
				else if (returnBlock(m[rbp.y][rbp.x]) == 5 && returnBlock(m[rbp.y + 1][rbp.x]) != 1) {
					m[rbp.y + 1][rbp.x].mapmsg.emcp[1] = arr[1] + 4;
					m[rbp.y][rbp.x + 1].mapmsg.emcp[3] = arr[3] + 4;
				}
			}
			if (returnBlock(m[rbp.y + 1][rbp.x]) == returnBlock(m[rbp.y][rbp.x + 1]) && returnBlock(m[rbp.y + 1][rbp.x]) && returnBlock(m[rbp.y + 1][rbp.x]) != returnBlock(m[rbp.y][rbp.x]) && returnBlock(m[rbp.y + 1][rbp.x]) != returnBlock(m[rbp.y + 1][rbp.x + 1])) {
				if (returnBlock(m[rbp.y + 1][rbp.x]) == 1) {
					m[rbp.y][rbp.x].mapmsg.emcp[2] = arr[2];
					m[rbp.y + 1][rbp.x + 1].mapmsg.emcp[0] = arr[0];
				}
				else if (returnBlock(m[rbp.y + 1][rbp.x]) == 5 && returnBlock(m[rbp.y][rbp.x]) != 1) {
					m[rbp.y][rbp.x].mapmsg.emcp[2] = arr[2] + 4;
					m[rbp.y + 1][rbp.x + 1].mapmsg.emcp[0] = arr[0] + 4;
				}
			}
			if (returnBlock(m[rbp.y][rbp.x]) == returnBlock(m[rbp.y + 1][rbp.x + 1]) && returnBlock(m[rbp.y][rbp.x]) && returnBlock(m[rbp.y][rbp.x]) != returnBlock(m[rbp.y][rbp.x + 1]) && returnBlock(m[rbp.y][rbp.x + 1]) != returnBlock(m[rbp.y + 1][rbp.x])) {
				if (returnBlock(m[rbp.y][rbp.x]) == 6) {
					if (returnBlock(m[rbp.y + 1][rbp.x]) != 6 && returnBlock(m[rbp.y][rbp.x + 1]) != 6) {
						m[rbp.y][rbp.x].mapmsg.emcp[2] = arr[2];
						m[rbp.y + 1][rbp.x + 1].mapmsg.emcp[0] = arr[0];
						if (returnBlock(m[rbp.y][rbp.x + 1]) == 1)m[rbp.y + 1][rbp.x].mapmsg.emcp[1] = arr[1];
						else if (returnBlock(m[rbp.y + 1][rbp.x]) == 1)m[rbp.y][rbp.x + 1].mapmsg.emcp[3] = arr[3];
					}
				}
				else if (returnBlock(m[rbp.y][rbp.x]) == 5) {
					if (returnBlock(m[rbp.y + 1][rbp.x]) != 5 && returnBlock(m[rbp.y][rbp.x + 1]) != 5) {
						m[rbp.y][rbp.x].mapmsg.emcp[2] = arr[2];
						m[rbp.y + 1][rbp.x + 1].mapmsg.emcp[0] = arr[0];
						if (returnBlock(m[rbp.y][rbp.x + 1]) == 1)m[rbp.y + 1][rbp.x].mapmsg.emcp[1] = arr[1];
						else if (returnBlock(m[rbp.y + 1][rbp.x]) == 1)m[rbp.y][rbp.x + 1].mapmsg.emcp[3] = arr[3];
					}
				}
			}
			if (returnBlock(m[rbp.y + 1][rbp.x]) == returnBlock(m[rbp.y][rbp.x + 1]) && returnBlock(m[rbp.y + 1][rbp.x]) && returnBlock(m[rbp.y][rbp.x]) != returnBlock(m[rbp.y][rbp.x + 1]) && returnBlock(m[rbp.y][rbp.x]) != returnBlock(m[rbp.y + 1][rbp.x + 1])) {
				if (returnBlock(m[rbp.y + 1][rbp.x]) == 6) {
					if (returnBlock(m[rbp.y][rbp.x]) != 6 && returnBlock(m[rbp.y + 1][rbp.x + 1]) != 6) {
						m[rbp.y + 1][rbp.x].mapmsg.emcp[1] = arr[1];
						m[rbp.y][rbp.x + 1].mapmsg.emcp[3] = arr[3];
						if (returnBlock(m[rbp.y][rbp.x]) == 1)m[rbp.y + 1][rbp.x + 1].mapmsg.emcp[0] = arr[0];
						else if (returnBlock(m[rbp.y + 1][rbp.x + 1]) == 1)m[rbp.y][rbp.x].mapmsg.emcp[2] = arr[2];
					}
				}
				else if (returnBlock(m[rbp.y + 1][rbp.x]) == 5) {
					if (returnBlock(m[rbp.y][rbp.x]) != 5 && returnBlock(m[rbp.y + 1][rbp.x + 1]) != 5) {
						m[rbp.y + 1][rbp.x].mapmsg.emcp[1] = arr[1];
						m[rbp.y][rbp.x + 1].mapmsg.emcp[3] = arr[3];
						if (returnBlock(m[rbp.y][rbp.x]) == 1)m[rbp.y + 1][rbp.x + 1].mapmsg.emcp[0] = arr[0];
						else if (returnBlock(m[rbp.y + 1][rbp.x + 1]) == 1)m[rbp.y][rbp.x].mapmsg.emcp[2] = arr[2];
					}
				}
			}
		}
		MAPLOCK_GUARD;
		for (int n = 0; n < 4; ++n) if (m[crbp.y][crbp.x].mapmsg.emcp[n] > -1 && !m[crbp.y][crbp.x].mapmsg.emcped) m[crbp.y][crbp.x].mapmsg.emcped = true;
	}
}
void MAP_PROCESSOE::setMapRivers(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers) {
	//设置河流交汇点
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			m[i][j].mapmsg.riversIpoint = false;
			if (m[i][j].map_num == 4) {
				int num = 0;
				for (int k = i - 1; k <= i + 1 && k < sets.returnMapmsg().MAPSIZEY; ++k) {
					if (k < 0)continue;
					for (int l = j - 1; l <= j + 1 && l < sets.returnMapmsg().MAPSIZEX; ++l) {
						if (l < 0)continue;
						if (equalRBP({ l,k,0 }, { j,i,0 }))continue;
						if (m[k][l].map_num == 4)num++;
					}
				}
				if (num >= 3)m[i][j].mapmsg.riversIpoint = true;
			}
		}
	}
	//预设河流绘制图片
	{
		vector<RBP>Ipoint = {};
		for (int i = 0; i < rivers.size(); ++i) {
			for (int j = 0; j < rivers[i].size(); ++j) {
				if ((j == rivers[i].size() - 1 || j == 0)) {
					if (m[rivers[i][j].y][rivers[i][j].x].map_num == 3) {
						if (m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind == 0) {
							int linex = 0, liney = 0;
							if (j == rivers[i].size() - 1) {
								linex = rivers[i][j].x - rivers[i][j - 1].x;
								liney = rivers[i][j].y - rivers[i][j - 1].y;
								if (linex == 1 && liney == 1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 1;
								else if (linex == 0 && liney == 1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 2;
								else if (linex == -1 && liney == 1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 3;
								else if (linex == -1 && liney == 0)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 4;
								else if (linex == -1 && liney == -1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 5;
								else if (linex == 0 && liney == -1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 6;
								else if (linex == 1 && liney == -1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 7;
								else if (linex == 1 && liney == 0)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 8;
							}
							else {
								linex = rivers[i][j].x - rivers[i][j + 1].x;
								liney = rivers[i][j].y - rivers[i][j + 1].y;
								if (linex == 1 && liney == 1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 1;
								else if (linex == 0 && liney == 1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 2;
								else if (linex == -1 && liney == 1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 3;
								else if (linex == -1 && liney == 0)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 4;
								else if (linex == -1 && liney == -1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 5;
								else if (linex == 0 && liney == -1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 6;
								else if (linex == 1 && liney == -1)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 7;
								else if (linex == 1 && liney == 0)m[rivers[i][j].y][rivers[i][j].x].mapmsg.mountainkind = 8;
							}
						}
					}
					else if (m[rivers[i][j].y][rivers[i][j].x].map_num != 6) {
						if (m[rivers[i][j].y][rivers[i][j].x].map_num != 6) {
							m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(13);
							int linex = 0, liney = 0;
							if (j == rivers[i].size() - 1) {
								linex = rivers[i][j].x - rivers[i][j - 1].x;
								liney = rivers[i][j].y - rivers[i][j - 1].y;
							}
							else {
								linex = rivers[i][j].x - rivers[i][j + 1].x;
								liney = rivers[i][j].y - rivers[i][j + 1].y;
							}
							if (linex > 0) {
								if (liney > 0) {//左上
									m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(5);
									if (m[rivers[i][j].y - 1][rivers[i][j].x].map_num != 6) m[rivers[i][j].y - 1][rivers[i][j].x].mapmsg.riverps.emplace_back(10);
									if (m[rivers[i][j].y][rivers[i][j].x - 1].map_num != 6) m[rivers[i][j].y][rivers[i][j].x - 1].mapmsg.riverps.emplace_back(11);
								}
								else if (liney < 0) {//左下
									m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(6);
									if (m[rivers[i][j].y + 1][rivers[i][j].x].map_num != 6) m[rivers[i][j].y + 1][rivers[i][j].x].mapmsg.riverps.emplace_back(9);
									if (m[rivers[i][j].y][rivers[i][j].x - 1].map_num != 6) m[rivers[i][j].y][rivers[i][j].x - 1].mapmsg.riverps.emplace_back(12);
								}
								else {//左
									m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(2);
								}
							}
							else if (linex < 0) {
								if (liney > 0) {//右上
									m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(7);
									if (m[rivers[i][j].y][rivers[i][j].x + 1].map_num != 6) m[rivers[i][j].y][rivers[i][j].x + 1].mapmsg.riverps.emplace_back(9);
									if (m[rivers[i][j].y - 1][rivers[i][j].x].map_num != 6) m[rivers[i][j].y - 1][rivers[i][j].x].mapmsg.riverps.emplace_back(12);
								}
								else if (liney < 0) {//右下
									m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(8);
									if (m[rivers[i][j].y][rivers[i][j].x + 1].map_num != 6) m[rivers[i][j].y][rivers[i][j].x + 1].mapmsg.riverps.emplace_back(10);
									if (m[rivers[i][j].y + 1][rivers[i][j].x].map_num != 6) m[rivers[i][j].y + 1][rivers[i][j].x].mapmsg.riverps.emplace_back(11);
								}
								else {//右
									m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(4);
								}
							}
							else {
								if (liney > 0) {//上
									m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(1);
								}
								else if (liney < 0) {//下
									m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(3);
								}
							}
						}
					}
				}
				else if (m[rivers[i][j].y][rivers[i][j].x].map_num == 4) {
					if (m[rivers[i][j].y][rivers[i][j].x].mapmsg.riversIpoint) {
						bool br = false;
						if (!Ipoint.empty()) {
							for (RBP rbp : Ipoint) {
								if (equalRBP(rbp, rivers[i][j])) {
									br = true;
									break;
								}
							}
						}
						if (!br) {
							m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(0);
							Ipoint.emplace_back(rivers[i][j]);
						}
					}
					else m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(0);
					int linex = 0, liney = 0;
					int num = 0;
					while (num < 2) {
						if (num == 0 /*&& j != 0*/) {
							linex = rivers[i][j].x - rivers[i][j - 1].x;
							liney = rivers[i][j].y - rivers[i][j - 1].y;
						}
						else if (num == 1 /*&& j != rivers[i].size() - 1*/) {
							linex = rivers[i][j].x - rivers[i][j + 1].x;
							liney = rivers[i][j].y - rivers[i][j + 1].y;
						}
						if (linex > 0) {
							if (liney > 0) {//左上
								m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(5);
								if (m[rivers[i][j].y - 1][rivers[i][j].x].map_num != 6) m[rivers[i][j].y - 1][rivers[i][j].x].mapmsg.riverps.emplace_back(10);
								if (m[rivers[i][j].y][rivers[i][j].x - 1].map_num != 6) m[rivers[i][j].y][rivers[i][j].x - 1].mapmsg.riverps.emplace_back(11);
							}
							else if (liney < 0) {//左下
								m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(6);
								if (m[rivers[i][j].y + 1][rivers[i][j].x].map_num != 6) m[rivers[i][j].y + 1][rivers[i][j].x].mapmsg.riverps.emplace_back(9);
								if (m[rivers[i][j].y][rivers[i][j].x - 1].map_num != 6) m[rivers[i][j].y][rivers[i][j].x - 1].mapmsg.riverps.emplace_back(12);
							}
							else {//左
								m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(2);
							}
						}
						else if (linex < 0) {
							if (liney > 0) {//右上
								m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(7);
								if (m[rivers[i][j].y][rivers[i][j].x + 1].map_num != 6) m[rivers[i][j].y][rivers[i][j].x + 1].mapmsg.riverps.emplace_back(9);
								if (m[rivers[i][j].y - 1][rivers[i][j].x].map_num != 6) m[rivers[i][j].y - 1][rivers[i][j].x].mapmsg.riverps.emplace_back(12);
							}
							else if (liney < 0) {//右下
								m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(8);
								if (m[rivers[i][j].y][rivers[i][j].x + 1].map_num != 6) m[rivers[i][j].y][rivers[i][j].x + 1].mapmsg.riverps.emplace_back(10);
								if (m[rivers[i][j].y + 1][rivers[i][j].x].map_num != 6) m[rivers[i][j].y + 1][rivers[i][j].x].mapmsg.riverps.emplace_back(11);
							}
							else {//右
								m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(4);
							}
						}
						else {
							if (liney > 0) {//上
								m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(1);
							}
							else if (liney < 0) {//下
								m[rivers[i][j].y][rivers[i][j].x].mapmsg.riverps.emplace_back(3);
							}
						}
						num++;
					}
				}
			}
		}
		for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
			for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (!m[i][j].mapmsg.riverps.empty())m[i][j].mapmsg.printriver = true;
			}
		}
	}
}
