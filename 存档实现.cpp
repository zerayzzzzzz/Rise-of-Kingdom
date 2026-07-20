#pragma once
#include"全局链接器.h"
using namespace std;

FILE_ACCESSOR filecontroller;
void FILE_ACCESSOR::SaveGame(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, string filename, bool Overwriting) {
	string name = ArchivedFile + filename;
	if(!Overwriting)Test_SamenameFile(filename);
	Create_Directory(name);
	name += "/";
	{//存储游戏对局参数
		ofstream ofs(UTG(name + "gamesettings.sav"), ios::binary);
		sets.SaveGamesettings(ofs);
		ofs.close();
	}
	{//存储游戏预览说明信息
		vector<string>strs = {};
		strs.emplace_back(u8"游戏保存时间：");
		strs.emplace_back("  " + sets.GetCurrentDateTime());
		string str = u8"游戏模式：";
		if (sets.returnGamemsg().mode == 1) {
			if (sets.returnEdtmsg().name.empty())sets.returnEdtmsg().texts.emplace_back(u8"未知地图名称");
			else strs.emplace_back(sets.returnEdtmsg().name);
			strs.emplace_back(u8"地图尺寸:(" + to_string(sets.returnMapmsg().MAPSIZEX) + u8"*" + to_string(sets.returnMapmsg().MAPSIZEY) + u8")");

			strs.emplace_back(u8"区块统计:");
			string str = u8"  平原:" + to_string(sets.returnEdtmsg().mapnum[0]) + u8" 森林:" + to_string(sets.returnEdtmsg().mapnum[1]) + u8" 山地:" + to_string(sets.returnEdtmsg().mapnum[2]);
			strs.emplace_back(str);
			str = u8"  河流:" + to_string(sets.returnEdtmsg().mapnum[3]) + u8" 沙漠:" + to_string(sets.returnEdtmsg().mapnum[4]) + u8" 海洋:" + to_string(sets.returnEdtmsg().mapnum[5]);
			strs.emplace_back(str);

			strs.emplace_back(u8"有效面积:" + sets.returnEdtmsg().mapretio);
			strs.emplace_back(u8"初始资源额度:");
			strs.emplace_back(u8"  食物 " + to_string(sets.returnEdtmsg().res.食物) + u8" 木材" + to_string(sets.returnEdtmsg().res.木材));
			strs.emplace_back(u8"  石材 " + to_string(sets.returnEdtmsg().res.石材) + u8" 贝壳" + to_string(sets.returnEdtmsg().res.贝壳));

			strs.emplace_back(u8"胜利条件:");
			bool is = false;
			for (int i = 0; i < sets.returnEdtmsg().wins.size(); ++i) {
				if (sets.returnEdtmsg().wins[i].kind > 0) {
					string str = {};
					if (sets.returnEdtmsg().wins[i].kind == 11) str = u8"收集食物 ";
					else if (sets.returnEdtmsg().wins[i].kind == 12) str = u8"收集木材 ";
					else if (sets.returnEdtmsg().wins[i].kind == 13) str = u8"收集石材 ";
					else if (sets.returnEdtmsg().wins[i].kind == 14) str = u8"收集贝壳 ";
					else if (sets.returnEdtmsg().wins[i].kind == 15) str = u8"平民数量达 ";
					else if (sets.returnEdtmsg().wins[i].kind == 16) str = u8"建筑数量达 ";
					else if (sets.returnEdtmsg().wins[i].kind == 17) str = u8"占领地图区块超2/3";
					else if (sets.returnEdtmsg().wins[i].kind == 18) str = u8"摧毁所有民居";
					else if (sets.returnEdtmsg().wins[i].kind == 19) str = u8"摧毁所有建筑";
					else if (sets.returnEdtmsg().wins[i].kind == 20) str = u8"防守回合 ";
					if (sets.returnEdtmsg().wins[i].need) {
						if (sets.returnEdtmsg().wins[i].kind == 11 || sets.returnEdtmsg().wins[i].kind == 12 || sets.returnEdtmsg().wins[i].kind == 13 ||
							sets.returnEdtmsg().wins[i].kind == 14 || sets.returnEdtmsg().wins[i].kind == 15 ||
							sets.returnEdtmsg().wins[i].kind == 16 || sets.returnEdtmsg().wins[i].kind == 20)str += to_string(sets.returnEdtmsg().wins[i].value);
					}
					is = true;
					strs.emplace_back(u8"  " + str);
				}
			}
			if (!is) { strs.pop_back(); }
			is = false;
			strs.emplace_back(u8"附加失败条件(不对人机作用):");
			for (int i = 0; i < sets.returnEdtmsg().wins.size(); ++i) {
				if (sets.returnEdtmsg().wins[i].kind < 0) {
					string str = {};
					if (sets.returnEdtmsg().wins[i].kind == -1) str = u8"任一资源项负增长且库存耗尽";
					else if (sets.returnEdtmsg().wins[i].kind == -2) str = u8"民居(主城与民房)全部损毁拆除";
					is = true;
					strs.emplace_back(u8"  " + str);
				}
			}
			if (!is) { strs.pop_back(); }

			if (sets.returnEdtmsg().aiBuildandUpgarde)sets.returnEdtmsg().texts.emplace_back(u8"允许人机发展");
			else strs.emplace_back(u8"禁止人机发展");
			if (sets.returnEdtmsg().playerBuildandUpgarde)sets.returnEdtmsg().texts.emplace_back(u8"允许玩家发展");
			else strs.emplace_back(u8"禁止玩家发展");
			if (sets.returnEdtmsg().auther.empty())strs.emplace_back(u8"作者:未知地图作者");
			else strs.emplace_back(u8"作者:" + sets.returnEdtmsg().auther);
			if (sets.returnEdtmsg().version.empty())strs.emplace_back(u8"版本:未知地图版本");
			else strs.emplace_back(u8"版本:" + sets.returnEdtmsg().version);
		}
		else if (sets.returnGamemsg().mode == 2) {
			if (sets.returnGamemsg().mode_CreateMap == 3) {
				str += u8"遭遇战（内置地图）";
			}
			else str += u8"遭遇战";
			strs.emplace_back(str + u8"  等级：" + to_string(sets.returnGamemsg().GameLevel));
			strs.emplace_back(u8"地图尺寸：（" + to_string(sets.returnMapmsg().MAPSIZEX) + u8"，" + to_string(sets.returnMapmsg().MAPSIZEY) + u8"）");
			if (sets.returnGamemsg().mode_CreateMap != 3) strs.emplace_back(u8"地图种子：" + to_string(sets.returnGamemsg().seed));
			if (!sets.returnGamemsg().WinCondition.empty()) {
				strs.emplace_back(u8"胜利条件：");
				for (int i = 0; i < sets.returnGamemsg().WinCondition.size(); ++i) {
					if(sets.returnGamemsg().WinCondition[i]==1)strs.emplace_back(u8"    主城升至10级");
					else if (sets.returnGamemsg().WinCondition[i] == 2)strs.emplace_back(u8"    建筑数量突破50");
					else if (sets.returnGamemsg().WinCondition[i] == 3)strs.emplace_back(u8"    平民数量突破300");
					else if (sets.returnGamemsg().WinCondition[i] == 4)strs.emplace_back(u8"    坚持回合");
				}
			}
			else strs.emplace_back(u8"无限模式");
		}
		else if (sets.returnGamemsg().mode == 3) {
			if (sets.returnGamemsg().mode_CreateMap == 3) {
				str += u8"人机对战（内置地图）";
			}
			else str += u8"人机对战";
			strs.emplace_back(str);
			strs.emplace_back(u8"地图尺寸：（" + to_string(sets.returnMapmsg().MAPSIZEX) + u8"，" + to_string(sets.returnMapmsg().MAPSIZEY) + u8"）");
			if (sets.returnGamemsg().mode_CreateMap != 3) strs.emplace_back(u8"地图种子：" + to_string(sets.returnGamemsg().seed));
			if (!sets.returnGamemsg().WinCondition.empty()) {
				strs.emplace_back(u8"胜利条件：");
				for (int i = 0; i < sets.returnGamemsg().WinCondition.size(); ++i) {
					if (sets.returnGamemsg().WinCondition[i] == 1)strs.emplace_back(u8"    摧毁所有敌对方主城");
					else if (sets.returnGamemsg().WinCondition[i] == 2)strs.emplace_back(u8"    摧毁敌对方所有建筑");
					else if (sets.returnGamemsg().WinCondition[i] == 3)strs.emplace_back(u8"    消灭敌对方所有单位");
				}
			}
		}
		strs.emplace_back(u8"当前游戏回合：" + to_string(sets.returnGameTime()));
		ofstream ofs(UTG(name + "gamepreviewmsg.sav"), ios::binary);
		uint32_t size = strs.size();
		ofs.write((const char*)&size, sizeof(size));
		for (const string& str : strs) {
			size = str.size();
			ofs.write((const char*)&size, sizeof(size));
			ofs.write(str.data(), size);
		}
		ofs.close();
	}
	vector<vector<Draw_map>>dm(sets.returnMapmsg().MAPSIZEY, vector<Draw_map>(sets.returnMapmsg().MAPSIZEX, {}));
	{//存储地图信息
		ofstream ofs(UTG(name + "map.sav"), ios::binary);
		for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
			for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
				m[i][j].Save(ofs);
				{
					dm[i][j].army_num = m[i][j].army_num;
					dm[i][j].build_num = m[i][j].build_num;
					dm[i][j].map_num = m[i][j].map_num;
					dm[i][j].fri = m[i][j].fri;
					dm[i][j].vised = m[i][j].vised;
					dm[i][j].setMapmsg(m[i][j].mapmsg);
				}
			}
		}
		ofs.close();
	}
	{//存储预览地图信息
		ofstream ofs(UTG(name + "drawmap.sav"), ios::binary);
		int x = dm.size();
		int y = dm[0].size();
		ofs.write((const char*)&x, sizeof(x));
		ofs.write((const char*)&y, sizeof(y));
		for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
			for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
				dm[i][j].Save(ofs);
			}
		}
		ofs.close();
	}
	{//存储玩家信息
		for (int i = 0; i < players.size(); ++i) {
			ofstream ofs(UTG(name + "player" + to_string(i + 1) + ".sav"), ios::binary);
			players[i]->Save(ofs);
			ofs.close();
		}
	}
}
void FILE_ACCESSOR::LoadGame(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, string filename, int& playersnum) {
	string name = ArchivedFile + filename;
	if (!TestDir_exist(name))return;
	name += "/";
	{//读取游戏参数
		ifstream ifs(UTG(name + "gamesettings.sav"), ios::binary);
		sets.LoadGamesettings(ifs);
		ifs.close();
	}
	{//读取地图信息
		m.clear();
		ifstream ifs(UTG(name + "map.sav"), ios::binary);
		for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
			vector<MAP>a = {};
			for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
				MAP p;
				p.Load(ifs);
				a.emplace_back(p);
			}
			m.emplace_back(a);
		}
		ifs.close();
	}
	{//读取玩家信息
		players.clear();
		for (int i = 0; i < sets.returnPlayernums(); ++i) {
			ifstream ifs(UTG(name + "player" + to_string(i + 1) + ".sav"), ios::binary);
			int num = 0;
			ifs.read((char*)&num, sizeof(num));
			if (num == 1) {
				players.emplace_back(make_shared<PLAYER>(ifs));
				playersnum++;
			}
			else if (num == 2) {
				players.emplace_back(make_shared<PLAYER_AI>(ifs));
				playersnum++;
			}
			ifs.close();
		}
		playersnum--;
	}
}


void FILE_ACCESSOR::TestFilePath_tail(string& path, bool y) {
    if (!y) {
        if (path.back() == '\\' || path.back() == '/') {
            path.pop_back();
        }
    }
    else {
        if (path.back() != '\\' && path.back() != '/') {
            path = path + '/';
        }
    }
}
void FILE_ACCESSOR::setFile_Accessor() {
    if (!TestDir_exist(ArchivedFile))Create_Directory(ArchivedFile);
    if (!TestDir_exist(GameSettings))Create_Directory(GameSettings);
    if (!TestDir_exist(Menubackground))Create_Directory(Menubackground);
    if (!TestDir_exist(CustomMaps))Create_Directory(CustomMaps);
    if (!TestDir_exist(PassMaps))Create_Directory(PassMaps);
    if (!TestDir_exist(LockMaps))Create_Directory(LockMaps);
    if (!TestDir_exist(GameRecord))Create_Directory(GameRecord);
}
//创建文件夹
void FILE_ACCESSOR::Create_Directory(string filePath, string fileName) {
    if (!fileName.empty()) {
        if (TestDir_exist(fileName))return;
        TestFilePath_tail(filePath);
        CreateDirectoryA(UTG(filePath + fileName).c_str(), NULL);
    }
    else {
        if (TestDir_exist(filePath))return;
        TestFilePath_tail(filePath, false);
        CreateDirectoryA(UTG(filePath).c_str(), NULL);
    }
}
//删除文件夹
void FILE_ACCESSOR::Delete_Directory(string filePath) {
    if (!TestDir_exist(filePath))return;
    filePath = UTG(filePath);
    TestFilePath_tail(filePath, false);
    if (fs::is_directory(filePath)) {
        fs::remove_all(filePath);
    }
}
//创建文件
void FILE_ACCESSOR::SaveConfig(string path) {
    if (TestFile_exist(path))return;
    ofstream out(UTG(path));
    if (!out.is_open())return;
    out.flush();
    out.close();
}
//删除文件
void FILE_ACCESSOR::Delete_File(string filePath) {
    if (TestFile_exist(filePath)) {
        filePath = UTG(filePath);
        TestFilePath_tail(filePath, false);
        fs::remove(filePath);
    }
}
//复制文件
void FILE_ACCESSOR::Copy_File(string old, string _new) {
    old = UTG(old);
    _new = UTG(_new);
    fs::copy(old, _new, fs::copy_options::recursive | fs::copy_options::overwrite_existing);
}
//检测文件夹是否存在
bool FILE_ACCESSOR::TestDir_exist(string path) {
    path = UTG(path);
    return fs::exists(path) && fs::is_directory(path);
}
//检测文件是否存在
bool FILE_ACCESSOR::TestFile_exist(string path) {
    path = UTG(path);
    return fs::exists(path) && fs::is_regular_file(path);
}
//检测同名文件并顺位
void FILE_ACCESSOR::Test_SamenameFile(string& name) {
    int size = name.size();
    int num = 1;
    while (TestFile_exist(name)) {
        if (name.size() == size)name += to_string(num);
        else {
            while (name.size() > size)
                name.pop_back();
            name += to_string(num);
        }
        num++;
    }
}
//文件改名
void FILE_ACCESSOR::ReName(string old, string _new) {
    if (TestDir_exist(old) || TestFile_exist(old)) {
        if (!TestDir_exist(_new) && !TestFile_exist(_new)) fs::rename(UTG(old), UTG(_new));
    }
}
//存档
void FILE_ACCESSOR::SaveSettings() {
    string name = GameSettings;
    name.pop_back();
    Create_Directory(name);
    string file = GameSettings + "settings.sav";
    SaveConfig(file);
    ofstream ofs(UTG(file), ios::binary);
    sets.SaveSettings(ofs);
    ofs.close();
}
void FILE_ACCESSOR::SaveGameLocks() {
    string name = GameSettings;
    name.pop_back();
    Create_Directory(name);
    string file = GameSettings + "gamelocks.sav";
    SaveConfig(file);
    ofstream ofs(UTG(file), ios::binary);
    sets.SaveLocks(ofs);
    ofs.close();
}
void FILE_ACCESSOR::SaveCustomMap(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, string filename, string oldname) {
    string name = "";
    if (sets.returnEdtmsg().mapkind == 1) {
        name = CustomMaps + filename;
        if (!oldname.empty()) {
            string old = CustomMaps + oldname;
            ReName(old, name);
        }
    }
    else if (sets.returnEdtmsg().mapkind == 2) {
        name = PassMaps + filename;
        if (!oldname.empty()) {
            string old = PassMaps + oldname;
            ReName(old, name);
        }
    }
    Create_Directory(name);
    name += "/";
    {//存储游戏对局参数
        ofstream ofs(UTG(name + "edtsettings.sav"), ios::binary);
        sets.SaveEdtsettings(ofs);
        ofs.close();
    }
    {//存储地图参数
        sets.setMapmessage();
        ofstream ofs(UTG(name + "mapmsgs.sav"), ios::binary);
        sets.SaveMapmsg(ofs);
        ofs.close();
    }
    vector<vector<Draw_map>>dm(sets.returnMapmsg().MAPSIZEY, vector<Draw_map>(sets.returnMapmsg().MAPSIZEX, {}));
    {//存储地图信息
        ofstream ofs(UTG(name + "map.sav"), ios::binary);
        for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
            for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
                m[i][j].Save(ofs);
                {
                    dm[i][j].army_num = m[i][j].army_num;
                    dm[i][j].build_num = m[i][j].build_num;
                    dm[i][j].map_num = m[i][j].map_num;
                    dm[i][j].fri = m[i][j].fri;
                    dm[i][j].vised = m[i][j].vised;
                    dm[i][j].setMapmsg(m[i][j].mapmsg);
                }
            }
        }
        ofs.close();
    }
    {//存储预览地图信息
        int x = sets.returnMapmsg().MAPSIZEX, y = sets.returnMapmsg().MAPSIZEY;
        ofstream ofs(UTG(name + "drawmap.sav"), ios::binary);
        ofs.write((const char*)&x, sizeof(x));
        ofs.write((const char*)&y, sizeof(y));
        for (int i = 0; i < y; ++i) {
            for (int j = 0; j < x; ++j) {
                dm[i][j].Save(ofs);
            }
        }
        ofs.close();
    }
    if (sets.returnEdtmsg().mapkind == 2) {//存储玩家信息
        for (int i = 0; i < players.size(); ++i) {
            ofstream ofs(UTG(name + "player" + to_string(i + 1) + ".sav"), ios::binary);
            players[i]->Save(ofs, true);
            ofs.close();
        }
    }
}
void FILE_ACCESSOR::SaveBKMap(vector<vector<MAP>>& m, string filename) {
    {
        string name = Menubackground + filename + ".sav";
        ofstream ofs(UTG(name), ios::binary);
        int x = sets.returnMapmsg().MAPSIZEX, y = sets.returnMapmsg().MAPSIZEY;
        ofs.write((const char*)&x, sizeof(x));
        ofs.write((const char*)&y, sizeof(y));
        for (int i = 0; i < y; ++i) {
            for (int j = 0; j < x; ++j) {
                ofs.write((const char*)&m[i][j].map_num, sizeof(m[i][j].map_num));
                ofs.write((const char*)&m[i][j].build_num, sizeof(m[i][j].build_num));
                ofs.write((const char*)&m[i][j].army_num, sizeof(m[i][j].army_num));
                ofs.write((const char*)&m[i][j].fri, sizeof(m[i][j].fri));
                int vised = m[i][j].vised;
                ofs.write((const char*)&vised, sizeof(vised));
                m[i][j].mapmsg.Save(ofs);
            }
        }
        ofs.close();
    }
}
void FILE_ACCESSOR::SaveRecord(vector<vector<MAP>>& m, string filename) {
    string name = GameRecord + filename;
    Create_Directory(name);
    name += "/";
    {
        vector<string>strs = { u8"游戏时间:" + GTU(sets.GetAssignTime(sets.returnStartTime())),u8"用时:" + sets.returnPlayTime(),
            u8"游戏回合:" + to_string(sets.returnGameTime()),u8"游戏结果:" + (string)(sets.returnGameWin() ? u8"胜利" : sets.returnGameFail() ? u8"失败" : u8"未知") };
        if (sets.returnGamemsg().mode != 1) {
            if (sets.returnPlayersStaticValue() == 1)strs.emplace_back(u8"游戏模式:遭遇战  等级:" +
                to_string(sets.returnGamemsg().GameLevel) + (string)(sets.returnGamemsg().WinCondition.empty() ? u8"  无尽模式" : u8""));
            else strs.emplace_back(u8"游戏模式:人机对战");
            if (sets.returnGamemsg().mode_CreateMap == 1)strs.emplace_back(u8"地图生成模式:随机");
            else if (sets.returnGamemsg().mode_CreateMap == 2) strs.emplace_back(u8"地图生成模式:指定种子");
            else if (sets.returnGamemsg().mode_CreateMap == 3) strs.emplace_back(u8"地图生成模式:内置地图");
            else strs.emplace_back(u8"地图生成模式:未知");
            strs.emplace_back(u8"地图种子:" + to_string(sets.returnGamemsg().seed));
            if (sets.returnGamemsg().WarFog == 1)strs.emplace_back(u8"战争迷雾:无");
            else if (sets.returnGamemsg().WarFog == 2)strs.emplace_back(u8"战争迷雾:轻度");
            else if (sets.returnGamemsg().WarFog == 3)strs.emplace_back(u8"战争迷雾:完全");
            else strs.emplace_back(u8"战争迷雾:未知");
            if (sets.returnGamemsg().BrithPlace == 1)strs.emplace_back(u8"出生点模式:随机");
            else if (sets.returnGamemsg().BrithPlace == 2)strs.emplace_back(u8"出生点模式:固定");
            else strs.emplace_back(u8"出生点模式:未知");
            if (!sets.returnGamemsg().WinCondition.empty()) {
                strs.emplace_back(u8"胜利条件：");
                if (sets.returnPlayersStaticValue() == 1) {
                    for (int i : sets.returnGamemsg().WinCondition) {
                        if (i == 1)strs.emplace_back(u8"    主城升至10级");
                        else if (i == 2)strs.emplace_back(u8"    建筑数量突破60");
                        else if (i == 3)strs.emplace_back(u8"    平民数量突破300");
                        else if (i == 4)strs.emplace_back(u8"    坚持200回合");
                    }
                }
                else {
                    for (int i : sets.returnGamemsg().WinCondition) {
                        if (i == 1)strs.emplace_back(u8"    摧毁所有敌对方主城");
                        else if (i == 2)strs.emplace_back(u8"    摧毁敌对方所有建筑");
                        else if (i == 3)strs.emplace_back(u8"    消灭敌对方所有单位");
                    }
                }
            }
            strs.emplace_back(u8"地图尺寸:" + to_string(sets.returnGamemsg().MAPX) + u8"*" + to_string(sets.returnGamemsg().MAPY));
            strs.emplace_back(u8"地图区块信息:");
            strs.emplace_back(u8"    平原：" + to_string(sets.returnMapKind(0)) + u8"  森林：" + to_string(sets.returnMapKind(1)) + u8"  山地：" + to_string(sets.returnMapKind(2)));
            strs.emplace_back(u8"    河流：" + to_string(sets.returnMapKind(3)) + u8"  沙漠：" + to_string(sets.returnMapKind(4)) + u8"  海洋：" + to_string(sets.returnMapKind(5)));
            if (sets.returnPlayersStaticValue() > 1) {
                strs.emplace_back(u8"玩家阵营:");
                string str = {};
                for (int i = 0; i < sets.returnPlayerAndCamp().camp.size(); ++i) {
                    str += (u8"阵营" + to_string(i + 1) + u8":");
                    if (sets.returnPlayerAndCamp().camp.size() > 4 && (i + 1) * 2 > sets.returnPlayerAndCamp().camp.size()) {
                        strs.emplace_back(str);
                        str = {};
                    }
                    for (int j = 0; j < sets.returnPlayerAndCamp().camp[i].size(); ++j) {
                        if (sets.returnPlayerAndCamp().camp[i][j] == sets.returnSelfmask())str += u8"p" + to_string(sets.returnPlayerAndCamp().camp[i][j]) + u8"(您) ";
                        else str += u8"p" + to_string(sets.returnPlayerAndCamp().camp[i][j]) + u8" ";
                    }
                }
                strs.emplace_back(str);
            }
        }
        else {
            if (sets.returnEdtmsg().name.empty())sets.returnEdtmsg().texts.emplace_back(u8"未知地图名称");
            else strs.emplace_back(sets.returnEdtmsg().name);
            strs.emplace_back(u8"地图尺寸:(" + to_string(sets.returnMapmsg().MAPSIZEX) + u8"*" + to_string(sets.returnMapmsg().MAPSIZEY) + u8")");

            strs.emplace_back(u8"区块统计:");
            string str = u8"  平原:" + to_string(sets.returnEdtmsg().mapnum[0]) + u8" 森林:" + to_string(sets.returnEdtmsg().mapnum[1]) + u8" 山地:" + to_string(sets.returnEdtmsg().mapnum[2]);
            strs.emplace_back(str);
            str = u8"  河流:" + to_string(sets.returnEdtmsg().mapnum[3]) + u8" 沙漠:" + to_string(sets.returnEdtmsg().mapnum[4]) + u8" 海洋:" + to_string(sets.returnEdtmsg().mapnum[5]);
            strs.emplace_back(str);

            strs.emplace_back(u8"有效面积:" + sets.returnEdtmsg().mapretio);
            strs.emplace_back(u8"初始资源额度:");
            strs.emplace_back(u8"  食物 " + to_string(sets.returnEdtmsg().res.食物) + u8" 木材" + to_string(sets.returnEdtmsg().res.木材));
            strs.emplace_back(u8"  石材 " + to_string(sets.returnEdtmsg().res.石材) + u8" 贝壳" + to_string(sets.returnEdtmsg().res.贝壳));

            strs.emplace_back(u8"胜利条件:");
            bool is = false;
            for (int i = 0; i < sets.returnEdtmsg().wins.size(); ++i) {
                if (sets.returnEdtmsg().wins[i].kind > 0) {
                    string str = {};
                    if (sets.returnEdtmsg().wins[i].kind == 11) str = u8"收集食物 ";
                    else if (sets.returnEdtmsg().wins[i].kind == 12) str = u8"收集木材 ";
                    else if (sets.returnEdtmsg().wins[i].kind == 13) str = u8"收集石材 ";
                    else if (sets.returnEdtmsg().wins[i].kind == 14) str = u8"收集贝壳 ";
                    else if (sets.returnEdtmsg().wins[i].kind == 15) str = u8"平民数量达 ";
                    else if (sets.returnEdtmsg().wins[i].kind == 16) str = u8"建筑数量达 ";
                    else if (sets.returnEdtmsg().wins[i].kind == 17) str = u8"占领地图区块超2/3";
                    else if (sets.returnEdtmsg().wins[i].kind == 18) str = u8"摧毁所有民居";
                    else if (sets.returnEdtmsg().wins[i].kind == 19) str = u8"摧毁所有建筑";
                    else if (sets.returnEdtmsg().wins[i].kind == 20) str = u8"防守回合 ";
                    if (sets.returnEdtmsg().wins[i].need) {
                        if (sets.returnEdtmsg().wins[i].kind == 11 || sets.returnEdtmsg().wins[i].kind == 12 || sets.returnEdtmsg().wins[i].kind == 13 ||
                            sets.returnEdtmsg().wins[i].kind == 14 || sets.returnEdtmsg().wins[i].kind == 15 ||
                            sets.returnEdtmsg().wins[i].kind == 16 || sets.returnEdtmsg().wins[i].kind == 20)str += to_string(sets.returnEdtmsg().wins[i].value);
                    }
                    is = true;
                    strs.emplace_back(u8"  " + str);
                }
            }
            if (!is) { strs.pop_back(); }
            is = false;
            strs.emplace_back(u8"附加失败条件(不对人机作用):");
            for (int i = 0; i < sets.returnEdtmsg().wins.size(); ++i) {
                if (sets.returnEdtmsg().wins[i].kind < 0) {
                    string str = {};
                    if (sets.returnEdtmsg().wins[i].kind == -1) str = u8"任一资源项负增长且库存耗尽";
                    else if (sets.returnEdtmsg().wins[i].kind == -2) str = u8"民居(主城与民房)全部损毁拆除";
                    is = true;
                    strs.emplace_back(u8"  " + str);
                }
            }
            if (!is) { strs.pop_back(); }

            if (sets.returnEdtmsg().aiBuildandUpgarde)sets.returnEdtmsg().texts.emplace_back(u8"允许人机发展");
            else strs.emplace_back(u8"禁止人机发展");
            if (sets.returnEdtmsg().playerBuildandUpgarde)sets.returnEdtmsg().texts.emplace_back(u8"允许玩家发展");
            else strs.emplace_back(u8"禁止玩家发展");
            if (sets.returnEdtmsg().auther.empty())strs.emplace_back(u8"作者:未知地图作者");
            else strs.emplace_back(u8"作者:" + sets.returnEdtmsg().auther);
            if (sets.returnEdtmsg().version.empty())strs.emplace_back(u8"版本:未知地图版本");
            else strs.emplace_back(u8"版本:" + sets.returnEdtmsg().version);
        }
        strs.emplace_back(u8"玩家数据统计:");
        for (int n = 0; n < sets.returnPlayerAndCamp().camp.size(); ++n) {
            for (int m = 0; m < sets.returnPlayerAndCamp().camp[n].size(); ++m) {
                if (sets.returnPlayersStaticValue() == 1 && !sets.testCampTrue(sets.returnPlayerAndCamp().camp[n][m], sets.returnSelfmask()))continue;
                Game_Statistics gm = sets.returnPlayersStatic(sets.returnPlayerAndCamp().camp[n][m] - 1);//18
                vector<string>strt = { u8"玩家" + to_string(sets.returnPlayerAndCamp().camp[n][m]) + (string)(sets.returnPlayerAndCamp().camp[n][m] == sets.returnSelfmask() ? u8"(您)" : u8""),
                    u8"建造建筑：" + to_string(gm.build) + u8" 建筑拆除/被毁：" + to_string(gm.losebuild),
                    u8"单位训练：" + to_string(gm.train) + u8" 单位遣散/死亡：" + to_string(gm.deadunit) ,
                    u8"平民入住：" + to_string(gm.get_civilian) + u8" 平民离开/死亡：" + to_string(gm.dead_civilian) ,
                    u8"摧毁敌方建筑：" + to_string(gm.des_building) + u8" 击杀敌方单位：" + to_string(gm.kill_unit),
                    u8"获取食物：" + to_string(gm.get_food) + u8" 消耗食物：" + to_string(gm.used_food) ,
                    u8"获取木材：" + to_string(gm.get_wood) + u8" 消耗木材：" + to_string(gm.used_wood),
                    u8"获取石材：" + to_string(gm.get_stone) + u8" 消耗石材：" + to_string(gm.used_stone) ,
                    u8"获取贝壳：" + to_string(gm.get_money) + u8" 消耗贝壳：" + to_string(gm.used_money),
                    u8"环境改造：" + to_string(gm.tran_environment) };
                for (string& str : strt)strs.emplace_back(str);
            }
        }
        ofstream ofs(UTG(name + "explain.sav"), ios::binary);
        size_t size = strs.size();
        ofs.write((const char*)&size, sizeof(size));
        for (const string& str : strs) {
            size = str.size();
            ofs.write((const char*)&size, sizeof(size));
            ofs.write(str.data(), size);
        }
        ofs.close();
    }
    {
        ofstream ofs(UTG(name + "map.sav"), ios::binary);
        int x = sets.returnMapmsg().MAPSIZEX, y = sets.returnMapmsg().MAPSIZEY;
        ofs.write((const char*)&x, sizeof(x));
        ofs.write((const char*)&y, sizeof(y));
        for (int i = 0; i < y; ++i) {
            for (int j = 0; j < x; ++j) {
                ofs.write((const char*)&m[i][j].map_num, sizeof(m[i][j].map_num));
                ofs.write((const char*)&m[i][j].build_num, sizeof(m[i][j].build_num));
                ofs.write((const char*)&m[i][j].army_num, sizeof(m[i][j].army_num));
                ofs.write((const char*)&m[i][j].fri, sizeof(m[i][j].fri));
                int vised = m[i][j].vised;
                ofs.write((const char*)&vised, sizeof(vised));
                m[i][j].mapmsg.Save(ofs);
            }
        }
        ofs.close();
    }
}

void FILE_ACCESSOR::SaveLockMapPlaymsg() {
    if (sets.returnGameWin()) {
        sets.setEdtPlaymsg(GTU(sets.GetAssignTime(sets.returnStartTime())), sets.returnPlayTime());
        string name = LockMaps + sets.returnEdtmsg().name + "/";
        {//存储游戏对局参数
            ofstream ofs(UTG(name + "edtsettings.sav"), ios::binary);
            sets.SaveEdtsettings(ofs);
            ofs.close();
            sets.SetLocks(1, sets.returnEdtmsg().passmask);
            if (sets.returnEdtmsg().passmask == 4)sets.SetLocks(2, 0);
        }
    }
}
//读档
void FILE_ACCESSOR::LoadSettings() {
    string name = GameSettings + "settings.sav";
    if (!TestFile_exist(name))return;
    ifstream ifs(UTG(name), ios::binary);
    sets.LoadSettings(ifs);
    ifs.close();
}
void FILE_ACCESSOR::LoadGameLocks() {
    string name = GameSettings + "gamelocks.sav";
    if (!TestFile_exist(name))return;
    ifstream ifs(UTG(name), ios::binary);
    sets.LoadLocks(ifs);
    ifs.close();
}
void FILE_ACCESSOR::LoadGameMap(vector<vector<Draw_map>>& m, vector<string>& strs, vector<int>& camp, string filename) {
    string name = ArchivedFile + filename;
    if (!TestDir_exist(name))return;
    name += "/";
    Gamemode_Message gm;
    Map_Message ms;
    Player_Camp pc;
    {
        ifstream ifs(UTG(name + "gamesettings.sav"), ios::binary);
        gm.Load(ifs);
        ms.Load(ifs);
        pc.Load(ifs);
        ifs.close();
        for (int i = 0; i < pc.camp.size(); ++i) {
            for (int j = 0; j < pc.camp[i].size(); ++j) {
                if (pc.self_mask == pc.camp[i][j]) {
                    camp = pc.camp[i];
                    break;
                }
            }
            if (!camp.empty())break;
        }
    }
    {
        ifstream ifs(UTG(name + "gamepreviewmsg.sav"), ios::binary);
        uint32_t size;
        ifs.read((char*)&size, sizeof(size));
        strs.resize(size);
        for (string& str : strs) {
            ifs.read((char*)&size, sizeof(size));
            str.resize(size);
            ifs.read(&str[0], size);
        }
        ifs.close();
    }
    {
        m.clear();
        ifstream ifs(UTG(name + "drawmap.sav"), ios::binary);
        int x, y;
        ifs.read((char*)&x, sizeof(x));
        ifs.read((char*)&y, sizeof(y));
        for (int i = 0; i < y; ++i) {
            vector<Draw_map>a = {};
            for (int j = 0; j < x; ++j) {
                Draw_map p;
                p.Load(ifs);
                a.emplace_back(p);
            }
            m.emplace_back(a);
        }
        ifs.close();
    }
}
void FILE_ACCESSOR::LoadBKMap(vector<vector<Draw_map>>& m, Menumapmsg& mp, string filename) {
    {
        m.clear();
        ifstream ifs(UTG(filename), ios::binary);
        int x = 0, y = 0;
        ifs.read((char*)&x, sizeof(x));
        ifs.read((char*)&y, sizeof(y));
        mp.x = x;
        mp.y = y;
        for (int i = 0; i < y; ++i) {
            vector<Draw_map>a = {};
            for (int j = 0; j < x; ++j) {
                Draw_map p;
                p.Load(ifs);
                a.emplace_back(p);
            }
            m.emplace_back(a);
        }
        ifs.close();
    }
}

void FILE_ACCESSOR::LoadCustomMap(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, string filename, int& playersnum) {
    string name = "";
    if (sets.returnGamemsg().mode != 1) name = CustomMaps + filename;
    else {
        if (sets.returnEdtmsg().isLockmap)name = LockMaps + filename;
        else name = PassMaps + filename;
    }
    if (!TestDir_exist(name))return;
    name += "/";
    {//读取设置配置信息
        bool lock = sets.returnEdtmsg().isLockmap;
        int passmask = sets.returnEdtmsg().passmask;
        ifstream ifs(UTG(name + "edtsettings.sav"), ios::binary);
        sets.LoadEdtsettings(ifs);
        sets.setEdtLockmsg(lock);
        sets.setEdtPassmask(passmask);
        ifs.close();
    }
    {//读取地图配置信息
        ifstream ifs(UTG(name + "mapmsgs.sav"), ios::binary);
        sets.LoadMapmsg(ifs);
        ifs.close();
        SIZE = sets.returnMapmsg().DSIZE;
    }
    {//读取地图信息
        m.clear();
        ifstream ifs(UTG(name + "map.sav"), ios::binary);
        for (int i = 0; i < sets.returnMapmsg().MAPSIZEY; ++i) {
            vector<MAP>a = {};
            for (int j = 0; j < sets.returnMapmsg().MAPSIZEX; ++j) {
                MAP p;
                p.Load(ifs);
                a.emplace_back(p);
            }
            m.emplace_back(a);
        }
        ifs.close();
    }
    if (sets.returnGamemsg().mode == 1) {
        Player_Camp camp;
        for (int i = 1; i <= sets.returnEdtmsg().players; ++i)camp.Playernums.emplace_back(i);
        vector<int>v = {};
        for (int i = 1; i <= sets.returnEdtmsg().players; ++i) {
            if (i == 1) {
                v.emplace_back(i);
                camp.camp.emplace_back(v);
                v.clear();
            }
            else  v.emplace_back(i);
        }
        camp.camp.emplace_back(v);
        sets.setPlayerAndCamp(camp);
        sets.setSelf(1);
        //读取玩家信息
        players.clear();
        for (int i = 0; i < sets.returnPlayernums(); ++i) {
            ifstream ifs(UTG(name + "player" + to_string(i + 1) + ".sav"), ios::binary);
            if (!TestFile_exist(name + "player" + to_string(i + 1) + ".sav"))continue;
            int num = 0;
            ifs.read((char*)&num, sizeof(num));
            if (num == 1) {
                players.emplace_back(make_shared<PLAYER>(ifs, true));
                sets.PushAGameStatistic();
            }
            else if (num == 2) {
                players.emplace_back(make_shared<PLAYER_AI>(ifs, true));
                sets.PushAGameStatistic();
            }
            ifs.close();
        }
        {
            for (int i = 0; i < sets.returnEdtmsg().wins.size(); ++i) {
                if (sets.returnEdtmsg().wins[i].kind == 20 && sets.returnPlayernums() == 1) {
                    players.emplace_back(make_shared<PLAYER_AI>(2, 2));
                    {
                        Player_Camp camp;
                        for (int n = 0; n < players.size(); ++n) {
                            camp.Playernums.emplace_back(players[n]->returnfri());
                            vector<int>vec = { players[n]->returnfri() };
                            camp.camp.emplace_back(vec);
                        }
                        sets.setPlayerAndCamp(camp);
                        sets.setSelf(1);
                        sets.setEdtMTC(true);
                    }
                    break;
                }
            }
            playersnum = players.size();
        }
    }
    else {
        players.clear();
        if (sets.returnGamemsg().mode == 2) {
            Player_Camp camp;
            for (int i = 1; i <= 2; ++i)camp.Playernums.emplace_back(i);
            vector<vector<int>>v = { {1},{2} };
            camp.camp = v;
            sets.setPlayerAndCamp(camp);
            sets.setSelf(1);
            if (sets.returnGamemsg().BrithPlace == 2) {
                int num = 0;
                for (int i = 0; i < sets.returnPlayerAndCamp().camp.size(); ++i) {
                    for (int j = 0; j < sets.returnPlayerAndCamp().camp[i].size(); ++j) {
                        if (sets.returnPlayerAndCamp().self_mask == sets.returnPlayerAndCamp().camp[i][j]) {
                            RBP rbp = {};
                            if (sets.returnEdtmsg().brithplace.size() > num)rbp = sets.returnEdtmsg().brithplace[num];
                            players.emplace_back(make_shared<PLAYER>(m, sets.returnPlayerAndCamp().camp[i][j], sets.returnPlayerAndCamp().camp[i][j], rbp));
                            sets.PushAGameStatistic();
                        }
                        else {
                            RBP rbp = {};
                            if (sets.returnEdtmsg().brithplace.size() > num)rbp = sets.returnEdtmsg().brithplace[num];
                            players.emplace_back(make_shared<PLAYER_AI>(sets.returnPlayerAndCamp().camp[i][j], sets.returnPlayerAndCamp().camp[i][j]));
                        }
                        num++;
                    }
                }
            }
            else if (sets.returnGamemsg().BrithPlace == 1) {
                for (int i = 1; i <= sets.returnPlayerAndCamp().Playernums.size(); ++i) {
                    if (sets.returnPlayerAndCamp().self_mask == i) {
                        players.emplace_back(make_shared<PLAYER>(m, i, i));
                        sets.PushAGameStatistic();
                    }
                    else players.emplace_back(make_shared<PLAYER_AI>(i, i));
                }
            }
        }
        else if (sets.returnGamemsg().mode == 3) {
            if (sets.returnGamemsg().BrithPlace == 2) {
                int num = 0;
                for (int i = 0; i < sets.returnPlayerAndCamp().camp.size(); ++i) {
                    for (int j = 0; j < sets.returnPlayerAndCamp().camp[i].size(); ++j) {
                        if (sets.returnPlayerAndCamp().self_mask == sets.returnPlayerAndCamp().camp[i][j]) {
                            RBP rbp = {};
                            if (sets.returnEdtmsg().brithplace.size() > num)rbp = sets.returnEdtmsg().brithplace[num];
                            players.emplace_back(make_shared<PLAYER>(m, sets.returnPlayerAndCamp().camp[i][j], sets.returnPlayerAndCamp().camp[i][j], rbp));
                        }
                        else {
                            RBP rbp = {};
                            if (sets.returnEdtmsg().brithplace.size() > num)rbp = sets.returnEdtmsg().brithplace[num];
                            players.emplace_back(make_shared<PLAYER_AI>(m, sets.returnPlayerAndCamp().camp[i][j], sets.returnPlayerAndCamp().camp[i][j], rbp));
                        }
                        sets.PushAGameStatistic();
                        num++;
                    }
                }
            }
            else if (sets.returnGamemsg().BrithPlace == 1) {
                for (int i = 1; i <= sets.returnPlayerAndCamp().Playernums.size(); ++i) {
                    if (sets.returnPlayerAndCamp().self_mask == i) players.emplace_back(make_shared<PLAYER>(m, i, i));
                    else players.emplace_back(make_shared<PLAYER_AI>(m, i, i));
                    sets.PushAGameStatistic();
                }
            }
        }
        playersnum = sets.returnPlayerAndCamp().Playernums.size();
    }
}
void FILE_ACCESSOR::LoadCustomDrawmap(vector<vector<Draw_map>>& m, vector<string>& strs, Editor_MapMessage& em, string filename, int cuskind) {
    string name = "";
    if (em.mapkind == 1) name = CustomMaps + filename;
    else if (em.mapkind == 2) {
        if (cuskind)name = LockMaps + filename;
        else name = PassMaps + filename;
    }
    if (!TestDir_exist(name))return;
    name += "/";
    Map_Message ms;
    {
        ifstream ifs(UTG(name + "edtsettings.sav"), ios::binary);
        em.Load(ifs);
        ifs.close();
        strs = em.texts;
    }
    {
        ifstream ifs(UTG(name + "mapmsgs.sav"), ios::binary);
        ms.Load(ifs);
        ifs.close();
    }
    {
        m.clear();
        ifstream ifs(UTG(name + "drawmap.sav"), ios::binary);
        int x = 0, y = 0;
        ifs.read((char*)&x, sizeof(x));
        ifs.read((char*)&y, sizeof(y));
        for (int i = 0; i < y; ++i) {
            vector<Draw_map>a = {};
            for (int j = 0; j < x; ++j) {
                Draw_map p;
                p.Load(ifs);
                a.emplace_back(p);
            }
            m.emplace_back(a);
        }
        ifs.close();
    }
}

void FILE_ACCESSOR::LoadRecord(vector<vector<Draw_map>>& m, vector<string>& strs, string filename) {
    string name = GameRecord + filename;
    if (!TestDir_exist(name))return;
    name += "/";
    {
        ifstream ifs(UTG(name + "explain.sav"), ios::binary);
        size_t size;
        ifs.read((char*)&size, sizeof(size));
        strs.resize(size);
        for (string& str : strs) {
            ifs.read((char*)&size, sizeof(size));
            str.resize(size);
            ifs.read(&str[0], size);
        }
        ifs.close();
    }
    {
        m.clear();
        ifstream ifs(UTG(name + "map.sav"), ios::binary);
        int x = 0, y = 0;
        ifs.read((char*)&x, sizeof(x));
        ifs.read((char*)&y, sizeof(y));
        for (int i = 0; i < y; ++i) {
            vector<Draw_map>a = {};
            for (int j = 0; j < x; ++j) {
                Draw_map p;
                p.Load(ifs);
                a.emplace_back(p);
            }
            m.emplace_back(a);
        }
        ifs.close();
    }
}

void FILE_ACCESSOR::DeleteRecords() {
    GET_FILE_MESSAGES getRecords;
    getRecords.setGDMmsg(GameRecord);
    vector<string>strs = getRecords.getFileNames();
    for (string str : strs) {
        string path = GameRecord + GTU(str);
        Delete_Directory(path);
    }
}
void FILE_ACCESSOR::FlashLockMapsMsg() {
    GET_FILE_MESSAGES getLockmaps;
    getLockmaps.setGDMmsg(LockMaps);
    vector<string>strs = getLockmaps.getFileNames();
    for (string str : strs) {
        string path = "./gamefiles/passmaps/lockagain/" + GTU(str) + "/edtsettings.sav";
        string newpath = LockMaps + GTU(str) + "/edtsettings.sav";
        Copy_File(path, newpath);
    }
}

string FILE_ACCESSOR::returnAf() {
    return ArchivedFile;
}
string FILE_ACCESSOR::returnGf() {
    return GameSettings;
}
string FILE_ACCESSOR::returnMf() {
    return Menubackground;
}
string FILE_ACCESSOR::returnCf() {
    return CustomMaps;
}
string FILE_ACCESSOR::returnPf() {
    return PassMaps;
}
string FILE_ACCESSOR::returnLf() {
    return LockMaps;
}
string FILE_ACCESSOR::returnRf() {
    return GameRecord;
}
