/* MATCH, 21 of 21, with fpuFraction() below and fpuTruncate() of fpu.h. It waits for the decision about fpuFraction (process/leads/asm_conv_review.md). */
#include "fpu.h"

/* the fraction of x; the memory is read again behind it */
inline f32 fpuFraction(f32 x) {
    f32 r;
    __asm__ __volatile__(
        "cvt.w.s $f0, %1\n"
        "cvt.s.w $f0, $f0\n"
        "sub.s %0, %1, $f0"
        : "=f"(r)
        : "f"(x)
        : "$f0", "memory");
    return r;
}

f32 RoundFloat(f32 x, f32 unit) {
    x *= 1.0f / unit;
    f32 rest = fpuFraction(x);
    f32 whole = fpuTruncate(x);
    if (rest >= 0.5f) {
        return (whole + 1.0f) * unit;
    }
    return whole * unit;
}
