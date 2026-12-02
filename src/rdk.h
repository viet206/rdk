
#ifndef RDK_H
#define RDK_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <errno.h>

#include "rel.h"

#define RASM_MAX_LINE 256
#define RASM_MAX_TOK  8

typedef struct {
    char buf[RASM_MAX_LINE];
    char *tok[RASM_MAX_TOK];
} rasm_t;

typedef struct {
    uint32_t *code;
    int pc;
    int size;
} code_t;

typedef struct {
    const char *key;
    int pattern;
    uint32_t code;
} sym_t;

typedef enum {
	RI_PATTERN,
	SINGLE_PATTERN,
	FULL_PATTERN
}pattern;

#define SET_PATTERN(op, type, instr) \
    { .key = op, .pattern = type, .code = instr }

rasm_t *rasm_init(void);
code_t *code_init(int size);

void rasm_free(rasm_t *ctx);
void code_free(code_t *c);

int rasm_inline(code_t *c, rasm_t *ctx, const char *line);

#endif

