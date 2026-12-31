/* MATCH, 109 of 109, with one block of the vector unit in vu0ClampMatrix(). It waits for the decision (process/leads/mtx.md, "Second review").
   Compared as a method of a class derived from cWorldLight; it belongs into cWorldLight itself. GUESS: the names of the parameters; pModel, pos and areaNo are not read. */
inline void vu0ClampMatrix(f32 (*d)[4], f32 s) {
    __asm__ __volatile__(
        "mfc1 $8, %1\n"
        "qmtc2 $8, $vf1\n"
        "lqc2 $vf5, 48(%0)\n"
        "lqc2 $vf2, 0(%0)\n"
        "lqc2 $vf3, 16(%0)\n"
        "lqc2 $vf4, 32(%0)\n"
        "vmulx.xyz $vf5, $vf5, $vf1x\n"
        "vmaxx.xyzw $vf2, $vf2, $vf0x\n"
        "vmaxx.xyzw $vf3, $vf3, $vf0x\n"
        "vmaxx.xyzw $vf4, $vf4, $vf0x\n"
        "vmaxx.xyzw $vf5, $vf5, $vf0x\n"
        "vminiw.xyzw $vf2, $vf2, $vf0w\n"
        "vminiw.xyzw $vf3, $vf3, $vf0w\n"
        "vminiw.xyzw $vf4, $vf4, $vf0w\n"
        "vminiw.xyzw $vf5, $vf5, $vf0w\n"
        "sqc2 $vf2, 0(%0)\n"
        "sqc2 $vf3, 16(%0)\n"
        "sqc2 $vf4, 32(%0)\n"
        "sqc2 $vf5, 48(%0)"
        : 
        : "r"(d), "f"(s)
        : "$8");
}

void cWorldLight::setLightMatrix(cModel *pModel, cMatrix &light, cMatrix &color, const cVec &pos, cVec &last, u8 areaNo) {
    sceVu0NormalLightMatrix(light, m_LightDir[0].v, m_LightDir[1].v, m_LightDir[2].v);
    light.m[3] = last.v;
    color.m[0] = m_LightColor[0].v;
    color.m[1] = m_LightColor[1].v;
    color.m[2] = m_LightColor[2].v;
    color.m[3] = m_ObjColor.v;
    vu0ClampMatrix(color, 1.0f);
}
