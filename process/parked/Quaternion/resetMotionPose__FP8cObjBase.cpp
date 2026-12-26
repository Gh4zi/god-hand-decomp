/* 61%, one instruction too many: ours tests 0x100 as lw; dsrl, the game as lbu 0x155; andi 1; and m_pNext is copied (lw v0; beqz; daddu a2, v0). Tried: bitTest, flagTest, & with the number, for and do while. */
/* all parts as the file of the model has them */
void resetMotionPose(cObjBase *obj) {
    if (obj->m_pNext) {
        cModelData data(obj->m_pScrHeader->getMesh(0));
        int no = 0;
        for (cParts *parts = obj->m_pNext; parts; parts = parts->m_pNext, no++) {
            if (parts->m_PartsFlag & (1 << cParts::PARTS_NO_MOTION)) {
                continue;
            }
            const JOINT *joint = data.getJoint(no);
            if (!(parts->m_PartsFlag & (1 << cParts::PARTS_NO_MOTION_POS))) {
                parts->field_0xe0.set(joint->m_Pos[0], joint->m_Pos[1], joint->m_Pos[2]);
                *parts->m_pLocalPos = parts->field_0xe0;
            }
            if (!flagTest(parts->m_PartsFlag, cParts::PARTS_NO_MOTION_ROT)) {
                parts->m_Rot.x = parts->m_Rot.y = parts->m_Rot.z = 0.0f;
            }
            if (!(parts->m_PartsFlag & (1 << cParts::PARTS_NO_MOTION_SCALE))) {
                parts->m_Scale.x = parts->m_Scale.y = parts->m_Scale.z = 1.0f;
            }
        }
    }
}
