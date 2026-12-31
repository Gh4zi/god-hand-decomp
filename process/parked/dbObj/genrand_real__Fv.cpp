/* 64%: ours has one nop more. The game converts through two registers (mtc1 $v0,$f4; cvt.s.w $f1,$f4), the compiler takes one.
   In the whole game this is the only pair with two registers and no nop between (the 1,277 others of compiled code have one register). u32, s64, u16, a union and double give other code.
   The same bare pair as in process/leads/asm_itof.md; waits for the decision there. */
f32 genrand_real() {
    return (int)(genrand_int32() >> 1) * (1.0f / 2147483648.0f);
}
