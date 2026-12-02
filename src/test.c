#include "rdk.h"

int main(void) {
    rasm_t *ctx = rasm_init();
    code_t *code = code_init(32);

    rasm_inline(code, ctx, "mov r1, 100");
    rasm_inline(code, ctx, "mov r2, 200");
    rasm_inline(code, ctx, "exit");

    for (int i = 0; i < code->pc; i++) {
        printf("%08X\n", code->code[i]);
    }

    code_free(code);
    rasm_free(ctx);

    return 0;
}
