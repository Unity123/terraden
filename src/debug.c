#include "debug.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>

void debugreset() {
	FILE* fptr;
	fptr = fopen("DEBUG.LOG", "w");
	fclose(fptr);
}

void logf(unsigned char* msg, ...) {
	FILE* fptr;
	va_list args;
	va_start(args, msg);
	fptr = fopen("DEBUG.LOG", "a");
	vfprintf(fptr, msg, args);
	va_end(args);
	fclose(fptr);
};
