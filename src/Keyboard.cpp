#include "../header/Keyboard.h"
#include "../header/MemoryController.h"
#include <Windows.h>


Keyboard::Keyboard(){
	charRegAddr = 0;
	readyRegAddr = 0;
	memoryController = nullptr;
	this->isRunning = false;
}
Keyboard::Keyboard(MemoryController* memoryController, uint32_t charRegAddr, uint32_t readyRegAddr){
	this->memoryController = memoryController;
	this->charRegAddr = charRegAddr;
	this->readyRegAddr = readyRegAddr;
	this->isRunning = false;
}
Keyboard::~Keyboard(){
	
	if (mainloopThread->joinable() && (mainloopThread != nullptr)) {
		mainloopThread->join();
	}
}

void Keyboard::mainloop() {
	INPUT_RECORD irInBuff;
	DWORD cNumRead;
	HANDLE hInput = GetStdHandle(STD_INPUT_HANDLE);
	while (isRunning) {
		ReadConsoleInput(hInput, &irInBuff, 1, &cNumRead);

		if (irInBuff.EventType == KEY_EVENT && irInBuff.Event.KeyEvent.bKeyDown) {
			KEY_EVENT_RECORD ker = irInBuff.Event.KeyEvent;
			uint32_t key = (uint32_t)irInBuff.Event.KeyEvent.uChar.AsciiChar;
			memoryController->writeByte(charRegAddr, key);
			memoryController->setReadyReg(readyRegAddr, 1);
		}
		
	}
}

void Keyboard::start(){
	HANDLE inHandle = GetStdHandle(STD_INPUT_HANDLE);
	GetConsoleMode(inHandle, &origMode);
	SetConsoleMode(inHandle, origMode & ~(ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT));

	isRunning = true;
	mainloopThread = new std::thread(&Keyboard::mainloop, this);
}

void Keyboard::stop(){
	HANDLE inHandle = GetStdHandle(STD_INPUT_HANDLE);
	SetConsoleMode(inHandle, origMode);
	this->isRunning = false;
}

void Keyboard::signal(){}
