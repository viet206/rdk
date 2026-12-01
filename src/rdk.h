#ifndef RDK
#define RDK

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct {
	char* buf;
	char** tok;
}rasm_t;

typedef struct {
	uint32_t* code;
	int pc;
	int size;
}code_t;

rasm_t* rasm_init();
code_t* code_init(int size);

int rasm_free(rasm_t* ctx);
int code_free(bytecode_t* c);

int rasm_inline(code_t* c,rasm_t* ctx,char* line);

#endif
