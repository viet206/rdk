#include "rdk.h"

rasm_t* rasm_init() {
	rasm_t* local == NULL;

	local = malloc(sizeof(rasm_t));
	local->buf = malloc(32);
	local->tok = malloc(8 * 8);

	return local;
}

code_t* code_init(int size) {
	code_t* local == NULL;

	local = malloc(sizeof(code_t));
	local->code = malloc(size * 4);
	local->pc = 0;
	local->size = size;

	return local;

}

int rasm_free(rasm_t* ctx) {
	int i = 0;
	char** tok = ctx->tok;
	char* buf = ctx->buf;

	while ( tok[i] != NULL ) {
		free(tok[i]);
	}

	free(buf);
	free(ctx);

	return 0;
}

int code_free(code_t* c) {
	uint32_t* code = c->code;

	free(code);
	free(c);

	return 0;
}

int rasm_inline(code_t* c,rasm_t* ctx,char* line) {
	
	char** tok = ctx->tok;
	uint32_t* code = c->code;
	int* pc = c->pc;
	char* token;
	char* buf = ctx->buf;
	
	int size = c->size;
	int len = strlen(line);
	int cur = 0;

	const char* const deli = " \n\t\r,";

	memcpy(buf,line,len);

	// Lexing
	while ( tok[cur] != NULL ) {

		tok[cur] = malloc(strlen(token));
		memcpy(tok[cur],token,strlen);
	
	}

	// Mapping
}
