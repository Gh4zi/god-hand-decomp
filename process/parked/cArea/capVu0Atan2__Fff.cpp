/* MATCH, 109 of 109, with one block of the vector unit in vu0Atan(). It waits for the decision (process/leads/mtx.md, "Second review"). */
extern f32 D_0042C350[12];

inline f32 vu0Atan(f32 a, f32 b) {
    f32 r;
    __asm__ __volatile__(
        "mfc1 $8, %1\n"
        "mfc1 $9, %2\n"
        "lqc2 $vf4, 0(%3)\n"
        "lqc2 $vf5, 16(%3)\n"
        "lqc2 $vf6, 32(%3)\n"
        "qmtc2 $8, $vf7\n"
        "qmtc2 $9, $vf8\n"
        "vadd.x $vf9, $vf7, $vf8\n"
        "vsub.x $vf8, $vf8, $vf7\n"
        "vdiv Q, $vf8x, $vf9x\n"
        "vwaitq\n"
        "vaddq.x $vf7, $vf0, Q\n"
        "vmul.x $vf8, $vf7, $vf7\n"
        "vmulax.x ACC, $vf7, $vf4x\n"
        "vmul.x $vf7, $vf7, $vf8\n"
        "vmadday.x ACC, $vf7, $vf4y\n"
        "vmul.x $vf7, $vf7, $vf8\n"
        "vmaddaz.x ACC, $vf7, $vf4z\n"
        "vmul.x $vf7, $vf7, $vf8\n"
        "vmaddaw.x ACC, $vf7, $vf4w\n"
        "vmul.x $vf7, $vf7, $vf8\n"
        "vmaddax.x ACC, $vf7, $vf5x\n"
        "vmul.x $vf7, $vf7, $vf8\n"
        "vmadday.x ACC, $vf7, $vf5y\n"
        "vmul.x $vf7, $vf7, $vf8\n"
        "vmaddaz.x ACC, $vf7, $vf5z\n"
        "vmul.x $vf7, $vf7, $vf8\n"
        "vmaddaw.x ACC, $vf7, $vf5w\n"
        "vmaddw.x $vf7, $vf6, $vf0w\n"
        "qmfc2 $8, $vf7\n"
        "mtc1 $8, %0"
        : "=f"(r)
        : "f"(a), "f"(b), "r"(D_0042C350)
        : "$8", "$9");
    return r;
}

f32 capVu0Atan2(f32 y, f32 x) {
    f32 absX = fabsf(x);
    f32 absY = fabsf(y);
    if (absX < 1e-05f) {
        if (absY < 1e-05f) {
            return 0.0f;
        }
        if (y < 0.0f) {
            return -PI / 2.0f;
        }
        return PI / 2.0f;
    }
    if (absY < 1e-05f) {
        if (x < 0.0f) {
            if (y < 0.0f) {
                return -PI;
            }
            return PI;
        }
        return 0.0f;
    }
    f32 ang = vu0Atan(absX, absY);
    if (x < 0.0f) {
        if (y < 0.0f) {
            ang = ang - PI;
        } else {
            ang = PI - ang;
        }
    } else if (y < 0.0f) {
        ang = -ang;
    }
    return ang;
}
