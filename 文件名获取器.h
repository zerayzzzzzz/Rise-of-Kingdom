#pragma once
#include"总包含.h"
namespace fs = std::filesystem;
using namespace std;

class GET_FILE_MESSAGES {
private:
    vector<string>filenames = {};
    bool haveTail = false;
    string diretory = "";
    string cachename = "";
    //定义在功能函数cpp
    void getFileNames_andtail(string diretory);
    void getFileNames_notail(string diretory);
    void getFileNames_testandtail(string diretory, string tail);
    void getFileNames_testnotail(string diretory, string tail);
    void getDirectory(string dir);
    void testDirFormat(string& dir);
    void testCacheFormat(string& cache);
public:
    GET_FILE_MESSAGES() {};
    GET_FILE_MESSAGES(string dir, string tail, bool get_tail);

    void setGFMmsg(string dir, string tail, bool get_tail);
    void setGDMmsg(string dir);

    void setFileNames();

    vector<string> getFileNames();
    vector<string> getFilesPath();
    string getAntoneFilename();
    string getNowFilename();

    void Clearmsg();
};
