/* 98.98%, same operations, other order at 8 places: the store of ofs.z must come before the address of rot (`swc1 0x48; addiu t0,sp,0x50`), the store of rot.w in the
   delay slot of CreateDamageTake. Next idea: rot in its own block or behind the members.
   Excluded: rot behind the damage unit (68%) or in front of ofs (96%), a local for half of the depth, size.z for box.z, / 2.0f, -0.5f times the height, ofs.set(). */
int cOm59::Initialize() {
    cOmBase::Initialize();

    cVec size(4.0f, 5.0f, 5.0f);
    cVec box(size.x, size.y, size.z);
    cVec ofs(0.0f, -2.5f, box.z * 0.5f);
    cVec rot(0.0f, 0.0f, 0.0f);
    m_OtType = 1;
    field_0x2c4 = 0;
    m_OtNo = 13;
    m_pParent = 0;
    m_ParentPartsNo = 0;
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_1);
    if (m_pDamageTake) {
        m_TakeCollNo = m_pDamageTake->AddDamageCollBox(getParts(4)->m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
        m_pDamageTake->m_Flag |= 1;
        m_pDamageTake->SetDamageCollActive(false);
    }
    m_pDamageGive = g_DmgManage.CreateDamageGive(DMG_KIND_2, this);
    if (m_pDamageGive) {
        m_GiveCollNo = m_pDamageGive->AddDamageCollSphere(getParts(10)->m_Mtx, cVec(0.0f, 0.0f, 1.5f), 2.0f);
        m_GiveCollBoxNo = m_pDamageGive->AddDamageCollBox(getParts(4)->m_Mtx, ofs, cVec(0.0f, 0.0f, 0.0f), box);
        m_pDamageGive->field_0x46 = 0x52;
        m_pDamageGive->m_Damage = 20;
        m_pDamageGive->m_Flag |= 1;
        m_pDamageGive->SetDamageCollActive(false);
    }
    g_CollSolidManage.CreateUnit(this, cCollisionSolidManageUnit::PRIORITY_FIXED, 1.0f);
    g_CollSolidManage.CreateSphere(this, getParts(10)->m_Mtx, cVec(0.0f, 0.5f, 0.0f), 2.0f);
    g_CollSolidManage.SetActive(this, true);

    cVec ofs0(0.0f, 0.0f, 10.0f);
    cVec ofs1(0.0f, 0.0f, 15.0f);
    cVec ofs2(0.0f, 0.0f, 20.0f);
    cVec collSize(3.0f, 5.5f, 3.0f);
    AK_HIT_INFO attr[6] = {
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_FLOOR, 0x40 },
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_CEILING, 0x40 },
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, 0x40 },
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, 0x40 },
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, 0x40 },
        { AK_HIT_INFO::MATERIAL_NONE, AK_HIT_INFO::KIND_WALL, 0x40 }
    };
    const cMatrix *mtx = &m_Mtx;
    m_pObjColl[0] = g_CollScr.createBox(this, mtx, ofs0, rot, collSize, attr[0], attr[1], attr[2], attr[3], attr[4], attr[5]);
    m_pObjColl[1] = g_CollScr.createBox(this, mtx, ofs1, rot, collSize, attr[0], attr[1], attr[2], attr[3], attr[4], attr[5]);
    m_pObjColl[2] = g_CollScr.createBox(this, mtx, ofs2, rot, collSize, attr[0], attr[1], attr[2], attr[3], attr[4], attr[5]);
    bitOff(m_pObjColl[0]->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE);
    bitOff(m_pObjColl[1]->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE);
    bitOff(m_pObjColl[2]->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE);
    initHp(this, 200);
    m_ModelFlag |= MODEL_CLIP_OFF;
    bitOff(m_OmFlag, OM_FLAG_NO_SUSPEND);
    bitOn(m_OmFlag, OM_FLAG_CALC_ALWAYS);
    bitOn(m_OmFlag, 7);
    bitOn(m_OmFlag, OM_FLAG_TARGET);
    bitOn(m_OmFlag, 10);
    bitOn(m_OmFlag, 12);
    if (m_EffType != 0x4E2 && m_EffId != 0x101) {
        SetEffect(m_EffType, m_EffId, this, 0, 3, (cObj *)0xFFFFFFFF);
    }
    if (m_EffType2 != 0x4E2 && m_EffId2 != 0x101) {
        SetEffect(m_EffType2, m_EffId2, this, 0, 11, this);
    }
    setRno(this, R0_WAIT, R1_APPEAR, 0, 0);
    return 1;
}
