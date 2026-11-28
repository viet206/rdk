#ifndef WRITE_GENERAL_INSTRUCTION
#define WRITE_GENERAL_INSTRUCTION

// Format IMM 16
#define WRITE_OP(num) (( num & 0xFF ) << 24 )
#define WRITE_DST(num) (( num & 0xF ) << 20 )
#define WRITE_SRC(num) (( num & 0xF ) << 16 )
#define WRITE_IMM(num) ( num & 0xFFFF )

enum {
	OP_MOV = 0x00,
	OP_ADD = 0x01,
	OP_SUB = 0x02,
	OP_MUL = 0x03,
	OP_DIV,
	OP_MOD,
	OP_JNE,
	OP_JEQ,
	OP_JLT,
	OP_JGT,
	OP_CALL,
	OP_RET,
	OP_EXIT = 0xFF
};

#define __WGI__(op,dst,src,imm) ( \
	WRITE_OP(op) | \
	WRITE_DST(dst) | \
	WRITE_SRC(src) | \
	WRITE_IMM(imm) \
	)

#endif
