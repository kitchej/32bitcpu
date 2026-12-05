#include "../header/Keyboard.h"
#include "../header/MemoryController.h"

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
	while (isRunning) {
		memoryController->writeByte(charRegAddr, (uint32_t)getchar());
		memoryController->setReadyReg(readyRegAddr, 1);
	}
}

void Keyboard::start(){
	isRunning = true;
	mainloopThread = new std::thread(&Keyboard::mainloop, this);
}

void Keyboard::stop(){
	this->isRunning = false;
}

void Keyboard::signal(){}
