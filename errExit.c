#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#define ERROR_PROCESSING 99

void errExit(const char szFmt[], ...) {
	va_list args;
	va_start(args, szFmt);
	fprintf(stderr, "ERROR: ");
	vfprintf(stderr, szFmt, args);
	va_end(args);
	fprintf(stderr, "\n");
	exit(ERROR_PROCESSING);
}
