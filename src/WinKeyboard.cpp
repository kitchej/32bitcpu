#include "../header/WinKeyboard.h"
#include "../header/MemoryController.h"

WinKeyboard::WinKeyboard(){
	charRegAddr = 0;
	readyRegAddr = 0;
	memoryController = nullptr;
	this->stopped = true;
}
WinKeyboard::WinKeyboard(MemoryController* memoryController, uint32_t charRegAddr, uint32_t readyRegAddr){
	this->memoryController = memoryController;
	this->charRegAddr = charRegAddr;
	this->readyRegAddr = readyRegAddr;
	this->stopped = true;
}
WinKeyboard::~WinKeyboard(){}
void WinKeyboard::start(){
	while (!stopped) {
		memoryController->writeByte(charRegAddr, (uint32_t)getchar());
		memoryController->setReadyReg(readyRegAddr, 1);
	}
	
}
void WinKeyboard::stop(){
	this->stopped = true;
}

void WinKeyboard::signal(){

}
