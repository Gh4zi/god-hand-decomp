/* 97.9%, one instruction short. Stuck: the absolute value of what Turn_dest gives. The game copies it once more (mov.s $f1, $f0) before the
   test, then the value is in $f1, the result in $f2; ours tests $f0 itself. Excluded: absF of turn.h (97.1%), an inline with two returns by value or
   by reference, if / else (97.9%), ?: in place, one variable for both, a wrapper of Turn_dest. Next idea: the other half of the block (the test against
   PI * 0.75f and isBack), or a member function that returns the angle to m_pTarget. */
static inline f32 absA(f32 x) {
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

void pl00::R1_takeThrowObj() {
    bool isBack;

    m_MutekiTime = 5.0f;
    g_EmManage.SetSlotWait(2);
    g_EmManage.SetPlCatched();
    m_MotionSpeed = field_0x5dc = 1.25f;
    SetMotionStep(this, 1.25f);
    switch (m_Rno2) {
    case 0:
        m_ComboCnt = 0;
        m_ComboNo = 0;
        isBack = false;
        clearPushLog();
        clearTarget();
        field_0x580.x = 0.0f;
        field_0x580.y = 0.0f;
        field_0x580.z = 1.0f;
        field_0x580 *= m_Mtx;
        m_pTarget = (cGameObj *)g_EmManage.func_00291010(*m_pPos, m_Rot.y, 40.0f, PI, 0, 0, 0);
        if (m_pTarget) {
            field_0x580 = *m_pTarget->getLockOnPos();
            f32 ang = absA(Turn_dest(*m_pPos, m_Rot.y, *m_pTarget->getLockOnPos(), PI));
            if (ang > PI * 0.75f) {
                isBack = true;
            }
        }
        m_WorkF[0] = m_Rot.y;
        if (isBack) {
            takeThrowObj();
            if (m_pThrowObj) {
                SetMotion(m_pThrowObj, DATA(222), DATA(229), 0, 0.0f, 0, 0);
                g_CollScr.SetCollEnable(m_pThrowObj->m_ScrName, false);
            }
            SetMotion(this, DATA(215), DATA(216), 0, 0.0f, 0, 0);
            m_WorkF[0] = m_Rot.y + PI;
            m_WorkF[0] = Adjust_theta(m_WorkF[0]);
        } else {
            takeThrowObj();
            if (m_pThrowObj) {
                SetMotion(m_pThrowObj, DATA(442), DATA(443), 0, 0.0f, 0, 0);
                g_CollScr.SetCollEnable(m_pThrowObj->m_ScrName, false);
            }
            SetMotion(this, DATA(440), DATA(441), 0, 0.0f, 0, 0);
        }
        clearTarget();
        m_Rno2++;
    case 1:
        setPartsCam();
        if (field_0x3ac & SEQ_NEXT) {
            f32 ang = Turn_dest(*m_pPos, m_WorkF[0], field_0x580, PI / 14.0f);
            m_WorkF[0] += ang;
            m_WorkF[0] = Adjust_theta(m_WorkF[0]);
            m_Rot.y += ang;
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        if (moveMotion(this)) {
            clearMotionCam(1, 0);
            setRno(this, 0, 0, 0, 0);
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        return;
    }
}
