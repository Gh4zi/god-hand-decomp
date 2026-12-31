/* The C library: a condition that must hold. */
#ifndef _ASSERT_H_
#define _ASSERT_H_

extern "C" void __assert(const char *file, int line, const char *failedExpr);

#define assert(e) ((e) ? (void)0 : __assert(__FILE__, __LINE__, #e))

#endif
