#include "../header/Keyboard.h"
#include "../header/MemoryController.h"
#include <Windows.h>


Keyboard::Keyboard(){
	this->charRegAddr = 0;
	this->readyRegAddr = 0;
	this->memoryController = nullptr;
	this->isRunning = false;
	this->inHandle = GetStdHandle(STD_INPUT_HANDLE);
	GetConsoleMode(inHandle, &this->origMode);
}
Keyboard::Keyboard(MemoryController* memoryController, uint32_t charRegAddr, uint32_t readyRegAddr){
	this->memoryController = memoryController;
	this->charRegAddr = charRegAddr;
	this->readyRegAddr = readyRegAddr;
	this->isRunning = false;
	this->inHandle = GetStdHandle(STD_INPUT_HANDLE);
	GetConsoleMode(inHandle, &this->origMode);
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
		uint32_t key;
		if (irInBuff.EventType == KEY_EVENT && irInBuff.Event.KeyEvent.bKeyDown) {
			KEY_EVENT_RECORD ker = irInBuff.Event.KeyEvent;
			if (irInBuff.Event.KeyEvent.uChar.AsciiChar == '\r') {
				key = (uint32_t)'\n';
			}
			else {
				key = (uint32_t)irInBuff.Event.KeyEvent.uChar.AsciiChar;
			}
			
			memoryController->writeByte(charRegAddr, key);
			memoryController->setReadyReg(readyRegAddr, 1);
		}
		
	}
}

void Keyboard::start(){
	SetConsoleMode(inHandle, origMode & ~(ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT));
	isRunning = true;
	mainloopThread = new std::thread(&Keyboard::mainloop, this);
}

void Keyboard::stop(){
	SetConsoleMode(inHandle, origMode);
	this->isRunning = false;
}

void Keyboard::signal(){}
