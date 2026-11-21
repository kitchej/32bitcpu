#include "../header/LC32_Globals.h"

std::string getOpcodeStr(Opcode op) {
	static const std::string unknown = "???";
	auto it = opcodeNames.find(op);
	return it != opcodeNames.end() ? it->second : unknown;
}

std::string getRegisterStr(Register r) {
	static const std::string unknown = "??";
	auto it = registerNames.find(r);
	return it != registerNames.end() ? it->second : unknown;
}