/* 97.6%, the address of m_Color one place later; excluded: the order of the statements, set() */
void SetEffectParts(eEffDataType type, eEffId id, cObj *pObj, int partsNo, f32 x, f32 y, f32 z, f32 scale, int ownerId) {
    tagEFF_PARAM param;
    param.m_PartsNo = partsNo;
    param.m_Trans.x = x;
    param.m_Trans.y = y;
    param.m_Trans.z = z;
    param.field_0x40 = scale;
    SetEffect(type, id, pObj, &param, ownerId, (cObj *)-1);
}
