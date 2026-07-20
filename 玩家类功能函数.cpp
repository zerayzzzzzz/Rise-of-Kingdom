#pragma once;
#include"全局链接器.h"

BATTLESITUATIONASSESSOR::SituationResult BATTLESITUATIONASSESSOR::assessSituation(
	const std::vector<EnemyPosition>& enemyPositions,//敌军分布点
	int enemyTowers,//敌军防御塔数
	const Resources& myResources,//资源结构
	const DefenseInfo& myDefense) {//自身防御

	SituationResult result;

	// 1. 计算敌军威胁系数
	double enemyThreat = calculateEnemyThreat(enemyPositions, enemyTowers);

	// 2. 计算资源压力系数
	double resourcePressure = calculateResourcePressure(myResources);

	// 3. 计算己方防御系数
	double defenseStrength = calculateDefenseStrength(myDefense);

	// 4. 综合态势值（原始值）
	double rawSituation =
		weights.enemyThreat * enemyThreat +
		weights.resourcePressure * resourcePressure -
		weights.defenseStrength * defenseStrength;

	// 5. 归一化到0-100范围
	result.value = normalizeSituation(rawSituation);

	// 6. 根据态势值确定等级和推荐兵种
	determineStrategy(result);

	return result;
}
//重置参数
void BATTLESITUATIONASSESSOR::setmsg(Resource mrv) { weights.maxResourceValue = mrv; }
// 计算敌军威胁
double BATTLESITUATIONASSESSOR::calculateEnemyThreat(const std::vector<EnemyPosition>& positions, int enemyTowers) {
	double totalThreat = 0.0;
	// 累加所有敌军位置的价值
	for (const auto& pos : positions) {
		totalThreat += pos.value * pos.threatLevel;
	}
	// 考虑防御塔的加成
	double towerFactor = 1.0 + enemyTowers * 0.2;
	// 威胁值 = 敌军总价值 × 防御塔系数 × 对数缩放（防止数值过大）
	return totalThreat * towerFactor * log(1.0 + totalThreat);
}
// 计算资源压力
double BATTLESITUATIONASSESSOR::calculateResourcePressure(const Resources& res) {
	// 当前总资源
	// double currentTotal = res.food + res.wood + res.stone + res.shell;
	// 基础资源压力：资源越少压力越大
	double basePressure = (4.0 - (res.food / weights.maxResourceValue.食物) -
		(res.wood / weights.maxResourceValue.木材) -
		(res.stone / weights.maxResourceValue.石材) -
		(res.shell / weights.maxResourceValue.贝壳)) / 4;
	basePressure = max(0.0, min(1.0, basePressure)); // 限制在0-1
	// 资源趋势压力：如果产出<消耗，压力增加
	double trendPressure = 0.0;
	if (res.foodRate < 0) trendPressure += 0.1;
	if (res.woodRate < 0) trendPressure += 0.1;
	if (res.stoneRate < 0) trendPressure += 0.1;
	if (res.shellRate < 0) trendPressure += 0.1;
	// 综合压力
	return basePressure * (1.0 + trendPressure);
}
// 计算己方防御强度
double BATTLESITUATIONASSESSOR::calculateDefenseStrength(const DefenseInfo& defense) {
	// 防御强度：防御塔权重更高
	double defenseValue = (defense.defenseTowersValue + defense.garrisonUnitsValue) * 0.5;
	// 进攻强度：攻击编队也有威慑作用
	double offenseValue = defense.attackSquadsValue * 0.5;
	// 总强度（有上限）
	double total = defenseValue + offenseValue;
	return min(total, weights.maxDefenseValue) / weights.maxDefenseValue;
}
// 归一化态势值到0-100
double BATTLESITUATIONASSESSOR::normalizeSituation(double rawValue) {
	// 经验值范围：-50到150，映射到0-100
	double minExpected = -50.0;
	double maxExpected = 150.0;
	double normalized = (rawValue - minExpected) / (maxExpected - minExpected) * 100.0;
	// 确保在0-100范围内
	return max(0.0, min(100.0, normalized));
}
// 根据态势值确定策略和兵种
void BATTLESITUATIONASSESSOR::determineStrategy(SituationResult& result) {
	if (result.value <= 20.0) {
		result.level = "安全阶段";
		result.strategy = "经济发展，扩张领地";
	}
	else if (
		result.value <= 40.0) {
		result.level = "稳定阶段";
		result.strategy = "小规模骚扰，适度防御";
	}
	else if (result.value <= 60.0) {
		result.level = "警戒阶段";
		result.strategy = "加强防御，平衡发展";
	}
	else if (result.value <= 80.0) {
		result.level = "危险阶段";
		result.strategy = "重点防御，准备反击";
	}
	else {
		result.level = "危急阶段";
		result.strategy = "全力防御，必要时撤退";
	}
}



string BASICMESSAGEBOX::GetFormatValueString(int num) {
	char buf[64];
	if (abs(num) >= 1000000000) sprintf_s(buf, "%dB", num / 1000000000);
	if (abs(num) >= 1000000) sprintf_s(buf, "%dM", num / 1000000);
	if (abs(num) >= 1000) sprintf_s(buf, "%dK", num / 1000);
	else sprintf_s(buf, "%d", num);
	return string(buf);
}
void BASICMESSAGEBOX::SetBasicmsg(SDL_Renderer* rend, HCountry& hcountry, string name) {
	{
		vector<string> strs = { name + u8"王国",
			u8"主城等级:" + (string)(!hcountry.主城坐标.empty() ? to_string(hcountry.主城等级) : u8"--"),
			u8"主城坐标:" + (string)(hcountry.主城坐标.empty() ? u8"--" : (string)(u8"(" + to_string(hcountry.主城坐标.x + 1) + u8"," + to_string(hcountry.主城坐标.y + 1)) + u8")"),
			u8"游戏回合:" + to_string(numOfgame) };
		for (int i = 0; i < strs.size(); ++i) {
			if (strs[i].empty())continue;
			SDL_Texture* text = nullptr;
			while (!text) SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
			Basicmsg.emplace_back(text);
		}
		TTF_Basicmsg.numOfgame = numOfgame;
	}

	{
		vector<string> strs = { u8"全国人口:",
			u8"空闲:" + to_string(hcountry.总人口.空闲),
			u8"劳作:" + to_string(hcountry.总人口.劳作),
			u8"总数:" + to_string(hcountry.总人口.总数),
			u8"上限:" + to_string(hcountry.总人口.上限) };
		for (int i = 0; i < strs.size(); ++i) {
			if (strs[i].empty())continue;
			SDL_Texture* text = nullptr;
			while (!text) SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
			Humansmsg.emplace_back(text);
		}
		{
			TTF_Basicmsg.man[0] = hcountry.总人口.空闲;
			TTF_Basicmsg.man[1] = hcountry.总人口.劳作;
			TTF_Basicmsg.man[2] = hcountry.总人口.总数;
			TTF_Basicmsg.man[3] = hcountry.总人口.上限;
		}
	}

	{
		vector<string> strs = { u8"资源:",
			u8"食物",
			GetFormatValueString(hcountry.库存资源.食物) + u8'/' + GetFormatValueString(hcountry.资源库存上限.食物) + u8"(" + GetFormatValueString(hcountry.回合生产.食物 + hcountry.回合消耗.食物) + u8")",
			u8"木材",
			GetFormatValueString(hcountry.库存资源.木材) + u8'/' + GetFormatValueString(hcountry.资源库存上限.木材) + u8"(" + GetFormatValueString(hcountry.回合生产.木材 + hcountry.回合消耗.木材) + u8")",
			u8"石材",
			GetFormatValueString(hcountry.库存资源.石材) + u8'/' + GetFormatValueString(hcountry.资源库存上限.石材) + u8"(" + GetFormatValueString(hcountry.回合生产.石材 + hcountry.回合消耗.石材) + u8")",
			u8"贝壳",
			GetFormatValueString(hcountry.库存资源.贝壳) + u8'/' + GetFormatValueString(hcountry.资源库存上限.贝壳) + u8"(" + GetFormatValueString(hcountry.回合生产.贝壳 + hcountry.回合消耗.贝壳) + u8")" };
		for (int i = 0; i < strs.size(); ++i) {
			if (strs[i].empty())continue;
			SDL_Texture* text = nullptr;
			while (!text) SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
			Recoursemsg.emplace_back(text);
		}
	}
}
void BASICMESSAGEBOX::ChargeBasicmsg(SDL_Renderer* rend, HCountry& hcountry) {
	{
		if (!hcountry.主城坐标.empty() && TTF_Basicmsg.citylevel != hcountry.主城等级) {//这里可能还需要优化一下，判断主城存在状态
			TTF_Basicmsg.citylevel = hcountry.主城等级;
			SDL_DestroyTexture(Basicmsg[1]);
			Basicmsg[1] = nullptr;
			while (!Basicmsg[1]) SetTTFTexture(rend, sets.returnfont_O5(), &Basicmsg[1], u8"主城等级：" + (string)(!hcountry.主城坐标.empty() ? to_string(hcountry.主城等级) : u8"暂无"));
		}
		if (!hcountry.主城坐标.empty() && !TTF_Basicmsg.cityrbp.charge(hcountry.主城坐标)) {
			TTF_Basicmsg.cityrbp.get(hcountry.主城坐标);
			SDL_DestroyTexture(Basicmsg[2]);
			Basicmsg[2] = nullptr;
			while (!Basicmsg[2]) SetTTFTexture(rend, sets.returnfont_O5(), &Basicmsg[2], u8"主城坐标:" + (string)(hcountry.主城坐标.empty() ? u8"--" : (string)(u8"(" + to_string(hcountry.主城坐标.x + 1) + u8"," + to_string(hcountry.主城坐标.y + 1)) + u8")"));
		}
		if (TTF_Basicmsg.numOfgame != numOfgame) {
			TTF_Basicmsg.numOfgame = numOfgame;
			SDL_DestroyTexture(Basicmsg[3]);
			Basicmsg[3] = nullptr;
			while (!Basicmsg[3]) SetTTFTexture(rend, sets.returnfont_O5(), &Basicmsg[3], u8"游戏回合：" + to_string(numOfgame));
		}
	}

	{
		if (TTF_Basicmsg.man[0] != hcountry.总人口.空闲) {
			TTF_Basicmsg.man[0] = hcountry.总人口.空闲;
			SDL_DestroyTexture(Humansmsg[1]);
			Humansmsg[1] = nullptr;
			while (!Humansmsg[1]) SetTTFTexture(rend, sets.returnfont_O5(), &Humansmsg[1], u8"空闲:" + to_string(hcountry.总人口.空闲));
		}
		if (TTF_Basicmsg.man[1] != hcountry.总人口.劳作) {
			TTF_Basicmsg.man[1] = hcountry.总人口.劳作;
			SDL_DestroyTexture(Humansmsg[2]);
			Humansmsg[2] = nullptr;
			while (!Humansmsg[2]) SetTTFTexture(rend, sets.returnfont_O5(), &Humansmsg[2], u8"劳作:" + to_string(hcountry.总人口.劳作));
		}
		if (TTF_Basicmsg.man[2] != hcountry.总人口.总数) {
			TTF_Basicmsg.man[2] = hcountry.总人口.总数;
			SDL_DestroyTexture(Humansmsg[3]);
			Humansmsg[3] = nullptr;
			while (!Humansmsg[3]) SetTTFTexture(rend, sets.returnfont_O5(), &Humansmsg[3], u8"总数:" + to_string(hcountry.总人口.总数));
		}
		if (TTF_Basicmsg.man[3] != hcountry.总人口.上限) {
			TTF_Basicmsg.man[3] = hcountry.总人口.上限;
			SDL_DestroyTexture(Humansmsg[4]);
			Humansmsg[4] = nullptr;
			while (!Humansmsg[4]) SetTTFTexture(rend, sets.returnfont_O5(), &Humansmsg[4], u8"上限:" + to_string(hcountry.总人口.上限));
		}
	}

	{
		if (TTF_Basicmsg.res[0] != GetFormatValueString(hcountry.库存资源.食物) || TTF_Basicmsg.res[1] != GetFormatValueString(hcountry.资源库存上限.食物) || TTF_Basicmsg.res[2] != GetFormatValueString(hcountry.回合生产.食物 + hcountry.回合消耗.食物)) {
			TTF_Basicmsg.res[0] = GetFormatValueString(hcountry.库存资源.食物);
			TTF_Basicmsg.res[1] = GetFormatValueString(hcountry.资源库存上限.食物);
			TTF_Basicmsg.res[2] = GetFormatValueString(hcountry.回合生产.食物 + hcountry.回合消耗.食物);
			SDL_DestroyTexture(Recoursemsg[2]);
			Recoursemsg[2] = nullptr;
			while (!Recoursemsg[2]) SetTTFTexture(rend, sets.returnfont_O5(), &Recoursemsg[2], TTF_Basicmsg.res[0] + u8'/' + TTF_Basicmsg.res[1] + u8"(" + TTF_Basicmsg.res[2] + u8")");
		}
		if (TTF_Basicmsg.res[3] != GetFormatValueString(hcountry.库存资源.木材) || TTF_Basicmsg.res[4] != GetFormatValueString(hcountry.资源库存上限.木材) || TTF_Basicmsg.res[5] != GetFormatValueString(hcountry.回合生产.木材 + hcountry.回合消耗.木材)) {
			TTF_Basicmsg.res[3] = GetFormatValueString(hcountry.库存资源.木材);
			TTF_Basicmsg.res[4] = GetFormatValueString(hcountry.资源库存上限.木材);
			TTF_Basicmsg.res[5] = GetFormatValueString(hcountry.回合生产.木材 + hcountry.回合消耗.木材);
			SDL_DestroyTexture(Recoursemsg[4]);
			Recoursemsg[4] = nullptr;
			while (!Recoursemsg[4]) SetTTFTexture(rend, sets.returnfont_O5(), &Recoursemsg[4], TTF_Basicmsg.res[3] + u8'/' + TTF_Basicmsg.res[4] + u8"(" + TTF_Basicmsg.res[5] + u8")");
		}
		if (TTF_Basicmsg.res[6] != GetFormatValueString(hcountry.库存资源.石材) || TTF_Basicmsg.res[7] != GetFormatValueString(hcountry.资源库存上限.石材) || TTF_Basicmsg.res[8] != GetFormatValueString(hcountry.回合生产.石材 + hcountry.回合消耗.石材)) {
			TTF_Basicmsg.res[6] = GetFormatValueString(hcountry.库存资源.石材);
			TTF_Basicmsg.res[7] = GetFormatValueString(hcountry.资源库存上限.石材);
			TTF_Basicmsg.res[8] = GetFormatValueString(hcountry.回合生产.石材 + hcountry.回合消耗.石材);
			SDL_DestroyTexture(Recoursemsg[6]);
			Recoursemsg[6] = nullptr;
			while (!Recoursemsg[6]) SetTTFTexture(rend, sets.returnfont_O5(), &Recoursemsg[6], TTF_Basicmsg.res[6] + u8'/' + TTF_Basicmsg.res[7] + u8"(" + TTF_Basicmsg.res[8] + u8")");
		}
		if (TTF_Basicmsg.res[9] != GetFormatValueString(hcountry.库存资源.贝壳) || TTF_Basicmsg.res[10] != GetFormatValueString(hcountry.资源库存上限.贝壳) || TTF_Basicmsg.res[11] != GetFormatValueString(hcountry.回合生产.贝壳 + hcountry.回合消耗.贝壳)) {
			TTF_Basicmsg.res[9] = GetFormatValueString(hcountry.库存资源.贝壳);
			TTF_Basicmsg.res[10] = GetFormatValueString(hcountry.资源库存上限.贝壳);
			TTF_Basicmsg.res[11] = GetFormatValueString(hcountry.回合生产.贝壳 + hcountry.回合消耗.贝壳);
			SDL_DestroyTexture(Recoursemsg[8]);
			Recoursemsg[8] = nullptr;
			while (!Recoursemsg[8]) SetTTFTexture(rend, sets.returnfont_O5(), &Recoursemsg[8], TTF_Basicmsg.res[9] + u8'/' + TTF_Basicmsg.res[10] + u8"(" + TTF_Basicmsg.res[11] + u8")");
		}
	}
}
void BASICMESSAGEBOX::PrintBasicmsg(SDL_Renderer* rend, HCountry& hcountry, string name) {
	if (Basicmsg.empty() || Humansmsg.empty() || Recoursemsg.empty())SetBasicmsg(rend, hcountry, name);
	else ChargeBasicmsg(rend, hcountry);
	int y = 5 + 3 * OSIZE;
	{
		Drawprint_Quick(rend, Basicmsg[0], 5, y);
		y += OSIZE / 5;
		Drawprint_Quick(rend, Basicmsg[1], 5, y);
		y += OSIZE / 5;
		Drawprint_Quick(rend, Basicmsg[2], 5, y);
		y += OSIZE / 5;
		Drawprint_Quick(rend, Basicmsg[3], 5, y);
		y += OSIZE / 5;
	}
	int yt = y;
	{
		Drawprint_Quick(rend, Humansmsg[0], 5, y);
		y += OSIZE / 5;
		Drawprint_Quick(rend, Humansmsg[1], 5, y);
		y += OSIZE / 5;
		Drawprint_Quick(rend, Humansmsg[2], 5, y);
		y += OSIZE / 5;
		Drawprint_Quick(rend, Humansmsg[3], 5, y);
		y += OSIZE / 5;
		Drawprint_Quick(rend, Humansmsg[4], 5, y);
		y += OSIZE / 5;
	}
	int width = 0;
	SDL_QueryTexture(Humansmsg[0], NULL, NULL, &width, NULL);
	int wt = 0;
	SDL_QueryTexture(Humansmsg[4], NULL, NULL, &wt, NULL);
	width = width > wt ? width : wt;
	width += OSIZE / 5;
	int widtht = 0;
	SDL_QueryTexture(Recoursemsg[1], NULL, NULL, &widtht, NULL);
	int dw = OSIZE / 20 + width + widtht;
	{
		Drawprint_Quick(rend, Recoursemsg[0], 5 + width, yt);
		yt += OSIZE / 5;

		Drawprint_Quick(rend, Recoursemsg[1], 5 + width, yt);
		Drawline(rend, OSIZE / 5, { dw,yt + OSIZE / 10,0 }, { 3 * OSIZE - 5,yt + OSIZE / 10 ,0 }, { 0,0,0,255 });
		if (hcountry.库存资源.食物 > 0 && ((3 * OSIZE - OSIZE / 20 - dw) * hcountry.库存资源.食物 / hcountry.资源库存上限.食物) > 0)Drawline(rend, OSIZE / 5, { dw,yt + OSIZE / 10,0 },
			{ dw + (3 * OSIZE - OSIZE / 20 - dw) * hcountry.库存资源.食物 / hcountry.资源库存上限.食物,yt + OSIZE / 10 ,0 }, { 255,255,255,255 });
		yt += OSIZE / 5;
		Drawprint_Quick(rend, Recoursemsg[2], dw, yt);
		yt += OSIZE / 5;

		Drawprint_Quick(rend, Recoursemsg[3], 5 + width, yt);
		Drawline(rend, OSIZE / 5, { dw, yt + OSIZE / 10,0 }, { 3 * OSIZE - 5,yt + OSIZE / 10 ,0 }, { 0,0,0,255 });
		if (hcountry.库存资源.木材 > 0 && ((3 * OSIZE - OSIZE / 20 - dw) * hcountry.库存资源.木材 / hcountry.资源库存上限.木材) > 0)Drawline(rend, OSIZE / 5, { dw,yt + OSIZE / 10,0 },
			{ dw + (3 * OSIZE - OSIZE / 20 - dw) * hcountry.库存资源.木材 / hcountry.资源库存上限.木材,yt + OSIZE / 10 ,0 }, { 255,255,255,255 });
		yt += OSIZE / 5;
		Drawprint_Quick(rend, Recoursemsg[4], dw, yt);
		yt += OSIZE / 5;

		Drawprint_Quick(rend, Recoursemsg[5], 5 + width, yt);
		Drawline(rend, OSIZE / 5, { dw,yt + OSIZE / 10,0 }, { 3 * OSIZE - 5,yt + OSIZE / 10 ,0 }, { 0,0,0,255 });
		if (hcountry.库存资源.石材 > 0 && ((3 * OSIZE - OSIZE / 20 - dw) * hcountry.库存资源.石材 / hcountry.资源库存上限.石材) > 0)Drawline(rend, OSIZE / 5, { dw,yt + OSIZE / 10,0 },
			{ dw + (3 * OSIZE - OSIZE / 20 - dw) * hcountry.库存资源.石材 / hcountry.资源库存上限.石材,yt + OSIZE / 10 ,0 }, { 255,255,255,255 });
		yt += OSIZE / 5;
		Drawprint_Quick(rend, Recoursemsg[6], dw, yt);
		yt += OSIZE / 5;

		Drawprint_Quick(rend, Recoursemsg[7], 5 + width, yt);
		Drawline(rend, OSIZE / 5, { dw,yt + OSIZE / 10,0 }, { 3 * OSIZE - 5,yt + OSIZE / 10 ,0 }, { 0,0,0,255 });
		if (hcountry.库存资源.贝壳 > 0 && ((3 * OSIZE - OSIZE / 20 - dw) * hcountry.库存资源.贝壳 / hcountry.资源库存上限.贝壳) > 0)Drawline(rend, OSIZE / 5, { dw,yt + OSIZE / 10,0 },
			{ dw + (3 * OSIZE - OSIZE / 20 - dw) * hcountry.库存资源.贝壳 / hcountry.资源库存上限.贝壳,yt + OSIZE / 10 ,0 }, { 255,255,255,255 });
		yt += OSIZE / 5;
		Drawprint_Quick(rend, Recoursemsg[8], dw, yt);
	}
}
void BASICMESSAGEBOX::DestroyBasicmsg() {
	for (int i = 0; i < Basicmsg.size(); ++i)SDL_DestroyTexture(Basicmsg[i]);
	Basicmsg.clear();
	for (int i = 0; i < Humansmsg.size(); ++i)SDL_DestroyTexture(Humansmsg[i]);
	Humansmsg.clear();
	for (int i = 0; i < Recoursemsg.size(); ++i)SDL_DestroyTexture(Recoursemsg[i]);
	Recoursemsg.clear();
}

void BASICMESSAGEBOX::SetUnitsmsg(SDL_Renderer* rend, HCountry& hcountry) {
	while (!UnitTitle) SetTTFTexture(rend, sets.returnfont_O5(), &UnitTitle, u8"建筑与单位:");

	{
		vector<string> strs = { u8"主城" + to_string(hcountry.总建筑.buildnum[0]),
			 u8"民房" + to_string(hcountry.总建筑.buildnum[1]),
			u8"农田" + to_string(hcountry.总建筑.buildnum[2]),
			u8"木匠坊" + to_string(hcountry.总建筑.buildnum[3]),
			u8"采石场" + to_string(hcountry.总建筑.buildnum[4]),
			u8"捕鱼坊" + to_string(hcountry.总建筑.buildnum[5]),
			u8"兵营" + to_string(hcountry.总建筑.buildnum[6]),
			u8"军械厂" + to_string(hcountry.总建筑.buildnum[7]),
			u8"哨塔" + to_string(hcountry.总建筑.buildnum[8]),
			u8"总数" + to_string(hcountry.总建筑.sum) };
		for (int i = 0; i < strs.size(); ++i) {
			if (strs[i].empty())continue;
			SDL_Texture* text = nullptr;
			while (!text) SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
			Buildings.emplace_back(text);
		}
		{
			TTF_Basicmsg.buildnum[0] = hcountry.总建筑.buildnum[0];
			TTF_Basicmsg.buildnum[1] = hcountry.总建筑.buildnum[1];
			TTF_Basicmsg.buildnum[2] = hcountry.总建筑.buildnum[2];
			TTF_Basicmsg.buildnum[3] = hcountry.总建筑.buildnum[3];
			TTF_Basicmsg.buildnum[4] = hcountry.总建筑.buildnum[4];
			TTF_Basicmsg.buildnum[5] = hcountry.总建筑.buildnum[5];
			TTF_Basicmsg.buildnum[6] = hcountry.总建筑.buildnum[6];
			TTF_Basicmsg.buildnum[7] = hcountry.总建筑.buildnum[7];
			TTF_Basicmsg.buildnum[8] = hcountry.总建筑.buildnum[8];
			TTF_Basicmsg.buildnum[9] = hcountry.总建筑.sum;
		}
	}

	{
		vector<string> strs = { u8"民兵" + to_string(hcountry.总单位.armynum[0]),
			u8"士兵" + to_string(hcountry.总单位.armynum[1]),
			u8"骑兵" + to_string(hcountry.总单位.armynum[2]),
			u8"弓兵" + to_string(hcountry.总单位.armynum[3]),
			u8"工程队" + to_string(hcountry.总单位.armynum[4]),
			u8"攻城椎" + to_string(hcountry.总单位.armynum[5]),
			u8"攻城投石车" + to_string(hcountry.总单位.armynum[6]),
			u8"平民" + to_string(hcountry.总单位.armynum[7]),
			u8"主城工程队" + to_string(hcountry.总单位.armynum[8]),
			u8"民房工程队" + to_string(hcountry.总单位.armynum[9]) };
		for (int i = 0; i < strs.size(); ++i) {
			if (strs[i].empty())continue;
			SDL_Texture* text = nullptr;
			while (!text) SetTTFTexture(rend, sets.returnfont_O5(), &text, strs[i]);
			Armys.emplace_back(text);
		}
		{
			TTF_Basicmsg.armynum[0] = hcountry.总单位.armynum[0];
			TTF_Basicmsg.armynum[1] = hcountry.总单位.armynum[1];
			TTF_Basicmsg.armynum[2] = hcountry.总单位.armynum[2];
			TTF_Basicmsg.armynum[3] = hcountry.总单位.armynum[3];
			TTF_Basicmsg.armynum[4] = hcountry.总单位.armynum[4];
			TTF_Basicmsg.armynum[5] = hcountry.总单位.armynum[5];
			TTF_Basicmsg.armynum[6] = hcountry.总单位.armynum[6];
			TTF_Basicmsg.armynum[7] = hcountry.总单位.armynum[7];
			TTF_Basicmsg.armynum[8] = hcountry.总单位.armynum[8];
			TTF_Basicmsg.armynum[9] = hcountry.总单位.armynum[9];
		}
	}
}
void BASICMESSAGEBOX::ChargeUnitsmsg(SDL_Renderer* rend, HCountry& hcountry) {
	for (int i = 0; i < 9; ++i) {
		if (TTF_Basicmsg.buildnum[i] != hcountry.总建筑.buildnum[i]) {
			TTF_Basicmsg.buildnum[i] = hcountry.总建筑.buildnum[i];
			SDL_DestroyTexture(Buildings[i]);
			Buildings[i] = nullptr;
			if (i == 0)SetTTFTexture(rend, sets.returnfont_O5(), &Buildings[i], u8"主城" + to_string(hcountry.总建筑.buildnum[i]));
			if (i == 1)SetTTFTexture(rend, sets.returnfont_O5(), &Buildings[i], u8"民房" + to_string(hcountry.总建筑.buildnum[i]));
			if (i == 2)SetTTFTexture(rend, sets.returnfont_O5(), &Buildings[i], u8"农田" + to_string(hcountry.总建筑.buildnum[i]));
			if (i == 3)SetTTFTexture(rend, sets.returnfont_O5(), &Buildings[i], u8"木匠坊" + to_string(hcountry.总建筑.buildnum[i]));
			if (i == 4)SetTTFTexture(rend, sets.returnfont_O5(), &Buildings[i], u8"采石场" + to_string(hcountry.总建筑.buildnum[i]));
			if (i == 5)SetTTFTexture(rend, sets.returnfont_O5(), &Buildings[i], u8"捕鱼坊" + to_string(hcountry.总建筑.buildnum[i]));
			if (i == 6)SetTTFTexture(rend, sets.returnfont_O5(), &Buildings[i], u8"兵营" + to_string(hcountry.总建筑.buildnum[i]));
			if (i == 7)SetTTFTexture(rend, sets.returnfont_O5(), &Buildings[i], u8"军械厂" + to_string(hcountry.总建筑.buildnum[i]));
			if (i == 8)SetTTFTexture(rend, sets.returnfont_O5(), &Buildings[i], u8"哨塔" + to_string(hcountry.总建筑.buildnum[i]));
		}
	}
	if (TTF_Basicmsg.buildnum[9] != hcountry.总建筑.sum) {
		TTF_Basicmsg.buildnum[9] = hcountry.总建筑.sum;
		SDL_DestroyTexture(Buildings[9]);
		Buildings[9] = nullptr;
		SetTTFTexture(rend, sets.returnfont_O5(), &Buildings[9], u8"总数" + to_string(hcountry.总建筑.sum));
	}
	for (int i = 0; i < 10; ++i) {
		if (TTF_Basicmsg.armynum[i] != hcountry.总单位.armynum[i]) {
			TTF_Basicmsg.armynum[i] = hcountry.总单位.armynum[i];
			SDL_DestroyTexture(Armys[i]);
			Armys[i] = nullptr;
			if (i == 0)SetTTFTexture(rend, sets.returnfont_O5(), &Armys[i], u8"民兵" + to_string(hcountry.总单位.armynum[i]));
			if (i == 1)SetTTFTexture(rend, sets.returnfont_O5(), &Armys[i], u8"士兵" + to_string(hcountry.总单位.armynum[i]));
			if (i == 2)SetTTFTexture(rend, sets.returnfont_O5(), &Armys[i], u8"骑兵" + to_string(hcountry.总单位.armynum[i]));
			if (i == 3)SetTTFTexture(rend, sets.returnfont_O5(), &Armys[i], u8"弓兵" + to_string(hcountry.总单位.armynum[i]));
			if (i == 4)SetTTFTexture(rend, sets.returnfont_O5(), &Armys[i], u8"工程队" + to_string(hcountry.总单位.armynum[i]));
			if (i == 5)SetTTFTexture(rend, sets.returnfont_O5(), &Armys[i], u8"攻城椎" + to_string(hcountry.总单位.armynum[i]));
			if (i == 6)SetTTFTexture(rend, sets.returnfont_O5(), &Armys[i], u8"攻城投石车" + to_string(hcountry.总单位.armynum[i]));
			if (i == 7)SetTTFTexture(rend, sets.returnfont_O5(), &Armys[i], u8"平民" + to_string(hcountry.总单位.armynum[i]));
			if (i == 8)SetTTFTexture(rend, sets.returnfont_O5(), &Armys[i], u8"主城工程队" + to_string(hcountry.总单位.armynum[i]));
			if (i == 9)SetTTFTexture(rend, sets.returnfont_O5(), &Armys[i], u8"民房工程队" + to_string(hcountry.总单位.armynum[i]));
		}
	}
}
void BASICMESSAGEBOX::PrintUnitsmsg(SDL_Renderer* rend, HCountry& hcountry, bool close) {
	if (close)return;
	if (!UnitTitle || Buildings.empty() || Armys.empty())SetUnitsmsg(rend, hcountry);
	else ChargeUnitsmsg(rend, hcountry);
	Drawprint_Quick(rend, UnitTitle, 5, 5 + 6 * OSIZE);
	for (int i = 0; i < Buildings.size(); ++i) Drawprint_Quick(rend, Buildings[i], 5, 5 + 6 * OSIZE + OSIZE / 5 * (i + 1));
	for (int i = 0; i < Armys.size(); ++i) Drawprint_Quick(rend, Armys[i], 5 + OSIZE * 3 / 2, 5 + 6 * OSIZE + OSIZE / 5 * (i + 1));
}
void BASICMESSAGEBOX::DestroyUnitsmsg() {
	SDL_DestroyTexture(UnitTitle);
	for (int i = 0; i < Buildings.size(); ++i)SDL_DestroyTexture(Buildings[i]);
	Buildings.clear();
	for (int i = 0; i < Armys.size(); ++i)SDL_DestroyTexture(Armys[i]);
	Armys.clear();
}



void PLAYERMESSAGE::createNewPlayer(vector<vector<MAP>>& m, SDL_Renderer* rend) {
	int x = m[0].size(), y = m.size();
	for (int i = 0; i < y; ++i) {
		vector<VRS>v1;
		vector<CSC>v2;
		vector<bool>v3;
		for (int j = 0; j < x; ++j) {
			VRS v;
			CSC c;
			bool b = false;
			v1.emplace_back(v);
			v2.emplace_back(c);
			v3.emplace_back(b);
		}
		建造范围.emplace_back(v2);
		可视范围.emplace_back(v1);
		分配区块.emplace_back(v3);
	}
	//设置0号编队
	unitFmt uf = { 0 ,{},false,"",0,{} };
	单位编队.emplace_back(uf);
	//设置人机发展模式（单民房群落）
	hcountry.mode = 1;
	setBuildingNum(diflevel);
	hcountry.主城坐标 = RandomBrithPlace(m);
}
void PLAYERMESSAGE::setBuildingNum(int diflevel) {
	if (diflevel == 1) {//简单
		int num = sets.returnMapmsg().MAPSIZEX * sets.returnMapmsg().MAPSIZEY / 2000 + 1;
		hcountry.总单位.maxarmynum[0] = num * 2 > 8 ? 8 : num * 2;
		hcountry.总单位.maxarmynum[1] = num;
		hcountry.总单位.maxarmynum[2] = num * 2;
		hcountry.总单位.maxarmynum[3] = num * 2;

		hcountry.总人口.劳作上限 = num * 10 > 30 ? 30 : num * 10;
		hcountry.总人口.humanmax = sets.returnMapmsg().MAPSIZEX * sets.returnMapmsg().MAPSIZEY / 10;
		if (hcountry.总人口.humanmax < 120)hcountry.总人口.humanmax = 120;
	}
	else if (diflevel == 2) {
		int num = sets.returnMapmsg().MAPSIZEX * sets.returnMapmsg().MAPSIZEY / 2000 + 1;
		hcountry.总单位.maxarmynum[0] = num * 2 > 8 ? 8 : num * 2;
		hcountry.总单位.maxarmynum[1] = num;
		hcountry.总单位.maxarmynum[2] = num * 2;
		hcountry.总单位.maxarmynum[3] = num * 2;

		hcountry.总人口.劳作上限 = num * 10 > 30 ? 30 : num * 10;
		hcountry.总人口.humanmax = sets.returnMapmsg().MAPSIZEX * sets.returnMapmsg().MAPSIZEY / 10;
		if (hcountry.总人口.humanmax < 120)hcountry.总人口.humanmax = 120;
	}
	else if (diflevel == 3) {
		int num = sets.returnMapmsg().MAPSIZEX * sets.returnMapmsg().MAPSIZEY / 2000 + 1;
		hcountry.总单位.maxarmynum[0] = num * 2 > 8 ? 8 : num * 2;
		hcountry.总单位.maxarmynum[1] = num;
		hcountry.总单位.maxarmynum[2] = num * 2;
		hcountry.总单位.maxarmynum[3] = num * 2;

		hcountry.总人口.劳作上限 = num * 10 > 30 ? 30 : num * 10;
		hcountry.总人口.humanmax = sets.returnMapmsg().MAPSIZEX * sets.returnMapmsg().MAPSIZEY / 10;
		if (hcountry.总人口.humanmax < 120)hcountry.总人口.humanmax = 120;
	}
}
RBP PLAYERMESSAGE::RandomBrithPlace(vector<vector<MAP>>& m) {
	RBP _new;
	vector<RBP> rbp;
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			if ((m[i][j].map_num == 1 || m[i][j].map_num == 2 || m[i][j].map_num == 5) && m[i][j].army_num == 0) {
				RBP r = { j,i,0 };
				rbp.emplace_back(r);
			}
		}
	}
	while (rbp.size()) {
		int num = rand() % rbp.size();
		_new = rbp[num];
		vector<RBP> rbps = {};
		{
			for (int i = _new.y - 1; i <= _new.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
				if (i < 0)i = 0;
				for (int j = _new.x - 1; j <= _new.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
					if (j < 0)j = 0;
					if (i == _new.y && j == _new.x)continue;
					if (m[i][j].map_num == 3 || m[i][j].map_num == 5 || m[i][j].map_num == 6 || m[i][j].map_num == 0)continue;
					RBP r = { j,i,0 };
					rbps.emplace_back(r);
				}
			}
			if (rbps.size() < 2) {
				_new = {};
				rbp.erase(rbp.begin() + num);
				continue;
			}
		}
		{
			bool is = false;
			for (int i = _new.y - 6; i <= _new.y + 6 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
				if (i < 0)i = 0;
				for (int j = _new.x - 6; j <= _new.x + 6 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
					if (j < 0)j = 0;
					if (i == _new.y && j == _new.x)continue;
					if (m[i][j].fri != 0) {
						is = true;
						break;
					}
				}
				if (is)break;
			}
			if (is) {
				_new = {};
				rbp.erase(rbp.begin() + num);
				continue;
			}
		}
		rbp.clear();
		rbp.emplace_back(_new);
		for (int i = 0; i < 2; ++i) {
			int n = rand() % rbps.size();
			RBP r = rbps[n];
			rbps.erase(rbps.begin() + n);
			rbp.emplace_back(r);
		}
		break;
	}
	if (_new.num == -1)return {};
	for (RBP _rbp : rbp) {
		Army a;
		a = 单位集[7];
		a.坐标 = _rbp;
		unitContainer.emplace_back(make_shared<平民>(a, 0, playerID));
		m[_rbp.y][_rbp.x].armyvalue++;
		m[_rbp.y][_rbp.x].fri = playerID;
		m[_rbp.y][_rbp.x].army_num = 8;
		hcountry.总人口.空闲++;
		hcountry.总人口.上限++;
		hcountry.总人口.总数++;
		hcountry.总单位.armynum[7]++;
		sets.setGameStatic_get_civilian(playerID - 1, 1);
	}
	joinstate = {};
	//hcountry.主城坐标 = _new;
	return _new;
}
void PLAYERMESSAGE::InGame(vector<vector<MAP>>& m, RBP rbp) {
	vector<RBP>rbps;
	for (int i = rbp.y - 1; i <= rbp.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
		if (i < 0)continue;
		for (int j = rbp.x - 1; j <= rbp.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
			if (j < 0)continue;
			if (m[i][j].map_num == 1 || m[i][j].map_num == 2 || m[i][j].map_num == 5) {
				RBP rbpt = { j,i,0 };
				rbps.emplace_back(rbpt);
			}
		}
	}
	while (rbps.size() > 2) rbps.erase(rbps.begin() + rand() % rbps.size());
	rbps.emplace_back(rbp);
	for (RBP _rbp : rbps) {
		Army a;
		a = 单位集[7];
		a.坐标 = _rbp;
		unitContainer.emplace_back(make_shared<平民>(a, 0, playerID));
		m[_rbp.y][_rbp.x].fri = playerID;
		m[_rbp.y][_rbp.x].army_num = 8;
		hcountry.总人口.空闲++;
		hcountry.总人口.上限++;
		hcountry.总人口.总数++;
		hcountry.总单位.armynum[7]++;
		sets.setGameStatic_get_civilian(playerID - 1, 1);
	}
	hcountry.主城坐标 = rbp;
}

void PLAYERMESSAGE::SetLookingMap(vector<vector<MAP>>& m) {
	for (int i = 0; i < 可视范围.size(); ++i) {
		for (int j = 0; j < 可视范围[i].size(); ++j) {
			MAPLOCK_GUARD;
			if (可视范围[i][j].vised) m[i][j].vised = 可视范围[i][j].vised;
			if (可视范围[i][j].visit) m[i][j].visit = 可视范围[i][j].visit;
		}
	}
}
void PLAYERMESSAGE::SetBuildingMap(vector<vector<MAP>>& m) {
	for (int i = 0; i < 建造范围.size(); ++i) {
		for (int j = 0; j < 建造范围[i].size(); ++j) {
			MAPLOCK_GUARD;
			if (建造范围[i][j].humanhouse) m[i][j].restriOfb2 = 建造范围[i][j].humanhouse;
			if (建造范围[i][j].otherbuild) m[i][j].restriOfbother = 建造范围[i][j].otherbuild;
		}
	}
}

void PLAYERMESSAGE::play(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers, vector<shared_ptr<PLAYERMESSAGE>>& players, SDL_Renderer* rend, int& ID) {}
//刷新数据
void PLAYERMESSAGE::FlashMags(vector<vector<MAP>>& m, int num) {
	if (num == 0) {
		//刷新地图内可建造建筑范围和视野
		{
			for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
				for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
					建造范围[i][j].humanhouse = false;
					建造范围[i][j].otherbuild = false;
					可视范围[i][j].visit = false;
				}
			}
			for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
				for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
					MAPLOCK_GUARD;
					if ((m[i][j].build_num != 0) && m[i][j].fri == playerID) {
						for (int k = i - 2; k <= i + 2 && k < sets.returnMapmsg().MAPSIZEY; ++k) {
							if (k < 0)continue;
							for (int l = j - 2; l <= j + 2 && l < sets.returnMapmsg().MAPSIZEX; ++l) {
								if (l < 0)continue;
								if (m[i][j].build_num <= 2) {
									建造范围[k][l].humanhouse = true;
									建造范围[k][l].otherbuild = true;
								}
								else 建造范围[k][l].humanhouse = true;
								if ((abs(k - i) > 1 || abs(l - j) > 1) && m[i][j].build_num < 9)continue;
								else 可视范围[k][l].visit = true;
							}
						}
					}
					if ((m[i][j].army_num != 0) && m[i][j].fri == playerID) {
						for (int k = i - 2; k <= i + 2 && k < sets.returnMapmsg().MAPSIZEY; ++k) {
							if (k < 0)continue;
							for (int l = j - 2; l <= j + 2 && l < sets.returnMapmsg().MAPSIZEX; ++l) {
								if (l < 0)continue;
								if (m[i][j].build_num == 8) {
									建造范围[i][j].humanhouse = true;
									建造范围[i][j].otherbuild = true;
								}
								if ((abs(k - i) > 1 || abs(l - j) > 1) && m[i][j].army_num != 4)continue;
								else 可视范围[k][l].visit = true;
							}
						}
					}
				}
			}
		}
		//建筑数统计
		hcountry.总建筑.sum = 0;
		for (int i = 0; i < 9; ++i)hcountry.总建筑.sum += hcountry.总建筑.buildnum[i];
		//追加民房间官道数量
		{
			for (int i = 公道.size(); i < 住房坐标.size(); ++i) {
				vector<bool>b(住房坐标.size(), false);
				公道.emplace_back(b);
			}
			for (int i = 0; i < 公道.size(); ++i) {
				for (int j = 公道[i].size(); j < 住房坐标.size() - 1; ++j) {
					bool b = false;
					公道[i].emplace_back(b);
				}
			}
		}
		//住房坐标数据统计
		for (int i = 0; i < 住房坐标.size(); ++i) {
			int b = 0, mb = 0;
			for (int j = 0; j < 住房坐标[i].msg.area.size(); ++j) {
				MAPLOCK_GUARD;
				if (m[住房坐标[i].msg.area[j].y][住房坐标[i].msg.area[j].x].build_num != 0 && m[住房坐标[i].msg.area[j].y][住房坐标[i].msg.area[j].x].fri == playerID)
					b++;
				if ((m[住房坐标[i].msg.area[j].y][住房坐标[i].msg.area[j].x].build_num == 7 || m[住房坐标[i].msg.area[j].y][住房坐标[i].msg.area[j].x].build_num == 8 ||
					m[住房坐标[i].msg.area[j].y][住房坐标[i].msg.area[j].x].build_num == 9) && m[住房坐标[i].msg.area[j].y][住房坐标[i].msg.area[j].x].fri == playerID)
					mb++;
			}
			住房坐标[i].msg.build = b;
		}
	}
}
void PLAYERMESSAGE::refreshHousenum(vector<vector<MAP>>& m) {
	for (int i = 住房坐标.size() - 1; i >= 0; --i) {
		MAPLOCK_UNIQUE;
		if (m[住房坐标[i].msg.house.y][住房坐标[i].msg.house.x].build_num != 1 || m[住房坐标[i].msg.house.y][住房坐标[i].msg.house.x].build_num != 2 || m[住房坐标[i].msg.house.y][住房坐标[i].msg.house.x].fri != playerID) {
			MAPUNLOCK;
			住房坐标.erase(住房坐标.begin() + i);
			continue;
		}
		else MAPUNLOCK;
		for (int j = 0; j < 住房坐标[i].msg.area.size(); ++j) {
			RBP rbp = 住房坐标[i].msg.area[j];
			MAPLOCK_GUARD;
			if ((m[rbp.y][rbp.x].build_num != 0 || m[rbp.y][rbp.x].buildingmsg.downOfbuild) && m[rbp.y][rbp.x].fri == playerID) {
				住房坐标[i].msg.build++;
			}
		}
	}
}
//模式1单位信息读取结束后将平民分配民房
void PLAYERMESSAGE::SetHouse() {
	int unitvalue = unitContainer.size();
	vector<int>housemasks = {};
	vector<int>civilianmasks = {};
	for (int i = 0; i < unitvalue; ++i) {
		if (unitContainer[i]->Test_kind() == 2 && (unitContainer[i]->Test_mask() == 1 || unitContainer[i]->Test_mask() == 2))housemasks.emplace_back(i);
		else if (unitContainer[i]->Test_kind() == 1 && unitContainer[i]->Test_mask() == 8)civilianmasks.emplace_back(i);
	}
	while (!housemasks.empty() && !civilianmasks.empty()) {
		for (int i = civilianmasks.size() - 1; i >= 0; --i) {
			if (abs(unitContainer[housemasks[0]]->return_unit().人力) < abs(unitContainer[housemasks[0]]->return_unit().上限人力)) {
				if (unitContainer[housemasks[0]]->Test_mask() == 1) {
					auto ping = dynamic_cast<主城*>(unitContainer[housemasks[0]].get());
					if (ping)ping->setNameList(unitContainer[civilianmasks[i]]->return_unit().name);
				}
				else {
					auto ping = dynamic_cast<民房*>(unitContainer[housemasks[0]].get());
					if (ping)ping->setNameList(unitContainer[civilianmasks[i]]->return_unit().name);
				}
				unitContainer[civilianmasks[i]]->SetHouseMsg(unitContainer[housemasks[0]]->return_unit().name, unitContainer[housemasks[0]]->return_unit().坐标);
			}
			else break;
			civilianmasks.erase(civilianmasks.begin() + i);
		}
		if (!housemasks.empty() && abs(unitContainer[housemasks[0]]->return_unit().人力) == abs(unitContainer[housemasks[0]]->return_unit().上限人力))housemasks.erase(housemasks.begin());
	}
	if (!housemasks.empty()) { for (int i = 0; i < housemasks.size(); ++i) unitContainer[housemasks[i]]->CreateCivilian(hcountry, unitContainer); }
}

void PLAYERMESSAGE::FlashResurgence() {
	std::lock_guard<std::mutex>lock(Lock); 
	for (int i = 0; i < hcountry.deadmans.size(); ++i)hcountry.deadmans[i].cnt++;
}
void PLAYERMESSAGE::ResurgenceCivilian() {
	int num = 3;
	while (num) {
		bool br = false;
		for (int i = 0; i < hcountry.deadmans.size(); ++i) {
			if (hcountry.deadmans[i].cnt >= 3) {
				std::lock_guard<std::mutex>lock(Lock);
				for (int j = 0; j < unitContainer.size(); ++j) {
					if (unitContainer[j]->Test_kind() == 2 && unitContainer[j]->Test_name(hcountry.deadmans[i].home)) {
						Army a = 单位集[7];
						a.坐标 = unitContainer[j]->return_unit().坐标;
						if (playerID == sets.returnSelfmask())sets.chatbar.PushChar("有新平民入住了", 1, 0, unitContainer[j]->return_unit().坐标);
						unitContainer.emplace_back(make_shared<平民>(a, 0, hcountry.deadmans[i].name, hcountry.deadmans[i].home, playerID));
						hcountry.总单位.armynum[7]++;
						hcountry.总人口.上限++;
						hcountry.总人口.总数++;
						hcountry.总人口.空闲++;
						sets.setGameStatic_get_civilian(playerID - 1, 1);
						br = true;
						unitContainer[j]->changeman(-1);
						break;
					}
				}
				if (!br) {
					for (int j = 0; j < unitContainer.size(); ++j) {
						if (unitContainer[j]->Test_kind() == 1) {
							if (unitContainer[j]->Test_mask() == 9) {
								auto ping = dynamic_cast<主城工程队*>(unitContainer[j].get());
								if (ping) {
									if (ping->returnNAME() == hcountry.deadmans[i].home) {
										ping->PushCivilianToRanlist(hcountry.deadmans[i].name);
										if (playerID == sets.returnSelfmask())sets.chatbar.PushChar("有新平民加入了工程队", 1, 0, unitContainer[j]->return_unit().坐标);
										hcountry.总单位.armynum[7]++;
										break;
									}
								}
							}
							else if (unitContainer[j]->Test_mask() == 10) {
								auto ping = dynamic_cast<民房工程队*>(unitContainer[j].get());
								if (ping) {
									if (ping->returnNAME() == hcountry.deadmans[i].home) {
										ping->PushCivilianToRanlist(hcountry.deadmans[i].name);
										if (playerID == sets.returnSelfmask())sets.chatbar.PushChar("有新平民加入了工程队", 1, 0, unitContainer[j]->return_unit().坐标);
										hcountry.总单位.armynum[7]++;
										break;
									}
								}
							}
						}
					}
					hcountry.deadmans.erase(hcountry.deadmans.begin() + i);
					break;
				}
			}
			if (br) {
				hcountry.deadmans.erase(hcountry.deadmans.begin() + i);
				break;
			}
		}
		num--;
	}
}
void PLAYERMESSAGE::ArmyDismiss(string name) {
	for (int i = 0; i < unitContainer.size(); ++i) {
		if (unitContainer[i]->Test_kind() == 1 && unitContainer[i]->Test_name(name)) {
			for (int j = hcountry.trainedman.size() - 1; j >= 0; --j) {
				bool br = false;
				if (unitContainer[i]->Test_name(hcountry.trainedman[j].unit)) {
					for (int k = 0; k < unitContainer.size(); ++k) {
						if (unitContainer[k]->Test_kind() == 2 && unitContainer[k]->Test_name(hcountry.trainedman[j].home)) {
							Army a = 单位集[7];
							a.坐标 = unitContainer[k]->return_unit().坐标;
							unitContainer.emplace_back(make_shared<平民>(a, 0, hcountry.trainedman[j].name, hcountry.trainedman[j].home, playerID));
							if (playerID == sets.returnSelfmask())sets.chatbar.PushChar("平民退役回家了", 1, 0, unitContainer[k]->return_unit().坐标);
							hcountry.总单位.armynum[7]++;
							hcountry.总人口.上限++;
							hcountry.总人口.总数++;
							hcountry.总人口.空闲++;
							sets.setGameStatic_get_civilian(playerID - 1, 1);
							br = true;
							unitContainer[k]->changeman(-1);
							break;
						}
					}
				}
				if (br) hcountry.trainedman.erase(hcountry.trainedman.begin() + j);
				else {
					for (int k = 0; k < unitContainer.size(); ++k) {
						if (unitContainer[k]->Test_kind() == 1) {
							if (unitContainer[k]->Test_mask() == 9) {
								auto ping = dynamic_cast<主城工程队*>(unitContainer[k].get());
								if (ping) {
									if (ping->returnNAME() == hcountry.trainedman[j].home) {
										ping->PushCivilianToRanlist(hcountry.trainedman[j].name);
										if (playerID == sets.returnSelfmask())sets.chatbar.PushChar("平民退役，加入了工程队", 1, 0, unitContainer[k]->return_unit().坐标);
										break;
									}
								}
							}
							else if (unitContainer[k]->Test_mask() == 10) {
								auto ping = dynamic_cast<民房工程队*>(unitContainer[k].get());
								if (ping) {
									if (ping->returnNAME() == hcountry.trainedman[j].home) {
										ping->PushCivilianToRanlist(hcountry.trainedman[j].name);
										if (playerID == sets.returnSelfmask())sets.chatbar.PushChar("平民退役，加入了工程队", 1, 0, unitContainer[k]->return_unit().坐标);
										break;
									}
								}
							}
						}
					}
					hcountry.trainedman.erase(hcountry.trainedman.begin() + j);
				}
			}
		}
	}
}
void PLAYERMESSAGE::ArmyDeadToResurgence(string name) {//这个函数作用为将死亡的训练兵种的trainedman信息转为deadman
	for (int i = hcountry.trainedman.size() - 1; i >= 0; --i) {
		if (name == hcountry.trainedman[i].unit) {
			DeadManMsg dmm;
			dmm.cnt = 0;
			dmm.home = hcountry.trainedman[i].home;
			dmm.name = hcountry.trainedman[i].name;
			hcountry.deadmans.emplace_back(dmm);
			hcountry.trainedman.erase(hcountry.trainedman.begin() + i);
		}
	}
}
void PLAYERMESSAGE::DelUnit(vector<vector<MAP>>& m) {
	std::lock_guard<std::mutex>lock(Lock);
	if (sets.returnGamemsg().mode == 2 && playerKIND == "人机") {
		for (int i = unitContainer.size() - 1; i >= 0; --i) {
			if (unitContainer[i]->FindStation("删除")) {
				if (unitContainer[i]->return_unit().类功能.kind == "单位") {
					hcountry.总单位.armynum[unitContainer[i]->return_unit().unit_num - 1]--;
					bool b = false;
					for (auto& u : unitContainer) {
						if (equalRBP(u->return_unit().坐标, unitContainer[i]->return_unit().坐标) && u->return_unit().name != unitContainer[i]->return_unit().name) {
							b = true;
							break;
						}
					}
					unitContainer[i]->ClearMapMsg(m, 可视范围, hcountry, unitContainer);
					unitContainer[i]->DestroyMsgRes();
					unitContainer.erase(unitContainer.begin() + i);
					continue;
				}
			}
		}
		return;
	}
	vector<string> names = {};
	for (int i = unitContainer.size() - 1; i >= 0; --i) {//现在设计可能还不太合理，等做差不多了好好检查一下隐患
		if (i >= unitContainer.size())continue;
		if (unitContainer[i]->return_unit().血量 <= 0 && !unitContainer[i]->FindStation("删除")) {
			unitContainer[i]->ClearAction(m, 可视范围, hcountry, unitContainer);
			unitContainer[i]->AddStation("删除");
		}
		MAPLOCK_UNIQUE;
		if (unitContainer[i]->Test_kind() == 1 && (unitContainer[i]->FindStation("休息") || unitContainer[i]->FindStation("训练") ||
			unitContainer[i]->FindStation("工作") || unitContainer[i]->FindStation("驻扎")) &&
			m[unitContainer[i]->return_unit().坐标.y][unitContainer[i]->return_unit().坐标.x].build_num == 0) {
			MAPUNLOCK;
			unitContainer[i]->ClearAction(m, 可视范围, hcountry, unitContainer);
			unitContainer[i]->AddStation("删除");
		}
		else MAPUNLOCK;
		if (unitContainer[i]->FindStation("删除")) {
			if (unitContainer[i]->return_unit().类功能.kind == "建筑") {
				hcountry.总建筑.buildnum[unitContainer[i]->return_unit().unit_num - 1]--;
				hcountry.总建筑.sum--;
				for (int n = unitContainer.size() - 1; n >= 0; --n) {
					if (unitContainer[n]->Test_rbp(unitContainer[i]->return_unit().坐标) && !unitContainer[n]->Test_name(unitContainer[i]->return_unit().name) &&
						unitContainer[n]->Test_kind() == 1 && (unitContainer[n]->FindStation("休息") ||
							unitContainer[n]->FindStation("训练") || unitContainer[n]->FindStation("工作") || unitContainer[n]->FindStation("驻扎"))) {
						names.emplace_back(unitContainer[n]->return_unit().name);
					}
				}
				sets.setGameStatic_losebuild(playerID - 1, 1);
				if (unitContainer[i]->Test_mask() == 1) {
					hcountry.资源库存上限.食物 -= (unitContainer[i]->return_unit().等级 - 1) * 10;
					if (hcountry.库存资源.食物 > hcountry.资源库存上限.食物)hcountry.库存资源.食物 = hcountry.资源库存上限.食物;
					hcountry.资源库存上限.木材 -= (unitContainer[i]->return_unit().等级 - 1) * 10;
					if (hcountry.库存资源.木材 > hcountry.资源库存上限.木材)hcountry.库存资源.木材 = hcountry.资源库存上限.木材;
					hcountry.资源库存上限.石材 -= (unitContainer[i]->return_unit().等级 - 1) * 10;
					if (hcountry.库存资源.石材 > hcountry.资源库存上限.石材)hcountry.库存资源.石材 = hcountry.资源库存上限.石材;
					hcountry.资源库存上限.贝壳 -= (unitContainer[i]->return_unit().等级 - 1) * 10;
					if (hcountry.库存资源.贝壳 > hcountry.资源库存上限.贝壳)hcountry.库存资源.贝壳 = hcountry.资源库存上限.贝壳;
				}
				else if (unitContainer[i]->Test_mask() == 2) {
					hcountry.资源库存上限.食物 -= 20 + (unitContainer[i]->return_unit().等级 - 1) * 5;
					if (hcountry.库存资源.食物 > hcountry.资源库存上限.食物)hcountry.库存资源.食物 = hcountry.资源库存上限.食物;
					hcountry.资源库存上限.木材 -= 20 + (unitContainer[i]->return_unit().等级 - 1) * 5;
					if (hcountry.库存资源.木材 > hcountry.资源库存上限.木材)hcountry.库存资源.木材 = hcountry.资源库存上限.木材;
					hcountry.资源库存上限.石材 -= 20 + (unitContainer[i]->return_unit().等级 - 1) * 5;
					if (hcountry.库存资源.石材 > hcountry.资源库存上限.石材)hcountry.库存资源.石材 = hcountry.资源库存上限.石材;
					hcountry.资源库存上限.贝壳 -= 20 + (unitContainer[i]->return_unit().等级 - 1) * 5;
					if (hcountry.库存资源.贝壳 > hcountry.资源库存上限.贝壳)hcountry.库存资源.贝壳 = hcountry.资源库存上限.贝壳;
				}
				else if (unitContainer[i]->Test_mask() == 3) {
					hcountry.资源库存上限.食物 -= 20;
					if (hcountry.库存资源.食物 > hcountry.资源库存上限.食物)hcountry.库存资源.食物 = hcountry.资源库存上限.食物;
				}
				else if (unitContainer[i]->Test_mask() == 4) {
					hcountry.资源库存上限.木材 -= 20;
					if (hcountry.库存资源.木材 > hcountry.资源库存上限.木材)hcountry.库存资源.木材 = hcountry.资源库存上限.木材;
				}
				else if (unitContainer[i]->Test_mask() == 5) {
					hcountry.资源库存上限.石材 -= 20;
					if (hcountry.库存资源.石材 > hcountry.资源库存上限.石材)hcountry.库存资源.石材 = hcountry.资源库存上限.石材;
				}
				else if (unitContainer[i]->Test_mask() == 6) {
					hcountry.资源库存上限.食物 -= 10;
					if (hcountry.库存资源.食物 > hcountry.资源库存上限.食物)hcountry.库存资源.食物 = hcountry.资源库存上限.食物;
					hcountry.资源库存上限.贝壳 -= 10;
					if (hcountry.库存资源.贝壳 > hcountry.资源库存上限.贝壳)hcountry.库存资源.贝壳 = hcountry.资源库存上限.贝壳;
				}
				if (playerID == sets.returnSelfmask())sets.chatbar.PushChar(u8"建筑拆毁:" + 建筑集[unitContainer[i]->return_unit().unit_num - 1].name, 1, 0, unitContainer[i]->return_unit().坐标);
				unitContainer[i]->ClearMapMsg(m, 可视范围, hcountry, unitContainer);
				unitContainer[i]->DestroyMsgRes();
				if (unitContainer[i]->Test_mask() == 1) {
					hcountry.主城坐标 = {};
					hcountry.主城等级 = 0;
					hcountry.建造点数 = 0;
				}
				unitContainer.erase(unitContainer.begin() + i);
				continue;
			}
			else if (unitContainer[i]->return_unit().类功能.kind == "单位") {
				hcountry.总单位.armynum[unitContainer[i]->return_unit().unit_num - 1]--;
				if (unitContainer[i]->Test_mask() != 8) {
					if (unitContainer[i]->Test_mask() < 8) ArmyDeadToResurgence(unitContainer[i]->return_unit().name);
					sets.setGameStatic_deadunit(playerID - 1, 1);
				}
				if (unitContainer[i]->Test_mask() == 8) {
					sets.setGameStatic_dead_civilian(playerID - 1, 1);
					hcountry.总人口.上限--;
					hcountry.总人口.总数--;
					bool is = false;
					for (int j = 0; j < unitContainer.size(); ++j) {
						if (unitContainer[j]->Test_name(unitContainer[i]->returnHI())) {
							DeadManMsg dmm;
							dmm.cnt = 0;
							dmm.home = unitContainer[j]->return_unit().name;
							dmm.name = unitContainer[i]->return_unit().name;
							hcountry.deadmans.emplace_back(dmm);
							is = true;
							unitContainer[j]->changeman(-1);
							break;
						}
					}
					if (!is) {
						for (int j = 0; j < unitContainer.size(); ++j) {
							if (unitContainer[j]->Test_kind() == 1) {
								if (unitContainer[j]->Test_mask() == 9) {
									auto ping = dynamic_cast<主城工程队*>(unitContainer[j].get());
									if (ping) {
										if (ping->returnNAME() == unitContainer[i]->returnHI()) {
											ping->PushCivilianToRanlist(unitContainer[i]->return_unit().name);
											break;
										}
									}
								}
								else if (unitContainer[j]->Test_mask() == 10) {
									auto ping = dynamic_cast<民房工程队*>(unitContainer[j].get());
									if (ping) {
										if (ping->returnNAME() == unitContainer[i]->returnHI()) {
											ping->PushCivilianToRanlist(unitContainer[i]->return_unit().name);
											break;
										}
									}
								}
							}
						}
					}
				}
				if (playerID == sets.returnSelfmask())sets.chatbar.PushChar(u8"单位死亡:" + 单位集[unitContainer[i]->return_unit().unit_num - 1].name, 1, 0, unitContainer[i]->return_unit().坐标);
				unitContainer[i]->ClearMapMsg(m, 可视范围, hcountry, unitContainer);
				unitContainer[i]->DestroyMsgRes();
				if (playerKIND == "人机" && unitContainer[i]->Test_mask() < 8) {
					for (unitFmt& uf : 单位编队) {
						bool br = false;
						for (int n = 0; n < uf.armymsg.size(); ++n) {
							if (unitContainer[i]->Test_name(uf.armymsg[n].name)) {
								uf.armymsg.erase(uf.armymsg.begin() + n);
								br = true;
								break;
							}
						}
						if (br)break;
					}
				}
				unitContainer.erase(unitContainer.begin() + i);
				continue;
			}
		}
		if (unitContainer[i]->FindStation("离开")) {
			auto ping = dynamic_cast<MOVE*>(unitContainer[i].get());
			if (ping != nullptr)if (equalRBP(ping->returnEND(), ping->return_unit().坐标)) {
				bool is = false;
				for (int j = 0; j < unitContainer.size(); ++j) {
					if (unitContainer[j]->Test_name(unitContainer[i]->returnHI())) {
						DeadManMsg dmm;
						dmm.cnt = 0;
						dmm.home = unitContainer[j]->return_unit().name;
						dmm.name = unitContainer[i]->return_unit().name;
						hcountry.deadmans.emplace_back(dmm);
						is = true;
						break;
					}
				}
				if (!is) {
					for (int j = 0; j < unitContainer.size(); ++j) {
						if (unitContainer[j]->Test_kind() == 1) {
							if (unitContainer[j]->Test_mask() == 9) {
								auto ping = dynamic_cast<主城工程队*>(unitContainer[j].get());
								if (ping) {
									if (ping->returnNAME() == unitContainer[i]->returnHI()) {
										ping->PushCivilianToRanlist(unitContainer[i]->return_unit().name);
										break;
									}
								}
							}
							else if (unitContainer[j]->Test_mask() == 10) {
								auto ping = dynamic_cast<民房工程队*>(unitContainer[j].get());
								if (ping) {
									if (ping->returnNAME() == unitContainer[i]->returnHI()) {
										ping->PushCivilianToRanlist(unitContainer[i]->return_unit().name);
										break;
									}
								}
							}
						}
					}
				}
				sets.setGameStatic_dead_civilian(playerID - 1, 1);
				if (playerID == sets.returnSelfmask())sets.chatbar.PushChar(u8"有平民离开了", 1, 0, unitContainer[i]->return_unit().坐标);
				unitContainer[i]->ClearMapMsg(m, 可视范围, hcountry, unitContainer);
				unitContainer[i]->DestroyMsgRes();
				unitContainer.erase(unitContainer.begin() + i);
				hcountry.总人口.上限--;
				hcountry.总人口.总数--;
			}
			continue;
		}
		if (unitContainer[i]->FindStation("遣散")) {
			ArmyDismiss(unitContainer[i]->return_unit().name);
			hcountry.总单位.armynum[unitContainer[i]->return_unit().unit_num - 1]--;
			sets.setGameStatic_deadunit(playerID - 1, 1);
			if (playerID == sets.returnSelfmask())sets.chatbar.PushChar(u8"单位遣散:" + 单位集[unitContainer[i]->return_unit().unit_num - 1].name, 1, 0, unitContainer[i]->return_unit().坐标);
			unitContainer[i]->ClearMapMsg(m, 可视范围, hcountry, unitContainer);
			unitContainer[i]->DestroyMsgRes();
			if (playerKIND == "人机" && unitContainer[i]->Test_mask() < 8) {
				for (unitFmt& uf : 单位编队) {
					bool br = false;
					for (int n = 0; n < uf.armymsg.size(); ++n) {
						if (unitContainer[i]->Test_name(uf.armymsg[n].name)) {
							uf.armymsg.erase(uf.armymsg.begin() + n);
							br = true;
							break;
						}
					}
					if (br)break;
				}
			}
			unitContainer.erase(unitContainer.begin() + i);
			continue;
		}
	}
	if (!names.empty()) {
		for (string& name : names) {
			for (int n = unitContainer.size() - 1; n >= 0; --n) {
				if (unitContainer[n]->Test_name(name) && unitContainer[n]->Test_kind() == 1 && (unitContainer[n]->FindStation("休息") ||
					unitContainer[n]->FindStation("训练") || unitContainer[n]->FindStation("工作") || unitContainer[n]->FindStation("驻扎"))) {
					hcountry.总单位.armynum[unitContainer[n]->return_unit().unit_num - 1]--;
					if (unitContainer[n]->Test_mask() != 8 && unitContainer[n]->FindStation("驻扎")) {
						if (unitContainer[n]->Test_mask() < 8)ArmyDeadToResurgence(unitContainer[n]->return_unit().name);
						sets.setGameStatic_deadunit(playerID - 1, 1);
					}
					if (unitContainer[n]->Test_mask() == 8) {
						sets.setGameStatic_dead_civilian(playerID - 1, 1);
						hcountry.总人口.上限--;
						hcountry.总人口.总数--;
						if (!unitContainer[n]->FindStation("休息")) {
							bool is = false;
							for (int j = 0; j < unitContainer.size(); ++j) {
								if (unitContainer[j]->Test_name(unitContainer[n]->returnHI())) {
									DeadManMsg dmm;
									dmm.cnt = 0;
									dmm.home = unitContainer[j]->return_unit().name;
									dmm.name = unitContainer[n]->return_unit().name;
									hcountry.deadmans.emplace_back(dmm);
									is = true;
								}
							}
							if (!is) {
								for (int j = 0; j < unitContainer.size(); ++j) {
									if (unitContainer[j]->Test_kind() == 1) {
										if (unitContainer[j]->Test_mask() == 9) {
											auto ping = dynamic_cast<主城工程队*>(unitContainer[j].get());
											if (ping) {
												if (ping->returnNAME() == unitContainer[n]->returnHI()) {
													ping->PushCivilianToRanlist(unitContainer[n]->return_unit().name);
													hcountry.总单位.armynum[7]++;
												}
											}
										}
										else if (unitContainer[j]->Test_mask() == 10) {
											auto ping = dynamic_cast<民房工程队*>(unitContainer[j].get());
											if (ping) {
												if (ping->returnNAME() == unitContainer[n]->returnHI()) {
													ping->PushCivilianToRanlist(unitContainer[n]->return_unit().name);
													hcountry.总单位.armynum[7]++;
												}
											}
										}
									}
								}
							}
						}
					}
					if (playerID == sets.returnSelfmask())sets.chatbar.PushChar(u8"单位死亡:" + 单位集[unitContainer[n]->return_unit().unit_num - 1].name, 1, 0, unitContainer[n]->return_unit().坐标);
					unitContainer[n]->DestroyMsgRes();
					if (playerKIND == "人机" && unitContainer[n]->Test_mask() < 8) {
						for (unitFmt& uf : 单位编队) {
							bool br = false;
							for (int m = 0; m < uf.armymsg.size(); ++m) {
								if (unitContainer[n]->Test_name(uf.armymsg[m].name)) {
									uf.armymsg.erase(uf.armymsg.begin() + m);
									br = true;
									break;
								}
							}
							if (br)break;
						}
					}
					unitContainer.erase(unitContainer.begin() + n);
					break;
				}
			}
		}
	}
}

RBP PLAYERMESSAGE::GetTrueRBP(vector<vector<MAP>>& m) {
	RBP rbp = {};
	while (1) {
		rbp.x = rand() % sets.returnMapmsg().MAPSIZEX;
		rbp.y = rand() % sets.returnMapmsg().MAPSIZEY;
		MAPLOCK_GUARD;
		if (m[rbp.y][rbp.x].map_num != 6 && m[rbp.y][rbp.x].army_num == 0 && m[rbp.y][rbp.x].build_num == 0) {
			rbp.num = 0;
			break;
		}
	}
	return rbp;
}
void PLAYERMESSAGE::AddUnitsInBegin(vector<vector<MAP>>& m) {
	for (int i = 1; i <= 10; ++i) {
		Army a = 单位集[i - 1];
		if (a.血量 == 0)a.血量 = 40;
		a.坐标 = GetTrueRBP(m);
		a.坐标.num = 0;
		MAPLOCK_UNIQUE;
		m[a.坐标.y][a.坐标.x].armyvalue++;
		MAPUNLOCK;
		hcountry.总单位.armynum[i - 1]++;
		if (i == 1)unitContainer.emplace_back(make_shared<民兵>(a, 0, playerID));
		else if (i == 2)unitContainer.emplace_back(make_shared<士兵>(a, 0, playerID));
		else if (i == 3)unitContainer.emplace_back(make_shared<骑兵>(a, 0, playerID));
		else if (i == 4)unitContainer.emplace_back(make_shared<弓兵>(a, 0, playerID));
		else if (i == 5)unitContainer.emplace_back(make_shared<工程队>(a, 0, playerID));
		else if (i == 6)unitContainer.emplace_back(make_shared<攻城椎>(a, 0, playerID));
		else if (i == 7)unitContainer.emplace_back(make_shared<攻城投石车>(a, 0, playerID));
		else if (i == 8)unitContainer.emplace_back(make_shared<平民>(a, 0, playerID));
		else if (i == 9)unitContainer.emplace_back(make_shared<主城工程队>(a, 0, playerID));
		else if (i == 10)unitContainer.emplace_back(make_shared<民房工程队>(a, 0, playerID));
	}
}
//对外接口
void PLAYERMESSAGE::printmsg(SDL_Renderer* rend, bool close) {}
void PLAYERMESSAGE::printhumans() {
	cout << "player" + to_string(playerID) + ":" << endl;
	int sum = 0;
	for (int i = 0; i < unitContainer.size(); ++i) {
		if (unitContainer[i]->Test_mask() == 8 && unitContainer[i]->Test_kind() == 1) {
			cout << UTG(unitContainer[i]->return_unit().name) << endl;
			sum++;
		}
	}
	cout << "sum:" << sum << endl;
	for (int i = 0; i < unitContainer.size(); ++i) {
		if (unitContainer[i]->Test_mask() < 8 && unitContainer[i]->Test_kind() == 1) {
			cout << UTG(unitContainer[i]->return_unit().name) << endl;
		}
	}
	cout << "builds:" << endl;
	for (int i = 0; i < unitContainer.size(); ++i) {
		if (unitContainer[i]->Test_mask() > 2 && unitContainer[i]->Test_kind() == 2) {
			cout << UTG(unitContainer[i]->return_unit().name) << " " << (unitContainer[i]->return_unit().类功能.whattodo.empty() ? "--" : UTG(unitContainer[i]->return_unit().类功能.whattodo[0])) << " " <<
				unitContainer[i]->return_unit().人力 << " " << unitContainer[i]->return_unit().上限人力 << endl;
		}
	}
}
void PLAYERMESSAGE::printUnitFmtMsg() {
	for (unitFmt& uf : 单位编队) {
		if (uf.teammask == 0)continue;
		cout << UTG(uf.kind) << " " << uf.setted << " " << uf.teammask << " " << uf.集合坐标.x << " " << uf.集合坐标.y << " " << uf.集合坐标.num << endl;
		for (RBP& rbp : uf.目的坐标)cout << rbp.x << "," << rbp.y << "  ";
		cout << endl << uf.armymsg.size() << endl;
		for (int i = 0; i < uf.armymsg.size(); ++i)cout << uf.armymsg[i].name << endl;
	}
}
void PLAYERMESSAGE::printGoing(SDL_Renderer* rend) {
	for (int i = 0; i < unitContainer.size(); ++i)
		if (unitContainer[i]->return_unit().类功能.kind == "单位") {
			auto u = dynamic_cast<MOVE*>(unitContainer[i].get());
			if (u != nullptr)u->printWay(rend);
		}
}
void PLAYERMESSAGE::printHouseArea(SDL_Renderer* rend) {
	int dirs[4][2] = { {1,0},{ 0,1 },{ -1,0 },{ 0,-1 } };
	for (int i = 0; i < 住房坐标.size(); ++i) {
		for (int j = 0; j < 住房坐标[i].msg.area.size(); ++j) {
			for (int k = 0; k < 4; ++k) {
				RBP rbp = { 住房坐标[i].msg.area[j].x + dirs[k][0],住房坐标[i].msg.area[j].y + dirs[k][1] ,0 };
				bool b = false;
				for (int l = 0; l < 住房坐标[i].msg.area.size(); ++l) {
					if (equalRBP(rbp, 住房坐标[i].msg.area[l])) {
						b = true;
						break;
					}
				}
				if (!b) {
					int x = dirs[k][0] <= 0 ? 住房坐标[i].msg.area[j].x : 住房坐标[i].msg.area[j].x + 1;
					int y = dirs[k][1] <= 0 ? 住房坐标[i].msg.area[j].y : 住房坐标[i].msg.area[j].y + 1;
					if (sets.returnMapmsg().XD + (x + sets.returnMapmsg().CPX) * SIZE <= 3 * OSIZE - SIZE || sets.returnMapmsg().XD + (x + sets.returnMapmsg().CPX) * SIZE >= (sets.returnMapmsg().NW) * SIZE + 3 * OSIZE)continue;
					if (sets.returnMapmsg().YD + (y + sets.returnMapmsg().CPY) * SIZE <= -SIZE || sets.returnMapmsg().YD + (y + sets.returnMapmsg().CPY) * SIZE >= sets.returnMapmsg().NT * SIZE)continue;
					Drawline(rend, OSIZE / 20, { sets.returnMapmsg().XD + (x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (y + sets.returnMapmsg().CPY) * SIZE },
						{ sets.returnMapmsg().XD + ((dirs[k][0] != 0 ? x : x + 1) + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + ((dirs[k][1] != 0 ? y : y + 1) + sets.returnMapmsg().CPY) * SIZE },
						{ 110,110,255,168 });
				}
			}
		}
	}
}
void PLAYERMESSAGE::printConstructionPath(SDL_Renderer* rend) {
	for (int i = 0; i < unitContainer.size(); ++i) {
		if (unitContainer[i]->Test_kind() == 1 && unitContainer[i]->Test_mask() == 5) {
			auto ping = dynamic_cast<CONSTRUCTION*>(unitContainer[i].get());
			if (ping)ping->printWay(rend);
		}
	}
}
//工地被毁
void PLAYERMESSAGE::BuildingPlaceLose(vector<vector<MAP>>& m, RBP rbp) {
	for (int i = 0; i < unitContainer.size(); ++i) {
		if (unitContainer[i]->Test_kind() == 2 && unitContainer[i]->Test_mask() == 1) {
			auto ping = dynamic_cast<BUILDING*>(unitContainer[i].get());
			if (ping) ping->setBuildingLose(m, rbp, 可视范围, unitContainer);
		}
	}
}
//显示区块内单位信息
void PLAYERMESSAGE::print_portion(SDL_Renderer* rend, SDL_Texture* tex, SDL_Rect texrect) {
	if (texrect.y + texrect.h < munits.rect.y || texrect.y > munits.rect.y + munits.rect.h)return;
	if (texrect.y < munits.rect.y) {
		int w = 0, h = 0;
		SDL_QueryTexture(tex, NULL, NULL, &w, &h);
		SDL_Rect rects = { 0,h * (munits.rect.y - texrect.y) / texrect.h ,w,h * (texrect.y + texrect.h - munits.rect.y) / texrect.h };
		SDL_Rect rectt = { texrect.x,munits.rect.y, texrect.w,texrect.y + texrect.h - munits.rect.y };
		Drawpng(rend, tex, rects, rectt);
	}
	else if (texrect.y + texrect.h > munits.rect.y + munits.rect.h) {
		int w = 0, h = 0;
		SDL_QueryTexture(tex, NULL, NULL, &w, &h);
		SDL_Rect rects = { 0,0,w,h * ((munits.rect.y + munits.rect.h) - texrect.y) / texrect.h };
		SDL_Rect rectt = { texrect.x,texrect.y, texrect.w,(munits.rect.y + munits.rect.h) - texrect.y };
		Drawpng(rend, tex, rects, rectt);
	}
	else Drawpng(rend, tex, texrect);
}
void PLAYERMESSAGE::SetMoreSlidingbar() {
	munits.slid.slidingbar.setBKWinmsg({ munits.rect.x + munits.rect.w,munits.rect.y,0 }, OSIZE / 5, munits.rect.h, { 0,0,0,255 });
	munits.slid.slidingbar.setLWinmsg({ munits.rect.x + munits.rect.w,munits.rect.y ,0 }, OSIZE / 5, munits.rect.h * munits.rect.h / (OSIZE * munits.names.size()), { 255,255,255,255 });
	munits.slid.slidingbar.sethave();
}
void PLAYERMESSAGE::SetOnlySlidingbar(int all) {
	munits.munit.slid.slidingbar.setBKWinmsg({ munits.rect.x + munits.rect.w,munits.rect.y,0 }, OSIZE / 5, munits.rect.h, { 0,0,0,255 });
	munits.munit.slid.slidingbar.setLWinmsg({ munits.rect.x + munits.rect.w,munits.rect.y ,0 }, OSIZE / 5, munits.rect.h * munits.rect.h / all, { 255,255,255,255 });
	munits.munit.slid.slidingbar.sethave();
}
void PLAYERMESSAGE::TestClick_munit(RBP rbp, int wheel) {
	if (wheel) {
		if (rbp.y < munits.rect.y || rbp.y > munits.rect.y + munits.rect.h)return;
		munits.slid.slidingbar.setDTH_b2(wheel * 8);
		return;
	}
	if (rbp.num == 1) {
		if (rbp.x > 3 * OSIZE)return;
		if (rbp.y < munits.rect.y || rbp.y > munits.rect.y + munits.rect.h)return;
		if (munits.slid.slidingbar.returnhave() && munits.slid.slidingbar.chargeMouserbp(rbp)) {
			musicer.playsound(1);
			munits.slid.mouse_move = true;
		}
		if (equalRBPs(rbp, munits.rect)) {
			if (!munits.munit.open) {
				if (munits.slid.slidingbar.returnhave() && munits.slid.slidingbar.chargeMouserbp(rbp)) {
					musicer.playsound(1);
					munits.slid.mouse_move = true;
				}
				else {
					int value = (rbp.y - munits.top) / OSIZE;//munit.names列表在绘制过程中将没有绘制到的清除了，主要还是看调用顺序，在游戏执行器里检测鼠标事件的该函数调用早于刷新names列表的函数，所以在这要对上一次循环中修改过的列表进行对应
					if (value + 1 - munits.delvalues <= munits.names.size()) {
						musicer.playsound(1);
						munits.munit.open = true;
						munits.munit.name = munits.names[value - munits.delvalues];
					}
				}
			}
			else {
				if (munits.munit.slid.slidingbar.returnhave() && munits.munit.slid.slidingbar.chargeMouserbp(rbp)) {
					musicer.playsound(1);
					munits.slid.mouse_move = true;
				}
			}

		}
	}
	else if (rbp.num == 2) {
		if (munits.slid.mouse_move) munits.slid.slidingbar.setDTH(true, rbp.y);
		if (equalRBPs(rbp, munits.rect)) munits.lightmask = (rbp.y - munits.top) / OSIZE;
		else munits.lightmask = -1;
	}
	else if (rbp.num == 3) {
		if (munits.slid.mouse_move) {
			munits.slid.mouse_move = false;
			munits.slid.slidingbar.setDTH(false);
		}
	}
}
void PLAYERMESSAGE::TestClick_Choisecunit(SDL_Renderer* rend, vector<vector<MAP>>& m, RBP rbp, int wheel) {
	std::lock_guard<std::mutex>lock(Lock);
	for (int i = 0; i < unitContainer.size(); ++i) {
		if (unitContainer[i]->Test_name(munits.munit.name)) {
			int num = unitContainer[i]->TestFuncClick(rbp, rend, m, 可视范围, hcountry, unitContainer, munits.rect);
			if (num == 1) munits.munit = {};
		}
	}
	if (wheel) {
		if (rbp.y < munits.rect.y || rbp.y > munits.rect.y + munits.rect.h)return;
		munits.munit.slid.slidingbar.setDTH_b2(wheel * 8);
	}
	else if (rbp.num == 1) {
		if (munits.munit.slid.slidingbar.returnhave() && munits.munit.slid.slidingbar.chargeMouserbp(rbp)) {
			musicer.playsound(1);
			munits.munit.slid.mouse_move = true;
		}
	}
	else if (rbp.num == 2) {
		if (munits.munit.slid.mouse_move) {
			munits.munit.slid.slidingbar.setDTH(true, rbp.y);
		}
	}
	else if (rbp.num == 3) {
		if (munits.munit.slid.mouse_move) {
			munits.munit.slid.mouse_move = false;
			munits.munit.slid.slidingbar.setDTH(false);
		}
	}
}
bool PLAYERMESSAGE::TestUnitMessageOpen() { return munits.open; }
bool PLAYERMESSAGE::TestUnitOnlyOpen() { return munits.munit.open; }
void PLAYERMESSAGE::TestDrawUnitMessages(vector<vector<MAP>>& m, RBP rbp) {
	if (munits.munit.open)return;
	MAPLOCK_UNIQUE;
	if (!sets.testCampTrue(playerID, sets.returnSelfmask()) && !m[rbp.y][rbp.x].visit) {
		MAPUNLOCK;
		munits = {};
		return;
	}
	else MAPUNLOCK;
	std::lock_guard<std::mutex>lock(Lock);
	munits.names = {};
	if (sets.returnSelfmask() == playerID) {
		for (int i = 0; i < unitContainer.size(); ++i) {
			if (unitContainer[i]->Test_rbp(rbp))
				munits.names.emplace_back(unitContainer[i]->return_unit().name);
		}
	}
	else {
		for (int i = 0; i < unitContainer.size(); ++i) {
			if (unitContainer[i]->Test_rbp(rbp))
				if (!(unitContainer[i]->Test_kind() == 1 &&
					(unitContainer[i]->FindStation("休息") || unitContainer[i]->FindStation("驻扎") ||
						unitContainer[i]->FindStation("训练") || unitContainer[i]->FindStation("工作"))))
					munits.names.emplace_back(unitContainer[i]->return_unit().name);
		}
	}
	if (!munits.names.empty()) {
		if (!munits.slid.slidingbar.returnhave()) {
			if (munits.names.size() > munits.rect.h / OSIZE)SetMoreSlidingbar();
		}
		else {
			if (munits.names.size() > munits.rect.h / OSIZE) {
				munits.slid.slidingbar.setLWinhigh(munits.rect.h * munits.rect.h / (OSIZE * munits.names.size()));
				munits.slid.slidingbar.TestLWinY(munits.names.size() * OSIZE, munits.rect.y - munits.slid.slidingbar.returnPrintPlace({ munits.rect.x, munits.rect.y, 0 }, OSIZE * munits.names.size()).y);
			}
			else munits.slid.slidingbar.clearmsg();
		}
		munits.open = true;
		munits.place = rbp;
	}
	else munits = {};
}
//手动删除单位
void PLAYERMESSAGE::Del_ChoiceUnit(vector<vector<MAP>>& m) {
	struct msg {
		string name = {};
		int kind = 0;
		bool print = false;//在地图上显示
	};
	vector<msg>msgs = {};
	for (int i = 0; i < unitContainer.size(); ++i) {
		if (unitContainer[i]->Test_rbp(sets.returnURBP())) {
			msg mt = {};
			mt.kind = unitContainer[i]->Test_kind();
			mt.name = unitContainer[i]->return_unit().name;
			if (!unitContainer[i]->FindStation("休息") && !unitContainer[i]->FindStation("训练") &&
				!unitContainer[i]->FindStation("工作") && !unitContainer[i]->FindStation("驻扎")) {
				mt.print = true;
			}
			msgs.emplace_back(mt);
		}
	}
	if (msgs.size() == 1) {
		for (int i = 0; i < unitContainer.size(); ++i) {
			if (unitContainer[i]->Test_name(msgs[0].name)) {
				unitContainer[i]->ClearAction(m, 可视范围, hcountry, unitContainer);
				unitContainer[i]->AddStation("删除");
				break;
			}
		}
	}
	else {
		for (int i = msgs.size() - 1; i >= 0; --i) { if (!msgs[i].print) msgs.erase(msgs.begin() + i); }
		if (!msgs.empty()) {
			bool havearmy = false;
			for (msg& mt : msgs)if (mt.kind == 1)havearmy = true;
			for (int i = msgs.size() - 1; i >= 0; --i) {
				if (havearmy) {
					if (msgs[i].kind != 1)continue;
					for (int j = 0; j < unitContainer.size(); ++j) {
						if (unitContainer[j]->Test_name(msgs[i].name)) {
							unitContainer[j]->ClearAction(m, 可视范围, hcountry, unitContainer);
							unitContainer[j]->AddStation("删除");
							break;
						}
					}
				}
				else {
					if (msgs[i].kind == 2) {
						bool del = false;
						for (int j = 0; j < unitContainer.size(); ++j) {
							if (unitContainer[j]->Test_name(msgs[i].name)) {
								unitContainer[j]->ClearAction(m, 可视范围, hcountry, unitContainer);
								unitContainer[j]->AddStation("删除");
								del = true;
								break;
							}
						}
						if (del)break;
					}
				}
			}
		}
	}
	DelUnit(m);
}
//绘制信息
void PLAYERMESSAGE::DrawUnitMessages(SDL_Renderer* rend, vector<vector<MAP>>& m) {
	if (!munits.munit.open) TestDrawUnitMessages(m, munits.place);
	if (munits.names.empty())return;
	std::lock_guard<std::mutex>lock(Lock);
	vector<int>vec = {};
	for (int i = 0; i < munits.names.size(); ++i)vec.emplace_back(i);
	SDL_Rect rect = munits.rect;
	rect.h = OSIZE;
	if (munits.slid.slidingbar.returnhave())munits.top = rect.y = munits.slid.slidingbar.returnPrintPlace({ munits.rect.x, munits.rect.y, 0 }, OSIZE * munits.names.size()).y;
	for (int i = 0; i < unitContainer.size(); ++i) {
		for (int n = 0; n < munits.names.size(); ++n) {
			if (unitContainer[i]->Test_name(munits.names[n])) {
				if (rect.y + OSIZE < munits.rect.y || rect.y > munits.rect.y + munits.rect.h) {
					rect.y += OSIZE;
					continue;
				}
				if (munits.lightmask != n)print_portion(rend, img_more_button[15], rect);
				else print_portion(rend, img_more_button[16], rect);
				unitContainer[i]->DrawSimpleMsg(rend, rect, munits.rect.y, munits.rect.y + munits.rect.h);
				for (int v = 0; v < vec.size(); ++v)if (vec[v] == n) {
					vec.erase(vec.begin() + v);
					break;
				}
				rect.y += OSIZE;
			}
		}
	}
	if (munits.slid.slidingbar.returnhave()) {
		if (!sets.chatbar.TestCharbarOpen() && munits.names.size() < 6) {
			if (munits.rect.h != 6 * OSIZE) {
				munits.rect.h = 6 * OSIZE;
				munits.top = 3 * OSIZE;
			}
			munits.slid.slidingbar.clearmsg();
		}
		else {
			ChangeDrawSize(sets.chatbar.TestCharbarOpen());
			munits.slid.slidingbar.DrawSlidingbar(rend);
		}
	}
	else if (sets.chatbar.TestCharbarOpen() && munits.names.size() > 3) {
		munits.rect.h = 3 * OSIZE;
		SetMoreSlidingbar();
	}
	munits.delvalues = 0;
	for (int i = 0; i < vec.size(); ++i)if (vec[i] == munits.delvalues)munits.delvalues++;
	for (int i = vec.size() - 1; i >= 0; --i) {
		for (int n = 0; n < unitContainer.size(); ++n) {
			if (unitContainer[i]->Test_name(munits.names[vec[i]])) {
				unitContainer[i]->DestroyMsgRes();
				break;
			}
		}
		munits.names.erase(munits.names.begin() + vec[i]);
	}
}
void PLAYERMESSAGE::DrawOneUnitMsg(SDL_Renderer* rend, vector<vector<MAP>>& m) {
	if (munits.munit.open) {
		std::lock_guard<std::mutex>lock(Lock);
		int y = 0;
		SDL_Rect rect = munits.rect;
		if (munits.munit.slid.slidingbar.returnhave())rect.y = munits.munit.slid.slidingbar.returnPrintPlace({ munits.rect.x, munits.rect.y, 0 }, munits.munit.slid.all).y;
		y = rect.y;
		bool print = false;
		for (int i = 0; i < unitContainer.size(); ++i) {
			if (unitContainer[i]->Test_name(munits.munit.name)) {
				print = true;
				unitContainer[i]->DrawAllMsg(rend, m, rect, munits.rect.y, munits.rect.y + munits.rect.h, hcountry, unitContainer);
				int value = rect.y - y;
				if (value != munits.munit.slid.all) {
					if (value > munits.rect.h) {
						if (munits.munit.slid.slidingbar.returnhave()) {
							if (munits.munit.slid.slidingbar.returnWinH() == munits.rect.h) {
								munits.munit.slid.slidingbar.setLWinhigh(munits.rect.h * munits.rect.h / value);
								munits.munit.slid.slidingbar.TestLWinY(value, munits.rect.y - munits.munit.slid.slidingbar.returnPrintPlace({ munits.rect.x, munits.rect.y, 0 }, value).y);
							}
							else SetOnlySlidingbar(value);
						}
						else SetOnlySlidingbar(value);
					}
					else munits.munit.slid.slidingbar.clearmsg();
					munits.munit.slid.all = value;
				}
				break;
			}
		}
		if (munits.munit.slid.slidingbar.returnhave()) {
			if (!sets.chatbar.TestCharbarOpen() && munits.munit.slid.all < 6 * OSIZE) {
				if (munits.rect.h != 6 * OSIZE)munits.rect.h = 6 * OSIZE;
				munits.munit.slid.slidingbar.clearmsg();
			}
			else {
				ChangeDrawSize(sets.chatbar.TestCharbarOpen());
				munits.munit.slid.slidingbar.DrawSlidingbar(rend);
			}
		}
		else if (sets.chatbar.TestCharbarOpen() && munits.munit.slid.all > 3 * OSIZE) {
			munits.rect.h = 3 * OSIZE;
			SetOnlySlidingbar(munits.munit.slid.all);
		}
		if (!print) {
			for (int i = 0; i < unitContainer.size(); ++i) {
				if (unitContainer[i]->Test_name(munits.munit.name)) {
					unitContainer[i]->DestroyMsgRes();
					break;
				}
			}
			munits.munit = {};
		}
	}
}
void PLAYERMESSAGE::DrawUnitDoMsg(SDL_Renderer* rend, vector<vector<MAP>>& m, RBP rbp) {
	if (!munits.munit.open)return;
	std::lock_guard<std::mutex>lock(Lock);
	for (int i = 0; i < unitContainer.size(); ++i) {
		if (unitContainer[i]->Test_name(munits.munit.name)) {
			unitContainer[i]->DrawDoStates(rbp, rend, m, 可视范围, hcountry, unitContainer);
			unitContainer[i]->DrawWay(rend);
		}
	}
}
void PLAYERMESSAGE::DestroyUnitMessageRes() { for (int i = 0; i < unitContainer.size(); ++i) unitContainer[i]->DestroyMsgRes(); }
//根据聊天栏展开情况修改绘制相关数值
void PLAYERMESSAGE::ChangeDrawSize(bool is) {
	if (is && munits.rect.h != 3 * OSIZE) {
		munits.rect.h = 3 * OSIZE;
		if (munits.open) {
			munits.slid.slidingbar.clearmsg();
			SetMoreSlidingbar();
			if (munits.munit.open) {
				munits.munit.slid.slidingbar.clearmsg();
				SetOnlySlidingbar(munits.munit.slid.all);
			}
		}
	}
	else if (!is && munits.rect.h != 6 * OSIZE) {
		munits.rect.h = 6 * OSIZE;
		if (munits.open) {
			munits.slid.slidingbar.clearmsg();
			SetMoreSlidingbar();
			if (munits.munit.open) {
				munits.munit.slid.slidingbar.clearmsg();
				SetOnlySlidingbar(munits.munit.slid.all);
			}
		}
	}
}

bool PLAYERMESSAGE::FindUnit_player(RBP rbp) {
	for (int i = 0; i < unitContainer.size(); ++i) {
		if (equalRBP(rbp, unitContainer[i]->return_unit().坐标))return true;
	}
	return false;
}
//刷新地图中每区块单位数量
void PLAYERMESSAGE::TestMapUnitValue(vector<vector<MAP>>& m) {
	std::lock_guard<std::mutex>lock(Lock);
	for (int i = 0; i < unitContainer.size(); ++i) {
		MAPLOCK_GUARD;
		if (unitContainer[i]->Test_kind() == 1 &&
			!(unitContainer[i]->FindStation("休息") || unitContainer[i]->FindStation("驻扎") ||
				unitContainer[i]->FindStation("训练") || unitContainer[i]->FindStation("工作"))) {
			m[unitContainer[i]->return_unit().坐标.y][unitContainer[i]->return_unit().坐标.x].armyvalue++;
		}
	}
}
//目前只做单区块单个单位(不同类型)
vector<unitmsgOfreturn> PLAYERMESSAGE::getUnitAttacking(RBP rbp) {
	vector<unitmsgOfreturn> ur = {};
	for (int i = 0; i < unitContainer.size(); ++i) {
		if (equalRBP(rbp, unitContainer[i]->return_unit().坐标) && !unitContainer[i]->FindStation("删除")) {
			unitmsgOfreturn url = { playerID ,unitContainer[i]->return_unit().name,i };
			ur.emplace_back(url);
		}
	}
	return ur;
}
bool PLAYERMESSAGE::UnitAttack(vector<vector<MAP>>& m, unitmsgOfreturn ur, int attacknum, RBP place, bool func_other) {
	if (unitContainer[ur.place]->return_unit().name == ur.name) {
		unitContainer[ur.place]->getattack(m, attacknum, place);
		return false;
	}
	return true;
}
void PLAYERMESSAGE::UnitAttack(vector<vector<MAP>>& m, RBP rbp, bool func1_attack, RBP place, string name, int attacknum, bool func2_other) {
	for (int i = 0; i < unitContainer.size(); ++i) {
		if (equalRBP(rbp, unitContainer[i]->return_unit().坐标) &&
			unitContainer[i]->return_unit().name == name) {
			unitContainer[i]->getattack(m, attacknum, place);
			break;
		}
	}
}

void PLAYERMESSAGE::setID(int ID) { playerID = ID; }
void PLAYERMESSAGE::setKIND(string kind) { playerKIND = kind; }

bool PLAYERMESSAGE::return_changeID() { return true; }
string PLAYERMESSAGE::returnKIND() { return playerKIND; }
int PLAYERMESSAGE::returnfri() { return hcountry.FriendMask; }
bool PLAYERMESSAGE::returnplayerDid() { return playerDid; }
int PLAYERMESSAGE::returngm() { return gm; }
//单位攻击相关接口
UNIT* PLAYERMESSAGE::getAttackToUnit(vector<vector<MAP>>& m, RBP rbp, bool isbuild) {
	for (int i = 0; i < unitContainer.size(); ++i) {
		if (equalRBP(unitContainer[i]->return_unit().坐标, rbp)) {
			if (isbuild) {
				if (unitContainer[i]->return_unit().类功能.kind == "建筑") {
					return unitContainer[i].get();
				}
			}
			else {
				if (unitContainer[i]->return_unit().类功能.kind == "单位") {
					return unitContainer[i].get();
				}
			}
		}
	}
	return NULL;
}
UNIT* PLAYERMESSAGE::getUnit(string name) {
	for (int i = 0; i < unitContainer.size(); ++i) {
		if (name == unitContainer[i]->return_unit().name)
			return unitContainer[i].get();
	}
}
//用于遭遇战
//判断区块状态
bool PLAYERMESSAGE::TestCallPlace(RBP rbp) {
	if (可视范围[rbp.y][rbp.x].visit)return false;
	return true;
}
int PLAYERMESSAGE::Getunit_Blood(vector<vector<MAP>>& m, RBP rbp, int kind, int fri, bool attackedtest) {
	std::lock_guard<std::mutex>lock(Lock);
	for (int i = unitContainer.size() - 1; i >= 0; --i) {
		if (equalRBP(unitContainer[i]->return_unit().坐标, rbp)) {
			if (unitContainer[i]->return_unit().血量 <= 0) {
				if (unitContainer[i]->return_unit().类功能.kind == "建筑") {
					if (!attackedtest && unitContainer[i]->FindStation("收起"))return 0;//非攻击后检测血量，如果建筑在收起状态则跳过该建筑（血量<=0情况下）
					hcountry.总建筑.buildnum[unitContainer[i]->return_unit().unit_num - 1]--;
					hcountry.总建筑.sum--;
					sets.setGameStatic_des_building(fri - 1, 1);
					sets.setGameStatic_losebuild(playerID - 1, 1);
					if (unitContainer[i]->Test_mask() == 1) {
						hcountry.资源库存上限.食物 -= 20 + (unitContainer[i]->return_unit().等级 - 1) * 10;
						if (hcountry.库存资源.食物 > hcountry.资源库存上限.食物)hcountry.库存资源.食物 = hcountry.资源库存上限.食物;
						hcountry.资源库存上限.木材 -= 20 + (unitContainer[i]->return_unit().等级 - 1) * 10;
						if (hcountry.库存资源.木材 > hcountry.资源库存上限.木材)hcountry.库存资源.木材 = hcountry.资源库存上限.木材;
						hcountry.资源库存上限.石材 -= 20 + (unitContainer[i]->return_unit().等级 - 1) * 10;
						if (hcountry.库存资源.石材 > hcountry.资源库存上限.石材)hcountry.库存资源.石材 = hcountry.资源库存上限.石材;
						hcountry.资源库存上限.贝壳 -= 20 + (unitContainer[i]->return_unit().等级 - 1) * 10;
						if (hcountry.库存资源.贝壳 > hcountry.资源库存上限.贝壳)hcountry.库存资源.贝壳 = hcountry.资源库存上限.贝壳;
					}
					else if (unitContainer[i]->Test_mask() == 2) {
						hcountry.资源库存上限.食物 -= 20 + (unitContainer[i]->return_unit().等级 - 1) * 5;
						if (hcountry.库存资源.食物 > hcountry.资源库存上限.食物)hcountry.库存资源.食物 = hcountry.资源库存上限.食物;
						hcountry.资源库存上限.木材 -= 20 + (unitContainer[i]->return_unit().等级 - 1) * 5;
						if (hcountry.库存资源.木材 > hcountry.资源库存上限.木材)hcountry.库存资源.木材 = hcountry.资源库存上限.木材;
						hcountry.资源库存上限.石材 -= 20 + (unitContainer[i]->return_unit().等级 - 1) * 5;
						if (hcountry.库存资源.石材 > hcountry.资源库存上限.石材)hcountry.库存资源.石材 = hcountry.资源库存上限.石材;
						hcountry.资源库存上限.贝壳 -= 20 + (unitContainer[i]->return_unit().等级 - 1) * 5;
						if (hcountry.库存资源.贝壳 > hcountry.资源库存上限.贝壳)hcountry.库存资源.贝壳 = hcountry.资源库存上限.贝壳;
					}
					else if (unitContainer[i]->Test_mask() == 3) {
						hcountry.资源库存上限.食物 -= 20;
						if (hcountry.库存资源.食物 > hcountry.资源库存上限.食物)hcountry.库存资源.食物 = hcountry.资源库存上限.食物;
					}
					else if (unitContainer[i]->Test_mask() == 4) {
						hcountry.资源库存上限.木材 -= 20;
						if (hcountry.库存资源.木材 > hcountry.资源库存上限.木材)hcountry.库存资源.木材 = hcountry.资源库存上限.木材;
					}
					else if (unitContainer[i]->Test_mask() == 5) {
						hcountry.资源库存上限.石材 -= 20;
						if (hcountry.库存资源.石材 > hcountry.资源库存上限.石材)hcountry.库存资源.石材 = hcountry.资源库存上限.石材;
					}
					else if (unitContainer[i]->Test_mask() == 6) {
						hcountry.资源库存上限.食物 -= 10;
						if (hcountry.库存资源.食物 > hcountry.资源库存上限.食物)hcountry.库存资源.食物 = hcountry.资源库存上限.食物;
						hcountry.资源库存上限.贝壳 -= 10;
						if (hcountry.库存资源.贝壳 > hcountry.资源库存上限.贝壳)hcountry.库存资源.贝壳 = hcountry.资源库存上限.贝壳;
					}
					if (playerID == sets.returnSelfmask())sets.chatbar.PushChar(u8"建筑拆毁:" + 建筑集[unitContainer[i]->return_unit().unit_num - 1].name, 1, 0, unitContainer[i]->return_unit().坐标);
					unitContainer[i]->ClearMapMsg(m, 可视范围, hcountry, unitContainer);
					unitContainer[i]->DestroyMsgRes();
					unitContainer.erase(unitContainer.begin() + i);
					return 0;
				}
				else if (unitContainer[i]->return_unit().类功能.kind == "单位") {
					hcountry.总单位.armynum[unitContainer[i]->return_unit().unit_num - 1]--;
					if (unitContainer[i]->Test_mask() != 8) {
						if (unitContainer[i]->Test_mask() < 8) ArmyDeadToResurgence(unitContainer[i]->return_unit().name);
						sets.setGameStatic_deadunit(playerID - 1, 1);
					}
					if (unitContainer[i]->Test_mask() == 8 &&
						!(unitContainer[i]->FindStation("休息") || unitContainer[i]->FindStation("训练") ||
							unitContainer[i]->FindStation("工作") || unitContainer[i]->FindStation("驻扎"))) {
						sets.setGameStatic_dead_civilian(playerID - 1, 1);
						hcountry.总人口.上限--;
						hcountry.总人口.总数--;
						bool is = false;
						for (int j = 0; j < unitContainer.size(); ++j) {
							if (unitContainer[j]->Test_name(unitContainer[i]->returnHI())) {
								DeadManMsg dmm;
								dmm.cnt = 0;
								dmm.home = unitContainer[j]->return_unit().name;
								dmm.name = unitContainer[i]->return_unit().name;
								hcountry.deadmans.emplace_back(dmm);
								is = true;
								unitContainer[j]->changeman(-1);
								break;
							}
						}
						if (!is) {
							for (int j = 0; j < unitContainer.size(); ++j) {
								if (unitContainer[j]->Test_kind() == 1) {
									if (unitContainer[j]->Test_mask() == 9) {
										auto ping = dynamic_cast<主城工程队*>(unitContainer[j].get());
										if (ping) {
											if (ping->returnNAME() == unitContainer[i]->returnHI()) {
												ping->PushCivilianToRanlist(unitContainer[i]->return_unit().name);
												break;
											}
										}
									}
									else if (unitContainer[j]->Test_mask() == 10) {
										auto ping = dynamic_cast<民房工程队*>(unitContainer[j].get());
										if (ping) {
											if (ping->returnNAME() == unitContainer[i]->returnHI()) {
												ping->PushCivilianToRanlist(unitContainer[i]->return_unit().name);
												break;
											}
										}
									}
								}
							}
						}
					}
					sets.setGameStatic_kill_unit(fri - 1, 1);
					if (playerID == sets.returnSelfmask())sets.chatbar.PushChar(u8"单位死亡:" + 单位集[unitContainer[i]->return_unit().unit_num - 1].name, 1, 0, unitContainer[i]->return_unit().坐标);
					unitContainer[i]->ClearMapMsg(m, 可视范围, hcountry, unitContainer);
					unitContainer[i]->DestroyMsgRes();
					if (playerKIND == "人机" && unitContainer[i]->Test_mask() < 8) {
						for (unitFmt& uf : 单位编队) {
							bool br = false;
							for (int n = 0; n < uf.armymsg.size(); ++n) {
								if (unitContainer[i]->Test_name(uf.armymsg[n].name)) {
									uf.armymsg.erase(uf.armymsg.begin() + n);
									br = true;
									break;
								}
							}
							if (br)break;
						}
					}
					unitContainer.erase(unitContainer.begin() + i);
					return 0;
				}
			}
			MAPLOCK_GUARD;
			if (kind == 1 && unitContainer[i]->return_unit().unit_num == m[rbp.y][rbp.x].build_num) return unitContainer[i]->return_unit().血量;
			else if (kind == 2 && unitContainer[i]->return_unit().unit_num == m[rbp.y][rbp.x].army_num) return unitContainer[i]->return_unit().血量;
		}
	}
	return 0;
}
//绘制单位贴图
void PLAYERMESSAGE::DrawUnitPhoto(SDL_Renderer* rend, vector<vector<MAP>>& m) {
	std::lock_guard<std::mutex>lock(Lock);
	if (sets.returnGamemsg().mode == 6) {
		for (int i = 0; i < unitContainer.size(); ++i) { if (unitContainer[i]->return_unit().类功能.kind == "建筑") { unitContainer[i]->DrawPhoto(rend); } }
		for (int i = 0; i < unitContainer.size(); ++i) { if (unitContainer[i]->return_unit().类功能.kind == "单位") { unitContainer[i]->DrawPhoto(rend); } }
	}
	else {
		if (sets.testCampTrue(sets.returnSelfmask(), playerID)) {
			for (int i = 0; i < unitContainer.size(); ++i) {
				if (unitContainer[i]->return_unit().类功能.kind == "建筑" && unitContainer[i]->return_unit().血量 > 0) { unitContainer[i]->DrawPhoto(rend); }
			}
			for (int i = 0; i < unitContainer.size(); ++i) {
				if (unitContainer[i]->return_unit().类功能.kind == "单位" && unitContainer[i]->return_unit().血量 > 0) { unitContainer[i]->DrawPhoto(rend); }
			}
			for (int i = 0; i < unitContainer.size(); ++i) { if (unitContainer[i]->return_unit().血量 > 0) unitContainer[i]->DrawStates(rend); }
			if (sets.returnSelfmask() == playerID)for (int i = 0; i < unitContainer.size(); ++i) { if (unitContainer[i]->return_unit().血量 > 0) unitContainer[i]->printstate(rend, m); }
		}
		else {
			for (int i = 0; i < unitContainer.size(); ++i) {
				MAPLOCK_GUARD;
				if (!m[unitContainer[i]->return_unit().坐标.y][unitContainer[i]->return_unit().坐标.x].visit && sets.returnGamemsg().WarFog > 1)continue;
				if (unitContainer[i]->return_unit().类功能.kind == "建筑" && unitContainer[i]->return_unit().血量 > 0) { unitContainer[i]->DrawPhoto(rend); }
			}
			for (int i = 0; i < unitContainer.size(); ++i) {
				MAPLOCK_GUARD;
				if (!m[unitContainer[i]->return_unit().坐标.y][unitContainer[i]->return_unit().坐标.x].visit && sets.returnGamemsg().WarFog > 1)continue;
				if (unitContainer[i]->return_unit().类功能.kind == "单位" && unitContainer[i]->return_unit().血量 > 0) { unitContainer[i]->DrawPhoto(rend); }
			}
			for (int i = 0; i < unitContainer.size(); ++i) {
				MAPLOCK_GUARD;
				if (!m[unitContainer[i]->return_unit().坐标.y][unitContainer[i]->return_unit().坐标.x].visit && sets.returnGamemsg().WarFog > 1)continue;
				if (unitContainer[i]->return_unit().血量 > 0)unitContainer[i]->DrawStates(rend);
			}
		}
	}
}

//地图编辑器模式相关
bool PLAYERMESSAGE::JoinGame(vector<vector<MAP>>& m, RBP rbp, bool createmode) {
	if (createmode) {
		RBP rbp = RandomBrithPlace(m);
		if (rbp.num == -1)return false;
		hcountry.主城坐标 = rbp;
		return true;
	}
	if (!joinstate.can)return false;
	for (RBP _rbp : joinstate.rbps) {
		Army a;
		a = 单位集[7];
		a.坐标 = _rbp;
		unitContainer.emplace_back(make_shared<平民>(a, 0, playerID));
		MAPLOCK_GUARD;
		m[_rbp.y][_rbp.x].fri = playerID;
		m[_rbp.y][_rbp.x].army_num = 8;
		hcountry.总人口.空闲++;
		hcountry.总人口.上限++;
		hcountry.总人口.总数++;
		hcountry.总单位.armynum[7]++;
	}
	hcountry.主城坐标 = joinstate.joinrbp;
	return true;
}
bool PLAYERMESSAGE::TestJoinRBP(SDL_Renderer* rend, vector<vector<MAP>>& m, RBP rbp) {
	if (equalRBP(rbp, joinstate.joinrbp)) {
		if (joinstate.can)return true;
		else return false;
	}
	vector<RBP> _rbp;
	MAPLOCK_GUARD;
	if (m[rbp.y][rbp.x].map_num == 3 || m[rbp.y][rbp.x].map_num == 4 ||
		m[rbp.y][rbp.x].map_num == 6 || m[rbp.y][rbp.x].map_num == 0) {
		joinstate.joinrbp = rbp;
		joinstate.can = false;
		joinstate.rbps = {};
		return false;
	}
	else rbp.num = 0;
	if (rbp.num == 0) {
		_rbp.emplace_back(rbp);
		vector<RBP> rbps = {};
		{
			for (int i = rbp.y - 1; i <= rbp.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
				if (i < 0)i = 0;
				for (int j = rbp.x - 1; j <= rbp.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
					if (j < 0)j = 0;
					if (i == rbp.y && j == rbp.x)continue;
					if (m[i][j].map_num == 6 || m[i][j].map_num == 0)continue;
					RBP r = { j,i,0 };
					rbps.emplace_back(r);
				}
			}
			if (rbps.size() < 2) {
				joinstate.joinrbp = rbp;
				joinstate.can = false;
				joinstate.rbps = {};
				return false;
			}
			else {
				while (_rbp.size() < 3) {
					int num = rand() % rbps.size();
					_rbp.emplace_back(rbps[num]);
					rbps.erase(rbps.begin() + num);
				}
			}
		}
		{
			bool is = false;
			for (int i = rbp.y - 2; i <= rbp.y + 2 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
				if (i < 0)i = 0;
				for (int j = rbp.x - 2; j <= rbp.x + 2 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
					if (j < 0)j = 0;
					if (i == rbp.y && j == rbp.x)continue;
					if (m[i][j].fri != playerID && m[i][j].fri != 0) {
						is = true;
						break;
					}
				}
				if (is)break;
			}
			if (is) {
				joinstate.joinrbp = rbp;
				joinstate.can = false;
				joinstate.rbps = {};
				return false;
			}
		}
	}
	joinstate.can = true;
	joinstate.rbps = _rbp;
	joinstate.joinrbp = rbp;
}
void PLAYERMESSAGE::DrawJoinRBP(SDL_Renderer* rend, vector<vector<MAP>>& m, RBP rbp) {
	if (rbp.x <= 3 * OSIZE)return;
	if (!joinstate.rbps.empty()) {
		for (RBP rbp : joinstate.rbps) {
			if (sets.returnMapmsg().XD + (rbp.x + sets.returnMapmsg().CPX) * SIZE <= 3 * OSIZE - SIZE || sets.returnMapmsg().XD + (rbp.x + sets.returnMapmsg().CPX) * SIZE >= (sets.returnMapmsg().NW) * SIZE + 3 * OSIZE)continue;
			if (sets.returnMapmsg().YD + (rbp.y + sets.returnMapmsg().CPY) * SIZE <= -SIZE || sets.returnMapmsg().YD + (rbp.y + sets.returnMapmsg().CPY) * SIZE >= sets.returnMapmsg().NT * SIZE)continue;
			Drawpng(rend, img_3, { sets.returnMapmsg().XD + (rbp.x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (rbp.y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE });
		}
	}
	else {
		Drawpng(rend, img_4, { sets.returnMapmsg().XD + (joinstate.joinrbp.x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (joinstate.joinrbp.y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE });
	}
}
bool PLAYERMESSAGE::returnCan() { return unitContainer.size(); }
bool PLAYERMESSAGE::TestMaincity() {
	for (int i = 0; i < unitContainer.size(); ++i) {
		if (unitContainer[i]->return_unit().unit_num == 1 && unitContainer[i]->return_unit().类功能.kind == "建筑")return true;
	}
	return false;
}
void PLAYERMESSAGE::CreateUnit(vector<vector<MAP>>& m, RBP rbp, int unitkind, int unitnum, int unitclass) {
	if (unitkind == 1) {
		unitContainer.emplace_back(make_shared<UNIT>(m, rbp, unitnum, unitclass, playerID, "建筑"));
	}
	else if (unitkind == 2) {
		unitContainer.emplace_back(make_shared<UNIT>(m, rbp, unitnum, unitclass, playerID, "单位"));
	}
	if (unitkind == 1 && unitnum == 1) {
		for (int i = 2; i >= 0; --i) {
			if (unitContainer[i]->Test_kind() == 1 && unitContainer[i]->Test_mask() == 8) {
				hcountry.总人口.空闲--;
				hcountry.总人口.上限--;
				hcountry.总人口.总数--;
				hcountry.总单位.armynum[7]--;
				unitContainer[i]->ClearMapMsg(m, 可视范围, hcountry, unitContainer);
				unitContainer[i]->DestroyMsgRes();
				unitContainer.erase(unitContainer.begin() + i);
			}
		}
	}
}
void PLAYERMESSAGE::DelUnit(vector<vector<MAP>>& m, RBP rbp) {
	for (int i = unitContainer.size() - 1; i >= 0; --i) {
		if (unitContainer[i]->return_unit().类功能.kind == "单位") {
			if (equalRBP(unitContainer[i]->return_unit().坐标, rbp)) {
				MAPLOCK_GUARD;
				m[rbp.y][rbp.x].army_num = 0;
				m[rbp.y][rbp.x].fri = 0;
				unitContainer.erase(unitContainer.begin() + i);
			}
		}
	}
	for (int i = unitContainer.size() - 1; i >= 0; --i) {
		if (unitContainer[i]->return_unit().类功能.kind == "建筑") {
			if (equalRBP(unitContainer[i]->return_unit().坐标, rbp)) {
				MAPLOCK_GUARD;
				m[rbp.y][rbp.x].build_num = 0;
				m[rbp.y][rbp.x].fri = 0;
				unitContainer.erase(unitContainer.begin() + i);
			}
		}
	}
}
RBP PLAYERMESSAGE::returnBrithPlace() { return hcountry.主城坐标; }
bool PLAYERMESSAGE::TestUnits() {
	if (unitContainer.size() > 3)return true;
	int num = 0;
	for (int i = 0; i < unitContainer.size(); ++i) {
		if (unitContainer[i]->return_unit().类功能.kind == "单位" && unitContainer[i]->return_unit().unit_num == 8)num++;
	}
	if (!(unitContainer.size() == 3 && num == 3))return true;
	return false;
}
int PLAYERMESSAGE::GetChoiceUnits(int kind, int mask) {
	int sum = 0;
	for (int i = 0; i < unitContainer.size(); ++i) if (unitContainer[i]->Test_kind() == kind && unitContainer[i]->Test_mask() == mask)sum++;
	return sum;
}
vector<string> PLAYERMESSAGE::GetPlayerMsg() {
	{
		int mask = 0;
		for (int i = 0; i < unitContainer.size(); ++i) {
			if (unitContainer[i]->Test_kind() == 2) {
				if (unitContainer[i]->Test_mask() == 9) {
					mask = 9;
					break;
				}
				else if (unitContainer[i]->Test_mask() > mask)mask = unitContainer[i]->Test_mask();
			}
		}
		int mc = -1;
		for (int i = 0; i < unitContainer.size(); ++i) {
			if (unitContainer[i]->Test_kind() == 2 && unitContainer[i]->Test_mask() == 1) {
				mc = i;
				break;
			}
		}
		if (mc > -1) {
			if (mask == 9)unitContainer[mc]->SetClass(8);
			else if (mask == 8)unitContainer[mc]->SetClass(6);
			else if (mask == 7)unitContainer[mc]->SetClass(5);
			else if (mask == 6)unitContainer[mc]->SetClass(4);
			else if (mask == 5)unitContainer[mc]->SetClass(3);
			else if (mask == 4)unitContainer[mc]->SetClass(2);
		}
	}
	vector<string>strs = { u8"玩家" + to_string(playerID), u8"初始单位部署:" };
	string str = {};
	for (int i = 0; i < 10; ++i) {
		if (i == 0) {
			str = u8"民兵 ";
			int value = GetChoiceUnits(1, i + 1);
			str += to_string(value);
			for (int n = to_string(value).size(); n <= 10; ++n)str += u8" ";
			str += u8"主城 " + to_string(GetChoiceUnits(2, i + 1));
		}
		else if (i == 1) {
			str = u8"士兵 ";
			int value = GetChoiceUnits(1, i + 1);
			str += to_string(value);
			for (int n = to_string(value).size(); n <= 10; ++n)str += u8" ";
			str += u8"民房 " + to_string(GetChoiceUnits(2, i + 1));
		}
		else if (i == 2) {
			str = u8"骑兵 ";
			int value = GetChoiceUnits(1, i + 1);
			str += to_string(value);
			for (int n = to_string(value).size(); n <= 10; ++n)str += u8" ";
			str += u8"农田 " + to_string(GetChoiceUnits(2, i + 1));
		}
		else if (i == 3) {
			str = u8"弓兵 ";
			int value = GetChoiceUnits(1, i + 1);
			str += to_string(value);
			for (int n = to_string(value).size(); n <= 10; ++n)str += u8" ";
			str += u8"木匠坊 " + to_string(GetChoiceUnits(2, i + 1));
		}
		else if (i == 4) {
			str = u8"工程队 ";
			int value = GetChoiceUnits(1, i + 1);
			str += to_string(value);
			for (int n = to_string(value).size(); n <= 8; ++n)str += u8" ";
			str += u8"采石场 " + to_string(GetChoiceUnits(2, i + 1));
		}
		else if (i == 5) {
			str = u8"攻城椎 ";
			int value = GetChoiceUnits(1, i + 1);
			str += to_string(value);
			for (int n = to_string(value).size(); n <= 8; ++n)str += u8" ";
			str += u8"捕鱼坊 " + to_string(GetChoiceUnits(2, i + 1));
		}
		else if (i == 6) {
			str = u8"攻城投石车 ";
			int value = GetChoiceUnits(1, i + 1);
			str += to_string(value);
			for (int n = to_string(value).size(); n <= 4; ++n)str += u8" ";
			str += u8"兵营 " + to_string(GetChoiceUnits(2, i + 1));
		}
		else if (i == 7) {
			str = u8"平民 ";
			int value = GetChoiceUnits(1, i + 1);
			str += to_string(value);
			for (int n = to_string(value).size(); n <= 10; ++n)str += u8" ";
			str += u8"军械厂 " + to_string(GetChoiceUnits(2, i + 1));
		}
		else if (i == 8) {
			str = u8"主城工程队 ";
			int value = GetChoiceUnits(1, i + 1);
			str += to_string(value);
			for (int n = to_string(value).size(); n <= 4; ++n)str += u8" ";
			str += u8"哨塔 " + to_string(GetChoiceUnits(2, i + 1));
		}
		else if (i == 9) {
			str = u8"民房工程队 ";
			int value = GetChoiceUnits(1, i + 1);
			str += to_string(value);
		}
		strs.emplace_back(str);
		str = {};
	}
	return strs;
}

void PLAYERMESSAGE::TestGameGoing(int& num) { if (num == playerID) num++; }
//判断游戏结束条件的输出接口
int PLAYERMESSAGE::returnMainCityGread() { return hcountry.主城等级; }
int PLAYERMESSAGE::returnBuildValue() {
	int num = 0;
	for (int i = 0; i < unitContainer.size(); ++i) {
		if (unitContainer[i]->return_unit().类功能.kind == "建筑")num++;
		else if (unitContainer[i]->Test_kind() == 1 && (unitContainer[i]->Test_mask() == 9 || unitContainer[i]->Test_mask() == 10))num++;
	}
	return num;
}
int PLAYERMESSAGE::returnHumanValue() {//检测输出平民数量
	int num = 0;
	for (int i = 0; i < unitContainer.size(); ++i) {
		if ((unitContainer[i]->Test_mask() == 8 || unitContainer[i]->Test_mask() == 9 || unitContainer[i]->Test_mask() == 10) && unitContainer[i]->return_unit().类功能.kind == "单位")num++;
	}
	return num;
}
bool PLAYERMESSAGE::TestMainCityExist() {//检测主城存在状态
	if (hcountry.buildedcity) {
		for (int i = 0; i < unitContainer.size(); ++i) {
			if (unitContainer[i]->return_unit().类功能.kind == "建筑" && unitContainer[i]->return_unit().unit_num == 1)return true;
			else if (unitContainer[i]->Test_kind() == 1 && unitContainer[i]->Test_mask() == 9)return true;
		}
		return false;
	}
	else {
		if (returnHumanValue() == 0)return false;
		else return true;
	}
}
bool PLAYERMESSAGE::TestBuildingExist() {//检测建筑是否有剩余
	if (hcountry.buildedcity || sets.returnGamemsg().mode == 1) {
		for (int i = 0; i < unitContainer.size(); ++i) {
			if (unitContainer[i]->return_unit().类功能.kind == "建筑" || (unitContainer[i]->return_unit().类功能.kind == "单位" &&
				(unitContainer[i]->return_unit().unit_num == 9 || unitContainer[i]->return_unit().unit_num == 10)))return true;
		}
		return false;
	}
	else {
		if (returnHumanValue() == 0)return false;
		return true;
	}

}
bool PLAYERMESSAGE::TestArmyExist() {//是否还有单位
	for (int i = 0; i < unitContainer.size(); ++i) {
		if (unitContainer[i]->return_unit().类功能.kind == "单位")return true;
	}
	return false;
}
void PLAYERMESSAGE::SetPlayerDead() { playerDid = true; }
int PLAYERMESSAGE::returnUnitsValue() { return unitContainer.size(); }

Resource PLAYERMESSAGE::returnCountryRes() {
	Resource res = { hcountry.库存资源.食物 + hcountry.回合生产.食物 + hcountry.回合消耗.食物,
		hcountry.库存资源.木材 + hcountry.回合生产.木材 + hcountry.回合消耗.木材,
		hcountry.库存资源.石材 + hcountry.回合生产.石材 + hcountry.回合消耗.石材,
		hcountry.库存资源.贝壳 + hcountry.回合生产.贝壳 + hcountry.回合消耗.贝壳 };
	return res;
}
int PLAYERMESSAGE::returnRealHumanValue() {
	int value = 0;
	for (int i = 0; i < unitContainer.size(); ++i) {
		if (unitContainer[i]->Test_kind() == 1) {
			if (unitContainer[i]->Test_mask() <= 8) {
				if (unitContainer[i]->Test_mask() == 5) value += 3;
				else if (unitContainer[i]->Test_mask() == 6 || unitContainer[i]->Test_mask() == 7) value += 4;
				else value += 1;
			}
			else {
				if (unitContainer[i]->Test_mask() == 9) {
					auto ping = dynamic_cast<主城工程队*>(unitContainer[i].get());
					if (ping)value += ping->GetNowHumans();
				}
				else if (unitContainer[i]->Test_mask() == 10) {
					auto ping = dynamic_cast<民房工程队*>(unitContainer[i].get());
					if (ping)value += ping->GetNowHumans();
				}
			}
		}
	}
	return value;
}
bool PLAYERMESSAGE::TestHouseExist() {
	bool is = false;
	for (int i = 0; i < unitContainer.size(); ++i) {
		if (unitContainer[i]->Test_kind() == 1 && (unitContainer[i]->Test_mask() == 9 || unitContainer[i]->Test_mask() == 10) ||
			unitContainer[i]->Test_kind() == 2 && (unitContainer[i]->Test_mask() == 1 || unitContainer[i]->Test_mask() == 2)) {
			is = true;
			break;
		}
	}
	return is;
}
bool PLAYERMESSAGE::TestGetMapBlocks(vector<vector<MAP>>& m) {
	int value = 0;
	vector<vector<bool>> visited(sets.returnMapmsg().MAPSIZEY, vector<bool>(sets.returnMapmsg().MAPSIZEX, false));
	int max = 0;
	for (int i = 0; i < 5; ++i)max += sets.returnEdtmsg().mapnum[i];
	for (int i = 0; i < unitContainer.size(); ++i) {
		if (unitContainer[i]->Test_kind() == 2 && (unitContainer[i]->Test_mask() == 1 || unitContainer[i]->Test_mask() == 2)) {
			for (int n = unitContainer[i]->return_unit().坐标.y - 1; n <= unitContainer[i]->return_unit().坐标.y + 1 && n < sets.returnMapmsg().MAPSIZEY; ++n) {
				if (n < 0)continue;
				for (int o = unitContainer[i]->return_unit().坐标.x - 1; o <= unitContainer[i]->return_unit().坐标.x + 1 && o < sets.returnMapmsg().MAPSIZEX; ++o) {
					if (o < 0)continue;
					MAPLOCK_GUARD;
					if (visited[n][o] || m[n][o].map_num == 6 || m[n][o].map_num == 0) continue;
					value++;
					visited[n][o] = true;
				}
			}
		}
	}
	if (value * 3 > max * 2)return true;
	else return false;
}
bool PLAYERMESSAGE::TestResLose() {
	if (numOfgame < 10) return false;
	if (hcountry.回合生产.食物 + hcountry.回合消耗.食物 + hcountry.库存资源.食物 < 0)return true;
	if (hcountry.回合生产.木材 + hcountry.回合消耗.木材 + hcountry.库存资源.木材 < 0)return true;
	if (hcountry.回合生产.石材 + hcountry.回合消耗.石材 + hcountry.库存资源.石材 < 0)return true;
	if (hcountry.回合生产.贝壳 + hcountry.回合消耗.贝壳 + hcountry.库存资源.贝壳 < 0)return true;
	return false;
}

void PLAYERMESSAGE::Save(ofstream& ofs, bool buildnot) const {
	ofs.write((const char*)&kind, sizeof(kind));
	ofs.write((const char*)&playerID, sizeof(playerID));
	ofs.write((const char*)&gm, sizeof(gm));

	size_t size = playerKIND.size();
	ofs.write((const char*)&size, sizeof(size));
	ofs.write(playerKIND.data(), size);

	hcountry.Save(ofs);

	if (buildnot) {
		size_t num = unitContainer.size();
		ofs.write((const char*)&num, sizeof(num));
		for (int i = 0; i < unitContainer.size(); ++i) {
			unit_archivedmsg uam;
			if (unitContainer[i]->return_unit().类功能.kind == "建筑") uam.kind = 1;
			else if (unitContainer[i]->return_unit().类功能.kind == "单位") uam.kind = 2;
			uam.unitnum = unitContainer[i]->return_unit().unit_num;
			uam.unitclass = unitContainer[i]->return_unit().等级;
			ofs.write((const char*)&uam, sizeof(uam));
			unitContainer[i]->return_unit().坐标.Save(ofs);
		}
		return;
	}

	size = 住房坐标.size();
	ofs.write((const char*)&size, sizeof(size));
	for (const HouseArea& av : 住房坐标) av.Save(ofs);

	size = 分配区块.size();
	ofs.write((const char*)&size, sizeof(size));
	for (const vector<bool>& i : 分配区块) {
		size_t sizes = i.size();
		ofs.write((const char*)&sizes, sizeof(sizes));
		for (const bool& j : i) {
			ofs.write((const char*)&j, sizeof(j));
		}
	}
	size = 公道.size();
	ofs.write((const char*)&size, sizeof(size));
	for (const vector<bool>& i : 公道) {
		size_t sizes = i.size();
		ofs.write((const char*)&sizes, sizeof(sizes));
		for (const bool& j : i) {
			ofs.write((const char*)&j, sizeof(j));
		}
	}
	size = 建造范围.size();
	ofs.write((const char*)&size, sizeof(size));
	for (const vector<CSC>& i : 建造范围) {
		size_t sizes = i.size();
		ofs.write((const char*)&sizes, sizeof(sizes));
		for (const CSC& j : i) j.Save(ofs);
	}
	size = 可视范围.size();
	ofs.write((const char*)&size, sizeof(size));
	for (const vector<VRS>& i : 可视范围) {
		size_t sizes = i.size();
		ofs.write((const char*)&sizes, sizeof(sizes));
		for (const VRS& j : i) j.Save(ofs);
	}

	size = unitContainer.size();
	ofs.write((const char*)&size, sizeof(size));
	for (int i = 0; i < size; ++i) unitContainer[i]->Save(ofs);
}
void PLAYERMESSAGE::Load(ifstream& ifs, bool buildnot) {
	ifs.read((char*)&playerID, sizeof(playerID));
	ifs.read((char*)&gm, sizeof(gm));

	size_t size;
	ifs.read((char*)&size, sizeof(size));
	playerKIND.resize(size);
	ifs.read(&playerKIND[0], size);
	hcountry.Load(ifs);

	if (buildnot) {
		{
			int x = sets.returnMapmsg().MAPSIZEX, y = sets.returnMapmsg().MAPSIZEY;
			for (int i = 0; i < y; ++i) {
				vector<VRS>v1;
				vector<CSC>v2;
				vector<bool>v3;
				for (int j = 0; j < x; ++j) {
					VRS v;
					CSC c;
					bool b = false;
					v1.emplace_back(v);
					v2.emplace_back(c);
					v3.emplace_back(b);
				}
				建造范围.emplace_back(v2);
				可视范围.emplace_back(v1);
				分配区块.emplace_back(v3);
			}
			//设置0号编队
			unitFmt uf = { 0 ,{},false,"",0,{} };
			单位编队.emplace_back(uf);

			sets.setBirthRBP(hcountry.主城坐标);
			hcountry.总人口 = {};
			hcountry.总单位 = {};
			hcountry.总建筑 = {};
		}

		if (sets.returnGamemsg().mode == 1) { hcountry.SetReses(); }

		ifs.read((char*)&size, sizeof(size));
		for (int i = 0; i < size; ++i) {
			unit_archivedmsg uam;
			ifs.read((char*)&uam, sizeof(uam));
			if (uam.kind == 1) {
				Build b = 建筑集[uam.unitnum - 1];
				ifs.read((char*)&b.坐标, sizeof(b.坐标));
				if (uam.unitnum == 1) {
					if (sets.returnGamemsg().mode == 1 && sets.returnEdtmsg().passmask == 3 && sets.returnSelfmask() == playerID)uam.unitclass = 4;
					unitContainer.emplace_back(make_shared<主城>(b, hcountry.FriendMask, uam.unitclass, hcountry));
				}
				else if (uam.unitnum == 2) {
					unitContainer.emplace_back(make_shared<民房>(b, hcountry.FriendMask, uam.unitclass, hcountry));
					hcountry.资源库存上限.木材 += 20;
					hcountry.资源库存上限.石材 += 20;
					hcountry.资源库存上限.贝壳 += 20;
					hcountry.资源库存上限.食物 += 20;
				}
				else if (uam.unitnum == 3) {
					unitContainer.emplace_back(make_shared<农田>(b, hcountry.FriendMask, uam.unitclass, hcountry));
					hcountry.资源库存上限.食物 += 20;
				}
				else if (uam.unitnum == 4) {
					unitContainer.emplace_back(make_shared<木匠坊>(b, hcountry.FriendMask, uam.unitclass, hcountry));
					hcountry.资源库存上限.木材 += 20;
				}
				else if (uam.unitnum == 5) {
					unitContainer.emplace_back(make_shared<采石场>(b, hcountry.FriendMask, uam.unitclass, hcountry));
					hcountry.资源库存上限.石材 += 20;
				}
				else if (uam.unitnum == 6) {
					unitContainer.emplace_back(make_shared<捕鱼坊>(b, hcountry.FriendMask, uam.unitclass, hcountry));
					hcountry.资源库存上限.食物 += 10;
					hcountry.资源库存上限.贝壳 += 10;
				}
				else if (uam.unitnum == 7) unitContainer.emplace_back(make_shared<兵营>(b, hcountry.FriendMask, uam.unitclass, hcountry));
				else if (uam.unitnum == 8) unitContainer.emplace_back(make_shared<军械厂>(b, hcountry.FriendMask, uam.unitclass, hcountry));
				else if (uam.unitnum == 9) unitContainer.emplace_back(make_shared<哨塔>(b, hcountry.FriendMask, uam.unitclass, hcountry));
				hcountry.总建筑.buildnum[uam.unitnum - 1]++;
				hcountry.总建筑.sum++;
			}
			else if (uam.kind == 2) {
				Army a = 单位集[uam.unitnum - 1];
				ifs.read((char*)&a.坐标, sizeof(a.坐标));
				if (uam.unitnum == 1) unitContainer.emplace_back(make_shared<民兵>(a, 0, hcountry.FriendMask));
				else if (uam.unitnum == 2) unitContainer.emplace_back(make_shared<士兵>(a, 0, hcountry.FriendMask));
				else if (uam.unitnum == 3) unitContainer.emplace_back(make_shared<骑兵>(a, 0, hcountry.FriendMask));
				else if (uam.unitnum == 4) unitContainer.emplace_back(make_shared<弓兵>(a, 0, hcountry.FriendMask));
				else if (uam.unitnum == 5) unitContainer.emplace_back(make_shared<工程队>(a, 0, hcountry.FriendMask));
				else if (uam.unitnum == 6) unitContainer.emplace_back(make_shared<攻城椎>(a, 0, hcountry.FriendMask));
				else if (uam.unitnum == 7) unitContainer.emplace_back(make_shared<攻城投石车>(a, 0, hcountry.FriendMask));
				else if (uam.unitnum == 8) unitContainer.emplace_back(make_shared<平民>(a, 0, hcountry.FriendMask));
				else if (uam.unitnum == 9) unitContainer.emplace_back(make_shared<主城工程队>(a, 0, hcountry.FriendMask));
				else if (uam.unitnum == 10) unitContainer.emplace_back(make_shared<民房工程队>(a, 0, hcountry.FriendMask));
				hcountry.总单位.armynum[uam.unitnum - 1]++;
				if (uam.unitnum == 8) {
					hcountry.总人口.上限++;
					hcountry.总人口.总数++;
					hcountry.总人口.空闲++;
				}
			}
		}
		if (sets.returnGamemsg().mode == 1) {
			hcountry.develop = sets.returnEdtmsg().playerBuildandUpgarde;
			SetHouse();
			bool seted = false;
			for (int i = 0; i < unitContainer.size(); ++i) {
				if (unitContainer[i]->Test_kind() == 2 && unitContainer[i]->Test_mask() == 1) {
					hcountry.buildedcity = true;
					hcountry.countrybuilded[0] = hcountry.countrybuilded[1] = true;
					hcountry.主城坐标 = unitContainer[i]->return_unit().坐标;
					sets.setMapmessage(hcountry.主城坐标);
					hcountry.FriendMask = playerID;
					seted = true;
					break;
				}
			}
			if (!seted) {
				for (int i = 0; i < unitContainer.size(); ++i) {
					if (unitContainer[i]->Test_kind() == 2) {
						sets.setMapmessage(unitContainer[i]->return_unit().坐标);
						hcountry.FriendMask = playerID;
						seted = true;
						break;
					}
				}
			}
		}
		return;
	}

	ifs.read((char*)&size, sizeof(size));
	住房坐标.resize(size);
	for (HouseArea& av : 住房坐标)av.Load(ifs);

	ifs.read((char*)&size, sizeof(size));
	分配区块.resize(size);
	for (vector<bool>& i : 分配区块) {
		size_t sizes;
		ifs.read((char*)&sizes, sizeof(sizes));
		i.resize(sizes);
		for (auto j : i) {
			bool val;
			ifs.read((char*)&val, sizeof(val));
			j = val;
		}
	}
	ifs.read((char*)&size, sizeof(size));
	公道.resize(size);
	for (vector<bool>& i : 公道) {
		size_t sizes;
		ifs.read((char*)&sizes, sizeof(sizes));
		i.resize(sizes);
		for (auto j : i) {
			bool val;
			ifs.read((char*)&val, sizeof(val));
			j = val;
		}
	}
	ifs.read((char*)&size, sizeof(size));
	建造范围.resize(size);
	for (vector<CSC>& i : 建造范围) {
		size_t sizes;
		ifs.read((char*)&sizes, sizeof(sizes));
		i.resize(sizes);
		for (CSC& j : i) j.Load(ifs);
	}
	ifs.read((char*)&size, sizeof(size));
	可视范围.resize(size);
	for (vector<VRS>& i : 可视范围) {
		size_t sizes;
		ifs.read((char*)&sizes, sizeof(sizes));
		i.resize(sizes);
		for (VRS& j : i) j.Load(ifs);
	}

	ifs.read((char*)&size, sizeof(size));
	for (int i = 0; i < size; ++i) {
		unit_archivedmsg uam;
		ifs.read((char*)&uam, sizeof(uam));
		if (uam.kind == 1) {
			if (uam.unitnum == 1) unitContainer.emplace_back(make_shared<主城>(ifs));
			else if (uam.unitnum == 2) unitContainer.emplace_back(make_shared<民房>(ifs));
			else if (uam.unitnum == 3) unitContainer.emplace_back(make_shared<农田>(ifs));
			else if (uam.unitnum == 4) unitContainer.emplace_back(make_shared<木匠坊>(ifs));
			else if (uam.unitnum == 5) unitContainer.emplace_back(make_shared<采石场>(ifs));
			else if (uam.unitnum == 6) unitContainer.emplace_back(make_shared<捕鱼坊>(ifs));
			else if (uam.unitnum == 7) unitContainer.emplace_back(make_shared<兵营>(ifs));
			else if (uam.unitnum == 8) unitContainer.emplace_back(make_shared<军械厂>(ifs));
			else if (uam.unitnum == 9) unitContainer.emplace_back(make_shared<哨塔>(ifs));
		}
		else if (uam.kind == 2) {
			if (uam.unitnum == 1) unitContainer.emplace_back(make_shared<民兵>(ifs));
			else if (uam.unitnum == 2) unitContainer.emplace_back(make_shared<士兵>(ifs));
			else if (uam.unitnum == 3) unitContainer.emplace_back(make_shared<骑兵>(ifs));
			else if (uam.unitnum == 4) unitContainer.emplace_back(make_shared<弓兵>(ifs));
			else if (uam.unitnum == 5) unitContainer.emplace_back(make_shared<工程队>(ifs));
			else if (uam.unitnum == 6) unitContainer.emplace_back(make_shared<攻城椎>(ifs));
			else if (uam.unitnum == 7) unitContainer.emplace_back(make_shared<攻城投石车>(ifs));
			else if (uam.unitnum == 8) unitContainer.emplace_back(make_shared<平民>(ifs));
			else if (uam.unitnum == 9) unitContainer.emplace_back(make_shared<主城工程队>(ifs));
			else if (uam.unitnum == 10) unitContainer.emplace_back(make_shared<民房工程队>(ifs));
		}
	}

}

void PLAYERMESSAGE::ClearResource(vector<vector<MAP>>& m) {}



//全图感知//有一些坐标汇总处理还是有些问题
RBP FULLIMAGEFEEL::retsummaprOfdtc(int num, RBP rbp, vector<vector<MAP>>& m, vector<HouseArea>& 住房坐标, vector<vector<VRS>>& 可视范围, HCountry& hcountry, vector<vector<bool>>& vis) {
	vector<RBP>mapr;
	mapr.emplace_back(rbp);
	int pom = 0;
	while (pom < mapr.size()) {
		for (int i = mapr[pom].y - 2; i <= mapr[pom].y + 2 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = mapr[pom].x - 2; j <= mapr[pom].x + 2 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				if (vis[i][j])continue;
				if (可视范围[i][j].vised) {
					bool b = false;
					for (int _n = 0; _n < 住房坐标.size(); ++_n) {
						if (abs(住房坐标[_n].msg.house.x - j) <= 10 && abs(住房坐标[_n].msg.house.y - i) <= 10) {
							b = true;
							break;
						}
					}
					if (b)continue;
					MAPLOCK_GUARD;
					if (m[i][j].map_num == num) {
						vis[i][j] = true;
						RBP r = { j,i,0 };
						mapr.emplace_back(r);
					}
				}
			}
		}
		pom++;
	}
	long x = 0, y = 0;
	for (RBP r : mapr) {
		x += r.x;
		y += r.y;
	}
	x /= mapr.size();
	y /= mapr.size();
	int n = mapr.size();
	return { x,y,n };
}
RBP FULLIMAGEFEEL::retsummaprOfvic(int num, RBP rbp, vector<vector<MAP>>& m, vector<HouseArea>& 住房坐标, vector<vector<VRS>>& 可视范围, HCountry& hcountry, vector<vector<bool>>& vis) {
	vector<RBP>mapr;
	mapr.emplace_back(rbp);
	int pom = 0;
	while (pom < mapr.size()) {
		for (int i = mapr[pom].y - 2; i <= mapr[pom].y + 2 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = mapr[pom].x - 2; j <= mapr[pom].x + 2 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				if (vis[i][j])continue;
				if (可视范围[i][j].vised) {
					bool b = false;
					for (int _n = 0; _n < 住房坐标.size(); ++_n) {
						if (abs(住房坐标[_n].msg.house.x - j) > 10 && abs(住房坐标[_n].msg.house.y - i) > 10) {
							b = true;
							break;
						}
					}
					if (b)continue;
					if (m[i][j].map_num == num) {
						vis[i][j] = true;
						RBP r = { j,i,0 };
						mapr.emplace_back(r);
					}
				}
			}
		}
		pom++;
	}
	long x = 0, y = 0;
	for (RBP r : mapr) {
		x += r.x;
		y += r.y;
	}
	x /= mapr.size();
	y /= mapr.size();
	int n = mapr.size();
	return { x,y,n };
}
acAndValue FULLIMAGEFEEL::retsumemsg(int num, RBP rbp, vector<vector<MAP>>& m, vector<vector<VRS>>& 可视范围, Mapmsg& 全图记忆, HCountry& hcountry, vector<vector<bool>>& vis, int fri) {//这里有问题
	acAndValue acv;
	vector<RBP>erbp;
	erbp.emplace_back(rbp);
	int pom = 0;
	vis[rbp.y][rbp.x] = true;
	while (pom < erbp.size()) {
		for (int i = erbp[pom].y - 2; i <= erbp[pom].y + 2 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = erbp[pom].x - 2; j <= erbp[pom].x + 2 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				if (vis[i][j])continue;
				MAPLOCK_GUARD;
				if (((m[i][j].army_num != 0 && 可视范围[i][j].visit) || m[i][j].build_num != 0) && !sets.testCampTrue(m[i][j].fri, fri)) {
					for (int n = 0; n < 全图记忆.emsg.size(); ++n) {
						if (m[i][j].fri == 全图记忆.emsg[n].fri) {
							if (m[i][j].army_num == 8 || m[i][j].army_num == 1) {
								全图记忆.emsg[n].light_army++;
								if (m[i][j].army_num == 8)acv.value += 0.4;
								else if (m[i][j].army_num == 1)acv.value += 1;
							}
							else if (m[i][j].army_num == 2 || m[i][j].army_num == 3 || m[i][j].army_num == 4 || m[i][j].army_num == 5) {
								全图记忆.emsg[n].middle_army++;
								if (m[i][j].army_num == 2)acv.value += 2;
								else if (m[i][j].army_num == 3)acv.value += 2.7;
								else if (m[i][j].army_num == 4)acv.value += 1.8;
								else if (m[i][j].army_num == 5)acv.value += 2.4;
							}
							else if (m[i][j].army_num == 6 || m[i][j].army_num == 7) {
								全图记忆.emsg[n].heavy_army++;
								if (m[i][j].army_num == 6)acv.value += 5;
								else if (m[i][j].army_num == 7)acv.value += 4.3;
							}
							else if (m[i][j].build_num == 1) {
								全图记忆.emsg[n].house_build++;
								acv.value += 6;
							}
							else if (m[i][j].build_num == 2) {
								全图记忆.emsg[n].house_build++;
								acv.value += 3.0;
							}
							else if (m[i][j].build_num == 3 || m[i][j].build_num == 4 || m[i][j].build_num == 5 || m[i][j].build_num == 6) {
								全图记忆.emsg[n].eco_build++;
								acv.value += 2.5;
							}
							else if (m[i][j].build_num == 7 || m[i][j].build_num == 8) {
								全图记忆.emsg[n].mal_build++;
								acv.value += 3.6;
							}
							else if (m[i][j].build_num == 9) {
								全图记忆.emsg[n].dif_build++;
								acv.value += 4.8;
							}
							vis[i][j] = true;
							RBP r = { j,i,0 };
							erbp.emplace_back(r);
						}
					}
				}
			}
		}
		pom++;
	}
	long x = 0, y = 0;
	for (RBP r : erbp) {
		x += r.x;
		y += r.y;
	}
	x /= erbp.size();
	y /= erbp.size();
	int n = erbp.size();
	acv.ac = { x,y,n };
	//计算该坐标威胁值
	acv.dangerlevel = 1 - getDistance(hcountry.主城坐标, acv.ac) / (sets.returnMapmsg().MAPSIZEX + sets.returnMapmsg().MAPSIZEY);//以后再考虑设置一个范围直达1
	return acv;
}
void FULLIMAGEFEEL::lookingMap(vector<vector<MAP>>& m, vector<HouseArea>& 住房坐标, vector<vector<VRS>>& 可视范围, Mapmsg& msg, HCountry& hcountry, int fri) {
	{
		for (int i = 0; i < msg.emsg.size(); ++i) msg.emsg[i].acv.clear();
		msg.P.clear();
		msg.F.clear();
		msg.M.clear();
		msg.R.clear();
	}
	vector<vector<bool>>visM(sets.returnMapmsg().MAPSIZEY, vector<bool>(sets.returnMapmsg().MAPSIZEX, false));
	vector<vector<bool>>visE(sets.returnMapmsg().MAPSIZEY, vector<bool>(sets.returnMapmsg().MAPSIZEX, false));
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			//检测敌方单位建筑
			if (可视范围[i][j].vised) {
				MAPLOCK_UNIQUE;
				if (m[i][j].fri && (m[i][j].army_num != 0 || m[i][j].build_num != 0) && !sets.testCampTrue(m[i][j].fri, fri) && !visE[i][j]) {
					bool br = false;
					for (int n = 0; n < msg.emsg.size(); ++n) {
						if (m[i][j].fri == msg.emsg[n].fri) {
							br = true;
							break;
						}
					}
					MAPUNLOCK;
					if (!br) {
						EIM eim;
						eim.fri = m[i][j].fri;
						msg.emsg.emplace_back(eim);
					}
					for (int n = 0; n < msg.emsg.size(); ++n) {
						MAPLOCK_UNIQUE;
						if (m[i][j].fri == msg.emsg[n].fri) {
							if (m[i][j].army_num == 1)msg.emsg[n].light_army++;
							else if (m[i][j].army_num == 2 || m[i][j].army_num == 4)msg.emsg[n].middle_army++;
							else if (m[i][j].army_num == 3 || m[i][j].army_num == 6 || m[i][j].army_num == 7)msg.emsg[n].heavy_army++;
							else if (m[i][j].build_num == 2)msg.emsg[n].house_build++;
							else if (m[i][j].build_num == 3 || m[i][j].build_num == 4 || m[i][j].build_num == 5 || m[i][j].build_num == 6)msg.emsg[n].eco_build++;
							else if (m[i][j].build_num == 7 || m[i][j].build_num == 8)msg.emsg[n].mal_build++;
							else if (m[i][j].build_num == 9)msg.emsg[n].dif_build++;
							MAPUNLOCK;
							msg.emsg[n].acv.emplace_back(retsumemsg(m[i][j].fri, { j,i,0 }, m, 可视范围, msg, hcountry, visE, fri));
							break;
						}
						else MAPUNLOCK;
					}
				}
				else MAPUNLOCK;
			}
			visE[i][j] = true;
			if (visM[i][j])continue;
			visM[i][j] = true;
			//检测特殊地形
			if (可视范围[i][j].vised) {
				bool b = false;
				for (int _n = 0; _n < 住房坐标.size(); ++_n) {
					if (abs(住房坐标[_n].msg.house.x - j) <= 10 && abs(住房坐标[_n].msg.house.y - i) <= 10) {
						b = true;
						break;
					}
				}
				//处理远端特殊区块
				MAPLOCK_UNIQUE;
				if (!b) {
					if (hcountry.explore % 10 && m[i][j].map_num == 1) {
						MAPUNLOCK;
						RBP r = retsummaprOfdtc(m[i][j].map_num, { j,i,0 }, m, 住房坐标, 可视范围, hcountry, visM);
						msg.P.emplace_back(r);
					}
					else if (hcountry.explore / 10 % 10 && m[i][j].map_num == 2) {
						MAPUNLOCK;
						RBP r = retsummaprOfdtc(m[i][j].map_num, { j,i,0 }, m, 住房坐标, 可视范围, hcountry, visM);
						msg.F.emplace_back(r);
					}
					else if (hcountry.explore / 100 % 10 && m[i][j].map_num == 3) {
						MAPUNLOCK;
						RBP r = retsummaprOfdtc(m[i][j].map_num, { j,i,0 }, m, 住房坐标, 可视范围, hcountry, visM);
						msg.M.emplace_back(r);
					}
					else if (hcountry.explore / 1000 % 10 && m[i][j].map_num == 4) {
						MAPUNLOCK;
						RBP r = retsummaprOfdtc(m[i][j].map_num, { j,i,0 }, m, 住房坐标, 可视范围, hcountry, visM);
						msg.R.emplace_back(r);
					}
					else MAPUNLOCK;
				}
				//处理近端特殊区块
				else {
					if (hcountry.explore % 10 && m[i][j].map_num == 1) {
						MAPUNLOCK;
						RBP r = retsummaprOfvic(m[i][j].map_num, { j,i,0 }, m, 住房坐标, 可视范围, hcountry, visM);
						msg.P.emplace_back(r);
					}
					else if (hcountry.explore / 10 % 10 && m[i][j].map_num == 2) {
						MAPUNLOCK;
						RBP r = retsummaprOfvic(m[i][j].map_num, { j,i,0 }, m, 住房坐标, 可视范围, hcountry, visM);
						msg.F.emplace_back(r);
					}
					else if (hcountry.explore / 100 % 10 && m[i][j].map_num == 3) {
						MAPUNLOCK;
						RBP r = retsummaprOfvic(m[i][j].map_num, { j,i,0 }, m, 住房坐标, 可视范围, hcountry, visM);
						msg.M.emplace_back(r);
					}
					else if (hcountry.explore / 1000 % 10 && m[i][j].map_num == 4) {
						MAPUNLOCK;
						RBP r = retsummaprOfvic(m[i][j].map_num, { j,i,0 }, m, 住房坐标, 可视范围, hcountry, visM);
						msg.R.emplace_back(r);
					}
					else MAPUNLOCK;
				}
			}
		}
	}
	hcountry.explore = 0;
}
//遭遇战统计玩家建筑群坐标
RBP FULLIMAGEFEEL::GetEnemyBuildingsRBP(vector<vector<MAP>>& m, RBP rbp, vector<vector<bool>>& vis, int fri) {
	vector<RBP>rbps = {};
	rbps.emplace_back(rbp);
	vis[rbp.y][rbp.x] = true;
	int mask = 0;
	while (mask <= rbps.size() - 1) {
		for (int i = mask; i < rbps.size(); ++i) {
			for (int j = rbps[i].y - 1; j <= rbps[i].y + 1 && j < sets.returnMapmsg().MAPSIZEY; ++j) {
				if (j < 0)continue;
				for (int k = rbps[i].x - 1; k <= rbps[i].x + 1 && k < sets.returnMapmsg().MAPSIZEX; ++k) {
					if (k < 0)continue;
					if (vis[j][k])continue;
					if (equalRBP(rbps[i], { k,j,0 }))continue;
					MAPLOCK_GUARD;
					if (!sets.testCampTrue(fri, m[j][k].fri) && m[j][k].fri == rbp.num && (m[j][k].build_num || m[j][k].army_num)) {
						RBP rbp = { k,j,0 };
						rbps.emplace_back(rbp);
						vis[j][k] = true;
					}
				}
			}
		}
		mask++;
	}
	RBP target = {};
	for (RBP rbp : rbps) {
		target.x += rbp.x;
		target.y += rbp.y;
	}
	target.x /= rbps.size();
	target.y /= rbps.size();
	target.num = rbps.size();
	return target;
}
void FULLIMAGEFEEL::lookingMap(vector<vector<MAP>>& m, Mapmsg& msg, int fri) {
	vector<vector<bool>>visited(sets.returnMapmsg().MAPSIZEY, vector<bool>(sets.returnMapmsg().MAPSIZEX, false));
	for (int i = 0; i < msg.emsg.size(); ++i) msg.emsg[i].acv.clear();
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			if (visited[i][j])continue;
			visited[i][j] = true;
			MAPLOCK_UNIQUE;
			if (!sets.testCampTrue(fri, m[i][j].fri) && (m[i][j].build_num || m[i][j].army_num)) {
				MAPUNLOCK;
				RBP rbp = GetEnemyBuildingsRBP(m, { j,i,m[i][j].fri }, visited, fri);
				bool push = false;
				MAPLOCK_GUARD;
				for (int k = 0; k < msg.emsg.size(); ++k) {
					if (msg.emsg[k].fri == m[i][j].fri) {
						acAndValue acv = { rbp ,rbp.num,0 };
						msg.emsg[k].acv.emplace_back(acv);
						push = true;
						break;
					}
				}
				if (!push) {
					EIM eim;
					eim.fri = m[i][j].fri;
					acAndValue acv = { rbp ,rbp.num,0 };
					eim.acv.emplace_back(acv);
					msg.emsg.emplace_back(eim);
				}
			}
			else MAPUNLOCK;
		}
	}
}



RBP CALL_ENEMY::GetTargetRBP(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, int fri) {
	RBP rbp = {};
	srand((unsigned)time(NULL));
	while (rbp.num == -1) {
		rbp.x = rand() % sets.returnMapmsg().MAPSIZEX;
		rbp.y = rand() % sets.returnMapmsg().MAPSIZEY;
		rbp.num = 0;
		MAPLOCK_GUARD;
		if (m[rbp.y][rbp.x].map_num == 6 || m[rbp.y][rbp.x].map_num == 0)continue;
		if (m[rbp.y][rbp.x].fri != 0 || (m[rbp.y][rbp.x].army_num != 0 || m[rbp.y][rbp.x].build_num != 0))continue;
		for (int i = 0; i < players.size(); ++i) {
			if (!sets.testCampTrue(players[i]->returnfri(), fri)) {
				if (!players[i]->TestCallPlace(rbp))
					rbp.num = -1;
				break;
			}
		}
	}
	return rbp;
}
void CALL_ENEMY::CallUnit(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<shared_ptr<PLAYERMESSAGE>>& players, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, Mapmsg& msg, int fri) {
	if (sets.returnGamemsg().mode == 2 && hcountry.总单位.sum > 10 * GameLevel)return;
	if (sets.returnGamemsg().mode == 2 && numOfgame < 30 - 10 * (GameLevel - 1))return;
	if (sets.returnGamemsg().mode == 2) {
		if (numOfgame >= 60 - 10 * GameLevel && numOfgame < 100 - 10 * GameLevel)GameStage = 2;
		else if (numOfgame >= 100 - 10 * GameLevel && numOfgame < 130 - 10 * GameLevel)GameStage = 3;
		else if (numOfgame >= 130 - 10 * GameLevel && numOfgame < 160 - 10 * GameLevel)GameStage = 4;
		else if (numOfgame >= 160 - 10 * GameLevel)GameStage = 5;
	}
	else if (sets.returnGamemsg().mode == 1) {
		if (numOfgame >= 30 && numOfgame < 50)GameStage = 2;
		else if (numOfgame >= 50 && numOfgame < 80)GameStage = 3;
		else if (numOfgame >= 80 && numOfgame < 120)GameStage = 4;
		else if (numOfgame >= 120)GameStage = 5;
	}
	if (numOfgame % 5 == 1) {
		int i = unitCallList.place[GameStage - 1][0] + rand() % unitCallList.place[GameStage - 1][1];
		RBP target = {};
		if (msg.emsg.empty())return;
		for (const acAndValue& acv : msg.emsg[rand() % msg.emsg.size()].acv) {
			if (acv.value > target.num) {
				target = acv.ac;
				target.num = acv.value;
			}
		}
		if (target.num == -1)return;
		for (int n : unitCallList.armylist[i]) {
			Army a = 单位集[n - 1];
			a.坐标 = GetTargetRBP(m, players, fri);
			hcountry.总单位.armynum[n - 1]++;
			if (n == 1)units.emplace_back(make_shared<民兵>(a, m, target, fri, true));
			else if (n == 2)units.emplace_back(make_shared<士兵>(a, m, target, fri, true));
			else if (n == 3)units.emplace_back(make_shared<骑兵>(a, m, target, fri, true));
			else if (n == 4)units.emplace_back(make_shared<弓兵>(a, m, target, fri, true));
			else if (n == 6)units.emplace_back(make_shared<攻城椎>(a, m, target, fri, true));
			else if (n == 7)units.emplace_back(make_shared<攻城投石车>(a, m, target, fri, true));
		}
	}
}
void CALL_ENEMY::SaveGS(ofstream& ofs)const {
	ofs.write((const char*)&GameStage, sizeof(GameStage));
	ofs.write((const char*)&GameLevel, sizeof(GameLevel));
}
void CALL_ENEMY::LoadGS(ifstream& ifs) {
	ifs.read((char*)&GameStage, sizeof(GameStage));
	ifs.read((char*)&GameLevel, sizeof(GameLevel));
}



double TRAINARMYS::ButtleState(vector<vector<VRS>>& lked, Mapmsg& mapmsg, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& uf) {
	BATTLESITUATIONASSESSOR assessor;
	assessor.setmsg(hcountry.资源库存上限);
	vector<BATTLESITUATIONASSESSOR::EnemyPosition> enemyPositions;
	for (int i = 0; i < mapmsg.emsg.size(); ++i) {
		for (acAndValue& acv : mapmsg.emsg[i].acv) {
			BATTLESITUATIONASSESSOR::EnemyPosition ep = { acv.ac.x,acv.ac.y,acv.value,acv.dangerlevel };
			enemyPositions.emplace_back(ep);
		}
	}
	BATTLESITUATIONASSESSOR::Resources myResources = {
		//资源现有库存量
	   hcountry.库存资源.食物,
	   hcountry.库存资源.木材,
	   hcountry.库存资源.石材,
	   hcountry.库存资源.贝壳,
	   //资源回合生产消耗和
	   hcountry.回合生产.食物 - abs(hcountry.回合消耗.食物),
	   hcountry.回合生产.木材 - abs(hcountry.回合消耗.木材),
	   hcountry.回合生产.石材 - abs(hcountry.回合消耗.石材),
	   hcountry.回合生产.贝壳 - abs(hcountry.回合消耗.贝壳),
	};
	double sumValueOfdeftower = 0;
	for (int i = 0; i < units.size(); ++i) {
		if (units[i]->return_unit().类功能.kind == "建筑") {
			if (units[i]->return_unit().unit_num == 7 || units[i]->return_unit().unit_num == 8)sumValueOfdeftower += 3.6;
			else if (units[i]->return_unit().unit_num == 9)sumValueOfdeftower += 4.8;
		}
	}
	double sumValueOfgarUnit = 0;
	for (unitFmt uf : uf) {
		if (uf.kind != "进攻")
			sumValueOfgarUnit += uf.value;
	}
	double sumValueOfattackUnit = 0;
	for (unitFmt uf : uf) {
		if (uf.kind == "进攻")
			sumValueOfattackUnit += uf.value;
	}
	BATTLESITUATIONASSESSOR::DefenseInfo myDefense = {
		sumValueOfdeftower,     // defenseTowersValue
		sumValueOfgarUnit,    // garrisonUnitsValue
		sumValueOfattackUnit,     // attackSquadsValue    // // avgSquadStrength
	};
	auto result = assessor.assessSituation(enemyPositions, 3, myResources, myDefense);
	return result.value;
}
void TRAINARMYS::choiceut(vector<vector<MAP>>& m, vector<vector<VRS>>& lked, vector<HouseArea>& houserbp, Mapmsg& mapmsg, HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& uf) {
	if (trainning)return;
	if (!maxexp)return;
	if (hcountry.总建筑.buildnum[6] == 0)return;
	int armys = 0;
	for (int i = 0; i < uf.size(); ++i) {
		for (int j = 0; j < uf[i].armymsg.size(); ++j) {
			if (uf[i].armymsg[j].armynum < 5 || uf[i].armymsg[j].armynum == 8)armys += 1;
			else if (uf[i].armymsg[j].armynum == 5)armys += 3;
			else if (uf[i].armymsg[j].armynum < 8)armys += 4;
			else armys += 3;
		}
	}
	Resource res = {};
	res.食物 = hcountry.回合生产.食物 + hcountry.回合消耗.食物;
	res.木材 = hcountry.回合生产.木材 + hcountry.回合消耗.木材;
	res.石材 = hcountry.回合生产.石材 + hcountry.回合消耗.石材;
	res.贝壳 = hcountry.回合生产.贝壳 + hcountry.回合消耗.贝壳;
	int arr[2] = {};
	for (int i = 0; i < uf.size(); ++i) {
		if (uf[i].kind == "进攻")arr[0]++;
		else if (uf[i].kind == "防守")arr[1]++;
	}
	if (res.食物 >= 20 && res.木材 >= 20 && res.石材 >= 20 && res.贝壳 >= 20) {
		int mask = uf[uf.size() - 1].teammask + 1;
		if (arr[1] * 8 < houserbp.size()) {
			vector<int>list = ut.defendmanslist[rand() % ut.defendmanslist.size()];
			for (int n : list) {
				unitmsg utt;
				utt.armynum = n;
				utt.teammask = uf[uf.size() - 1].teammask + 1;
				if (n == 1)utt.name = "民兵";
				else if (n == 2)utt.name = "士兵";
				else if (n == 3)utt.name = "骑兵";
				else if (n == 4)utt.name = "弓兵";
				else if (n == 6)utt.name = "攻城椎";
				else if (n == 7)utt.name = "攻城投石车";
				待训列表.push(utt);
			}
			trainning = true;
			unitFmt uft = { mask,{},false,"防守",0,list,{0,0,-1} };
			uf.emplace_back(uft);
		}
		else if (arr[0] * 2 < arr[1]) {
			vector<int>list = ut.attacklist[rand() % ut.attacklist.size()];
			for (int n : list) {
				unitmsg utt;
				utt.armynum = n;
				utt.teammask = uf[uf.size() - 1].teammask + 1;
				if (n == 1)utt.name = "民兵";
				else if (n == 2)utt.name = "士兵";
				else if (n == 3)utt.name = "骑兵";
				else if (n == 4)utt.name = "弓兵";
				else if (n == 6)utt.name = "攻城椎";
				else if (n == 7)utt.name = "攻城投石车";
				待训列表.push(utt);
			}
			trainning = true;
			unitFmt uft = { mask,{},false,"进攻",0,list,{0,0,-1} };
			uf.emplace_back(uft);
		}
	}
}
void TRAINARMYS::choiceutOfexp(HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	if (trainning)return;
	if ((maxexp + 1) * 60 > hcountry.总单位.armynum[7])return;
	if (maxexp >= hcountry.总单位.maxarmynum[0])return;
	unitmsg utt;
	utt.armynum = 1;
	utt.teammask = 0;
	utt.name = "民兵";
	待训列表.push(utt);
	maxexp++;
	trainning = true;
}
void TRAINARMYS::chioceutOfeng(HCountry& hcountry, vector<shared_ptr<UNIT>>& units, vector<unitFmt>& uf) {
	if (trainning)return;
	if ((maxeng + 1) * 160 > hcountry.总单位.armynum[7])return;
	if (maxeng >= hcountry.总单位.maxarmynum[1])return;
	if (!hcountry.总建筑.buildnum[7])return;
	unitmsg utt;
	utt.armynum = 5;
	utt.teammask = 0;
	utt.name = "工程队";
	待训列表.push(utt);
	maxeng++;
	trainning = true;
}
void TRAINARMYS::locattast(vector<shared_ptr<UNIT>>& units) {
	if (待训列表.empty()) { trainning = false; return; }
	bool b = false, br = false;
	for (auto& u : units) {
		if (待训列表.empty()) { trainning = false; return; }
		if (u->return_unit().类功能.kind == "建筑" && (u->return_unit().unit_num == 1 ||
			u->return_unit().unit_num == 7 || u->return_unit().unit_num == 8)) {
			if (待训列表.front().armynum != 1 && u->return_unit().unit_num == 1)continue;
			if (待训列表.front().armynum <= 4 && u->return_unit().unit_num == 8)continue;
			if ((待训列表.front().armynum == 5 || 待训列表.front().armynum == 6 || 待训列表.front().armynum == 7) && u->return_unit().unit_num != 8)continue;
			if ((待训列表.front().armynum == 3 || 待训列表.front().armynum == 4 ||
				待训列表.front().armynum == 6 || 待训列表.front().armynum == 7) && u->return_unit().等级 < 2)continue;
			if ((待训列表.front().armynum == 4 || 待训列表.front().armynum == 7) && u->return_unit().等级 < 3)continue;
			auto ping = dynamic_cast<TRAIN*>(u.get());
			if (ping->returnAQ()) {
				br = true;
				continue;
			}
			if (ping != nullptr)ping->addTrain(待训列表.front());
			待训列表.pop();
			b = true;
		}
	}
	if (!b && !br) {
		if (待训列表.front().armynum == 1 && 待训列表.front().teammask == 0)maxexp--;
		if (待训列表.front().armynum == 5)maxeng--;
		待训列表.pop();
	}
}

void TRAINARMYS::Train(HCountry& hcountry, vector<shared_ptr<UNIT>>& units) {
	int humans = hcountry.总人口.劳作 + hcountry.总人口.空闲;
	if (humans <= 0)return;
	vector<int>masks = {};
	for (int i = 0; i < units.size(); ++i) {
		if (units[i]->Test_kind() == 2 && (units[i]->Test_mask() == 7 || units[i]->Test_mask() == 8) && !(units[i]->FindStation("等待") || units[i]->FindStation("单位训练"))) {
			if (humans <= 0)break;
			auto ping = dynamic_cast<TRAIN*>(units[i].get());
			if (ping) {
				if (units[i]->Test_mask() == 7) {
					int mask = rand() % (units[i]->return_unit().等级 + 1) + 1;
					unitmsg utt;
					utt.armynum = mask;
					if (mask == 1)utt.name = "民兵";
					else if (mask == 2)utt.name = "士兵";
					else if (mask == 3)utt.name = "骑兵";
					else if (mask == 4)utt.name = "弓兵";
					ping->addTrain(utt);
					humans--;
				}
				else if (units[i]->Test_mask() == 8 && humans - 4 >= 0) {
					if (units[i]->return_unit().等级 == 2) {
						int mask = rand() % (units[i]->return_unit().等级 + 1) + 1;
						unitmsg utt;
						utt.armynum = mask;
						utt.name = "攻城椎";
						ping->addTrain(utt);
						humans -= 4;
					}
					else if (units[i]->return_unit().等级 == 3) {
						int mask = rand() % 2 + 1;
						unitmsg utt;
						utt.armynum = mask;
						if (mask == 1)utt.name = "攻城椎";
						else if (mask == 2)utt.name = "攻城投石车";
						ping->addTrain(utt);
						humans -= 4;
					}
				}
			}
		}
	}
}

void TRAINARMYS::Save(ofstream& ofs) const {
	ofs.write((const char*)&maxexp, sizeof(maxexp));
	ofs.write((const char*)&maxeng, sizeof(maxeng));
	ofs.write((const char*)&numOftrain, sizeof(numOftrain));

	queue<unitmsg>qt = 待训列表;
	size_t size = qt.size();
	ofs.write((const char*)&size, sizeof(size));
	for (int i = 0; i < size; ++i) {
		qt.front().Save(ofs);
		qt.pop();
	}
}
void TRAINARMYS::Load(ifstream& ifs) {
	ifs.read((char*)&maxexp, sizeof(maxexp));
	ifs.read((char*)&maxeng, sizeof(maxeng));
	ifs.read((char*)&numOftrain, sizeof(numOftrain));

	size_t size;
	ifs.read((char*)&size, sizeof(size));
	for (int i = 0; i < size; ++i) {
		unitmsg um;
		um.Load(ifs);
		待训列表.push(um);
	}
}



//初始化玩家数据
PLAYER_AI::PLAYER_AI(ifstream& ifs, bool buildnot) {
	ifs.read((char*)&gamekind, sizeof(gamekind));
	Load(ifs, buildnot);
	kind = 2;
}
PLAYER_AI::PLAYER_AI(vector<vector<MAP>>& m, int ID, int fri) {
	setID(ID);
	setKIND("人机");
	hcountry.FriendMask = fri;
	kind = 2;
	gamekind = 1;

	int x = m[0].size(), y = m.size();
	for (int i = 0; i < y; ++i) {
		vector<VRS>v1;
		vector<CSC>v2;
		vector<bool>v3;
		for (int j = 0; j < x; ++j) {
			VRS v = {};
			if (sets.returnGamemsg().WarFog == 1)v = { true,true };
			CSC c = {};
			bool b = false;
			v1.emplace_back(v);
			v2.emplace_back(c);
			v3.emplace_back(b);
		}
		建造范围.emplace_back(v2);
		可视范围.emplace_back(v1);
		分配区块.emplace_back(v3);
	}
	//设置0号编队
	unitFmt uf = { 0 ,{},false,"",0,{},{},{} };
	单位编队.emplace_back(uf);
	//设置人机发展模式（单民房群落）
	hcountry.mode = 1;
	setBuildingNum(diflevel);

	hcountry.主城坐标 = RandomBrithPlace(m);
}
PLAYER_AI::PLAYER_AI(vector<vector<MAP>>& m, int ID, int fri, RBP brithplace) {
	setID(ID);
	setKIND("人机");
	hcountry.FriendMask = fri;
	kind = 2;
	gamekind = 1;

	int x = m[0].size(), y = m.size();
	for (int i = 0; i < y; ++i) {
		vector<VRS>v1;
		vector<CSC>v2;
		vector<bool>v3;
		for (int j = 0; j < x; ++j) {
			VRS v = {};
			if (sets.returnGamemsg().WarFog == 1)v = { true,true };
			CSC c = {};
			bool b = false;
			v1.emplace_back(v);
			v2.emplace_back(c);
			v3.emplace_back(b);
		}
		建造范围.emplace_back(v2);
		可视范围.emplace_back(v1);
		分配区块.emplace_back(v3);
	}
	//设置0号编队
	unitFmt uf = { 0 ,{},false,"",0,{} };
	单位编队.emplace_back(uf);
	//设置人机发展模式（单民房群落）
	hcountry.mode = 1;
	setBuildingNum(diflevel);

	if (brithplace.num != -1) {
		hcountry.主城坐标 = brithplace;
		InGame(m, brithplace);
	}
	else hcountry.主城坐标 = RandomBrithPlace(m);
}
PLAYER_AI::PLAYER_AI(vector<vector<MAP>>& m, int ID, int fri, bool Creation) {
	setID(ID);
	setKIND("人机");
	hcountry.FriendMask = fri;
	kind = 2;
	gamekind = 3;

	int x = m[0].size(), y = m.size();
	for (int i = 0; i < y; ++i) {
		vector<VRS>v1;
		vector<CSC>v2;
		vector<bool>v3;
		for (int j = 0; j < x; ++j) {
			VRS v;
			CSC c;
			bool b = false;
			v1.emplace_back(v);
			v2.emplace_back(c);
			v3.emplace_back(b);
		}
		建造范围.emplace_back(v2);
		可视范围.emplace_back(v1);
		分配区块.emplace_back(v3);
	}
	//设置0号编队
	unitFmt uf = { 0 ,{},false,"",0,{} };
	单位编队.emplace_back(uf);
}
PLAYER_AI::PLAYER_AI(int ID, int fri) {
	setID(ID);
	setKIND("人机");
	hcountry.FriendMask = fri;
	kind = 2;
	gamekind = 2;
}
void PLAYER_AI::createNewPlayer(vector<vector<MAP>>& m, SDL_Renderer* rend) {
	int x = m[0].size(), y = m.size();
	for (int i = 0; i < y; ++i) {
		vector<VRS>v1;
		vector<CSC>v2;
		vector<bool>v3;
		for (int j = 0; j < x; ++j) {
			VRS v;
			CSC c;
			bool b = false;
			v1.emplace_back(v);
			v2.emplace_back(c);
			v3.emplace_back(b);
		}
		建造范围.emplace_back(v2);
		可视范围.emplace_back(v1);
		分配区块.emplace_back(v3);
	}
	//设置0号编队
	unitFmt uf = { 0 ,{},false,"",0,{} };
	单位编队.emplace_back(uf);
	//设置人机发展模式（单民房群落）
	hcountry.mode = 1;
	setBuildingNum(diflevel);

	EIM eim;
	eim.fri = -1;
	全图记忆.emsg.emplace_back(eim);

	hcountry.主城坐标 = RandomBrithPlace(m);
}
//外部调用
void PLAYER_AI::play(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers, vector<shared_ptr<PLAYERMESSAGE>>& players, SDL_Renderer* rend, int& ID) {
	if (ID != playerID)return;
	if (gm + 1 == numOfgame) {
		std::lock_guard<std::mutex>lock(Lock);
		gm++;
		FlashResurgence();
		ResurgenceCivilian();
		FlashMags(m, 0);
		{

			lookingMap(m, 住房坐标, 可视范围, 全图记忆, hcountry, playerID);
			choiceutOfexp(hcountry, unitContainer);//训练民兵、侦察兵
			chioceutOfeng(hcountry, unitContainer, 单位编队);//训练工程队
			locattast(unitContainer);//将上面检测入队的单位寻找建筑训练
		}
		for (int i = unitContainer.size() - 1; i >= 0; --i) {
			if (i > unitContainer.size() - 1)continue;
			if (unitContainer[i]->FindStation("删除") || unitContainer[i]->FindStation("遣散"))continue;
			auto ping = dynamic_cast<BEMACHINE*>(unitContainer[i].get());
			if (ping != nullptr) {
				if (ping->return_unit().类功能.kind == "单位" && ping->return_unit().unit_num != 5 ||
					ping->return_unit().类功能.kind == "建筑" && (ping->return_unit().unit_num == 7 ||
						ping->return_unit().unit_num == 8 || ping->return_unit().unit_num == 9))
					ping->Decision(m, 建造范围, 可视范围, 住房坐标, 分配区块, hcountry, 全图记忆, unitContainer, 单位编队, 公道, players);
				else if (ping->return_unit().unit_num == 5 && ping->return_unit().类功能.kind == "单位")
					ping->Decision(m, rivers, 建造范围, 可视范围, 住房坐标, 分配区块, hcountry, unitContainer, 单位编队, 公道, players);
				else ping->Decision(m, 建造范围, 可视范围, 住房坐标, 分配区块, hcountry, 全图记忆, unitContainer, 单位编队, 公道);
			}
		}
		hcountry.回合生产 = hcountry.回合消耗 = { 0,0,0,0 };
		for (int i = unitContainer.size() - 1; i >= 0; --i) {
			if (unitContainer[i]->FindStation("删除") || unitContainer[i]->FindStation("遣散"))continue;
			auto ping = dynamic_cast<RESOURCEUSER*>(unitContainer[i].get());
			if (ping != nullptr)ping->used_Res(m, hcountry);
		}
		DelUnit(m);

		hcountry.建造点数 = 2;
	}
}
//正常人机对战人机
void PLAYER_AI::play(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers, vector<shared_ptr<PLAYERMESSAGE>>& players, int& ID) {
	if (ID != playerID)return;
	if (gm + 1 == numOfgame) {
		gm++;
		FlashResurgence();
		ResurgenceCivilian();
		FlashMags(m, 0);
		{
			TestDelTeam(unitContainer);
			lookingMap(m, 住房坐标, 可视范围, 全图记忆, hcountry, playerID);
			TestTeamsStation(m, unitContainer);//设置编队成员行动
			choiceutOfexp(hcountry, unitContainer);//训练民兵、侦察兵
			chioceutOfeng(hcountry, unitContainer, 单位编队);//训练工程队
			choiceut(m, 可视范围, 住房坐标, 全图记忆, hcountry, unitContainer, 单位编队);//训练编队
			std::lock_guard<std::mutex>lock(Lock);
			locattast(unitContainer);//将上面检测入队的单位寻找建筑训练
		}
		for (int i = unitContainer.size() - 1; i >= 0; --i) {
			SDL_Delay(15);
			std::lock_guard<std::mutex>lock(Lock);
			if (i > unitContainer.size() - 1)continue;
			if (unitContainer[i]->FindStation("删除") || unitContainer[i]->FindStation("遣散"))continue;
			auto ping = dynamic_cast<BEMACHINE*>(unitContainer[i].get());
			if (ping != nullptr) {
				if (ping->return_unit().类功能.kind == "单位" && ping->return_unit().unit_num != 5 ||
					ping->return_unit().类功能.kind == "建筑" && (ping->return_unit().unit_num == 7 ||
						ping->return_unit().unit_num == 8 || ping->return_unit().unit_num == 9))
					ping->Decision(m, 建造范围, 可视范围, 住房坐标, 分配区块, hcountry, 全图记忆, unitContainer, 单位编队, 公道, players);
				else if (ping->return_unit().unit_num == 5 && ping->Test_kind() == 1)
					ping->Decision(m, rivers, 建造范围, 可视范围, 住房坐标, 分配区块, hcountry, 全图记忆, unitContainer, 单位编队, 公道, players);
				else ping->Decision(m, 建造范围, 可视范围, 住房坐标, 分配区块, hcountry, 全图记忆, unitContainer, 单位编队, 公道);
			}
		}
		hcountry.回合生产 = hcountry.回合消耗 = { 0,0,0,0 };
		for (int i = unitContainer.size() - 1; i >= 0; --i) {
			std::lock_guard<std::mutex>lock(Lock);
			if (i > unitContainer.size() - 1)continue;
			if (unitContainer[i]->FindStation("删除") || unitContainer[i]->FindStation("遣散"))continue;
			auto ping = dynamic_cast<RESOURCEUSER*>(unitContainer[i].get());
			if (ping != nullptr)ping->used_Res(m, hcountry);
		}
		hcountry.总人口.劳作 = hcountry.总人口.空闲 = 0;
		for (int i = unitContainer.size() - 1; i >= 0; --i) {
			std::lock_guard<std::mutex>lock(Lock);
			if (i > unitContainer.size() - 1)continue;
			if (unitContainer[i]->Test_kind() == 1 && unitContainer[i]->Test_mask() == 8) {
				if (unitContainer[i]->FindStation("休息"))hcountry.总人口.空闲++;
				else if (unitContainer[i]->FindStation("采集"))hcountry.总人口.劳作++;
			}
		}
		DelUnit(m);

		if (sets.testCampTrue(playerID, sets.returnSelfmask()) && sets.returnGamemsg().WarFog != 1)FlashMags(m, -1);
		hcountry.建造点数 = 2;

		ID++;
	}
}
//关卡对战不可发展人机
void PLAYER_AI::play(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, int& ID) {
	if (ID != playerID)return;
	if (gm + 1 == numOfgame) {
		gm++;
		lookingMap(m, 全图记忆, playerID);
		FlashResurgence();
		ResurgenceCivilian();
		FlashMags(m, 0);
		{
			std::lock_guard<std::mutex>lock(Lock);
			Train(hcountry, unitContainer);
		}
		for (int i = unitContainer.size() - 1; i >= 0; --i) {
			SDL_Delay(15);
			std::lock_guard<std::mutex>lock(Lock);
			if (i > unitContainer.size() - 1)continue;
			if (unitContainer[i]->FindStation("删除") || unitContainer[i]->FindStation("遣散"))continue;
			auto ping = dynamic_cast<BEMACHINE*>(unitContainer[i].get());
			if (ping != nullptr) {
				if (unitContainer[i]->Test_kind() == 2 || (unitContainer[i]->Test_kind() == 1 && unitContainer[i]->Test_mask() >= 8)) {
					if (ping->return_unit().类功能.kind == "单位" && ping->return_unit().unit_num != 5 ||
						ping->return_unit().类功能.kind == "建筑" && (ping->return_unit().unit_num == 7 ||
							ping->return_unit().unit_num == 8 || ping->return_unit().unit_num == 9))
						ping->Decision(m, 建造范围, 可视范围, 住房坐标, 分配区块, hcountry, 全图记忆, unitContainer, 单位编队, 公道, players);
					else ping->Decision(m, 建造范围, 可视范围, 住房坐标, 分配区块, hcountry, 全图记忆, unitContainer, 单位编队, 公道);
				}
				else { ping->Decision(m, players, 全图记忆); }
			}
		}
		hcountry.回合生产 = hcountry.回合消耗 = { 0,0,0,0 };
		for (int i = unitContainer.size() - 1; i >= 0; --i) {
			std::lock_guard<std::mutex>lock(Lock);
			if (i > unitContainer.size() - 1)continue;
			if (unitContainer[i]->FindStation("删除") || unitContainer[i]->FindStation("遣散"))continue;
			auto ping = dynamic_cast<RESOURCEUSER*>(unitContainer[i].get());
			if (ping != nullptr)ping->used_Res(m, hcountry);
		}
		hcountry.总人口.劳作 = hcountry.总人口.空闲 = 0;
		for (int i = unitContainer.size() - 1; i >= 0; --i) {
			std::lock_guard<std::mutex>lock(Lock);
			if (i > unitContainer.size() - 1)continue;
			if (unitContainer[i]->Test_kind() == 1 && unitContainer[i]->Test_mask() == 8) {
				if (unitContainer[i]->FindStation("休息"))hcountry.总人口.空闲++;
				else if (unitContainer[i]->FindStation("采集"))hcountry.总人口.劳作++;
			}
		}
		DelUnit(m);
		ID++;
	}
}
//遭遇战等不可发展且无建筑人机
void PLAYER_AI::play(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, int& ID, bool nocity) {
	if (ID != playerID)return;
	if (gm + 1 == numOfgame) {
		hcountry.总单位.sum = 0;
		for (int i = 0; i < 10; ++i)hcountry.总单位.sum += hcountry.总单位.armynum[i];
		lookingMap(m, 全图记忆, playerID); 
		{
			std::lock_guard<std::mutex>lock(Lock);
			CallUnit(m, 可视范围, players, hcountry, unitContainer, 全图记忆, playerID);
		}
		gm++;
		for (int i = unitContainer.size() - 1; i >= 0; --i) {
			SDL_Delay(15);
			std::lock_guard<std::mutex>lock(Lock);
			if (i > unitContainer.size() - 1)continue;
			if (unitContainer[i]->FindStation("删除"))continue;
			auto ping = dynamic_cast<BEMACHINE*>(unitContainer[i].get());
			if (ping != nullptr) {
				ping->Decision(m, players, 全图记忆);
			}
		}
		for (int i = unitContainer.size() - 1; i >= 0; --i) {
			std::lock_guard<std::mutex>lock(Lock);
			if (i > unitContainer.size() - 1)continue;
			if (unitContainer[i]->FindStation("删除")) {
				if (unitContainer[i]->return_unit().类功能.kind == "单位") {
					hcountry.总单位.armynum[unitContainer[i]->return_unit().unit_num - 1]--;
					bool b = false;
					for (auto& u : unitContainer) {
						if (equalRBP(u->return_unit().坐标, unitContainer[i]->return_unit().坐标) &&
							u->return_unit().name != unitContainer[i]->return_unit().name) {
							b = true;
							break;
						}
					}
					unitContainer[i]->ClearMapMsg(m, 可视范围, hcountry, unitContainer);
					unitContainer[i]->DestroyMsgRes();
					unitContainer.erase(unitContainer.begin() + i);
					continue;
				}
			}
		}
		ID++;
	}
}

void PLAYER_AI::printmsg(SDL_Renderer* rend, bool close) {
	PrintBasicmsg(rend, hcountry, playerKIND == "玩家" ? u8"玩家" : u8"人机");
	PrintUnitsmsg(rend, hcountry, close);
}
void PLAYER_AI::FlashMags(vector<vector<MAP>>& m, int num)  {
	std::lock_guard<std::mutex>lock(Lock);
	if (num == -1) {
		vector<RBP>rbps = {};
		for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
			for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
				建造范围[i][j].humanhouse = false;
				建造范围[i][j].otherbuild = false;
				可视范围[i][j].visit = false;
				MAPLOCK_GUARD;
				if (m[i][j].fri == playerID) {
					RBP rbp = { j,i,0 };
					rbps.emplace_back(rbp);
				}
			}
		}
		for (int i = 0; i < unitContainer.size(); ++i) {
			if (!unitContainer[i]->FindStation("休息") && !unitContainer[i]->FindStation("驻扎") &&
				!unitContainer[i]->FindStation("工作") && !unitContainer[i]->FindStation("训练")) {
				bool have = false;
				if (unitContainer[i]->return_unit().类功能.kind == "单位") {
					MAPLOCK_GUARD;
					m[unitContainer[i]->return_unit().坐标.y][unitContainer[i]->return_unit().坐标.x].army_num = unitContainer[i]->return_unit().unit_num;
					m[unitContainer[i]->return_unit().坐标.y][unitContainer[i]->return_unit().坐标.x].fri = playerID;
					have = true;
				}
				else {
					MAPLOCK_GUARD;
					m[unitContainer[i]->return_unit().坐标.y][unitContainer[i]->return_unit().坐标.x].build_num = unitContainer[i]->return_unit().unit_num;
					m[unitContainer[i]->return_unit().坐标.y][unitContainer[i]->return_unit().坐标.x].fri = playerID;
					have = true;
				}
				if (have) {
					for (int n = 0; n < rbps.size(); ++n) {
						if (equalRBP(rbps[n], unitContainer[i]->return_unit().坐标)) {
							rbps.erase(rbps.begin() + n);
							break;
						}
					}
				}
			}
		}
		if (!rbps.empty()) {
			for (RBP& r : rbps) {
				MAPLOCK_GUARD;
				m[r.y][r.x].fri = 0;
				m[r.y][r.x].army_num = 0;
				m[r.y][r.x].build_num = 0;
			}
		}
		for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
			for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
				MAPLOCK_GUARD;
				if ((m[i][j].build_num != 0) && m[i][j].fri == playerID) {
					for (int k = i - 2; k <= i + 2 && k < sets.returnMapmsg().MAPSIZEY; ++k) {
						if (k < 0)continue;
						for (int l = j - 2; l <= j + 2 && l < sets.returnMapmsg().MAPSIZEX; ++l) {
							if (l < 0)continue;
							if (m[i][j].build_num <= 2) {
								建造范围[k][l].humanhouse = true;
								建造范围[k][l].otherbuild = true;
							}
							else 建造范围[k][l].humanhouse = true;
							if ((abs(k - i) > 1 || abs(l - j) > 1) && m[i][j].build_num < 9)continue;
							else {
								可视范围[k][l].visit = true;
								可视范围[k][l].vised = true;
							}
						}
					}
				}
				if ((m[i][j].army_num != 0) && m[i][j].fri == playerID) {
					for (int k = i - 2; k <= i + 2 && k < sets.returnMapmsg().MAPSIZEY; ++k) {
						if (k < 0)continue;
						for (int l = j - 2; l <= j + 2 && l < sets.returnMapmsg().MAPSIZEX; ++l) {
							if (l < 0)continue;
							if ((abs(k - i) > 1 || abs(l - j) > 1) && m[i][j].army_num != 4)continue;
							else {
								可视范围[k][l].visit = true;
								可视范围[k][l].vised = true;
							}
						}
					}
				}
			}
		}
	}
	if (sets.returnGamemsg().mode == 1) {
		//刷新单位在地图上的标识
		{
			vector<RBP>rbps = {};
			for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
				for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
					MAPLOCK_GUARD;
					if (m[i][j].fri == playerID) {
						RBP rbp = { j,i,0 };
						rbps.emplace_back(rbp);
					}
				}
			}
			for (int i = 0; i < unitContainer.size(); ++i) {
				if (!unitContainer[i]->FindStation("休息") && !unitContainer[i]->FindStation("驻扎") &&
					!unitContainer[i]->FindStation("工作") && !unitContainer[i]->FindStation("训练")) {
					bool have = false;
					if (unitContainer[i]->return_unit().类功能.kind == "单位") {
						MAPLOCK_GUARD;
						m[unitContainer[i]->return_unit().坐标.y][unitContainer[i]->return_unit().坐标.x].army_num = unitContainer[i]->return_unit().unit_num;
						m[unitContainer[i]->return_unit().坐标.y][unitContainer[i]->return_unit().坐标.x].fri = playerID;
						have = true;
					}
					else {
						MAPLOCK_GUARD;
						m[unitContainer[i]->return_unit().坐标.y][unitContainer[i]->return_unit().坐标.x].build_num = unitContainer[i]->return_unit().unit_num;
						m[unitContainer[i]->return_unit().坐标.y][unitContainer[i]->return_unit().坐标.x].fri = playerID;
						have = true;
					}
					if (have) {
						for (int n = 0; n < rbps.size(); ++n) {
							if (equalRBP(rbps[n], unitContainer[i]->return_unit().坐标)) {
								rbps.erase(rbps.begin() + n);
								break;
							}
						}
					}
				}
			}
			if (!rbps.empty()) {
				for (RBP& r : rbps) {
					MAPLOCK_GUARD;
					m[r.y][r.x].fri = 0;
					m[r.y][r.x].army_num = 0;
					m[r.y][r.x].build_num = 0;
				}
			}
		}
		if (住房坐标.empty() && hcountry.总建筑.buildnum[0] + hcountry.总建筑.buildnum[1]) {
			GETNEWHOUSERBP gethouse = {};
			for (int i = 0; i < unitContainer.size(); ++i) {
				if (unitContainer[i]->Test_kind() == 2 && unitContainer[i]->Test_mask() <= 2) {
					bool br = false;
					for (int n = 0; n < 住房坐标.size(); ++n) {
						if (equalRBP(unitContainer[i]->return_unit().坐标, 住房坐标[n].msg.house)) {
							br = true;
							break;
						}
					}
					if (br)continue;
					HouseArea H;
					H.msg.house = unitContainer[i]->return_unit().坐标;
					住房坐标.emplace_back(H);
					gethouse.pushOfhouse(m, unitContainer[i]->return_unit().坐标, 住房坐标, 分配区块);
				}
			}
		}
	}
	else if (num == 0) {
		//刷新单位在地图上的标识
		//刷新地图内可建造建筑范围和视野
		if (sets.returnGamemsg().WarFog != 1) {
			vector<RBP>rbps = {};
			for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
				for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
					建造范围[i][j].humanhouse = false;
					建造范围[i][j].otherbuild = false;
					可视范围[i][j].visit = false;
					MAPLOCK_GUARD;
					if (m[i][j].fri == playerID) {
						RBP rbp = { j,i,0 };
						rbps.emplace_back(rbp);
					}
				}
			}
			for (int i = 0; i < unitContainer.size(); ++i) {
				if (!unitContainer[i]->FindStation("休息") && !unitContainer[i]->FindStation("驻扎") &&
					!unitContainer[i]->FindStation("工作") && !unitContainer[i]->FindStation("训练")) {
					bool have = false;
					if (unitContainer[i]->return_unit().类功能.kind == "单位") {
						MAPLOCK_GUARD;
						m[unitContainer[i]->return_unit().坐标.y][unitContainer[i]->return_unit().坐标.x].army_num = unitContainer[i]->return_unit().unit_num;
						m[unitContainer[i]->return_unit().坐标.y][unitContainer[i]->return_unit().坐标.x].fri = playerID;
						have = true;
					}
					else {
						MAPLOCK_GUARD;
						m[unitContainer[i]->return_unit().坐标.y][unitContainer[i]->return_unit().坐标.x].build_num = unitContainer[i]->return_unit().unit_num;
						m[unitContainer[i]->return_unit().坐标.y][unitContainer[i]->return_unit().坐标.x].fri = playerID;
						have = true;
					}
					if (have) {
						for (int n = 0; n < rbps.size(); ++n) {
							if (equalRBP(rbps[n], unitContainer[i]->return_unit().坐标)) {
								rbps.erase(rbps.begin() + n);
								break;
							}
						}
					}
				}
			}
			if (!rbps.empty()) {
				for (RBP& r : rbps) {
					MAPLOCK_GUARD;
					m[r.y][r.x].fri = 0;
					m[r.y][r.x].army_num = 0;
					m[r.y][r.x].build_num = 0;
				}
			}
			for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
				for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
					MAPLOCK_GUARD;
					if ((m[i][j].build_num != 0) && m[i][j].fri == playerID) {
						for (int k = i - 2; k <= i + 2 && k < sets.returnMapmsg().MAPSIZEY; ++k) {
							if (k < 0)continue;
							for (int l = j - 2; l <= j + 2 && l < sets.returnMapmsg().MAPSIZEX; ++l) {
								if (l < 0)continue;
								if (m[i][j].build_num <= 2) {
									建造范围[k][l].humanhouse = true;
									建造范围[k][l].otherbuild = true;
								}
								else 建造范围[k][l].humanhouse = true;
								if ((abs(k - i) > 1 || abs(l - j) > 1) && m[i][j].build_num < 9)continue;
								else {
									可视范围[k][l].visit = true;
									可视范围[k][l].vised = true;
								}
							}
						}
					}
					if ((m[i][j].army_num != 0) && m[i][j].fri == playerID) {
						for (int k = i - 2; k <= i + 2 && k < sets.returnMapmsg().MAPSIZEY; ++k) {
							if (k < 0)continue;
							for (int l = j - 2; l <= j + 2 && l < sets.returnMapmsg().MAPSIZEX; ++l) {
								if (l < 0)continue;
								if ((abs(k - i) > 1 || abs(l - j) > 1) && m[i][j].army_num != 4)continue;
								else {
									可视范围[k][l].visit = true;
									可视范围[k][l].vised = true;
								}
							}
						}
					}
				}
			}
		}
		else {
			vector<RBP>rbps = {};
			for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
				for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
					建造范围[i][j].humanhouse = false;
					建造范围[i][j].otherbuild = false;
					MAPLOCK_GUARD;
					if (m[i][j].fri == playerID) {
						RBP rbp = { j,i,0 };
						rbps.emplace_back(rbp);
					}
				}
			}
			for (int i = 0; i < unitContainer.size(); ++i) {
				if (!unitContainer[i]->FindStation("休息") && !unitContainer[i]->FindStation("驻扎") &&
					!unitContainer[i]->FindStation("工作") && !unitContainer[i]->FindStation("训练")) {
					bool have = false;
					if (unitContainer[i]->return_unit().类功能.kind == "单位") {
						MAPLOCK_GUARD;
						m[unitContainer[i]->return_unit().坐标.y][unitContainer[i]->return_unit().坐标.x].army_num = unitContainer[i]->return_unit().unit_num;
						m[unitContainer[i]->return_unit().坐标.y][unitContainer[i]->return_unit().坐标.x].fri = playerID;
						have = true;
					}
					else {
						MAPLOCK_GUARD;
						m[unitContainer[i]->return_unit().坐标.y][unitContainer[i]->return_unit().坐标.x].build_num = unitContainer[i]->return_unit().unit_num;
						m[unitContainer[i]->return_unit().坐标.y][unitContainer[i]->return_unit().坐标.x].fri = playerID;
						have = true;
					}
					if (have) {
						for (int n = 0; n < rbps.size(); ++n) {
							if (equalRBP(rbps[n], unitContainer[i]->return_unit().坐标)) {
								rbps.erase(rbps.begin() + n);
								break;
							}
						}
					}
				}
			}
			if (!rbps.empty()) {
				for (RBP& r : rbps) {
					MAPLOCK_GUARD;
					m[r.y][r.x].fri = 0;
					m[r.y][r.x].army_num = 0;
					m[r.y][r.x].build_num = 0;
				}
			}
			for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
				for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
					MAPLOCK_GUARD;
					if ((m[i][j].build_num != 0) && m[i][j].fri == playerID) {
						for (int k = i - 2; k <= i + 2 && k < sets.returnMapmsg().MAPSIZEY; ++k) {
							if (k < 0)continue;
							for (int l = j - 2; l <= j + 2 && l < sets.returnMapmsg().MAPSIZEX; ++l) {
								if (l < 0)continue;
								if (m[i][j].build_num <= 2) {
									建造范围[k][l].humanhouse = true;
									建造范围[k][l].otherbuild = true;
								}
								else 建造范围[k][l].humanhouse = true;
							}
						}
					}
				}
			}
		}
		//追加民房间官道数量
		{
			for (int i = 公道.size(); i < 住房坐标.size(); ++i) {
				vector<bool>b(住房坐标.size(), false);
				公道.emplace_back(b);
			}
			for (int i = 0; i < 公道.size(); ++i) {
				for (int j = 公道[i].size(); j < 住房坐标.size(); ++j) {
					bool b = false;
					公道[i].emplace_back(b);
				}
			}
		}
		//给战场态势中的单位因素加价值
		for (unitFmt& uf : 单位编队) {
			double sumValue = 0;
			for (unitmsg um : uf.armymsg) {
				if (um.armynum == 8)sumValue += 0.4;
				else if (um.armynum == 1)sumValue += 1;
				else if (um.armynum == 2)sumValue += 2;
				else if (um.armynum == 3)sumValue += 2.7;
				else if (um.armynum == 4)sumValue += 1.8;
				else if (um.armynum == 6)sumValue += 5;
				else if (um.armynum == 7)sumValue += 4.3;
			}
			uf.value = sumValue;
		}
		//设置编队行进大方向//勉强能用就行，等以后有精力了再好好做//做了，不能用:(
		for (unitFmt& uf : 单位编队) {
			if (uf.teammask == 0)continue;
			if (uf.kind == "进攻") {
				RBP rbp = setGatherrbp(m, uf.集合坐标);
				if (rbp.num != -1) { uf.集合坐标 = rbp; }
			}
			else if (uf.kind == "防守" && uf.集合坐标.num != 2) uf.目的坐标 = GetSroundRBPs(m);
		}
		//住房坐标数据统计
		for (int i = 0; i < 住房坐标.size(); ++i) {
			int b = 0, mb = 0;
			for (int j = 0; j < 住房坐标[i].msg.area.size(); ++j) {
				MAPLOCK_GUARD;
				if (m[住房坐标[i].msg.area[j].y][住房坐标[i].msg.area[j].x].build_num != 0 && m[住房坐标[i].msg.area[j].y][住房坐标[i].msg.area[j].x].fri == playerID)
					b++;
				if ((m[住房坐标[i].msg.area[j].y][住房坐标[i].msg.area[j].x].build_num == 7 || m[住房坐标[i].msg.area[j].y][住房坐标[i].msg.area[j].x].build_num == 8 ||
					m[住房坐标[i].msg.area[j].y][住房坐标[i].msg.area[j].x].build_num == 9) && m[住房坐标[i].msg.area[j].y][住房坐标[i].msg.area[j].x].fri == playerID)
					mb++;
			}
			住房坐标[i].msg.build = b;
		}
		//统计单位数据
		hcountry.总建筑.sum = 0;
		for (auto& u : unitContainer) { if (u->return_unit().类功能.kind == "建筑") hcountry.总建筑.sum++; }
		//给没有属性的单位赋值为待命
		for (auto& u : unitContainer) { if (u->return_unit().类功能.whattodo.empty())u->AddStation("待命"); }
		//给民居结构体刷新数据
		Resource rp = { 0,0,0,0 };
		for (int i = 0; i < 住房坐标.size(); ++i) {
			for (RBP rbp : 住房坐标[i].msg.area) {
				MAPLOCK_GUARD;
				if (m[rbp.y][rbp.x].map_num == 1)rp.食物++;
				else if (m[rbp.y][rbp.x].map_num == 2)rp.木材++;
				else if (m[rbp.y][rbp.x].map_num == 3)rp.石材++;
				else if (m[rbp.y][rbp.x].map_num == 4)rp.贝壳++;
				if (m[rbp.y][rbp.x].buildingmsg.downOfbuild)return;
			}
		}
		int reskind = (rp.食物 > rp.木材) ? (rp.木材 > rp.石材 ? (rp.石材 > rp.贝壳 ? 4 : 3) : (rp.木材 > rp.贝壳 ? 4 : 2)) :
			(rp.食物 > rp.石材 ? (rp.石材 > rp.贝壳 ? 4 : 3) : (rp.食物 > rp.贝壳 ? 4 : 1));
		for (int i = 0; i < 住房坐标.size(); ++i) {
			住房坐标[i].msg.timer++;
			if (住房坐标[i].msg.packup)continue;
			住房坐标[i].FlashMsg();
			for (RBP r : 住房坐标[i].msg.area) {
				MAPLOCK_GUARD;
				if (!(m[r.y][r.x].map_num == 3 && m[r.y][r.x].mapmsg.D_Mountain)) 住房坐标[i].msg.areavalues[m[r.y][r.x].map_num - 1]++;
				if (m[r.y][r.x].army_num < 8 || m[r.y][r.x].build_num) {
					if (m[r.y][r.x].build_num) {
						住房坐标[i].msg.build++;
						if (m[r.y][r.x].build_num == 9) {
							for (int n = 0; n < unitContainer.size(); ++n) {
								if (unitContainer[n]->Test_kind() == 2 && unitContainer[n]->Test_mask() == m[r.y][r.x].build_num && unitContainer[n]->Test_rbp(r)) {
									住房坐标[i].def.dbuilding++;
									break;
								}
							}
						}
					}
					if (m[r.y][r.x].army_num == 1) {
						for (int n = 0; n < unitContainer.size(); ++n) {
							if (unitContainer[n]->Test_kind() == 1 && unitContainer[n]->Test_mask() == m[r.y][r.x].army_num && unitContainer[n]->Test_rbp(r)) {
								住房坐标[i].def.armys[0]++;
								break;
							}
						}
					}
					else if (m[r.y][r.x].army_num == 2 || m[r.y][r.x].army_num == 3 || m[r.y][r.x].army_num == 4) {
						for (int n = 0; n < unitContainer.size(); ++n) {
							if (unitContainer[n]->Test_kind() == 1 && unitContainer[n]->Test_mask() == m[r.y][r.x].army_num && unitContainer[n]->Test_rbp(r)) {
								住房坐标[i].def.armys[1]++;
								break;
							}
						}
					}
					else if (m[r.y][r.x].army_num == 6 || m[r.y][r.x].army_num == 7) {
						for (int n = 0; n < unitContainer.size(); ++n) {
							if (unitContainer[n]->Test_kind() == 1 && unitContainer[n]->Test_mask() == m[r.y][r.x].army_num && unitContainer[n]->Test_rbp(r)) {
								住房坐标[i].def.armys[2]++;
								break;
							}
						}
					}
				}
				if (m[r.y][r.x].buildingmsg.downOfbuild && m[r.y][r.x].buildingmsg.frimask == playerID)住房坐标[i].msg.build++;
			}
			if (住房坐标[i].msg.housekind == 0) {
				if (住房坐标[i].msg.areavalues[0] * 2 > 住房坐标[i].msg.area.size())住房坐标[i].msg.housekind = 1;
				else if (住房坐标[i].msg.areavalues[1] * 2 > 住房坐标[i].msg.area.size())住房坐标[i].msg.housekind = 2;
				else if (住房坐标[i].msg.areavalues[2] * 2 > 住房坐标[i].msg.area.size())住房坐标[i].msg.housekind = 3;
				else if (住房坐标[i].msg.areavalues[3] * 2 > 住房坐标[i].msg.area.size())住房坐标[i].msg.housekind = 4;
				else if (住房坐标[i].msg.areavalues[4] * 5 > 住房坐标[i].msg.area.size() * 2)住房坐标[i].msg.housekind = 5;
				else 住房坐标[i].msg.housekind = 6;
				for (int n = 0; n < unitContainer.size(); ++n) {
					if (unitContainer[n]->Test_rbp(住房坐标[i].msg.house) && unitContainer[n]->Test_kind() == 2 && unitContainer[n]->Test_mask() == 1) {
						住房坐标[i].msg.housekind = 10;
						break;
					}
				}
			}
			住房坐标[i].def.value = 住房坐标[i].def.armys[0] + 住房坐标[i].def.armys[1] * 3 + 住房坐标[i].def.armys[2] * 5 + 住房坐标[i].def.dbuilding * 10 + 住房坐标[i].def.tbuilding * 4;
		}
		//统计劳动采集平民数量
		hcountry.总人口.劳作 = 0;
		for (int i = 0; i < unitContainer.size(); ++i) {
			if (unitContainer[i]->Test_kind() == 1 && unitContainer[i]->Test_mask() == 8 && (unitContainer[i]->FindStation("采集") || unitContainer[i]->FindStation("赴工")))
				hcountry.总人口.劳作++;
		}
		//刷新侦察兵
		maxeng = maxexp = 0;
		for (int i = 0; i < 单位编队[0].armymsg.size(); ++i) {
			if (单位编队[0].armymsg[i].armynum == 1)maxexp++;
			else if (单位编队[0].armymsg[i].armynum == 5)maxeng++;
		}
		//刷新基地附近的敌军坐标集
		hcountry.defence.clear();
		for (int i = 0; i < unitContainer.size(); ++i) {
			if (unitContainer[i]->Test_kind() == 2 && unitContainer[i]->return_unit().血量 < unitContainer[i]->return_unit().上限血量) {
				RBP r = unitContainer[i]->return_unit().坐标;
				for (int j = r.y - 3; j <= r.y + 3 && j<sets.returnMapmsg().MAPSIZEY; ++j) {
					if (j < 0)continue;
					for (int k = r.x - 3; k <= r.x + 3 && k<sets.returnMapmsg().MAPSIZEX; ++k) {
						if (k < 0)continue;
						if (equalRBP({ k,j,0 }, r))continue;
						MAPLOCK_GUARD;
						if (m[j][k].fri && !sets.testCampTrue(m[j][k].fri, sets.returnSelfmask())) {
							RBP rbp = { k,j,0 };
							bool br = false;
							for (RBP& rt : hcountry.defence) {
								if (equalRBP(rt, rbp)) {
									br = true;
									break;
								}
							}
							if(!br) hcountry.defence.emplace_back(rbp);
						}
					}
				}
			}
		}
	}
}
void PLAYER_AI::TestTeamsStation(vector<vector<MAP>>& m, vector<shared_ptr<UNIT>>& units) {
	if (numOfgame % 50 == 0) { for (unitFmt& uf : 单位编队)if (uf.kind == "防守") { uf.kind = "进攻"; uf.目的坐标.clear(); uf.集合坐标 = {}; } }
	ASTAR astar = {};
	astar.setfri(playerID);
	if (sets.testCampTrue(playerID, sets.returnSelfmask())) {
		vector<RBP>masks = sets.chatbar.GetToPlaces();
		vector<int>teammasks = {};
		for (int i = 0; i < 单位编队.size();++i) { if (单位编队[i].kind == "进攻" && 单位编队[i].目的坐标.empty()) { teammasks.emplace_back(i); } }
		for (int i = masks.size() - 1; i >= 0; --i) {
			MAPLOCK_UNIQUE;
			if (m[masks[i].y][masks[i].y].map_num == 0 || m[masks[i].y][masks[i].y].map_num == 6) {
				MAPUNLOCK;
				masks.erase(masks.begin() + i);
				continue;
			}
			else MAPUNLOCK;
			if (astar.AStar_Search(0, m, 可视范围, hcountry.主城坐标, masks[i]).empty()) { masks.erase(masks.begin() + i); }
		}
		for (int i = masks.size() - 1; i >= 0; --i) {
			if (masks[i].num == 1) {
				if (!teammasks.empty()) {
					int n = rand() % teammasks.size();
					单位编队[n].目的坐标.clear();
					单位编队[n].目的坐标.emplace_back(masks[i]);
					单位编队[n].集合坐标.num = 1;
					int arr[7] = { 0 };
					for (int k = 0; k < 单位编队[n].armymsg.size(); ++k) {
						std::lock_guard<std::mutex>lock(Lock);
						for (int l = 0; l < units.size(); ++l) {
							if (units[l]->Test_kind() == 1 && units[l]->Test_name(单位编队[n].armymsg[k].name)) {
								arr[units[l]->return_unit().unit_num - 1]++;
								break;
							}
						}
					}
					{
						string str = "已派遣一支包含";
						bool emp = false;
						for (int a = 0; a < 7; ++a) {
							if (arr[a]) {
								if (a == 0)str += to_string(arr[a]) + " 民兵 ";
								else if (a == 1)str += to_string(arr[a]) + " 士兵 ";
								else if (a == 2)str += to_string(arr[a]) + " 骑兵 ";
								else if (a == 3)str += to_string(arr[a]) + " 弓兵 ";
								else if (a == 5)str += to_string(arr[a]) + " 攻城椎 ";
								else if (a == 6)str += to_string(arr[a]) + " 攻城投石车 ";
								emp = true;
							}
						}
						if(emp)str += "的编队协助进攻坐标点(" + to_string(masks[i].x) + "," + to_string(masks[i].y) + ")";
						else str += "空的编队协助进攻坐标点(" + to_string(masks[i].x) + "," + to_string(masks[i].y) + ")";
						sets.chatbar.PushChar(str, 3, playerID, masks[i]);
					}
					teammasks.erase(teammasks.begin() + n);
				}
				masks.erase(masks.begin() + i);
			}
		}
		teammasks.clear();
		for (int i = 0; i < 单位编队.size(); ++i) { if (单位编队[i].kind == "防守" && 单位编队[i].集合坐标.num != 2) { teammasks.emplace_back(i); } }
		if (!masks.empty() && !teammasks.empty()) {
			int n = rand() % teammasks.size();
			int num = 0;
			for (int i = 0; i < masks.size(); ++i) {
				if (!astar.AStar_Search(0, m, 可视范围, hcountry.主城坐标, masks[i]).empty()) {
					单位编队[n].目的坐标.emplace_back(masks[i]);
					num++;
				}
			}
			if (num) {
				单位编队[n].集合坐标.num = 2;
				int arr[7] = { 0 };
				for (int k = 0; k < 单位编队[n].armymsg.size(); ++k) {
					std::lock_guard<std::mutex>lock(Lock);
					for (int l = 0; l < units.size(); ++l) {
						if (units[l]->Test_kind() == 1 && units[l]->Test_name(单位编队[n].armymsg[k].name)) {
							arr[units[l]->return_unit().unit_num - 1]++;
							break;
						}
					}
				}
				{
					string str = "已将本回合标记的防守坐标加入一支包含";
					bool emp = false;
					for (int a = 0; a < 7; ++a) {
						if (arr[a]) {
							if (a == 0)str += to_string(arr[a]) + " 民兵 ";
							else if (a == 1)str += to_string(arr[a]) + " 士兵 ";
							else if (a == 2)str += to_string(arr[a]) + " 骑兵 ";
							else if (a == 3)str += to_string(arr[a]) + " 弓兵 ";
							else if (a == 5)str += to_string(arr[a]) + " 攻城椎 ";
							else if (a == 6)str += to_string(arr[a]) + " 攻城投石车 ";
							emp = true;
						}
					}
					if (emp)str += "的编队的巡逻路线";
					else str += "空的编队的巡逻路线";
					sets.chatbar.PushChar(str, 3, playerID);
				}
			}
		}
	}
	for (unitFmt& uf : 单位编队) {
		if (uf.kind == "进攻") {
			if (uf.目的坐标.size() > 1)uf.目的坐标.clear();
			else if (uf.目的坐标.size() == 1 && uf.集合坐标.num != 1) {
				bool br = false;
				for (int i = 0; i < 全图记忆.emsg.size(); ++i) {
					for (int j = 0; j < 全图记忆.emsg[i].acv.size(); ++j) {
						if (equalRBP(uf.目的坐标[0], 全图记忆.emsg[i].acv[j].ac)) {
							br = true;
							break;
						}
					}
					if (br)break;
				}
				if (!br)uf.目的坐标.clear();
			}
			if (uf.目的坐标.empty()) {
				if (!全图记忆.emsg.empty()) {
					RBP target = {};
					int value = INT_MAX;
					vector<int>masks = {};
					for (int i = 0; i < 全图记忆.emsg.size(); ++i)masks.emplace_back(i);
					while (!masks.empty()) {
						int num = rand() % masks.size();
						if (全图记忆.emsg[masks[num]].acv.empty()) {
							masks.erase(masks.begin() + num);
							continue;
						}
						for (const acAndValue& acv : 全图记忆.emsg[num].acv) {//打了小的打大的
							if (acv.value < value && acv.value && !astar.AStar_Search(0, m, 可视范围, hcountry.主城坐标, acv.ac).empty()) {
								target = acv.ac;
								value = acv.value;
							}
						}
						if (target.num != -1) { 
							uf.目的坐标.emplace_back(target);
							break;
						}
						else {
							masks.erase(masks.begin() + num);
							continue;
						}
					}
				}
			}
		}
	}
}
void PLAYER_AI::TestDelTeam(vector<shared_ptr<UNIT>>& units) {
	for (int i = 单位编队.size() - 1; i >= 1; --i) { if (单位编队[i].armymsg.empty() && 单位编队[i].setted) 单位编队.erase(单位编队.begin() + i); }
	{
		std::lock_guard<std::mutex>lock(Lock);
		for (int i = 0; i < unitContainer.size(); ++i) {
			if (unitContainer[i]->Test_kind() == 1 && (unitContainer[i]->Test_mask() < 8 && unitContainer[i]->Test_mask() != 5)) {
				if (unitContainer[i]->Test_teammask() == 0)continue;
				bool br = false;
				for (unitFmt& uf : 单位编队) {
					if (uf.teammask == 0)continue;
					if (uf.teammask == unitContainer[i]->Test_teammask()) {
						for (int n = 0; n < uf.armymsg.size(); ++n) {
							if (unitContainer[i]->Test_name(uf.armymsg[n].name)) {
								br = true;
								break;
							}
						}
					}
					if (br)break;
				}
				if (!br && (unitContainer[i]->FindStation("待命") || unitContainer[i]->FindStation("驻守")))unitContainer[i]->AddStation("遣散");
			}
		}
	}
	Resource res = {};
	res.食物 = hcountry.回合生产.食物 + hcountry.回合消耗.食物;
	res.木材 = hcountry.回合生产.木材 + hcountry.回合消耗.木材;
	res.石材 = hcountry.回合生产.石材 + hcountry.回合消耗.石材;
	res.贝壳 = hcountry.回合生产.贝壳 + hcountry.回合消耗.贝壳;
	if (res.食物 < 0 || res.木材 < 0 || res.石材 < 0 || res.贝壳 < 0) {
		for (unitFmt& uf : 单位编队) {
			if (uf.kind == "防守") {
				bool br = false;
				for (int i = 0; i < 住房坐标.size(); ++i) {
					if (equalRBP(uf.集合坐标, 住房坐标[i].msg.house) && 住房坐标[i].def.amsg.empty()) { br = true; break; }
				}
				if (br) {
					for (int i = 0; i < uf.armymsg.size(); ++i) {
						for (int j = 0; j < units.size(); ++j) {
							if (units[j]->Test_name(uf.armymsg[i].name)) {
								units[i]->AddStation("遣散");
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

vector<RBP> PLAYER_AI::GetSroundRBPs(vector<vector<MAP>>& m) {
	vector<RBP>rbps = {};
	for (int i = 0; i < 住房坐标.size(); ++i) { if (住房坐标[i].msg.build > 1)rbps.emplace_back(住房坐标[i].msg.house); }
	return rbps;
}
RBP PLAYER_AI::setGatherrbp(vector<vector<MAP>>& m, RBP old) {
	if (old.num != -1) {
		for (int i = old.y - 2; i <= old.y + 2 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
			if (i < 0)continue;
			for (int j = old.x - 2; j <= old.x + 2 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
				if (j < 0)continue;
				MAPLOCK_GUARD;
				if (!(m[i][j].build_num == 0 && m[i][j].map_num != 6 && m[i][j].map_num != 0)) return old;
			}
		}
	}
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			MAPLOCK_GUARD;
			if (m[i][j].build_num == 0 && m[i][j].army_num == 0 && m[i][j].map_num != 0 && m[i][j].map_num != 6) {
				int max = 0, min = INT_MAX;
				for (int k = 0; k < 住房坐标.size(); ++k) {
					int dis = getDistance({ j,i,0 }, 住房坐标[k].msg.house);
					if (dis > max)max = dis;
					if (dis < min)min = dis;
				}
				if (max <= 15 && min > 10)return { j,i,0 };
			}
		}
	}
	return {};
}
//对外接口
int PLAYER_AI::returnGameKind() { return gamekind; }

void PLAYER_AI::Save(ofstream& ofs, bool buildnot) const  {
	ofs.write((const char*)&kind, sizeof(kind));
	ofs.write((const char*)&gamekind, sizeof(gamekind));
	ofs.write((const char*)&playerID, sizeof(playerID));
	ofs.write((const char*)&gm, sizeof(gm));

	size_t size = playerKIND.size();
	ofs.write((const char*)&size, sizeof(size));
	ofs.write(playerKIND.data(), size);

	hcountry.Save(ofs);

	if (buildnot) {
		size_t num = unitContainer.size();
		ofs.write((const char*)&num, sizeof(num));
		for (int i = 0; i < unitContainer.size(); ++i) {
			unit_archivedmsg uam;
			if (unitContainer[i]->return_unit().类功能.kind == "建筑") uam.kind = 1;
			else if (unitContainer[i]->return_unit().类功能.kind == "单位") uam.kind = 2;
			uam.unitnum = unitContainer[i]->return_unit().unit_num;
			uam.unitclass = unitContainer[i]->return_unit().等级;
			ofs.write((const char*)&uam, sizeof(uam));
			unitContainer[i]->return_unit().坐标.Save(ofs);
		}
		return;
	}

	if (gamekind == 1 || gamekind == 3 || gamekind == 4) {
		size = 住房坐标.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const HouseArea& av : 住房坐标) av.Save(ofs);
		size = 单位编队.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const unitFmt& uf : 单位编队) uf.Save(ofs);

		size = 分配区块.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const vector<bool>& i : 分配区块) {
			size_t sizes = i.size();
			ofs.write((const char*)&sizes, sizeof(sizes));
			for (const bool& j : i) {
				ofs.write((const char*)&j, sizeof(j));
			}
		}
		size = 公道.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const vector<bool>& i : 公道) {
			size_t sizes = i.size();
			ofs.write((const char*)&sizes, sizeof(sizes));
			for (const bool& j : i) {
				ofs.write((const char*)&j, sizeof(j));
			}
		}
		size = 建造范围.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const vector<CSC>& i : 建造范围) {
			size_t sizes = i.size();
			ofs.write((const char*)&sizes, sizeof(sizes));
			for (const CSC& j : i) j.Save(ofs);
		}
		size = 可视范围.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const vector<VRS>& i : 可视范围) {
			size_t sizes = i.size();
			ofs.write((const char*)&sizes, sizeof(sizes));
			for (const VRS& j : i) j.Save(ofs);
		}
	}
	else if (gamekind == 2) {
		SaveGS(ofs);
		全图记忆.Save(ofs);
	}

	size = unitContainer.size();
	ofs.write((const char*)&size, sizeof(size));
	for (int i = 0; i < size; ++i) unitContainer[i]->Save(ofs);

	TRAINARMYS::Save(ofs);
}
void PLAYER_AI::Load(ifstream& ifs, bool buildnot)  {
	ifs.read((char*)&playerID, sizeof(playerID));
	ifs.read((char*)&gm, sizeof(gm));

	size_t size;
	ifs.read((char*)&size, sizeof(size));
	playerKIND.resize(size);
	ifs.read(&playerKIND[0], size);

	hcountry.Load(ifs);
	if (buildnot) {
		{
			int x = sets.returnMapmsg().MAPSIZEX, y = sets.returnMapmsg().MAPSIZEY;
			for (int i = 0; i < y; ++i) {
				vector<VRS>v1;
				vector<CSC>v2;
				vector<bool>v3;
				for (int j = 0; j < x; ++j) {
					VRS v = {};
					if (sets.returnGamemsg().WarFog == 1)v = { true,true };
					CSC c = {};
					bool b = false;
					v1.emplace_back(v);
					v2.emplace_back(c);
					v3.emplace_back(b);
				}
				建造范围.emplace_back(v2);
				可视范围.emplace_back(v1);
				分配区块.emplace_back(v3);
			}
			//设置0号编队
			unitFmt uf = { 0 ,{},false,"",0,{} };
			单位编队.emplace_back(uf);
			//设置人机发展模式（单民房群落）
			hcountry.mode = 1;
			setBuildingNum(diflevel);

			EIM eim;
			eim.fri = -1;
			全图记忆.emsg.emplace_back(eim);

			hcountry.总人口 = {};
			hcountry.总单位 = {};
			hcountry.总建筑 = {};
		}

		ifs.read((char*)&size, sizeof(size));
		for (int i = 0; i < size; ++i) {
			unit_archivedmsg uam;
			ifs.read((char*)&uam, sizeof(uam));
			if (uam.kind == 1) {
				Build b = 建筑集[uam.unitnum - 1];
				ifs.read((char*)&b.坐标, sizeof(b.坐标));
				if (uam.unitnum == 1) unitContainer.emplace_back(make_shared<主城>(b, hcountry.FriendMask, uam.unitclass, hcountry));
				else if (uam.unitnum == 2) {
					unitContainer.emplace_back(make_shared<民房>(b, hcountry.FriendMask, uam.unitclass, hcountry));
					hcountry.资源库存上限.木材 += 20;
					hcountry.资源库存上限.石材 += 20;
					hcountry.资源库存上限.贝壳 += 20;
					hcountry.资源库存上限.食物 += 20;
				}
				else if (uam.unitnum == 3) {
					unitContainer.emplace_back(make_shared<农田>(b, hcountry.FriendMask, uam.unitclass, hcountry));
					hcountry.资源库存上限.食物 += 20;
				}
				else if (uam.unitnum == 4) {
					unitContainer.emplace_back(make_shared<木匠坊>(b, hcountry.FriendMask, uam.unitclass, hcountry));
					hcountry.资源库存上限.木材 += 20;
				}
				else if (uam.unitnum == 5) {
					unitContainer.emplace_back(make_shared<采石场>(b, hcountry.FriendMask, uam.unitclass, hcountry));
					hcountry.资源库存上限.石材 += 20;
				}
				else if (uam.unitnum == 6) {
					unitContainer.emplace_back(make_shared<捕鱼坊>(b, hcountry.FriendMask, uam.unitclass, hcountry));
					hcountry.资源库存上限.食物 += 10;
					hcountry.资源库存上限.贝壳 += 10;
				}
				else if (uam.unitnum == 7) unitContainer.emplace_back(make_shared<兵营>(b, hcountry.FriendMask, uam.unitclass, hcountry));
				else if (uam.unitnum == 8) unitContainer.emplace_back(make_shared<军械厂>(b, hcountry.FriendMask, uam.unitclass, hcountry));
				else if (uam.unitnum == 9) unitContainer.emplace_back(make_shared<哨塔>(b, hcountry.FriendMask, uam.unitclass, hcountry));
				hcountry.总建筑.buildnum[uam.unitnum - 1]++;
				hcountry.总建筑.sum++;
			}
			else if (uam.kind == 2) {
				Army a = 单位集[uam.unitnum - 1];
				ifs.read((char*)&a.坐标, sizeof(a.坐标));
				if (uam.unitnum == 1) unitContainer.emplace_back(make_shared<民兵>(a, 0, hcountry.FriendMask));
				else if (uam.unitnum == 2) unitContainer.emplace_back(make_shared<士兵>(a, 0, hcountry.FriendMask));
				else if (uam.unitnum == 3) unitContainer.emplace_back(make_shared<骑兵>(a, 0, hcountry.FriendMask));
				else if (uam.unitnum == 4) unitContainer.emplace_back(make_shared<弓兵>(a, 0, hcountry.FriendMask));
				else if (uam.unitnum == 5) unitContainer.emplace_back(make_shared<工程队>(a, 0, hcountry.FriendMask));
				else if (uam.unitnum == 6) unitContainer.emplace_back(make_shared<攻城椎>(a, 0, hcountry.FriendMask));
				else if (uam.unitnum == 7) unitContainer.emplace_back(make_shared<攻城投石车>(a, 0, hcountry.FriendMask));
				else if (uam.unitnum == 8) unitContainer.emplace_back(make_shared<平民>(a, 0, hcountry.FriendMask));
				else if (uam.unitnum == 9) unitContainer.emplace_back(make_shared<主城工程队>(a, 0, hcountry.FriendMask));
				else if (uam.unitnum == 10) unitContainer.emplace_back(make_shared<民房工程队>(a, 0, hcountry.FriendMask));
				hcountry.总单位.armynum[uam.unitnum - 1]++;
				if (uam.unitnum == 8) {
					hcountry.总人口.上限++;
					hcountry.总人口.总数++;
					hcountry.总人口.空闲++;
				}
			}
		}
		if (sets.returnGamemsg().mode == 1) {
			hcountry.develop = sets.returnEdtmsg().aiBuildandUpgarde;
			if (hcountry.develop)gamekind = 1;
			else gamekind = 4;
			SetHouse();
			for (int i = 0; i < unitContainer.size(); ++i)if (unitContainer[i]->Test_kind() == 2 && unitContainer[i]->Test_mask() == 1) {
				hcountry.buildedcity = true;
				hcountry.countrybuilded[0] = hcountry.countrybuilded[1] = true;
				hcountry.主城坐标 = unitContainer[i]->return_unit().坐标;
				hcountry.FriendMask = playerID;
				break;
			}
		}
		return;
	}

	if (gamekind == 1 || gamekind == 3 || gamekind == 4) {
		ifs.read((char*)&size, sizeof(size));
		住房坐标.resize(size);
		for (HouseArea& av : 住房坐标)av.Load(ifs);
		ifs.read((char*)&size, sizeof(size));
		单位编队.resize(size);
		for (unitFmt& uf : 单位编队)uf.Load(ifs);

		ifs.read((char*)&size, sizeof(size));
		分配区块.resize(size);
		for (vector<bool>& i : 分配区块) {
			size_t sizes;
			ifs.read((char*)&sizes, sizeof(sizes));
			i.resize(sizes);
			for (auto j : i) {
				bool val;
				ifs.read((char*)&val, sizeof(val));
				j = val;
			}
		}
		ifs.read((char*)&size, sizeof(size));
		公道.resize(size);
		for (vector<bool>& i : 公道) {
			size_t sizes;
			ifs.read((char*)&sizes, sizeof(sizes));
			i.resize(sizes);
			for (auto j : i) {
				bool val;
				ifs.read((char*)&val, sizeof(val));
				j = val;
			}
		}
		ifs.read((char*)&size, sizeof(size));
		建造范围.resize(size);
		for (vector<CSC>& i : 建造范围) {
			size_t sizes;
			ifs.read((char*)&sizes, sizeof(sizes));
			i.resize(sizes);
			for (CSC& j : i) j.Load(ifs);
		}
		ifs.read((char*)&size, sizeof(size));
		可视范围.resize(size);
		for (vector<VRS>& i : 可视范围) {
			size_t sizes;
			ifs.read((char*)&sizes, sizeof(sizes));
			i.resize(sizes);
			for (VRS& j : i) j.Load(ifs);
		}
	}
	else if (gamekind == 2) {
		LoadGS(ifs);
		全图记忆.Load(ifs);
	}

	ifs.read((char*)&size, sizeof(size));
	for (int i = 0; i < size; ++i) {
		unit_archivedmsg uam;
		ifs.read((char*)&uam, sizeof(uam));
		if (uam.kind == 1) {
			if (uam.unitnum == 1) unitContainer.emplace_back(make_shared<主城>(ifs));
			else if (uam.unitnum == 2) unitContainer.emplace_back(make_shared<民房>(ifs));
			else if (uam.unitnum == 3) unitContainer.emplace_back(make_shared<农田>(ifs));
			else if (uam.unitnum == 4) unitContainer.emplace_back(make_shared<木匠坊>(ifs));
			else if (uam.unitnum == 5) unitContainer.emplace_back(make_shared<采石场>(ifs));
			else if (uam.unitnum == 6) unitContainer.emplace_back(make_shared<捕鱼坊>(ifs));
			else if (uam.unitnum == 7) unitContainer.emplace_back(make_shared<兵营>(ifs));
			else if (uam.unitnum == 8) unitContainer.emplace_back(make_shared<军械厂>(ifs));
			else if (uam.unitnum == 9) unitContainer.emplace_back(make_shared<哨塔>(ifs));
		}
		else if (uam.kind == 2) {
			if (uam.unitnum == 1) unitContainer.emplace_back(make_shared<民兵>(ifs));
			else if (uam.unitnum == 2) unitContainer.emplace_back(make_shared<士兵>(ifs));
			else if (uam.unitnum == 3) unitContainer.emplace_back(make_shared<骑兵>(ifs));
			else if (uam.unitnum == 4) unitContainer.emplace_back(make_shared<弓兵>(ifs));
			else if (uam.unitnum == 5) unitContainer.emplace_back(make_shared<工程队>(ifs));
			else if (uam.unitnum == 6) unitContainer.emplace_back(make_shared<攻城椎>(ifs));
			else if (uam.unitnum == 7) unitContainer.emplace_back(make_shared<攻城投石车>(ifs));
			else if (uam.unitnum == 8) unitContainer.emplace_back(make_shared<平民>(ifs));
			else if (uam.unitnum == 9) unitContainer.emplace_back(make_shared<主城工程队>(ifs));
			else if (uam.unitnum == 10) unitContainer.emplace_back(make_shared<民房工程队>(ifs));
		}
	}

	TRAINARMYS::Load(ifs);
}

void PLAYER_AI::ClearResource(vector<vector<MAP>>& m)  {
	DestroyUnitMessageRes();
	for (int i = 0; i < unitContainer.size(); ++i)unitContainer[i]->ClearMapMsg(m, 可视范围, hcountry, unitContainer);
	DestroyBasicmsg();
	DestroyUnitsmsg();
}



PLAYER::PLAYER(ifstream& ifs, bool buildnot) {
	Load(ifs, buildnot);
	kind = 1;
}
PLAYER::PLAYER(vector<vector<MAP>>& m, int ID, int fri) {
	setID(ID);
	setKIND("玩家");
	hcountry.FriendMask = fri;
	kind = 1;

	int x = m[0].size(), y = m.size();
	for (int i = 0; i < y; ++i) {
		vector<VRS>v1;
		vector<CSC>v2;
		vector<bool>v3;
		for (int j = 0; j < x; ++j) {
			VRS v;
			CSC c;
			bool b = false;
			v1.emplace_back(v);
			v2.emplace_back(c);
			v3.emplace_back(b);
		}
		建造范围.emplace_back(v2);
		可视范围.emplace_back(v1);
		分配区块.emplace_back(v3);
	}
	//设置0号编队
	unitFmt uf = { 0 ,{},false,"",0,{} };
	单位编队.emplace_back(uf);

	//AddUnitsInBegin(m);
	sets.setBirthRBP(RandomBrithPlace(m));
}
PLAYER::PLAYER(vector<vector<MAP>>& m, int ID, int fri, RBP brithplace) {
	setID(ID);
	setKIND("玩家");
	hcountry.FriendMask = fri;
	kind = 1;

	int x = m[0].size(), y = m.size();
	for (int i = 0; i < y; ++i) {
		vector<VRS>v1;
		vector<CSC>v2;
		vector<bool>v3;
		for (int j = 0; j < x; ++j) {
			VRS v;
			CSC c;
			bool b = false;
			v1.emplace_back(v);
			v2.emplace_back(c);
			v3.emplace_back(b);
		}
		建造范围.emplace_back(v2);
		可视范围.emplace_back(v1);
		分配区块.emplace_back(v3);
	}
	//设置0号编队
	unitFmt uf = { 0 ,{},false,"",0,{} };
	单位编队.emplace_back(uf);

	if (brithplace.num != -1) {
		InGame(m, brithplace);
		sets.setBirthRBP(brithplace);
	}
	else sets.setBirthRBP(RandomBrithPlace(m));
}
PLAYER::PLAYER(vector<vector<MAP>>& m, int ID, int fri, bool Creation) {
	setID(ID);
	setKIND("玩家");
	hcountry.FriendMask = fri;
	kind = 1;

	int x = m[0].size(), y = m.size();
	for (int i = 0; i < y; ++i) {
		vector<VRS>v1;
		vector<CSC>v2;
		vector<bool>v3;
		for (int j = 0; j < x; ++j) {
			VRS v;
			CSC c;
			bool b = false;
			v1.emplace_back(v);
			v2.emplace_back(c);
			v3.emplace_back(b);
		}
		建造范围.emplace_back(v2);
		可视范围.emplace_back(v1);
		分配区块.emplace_back(v3);
	}
	//设置0号编队
	unitFmt uf = { 0 ,{},false,"",0,{} };
	单位编队.emplace_back(uf);
}
//外部调用
void PLAYER::TestClick(vector<vector<MAP>>& m, RBP rbp, int wheel, int funckey) {
	std::lock_guard<std::mutex>lock(Lock);
	if (funckey) {
		if (funckey == 1) {
			for (int i = 0; i < unitContainer.size(); ++i) {
				if (unitContainer[i]->Test_rbp(user.unitplace) && unitContainer[i]->Test_name(user.unitname))
					if (unitContainer[i]->Test_kind() == 1) {
						if (unitContainer[i]->Test_mask() == 8 || unitContainer[i]->Test_mask() == 9)unitContainer[i]->AddStation("建造主城");
						else if (unitContainer[i]->Test_mask() == 10)unitContainer[i]->AddStation("建造民房");
						else unitContainer[i]->AddStation("驻守");
						user = {};
					}
					else if (unitContainer[i]->Test_kind() == 2) {
						if (unitContainer[i]->Test_mask() == 2) {
							if (!unitContainer[i]->FindStation("收起")) {
								unitContainer[i]->AddStation("维修");
								if (unitContainer[i]->FindStation("拆除"))unitContainer[i]->DelStation("拆除");
							}
							user = {};
						}
						else user.cfunc = 1;
					}
			}
		}
		else if (funckey == 2) {
			for (int i = 0; i < unitContainer.size(); ++i) {
				if (unitContainer[i]->Test_rbp(user.unitplace) && unitContainer[i]->Test_name(user.unitname)) {
					if (unitContainer[i]->Test_kind() == 1) {
						if (unitContainer[i]->Test_mask() == 8 || unitContainer[i]->Test_mask() == 9 || unitContainer[i]->Test_mask() == 10) unitContainer[i]->AddStation("驻守");
						user = {};
					}
					else if (unitContainer[i]->Test_kind() == 2) {
						if (unitContainer[i]->Test_mask() == 1) {
							if (!unitContainer[i]->FindStation("收起")) unitContainer[i]->AddStation("维修");
							user = {};
						}
						else if (unitContainer[i]->Test_mask() == 2) {
							auto ping = dynamic_cast<UPGARDE*>(unitContainer[i].get());
							if (ping) if (ping->chargeRes(hcountry, true) && !ping->FindStation("收起")) {
								ping->AddStation("升级");
								if (ping->FindStation("拆除"))ping->DelStation("拆除");
							}
							user = {};
						}
						else if (unitContainer[i]->Test_mask() != 7 && unitContainer[i]->Test_mask() != 8) {
							unitContainer[i]->AddStation("维修");
							if (unitContainer[i]->FindStation("拆除"))unitContainer[i]->DelStation("拆除");
							user = {};
						}
						else { user.cfunc = 2; }
					}
				}
			}
		}
		else if (funckey == 3) {
			for (int i = 0; i < unitContainer.size(); ++i) {
				if (unitContainer[i]->Test_rbp(user.unitplace) && unitContainer[i]->Test_name(user.unitname))
					if (unitContainer[i]->Test_kind() == 2) {
						if (unitContainer[i]->Test_mask() == 1) {
							if (unitContainer[i]->return_unit().等级 < 10 && !unitContainer[i]->FindStation("等待") && !unitContainer[i]->FindStation("单位训练") && !unitContainer[i]->FindStation("收起")) {
								unitContainer[i]->AddStation("升级");
							}
						}
						else if (unitContainer[i]->Test_mask() == 7 || unitContainer[i]->Test_mask() == 8) {
							unitContainer[i]->AddStation("维修");
							if (unitContainer[i]->FindStation("拆除"))unitContainer[i]->DelStation("拆除");
						}
						else {
							auto ping = dynamic_cast<UPGARDE*>(unitContainer[i].get());
							if (ping) {
								if (unitContainer[i]->Test_mask() == 4 || unitContainer[i]->Test_mask() == 5 || unitContainer[i]->Test_mask() == 6 || unitContainer[i]->Test_mask() == 9) {
									if (ping->chargeRes(hcountry, true)) {
										ping->AddStation("升级");
										if (ping->FindStation("拆除"))ping->DelStation("拆除");
									}
								}
							}
						}
					}
			}
			user = {};
		}
		else if (funckey == 4) {
			for (int i = 0; i < unitContainer.size(); ++i) {
				if (unitContainer[i]->Test_rbp(user.unitplace) && unitContainer[i]->Test_name(user.unitname))
					if (unitContainer[i]->Test_kind() == 2) {
						if (unitContainer[i]->Test_mask() == 7 || unitContainer[i]->Test_mask() == 8) {
							auto ping = dynamic_cast<UPGARDE*>(unitContainer[i].get());
							if (ping) {
								if (ping->chargeRes(hcountry, true)) {
									ping->AddStation("升级");
									if (ping->FindStation("拆除"))ping->DelStation("拆除");
								}
							}
						}
					}
			}
			user = {};
		}
	}
	else if (rbp.num == 1) {
		musicer.playsound(1);
	there:
		if (!user.choice) {
			MAPLOCK_GUARD;
			if (m[sets.returnURBP().y][sets.returnURBP().x].army_num != 0 && user.cmod != 2) {
				for (int i = 0; i < unitContainer.size(); ++i) {
					if (unitContainer[i]->Test_rbp(sets.returnURBP()) && unitContainer[i]->Test_kind() == 1 &&
						!(unitContainer[i]->FindStation("休息")/*针对在家的平民*/ ||
							unitContainer[i]->FindStation("驻扎")/*针对在防御工事的单位*/ ||
							unitContainer[i]->FindStation("训练")/*针对待训练平民*/ ||
							unitContainer[i]->FindStation("工作")/*针对生产中的平民*/)) {
						user.choice = true;
						user.unitname = unitContainer[i]->return_unit().name;
						user.unitplace = unitContainer[i]->return_unit().坐标;
						break;
					}
				}
			}
			else if (m[sets.returnURBP().y][sets.returnURBP().x].build_num != 0 && user.cmod != 1) {
				for (int i = 0; i < unitContainer.size(); ++i) {
					if (unitContainer[i]->Test_rbp(sets.returnURBP()) && unitContainer[i]->Test_kind() == 2) {
						user.choice = true;
						user.unitname = unitContainer[i]->return_unit().name;
						user.unitplace = unitContainer[i]->return_unit().坐标;
						break;
					}
				}
			}
			else {
				user = {};
			}
		}
		else {
			if (equalRBP(user.unitplace, sets.returnURBP())) {
				user = {};
				bool find = false;
				for (int i = 0; i < unitContainer.size(); ++i) {
					if (unitContainer[i]->Test_name(user.unitname) && unitContainer[i]->Test_rbp(user.unitplace)) {
						find = true;
						break;
					}
				}
				if (!find) goto there;
			}
			else {//什么都不触发，选取单位后进行快捷操作的块
				if (!user.cfunc) {
					for (int i = 0; i < unitContainer.size(); ++i) {
						if (unitContainer[i]->Test_rbp(user.unitplace) && unitContainer[i]->Test_name(user.unitname)) {
							if (unitContainer[i]->Test_kind() == 1 && user.cmod != 2) {
								for (int j = 0; j < unitContainer.size(); ++j) {
									if (unitContainer[j]->Test_rbp(sets.returnURBP()) && unitContainer[j]->Test_kind() == 1 &&
										!(unitContainer[j]->FindStation("休息")/*针对在家的平民*/ ||
											unitContainer[j]->FindStation("驻扎")/*针对在防御工事的单位*/ ||
											unitContainer[j]->FindStation("训练")/*针对待训练平民*/ ||
											unitContainer[j]->FindStation("工作")/*针对生产中的平民*/)) {
										user.unitname = unitContainer[j]->return_unit().name;
										user.unitplace = unitContainer[j]->return_unit().坐标;
										user.HighLight.clear();
										return;
									}
								}
							}
							else if (unitContainer[i]->Test_kind() == 2 && user.cmod != 1) {
								for (int j = 0; j < unitContainer.size(); ++j) {
									if (unitContainer[j]->Test_rbp(sets.returnURBP()) && unitContainer[j]->Test_kind() == 2) {
										user.unitname = unitContainer[j]->return_unit().name;
										user.unitplace = unitContainer[j]->return_unit().坐标;
										user.HighLight.clear();
										return;
									}
								}
							}
							if (unitContainer[i]->Test_kind() == 2 && (unitContainer[i]->Test_mask() == 1 || unitContainer[i]->Test_mask() == 2) || unitContainer[i]->Test_kind() == 1)
								unitContainer[i]->Goto(m, 可视范围, sets.returnURBP(), unitContainer);
							break;
						}
					}
				}
				else {
					for (int i = 0; i < unitContainer.size(); ++i) {
						if (unitContainer[i]->Test_rbp(user.unitplace) && unitContainer[i]->Test_name(user.unitname)) {
							if (user.cfunc == 1) {
								if (unitContainer[i]->Test_kind() == 2) {
									if (unitContainer[i]->Test_mask() == 1) {
										auto ping = dynamic_cast<TRAIN*>(unitContainer[i].get());
										if (ping) ping->setComingRBP(sets.returnURBP());
									}
									else if (unitContainer[i]->Test_mask() != 2) unitContainer[i]->Goto(m, 可视范围, sets.returnURBP(), unitContainer);
								}
							}
							else if (user.cfunc == 2) {
								if (unitContainer[i]->Test_kind() == 2) {
									if (unitContainer[i]->Test_mask() == 7 || unitContainer[i]->Test_mask() == 8) {
										auto ping = dynamic_cast<TRAIN*>(unitContainer[i].get());
										if (ping) ping->setComingRBP(sets.returnURBP());
									}
								}
							}
							break;
						}
					}
				}
				user = {};
			}
		}
	}
}

int PLAYER::TestChoiceMode() { return user.cmod; }
bool PLAYER::TestUnitChoice() { return user.choice; }
void PLAYER::TestFuncSecClick() {
	if (munits.munit.open) {
		std::lock_guard<std::mutex>lock(Lock);
		for (int i = 0; i < unitContainer.size(); ++i) {
			if (unitContainer[i]->Test_name(munits.munit.name)) {
				if (unitContainer[i]->TestSecClick()) {
					user = {};
					return;
				}
			}
		}
	}
}
void PLAYER::SetChoiceMode(int num) { user.cmod = num; }
void PLAYER::ClearClickTest() { user = {}; }
//选取的单位高亮（颜色框选）//若为单位则显示单位可行动区块
bool PLAYER::TestHeavyUnit(vector<vector<MAP>>& m, RBP begin, RBP end) {//返回true表示可通过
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
void PLAYER::TestHighLightRBP(vector<vector<MAP>>& m, RBP rbp, int price, int mask) {
	vector<RBP>places = {};
	if (mask != 3 && mask != 6 && mask != 7) {
		places.emplace_back(rbp);
		int cnt = 0;
		while (places.size() > cnt) {
			for (int i = places[cnt].y - 1; i <= places[cnt].y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
				if (i < 0)continue;
				for (int j = places[cnt].x - 1; j <= places[cnt].x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
					if (j < 0)continue;
					if (equalRBP(places[cnt], { j,i,0 }))continue;
					MAPLOCK_GUARD;
					if (!m[i][j].vised || m[i][j].map_num == 0 || m[i][j].map_num == 6)continue;
					RBP rt = { j,i,0 };
					int value = places[cnt].num + m[i][j].price;
					if (value > price)continue;
					bool have = false;
					for (int n = 1; n < places.size(); ++n) {
						if (equalRBP(places[n], rt)) {
							have = true;
							if (value < places[n].num)places[n].num = value;
							break;
						}
					}
					if (!have && value <= price) {
						rt.num = value;
						places.emplace_back(rt);
					}
				}
			}
			cnt++;
		}
	}
	else {
		vector<RBP>test = {};
		queue<RBP>qs = {};
		rbp.num = price;
		qs.push(rbp);
		test.emplace_back(rbp);
		while (!qs.empty()) {
			RBP r = qs.front();
			qs.pop();
			for (int i = r.y - 1; i <= r.y + 1 && i < sets.returnMapmsg().MAPSIZEY; ++i) {
				if (i < 0)continue;
				for (int j = r.x - 1; j <= r.x + 1 && j < sets.returnMapmsg().MAPSIZEX; ++j) {
					if (j < 0)continue;
					if (equalRBP(r, { j,i,0 }))continue;
					MAPLOCK_UNIQUE;
					if (!m[i][j].vised || m[i][j].map_num == 0 || m[i][j].map_num == 6) {
						MAPUNLOCK;
						continue;
					}
					else MAPUNLOCK;
					if (!TestHeavyUnit(m, r, { j,i,0 }))continue;
					int  num = r.num - m[i][j].price;
					bool br = false;
					if (num >= 0) {
						bool again = false;
						RBP _r = { j,i,num };
						for (RBP& nr : test) {
							if (equalRBP(nr, _r)) {
								br = true;
								if (nr.num < _r.num) {
									nr.num = _r.num;
									br = false;
									again = true;
								}
								break;
							}
						}
						if (!br) {
							qs.push(_r);
							if (!again) test.emplace_back(_r);
						}
					}
					else {
						RBP _r = { j,i,-1 };
						for (RBP nr : test) {
							if (equalRBP(nr, _r)) {
								br = true;
								break;
							}
						}
						if (!br)test.emplace_back(_r);
					}
				}
			}
		}
		for (RBP r : test) if (r.num != -1)places.emplace_back(r);
	}
	for (RBP r : places) user.HighLight.emplace_back(r);
}
void PLAYER::DrawHighLight_Unit(vector<vector<MAP>>& m, SDL_Renderer* rend) {
	if (user.choice) {
		std::lock_guard<std::mutex>lock(Lock);
		SDL_Rect rect = { sets.returnMapmsg().XD + (user.unitplace.x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (user.unitplace.y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE };
		for (int i = 0; i < unitContainer.size(); ++i) {
			if (unitContainer[i]->Test_rbp(user.unitplace) && unitContainer[i]->Test_name(user.unitname)) {
				Drawrect_change(rend, SIZE / 16, rect.x, rect.y, rect.w, rect.h, { 255,255,255,255 });
				if (unitContainer[i]->Test_kind() == 1) {
					RBP rbp = unitContainer[i]->return_unit().坐标;
					rbp.num = 0;
					if (user.HighLight.empty()) TestHighLightRBP(m, rbp, unitContainer[i]->Get_MoveValue(), unitContainer[i]->return_unit().unit_num);
					for (RBP r : user.HighLight)Drawpng(rend, HighLight, { sets.returnMapmsg().XD + (r.x + sets.returnMapmsg().CPX) * SIZE, sets.returnMapmsg().YD + (r.y + sets.returnMapmsg().CPY) * SIZE, SIZE, SIZE }, 127);
					unitContainer[i]->DrawPhoto(rend);
					unitContainer[i]->DrawStates(rend);
					if (unitContainer[i]->Test_mask() == 8) {
						auto ping = dynamic_cast<平民*>(unitContainer[i].get());
						if (ping) {
							RBP home = {};
							for (int j = 0; j < unitContainer.size(); ++j) {
								if (unitContainer[j]->Test_name(ping->returnHI())) {
									home = unitContainer[j]->return_unit().坐标;
									break;
								}
							}
							rect.x = sets.returnMapmsg().XD + (home.x + sets.returnMapmsg().CPX) * SIZE;
							rect.y = sets.returnMapmsg().YD + (home.y + sets.returnMapmsg().CPY) * SIZE;
							if (home.num != -1) Drawrect_change(rend, SIZE / 8, rect.x, rect.y, rect.w, rect.h, { 255,255,255,127 });
						}
					}
				}
				break;
			}
		}
	}
}

void PLAYER::SetHumansToWork(vector<vector<MAP>>& m, bool& s) {
	ASTAR astar = {};
	astar.setfri(playerID);
	struct Msg {
		RBP place = {};
		int man = 0;
		vector<RBP>rbps = {};//不可到达坐标点
	};
	vector<Msg>msgs = {};
	for (int i = 0; i < unitContainer.size(); ++i) {
		std::lock_guard<std::mutex>lock(Lock);
		if (unitContainer[i]->Test_kind() == 2 && unitContainer[i]->Test_mask() > 2 && unitContainer[i]->Test_mask() < 7) {
			Msg msg = {};
			msg.place = unitContainer[i]->return_unit().坐标;
			msg.man = unitContainer[i]->return_unit().上限人力 - unitContainer[i]->return_unit().人力;
			if (msg.man == 0)continue;
			msgs.emplace_back(msg);
		}
	}
	if (msgs.empty()) { s = false; return; }
	for (int i = 0; i < unitContainer.size(); ++i) {
		std::unique_lock<std::mutex>lock(Lock);
		if (unitContainer[i]->Test_kind() == 1 && unitContainer[i]->Test_mask() == 8 && unitContainer[i]->FindStation("休息")) {
			lock.unlock();
			if (msgs.empty())break;
			RBP rbp = { 0,0,INT_MAX };
			int mask = -1;
			for (int n = 0; n < msgs.size(); ++n) {
				bool br = false;
				RBP unitrbp = {};
				{
					std::lock_guard<std::mutex>lockt(Lock);
					unitrbp = unitContainer[i]->return_unit().坐标;
					unitrbp.num = unitContainer[i]->Test_mask();
				}
				for (RBP r : msgs[n].rbps) {
					if (equalRBP(r, unitrbp)) {
						br = true;
						break;
					}
				}
				if (br)continue;
				int num = astar.AStar_Search(unitrbp.num, m, 可视范围, unitrbp, msgs[n].place).size();
				if (num == 0) {
					msgs[n].rbps.emplace_back(unitrbp);
					continue;
				}
				if (rbp.num > num) {
					rbp = msgs[n].place;
					rbp.num = num;
					mask = n;
				}
			}
			if (mask != -1) {
				for (int n = 0; n < unitContainer.size(); ++n) {
					std::lock_guard<std::mutex>lockt(Lock);
					if (unitContainer[n]->Test_kind() == 2 && unitContainer[n]->Test_rbp(msgs[mask].place)) {
						unitContainer[i]->Goto(m, 可视范围, msgs[mask].place, unitContainer);
						msgs[mask].man--;
						if (msgs[mask].man == 0)msgs.erase(msgs.begin() + mask);
						break;
					}
				}
			}
		}
		else lock.unlock();
	}
	s = false;
}
void PLAYER::GetWorkers(vector<vector<MAP>>& m, bool& s) { thread(&PLAYER::SetHumansToWork, this, ref(m), ref(s)).detach(); }

void PLAYER::play(vector<vector<MAP>>& m, vector<vector<RBP>>& rivers, vector<shared_ptr<PLAYERMESSAGE>>& players, SDL_Renderer* rend) {
	if (sets.setTimemsg(200, "玩家刷新")) {
		std::lock_guard<std::mutex>lock(Lock);
		FlashMags(m, 0);
		for (int i = unitContainer.size() - 1; i >= 0; --i) unitContainer[i]->ChargeWhattodo();
	}
	if (gm + 1 == numOfgame) {
		for (int i = unitContainer.size() - 1; i >= 0; --i) {
			std::lock_guard<std::mutex>lock(Lock);
			if (i > unitContainer.size() - 1)continue;
			if (unitContainer[i]->FindStation("删除") || unitContainer[i]->FindStation("遣散"))continue;
			auto ping = dynamic_cast<BEMACHINE*>(unitContainer[i].get());
			if (ping != nullptr) {
				if (ping->return_unit().类功能.kind == "单位" && ping->return_unit().unit_num != 5 ||
					(ping->return_unit().类功能.kind == "建筑" && ping->return_unit().unit_num == 7 ||
						ping->return_unit().unit_num == 8 || ping->return_unit().unit_num == 9))
					ping->Decision(m, 建造范围, 可视范围, 住房坐标, 分配区块, hcountry, unitContainer, 单位编队, 公道, players, false);
				else {
					if (ping->return_unit().unit_num == 1 && ping->return_unit().类功能.kind == "建筑")
						ping->Decision(m, 建造范围, 可视范围, 住房坐标, 分配区块, hcountry, unitContainer, 单位编队, 公道, rend, sets.returnfont_O4(), false);
					else if (ping->return_unit().unit_num == 5 && ping->return_unit().类功能.kind == "单位")
						ping->Decision(m, rivers, 建造范围, 可视范围, 住房坐标, 分配区块, hcountry, unitContainer, 单位编队, 公道, players, false);
					else ping->Decision(m, 建造范围, 可视范围, 住房坐标, 分配区块, hcountry, unitContainer, 单位编队, 公道, false);
				}
			}
		}
		hcountry.回合生产 = hcountry.回合消耗 = { 0,0,0,0 };
		for (int i = unitContainer.size() - 1; i >= 0; --i) {
			std::lock_guard<std::mutex>lock(Lock);
			if (i > unitContainer.size() - 1)continue;
			if (unitContainer[i]->FindStation("删除") || unitContainer[i]->FindStation("遣散"))continue;
			auto ping = dynamic_cast<RESOURCEUSER*>(unitContainer[i].get());
			if (ping != nullptr)ping->used_Res(m, hcountry, true);
		}
		DelUnit(m);
	}
}

void PLAYER::printmsg(SDL_Renderer* rend, bool close) {
	PrintBasicmsg(rend, hcountry, playerKIND == "玩家" ? u8"玩家" : u8"人机");
	PrintUnitsmsg(rend, hcountry, close);
}
void PLAYER::FlashMags(vector<vector<MAP>>& m, int num)  {
	//刷新单位在地图上的标识
	//刷新地图内可建造建筑范围和视野
	{
		vector<RBP>rbps = {};
		for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
			for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
				建造范围[i][j].humanhouse = false;
				建造范围[i][j].otherbuild = false;
				可视范围[i][j].visit = false;
				MAPLOCK_GUARD;
				if (m[i][j].fri == playerID) {
					RBP rbp = { j,i,0 };
					rbps.emplace_back(rbp);
				}
			}
		}
		for (int i = 0; i < unitContainer.size(); ++i) {
			if (!unitContainer[i]->FindStation("休息") && !unitContainer[i]->FindStation("驻扎") &&
				!unitContainer[i]->FindStation("工作") && !unitContainer[i]->FindStation("训练")) {
				bool have = false;
				if (unitContainer[i]->return_unit().类功能.kind == "单位") {
					MAPLOCK_GUARD;
					m[unitContainer[i]->return_unit().坐标.y][unitContainer[i]->return_unit().坐标.x].army_num = unitContainer[i]->return_unit().unit_num;
					m[unitContainer[i]->return_unit().坐标.y][unitContainer[i]->return_unit().坐标.x].fri = playerID;
					have = true;
				}
				else {
					MAPLOCK_GUARD;
					m[unitContainer[i]->return_unit().坐标.y][unitContainer[i]->return_unit().坐标.x].build_num = unitContainer[i]->return_unit().unit_num;
					m[unitContainer[i]->return_unit().坐标.y][unitContainer[i]->return_unit().坐标.x].fri = playerID;
					have = true;
				}
				if (have) {
					for (int n = 0; n < rbps.size(); ++n) {
						if (equalRBP(rbps[n], unitContainer[i]->return_unit().坐标)) {
							rbps.erase(rbps.begin() + n);
							break;
						}
					}
				}
			}
		}
		if (!rbps.empty()) {
			for (RBP& r : rbps) {
				MAPLOCK_GUARD;
				m[r.y][r.x].fri = 0;
				m[r.y][r.x].army_num = 0;
				m[r.y][r.x].build_num = 0;
			}
		}
		for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
			for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
				MAPLOCK_GUARD;
				if ((m[i][j].build_num != 0) && m[i][j].fri == playerID) {
					for (int k = i - 2; k <= i + 2 && k < sets.returnMapmsg().MAPSIZEY; ++k) {
						if (k < 0)continue;
						for (int l = j - 2; l <= j + 2 && l < sets.returnMapmsg().MAPSIZEX; ++l) {
							if (l < 0)continue;
							if (m[i][j].build_num <= 2) {
								建造范围[k][l].humanhouse = true;
								建造范围[k][l].otherbuild = true;
							}
							else 建造范围[k][l].humanhouse = true;
							if ((abs(k - i) > 1 || abs(l - j) > 1) && m[i][j].build_num < 9)continue;
							else 可视范围[k][l].vised = 可视范围[k][l].visit = true;
						}
					}
				}
				if ((m[i][j].army_num != 0) && m[i][j].fri == playerID) {
					for (int k = i - 2; k <= i + 2 && k < sets.returnMapmsg().MAPSIZEY; ++k) {
						if (k < 0)continue;
						for (int l = j - 2; l <= j + 2 && l < sets.returnMapmsg().MAPSIZEX; ++l) {
							if (l < 0)continue;
							if ((abs(k - i) > 1 || abs(l - j) > 1) && m[i][j].army_num != 4)continue;
							else 可视范围[k][l].vised = 可视范围[k][l].visit = true;
						}
					}
				}
			}
		}
	}
	//统计单位数据
	hcountry.总建筑.sum = 0;
	for (auto& u : unitContainer) {
		if (u->return_unit().类功能.kind == "建筑") {
			hcountry.总建筑.sum++;
		}
	}
	//刷新空闲平民数量
	hcountry.总人口.空闲 = hcountry.总人口.劳作 = 0;
	for (int i = 0; i < unitContainer.size(); ++i) {
		if (unitContainer[i]->Test_kind() == 1 && unitContainer[i]->Test_mask() == 8) {
			if (unitContainer[i]->FindStation("休息"))hcountry.总人口.空闲++;
			else if (unitContainer[i]->FindStation("采集"))hcountry.总人口.劳作++;
		}
	}
}

RBP PLAYER::setGatherrbp(vector<vector<MAP>>& m) {
	for (int i = 0; i < 住房坐标.size(); ++i) {
		if (住房坐标[i].msg.build <= 2) {
			for (int j = 0; j < 住房坐标[i].msg.area.size(); ++j) {
				MAPLOCK_GUARD;
				if (m[住房坐标[i].msg.area[j].y][住房坐标[i].msg.area[j].x].build_num == 0 && m[住房坐标[i].msg.area[j].y][住房坐标[i].msg.area[j].x].army_num == 0) {
					bool b = false;
					for (int k = 住房坐标[i].msg.area[j].y - 1; k <= 住房坐标[i].msg.area[j].y + 1 && k < sets.returnMapmsg().MAPSIZEY; ++k) {
						if (k < 0)continue;
						for (int l = 住房坐标[i].msg.area[j].x - 1; l <= 住房坐标[i].msg.area[j].x + 1 && l < sets.returnMapmsg().MAPSIZEY; ++l) {
							if (l < 0)continue;
							if (m[k][l].build_num != 0 || m[k][l].army_num != 0) {
								b = true;
								break;
							}
						}
						if (b)break;
					}
					if (!b) {
						return 住房坐标[i].msg.area[j];
					}
				}
			}
		}
	}
	for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
		for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
			if (可视范围[i][j].vised && m[i][j].build_num == 0 && m[i][j].army_num == 0) {
				int max = 0, min = INT_MAX;
				for (int k = 0; k < 住房坐标.size(); ++k) {
					int dis = getDistance({ j,i,0 }, 住房坐标[k].msg.house);
					if (dis > max)max = dis;
					if (dis < min)min = dis;
				}
				if (max <= 10 && min > 4)return { j,i,0 };
				else return { 0,0,-1 };
			}
		}
	}
}
void PLAYER::setcontDown(bool is) { contDown = is; }

//对外接口
void PLAYER::addGamenum() { gm++; }
void PLAYER::addUnitActionnum() {
	for (int i = 0; i < unitContainer.size(); ++i) {
		unitContainer[i]->setActionnum();
	}
}
void PLAYER::FlashMsg(vector<vector<MAP>>& m) {
	FlashMags(m, 0);
	FlashResurgence();
	ResurgenceCivilian();
}
void PLAYER::FlashHighLightRBP() { user.HighLight = {}; }
//绘制所有单位相关路径
void PLAYER::DrawUnitWays(SDL_Renderer* rend) {
	std::lock_guard<std::mutex>lock(Lock);
	for (int i = 0; i < unitContainer.size(); ++i) { unitContainer[i]->DrawWay(rend); }
}

void PLAYER::setpushBuildmsgOfunit(vector<vector<MAP>>& m, RBP rbp, int buildnum, int fri) {
	for (int i = 0; i < unitContainer.size(); ++i) {
		if (unitContainer[i]->return_unit().unit_num == 1 && unitContainer[i]->return_unit().类功能.kind == "建筑") {
			auto ping = dynamic_cast<BUILDING*>(unitContainer[i].get());
			if (ping != nullptr) {
				ping->pushBuilding(m, hcountry, rbp, buildnum, fri);
				setHCountry_build(buildnum);
			}
		}
	}
}
void PLAYER::setBuildingnum() {
	for (int i = 0; i < unitContainer.size(); ++i) {
		if (unitContainer[i]->return_unit().unit_num == 1 && unitContainer[i]->return_unit().类功能.kind == "建筑") {
			auto ping = dynamic_cast<BUILDING*>(unitContainer[i].get());
			if (ping != nullptr) {
				ping->set建造点数();
				break;
			}
		}
	}
}
void PLAYER::setHCountry_build(int num) { hcountry.总建筑.buildnum[num - 1] += 1; }

void PLAYER::ClearResource(vector<vector<MAP>>& m)  {
	DestroyUnitMessageRes();
	for (int i = 0; i < unitContainer.size(); ++i)unitContainer[i]->ClearMapMsg(m, 可视范围, hcountry, unitContainer);
	DestroyBasicmsg();
	DestroyUnitsmsg();
}
