#pragma once
#include"全局链接器.h"
class PLAY_SOUND {
    // ========== 播放 ==========
    // 播放背景音乐：-1 = 无限循环
    //Mix_PlayMusic(bgm, -1);
    // ========== 控制示例 ==========
    // Mix_PauseMusic();    // 暂停
    // Mix_ResumeMusic();   // 继续
    // Mix_HaltMusic();     // 停止
private:
    vector<Mix_Chunk*>sounds = {};
    Mix_Music* bgm = NULL;
    GET_FILE_MESSAGES getMusics;
    LARGE_INTEGER mstartCount = {}, mendCount = {}, mF = {};

    // 玩家自身音效倍率
    const float PLAYER_VOL = 1.0f;
    // AI人机音效倍率
    const float AI_VOL = 0.7f;

    struct SetStatus {
        atomic<bool> changed = false;
        atomic<bool> stop_bgm = false;
        atomic<bool> stop_sound = false;
        atomic<int> bgmVolumeValue = 128;
        atomic<int> soundVolumeValue = 128;
    }SetStatus;

    struct PlayBGMStatus {
        thread audio_thread;
        atomic<bool> first = false;
        atomic<bool> is_break = false;
        atomic<bool> changed = false;
        atomic<bool> menu = false;
        atomic<bool> playing = false;
        struct playingStatus {
            atomic<bool> gameover = false;
        }playingStatus;
    }PlayBGMStatus;

    struct TestSound {
        struct soundmsg {
            int kind = 0;
            int chunk = -1;
        };
        vector<soundmsg>sounds = {};
        int nums[25] = { 0 };
    }testsound;

    // 加载WAV音效，返回Chunk指针（只在初始化调用）
    Mix_Chunk* LoadSound(const std::string& wavPath);

    void playbgm();
public:
    bool InitPlay_Sound();
    void PlayMusic();
    void playsound(int mask, int id = 0);

    void setSetStatus_stop_bgm(bool changed);
    void setSetStatus_stop_sound(bool changed);
    void setPlayBGMStatus_menu();
    void setPlayBGMStatus_playing();
    void setValue_bgm(int num);
    void setValue_sound(int num);

    void SetReadMusicPath(string str);

    string return_playingMusic();

    void DestoryMusiceRes();
};

