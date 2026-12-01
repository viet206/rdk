#ifndef RASM_H
#define RASM_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct {
	uint32_t* code;
	int pc;
	int word;
	int size;
}rasm_t;

typedef struct {
	char* op;
	bool dst;
	bool src;
	bool imm;
}opcode_list;

#define SET_OP(op_name,dst,src,imm) { op_name , dst , src , imm }

rasm_t* rasm_init(int size);
void rasm_free(rasm_t* ctx);

int rasm_map(rasm_t* ctx,char* line);

#endif
