#ifndef WINKEYBOARD_H
#define WINKEYBOARD_H
#include "IODevice.h"
#include <thread>

/*
1.) Block until a character 

*/

class Keyboard : IODevice {
	uint32_t charRegAddr;
	uint32_t readyRegAddr;
	bool isRunning;
	std::thread *mainloopThread;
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