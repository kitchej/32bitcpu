#ifndef WINKEYBOARD_H
#define WINKEYBOARD_H
#include "IODevice.h"

/*
1.) Block until a character 

*/

class WinKeyboard : IODevice {
	uint32_t charRegAddr;
	uint32_t readyRegAddr;
	bool stopped;
public:
	WinKeyboard();
	WinKeyboard(MemoryController* memoryController, uint32_t charRegAddr, uint32_t readyRegAddr);
	~WinKeyboard();
	void start();
	void stop();
	void signal() override;
};

#endif