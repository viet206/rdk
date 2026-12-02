
#include "rdk.h"

/* Instruction patterns */

static const sym_t table[] = {
    SET_PATTERN("mov",RI_PATTERN,OP_MOV),
    SET_PATTERN("exit",SINGLE_PATTERN,OP_EXIT)
};

/* Context */

rasm_t *rasm_init(void) {
    return calloc(1, sizeof(rasm_t));
}

code_t *code_init(int size) {
    if (size <= 0)
        return NULL;

    code_t *c = calloc(1, sizeof(code_t));
    if (!c)
        return NULL;

    c->code = calloc(size, sizeof(uint32_t));

    if (!c->code) {
        free(c);
        return NULL;
    }

    c->size = size;
    return c;
}

void rasm_free(rasm_t *ctx) {
    free(ctx);
}

void code_free(code_t *c) {
    if (!c) return;

    free(c->code);
    free(c);
}

/* Symbol lookup */

static const sym_t* __GET_SYM__(const char *name) {
    for (size_t i = 0; i < sizeof(table) / sizeof(table[0]); i++) {
        if (strcmp(name, table[i].key) == 0)
            return &table[i];
    }

    return NULL;
}

/* Conversion */

static int __CONVT_REG__(int *result, const char *reg) {
    char *end;

    if (*reg != 'r')
        return -1;

    long value = strtol(reg + 1, &end, 10);

    if (*end || value < 0 || value > 15)
        return -1;

    *result = (int)value;
    return 0;
}

static int __CONVT_IMM__(int *result, const char *imm) {
    char *end;

    long value = strtol(imm, &end, 0);

    if (*end || end == imm || value < -32768 || value > 65535)
        return -1;

    *result = (int)value;
    return 0;
}

/* Emit */

static int emit(code_t *c, uint32_t word) {
    if (c->pc >= c->size)
        return -1;

    c->code[c->pc++] = word;
    return 0;
}

/* Assembler */

int rasm_inline(code_t *c, rasm_t *ctx, const char *line) {

    if (!c || !ctx || !line)
        return -1;

    if (strlen(line) >= sizeof(ctx->buf))
        return -1;

    strcpy(ctx->buf, line);

    /* Lexing */

    int argc = 0;
    char *save;
    char *token;

    memset(ctx->tok, 0, sizeof(ctx->tok));

    token = strtok_r(ctx->buf, " \t\r\n,", &save);

    while (token) {
        if (argc >= RASM_MAX_TOK)
            return -1;

        ctx->tok[argc++] = token;
        token = strtok_r(NULL, " \t\r\n,", &save);
    }

    if (argc == 0)
        return 0;

    /* Lookup */

    const sym_t *sym = __GET_SYM__(ctx->tok[0]);

    if (!sym)
        return -1;

    int op, dst, src, imm;
    uint32_t word;

	switch (sym->pattern) {
		case RI_PATTERN:
			op = sym->code;
			__CONVT_REG__(&dst,ctx->tok[1]);
			__CONVT_IMM__(&imm,ctx->tok[2]);

			word =
				( op & 0xFF ) << 24 | \
				( dst & 0xF ) << 20 | \
				( imm & 0xFFFF );

			emit(c,word);
			break;

		case SINGLE_PATTERN:
			op = sym->code;

			word = ( op & 0xFF ) << 24 ;

			emit(c,word);
			break;

		case FULL_PATTERN:
			op = sym->code;
			__CONVT_REG__(&dst,ctx->tok[1]);
			__CONVT_REG__(&src,ctx->tok[2]);
			__CONVT_IMM__(&imm,ctx->tok[3]);

			word =
				( op & 0xFF ) << 24 | \
				( dst & 0xF ) << 20 | \
				( src & 0xF ) << 16 | \
				( imm & 0xFFFF );

			emit(c,word);
			break;

		default:
			return -1;
	}
	return 0;
}

