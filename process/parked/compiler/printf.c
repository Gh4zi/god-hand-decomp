#include <stdarg.h>
typedef struct { char pad[0x54]; struct _reent *_data; } FILE;
struct _reent { int _errno; FILE *_stdin, *_stdout, *_stderr; };
extern struct _reent *_impure_ptr;
#define _REENT _impure_ptr
#define _stdout_r(x) ((x)->_stdout)
int vfprintf(FILE *fp, const char *fmt, va_list ap);
int printf(const char *fmt, ...) {
    int ret;
    va_list ap;

    va_start(ap, fmt);
    _stdout_r(_REENT)->_data = _REENT;
    ret = vfprintf(_stdout_r(_REENT), fmt, ap);
    va_end(ap);
    return ret;
}
