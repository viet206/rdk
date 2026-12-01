#include "rasm.h"

int main() {

	rasm_t* r = rasm_init(16);
	rasm_map(r,"Hi World");
	rasm_free(r);
}
