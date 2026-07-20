#pragma once
#include"总包含.h"
class StaticLock {
public:
	static StaticLock& GetLock();
	std::mutex MapmsgLock;
	//禁止拷贝和移动，防止意外复制出多个锁
	StaticLock(const StaticLock&) = delete;
	StaticLock& operator=(const StaticLock&) = delete;
	StaticLock(StaticLock&&) = delete;
	StaticLock& operator =(StaticLock&&) = delete;
private:
	StaticLock() = default;
	~StaticLock() = default;
};