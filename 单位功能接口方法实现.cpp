#pragma once
#include"全局链接器.h"
using namespace std;

bool chargeRBP(vector<vector<MAP>>& m, vector<vector<bool>> plants, RBP rbp, RBP end) {//民房群落的中心坐标可能不与已分配区块重叠，以后记得改
	if (end.num == -1)return false;
	queue<RBP>charge_rbp;
	charge_rbp.push(rbp);
	while (!charge_rbp.empty()) {
		RBP r = charge_rbp.front();
		charge_rbp.pop();
		for (int i = r.y - 1; i <= r.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = r.x - 1; j <= r.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				if (!plants[i][j])continue;
				if (equalRBP({ j,i,0 }, end))return true;
				if (plants[i][j]) {
					charge_rbp.push({ j,i,0 });
					plants[i][j] = false;
				}
			}
		}
	}
	return false;
}

//A*算法
// 计算8方向曼哈顿距离（优化预估代价h）
int ASTAR::calculateH(int x1, int y1, int x2, int y2) {
	int dx = abs(x1 - x2);
	int dy = abs(y1 - y2);
	return min(dx, dy) * 14 + abs(dx - dy) * 10; // 14=√2×10，10=1×10，适配代价权重
}
int ASTAR::SameH(int x1, int y1, int x2, int y2) {
	int dx = abs(x1 - x2);
	int dy = abs(y1 - y2);
	return sqrt(dx * dx + dy * dy);
}
bool ASTAR::TestGround(RBP rbp, RBP rbpt) {
	for (int i = rbp.y - 1; i <= rbp.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
		if (i < 0) continue;
		for (int j = rbp.x - 1; j <= rbp.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
			if (j < 0) continue;
			if (equalRBP(rbpt, { j,i,0 })) return true;
		}
	}
	return false;
}
bool ASTAR::TestHeavyUnit(vector<vector<MAP>>& m, RBP begin, RBP end) {//返回true表示可通过
	MAPLOCK_GUARD;
	if (m[end.y][end.x].map_num == 4 && !m[end.y][end.x].mapmsg.printbridge)return false;//没桥的河流无法通过
	if (m[end.y][end.x].map_num == 3 && m[end.y][end.x].price == priceOfmap[m[end.y][end.x].map_num - 1])return false;//没有修路的山地无法通过
	if (abs(begin.x - end.x) == 1 && abs(begin.y - end.y) == 1) {
		int x = end.x - begin.x;
		int y = end.y - begin.y;
		if (m[begin.y + y][begin.x].map_num == 4 && m[begin.y][begin.x + x].map_num == 4)return false;//斜向的移动相邻两区快均为河流时无法通过
	}
	return true;
}
void ASTAR::setfri(int frit) { fri = frit; }
// A* 算法核心：寻找最短路径//没加关于未探索区块的处理
vector<RBP> ASTAR::AStar_Search(int kindmask, vector<vector<MAP>>& m, vector<vector<VRS>> lked, RBP start, RBP end) {
	// 选择最小的正 price（排除 price == 0）
	int minPrice = INT_MAX;
	for (int iy = 0; iy < sets.returnMapmsg().MAPSIZEY; ++iy) {
		for (int ix = 0; ix < sets.returnMapmsg().MAPSIZEX; ++ix) {
			MAPLOCK_GUARD;
			int p = m[iy][ix].price;
			if (p > 0 && p < minPrice) minPrice = p;
		}
	}
	if (minPrice == INT_MAX) minPrice = 1; // 回退值，防止除以0或乘以0

	// 八向启发式（octile），用 minPrice 缩放到与实际代价相同量纲
	auto heuristic = [&](int x1, int y1, int x2, int y2) -> int {
		int dx = abs(x1 - x2);
		int dy = abs(y1 - y2);
		int mn = min(dx, dy);
		int md = abs(dx - dy);
		double h = (mn * 1.41421356237 + md) * static_cast<double>(minPrice);
		// 截断确保不高估（admissible）
		return static_cast<int>(h);
		};
	// 辅助矩阵：记录是否访问过、当前最小g值
	int H = sets.returnMapmsg().MAPSIZEY;
	int W = sets.returnMapmsg().MAPSIZEX;
	if (start.x < 0 || start.x >= W || start.y < 0 || start.y >= H) return {};
	if (end.x < 0 || end.x >= W || end.y < 0 || end.y >= H) return {};
	vector<vector<bool>> visited(H, vector<bool>(W, false));
	vector<vector<int>> gCost(H, vector<int>(W, INT_MAX));
	// 优先队列（大顶堆转小顶堆）
	priority_queue<AStarNode> pq;

	// 初始化起点
	gCost[start.y][start.x] = 0;
	AStarNode asn = { start.x, start.y, 0, heuristic(start.x, start.y, end.x, end.y), {-1,-1,0} };
	pq.push(asn);

	// 8方向移动向量（上下左右+斜向）
	int dirs[8][2] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1}, {-1, -1}, {-1, 1}, {1, -1}, {1, 1} };
	sets.PopTimemsg("寻路计时");
	while (!pq.empty()) {
		// 取出当前代价最小的节点
		AStarNode curr = pq.top();
		pq.pop();
		// 到达终点，回溯路径
		if (curr.x == end.x && curr.y == end.y || sets.setTimemsg(1000, "寻路计时")) {
			vector<RBP> path;
			AStarNode temp = curr;
			RBP rbp = temp.parent[temp.parent.size() - 1];
			while (rbp.x != -1 && rbp.y != -1) {
				path.push_back({ temp.x,temp.y,0 });
				temp.x = rbp.x;
				temp.y = rbp.y;
				temp.g = gCost[rbp.y][rbp.x];
				temp.h = 0;
				if (!temp.parent.empty())temp.parent.pop_back();
				rbp = temp.parent[temp.parent.size() - 1];
			}
			sets.PopTimemsg("寻路计时");
			return path;
		}
		// 已访问过的节点跳过（避免重复处理）
		if (visited[curr.y][curr.x]) continue;
		visited[curr.y][curr.x] = true;
		// 遍历8个方向
		for (auto& dir : dirs) {
			int nx = curr.x + dir[0];
			int ny = curr.y + dir[1];
			// 边界检查+是否可通过+是否已访问
			if (nx < 0 || nx >= W || ny < 0 || ny >= H) continue;
			MAPLOCK_UNIQUE;
			if (m[ny][nx].map_num == 0 || m[ny][nx].map_num == 6) continue;
			if (visited[ny][nx]) continue;
			if (m[ny][nx].fri != fri && m[ny][nx].build_num != 0)continue;
			if (m[ny][nx].army_num != 0 && !sets.testCampTrue(m[ny][nx].fri, fri))continue;
			if (m[ny][nx].fri == fri && m[ny][nx].buildingmsg.downOfbuild == true)continue;
			MAPUNLOCK;
			if (kindmask == 3 || kindmask == 6 || kindmask == 7)
				if (!TestHeavyUnit(m, { curr.x,curr.y,0 }, { nx,ny,0 }))continue;
			// 计算新的g值（当前g + 移动代价：斜向=√2×当前区块代价，直向=1×当前区块代价）
			MAPLOCK_GUARD;
			int moveCost = m[ny][nx].price;
			int newG = curr.g + moveCost;
			// 新路径更优，更新并加入队列
			if (newG < gCost[ny][nx]) {
				gCost[ny][nx] = newG;
				AStarNode ans = curr;
				ans.x = nx;
				ans.y = ny;
				ans.g = newG;
				ans.h = heuristic(nx, ny, end.x, end.y);
				ans.parent.push_back({ curr.x, curr.y,0 });
				pq.push(ans);
			}
		}
	}
	sets.PopTimemsg("寻路计时");
	return {};
}
vector<RBP> ASTAR::AStar_Search_ToAttack(int mask, vector<vector<MAP>>& m, vector<vector<VRS>> lked, RBP start, RBP end) {
	int minPrice = INT_MAX;
	for (int iy = 0; iy < sets.returnMapmsg().MAPSIZEY; ++iy) {
		for (int ix = 0; ix < sets.returnMapmsg().MAPSIZEX; ++ix) {
			MAPLOCK_GUARD;
			int p = m[iy][ix].price;
			if (p > 0 && p < minPrice) minPrice = p;
		}
	}
	if (minPrice == INT_MAX) minPrice = 1;
	auto heuristic = [&](int x1, int y1, int x2, int y2) -> int {
		int dx = abs(x1 - x2);
		int dy = abs(y1 - y2);
		int mn = min(dx, dy);
		int md = abs(dx - dy);
		double h = (mn * 1.41421356237 + md) * static_cast<double>(minPrice);
		return static_cast<int>(h);
		};
	int H = sets.returnMapmsg().MAPSIZEY;
	int W = sets.returnMapmsg().MAPSIZEX;
	if (start.x < 0 || start.x >= W || start.y < 0 || start.y >= H) return {};
	if (end.x < 0 || end.x >= W || end.y < 0 || end.y >= H) return {};
	vector<vector<bool>> visited(H, vector<bool>(W, false));
	vector<vector<int>> gCost(H, vector<int>(W, INT_MAX));
	priority_queue<AStarNode> pq;
	gCost[start.y][start.x] = 0;
	AStarNode asn = { start.x, start.y, 0, heuristic(start.x, start.y, end.x, end.y), {-1,-1,0} };
	pq.push(asn);
	int dirs[8][2] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1}, {-1, -1}, {-1, 1}, {1, -1}, {1, 1} };
	sets.PopTimemsg("寻路计时");
	while (!pq.empty()) {
		AStarNode curr = pq.top();
		pq.pop();
		if (curr.x == end.x && curr.y == end.y || sets.setTimemsg(240, "寻路计时")) {
			if (curr.parent.size() == 1) { sets.PopTimemsg("寻路计时"); return {}; }
			vector<RBP> path;
			AStarNode temp = curr;
			//temp.print();
			temp.x = temp.parent[temp.parent.size() - 1].x;
			temp.y = temp.parent[temp.parent.size() - 1].y;
			temp.parent.pop_back();
			RBP rbp = temp.parent[temp.parent.size() - 1];
			while (rbp.x != -1 && rbp.y != -1) {
				path.push_back({ temp.x,temp.y,0 });
				temp.x = rbp.x;
				temp.y = rbp.y;
				temp.g = gCost[rbp.y][rbp.x];
				temp.h = 0;
				if (!temp.parent.empty())temp.parent.pop_back();
				rbp = temp.parent[temp.parent.size() - 1];
			}
			sets.PopTimemsg("寻路计时");
			return path;
		}
		if (visited[curr.y][curr.x]) continue;
		visited[curr.y][curr.x] = true;
		for (auto& dir : dirs) {
			int nx = curr.x + dir[0];
			int ny = curr.y + dir[1];
			if (nx < 0 || nx >= W || ny < 0 || ny >= H) continue;
			MAPLOCK_UNIQUE;
			if (m[ny][nx].map_num == 0 || m[ny][nx].map_num == 6) {
				MAPUNLOCK;
				continue;
			}
			MAPUNLOCK;
			if (visited[ny][nx]) continue;
			if (!equalRBP({ nx,ny,0 }, end)) {
				if (mask == 3 || mask == 6 || mask == 7) if (!TestHeavyUnit(m, { curr.x,curr.y,0 }, { nx,ny,0 }))continue;
				MAPLOCK_GUARD;
				if (m[ny][nx].fri != fri && m[ny][nx].build_num != 0)continue;
				if (m[ny][nx].army_num != 0 && !sets.testCampTrue(m[ny][nx].fri, fri))continue;
				if (m[ny][nx].fri == fri && m[ny][nx].buildingmsg.downOfbuild == true)continue;
			}
			else {
				MAPLOCK_GUARD;
				if (m[curr.y][curr.x].army_num != 0)continue;
			}
			MAPLOCK_GUARD;
			int moveCost = m[ny][nx].price;
			int newG = curr.g + moveCost;
			if (newG < gCost[ny][nx]) {
				gCost[ny][nx] = newG;
				AStarNode ans = curr;
				ans.x = nx;
				ans.y = ny;
				ans.g = newG;
				ans.h = heuristic(start.x, start.y, end.x, end.y);
				ans.parent.push_back({ curr.x, curr.y,0 });
				pq.push(ans);
			}
		}
	}
	sets.PopTimemsg("寻路计时");
	return {};
}
vector<RBP> ASTAR::AStar_Search_ToAttack_AI(int mask, vector<vector<MAP>>& m, vector<vector<VRS>> lked, RBP start, RBP& end) {
	int minPrice = INT_MAX;
	for (int iy = 0; iy < sets.returnMapmsg().MAPSIZEY; ++iy) {
		for (int ix = 0; ix < sets.returnMapmsg().MAPSIZEX; ++ix) {
			MAPLOCK_GUARD;
			int p = m[iy][ix].price;
			if (p > 0 && p < minPrice) minPrice = p;
		}
	}
	if (minPrice == INT_MAX) minPrice = 1;
	auto heuristic = [&](int x1, int y1, int x2, int y2) -> int {
		int dx = abs(x1 - x2);
		int dy = abs(y1 - y2);
		int mn = min(dx, dy);
		int md = abs(dx - dy);
		double h = (mn * 1.41421356237 + md) * static_cast<double>(minPrice);
		return static_cast<int>(h);
		};
	int H = sets.returnMapmsg().MAPSIZEY;
	int W = sets.returnMapmsg().MAPSIZEX;
	if (start.x < 0 || start.x >= W || start.y < 0 || start.y >= H) return {};
	if (end.x < 0 || end.x >= W || end.y < 0 || end.y >= H) return {};
	vector<vector<bool>> visited(H, vector<bool>(W, false));
	vector<vector<int>> gCost(H, vector<int>(W, INT_MAX));
	priority_queue<AStarNode> pq;
	gCost[start.y][start.x] = 0;
	AStarNode asn = { start.x, start.y, 0, heuristic(start.x, start.y, end.x, end.y), {-1,-1,0} };
	pq.push(asn);
	int dirs[8][2] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1}, {-1, -1}, {-1, 1}, {1, -1}, {1, 1} };
	sets.PopTimemsg("寻路计时");
	while (!pq.empty()) {
		AStarNode curr = pq.top();
		pq.pop();
		if (curr.x == end.x && curr.y == end.y || sets.setTimemsg(240, "寻路计时")) {
			if (curr.parent.size() == 1) { sets.PopTimemsg("寻路计时"); return {}; }
			if (!equalRBP({ curr.x,curr.y,0 }, end)) { end.x = curr.x; end.y = curr.y; }
			vector<RBP> path;
			AStarNode temp = curr;
			//temp.print();
			temp.x = temp.parent[temp.parent.size() - 1].x;
			temp.y = temp.parent[temp.parent.size() - 1].y;
			temp.parent.pop_back();
			RBP rbp = temp.parent[temp.parent.size() - 1];
			while (rbp.x != -1 && rbp.y != -1) {
				path.push_back({ temp.x,temp.y,0 });
				temp.x = rbp.x;
				temp.y = rbp.y;
				temp.g = gCost[rbp.y][rbp.x];
				temp.h = 0;
				if (!temp.parent.empty())temp.parent.pop_back();
				rbp = temp.parent[temp.parent.size() - 1];
			}
			sets.PopTimemsg("寻路计时");
			return path;
		}
		if (visited[curr.y][curr.x]) continue;
		visited[curr.y][curr.x] = true;
		for (auto& dir : dirs) {
			int nx = curr.x + dir[0];
			int ny = curr.y + dir[1];
			if (nx < 0 || nx >= W || ny < 0 || ny >= H) continue;
			MAPLOCK_UNIQUE;
			if (m[ny][nx].map_num == 0 || m[ny][nx].map_num == 6) {
				MAPUNLOCK;
				continue;
			}
			MAPUNLOCK;
			if (visited[ny][nx]) continue;
			if (!equalRBP({ nx,ny,0 }, end)) {
				if (mask == 3 || mask == 6 || mask == 7) if (!TestHeavyUnit(m, { curr.x,curr.y,0 }, { nx,ny,0 }))continue;
				MAPLOCK_GUARD;
				if (!sets.testCampTrue(m[ny][nx].fri, fri)) {
					if (curr.parent.size() == 1) { sets.PopTimemsg("寻路计时"); return {}; }
					vector<RBP> path;
					AStarNode temp = curr;
					temp.x = temp.parent[temp.parent.size() - 1].x;
					temp.y = temp.parent[temp.parent.size() - 1].y;
					temp.parent.pop_back();
					RBP rbp = temp.parent[temp.parent.size() - 1];
					while (rbp.x != -1 && rbp.y != -1) {
						path.push_back({ temp.x,temp.y,0 });
						temp.x = rbp.x;
						temp.y = rbp.y;
						temp.g = gCost[rbp.y][rbp.x];
						temp.h = 0;
						if (!temp.parent.empty())temp.parent.pop_back();
						rbp = temp.parent[temp.parent.size() - 1];
					}
					sets.PopTimemsg("寻路计时");
					return path;
				}
				if (m[ny][nx].fri == fri && m[ny][nx].buildingmsg.downOfbuild == true)continue;
			}
			else {
				MAPLOCK_GUARD;
				if (m[curr.y][curr.x].army_num != 0)continue;
			}
			MAPLOCK_GUARD;
			int moveCost = m[ny][nx].price;
			int newG = curr.g + moveCost;
			if (newG < gCost[ny][nx]) {
				gCost[ny][nx] = newG;
				AStarNode ans = curr;
				ans.x = nx;
				ans.y = ny;
				ans.g = newG;
				ans.h = heuristic(start.x, start.y, end.x, end.y);
				ans.parent.push_back({ curr.x, curr.y,0 });
				pq.push(ans);
			}
		}
	}
	sets.PopTimemsg("寻路计时");
	return {};
}

vector<RBP> ASTAR::AStar_Search(vector<vector<MAP>>& m, vector<vector<VRS>> lked, RBP start, RBP end, int func) {
	int minPrice = INT_MAX;
	for (int iy = 0; iy < sets.returnMapmsg().MAPSIZEY; ++iy) {
		for (int ix = 0; ix < sets.returnMapmsg().MAPSIZEX; ++ix) {
			MAPLOCK_GUARD;
			int p = m[iy][ix].price;
			if (p > 0 && p < minPrice) minPrice = p;
		}
	}
	if (minPrice == INT_MAX) minPrice = 1;
	auto heuristic = [&](int x1, int y1, int x2, int y2) -> int {
		int dx = abs(x1 - x2);
		int dy = abs(y1 - y2);
		int mn = min(dx, dy);
		int md = abs(dx - dy);
		double h = (mn * 1.41421356237 + md) * static_cast<double>(minPrice);
		return static_cast<int>(h);
		};
	int H = sets.returnMapmsg().MAPSIZEY;
	int W = sets.returnMapmsg().MAPSIZEX;
	if (start.x < 0 || start.x >= W || start.y < 0 || start.y >= H) return {};
	if (end.x < 0 || end.x >= W || end.y < 0 || end.y >= H) return {};
	vector<vector<bool>> visited(H, vector<bool>(W, false));
	vector<vector<int>> gCost(H, vector<int>(W, INT_MAX));
	priority_queue<AStarNode> pq;
	gCost[start.y][start.x] = 0;
	AStarNode asn = { start.x, start.y, 0, heuristic(start.x, start.y, end.x, end.y), {-1,-1,0} };
	pq.push(asn);

	int dirs[8][2] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1}, {-1, -1}, {-1, 1}, {1, -1}, {1, 1} };

	while (!pq.empty()) {
		AStarNode curr = pq.top();
		pq.pop();
		if (curr.x == end.x && curr.y == end.y) {
			vector<RBP> path;
			AStarNode temp = curr;
			RBP rbp = temp.parent[temp.parent.size() - 1];
			while (rbp.x != -1 && rbp.y != -1) {
				path.push_back({ temp.x,temp.y,0 });
				temp.x = rbp.x;
				temp.y = rbp.y;
				temp.g = gCost[rbp.y][rbp.x];
				temp.h = 0;
				if (!temp.parent.empty())temp.parent.pop_back();
				rbp = temp.parent[temp.parent.size() - 1];
			}
			return path;
		}
		if (visited[curr.y][curr.x]) continue;
		visited[curr.y][curr.x] = true;
		for (auto& dir : dirs) {
			int nx = curr.x + dir[0];
			int ny = curr.y + dir[1];
			if (nx < 0 || nx >= W || ny < 0 || ny >= H) continue;
			MAPLOCK_GUARD;
			if (func == 2) {//修人工河
				if (m[ny][nx].map_num == 3 || m[ny][nx].map_num == 6)continue;
				if (m[ny][nx].build_num != 0 && !equalRBP({ nx,ny,0 }, end))continue;
			}
			if (m[ny][nx].map_num == 0 || m[ny][nx].map_num == 6) continue;
			if (visited[ny][nx]) continue;
			if (m[ny][nx].fri != fri && m[ny][nx].build_num != 0)continue;
			if (m[ny][nx].army_num != 0)continue;
			if (m[ny][nx].fri == fri && m[ny][nx].buildingmsg.downOfbuild)continue;
			if (lked[ny][nx].visit && nx == end.x && ny == end.y && m[ny][nx].army_num != 0)return {};
			int moveCost = m[ny][nx].price;
			if (func == 2) {
				int otherCost = m[ny][nx].map_num == 1 ? 5 : m[ny][nx].map_num == 2 ? 7 : m[ny][nx].map_num == 5 ? 13 : 0;
				moveCost += otherCost;
			}
			int newG = curr.g + moveCost;
			if (newG < gCost[ny][nx]) {
				gCost[ny][nx] = newG;
				AStarNode ans = curr;
				ans.x = nx;
				ans.y = ny;
				ans.g = newG;
				ans.h = heuristic(start.x, start.y, end.x, end.y);
				ans.parent.push_back({ curr.x, curr.y,0 });
				pq.push(ans);
			}
		}
	}
	return {};
}
//河流寻路
vector<RBP> ASTAR::AStar_Search(vector<vector<MAP>>& m, RBP start, RBP end) {
	int num = 0;
	for (int i = start.y - 1; i <= start.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
		if (i < 0)continue;
		for (int j = start.x - 1; j <= start.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
			if (j < 0)continue;
			if (equalRBP(start, { j,i,0 }))continue;
			if (m[i][j].map_num == 6) num++;
		}
	}
	if (num > 6)return {};
	vector<vector<bool>> visited(sets.returnMapmsg().MAPSIZEY, vector<bool>(sets.returnMapmsg().MAPSIZEX, false));
	vector<vector<int>> gCost(sets.returnMapmsg().MAPSIZEY, vector<int>(sets.returnMapmsg().MAPSIZEX, INT_MAX));
	priority_queue<AStarNode> pq;

	gCost[start.y][start.x] = 0;
	AStarNode asn = { start.x, start.y, 0, calculateH(start.x, start.y, end.x, end.y), {-1, -1,0} };
	RBP rbpt = { start.x, start.y ,0 };
	asn.parent.emplace_back(rbpt);
	pq.push(asn);

	int dirs[8][2] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1}, {-1, -1}, {-1, 1}, {1, -1}, {1, 1} };
	int price[6] = { 1,1,4,3,2,0 };
	sets.PopTimemsg("河流生成");
	while (!pq.empty()) {
		if (sets.setTimemsg(1000, "河流生成")) { sets.PopTimemsg("河流生成"); return {}; }
		AStarNode curr = pq.top();
		pq.pop();
		if (curr.x == end.x && curr.y == end.y) {
			vector<RBP> path;
			AStarNode temp = curr;
			RBP rbp = temp.parent[temp.parent.size() - 1];
			while (rbp.x != -1 && rbp.y != -1) {
				path.push_back({ temp.x,temp.y,0 });
				temp.x = rbp.x;
				temp.y = rbp.y;
				temp.g = gCost[rbp.y][rbp.x];
				temp.h = 0;
				if (!temp.parent.empty())temp.parent.pop_back();
				rbp = temp.parent[temp.parent.size() - 1];
			}
			sets.PopTimemsg("河流生成");
			return path;
		}
		if (visited[curr.y][curr.x]) continue;
		visited[curr.y][curr.x] = true;
		for (auto& dir : dirs) {
			int nx = curr.x + dir[0];
			int ny = curr.y + dir[1];
			if (nx < 0 || nx >= sets.returnMapmsg().MAPSIZEX || ny < 0 || ny >= sets.returnMapmsg().MAPSIZEY) continue;
			if ((m[ny][nx].map_num == 0 || m[ny][nx].map_num == 6) && !equalRBP({ nx,ny,0 }, end) || m[ny][nx].price == 0) continue; // 代价为0不可通过
			if (visited[ny][nx]) continue;
			if (!TestGround(end, { nx,ny,0 })) {
				bool nearSea = false;
				for (int i = ny - 1; i <= ny + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
					if (i < 0) continue;
					for (int j = nx - 1; j <= nx + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
						if (j < 0) continue;
						if (i == ny && j == nx) continue;
						if (m[i][j].map_num == 6) { nearSea = true; break; }
					}
					if (nearSea) break;
				}
				if (nearSea) continue; // 跳过靠近海的候选格
			}
			int moveCost = (abs(dir[0]) + abs(dir[1]) == 2) ? price[m[ny][nx].map_num - 1] * 1.414 : price[m[ny][nx].map_num - 1];
			int newG = curr.g + moveCost;
			if (newG < gCost[ny][nx]) {
				gCost[ny][nx] = newG;
				AStarNode ans = curr;
				ans.x = nx;
				ans.y = ny;
				ans.g = newG;
				ans.h = calculateH(nx, ny, end.x, end.y);
				ans.parent.push_back({ curr.x, curr.y,0 });
				pq.push(ans);
			}
		}
	}
	sets.PopTimemsg("河流生成");
	return {};
}
//全视野单位寻路
vector<RBP> ASTAR::AStar_Search_AllLook(int mask, vector<vector<MAP>>& m, RBP start, RBP& end) {//用于遭遇战敌军全局视角寻路
	int minPrice = INT_MAX;
	for (int iy = 0; iy < sets.returnMapmsg().MAPSIZEY; ++iy) {
		for (int ix = 0; ix < sets.returnMapmsg().MAPSIZEX; ++ix) {
			MAPLOCK_GUARD;
			int p = m[iy][ix].price;
			if (p > 0 && p < minPrice) minPrice = p;
		}
	}
	if (minPrice == INT_MAX) minPrice = 1;
	auto heuristic = [&](int x1, int y1, int x2, int y2) -> int {
		int dx = abs(x1 - x2);
		int dy = abs(y1 - y2);
		int mn = min(dx, dy);
		int md = abs(dx - dy);
		double h = (mn * 1.41421356237 + md) * static_cast<double>(minPrice);
		return static_cast<int>(h);
		};
	int H = sets.returnMapmsg().MAPSIZEY;
	int W = sets.returnMapmsg().MAPSIZEX;
	if (start.x < 0 || start.x >= W || start.y < 0 || start.y >= H) return {};
	if (end.x < 0 || end.x >= W || end.y < 0 || end.y >= H) return {};
	vector<vector<bool>> visited(H, vector<bool>(W, false));
	vector<vector<int>> gCost(H, vector<int>(W, INT_MAX));
	priority_queue<AStarNode> pq;
	gCost[start.y][start.x] = 0;
	AStarNode asn = { start.x, start.y, 0, heuristic(start.x, start.y, end.x, end.y), {-1,-1,0} };
	pq.push(asn);

	int dirs[8][2] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1}, {-1, -1}, {-1, 1}, {1, -1}, {1, 1} };
	sets.PopTimemsg("寻路计时");
	while (!pq.empty()) {
		AStarNode curr = pq.top();
		pq.pop();
		MAPLOCK_UNIQUE;
		if (curr.x == end.x && curr.y == end.y || (m[curr.y][curr.x].fri && !sets.testCampTrue(m[curr.y][curr.x].fri, fri) && (m[curr.y][curr.x].army_num || m[curr.y][curr.x].build_num)) || sets.setTimemsg(1000, "寻路计时")) {
			MAPUNLOCK;
			if (!equalRBP({ curr.x,curr.y,0 }, end)) { end.x = curr.x; end.y = curr.y; }
			vector<RBP> path;
			AStarNode temp = curr;
			RBP rbp = temp.parent[temp.parent.size() - 1];
			while (rbp.x != -1 && rbp.y != -1) {
				path.push_back({ temp.x,temp.y,0 });
				temp.x = rbp.x;
				temp.y = rbp.y;
				temp.g = gCost[rbp.y][rbp.x];
				temp.h = 0;
				if (!temp.parent.empty())temp.parent.pop_back();
				rbp = temp.parent[temp.parent.size() - 1];
			}
			sets.PopTimemsg("寻路计时");
			return path;
		}
		MAPUNLOCK;
		if (visited[curr.y][curr.x]) continue;
		visited[curr.y][curr.x] = true;
		for (auto& dir : dirs) {
			int nx = curr.x + dir[0];
			int ny = curr.y + dir[1];
			if (nx < 0 || nx >= W || ny < 0 || ny >= H) continue;
			if (mask == 3 || mask == 6 || mask == 7) if (!TestHeavyUnit(m, { curr.x,curr.y,0 }, { nx,ny,0 }))continue;
			MAPLOCK_GUARD;
			if (m[ny][nx].map_num == 0 || m[ny][nx].map_num == 6) continue;
			if (visited[ny][nx]) continue;
			if (m[ny][nx].army_num != 0 && (!equalRBP({ nx,ny,0 }, end) || (sets.testCampTrue(m[ny][nx].fri, fri) && equalRBP({ nx,ny,0 }, end))))continue;
			int moveCost = m[ny][nx].price;
			int newG = curr.g + moveCost;
			if (newG < gCost[ny][nx]) {
				gCost[ny][nx] = newG;
				AStarNode ans = curr;
				ans.x = nx;
				ans.y = ny;
				ans.g = newG;
				ans.h = heuristic(start.x, start.y, end.x, end.y);
				ans.parent.push_back({ curr.x, curr.y,0 });
				pq.push(ans);
			}
		}
	}
	sets.PopTimemsg("寻路计时");
	return {};
}
vector<RBP> ASTAR::AStar_Search_FindWay(int mask, vector<vector<MAP>>& m, vector<vector<VRS>> lked, RBP start, RBP end) {//用于人机工程队最短路径(非代价最小)寻路
	int H = sets.returnMapmsg().MAPSIZEY;
	int W = sets.returnMapmsg().MAPSIZEX;
	if (start.x < 0 || start.x >= W || start.y < 0 || start.y >= H) return {};
	if (end.x < 0 || end.x >= W || end.y < 0 || end.y >= H) return {};
	vector<vector<bool>> visited(H, vector<bool>(W, false));
	vector<vector<int>> gCost(H, vector<int>(W, INT_MAX));
	priority_queue<AStarNode> pq;
	gCost[start.y][start.x] = 0;
	AStarNode asn = { start.x, start.y, 0, SameH(start.x, start.y, end.x, end.y), {-1,-1,0} };
	pq.push(asn);

	int dirs[8][2] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1}, {-1, -1}, {-1, 1}, {1, -1}, {1, 1} };
	sets.PopTimemsg("寻路计时");
	while (!pq.empty()) {
		AStarNode curr = pq.top();
		pq.pop();
		if (curr.x == end.x && curr.y == end.y || sets.setTimemsg(1000, "寻路计时")) {
			vector<RBP> path;
			AStarNode temp = curr;
			RBP rbp = temp.parent[temp.parent.size() - 1];
			while (rbp.x != -1 && rbp.y != -1) {
				path.push_back({ temp.x,temp.y,0 });
				temp.x = rbp.x;
				temp.y = rbp.y;
				temp.g = gCost[rbp.y][rbp.x];
				temp.h = 0;
				if (!temp.parent.empty())temp.parent.pop_back();
				rbp = temp.parent[temp.parent.size() - 1];
			}
			sets.PopTimemsg("寻路计时");
			return path;
		}
		if (visited[curr.y][curr.x]) continue;
		visited[curr.y][curr.x] = true;
		for (auto& dir : dirs) {
			int nx = curr.x + dir[0];
			int ny = curr.y + dir[1];
			if (nx < 0 || nx >= W || ny < 0 || ny >= H) continue;
			MAPLOCK_GUARD;
			if (m[ny][nx].map_num == 0 || m[ny][nx].map_num == 6) continue;
			if (visited[ny][nx]) continue;
			if (m[ny][nx].build_num != 0 && !sets.testCampTrue(m[ny][nx].fri, fri))continue;
			if (m[ny][nx].army_num != 0 && !sets.testCampTrue(m[ny][nx].fri, fri))continue;
			int newG = curr.g + 1;
			if (newG < gCost[ny][nx]) {
				gCost[ny][nx] = newG;
				AStarNode ans = curr;
				ans.x = nx;
				ans.y = ny;
				ans.g = newG;
				ans.h = SameH(nx, ny, end.x, end.y);
				ans.parent.push_back({ curr.x, curr.y,0 });
				pq.push(ans);
			}
		}
	}
	sets.PopTimemsg("寻路计时");
	return {};
}



bool GETNEWHOUSERBP::chargeRBP(vector<vector<MAP>>& m, RBP rbp, RBP end) {
	vector<vector<bool>> visited(sets.returnMapmsg().MAPSIZEY, vector<bool>(sets.returnMapmsg().MAPSIZEX, false));
	queue<RBP>charge_rbp;
	charge_rbp.push(rbp);
	while (!charge_rbp.empty()) {
		RBP r = charge_rbp.front();
		charge_rbp.pop();
		for (int i = r.y - 1; i <= r.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = r.x - 1; j <= r.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				if (visited[i][j])continue;
				if (equalRBP(r, { j,i,0 }))continue;
				MAPLOCK_GUARD;
				if (m[i][j].map_num == 0 || m[i][j].map_num == 6)continue;
				if (equalRBP({ j,i,0 }, end))return true;
				if (!visited[i][j]) {
					charge_rbp.push({ j,i,0 });
					visited[i][j] = true;
				}
			}
		}
	}
	return false;
}
void GETNEWHOUSERBP::pushOfhouse(vector<vector<MAP>>& m, RBP r, vector<HouseArea>& houserbp, vector<vector<bool>>& plants) {//给新加入住房坐标的住房划分区域
	for (int i = 0; i < houserbp.size(); ++i) {
		if (equalRBP(r, houserbp[i].msg.house)) {
			houserbp[i].msg.area.clear();
			houserbp[i].msg.area.emplace_back(r);
			plants[r.y][r.x] = true;
			for (int j = r.y - 2; j <= r.y + 2 && j < sets.returnMapmsg().MAPSIZEY; ++j) {
				if (j < 0)continue;
				for (int k = r.x - 2; k <= r.x + 2 && k < sets.returnMapmsg().MAPSIZEX; ++k) {
					if (k < 0)continue;
					MAPLOCK_UNIQUE;
					if (m[j][k].map_num == 0 || m[j][k].map_num == 6) {
						MAPUNLOCK;
						continue;
					}
					MAPUNLOCK;
					if (!chargeRBP(m, { k,j,0 }, houserbp[i].msg.house))continue;
					if (!plants[j][k]) {
						RBP _r = { k,j,0 };
						houserbp[i].msg.area.emplace_back(_r);
						plants[j][k] = true;
					}
				}
			}
			break;
		}
	}
	for (int i = 0; i < houserbp.size(); ++i) {
		bool b = false;
		if (equalRBP(r, houserbp[i].msg.house))continue;
		for (int j = 0; j < houserbp[i].msg.area.size(); ++j) {
			if (equalRBP(r, houserbp[i].msg.area[j])) {
				houserbp[i].msg.area.erase(houserbp[i].msg.area.begin() + j);
				b = true;
				break;
			}
		}
		if (b)break;
	}
}
void CLEARHOUSERBO_AREA::clearthehousearea(vector<vector<MAP>>& m, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, int place, vector<vector<bool>>& countryway) {
	for (int i = 0; i < countryway.size(); ++i) {
		if (i == place) {
			i--;
			countryway.erase(countryway.begin() + place);
			continue;
		}
		for (int j = 0; j < countryway[i].size(); ++j) {
			if (j == place) {
				countryway[i].erase(countryway[i].begin() + place);
				break;
			}
		}
	}
	for (int i = 0; i < plants.size(); ++i)
		for (int j = 0; j < plants[i].size(); ++j)
			plants[i][j] = false;
	for (int i = 0; i < houserbp.size(); ++i) { pushOfhouse(m, houserbp[i].msg.house, houserbp, plants); }
}



bool UPGARDE::used_res(HCountry& hcountry) {
		 int num = 0;
		 bool b = true;
		 if (abs(累计资源.食物) < abs(unit.等级 * 生产消耗集[16].食物)) {
			 if (hcountry.库存资源.食物 + 生产消耗集[16].食物 < 0) {
				 num = abs(hcountry.库存资源.食物);
				 b = false;
			 }
			 else num = abs(生产消耗集[16].食物);
			 if (abs(累计资源.食物 + num) > abs(unit.等级 * 生产消耗集[16].食物)) {
				 hcountry.SetFood(-(abs(unit.等级 * 生产消耗集[16].食物) - 累计资源.食物));
				 累计资源.食物 = abs(unit.等级 * 生产消耗集[16].食物);
			 }
			 else {
				 hcountry.SetFood(-num);
				 累计资源.食物 += num;
			 }
		 }
		 if (abs(累计资源.木材) < abs(unit.等级 * 生产消耗集[16].木材)) {
			 if (hcountry.库存资源.木材 + 生产消耗集[16].木材 < 0) {
				 num = abs(hcountry.库存资源.木材);
				 b = false;
			 }
			 else num = abs(生产消耗集[16].木材);
			 if (abs(累计资源.木材 + num) > abs(unit.等级 * 生产消耗集[16].木材)) {
				 hcountry.SetWood(-(abs(unit.等级 * 生产消耗集[16].木材) - 累计资源.木材));
				 累计资源.木材 = abs(unit.等级 * 生产消耗集[16].木材);
			 }
			 else {
				 hcountry.SetWood(-num);
				 累计资源.木材 += num;
			 }
		 }
		 if (abs(累计资源.石材) < abs(unit.等级 * 生产消耗集[16].石材)) {
			 if (hcountry.库存资源.石材 + 生产消耗集[16].石材 < 0) {
				 num = abs(hcountry.库存资源.石材);
				 b = false;
			 }
			 else num = abs(生产消耗集[16].石材);
			 if (abs(累计资源.石材 + num) > abs(unit.等级 * 生产消耗集[16].石材)) {
				 hcountry.SetStone(-(abs(unit.等级 * 生产消耗集[16].石材) - 累计资源.石材));
				 累计资源.石材 = abs(unit.等级 * 生产消耗集[16].石材);
			 }
			 else {
				 hcountry.SetStone(-num);
				 累计资源.石材 += num;
			 }
		 }
		 if (abs(累计资源.贝壳) < abs(unit.等级 * 生产消耗集[16].贝壳)) {
			 if (hcountry.库存资源.贝壳 + 生产消耗集[16].贝壳 < 0) {
				 num = abs(hcountry.库存资源.贝壳);
				 b = false;
			 }
			 else num = abs(生产消耗集[16].贝壳);
			 if (abs(累计资源.贝壳 + num) > abs(unit.等级 * 生产消耗集[16].贝壳)) {
				 hcountry.SetMoney(-(abs(unit.等级 * 生产消耗集[16].贝壳) - 累计资源.贝壳));
				 累计资源.贝壳 = abs(unit.等级 * 生产消耗集[16].贝壳);
			 }
			 else {
				 hcountry.SetMoney(-num);
				 累计资源.贝壳 += num;
			 }
		 }
		 return b;
	 }
void UPGARDE::升级(HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (unit.类功能.kind != "建筑")return;
	if (unit.类功能.gm + 1 == numOfgame)
		if (used_res(hcountry))unit.类功能.gmt++;
	if (unit.类功能.gmt == unit.等级 + 1) {
		unit.类功能.gmt = 0;
		if (unit.unit_num == 1) {
			unit.人力 -= 2;
			unit.上限人力 -= 2;
			for (int i = 0; i < 2; ++i) {
				Army a = 单位集[7];
				a.坐标 = unit.坐标;
				units.emplace_back(make_shared<平民>(a, 0, units, unit.类功能.fri));
				hcountry.总单位.armynum[7]++;
				hcountry.总人口.上限++;
				hcountry.总人口.总数++;
				hcountry.总人口.空闲++;
				sets.setGameStatic_get_civilian(unit.类功能.fri - 1, 1);
			}
			hcountry.资源库存上限.食物 += 10;
			hcountry.资源库存上限.木材 += 10;
			hcountry.资源库存上限.石材 += 10;
			hcountry.资源库存上限.贝壳 += 10;
		}
		else if (unit.unit_num == 2) {
			unit.人力 -= 2;
			unit.上限人力 -= 2;
			for (int i = 0; i < 2; ++i) {
				Army a = 单位集[7];
				a.坐标 = unit.坐标;
				units.emplace_back(make_shared<平民>(a, 0, units, unit.类功能.fri));
				hcountry.总单位.armynum[7]++;
				hcountry.总人口.上限++;
				hcountry.总人口.总数++;
				hcountry.总人口.空闲++;
				sets.setGameStatic_get_civilian(unit.类功能.fri - 1, 1);
			}
			hcountry.资源库存上限.食物 += 5;
			hcountry.资源库存上限.木材 += 5;
			hcountry.资源库存上限.石材 += 5;
			hcountry.资源库存上限.贝壳 += 5;
		}
		else if (unit.unit_num == 4 || unit.unit_num == 5) {
			unit.上限人力 += 1;
			unit.产耗.食物 *= 1.5;
			unit.产耗.贝壳 *= 1.5;
			if (unit.unit_num == 4)unit.产耗.木材 *= 1.5;
			else if (unit.unit_num == 5)unit.产耗.石材 *= 1.5;
		}
		else if (unit.unit_num == 6) {
			unit.上限人力 += 1;
			unit.产耗.食物 *= 1.5;
			unit.产耗.贝壳 *= 1.5;
		}
		else if (unit.unit_num == 7 || unit.unit_num == 8) {
			unit.产耗.木材 *= 1.2;
			unit.产耗.石材 *= 1.2;
			unit.产耗.贝壳 *= 1.5;
		}
		else if (unit.unit_num == 9) {
			unit.上限人力 += 1;
			unit.产耗.食物 *= 1.5;
			unit.产耗.木材 *= 1.2;
			unit.产耗.石材 *= 1.2;
			unit.产耗.贝壳 *= 1.5;
		}
		unit.等级 += 1;
		int num = unit.上限血量;
		unit.上限血量 *= 1.2;
		unit.血量 += unit.上限血量 - num;
		if (unit.等级 % 3 == 0)unit.防御 += 1;
		累计资源 = { 0 };
		if (unit.unit_num == 1)hcountry.主城等级 = unit.等级;
		DelStation("升级");
		if (unit.类功能.fri == sets.returnSelfmask()) {
			sets.chatbar.PushChar(u8"建筑升级完成:" + 建筑集[unit.unit_num - 1].name, 1, 0, unit.坐标);
			musicer.playsound(8);
		}
	}
}
void UPGARDE::升级(HCountry& hcountry) {
	if (unit.unit_num == 1) {
		unit.上限人力 -= 2;
		hcountry.资源库存上限.食物 += 10;
		hcountry.资源库存上限.木材 += 10;
		hcountry.资源库存上限.石材 += 10;
		hcountry.资源库存上限.贝壳 += 10;
	}
	else if (unit.unit_num == 2) {
		unit.上限人力 -= 2;
		hcountry.资源库存上限.食物 += 5;
		hcountry.资源库存上限.木材 += 5;
		hcountry.资源库存上限.石材 += 5;
		hcountry.资源库存上限.贝壳 += 5;
	}
	else if (unit.unit_num == 4 || unit.unit_num == 5) {
		unit.上限人力 += 1;
		unit.产耗.食物 *= 1.5;
		unit.产耗.贝壳 *= 1.5;
		if (unit.unit_num == 4)unit.产耗.木材 *= 1.5;
		else if (unit.unit_num == 5)unit.产耗.石材 *= 1.5;
	}
	else if (unit.unit_num == 6) {
		unit.上限人力 += 1;
		unit.产耗.食物 *= 1.5;
		unit.产耗.贝壳 *= 1.5;
	}
	else if (unit.unit_num == 7 || unit.unit_num == 8) {
		unit.产耗.木材 *= 1.2;
		unit.产耗.石材 *= 1.2;
		unit.产耗.贝壳 *= 1.5;
	}
	else if (unit.unit_num == 9) {
		unit.上限人力 += 1;
		unit.产耗.食物 *= 1.5;
		unit.产耗.木材 *= 1.2;
		unit.产耗.石材 *= 1.2;
		unit.产耗.贝壳 *= 1.5;
	}
	unit.等级 += 1;
	int num = unit.上限血量;
	unit.上限血量 *= 1.2;
	unit.血量 += unit.上限血量 - num;
	if (unit.等级 % 3 == 0)unit.防御 += 1;
	if (unit.unit_num == 1)hcountry.主城等级 = unit.等级;
	if (unit.类功能.fri == sets.returnSelfmask()) {
		sets.chatbar.PushChar(u8"建筑升级完成:" + 建筑集[unit.unit_num - 1].name, 1, 0, unit.坐标);
		musicer.playsound(8);
	}
}
void UPGARDE::升级(SDL_Renderer* rend, TTF_Font* font, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (unit.类功能.kind != "建筑")return;
	if (unit.类功能.gm + 1 == numOfgame)
		if (used_res(hcountry))unit.类功能.gmt++;
	if (unit.类功能.gmt == unit.等级 + 1) {
		unit.类功能.gmt = 0;
		{
			unit.人力 -= 2;
			unit.上限人力 -= 2;
			for (int i = 0; i < 2; ++i) {
				Army a = 单位集[7];
				a.坐标 = unit.坐标;
				units.emplace_back(make_shared<平民>(a, 0, units, unit.类功能.fri));
				hcountry.总单位.armynum[7]++;
				hcountry.总人口.上限++;
				hcountry.总人口.总数++;
				hcountry.总人口.空闲++;
				sets.setGameStatic_get_civilian(unit.类功能.fri - 1, 1);
			}
			hcountry.资源库存上限.食物 += 10;
			hcountry.资源库存上限.木材 += 10;
			hcountry.资源库存上限.石材 += 10;
			hcountry.资源库存上限.贝壳 += 10;
		}
		unit.等级 += 1;
		int num = unit.上限血量;
		unit.上限血量 *= 1.2;
		unit.血量 += unit.上限血量 - num;
		if (unit.等级 % 3 == 0)unit.防御 += 1;
		累计资源 = { 0 };
		hcountry.主城等级 = unit.等级;
		DelStation("升级");
		if (unit.类功能.fri == sets.returnSelfmask()) {
			sets.chatbar.PushChar(u8"建筑升级完成:" + 建筑集[unit.unit_num - 1].name, 1, 0, unit.坐标);
			musicer.playsound(8);
		}
	}
	return;
}
void  UPGARDE::upgardeStop(HCountry& hcountry) {
	unit.类功能.gmt = 0;
	DelStation("升级");
	hcountry.库存资源.食物 += abs(累计资源.食物 / 2);
	hcountry.库存资源.木材 += abs(累计资源.木材);
	hcountry.库存资源.石材 += abs(累计资源.石材);
	hcountry.库存资源.贝壳 += abs(累计资源.贝壳 / 2);
	累计资源 = { 0 };
}
 bool UPGARDE::chargeRes(HCountry& hcountry) {
	if (unit.等级 == 3)return false;
	if (hcountry.库存资源.食物 >= abs(unit.等级 * 生产消耗集[16].食物) &&
		hcountry.库存资源.木材 >= abs(unit.等级 * 生产消耗集[16].木材) &&
		hcountry.库存资源.石材 >= abs(unit.等级 * 生产消耗集[16].石材) &&
		hcountry.库存资源.贝壳 >= abs(unit.等级 * 生产消耗集[16].贝壳) &&
		(unit.等级 * 3 + 1) <= hcountry.主城等级)return true;
	else return false;
}
 bool UPGARDE::chargeRes(HCountry& hcountry, bool player) {
	if (unit.等级 == 3) {
		sets.chatbar.PushChar("该建筑已达最高等级:" + 建筑集[unit.unit_num].name, 1, 0, unit.坐标);
		return false;
	}
	if ((unit.等级 * 3 + 1) <= hcountry.主城等级) {
		sets.chatbar.PushChar("请先提升主城等级", 1, 0, unit.坐标);
		return true;
	}
	else return false;
}

void UPGARDE::SetDrawUpgardeMsg(SDL_Renderer* rend) {
	vector<string>strs = { u8"建筑升级中...",
		u8"所需回合 " + to_string(unit.等级 + 1) + u8"累计回合 " + to_string(unit.类功能.gmt),
		u8"累计消耗 食物 " + to_string(累计资源.食物) + u8"  木材 " + to_string(累计资源.木材),
		u8"         石材 " + to_string(累计资源.石材) + u8"  贝壳 " + to_string(累计资源.贝壳) };
	for (int i = 0; i < strs.size(); ++i) {
		if (strs[i].empty())continue;
		SDL_Texture* text = nullptr;
		while (!text) SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
		upgardemsg.texts.emplace_back(text);
	}
	{
		upgardemsg.upgardemsg.sumgm = unit.等级 + 1;
		upgardemsg.upgardemsg.nowgm = unit.类功能.gmt;
		upgardemsg.upgardemsg.食物 = 累计资源.食物;
		upgardemsg.upgardemsg.木材 = 累计资源.木材;
		upgardemsg.upgardemsg.石材 = 累计资源.石材;
		upgardemsg.upgardemsg.贝壳 = 累计资源.贝壳;
	}
}
void  UPGARDE::TestDrawUpgardeMsg(SDL_Renderer* rend) {
	if (upgardemsg.upgardemsg.nowgm != unit.类功能.gmt) {
		upgardemsg.upgardemsg.nowgm = unit.类功能.gmt;
		SDL_DestroyTexture(upgardemsg.texts[1]);
		upgardemsg.texts[1] = nullptr;
		while (!upgardemsg.texts[1])SetTTFTexture(rend, sets.returnfont_O5(), &upgardemsg.texts[1], u8"所需回合 " + to_string(unit.等级 + 1) + u8"累计回合 " + to_string(unit.类功能.gmt));
	}
	if (upgardemsg.upgardemsg.食物 != 累计资源.食物 || upgardemsg.upgardemsg.木材 != 累计资源.木材) {
		upgardemsg.upgardemsg.食物 = 累计资源.食物;
		upgardemsg.upgardemsg.木材 = 累计资源.木材;
		SDL_DestroyTexture(upgardemsg.texts[2]);
		upgardemsg.texts[2] = nullptr;
		while (!upgardemsg.texts[2])SetTTFTexture(rend, sets.returnfont_O5(), &upgardemsg.texts[2], u8"累计消耗 食物 " + to_string(累计资源.食物) + u8"  木材 " + to_string(累计资源.木材));
	}
	if (upgardemsg.upgardemsg.石材 != 累计资源.石材 || upgardemsg.upgardemsg.贝壳 != 累计资源.贝壳) {
		upgardemsg.upgardemsg.石材 = 累计资源.石材;
		upgardemsg.upgardemsg.贝壳 = 累计资源.贝壳;
		SDL_DestroyTexture(upgardemsg.texts[3]);
		upgardemsg.texts[3] = nullptr;
		while (!upgardemsg.texts[3])SetTTFTexture(rend, sets.returnfont_O5(), &upgardemsg.texts[3], u8"         石材 " + to_string(累计资源.石材) + u8"  贝壳 " + to_string(累计资源.贝壳));
	}

}
void  UPGARDE::DrawUpgardeMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down, int mask) {
	if (!FindStation("升级")) { msgs.funcs[mask].buttons[0].open = false; DestroyUpgardeMsgRes(); return; }
	if (upgardemsg.texts.empty())SetDrawUpgardeMsg(rend);
	else TestDrawUpgardeMsg(rend);
	rec.y += OSIZE / 10;
	for (int n = 0; n < upgardemsg.texts.size(); ++n) {
		if (rec.y + OSIZE / 5 < top || rec.y > down) {
			rec.y += OSIZE / 5;
			continue;
		}
		SDL_Rect rect = rec;
		SDL_QueryTexture(upgardemsg.texts[n], NULL, NULL, &rect.w, &rect.h);
		print_portion(rend, upgardemsg.texts[n], rect, top, down);
		rec.y += rect.h;
		if (n == 0 && !(rec.y + OSIZE / 5 < top || rec.y > down)) {
			SDL_Rect r = rect;
			r.y = rec.y;
			if (r.y < top && r.y + OSIZE / 5 > top) {
				r.h = r.y + OSIZE / 5 - top;
				r.y = top;
			}
			else if (r.y + OSIZE / 5 > down && r.y < down)r.h = down - r.y;
			r.w = (3 * OSIZE - OSIZE / 4 - r.x);
			Drawrect(rend, r, { 0,0,0,255 }, false);
			if (unit.类功能.gmt) {
				r.w = r.w * unit.类功能.gmt / (unit.等级 + 1);
				Drawrect(rend, r, { 255,255,255,255 }, false);
			}
			rec.y += rect.h;
		}
	}
	rec.y += OSIZE / 10;
	if (rec.y > top && rec.y < down)Drawline(rend, 2, { 0,rec.y,0 }, { 3 * OSIZE - OSIZE / 4,rec.y,0 }, { 0,0,0,255 });
	rec.y += OSIZE / 10;
}
void UPGARDE::DestroyUpgardeMsgRes() {
	for (int i = 0; i < upgardemsg.texts.size(); ++i)
		if (upgardemsg.texts[i])SDL_DestroyTexture(upgardemsg.texts[i]);
	upgardemsg = {};
}

void UPGARDE::Save_func(ofstream& ofs) const { 累计资源.Save(ofs); }
void UPGARDE::Load_func(ifstream& ifs) { 累计资源.Load(ifs); }



int FIX::used_res(HCountry& hcountry) {
	int num[4] = { 0 };
	bool b = true;
	if (hcountry.库存资源.食物 + 生产消耗集[17].食物 < 0) {
		num[0] = abs(hcountry.库存资源.食物);
		b = false;
	}
	else num[0] = abs(生产消耗集[17].食物);
	if (hcountry.库存资源.木材 + 生产消耗集[17].木材 < 0) {
		num[1] = abs(hcountry.库存资源.木材);
		b = false;
	}
	else num[1] = abs(生产消耗集[17].木材);
	if (hcountry.库存资源.石材 + 生产消耗集[17].石材 < 0) {
		num[2] = abs(hcountry.库存资源.石材);
		b = false;
	}
	else num[2] = abs(生产消耗集[17].石材);
	if (hcountry.库存资源.贝壳 + 生产消耗集[17].贝壳 < 0) {
		num[3] = abs(hcountry.库存资源.贝壳);
		b = false;
	}
	else num[3] = abs(生产消耗集[17].贝壳);

	if (num[0] == abs(生产消耗集[17].食物) && num[1] == abs(生产消耗集[17].木材) && num[2] == abs(生产消耗集[17].石材) && num[3] == abs(生产消耗集[17].贝壳)) {
		hcountry.SetFood(-num[0]);
		hcountry.SetWood(-num[1]);
		hcountry.SetStone(-num[2]);
		hcountry.SetMoney(-num[3]);
		{
			fixmsg.fixmsg.食物 = num[0];
			fixmsg.fixmsg.木材 = num[1];
			fixmsg.fixmsg.石材 = num[2];
			fixmsg.fixmsg.贝壳 = num[3];
		}
		return 10;
	}
	else if (num[1] < 2 || num[2] < 1 || (num[0] + num[3] == 0)) {
		fixmsg.fixmsg.食物 = 0;
		fixmsg.fixmsg.木材 = 0;
		fixmsg.fixmsg.石材 = 0;
		fixmsg.fixmsg.贝壳 = 0;
		return 0;
	}
	else {
		if (num[1] % 2 == 1)num[1]--;
		if (num[1] / 2 <= num[2] && num[1] / 2 <= (num[0] + num[3])) {
			hcountry.SetWood(-num[1]);
			hcountry.SetStone(-(num[1] / 2));
			while (num[1] / 2 != (num[0] + num[3])) {
				if (num[0])num[0]--;
				else if (num[3]) num[3]--;
			}
			hcountry.SetMoney(-num[3]);
			hcountry.SetFood(-num[0]);
			{
				fixmsg.fixmsg.食物 = num[0];
				fixmsg.fixmsg.木材 = num[1];
				fixmsg.fixmsg.石材 = num[1] / 2;
				fixmsg.fixmsg.贝壳 = num[3];
			}
			return num[1] / 2;
		}
		else if (num[2] < num[1] / 2 && num[2] < (num[0] + num[3])) {
			hcountry.SetWood(-(num[2] * 2));
			hcountry.SetStone(-num[2]);
			while (num[2] != (num[0] + num[3])) {
				if (num[0])num[0]--;
				else if (num[3]) num[3]--;
			}
			hcountry.SetMoney(-num[3]);
			hcountry.SetFood(-num[0]);
			{
				fixmsg.fixmsg.食物 = num[0];
				fixmsg.fixmsg.木材 = num[2] * 2;
				fixmsg.fixmsg.石材 = num[2];
				fixmsg.fixmsg.贝壳 = num[3];
			}
			return num[2];
		}
		else if ((num[0] + num[3]) < num[1] / 2 && (num[0] + num[3]) < num[2]) {
			hcountry.SetFood(-num[0]);
			hcountry.SetWood(-((num[0] + num[3]) * 2));
			hcountry.SetStone(-(num[0] + num[3]));
			hcountry.SetMoney(-num[3]);
			{
				fixmsg.fixmsg.食物 = (num[0] + num[3]) * 2;
				fixmsg.fixmsg.木材 = (num[0] + num[3]);
				fixmsg.fixmsg.石材 = num[3];
				fixmsg.fixmsg.贝壳 = num[0];
			}
			return (num[0] + num[3]);
		}
	}
}
void FIX::维修(HCountry& hcountry) {
	if (unit.类功能.gm + 1 == numOfgame) {
		unit.血量 += (used_res(hcountry) / 2);
		if (unit.血量 >= unit.上限血量) {
			unit.血量 = unit.上限血量;
			if ((unit.unit_num == 4 || unit.unit_num == 5 || unit.unit_num == 6) && unit.人力 != 0) {
				AddStation("生产");
			}
			else AddStation("待命");
			DelStation("维修");
		}
	}
	return;
}
void FIX::维修(SDL_Renderer* rend, TTF_Font* font, HCountry& hcountry) {
	if (unit.类功能.gm + 1 == numOfgame) {
		if (unit.血量 == unit.上限血量) {
			unit.血量 = unit.上限血量;
			if ((unit.unit_num == 4 || unit.unit_num == 5 || unit.unit_num == 6) && unit.人力 != 0) {
				AddStation("生产");
			}
			else AddStation("待命");
			DelStation("维修");
			if (unit.unit_num == 1) {

			}
			return;
		}
		unit.血量 += used_res(hcountry);
		if (unit.血量 >= unit.上限血量) {
			unit.血量 = unit.上限血量;
			if ((unit.unit_num == 4 || unit.unit_num == 5 || unit.unit_num == 6) && unit.人力 != 0) {
				AddStation("生产");
			}
			else AddStation("待命");
			DelStation("维修");
		}
	}
}

void FIX::SetDrawFixMsg(SDL_Renderer* rend) {
	vector<string>strs = { u8"维修中...",
		u8"本回合消耗 食物:" + to_string(fixmsg.fixmsg.食物) + u8"  木材:" + to_string(fixmsg.fixmsg.木材),
		u8"           石材:" + to_string(fixmsg.fixmsg.石材) + u8"  贝壳:" + to_string(fixmsg.fixmsg.贝壳) };
	for (int i = 0; i < strs.size(); ++i) {
		if (strs[i].empty())continue;
		SDL_Texture* text = nullptr;
		while (!text) SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
		fixmsg.texts.emplace_back(text);
	}
}
void FIX::TestDrawFixMsg(SDL_Renderer* rend) {
	if (!fixmsg.fixmsg.com)return;
	SDL_DestroyTexture(fixmsg.texts[1]);
	fixmsg.texts[1] = nullptr;
	SetTTFTexture(rend, sets.returnfont_O5(), &fixmsg.texts[1], u8"本回合消耗 食物:" + to_string(fixmsg.fixmsg.食物) + u8"  木材:" + to_string(fixmsg.fixmsg.木材));
	SDL_DestroyTexture(fixmsg.texts[2]);
	fixmsg.texts[2] = nullptr;
	SetTTFTexture(rend, sets.returnfont_O5(), &fixmsg.texts[2], u8"           石材:" + to_string(fixmsg.fixmsg.石材) + u8"  贝壳:" + to_string(fixmsg.fixmsg.贝壳));
}
void FIX::DrawFixMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down, int mask) {
	if (!FindStation("维修")) { msgs.funcs[mask].buttons[0].open = false; DestroyFixMsgRes(); return; }
	if (fixmsg.texts.empty())SetDrawFixMsg(rend);
	else TestDrawFixMsg(rend);
	rec.y += OSIZE / 10;
	for (int n = 0; n < fixmsg.texts.size(); ++n) {
		if (rec.y + OSIZE / 5 < top || rec.y > down) {
			rec.y += OSIZE / 5;
			continue;
		}
		SDL_Rect rect = rec;
		SDL_QueryTexture(fixmsg.texts[n], NULL, NULL, &rect.w, &rect.h);
		print_portion(rend, fixmsg.texts[n], rect, top, down);
		rec.y += rect.h;
	}
	rec.y += OSIZE / 10;
	if (rec.y > top && rec.y < down)Drawline(rend, 2, { 0,rec.y,0 }, { 3 * OSIZE - OSIZE / 4,rec.y,0 }, { 0,0,0,255 });
	rec.y += OSIZE / 10;
}
void FIX::DestroyFixMsgRes() {
	for (int i = 0; i < fixmsg.texts.size(); ++i)
		if (fixmsg.texts[i])SDL_DestroyTexture(fixmsg.texts[i]);
	fixmsg = {};
}



void TRAIN::训练(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked,
	Mapmsg& mapmsg, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af) {
	if (used_res(hcountry))已训回合++;
	if (已训回合 >= 单位集[aq.front().armynum - 1].训练回合数) {
		MAPLOCK_UNIQUE;
		m[unit.坐标.y][unit.坐标.x].army_num = aq.front().armynum;
		for (int i = unit.坐标.y - 2; i <= unit.坐标.y + 2 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = unit.坐标.x - 2; j <= unit.坐标.x + 2 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				if (aq.front().armynum == 9 && i == unit.坐标.y && j == unit.坐标.x)builded[i][j].humanhouse = true;
				if ((abs(i - unit.坐标.y) > 1 || abs(j - unit.坐标.x) > 1) && aq.front().armynum != 4)continue;
				else {
					lked[i][j].visit = true;
					lked[i][j].vised = true;
				}
			}
		}
		{//建筑产出与消耗统计//人口资源变化以后准备做成从主城和民房调出空闲平民，而不是从hc的总人口中调用了
			Army a = 单位集[aq.front().armynum - 1];
			a.坐标.x = unit.坐标.x;
			a.坐标.y = unit.坐标.y;
			a.坐标.num = 0;
			m[a.坐标.y][a.坐标.x].armyvalue++;
			MAPUNLOCK;
			hcountry.总单位.armynum[aq.front().armynum - 1]++;
			if (aq.front().armynum == 1)units.emplace_back(make_shared<民兵>(a, aq.front().teammask, af, unit.类功能.fri));
			else if (aq.front().armynum == 2)units.emplace_back(make_shared<士兵>(a, aq.front().teammask, af, unit.类功能.fri));
			else if (aq.front().armynum == 3)units.emplace_back(make_shared<骑兵>(a, aq.front().teammask, af, unit.类功能.fri));
			else if (aq.front().armynum == 4)units.emplace_back(make_shared<弓兵>(a, aq.front().teammask, af, unit.类功能.fri));
			else if (aq.front().armynum == 5)units.emplace_back(make_shared<工程队>(a, aq.front().teammask, af, unit.类功能.fri));
			else if (aq.front().armynum == 6)units.emplace_back(make_shared<攻城椎>(a, aq.front().teammask, af, unit.类功能.fri));
			else if (aq.front().armynum == 7)units.emplace_back(make_shared<攻城投石车>(a, aq.front().teammask, af, unit.类功能.fri));
			sets.setGameStatic_train(unit.类功能.fri - 1, 1);
		}
		已训回合 = 0;
		当前人数 = 0;
		waitmans = 0;
		累计资源 = { 0 };
		aq.pop();
		{
			string name = {};
			name = units[units.size() - 1]->return_unit().name;
			for (MTH mt : mantohouse) {
				TrainManMsg tmm = { mt.unitname,mt.homename,name };
				hcountry.trainedman.emplace_back(tmm);

			}
		}
		mantohouse.clear();
	}
	if (aq.empty()) {
		AddStation("待命");
		累计资源 = { 0 };
		DelStation("单位训练");
	}
}
void TRAIN::训练(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked,
	HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af) {
	if (used_res(hcountry))已训回合++;
	if (已训回合 >= 单位集[aq.front().armynum - 1].训练回合数) {
		MAPLOCK_UNIQUE;
		if ((equalRBP(ComingRBP, unit.坐标) || ComingRBP.num == -1) && m[unit.坐标.y][unit.坐标.x].army_num != 0)return;
		m[unit.坐标.y][unit.坐标.x].army_num = aq.front().armynum;
		for (int i = unit.坐标.y - 2; i <= unit.坐标.y + 2 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = unit.坐标.x - 2; j <= unit.坐标.x + 2 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				if (aq.front().armynum == 9 && i == unit.坐标.y && j == unit.坐标.x)builded[i][j].humanhouse = true;
				if ((abs(i - unit.坐标.y) > 1 || abs(j - unit.坐标.x) > 1) && aq.front().armynum != 4)continue;
				else {
					lked[i][j].visit = true;
					lked[i][j].vised = true;
				}
			}
		}
		{//建筑产出与消耗统计//人口资源变化以后准备做成从主城和民房调出空闲平民，而不是从hc的总人口中调用了
			Army a = 单位集[aq.front().armynum - 1];
			a.坐标.x = unit.坐标.x;
			a.坐标.y = unit.坐标.y;
			a.坐标.num = 0;
			m[a.坐标.y][a.坐标.x].armyvalue++;
			MAPUNLOCK;
			if (unit.类功能.fri == sets.returnSelfmask()) {
				sets.chatbar.PushChar(u8"单位训练完成:" + 单位集[aq.front().armynum - 1].name, 1, 0, a.坐标);
				musicer.playsound(8);
			}
			hcountry.总单位.armynum[aq.front().armynum - 1]++;
			if (aq.front().armynum == 1)units.emplace_back(make_shared<民兵>(a, ComingRBP, unit.类功能.fri));
			else if (aq.front().armynum == 2)units.emplace_back(make_shared<士兵>(a, ComingRBP, unit.类功能.fri));
			else if (aq.front().armynum == 3)units.emplace_back(make_shared<骑兵>(a, ComingRBP, unit.类功能.fri));
			else if (aq.front().armynum == 4)units.emplace_back(make_shared<弓兵>(a, ComingRBP, unit.类功能.fri));
			else if (aq.front().armynum == 5)units.emplace_back(make_shared<工程队>(a, ComingRBP, unit.类功能.fri));
			else if (aq.front().armynum == 6)units.emplace_back(make_shared<攻城椎>(a, ComingRBP, unit.类功能.fri));
			else if (aq.front().armynum == 7)units.emplace_back(make_shared<攻城投石车>(a, ComingRBP, unit.类功能.fri));
			sets.setGameStatic_train(unit.类功能.fri - 1, 1);
		}
		已训回合 = 0;
		当前人数 = 0;
		waitmans = 0;
		累计资源 = { 0 };
		aq.pop();
		{
			string name = {};
			name = units[units.size() - 1]->return_unit().name;
			for (MTH mt : mantohouse) {
				TrainManMsg tmm = { mt.unitname,mt.homename,name };
				hcountry.trainedman.emplace_back(tmm);

			}
		}
		mantohouse.clear();
	}
	if (aq.empty()) {
		AddStation("待命");
		DelStation("单位训练");
		累计资源 = { 0 };
	}
}
void  TRAIN::SetDrawTrainMsg(SDL_Renderer* rend, int mask) {
	vector<string> strs;
	if (unit.unit_num == 1) strs = { u8"民兵" };
	else if (unit.unit_num == 7) {
		if (unit.等级 >= 3) strs = { u8"民兵",u8"士兵",u8"骑兵",u8"弓兵" };
		else if (unit.等级 == 2) strs = { u8"民兵",u8"士兵",u8"骑兵" };
		else if (unit.等级 == 1) strs = { u8"民兵",u8"士兵" };
	}
	else if (unit.unit_num == 8) {
		if (unit.等级 >= 3) strs = { u8"工程队",u8"攻城椎",u8"攻城投石车" };
		else if (unit.等级 == 2) strs = { u8"工程队",u8"攻城椎" };
		else if (unit.等级 == 1) strs = { u8"工程队" };
	}
	for (int i = 0; i < strs.size(); ++i) {
		if (strs[i].empty())continue;
		SDL_Texture* text = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
		msgs.funcs[mask].texts.emplace_back(text);
		if (unit.unit_num == 8)msgs.funcs[mask].push({}, mask, i + 1 + 4);
		else msgs.funcs[mask].push({}, mask, i + 1);
	}
	trainmsg.textvalue = strs.size();
}
void  TRAIN::TestDrawTrainMsg(SDL_Renderer* rend, int mask) {
	vector<string> strs;
	if (unit.unit_num == 1) strs = { u8"民兵" };
	else if (unit.unit_num == 7) {
		if (unit.等级 >= 3) strs = { u8"民兵",u8"士兵",u8"骑兵",u8"弓兵" };
		else if (unit.等级 == 2) strs = { u8"民兵",u8"士兵",u8"骑兵" };
		else if (unit.等级 == 1) strs = { u8"民兵",u8"士兵" };
	}
	else if (unit.unit_num == 8) {
		if (unit.等级 >= 3) strs = { u8"工程队",u8"攻城椎",u8"攻城投石车" };
		else if (unit.等级 == 2) strs = { u8"工程队",u8"攻城椎" };
		else if (unit.等级 == 1) strs = { u8"工程队" };
	}
	if (trainmsg.textvalue == strs.size())return;
	for (int i = trainmsg.textvalue; i < strs.size(); ++i) {
		if (strs[i].empty())continue;
		SDL_Texture* text = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
		msgs.funcs[mask].texts.insert(msgs.funcs[mask].texts.begin() + i + 2, text);
		if (unit.unit_num == 8)msgs.funcs[mask].insert(i + 2, {}, mask, i + 1 + 4);
		else msgs.funcs[mask].insert(i + 2, {}, mask, i + 1);
	}
	trainmsg.textvalue = strs.size();
}
void  TRAIN::DrawTrainMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down, int mask) {
	if (msgs.funcs[mask].texts.size() <= 2)SetDrawTrainMsg(rend, mask);
	else TestDrawTrainMsg(rend, mask);
	rec.y += OSIZE / 10;
	for (int i = 2; i < msgs.funcs[mask].texts.size(); ++i) {
		msgs.funcs[mask].buttons[i].rect = { rec.x,rec.y,OSIZE,OSIZE / 4 };
		if (rec.y + msgs.funcs[mask].buttons[i].rect.h < top || rec.y > down)continue;
		SDL_Rect rect = msgs.funcs[mask].buttons[i].rect;
		if (msgs.funcs[mask].buttons[i].open)print_portion(rend, img_more_button[4], rect, top, down);
		else print_portion(rend, img_more_button[3], rect, top, down);
		int w = 0, h = 0;
		SDL_QueryTexture(msgs.funcs[mask].texts[i], NULL, NULL, &w, &h);
		rect.x += (rect.w - w) / 2;
		rect.y += (rect.h - h) / 2;
		rect.w = w; rect.h = h;
		print_portion(rend, msgs.funcs[mask].texts[i], rect, top, down);
		rec.y += rect.h;
	}
	rec.y += OSIZE / 10;
	DrawTrainUnitMsg(rend, rec, top, down, mask);
}
//单位训练详情绘制相关
void TRAIN::SetDrawTrainUnitMsg(SDL_Renderer* rend, int mask) {
	if (aq.empty())return;
	if (waitmans >= 单位集[aq.front().armynum - 1].人力)trainmsg.trainmsg.isTraining = true;
	vector<string>strs;
	if (trainmsg.trainmsg.isTraining) {
		strs = { u8"单位训练中...",
			单位集[aq.front().armynum - 1].name,
			u8"已训回合 " + to_string(已训回合) + u8" 所需回合:" + to_string(单位集[aq.front().armynum - 1].训练回合数),
			u8"累计消耗 食物 " + to_string(trainmsg.trainmsg.食物) + u8"  木材 " + to_string(trainmsg.trainmsg.木材),
			u8"         石材 " + to_string(trainmsg.trainmsg.石材) + u8"  贝壳 " + to_string(trainmsg.trainmsg.贝壳) };
	}
	else {
		strs = { u8"训练征兵中...",
			单位集[aq.front().armynum - 1].name,
			u8"当前人数 " + to_string(waitmans) + u8" 所需人数 " + to_string(单位集[aq.front().armynum - 1].人力) };
	}
	for (int i = 0; i < strs.size(); ++i) {
		if (strs[i].empty())continue;
		SDL_Texture* text = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
		trainmsg.texts.emplace_back(text);
	}
	{
		if (trainmsg.trainmsg.isTraining) {
			trainmsg.trainmsg.已训回合 = 已训回合;
			trainmsg.trainmsg.食物 = 累计资源.食物;
			trainmsg.trainmsg.木材 = 累计资源.木材;
			trainmsg.trainmsg.石材 = 累计资源.石材;
			trainmsg.trainmsg.贝壳 = 累计资源.贝壳;
		}
		else trainmsg.trainmsg.玩家方实到人数 = waitmans;
	}
	msgs.funcs[mask].push({}, mask, 10);
}
void TRAIN::TestDrawTrainUnitMsg(SDL_Renderer* rend, int mask) {
	if (aq.empty())return;
	if (waitmans >= 单位集[aq.front().armynum - 1].人力 && !trainmsg.trainmsg.isTraining) {
		for (int i = 0; i < trainmsg.texts.size(); ++i)if (trainmsg.texts[i])SDL_DestroyTexture(trainmsg.texts[i]);
		trainmsg.texts.clear();
		SetDrawTrainUnitMsg(rend, mask);
	}
	else {
		if (!trainmsg.trainmsg.isTraining) {
			if (trainmsg.trainmsg.玩家方实到人数 != waitmans) {
				trainmsg.trainmsg.玩家方实到人数 = waitmans;
				SDL_DestroyTexture(trainmsg.texts[2]);
				trainmsg.texts[2] = nullptr;
				while (!trainmsg.texts[2])SetTTFTexture(rend, sets.returnfont_O5(), &trainmsg.texts[2], u8"当前人数 " + to_string(waitmans) + u8" 所需人数 " + to_string(单位集[aq.front().armynum - 1].人力));
			}
		}
		else {
			if (trainmsg.trainmsg.已训回合 != 已训回合) {
				trainmsg.trainmsg.已训回合 = 已训回合;
				SDL_DestroyTexture(trainmsg.texts[2]);
				trainmsg.texts[2] = nullptr;
				while (!trainmsg.texts[2])SetTTFTexture(rend, sets.returnfont_O5(), &trainmsg.texts[2], u8"已训回合:" + to_string(已训回合) + u8"  所需回合:" + to_string(单位集[aq.front().armynum - 1].训练回合数));
			}
			if (trainmsg.trainmsg.食物 != 累计资源.食物 || trainmsg.trainmsg.木材 != 累计资源.木材) {
				trainmsg.trainmsg.食物 = 累计资源.食物;
				trainmsg.trainmsg.木材 = 累计资源.木材;
				SDL_DestroyTexture(trainmsg.texts[3]);
				trainmsg.texts[3] = nullptr;
				while (!trainmsg.texts[3])SetTTFTexture(rend, sets.returnfont_O5(), &trainmsg.texts[3], u8"累计消耗 食物 " + to_string(trainmsg.trainmsg.食物) + u8"  木材 " + to_string(trainmsg.trainmsg.木材));
			}
			if (trainmsg.trainmsg.石材 != 累计资源.石材 || trainmsg.trainmsg.贝壳 != 累计资源.贝壳) {
				trainmsg.trainmsg.石材 = 累计资源.石材;
				trainmsg.trainmsg.贝壳 = 累计资源.贝壳;
				SDL_DestroyTexture(trainmsg.texts[4]);
				trainmsg.texts[4] = nullptr;
				while (!trainmsg.texts[4])SetTTFTexture(rend, sets.returnfont_O5(), &trainmsg.texts[4], u8"         石材 " + to_string(trainmsg.trainmsg.石材) + u8"  贝壳 " + to_string(trainmsg.trainmsg.贝壳));
			}
		}
	}
}
void TRAIN::DrawTrainUnitMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down, int mask) {
	if (aq.empty()) { DestroyTrainMsgRes(); return; }
	if (trainmsg.texts.empty())SetDrawTrainUnitMsg(rend, mask);
	else TestDrawTrainUnitMsg(rend, mask);
	int value = 0;
	for (int i = 0; i < msgs.funcs[mask].buttons.size(); ++i)if (msgs.funcs[mask].buttons[i].secfunc >= 10) { value = i; break; }
	for (int n = 0; n < trainmsg.texts.size(); ++n) {
		if (rec.y + OSIZE / 5 < top || rec.y > down) {
			rec.y += OSIZE / 5;
			continue;
		}
		if (n == 1) {
			msgs.funcs[mask].buttons[value].rect = { 3 * OSIZE - OSIZE / 2,rec.y,OSIZE / 5,OSIZE / 5 };
			if (msgs.funcs[mask].buttons[value].open)print_portion(rend, img_more_button[17], msgs.funcs[mask].buttons[value].rect, top, down);
			else print_portion(rend, img_more_button[11], msgs.funcs[mask].buttons[value].rect, top, down);
		}
		SDL_Rect rect = rec;
		SDL_QueryTexture(trainmsg.texts[n], NULL, NULL, &rect.w, &rect.h);
		print_portion(rend, trainmsg.texts[n], rect, top, down);
		if (n == 1) {
			SDL_Rect r = rect;
			r.y = rec.y;
			r.x += rect.w + OSIZE / 10;
			if (r.y < top && r.y + OSIZE / 5 > top) {
				r.h = r.y + OSIZE / 5 - top;
				r.y = top;
			}
			else if (r.y + OSIZE / 5 > down && r.y < down)r.h = down - r.y;
			r.w = (3 * OSIZE - OSIZE / 2 - r.x);
			Drawrect(rend, r, { 0,0,0,255 }, false);
			if (已训回合) {
				r.w = r.w * 已训回合 / 单位集[aq.front().armynum - 1].训练回合数;
				Drawrect(rend, r, { 255,255,255,255 }, false);
			}
		}
		rec.y += rect.h;
	}
	rec.y += OSIZE / 10;
	if (rec.y > top && rec.y < down)Drawline(rend, 2, { 0,rec.y,0 }, { 3 * OSIZE - OSIZE / 4,rec.y,0 }, { 0,0,0,255 });
	rec.y += OSIZE / 10;
}
void  TRAIN::DestroyTrainMsgRes() {
	for (int i = 0; i < trainmsg.texts.size(); ++i)
		if (trainmsg.texts[i])SDL_DestroyTexture(trainmsg.texts[i]);
	int value = trainmsg.textvalue;
	trainmsg = {};
	trainmsg.textvalue = value;
}

void TRAIN::chargehuman(vector<shared_ptr<UNIT>>& units, HCountry& hcountry, bool player) {//训练人数达到条件执行
	if (FindStation("等待")) {
		if (waitmans == 单位集[aq.front().armynum - 1].人力) {
			for (int n = 0; n < 单位集[aq.front().armynum - 1].人力; ++n) {
				for (int m = units.size() - 1; m >= 0; --m) {
					if (units[m]->return_unit().类功能.kind == "单位" && units[m]->return_unit().other_id == unit.name &&
						equalRBP(units[m]->return_unit().坐标, unit.坐标) && units[m]->FindStation("训练")) {
						hcountry.总单位.armynum[units[m]->return_unit().unit_num - 1]--;
						units[m]->DestroyMsgRes();
						auto ping = dynamic_cast<MOVE*>(units[m].get());
						MTH mh;
						if (ping != nullptr) {
							mh = { units[m]->return_unit().name,ping->returnHI() };
							mantohouse.emplace_back(mh);
						}
						units.erase(units.begin() + m);
						break;
					}
				}
			}
			命令("单位训练");
			DelStation("等待");
		}
	}
}
void  TRAIN::addTrain(unitmsg um) {
	aq.push(um);
}
void TRAIN::addTrain(int unitmask) {
	unitmsg um;
	um.armynum = unitmask;
	aq.push(um);
	if (unit.类功能.fri == sets.returnSelfmask())sets.chatbar.PushChar("单位训练:" + 单位集[unitmask - 1].name, 1, 0, unit.坐标);
}
bool TRAIN::used_res(HCountry& hcountry) {
	int num = 0;
	bool b = true;
	if (abs(累计资源.食物) < abs(单位集[aq.front().armynum - 1].训练回合数 * 生产消耗集[aq.front().armynum + 8].食物)) {
		if (hcountry.库存资源.食物 + 生产消耗集[aq.front().armynum + 8].食物 < 0) {
			num = abs(hcountry.库存资源.食物);
			b = false;
		}
		else num = abs(生产消耗集[aq.front().armynum + 8].食物);
		if (abs(累计资源.食物 + num) > abs(单位集[aq.front().armynum - 1].训练回合数 * 生产消耗集[aq.front().armynum + 8].食物)) {
			hcountry.SetFood(-(abs(单位集[aq.front().armynum - 1].训练回合数 * 生产消耗集[aq.front().armynum + 8].食物) - 累计资源.食物));
			累计资源.食物 = abs(单位集[aq.front().armynum - 1].训练回合数 * 生产消耗集[aq.front().armynum + 8].食物);
		}
		else {
			hcountry.SetFood(-num);
			累计资源.食物 += num;
		}
	}
	num = 0;
	if (abs(累计资源.木材) < abs(单位集[aq.front().armynum - 1].训练回合数 * 生产消耗集[aq.front().armynum + 8].木材)) {
		if (hcountry.库存资源.木材 + 生产消耗集[aq.front().armynum + 8].木材 < 0) {
			num = abs(hcountry.库存资源.木材);
			b = false;
		}
		else num = abs(生产消耗集[aq.front().armynum + 8].木材);
		if (abs(累计资源.木材 + num) > abs(单位集[aq.front().armynum - 1].训练回合数 * 生产消耗集[aq.front().armynum + 8].木材)) {
			hcountry.SetWood(-(abs(单位集[aq.front().armynum - 1].训练回合数 * 生产消耗集[aq.front().armynum + 8].木材) - 累计资源.木材));
			累计资源.木材 = abs(单位集[aq.front().armynum - 1].训练回合数 * 生产消耗集[aq.front().armynum + 8].木材);
		}
		else {
			hcountry.SetWood(-num);
			累计资源.木材 += num;
		}
	}
	num = 0;
	if (abs(累计资源.石材) < abs(单位集[aq.front().armynum - 1].训练回合数 * 生产消耗集[aq.front().armynum + 8].石材)) {
		if (hcountry.库存资源.石材 + 生产消耗集[aq.front().armynum + 8].石材 < 0) {
			num = abs(hcountry.库存资源.石材);
			b = false;
		}
		else num = abs(生产消耗集[aq.front().armynum + 8].石材);
		if (abs(累计资源.石材 + num) > abs(单位集[aq.front().armynum - 1].训练回合数 * 生产消耗集[aq.front().armynum + 8].石材)) {
			hcountry.SetStone(-(abs(单位集[aq.front().armynum - 1].训练回合数 * 生产消耗集[aq.front().armynum + 8].石材) - 累计资源.石材));
			累计资源.石材 = abs(单位集[aq.front().armynum - 1].训练回合数 * 生产消耗集[aq.front().armynum + 8].石材);
		}
		else {
			hcountry.SetStone(-num);
			累计资源.石材 += num;
		}
	}
	num = 0;
	if (abs(累计资源.贝壳) < abs(单位集[aq.front().armynum - 1].训练回合数 * 生产消耗集[aq.front().armynum + 8].贝壳)) {
		if (hcountry.库存资源.贝壳 + 生产消耗集[aq.front().armynum + 8].贝壳 < 0) {
			num = abs(hcountry.库存资源.贝壳);
			b = false;
		}
		else num = abs(生产消耗集[aq.front().armynum + 8].贝壳);
		if (abs(累计资源.贝壳 + num) > abs(单位集[aq.front().armynum - 1].训练回合数 * 生产消耗集[aq.front().armynum + 8].贝壳)) {
			hcountry.SetMoney(-(abs(单位集[aq.front().armynum - 1].训练回合数 * 生产消耗集[aq.front().armynum + 8].贝壳) - 累计资源.贝壳));
			累计资源.贝壳 = abs(单位集[aq.front().armynum - 1].训练回合数 * 生产消耗集[aq.front().armynum + 8].贝壳);
		}
		else {
			hcountry.SetMoney(-num);
			累计资源.贝壳 += num;
		}
	}
	return b;
}
int  TRAIN::returnAQ() {
	return aq.size();
}
int  TRAIN::GetTrainMask()  { return aq.empty() ? 0 : aq.front().armynum; }
void TRAIN::AQClear(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (aq.empty())return;
	if (当前人数) {
		for (int i = 0; i < units.size(); ++i) {
			if (units[i]->return_unit().unit_num == 8 && units[i]->return_unit().类功能.kind == "单位" &&
				units[i]->return_unit().other_id == unit.name) {
				auto ping = dynamic_cast<MOVE*>(units[i].get());
				if (ping != nullptr) {
					if (units[i]->FindStation("训练")) {
						units[i]->DelStation("训练");
						changeman(-1, true);
					}
					else if (units[i]->FindStation("参军")) {
						units[i]->DelStation("参军");
					}
					ping->setbackhome(m, lked);
				}
				当前人数--;
			}
		}
	}
	if (当前人数) {
		hcountry.库存资源.食物 += abs(累计资源.食物 / 2);
		hcountry.库存资源.木材 += abs(累计资源.木材);
		hcountry.库存资源.石材 += abs(累计资源.石材);
		hcountry.库存资源.贝壳 += abs(累计资源.贝壳 / 2);
		for (MTH mt : mantohouse) {
			for (int i = 0; i < units.size(); ++i) {
				if (mt.homename == units[i]->return_unit().name && units[i]->return_unit().unit_num <= 2 && units[i]->return_unit().类功能.kind == "建筑") {
					Army a = 单位集[7];
					a.坐标 = unit.坐标;
					units.emplace_back(make_shared<平民>(a, 0, units, unit.类功能.fri));
					hcountry.总单位.armynum[7]++;
					hcountry.总人口.上限++;
					hcountry.总人口.总数++;
					hcountry.总人口.空闲++;
					units[i]->changeman(-1);
				}
			}
		}
	}
	当前人数 = 0;
	已训回合 = 0;
	累计资源 = { 0 };
	aq.pop();
	while (!aq.empty()) aq.pop();
	DelStation("单位训练");
	mantohouse.clear();
}
void TRAIN::AQPop(HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (aq.empty())return;
	if (当前人数) {
		for (int i = 0; i < units.size(); ++i) {
			if (units[i]->return_unit().unit_num == 8 && units[i]->return_unit().类功能.kind == "单位" &&
				units[i]->return_unit().other_id == unit.name) {
				if (units[i]->FindStation("训练")) {
					units[i]->DelStation("训练");
					changeman(-1, true);
				}
				else if (units[i]->FindStation("参军")) {
					units[i]->DelStation("参军");
				}
				当前人数--;
			}
		}
	}
	if (当前人数) {
		hcountry.库存资源.食物 += abs(累计资源.食物 / 2);
		hcountry.库存资源.木材 += abs(累计资源.木材);
		hcountry.库存资源.石材 += abs(累计资源.石材);
		hcountry.库存资源.贝壳 += abs(累计资源.贝壳 / 2);
		for (MTH mt : mantohouse) {
			for (int i = 0; i < units.size(); ++i) {
				if (mt.homename == units[i]->return_unit().name && units[i]->return_unit().unit_num <= 2 && units[i]->return_unit().类功能.kind == "建筑") {
					Army a = 单位集[7];
					a.坐标 = unit.坐标;
					units.emplace_back(make_shared<平民>(a, 0, units, unit.类功能.fri));
					hcountry.总单位.armynum[7]++;
					hcountry.总人口.上限++;
					hcountry.总人口.总数++;
					hcountry.总人口.空闲++;
					units[i]->changeman(-1);
				}
			}
		}
	}
	当前人数 = 0;
	已训回合 = 0;
	累计资源 = { 0 };
	aq.pop();
	if (aq.empty())DelStation("单位训练");
	mantohouse.clear();
}
//绘制单位坐标到集结点的直线路径
void TRAIN::DrawWay(SDL_Renderer* rend) {
	if (ComingRBP.num == -1)return;
	Drawline(rend, SIZE / 8, { sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2, sets.returnMapmsg().YD + (unit.坐标.y + sets.returnMapmsg().CPY) * SIZE + SIZE / 2 },
		{ sets.returnMapmsg().XD + (ComingRBP.x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2, sets.returnMapmsg().YD + (ComingRBP.y + sets.returnMapmsg().CPY) * SIZE + SIZE / 2 }, { 255,0,0,255 });
	if (sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE >= 3 * OSIZE - SIZE)
		Drawrect_change(rend, SIZE / 8, sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (unit.坐标.y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE, { 255,110,110,255 });
	if (sets.returnMapmsg().XD + (ComingRBP.x + sets.returnMapmsg().CPX) * SIZE >= 3 * OSIZE - SIZE)
		Drawrect_change(rend, SIZE / 8, sets.returnMapmsg().XD + (ComingRBP.x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (ComingRBP.y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE, { 255,110,110,255 });
}
//平民终点行为判断
bool TRAIN::equalHunams(vector<shared_ptr<UNIT>>& units) {
	if (aq.empty())return false;
	if (当前人数 < 单位集[aq.front().armynum - 1].人力)return true;
	else return false;
}
void TRAIN::sethumans() { 当前人数++; }
void TRAIN::delhumans() { 当前人数--; }
void TRAIN::sethumansOfplayer() { waitmans++; }
void TRAIN::setComingRBP(RBP rbp) { ComingRBP = rbp; }

void TRAIN::Save_func(ofstream& ofs) const {
	累计资源.Save(ofs);
	ComingRBP.Save(ofs);
	ofs.write((const char*)&已训回合, sizeof(已训回合));
	ofs.write((const char*)&当前人数, sizeof(当前人数));
	ofs.write((const char*)&waitmans, sizeof(waitmans));

	queue<unitmsg>qt = aq;
	size_t size = qt.size();
	ofs.write((const char*)&size, sizeof(size));
	for (int i = 0; i < size; ++i) {
		qt.front().Save(ofs);
		qt.pop();
	}
	size = mantohouse.size();
	ofs.write((const char*)&size, sizeof(size));
	for (const MTH& mth : mantohouse) mth.Save_func(ofs);

}
void TRAIN::Load_func(ifstream& ifs) {
	累计资源.Load(ifs);
	ComingRBP.Load(ifs);
	ifs.read((char*)&已训回合, sizeof(已训回合));
	ifs.read((char*)&当前人数, sizeof(当前人数));
	ifs.read((char*)&waitmans, sizeof(waitmans));

	size_t size;
	ifs.read((char*)&size, sizeof(size));
	for (int i = 0; i < size; ++i) {
		unitmsg um;
		um.Load(ifs);
		aq.push(um);
	}
	ifs.read((char*)&size, sizeof(size));
	mantohouse.resize(size);
	for (MTH& mth : mantohouse) mth.Load(ifs);
}



bool CLEAR::拆除() {
	if (unit.unit_num > 2 && unit.人力 != 0)return false;
	if (unit.类功能.gm + 1 == numOfgame) {
		unit.血量 -= 10;
		if (unit.血量 <= 0) {
			if(unit.类功能.fri==sets.returnSelfmask())musicer.playsound(14);
			AddStation("删除");
			return true;
		}
	}
	return false;
}
void CLEAR::拆除(vector<shared_ptr<UNIT>>& units) {
	if (unit.类功能.gm + 1 == numOfgame) {
		unit.血量 -= 10;
		if (unit.血量 <= 0) {
			AddStation("删除");			
			if (unit.类功能.fri == sets.returnSelfmask())musicer.playsound(14);
		}
	}
}
void CLEAR::SetDrawClearMsg(SDL_Renderer* rend) {
	vector<string>strs = { u8"建筑拆除中..." };
	for (int i = 0; i < strs.size(); ++i) {
		if (strs[i].empty())continue;
		SDL_Texture* text = nullptr;
		while (!text) SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
		texts.emplace_back(text);
	}
}
void CLEAR::DrawClearMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down) {
	if (!FindStation("拆除")) { DestroyClearMsgRes(); return; }
	if (texts.empty())SetDrawClearMsg(rend);
	rec.y += OSIZE / 10;
	for (int n = 0; n < texts.size(); ++n) {
		if (rec.y + OSIZE / 5 < top || rec.y > down) {
			rec.y += OSIZE / 5;
			continue;
		}
		SDL_Rect rect = rec;
		SDL_QueryTexture(texts[n], NULL, NULL, &rect.w, &rect.h);
		print_portion(rend, texts[n], rect, top, down);
		rec.y += rect.h;
	}
	rec.y += OSIZE / 10;
	if (rec.y > top && rec.y < down)Drawline(rend, 2, { 0,rec.y,0 }, { 3 * OSIZE - OSIZE / 4,rec.y,0 }, { 0,0,0,255 });
	rec.y += OSIZE / 10;
}
void CLEAR::DestroyClearMsgRes() { for (int i = 0; i < texts.size(); ++i) if (texts[i])SDL_DestroyTexture(texts[i]); texts.clear(); }



void CONSCRIPTION::征兵(vector<shared_ptr<UNIT>>units, HCountry& hcountry) {
	if (unit.类功能.kind != "建筑" || !FindStation("征兵"))return;
	bool b = false;
	while (1) {
		bool is = false;
		int distance, _num;
		for (int i = 0; i < units.size(); ++i) {
			if (units[i]->return_unit().类功能.kind == "单位" && units[i]->return_unit().unit_num == 8 && 
				(units[i]->FindStation("待命") || units[i]->FindStation("赴工") ||
				units[i]->FindStation("采集") || units[i]->FindStation("休息"))) {
				b = true;
				if (!is) {
					distance = abs(units[i]->return_unit().坐标.x - unit.坐标.x) + abs(units[i]->return_unit().坐标.y - unit.坐标.y);
					_num = i;
					is = true;
				}
				else {
					int dis = abs(units[i]->return_unit().坐标.x - unit.坐标.x) + abs(units[i]->return_unit().坐标.y - unit.坐标.y);
					if (dis < distance) {
						distance = dis;
						_num = i;
					}
				}
			}
		}
		if (!b)break;
		b = false;
		auto ping = dynamic_cast<平民*>(units[_num].get());
		if (ping->FindStation("赴工")) {
			ping->命令("参军", unit.坐标, unit.name);
			ping->DelStation("赴工");
			当前人数++;
		}
		else if (ping->FindStation("采集")) {
			ping->命令("参军", unit.坐标, unit.name);
			ping->DelStation("采集");
			当前人数++;
		}
		else if (ping->FindStation("待命") || ping->FindStation("休息")) {
			for (int j = 0; j < units.size(); ++j)
				if (equalRBP(ping->return_unit().坐标, units[j]->return_unit().坐标)) {
					units[j]->changeman(1);
					break;
				}
			ping->命令("参军", unit.坐标, unit.name);
			if (ping->FindStation("待命"))ping->DelStation("待命");
			else ping->DelStation("休息");
			当前人数++;
		}
		if (当前人数 == 单位集[aq.front().armynum - 1].人力) {
			命令("等待");
			DelStation("征兵");
			break;
		}
	}
}



void RECRUIT::招工(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	bool br = false;
	bool is = false;
	int distance, _num;
	for (int i = units.size() - 1; i >= 0; --i) {
		if (units[i]->return_unit().类功能.kind == "单位" && units[i]->return_unit().unit_num == 8 &&
			(units[i]->FindStation("待命") || units[i]->FindStation("赴工") ||
			units[i]->FindStation("采集") || units[i]->FindStation("休息"))) {
			br = true;
			if (!is) {
				distance = abs(units[i]->return_unit().坐标.x - unit.坐标.x) + abs(units[i]->return_unit().坐标.y - unit.坐标.y);
				_num = i;
				is = true;
			}
			else {
				int dis = abs(units[i]->return_unit().坐标.x - unit.坐标.x) + abs(units[i]->return_unit().坐标.y - unit.坐标.y);
				if (dis < distance) {
					distance = dis;
					_num = i;
				}
			}
		}
	}
	if (!br)return;
	if (units[_num]->FindStation("采集")) units[_num]->DelStation("采集");
	else if (units[_num]->FindStation("待命") || units[_num]->FindStation("休息")) {
		for (int i = 0; i < units.size(); ++i) {
			if (units[i]->return_unit().类功能.kind == "建筑" && equalRBP(units[_num]->return_unit().坐标, units[i]->return_unit().坐标)) {
				units[i]->changeman(1);
				break;
			}
		}
		if (units[_num]->FindStation("待命"))units[_num]->DelStation("待命");
		else units[_num]->DelStation("休息");
	}
	else if (units[_num]->FindStation("赴工")) units[_num]->DelStation("赴工");
	auto ping = dynamic_cast<平民*>(units[_num].get());
	ping->命令("赴职", unit.坐标, unit.name);
	isRecruit = true;
	if (unit.人力 == 0) {
		命令("等待");
		DelStation("待命");
	}
}
void RECRUIT::chargehuman(vector<vector<MAP>>& m, vector<shared_ptr<UNIT>>& units) {//这个在建筑对象里不用，对应功能在单位对象处实现
	for (auto& u : units) {
		if (u->return_unit().类功能.kind == "单位" && equalRBP(u->return_unit().坐标, unit.坐标) && u->return_unit().unit_num == 8 &&
			u->return_unit().other_id == unit.name && (u->FindStation("赴职"))) {
			changeman(1);
			命令("生产");
			DelStation("等待");
			auto ping = dynamic_cast<平民*>(u.get());
			if (ping != nullptr) {
				ping->命令("工作", { 0,0,-1 }, "");
			}
			MAPLOCK_GUARD;
			if (m[unit.坐标.y][unit.坐标.x].armyvalue > 0)m[unit.坐标.y][unit.坐标.x].armyvalue--;
			m[unit.坐标.y][unit.坐标.x].army_num = 0;
			isRecruit = false;
			break;
		}
	}
}
void RECRUIT::setisRecruit() { isRecruit = false; }
void RECRUIT::Save_func(ofstream& ofs) const { ofs.write((const char*)&isRecruit, sizeof(isRecruit)); }
void RECRUIT::Load_func(ifstream& ifs) { ifs.read((char*)&isRecruit, sizeof(isRecruit)); }


bool PACK_UP::chargeRBP(vector<vector<MAP>>& m, vector<shared_ptr<UNIT>>& units, RBP rbp, int min_num, int kind) {
	int num = 0;
	for (int i = rbp.y - 3; i <= rbp.y + 3 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
		if (i < 0)continue;
		for (int j = rbp.x - 3; j <= rbp.x + 3 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
			if (j < 0)continue;
			MAPLOCK_GUARD;
			if (m[i][j].build_num != 0 || (m[i][j].fri != unit.类功能.fri && m[i][j].army_num != 0) || m[i][j].buildingmsg.downOfbuild)return false;
			if (chargeDistance(rbp, { j,i,0 }, 1, 0)) {
				if (m[i][j].map_num == kind) {
					num++;
				}
			}
		}
	}
	if (num > min_num) return true;
	return false;
}
//遍历各个不相交住房聚落并得出其中心坐标
bool PACK_UP::chargeRBP(vector<vector<MAP>>& m, vector<vector<bool>> plants, vector<RBP>& ValueAndRBP, bool Is) {
	bool b = true;
	while (b) {
		RBP rbpt = {};
		bool brt = false;
		for (int i = 0; i < plants.size(); ++i) {
			for (int j = 0; j < plants[i].size(); ++j) {
				if (plants[i][j]) {
					rbpt = { j,i,0 };
					plants[i][j] = false;
					brt = true;
					break;
				}
			}
			if (brt)break;
		}
		queue<RBP>charge_rbp;
		charge_rbp.push(rbpt);
		int num = 1;
		int mul = 0;
		RBP rbp = { 0,0,0 };
		while (!charge_rbp.empty()) {
			RBP r = charge_rbp.front();
			charge_rbp.pop();
			MAPLOCK_GUARD;
			if (m[r.y][r.x].fri == unit.类功能.fri) {
				if (m[r.y][r.x].army_num == 8)rbp.num += 0.4;
				else if (m[r.y][r.x].army_num == 1)rbp.num += 1;
				else if (m[r.y][r.x].army_num == 2)rbp.num += 2;
				else if (m[r.y][r.x].army_num == 3)rbp.num += 2.7;
				else if (m[r.y][r.x].army_num == 4)rbp.num += 1.8;
				else if (m[r.y][r.x].army_num == 6)rbp.num += 5;
				else if (m[r.y][r.x].army_num == 7)rbp.num += 4.3;
				else if (m[r.y][r.x].build_num == 2)rbp.num += 3.0;
				else if (m[r.y][r.x].build_num == 3 || m[r.y][r.x].build_num == 4 ||
					m[r.y][r.x].build_num == 5 || m[r.y][r.x].build_num == 6) rbp.num += 2.5;
				else if (m[r.y][r.x].build_num == 7 || m[r.y][r.x].build_num == 8) {
					rbp.num += 3.6;
					rbp.num += Is ? 15 : 10;
				}
				else if (m[r.y][r.x].build_num == 9) {
					rbp.num += 4.8;
					rbp.num += Is ? 15 : 10;
				}
			}
			if (Is) {
				if (m[r.y][r.x].fri != unit.类功能.fri && m[r.y][r.x].fri != 0) {
					if (m[r.y][r.x].army_num == 8)rbp.num -= 0.4;
					else if (m[r.y][r.x].army_num == 1)rbp.num -= 1;
					else if (m[r.y][r.x].army_num == 2)rbp.num -= 2;
					else if (m[r.y][r.x].army_num == 3)rbp.num -= 2.7;
					else if (m[r.y][r.x].army_num == 4)rbp.num -= 1.8;
					else if (m[r.y][r.x].army_num == 6)rbp.num -= 5;
					else if (m[r.y][r.x].army_num == 7)rbp.num -= 4.3;
					else if (m[r.y][r.x].build_num == 2)rbp.num -= 3.0;
					else if (m[r.y][r.x].build_num == 3 || m[r.y][r.x].build_num == 4 ||
						m[r.y][r.x].build_num == 5 || m[r.y][r.x].build_num == 6) rbp.num -= 2.5;
					else if (m[r.y][r.x].build_num == 7 || m[r.y][r.x].build_num == 8) {
						rbp.num -= 3.6;
						rbp.num -= 15;
					}
					else if (m[r.y][r.x].build_num == 9) {
						rbp.num -= 4.8;
						rbp.num -= 15;
					}

				}
			}
			rbp.x += r.x;
			rbp.y += r.y;
			for (int i = r.y - 1; i <= r.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
				if (i < 0)continue;
				for (int j = r.x - 1; j <= r.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
					if (j < 0)continue;
					if (!plants[i][j])continue;
					if (m[i][j].map_num == 0 || m[i][j].map_num == 6)continue;
					if (plants[i][j]) {
						charge_rbp.push({ j,i,0 });
						num++;
						plants[i][j] = false;
					}
				}
			}
		}
		rbp.x /= num;
		rbp.y /= num;
		ValueAndRBP.emplace_back(rbp);
		bool br = false;
		for (int i = 0; i < plants.size(); ++i) {
			for (int j = 0; j < plants[i].size(); ++j) {
				if (plants[i][j]) {
					br = true;
					break;
				}
			}
			if (br)break;
		}
		if (!br)b = false;
	}
	return false;
}
//遍历住房分配坐标检测主城当前坐标是否和选定聚落中心坐标相通，是true
bool PACK_UP::chargeRBP(vector<vector<MAP>>& m, vector<vector<bool>> plants, RBP rbp, RBP end) {//民房群落的中心坐标可能不与已分配区块重叠，以后记得改
	queue<RBP>charge_rbp;
	charge_rbp.push(rbp);
	while (!charge_rbp.empty()) {
		RBP r = charge_rbp.front();
		charge_rbp.pop();
		for (int i = r.y - 1; i <= r.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = r.x - 1; j <= r.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				if (!plants[i][j])continue;
				if (m[i][j].map_num == 0 || m[i][j].map_num == 6)continue;
				if (equalRBP({ j,i,0 }, end))return true;
				if (plants[i][j]) {
					charge_rbp.push({ j,i,0 });
					plants[i][j] = false;
				}
			}
		}
	}
	return false;
}
//在中心坐标附近寻不到合适坐标时进行更仔细的搜索
vector<RBP> PACK_UP::chargeRBP(vector<vector<MAP>>& m, vector<vector<bool>> plants, RBP rbp) {
	queue<RBP>charge_rbp;
	charge_rbp.push(rbp);
	plants[rbp.y][rbp.x] = false;
	vector<RBP>places;
	while (!charge_rbp.empty()) {
		RBP r = charge_rbp.front();
		charge_rbp.pop();
		MAPLOCK_GUARD;
		if (m[r.y][r.x].fri == 0 && (m[r.y][r.x].map_num == 1 || m[r.y][r.x].map_num == 5))places.emplace_back(r);
		for (int i = r.y - 1; i <= r.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = r.x - 1; j <= r.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				if (!plants[i][j])continue;
				if (m[i][j].map_num == 0 || m[i][j].map_num == 6)continue;
				if (plants[i][j]) {
					charge_rbp.push({ j,i,0 });
					plants[i][j] = false;
				}
			}
		}
	}
	return places;
}

bool PACK_UP::chargeStation(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, bool warning) {
	if (unit.unit_num == 1) {
		for (int i = 0; i < units.size(); ++i) {
			if (equalRBP(units[i]->return_unit().坐标, unit.坐标) && units[i]->return_unit().类功能.kind == "建筑" && units[i]->return_unit().unit_num == 1) {
				auto ping = dynamic_cast<主城*>(units[i].get());
				if (ping != nullptr) {
					if (warning) {
						if (ping->returnAQ())ping->AQClear(m, lked, hcountry, units);
						if (ping->return待建列表())ping->BuildingClear(m, lked, hcountry, units);
						break;
					}
					else if (ping->returnAQ() || ping->return待建列表())
						return false;
				}
			}
		}
	}
	if (FindStation("升级")) {
		for (int i = 0; i < units.size(); ++i) {
			if (equalRBP(units[i]->return_unit().坐标, unit.坐标) && units[i]->return_unit().类功能.kind == "建筑" && units[i]->return_unit().unit_num == unit.unit_num) {
				auto ping = dynamic_cast<UPGARDE*>(units[i].get());
				if (ping != nullptr) {
					ping->upgardeStop(hcountry);
				}
			}
		}
	}
	if (FindStation("维修"))DelStation("维修");
	return true;
}
void PACK_UP::chargeMapStatue(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	vector<vector<bool>>& plants, Mapmsg& mapmsg, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {//记得把完全随机的选址改成近处优先
	for (int i = 0; i < houserbp.size(); ++i) {
		if (equalRBP(houserbp[i].msg.house, unit.坐标)) {
			if (!(bool)houserbp[i].msg.packup)return;
			else {
				if (hcountry.总单位.armynum[8] + hcountry.总单位.armynum[9] > 1) {
					houserbp[i].msg.packup = false;
					return;
				}
			}
		}
	}
	//资源地形1，2，3，4、
	//血量低逃跑
	//建筑数到达一定程度压到敌方阵前
	int reskind = 0;
	for (int i = 0; i < houserbp.size(); ++i) {
		if (equalRBP(houserbp[i].msg.house, unit.坐标)) {
			reskind = houserbp[i].msg.housekind;
			break;
		}
	}
	bool bp, bf, bm, br; bp = bf = bm = br = false;
	if (reskind == 1) bp = true;
	if (reskind == 2) bf = true;
	if (reskind == 3) bm = true;
	if (reskind == 4) br = true;
	if (bp || bf || bm || br) {
		vector<RBP>places;
		for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
			for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (lked[i][j].vised) {
					MAPLOCK_GUARD;
					if (m[i][j].map_num == 1 && m[i][j].army_num == 0 && m[i][j].build_num == 0 && !m[i][j].buildingmsg.downOfbuild) {
						RBP rbp;
						rbp = { j,i,1 };
						places.emplace_back(rbp);
					}
				}
			}
		}
		if (bp) {
			while (!places.empty()) {
				int num = rand() % places.size();
				if (chargeRBP(m, units, places[num], 4, 1) && chargeStation(m, lked, hcountry, units)) {
					end = places[num];
					end.num = 1;
					AddStation("收起");
					return;
				}
				else {
					places.erase(places.begin() + num);
				}
			}
		}
		if (bf) {
			while (!places.empty()) {
				int num = rand() % places.size();
				if (chargeRBP(m, units, places[num], 4, 2) && chargeStation(m, lked, hcountry, units)) {
					end = places[num];
					end.num = 2;
					AddStation("收起");
					return;
				}
				else {
					places.erase(places.begin() + num);
				}
			}
		}
		if (bm) {
			while (!places.empty()) {
				int num = rand() % places.size();
				if (chargeRBP(m, units, places[num], 3, 3) && chargeStation(m, lked, hcountry, units)) {
					end = places[num];
					end.num = 3;
					AddStation("收起");
					return;
				}
				else {
					places.erase(places.begin() + num);
				}
			}
		}
		if (br) {
			while (!places.empty()) {
				int num = rand() % places.size();
				if (chargeRBP(m, units, places[num], 2, 4) && chargeStation(m, lked, hcountry, units)) {
					end = places[num];
					end.num = 4;
					AddStation("收起");
					return;
				}
				else {
					places.erase(places.begin() + num);
				}
			}
		}
	}
}
void PACK_UP::chargeStatueOfMaincity(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	vector<vector<bool>>& plants, Mapmsg& mapmsg, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	cntOfpackupMaincity++;
	//被敌军包围时收起逃生
	//检测我方民房群，搬到哨塔和兵营更多的群落
	{
		double valueOfself = 0;
		double valueOfenemy = 0;
		for (int i = unit.坐标.y - 3; i < unit.坐标.y + 3 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = unit.坐标.x - 3; j < unit.坐标.x + 3 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				MAPLOCK_GUARD;
				if (m[i][j].fri != unit.类功能.fri) {
					if (m[i][j].army_num == 8)valueOfenemy += 0.4;
					else if (m[i][j].army_num == 1)valueOfenemy += 1;
					else if (m[i][j].army_num == 2)valueOfenemy += 2;
					else if (m[i][j].army_num == 3)valueOfenemy += 2.7;
					else if (m[i][j].army_num == 4)valueOfenemy += 1.8;
					else if (m[i][j].army_num == 6)valueOfenemy += 5;
					else if (m[i][j].army_num == 7)valueOfenemy += 4.3;
					else if (m[i][j].build_num == 2)valueOfenemy += 3.0;
					else if (m[i][j].build_num == 3 || m[i][j].build_num == 4 || m[i][j].build_num == 5 || m[i][j].build_num == 6) valueOfenemy += 2.5;
					else if (m[i][j].build_num == 7 || m[i][j].build_num == 8) valueOfenemy += 3.6;
					else if (m[i][j].build_num == 9) valueOfenemy += 4.8;
				}
			}
		}
		for (int i = unit.坐标.y - 4; i < unit.坐标.y + 4 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = unit.坐标.x - 4; j < unit.坐标.x + 4 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				MAPLOCK_GUARD;
				if (m[i][j].fri == unit.类功能.fri) {
					if (m[i][j].army_num == 8)valueOfenemy += 0.4;
					else if (m[i][j].army_num == 1)valueOfenemy += 1;
					else if (m[i][j].army_num == 2)valueOfenemy += 2;
					else if (m[i][j].army_num == 3)valueOfenemy += 2.7;
					else if (m[i][j].army_num == 4)valueOfenemy += 1.8;
					else if (m[i][j].army_num == 6)valueOfenemy += 5;
					else if (m[i][j].army_num == 7)valueOfenemy += 4.3;
					else if (m[i][j].build_num == 2)valueOfenemy += 3.0;
					else if (m[i][j].build_num == 3 || m[i][j].build_num == 4 || m[i][j].build_num == 5 || m[i][j].build_num == 6) valueOfenemy += 2.5;
					else if (m[i][j].build_num == 7 || m[i][j].build_num == 8) valueOfenemy += 3.6;
					else if (m[i][j].build_num == 9) valueOfenemy += 4.8;
				}
			}
		}
		if (valueOfself < valueOfenemy && unit.血量 / 0.7 < unit.上限血量) {
			vector<RBP>ValueAndRBP;
			chargeRBP(m, plants, ValueAndRBP, true);
			RBP rbp = { 0,0,-1 };
			int place = 0;
			for (int i = 0; i < ValueAndRBP.size(); ++i) {
				if (rbp.num == -1) {
					rbp = ValueAndRBP[i];
					continue;
				}
				if (ValueAndRBP[i].num > rbp.num) rbp = ValueAndRBP[i];
			}
			if (!chargeRBP(m, plants, unit.坐标, rbp)) {
				vector<RBP>places;
				for (int i = rbp.y - 3; i <= rbp.y + 3 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
					if (i < 0)continue;
					for (int j = rbp.x - 3; j <= rbp.x + 3 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
						if (j < 0)continue;
						MAPLOCK_GUARD;
						if ((m[i][j].map_num == 1 || m[i][j].map_num == 5) && m[i][j].fri == 0) {
							RBP rbpt = { j,i,0 };
							places.emplace_back(rbpt);
						}
					}
				}
				while (!places.empty()) {
					int num = rand() % places.size();
					int sizeOfplace = 0;
					for (int i = places[num].y - 3; i <= places[num].y + 3 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
						if (i < 0)continue;
						for (int j = places[num].x - 3; j <= places[num].x + 3 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
							if (j < 0)continue;
							if (equalRBP({ j,i,0 }, places[num]))continue;
							MAPLOCK_GUARD;
							if (m[i][j].fri == unit.类功能.fri && m[i][j].army_num != 0) sizeOfplace++;
							if (m[i][j].fri == unit.类功能.fri && m[i][j].build_num != 0) sizeOfplace++;
						}
					}
					if (sizeOfplace >= 8 && chargeStation(m, lked, hcountry, units, true)) {
						end = places[num];
						end.num = 1;
						AddStation("收起");
						return;
					}
					else {
						places.erase(places.begin() + num);
					}
				}
				places = chargeRBP(m, plants, rbp);
				while (!places.empty()) {
					int num = rand() % places.size();
					int sizeOfplace = 0;
					for (int i = places[num].y - 3; i <= places[num].y + 3 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
						if (i < 0)continue;
						for (int j = places[num].x - 3; j <= places[num].x + 3 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
							if (j < 0)continue;
							if (equalRBP({ j,i,0 }, places[num]))continue;
							MAPLOCK_GUARD;
							if (m[i][j].fri == unit.类功能.fri && m[i][j].army_num != 0) sizeOfplace++;
							if (m[i][j].fri == unit.类功能.fri && m[i][j].build_num != 0) sizeOfplace++;
						}
					}
					if (sizeOfplace >= 4 && chargeStation(m, lked, hcountry, units)) {
						end = places[num];
						end.num = 1;
						AddStation("收起");
						return;
					}
					else {
						places.erase(places.begin() + num);
					}
				}
			}
		}
	}
	if (cntOfpackupMaincity % 4 == 0) {//每n会合检测一次//调试的时候改了条件，记得结束时改回去
		vector<RBP>ValueAndRBP;
		chargeRBP(m, plants, ValueAndRBP, false);
		RBP rbp = {};
		int place = 0;
		for (int i = 0; i < ValueAndRBP.size(); ++i) {
			if (rbp.num == -1) {
				rbp = ValueAndRBP[i];
				continue;
			}
			if (ValueAndRBP[i].num > rbp.num) rbp = ValueAndRBP[i];
		}
		if (!chargeRBP(m, plants, unit.坐标, rbp)) {
			vector<RBP>places;
			for (int i = rbp.y - 4; i <= rbp.y + 4 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
				if (i < 0)continue;
				for (int j = rbp.x - 4; j <= rbp.x + 4 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
					if (j < 0)continue;
					MAPLOCK_GUARD;
					if ((m[i][j].map_num == 1 || m[i][j].map_num == 5) && m[i][j].fri == 0) {
						RBP rbpt = { j,i,0 };
						places.emplace_back(rbpt);
					}
				}
			}
			while (!places.empty()) {
				int num = rand() % places.size();
				int sizeOfplace = 0;
				for (int i = places[num].y - 2; i <= places[num].y + 2 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
					if (i < 0)continue;
					for (int j = places[num].x - 2; j <= places[num].x + 2 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
						if (j < 0)continue;
						if (equalRBP({ j,i,0 }, places[num]))continue;
						MAPLOCK_GUARD;
						if (m[i][j].map_num == 1 || m[i][j].map_num == 5) sizeOfplace++;
					}
				}
				if (sizeOfplace >= 12) {
					end = places[num];
					end.num = 1;
					AddStation("收起");
					return;
				}
				else {
					places.erase(places.begin() + num);
				}
			}
			places = chargeRBP(m, plants, rbp);
			while (!places.empty()) {
				int num = rand() % places.size();
				int sizeOfplace = 0;
				for (int i = places[num].y - 2; i <= places[num].y + 2 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
					if (i < 0)continue;
					for (int j = places[num].x - 2; j <= places[num].x + 2 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
						if (j < 0)continue;
						if (equalRBP({ j,i,0 }, places[num]))continue;
						MAPLOCK_GUARD;
						if (m[i][j].map_num == 1 || m[i][j].map_num == 5) sizeOfplace++;
					}
				}
				if (sizeOfplace >= 8) {
					end = places[num];
					end.num = 1;
					AddStation("收起");
					return;
				}
				else {
					places.erase(places.begin() + num);
				}
			}
		}
	}
}
void PACK_UP::chargeSelfHuman(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (unit.人力 == 0) {
		int mans = 0;
		for (auto& u : units) {
			if (u->return_unit().类功能.kind == "单位" && u->return_unit().unit_num == 8) {
				auto ping = dynamic_cast<MOVE*>(u.get());
				if (ping != nullptr) {
					if (ping->returnHI() == unit.name) {
						if (ping->FindStation("采集")) {
							ping->setbackhome(m, lked);
							ping->DelStation("采集");
							human_empty = true;
							break;
						}
						else if (ping->FindStation("工作")) {
							for (int i = 0; i < units.size(); ++i) {
								if (units[i]->return_unit().类功能.kind == "建筑" && equalRBP(ping->return_unit().坐标, units[i]->return_unit().坐标) &&
									units[i]->return_unit().name == ping->return_unit().other_id) {
									units[i]->changeman(-1);
									if (units[i]->return_unit().人力 == 0) {
										units[i]->命令("待命");
										units[i]->DelStation("生产");
									}
									break;
								}
							}
							ping->setbackhome(m, lked);
							human_empty = true;
							break;
						}
						else if (ping->FindStation("赴工")) {
							ping->DelStation("赴工");
							ping->setbackhome(m, lked);
							human_empty = true;
							break;
						}
						else if (ping->FindStation("赴职")) {
							for (int i = 0; i < units.size(); ++i) {
								if (units[i]->return_unit().类功能.kind == "建筑" && units[i]->return_unit().name == ping->return_unit().other_id) {
									if (units[i]->return_unit().人力 == 0) {
										units[i]->命令("待命");
										units[i]->DelStation("等待");
									}
									else {
										auto pingt = dynamic_cast<RECRUIT*>(units[i].get());
										if (pingt != nullptr)pingt->setisRecruit();
									}
									break;
								}
							}
							ping->setbackhome(m, lked);
							ping->DelStation("赴职");
							human_empty = true;
							break;
						}
						else if (ping->FindStation("休息") && !equalRBP(ping->return_unit().坐标, unit.坐标)) {
							ping->setbackhome(m, lked);
							ping->DelStation("休息");
							human_empty = true;
							break;
						}
						mans++;
						if (mans >= 2)break;
					}
				}
			}
		}
	}
}
void PACK_UP::chargeSelfHumanOfMaincity(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (abs(unit.人力) < (3 + (unit.等级 - 1) * 2) / 2) {
		if (nowhuman == 0) nowhuman = (3 + (unit.等级 - 1) * 2) / 2 - abs(unit.人力);
		if (nowhuman <= 0) {
			human_empty = true;
			return;
		}
		for (auto& u : units) {
			if (nowhuman <= 0) {
				human_empty = true;
				return;
			}
			if (u->return_unit().类功能.kind == "单位" && u->return_unit().unit_num == 8 && !u->FindStation("搬家")) {
				auto ping = dynamic_cast<MOVE*>(u.get());
				if (ping != nullptr) {
					if (ping->returnHI() == unit.name) {
						if (ping->FindStation("采集")) {
							ping->setbackhome(m, lked);
							ping->DelStation("采集");
							nowhuman--;
						}
						else if (ping->FindStation("工作")) {
							for (int i = 0; i < units.size(); ++i) {
								if (units[i]->return_unit().类功能.kind == "建筑" && equalRBP(ping->return_unit().坐标, units[i]->return_unit().坐标) &&
									units[i]->return_unit().name == ping->return_unit().other_id) {
									units[i]->changeman(-1);
									if (units[i]->return_unit().人力 == 0) {
										units[i]->命令("待命");
										units[i]->DelStation("生产");
									}
									break;
								}
							}
							ping->setbackhome(m, lked);
							ping->DelStation("工作");
							nowhuman--;
						}
						else if (ping->FindStation("赴工")) {
							ping->setbackhome(m, lked);
							ping->DelStation("赴工");
							nowhuman--;
						}
						else if (ping->FindStation("赴职")) {
							for (int i = 0; i < units.size(); ++i) {
								if (units[i]->return_unit().类功能.kind == "建筑" && units[i]->return_unit().name == ping->return_unit().other_id) {
									if (units[i]->return_unit().人力 == 0) {
										units[i]->命令("待命");
										units[i]->DelStation("待命");
									}
									else {
										auto ping = dynamic_cast<RECRUIT*>(units[i].get());
										if (ping != nullptr)ping->setisRecruit();
									}
									break;
								}
							}
							ping->setbackhome(m, lked);
							ping->DelStation("赴职");
							nowhuman--;
						}
						else if (ping->FindStation("休息") &&
							!equalRBP(ping->return_unit().坐标, unit.坐标)) {
							ping->setbackhome(m, lked);
							ping->DelStation("休息");
							nowhuman--;
						}
						else if (ping->FindStation("休息") &&
							equalRBP(ping->return_unit().坐标, unit.坐标)) {
							ping->AddStation("搬家");
							ping->DelStation("休息");
							nowhuman--;
						}
					}
				}
			}
		}
	}
}
bool PACK_UP::chargeSelfHuman_player(vector<vector<MAP>>& m, vector<shared_ptr<UNIT>>& units) {
	nowhuman = 0;
	for (int i = 0; i < units.size(); ++i) {
		if (equalRBP(unit.坐标, units[i]->return_unit().坐标) && units[i]->return_unit().unit_num == 8 &&
			units[i]->return_unit().类功能.kind == "单位" && (units[i]->FindStation("休息") || units[i]->FindStation("搬家")))
			nowhuman++;
	}
	if (nowhuman)return true;
	return false;
}
void PACK_UP::收起(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, Mapmsg& mapmsg,
	vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<vector<bool>>& countryway) {
	if (numOfgame == unit.类功能.gm + 1) {
		if (!human_empty)chargeSelfHuman(m, lked, hcountry, units);
		if (PACK_UP::拆除(true)) {
			int human = 0;
			for (int i = units.size() - 1; i >= 0; --i) {
				auto ping = dynamic_cast<平民*>(units[i].get());
				if (ping != nullptr)
					if (ping->return_unit().类功能.kind == "单位" && equalRBP(ping->returnROOT(), unit.坐标) &&
						equalRBP(ping->return_unit().坐标, unit.坐标) && ping->FindStation("休息")) {
						human++;
						units.erase(units.begin() + i);
						hcountry.总单位.armynum[7]--;
					}
			}
			Army a = 单位集[9];
			a.坐标.x = unit.坐标.x;
			a.坐标.y = unit.坐标.y;
			a.坐标.num = 0;
			hcountry.总单位.armynum[9]++;
			units.emplace_back(make_shared<民房工程队>(a, end, human, unit.类功能.fri));
		}
		unit.类功能.gm++;
	}
}
void PACK_UP::收起(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<vector<bool>>& countryway) {}
bool PACK_UP::拆除(bool b) {
	if (unit.类功能.gm + 1 == numOfgame) {
		if (unit.血量 - 10 <= 0 && ((unit.人力 == 0 && unit.unit_num == 2) ||
			(abs(unit.人力) < (3 + (unit.等级 - 1) * 2) / 2 && unit.unit_num == 1))) {
			return false;
		}
		unit.血量 -= 10;
		if (unit.血量 <= 0) return true;
	}
	return false;
}

void PACK_UP::pack_up_Stop(vector<shared_ptr<UNIT>>& units) {
	DelStation("收起");
	end = {};
	nowhuman = 0;
	human_empty = false;
	noAgain = false;
	cntOfpackupMaincity = 0;
	for (int i = 0; i < units.size(); ++i) {
		if (equalRBP(unit.坐标, units[i]->return_unit().坐标) && units[i]->return_unit().unit_num == 8 && units[i]->return_unit().类功能.kind == "单位") {
			auto ping = dynamic_cast<MOVE*>(units[i].get());
			if (ping != nullptr) {
				if (ping->returnHI() == unit.name) {
					ping->AddStation("休息");
				}
			}
		}
	}
}

void PACK_UP::SetDrawPackupMsg(SDL_Renderer* rend) {
	vector<string>str = { u8"建筑收起中..." + (string)(nowhuman ? "" : u8"(缺少人力)"),
		u8"当前人数 " + to_string(nowhuman) };
	for (int i = 0; i < str.size(); ++i) {
		if (str[i].empty())continue;
		SDL_Texture* text = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &text, str[i]);
		packupmsg.texts.emplace_back(text);
	}
	{
		packupmsg.packupmsg.当前人数 = nowhuman;
		packupmsg.packupmsg.have = nowhuman ? true : false;
	}
}
void PACK_UP::TestDrawPackupMsg(SDL_Renderer* rend) {
	if (packupmsg.packupmsg.have != (nowhuman ? true : false)) {
		packupmsg.packupmsg.have = nowhuman ? true : false;
		SDL_DestroyTexture(packupmsg.texts[0]);
		packupmsg.texts[0] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &packupmsg.texts[0], u8"建筑收起中..." + (string)(nowhuman ? "" : u8"(缺少人力)"));
	}
	if (packupmsg.packupmsg.当前人数 != nowhuman) {
		packupmsg.packupmsg.当前人数 = nowhuman;
		SDL_DestroyTexture(packupmsg.texts[1]);
		packupmsg.texts[1] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &packupmsg.texts[1], u8"当前人数 " + to_string(nowhuman));
	}
}
void PACK_UP::DrawPackupMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down) {
	if (!FindStation("收起")) { DestroyPackupMsgRes(); return; }
	if (packupmsg.texts.empty())SetDrawPackupMsg(rend);
	else TestDrawPackupMsg(rend);
	rec.y += OSIZE / 10;
	for (int n = 0; n < packupmsg.texts.size(); ++n) {
		if (rec.y + OSIZE / 5 < top || rec.y > down) {
			rec.y += OSIZE / 5;
			continue;
		}
		SDL_Rect rect = rec;
		SDL_QueryTexture(packupmsg.texts[n], NULL, NULL, &rect.w, &rect.h);
		print_portion(rend, packupmsg.texts[n], rect, top, down);
		rec.y += rect.h;
	}
	rec.y += OSIZE / 10;
	if (rec.y > top && rec.y < down)Drawline(rend, 2, { 0,rec.y,0 }, { 3 * OSIZE - OSIZE / 4,rec.y,0 }, { 0,0,0,255 });
	rec.y += OSIZE / 10;
}
void PACK_UP::DestroyPackupMsgRes() {
	for (int i = 0; i < packupmsg.texts.size(); ++i)
		if (packupmsg.texts[i])SDL_DestroyTexture(packupmsg.texts[i]);
	packupmsg = {};
}

RBP PACK_UP::returnEND() { return end; }
void PACK_UP::SetPackup(RBP rbp) {
	end = rbp;
	end.num = 1;
	AddStation("收起");
}

void PACK_UP::Save_func(ofstream& ofs) const {
	ofs.write((const char*)&rp, sizeof(rp));
	ofs.write((const char*)&nowhuman, sizeof(nowhuman));
	ofs.write((const char*)&human_empty, sizeof(human_empty));
	ofs.write((const char*)&noAgain, sizeof(noAgain));
	ofs.write((const char*)&cntOfpackupMaincity, sizeof(cntOfpackupMaincity));
	end.Save(ofs);
}
void PACK_UP::Load_func(ifstream& ifs) {
	ifs.read((char*)&rp, sizeof(rp));
	ifs.read((char*)&nowhuman, sizeof(nowhuman));
	ifs.read((char*)&human_empty, sizeof(human_empty));
	ifs.read((char*)&noAgain, sizeof(noAgain));
	ifs.read((char*)&cntOfpackupMaincity, sizeof(cntOfpackupMaincity));
	end.Load(ifs);
}



void AMULET::GetRecruiting_Guards(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, bool all) {
	if (unit.unit_num == 9) {
		int value = 0;
		if (all) value = unit.上限人力 - unit.人力;
		else if (unit.人力 == 0)value = 1;
		while (value) {
			int mask = -1;
			int dire = INT_MAX;
			int kind = 0;
			if (hcountry.总人口.空闲) {
				for (int i = 0; i < units.size(); ++i) {
					if (units[i]->Test_kind() == 1 && units[i]->Test_mask() == 8 && units[i]->FindStation("休息")) {
						int value = astar_find.AStar_Search(unit.unit_num, m, lked, units[i]->return_unit().坐标, unit.坐标).size();
						if (value == 0)continue;
						if (value < dire) {
							dire = value;
							mask = i;
						}
					}
				}
				kind = 1;
			}
			else if (hcountry.总人口.劳作) {
				for (int i = 0; i < units.size(); ++i) {
					if (units[i]->Test_kind() == 1 && units[i]->Test_mask() == 8 && (units[i]->FindStation("采集") || units[i]->FindStation("赴工"))) {
						int value = astar_find.AStar_Search(unit.unit_num, m, lked, units[i]->return_unit().坐标, unit.坐标).size();
						if (value == 0)continue;
						if (value < dire) {
							dire = value;
							mask = i;
						}
					}
				}
				kind = 2;
			}
			else {
				for (int i = 0; i < units.size(); ++i) {
					if (units[i]->Test_kind() == 1 && units[i]->Test_mask() == 8 && units[i]->FindStation("工作")) {
						int value = astar_find.AStar_Search(unit.unit_num, m, lked, units[i]->return_unit().坐标, unit.坐标).size();
						if (value == 0)continue;
						if (value < dire) {
							dire = value;
							mask = i;
						}
					}
				}
				kind = 3;
			}
			if (mask != -1) {
				units[mask]->Goto(m, lked, unit.坐标, units);
				if (kind == 3 && !units[mask]->FindStation("工作")) {
					for (int i = 0; i < units.size(); ++i) {
						if (units[i]->Test_kind() == 2 && equalRBP(units[mask]->return_unit().坐标, units[i]->return_unit().坐标) &&
							units[i]->return_unit().name == units[mask]->return_unit().other_id) {
							units[i]->changeman(-1);
							if (units[i]->return_unit().人力 == 0) {
								units[i]->命令("待命");
								units[i]->DelStation("生产");
							}
							break;
						}
					}
				}
			}
			value--;
		}
	}
	else {
		int value = 0;
		if (abs(attackgm - numOfgame) <= 2) value = unit.上限人力 - unit.人力;
		while (value) {
			int mask = -1;
			int dire = INT_MAX;
			int kind = 0;
			if (hcountry.总人口.空闲) {
				for (int i = 0; i < units.size(); ++i) {
					if (units[i]->Test_kind() == 1 && units[i]->Test_mask() == 8 && units[i]->FindStation("休息")) {
						int value = astar_find.AStar_Search(unit.unit_num, m, lked, units[i]->return_unit().坐标, unit.坐标).size();
						if (value == 0)continue;
						if (value < dire) {
							dire = value;
							mask = i;
						}
					}
				}
				kind = 1;
			}
			else if (hcountry.总人口.劳作) {
				for (int i = 0; i < units.size(); ++i) {
					if (units[i]->Test_kind() == 1 && units[i]->Test_mask() == 8 && (units[i]->FindStation("采集") || units[i]->FindStation("赴工"))) {
						int value = astar_find.AStar_Search(unit.unit_num, m, lked, units[i]->return_unit().坐标, unit.坐标).size();
						if (value == 0)continue;
						if (value < dire) {
							dire = value;
							mask = i;
						}
					}
				}
				kind = 2;
			}
			else {
				for (int i = 0; i < units.size(); ++i) {
					if (units[i]->Test_kind() == 1 && units[i]->Test_mask() == 8 && units[i]->FindStation("工作")) {
						int value = astar_find.AStar_Search(unit.unit_num, m, lked, units[i]->return_unit().坐标, unit.坐标).size();
						if (value == 0)continue;
						if (value < dire) {
							dire = value;
							mask = i;
						}
					}
				}
				kind = 3;
			}
			if (mask != -1) {
				units[mask]->Goto(m, lked, unit.坐标, units);
				if (kind == 3 && !units[mask]->FindStation("工作")) {
					for (int i = 0; i < units.size(); ++i) {
						if (units[i]->Test_kind() == 2 && equalRBP(units[mask]->return_unit().坐标, units[i]->return_unit().坐标) &&
							units[i]->return_unit().name == units[mask]->return_unit().other_id) {
							units[i]->changeman(-1);
							if (units[i]->return_unit().人力 == 0) {
								units[i]->命令("待命");
								units[i]->DelStation("生产");
							}
							break;
						}
					}
				}
			}
			value--;
		}
	}
}
void AMULET::Dismiss_Guards(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (unit.unit_num == 9) {
		int value = unit.人力 - 1;
		for (int i = 0; i < units.size(); ++i) {
			if (units[i]->Test_kind() == 1 && units[i]->Test_mask() == 8 && units[i]->Test_rbp(unit.坐标) && units[i]->FindStation("驻扎")) {
				auto ping = dynamic_cast<STATIONED*>(units[i].get());
				if (ping) {
					ping->TidyingUp(m, units);
					ping->setbackhome(m, lked);
					value--;
					if (value == 0)break;
				}
			}
		}
	}
	else {

	}
}



RBP MOVE::逃跑坐标(vector<vector<MAP>>& m) {
	vector<RBP> rbp;
	RBP runway = { 0,0,-1 };
	for (int i = unit.坐标.y - 1; i <= unit.坐标.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
		if (i < 0)continue;
		for (int j = unit.坐标.x - 1; j <= unit.坐标.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
			if (j < 0)continue;
			MAPLOCK_GUARD;
			if ((m[i][j].army_num != 8 || m[i][j].build_num >= 7) && m[i][j].fri != unit.类功能.fri) {
				RBP r = { j,i,0 };
				rbp.emplace_back(r);
			}
		}
	}
	double x = 0, y = 0;
	for (RBP r : rbp) {
		x += r.x;
		y += r.y;
	}
	x /= rbp.size();
	y /= rbp.size();
	{
		runway = { x > unit.坐标.x ? -1 : x < unit.坐标.x ? 1 : 0,
			y > unit.坐标.y ? -1 : y < unit.坐标.y ? 1 : 0 ,0 };
		(runway.x * 8 + unit.坐标.x >= 0 && runway.x * 8 + unit.坐标.x < sets.returnMapmsg().MAPSIZEX &&
			runway.y * 8 + unit.坐标.y >= 0 && runway.y * 8 + unit.坐标.y < sets.returnMapmsg().MAPSIZEY) ?
			runway = { runway.x * 8 + unit.坐标.x ,runway.y * 8 + unit.坐标.y ,0 } :
			runway = 根;
	}
	return runway;
}
void MOVE::looking(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, Mapmsg& lm) {
	if (Lookedothernum > 2) {
		vector<RBP>places;
		for (int i = unit.坐标.y - 2; i <= unit.坐标.y + 2 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = unit.坐标.x - 2; j <= unit.坐标.x + 2 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				RBP rbp;
				MAPLOCK_GUARD;
				if (m[i][j].army_num == 0 && m[i][j].map_num != 6) {
					rbp = { j,i,0 };
					places.emplace_back(rbp);
				}
			}
		}
		while (!places.empty()) {
			int num = rand() % places.size();
			if (!chargeDistance(unit.坐标, end, 3, 0)) {
				places.erase(places.begin() + num);
				continue;
			}
			vector<RBP>v1 = astar.AStar_Search(m, lked, unit.坐标, places[num], 0);
			vector<RBP>v2 = astar.AStar_Search(m, lked, places[num], end, 0);
			if (!v1.empty() || !v2.empty()) {
				WAY.clear();
				for (RBP rbp : v2) WAY.emplace_back(rbp);
				for (RBP rbp : v1) WAY.emplace_back(rbp);
				Lookedothernum = 0;
				break;
			}
			else places.erase(places.begin() + num);
		}
		return;
	}
}
int MOVE::Get_MoveValue() { return 行动点数; }
void MOVE::SetDrawBasicMsg(SDL_Renderer* rend) {
	vector<string> strs = { GetShortName(unit.name),
		u8"坐标 (" + to_string(unit.坐标.x + 1) + u8"," + to_string(unit.坐标.y + 1) + u8")" + u8" 阵营 " + to_string(unit.类功能.fri),
		u8"等级 " + to_string(unit.等级),
		u8"血量 " + to_string(unit.血量) + u8"/" + to_string(unit.上限血量),
		u8"攻击 " + to_string(unit.攻击) + u8" 攻击距离 " + to_string(unit.攻击距离) + u8" 防御 " + to_string(unit.防御),
		u8"人力 " + to_string(abs(unit.人力)),
		u8"住房 " + (string)(home_id.empty() ? "--" : GetShortName(home_id)) + "(" + (string)(根.num == -1 ? u8"--,--" : (to_string(根.x + 1) + u8"," + to_string(根.y + 1))) + u8")",
		u8"行动点数 " + to_string(行动点数),
		u8"产耗 食物 " + ((unit.产耗.食物 >= 0 ? u8"+" : u8"") + to_string(unit.产耗.食物)) + u8"  木材" + ((unit.产耗.木材 >= 0 ? u8"+" : u8"") + to_string(unit.产耗.木材)),
		u8"     石材 " + ((unit.产耗.石材 >= 0 ? u8"+" : u8"") + to_string(unit.产耗.石材)) + u8"  贝壳" + ((unit.产耗.贝壳 >= 0 ? u8"+" : u8"") + to_string(unit.产耗.贝壳)),
		u8"当前状态:" + getAllWhattodo() };
	for (int i = 0; i < strs.size(); ++i) {
		if (strs[i].empty())continue;
		SDL_Texture* text = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
		msgs.texts.emplace_back(text);
	}
}
void MOVE::TestDrawMsg(SDL_Renderer* rend, int mod) {
	if (msgs.Tests.攻击 != unit.攻击 || msgs.Tests.防御 != unit.防御) {
		msgs.Tests.攻击 = unit.攻击;
		msgs.Tests.防御 = unit.防御;
		SDL_DestroyTexture(msgs.simpletexts[0]);
		msgs.simpletexts[0] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &msgs.simpletexts[0], msgs.Tests.name + u8" 攻击" + to_string(unit.攻击) + u8" 防御" + to_string(unit.防御));

		if (msgs.texts.size() >= 5) {
			SDL_DestroyTexture(msgs.texts[4]);
			msgs.texts[4] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[4], u8"攻击 " + to_string(unit.攻击) + u8" 攻击距离 " + to_string(unit.攻击距离) + u8" 防御 " + to_string(unit.防御)); 
		}
	}
	if (msgs.Tests.血量 != unit.血量 || msgs.Tests.上限血量 != unit.上限血量) {
		msgs.Tests.血量 = unit.血量;
		msgs.Tests.上限血量 = unit.上限血量;
		SDL_DestroyTexture(msgs.simpletexts[1]);
		msgs.simpletexts[1] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &msgs.simpletexts[1], u8"血量 " + to_string(unit.血量) + u8"/" + to_string(unit.上限血量));

		if (msgs.texts.size() >= 4) {
			SDL_DestroyTexture(msgs.texts[3]);
			msgs.texts[3] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[3], u8"血量 " + to_string(unit.血量) + u8"/" + to_string(unit.上限血量));
		}
	}
	if (msgs.Tests.食物 != unit.产耗.食物 || msgs.Tests.木材 != unit.产耗.木材) {
		msgs.Tests.食物 = unit.产耗.食物;
		msgs.Tests.木材 = unit.产耗.木材;
		SDL_DestroyTexture(msgs.simpletexts[2]);
		msgs.simpletexts[2] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &msgs.simpletexts[2],
			u8"食物 " + (string)(unit.产耗.食物 > 0 ? u8"+" : u8"") + to_string(unit.产耗.食物) +
			u8" 木材 " + (string)(unit.产耗.木材 > 0 ? u8"+" : u8"") + to_string(unit.产耗.木材));

		if (msgs.texts.size() >= 9) {
			SDL_DestroyTexture(msgs.texts[8]);
			msgs.texts[8] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[8],
				u8"产耗 食物 " + ((unit.产耗.食物 >= 0 ? u8"+" : u8"") + to_string(unit.产耗.食物)) +
				u8" 木材 " + ((unit.产耗.木材 >= 0 ? u8"+" : u8"") + to_string(unit.产耗.木材)));
		}
	}
	if (msgs.Tests.石材 != unit.产耗.石材 || msgs.Tests.贝壳 != unit.产耗.贝壳) {
		msgs.Tests.石材 = unit.产耗.石材;
		msgs.Tests.贝壳 = unit.产耗.贝壳;
		SDL_DestroyTexture(msgs.simpletexts[3]);
		msgs.simpletexts[3] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &msgs.simpletexts[3],
			u8"石材 " + (string)(unit.产耗.石材 > 0 ? u8"+" : u8"") + to_string(unit.产耗.石材) +
			u8" 贝壳 " + (string)(unit.产耗.贝壳 > 0 ? u8"+" : u8"") + to_string(unit.产耗.贝壳));

		if (msgs.texts.size() >= 10) {
			SDL_DestroyTexture(msgs.texts[9]);
			msgs.texts[9] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[9],
				u8"     石材 " + ((unit.产耗.石材 >= 0 ? u8"+" : u8"") + to_string(unit.产耗.石材)) +
				u8" 贝壳 " + ((unit.产耗.贝壳 >= 0 ? u8"+" : u8"") + to_string(unit.产耗.贝壳)));
		}
	}
	if (mod) {
		if (!equalRBP(msgs.Tests.place, unit.坐标)) {
			msgs.Tests.place = unit.坐标;
			SDL_DestroyTexture(msgs.texts[1]);
			msgs.texts[1] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[1], u8"坐标 （" + to_string(unit.坐标.x + 1) + u8"," + to_string(unit.坐标.y + 1) + u8"）" + u8" 阵营 " + to_string(unit.类功能.fri));
		}
		if (unit.类功能.kind == "建筑" && msgs.Tests.等级 != unit.等级) {
			msgs.Tests.等级 = unit.等级;
			SDL_DestroyTexture(msgs.texts[2]);
			msgs.texts[2] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[2], u8"等级 " + to_string(unit.等级));
		}
		if (msgs.Tests.人力 != unit.人力) {
			msgs.Tests.人力 = unit.人力;
			SDL_DestroyTexture(msgs.texts[5]);
			msgs.texts[5] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[5], u8"人力 " + to_string(abs(unit.人力)) + u8"/" + to_string(abs(unit.上限人力)));
		}
		if (msgs.Tests.home != home_id || !equalRBP(msgs.Tests.homeplace, 根)) {
			msgs.Tests.home = home_id;
			msgs.Tests.homeplace = 根;
			SDL_DestroyTexture(msgs.texts[6]);
			msgs.texts[6] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[6], u8"住房 " + (string)(home_id.empty() ? "--" : GetShortName(home_id)) + " (" + (string)(根.num == -1 ? u8"--,--" : (to_string(根.x + 1) + u8"," + to_string(根.y + 1))) + u8")");
		}
		if (msgs.Tests.actionvalue != 行动点数) {
			msgs.Tests.actionvalue = 行动点数;
			SDL_DestroyTexture(msgs.texts[7]);
			msgs.texts[7] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[7], u8"行动点数 " + to_string(行动点数));
		}
		if (msgs.Tests.state != getAllWhattodo()) {
			msgs.Tests.state = getAllWhattodo();
			SDL_DestroyTexture(msgs.texts[10]);
			msgs.texts[10] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[10], u8"状态:" + getAllWhattodo());
		}

	}
}
bool MOVE::移动(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players) {
	if (end.x < 0 || end.y < 0 || end.x >= sets.returnMapmsg().MAPSIZEX || end.y >= sets.returnMapmsg().MAPSIZEY) {
		end = {};
		WAY.clear();
		ClearWhattodo();
		return false;
	}
	{
		MAPLOCK_UNIQUE;
		if ((WAY.empty() && (end.x != unit.坐标.x || end.y != unit.坐标.y) && end.num != -1) || (!WAY.empty() &&
			(m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].map_num == 6 || m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].map_num == 0 ||
				((m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].army_num != 0 || m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].build_num != 0) &&
					m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].fri != unit.类功能.fri)))) {
			MAPUNLOCK;
			WAY = astar.AStar_Search_AllLook(unit.unit_num, m, unit.坐标, end);
		}
		{ MAPUNLOCKED MAPUNLOCK; }
	}
	if (WAY.empty()) {
		MAPLOCK_GUARD;
		if (m[end.y][end.x].army_num != 0 && !equalRBP(end, unit.坐标))Lookedothernum++;
		return false;
	}
	MAPLOCK_UNIQUE;
	if (行动点数 - m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].price >= 0) {
		if (m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].map_num == 6 || m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].map_num == 0) {
			WAY.clear();
			AddStation("待命");
			return false;
		}
		if (m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].build_num != 0 && m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].fri != unit.类功能.fri) {
			AddStation("待命");
			return false;
		}
		if (m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].army_num != 0) {
			AddStation("待命");
			return false;
		}
		if (m[unit.坐标.y][unit.坐标.x].armyvalue > 0)m[unit.坐标.y][unit.坐标.x].armyvalue--;
		if (!m[unit.坐标.y][unit.坐标.x].armyvalue) {
			m[unit.坐标.y][unit.坐标.x].army_num = 0;
			if (m[unit.坐标.y][unit.坐标.x].build_num == 0)m[unit.坐标.y][unit.坐标.x].fri = 0;
		}
		unit.坐标.x = WAY[WAY.size() - 1].x;
		unit.坐标.y = WAY[WAY.size() - 1].y;
		m[unit.坐标.y][unit.坐标.x].armyvalue++;
		m[unit.坐标.y][unit.坐标.x].army_num = unit.unit_num;
		m[unit.坐标.y][unit.坐标.x].fri = unit.类功能.fri;
		if (unit.unit_num == 3) {
			if (m[unit.坐标.y][unit.坐标.x].map_num == 1 || m[unit.坐标.y][unit.坐标.x].map_num == 5)ImpackMask = true;
			else ImpackMask = false;
		}
		if (m[unit.坐标.y][unit.坐标.x].buildingmsg.downOfbuild && !sets.testCampTrue(m[unit.坐标.y][unit.坐标.x].buildingmsg.frimask, unit.类功能.fri)) {
			MAPUNLOCK;
			AttackBuildingPlace(m, players);
		}
		else MAPUNLOCK;
		MAPLOCK_UNIQUE;
		行动点数 -= m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].price;
		MAPUNLOCK;
		WAY.pop_back();
		if (equalRBP(unit.坐标, end)) {
			end = { 0,0,-1 };
			WAY.clear();
			return true;
		}
	}
	{ MAPUNLOCKED MAPUNLOCK; }
	return false;
}
bool MOVE::移动(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, Mapmsg& mapmsg, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<shared_ptr<PLAYERMESSAGE>>& players) {//追击，移动，逃跑，***目前只做了移动***
	if (end.x < 0 || end.y < 0 || end.x >= sets.returnMapmsg().MAPSIZEX || end.y >= sets.returnMapmsg().MAPSIZEY) {
		end = {};
		WAY.clear();
		ClearWhattodo();
		return false;
	}
	looking(m, lked, houserbp, mapmsg);
	{
		MAPLOCK_UNIQUE;
		if ((WAY.empty() && (end.x != unit.坐标.x || end.y != unit.坐标.y) && end.num != -1) || (!WAY.empty() &&
			(m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].map_num == 6 || m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].map_num == 0 ||
				((m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].army_num != 0 || m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].build_num != 0) &&
					m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].fri != unit.类功能.fri)))) {
			MAPUNLOCK;
			WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
		}
		{ MAPUNLOCKED MAPUNLOCK; }
	}
	if (WAY.empty()) {
		MAPLOCK_GUARD;
		if (m[end.y][end.x].army_num != 0 && !equalRBP(end, unit.坐标))Lookedothernum++;
		return false;
	}
	MAPLOCK_UNIQUE;
	if (行动点数 - m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].price >= 0) {
		MAPUNLOCK;
		MAPLOCK_UNIQUE;
		if (m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].map_num == 6 || m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].map_num == 0) {
			WAY.clear();
			return false;
		}
		if (m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].fri != 0 && !sets.testCampTrue(m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].fri, unit.类功能.fri)) {
			WAY.clear();
			return false;
		}
		if (m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].army_num != 0 && (equalRBP(WAY[WAY.size() - 1], end) &&
			!(FindStation("回家") || FindStation("赴职") || FindStation("参军") ||
				(FindStation("移动") && m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].build_num > 6 && m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].fri == unit.类功能.fri)))) {
			MAPUNLOCK;
			Lookedothernum++;
			if (Lookedothernum > 3) {
				WAY.clear();
				WAY = astar.AStar_Search_ToAttack_AI(unit.unit_num, m, lked, unit.坐标, end);
			}
			return false;
		}
		if (m[unit.坐标.y][unit.坐标.x].armyvalue > 0) m[unit.坐标.y][unit.坐标.x].armyvalue--;
		if (!m[unit.坐标.y][unit.坐标.x].armyvalue) {
			m[unit.坐标.y][unit.坐标.x].army_num = 0;
			if (m[unit.坐标.y][unit.坐标.x].build_num == 0)m[unit.坐标.y][unit.坐标.x].fri = 0;
		}
		unit.坐标.x = WAY[WAY.size() - 1].x;
		unit.坐标.y = WAY[WAY.size() - 1].y;
		m[unit.坐标.y][unit.坐标.x].armyvalue++;
		m[unit.坐标.y][unit.坐标.x].army_num = unit.unit_num;
		m[unit.坐标.y][unit.坐标.x].fri = unit.类功能.fri;
		if (m[unit.坐标.y][unit.坐标.x].buildingmsg.downOfbuild && !sets.testCampTrue(m[unit.坐标.y][unit.坐标.x].buildingmsg.frimask, unit.类功能.fri)) {
			MAPUNLOCK;
			AttackBuildingPlace(m, players);
		}
		else MAPUNLOCK;
		{
			MAPLOCK_UNIQUE;
			if (unit.unit_num == 3) {
				if (m[unit.坐标.y][unit.坐标.x].map_num == 1 || m[unit.坐标.y][unit.坐标.x].map_num == 5)ImpackMask = true;
				else ImpackMask = false;
			}
			行动点数 -= m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].price;
			MAPUNLOCK;
		}
		for (int i = unit.坐标.y - 2; i <= unit.坐标.y + 2 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = unit.坐标.x - 2; j <= unit.坐标.x + 2 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				if (abs(i - unit.坐标.y) == 2 || abs(j - unit.坐标.x) == 2) {
					if (unit.unit_num == 4) {
						lked[i][j].visit = true;
						lked[i][j].vised = true;
					}
					else continue;
				}
				lked[i][j].visit = true;
				lked[i][j].vised = true;
			}
		}
		WAY.pop_back();
		if (equalRBP(unit.坐标, end)) {
			if (FindStation("赴工") || FindStation("赴职") || FindStation("赴役") ||
				FindStation("参军") || FindStation("寻址") || FindStation("回家") ||
				FindStation("会和") || FindStation("离开") ||
				FindStation("集合") || FindStation("巡逻"))return true;
			if (FindStation("逃跑") && equalRBP(end, 根) && unit.unit_num == 8) {
				for (auto& u : units) {
					if (u->return_unit().类功能.kind == "建筑" && equalRBP(u->return_unit().坐标, 根) &&
						(u->return_unit().unit_num == 1 || u->return_unit().unit_num == 2)) {
						u->changeman(1);
						命令("待命");//赴工地点的特殊处理
						MAPLOCK_GUARD;
						m[unit.坐标.y][unit.坐标.x].army_num = 0;
						break;
					}
				}
			}
			else if (!FindStation("探索") && !FindStation("巡逻") && !FindStation("追击")) {
				WAY.clear();
				AddStation("驻守");
			}
			end = { 0,0,-1 };
			WAY.clear();
			return true;
		}
	} 
	{ MAPUNLOCKED MAPUNLOCK; }
	return false;
}
bool MOVE::移动(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<shared_ptr<PLAYERMESSAGE>>& players) {//追击，移动，逃跑，***目前只做了移动***
	{
		MAPLOCK_UNIQUE;
		if ((WAY.empty() && (end.x != unit.坐标.x || end.y != unit.坐标.y) && end.num != -1) || (!WAY.empty() &&
			(m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].map_num == 6 || m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].map_num == 0 ||
				((m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].army_num != 0 || m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].build_num != 0) &&
					m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].fri != unit.类功能.fri)))) {
			MAPUNLOCK;
			WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
		}
		{ MAPUNLOCKED MAPUNLOCK; }
	}
	if (WAY.empty()) {
		MAPLOCK_GUARD;
		if (m[end.y][end.x].army_num != 0 && !equalRBP(end, unit.坐标))Lookedothernum++;
		return false;
	}
	MAPLOCK_UNIQUE;
	if (行动点数 - m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].price >= 0) {
		MAPUNLOCK;
		MAPLOCK_UNIQUE;
		if (m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].map_num == 6 || m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].map_num == 0) {
			WAY.clear();
			return false;
		}
		if (m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].fri != 0 && !sets.testCampTrue(m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].fri, unit.类功能.fri)) {
			WAY.clear();
			return false;
		}
		if (m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].army_num != 0 && (equalRBP(WAY[WAY.size() - 1], end) &&
			!(FindStation("回家") || FindStation("赴职") || FindStation("参军") || (FindStation("移动") && unit.类功能.moretodo[0] == "驻扎")))) {
			MAPUNLOCK;
			Lookedothernum++;
			if (Lookedothernum > 3) {
				WAY.clear();
				if (!FindStation("赴击"))WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
				else WAY = astar.AStar_Search_ToAttack(unit.unit_num, m, lked, unit.坐标, end);
			}
			return false;
		}
		if (m[unit.坐标.y][unit.坐标.x].armyvalue > 0)m[unit.坐标.y][unit.坐标.x].armyvalue--;
		if (!m[unit.坐标.y][unit.坐标.x].armyvalue) {
			m[unit.坐标.y][unit.坐标.x].army_num = 0;
			if (m[unit.坐标.y][unit.坐标.x].build_num == 0)m[unit.坐标.y][unit.坐标.x].fri = 0;
		}
		unit.坐标.x = WAY[WAY.size() - 1].x;
		unit.坐标.y = WAY[WAY.size() - 1].y;
		m[unit.坐标.y][unit.坐标.x].armyvalue++;
		m[unit.坐标.y][unit.坐标.x].army_num = unit.unit_num;
		m[unit.坐标.y][unit.坐标.x].fri = unit.类功能.fri;
		if (m[unit.坐标.y][unit.坐标.x].buildingmsg.downOfbuild && !sets.testCampTrue(m[unit.坐标.y][unit.坐标.x].buildingmsg.frimask, unit.类功能.fri)) {
			MAPUNLOCK;
			AttackBuildingPlace(m, players);
		}
		else MAPUNLOCK;
		{
			MAPLOCK_UNIQUE;
			if (unit.unit_num == 3) {
				if (m[unit.坐标.y][unit.坐标.x].map_num == 1 || m[unit.坐标.y][unit.坐标.x].map_num == 5)ImpackMask = true;
				else ImpackMask = false;
			}
			行动点数 -= m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].price;
			for (int i = unit.坐标.y - 2; i <= unit.坐标.y + 2 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
				if (i < 0)continue;
				for (int j = unit.坐标.x - 2; j <= unit.坐标.x + 2 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
					if (j < 0)continue;
					if (abs(i - unit.坐标.y) == 2 || abs(j - unit.坐标.x) == 2) {
						if (unit.unit_num == 4) {
							lked[i][j].visit = true;
							lked[i][j].vised = true;
							m[i][j].vised = true;
						}
						else continue;
					}
					lked[i][j].visit = true;
					lked[i][j].vised = true;
					m[i][j].vised = true;
				}
			}
			MAPUNLOCK;
		}
		WAY.pop_back();
		if (equalRBP(unit.坐标, end)) {
			if (FindStation("赴工") || FindStation("赴职") || FindStation("赴役") ||
				FindStation("参军") || FindStation("寻址") || FindStation("回家") ||
				FindStation("会和") || FindStation("离开"))return true;
			if (FindStation("逃跑") && equalRBP(end, 根) && unit.unit_num == 8) {
				for (auto& u : units) {
					if (u->return_unit().类功能.kind == "建筑" && equalRBP(u->return_unit().坐标, 根) &&
						(u->return_unit().unit_num == 1 || u->return_unit().unit_num == 2)) {
						u->changeman(1);
						命令("待命");//赴工地点的特殊处理
						MAPLOCK_GUARD;
						m[unit.坐标.y][unit.坐标.x].army_num = 0;
						break;
					}
				}
			}
			else if (!FindStation("探索") && unit.类功能.moretodo.empty()) {
				WAY.clear();
				if (unit.unit_num == 8) AddStation("采集");
				else AddStation("驻守");
			}
			end = { 0,0,-1 };
			WAY.clear();
			return true;
		}
		else if (chargeNeighboringRBP(unit.坐标, end) && FindStation("赴击")) {
			end = { 0,0,-1 };
			WAY.clear();
			return true;
		}
	}
	{ MAPUNLOCKED MAPUNLOCK; }
	return false;
}
void MOVE::printWay(SDL_Renderer* rend) {
	if (WAY.empty())return;
	if (sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE >= 3 * SIZE)
		Drawrect_change(rend, 10, sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (unit.坐标.y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE, { 255,255,255,255 });
	if (sets.returnMapmsg().XD + (WAY[0].x + sets.returnMapmsg().CPX) * SIZE >= 3 * SIZE)
		Drawrect_change(rend, 10, sets.returnMapmsg().XD + (WAY[0].x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (WAY[0].y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE, { 255,255,255,255 });
	for (int i = WAY.size() - 1; i >= 1; --i) {
		if (i == WAY.size() - 1)
			if (sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2 >= 3 * SIZE && sets.returnMapmsg().XD + (WAY[i].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2 >= 3 * SIZE)
				Drawline(rend, 10, { sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2, sets.returnMapmsg().YD + (unit.坐标.y + sets.returnMapmsg().CPY) * SIZE + SIZE / 2 },
					{ sets.returnMapmsg().XD + (WAY[i].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2, sets.returnMapmsg().YD + (WAY[i].y + sets.returnMapmsg().CPY) * SIZE + SIZE / 2 }, { 0,255,0,255 });
		if (sets.returnMapmsg().XD + (WAY[i].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2 >= 3 * SIZE && sets.returnMapmsg().XD + (WAY[i - 1].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2 >= 3 * SIZE)
			Drawline(rend, 10, { sets.returnMapmsg().XD + (WAY[i].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2, sets.returnMapmsg().YD + (WAY[i].y + sets.returnMapmsg().CPY) * SIZE + SIZE / 2 },
				{ sets.returnMapmsg().XD + (WAY[i - 1].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2, sets.returnMapmsg().YD + (WAY[i - 1].y + sets.returnMapmsg().CPY) * SIZE + SIZE / 2 }, { 0,255,0,255 });
	}
}
//绘制路径
void MOVE::DrawWay(SDL_Renderer* rend) {
	if (WAY.empty())return;
	if (sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE >= 3 * OSIZE - SIZE)
		Drawrect_change(rend, SIZE / 8, sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (unit.坐标.y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE, { 110,255,110,255 });
	if (sets.returnMapmsg().XD + (WAY[0].x + sets.returnMapmsg().CPX) * SIZE >= 3 * OSIZE - SIZE)
		Drawrect_change(rend, SIZE / 8, sets.returnMapmsg().XD + (WAY[0].x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (WAY[0].y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE, { 110,255,110,255 });
	for (int i = WAY.size() - 1; i >= 1; --i) {
		if (i == WAY.size() - 1)
			if (sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2 >= 3 * OSIZE - SIZE && sets.returnMapmsg().XD + (WAY[i].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2 >= 3 * OSIZE - SIZE)
				Drawline(rend, SIZE / 8, { sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2, sets.returnMapmsg().YD + (unit.坐标.y + sets.returnMapmsg().CPY) * SIZE + SIZE / 2 },
					{ sets.returnMapmsg().XD + (WAY[i].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2, sets.returnMapmsg().YD + (WAY[i].y + sets.returnMapmsg().CPY) * SIZE + SIZE / 2 }, { 0,255,0,255 });
		if (sets.returnMapmsg().XD + (WAY[i].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2 >= 3 * OSIZE - SIZE && sets.returnMapmsg().XD + (WAY[i - 1].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2 >= 3 * OSIZE - SIZE)
			Drawline(rend, SIZE / 8, { sets.returnMapmsg().XD + (WAY[i].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2, sets.returnMapmsg().YD + (WAY[i].y + sets.returnMapmsg().CPY) * SIZE + SIZE / 2 },
				{ sets.returnMapmsg().XD + (WAY[i - 1].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2, sets.returnMapmsg().YD + (WAY[i - 1].y + sets.returnMapmsg().CPY) * SIZE + SIZE / 2 }, { 0,255,0,255 });
	}
}
bool MOVE::chargeWAY(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP rbp) {
	if (astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp).empty())return false;
	return true;
}
void MOVE::命令(string order, RBP rbp, string id, vector<vector<MAP>> m) {
	if (FindStation(order))return;
	AddStation(order);
	if (unit.unit_num == 8 && !FindStation("采集") && !FindStation("工作") && !FindStation("赴职") &&
		!FindStation("赴工") && !FindStation("参军") && !FindStation("训练")) {
		unit.坐标.num = 0;
	}
	if (rbp.num != -1) end = rbp;
	if (order == "逃跑")逃跑坐标(m);
	if (!id.empty()) {
		unit.other_id = id;
		WAY.clear();
	}
	if (order == "参军" || order == "赴职")WAY.clear();
	if (order == "回家" && rbp.num == -1)end = 根;//回去一看家没了直接删除国籍去当野人
}
bool MOVE::SetWay(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP maskrbp, int mod) {
	if (mod == 0)WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, maskrbp);
	else if (mod == 1) { WAY = astar.AStar_Search_ToAttack(unit.unit_num, m, lked, unit.坐标, maskrbp); }
	end = maskrbp;
	if (!WAY.empty())return true;
	else {
		end = {};
		if (unit.类功能.fri == sets.returnSelfmask()) musicer.playsound(26);
		return false;
	}
}
void MOVE::setbackhome(vector<vector<MAP>>& m, vector<vector<VRS>>& lked) {
	WAY.clear();
	AddStation("回家");
	end = 根;
	WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, 根);
}
void MOVE::SetHouseMsg(string homeid, RBP houserbp) {
	根 = houserbp;
	home_id = homeid;
}
void MOVE::setActionnum() { 行动点数 = 单位集[unit.unit_num - 1].行动点数; }
bool MOVE::Get_ImpackMask() { return ImpackMask; }
void MOVE::Set_ImpackMask() { ImpackMask = false; }
void MOVE::ToAttack(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, RBP rbp) {
	end = rbp;
	WAY = astar.AStar_Search_ToAttack_AI(unit.unit_num, m, lked, unit.坐标, end);
	AddStation("移动");
}

void MOVE::SetDrawMoveMsg(SDL_Renderer* rend) {
	string strs;
	if (FindStation("移动") || FindStation("赴职") || FindStation("赴工") ||
		FindStation("参军") || FindStation("赴击") ||
		FindStation("探索") || FindStation("赴役") || FindStation("回家") ||
		FindStation("会和") || FindStation("离开")) strs = unit.类功能.whattodo[0];
	vector<string>str = { u8"正在" + strs,
		u8"目的坐标 (" + to_string(end.x + 1) + u8"," + to_string(end.y + 1) + u8")",
		u8"目标名称 " + (string)(unit.other_id.empty() ? u8"--" : GetShortName(unit.other_id)) };
	for (int i = 0; i < str.size(); ++i) {
		if (str[i].empty())continue;
		SDL_Texture* text = nullptr;
		while (!text) SetTTFTexture(rend, sets.returnfont_O5(), &text, str[i]);
		movemsg.texts.emplace_back(text);
	}
	{
		movemsg.movemsg.end = end;
		movemsg.movemsg.name = unit.other_id;
	}
}
void MOVE::TestDrawMoveMsg(SDL_Renderer* rend) {
	if (!equalRBP(movemsg.movemsg.end, end)) {
		movemsg.movemsg.end = end;
		SDL_DestroyTexture(movemsg.texts[1]);
		movemsg.texts[1] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &movemsg.texts[1], u8"目的坐标 (" + to_string(end.x + 1) + u8"," + to_string(end.y + 1) + u8")");
	}
	if (movemsg.movemsg.name != unit.other_id) {
		movemsg.movemsg.name = unit.other_id;
		SDL_DestroyTexture(movemsg.texts[2]);
		movemsg.texts[2] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &movemsg.texts[2], u8"目标名称 " + (string)(unit.other_id.empty() ? u8"--" : GetShortName(unit.other_id)));
	}
}
void MOVE::DrawMoveMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down) {
	if (movemsg.texts.empty())SetDrawMoveMsg(rend);
	else TestDrawMoveMsg(rend);
	rec.y += OSIZE / 10;
	for (int n = 0; n < movemsg.texts.size(); ++n) {
		if (rec.y + OSIZE / 5 < top || rec.y > down) {
			rec.y += OSIZE / 5;
			continue;
		}
		SDL_Rect rect = rec;
		SDL_QueryTexture(movemsg.texts[n], NULL, NULL, &rect.w, &rect.h);
		print_portion(rend, movemsg.texts[n], rect, top, down);
		rec.y += rect.h;
	}
	rec.y += OSIZE / 10;
	if (rec.y > top && rec.y < down)Drawline(rend, 2, { 0,rec.y,0 }, { 3 * OSIZE - OSIZE / 4,rec.y,0 }, { 0,0,0,255 });
	rec.y += OSIZE / 10;
}
void MOVE::DestroyMoveMsgRes() {
	for (int i = 0; i < movemsg.texts.size(); ++i)
		if (movemsg.texts[i])SDL_DestroyTexture(movemsg.texts[i]);
	movemsg = {};
}

RBP MOVE::returnEND() { return end; }
RBP MOVE::returnROOT() { return 根; }
string MOVE::returnHI() { return home_id; }

void MOVE::Save_func(ofstream& ofs) const {
	ofs.write((const char*)&行动点数, sizeof(行动点数));
	ofs.write((const char*)&Lookedothernum, sizeof(Lookedothernum));
	ofs.write((const char*)&ImpackMask, sizeof(ImpackMask));
	根.Save(ofs);
	end.Save(ofs);

	size_t size = WAY.size();
	ofs.write((const char*)&size, sizeof(size));
	for (const RBP& rbp : WAY) rbp.Save(ofs);

	size = home_id.size();
	ofs.write((const char*)&size, sizeof(size));
	ofs.write(home_id.data(), size);
}
void MOVE::Load_func(ifstream& ifs) {
	ifs.read((char*)&行动点数, sizeof(行动点数));
	ifs.read((char*)&Lookedothernum, sizeof(Lookedothernum));
	ifs.read((char*)&ImpackMask, sizeof(ImpackMask));
	根.Load(ifs);
	end.Load(ifs);

	size_t size;
	ifs.read((char*)&size, sizeof(size));
	WAY.resize(size);
	for (RBP& rbp : WAY) rbp.Load(ifs);

	ifs.read((char*)&size, sizeof(size));
	home_id.resize(size);
	ifs.read(&home_id[0], size);
}



void CONSTRUCTION::任务(int _work, int cont) {
	work[0] = _work;
	work[1] = cont;
}
void CONSTRUCTION::命令(string order, RBP rbp, string id, vector<RBP>way) {
	AddStation(order);
	if (unit.unit_num == 8 && !FindStation("采集") && !FindStation("工作") && !FindStation("赴职") &&
		!FindStation("赴工") && !FindStation("参军") && !FindStation("训练")) {
		unit.坐标.num = 0;
	}
	if (rbp.num != -1) end = rbp;
	if (!id.empty()) unit.other_id = id;
	if (!way.empty()) path = way;
}
void CONSTRUCTION::DrawWay(SDL_Renderer* rend) {
	MOVE::DrawWay(rend);
	if (!path.empty()) {
		if (sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE >= 3 * OSIZE - SIZE)
			Drawrect_change(rend, SIZE / 8, sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (unit.坐标.y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE, { 110,110,255,255 });
		for (int i = 1; i < path.size(); ++i) {
			if (sets.returnMapmsg().XD + (path[i].x + sets.returnMapmsg().CPX) * SIZE >= 3 * OSIZE - SIZE)
				Drawrect_change(rend, SIZE / 10, sets.returnMapmsg().XD + (path[i].x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (path[i].y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE, { 110,110,255,255 });
			if (sets.returnMapmsg().XD + (path[i].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2 >= 3 * OSIZE - SIZE && sets.returnMapmsg().XD + (path[i - 1].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2 >= 3 * OSIZE - SIZE)
				Drawline(rend, SIZE / 8, { sets.returnMapmsg().XD + (path[i].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2, sets.returnMapmsg().YD + (path[i].y + sets.returnMapmsg().CPY) * SIZE + SIZE / 2 },
					{ sets.returnMapmsg().XD + (path[i - 1].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2, sets.returnMapmsg().YD + (path[i - 1].y + sets.returnMapmsg().CPY) * SIZE + SIZE / 2 }, { 0,0,255,255 });
		}
	}
}

void CONSTRUCTION::printWay(SDL_Renderer* rend) {
	if (!WAY.empty()) {
		if (sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE >= 3 * SIZE)
			Drawrect_change(rend, SIZE / 10, sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (unit.坐标.y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE, { 255,255,255,255 });
		if (sets.returnMapmsg().XD + (WAY[0].x + sets.returnMapmsg().CPX) * SIZE >= 3 * SIZE)
			Drawrect_change(rend, SIZE / 10, sets.returnMapmsg().XD + (WAY[0].x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (WAY[0].y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE, { 255,255,255,255 });
		for (int i = WAY.size() - 1; i >= 1; --i) {
			if (i == WAY.size() - 1)
				if (sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2 >= 3 * SIZE && sets.returnMapmsg().XD + (WAY[i].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2 >= 3 * SIZE)
					Drawline(rend, SIZE / 10, { sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2, sets.returnMapmsg().YD + (unit.坐标.y + sets.returnMapmsg().CPY) * SIZE + SIZE / 2 },
						{ sets.returnMapmsg().XD + (WAY[i].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2, sets.returnMapmsg().YD + (WAY[i].y + sets.returnMapmsg().CPY) * SIZE + SIZE / 2 }, { 0,255,0,255 });
			if (sets.returnMapmsg().XD + (WAY[i].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2 >= 3 * SIZE && sets.returnMapmsg().XD + (WAY[i - 1].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2 >= 3 * SIZE)
				Drawline(rend, SIZE / 10, { sets.returnMapmsg().XD + (WAY[i].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2, sets.returnMapmsg().YD + (WAY[i].y + sets.returnMapmsg().CPY) * SIZE + SIZE / 2 },
					{ sets.returnMapmsg().XD + (WAY[i - 1].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2, sets.returnMapmsg().YD + (WAY[i - 1].y + sets.returnMapmsg().CPY) * SIZE + SIZE / 2 }, { 0,255,0,255 });
		}
	}
	if (!path.empty()) {
		if (sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE >= 3 * SIZE)
			Drawrect_change(rend, SIZE / 10, sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (unit.坐标.y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE, { 255,255,255,255 });
		if (sets.returnMapmsg().XD + (path[0].x + sets.returnMapmsg().CPX) * SIZE >= 3 * SIZE)
			Drawrect_change(rend, SIZE / 10, sets.returnMapmsg().XD + (path[0].x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (path[0].y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE, { 255,255,255,255 });
		for (int i = path.size() - 1; i >= 1; --i) {
			if (i == path.size() - 1)
				if (sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2 >= 3 * SIZE && sets.returnMapmsg().XD + (path[i].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2 >= 3 * SIZE)
					Drawline(rend, SIZE / 10, { sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2, sets.returnMapmsg().YD + (unit.坐标.y + sets.returnMapmsg().CPY) * SIZE + SIZE / 2 },
						{ sets.returnMapmsg().XD + (path[i].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2, sets.returnMapmsg().YD + (path[i].y + sets.returnMapmsg().CPY) * SIZE + SIZE / 2 }, { 0,255,0,255 });
			if (sets.returnMapmsg().XD + (path[i].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2 >= 3 * SIZE && sets.returnMapmsg().XD + (path[i - 1].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2 >= 3 * SIZE)
				Drawline(rend, SIZE / 10, { sets.returnMapmsg().XD + (path[i].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2, sets.returnMapmsg().YD + (path[i].y + sets.returnMapmsg().CPY) * SIZE + SIZE / 2 },
					{ sets.returnMapmsg().XD + (path[i - 1].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2, sets.returnMapmsg().YD + (path[i - 1].y + sets.returnMapmsg().CPY) * SIZE + SIZE / 2 }, { 0,255,0,255 });
		}
	}
}
void CONSTRUCTION::printWay(vector<RBP>way, SDL_Renderer* rend) {
	if (way.empty())return;
	if (sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE >= 3 * SIZE)
		Drawrect_change(rend, 10, sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (unit.坐标.y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE, { 255,255,255,255 });
	if (sets.returnMapmsg().XD + (way[0].x + sets.returnMapmsg().CPX) * SIZE >= 3 * SIZE)
		Drawrect_change(rend, 10, sets.returnMapmsg().XD + (way[0].x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (way[0].y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE, { 255,255,255,255 });
	for (int i = way.size() - 1; i >= 1; --i) {
		if (i == way.size() - 1)
			if (sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2 >= 3 * SIZE && sets.returnMapmsg().XD + (way[i].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2 >= 3 * SIZE)
				Drawline(rend, 10, { sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2, sets.returnMapmsg().YD + (unit.坐标.y + sets.returnMapmsg().CPY) * SIZE + SIZE / 2 },
					{ sets.returnMapmsg().XD + (way[i].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2, sets.returnMapmsg().YD + (way[i].y + sets.returnMapmsg().CPY) * SIZE + SIZE / 2 }, { 0,255,0,255 });
		if (sets.returnMapmsg().XD + (way[i].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2 >= 3 * SIZE && sets.returnMapmsg().XD + (way[i - 1].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2 >= 3 * SIZE)
			Drawline(rend, 10, { sets.returnMapmsg().XD + (way[i].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2, sets.returnMapmsg().YD + (way[i].y + sets.returnMapmsg().CPY) * SIZE + SIZE / 2 },
				{ sets.returnMapmsg().XD + (way[i - 1].x + sets.returnMapmsg().CPX) * SIZE + SIZE / 2, sets.returnMapmsg().YD + (way[i - 1].y + sets.returnMapmsg().CPY) * SIZE + SIZE / 2 }, { 0,255,0,255 });
	}
}

void CONSTRUCTION::SetDrawConstructionMsg(SDL_Renderer* rend, int mask) {
	vector<string>strs = { u8"种树",u8"除草",u8"砍树",u8"修路",u8"架桥" };
	for (int i = 0; i < strs.size(); ++i) {
		if (strs[i].empty())continue;
		SDL_Texture* text = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
		msgs.funcs[mask].texts.emplace_back(text);
		msgs.funcs[mask].push({}, mask, i + 1);
	}
}
void CONSTRUCTION::DrawConstructionMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down, int mask) {
	if (msgs.funcs[mask].texts.size() <= 1)SetDrawConstructionMsg(rend, mask);
	rec.y += OSIZE / 10;
	for (int i = 1; i < msgs.funcs[mask].texts.size(); ++i) {
		msgs.funcs[mask].buttons[i].rect = { rec.x,rec.y,OSIZE,OSIZE / 4 };
		if (rec.y + msgs.funcs[mask].buttons[i].rect.h < top || rec.y > down) {
			rec.y += msgs.funcs[mask].buttons[i].rect.h;
			continue;
		}
		SDL_Rect rect = msgs.funcs[mask].buttons[i].rect;
		if (msgs.funcs[mask].buttons[i].open)print_portion(rend, img_more_button[4], rect, top, down);
		else print_portion(rend, img_more_button[3], rect, top, down);
		int w = 0, h = 0;
		SDL_QueryTexture(msgs.funcs[mask].texts[i], NULL, NULL, &w, &h);
		rect.x += (rect.w - w) / 2;
		rect.y += (rect.h - h) / 2;
		rect.w = w; rect.h = h;
		print_portion(rend, msgs.funcs[mask].texts[i], rect, top, down);
		rec.y += msgs.funcs[mask].buttons[i].rect.h;
	}
	rec.y += OSIZE / 10;
	DrawWorkMsg(rend, rec, top, down);
}

void CONSTRUCTION::SetDrawWorkMsg(SDL_Renderer* rend) {
	string str = {};
	vector<string>strs = {};
	if (work[1] == 0) {
		str = u8"赶路";
		strs = { u8"单位" + str + u8"中...",
			u8"施工坐标 (" + to_string(path[0].x + 1) + u8"," + to_string(path[0].y + 1) + u8")",
			u8"剩余施工点 " + to_string(path.size()) };
	}
	else {
		if (work[1] == 1 || work[1] == 6) {
			str = u8"植树";
			if (work[1] == 1)consmsg.consmsg.sumvalue = 3;
			else consmsg.consmsg.sumvalue = 6;
		}
		else if (work[1] == 2) { str = u8"除草"; consmsg.consmsg.sumvalue = 1; }
		else if (work[1] == 3) { str = u8"砍树"; consmsg.consmsg.sumvalue = 2; }
		else if (work[1] == 4) { str = u8"修路"; consmsg.consmsg.sumvalue = 4; }
		else if (work[1] == 5) { str = u8"架桥"; consmsg.consmsg.sumvalue = 4; }
		strs = { u8"单位" + str + u8"中...",
			u8"施工进度 " + to_string(work[2]) + u8"/" + to_string(consmsg.consmsg.sumvalue),
			u8"剩余施工点 " + to_string(path.size()) };
	}
	for (int i = 0; i < strs.size(); ++i) {
		if (strs[i].empty())continue;
		SDL_Texture* text = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
		consmsg.texts.emplace_back(text);
	}
	{
		consmsg.consmsg.kind = str;
		consmsg.consmsg.pathnum = path.size();
		consmsg.consmsg.workvalue = work[2];
	}
}
void CONSTRUCTION::TestDrawWorkMsg(SDL_Renderer* rend) {
	string str = {};
	if (work[1] == 0) { str = u8"赶路"; }
	else {
		if (work[1] == 1 || work[1] == 6) {
			str = u8"植树";
			if (work[1] == 1)consmsg.consmsg.sumvalue = 3;
			else consmsg.consmsg.sumvalue = 6;
		}
		else if (work[1] == 2) { str = u8"除草"; consmsg.consmsg.sumvalue = 1; }
		else if (work[1] == 3) { str = u8"砍树"; consmsg.consmsg.sumvalue = 2; }
		else if (work[1] == 4) { str = u8"修路"; consmsg.consmsg.sumvalue = 4; }
		else if (work[1] == 5) { str = u8"架桥"; consmsg.consmsg.sumvalue = 4; }
	}
	if (consmsg.consmsg.kind != str) {
		consmsg.consmsg.kind = str;
		SDL_DestroyTexture(consmsg.texts[0]);
		consmsg.texts[0] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &consmsg.texts[0], u8"单位" + str + u8"中...");
	}
	if (consmsg.consmsg.workvalue != work[2]) {
		consmsg.consmsg.workvalue = work[2];
		SDL_DestroyTexture(consmsg.texts[1]);
		consmsg.texts[1] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &consmsg.texts[1], u8"施工进度 " + to_string(work[2]) + u8"/" + to_string(consmsg.consmsg.sumvalue));
	}
	if (consmsg.consmsg.pathnum != path.size()) {
		consmsg.consmsg.pathnum = path.size();
		SDL_DestroyTexture(consmsg.texts[2]);
		consmsg.texts[2] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &consmsg.texts[2], u8"剩余施工点 " + to_string(path.size()));
	}
}
void CONSTRUCTION::DrawWorkMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down) {
	if (path.empty() || !FindStation("施工")) { DestroyWorkMsgRes(); return; }
	if (consmsg.texts.empty())SetDrawWorkMsg(rend);
	else TestDrawWorkMsg(rend);
	for (int n = 0; n < consmsg.texts.size(); ++n) {
		if (rec.y + OSIZE / 5 < top || rec.y > down) {
			rec.y += OSIZE / 5;
			continue;
		}
		SDL_Rect rect = rec;
		SDL_QueryTexture(consmsg.texts[n], NULL, NULL, &rect.w, &rect.h);
		print_portion(rend, consmsg.texts[n], rect, top, down);
		rec.y += rect.h;
	}
	if (rec.y > top && rec.y < down)Drawline(rend, 2, { 0,rec.y,0 }, { 3 * OSIZE - OSIZE / 4,rec.y,0 }, { 0,0,0,255 });
	rec.y += OSIZE / 10;

}
void CONSTRUCTION::DestroyWorkMsgRes() {
	for (int i = 0; i < consmsg.texts.size(); ++i) { if (consmsg.texts[i])SDL_DestroyTexture(consmsg.texts[i]); }
	consmsg = {};
}

bool CONSTRUCTION::移动(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, Mapmsg& mapmsg, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<shared_ptr<PLAYERMESSAGE>>& players) {
	if (end.x < 0 || end.y < 0 || end.x >= sets.returnMapmsg().MAPSIZEX || end.y >= sets.returnMapmsg().MAPSIZEY) {
		end = {};
		WAY.clear();
		ClearWhattodo();
		return false;
	}
	{
		MAPLOCK_UNIQUE;
		if ((WAY.empty() && (end.x != unit.坐标.x || end.y != unit.坐标.y) && end.num != -1) || (!WAY.empty() &&
			(m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].map_num == 6 || m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].map_num == 0 ||
				((m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].army_num != 0 || m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].build_num != 0) &&
					m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].fri != unit.类功能.fri)))) {
			MAPUNLOCK;
			if ((work[0] != 1)) {
				WAY = astar.AStar_Search_FindWay(unit.unit_num, m, lked, unit.坐标, end);
			}
		}
		{ MAPUNLOCKED MAPUNLOCK; }
	}
	if (unit.坐标.x == end.x && unit.坐标.y == end.y && !FindStation("施工")) {
		if (!path.empty()) {
			if (work[0] == 1) {
				WAY = path;
				path.clear();
				end = WAY[0];
			}
			AddStation("施工");
		}
		else if (FindStation("逃跑"))逃跑坐标(m);
		else {
			WAY.clear(); msgs.construction = 0;
			MAPLOCK_UNIQUE;
			if (m[unit.坐标.y][unit.坐标.x].armyvalue > 1) {
				MAPUNLOCK;
				RBP r = GetEmptyRBP(m, lked);
				if (r.num != -1) Goto(m, lked, r, units);
				else 1;//这个暂时不知道写什么
			}
			else AddStation("驻守");
			{ MAPUNLOCKED MAPUNLOCK; }
		}
		return true;
	}
	while (WAY.empty()) {
		if (astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end).empty() && work[0] == 4) {
			for (int i = 0; i < path.size(); ++i) {
				if (equalRBP(path[i], end)) {
					path.erase(path.begin() + i);
					break;
				}
			}
			if (!path.empty()) {
				while (!path.empty()) {
					int dis = INT_MAX;
					int n = 0;
					bool cont = false;
					for (int i = path.size() - 1; i >= 0; --i) {
						MAPLOCK_GUARD;
						if (m[path[i].y][path[i].x].army_num != 0 ||
							(m[path[i].y][path[i].x].build_num != 3 && m[path[i].y][path[i].x].build_num != 4) && !sets.testCampTrue(unit.类功能.fri, m[path[i].y][path[i].x].fri)) {
							path.erase(path.begin() + n);
							cont = true;
							break;
						}
						int _n = getDistance(path[i], unit.坐标);
						if (_n < dis) {
							dis = _n;
							n = i;
						}
					}
					if (cont)continue;
					end = path[n];
					WAY = astar.AStar_Search_FindWay(unit.unit_num, m, lked, unit.坐标, end);
					if (WAY.empty()) {
						path.erase(path.begin() + n);
						continue;
					}
					else {
						AddStation("移动");
						break;
					}
				}
				if (path.empty()) {
					work[2] = work[1] = work[0] = 0;
					AddStation("待命");
					msgs.construction = 0;
					return true;
				}
			}
			else return false;
		}
		else return false;
	}
	MAPLOCK_UNIQUE;
	if (行动点数 - m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].price >= 0) {
		if (m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].map_num == 6 || m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].map_num == 0) {
			WAY.clear();
			return false;
		}
		if ((m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].build_num != 0 && !sets.testCampTrue(m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].fri, unit.类功能.fri))) {
			WAY.clear();
			return false;
		}
		if (m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].army_num != 0 && !sets.testCampTrue(m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].fri, unit.类功能.fri)) {
			WAY.clear();
			return false;
		}
		if (m[unit.坐标.y][unit.坐标.x].armyvalue > 0)m[unit.坐标.y][unit.坐标.x].armyvalue--;
		if (!m[unit.坐标.y][unit.坐标.x].armyvalue) {
			m[unit.坐标.y][unit.坐标.x].army_num = 0;
			if (m[unit.坐标.y][unit.坐标.x].build_num == 0)m[unit.坐标.y][unit.坐标.x].fri = 0;
		}
		unit.坐标.x = WAY[WAY.size() - 1].x;
		unit.坐标.y = WAY[WAY.size() - 1].y;
		m[unit.坐标.y][unit.坐标.x].armyvalue++;
		m[unit.坐标.y][unit.坐标.x].army_num = unit.unit_num;
		m[unit.坐标.y][unit.坐标.x].fri = unit.类功能.fri;
		if (m[unit.坐标.y][unit.坐标.x].buildingmsg.downOfbuild && !sets.testCampTrue(m[unit.坐标.y][unit.坐标.x].buildingmsg.frimask, unit.类功能.fri)) {
			MAPUNLOCK;
			AttackBuildingPlace(m, players);
		}
		else MAPUNLOCK;
		MAPLOCK_UNIQUE;
		行动点数 -= m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].price;
		MAPUNLOCK;
		for (int i = unit.坐标.y - 2; i <= unit.坐标.y + 2 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = unit.坐标.x - 2; j <= unit.坐标.x + 2 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				if (abs(i - unit.坐标.y) == 2 || abs(j - unit.坐标.x) == 2) {
					if (unit.unit_num == 4) {
						lked[i][j].visit = true;
						lked[i][j].vised = true;
					}
					else continue;
				}
				lked[i][j].visit = true;
				lked[i][j].vised = true;
			}
		}
		WAY.pop_back();
	}
	{ MAPUNLOCKED MAPUNLOCK; }
	return false;
}
bool CONSTRUCTION::移动(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<shared_ptr<PLAYERMESSAGE>>& players) {
	{
		MAPLOCK_UNIQUE;
		if ((WAY.empty() && (end.x != unit.坐标.x || end.y != unit.坐标.y) && end.num != -1) || (!WAY.empty() &&
			(m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].map_num == 6 || m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].map_num == 0 ||
				((m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].army_num != 0 || m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].build_num != 0) &&
					m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].fri != unit.类功能.fri)))) {
			MAPUNLOCK;
			WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
		}
		{ MAPUNLOCKED MAPUNLOCK; }
	}
	if (unit.坐标.x == end.x && unit.坐标.y == end.y && !FindStation("施工")) {
		if (!path.empty()) {
			MAPLOCK_UNIQUE;
			if (!(m[unit.坐标.y][unit.坐标.x].build_num && (m[unit.坐标.y][unit.坐标.x].build_num != 3 && m[unit.坐标.y][unit.坐标.x].build_num != 4)))
				AddStation("施工");
			else {
				MAPUNLOCK;
				while (!path.empty()) {
					MAPLOCK_UNIQUE;
					if (m[path[0].y][path[0].x].army_num != 0 || (m[path[0].y][path[0].x].build_num != 3 && m[path[0].y][path[0].x].build_num != 4) &&
						m[path[0].y][path[0].x].build_num && !sets.testCampTrue(unit.类功能.fri, m[path[0].y][path[0].x].fri)) {
						path.erase(path.begin()); continue;
					}
					end = path[0];
					bool del = false;
					if (work[0] == 1) { if (m[end.y][end.x].map_num != 1 && m[end.y][end.x].map_num != 5)del = true; }
					else if (work[0] == 2) { if (m[end.y][end.x].map_num != 1)del = true; }
					else if (work[0] == 3) { if (m[end.y][end.x].map_num != 2)del = true; }
					else if (work[0] == 4) { if (m[end.y][end.x].map_num != 3)del = true; }
					else if (work[0] == 5) { if (m[end.y][end.x].map_num != 4)del = true; }
					if (del) { path.erase(path.begin()); continue; }
					MAPUNLOCK;
					WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
					if (WAY.empty()) { path.erase(path.begin()); continue; }
					else { AddStation("移动"); break; }
				}
				if (path.empty()) { work[2] = work[1] = work[0] = 0; AddStation("待命"); return true; }
			}
			{ MAPUNLOCKED MAPUNLOCK; }
		}
		else {
			WAY.clear(); msgs.construction = 0;
			if (!msgs.funcs.empty())for (int n = 1; n < msgs.funcs[2].buttons.size(); ++n) msgs.funcs[2].buttons[n].open = false;
			MAPLOCK_UNIQUE;
			if (m[unit.坐标.y][unit.坐标.x].armyvalue > 1) {
				MAPUNLOCK;
				RBP r = GetEmptyRBP(m, lked);
				if (r.num != -1) Goto(m, lked, r, units);
				else 1;//这个暂时不知道写什么
			}
			else AddStation("驻守");
			{ MAPUNLOCKED MAPUNLOCK; }
		}
		return true;
	}
	if (WAY.empty()) return false;
	MAPLOCK_UNIQUE;
	if (行动点数 - m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].price >= 0) {
		if (m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].map_num == 6 || m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].map_num == 0) {
			WAY.clear();
			return false;
		}
		if ((m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].build_num != 0 && !sets.testCampTrue(m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].fri, unit.类功能.fri))) {
			WAY.clear();
			return false;
		}
		if (m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].army_num != 0 && !sets.testCampTrue(m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].fri, unit.类功能.fri)) {
			WAY.clear();
			return false;
		}
		if (m[unit.坐标.y][unit.坐标.x].armyvalue > 0)m[unit.坐标.y][unit.坐标.x].armyvalue--;
		if (!m[unit.坐标.y][unit.坐标.x].armyvalue) {
			m[unit.坐标.y][unit.坐标.x].army_num = 0;
			if (m[unit.坐标.y][unit.坐标.x].build_num == 0)m[unit.坐标.y][unit.坐标.x].fri = 0;
		}
		unit.坐标.x = WAY[WAY.size() - 1].x;
		unit.坐标.y = WAY[WAY.size() - 1].y;
		m[unit.坐标.y][unit.坐标.x].armyvalue++;
		m[unit.坐标.y][unit.坐标.x].army_num = unit.unit_num;
		m[unit.坐标.y][unit.坐标.x].fri = unit.类功能.fri;
		if (m[unit.坐标.y][unit.坐标.x].buildingmsg.downOfbuild && !sets.testCampTrue(m[unit.坐标.y][unit.坐标.x].buildingmsg.frimask, unit.类功能.fri)) {
			MAPUNLOCK;
			AttackBuildingPlace(m, players);
		}
		else MAPUNLOCK;
		MAPLOCK_UNIQUE;
		行动点数 -= m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].price;
		for (int i = unit.坐标.y - 2; i <= unit.坐标.y + 2 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = unit.坐标.x - 2; j <= unit.坐标.x + 2 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				if (abs(i - unit.坐标.y) == 2 || abs(j - unit.坐标.x) == 2) {
					if (unit.unit_num == 4) {
						lked[i][j].visit = true;
						lked[i][j].vised = true;
						m[i][j].vised = true;//这个调试完成正式版出来时记得删了
					}
					else continue;
				}
				lked[i][j].visit = true;
				lked[i][j].vised = true;
				m[i][j].vised = true;
			}
		}
		MAPUNLOCK;
		WAY.pop_back();
	}
	{ MAPUNLOCKED MAPUNLOCK; }
	return false;
}
bool CONSTRUCTION::施工(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, Mapmsg& lm,
	HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players) {//这里也做一个全局总结，改变地形次数
	if (行动点数 < 2)return false;
	if (!WAY.empty()) {
		MAPLOCK_GUARD;
		if (m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].fri != 0 && !sets.testCampTrue(m[WAY[WAY.size() - 1].y][WAY[WAY.size() - 1].x].fri, unit.类功能.fri)) {
			work[0] = work[1] = work[2] = 0;
			path.clear();
			命令("逃跑", 逃跑坐标(m));
			return false;
		}
	}
	else {
		if (!(work[0] == 4 && !path.empty())) {
			MAPLOCK_GUARD;
			if (m[end.y][end.x].build_num == 1 || m[end.y][end.x].build_num == 2 || equalRBP(end, unit.坐标)) {
				work[2] = work[1] = work[0] = 0;
				AddStation("待命");
				return true;
			}
		}
	}
	//施工完成后返回自家基地
	if (work[0] == 1) {
		if (unit.坐标.y == end.y && unit.坐标.x == end.x) {
			work[0] = 0;
			AddStation("待命");
			return true;
		}
		MAPLOCK_UNIQUE;
		if ((m[unit.坐标.y][unit.坐标.x].map_num != 2 &&
			m[unit.坐标.y][unit.坐标.x].map_num != 3 &&
			m[unit.坐标.y][unit.坐标.x].map_num != 4)) {
			MAPUNLOCK;
			移动(m, lked, houserbp, lm, hcountry, units, players);
			return false;
		}
		if (m[unit.坐标.y][unit.坐标.x].map_num == 3 && m[unit.坐标.y][unit.坐标.x].price < priceOfmap[m[unit.坐标.y][unit.坐标.x].map_num - 1] ||
			m[unit.坐标.y][unit.坐标.x].map_num == 4 && m[unit.坐标.y][unit.坐标.x].mapmsg.printbridge) {
			MAPUNLOCK;
			移动(m, lked, houserbp, lm, hcountry, units, players);
			return false;
		}
		{ MAPUNLOCKED MAPUNLOCK; }
	}
	else if (work[0] == 4) {
		if (!path.empty() && WAY.empty()) {
			WAY = astar.AStar_Search_FindWay(unit.unit_num, m, lked, unit.坐标, end);
		}
	}
	MAPLOCK_UNIQUE;
	if (m[unit.坐标.y][unit.坐标.x].build_num != 0 && (m[unit.坐标.y][unit.坐标.x].map_num == 1 ||
		m[unit.坐标.y][unit.坐标.x].map_num == 2 || m[unit.坐标.y][unit.坐标.x].map_num == 5)) {
		MAPUNLOCK;
		if (work[0] == 4 /*|| work[0] == 4*/) chargestatus(m, lked, houserbp, lm, hcountry, units, countryway);
		移动(m, lked, houserbp, lm, hcountry, units, players);
		return false;
	}
	MAPUNLOCK;
	if (hcountry.库存资源.食物 < 20 || hcountry.库存资源.贝壳 < 20)return false;

	// 1.平原变森林3
	//// 2.平原变河流5
	// 2.平原变沙漠1
	// 3.森林变平原2
	// 4.山地修路4
	// 5.河流架桥4
	// 6.沙漠变森林6
	if (work[1] != 0 && unit.类功能.gm + 1 == numOfgame)work[2]++;
	if ((work[0] == 1) && work[1] == 0) {
		MAPLOCK_GUARD;
		if (m[unit.坐标.y][unit.坐标.x].map_num == 2)work[1] = 3;
		else if (m[unit.坐标.y][unit.坐标.x].map_num == 3)work[1] = 4;
		else if (m[unit.坐标.y][unit.坐标.x].map_num == 4)work[1] = 5;
	}
	else if (work[0] == 4 && work[1] == 0) {
		MAPLOCK_GUARD;
		if (m[unit.坐标.y][unit.坐标.x].map_num == 1)work[1] = 1;
		else if (m[unit.坐标.y][unit.坐标.x].map_num == 5)work[1] = 6;
	}
	if (work[1] > 0 && unit.类功能.gm + 1 == numOfgame) {
		if (hcountry.库存资源.食物 < 10 || hcountry.库存资源.贝壳 < 10 || (work[1] == 5 &&
			(hcountry.库存资源.木材 < 5 || hcountry.库存资源.石材 < 5)))return false;
		hcountry.SetFood(-10);
		hcountry.SetWood(-10);
		hcountry.SetStone(-10);
		hcountry.SetMoney(-10);
		行动点数 -= 2;
		if (work[1] == 3) {
			hcountry.SetWood(20);
		}
		else if (work[1] == 5) {
			hcountry.SetWood(-5);
			hcountry.SetStone(-5);
		}
		if ((work[1] == 1 && work[2] == 3) || (work[1] == 2 && work[2] == 1) ||
			(work[1] == 3 && work[2] == 2) || (work[1] == 4 && work[2] == 4) ||
			(work[1] == 5 && work[2] == 4) || (work[1] == 6 && work[2] == 6)) {
			MAPLOCK_UNIQUE;
			if (m[unit.坐标.y][unit.坐标.x].map_num == 1 && work[1] == 1) {
				m[unit.坐标.y][unit.坐标.x].map_num = 2;
				m[unit.坐标.y][unit.坐标.x].price += 1;
			}
			if (m[unit.坐标.y][unit.坐标.x].map_num == 1 && work[1] == 2) {
				m[unit.坐标.y][unit.坐标.x].map_num = 5;
				MAPUNLOCK;
				for (int i = unit.坐标.y - 1; i <= unit.坐标.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
					if (i < 0)continue;
					for (int j = unit.坐标.x - 1; j <= unit.坐标.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
						if (j < 0)continue;
						mapcreater.setOnceMapemcp(m, { j,i,0 }, rivers);
					}
				}
			}
			else if (m[unit.坐标.y][unit.坐标.x].map_num == 2 && work[1] == 3) {
				m[unit.坐标.y][unit.坐标.x].map_num = 1;
				m[unit.坐标.y][unit.坐标.x].price -= 1;
			}
			else if (m[unit.坐标.y][unit.坐标.x].map_num == 3 && work[1] == 4) {
				m[unit.坐标.y][unit.坐标.x].price -= 2;
			}
			else if (m[unit.坐标.y][unit.坐标.x].map_num == 4 && work[1] == 5) {
				m[unit.坐标.y][unit.坐标.x].price -= 2;
				vector<RBP>rbps = {};
				RBP rbp = { unit.坐标.x - 1,unit.坐标.y - 1,1 };
				bool b = true;
				while (!equalRBP({ unit.坐标.x - 1,unit.坐标.y - 1,0 }, { rbp.x,rbp.y,0 }) || b) {
					if (rbp.x >= sets.returnMapmsg().MAPSIZEX || rbp.y >= sets.returnMapmsg().MAPSIZEY || rbp.x < 0 || rbp.y < 0) {
						RBP rbpt = rbp;
						rbpt.num = -1;
						rbps.emplace_back(rbpt);
					}
					else rbps.emplace_back(rbp);
					if (b)b = !b;
					if (rbp.num == 1) {
						rbp.x++;
						if (rbp.x == unit.坐标.x + 1)rbp.num = 2;
					}
					else if (rbp.num == 2) {
						rbp.y++;
						if (rbp.y == unit.坐标.y + 1)rbp.num = 3;
					}
					else if (rbp.num == 3) {
						rbp.x--;
						if (rbp.x == unit.坐标.x - 1)rbp.num = 4;
					}
					else if (rbp.num == 4) {
						rbp.y--;
						if (rbp.y == unit.坐标.y - 1)rbp.num = 1;
					}
				}
				for (int i = 0; i < rbps.size(); ++i)
					if (!(rbps[i].x >= sets.returnMapmsg().MAPSIZEX || rbps[i].y >= sets.returnMapmsg().MAPSIZEY || rbps[i].x < 0 || rbps[i].y < 0) && m[rbps[i].y][rbps[i].x].map_num == 4) m[unit.坐标.y][unit.坐标.x].mapmsg.bridgeps.emplace_back(i);
				if (!m[unit.坐标.y][unit.坐标.x].mapmsg.bridgeps.empty()) m[unit.坐标.y][unit.坐标.x].mapmsg.printbridge = true;
			}
			else if (m[unit.坐标.y][unit.坐标.x].map_num == 5 && work[1] == 6) {
				m[unit.坐标.y][unit.坐标.x].map_num = 2;
				MAPUNLOCK;
				for (int i = unit.坐标.y - 1; i <= unit.坐标.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
					if (i < 0)continue;
					for (int j = unit.坐标.x - 1; j <= unit.坐标.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
						if (j < 0)continue;
						mapcreater.setOnceMapemcp(m, { j,i,0 }, rivers);
					}
				}
				m[unit.坐标.y][unit.坐标.x].price += 1;
			}
			{ MAPUNLOCKED MAPUNLOCK; }
			work[1] = 0;
			work[2] = 0;
			sets.setGameStatic_tran_environment(unit.类功能.fri - 1, 1);
			if (work[0] == 4) {
				for (int i = 0; i < path.size(); ++i) {
					if (equalRBP(unit.坐标, path[i])) {
						path.erase(path.begin() + i);
						break;
					}
				}
				while (!path.empty()) {
					int dis = INT_MAX;
					int n = 0;
					bool cont = false;
					for (int i = path.size() - 1; i >= 0; --i) {
						MAPLOCK_GUARD;
						if (m[path[i].y][path[i].x].army_num != 0 ||
							(m[path[i].y][path[i].x].build_num != 3 && m[path[i].y][path[i].x].build_num != 4) && !sets.testCampTrue(unit.类功能.fri, m[path[i].y][path[i].x].fri)) {
							path.erase(path.begin() + n);
							cont = true;
							break;
						}
						int _n = getDistance(path[i], unit.坐标);
						if (_n < dis) {
							dis = _n;
							n = i;
						}
					}
					if (cont)continue;
					end = path[n];
					WAY = astar.AStar_Search_FindWay(unit.unit_num, m, lked, unit.坐标, end);
					if (WAY.empty()) {
						path.erase(path.begin() + n);
						continue;
					}
					else {
						AddStation("移动");
						break;
					}
				}
				if (path.empty()) {
					work[2] = work[1] = work[0] = 0;
					AddStation("待命");
					msgs.construction = 0;
					return true;
				}
			}
		}
	}
	return false;
}
void CONSTRUCTION::chargestatus(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	Mapmsg& lm, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<vector<bool>>& countryway) {
	//将每个民房和主城之间修好公路
	if (work[0] == 0 || work[0] == 1) {
		bool br = false;
		for (int i = 0; i < countryway.size(); ++i) {
			for (int j = 0; j < countryway[i].size(); ++j) {
				if (i == j)countryway[i][j] = true;
				if (countryway[i][j])continue;
				RBP start = {}, end = {};
				start.num = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, houserbp[i].msg.house).size();
				end.num = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, houserbp[j].msg.house).size();
				if (start.num > end.num) { start = houserbp[j].msg.house; end = houserbp[i].msg.house; }
				else { start = houserbp[i].msg.house; end = houserbp[j].msg.house; }
				vector<RBP>way;
				way = astar.AStar_Search_FindWay(unit.unit_num, m, lked, start, end);
				bool b = false;
				for (RBP r : way) {
					MAPLOCK_UNIQUE;
					if (((m[r.y][r.x].map_num == 2 && m[r.y][r.x].build_num == 0 && !m[r.y][r.x].buildingmsg.downOfbuild) ||
						m[r.y][r.x].map_num == 3 || m[r.y][r.x].map_num == 4) &&
						m[r.y][r.x].price >= priceOfmap[m[r.y][r.x].map_num - 1]) {
						MAPUNLOCK;
						b = true;
						br = true;
						WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, start);
						if (WAY.empty()) {//现阶段考虑有可能有隔海两地工程队到不了，等以后做了码头在改
							b = false;
							break;
						}
						命令("移动", start, "", way);
						任务(1, 0);
						countryway[i][j] = true;
						return;
					}
				}
				if (!b)countryway[i][j] = true;
			}
		}
	}
	//种树围城
	if (work[0] == 0 || work[0] == 4) {
		if (numOfgame > 60) {
			vector<vector<bool>>vis(sets.returnMapmsg().MAPSIZEY, vector<bool>(sets.returnMapmsg().MAPSIZEX, false));
			vector<RBP>allrbp;
			for (int rbp = 0; rbp < houserbp.size(); ++rbp) {
				for (int i = houserbp[rbp].msg.house.y - 4; i <= houserbp[rbp].msg.house.y + 4 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
					if (i < 0)continue;
					for (int j = houserbp[rbp].msg.house.x - 4; j <= houserbp[rbp].msg.house.x + 4 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
						if (j < 0)continue;
						if (vis[i][j])continue;
						vis[i][j] = true;
						RBP r = { j,i,0 };
						if (chargeDistance(r, houserbp[rbp].msg.house, 2, 0))continue;
						bool b = false;
						for (int _r = 0; _r < houserbp.size(); ++_r) {
							if (chargeDistance(r, houserbp[_r].msg.house, 2, 0)) {
								b = true;
								break;
							}
						}
						if (b)continue;
						MAPLOCK_GUARD;
						if (m[i][j].map_num == 1 || m[i][j].map_num == 5) {
							allrbp.emplace_back(r);
						}
					}
				}
			}
			if (!allrbp.empty() && allrbp.size() > 16) {
				int dis = INT_MAX;
				int n = 0;
				for (int i = 0; i < allrbp.size(); ++i) {
					int _n = getDistance(allrbp[i], unit.坐标);
					if (_n < dis) {
						dis = _n;
						n = i;
					}
				}
				if (equalRBP(allrbp[n], unit.坐标)) 命令("施工", {}, "", allrbp);
				else {
					命令("移动", allrbp[n], "", allrbp);
					WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, allrbp[n]);
				}
				MAPLOCK_GUARD;
				任务(4, (m[allrbp[n].y][allrbp[n].x].map_num == 5) ? 6 : 1);
				return;
			}
		}
	}
}
//玩家操作工程队重做一下
void CONSTRUCTION::PushConstructionRBP(vector<vector<MAP>>& m, RBP rbp) {
	if (!m[rbp.y][rbp.x].vised)return;
	for (RBP r : path)if (equalRBP(r, rbp))return;
	bool del = false;
	MAPLOCK_GUARD;
	if (work[0] == 1) {//种树 
		if (m[rbp.y][rbp.x].map_num != 1 && m[rbp.y][rbp.x].map_num != 5)del = true;
	}
	else if (work[0] == 2) {//除草
		if (m[rbp.y][rbp.x].map_num != 1)del = true;
	}
	else if (work[0] == 3) {//砍树
		if (m[rbp.y][rbp.x].map_num != 2)del = true;
	}
	else if (work[0] == 4) {//修路
		if (m[rbp.y][rbp.x].map_num != 3 || m[rbp.y][rbp.x].price < priceOfmap[m[rbp.y][rbp.x].map_num - 1])del = true;
	}
	else if (work[0] == 5) {//架桥
		if (m[rbp.y][rbp.x].map_num != 4 || m[rbp.y][rbp.x].mapmsg.printbridge)del = true;
	}
	if (del) { musicer.playsound(26); return; }
	else { path.emplace_back(rbp); }
}
bool CONSTRUCTION::施工(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<shared_ptr<PLAYERMESSAGE>>& players) {//这里也做一个全局总结，改变地形次数
	if (行动点数 < 2)return false;
	if (work[0] == 0) {
		AddStation("待命");
		path.clear();
		end = {};
		WAY.clear();
		work[2] = work[1] = work[0] = 0;
		msgs.construction = 0;
		return true;
	}
	if (work[1] == 0 && equalRBP(unit.坐标, path[0])) {
		MAPLOCK_GUARD;
		if (work[0] == 1) {//种树 
			if (m[unit.坐标.y][unit.坐标.x].map_num == 1)work[1] = 1;
			else if (m[unit.坐标.y][unit.坐标.x].map_num == 5)work[1] = 6;
		}
		else if (work[0] == 2) {//除草
			if (m[unit.坐标.y][unit.坐标.x].map_num == 1)work[1] = 2;
		}
		else if (work[0] == 3) {//砍树
			if (m[unit.坐标.y][unit.坐标.x].map_num == 2)work[1] = 3;
		}
		else if (work[0] == 4) {//修路
			if (m[unit.坐标.y][unit.坐标.x].map_num == 3)work[1] = 4;
		}
		else if (work[0] == 5) {//架桥
			if (m[unit.坐标.y][unit.坐标.x].map_num == 4)work[1] = 5;
		}
	}
	// 1.平原变森林3
	// 2.平原变沙漠1
	// 3.森林变平原2
	// 4.山地修路4
	// 5.河流架桥4
	// 6.沙漠变森林6
	if (work[1] != 0 && unit.类功能.gm + 1 == numOfgame) {
		bool br = false;
		for (int i = 0; i < path.size(); ++i) {
			if (equalRBP(path[i], unit.坐标) && work[2] <= path[i].num) {
				work[2] = path[i].num;
				br = true;
				break;
			}
		}
		if (!br) {
			RBP rbp = {};
			rbp.num = -10;
			for (int i = 0; i < units.size(); ++i) {
				if (units[i]->return_unit().unit_num == 5 && units[i]->return_unit().类功能.kind == "单位" && !units[i]->Test_name(unit.name)) {
					auto ping = dynamic_cast<CONSTRUCTION*>(units[i].get());
					if (ping != nullptr) {
						vector<RBP>& p = ping->returnPath();
						for (int j = 0; j < p.size(); ++j) {
							if (equalRBP(p[j], unit.坐标)) {
								if (work[2] < p[j].num) {
									rbp = p[j];
									work[2] = p[j].num;
									p.erase(p.begin() + j);
								}
								break;
							}
						}
					}
				}
			}
			if (rbp.num == -10)rbp = unit.坐标;
			bool have = false;
			for (RBP& r : path) { if (equalRBP(r, rbp)) { have = true; break; } }
			if (!have) path.emplace_back(rbp);
		}
		work[2]++;
	}
	if (work[1] > 0 && unit.类功能.gm + 1 == numOfgame) {
		if (hcountry.库存资源.食物 < 10 || hcountry.库存资源.贝壳 < 10 || (work[1] == 6 &&
			(hcountry.库存资源.木材 < 5 || hcountry.库存资源.石材 < 5)))return false;
		hcountry.SetFood(-10);
		hcountry.SetWood(-10);
		hcountry.SetStone(-10);
		hcountry.SetMoney(-10);
		行动点数 -= 2;
		for (int i = 0; i < path.size(); ++i) {
			if (equalRBP(path[i], unit.坐标)) {
				path[i].num = work[2];
				break;
			}
		}
		if (work[1] == 3) {
			hcountry.SetWood(20);
		}
		else if (work[1] == 5) {
			hcountry.SetWood(-5);
			hcountry.SetStone(-5);
		}
		if ((work[1] == 1 && work[2] >= 3) || (work[1] == 2 && work[2] >= 1) ||
			(work[1] == 3 && work[2] >= 2) || (work[1] == 4 && work[2] >= 4) ||
			(work[1] == 5 && work[2] >= 4) || (work[1] == 6 && work[2] >= 6)) {
			MAPLOCK_UNIQUE;
			if (m[unit.坐标.y][unit.坐标.x].map_num == 1 && work[1] == 1) {
				m[unit.坐标.y][unit.坐标.x].map_num = 2;
				m[unit.坐标.y][unit.坐标.x].price += 1;
			}
			else if (m[unit.坐标.y][unit.坐标.x].map_num == 1 && work[1] == 2) {
				m[unit.坐标.y][unit.坐标.x].map_num = 5;
				MAPUNLOCK;
				for (int i = unit.坐标.y - 1; i <= unit.坐标.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
					if (i < 0)continue;
					for (int j = unit.坐标.x - 1; j <= unit.坐标.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
						if (j < 0)continue;
						mapcreater.setOnceMapemcp(m, { j,i,0 }, rivers);
					}
				}
			}
			else if (m[unit.坐标.y][unit.坐标.x].map_num == 2 && work[1] == 3) {
				m[unit.坐标.y][unit.坐标.x].map_num = 1;
				m[unit.坐标.y][unit.坐标.x].price -= 1;
			}
			else if (m[unit.坐标.y][unit.坐标.x].map_num == 3 && work[1] == 4) {
				m[unit.坐标.y][unit.坐标.x].price -= 2;
			}
			else if (m[unit.坐标.y][unit.坐标.x].map_num == 4 && work[1] == 5) {
				m[unit.坐标.y][unit.坐标.x].price -= 2;
				vector<RBP>rbps = {};
				RBP rbp = { unit.坐标.x - 1,unit.坐标.y - 1,1 };
				bool b = true;
				while (!equalRBP({ unit.坐标.x - 1,unit.坐标.y - 1,0 }, { rbp.x,rbp.y,0 }) || b) {
					if (rbp.x >= sets.returnMapmsg().MAPSIZEX || rbp.y >= sets.returnMapmsg().MAPSIZEY || rbp.x < 0 || rbp.y < 0) {
						RBP rbpt = rbp;
						rbpt.num = -1;
						rbps.emplace_back(rbpt);
					}
					else rbps.emplace_back(rbp);
					if (b)b = !b;
					if (rbp.num == 1) {
						rbp.x++;
						if (rbp.x == unit.坐标.x + 1)rbp.num = 2;
					}
					else if (rbp.num == 2) {
						rbp.y++;
						if (rbp.y == unit.坐标.y + 1)rbp.num = 3;
					}
					else if (rbp.num == 3) {
						rbp.x--;
						if (rbp.x == unit.坐标.x - 1)rbp.num = 4;
					}
					else if (rbp.num == 4) {
						rbp.y--;
						if (rbp.y == unit.坐标.y - 1)rbp.num = 1;
					}
				}
				for (int i = 0; i < rbps.size(); ++i)
					if (!(rbps[i].x >= sets.returnMapmsg().MAPSIZEX || rbps[i].y >= sets.returnMapmsg().MAPSIZEY || rbps[i].x < 0 || rbps[i].y < 0) && m[rbps[i].y][rbps[i].x].map_num == 4) m[unit.坐标.y][unit.坐标.x].mapmsg.bridgeps.emplace_back(i);
				if (!m[unit.坐标.y][unit.坐标.x].mapmsg.bridgeps.empty()) m[unit.坐标.y][unit.坐标.x].mapmsg.printbridge = true;
			}
			else if (m[unit.坐标.y][unit.坐标.x].map_num == 5 && work[1] == 6) {
				m[unit.坐标.y][unit.坐标.x].map_num = 2;
				MAPUNLOCK;
				for (int i = unit.坐标.y - 1; i <= unit.坐标.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
					if (i < 0)continue;
					for (int j = unit.坐标.x - 1; j <= unit.坐标.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
						if (j < 0)continue;
						mapcreater.setOnceMapemcp(m, { j,i,0 }, rivers);
					}
				}
				m[unit.坐标.y][unit.坐标.x].price += 1;
			}
			{ MAPUNLOCKED MAPUNLOCK; }
			work[1] = work[2] = 0;
			sets.setGameStatic_tran_environment(unit.类功能.fri - 1, 1);
			for (int i = 0; i < path.size(); ++i) {
				if (equalRBP(path[i], unit.坐标)) {
					path.erase(path.begin() + i);
					break;
				}
			}
			while (!path.empty()) {
				MAPLOCK_UNIQUE;
				if (m[path[0].y][path[0].x].army_num != 0 || (m[path[0].y][path[0].x].build_num != 3 && m[path[0].y][path[0].x].build_num != 4) &&
					m[path[0].y][path[0].x].build_num && !sets.testCampTrue(unit.类功能.fri, m[path[0].y][path[0].x].fri)) {
					path.erase(path.begin()); continue;
				}
				end = path[0];
				bool del = false;
				if (work[0] == 1) {//种树 
					if (m[end.y][end.x].map_num != 1 && m[end.y][end.x].map_num != 5)del = true;
				}
				else if (work[0] == 2) {//除草
					if (m[end.y][end.x].map_num != 1)del = true;
				}
				else if (work[0] == 3) {//砍树
					if (m[end.y][end.x].map_num != 2)del = true;
				}
				else if (work[0] == 4) {//修路
					if (m[end.y][end.x].map_num != 3 || m[end.y][end.x].price < priceOfmap[m[end.y][end.x].map_num - 1])del = true;
				}
				else if (work[0] == 5) {//架桥
					if (m[end.y][end.x].map_num != 4 || m[end.y][end.x].mapmsg.printbridge)del = true;
				}
				MAPUNLOCK;
				if (del) { path.erase(path.begin()); continue; }
				WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
				if (WAY.empty()) { path.erase(path.begin()); continue; }
				else { AddStation("移动"); break; }
			}
			if (path.empty()) {
				for (int n = 1; n < msgs.funcs[2].buttons.size(); ++n) msgs.funcs[2].buttons[n].open = false;
				work[2] = work[1] = work[0] = 0; AddStation("待命");
				msgs.construction = 0;
				if (unit.类功能.fri == sets.returnSelfmask()) {
					sets.chatbar.PushChar("工程队已完成施工项目", 1, 0, unit.坐标);
					if(chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(8);
				}
				return true;
			}
		}
	}
	return false;
}
vector<RBP>& CONSTRUCTION::returnPath() { return path; }
void  CONSTRUCTION::Save_func(ofstream& ofs) const {
	ofs.write((const char*)&work, sizeof(work));
	size_t size = path.size();
	ofs.write((const char*)&size, sizeof(size));
	for (const RBP& rbp : path) rbp.Save(ofs);
}
void  CONSTRUCTION::Load_func(ifstream& ifs) {
	ifs.read((char*)&work, sizeof(work));
	size_t size;
	ifs.read((char*)&size, sizeof(size));
	path.resize(size);
	for (RBP& rbp : path) rbp.Load(ifs);
}



bool GARRISON::驻守() {
	if (Gnum <= numOfgame && !unit.类功能.garrisoned) {
		Gnum = numOfgame;
		unit.类功能.garrisoned = true;
	}
	if (end.num != -1) {
		end = { 0,0,-1 };
		WAY.clear();
	}
	if (!ed && unit.血量 < unit.上限血量) {
		unit.攻击 += 1;
		ed = true;
	}
	if (numOfgame - Gnum >= 2)unit.血量 += 5;
	if (unit.血量 >= unit.上限血量) {
		unit.血量 = unit.上限血量;
		if (ed) {
			unit.攻击 -= 1;
			ed = false;
		}
		return true;
	}
}

void GARRISON::SetDrawGarrisonMsg(SDL_Renderer* rend) {
	vector<string>strs = { u8"驻守中...",
		u8"防御+1",
		ed ? u8"回复状态加成：攻击+1" : u8"" };
	for (int i = 0; i < strs.size(); ++i) {
		if (strs[i].empty())continue;
		SDL_Texture* text = nullptr;
		while (!text) SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
		garrisonmsg.texts.emplace_back(text);
	}
	{ garrisonmsg.garrisonmsg.ed = ed; }
}
void GARRISON::TestDrawGarrisonMsg(SDL_Renderer* rend) {
	if (garrisonmsg.garrisonmsg.ed != ed) {
		if (ed) {
			garrisonmsg.garrisonmsg.ed = ed;
			SDL_Texture* text = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &text, u8"回复状态加成：攻击+1");
			garrisonmsg.texts.emplace_back(text);
		}
		else {
			if (garrisonmsg.texts.size() > 2) {
				SDL_DestroyTexture(garrisonmsg.texts[2]);
				garrisonmsg.texts.erase(garrisonmsg.texts.begin() + 2);
			}
		}
	}
}
void GARRISON::DrawGarrisonMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down) {
	if (garrisonmsg.texts.empty())SetDrawGarrisonMsg(rend);
	else TestDrawGarrisonMsg(rend);
	rec.y += OSIZE / 10;
	for (int n = 0; n < garrisonmsg.texts.size(); ++n) {
		if (rec.y + OSIZE / 5 < top || rec.y > down) {
			rec.y += OSIZE / 5;
			continue;
		}
		SDL_Rect rect = rec;
		SDL_QueryTexture(garrisonmsg.texts[n], NULL, NULL, &rect.w, &rect.h);
		print_portion(rend, garrisonmsg.texts[n], rect, top, down);
		rec.y += rect.h;
	}
	rec.y += OSIZE / 10;
	if (rec.y > top && rec.y < down)Drawline(rend, 2, { 0,rec.y,0 }, { 3 * OSIZE - OSIZE / 4,rec.y,0 }, { 0,0,0,255 });
	rec.y += OSIZE / 10;
}
void GARRISON::DestroyGarrisonMsgRes() {
	for (int i = 0; i < garrisonmsg.texts.size(); ++i)
		if (garrisonmsg.texts[i])SDL_DestroyTexture(garrisonmsg.texts[i]);
	garrisonmsg = {};
}

void GARRISON::Save_func(ofstream& ofs) const {
	ofs.write((const char*)&ed, sizeof(ed));
	ofs.write((const char*)&first, sizeof(first));
	ofs.write((const char*)&Gnum, sizeof(Gnum));
}
void GARRISON::Load_func(ifstream& ifs) {
	ifs.read((char*)&ed, sizeof(ed));
	ifs.read((char*)&first, sizeof(first));
	ifs.read((char*)&Gnum, sizeof(Gnum));
}



void GATHER::采集(HCountry& hcountry, bool player) {
	end = { 0,0,-1 };
	WAY.clear();
	AddStation("采集");
	DelStation("赴工");
	if (!player) 行动点数 = 单位集[unit.unit_num - 1].行动点数;
}
void GATHER::chargeGatherRBP(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, HCountry& hcountry) {
	bool br = false;
	vector<RBP>rbps;
	for (int i = 0; i < houserbp.size(); ++i) {
		if (chargeDistance(unit.坐标, houserbp[i].msg.house, 2, 1)) {
			br = true;
			rbps.emplace_back(houserbp[i].msg.house);
		}
	}

	if (br) {
		for (RBP rbp : rbps) rbp = { unit.坐标.x - rbp.x,unit.坐标.y - rbp.y,0 };
		RBP Erbp = {};
		for (RBP rbp : rbps)Erbp = { Erbp.x + rbp.x,Erbp.y + rbp.y,0 };
		if (Erbp.x < 0)Erbp.x = 0;
		else if (Erbp.x >= sets.returnMapmsg().MAPSIZEX)Erbp.x = sets.returnMapmsg().MAPSIZEX - 1;
		if (Erbp.y < 0)Erbp.y = 0;
		else if (Erbp.y >= sets.returnMapmsg().MAPSIZEY)Erbp.y = sets.returnMapmsg().MAPSIZEY - 1;
		{
			bool b = false;
			for (int i = 0; i < houserbp.size(); ++i) {
				if (chargeDistance(unit.坐标, houserbp[i].msg.house, 2, 1)) {
					b = true;
					break;
				}
			}
			if (b)Erbp = chargeMaprbp(m, lked, houserbp, hcountry, true);
		}
		命令("赴工", Erbp);//赴工地点的特殊处理
		MAPLOCK_GUARD;
		m[unit.坐标.y][unit.坐标.x].army_num = unit.unit_num;
		m[unit.坐标.y][unit.坐标.x].fri = unit.类功能.fri;
	}
	else TestNowRBP(m, lked, hcountry);
}

void GATHER::looking(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, Mapmsg& lm) {
	if (Lookedothernum > 2) {
		vector<RBP>places;
		for (int i = unit.坐标.y - 2; i <= unit.坐标.y + 2 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = unit.坐标.x - 2; j <= unit.坐标.x + 2 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				RBP rbp;
				MAPLOCK_GUARD;
				if (m[i][j].army_num == 0 && m[i][j].map_num != 6) {
					rbp = { j,i,0 };
					places.emplace_back(rbp);
				}
			}
		}
		while (!places.empty()) {
			int num = rand() % places.size();
			if (!chargeDistance(unit.坐标, end, 3, 0)) {
				places.erase(places.begin() + num);
				continue;
			}
			vector<RBP>v1 = astar.AStar_Search(m, lked, unit.坐标, places[num], 0);
			vector<RBP>v2 = astar.AStar_Search(m, lked, places[num], end, 0);
			if (!v1.empty() || !v2.empty()) {
				WAY.clear();
				for (RBP rbp : v2) WAY.emplace_back(rbp);
				for (RBP rbp : v1) WAY.emplace_back(rbp);
				Lookedothernum = 0;
				break;
			}
			else places.erase(places.begin() + num);
		}
		return;
	}
	//检测目及一圈的目的类型区块，符合将目的地设置为此坐标
	if (FindStation("赴工")) {
		MAPLOCK_UNIQUE;
		if (WAY.size() <= 2 && chargeNeighboringRBP(unit.坐标, end) && (m[end.y][end.x].army_num || m[end.y][end.x].build_num)) {
			for (int i = unit.坐标.y - 1; i <= unit.坐标.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
				if (i < 0)continue;
				for (int j = unit.坐标.x - 1; j <= unit.坐标.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
					if (j < 0)continue;
					if (!equalRBP(end, { j,i,0 }) && m[i][j].army_num == 0 && m[i][j].build_num == 0) {
						if (m[i][j].map_num == end.num) end = { j,i,end.num };
						else if (m[i][j].map_num == 2) end = { j,i,end.num };
						else if (m[i][j].map_num == 3) end = { j,i,end.num };
						else if (m[i][j].map_num == 4) end = { j,i,end.num };
						else if (m[i][j].map_num == 1) end = { j,i,end.num };
						break;
					}
				}
			}
		}
		else {
			vector<RBP>allrbp;
			for (int i = unit.坐标.y - 1; i <= unit.坐标.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
				if (i < 0)continue;
				for (int j = unit.坐标.x - 1; j <= unit.坐标.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
					if (j < 0)continue;
					if (m[i][j].map_num == end.num && m[i][j].army_num == 0 && m[i][j].build_num == 0) {
						RBP rbp;
						rbp = { j,i,end.num };
						allrbp.emplace_back(rbp);
					}
				}
			}
			if (!allrbp.empty()) {
				MAPUNLOCK;
				int num = rand() % allrbp.size();
				end = allrbp[num];
				WAY = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, end);
				bool br = false;
				for (RBP rbp : gather_rbp) {
					if (equalRBP(end, rbp)) {
						br = true;
						break;
					}
				}
				if (!br) gather_rbp.emplace_back(allrbp[num]);
			}
		}
		{ MAPUNLOCKED MAPUNLOCK; }
	}
}

int GATHER::chargeAIresource(HCountry& hcountry) {
	if (hcountry.回合生产.食物 + hcountry.回合消耗.食物 < 0)return 2;
	if (hcountry.回合生产.木材 + hcountry.回合消耗.木材 < 0)return 2;
	if (hcountry.回合生产.石材 + hcountry.回合消耗.石材 < 0)return 3;
	if (hcountry.回合生产.贝壳 + hcountry.回合消耗.贝壳 < 0)return 4;
}
int GATHER::TestMinRes(HCountry& hcountry) {
	int mask = 0;
	int value = INT_MAX;
	if (hcountry.回合生产.食物 + hcountry.回合消耗.食物 < value) { value = hcountry.回合生产.食物 + hcountry.回合消耗.食物; mask = 1; }
	if (hcountry.回合生产.木材 + hcountry.回合消耗.木材 < value) { value = hcountry.回合生产.木材 + hcountry.回合消耗.木材; mask = 2; }
	if (hcountry.回合生产.石材 + hcountry.回合消耗.石材 < value) { value = hcountry.回合生产.石材 + hcountry.回合消耗.石材; mask = 3; }
	if (hcountry.回合生产.贝壳 + hcountry.回合消耗.贝壳 < value) { value = hcountry.回合生产.贝壳 + hcountry.回合消耗.贝壳; mask = 4; }
	return mask;
}
void GATHER::TestNowRBP(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry) {
	MAPLOCK_UNIQUE;
	if (m[unit.坐标.y][unit.坐标.x].map_num == 2 || m[unit.坐标.y][unit.坐标.x].map_num == 3 || m[unit.坐标.y][unit.坐标.x].map_num == 4) {
		MAPUNLOCK;
		return;
	}
	int mask = TestMinRes(hcountry);
	RBP rbp = {};
	if (m[unit.坐标.y][unit.坐标.x].map_num == 1) {
		for (int i = unit.坐标.y - 1; i <= unit.坐标.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = unit.坐标.x - 1; j <= unit.坐标.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				if (equalRBP({ j,i,0 }, unit.坐标))continue;
				if (m[i][j].map_num == 2 && (mask == 1 || mask == 2) || m[i][j].map_num == 3 && mask == 3 || m[i][j].map_num == 4 && (mask == 1 || mask == 4)) {
					rbp = { j,i,0 };
					break;
				}
			}
			if (rbp.num != -1)break;
		}
	}
	else if (m[unit.坐标.y][unit.坐标.x].map_num == 5) {
		for (int i = unit.坐标.y - 1; i <= unit.坐标.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = unit.坐标.x - 1; j <= unit.坐标.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				if (equalRBP({ j,i,0 }, unit.坐标))continue;
				if (m[i][j].map_num == 2 && (mask == 1 || mask == 2) || m[i][j].map_num == 3 && mask == 3 || m[i][j].map_num == 4 && (mask == 1 || mask == 4)) {
					rbp = { j,i,0 };
					break;
				}
			}
			if (rbp.num != -1)break;
		}
		if (rbp.num == -1) {
			for (int i = unit.坐标.y - 1; i <= unit.坐标.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
				if (i < 0)continue;
				for (int j = unit.坐标.x - 1; j <= unit.坐标.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
					if (j < 0)continue;
					if (equalRBP({ j,i,0 }, unit.坐标))continue;
					if (m[i][j].map_num == 2 && mask == 1) {
						rbp = { j,i,0 };
						break;
					}
				}
				if (rbp.num != -1)break;
			}
		}
	}
	if (rbp.num != -1) {
		命令("赴工", rbp);//赴工地点的特殊处理
		m[unit.坐标.y][unit.坐标.x].army_num = unit.unit_num;
		m[unit.坐标.y][unit.坐标.x].fri = unit.类功能.fri;
	}
	else {
		MAPUNLOCK;
		vector<RBP>rbps = {};
		for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
			for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (lked[i][j].vised) {
					MAPLOCK_GUARD;
					if (m[i][j].map_num == 2 || m[i][j].map_num == 3) {
						RBP rbp = { j,i,0 };
						rbps.emplace_back(rbp);
					}
				}
			}
		}
		while (!rbps.empty()) {
			int num = rand() % rbps.size();
			MAPLOCK_UNIQUE;
			if (m[rbps[num].y][rbps[num].x].army_num != 0 || m[rbps[num].y][rbps[num].x].build_num != 0) {
				rbps.erase(rbps.begin() + num);
				continue;
			}
			MAPUNLOCK;
			if (SetWay(m, lked, rbps[num])) {
				AddStation("赴工");
				m[unit.坐标.y][unit.坐标.x].army_num = unit.unit_num;
				m[unit.坐标.y][unit.坐标.x].fri = unit.类功能.fri;
				break;
			}
			else {
				rbps.erase(rbps.begin() + num);
				continue;
			}
		}
	}
	{ MAPUNLOCKED MAPUNLOCK; }
}
RBP GATHER::chargeMaprbp(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, HCountry& hcountry, Mapmsg& mapmsg) {//给外出的平民设置一个目的地坐标
	int resnum = chargeAIresource(hcountry);
	RBP rbp = { 0,0,-1 };
	{
		int num = -1;
		int value = INT_MAX;
		for (int i = gather_rbp.size() - 1; i >= 0; --i) {
			MAPLOCK_UNIQUE;
			if (gather_rbp[i].num != m[gather_rbp[i].y][gather_rbp[i].x].map_num)continue;
			MAPUNLOCK;
			int vt = astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, gather_rbp[i]).size();
			MAPLOCK_GUARD;
			if (!vt || m[gather_rbp[i].y][gather_rbp[i].x].army_num != 0 || m[gather_rbp[i].y][gather_rbp[i].x].build_num != 0) {
				gather_rbp.erase(gather_rbp.begin() + i);
				continue;
			}
			{
				bool br = false;
				for (int j = 0; j < houserbp.size(); ++j) {
					if (chargeDistance(gather_rbp[i], houserbp[j].msg.house, 2, 1)) {
						br = true;
						break;
					}
				}
				if (br) {
					gather_rbp.erase(gather_rbp.begin() + i);
					continue;
				}
			}
			if (value > vt) {
				value = vt;
				num = i;
			}
		}
		if (num >= 0 && gather_rbp.size() > num) {
			rbp = gather_rbp[num];
			return rbp;
		}
	}
	{
		if (resnum == 2) {
			if (!mapmsg.F.empty()) {
				rbp = mapmsg.F[rand() % mapmsg.F.size()];
				rbp.num = resnum;
				return rbp;
			}
		}
		else if (resnum == 3) {
			if (!mapmsg.M.empty()) {
				rbp = mapmsg.M[rand() % mapmsg.M.size()];
				rbp.num = resnum;
				return rbp;
			}
		}
		else if (resnum == 4) {
			if (!mapmsg.R.empty()) {
				rbp = mapmsg.R[rand() % mapmsg.R.size()];
				rbp.num = resnum;
				return rbp;
			}
		}
	}
	int dirs[8][2] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1}, {-1, -1}, {-1, 1}, {1, -1}, {1, 1} };
	int r = rand() % 8;
	int num = 0;
	while (num <= 20) {
		num++;
		int r = rand() % 8;
		rbp.x = (rand() % 5 + 10) * dirs[r][0] + unit.坐标.x;
		rbp.y = (rand() % 5 + 10) * dirs[r][1] + unit.坐标.y;
		if (equalRBP(unit.坐标, rbp))continue;
		if (rbp.x >= sets.returnMapmsg().MAPSIZEX || rbp.x < 0 || rbp.y >= sets.returnMapmsg().MAPSIZEY || rbp.y < 0)continue;
		MAPLOCK_UNIQUE;
		if (m[rbp.y][rbp.x].map_num == 6)continue;
		if (m[rbp.y][rbp.x].fri != 0)continue;
		MAPUNLOCK;
		if (astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp).empty()) continue;
		rbp.num = resnum;//在移动路径中寻找resnum区块，若找到而未达到目的地就将目的地改为可见目标区块坐标
		{
			bool b = false;
			for (int i = 0; i < houserbp.size(); ++i) {
				if (getDistance(rbp, houserbp[i].msg.house) <= 4) {
					b = true;
					break;
				}
			}
			if (b)continue;
			else return rbp;
		}
		break;
	}
	num = 0;
	while (num <= 120) {
		num++;
		rbp.x = rand() % sets.returnMapmsg().MAPSIZEX;
		rbp.y = rand() % sets.returnMapmsg().MAPSIZEY;
		if (equalRBP(unit.坐标, rbp))continue;
		MAPLOCK_UNIQUE;
		if (m[rbp.y][rbp.x].map_num == 6)continue;
		if (m[rbp.y][rbp.x].fri != 0)continue;
		MAPUNLOCK;
		if (astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp).empty()) continue;
		if (getDistance(根, rbp) < 12 || getDistance(根, rbp) > 25)continue;
		rbp.num = resnum;
		{
			bool b = false;
			for (int i = 0; i < houserbp.size(); ++i) {
				if (getDistance(rbp, houserbp[i].msg.house) <= 4) {
					b = true;
					break;
				}
			}
			if (b)continue;
			else return rbp;
		}
		break;
	}
	num = 0;
	while (num <= 10) {
		num++;
		rbp.x = rand() % sets.returnMapmsg().MAPSIZEX;
		rbp.y = rand() % sets.returnMapmsg().MAPSIZEY;
		if (equalRBP(unit.坐标, rbp))continue;
		MAPLOCK_UNIQUE;
		if (m[rbp.y][rbp.x].map_num == 6)continue;
		if (m[rbp.y][rbp.x].fri != 0)continue;
		MAPUNLOCK;
		if (astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp).empty()) continue;
		rbp.num = resnum;
		{
			bool b = false;
			for (int i = 0; i < houserbp.size(); ++i) {
				if (getDistance(rbp, houserbp[i].msg.house) <= 4) {
					b = true;
					break;
				}
			}
			if (b)continue;
			else return rbp;
		}
		break;
	}
	return rbp;
}
RBP GATHER::chargeMaprbp(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, HCountry& hcountry) {//给外出的平民设置一个目的地坐标
	int dirs[8][2] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1}, {-1, -1}, {-1, 1}, {1, -1}, {1, 1} };
	RBP rbp = { 0,0,-1 };
	int num = 0;
	while (num <= 20) {
		num++;
		int r = rand() % 8;
		int x = (rand() % 5 + 10) * dirs[r][0] + unit.坐标.x;
		int y = (rand() % 5 + 10) * dirs[r][1] + unit.坐标.y;
		if (x >= sets.returnMapmsg().MAPSIZEX || x < 0 || y >= sets.returnMapmsg().MAPSIZEY || y < 0)continue;
		MAPLOCK_UNIQUE;
		if (m[y][x].map_num == 6)continue;
		if (m[y][x].fri != 0)continue;
		MAPUNLOCK;
		if (astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp).empty()) continue;
		rbp.x = x;
		rbp.y = y;
		rbp.num = 0;//在移动路径中寻找resnum区块，若找到而未达到目的地就将目的地改为可见目标区块坐标
		{
			bool b = false;
			for (int i = 0; i < houserbp.size(); ++i) {
				if (getDistance(rbp, houserbp[i].msg.house) <= 4) {
					b = true;
					break;
				}
			}
			if (b)continue;
		}
		break;
	}
	num = 0;
	while (num <= 120) {
		num++;
		rbp.x = rand() % sets.returnMapmsg().MAPSIZEX;
		rbp.y = rand() % sets.returnMapmsg().MAPSIZEY;
		MAPLOCK_UNIQUE;
		if (m[rbp.y][rbp.x].map_num == 6)continue;
		if (m[rbp.y][rbp.x].fri != 0)continue;
		MAPUNLOCK;
		if (astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp).empty()) continue;
		if (getDistance(根, rbp) < 12 || getDistance(根, rbp) > 25)continue;
		{
			bool b = false;
			for (int i = 0; i < houserbp.size(); ++i) {
				if (getDistance(rbp, houserbp[i].msg.house) <= 4) {
					b = true;
					break;
				}
			}
			if (b)continue;
		}
		rbp.num = 0;
		break;
	}
	num = 0;
	while (num <= 10) {
		num++;
		rbp.x = rand() % sets.returnMapmsg().MAPSIZEX;
		rbp.y = rand() % sets.returnMapmsg().MAPSIZEY;
		MAPLOCK_UNIQUE;
		if (m[rbp.y][rbp.x].map_num == 6)continue;
		if (m[rbp.y][rbp.x].fri != 0)continue;
		MAPUNLOCK;
		if (astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp).empty()) continue;
		{
			bool b = false;
			for (int i = 0; i < houserbp.size(); ++i) {
				if (getDistance(rbp, houserbp[i].msg.house) <= 4) {
					b = true;
					break;
				}
			}
			if (b)continue;
		}
		rbp.num = 0;
		break;
	}
	return rbp;
}
RBP GATHER::chargeMaprbp(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, HCountry& hcountry, bool AIHumansFindTrueRBP) {
	int resnum = chargeAIresource(hcountry);
	RBP rbp = { 0,0,-1 };
	int num = 0;
	while (num <= 20) {
		num++;
		rbp.x = rand() % sets.returnMapmsg().MAPSIZEX;
		rbp.y = rand() % sets.returnMapmsg().MAPSIZEY;
		if (equalRBP(unit.坐标, rbp))continue;
		MAPLOCK_UNIQUE;
		if (m[rbp.y][rbp.x].map_num == 6)continue;
		if (m[rbp.y][rbp.x].fri != 0)continue;
		MAPUNLOCK;
		if (astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp).empty()) continue;
		rbp.num = resnum;
		{
			bool b = false;
			for (int i = 0; i < houserbp.size(); ++i) {
				if (chargeDistance(rbp, houserbp[i].msg.house, 2, 1)) {
					b = true;
					break;
				}
			}
			if (b)continue;
		}
		break;
	}
	return rbp;
}

void GATHER::赴工(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units) {
	if (FindStation("服役")) {
		if (hcountry.库存资源.食物 / 0.4 > hcountry.资源库存上限.食物 && hcountry.库存资源.木材 / 0.4 > hcountry.资源库存上限.木材 &&
			hcountry.库存资源.石材 / 0.4 > hcountry.资源库存上限.石材 && hcountry.库存资源.贝壳 / 0.4 > hcountry.资源库存上限.贝壳)return;
		RBP rbp = {};
		int num = 0;
		while (1) {
			rbp = chargeMaprbp(m, lked, houserbp, hcountry, mapmsg);
			if (astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp).empty()) {
				num++;
				if (num >= 3)return;
				continue;
			}
			else break;
		}
		命令("赴工", rbp);//赴工地点的特殊处理
		MAPLOCK_GUARD;
		m[unit.坐标.y][unit.坐标.x].army_num = unit.unit_num;
		m[unit.坐标.y][unit.坐标.x].fri = unit.类功能.fri;
	}
	if (hcountry.总人口.劳作 > hcountry.总人口.劳作上限)return;
	if ((!hcountry.countrybuilded[0] && hcountry.develop) || FindStation("待命")) {
		RBP rbp = {};
		int num = 0;
		while (1) {//不能让这里死循环，记得加一个被动终止条件
			rbp = chargeMaprbp(m, lked, houserbp, hcountry, mapmsg);
			if (astar.AStar_Search(unit.unit_num,m, lked, unit.坐标, rbp).empty()) {
				num++;
				if (num >= 3)return;
				continue;
			}
			else break;
		}
		命令("赴工", rbp);//赴工地点的特殊处理
	}
	else if (FindStation("等待") || FindStation("休息") || StationEmpty()) {
		for (int i = 0; i < units.size(); ++i) {
			if (units[i]->return_unit().类功能.kind == "建筑" && equalRBP(units[i]->return_unit().坐标, unit.坐标) &&
				(units[i]->return_unit().unit_num == 1 || units[i]->return_unit().unit_num == 2)) {
				units[i]->changeman(1);
				RBP rbp = {};
				int num = 0;
				while (1) {
					rbp = chargeMaprbp(m, lked, houserbp, hcountry, mapmsg);
					if (astar.AStar_Search(unit.unit_num, m, lked, unit.坐标, rbp).empty()) {
						num++;
						if (num >= 3)return;
						continue;
					}
					else break;
				}
				命令("赴工", rbp);//赴工地点的特殊处理
				MAPLOCK_GUARD;
				m[unit.坐标.y][unit.坐标.x].army_num = unit.unit_num;
				m[unit.坐标.y][unit.坐标.x].fri = unit.类功能.fri;
				break;
			}
		}
	}
}

void GATHER::SetDrawGatherMsg(vector<vector<MAP>>& m, SDL_Renderer* rend) {
	MAPLOCK_UNIQUE;
	Resource haved = map_res[m[unit.坐标.y][unit.坐标.x].map_num - 1];
	if (m[unit.坐标.y][unit.坐标.x].mapmsg.D_Mountain)haved = map_res[4];
	MAPUNLOCK;
	vector<string>str = { u8"采集中...",
		 u8"当前区块回合采集资源量 ",
		u8"食物 " + to_string(haved.食物) + u8"  木材 " + to_string(haved.木材),
		u8"石材 " + to_string(haved.石材) + u8"  贝壳 " + to_string(haved.贝壳) };
	for (int i = 0; i < str.size(); ++i) {
		if (str[i].empty())continue;
		SDL_Texture* text = nullptr;
		while (!text) SetTTFTexture(rend, sets.returnfont_O5(), &text, str[i]);
		texts.emplace_back(text);
	}
}
void GATHER::DrawGatherMsg(vector<vector<MAP>>& m, SDL_Renderer* rend, SDL_Rect& rec, int top, int down) {
	if (texts.empty())SetDrawGatherMsg(m, rend);
	rec.y += OSIZE / 10;
	for (int n = 0; n < texts.size(); ++n) {
		if (rec.y + OSIZE / 5 < top || rec.y > down) {
			rec.y += OSIZE / 5;
			continue;
		}
		SDL_Rect rect = rec;
		SDL_QueryTexture(texts[n], NULL, NULL, &rect.w, &rect.h);
		print_portion(rend, texts[n], rect, top, down);
		rec.y += rect.h;
	}
	rec.y += OSIZE / 10;
	if (rec.y > top && rec.y < down)Drawline(rend, 2, { 0,rec.y,0 }, { 3 * OSIZE - OSIZE / 4,rec.y,0 }, { 0,0,0,255 });
	rec.y += OSIZE / 10;
}
void GATHER::DestroyGatherMsgRes() {
	for (int i = 0; i < texts.size(); ++i) if (texts[i])SDL_DestroyTexture(texts[i]);
	texts = {};
}

void GATHER::Save_func(ofstream& ofs) const {
	size_t size = gather_rbp.size();
	ofs.write((const char*)&size, sizeof(size));
	for (const RBP& rbp : gather_rbp) rbp.Save(ofs);
}
void GATHER::Load_func(ifstream& ifs) {
	size_t size;
	ifs.read((char*)&size, sizeof(size));
	gather_rbp.resize(size);
	for (RBP& rbp : gather_rbp) rbp.Load(ifs);
}



void WORK::工作(vector<vector<MAP>>& m, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	for (auto& u : units) {
		if (u->return_unit().类功能.kind == "建筑" && equalRBP(u->return_unit().坐标, unit.坐标) && u->return_unit().name == unit.other_id &&
			((u->FindStation("待命") || u->FindStation("等待") || u->FindStation("生产")) ||
				u->return_unit().人力 < u->return_unit().上限人力)) {
			auto ping = dynamic_cast<RECRUIT*>(u.get());
			if (ping != nullptr)ping->chargehuman(m, units);
			break;
		}
	}
	DelStation("赴职");
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
	end = { 0,0,-1 };
	WAY.clear();
}



void SERVICE::服役(vector<vector<MAP>>& m, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	MAPLOCK_GUARD;
	if (m[unit.坐标.y][unit.坐标.x].buildingmsg.downOfbuild) {
		for (auto& u : units) {
			if (u->return_unit().类功能.kind == "建筑" && u->return_unit().unit_num == 1) {
				auto ping = dynamic_cast<BUILDING*>(u.get());
				if (ping != nullptr)ping->setTrueOfBuild(unit.坐标);
				break;
			}
		}
	}
	AddStation("服役");
	DelStation("赴役");
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
	end = { 0,0,-1 };
	WAY.clear();
}
void SERVICE::服役(vector<vector<MAP>>& m, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, bool player) {
	MAPLOCK_GUARD;
	if (m[unit.坐标.y][unit.坐标.x].buildingmsg.downOfbuild) {
		for (auto& u : units) {
			if (u->return_unit().类功能.kind == "建筑" && u->return_unit().unit_num == 1) {
				auto ping = dynamic_cast<BUILDING*>(u.get());
				if (ping != nullptr)ping->setTrueOfBuild(unit.坐标, true);
				break;
			}
		}
	}
	AddStation("服役");
	DelStation("赴役");
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
	end = { 0,0,-1 };
	WAY.clear();
}



void BACKHOME::回家(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	bool br = false;
	for (auto& u : units) {
		if (u->return_unit().类功能.kind == "建筑" && home_id == u->return_unit().name &&
			(u->return_unit().unit_num == 1 || u->return_unit().unit_num == 2)) {
			if (!equalRBP(u->return_unit().坐标, unit.坐标)) {
				根 = u->return_unit().坐标;
				setbackhome(m, lked);
				return;
			}
			vector<string>list;
			if (u->return_unit().unit_num == 1) {
				if (u->FindStation("删除"))continue;
				auto ping = dynamic_cast<主城*>(u.get());
				if (ping != nullptr) {
					list = ping->returnlist();
					for (string s : list) {
						if (s == unit.name) {
							br = true;
							u->changeman(-1);
							if (u->FindStation("收起")) {
								AddStation("搬家");
								DelStation("回家");
							}
							else {
								AddStation("休息");
								DelStation("回家");
							}
							break;
						}
					}
				}
				if (br)break;
			}
			if (u->return_unit().unit_num == 2) {
				if (u->FindStation("删除"))continue;
				auto ping = dynamic_cast<民房*>(u.get());
				if (ping != nullptr) {
					list = ping->returnlist();
					for (string s : list) {
						if (s == unit.name) {
							br = true;
							u->changeman(-1);
							AddStation("休息");
							DelStation("回家");
							break;
						}
					}
				}
				if (br)break;
			}
		}
		if (u->return_unit().类功能.kind == "单位" && (u->return_unit().unit_num == 9 || u->return_unit().unit_num == 10)) {
			if (u->return_unit().unit_num == 9) {
				auto ping = dynamic_cast<主城工程队*>(u.get());
				if (ping != nullptr && ping->returnNAME() == home_id) { AddStation("待命"); return; }
			}
			if (u->return_unit().unit_num == 10) {
				auto ping = dynamic_cast<民房工程队*>(u.get());
				if (ping != nullptr && ping->returnNAME() == home_id) { AddStation("待命"); return; }
			}
		}
	}
	if (!br) {
		while (1) {
			if (rand() % 2 == 0) {
				end.x = (rand() % 2 == 0 ? 0 : sets.returnMapmsg().MAPSIZEX - 1);
				end.y = rand() % sets.returnMapmsg().MAPSIZEY;
			}
			else {
				end.y = (rand() % 2 == 0 ? 0 : sets.returnMapmsg().MAPSIZEY - 1);
				end.x = rand() % sets.returnMapmsg().MAPSIZEX;
			}
			MAPLOCK_UNIQUE;
			if (m[end.y][end.x].map_num == 6 || m[end.y][end.x].map_num == 0) {
				MAPUNLOCK;
				continue;
			}
			MAPUNLOCK;
			WAY = astar.AStar_Search(unit.unit_num,m, lked, unit.坐标, end);
			if (WAY.empty())continue;
			ClearWhattodo();
			AddStation("离开");
			hcountry.总单位.armynum[unit.unit_num - 1]--;
			break;
		}
		return;
	}
	MAPLOCK_GUARD;
	if (m[unit.坐标.y][unit.坐标.x].armyvalue > 0)m[unit.坐标.y][unit.坐标.x].armyvalue--;
	if (m[unit.坐标.y][unit.坐标.x].armyvalue == 0) {
		m[unit.坐标.y][unit.坐标.x].army_num = 0;
	}
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
	end = { 0,0,-1 };
	WAY.clear();
}



void DRILL::训练(vector<vector<MAP>>& m, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, bool player) {
	for (auto& u : units) {
		if (u->return_unit().类功能.kind == "建筑" && equalRBP(u->return_unit().坐标, unit.坐标) &&
			u->return_unit().name == unit.other_id /*&& u->AddStation("等待")*/) {
			auto ping = dynamic_cast<TRAIN*>(u.get());
			if (ping != nullptr) {
				ping->sethumansOfplayer();
			}
			break;
		}
	}
	MAPLOCK_GUARD;
	if (m[unit.坐标.y][unit.坐标.x].armyvalue > 0)m[unit.坐标.y][unit.坐标.x].armyvalue--;
	if (m[unit.坐标.y][unit.坐标.x].armyvalue == 0)m[unit.坐标.y][unit.坐标.x].army_num = 0;
	AddStation("训练");
	DelStation("参军");
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
	WAY.clear();
}



void BUILDING_MAJORCITY::buildedcity(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (numOfBuildingCity >= 建筑集[0].建造回合数) {
		MAPLOCK_UNIQUE;
		m[unit.坐标.y][unit.坐标.x].build_num = 1;
		m[unit.坐标.y][unit.坐标.x].fri = unit.类功能.fri;
		m[unit.坐标.y][unit.坐标.x].buildingmsg.downOfbuild = false;
		m[unit.坐标.y][unit.坐标.x].buildingmsg.frimask = 0;
		MAPUNLOCK;
		for (int j = unit.坐标.y - 1; j <= unit.坐标.y + 1 && j < sets.returnMapmsg().MAPSIZEY; ++j) {
			if (j < 0)continue;
			for (int k = unit.坐标.x - 1; k <= unit.坐标.x + 1 && k < sets.returnMapmsg().MAPSIZEX; ++k) {
				if (k < 0)continue;
				builded[j][k].humanhouse = true;
				builded[j][k].otherbuild = true;
				lked[j][k].visit = true;
				lked[j][k].vised = true;
			}
		}
		HouseArea H;
		H.msg.house = unit.坐标;
		houserbp.emplace_back(H);
		pushOfhouse(m, unit.坐标, houserbp, plants);
		int num = 1;
		Build b = 建筑集[num - 1];
		b.坐标.x = unit.坐标.x;
		b.坐标.y = unit.坐标.y;
		b.坐标.num = 0;
		units.emplace_back(make_shared<主城>(b, unit.类功能.fri));
		if (unit.类功能.fri == sets.returnSelfmask()) {
			sets.chatbar.PushChar(u8"建筑建造完成:主城", 1, 0, b.坐标);
			musicer.playsound(8);
		}
		sets.setGameStatic_build(unit.类功能.fri - 1, 1);
		hcountry.buildedcity = true;
		hcountry.总建筑.buildnum[num - 1]++;
		hcountry.countrybuilded[1] = true;
		hcountry.主城坐标 = b.坐标;
		if (unit.类功能.fri == sets.returnSelfmask())sets.setMaincityRBP(b.坐标);
		numOfBuildingCity = 0;
		for (int i = 0; i < units.size(); ++i) {
			if (units[i]->return_unit().类功能.kind == "建筑" && units[i]->return_unit().unit_num == 1) {
				for (int j = 0; j < units.size(); ++j) {
					if (i == j)break;
					auto ping = dynamic_cast<主城*>(units[i].get());
					if (ping != nullptr)ping->setNameList(units[j]->return_unit().name);
					auto pingt = dynamic_cast<平民*>(units[j].get());
					if (pingt != nullptr)pingt->sethome(b.坐标, ping->return_unit().name);
				}
			}
		}
		for (int i = 0; i < units.size(); ++i) {
			if (units[i]->return_unit().name == unit.name) {
				auto ping = dynamic_cast<MOVE*>(units[i].get());
				if (ping != nullptr) {
					ping->setbackhome(m, lked);
					DelStation("建造主城");
				}
			}
		}
	}
	else if (unit.类功能.gm + 1 == numOfgame) numOfBuildingCity++;
}
void BUILDING_MAJORCITY::buildingcity(vector<vector<MAP>>& m, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	RBP rbp = unit.坐标;
	rbp.num = 1;
	if (AllMapKindOne) {
		for (int i = rbp.y - 2; i <= rbp.y + 2 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = rbp.x - 2; j <= rbp.x + 2 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				MAPLOCK_GUARD;
				m[i][j].map_num = 1;
			}
		}
	}
	hcountry.countrybuilded[0] = true;
	MAPLOCK_GUARD;
	m[rbp.y][rbp.x].buildingmsg.downOfbuild = true;
	AddStation("建造主城");
}
bool BUILDING_MAJORCITY::建造民房(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	cout << UTG(":)") << endl;
	return false;
}
bool BUILDING_MAJORCITY::建造主城(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	cout << UTG(":)") << endl;
	return false;
}
void BUILDING_MAJORCITY::SetDrawBuildingMajorMsg(SDL_Renderer* rend) {
	vector<string>strs = {};
	if (unit.unit_num == 8 || unit.unit_num == 9) {
		strs = { u8"建造主城中...",
			u8"已建回合 " + to_string(numOfBuildingCity) + u8" 所需回合 " + to_string(建筑集[0].建造回合数) };
		buildmajormsg.buildmajormsg.value = numOfBuildingCity;
	}
	else if (unit.unit_num == 10) {
		strs = { u8"建造民房中...",
			u8"已建回合 " + to_string(numOfBuildingCivihouse) + u8" 所需回合 " + to_string(建筑集[1].建造回合数) };
		buildmajormsg.buildmajormsg.value = numOfBuildingCivihouse;
	}
	for (int i = 0; i < strs.size(); ++i) {
		if (strs[i].empty())continue;
		SDL_Texture* text = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
		buildmajormsg.texts.emplace_back(text);
	}
}
void BUILDING_MAJORCITY::TestDrawBuildingMajorMsg(SDL_Renderer* rend) {
	if (unit.unit_num == 8 || unit.unit_num == 9) {
		if (buildmajormsg.buildmajormsg.value != numOfBuildingCity) {
			buildmajormsg.buildmajormsg.value = numOfBuildingCity;
			SDL_DestroyTexture(buildmajormsg.texts[1]);
			buildmajormsg.texts[1] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &buildmajormsg.texts[1], u8"已建回合 " + to_string(numOfBuildingCity) + u8" 所需回合 " + to_string(建筑集[0].建造回合数));
		}
	}
	else if (unit.unit_num == 10) {
		if (buildmajormsg.buildmajormsg.value != numOfBuildingCivihouse) {
			buildmajormsg.buildmajormsg.value = numOfBuildingCivihouse;
			SDL_DestroyTexture(buildmajormsg.texts[1]);
			buildmajormsg.texts[1] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &buildmajormsg.texts[1], u8"已建回合 " + to_string(numOfBuildingCivihouse) + u8" 所需回合 " + to_string(建筑集[1].建造回合数));
		}
	}
}
void BUILDING_MAJORCITY::DrawBuildingMajorMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down) {
	if (buildmajormsg.texts.empty())SetDrawBuildingMajorMsg(rend);
	else TestDrawBuildingMajorMsg(rend);
	rec.y += OSIZE / 10;
	for (int n = 0; n < buildmajormsg.texts.size(); ++n) {
		if (rec.y + OSIZE / 5 < top || rec.y > down) {
			rec.y += OSIZE / 5;
			continue;
		}
		SDL_Rect rect = rec;
		SDL_QueryTexture(buildmajormsg.texts[n], NULL, NULL, &rect.w, &rect.h);
		print_portion(rend, buildmajormsg.texts[n], rect, top, down);
		rec.y += rect.h;
		if (n == 0 && !(rec.y + OSIZE / 5 < top || rec.y > down)) {
			SDL_Rect r = rect;
			r.y = rec.y;
			if (r.y < top && r.y + OSIZE / 5 > top) {
				r.h = r.y + OSIZE / 5 - top;
				r.y = top;
			}
			else if (r.y + OSIZE / 5 > down && r.y < down)r.h = down - r.y;
			r.w = (3 * OSIZE - OSIZE / 4 - r.x);
			Drawrect(rend, r, { 0,0,0,255 }, false);
			if (numOfBuildingCity) {
				r.w = r.w * numOfBuildingCity / 建筑集[0].建造回合数;
				Drawrect(rend, r, { 255,255,255,255 }, false);
			}
			else if (numOfBuildingCivihouse) {
				r.w = r.w * numOfBuildingCivihouse / 建筑集[1].建造回合数;
				Drawrect(rend, r, { 255,255,255,255 }, false);
			}
			rec.y += rect.h;
		}
	}
	rec.y += OSIZE / 10;
	if (rec.y > top && rec.y < down)Drawline(rend, 2, { 0,rec.y,0 }, { 3 * OSIZE - OSIZE / 4,rec.y,0 }, { 0,0,0,255 });
	rec.y += OSIZE / 10;
}
void BUILDING_MAJORCITY::DestroyBuildingMajorMsgRes() {
	for (int i = 0; i < buildmajormsg.texts.size(); ++i)
		if (buildmajormsg.texts[i])SDL_DestroyTexture(buildmajormsg.texts[i]);
	buildmajormsg = {};
}

void BUILDING_MAJORCITY::Save_func(ofstream& ofs) const {
	ofs.write((const char*)&numOfBuildingCity, sizeof(numOfBuildingCity));
	ofs.write((const char*)&numOfBuildingCivihouse, sizeof(numOfBuildingCivihouse));
}
void BUILDING_MAJORCITY::Load_func(ifstream& ifs) {
	ifs.read((char*)&numOfBuildingCity, sizeof(numOfBuildingCity));
	ifs.read((char*)&numOfBuildingCivihouse, sizeof(numOfBuildingCivihouse));
}



void STATIONED::Stationed(vector<vector<MAP>>& m, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	bool br = false;
	for (int i = 0; i < units.size(); ++i) {
		if (equalRBP(unit.坐标, units[i]->return_unit().坐标) && units[i]->return_unit().类功能.kind == "建筑" &&
			(units[i]->return_unit().unit_num == 7 || units[i]->return_unit().unit_num == 8 || units[i]->return_unit().unit_num == 9)) {
			br = true;
			if (units[i]->return_unit().unit_num == 7) {
				auto ping = dynamic_cast<兵营*>(units[i].get());
				if (ping != nullptr) {
					if (ping->chargeHunams()) {
						ping->setAttackmsg(unit.攻击, unit.攻击距离);
					}
					else return;
				}
			}
			else if (units[i]->return_unit().unit_num == 8) {
				auto ping = dynamic_cast<军械厂*>(units[i].get());
				if (ping != nullptr) {
					if (ping->chargeHunams()) {
						ping->setAttackmsg(unit.攻击, unit.攻击距离);
					}
					else return;
				}
			}
			else if (units[i]->return_unit().unit_num == 9) {
				auto ping = dynamic_cast<哨塔*>(units[i].get());
				if (ping != nullptr) {
					if (ping->chargeHunams()) {
						ping->setAttackmsg(unit.攻击);
					}
					else return;
				}
			}
		}
	}
	if (!br)return;
	ClearWhattodo();
	AddStation("驻扎");
	MAPLOCK_GUARD;
	if (m[unit.坐标.y][unit.坐标.x].armyvalue > 0)m[unit.坐标.y][unit.坐标.x].armyvalue--;
	m[unit.坐标.y][unit.坐标.x].army_num = 0;
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
	WAY.clear();
}
void STATIONED::Stationed_Human(vector<vector<MAP>>& m, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	bool br = false;
	for (int i = 0; i < units.size(); ++i) {
		if (equalRBP(unit.坐标, units[i]->return_unit().坐标) && units[i]->return_unit().类功能.kind == "建筑" && units[i]->return_unit().unit_num == 9) {
			auto ping = dynamic_cast<哨塔*>(units[i].get());
			if (ping != nullptr) {
				if (ping->return_unit().人力 < 1) { ping->setAttackmsg(unit.攻击); }
				else return;
			}
		}
	}
	if (!br)return;
	ClearWhattodo();
	AddStation("驻扎");
	MAPLOCK_GUARD;
	if (m[unit.坐标.y][unit.坐标.x].armyvalue > 0)m[unit.坐标.y][unit.坐标.x].armyvalue--;
	m[unit.坐标.y][unit.坐标.x].army_num = 0;
	行动点数 = 单位集[unit.unit_num - 1].行动点数;
	WAY.clear();
}
void STATIONED::TidyingUp(vector<vector<MAP>>& m, vector<shared_ptr<UNIT>>& units) {
	for (int i = 0; i < units.size(); ++i) {
		if (equalRBP(unit.坐标, units[i]->return_unit().坐标) && units[i]->return_unit().类功能.kind == "建筑" &&
			(units[i]->return_unit().unit_num == 7 || units[i]->return_unit().unit_num == 8 || units[i]->return_unit().unit_num == 9)) {
			if (units[i]->return_unit().unit_num == 7) {
				auto ping = dynamic_cast<兵营*>(units[i].get());
				if (ping != nullptr) {
					if (ping->return_unit().人力 > 0) {
						ping->clearAttackmsg(units, unit.name);
					}
				}
			}
			else if (units[i]->return_unit().unit_num == 8) {
				auto ping = dynamic_cast<军械厂*>(units[i].get());
				if (ping != nullptr) {
					if (ping->return_unit().人力 > 0) {
						ping->clearAttackmsg(units, unit.name);
					}
				}
			}
			else if (units[i]->return_unit().unit_num == 9) {
				auto ping = dynamic_cast<哨塔*>(units[i].get());
				if (ping != nullptr) {
					if (ping->return_unit().人力 > 0) {
						ping->clearAttackmsg(units, unit.name);
					}
				}
			}
		}
	}
}



void CREATEB::create(Build b, int fri) {
	unit.类功能.kind = "建筑";
	unit_am.kind = 1;
	unit.other_id = "";
	unit.坐标 = b.坐标;
	unit.上限血量 = unit.血量 = b.血量;
	unit.攻击 = b.攻击;
	unit.防御 = b.防御;
	unit.攻击距离 = 0;
	unit.等级 = b.等级;
	unit.产耗 = b.产出;
	unit.类功能.fri = fri;
	AddStation("待命");
	unit.类功能.gm = numOfgame;
}

void CREATEA::create(Army a, int fri) {
	unit.类功能.kind = "单位";
	unit_am.kind = 2;
	unit.other_id = "";
	unit.坐标 = a.坐标;
	unit.上限血量 = unit.血量 = a.血量;
	unit.攻击 = a.攻击;
	unit.防御 = a.防御;
	unit.攻击距离 = a.攻击距离;
	unit.上限人力 = unit.人力 = a.人力;
	unit.等级 = 1;
	unit.产耗 = a.消耗;
	unit.类功能.fri = fri;
	AddStation("待命");
	unit.类功能.gm = numOfgame;
}

void BEMACHINE::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants,
	HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players) { }
void BEMACHINE::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	vector<vector<bool>>& plants, HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway) { }
bool BEMACHINE::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, RBP place) { return true; }
void BEMACHINE::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, bool mask) { }
void BEMACHINE::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
	vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask) { }
void BEMACHINE::Decision(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, vector<vector<bool>>& plants, HCountry& hcountry,
	vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, SDL_Renderer* rend, TTF_Font* font, bool mask) { }
void BEMACHINE::Decision(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, Mapmsg& msg) {}
//工程队用
void BEMACHINE::Decision(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	vector<vector<bool>>& plants, HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players) { }
void BEMACHINE::Decision(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& af, vector<vector<bool>>& countryway, vector<shared_ptr<PLAYERMESSAGE>>& players, bool mask) { }

void RESOURCEUSER::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, int seaver) {//从总资源中进行产耗计算
	 if (hcountry.库存资源.木材 + unit.产耗.木材 > hcountry.资源库存上限.木材)hcountry.库存资源.木材 = hcountry.资源库存上限.木材;
	 else if (hcountry.库存资源.木材 + unit.产耗.木材 < 0) {
		 hcountry.库存资源.木材 = 0;
		 unit.类功能.resToact = abs(hcountry.库存资源.木材 + unit.产耗.木材);
	 }
	 else hcountry.库存资源.木材 += unit.产耗.木材;

	 if (hcountry.库存资源.石材 + unit.产耗.石材 > hcountry.资源库存上限.石材)hcountry.库存资源.石材 = hcountry.资源库存上限.石材;
	 else if (hcountry.库存资源.石材 + unit.产耗.石材 < 0) {
		 hcountry.库存资源.石材 = 0;
		 unit.类功能.resToact = abs(hcountry.库存资源.石材 + unit.产耗.石材);
	 }
	 else hcountry.库存资源.石材 += unit.产耗.石材;

	 if (hcountry.库存资源.贝壳 + unit.产耗.贝壳 > hcountry.资源库存上限.贝壳)hcountry.库存资源.贝壳 = hcountry.资源库存上限.贝壳;
	 else if (hcountry.库存资源.贝壳 + unit.产耗.贝壳 < 0) {
		 hcountry.库存资源.贝壳 = 0;
		 unit.类功能.resToact = abs(hcountry.库存资源.贝壳 + unit.产耗.贝壳);
	 }
	 else hcountry.库存资源.贝壳 += unit.产耗.贝壳;

	 if (hcountry.库存资源.食物 + unit.产耗.食物 > hcountry.资源库存上限.食物)hcountry.库存资源.食物 = hcountry.资源库存上限.食物;
	 else if (hcountry.库存资源.食物 + unit.产耗.食物 < 0) {
		 hcountry.库存资源.食物 = 0;
		 unit.类功能.resToact = abs(hcountry.库存资源.食物 + unit.产耗.食物);
	 }
	 else hcountry.库存资源.食物 += unit.产耗.食物;
 }
void RESOURCEUSER::used_Res(vector<vector<MAP>>& m, HCountry& hcountry, bool maskOfplayer, int seaver) {}



void BUILDING::set_mbn(vector<HouseArea>& houserbp) {
	  for (int i = 0; i < houserbp.size(); ++i) {
		  if (houserbp[i].msg.build > maxbuildnum)
			  maxbuildnum = houserbp[i].msg.build;
	  }
  }
  string BUILDING::setstring_to_u8(int num) {
	  if (num == 2)return u8"民房";
	  else if (num == 3)return u8"农田";
	  else if (num == 4)return u8"木匠坊";
	  else if (num == 5)return u8"采石场";
	  else if (num == 6)return u8"捕鱼坊";
	  else if (num == 7)return u8"兵营";
	  else if (num == 8)return u8"军械坊";
	  else if (num == 9)return u8"哨塔";
  }
bool BUILDING::TestGarde(int mask) {
	  if (mask == 2 && unit.等级 >= 1)return true;
	  else if (mask == 3 && unit.等级 >= 1)return true;
	  else if (mask == 4 && unit.等级 >= 2)return true;
	  else if (mask == 5 && unit.等级 >= 3)return true;
	  else if (mask == 6 && unit.等级 >= 4)return true;
	  else if (mask == 7 && unit.等级 >= 5)return true;
	  else if (mask == 8 && unit.等级 >= 6)return true;
	  else if (mask == 9 && unit.等级 >= 8)return true;
	  else return false;
  }
bool BUILDING::TestMilitary(HCountry& hcountry) {
	  if (hcountry.总建筑.buildnum[6] < (hcountry.总建筑.buildnum[1] + hcountry.总单位.armynum[9]) / 4) return true;
	  if (hcountry.总建筑.buildnum[7] < (hcountry.总建筑.buildnum[1] + hcountry.总单位.armynum[9]) / 4) return true;
	  if (hcountry.总建筑.buildnum[8] < (hcountry.总建筑.buildnum[1] + hcountry.总单位.armynum[9]) / 4) return true;
	  else return false;
  }
bool BUILDING::TestCanBuild(HCountry& hcountry) {
	  if ((hcountry.总人口.空闲 + hcountry.总人口.劳作) * 10 < hcountry.总单位.armynum[7])return false;
	  return true;
  }
  vector<int> BUILDING::chargebuild(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked,
	  vector<HouseArea>& houserbp, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	  Resource used = {};
	  int workers = 0;
	  for (int n = 0; n < 待建列表.size(); ++n) {
		  used.食物 += 生产消耗集[待建列表[n].rbp.num - 1].食物;
		  used.木材 += 生产消耗集[待建列表[n].rbp.num - 1].木材;
		  used.石材 += 生产消耗集[待建列表[n].rbp.num - 1].石材;
		  used.贝壳 += 生产消耗集[待建列表[n].rbp.num - 1].贝壳;
	  }
	  for (int i = 0; i < units.size(); ++i) {
		  Resource res = {};
		  if (units[i]->Test_kind() == 2 && !units[i]->FindStation("拆除")) {
			  if ((units[i]->Test_mask() == 1 || units[i]->Test_mask() == 7 || units[i]->Test_mask() == 8) && units[i]->GetTrainMask()) {
				  int num = units[i]->GetTrainMask();
				  res.食物 += 生产消耗集[num + 8].食物;
				  res.木材 += 生产消耗集[num + 8].木材;
				  res.石材 += 生产消耗集[num + 8].石材;
				  res.贝壳 += 生产消耗集[num + 8].贝壳;
			  }
			  else if (units[i]->Test_mask() == 3) {
				  res = units[i]->returnRes();
				  res.食物 /= 4;
			  }
			  else res = units[i]->returnRes();
			  if (units[i]->Test_mask() > 2 && units[i]->Test_mask() != 7 && units[i]->Test_mask() != 8) {
				  if (units[i]->Test_mask() == 3)workers += 1;
				  else workers += 3;
			  }
		  }
		  else if (units[i]->Test_kind() == 1) res = units[i]->returnRes();
		  used.食物 += res.食物;
		  used.木材 += res.木材;
		  used.石材 += res.石材;
		  used.贝壳 += res.贝壳;
	  }
	  int reskind = (used.食物 > used.木材) ? (used.木材 > used.石材 ? (used.石材 > used.贝壳 ? 4 : 3) : (used.木材 > used.贝壳 ? 4 : 2)) :
		  (used.食物 > used.石材 ? (used.石材 > used.贝壳 ? 4 : 3) : (used.食物 > used.贝壳 ? 4 : 1));
	  if (workers * 5 < hcountry.总单位.armynum[7] * 4) {
		  if (reskind == 1 && used.食物 < 30 || reskind == 2 && used.木材 < 20 || reskind == 3 && used.石材 < 20 || reskind == 4 && used.贝壳 < 16) {
			  bool havepackuphouse = false;//在这里设置收起
			  for (int i = 0; i < houserbp.size(); ++i)if (houserbp[i].msg.packup) { havepackuphouse = true; break; }
			  vector<int>masks = {};
			  for (int i = 0; i < houserbp.size(); ++i) {
				  if (houserbp[i].msg.build * 5 < houserbp[i].msg.area.size() * 2 && houserbp[i].msg.housekind != 10) {
					  masks.emplace_back(i);
				  }
			  }
			  if (masks.empty()) {
				  int value = INT_MAX;
				  int mask = -1;
				  for (int i = 0; i < houserbp.size(); ++i) {
					  if (houserbp[i].msg.build < value && houserbp[i].msg.housekind != 10) {
						  bool quit = false;
						  for (int n = 0; n < units.size(); ++n) {
							  if (units[n]->Test_rbp(houserbp[i].msg.house) && units[n]->Test_kind() == 2 && units[n]->Test_mask() == 1) {
								  quit = true;
								  break;
							  }
						  }
						  if (quit)continue;
						  mask = i;
						  value = houserbp[i].msg.build;
					  }
				  }
				  if (mask != -1) {
					  houserbp[mask].msg.housekind = reskind;
					  houserbp[mask].msg.packup = true;
				  }
			  }
			  else {
				  int value = 0;
				  int mask = -1;
				  for (int i : masks) {
					  if (houserbp[i].msg.timer > value && houserbp[i].msg.housekind != 10) {
						  bool quit = false;
						  for (int n = 0; n < units.size(); ++n) {
							  if (units[n]->Test_rbp(houserbp[i].msg.house) && units[n]->Test_kind() == 2 && units[n]->Test_mask() == 1) {
								  quit = true;
								  break;
							  }
						  }
						  if (quit)continue;
						  mask = i;
						  value = houserbp[i].msg.timer;
					  }
				  }
				  if (mask != -1) {
					  houserbp[mask].msg.housekind = reskind;
					  houserbp[mask].msg.packup = true;
				  }
			  }
		  }
	  }
	  else {
		  vector<int>masks = {};
		  for (int i = 0; i < houserbp.size(); ++i) if (houserbp[i].msg.build <= 1 && houserbp[i].msg.housekind != 10) {
			  bool have = false;
			  for (int j = houserbp[i].msg.house.y - 1; j <= houserbp[i].msg.house.y + 1 && j < sets.returnMapmsg().MAPSIZEY; ++j) {
				  if (j < 0)continue;
				  for (int k = houserbp[i].msg.house.x - 1; k <= houserbp[i].msg.house.x + 1 && k < sets.returnMapmsg().MAPSIZEX; ++k) {
					  if (k < 0)continue;
					  if (equalRBP(houserbp[i].msg.house, { k,j,0 }))continue;
					  MAPLOCK_GUARD;
					  if (m[j][k].build_num && m[j][k].fri == unit.类功能.fri) {
						  have = true;
						  break;
					  }
				  }
				  if (have) break;
			  }
			  if (!have) masks.emplace_back(i);
		  }
		  if (!masks.empty()) {
			  int time = INT_MAX;
			  int mask = -1;
			  for (int i : masks) {
				  if (houserbp[i].msg.timer < time) {
					  time = houserbp[i].msg.timer;
					  mask = i;
				  }
			  }
			  if (mask != -1) {
				  vector<int>maskt = {};
				  for (int i = 0; i < houserbp.size(); ++i) {
					  bool cont = false;
					  for (int n : masks)if (i == n) { cont = true; break; }
					  if (cont)continue;
					  maskt.emplace_back(i);
				  }
				  bool br = false;
				  for (int i : maskt) {
					  if (houserbp[i].msg.housekind == 6) {
						  vector<RBP>rbps = {};
						  for (RBP r : houserbp[i].msg.area) {
							  MAPLOCK_GUARD;
							  if (m[r.y][r.x].map_num == 1 && m[r.y][r.x].army_num == 0 && m[r.y][r.x].build_num == 0 && !m[r.y][r.x].buildingmsg.downOfbuild) {
								  RBP rbp = r;
								  rbps.emplace_back(r);
							  }
						  }
						  if (!rbps.empty()) {
							  int num = rand() % rbps.size();
							  for (int n = 0; n < units.size(); ++n) {
								  if (units[n]->Test_kind() == 2 && units[n]->Test_mask() == 2 && units[n]->Test_rbp(houserbp[mask].msg.house)) {
									  auto ping = dynamic_cast<PACK_UP*>(units[n].get());
									  if (ping) {
										  ping->SetPackup(rbps[num]);
										  br = true;
										  break;
									  }
								  }
							  }
							  if (br)break;
						  }
					  }
				  }
				  if (!br) {
					  int num = -1;
					  while (!masks.empty()) {
						  num = rand() % masks.size();
						  if (houserbp[num].msg.housekind == 6)break;
						  else if (num == mask) continue;
						  else {
							  houserbp[num].msg.housekind = 6;
							  masks.erase(masks.begin() + num);
							  break;
						  }
					  }
					  vector<RBP>rbps = {};
					  for (RBP r : houserbp[num].msg.area) {
						  MAPLOCK_GUARD;
						  if (m[r.y][r.x].map_num == 1 && m[r.y][r.x].army_num == 0 && m[r.y][r.x].build_num == 0 && !m[r.y][r.x].buildingmsg.downOfbuild) {
							  RBP rbp = r;
							  rbps.emplace_back(r);
						  }
					  }
					  if (!rbps.empty()) {
						  int num = rand() % rbps.size();
						  for (int n = 0; n < units.size(); ++n) {
							  if (units[n]->Test_kind() == 2 && units[n]->Test_mask() == 2 && units[n]->Test_rbp(houserbp[mask].msg.house)) {
								  auto ping = dynamic_cast<PACK_UP*>(units[n].get());
								  if (ping) {
									  ping->SetPackup(rbps[num]);
									  br = true;
									  break;
								  }
							  }
						  }
					  }
				  }
			  }
		  }
	  }
	  if (!TestCanBuild(hcountry)) {
		  int maxkind = (used.食物 < used.木材) ? (used.木材 < used.石材 ? (used.石材 < used.贝壳 ? 4 : 3) : (used.木材 < used.贝壳 ? 4 : 2)) :
			  (used.食物 < used.石材 ? (used.石材 < used.贝壳 ? 4 : 3) : (used.食物 < used.贝壳 ? 4 : 1));
		  if (maxkind == 1 && used.食物 > 100 || maxkind == 2 && used.木材 > 100 || maxkind == 3 && used.石材 > 100 || maxkind == 4 && used.贝壳 > 100) {
			  int value = 2;
			  while (value) {
				  int num = 0;
				  for (int i = 0; i < units.size(); ++i) {
					  if (units[i]->Test_kind() == 2 && units[i]->Test_mask() == maxkind + 2) {
						  if (units[i]->FindStation("拆除")) { num++; continue; }
						  if (hcountry.总建筑.buildnum[units[i]->Test_mask() - 1] < num * 2)break;
						  units[i]->ClearHumans(m, lked, hcountry, units);
						  units[i]->AddStation("拆除");
						  break;
					  }
				  }
				  value--;
			  }
		  }
		  if (reskind == 1 && used.食物 < 30 || reskind == 2 && used.木材 < 20 || reskind == 3 && used.石材 < 20 || reskind == 4 && used.贝壳 < 16) {
			  int value = 2;
			  while (value) {
				  int arr[3] = {};
				  for (int i = 0; i < units.size(); ++i) {
					  if (units[i]->Test_kind() == 2 && units[i]->Test_mask() > 6) {
						  if (units[i]->FindStation("拆除")) { arr[units[i]->Test_mask() - 7]++; continue; }
						  if (units[i]->Test_mask() != 9 && (units[i]->FindStation("单位训练") || units[i]->FindStation("等待")))continue;
						  if (units[i]->Test_mask() == 7 && hcountry.总建筑.buildnum[units[i]->Test_mask() - 1] < arr[units[i]->Test_mask() - 7] * 3)continue;
						  if (units[i]->Test_mask() == 8 && hcountry.总建筑.buildnum[units[i]->Test_mask() - 1] < arr[units[i]->Test_mask() - 7] * 3)continue;
						  if (units[i]->Test_mask() == 9 && hcountry.总建筑.buildnum[units[i]->Test_mask() - 1] < arr[units[i]->Test_mask() - 7] * 3)continue;
						  units[i]->ClearHumans(m, lked, hcountry, units);
						  units[i]->AddStation("拆除");
						  break;
					  }
				  }
				  value--;
			  }
		  }
		  return {};
	  }
	  int arr[5] = {};
	  for (int i = 0; i < houserbp.size(); ++i) {
		  for (RBP r : houserbp[i].msg.area) {
			  MAPLOCK_GUARD;
			  if (m[r.y][r.x].build_num == 0 && m[r.y][r.x].map_num > 0 && m[r.y][r.x].map_num < 6) arr[m[r.y][r.x].map_num - 1]++;
		  }
	  }
	  vector<int>builds = {};
	  if (hcountry.总人口.上限 < hcountry.总人口.humanmax && TestGarde(2) && arr[0]) {//民房
		  if (hcountry.总建筑.buildnum[1] == 0) builds.emplace_back(2);
		  else if (hcountry.总人口.空闲 * 6 < hcountry.总单位.armynum[7]) builds.emplace_back(2);
	  }
	  {//其它建筑
		  if (workers * 5 < hcountry.总单位.armynum[7] * 4) {
			  if (TestGarde(3) && reskind == 1 && used.食物 < 30 && arr[0]) {
				  builds.emplace_back(3);
				  if (builds.size() == 1) builds.emplace_back(3);
			  }
			  else if (TestGarde(4) && reskind == 2 && used.木材 < 20 && arr[1]) {
				  builds.emplace_back(4);
				  if (builds.size() == 1) builds.emplace_back(4);
			  }
			  else if (TestGarde(5) && reskind == 3 && used.石材 < 20 && arr[2]) {
				  builds.emplace_back(5);
				  if (builds.size() == 1) builds.emplace_back(5);
			  }
			  else if (TestGarde(6) && reskind == 4 && used.贝壳 < 16 && arr[3]) {
				  builds.emplace_back(6);
				  if (builds.size() == 1) builds.emplace_back(6);
			  }
			  else if ((arr[0] + arr[4])) {
				  if ((hcountry.总建筑.buildnum[6] + hcountry.总建筑.buildnum[7]) * 12 < hcountry.总建筑.sum) {
					  if (TestGarde(7) && hcountry.总建筑.buildnum[6] * 2 <= hcountry.总建筑.buildnum[7] * 3) builds.emplace_back(7);
					  else if (TestGarde(8) && hcountry.总建筑.buildnum[7] * 3 <= hcountry.总建筑.buildnum[6] * 2) builds.emplace_back(8);
				  }
				  if (TestGarde(9) && hcountry.总建筑.buildnum[8] * 12 < hcountry.总建筑.sum) builds.emplace_back(9);
			  }
		  }
	  }
	  {
		  if (TestGarde(3) && hcountry.总建筑.buildnum[2] * 5 < hcountry.总建筑.sum && arr[0])builds.emplace_back(3);
		  if (TestGarde(4) && hcountry.总建筑.buildnum[3] * 6 < hcountry.总建筑.sum && arr[1])builds.emplace_back(4);
		  if (TestGarde(5) && hcountry.总建筑.buildnum[4] * 6 < hcountry.总建筑.sum && arr[2])builds.emplace_back(5);
		  if (TestGarde(6) && hcountry.总建筑.buildnum[5] * 6 < hcountry.总建筑.sum && arr[3])builds.emplace_back(6);
		  if (!(used.食物 < 30 || used.木材 < 20 || used.石材 < 20 || used.贝壳 < 16) && (arr[0] + arr[4])) {
			  if (TestGarde(7) && hcountry.总建筑.buildnum[6] * 24 < hcountry.总建筑.sum)builds.emplace_back(7);
			  if (TestGarde(8) && hcountry.总建筑.buildnum[7] * 36 < hcountry.总建筑.sum)builds.emplace_back(8);
			  if (TestGarde(9) && hcountry.总建筑.buildnum[8] * 12 < hcountry.总建筑.sum)builds.emplace_back(9);
		  }
	  }
	  return builds;
  }
bool BUILDING::chargeBIresource(int num, bool func, HCountry& hcountry, buildingmsg& bm) {
	  if (!func) {
		  int num = 0;
		  bool b = true;
		  if (abs(bm.累计建造消耗.食物) < abs(建筑集[bm.rbp.num - 1].建造回合数 * 生产消耗集[bm.rbp.num - 1].食物)) {
			  if (hcountry.库存资源.食物 + 生产消耗集[bm.rbp.num - 1].食物 < 0) {
				  num = abs(hcountry.库存资源.食物);
				  b = false;
			  }
			  else num = abs(生产消耗集[bm.rbp.num - 1].食物);
			  if (abs(bm.累计建造消耗.食物 + num) > abs(建筑集[bm.rbp.num - 1].建造回合数 * 生产消耗集[bm.rbp.num - 1].食物)) {
				  hcountry.SetFood(-(abs(建筑集[bm.rbp.num - 1].建造回合数 * 生产消耗集[bm.rbp.num - 1].食物) - bm.累计建造消耗.食物));
				  bm.累计建造消耗.食物 = abs(建筑集[bm.rbp.num - 1].建造回合数 * 生产消耗集[bm.rbp.num - 1].食物);
			  }
			  else {
				  hcountry.SetFood(-num);
				  bm.累计建造消耗.食物 += num;
			  }
		  }
		  if (abs(bm.累计建造消耗.木材) < abs(建筑集[bm.rbp.num - 1].建造回合数 * 生产消耗集[bm.rbp.num - 1].木材)) {
			  if (hcountry.库存资源.木材 + 生产消耗集[bm.rbp.num - 1].木材 < 0) {
				  num = abs(hcountry.库存资源.木材);
				  b = false;
			  }
			  else num = abs(生产消耗集[bm.rbp.num - 1].木材);
			  if (abs(bm.累计建造消耗.木材 + num) > abs(建筑集[bm.rbp.num - 1].建造回合数 * 生产消耗集[bm.rbp.num - 1].木材)) {
				  hcountry.SetWood(-(abs(建筑集[bm.rbp.num - 1].建造回合数 * 生产消耗集[bm.rbp.num - 1].木材) - bm.累计建造消耗.木材));
				  bm.累计建造消耗.木材 = abs(建筑集[bm.rbp.num - 1].建造回合数 * 生产消耗集[bm.rbp.num - 1].木材);
			  }
			  else {
				  hcountry.SetWood(-num);
				  bm.累计建造消耗.木材 += num;
			  }
		  }
		  if (abs(bm.累计建造消耗.石材) < abs(建筑集[bm.rbp.num - 1].建造回合数 * 生产消耗集[bm.rbp.num - 1].石材)) {
			  if (hcountry.库存资源.石材 + 生产消耗集[bm.rbp.num - 1].石材 < 0) {
				  num = abs(hcountry.库存资源.石材);
				  b = false;
			  }
			  else num = abs(生产消耗集[bm.rbp.num - 1].石材);
			  if (abs(bm.累计建造消耗.石材 + num) > abs(建筑集[bm.rbp.num - 1].建造回合数 * 生产消耗集[bm.rbp.num - 1].石材)) {
				  hcountry.SetStone(-(abs(建筑集[bm.rbp.num - 1].建造回合数 * 生产消耗集[bm.rbp.num - 1].石材) - bm.累计建造消耗.石材));
				  bm.累计建造消耗.石材 = abs(建筑集[bm.rbp.num - 1].建造回合数 * 生产消耗集[bm.rbp.num - 1].石材);
			  }
			  else {
				  hcountry.SetStone(-num);
				  bm.累计建造消耗.石材 += num;
			  }
		  }
		  if (abs(bm.累计建造消耗.贝壳) < abs(建筑集[bm.rbp.num - 1].建造回合数 * 生产消耗集[bm.rbp.num - 1].贝壳)) {
			  if (hcountry.库存资源.贝壳 + 生产消耗集[bm.rbp.num - 1].贝壳 < 0) {
				  num = abs(hcountry.库存资源.贝壳);
				  b = false;
			  }
			  else num = abs(生产消耗集[bm.rbp.num - 1].贝壳);
			  if (abs(bm.累计建造消耗.贝壳 + num) > abs(建筑集[bm.rbp.num - 1].建造回合数 * 生产消耗集[bm.rbp.num - 1].贝壳)) {
				  hcountry.SetMoney(-(abs(建筑集[bm.rbp.num - 1].建造回合数 * 生产消耗集[bm.rbp.num - 1].贝壳) - bm.累计建造消耗.贝壳));
				  bm.累计建造消耗.贝壳 = abs(建筑集[bm.rbp.num - 1].建造回合数 * 生产消耗集[bm.rbp.num - 1].贝壳);
			  }
			  else {
				  hcountry.SetMoney(-num);
				  bm.累计建造消耗.贝壳 += num;
			  }
		  }
		  return b;
	  }
	  else {//检测升级耗材
		  if (hcountry.库存资源.食物 + 生产消耗集[16].食物 < 0 ||
			  hcountry.库存资源.木材 + 生产消耗集[16].木材 < 0 ||
			  hcountry.库存资源.石材 + 生产消耗集[16].石材 < 0 ||
			  hcountry.库存资源.贝壳 + 生产消耗集[16].贝壳 < 0)return false;
		  return true;
	  }
  }
bool BUILDING::chargeResRecruit(HCountry& hcountry) {
	  if (hcountry.库存资源.食物 / 0.6 > hcountry.资源库存上限.食物 &&
		  hcountry.库存资源.木材 / 0.6 > hcountry.资源库存上限.木材 &&
		  hcountry.库存资源.石材 / 0.6 > hcountry.资源库存上限.石材 &&
		  hcountry.库存资源.贝壳 / 0.6 > hcountry.资源库存上限.贝壳)return true;
	  return false;
  }
int BUILDING::building(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	  vector<vector<bool>>& plants, HCountry& hcountry, Mapmsg& mapmsg, vector<shared_ptr<UNIT>>& units, bool buildingb) {
	  if (buildingb) {
		  建造点数 = 2;
		  for (int i = 待建列表.size() - 1; i >= 0; --i) {
			  if (待建列表[i].stop[0]) {
				  if (!chargeResRecruit(hcountry) || 待建列表[i].stop[1]) continue;
				  else {
					  待建列表[i].stop[0] = false;
					  for (int j = 0; j < 待建列表.size(); ++j) {
						  if (待建列表[j].stop[0] && i != j) 待建列表[j].stop[1] = true;
					  }
				  }
			  }
			  if (!待建列表[i].hasWorker[0] || !待建列表[i].hasWorker[1]) {
				  if (!待建列表[i].hasWorker[0]) {
					  if (建造招工(m, 待建列表[i].rbp, hcountry, units, 待建列表[i].rbp.num))
						  待建列表[i].hasWorker[0] = true;
				  }
				  else 待建列表[i].waitnum++;
				  if (待建列表[i].waitnum > 6) {
					  bool have = false;
					  for (int j = 0; j < units.size(); ++j) {
						  if (units[j]->return_unit().unit_num == 8 && units[j]->return_unit().类功能.kind == "单位") {
							  if (units[j]->FindStation("赴役")) {
								  auto ping = dynamic_cast<MOVE*>(units[j].get());
								  if (ping != nullptr) {
									  if (equalRBP(ping->returnEND(), 待建列表[i].rbp)) {
										  have = true;
										  break;
									  }
								  }
							  }
						  }
					  }
					  if (!have) 建造招工(m, 待建列表[i].rbp, hcountry, units, 待建列表[i].rbp.num);
					  待建列表[i].waitnum = 0;
				  }
				  continue;
			  }
			  if (!chargeBIresource(待建列表[i].rbp.num, false, hcountry, 待建列表[i])) {
				  if (!chargeResRecruit(hcountry)) {
					  待建列表[i].stop[0] = true;
					  待建列表[i].hasWorker[0] = false;
					  待建列表[i].hasWorker[1] = false;
					  for (int j = 0; j < units.size(); ++j) {
						  if (units[j]->return_unit().类功能.kind == "单位" && units[j]->return_unit().unit_num == 8 &&
							  units[j]->FindStation("服役") && equalRBP(待建列表[i].rbp, units[j]->return_unit().坐标)) {
							  auto ping = dynamic_cast<平民*>(units[j].get());
							  if (ping != nullptr) {
								  ping->GATHER::赴工(m, lked, houserbp, hcountry, mapmsg, units);
							  }
						  }
					  }
				  }
				  continue;
			  }
			  if ((待建列表[i].num) <= 0) {
				  MAPLOCK_UNIQUE;
				  m[待建列表[i].rbp.y][待建列表[i].rbp.x].build_num = 待建列表[i].rbp.num;
				  m[待建列表[i].rbp.y][待建列表[i].rbp.x].fri = units[0]->return_unit().类功能.fri;
				  m[待建列表[i].rbp.y][待建列表[i].rbp.x].buildingmsg.downOfbuild = false;
				  m[待建列表[i].rbp.y][待建列表[i].rbp.x].buildingmsg.frimask = 0;
				  MAPUNLOCK;
				  for (int j = 待建列表[i].rbp.y - 2; j <= 待建列表[i].rbp.y + 2 && j < sets.returnMapmsg().MAPSIZEY; ++j) {
					  if (j < 0)continue;
					  for (int k = 待建列表[i].rbp.x - 2; k <= 待建列表[i].rbp.x + 2 && k < sets.returnMapmsg().MAPSIZEX; ++k) {
						  if (k < 0)continue;
						  if (待建列表[i].rbp.num <= 2) {
							  builded[j][k].humanhouse = true;
							  builded[j][k].otherbuild = true;
						  }
						  else builded[j][k].humanhouse = true;
						  if ((abs(j - 待建列表[i].rbp.y) > 1 || abs(k - 待建列表[i].rbp.x) > 1) && 待建列表[i].rbp.num < 9)continue;
						  else {
							  lked[j][k].visit = true;
							  lked[j][k].vised = true;
						  }
					  }
				  }
				  if (待建列表[i].rbp.num <= 2) {
					  bool b = false;
					  for (int n = 0; n < houserbp.size(); ++n) {
						  if (!(abs(待建列表[i].rbp.x - houserbp[n].msg.house.x) > 2 || abs(待建列表[i].rbp.y - houserbp[n].msg.house.y) > 2 ||
							  (abs(待建列表[i].rbp.x - houserbp[n].msg.house.x) == 2 && abs(待建列表[i].rbp.y - houserbp[n].msg.house.y) == 2))) {
							  b = true;
							  break;
						  }
					  }
					  if (!b) {
						  HouseArea H;
						  H.msg.house = 待建列表[i].rbp;
						  houserbp.emplace_back(H);
						  pushOfhouse(m, 待建列表[i].rbp, houserbp, plants);
					  }
				  }
				  {//建筑产出与消耗统计//人口资源变化以后准备做成从主城和民房调出空闲平民，而不是从hc的总人口中调用了
					  int num = 待建列表[i].rbp.num % 10;
					  Build b = 建筑集[num - 1];
					  b.坐标.x = 待建列表[i].rbp.x;
					  b.坐标.y = 待建列表[i].rbp.y;
					  b.坐标.num = 0;
					  if (num == 2) {
						  units.emplace_back(make_shared<民房>(b, units[0]->return_unit().类功能.fri));
						  for (int i = 0; i < abs(b.人力); ++i) {
							  Army a = 单位集[7];
							  a.坐标 = b.坐标;
							  units.emplace_back(make_shared<平民>(a, 0, units, units[0]->return_unit().类功能.fri));
							  hcountry.总单位.armynum[7]++;
							  hcountry.总人口.上限++;
							  hcountry.总人口.总数++;
							  hcountry.总人口.空闲++;
							  sets.setGameStatic_get_civilian(unit.类功能.fri - 1, 1);
						  }
						  hcountry.资源库存上限.木材 += 20;
						  hcountry.资源库存上限.石材 += 20;
						  hcountry.资源库存上限.贝壳 += 20;
						  hcountry.资源库存上限.食物 += 20;
					  }
					  else if (num == 3 || num == 4 || num == 5 || num == 6) {
						  if (num == 3) {
							  hcountry.资源库存上限.食物 += 20;
							  units.emplace_back(make_shared<农田>(b, units[0]->return_unit().类功能.fri));
						  }
						  if (num == 4) {
							  hcountry.资源库存上限.木材 += 20;
							  units.emplace_back(make_shared<木匠坊>(b, units[0]->return_unit().类功能.fri));
						  }
						  if (num == 5) {
							  hcountry.资源库存上限.石材 += 20;
							  units.emplace_back(make_shared<采石场>(b, units[0]->return_unit().类功能.fri));
						  }
						  if (num == 6) {
							  hcountry.资源库存上限.食物 += 10;
							  hcountry.资源库存上限.贝壳 += 10;
							  units.emplace_back(make_shared<捕鱼坊>(b, units[0]->return_unit().类功能.fri));
						  }
					  }
					  else if (num == 7) units.emplace_back(make_shared<兵营>(b, units[0]->return_unit().类功能.fri));
					  else if (num == 8) units.emplace_back(make_shared<军械厂>(b, units[0]->return_unit().类功能.fri));
					  else if (num == 9) units.emplace_back(make_shared<哨塔>(b, units[0]->return_unit().类功能.fri));
				  }
				  for (auto& u : units) {
					  if (u->return_unit().类功能.kind == "单位" && (u->return_unit().unit_num == 8 || u->return_unit().unit_num == 5) &&
						  equalRBP(u->return_unit().坐标, 待建列表[i].rbp) && u->FindStation("服役")) {
						  auto ping = dynamic_cast<MOVE*>(u.get());
						  if (ping != nullptr) {
							  ping->setbackhome(m, lked);
							  ping->DelStation("服役");
						  }
					  }
				  }
				  for (int j = 0; j < 待建列表.size(); ++j) {
					  待建列表[j].stop[0] = false;
					  待建列表[j].stop[1] = false;
				  }
				  sets.setGameStatic_build(unit.类功能.fri - 1, 1);
				  待建列表.erase(待建列表.begin() + i);
			  }
			  else 待建列表[i].num--;
		  }
		  return 0;
	  }
	  if (建造点数 > 0) {
		  if (待建列表.size() >= 8)return 0;
		  set_mbn(houserbp);
		  vector<int>buildingqueue = chargebuild(m, builded, lked, houserbp, hcountry, units);
		  for (int numOfbuilding : buildingqueue) {
			  if (建造点数 <= 0)break;
			  bool br = false;//待删
			  if (numOfbuilding < 7 && numOfbuilding > 2) {
				  bool seted = false;//确认部署标识
				  vector<bool>HouseSelected(houserbp.size(), false);
				  for (int i = 0; i < houserbp.size(); ++i) {
					  if (houserbp[i].msg.packup)continue;
					  if (houserbp[i].msg.housekind == numOfbuilding - 2 || houserbp[i].msg.housekind == 10) {
						  HouseSelected[i] = true;
						  vector <RBP>rbps = {};
						  for (RBP r : houserbp[i].msg.area) {
							  MAPLOCK_GUARD;
							  if (lked[r.y][r.x].visit && m[r.y][r.x].army_num == 0 && m[r.y][r.x].build_num == 0 && m[r.y][r.x].buildingmsg.downOfbuild == false) {
								  if ((m[r.y][r.x].map_num == 1 && numOfbuilding == 3) ||
									  (m[r.y][r.x].map_num == 2 && numOfbuilding == 4) ||
									  (m[r.y][r.x].map_num == 3 && !m[r.y][r.x].mapmsg.D_Mountain && !m[r.y][r.x].mapmsg.R_Mountain && numOfbuilding == 5) ||
									  (m[r.y][r.x].map_num == 4 && numOfbuilding == 6)) {
									  RBP rbp = r;
									  rbp.num = numOfbuilding;
									  rbps.emplace_back(rbp);
								  }
							  }
						  }
						  if (!rbps.empty()) {
							  int _num = rand() % rbps.size();
							  buildingmsg bm = { rbps[_num],{},建筑集[numOfbuilding - 1].建造回合数,{},0,{},{} };
							  待建列表.emplace_back(bm);
							  MAPLOCK_GUARD;
							  if (m[rbps[_num].y][rbps[_num].x].visit && chargeRBP_interval(rbps[_num], { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT)) musicer.playsound(13, unit.类功能.fri == sets.returnSelfmask());
							  cnt = 0;
							  m[rbps[_num].y][rbps[_num].x].buildingmsg.downOfbuild = true;
							  m[rbps[_num].y][rbps[_num].x].buildingmsg.frimask = units[0]->return_unit().类功能.fri;
							  建造点数--;
							  hcountry.总建筑.buildnum[numOfbuilding - 1] += 1;
							  seted = true;
							  break;
						  }
					  }
				  }
				  if (!seted) {
					  for (int i = 0; i < houserbp.size(); ++i) {
						  if (houserbp[i].msg.packup)continue;
						  if (!HouseSelected[i]) {
							  vector <RBP>rbps = {};
							  for (RBP r : houserbp[i].msg.area) {
								  MAPLOCK_GUARD;
								  if (lked[r.y][r.x].visit && m[r.y][r.x].army_num == 0 && m[r.y][r.x].build_num == 0 && m[r.y][r.x].buildingmsg.downOfbuild == false) {
									  if ((m[r.y][r.x].map_num == 1 && numOfbuilding == 3) ||
										  (m[r.y][r.x].map_num == 2 && numOfbuilding == 4) ||
										  (m[r.y][r.x].map_num == 3 && !m[r.y][r.x].mapmsg.D_Mountain && !m[r.y][r.x].mapmsg.R_Mountain && numOfbuilding == 5) ||
										  (m[r.y][r.x].map_num == 4 && numOfbuilding == 6)) {
										  RBP rbp = r;
										  rbp.num = numOfbuilding;
										  rbps.emplace_back(rbp);
									  }
								  }
							  }
							  if (!rbps.empty()) {
								  int _num = rand() % rbps.size();
								  buildingmsg bm = { rbps[_num],{},建筑集[numOfbuilding - 1].建造回合数,{},0,{},{} };
								  待建列表.emplace_back(bm);
								  MAPLOCK_GUARD;
								  if (m[rbps[_num].y][rbps[_num].x].visit && chargeRBP_interval(rbps[_num], { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT)) musicer.playsound(13, unit.类功能.fri == sets.returnSelfmask());
								  cnt = 0;
								  m[rbps[_num].y][rbps[_num].x].buildingmsg.downOfbuild = true;
								  m[rbps[_num].y][rbps[_num].x].buildingmsg.frimask = units[0]->return_unit().类功能.fri;
								  建造点数--;
								  hcountry.总建筑.buildnum[numOfbuilding - 1] += 1;
								  break;
							  }
						  }
					  }
				  }
			  }
			  else if (numOfbuilding == 2) {//TestRBPsDistance_Large
				  vector<RBP>rbps = {};
				  vector<vector<bool>> visited(sets.returnMapmsg().MAPSIZEY, vector<bool>(sets.returnMapmsg().MAPSIZEX, false));
				  for (int i = 0; i < houserbp.size(); ++i) {
					  for (RBP r : houserbp[i].msg.area) {
						  if (equalRBP(r, houserbp[i].msg.house))continue;
						  MAPLOCK_GUARD;
						  if (m[r.y][r.x].build_num) {
							  for (int j = r.y - 2; j <= r.y + 2 && j < sets.returnMapmsg().MAPSIZEY; ++j) {
								  if (j < 0)continue;
								  for (int k = r.x - 2; k <= r.x + 2 && k < sets.returnMapmsg().MAPSIZEX; ++k) {
									  if (k < 0)continue;
									  if (visited[j][k])continue;
									  visited[j][k] = true;
									  if (lked[j][k].visit && m[j][k].army_num == 0 && m[j][k].build_num == 0 && m[j][k].buildingmsg.downOfbuild == false) {
										  if (m[j][k].map_num == 1) {
											  bool can = true;
											  for (int n = 0; n < houserbp.size(); ++n) {
												  if (!TestRBPsDistance_Large(houserbp[n].msg.house, { k,j,0 }, 3)) {
													  can = false;
													  break;
												  }
											  }
											  if (can) {
												  RBP rbp = { k,j,numOfbuilding };
												  rbps.emplace_back(rbp);
											  }
										  }
									  }
								  }
							  }
						  }
					  }
				  }
				  bool seted = false;
				  while (!rbps.empty()) {
					  int _num = rand() % rbps.size();
					  bool cont = false;
					  for (int i = rbps[_num].y - 2; i <= rbps[_num].y + 2 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
						  if (i < 0)continue;
						  for (int j = rbps[_num].x - 2; j <= rbps[_num].x + 2 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
							  if (j < 0)continue;
							  if (equalRBP({ j,i,0 }, rbps[_num]))continue;
							  MAPLOCK_GUARD;
							  if (m[i][j].buildingmsg.downOfbuild && GetBuildingMask({ j,i,0 }) == 2) {
								  cont = true;
								  break;
							  }
						  }
						  if (cont)break;
					  }
					  if (!cont) {
						  buildingmsg bm = { rbps[_num],{},建筑集[numOfbuilding - 1].建造回合数,{},0,{},{} };
						  待建列表.emplace_back(bm);
						  MAPLOCK_GUARD;
						  if (m[rbps[_num].y][rbps[_num].x].visit && chargeRBP_interval(rbps[_num], { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT)) musicer.playsound(13, unit.类功能.fri == sets.returnSelfmask());
						  cnt = 0;
						  m[rbps[_num].y][rbps[_num].x].buildingmsg.downOfbuild = true;
						  m[rbps[_num].y][rbps[_num].x].buildingmsg.frimask = units[0]->return_unit().类功能.fri;
						  建造点数--;
						  hcountry.总建筑.buildnum[numOfbuilding - 1] += 1;
						  seted = true;
						  break;
					  }
					  else rbps.erase(rbps.begin() + _num);
				  }
				  if (!seted) {
					  rbps.clear();
					  for (int i = 0; i < houserbp.size(); ++i) {
						  for (RBP r : houserbp[i].msg.area) {
							  if (equalRBP(r, houserbp[i].msg.house))continue;
							  MAPLOCK_GUARD;
							  if (m[r.y][r.x].build_num) {
								  for (int j = r.y - 2; j <= r.y + 2 && j < sets.returnMapmsg().MAPSIZEY; ++j) {
									  if (j < 0)continue;
									  for (int k = r.x - 2; k <= r.x + 2 && k < sets.returnMapmsg().MAPSIZEX; ++k) {
										  if (k < 0)continue;
										  if (visited[j][k])continue;
										  visited[j][k] = true;
										  if (lked[j][k].visit && m[j][k].army_num == 0 && m[j][k].build_num == 0 && m[j][k].buildingmsg.downOfbuild == false) {
											  if (m[j][k].map_num == 1) {
												  bool can = true;
												  for (int n = 0; n < houserbp.size(); ++n) {
													  if (!TestRBPsDistance_Large(houserbp[n].msg.house, { k,j,0 }, 2)) {
														  can = false;
														  break;
													  }
												  }
												  if (can) {
													  RBP rbp = { k,j,numOfbuilding };
													  rbps.emplace_back(rbp);
												  }
											  }
										  }
									  }
								  }
							  }
						  }
					  }
					  while (!rbps.empty()) {
						  int _num = rand() % rbps.size();
						  bool cont = false;
						  for (int i = rbps[_num].y - 2; i <= rbps[_num].y + 2 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
							  if (i < 0)continue;
							  for (int j = rbps[_num].x - 2; j <= rbps[_num].x + 2 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
								  if (j < 0)continue;
								  if (equalRBP({ j,i,0 }, rbps[_num]))continue;
								  MAPLOCK_GUARD;
								  if (m[i][j].buildingmsg.downOfbuild && GetBuildingMask({ j,i,0 }) == 2) {
									  cont = true;
									  break;
								  }
							  }
							  if (cont)break;
						  }
						  if (!cont) {
							  buildingmsg bm = { rbps[_num],{},建筑集[numOfbuilding - 1].建造回合数,{},0,{},{} };
							  待建列表.emplace_back(bm);
							  MAPLOCK_GUARD;
							  if (m[rbps[_num].y][rbps[_num].x].visit && chargeRBP_interval(rbps[_num], { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT)) musicer.playsound(13, unit.类功能.fri == sets.returnSelfmask());
							  cnt = 0;
							  m[rbps[_num].y][rbps[_num].x].buildingmsg.downOfbuild = true;
							  m[rbps[_num].y][rbps[_num].x].buildingmsg.frimask = units[0]->return_unit().类功能.fri;
							  建造点数--;
							  hcountry.总建筑.buildnum[numOfbuilding - 1] += 1;
							  break;
						  }
						  else rbps.erase(rbps.begin() + _num);
					  }
				  }
			  }
			  else if (numOfbuilding == 7 || numOfbuilding == 8) {
				  bool seted = false;//确认部署标识
				  for (int i = 0; i < houserbp.size(); ++i) {
					  if (houserbp[i].msg.packup)continue;
					  if (houserbp[i].msg.housekind == 5) {
						  vector <RBP>rbps = {};
						  for (RBP r : houserbp[i].msg.area) {
							  MAPLOCK_GUARD;
							  if (lked[r.y][r.x].visit && m[r.y][r.x].army_num == 0 && m[r.y][r.x].build_num == 0 && m[r.y][r.x].buildingmsg.downOfbuild == false) {
								  if (m[r.y][r.x].map_num == 5) {
									  RBP rbp = r;
									  rbp.num = numOfbuilding;
									  rbps.emplace_back(rbp);
								  }
							  }
						  }
						  if (!rbps.empty()) {
							  int _num = rand() % rbps.size();
							  buildingmsg bm = { rbps[_num],{},建筑集[numOfbuilding - 1].建造回合数,{},0,{},{} };
							  待建列表.emplace_back(bm);
							  MAPLOCK_GUARD;
							  if (m[rbps[_num].y][rbps[_num].x].visit && chargeRBP_interval(rbps[_num], { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT)) musicer.playsound(13, unit.类功能.fri == sets.returnSelfmask());
							  cnt = 0;
							  m[rbps[_num].y][rbps[_num].x].buildingmsg.downOfbuild = true;
							  m[rbps[_num].y][rbps[_num].x].buildingmsg.frimask = units[0]->return_unit().类功能.fri;
							  建造点数--;
							  hcountry.总建筑.buildnum[numOfbuilding - 1] += 1;
							  seted = true;
							  break;
						  }
					  }
				  }
				  if (!seted) {
					  for (int i = 0; i < houserbp.size(); ++i) {
						  if (houserbp[i].msg.packup)continue;
						  if (houserbp[i].msg.housekind == 5) {
							  vector <RBP>rbps = {};
							  for (RBP r : houserbp[i].msg.area) {
								  MAPLOCK_GUARD;
								  if (lked[r.y][r.x].visit && m[r.y][r.x].army_num == 0 && m[r.y][r.x].build_num == 0 && m[r.y][r.x].buildingmsg.downOfbuild == false) {
									  if (m[r.y][r.x].map_num == 1) {
										  RBP rbp = r;
										  rbp.num = numOfbuilding;
										  rbps.emplace_back(rbp);
									  }
								  }
							  }
							  if (!rbps.empty()) {
								  int _num = rand() % rbps.size();
								  buildingmsg bm = { rbps[_num],{},建筑集[numOfbuilding - 1].建造回合数,{},0,{},{} };
								  待建列表.emplace_back(bm);
								  MAPLOCK_GUARD;
								  if (m[rbps[_num].y][rbps[_num].x].visit && chargeRBP_interval(rbps[_num], { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT)) musicer.playsound(13, unit.类功能.fri == sets.returnSelfmask());
								  cnt = 0;
								  m[rbps[_num].y][rbps[_num].x].buildingmsg.downOfbuild = true;
								  m[rbps[_num].y][rbps[_num].x].buildingmsg.frimask = units[0]->return_unit().类功能.fri;
								  建造点数--;
								  hcountry.总建筑.buildnum[numOfbuilding - 1] += 1;
								  seted = true;
								  break;
							  }
						  }
					  }
					  if (!seted) {
						  for (int i = 0; i < houserbp.size(); ++i) {
							  if (houserbp[i].msg.packup)continue;
							  vector <RBP>rbps = {};
							  for (RBP r : houserbp[i].msg.area) {
								  MAPLOCK_GUARD;
								  if (lked[r.y][r.x].visit && m[r.y][r.x].army_num == 0 && m[r.y][r.x].build_num == 0 && m[r.y][r.x].buildingmsg.downOfbuild == false) {
									  if (m[r.y][r.x].map_num == 1 || m[r.y][r.x].map_num == 5) {
										  RBP rbp = r;
										  rbp.num = numOfbuilding;
										  rbps.emplace_back(rbp);
									  }
								  }
							  }
							  if (!rbps.empty()) {
								  int _num = rand() % rbps.size();
								  buildingmsg bm = { rbps[_num],{},建筑集[numOfbuilding - 1].建造回合数,{},0,{},{} };
								  待建列表.emplace_back(bm);
								  MAPLOCK_GUARD;
								  if (m[rbps[_num].y][rbps[_num].x].visit && chargeRBP_interval(rbps[_num], { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT)) musicer.playsound(13, unit.类功能.fri == sets.returnSelfmask());
								  cnt = 0;
								  m[rbps[_num].y][rbps[_num].x].buildingmsg.downOfbuild = true;
								  m[rbps[_num].y][rbps[_num].x].buildingmsg.frimask = units[0]->return_unit().类功能.fri;
								  建造点数--;
								  hcountry.总建筑.buildnum[numOfbuilding - 1] += 1;
								  break;
							  }
						  }
					  }
				  }
			  }
			  else if (numOfbuilding == 9) {
				  struct sortmsg {
					  int mask = -1;
					  int value = INT_MAX;
				  };
				  vector<sortmsg>list = {};
				  int mask = -1;
				  int value = INT_MAX;
				  for (int i = 0; i < houserbp.size(); ++i) {
					  if (houserbp[i].def.value < value && houserbp[i].def.amsg.empty() && houserbp[i].def.dbuilding < 2 && !(bool)houserbp[i].msg.packup && houserbp[i].msg.area.size()>3) {
						  value = houserbp[i].def.value;
						  mask = i;
						  sortmsg sm = { mask,value };
						  list.emplace_back(sm);
					  }
				  }
				  for (int i = list.size() - 1; i >= 0; --i) {
					  vector <RBP>rbps = {};
					  for (RBP r : houserbp[i].msg.area) {
						  MAPLOCK_GUARD;
						  if (lked[r.y][r.x].visit && m[r.y][r.x].army_num == 0 && m[r.y][r.x].build_num == 0 && m[r.y][r.x].buildingmsg.downOfbuild == false) {
							  if (m[r.y][r.x].map_num == 1 || m[r.y][r.x].map_num == 5) {
								  RBP rbp = r;
								  rbp.num = numOfbuilding;
								  rbps.emplace_back(rbp);
							  }
						  }
					  }
					  if (!rbps.empty()) {
						  int _num = rand() % rbps.size();
						  buildingmsg bm = { rbps[_num],{},建筑集[numOfbuilding - 1].建造回合数,{},0,{},{} };
						  待建列表.emplace_back(bm);
						  MAPLOCK_GUARD;
						  if (m[rbps[_num].y][rbps[_num].x].visit && chargeRBP_interval(rbps[_num], { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT)) musicer.playsound(13, unit.类功能.fri == sets.returnSelfmask());
						  cnt = 0;
						  m[rbps[_num].y][rbps[_num].x].buildingmsg.downOfbuild = true;
						  m[rbps[_num].y][rbps[_num].x].buildingmsg.frimask = units[0]->return_unit().类功能.fri;
						  建造点数--;
						  hcountry.总建筑.buildnum[numOfbuilding - 1] += 1;
						  break;
					  }
				  }
			  }
		  }
		  return 0;
	  }
	  else return 0;
  }
void BUILDING::building(vector<vector<MAP>>& m, vector<vector<CSC>>& builded, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp,
	  vector<vector<bool>>& plants, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	  for (int i = 待建列表.size() - 1; i >= 0; --i) {
		  if (!待建列表[i].hasWorker[0] || !待建列表[i].hasWorker[1]) continue;
		  if (!chargeBIresource(待建列表[i].rbp.num, false, hcountry, 待建列表[i])) continue;
		  if ((待建列表[i].num) <= 0) {
			  MAPLOCK_UNIQUE;
			  m[待建列表[i].rbp.y][待建列表[i].rbp.x].build_num = 待建列表[i].rbp.num;
			  m[待建列表[i].rbp.y][待建列表[i].rbp.x].fri = units[0]->return_unit().类功能.fri;
			  m[待建列表[i].rbp.y][待建列表[i].rbp.x].buildingmsg.downOfbuild = false;
			  m[待建列表[i].rbp.y][待建列表[i].rbp.x].buildingmsg.frimask = 0;
			  m[待建列表[i].rbp.y][待建列表[i].rbp.x].buildingmsg.WorkerHas = false;
			  MAPUNLOCK;
			  hcountry.总建筑.buildnum[待建列表[i].rbp.num % 10 - 1]++;
			  for (int j = 待建列表[i].rbp.y - 2; j <= 待建列表[i].rbp.y + 2 && j < sets.returnMapmsg().MAPSIZEY; ++j) {
				  if (j < 0)continue;
				  for (int k = 待建列表[i].rbp.x - 2; k <= 待建列表[i].rbp.x + 2 && k < sets.returnMapmsg().MAPSIZEX; ++k) {
					  if (k < 0)continue;
					  if (待建列表[i].rbp.num <= 2) {
						  builded[j][k].humanhouse = true;
						  builded[j][k].otherbuild = true;
					  }
					  else builded[j][k].humanhouse = true;
					  if ((abs(j - 待建列表[i].rbp.y) > 1 || abs(k - 待建列表[i].rbp.x) > 1) && 待建列表[i].rbp.num < 9)continue;
					  else {
						  lked[j][k].visit = true;
						  lked[j][k].vised = true;
					  }
				  }
			  }
			  if (待建列表[i].rbp.num <= 2) {
				  bool b = false;
				  for (int n = 0; n < houserbp.size(); ++n) {
					  if (!(abs(待建列表[i].rbp.x - houserbp[n].msg.house.x) > 2 || abs(待建列表[i].rbp.y - houserbp[n].msg.house.y) > 2 ||
						  (abs(待建列表[i].rbp.x - houserbp[n].msg.house.x) == 2 && abs(待建列表[i].rbp.y - houserbp[n].msg.house.y) == 2))) {
						  b = true;
						  break;
					  }
				  }
				  if (!b) {
					  HouseArea H;
					  H.msg.house = 待建列表[i].rbp;
					  houserbp.emplace_back(H);
					  pushOfhouse(m, 待建列表[i].rbp, houserbp, plants);
				  }
			  }
			  {//建筑产出与消耗统计//人口资源变化以后准备做成从主城和民房调出空闲平民，而不是从hc的总人口中调用了
				  int num = 待建列表[i].rbp.num % 10;
				  Build b = 建筑集[num - 1];
				  b.坐标.x = 待建列表[i].rbp.x;
				  b.坐标.y = 待建列表[i].rbp.y;
				  b.坐标.num = 0;
				  if (unit.类功能.fri == sets.returnSelfmask()) {
					  sets.chatbar.PushChar(u8"建筑建造完成:" + 建筑集[num - 1].name, 1, 0, b.坐标);
					  musicer.playsound(8);
				  }
				  if (num == 2) {
					  units.emplace_back(make_shared<民房>(b, units[0]->return_unit().类功能.fri));
					  for (int i = 0; i < abs(b.人力); ++i) {
						  Army a = 单位集[7];
						  a.坐标 = b.坐标;
						  units.emplace_back(make_shared<平民>(a, 0, units, units[0]->return_unit().类功能.fri));
						  hcountry.总单位.armynum[7]++;
						  hcountry.总人口.上限++;
						  hcountry.总人口.总数++;
						  hcountry.总人口.空闲++;
						  sets.setGameStatic_get_civilian(unit.类功能.fri - 1, 1);
					  }
					  hcountry.资源库存上限.木材 += 20;
					  hcountry.资源库存上限.石材 += 20;
					  hcountry.资源库存上限.贝壳 += 20;
					  hcountry.资源库存上限.食物 += 20;
				  }
				  else if (num == 3 || num == 4 || num == 5 || num == 6) {
					  if (num == 3) {
						  hcountry.资源库存上限.食物 += 20;
						  units.emplace_back(make_shared<农田>(b, units[0]->return_unit().类功能.fri));
					  }
					  if (num == 4) {
						  hcountry.资源库存上限.木材 += 20;
						  units.emplace_back(make_shared<木匠坊>(b, units[0]->return_unit().类功能.fri));
					  }
					  if (num == 5) {
						  hcountry.资源库存上限.石材 += 20;
						  units.emplace_back(make_shared<采石场>(b, units[0]->return_unit().类功能.fri));
					  }
					  if (num == 6) {
						  hcountry.资源库存上限.食物 += 10;
						  hcountry.资源库存上限.贝壳 += 10;
						  units.emplace_back(make_shared<捕鱼坊>(b, units[0]->return_unit().类功能.fri));
					  }
				  }
				  else if (num == 7) units.emplace_back(make_shared<兵营>(b, units[0]->return_unit().类功能.fri));
				  else if (num == 8) units.emplace_back(make_shared<军械厂>(b, units[0]->return_unit().类功能.fri));
				  else if (num == 9) units.emplace_back(make_shared<哨塔>(b, units[0]->return_unit().类功能.fri));
			  }
			  for (auto& u : units) {
				  if (u->return_unit().类功能.kind == "单位" && (u->return_unit().unit_num == 8 || u->return_unit().unit_num == 5) &&
					  equalRBP(u->return_unit().坐标, 待建列表[i].rbp) && u->FindStation("服役")) {
					  auto ping = dynamic_cast<MOVE*>(u.get());
					  if (ping != nullptr) {
						  ping->setbackhome(m, lked);
						  ping->DelStation("服役");
					  }
				  }
			  }
			  sets.setGameStatic_build(unit.类功能.fri - 1, 1);
			  待建列表.erase(待建列表.begin() + i);
			  for (int n = 0; n < buildmsgs.buildmsgs[i].msgtexts.size(); ++n)
				  if (buildmsgs.buildmsgs[i].msgtexts[n]) SDL_DestroyTexture(buildmsgs.buildmsgs[i].msgtexts[n]);
			  buildmsgs.buildmsgs.erase(buildmsgs.buildmsgs.begin() + i);
			  msgs.funcs[2].buttons.pop_back();
			  if (待建列表.empty())DelStation("建造");
		  }
		  else 待建列表[i].num--;
	  }
  }
bool BUILDING::建造招工(vector<vector<MAP>>& m, RBP rbp, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, int buildingnum) {
	  bool b = false, br = false;
	  bool is = false;
	  int distance, _num;
	  for (int i = 0; i < units.size(); ++i) {
		  if (units[i]->return_unit().类功能.kind == "单位" && units[i]->return_unit().unit_num == 8 &&
			  (units[i]->FindStation("待命") || units[i]->FindStation("休息"))) {
			  br = true;
			  if (!is) {
				  distance = abs(units[i]->return_unit().坐标.x - rbp.x) + abs(units[i]->return_unit().坐标.y - rbp.y);
				  _num = i;
				  is = true;
			  }
			  else {
				  int dis = abs(units[i]->return_unit().坐标.x - rbp.x) + abs(units[i]->return_unit().坐标.y - rbp.y);
				  if (dis < distance) {
					  distance = dis;
					  _num = i;
				  }
			  }
		  }
	  }
	  if (!br) {
		  for (int i = 0; i < units.size(); ++i) {
			  if (units[i]->return_unit().类功能.kind == "单位" && units[i]->return_unit().unit_num == 8 &&
				  (units[i]->FindStation("赴工") || units[i]->FindStation("采集"))) {
					  {
						  if (hcountry.库存资源.食物 / 0.4 < hcountry.资源库存上限.食物)continue;
						  else if (hcountry.库存资源.食物 / 0.4 < hcountry.资源库存上限.食物)continue;
						  else if (hcountry.库存资源.食物 / 0.4 < hcountry.资源库存上限.食物)continue;
						  else if (hcountry.库存资源.食物 / 0.4 < hcountry.资源库存上限.食物)continue;
					  }
					  br = true;
					  if (!is) {
						  distance = abs(units[i]->return_unit().坐标.x - rbp.x) + abs(units[i]->return_unit().坐标.y - rbp.y);
						  _num = i;
						  is = true;
					  }
					  else {
						  int dis = abs(units[i]->return_unit().坐标.x - rbp.x) + abs(units[i]->return_unit().坐标.y - rbp.y);
						  if (dis < distance) {
							  distance = dis;
							  _num = i;
						  }
					  }
			  }
		  }
	  }
	  if (!br) {
		  for (int i = 0; i < units.size(); ++i) {
			  if (units[i]->return_unit().类功能.kind == "单位" && units[i]->return_unit().unit_num == 8 &&
				  (units[i]->FindStation("赴职") || units[i]->FindStation("工作"))) {
				  if (hcountry.总人口.劳作 + hcountry.总人口.空闲 > 0) {
					  if ((units[i]->return_unit().other_id.find("农田") != string::npos ||
						  units[i]->return_unit().other_id.find("捕鱼坊") != string::npos) &&
						  (hcountry.回合生产.食物 + hcountry.回合消耗.食物) <= 0)continue;
					  else if (units[i]->return_unit().other_id.find("木匠坊") != string::npos &&
						  (hcountry.回合生产.木材 + hcountry.回合消耗.木材) <= 0)continue;
					  else if (units[i]->return_unit().other_id.find("采石场") != string::npos &&
						  (hcountry.回合生产.石材 + hcountry.回合消耗.石材) <= 0)continue;
					  else if (units[i]->return_unit().other_id.find("捕鱼坊") != string::npos &&
						  (hcountry.回合生产.贝壳 + hcountry.回合消耗.贝壳) <= 0)continue;
				  }
				  br = true;
				  if (!is) {
					  distance = abs(units[i]->return_unit().坐标.x - rbp.x) + abs(units[i]->return_unit().坐标.y - rbp.y);
					  _num = i;
					  is = true;
				  }
				  else {
					  int dis = abs(units[i]->return_unit().坐标.x - rbp.x) + abs(units[i]->return_unit().坐标.y - rbp.y);
					  if (dis < distance) {
						  distance = dis;
						  _num = i;
					  }
				  }
			  }
		  }
	  }
	  if (!br)return false;
	  if (units[_num]->FindStation("采集")) units[_num]->DelStation("采集");
	  else if (units[_num]->FindStation("待命") || units[_num]->FindStation("休息")) {
		  for (int i = 0; i < units.size(); ++i) {
			  if (units[i]->return_unit().类功能.kind == "建筑" && equalRBP(units[_num]->return_unit().坐标, units[i]->return_unit().坐标)) {
				  units[i]->changeman(1);
				  break;
			  }
		  }
		  hcountry.总人口.空闲--;
		  if (units[_num]->FindStation("待命"))units[_num]->DelStation("待命");
		  else units[_num]->DelStation("休息");
	  }
	  else if (units[_num]->FindStation("工作")) {
		  for (int i = 0; i < units.size(); ++i) {
			  if (units[i]->return_unit().类功能.kind == "建筑" && equalRBP(units[_num]->return_unit().坐标, units[i]->return_unit().坐标) &&
				  units[i]->return_unit().name == units[_num]->return_unit().other_id) {
				  units[i]->changeman(-1);
				  if (units[i]->return_unit().人力 == 0) {
					  units[i]->命令("待命");
					  units[i]->DelStation("生产");
				  }
				  break;
			  }
		  }
		  units[_num]->DelStation("工作");
	  }
	  else if (units[_num]->FindStation("赴工")) units[_num]->DelStation("赴工");
	  else if (units[_num]->FindStation("赴职")) {
		  for (int i = 0; i < units.size(); ++i) {
			  if (units[i]->return_unit().类功能.kind == "建筑" && units[i]->return_unit().name == units[_num]->return_unit().other_id) {
				  if (units[i]->return_unit().人力 == 0) {
					  units[i]->命令("待命");
					  units[i]->DelStation("等待");
				  }
				  else {
					  auto ping = dynamic_cast<RECRUIT*>(units[i].get());
					  if (ping != nullptr)ping->setisRecruit();
				  }
				  break;
			  }
		  }
		  units[_num]->DelStation("赴职");
	  }
	  RBP _rbp = rbp;
	  auto ping = dynamic_cast<平民*>(units[_num].get());
	  ping->命令("赴役", _rbp);
	  return true;
  }
void BUILDING::setTrueOfBuild(RBP rbp, bool player) {
	  for (int i = 0; i < 待建列表.size(); ++i) {
		  if (equalRBP(rbp, 待建列表[i].rbp)) {
			  待建列表[i].hasWorker[1] = true;
			  if (player) {
				  待建列表[i].hasWorker[0] = true;
				  if (unit.类功能.fri == sets.returnSelfmask())sets.chatbar.PushChar("平民开始施工:" + 建筑集[待建列表[i].rbp.num - 1].name, 1, 0, 待建列表[i].rbp);
			  }
			  break;
		  }
	  }
  }
void BUILDING::setFalseOfBuild(RBP rbp) {
	  for (int i = 0; i < 待建列表.size(); ++i) {
		  if (equalRBP(rbp, 待建列表[i].rbp)) {
			  待建列表[i].hasWorker[0] = 待建列表[i].hasWorker[1] = false;
			  break;
		  }
	  }
  }

void BUILDING::set建造点数() { 建造点数 = 2; }
bool BUILDING::pushBuilding(vector<vector<MAP>>& m, HCountry& hcountry, RBP rbp, int buildnum, int fri) {
	if (unit.类功能.fri != sets.returnSelfmask() && 待建列表.size() > 10)return false;
	buildingmsg bm = { rbp,{},建筑集[buildnum - 1].建造回合数,{},0,{},sets.GetCurrentDateTime() };
	  待建列表.emplace_back(bm);
	  AddStation("建造");
	  if (unit.类功能.fri == sets.returnSelfmask()) sets.chatbar.PushChar("建筑建造:" + 建筑集[buildnum - 1].name, 1, 0, rbp);
	  MAPLOCK_GUARD;
	  if (m[rbp.y][rbp.x].visit) musicer.playsound(13, unit.类功能.fri == sets.returnSelfmask());
	  cnt = 0;
	  m[rbp.y][rbp.x].buildingmsg.downOfbuild = true;
	  m[rbp.y][rbp.x].buildingmsg.frimask = fri;
	  建造点数--;
	  hcountry.建造点数 = 建造点数;
	  return true;
	  //houserbp[i].build++;//现在不考虑
  }
int BUILDING::return待建列表() { return 待建列表.size(); }

int BUILDING::GetBuildingValues() { return 建造点数; }
int BUILDING::GetBuildingMask(RBP rbp) {
	  for (int i = 0; i < 待建列表.size(); ++i) { if (equalRBP(待建列表[i].rbp, rbp)) { return 待建列表[i].rbp.num; } }
	  return 0;
  }
int BUILDING::GetBuildingMask(int mask) {
	  int num = 0;
	  for (int i = 0; i < 待建列表.size(); ++i) { if (待建列表[i].rbp.num == mask) num++; }
	  return num;
  }

void BUILDING::setServiceLose(vector<vector<MAP>>& m, RBP rbp) {//初始化建筑建造的服役状态
	  for (int i = 0; i < 待建列表.size(); ++i) {
		  if (equalRBP(rbp, 待建列表[i].rbp)) {
			  待建列表[i].hasWorker[0] = false;
			  待建列表[i].hasWorker[1] = false;
			  MAPLOCK_GUARD;
			  m[待建列表[i].rbp.y][待建列表[i].rbp.x].buildingmsg.WorkerHas = false;
			  break;
		  }
	  }
  }
void BUILDING::setBuildingLose(vector<vector<MAP>>& m, RBP rbp, vector<vector<VRS>>& lked, vector<shared_ptr<UNIT>>& units) {//建筑工地被敌人踩掉
	MAPLOCK_UNIQUE;
	m[rbp.y][rbp.x].buildingmsg = {};
	MAPUNLOCK;
	for (int i = 0; i < 待建列表.size(); ++i) {
		buildingmsg bm = 待建列表[i];
		if (equalRBP(bm.rbp, rbp)) {
			for (int i = 0; i < units.size(); ++i) {
				if (units[i]->FindStation("赴役")) {
					auto ping = dynamic_cast<MOVE*>(units[i].get());
					if (equalRBP(bm.rbp, ping->returnEND())) {
						if (ping != nullptr) {
							ping->setbackhome(m, lked);
							ping->DelStation("赴役");
							break;
						}
					}
				}
			}
			if (unit.类功能.fri == sets.returnSelfmask()) sets.chatbar.PushChar("建筑工地被敌军踩毁了:" + 建筑集[bm.rbp.num - 1].name, 1, 0, bm.rbp);
			MAPLOCK_GUARD;
			if (m[rbp.y][rbp.x].visit && chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(14, unit.类功能.fri == sets.returnSelfmask());
			待建列表.erase(待建列表.begin() + i);
			break;
		}
	}
}
void BUILDING::FlashBuildingState(vector<vector<MAP>>& m, vector<shared_ptr<UNIT>>& units) {
	  for (int i = 0; i < 待建列表.size(); ++i) {
		  bool have = false;
		  for (int n = 0; n < units.size(); ++n) {
			  if (units[n]->Test_kind() == 1 && units[n]->Test_mask() == 8) {
				  auto ping = dynamic_cast<MOVE*>(units[n].get());
				  if (ping) {
					  if (ping->Test_rbp(待建列表[i].rbp) && ping->FindStation("服役") || equalRBP(待建列表[i].rbp, ping->returnEND()) && ping->FindStation("赴役")) {
						  have = true;
						  break;
					  }
				  }
			  }
		  }
		  if (!have) {
			  MAPLOCK_UNIQUE;
			  if (unit.类功能.fri == sets.returnSelfmask()) if (m[待建列表[i].rbp.y][待建列表[i].rbp.x].buildingmsg.WorkerHas)sets.chatbar.PushChar("工地没有工人,建筑无法建造", 1, 0, 待建列表[i].rbp);
			  MAPUNLOCK;
			  setServiceLose(m, 待建列表[i].rbp);
		  }
	  }
  }

void BUILDING::BuildingErase(RBP place, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	  for (int i = 0; i < 待建列表.size(); ++i) {
		  buildingmsg bm = 待建列表[i];
		  if (equalRBP(bm.rbp, place)) {
			  MAPLOCK_UNIQUE;
			  m[place.y][place.x].buildingmsg = {};
			  MAPUNLOCK;
			  if (bm.hasWorker[1]) {
				  for (int i = 0; i < units.size(); ++i) {
					  if (equalRBP(bm.rbp, units[i]->return_unit().坐标) && units[i]->FindStation("服役")) {
						  auto ping = dynamic_cast<MOVE*>(units[i].get());
						  if (ping != nullptr) {
							  ping->setbackhome(m, lked);
							  ping->DelStation("服役");
							  break;
						  }
					  }
				  }
			  }
			  else {
				  for (int i = 0; i < units.size(); ++i) {
					  if (units[i]->FindStation("赴役")) {
						  auto ping = dynamic_cast<MOVE*>(units[i].get());
						  if (equalRBP(bm.rbp, ping->returnEND())) {
							  if (ping != nullptr) {
								  ping->setbackhome(m, lked);
								  ping->DelStation("赴役");
								  break;
							  }
						  }
					  }
				  }
			  }
			  hcountry.库存资源.食物 += abs(bm.累计建造消耗.食物 / 2);
			  hcountry.库存资源.木材 += abs(bm.累计建造消耗.木材);
			  hcountry.库存资源.石材 += abs(bm.累计建造消耗.石材);
			  hcountry.库存资源.贝壳 += abs(bm.累计建造消耗.贝壳 / 2);
			  MAPLOCK_GUARD;
			  if (m[bm.rbp.y][bm.rbp.x].visit && chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(14, unit.类功能.fri == sets.returnSelfmask());
			  待建列表.erase(待建列表.begin() + i);
			  break;
		  }
	  }
	  if (待建列表.empty()) {
		  cnt = 0;
		  BuildingClear(m, lked, hcountry, units);
	  }
  }
void BUILDING::BuildingErase(int mask, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	  buildingmsg bm = 待建列表[mask];
	  {
		  MAPLOCK_UNIQUE;
		  m[bm.rbp.y][bm.rbp.x].buildingmsg = {};
		  MAPUNLOCK;
	  }
	  if (bm.hasWorker[1]) {
		  for (int i = 0; i < units.size(); ++i) {
			  if (equalRBP(bm.rbp, units[i]->return_unit().坐标) && units[i]->FindStation("服役")) {
				  auto ping = dynamic_cast<MOVE*>(units[i].get());
				  if (ping != nullptr) {
					  ping->setbackhome(m, lked);
					  ping->DelStation("服役");
					  break;
				  }
			  }
		  }
	  }
	  else {
		  for (int i = 0; i < units.size(); ++i) {
			  if (units[i]->FindStation("赴役")) {
				  auto ping = dynamic_cast<MOVE*>(units[i].get());
				  if (equalRBP(bm.rbp, ping->returnEND())) {
					  if (ping != nullptr) {
						  ping->setbackhome(m, lked);
						  ping->DelStation("赴役");
						  break;
					  }
				  }
			  }
		  }
	  }
	  hcountry.库存资源.食物 += abs(bm.累计建造消耗.食物 / 2);
	  hcountry.库存资源.木材 += abs(bm.累计建造消耗.木材);
	  hcountry.库存资源.石材 += abs(bm.累计建造消耗.石材);
	  hcountry.库存资源.贝壳 += abs(bm.累计建造消耗.贝壳 / 2);
	  MAPLOCK_UNIQUE;
	  if (m[bm.rbp.y][bm.rbp.x].visit && chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(14, unit.类功能.fri == sets.returnSelfmask());
	  MAPUNLOCK;
	  待建列表.erase(待建列表.begin() + mask);
	  for (int i = 0; i < buildmsgs.buildmsgs[mask].msgtexts.size(); ++i)
		  if (buildmsgs.buildmsgs[mask].msgtexts[i]) SDL_DestroyTexture(buildmsgs.buildmsgs[mask].msgtexts[i]);
	  buildmsgs.buildmsgs.erase(buildmsgs.buildmsgs.begin() + mask);
	  msgs.funcs[2].buttons.pop_back();
	  if (待建列表.empty()) {
		  cnt = 0;
		  BuildingClear(m, lked, hcountry, units);
	  }
  }
void BUILDING::BuildingClear(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	  for (int i = 0; i < 待建列表.size(); ++i) {
		  buildingmsg bm = 待建列表[i];
		  MAPLOCK_UNIQUE;
		  m[bm.rbp.y][bm.rbp.x].buildingmsg = {};
		  if (m[bm.rbp.y][bm.rbp.x].visit && chargeRBP_interval(unit.坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT))musicer.playsound(14, unit.类功能.fri == sets.returnSelfmask());
		  MAPUNLOCK;
		  if (bm.hasWorker[1]) {
			  for (int i = 0; i < units.size(); ++i) {
				  if (equalRBP(bm.rbp, units[i]->return_unit().坐标) && units[i]->FindStation("服役")) {
					  auto ping = dynamic_cast<MOVE*>(units[i].get());
					  if (ping != nullptr) {
						  ping->setbackhome(m, lked);
						  ping->DelStation("服役");
						  break;
					  }
				  }
			  }
		  }
		  else {
			  for (int i = 0; i < units.size(); ++i) {
				  if (units[i]->FindStation("赴役")) {
					  auto ping = dynamic_cast<MOVE*>(units[i].get());
					  if (equalRBP(bm.rbp, ping->returnEND())) {
						  if (ping != nullptr) {
							  ping->setbackhome(m, lked);
							  ping->DelStation("赴役");
							  break;
						  }
					  }
				  }
			  }
		  }
		  hcountry.库存资源.食物 += abs(bm.累计建造消耗.食物 / 2);
		  hcountry.库存资源.木材 += abs(bm.累计建造消耗.木材);
		  hcountry.库存资源.石材 += abs(bm.累计建造消耗.石材);
		  hcountry.库存资源.贝壳 += abs(bm.累计建造消耗.贝壳 / 2);
	  }
	  待建列表.clear();
	  DelStation("建造");
  }

void BUILDING::SetDrawBasicMsg(SDL_Renderer* rend) {
	  vector<string> strs = { GetShortName(unit.name),
		  u8"坐标 （" + to_string(unit.坐标.x + 1) + u8"," + to_string(unit.坐标.y + 1) + u8"）" + u8" 阵营 " + to_string(unit.类功能.fri),
		  u8"等级 " + to_string(unit.等级),
		  u8"血量 " + to_string(unit.血量) + u8"/" + to_string(unit.上限血量),
		  u8"攻击 " + to_string(unit.攻击) + u8" 攻击距离 " + to_string(unit.攻击距离) + u8" 防御 " + to_string(unit.防御),
		  u8"人力 " + to_string(abs(unit.人力)) + u8"/" + to_string(abs(unit.上限人力)),
		  u8"产耗 食物 " + ((unit.产耗.食物 >= 0 ? u8"+" : u8"") + to_string(unit.产耗.食物)) + u8" 木材 " + ((unit.产耗.木材 >= 0 ? u8"+" : u8"") + to_string(unit.产耗.木材)),
		  u8"     石材 " + ((unit.产耗.石材 >= 0 ? u8"+" : u8"") + to_string(unit.产耗.石材)) + u8" 贝壳 " + ((unit.产耗.贝壳 >= 0 ? u8"+" : u8"") + to_string(unit.产耗.贝壳)),
		  u8"状态:" + getAllWhattodo(),
		  u8"本回合建造点数 " + to_string(建造点数) };
	  for (int i = 0; i < strs.size(); ++i) {
		  if (strs[i].empty())continue;
		  SDL_Texture* text = nullptr;
		  SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
		  msgs.texts.emplace_back(text);
	  }
  }
void BUILDING::TestDrawMsg(SDL_Renderer* rend, int mod) {
	if (msgs.Tests.攻击 != unit.攻击 || msgs.Tests.防御 != unit.防御) {
		msgs.Tests.攻击 = unit.攻击;
		msgs.Tests.防御 = unit.防御;
		SDL_DestroyTexture(msgs.simpletexts[0]);
		msgs.simpletexts[0] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &msgs.simpletexts[0], msgs.Tests.name + u8" 攻击" + to_string(unit.攻击) + u8" 防御" + to_string(unit.防御));

		if(msgs.texts.size() >= 5){
			SDL_DestroyTexture(msgs.texts[4]);
			msgs.texts[4] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[4], u8"攻击 " + to_string(unit.攻击) + u8" 攻击距离 " + to_string(unit.攻击距离) + u8" 防御 " + to_string(unit.防御)); 
		}
	}
	if (msgs.Tests.血量 != unit.血量 || msgs.Tests.上限血量 != unit.上限血量) {
		msgs.Tests.血量 = unit.血量;
		msgs.Tests.上限血量 = unit.上限血量;
		SDL_DestroyTexture(msgs.simpletexts[1]);
		msgs.simpletexts[1] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &msgs.simpletexts[1], u8"血量 " + to_string(unit.血量) + u8"/" + to_string(unit.上限血量));

		if (msgs.texts.size() >= 4) {
			SDL_DestroyTexture(msgs.texts[3]);
			msgs.texts[3] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[3], u8"血量 " + to_string(unit.血量) + u8"/" + to_string(unit.上限血量));
		}
	}
	if (msgs.Tests.食物 != unit.产耗.食物 || msgs.Tests.木材 != unit.产耗.木材) {
		msgs.Tests.食物 = unit.产耗.食物;
		msgs.Tests.木材 = unit.产耗.木材;
		SDL_DestroyTexture(msgs.simpletexts[2]);
		msgs.simpletexts[2] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &msgs.simpletexts[2],
			u8"食物 " + (string)(unit.产耗.食物 > 0 ? u8"+" : u8"") + to_string(unit.产耗.食物) +
			u8" 木材 " + (string)(unit.产耗.木材 > 0 ? u8"+" : u8"") + to_string(unit.产耗.木材));

		if (msgs.texts.size() >= 7) {
			SDL_DestroyTexture(msgs.texts[6]);
			msgs.texts[6] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[6],
				u8"产耗 食物 " + ((unit.产耗.食物 >= 0 ? u8"+" : u8"") + to_string(unit.产耗.食物)) +
				u8" 木材 " + ((unit.产耗.木材 >= 0 ? u8"+" : u8"") + to_string(unit.产耗.木材)));
		}
	}
	if (msgs.Tests.石材 != unit.产耗.石材 || msgs.Tests.贝壳 != unit.产耗.贝壳) {
		msgs.Tests.石材 = unit.产耗.石材;
		msgs.Tests.贝壳 = unit.产耗.贝壳;
		SDL_DestroyTexture(msgs.simpletexts[3]);
		msgs.simpletexts[3] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &msgs.simpletexts[3],
			u8"石材 " + (string)(unit.产耗.石材 > 0 ? u8"+" : u8"") + to_string(unit.产耗.石材) +
			u8" 贝壳 " + (string)(unit.产耗.贝壳 > 0 ? u8"+" : u8"") + to_string(unit.产耗.贝壳));

		if (msgs.texts.size() >= 8) {
			SDL_DestroyTexture(msgs.texts[7]);
			msgs.texts[7] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[7],
				u8"     石材 " + ((unit.产耗.石材 >= 0 ? u8"+" : u8"") + to_string(unit.产耗.石材)) +
				u8" 贝壳 " + ((unit.产耗.贝壳 >= 0 ? u8"+" : u8"") + to_string(unit.产耗.贝壳)));
		}
	}
	if (mod) {
		if (!equalRBP(msgs.Tests.place, unit.坐标)) {
			msgs.Tests.place = unit.坐标;
			SDL_DestroyTexture(msgs.texts[1]);
			msgs.texts[1] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[1], u8"坐标 （" + to_string(unit.坐标.x + 1) + u8"," + to_string(unit.坐标.y + 1) + u8"）" + u8" 阵营 " + to_string(unit.类功能.fri));
		}
		if (unit.类功能.kind == "建筑" && msgs.Tests.等级 != unit.等级) {
			msgs.Tests.等级 = unit.等级;
			SDL_DestroyTexture(msgs.texts[2]);
			msgs.texts[2] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[2], u8"等级 " + to_string(unit.等级));
		}
		if (msgs.Tests.人力 != unit.人力) {
			msgs.Tests.人力 = unit.人力;
			SDL_DestroyTexture(msgs.texts[5]);
			msgs.texts[5] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[5], u8"人力 " + to_string(abs(unit.人力)) + u8"/" + to_string(abs(unit.上限人力)));
		}
		if (msgs.Tests.state != getAllWhattodo()) {
			msgs.Tests.state = getAllWhattodo();
			SDL_DestroyTexture(msgs.texts[8]);
			msgs.texts[8] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[8], u8"状态:" + getAllWhattodo());
		}
		if (buildmsgs.buildingmsg.buildnums != 建造点数) {
			buildmsgs.buildingmsg.buildnums = 建造点数;
			SDL_DestroyTexture(msgs.texts[9]);
			msgs.texts[9] = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &msgs.texts[9], u8"本回合建造点数 " + to_string(建造点数));
		}
	}
}

void BUILDING::SetDrawBuildingMsg(SDL_Renderer* rend, int mask) {
	  vector<string> strs;
	  if (unit.等级 >= 8)strs = { u8"民房",u8"农田",u8"木匠坊",u8"采石场",u8"捕鱼坊",u8"兵营", u8"军械厂",u8"哨塔" };
	  else if (unit.等级 >= 6)strs = { u8"民房",u8"农田",u8"木匠坊",u8"采石场",u8"捕鱼坊",u8"兵营", u8"军械厂" };
	  else if (unit.等级 >= 5)strs = { u8"民房",u8"农田",u8"木匠坊",u8"采石场",u8"捕鱼坊",u8"兵营" };
	  else if (unit.等级 >= 4)strs = { u8"民房",u8"农田",u8"木匠坊",u8"采石场",u8"捕鱼坊" };
	  else if (unit.等级 >= 3)strs = { u8"民房",u8"农田",u8"木匠坊",u8"采石场" };
	  else if (unit.等级 >= 2)strs = { u8"民房",u8"农田",u8"木匠坊" };
	  else if (unit.等级 >= 1)strs = { u8"民房",u8"农田" };
	  for (int i = 0; i < strs.size(); ++i) {
		  if (strs[i].empty())continue;
		  SDL_Texture* text = nullptr;
		  SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
		  msgs.funcs[mask].texts.emplace_back(text);
		  msgs.funcs[mask].push({}, mask, i + 2);
	  }
	  buildmsgs.textvalue = strs.size();
  }
void BUILDING::TestDrawBuildingMsg(SDL_Renderer* rend, int mask) {
	  vector<string> strs;
	  if (unit.等级 >= 8)strs = { u8"民房",u8"农田",u8"木匠坊",u8"采石场",u8"捕鱼坊",u8"兵营", u8"军械厂",u8"哨塔" };
	  else if (unit.等级 >= 6)strs = { u8"民房",u8"农田",u8"木匠坊",u8"采石场",u8"捕鱼坊",u8"兵营", u8"军械厂" };
	  else if (unit.等级 >= 5)strs = { u8"民房",u8"农田",u8"木匠坊",u8"采石场",u8"捕鱼坊",u8"兵营" };
	  else if (unit.等级 >= 4)strs = { u8"民房",u8"农田",u8"木匠坊",u8"采石场",u8"捕鱼坊" };
	  else if (unit.等级 >= 3)strs = { u8"民房",u8"农田",u8"木匠坊",u8"采石场" };
	  else if (unit.等级 >= 2)strs = { u8"民房",u8"农田",u8"木匠坊" };
	  else if (unit.等级 >= 1)strs = { u8"民房",u8"农田" };
	  if (buildmsgs.textvalue == strs.size()) return;
	  for (int i = buildmsgs.textvalue; i < strs.size(); ++i) {
		  if (strs[i].empty())continue;
		  SDL_Texture* text = nullptr;
		  SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
		  msgs.funcs[mask].texts.insert(msgs.funcs[mask].texts.begin() + i + 1, text);
		  msgs.funcs[mask].insert(i + 1, {}, mask, i + 2);
	  }
	  buildmsgs.textvalue = strs.size();
  }
void BUILDING::DrawBuildingMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down, int mask) {
	  if (msgs.funcs[mask].texts.size() <= 1)SetDrawBuildingMsg(rend, mask);
	  else TestDrawBuildingMsg(rend, mask);
	  rec.y += OSIZE / 10;
	  for (int i = 1; i < msgs.funcs[mask].texts.size(); ++i) {
		  msgs.funcs[mask].buttons[i].rect = { rec.x,rec.y,OSIZE,OSIZE / 4 };
		  if (rec.y + msgs.funcs[mask].buttons[i].rect.h < top || rec.y > down) {
			  rec.y += msgs.funcs[mask].buttons[i].rect.h;
			  continue;
		  }
		  SDL_Rect rect = msgs.funcs[mask].buttons[i].rect;
		  if (msgs.funcs[mask].buttons[i].open)print_portion(rend, img_more_button[4], rect, top, down);
		  else print_portion(rend, img_more_button[3], rect, top, down);
		  int w = 0, h = 0;
		  SDL_QueryTexture(msgs.funcs[mask].texts[i], NULL, NULL, &w, &h);
		  rect.x += (rect.w - w) / 2;
		  rect.y += (rect.h - h) / 2;
		  rect.w = w; rect.h = h;
		  print_portion(rend, msgs.funcs[mask].texts[i], rect, top, down);
		  rec.y += msgs.funcs[mask].buttons[i].rect.h;
	  }
	  rec.y += OSIZE / 10;
	  DrawBuildingBuildsMsg(rend, rec, top, down, mask);
  }
//建筑建造详情绘制相关
void BUILDING::SetDrawBuildingBuildsMsg(SDL_Renderer* rend, int mask) {
	  for (int i = 0; i < 待建列表.size(); ++i) {
		  vector<string>strs = { setstring_to_u8(待建列表[i].rbp.num) + (string)(待建列表[i].hasWorker[1] ? u8" 建造中..." : u8" 等待役工中..."),
			  u8"坐标 (" + to_string(待建列表[i].rbp.x + 1) + u8"," + to_string(待建列表[i].rbp.y + 1) + u8")",
			  u8"当前回合 " + to_string(建筑集[待建列表[i].rbp.num - 1].建造回合数 - 待建列表[i].num) + u8" 所需回合 " + to_string(建筑集[待建列表[i].rbp.num - 1].建造回合数),
			  u8"累计消耗 食物 " + to_string(待建列表[i].累计建造消耗.食物) + u8" 木材 " + to_string(待建列表[i].累计建造消耗.木材),
			  u8"         石材 " + to_string(待建列表[i].累计建造消耗.石材) + u8" 贝壳 " + to_string(待建列表[i].累计建造消耗.贝壳) };
		  _buildmsg bm = {};
		  for (int i = 0; i < strs.size(); ++i) {
			  if (strs[i].empty())continue;
			  SDL_Texture* text = nullptr;
			  SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
			  bm.msgtexts.emplace_back(text);
		  }
		  {
			  bm.name = 建筑集[待建列表[i].rbp.num - 1].name;
			  bm.建造回合 = 建筑集[待建列表[i].rbp.num - 1].建造回合数 - 待建列表[i].num;
			  bm.食物 = 待建列表[i].累计建造消耗.食物;
			  bm.木材 = 待建列表[i].累计建造消耗.木材;
			  bm.石材 = 待建列表[i].累计建造消耗.石材;
			  bm.贝壳 = 待建列表[i].累计建造消耗.贝壳;
			  bm.hasWorker = 待建列表[i].hasWorker[1];
			  bm.timemask = 待建列表[i].timemask;
		  }
		  buildmsgs.buildmsgs.emplace_back(bm);
		  msgs.funcs[mask].push({}, mask, 10 + i);
	  }
  }
void BUILDING::TestDrawBuildingBuildsMsg(SDL_Renderer* rend, int mask) {
	  if (buildmsgs.buildmsgs.size() > 待建列表.size()) {
		  int value = buildmsgs.buildmsgs.size() - 待建列表.size();
		  while (value) {
			  for (int i = 0; i < buildmsgs.buildmsgs[buildmsgs.buildmsgs.size() - 1].msgtexts.size(); ++i)
				  if (buildmsgs.buildmsgs[buildmsgs.buildmsgs.size() - 1].msgtexts[i])
					  SDL_DestroyTexture(buildmsgs.buildmsgs[buildmsgs.buildmsgs.size() - 1].msgtexts[i]);
			  buildmsgs.buildmsgs.pop_back();
			  msgs.funcs[mask].buttons.pop_back();
			  value--;
		  }
	  }
	  int num = 0;
	  for (int i = 0; i < msgs.funcs[mask].buttons.size(); ++i)if (msgs.funcs[mask].buttons[i].secfunc >= 10) { num = i; break; }
	  if (num == 0)SetDrawBuildingBuildsMsg(rend, mask);
	  else {
		  for (int i = 0; i < 待建列表.size(); ++i) {
			  if (i >= buildmsgs.buildmsgs.size()) {
				  vector<string>strs = { setstring_to_u8(待建列表[i].rbp.num) + (string)(待建列表[i].hasWorker[1] ? u8"建造中..." : u8"等待役工中..."),
					  u8"坐标 (" + to_string(待建列表[i].rbp.x + 1) + u8"," + to_string(待建列表[i].rbp.y + 1) + u8")",
					  u8"当前回合 " + to_string(建筑集[待建列表[i].rbp.num - 1].建造回合数 - 待建列表[i].num) + u8" 所需回合 " + to_string(建筑集[待建列表[i].rbp.num - 1].建造回合数),
					  u8"累计消耗 食物 " + to_string(待建列表[i].累计建造消耗.食物) + u8" 木材 " + to_string(待建列表[i].累计建造消耗.木材),
					  u8"         石材 " + to_string(待建列表[i].累计建造消耗.石材) + u8" 贝壳 " + to_string(待建列表[i].累计建造消耗.贝壳) };
				  _buildmsg bm = {};
				  for (int n = 0; n < strs.size(); ++n) {
					  if (strs[n].empty())continue;
					  SDL_Texture* text = nullptr;
					  SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[n]);
					  bm.msgtexts.emplace_back(text);
				  }
				  {
					  bm.name = 建筑集[待建列表[i].rbp.num - 1].name;
					  bm.建造回合 = 建筑集[待建列表[i].rbp.num - 1].建造回合数 - 待建列表[i].num;
					  bm.食物 = 待建列表[i].累计建造消耗.食物;
					  bm.木材 = 待建列表[i].累计建造消耗.木材;
					  bm.石材 = 待建列表[i].累计建造消耗.石材;
					  bm.贝壳 = 待建列表[i].累计建造消耗.贝壳;
					  bm.hasWorker = 待建列表[i].hasWorker[1];
					  bm.timemask = 待建列表[i].timemask;
				  }
				  buildmsgs.buildmsgs.emplace_back(bm);
				  msgs.funcs[mask].push({}, mask, 10 + i);
			  }
			  else {
				  msgs.funcs[mask].buttons[num].secfunc = 10 + i;
				  num++;
				  if (buildmsgs.buildmsgs[i].hasWorker != 待建列表[i].hasWorker[1]) {
					  buildmsgs.buildmsgs[i].hasWorker = 待建列表[i].hasWorker[1];
					  SDL_DestroyTexture(buildmsgs.buildmsgs[i].msgtexts[0]);
					  buildmsgs.buildmsgs[i].msgtexts[0] = nullptr;
					  SetTTFTexture(rend, sets.returnfont_O5(), &buildmsgs.buildmsgs[i].msgtexts[0], setstring_to_u8(待建列表[i].rbp.num) + (string)(待建列表[i].hasWorker[1] ? u8"建造中..." : u8"等待役工中..."));
				  }
				  if (buildmsgs.buildmsgs[i].建造回合 != 建筑集[待建列表[i].rbp.num - 1].建造回合数 - 待建列表[i].num) {
					  buildmsgs.buildmsgs[i].建造回合 = 建筑集[待建列表[i].rbp.num - 1].建造回合数 - 待建列表[i].num;
					  SDL_DestroyTexture(buildmsgs.buildmsgs[i].msgtexts[2]);
					  buildmsgs.buildmsgs[i].msgtexts[2] = nullptr;
					  SetTTFTexture(rend, sets.returnfont_O5(), &buildmsgs.buildmsgs[i].msgtexts[2], u8"当前回合 " + to_string(建筑集[待建列表[i].rbp.num - 1].建造回合数 - 待建列表[i].num) + u8" 所需回合 " + to_string(建筑集[待建列表[i].rbp.num - 1].建造回合数));
				  }
				  if (buildmsgs.buildmsgs[i].食物 != 待建列表[i].累计建造消耗.食物 || buildmsgs.buildmsgs[i].木材 != 待建列表[i].累计建造消耗.木材) {
					  buildmsgs.buildmsgs[i].食物 = 待建列表[i].累计建造消耗.食物;
					  buildmsgs.buildmsgs[i].木材 = 待建列表[i].累计建造消耗.木材;
					  SDL_DestroyTexture(buildmsgs.buildmsgs[i].msgtexts[3]);
					  buildmsgs.buildmsgs[i].msgtexts[3] = nullptr;
					  SetTTFTexture(rend, sets.returnfont_O5(), &buildmsgs.buildmsgs[i].msgtexts[3], u8"累计消耗 食物 " + to_string(待建列表[i].累计建造消耗.食物) + u8" 木材 " + to_string(待建列表[i].累计建造消耗.木材));
				  }
				  if (buildmsgs.buildmsgs[i].石材 != 待建列表[i].累计建造消耗.石材 || buildmsgs.buildmsgs[i].贝壳 != 待建列表[i].累计建造消耗.贝壳) {
					  buildmsgs.buildmsgs[i].石材 = 待建列表[i].累计建造消耗.石材;
					  buildmsgs.buildmsgs[i].贝壳 = 待建列表[i].累计建造消耗.贝壳;
					  SDL_DestroyTexture(buildmsgs.buildmsgs[i].msgtexts[4]);
					  buildmsgs.buildmsgs[i].msgtexts[4] = nullptr;
					  SetTTFTexture(rend, sets.returnfont_O5(), &buildmsgs.buildmsgs[i].msgtexts[4], u8"         石材 " + to_string(待建列表[i].累计建造消耗.石材) + u8" 贝壳 " + to_string(待建列表[i].累计建造消耗.贝壳));
				  }
			  }
		  }
	  }
	  if (!待建列表.empty()) {
		  for (int i = 0; i < msgs.funcs.size(); ++i) {
			  if (msgs.funcs[i].buttons[0].func == 2) {
				  int num = 0;
				  for (int j = 0; j < msgs.funcs[i].buttons.size(); ++j) {
					  if (msgs.funcs[i].buttons[j].secfunc >= 10) {
						  msgs.funcs[i].buttons[j].secfunc = 10 + num;
						  num++;
					  }
				  }
			  }
		  }
	  }
  }
void BUILDING::DrawBuildingBuildsMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down, int mask) {
	  if (!FindStation("建造") || 待建列表.empty()) { DestroyBuildingMsgRes(); return; }
	  if (buildmsgs.buildmsgs.empty())SetDrawBuildingBuildsMsg(rend, mask);
	  else TestDrawBuildingBuildsMsg(rend, mask);
	  int value = 0;
	  for (int i = 0; i < msgs.funcs[mask].buttons.size(); ++i)if (msgs.funcs[mask].buttons[i].secfunc >= 10) { value = i; break; }
	  for (int i = 0; i < buildmsgs.buildmsgs.size(); ++i) {
		  msgs.funcs[mask].buttons[value].rect = { 3 * OSIZE - OSIZE / 2,rec.y,OSIZE / 5,OSIZE / 5 };
		  if (msgs.funcs[mask].buttons[value].open)print_portion(rend, img_more_button[17], msgs.funcs[mask].buttons[value].rect, top, down);
		  else print_portion(rend, img_more_button[11], msgs.funcs[mask].buttons[value].rect, top, down);
		  value++;
		  for (int n = 0; n < buildmsgs.buildmsgs[i].msgtexts.size(); ++n) {
			  if (rec.y + OSIZE / 5 < top || rec.y > down) {
				  rec.y += OSIZE / 5;
				  continue;
			  }
			  SDL_Rect rect = rec;
			  SDL_QueryTexture(buildmsgs.buildmsgs[i].msgtexts[n], NULL, NULL, &rect.w, &rect.h);
			  print_portion(rend, buildmsgs.buildmsgs[i].msgtexts[n], rect, top, down);
			  rec.y += rect.h;
			  if (n == 0 && !(rec.y + OSIZE / 5 < top || rec.y > down)) {
				  SDL_Rect r = rect;
				  r.y = rec.y;
				  if (r.y < top && r.y + OSIZE / 5 > top) {
					  r.h = r.y + OSIZE / 5 - top;
					  r.y = top;
				  }
				  else if (r.y + OSIZE / 5 > down && r.y < down)r.h = down - r.y;
				  r.w = (3 * OSIZE - OSIZE / 4 - r.x);
				  Drawrect(rend, r, { 0,0,0,255 }, false);
				  if (建筑集[待建列表[i].rbp.num - 1].建造回合数 - 待建列表[i].num) {
					  r.w = r.w * (建筑集[待建列表[i].rbp.num - 1].建造回合数 - 待建列表[i].num) / 建筑集[待建列表[i].rbp.num - 1].建造回合数;
					  Drawrect(rend, r, { 255,255,255,255 }, false);
				  }
				  rec.y += rect.h;
			  }
		  }
		  rec.y += OSIZE / 10;
	  }
	  if (rec.y > top && rec.y < down)Drawline(rend, 2, { 0,rec.y,0 }, { 3 * OSIZE - OSIZE / 4,rec.y,0 }, { 0,0,0,255 });
	  rec.y += OSIZE / 10;
  }
void BUILDING::DestroyBuildingMsgRes() {
	  for (int i = 0; i < buildmsgs.buildmsgs.size(); ++i) for (int j = 0; j < buildmsgs.buildmsgs[i].msgtexts.size(); ++j)
		  if (buildmsgs.buildmsgs[i].msgtexts[j])SDL_DestroyTexture(buildmsgs.buildmsgs[i].msgtexts[j]);
	  int value = buildmsgs.textvalue;
	  buildmsgs = {};
	  buildmsgs.textvalue = value;
  }

void BUILDING::DrawStates(SDL_Renderer* rend) {
	  SDL_Rect rec = { sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE,sets.returnMapmsg().YD + (unit.坐标.y + sets.returnMapmsg().CPY) * SIZE ,0,0 };
	  if (sets.returnsetmsg().print_color) {
		  for (int i = 0; i < 待建列表.size(); ++i) {
			  SDL_Rect recs = { sets.returnMapmsg().XD + (待建列表[i].rbp.x + sets.returnMapmsg().CPX) * SIZE,sets.returnMapmsg().YD + (待建列表[i].rbp.y + sets.returnMapmsg().CPY) * SIZE ,0,0 };
			  if (recs.x <= 3 * OSIZE - SIZE || recs.x >= (sets.returnMapmsg().NW) * SIZE + 3 * OSIZE || recs.y <= -SIZE || recs.y >= sets.returnMapmsg().NT * SIZE)continue;
			  Drawrect_change(rend, (SIZE / 20 > 0) ? (SIZE / 20) : (SIZE / 20 + 1), recs.x, recs.y, SIZE, SIZE, sets.returnColor(unit.类功能.fri));
		  }
		  if (rec.x <= 3 * OSIZE - SIZE || rec.x >= (sets.returnMapmsg().NW) * SIZE + 3 * OSIZE || rec.y <= -SIZE || rec.y >= sets.returnMapmsg().NT * SIZE)return;
		  Drawrect_change(rend, (SIZE / 20 > 0) ? (SIZE / 20) : (SIZE / 20 + 1), rec.x, rec.y, SIZE, SIZE, sets.returnColor(unit.类功能.fri));
	  }
	  if (sets.returnsetmsg().print_blood && sets.returnGamemsg().mode != 6) {//绘制血条
		  SDL_Rect rect = { rec.x, rec.y ,SIZE / 2,SIZE / 8 };
		  if (!(rect.x > (sets.returnMapmsg().NW) * SIZE + 3 * OSIZE || rect.x + rect.w < 3 * OSIZE || rect.y + rect.h < 0 || rect.y > sets.returnMapmsg().NT * SIZE)) {
			  Drawrect(rend, rect, { 255,255,255,255 }, true);
			  int num = (unit.血量 < 0 ? 0 : unit.血量) * 100 / unit.上限血量;
			  rect.w = SIZE / 2 * (unit.血量 < 0 ? 0 : unit.血量) / unit.上限血量;
			  if (num > 75) Drawrect(rend, rect, { 32,255,32,255 }, false);
			  else if (num > 25)Drawrect(rend, rect, { 255,255,32,255 }, false);
			  else Drawrect(rend, rect, { 255,32,32,255 }, false);
		  }
	  }
	  if (sets.returnsetmsg().print_attackvalue && !attackmsg.Drawattackvalue.empty()) {
		  for (int i = attackmsg.Drawattackvalue.size() - 1; i >= 0; --i) {
			  if (!attackmsg.Drawattackvalue[i].text) { SetTTFTexture(rend, sets.returnfont_O3(), &attackmsg.Drawattackvalue[i].text, attackmsg.Drawattackvalue[i].str, { 255,110,110,255 }); }
			  if (!equalRBP(attackmsg.Drawattackvalue[i].place, unit.坐标)) {
				  if (attackmsg.Drawattackvalue[i].text)SDL_DestroyTexture(attackmsg.Drawattackvalue[i].text);
				  attackmsg.Drawattackvalue.erase(attackmsg.Drawattackvalue.begin() + i);
				  continue;
			  }
			  LARGE_INTEGER Count = {};
			  QueryPerformanceCounter(&Count);
			  if ((Count.QuadPart - attackmsg.Drawattackvalue[i].startCount.QuadPart) * 1000 / F.QuadPart >= 1000) {
				  if (attackmsg.Drawattackvalue[i].text)SDL_DestroyTexture(attackmsg.Drawattackvalue[i].text);
				  attackmsg.Drawattackvalue.erase(attackmsg.Drawattackvalue.begin() + i);
				  continue;
			  }
			  SDL_Rect rect = { sets.returnMapmsg().XD + (unit.坐标.x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (unit.坐标.y + sets.returnMapmsg().CPY) * SIZE, SIZE / 3, SIZE / 3 };
			  rect.x += attackmsg.Drawattackvalue[i].draw.x * (SIZE / 3);
			  rect.y += attackmsg.Drawattackvalue[i].draw.y * (SIZE / 3);
			  Drawpng(rend, attackmsg.Drawattackvalue[i].text, rect);
		  }
	  }
  }

void BUILDING::Save_func(ofstream& ofs) const {
	  ofs.write((const char*)&建造点数, sizeof(建造点数));
	  ofs.write((const char*)&maxbuildnum, sizeof(maxbuildnum));
	  ofs.write((const char*)&cnt, sizeof(cnt));
	  size_t size = 待建列表.size();
	  ofs.write((const char*)&size, sizeof(size));
	  for (const buildingmsg& bm : 待建列表) bm.Save(ofs);
  }
void BUILDING::Load_func(ifstream& ifs) {
	  ifs.read((char*)&建造点数, sizeof(建造点数));
	  ifs.read((char*)&maxbuildnum, sizeof(maxbuildnum));
	  ifs.read((char*)&cnt, sizeof(cnt));
	  size_t size;
	  ifs.read((char*)&size, sizeof(size));
	  待建列表.resize(size);
	  for (buildingmsg& bm : 待建列表) bm.Load(ifs);
  }



void UNITDISPATCH::SetDrawUnitDispatchMsg(SDL_Renderer* rend, vector<string>names, vector<shared_ptr<UNIT>>& units, int mask) {
	vector<string>strs = names;
	for (int i = 0; i < strs.size(); ++i)strs[i] = GetShortName(strs[i]);
	if (msgs.funcs[mask].buttons.size() > 1)for (int i = msgs.funcs[mask].buttons.size() - 1; i >= 1; --i) {
		msgs.funcs[mask].buttons.erase(msgs.funcs[mask].buttons.begin() + i);
		if (msgs.funcs[mask].texts.size() > i && msgs.funcs[mask].texts[i]) {
			SDL_DestroyTexture(msgs.funcs[mask].texts[i]);
			msgs.funcs[mask].texts.erase(msgs.funcs[mask].texts.begin() + i);
		}
	}
	for (int i = 0; i < strs.size(); ++i) {
		if (strs[i].empty())continue;
		SDL_Texture* text = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
		msgs.funcs[mask].texts.emplace_back(text);
		msgs.funcs[mask].push({}, mask, i + 1);
	}
	namestrs = strs;
}
void UNITDISPATCH::TestDrawUnitDispatchMsg(SDL_Renderer* rend, vector<string>names, vector<shared_ptr<UNIT>>& units, int mask) {
	vector<string>strs = names;
	for (int i = 0; i < strs.size(); ++i)strs[i] = GetShortName(strs[i]);
	if (strs.size() < namestrs.size()) {
		int num = namestrs.size() - strs.size();
		while (num) {
			if (msgs.funcs[mask].texts[msgs.funcs[mask].texts.size() - 1])SDL_DestroyTexture(msgs.funcs[mask].texts[msgs.funcs[mask].texts.size() - 1]);
			msgs.funcs[mask].texts.erase(msgs.funcs[mask].texts.begin() + msgs.funcs[mask].texts.size() - 1);
			num--;
		}
	}
	for (int i = 0; i < strs.size(); ++i) {
		if (i >= namestrs.size()) {
			if (strs[i].empty())continue;
			SDL_Texture* text = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
			msgs.funcs[mask].texts.emplace_back(text);
			msgs.funcs[mask].push({}, 1, i + 1);
		}
		else if (strs[i] != namestrs[i]) {
			namestrs[i] = strs[i];
			for (int n = 1; n < msgs.funcs[mask].texts.size(); ++n) {
				if (i == n - 1) {
					msgs.funcs[mask].texts[n] = nullptr;
					SetTTFTexture(rend, sets.returnfont_O5(), &msgs.funcs[mask].texts[n], namestrs[i]);
				}
			}
		}
	}
	namestrs = strs;
}
void UNITDISPATCH::DrawUnitDispatchMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down, vector<string>names, vector<shared_ptr<UNIT>>& units, int mask) {
	if (unit.unit_num == 1 || unit.unit_num == 2) { if (msgs.funcs[mask].texts.size() <= 2)SetDrawUnitDispatchMsg(rend, names, units, mask); }
	else { if (msgs.funcs[mask].texts.size() <= 1)SetDrawUnitDispatchMsg(rend, names, units, mask); }
	TestDrawUnitDispatchMsg(rend, names, units, mask);
	rec.y += OSIZE / 10;
	for (int i = 1; i < msgs.funcs[mask].texts.size(); ++i) {
		msgs.funcs[mask].buttons[i].rect = { rec.x,rec.y,OSIZE / 2 * 5,OSIZE / 4 };
		if (rec.y + msgs.funcs[mask].buttons[i].rect.h < top || rec.y > down) {
			rec.y += msgs.funcs[mask].buttons[i].rect.h;
			continue;
		}
		SDL_Rect rect = msgs.funcs[mask].buttons[i].rect;
		if (msgs.funcs[mask].buttons[i].open)print_portion(rend, img_more_button[4], rect, top, down);
		else print_portion(rend, img_more_button[3], rect, top, down);
		rect.x += OSIZE / 20;
		int w = 0, h = 0;
		SDL_QueryTexture(msgs.funcs[mask].texts[i], NULL, NULL, &w, &h);
		rect.y += (rect.h - h) / 2;
		rect.w = w; rect.h = h;
		print_portion(rend, msgs.funcs[mask].texts[i], rect, top, down);
		rec.y += msgs.funcs[mask].buttons[i].rect.h;
	}
	if (unit.unit_num > 2 && msgs.funcs[mask].texts.size() > 1) {
		rec.y += OSIZE / 10;
		if (rec.y > top && rec.y < down)Drawline(rend, 2, { 0,rec.y,0 }, { 3 * OSIZE - OSIZE / 4,rec.y,0 }, { 0,0,0,255 });
		rec.y += OSIZE / 10;
	}
}

void UNITDISPATCH::SetDrawUnitDispatchMsg(SDL_Renderer* rend, vector<string>names, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, int mask) {
	vector<string>strs = names;
	for (int i = 0; i < strs.size(); ++i)strs[i] = GetShortName(strs[i]);
	vector<int>vec = {};
	for (int i = 0; i < units.size(); ++i) {
		if (units[i]->Test_kind() == 1 && units[i]->Test_mask() == 8) {
			for (int n = 0; n < strs.size(); ++n) {
				if (units[i]->Test_name(names[n])) {
					vec.emplace_back(n);
					if (!units[i]->FindStation("回家"))strs[n] += u8"(" + units[i]->return_unit().类功能.whattodo[0] + u8")";
					break;
				}
			}
		}
	}
	for (int i = 0; i < strs.size(); ++i) {
		bool br = false;
		for (int n = 0; n < vec.size(); ++n) {
			if (vec[n] == i) {
				br = true;
				break;
			}
		}
		if (!br) {
			for (int n = 0; n < hcountry.trainedman.size(); ++n) {
				if (hcountry.trainedman[n].name == names[i]) {
					br = true;
					strs[i] += u8"(充军)";
					break;
				}
			}
		}
		if (!br)strs[i] += u8"(死亡)";
	}
	if (msgs.funcs[mask].buttons.size() > 2) for (int i = msgs.funcs[mask].buttons.size() - 1; i >= 2; --i) {
		msgs.funcs[mask].buttons.erase(msgs.funcs[mask].buttons.begin() + i);
		if (msgs.funcs[mask].texts[i])SDL_DestroyTexture(msgs.funcs[mask].texts[i]);
		msgs.funcs[mask].texts.erase(msgs.funcs[mask].texts.begin() + i);
	}
	for (int i = 0; i < strs.size(); ++i) {
		if (strs[i].empty())continue;
		SDL_Texture* text = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
		msgs.funcs[mask].texts.emplace_back(text);
		msgs.funcs[mask].push({}, mask, i + 1);
	}
	namestrs = strs;
}
void UNITDISPATCH::TestDrawUnitDispatchMsg(SDL_Renderer* rend, vector<string>names, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, int mask) {
	vector<string>strs = names;
	for (int i = 0; i < strs.size(); ++i)strs[i] = GetShortName(strs[i]);
	vector<int>vec = {};
	for (int i = 0; i < units.size(); ++i) {
		if (units[i]->Test_kind() == 1 && units[i]->Test_mask() == 8) {
			for (int n = 0; n < strs.size(); ++n) {
				if (units[i]->Test_name(names[n])) {
					vec.emplace_back(n);
					if (!units[i]->FindStation("回家"))strs[n] += u8"(" + units[i]->return_unit().类功能.whattodo[0] + u8")";
					break;
				}
			}
		}
	}
	for (int i = 0; i < strs.size(); ++i) {
		bool br = false;
		for (int n = 0; n < vec.size(); ++n) {
			if (vec[n] == i) {
				br = true;
				break;
			}
		}
		if (!br) {
			for (int n = 0; n < hcountry.trainedman.size(); ++n) {
				if (hcountry.trainedman[n].name == names[i]) {
					br = true;
					strs[i] += u8"(充军)";
					break;
				}
			}
		}
		if (!br)strs[i] += u8"(死亡)";
	}
	for (int i = 0; i < strs.size(); ++i) {
		if (i >= namestrs.size()) {
			if (strs[i].empty())continue;
			SDL_Texture* text = nullptr;
			SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
			msgs.funcs[mask].texts.emplace_back(text);
			msgs.funcs[mask].push({}, 1, i + 1);
		}
		else if (strs[i] != namestrs[i]) {
			namestrs[i] = strs[i];
			for (int n = 2; n < msgs.funcs[mask].texts.size(); ++n) {
				if (i == n - 2) {
					msgs.funcs[mask].texts[n] = nullptr;
					SetTTFTexture(rend, sets.returnfont_O5(), &msgs.funcs[mask].texts[n], namestrs[i]);
				}
			}
		}
	}
	namestrs = strs;
}
void UNITDISPATCH::DrawUnitDispatchMsg(SDL_Renderer* rend, SDL_Rect& rec, int top, int down, vector<string>names, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, int mask) {
	if (unit.unit_num == 1 || unit.unit_num == 2) { if (msgs.funcs[mask].texts.size() <= 2)SetDrawUnitDispatchMsg(rend, names, hcountry, units, mask); }
	else { if (msgs.funcs[mask].texts.size() <= 1)SetDrawUnitDispatchMsg(rend, names, hcountry, units, mask); }
	TestDrawUnitDispatchMsg(rend, names, hcountry, units, mask);
	rec.y += OSIZE / 10;
	for (int i = 2; i < msgs.funcs[mask].texts.size(); ++i) {
		msgs.funcs[mask].buttons[i].rect = { rec.x,rec.y,OSIZE / 2 * 5,OSIZE / 4 };
		if (rec.y + msgs.funcs[mask].buttons[i].rect.h < top || rec.y > down) {
			rec.y += msgs.funcs[mask].buttons[i].rect.h;
			continue;
		}
		SDL_Rect rect = msgs.funcs[mask].buttons[i].rect;
		if (msgs.funcs[mask].buttons[i].open)print_portion(rend, img_more_button[4], rect, top, down);
		else print_portion(rend, img_more_button[3], rect, top, down);
		rect.x += OSIZE / 20;
		int w = 0, h = 0;
		SDL_QueryTexture(msgs.funcs[mask].texts[i], NULL, NULL, &w, &h);
		rect.y += (rect.h - h) / 2;
		rect.w = w; rect.h = h;
		print_portion(rend, msgs.funcs[mask].texts[i], rect, top, down);
		rec.y += msgs.funcs[mask].buttons[i].rect.h;
	}
	if (unit.unit_num <= 2 && msgs.funcs[mask].texts.size() > 2) {
		rec.y += OSIZE / 10;
		if (rec.y > top && rec.y < down)Drawline(rend, 2, { 0,rec.y,0 }, { 3 * OSIZE - OSIZE / 4,rec.y,0 }, { 0,0,0,255 });
		rec.y += OSIZE / 10;
	}
}

void UNITDISPATCH::setunitMove(RBP place, vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<string>names, vector<shared_ptr<UNIT>>& units, int mask) {
	if (unit.unit_num <= 2) {
		for (int i = 2; i < msgs.funcs[mask].buttons.size(); ++i) {
			if (msgs.funcs[mask].buttons[i].open) {
				listmask = i - 2;
				break;
			}
		}
	}
	else {
		for (int i = 1; i < msgs.funcs[mask].buttons.size(); ++i) {
			if (msgs.funcs[mask].buttons[i].open) {
				listmask = i - 1;
				break;
			}
		}
	}
	for (int i = 0; i < units.size(); ++i) {
		if (units[i]->return_unit().name == names[listmask]) {
			auto ping = dynamic_cast<STATIONED*>(units[i].get());
			if (ping != nullptr) {
				ping->Goto(m, lked, place, units);
			}
			break;
		}
	}
}



int BATTLECONTROLLED::getAttackValue(UNIT* unit, UNIT* unitenemy) {
	if (unit->return_unit().类功能.kind == "建筑") { return unit->return_unit().攻击 - unitenemy->return_unit().防御; }
	else if (unit->return_unit().unit_num == 5)return 0;//工程队不能攻击
	else if (unit->return_unit().unit_num <= 10) {
		if (unit->return_unit().unit_num == 6 || unit->return_unit().unit_num == 7) {
			if (unitenemy->return_unit().类功能.kind == "建筑" || unitenemy->return_unit().类功能.kind == "单位" &&
				(unitenemy->return_unit().unit_num == 6 || unitenemy->return_unit().unit_num == 7))
				return unit->return_unit().攻击 - unitenemy->return_unit().防御;
			else if (unit->return_unit().unit_num == 7 && !chargeNeighboringRBP(unit->return_unit().坐标, unitenemy->return_unit().坐标))
				return unit->return_unit().攻击 / 2 - unitenemy->return_unit().防御;
			else {
				int num = 单位集[0].攻击 - unitenemy->return_unit().防御;
				if (num < 0)num = 0;
				return 3 * num;
			}
		}
		else if (unit->Test_mask() == 3) {
			if (unit->Get_ImpackMask())return unit->return_unit().攻击 * 1.5 - unitenemy->return_unit().防御;
			else return unit->return_unit().攻击 - unitenemy->return_unit().防御;
		}
		else if (unit->Test_mask() == 9 || unit->Test_mask() == 10) {
			int num = 单位集[7].攻击 - unitenemy->return_unit().防御;
			if (num < 0)num = 0;
			if (unit->return_unit().人力 >= 3)return 3 * num;
			else return unit->return_unit().人力 * num;
		}
		else { return unit->return_unit().攻击 - unitenemy->return_unit().防御; }
	}
	else return 0;
}
void BATTLECONTROLLED::battleControl(vector<vector<MAP>>& m, unitmsgOfBC um, vector<shared_ptr<PLAYERMESSAGE>>& players) {
	for (int i = 0; i < players.size(); ++i) {
		if (players[i]->returnplayerDid()) continue;
		if (players[i]->returnfri() == um.player_id) {
			UNIT* unit = players[i]->getUnit(um.name);
			UNIT* unitenemy = nullptr;
			for (int j = 0; j < players.size(); ++j) {
				MAPLOCK_GUARD;
				if (players[j]->returnfri() == m[um.rbp.y][um.rbp.x].fri) {
					if (m[um.rbp.y][um.rbp.x].build_num)unitenemy = players[j]->getAttackToUnit(m, um.rbp, true);
					else if (m[um.rbp.y][um.rbp.x].army_num)unitenemy = players[j]->getAttackToUnit(m, um.rbp, false);
				}
			}
			if (unitenemy) {
				MAPLOCK_UNIQUE;
				if (m[unitenemy->return_unit().坐标.y][unitenemy->return_unit().坐标.x].visit &&
					chargeRBP_interval(unitenemy->return_unit().坐标, { abs(sets.returnMapmsg().CPX + (sets.returnMapmsg().XD - 3 * OSIZE) / SIZE) ,abs(sets.returnMapmsg().CPY + sets.returnMapmsg().YD / SIZE),0 }, sets.returnMapmsg().NW, sets.returnMapmsg().NT)) {
					if (unit->Test_kind() == 1) {
						if (unit->Test_mask() == 4)musicer.playsound(19, unit->return_unit().类功能.fri == sets.returnSelfmask());
						else if (unit->Test_mask() == 6) {
							if (chargeNeighboringRBP(unitenemy->return_unit().坐标, unit->return_unit().坐标)) musicer.playsound(18, unit->return_unit().类功能.fri == sets.returnSelfmask());
							else musicer.playsound(20, unit->return_unit().类功能.fri == sets.returnSelfmask());
						}
						else if (unit->Test_mask() == 7) {
							if (chargeNeighboringRBP(unitenemy->return_unit().坐标, unit->return_unit().坐标)) musicer.playsound(18, unit->return_unit().类功能.fri == sets.returnSelfmask());
							else musicer.playsound(21, unit->return_unit().类功能.fri == sets.returnSelfmask());
						}
						else musicer.playsound(18, unit->return_unit().类功能.fri == sets.returnSelfmask());
					}
					else musicer.playsound(18, unit->return_unit().类功能.fri == sets.returnSelfmask());
				}
				MAPUNLOCK;
				unitenemy->getattack(m, getAttackValue(unit, unitenemy), unit->return_unit().坐标);
				if (unitenemy->Test_kind() != 2) {
					bool is = chargeNeighboringRBP(unit->return_unit().坐标, unitenemy->return_unit().坐标);
					if (is) unit->getattack(m, getAttackValue(unitenemy, unit) / 3, unitenemy->return_unit().坐标);
				}
			}
		}
	}
}
BATTLECONTROLLED battle;





