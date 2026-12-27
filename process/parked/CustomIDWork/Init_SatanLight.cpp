/* Init_SatanLight__11cWorldLightP4cObj
   70% before the order of setSubScrLight was used here. 1 is held in two registers ($s2, $s3), here in one: the same cause as Light_curent_set2 */
void cWorldLight::Init_SatanLight(cObj *pObj) {
    LIGHT_DATA_TBL light;

    light.m_pObj = pObj;
    light.m_Time = 0;
    light.m_Type = 1;
    light.m_DelCode = 1;
    light.m_Pos.set(-2.389968f, 1.700025f, 0.09998f, 1.0f);
    light.m_Color.set(0.08f, 0.07f, 0.08f, 1.0f);
    light.field_0x40 = 0.0f;
    light.field_0x44 = 0.8f;
    light.field_0x48 = 0.0f;
    light.field_0x4c[0] = 0;
    light.field_0x4c[1] = 1;
    light.m_Flag = 0x5040000;
    Set_LightData(&light);

    light.m_pObj = pObj;
    light.m_Time = 0;
    light.m_Type = 1;
    light.m_DelCode = 2;
    light.m_Pos.set(-1.000152f, -12.29984f, -12.89982f, 1.0f);
    light.m_Color.set(0.6f, 0.02f, 0.02f, 1.0f);
    light.field_0x40 = 0.0f;
    light.field_0x44 = 0.1f;
    light.field_0x48 = 0.0f;
    light.field_0x4c[0] = 0;
    light.field_0x4c[1] = 1;
    light.m_Flag = 0x4140000;
    light.m_AnimType = LIGHT_DATA_TBL::ANIM_FLICKER;
    light.field_0x5e = 30;
    light.field_0x5c = 0x5100;
    light.field_0x61 = 50;
    light.field_0x62 = 0x3667;
    Set_LightData(&light);

    light.m_pObj = pObj;
    light.m_Time = 0;
    light.m_Type = 1;
    light.m_DelCode = 2;
    light.m_Pos.set(-21.19973f, -5.809957f, -6.899814f, 1.0f);
    light.m_Color.set(0.0f, 0.53f, 0.0f, 1.0f);
    light.field_0x40 = 0.0f;
    light.field_0x44 = 0.1f;
    light.field_0x48 = 0.0f;
    light.field_0x4c[0] = 0;
    light.field_0x4c[1] = 1;
    light.m_Flag = 0x4040000;
    Set_LightData(&light);
}
