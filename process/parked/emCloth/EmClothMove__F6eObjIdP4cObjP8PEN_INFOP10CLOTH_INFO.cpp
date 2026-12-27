/* 35.7%, 56 instructions for 54. The address of `wind` is kept in a saved register over sceVu0ApplyMatrix; the game makes it anew behind the call
   (addiu $a0, $sp, 0x40 in front, addiu $v0, $sp, 0x40 behind) and stores y and z through $sp, x last.
   Excluded: set() or three assignments in both orders, wind.v / mtx.m for the operators, early returns for the test of the pointers.
   Next idea: another scope of mtx and wind, an inline function that gives the wind. Includes: cObj.h, libvu0.h, mtx.h. */
void EmClothMove(eObjId id, cObj *obj, PEN_INFO *pen, CLOTH_INFO *cloth) {
    if (obj && pen && cloth) {
        cMatrix mtx;
        cVec wind;
        switch (id) {
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            MtxInitRotY(mtx, obj->m_Rot.y);
            wind.set(0.02f, 0.02f, -0.02f);
            sceVu0ApplyMatrix(wind, mtx, wind);
            cloth->m_Wind = wind;
            break;
        }
        ClothMove(obj, cloth, pen);
    }
}
