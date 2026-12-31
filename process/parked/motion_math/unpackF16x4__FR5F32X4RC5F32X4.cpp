/* MATCH, 20 of 20: a C++ function around one block; the compiler makes the copies of dst and src and the address of the table, because the block uses up $4 to $7.
   Waits for the decision (process/leads/mtx.md, "Second review"). */
extern const u32 D_0041EDF0[4][4];

void unpackF16x4(F32X4 &dst, const F32X4 &src) {
    __asm__ __volatile__(
        "lq $7, 0(%1)\n"
        "psllw $7, $7, 14\n"
        "lq $4, 0(%2)\n"
        "lq $5, 16(%2)\n"
        "pand $4, $4, $7\n"
        "paddw $4, $4, $5\n"
        "lq $6, 32(%2)\n"
        "pand $6, $6, $7\n"
        "por $6, $6, $4\n"
        "psllw $7, $7, 2\n"
        "lq $4, 48(%2)\n"
        "pand $4, $4, $7\n"
        "por $7, $6, $4\n"
        "sq $7, 0(%0)"
        : 
        : "r"(&dst), "r"(&src), "r"(D_0041EDF0)
        : "$4", "$5", "$6", "$7");
}
