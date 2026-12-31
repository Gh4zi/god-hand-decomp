/* MATCH, 17 of 17: a C++ function around one block. The parameter must be u32, not u16 as in motion_math.h (u16: 94.1%, `andi` for the copy).
   Waits for the decision (process/leads/mtx.md, "Second review"). */
f32 unpackF16(u32 half) {
    f32 r;
    __asm__ __volatile__(
        "sll $7, %1, 14\n"
        "lui $4, 0x1F80\n"
        "lui $5, 0x2800\n"
        "and $4, $4, $7\n"
        "lui $6, 0x7FFF\n"
        "add $4, $4, $5\n"
        "srl $6, $6, 8\n"
        "and $6, $6, $7\n"
        "sll $7, $7, 2\n"
        "or $6, $6, $4\n"
        "lui $4, 0x8000\n"
        "and $4, $4, $7\n"
        "or $7, $6, $4\n"
        "mtc1 $7, %0"
        : "=f"(r)
        : "r"(half)
        : "$4", "$5", "$6", "$7");
    return r;
}
