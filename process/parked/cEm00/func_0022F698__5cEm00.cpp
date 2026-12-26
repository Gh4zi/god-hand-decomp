/* 72%: the same cause as func_0022E6A0, whose code it repeats: the address of `mtx` lives in $s0 over the switch. Solve that one first. */
void cEm00::func_0022F698() {
    g_CollSolidManage.SetActive(this, 0);
    field_0x1724 = 300.0f;
    m_Flag2 |= 4;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        SetMotion(this, m_pData[2135] + (u32)m_pData, m_pData[2136] + (u32)m_pData, 3, 0.0f, 0, 0);
        field_0x590 = field_0x580 - *m_pPos;
        field_0x590 *= 0.04f;
        m_WorkI[0] = 0;
        m_Rno2++;
    case 1:
        m_MutekiTime = 2.0f;
        if (field_0x3ac & 4) {
            SetTgtTurn(field_0x580, m_MotionSpeed * (PI / 6.0f));
            *m_pPos += field_0x590 * m_MotionSpeed;
            m_WorkI[0] = 1;
        } else if (m_WorkI[0]) {
            cVec pos;
            cMatrix mtx;
            pos = *Getplayer()->m_pPos - *m_pPos;
            MtxInitRotY(mtx, capVu0Atan2(pos.x, pos.z));
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = 0.0f;
            switch (field_0x564) {
            case OBJ_ID_EM70:
                pos.x = 4.0f;
                break;
            case OBJ_ID_EM71:
                pos.x = -4.0f;
                break;
            case OBJ_ID_EM72:
                pos.x = 2.0f;
                break;
            case OBJ_ID_EM73:
                pos.x = -2.0f;
                break;
            case OBJ_ID_EM74:
                break;
            }
            sceVu0ApplyMatrix(pos, mtx, pos);
            pos += *Getplayer()->m_pPos;
            SetTgtTurn(pos, m_MotionSpeed * (PI / 6.0f));
        } else {
            SetTgtTurn(field_0x580, m_MotionSpeed * (PI / 6.0f));
        }
        if (moveMotion(this)) {
            m_Rno2++;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        SetMotion(this, m_pData[2133] + (u32)m_pData, m_pData[2134] + (u32)m_pData, 10, 0.0f, 0, 0);
        m_WorkTime[0] = 150.0f;
        m_WorkI[1] = irand() % 60 + 120;
        m_Rno2++;
    case 3:
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 32.0f));
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_TgtDistSq < 12.25f) {
            setRno(this, 0, 55, 0, 0);
        }
        break;
    }
}
