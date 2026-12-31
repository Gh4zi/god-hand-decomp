/* MATCH, 89 of 89, with one block of the vector unit in vu0Inverse(). It waits for the decision (process/leads/mtx.md, "Second review"). */
inline void vu0Inverse(f32 (*d)[4], const f32 (*m)[4], f32 det) {
    __asm__ __volatile__(
        "mfc1 $8, %2\n"
        "qmtc2 $8, $vf10\n"
        "vdiv Q, $vf0w, $vf10x\n"
        "lqc2 $vf4, 0(%1)\n"
        "lqc2 $vf5, 16(%1)\n"
        "lqc2 $vf6, 32(%1)\n"
        "vopmula.xyz ACC, $vf5, $vf6\n"
        "vopmsub.xyz $vf7, $vf6, $vf5\n"
        "vopmula.xyz ACC, $vf6, $vf4\n"
        "vopmsub.xyz $vf8, $vf4, $vf6\n"
        "vopmula.xyz ACC, $vf4, $vf5\n"
        "vopmsub.xyz $vf9, $vf5, $vf4\n"
        "vwaitq\n"
        "lqc2 $vf10, 48(%1)\n"
        "vmulq.xyz $vf4, $vf7, Q\n"
        "vmulq.xyz $vf5, $vf8, Q\n"
        "vmulq.xyz $vf6, $vf9, Q\n"
        "vmul.xyz $vf7, $vf4, $vf10\n"
        "vmul.xyz $vf8, $vf5, $vf10\n"
        "vmul.xyz $vf9, $vf6, $vf10\n"
        "vaddz.x $vf7, $vf7, $vf7z\n"
        "vaddz.x $vf8, $vf8, $vf8z\n"
        "vaddz.x $vf9, $vf9, $vf9z\n"
        "vsubw.w $vf10, $vf0, $vf0w\n"
        "vaddy.x $vf7, $vf7, $vf7y\n"
        "vaddy.x $vf8, $vf8, $vf8y\n"
        "vaddy.x $vf9, $vf9, $vf9y\n"
        "vsubx.w $vf4, $vf10, $vf7x\n"
        "vsubx.w $vf5, $vf10, $vf8x\n"
        "vsubx.w $vf6, $vf10, $vf9x\n"
        "qmfc2 $8, $vf4\n"
        "qmfc2 $9, $vf5\n"
        "qmfc2 $10, $vf6\n"
        "qmfc2 $11, $vf0\n"
        "pextlw $12, $9, $8\n"
        "pextuw $13, $9, $8\n"
        "pextlw $14, $11, $10\n"
        "pextuw $15, $11, $10\n"
        "pcpyld $8, $14, $12\n"
        "pcpyud $9, $12, $14\n"
        "pcpyld $10, $15, $13\n"
        "pcpyud $11, $13, $15\n"
        "sq $8, 0(%0)\n"
        "sq $9, 16(%0)\n"
        "sq $10, 32(%0)\n"
        "sq $11, 48(%0)"
        : 
        : "r"(d), "r"(m), "f"(det)
        : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15");
}

void MtxInverse(cMatrix &dst, const cMatrix &src) {
    f32 det = src.m[0][0] * src.m[1][1] * src.m[2][2] + src.m[1][0] * src.m[2][1] * src.m[0][2] + src.m[2][0] * src.m[0][1] * src.m[1][2]
        - src.m[0][2] * src.m[1][1] * src.m[2][0] - src.m[0][1] * src.m[1][0] * src.m[2][2] - src.m[0][0] * src.m[1][2] * src.m[2][1];
    if (det == 0.0f) {
        dst.setUnit();
        return;
    }
    vu0Inverse(dst, src, det);
}
