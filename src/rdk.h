#ifndef REL_DEVELOPMENT_KIT
#define REL_DEVELOPMENT_KIT

#include <stdio.h>
#include <string.h>

enum {
	RDK_FILE_NOT_FOUND,
	RDK_ENOUGH_MEM,
	RDK_SUCCESS,
	RDK_BUFFER_NULL
};

typedef struct {
	uint32_t* buf;
	FILE* fp;
	char* filename;
	int buf_size;
}rdk_state;

int rdk_open(rdk_state** state,const char* filename);
int rdk_close(rdl_state* state);

#endif
