#ifndef WINKEYBOARD_H
#define WINKEYBOARD_H
#include <Windows.h>
#include "IODevice.h"
#include <thread>



class Keyboard : IODevice {
	uint32_t charRegAddr;
	uint32_t readyRegAddr;
	bool isRunning;
	std::thread *mainloopThread;
	DWORD origMode;
	HANDLE inHandle;
	void mainloop();
public:
	Keyboard();
	Keyboard(MemoryController* memoryController, uint32_t charRegAddr, uint32_t readyRegAddr);
	~Keyboard();
	void start();
	void stop();
	void signal() override;
};

#endif