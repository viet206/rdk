#include "rasm.h"

rasm_t* rasm_init(int size) {

	rasm_t* local;
	local = malloc(sizeof(rasm_t));
	local->code = malloc(size * 4);
	local->word = 0;
	local->size = size;
	local->pc = 0;

	return local;
}

void rasm_free(rasm_t* ctx) {
	if ( ctx == NULL ) return;

	free(ctx->code);
	free(ctx);
}

int rasm_map(rasm_t* ctx,char* line) {

	// Init Memory
	char buf[64] = {0};
	int size = strlen(line);
	const char* const deli = " \n\t\r,";
	char* token;
	memcpy(buf,line,size);

	const opcode_list op_tab[] = {
		SET_OP("mov",true,false,true),
		SET_OP("exit",false,false,false),
	};

	token = strtok(buf,deli);

	while ( token != NULL ) {

		// Update
		token = strtok(NULL,deli);
	}

	return 0;
}
