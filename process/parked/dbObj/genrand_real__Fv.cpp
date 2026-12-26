/* 64%: ours has one nop more. The game converts through two registers (mtc1 $v0,$f4; cvt.s.w $f1,$f4), the compiler takes one.
   The same bare pair as in process/leads/asm_itof.md; waits for the decision there. */
f32 genrand_real() {
    return (int)(genrand_int32() >> 1) * (1.0f / 2147483648.0f);
}
