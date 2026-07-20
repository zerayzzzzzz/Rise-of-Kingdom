#pragma once
#include"总包含.h"
#include"全局链接器.h"
using namespace std;
namespace fs = filesystem;

class PLAYER_AI;

class FILE_ACCESSOR {
private:
    GET_FILE_MESSAGES getFileNames;
    void TestFilePath_tail(string& path, bool y = true);

    string ArchivedFile = "./gamefiles/archived/";//存档文件存放位置（项目同级目录）
    string GameSettings = "./gamefiles/gamesettings/";//游戏设置存放位置（项目同级目录）
    string Menubackground = "./gamefiles/MainMenuBackground/";//游戏主界面流动画面存储目录（项目同级目录）
    string CustomMaps = "./gamefiles/custommap/";//自定义/内置地图存储目录（项目同级目录）
    string LockMaps = "./gamefiles/passmaps/lockmaps/";//自制关卡存储目录（项目同级目录）
    string PassMaps = "./gamefiles/passmaps/custommaps/";//自制关卡存储目录（项目同级目录）
    string GameRecord = "./gamefiles/record/";//游戏结束后保存记录位置（项目同级目录）
public:
    void setFile_Accessor();
    //创建文件夹
    void Create_Directory(string filePath, string fileName = {});
    //删除文件夹
    void Delete_Directory(string filePath);
    //创建文件
    void SaveConfig(string path);
    //删除文件
    void Delete_File(string filePath);
    //复制文件
    void Copy_File(string old, string _new);
    //检测文件夹是否存在
    bool TestDir_exist(string path);
    //检测文件是否存在
    bool TestFile_exist(string path);
    //检测同名文件并顺位
    void Test_SamenameFile(string& name);
    //文件改名
    void ReName(string old, string _new);
    //存档
    void SaveSettings();
    void SaveGameLocks();
    void SaveGame(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, string filename, bool Overwriting);
    void SaveCustomMap(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, string filename, string oldname = {});
    void SaveBKMap(vector<vector<MAP>>& m, string filename);
    void SaveRecord(vector<vector<MAP>>& m, string filename);

    void SaveLockMapPlaymsg();
    //读档
    void LoadSettings();
    void LoadGameLocks();
    void LoadGame(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, string filename, int& playersnum);
    void LoadGameMap(vector<vector<Draw_map>>& m, vector<string>& strs, vector<int>& camp, string filename);
    void LoadBKMap(vector<vector<Draw_map>>& m, Menumapmsg& mp, string filename);

    void LoadCustomMap(vector<vector<MAP>>& m, vector<shared_ptr<PLAYERMESSAGE>>& players, string filename, int& playersnum);
    void LoadCustomDrawmap(vector<vector<Draw_map>>& m, vector<string>& strs, Editor_MapMessage& em, string filename, int cuskind = 0);

    void LoadRecord(vector<vector<Draw_map>>& m, vector<string>& strs, string filename);

    void DeleteRecords();
    void FlashLockMapsMsg();

    string returnAf();
    string returnGf();
    string returnMf();
    string returnCf();
    string returnPf();
    string returnLf();
    string returnRf();
};

