#pragma once
#include<SDL_syswm.h>
#include <Shobjidl.h>
#pragma comment(lib, "Shell32.lib")

class DrawWinFileController {
public:
	HWND GetSDLWindowHandle(SDL_Window* win);
	/**
	 * 弹出系统【打开文件】对话框
	 * @param ownerWnd 父窗口句柄(SDL窗口句柄)
	 * @param filter 后缀过滤 例:L"音频文件(*.mp3;*.wav)|*.mp3;*.wav"
	 * @return 选中文件UTF-8绝对路径，取消返回空字符串
	 */
	std::string DrawWindowsFileController(HWND ownerWnd, const wchar_t* filter);

	HWND GetSdlHwnd(SDL_Window* win);
	std::string SelectFolder_Modern(SDL_Window* sdlWin, const wchar_t* title = L"选择文件夹");

};