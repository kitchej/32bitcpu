#ifndef CPU32BITGLOBALS_H
#define CPU32BITGLOBALS_H
#include <cstdint>
#include <map>
#include <string>

constexpr size_t TOTAL_MEMORY_SIZE = 134217728;
constexpr size_t GENERAL_MEMORY_SIZE = 133070848; // 127 MB
constexpr size_t KERNAL_MEMORY_SIZE = 16384;     // 16 KB
constexpr size_t IO_MEMORY_SIZE = 65536;     // 64 KB

constexpr size_t KERNAL_MEMORY_OFFSET = 0x00;
constexpr size_t KERNAL_MEMORY_END = 0x3FFF;
constexpr size_t IO_MEMORY_OFFSET = 0x4000;
constexpr size_t GENERAL_MEMORY_OFFSET = 0x18000;

static_assert(KERNAL_MEMORY_OFFSET + KERNAL_MEMORY_SIZE <= IO_MEMORY_OFFSET,
	"Kernel region overlaps IO region");
static_assert(IO_MEMORY_OFFSET + IO_MEMORY_SIZE <= GENERAL_MEMORY_OFFSET,
	"IO region overlaps general memory");
static_assert(GENERAL_MEMORY_OFFSET + GENERAL_MEMORY_SIZE <= TOTAL_MEMORY_SIZE,
	"general memory region exceeds total memory");

constexpr size_t HARDWARE_INTERRUPT_TABLE = 0X3FFC;
constexpr size_t SOFTWARE_INTERRUPT_TABLE = 0x14000;

enum class Opcode : uint8_t {
	NOP = 0,
	ADD,
	ADDI,
	AND,
	ANDI,
	BRN,
	BRP,
	BRZ,
	DIV,
	JAL,
	JMP,
	JALA,
	LB,
	LBI,
	LBS,
	LW,
	LWI,
	MULT,
	NOT,
	OR,
	ORI,
	RBS,
	RET,
	SB,
	SBI,
	SUB,
	SUBI,
	SW,
	SWI,
	INTER,
	XOR,
	XORI,
	HALT,
	RETI,
	LEA
};

enum class Register : uint8_t {
	R0 = 0,
	R1,
	R2,
	R3,
	R4,
	R5,
	R6,
	R7,
	RA,
	A0,
	A1,
	A2,
	V0,
	V1,
	SP,
	SF,
	T0,
	T1,
	T2,
	T3,
	T4,
	T5,
	T6,
	T7,
	IRA=26,
	PC=27,
	FLAGS=28,
	IR=29,
	MAR=30,
	MDR=31
};

enum Flag : uint32_t {
	ZERO = 31,
	NEG = 30,
	POS = 29,
	D_ZERO = 28,
	SERVICING_INTERRUPT = 27,
	HALT = 26
};

enum class CmdFmt {
	R_TYPE,
	I_TYPE,
	J_TYPE
};

typedef struct Instruction {
	Opcode opcode;
	uint8_t dest;
	uint8_t src;
	uint8_t trgt;
	uint8_t shamt;
	uint32_t imm16;
	uint32_t offset26;
	CmdFmt format;
} Instruction;


const std::map<Opcode, CmdFmt> instructionFormats = {
	{ Opcode::NOP,   CmdFmt::R_TYPE },
	{ Opcode::ADD,   CmdFmt::R_TYPE },
	{ Opcode::ADDI,  CmdFmt::I_TYPE },
	{ Opcode::AND,   CmdFmt::R_TYPE },
	{ Opcode::ANDI,  CmdFmt::I_TYPE },
	{ Opcode::BRN,   CmdFmt::J_TYPE },
	{ Opcode::BRP,   CmdFmt::J_TYPE },
	{ Opcode::BRZ,   CmdFmt::J_TYPE },
	{ Opcode::DIV,   CmdFmt::R_TYPE },
	{ Opcode::JAL,   CmdFmt::J_TYPE },
	{ Opcode::JMP,   CmdFmt::J_TYPE },
	{ Opcode::JALA,  CmdFmt::R_TYPE },
	{ Opcode::LB,    CmdFmt::I_TYPE },
	{ Opcode::LBI,   CmdFmt::R_TYPE },
	{ Opcode::LBS,   CmdFmt::R_TYPE },
	{ Opcode::LW,    CmdFmt::I_TYPE },
	{ Opcode::LWI,   CmdFmt::R_TYPE },
	{ Opcode::MULT,  CmdFmt::R_TYPE },
	{ Opcode::NOT,   CmdFmt::R_TYPE },
	{ Opcode::OR,    CmdFmt::R_TYPE },
	{ Opcode::ORI,   CmdFmt::I_TYPE },
	{ Opcode::RBS,   CmdFmt::R_TYPE },
	{ Opcode::RET,   CmdFmt::J_TYPE },
	{ Opcode::SB,    CmdFmt::I_TYPE },
	{ Opcode::SBI,   CmdFmt::R_TYPE },
	{ Opcode::SUB,   CmdFmt::R_TYPE },
	{ Opcode::SUBI,  CmdFmt::I_TYPE },
	{ Opcode::SW,    CmdFmt::I_TYPE },
	{ Opcode::SWI,   CmdFmt::R_TYPE },
	{ Opcode::INTER, CmdFmt::J_TYPE },
	{ Opcode::XOR,   CmdFmt::R_TYPE },
	{ Opcode::XORI,  CmdFmt::I_TYPE },
	{ Opcode::HALT,  CmdFmt::R_TYPE },
	{ Opcode::RETI,  CmdFmt::J_TYPE },
	{ Opcode::LEA,   CmdFmt::I_TYPE }
};


const std::map<Opcode, std::string> opcodeNames = {
	{ Opcode::NOP,   "NOP"   },
	{ Opcode::ADD,   "ADD"   },
	{ Opcode::ADDI,  "ADDI"  },
	{ Opcode::AND,   "AND"   },
	{ Opcode::ANDI,  "ANDI"  },
	{ Opcode::BRN,   "BRN"   },
	{ Opcode::BRP,   "BRP"   },
	{ Opcode::BRZ,   "BRZ"   },
	{ Opcode::DIV,   "DIV"   },
	{ Opcode::JAL,   "JAL"   },
	{ Opcode::JMP,   "JMP"   },
	{ Opcode::JALA,  "JALA"  },
	{ Opcode::LB,    "LB"    },
	{ Opcode::LBI,   "LBI"   },
	{ Opcode::LBS,   "LBS"   },
	{ Opcode::LW,    "LW"    },
	{ Opcode::LWI,   "LWI"   },
	{ Opcode::MULT,  "MULT"  },
	{ Opcode::NOT,   "NOT"   },
	{ Opcode::OR,    "OR"    },
	{ Opcode::ORI,   "ORI"   },
	{ Opcode::RBS,   "RBS"   },
	{ Opcode::RET,   "RET"   },
	{ Opcode::SB,    "SB"    },
	{ Opcode::SBI,   "SBI"   },
	{ Opcode::SUB,   "SUB"   },
	{ Opcode::SUBI,  "SUBI"  },
	{ Opcode::SW,    "SW"    },
	{ Opcode::SWI,   "SWI"   },
	{ Opcode::INTER, "INTER" },
	{ Opcode::XOR,   "XOR"   },
	{ Opcode::XORI,  "XORI"  },
	{ Opcode::HALT,  "HALT"  },
	{ Opcode::RETI,  "RETI"  },
	{ Opcode::LEA,   "LEA"   }
};

const std::map<Register, std::string> registerNames = {
	{ Register::R0,    "R0"    },
	{ Register::R1,    "R1"    },
	{ Register::R2,    "R2"    },
	{ Register::R3,    "R3"    },
	{ Register::R4,    "R4"    },
	{ Register::R5,    "R5"    },
	{ Register::R6,    "R6"    },
	{ Register::R7,    "R7"    },
	{ Register::RA,    "RA"    },
	{ Register::A0,    "A0"    },
	{ Register::A1,    "A1"    },
	{ Register::A2,    "A2"    },
	{ Register::V0,    "V0"    },
	{ Register::V1,    "V1"    },
	{ Register::SP,    "SP"    },
	{ Register::SF,    "SF"    },
	{ Register::T0,    "T0"    },
	{ Register::T1,    "T1"    },
	{ Register::T2,    "T2"    },
	{ Register::T3,    "T3"    },
	{ Register::T4,    "T4"    },
	{ Register::T5,    "T5"    },
	{ Register::T6,    "T6"    },
	{ Register::T7,    "T7"    },
	{ Register::IRA,   "IRA"   },
	{ Register::PC,    "PC"    },
	{ Register::FLAGS, "FLAGS" },
	{ Register::IR,    "IR"    },
	{ Register::MAR,   "MAR"   },
	{ Register::MDR,   "MDR"   },
};


std::string getOpcodeStr(Opcode op);
std::string getRegisterStr(Register r);
#endif
