/* The C library: memory and the end of the program. */
#ifndef STDLIB_H
#define STDLIB_H

#include <string.h>

extern "C" {
void *malloc(size_t size);
void free(void *p);
void exit(int status);
}

#endif
