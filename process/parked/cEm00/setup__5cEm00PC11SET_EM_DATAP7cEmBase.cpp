/* cEm00::setup (0x2022d0, 23,564 bytes): 98.95%, ours 5889 instructions, the game's 5891. Everything from 0x3298 on and nearly everything before is the same.
   It needs in src/cEm00.cpp: #include "cCockpit.h", "worldLight.h", "scroll_set.h". No permute.py, lreg.py or gcse.py run yet: begin with them.
   What is left, by offset:
   - 0x11B0: the number of god items. The game has li a0,1; sltu a0,a0,v0; movn a2,v0,a0, and the level (field_0x186b) in $v1. `u32 one = 1; num = (one < itemNum) ? itemNum : 0;`
     gives these instructions with $v1 and $a0 changed over (98.96%); a plain `itemNum > 1` gives sltiu 2; movz. Next idea: an inline function that takes the limit as a parameter.
     The same exchange stands at 0x12B4 (`add` in $a0, first arm).
   - 0x2A88, 0x2BDC: the lui of g_CollSolidManage gets $a0, needs $v1 (first and third arm of the switch with CreateUnit); 0x2E58 to 0x2EF4: order of the arguments in the arm of 0x26A.
   - 0x323C to 0x3294: the address of g_EmManage in front of the number for drawLot in each arm: perhaps the number comes from an inline function with a `switch` and `return`s.
   - 0x5A54: a nop more in the game.
   Kinds that are guessed, because their arms do the work of the default: 0x22D in the switch for the start 35, 0x26A and 0x27E in the one that hides meshes (the tree has two more kinds above 0x24A). */
int cEm00::setup(const SET_EM_DATA *pSet, cEmBase *pParent)
{
    u32 motion;
    u32 seq;
    f32 frame;
    int hp;
    int lot;
    int isRate;
    MESH *pMesh;

    m_Set = *pSet;
    field_0x564 = m_Set.field_0x28;
    tagEFF_PARAM param;
    field_0x186b = Sys.m_Stage;
    if ((CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM) || g_Sce->m_IsExtraGame) {
        field_0x186b = g_EmManage.field_0x5b4;
    }
    field_0x6ec = 0;
    field_0x6f0 = 0;
    field_0x6f8 = 0;
    field_0x6fc = 0;
    field_0x700 = 0;
    field_0x704 = 0;
    field_0x708 = 0;
    field_0x734 = 0;
    field_0x6f4 = 0;
    field_0x70c = 0;
    field_0x1964 = 0;
    field_0x196c = 0;
    field_0x1970 = 0;
    field_0x1974 = 0;
    m_pEm63 = 0;
    m_pEm66 = 0;
    m_pEm6b = 0;
    m_pEm6c = 0;
    m_pEm6c2 = 0;
    switch (m_Id) {
    case OBJ_ID_EM20:
    case OBJ_ID_EM21:
    case OBJ_ID_EM22:
        break;
    default:
        switch (field_0x564) {
        case OBJ_ID_EM0C:
        case OBJ_ID_EM4F:
            EspSys.effDataRegist((eEffDataType)100, (void *)(m_pData[1962] + (u32)m_pData));
            break;
        case OBJ_ID_EM14:
        case OBJ_ID_EM15:
            EspSys.effDataRegist((eEffDataType)108, (void *)(m_pData[1701] + (u32)m_pData));
            break;
        case OBJ_ID_EM23:
            EspSys.effDataRegist((eEffDataType)123, (void *)(m_pData[2893] + (u32)m_pData));
            break;
        case OBJ_ID_EM41:
            EspSys.effDataRegist((eEffDataType)153, (void *)(m_pData[3711] + (u32)m_pData));
            break;
        case OBJ_ID_EM52:
            EspSys.effDataRegist((eEffDataType)114, (void *)(m_pData[1065] + (u32)m_pData));
            EspSys.effDataRegist((eEffDataType)170, (void *)(m_pData[2362] + (u32)m_pData));
            break;
        case OBJ_ID_EM64:
            EspSys.effDataRegist((eEffDataType)170, (void *)(m_pData[2362] + (u32)m_pData));
            EspSys.effDataRegist((eEffDataType)188, (void *)(m_pData[3226] + (u32)m_pData));
            break;
        case OBJ_ID_EM65:
            EspSys.effDataRegist((eEffDataType)189, (void *)(m_pData[3528] + (u32)m_pData));
            break;
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
            EspSys.effDataRegist((eEffDataType)168, (void *)(m_pData[1595] + (u32)m_pData));
            break;
        case OBJ_ID_EM60:
            EspSys.effDataRegist((eEffDataType)168, (void *)(m_pData[1595] + (u32)m_pData));
            EspSys.effDataRegist((eEffDataType)184, (void *)(m_pData[3084] + (u32)m_pData));
            break;
        case OBJ_ID_EM56:
        case OBJ_ID_EM7E:
            EspSys.effDataRegist((eEffDataType)174, (void *)(m_pData[2403] + (u32)m_pData));
            break;
        case OBJ_ID_EM09:
            EspSys.effDataRegist((eEffDataType)97, (void *)(m_pData[3331] + (u32)m_pData));
            break;
        case OBJ_ID_EM1F:
            EspSys.effDataRegist((eEffDataType)97, (void *)(m_pData[3331] + (u32)m_pData));
            EspSys.effDataRegist((eEffDataType)119, (void *)(m_pData[3393] + (u32)m_pData));
            break;
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            EspSys.effDataRegist((eEffDataType)200, (void *)(m_pData[2132] + (u32)m_pData));
            break;
        case OBJ_ID_EM75:
        case OBJ_ID_EM76:
            EspSys.effDataRegist((eEffDataType)205, (void *)(m_pData[2204] + (u32)m_pData));
            break;
        case OBJ_ID_EM08:
        case OBJ_ID_EM0B:
            EspSys.effDataRegist((eEffDataType)99, (void *)(m_pData[1900] + (u32)m_pData));
            break;
        case OBJ_ID_EM1C:
            EspSys.effDataRegist((eEffDataType)99, (void *)(m_pData[1900] + (u32)m_pData));
            EspSys.effDataRegist((eEffDataType)114, (void *)(m_pData[1065] + (u32)m_pData));
            break;
        case OBJ_ID_EM11:
            EspSys.effDataRegist((eEffDataType)105, (void *)(m_pData[2322] + (u32)m_pData));
            break;
        case OBJ_ID_EM0E:
        case OBJ_ID_EM13:
        case OBJ_ID_EM17:
            EspSys.effDataRegist((eEffDataType)111, (void *)(m_pData[3012] + (u32)m_pData));
            break;
        case OBJ_ID_EM6A:
            EspSys.effDataRegist((eEffDataType)194, (void *)(m_pData[3916] + (u32)m_pData));
            break;
        case OBJ_ID_EM47:
            EspSys.effDataRegist((eEffDataType)159, (void *)(m_pData[3853] + (u32)m_pData));
            break;
        case OBJ_ID_EM18:
        case OBJ_ID_EM46:
            EspSys.effDataRegist((eEffDataType)158, (void *)(m_pData[3838] + (u32)m_pData));
            break;
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            EspSys.effDataRegist((eEffDataType)208, (void *)(m_pData[2027] + (u32)m_pData));
            EspSys.effDataRegist((eEffDataType)158, (void *)(m_pData[3838] + (u32)m_pData));
            break;
        case OBJ_ID_EM1A:
        case OBJ_ID_EM1B:
        case OBJ_ID_EM1D:
        case OBJ_ID_EM1E:
        case OBJ_ID_EM25:
        case OBJ_ID_EM2C:
        case OBJ_ID_EM2D:
        case OBJ_ID_EM2E:
        case OBJ_ID_EM2F:
        case OBJ_ID_EM48:
        case OBJ_ID_EM49:
        case OBJ_ID_EM4C:
        case OBJ_ID_EM4D:
        case OBJ_ID_EM4E:
        case OBJ_ID_EM5A:
            EspSys.effDataRegist((eEffDataType)114, (void *)(m_pData[1065] + (u32)m_pData));
            break;
        case OBJ_ID_EM42:
        case OBJ_ID_EM43:
        case OBJ_ID_EM44:
            EspSys.effDataRegist((eEffDataType)154, (void *)(m_pData[3442] + (u32)m_pData));
            break;
        }
        break;
    }
    if (!setupKindModel()) {
        return 0;
    }
    cEmBase::setup(pSet, pParent);
    setRotationOrder(4);
    entryPartsData();
    field_0x17d0 = g_EmManage.getSerialNo();
    switch (field_0x17d0 & 7) {
    case 0:
    default:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.04f;
        break;
    case 1:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.07f;
        break;
    case 2:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.06f;
        break;
    case 3:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.1f;
        break;
    case 4:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.08f;
        break;
    case 5:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.1f;
        break;
    case 6:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.05f;
        break;
    case 7:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.09f;
        break;
    }
    if (m_Id == OBJ_ID_EM04) {
        m_Scale.x = m_Scale.y = m_Scale.z = 1.0f;
    }
    switch (field_0x564) {
    case OBJ_ID_EM20:
    case OBJ_ID_EM21:
    case OBJ_ID_EM22:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.2f;
        break;
    case OBJ_ID_EM23:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.0f;
        break;
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.2f;
        break;
    case OBJ_ID_EM60:
        m_Scale.x = m_Scale.y = m_Scale.z = 2.0f;
        break;
    case OBJ_ID_EM64:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.5f;
        break;
    case OBJ_ID_EM65:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.5f;
        break;
    case OBJ_ID_EM6A:
        m_Scale.x = m_Scale.y = m_Scale.z = 20.0f;
        break;
    case OBJ_ID_EM3B:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.15f;
        break;
    case OBJ_ID_EM05:
    case OBJ_ID_EM06:
    case OBJ_ID_EM07:
    case OBJ_ID_EM09:
    case OBJ_ID_EM0A:
    case OBJ_ID_EM0C:
    case OBJ_ID_EM0D:
    case OBJ_ID_EM0F:
    case OBJ_ID_EM11:
    case OBJ_ID_EM1F:
    case OBJ_ID_EM24:
    case OBJ_ID_EM45:
    case OBJ_ID_EM70:
    case OBJ_ID_EM71:
    case OBJ_ID_EM72:
    case OBJ_ID_EM73:
    case OBJ_ID_EM74:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.0f;
        break;
    case OBJ_ID_EM47:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.15f;
        break;
    case OBJ_ID_EM41:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.08f;
        break;
    case OBJ_ID_EM10:
    case OBJ_ID_EM26:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.25f;
        break;
    case OBJ_ID_EM1C:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.02f;
        if (Sys.m_Stage == 8) {
            m_Scale.x = m_Scale.y = m_Scale.z = 1.15f;
        }
        break;
    case OBJ_ID_EM08:
    case OBJ_ID_EM0B:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.0f;
        break;
    case OBJ_ID_EM75:
    case OBJ_ID_EM76:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.3f;
        break;
    case OBJ_ID_EM04:
    case OBJ_ID_EM27:
    case OBJ_ID_EM28:
    case OBJ_ID_EM29:
    case OBJ_ID_EM2A:
    case OBJ_ID_EM2B:
    case OBJ_ID_EM3A:
    case OBJ_ID_EM43:
    case OBJ_ID_EM44:
    case OBJ_ID_EM4B:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.2f;
        break;
    case OBJ_ID_EM5B:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.0f;
        break;
    case OBJ_ID_EM2C:
    case OBJ_ID_EM2D:
    case OBJ_ID_EM2E:
    case OBJ_ID_EM2F:
    case OBJ_ID_EM5A:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.15f;
        break;
    case OBJ_ID_EM4A:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.2f;
        break;
    case OBJ_ID_EM49:
    case OBJ_ID_EM4E:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.15f;
        break;
    case OBJ_ID_EM25:
    case OBJ_ID_EM4D:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.2f;
        break;
    case OBJ_ID_EM78:
    case OBJ_ID_EM79:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.2f;
        break;
    case OBJ_ID_EM0E:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.0f;
        break;
    case OBJ_ID_EM18:
    case OBJ_ID_EM46:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.2f;
        break;
    case OBJ_ID_EM56:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.1f;
    case OBJ_ID_EM7E:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.05f;
    case OBJ_ID_EM13:
    case OBJ_ID_EM14:
    case OBJ_ID_EM15:
    case OBJ_ID_EM17:
    case OBJ_ID_EM4F:
    case OBJ_ID_EM52:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.1f;
        break;
    }
    param.field_0x40 = m_Scale.y;
    initCloth();
    m_HeatDamageType = 0;
    switch (field_0x564) {
    case OBJ_ID_EM00:
    default:
        switch (field_0x186b) {
        case 1:
        default:
            hp = 74;
            break;
        case 2:
            hp = 96;
            break;
        case 3:
            hp = 118;
            break;
        case 4:
            hp = 148;
            break;
        case 5:
            hp = 170;
            break;
        case 6:
            hp = 192;
            break;
        case 7:
            hp = 222;
            break;
        case 8:
            hp = 244;
            break;
        }
        break;
    case OBJ_ID_EM27:
    case OBJ_ID_EM28:
    case OBJ_ID_EM29:
    case OBJ_ID_EM2A:
    case OBJ_ID_EM2B:
    case OBJ_ID_EM2C:
    case OBJ_ID_EM2D:
    case OBJ_ID_EM2E:
    case OBJ_ID_EM2F:
    case OBJ_ID_EM3A:
    case OBJ_ID_EM43:
    case OBJ_ID_EM4A:
    case OBJ_ID_EM4B:
        field_0x17c1 = 1;
        switch (field_0x186b) {
        case 1:
        default:
            hp = 322;
            break;
        case 2:
            hp = 388;
            break;
        case 3:
            hp = 455;
            break;
        case 4:
            hp = 544;
            break;
        case 5:
            hp = 610;
            break;
        case 6:
            hp = 677;
            break;
        case 7:
            hp = 766;
            break;
        case 8:
            hp = 832;
            break;
        }
        break;
    case OBJ_ID_EM25:
        field_0x17c1 = 1;
        switch (field_0x186b) {
        case 1:
        default:
            hp = 522;
            break;
        case 2:
            hp = 588;
            break;
        case 3:
            hp = 655;
            break;
        case 4:
            hp = 744;
            break;
        case 5:
            hp = 810;
            break;
        case 6:
            hp = 877;
            break;
        case 7:
            hp = 966;
            break;
        case 8:
            hp = 1032;
            break;
        }
        break;
    case OBJ_ID_EM4D:
        field_0x17c1 = 1;
        switch (field_0x186b) {
        case 1:
        default:
            hp = 322;
            break;
        case 2:
            hp = 388;
            break;
        case 3:
            hp = 455;
            break;
        case 4:
            hp = 544;
            break;
        case 5:
            hp = 610;
            break;
        case 6:
            hp = 677;
            break;
        case 7:
            hp = 766;
            break;
        case 8:
            hp = 832;
            break;
        }
        break;
    case OBJ_ID_EM5A:
        field_0x17c1 = 1;
        switch (field_0x186b) {
        case 1:
        default:
            hp = 222;
            break;
        case 2:
            hp = 288;
            break;
        case 3:
            hp = 355;
            break;
        case 4:
            hp = 444;
            break;
        case 5:
            hp = 510;
            break;
        case 6:
            hp = 577;
            break;
        case 7:
            hp = 666;
            break;
        case 8:
            hp = 732;
            break;
        }
        break;
    case OBJ_ID_EM5B:
        hp = 3000;
        field_0x17c1 = 1;
        break;
    case OBJ_ID_EM04:
    case OBJ_ID_EM44:
        hp = 1500;
        field_0x17c1 = 1;
        break;
    case OBJ_ID_EM0F:
    case OBJ_ID_EM10:
    case OBJ_ID_EM26:
        switch (field_0x186b) {
        case 1:
        default:
            hp = 37;
            break;
        case 2:
            hp = 51;
            break;
        case 3:
            hp = 66;
            break;
        case 4:
            hp = 81;
            break;
        case 5:
            hp = 96;
            break;
        case 6:
            hp = 111;
            break;
        case 7:
            hp = 125;
            break;
        case 8:
            hp = 140;
            break;
        }
        break;
    case OBJ_ID_EM0A:
    case OBJ_ID_EM0D:
    case OBJ_ID_EM45:
        switch (field_0x186b) {
        case 1:
        default:
            hp = 148;
            break;
        case 2:
            hp = 192;
            break;
        case 3:
            hp = 236;
            break;
        case 4:
            hp = 296;
            break;
        case 5:
            hp = 340;
            break;
        case 6:
            hp = 399;
            break;
        case 7:
            hp = 444;
            break;
        case 8:
            hp = 488;
            break;
        }
        break;
    case OBJ_ID_EM0C:
    case OBJ_ID_EM46:
        switch (field_0x186b) {
        case 1:
        default:
            hp = 148;
            break;
        case 2:
            hp = 192;
            break;
        case 3:
            hp = 236;
            break;
        case 4:
            hp = 296;
            break;
        case 5:
            hp = 340;
            break;
        case 6:
            hp = 399;
            break;
        case 7:
            hp = 444;
            break;
        case 8:
            hp = 488;
            break;
        }
        field_0x17c1 = 1;
        break;
    case OBJ_ID_EM18:
        hp = 2000;
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        break;
    case OBJ_ID_EM47:
    case OBJ_ID_EM4F:
        hp = 1500;
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        break;
    case OBJ_ID_EM05:
    case OBJ_ID_EM07:
    case OBJ_ID_EM24:
        switch (field_0x186b) {
        case 1:
        default:
            hp = 111;
            break;
        case 2:
            hp = 148;
            break;
        case 3:
            hp = 185;
            break;
        case 4:
            hp = 222;
            break;
        case 5:
            hp = 259;
            break;
        case 6:
            hp = 296;
            break;
        case 7:
            hp = 333;
            break;
        case 8:
            hp = 370;
            break;
        }
        break;
    case OBJ_ID_EM41:
        hp = 1000;
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        break;
    case OBJ_ID_EM06:
        switch (field_0x186b) {
        case 1:
        default:
            hp = 373;
            break;
        case 2:
            hp = 500;
            break;
        case 3:
            hp = 622;
            break;
        case 4:
            hp = 747;
            break;
        case 5:
            hp = 871;
            break;
        case 6:
            hp = 996;
            break;
        case 7:
            hp = 1120;
            break;
        case 8:
            hp = 1245;
            break;
        }
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        break;
    case OBJ_ID_EM50:
        hp = 1000;
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        if (Sys.m_Stage == 0) {
            hp = 3000;
        }
        if ((bitCkTop(Sys.m_Flag58c, 144) || bitCkTop(Sys.m_Flag58c, 145)) && Sys.m_RoomNo == 0x45) {
            hp = DebugEm50Hp;
        }
        break;
    case OBJ_ID_EM51:
        hp = 1400;
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        if (Sys.m_Stage == 0) {
            hp = 3300;
        }
        break;
    case OBJ_ID_EM52:
        hp = 1900;
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        if (Sys.m_Stage == 0) {
            hp = 3500;
        }
        break;
    case OBJ_ID_EM56:
        hp = 4000;
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        if (field_0x186b == 8) {
            hp = 5000;
        }
        if (Sys.m_Stage == 0) {
            hp = 5500;
        }
        break;
    case OBJ_ID_EM7E:
        hp = 12000;
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        break;
    case OBJ_ID_EM60:
        hp = 2500;
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        if (Sys.m_Stage == 0) {
            hp = 3500;
        }
        break;
    case OBJ_ID_EM64:
        hp = 3400;
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        if (Sys.m_Stage == 0) {
            hp = 4500;
        }
        break;
    case OBJ_ID_EM65:
        hp = 4000;
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        if (Sys.m_Stage == 0) {
            hp = 4600;
        }
        break;
    case OBJ_ID_EM6A:
        hp = 12000;
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        break;
    case OBJ_ID_EM14:
    case OBJ_ID_EM15:
        hp = 580;
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        break;
    case OBJ_ID_EM1C:
        if (field_0x186b == 4 || field_0x186b == 8) {
            hp = 1000;
        } else {
            hp = 800;
        }
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        break;
    case OBJ_ID_EM08:
        m_HeatDamageType = 1;
        hp = 1050;
        if (field_0x186b != 4) {
            hp = 800;
        }
        field_0x17c1 = 1;
        break;
    case OBJ_ID_EM0B:
        field_0x17c1 = 1;
        hp = 1220;
        if (field_0x186b != 4) {
            hp = 800;
        }
        m_HeatDamageType = 1;
        break;
    case OBJ_ID_EM20:
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        switch (field_0x186b) {
        case 1:
        default:
            hp = 330;
            break;
        case 2:
            hp = 370;
            break;
        case 3:
            hp = 420;
            break;
        case 4:
            hp = 460;
            break;
        case 5:
            hp = 500;
            break;
        case 6:
            hp = 540;
            break;
        case 7:
            hp = 580;
            break;
        case 8:
            hp = 620;
            break;
        }
        break;
    case OBJ_ID_EM21:
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        switch (field_0x186b) {
        case 1:
        default:
            hp = 380;
            break;
        case 2:
            hp = 420;
            break;
        case 3:
            hp = 480;
            break;
        case 4:
            hp = 510;
            break;
        case 5:
            hp = 550;
            break;
        case 6:
            hp = 590;
            break;
        case 7:
            hp = 630;
            break;
        case 8:
            hp = 670;
            break;
        }
        break;
    case OBJ_ID_EM22:
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        switch (field_0x186b) {
        case 1:
        default:
            hp = 430;
            break;
        case 2:
            hp = 470;
            break;
        case 3:
            hp = 520;
            break;
        case 4:
            hp = 560;
            break;
        case 5:
            hp = 600;
            break;
        case 6:
            hp = 640;
            break;
        case 7:
            hp = 680;
            break;
        case 8:
            hp = 720;
            break;
        }
        break;
    case OBJ_ID_EM23:
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        switch (field_0x186b) {
        case 1:
        default:
            hp = 600;
            break;
        case 2:
            hp = 700;
            break;
        case 3:
            hp = 800;
            break;
        case 4:
            hp = 900;
            break;
        case 5:
            hp = 1000;
            break;
        case 6:
            hp = 1100;
            break;
        case 7:
            hp = 1200;
            break;
        case 8:
            hp = 1300;
            break;
        }
        break;
    case OBJ_ID_EM09:
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        switch (field_0x186b) {
        case 1:
        default:
            hp = 450;
            break;
        case 2:
            hp = 540;
            break;
        case 3:
            hp = 620;
            break;
        case 4:
            hp = 700;
            break;
        case 5:
            hp = 790;
            break;
        case 6:
            hp = 870;
            break;
        case 7:
            hp = 950;
            break;
        case 8:
            hp = 1000;
            break;
        }
        break;
    case OBJ_ID_EM1F:
        hp = 4000;
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        break;
    case OBJ_ID_EM75:
        hp = 2100;
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        break;
    case OBJ_ID_EM76:
        hp = 2500;
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        break;
    case OBJ_ID_EM11:
        hp = 1660;
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        break;
    case OBJ_ID_EM70:
        hp = 530;
        if (field_0x186b >= 6) {
            hp = 750;
        }
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        break;
    case OBJ_ID_EM71:
        hp = 600;
        if (field_0x186b >= 6) {
            hp = 850;
        }
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        break;
    case OBJ_ID_EM72:
        hp = 420;
        if (field_0x186b >= 5) {
            hp = 600;
        }
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        break;
    case OBJ_ID_EM73:
        hp = 350;
        if (field_0x186b >= 5) {
            hp = 480;
        }
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        break;
    case OBJ_ID_EM74:
        hp = 660;
        if (field_0x186b >= 5) {
            hp = 900;
        }
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        break;
    case OBJ_ID_EM79:
        hp = 2500;
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        break;
    case OBJ_ID_EM0E:
    case OBJ_ID_EM13:
    case OBJ_ID_EM17:
    case OBJ_ID_EM78:
        hp = 1250;
        m_HeatDamageType = 1;
        field_0x17c1 = 1;
        break;
    }
    if (Sys.m_Stage != 0) {
        u32 itemNum = CoreSave.getGodItemNum();
        int num;
        int hpItem;
        f32 rate;
        int add;
        if (itemNum <= 1) {
            num = 0;
        } else {
            num = itemNum;
        }
        switch (field_0x186b) {
        case 1:
        default:
            rate = 0.8f;
            hpItem = 35;
            break;
        case 2:
            rate = 1.0f;
            hpItem = 45;
            break;
        case 3:
            rate = 1.2f;
            hpItem = 50;
            break;
        case 4:
            rate = 1.4f;
            hpItem = 60;
            break;
        case 5:
            rate = 1.6f;
            hpItem = 67;
            break;
        case 6:
            rate = 1.8f;
            hpItem = 75;
            break;
        case 7:
            rate = 2.0f;
            hpItem = 87;
            break;
        case 8:
            rate = 2.2f;
            hpItem = 100;
            break;
        }
        switch (field_0x564) {
        default:
            add = 0;
            break;
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
        case OBJ_ID_EM52:
        case OBJ_ID_EM56:
        case OBJ_ID_EM60:
        case OBJ_ID_EM64:
        case OBJ_ID_EM65:
            add = hpItem * num + (int)(g_HeatSys.m_HeatGage * rate);
            break;
        case OBJ_ID_EM44:
        case OBJ_ID_EM4F:
        case OBJ_ID_EM75:
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            add = hpItem * num + (int)(g_HeatSys.m_HeatGage * rate);
            add /= 2;
            break;
        case OBJ_ID_EM08:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM1C:
            add = hpItem * num + (int)(g_HeatSys.m_HeatGage * rate);
            add /= 3;
            break;
        case OBJ_ID_EM14:
        case OBJ_ID_EM15:
            add = hpItem * num + (int)(g_HeatSys.m_HeatGage * rate);
            add /= 4;
            break;
        }
        hp += add;
    }
    if (!(CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM)) {
        if (CoreSave.getGameDifficulty() == DIFFICULTY_EASY) {
            hp = (int)(hp * 0.8f);
        }
        if (CoreSave.getGameDifficulty() == DIFFICULTY_HARD) {
            hp += 20;
        }
    }
    m_HpMax = hp;
    setHp(hp);
    m_MutekiTime = 5.0f;
    frame = 0.0f;
    switch (field_0x564) {
    default:
        motion = m_pData[38] + (u32)m_pData;
        seq = m_pData[39] + (u32)m_pData;
        break;
    case OBJ_ID_EM02:
    case OBJ_ID_EM03:
    case OBJ_ID_EM13:
    case OBJ_ID_EM16:
    case OBJ_ID_EM17:
    case OBJ_ID_EM29:
    case OBJ_ID_EM2A:
    case OBJ_ID_EM4B:
        motion = m_pData[402] + (u32)m_pData;
        seq = m_pData[403] + (u32)m_pData;
        break;
    case OBJ_ID_EM56:
    case OBJ_ID_EM7E:
        motion = m_pData[2411] + (u32)m_pData;
        seq = m_pData[2412] + (u32)m_pData;
        break;
    case OBJ_ID_EM42:
    case OBJ_ID_EM43:
    case OBJ_ID_EM44:
        motion = m_pData[3443] + (u32)m_pData;
        seq = m_pData[3444] + (u32)m_pData;
        break;
    case OBJ_ID_EM14:
    case OBJ_ID_EM15:
    case OBJ_ID_EM1A:
    case OBJ_ID_EM1B:
    case OBJ_ID_EM1C:
    case OBJ_ID_EM1D:
    case OBJ_ID_EM1E:
    case OBJ_ID_EM2C:
    case OBJ_ID_EM2D:
    case OBJ_ID_EM2E:
    case OBJ_ID_EM2F:
    case OBJ_ID_EM48:
    case OBJ_ID_EM49:
    case OBJ_ID_EM4C:
    case OBJ_ID_EM4E:
    case OBJ_ID_EM5A:
        motion = m_pData[1066] + (u32)m_pData;
        seq = m_pData[1067] + (u32)m_pData;
        break;
    case OBJ_ID_EM25:
    case OBJ_ID_EM4D:
        motion = m_pData[3874] + (u32)m_pData;
        seq = m_pData[3875] + (u32)m_pData;
        break;
    case OBJ_ID_EM52:
        motion = m_pData[2363] + (u32)m_pData;
        seq = m_pData[2364] + (u32)m_pData;
        break;
    case OBJ_ID_EM0A:
    case OBJ_ID_EM0B:
    case OBJ_ID_EM0D:
    case OBJ_ID_EM0E:
    case OBJ_ID_EM18:
    case OBJ_ID_EM45:
    case OBJ_ID_EM46:
    case OBJ_ID_EM47:
        motion = m_pData[522] + (u32)m_pData;
        seq = m_pData[523] + (u32)m_pData;
        break;
    case OBJ_ID_EM78:
    case OBJ_ID_EM79:
        motion = m_pData[2028] + (u32)m_pData;
        seq = m_pData[2029] + (u32)m_pData;
        break;
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
        motion = m_pData[1596] + (u32)m_pData;
        seq = m_pData[1597] + (u32)m_pData;
        break;
    case OBJ_ID_EM60:
        motion = m_pData[3086] + (u32)m_pData;
        seq = m_pData[3087] + (u32)m_pData;
        break;
    case OBJ_ID_EM64:
        motion = m_pData[3227] + (u32)m_pData;
        seq = m_pData[3228] + (u32)m_pData;
        break;
    case OBJ_ID_EM65:
        motion = m_pData[3529] + (u32)m_pData;
        seq = m_pData[3530] + (u32)m_pData;
        break;
    case OBJ_ID_EM6A:
        motion = m_pData[3917] + (u32)m_pData;
        seq = m_pData[3918] + (u32)m_pData;
        break;
    case OBJ_ID_EM0C:
    case OBJ_ID_EM4F:
        motion = m_pData[1963] + (u32)m_pData;
        seq = m_pData[1964] + (u32)m_pData;
        break;
    case OBJ_ID_EM05:
    case OBJ_ID_EM06:
    case OBJ_ID_EM07:
    case OBJ_ID_EM08:
    case OBJ_ID_EM24:
        motion = m_pData[1368] + (u32)m_pData;
        seq = m_pData[1369] + (u32)m_pData;
        break;
    case OBJ_ID_EM41:
        motion = m_pData[3712] + (u32)m_pData;
        seq = m_pData[3713] + (u32)m_pData;
        break;
    case OBJ_ID_EM09:
    case OBJ_ID_EM1F:
        motion = m_pData[3334] + (u32)m_pData;
        seq = m_pData[3335] + (u32)m_pData;
        break;
    case OBJ_ID_EM0F:
    case OBJ_ID_EM10:
    case OBJ_ID_EM11:
    case OBJ_ID_EM26:
    case OBJ_ID_EM70:
    case OBJ_ID_EM71:
    case OBJ_ID_EM72:
    case OBJ_ID_EM73:
    case OBJ_ID_EM74:
        motion = seq = m_pData[1007] + (u32)m_pData;
        break;
    case OBJ_ID_EM20:
    case OBJ_ID_EM21:
    case OBJ_ID_EM22:
        motion = m_pData[1776] + (u32)m_pData;
        seq = m_pData[1777] + (u32)m_pData;
        break;
    case OBJ_ID_EM23:
        motion = m_pData[2894] + (u32)m_pData;
        seq = m_pData[2895] + (u32)m_pData;
        break;
    case OBJ_ID_EM75:
    case OBJ_ID_EM76:
        motion = m_pData[2205] + (u32)m_pData;
        seq = m_pData[2206] + (u32)m_pData;
        break;
    }
    switch (field_0x564) {
    default:
        switch (m_Set.field_0x30) {
        case 0:
        default:
            setRno(this, 0, 1, 0, 0);
            break;
        case 4:
            switch (field_0x564) {
            case OBJ_ID_EM14:
            case OBJ_ID_EM15:
            case OBJ_ID_EM1A:
            case OBJ_ID_EM1B:
            case OBJ_ID_EM1C:
            case OBJ_ID_EM1D:
            case OBJ_ID_EM1E:
            case OBJ_ID_EM25:
            case OBJ_ID_EM2C:
            case OBJ_ID_EM2D:
            case OBJ_ID_EM2E:
            case OBJ_ID_EM2F:
            case OBJ_ID_EM48:
            case OBJ_ID_EM49:
            case OBJ_ID_EM4C:
            case OBJ_ID_EM4D:
            case OBJ_ID_EM4E:
            case OBJ_ID_EM52:
            case OBJ_ID_EM5A:
                motion = m_pData[1286] + (u32)m_pData;
                seq = m_pData[1287] + (u32)m_pData;
                break;
            case OBJ_ID_EM0A:
            case OBJ_ID_EM0B:
            case OBJ_ID_EM0C:
            case OBJ_ID_EM0D:
            case OBJ_ID_EM0E:
            case OBJ_ID_EM18:
            case OBJ_ID_EM45:
            case OBJ_ID_EM46:
            case OBJ_ID_EM47:
            case OBJ_ID_EM4F:
                motion = m_pData[522] + (u32)m_pData;
                seq = m_pData[523] + (u32)m_pData;
                break;
            case OBJ_ID_EM78:
            case OBJ_ID_EM79:
                motion = m_pData[2028] + (u32)m_pData;
                seq = m_pData[2029] + (u32)m_pData;
                break;
            case OBJ_ID_EM50:
            case OBJ_ID_EM51:
                motion = m_pData[1596] + (u32)m_pData;
                seq = m_pData[1597] + (u32)m_pData;
                break;
            case OBJ_ID_EM60:
                motion = m_pData[3086] + (u32)m_pData;
                seq = m_pData[3087] + (u32)m_pData;
                break;
            case OBJ_ID_EM64:
                motion = m_pData[3227] + (u32)m_pData;
                seq = m_pData[3228] + (u32)m_pData;
                break;
            case OBJ_ID_EM65:
                if (m_Flag2 & 0x20000000) {
                    motion = m_pData[3630] + (u32)m_pData;
                    seq = m_pData[3631] + (u32)m_pData;
                } else {
                    motion = m_pData[3529] + (u32)m_pData;
                    seq = m_pData[3530] + (u32)m_pData;
                }
                break;
            case OBJ_ID_EM6A:
                motion = m_pData[3917] + (u32)m_pData;
                seq = m_pData[3918] + (u32)m_pData;
                break;
            case OBJ_ID_EM05:
            case OBJ_ID_EM06:
            case OBJ_ID_EM07:
            case OBJ_ID_EM08:
            case OBJ_ID_EM24:
            case OBJ_ID_EM41:
                motion = m_pData[1536] + (u32)m_pData;
                seq = m_pData[1537] + (u32)m_pData;
                break;
            case OBJ_ID_EM09:
            case OBJ_ID_EM1F:
                motion = m_pData[3334] + (u32)m_pData;
                seq = m_pData[3335] + (u32)m_pData;
                break;
            case OBJ_ID_EM0F:
            case OBJ_ID_EM10:
            case OBJ_ID_EM11:
            case OBJ_ID_EM26:
            case OBJ_ID_EM70:
            case OBJ_ID_EM71:
            case OBJ_ID_EM72:
            case OBJ_ID_EM73:
            case OBJ_ID_EM74:
                motion = m_pData[1009] + (u32)m_pData;
                seq = m_pData[1010] + (u32)m_pData;
                break;
            case OBJ_ID_EM02:
            case OBJ_ID_EM03:
            case OBJ_ID_EM13:
            case OBJ_ID_EM16:
            case OBJ_ID_EM17:
            case OBJ_ID_EM29:
            case OBJ_ID_EM2A:
            case OBJ_ID_EM42:
            case OBJ_ID_EM43:
            case OBJ_ID_EM4B:
            case OBJ_ID_EM56:
            case OBJ_ID_EM7E:
                motion = m_pData[259] + (u32)m_pData;
                seq = m_pData[260] + (u32)m_pData;
                break;
            default:
                motion = m_pData[259] + (u32)m_pData;
                seq = m_pData[260] + (u32)m_pData;
                break;
            }
            setRno(this, 0, 1, 0, 1);
            break;
        case 1:
            switch (field_0x564) {
            default:
                motion = m_pData[255] + (u32)m_pData;
                seq = m_pData[256] + (u32)m_pData;
                break;
            case OBJ_ID_EM02:
            case OBJ_ID_EM03:
            case OBJ_ID_EM13:
            case OBJ_ID_EM16:
            case OBJ_ID_EM17:
            case OBJ_ID_EM29:
            case OBJ_ID_EM2A:
            case OBJ_ID_EM42:
            case OBJ_ID_EM43:
            case OBJ_ID_EM4B:
            case OBJ_ID_EM56:
            case OBJ_ID_EM7E:
                motion = m_pData[255] + (u32)m_pData;
                seq = m_pData[256] + (u32)m_pData;
                break;
            case OBJ_ID_EM44:
                motion = m_pData[3518] + (u32)m_pData;
                seq = m_pData[3519] + (u32)m_pData;
                break;
            case OBJ_ID_EM1A:
            case OBJ_ID_EM1B:
            case OBJ_ID_EM1C:
            case OBJ_ID_EM1D:
            case OBJ_ID_EM1E:
            case OBJ_ID_EM25:
            case OBJ_ID_EM2C:
            case OBJ_ID_EM2D:
            case OBJ_ID_EM2E:
            case OBJ_ID_EM2F:
            case OBJ_ID_EM48:
            case OBJ_ID_EM49:
            case OBJ_ID_EM4C:
            case OBJ_ID_EM4D:
            case OBJ_ID_EM4E:
            case OBJ_ID_EM52:
                motion = m_pData[1294] + (u32)m_pData;
                seq = m_pData[1295] + (u32)m_pData;
                break;
            case OBJ_ID_EM0A:
            case OBJ_ID_EM0B:
            case OBJ_ID_EM0C:
            case OBJ_ID_EM0D:
            case OBJ_ID_EM0E:
            case OBJ_ID_EM18:
            case OBJ_ID_EM45:
            case OBJ_ID_EM46:
            case OBJ_ID_EM47:
            case OBJ_ID_EM4F:
            case OBJ_ID_EM78:
            case OBJ_ID_EM79:
                motion = m_pData[758] + (u32)m_pData;
                seq = m_pData[759] + (u32)m_pData;
                break;
            case OBJ_ID_EM50:
            case OBJ_ID_EM51:
                motion = m_pData[1596] + (u32)m_pData;
                seq = m_pData[1597] + (u32)m_pData;
                break;
            case OBJ_ID_EM60:
                motion = m_pData[3086] + (u32)m_pData;
                seq = m_pData[3087] + (u32)m_pData;
                break;
            case OBJ_ID_EM64:
                motion = m_pData[3227] + (u32)m_pData;
                seq = m_pData[3228] + (u32)m_pData;
                break;
            case OBJ_ID_EM65:
                motion = m_pData[3529] + (u32)m_pData;
                seq = m_pData[3530] + (u32)m_pData;
                break;
            case OBJ_ID_EM6A:
                motion = m_pData[3917] + (u32)m_pData;
                seq = m_pData[3918] + (u32)m_pData;
                break;
            case OBJ_ID_EM05:
            case OBJ_ID_EM06:
            case OBJ_ID_EM07:
            case OBJ_ID_EM08:
            case OBJ_ID_EM24:
                motion = m_pData[1368] + (u32)m_pData;
                seq = m_pData[1369] + (u32)m_pData;
                break;
            case OBJ_ID_EM41:
                motion = m_pData[3712] + (u32)m_pData;
                seq = m_pData[3713] + (u32)m_pData;
                break;
            case OBJ_ID_EM09:
            case OBJ_ID_EM1F:
                motion = m_pData[3334] + (u32)m_pData;
                seq = m_pData[3335] + (u32)m_pData;
                break;
            case OBJ_ID_EM0F:
            case OBJ_ID_EM10:
            case OBJ_ID_EM11:
            case OBJ_ID_EM26:
            case OBJ_ID_EM70:
            case OBJ_ID_EM71:
            case OBJ_ID_EM72:
            case OBJ_ID_EM73:
            case OBJ_ID_EM74:
                motion = m_pData[1003] + (u32)m_pData;
                seq = m_pData[1004] + (u32)m_pData;
                break;
            case OBJ_ID_EM20:
            case OBJ_ID_EM21:
            case OBJ_ID_EM22:
                motion = m_pData[1776] + (u32)m_pData;
                seq = m_pData[1777] + (u32)m_pData;
                break;
            case OBJ_ID_EM23:
                motion = m_pData[2894] + (u32)m_pData;
                seq = m_pData[2895] + (u32)m_pData;
                break;
            }
            setRno(this, 0, 1, 0, 2);
            break;
        case 5:
            switch (field_0x564) {
            default:
                motion = m_pData[255] + (u32)m_pData;
                seq = m_pData[256] + (u32)m_pData;
                break;
            case OBJ_ID_EM02:
            case OBJ_ID_EM03:
            case OBJ_ID_EM13:
            case OBJ_ID_EM16:
            case OBJ_ID_EM17:
            case OBJ_ID_EM29:
            case OBJ_ID_EM2A:
            case OBJ_ID_EM42:
            case OBJ_ID_EM43:
            case OBJ_ID_EM4B:
            case OBJ_ID_EM56:
            case OBJ_ID_EM7E:
                motion = m_pData[255] + (u32)m_pData;
                seq = m_pData[256] + (u32)m_pData;
                break;
            case OBJ_ID_EM44:
                motion = m_pData[3518] + (u32)m_pData;
                seq = m_pData[3519] + (u32)m_pData;
                break;
            case OBJ_ID_EM1A:
            case OBJ_ID_EM1B:
            case OBJ_ID_EM1C:
            case OBJ_ID_EM1D:
            case OBJ_ID_EM1E:
            case OBJ_ID_EM25:
            case OBJ_ID_EM2C:
            case OBJ_ID_EM2D:
            case OBJ_ID_EM2E:
            case OBJ_ID_EM2F:
            case OBJ_ID_EM48:
            case OBJ_ID_EM49:
            case OBJ_ID_EM4C:
            case OBJ_ID_EM4D:
            case OBJ_ID_EM4E:
            case OBJ_ID_EM52:
            case OBJ_ID_EM5A:
                motion = m_pData[1294] + (u32)m_pData;
                seq = m_pData[1295] + (u32)m_pData;
                break;
            case OBJ_ID_EM0A:
            case OBJ_ID_EM0B:
            case OBJ_ID_EM0C:
            case OBJ_ID_EM0D:
            case OBJ_ID_EM0E:
            case OBJ_ID_EM18:
            case OBJ_ID_EM45:
            case OBJ_ID_EM46:
            case OBJ_ID_EM47:
            case OBJ_ID_EM4F:
            case OBJ_ID_EM78:
            case OBJ_ID_EM79:
                motion = m_pData[758] + (u32)m_pData;
                seq = m_pData[759] + (u32)m_pData;
                break;
            case OBJ_ID_EM50:
            case OBJ_ID_EM51:
                motion = m_pData[1596] + (u32)m_pData;
                seq = m_pData[1597] + (u32)m_pData;
                break;
            case OBJ_ID_EM60:
                motion = m_pData[3086] + (u32)m_pData;
                seq = m_pData[3087] + (u32)m_pData;
                break;
            case OBJ_ID_EM64:
                motion = m_pData[3227] + (u32)m_pData;
                seq = m_pData[3228] + (u32)m_pData;
                break;
            case OBJ_ID_EM65:
                motion = m_pData[3529] + (u32)m_pData;
                seq = m_pData[3530] + (u32)m_pData;
                break;
            case OBJ_ID_EM6A:
                motion = m_pData[3917] + (u32)m_pData;
                seq = m_pData[3918] + (u32)m_pData;
                break;
            case OBJ_ID_EM05:
            case OBJ_ID_EM06:
            case OBJ_ID_EM07:
            case OBJ_ID_EM08:
            case OBJ_ID_EM24:
                motion = m_pData[1368] + (u32)m_pData;
                seq = m_pData[1369] + (u32)m_pData;
                break;
            case OBJ_ID_EM41:
                motion = m_pData[3712] + (u32)m_pData;
                seq = m_pData[3713] + (u32)m_pData;
                break;
            case OBJ_ID_EM09:
            case OBJ_ID_EM1F:
                motion = m_pData[3334] + (u32)m_pData;
                seq = m_pData[3335] + (u32)m_pData;
                break;
            case OBJ_ID_EM0F:
            case OBJ_ID_EM10:
            case OBJ_ID_EM11:
            case OBJ_ID_EM26:
            case OBJ_ID_EM70:
            case OBJ_ID_EM71:
            case OBJ_ID_EM72:
            case OBJ_ID_EM73:
            case OBJ_ID_EM74:
                motion = m_pData[1013] + (u32)m_pData;
                seq = m_pData[1014] + (u32)m_pData;
                break;
            case OBJ_ID_EM20:
            case OBJ_ID_EM21:
            case OBJ_ID_EM22:
                motion = m_pData[1776] + (u32)m_pData;
                seq = m_pData[1777] + (u32)m_pData;
                break;
            case OBJ_ID_EM23:
                motion = m_pData[2894] + (u32)m_pData;
                seq = m_pData[2895] + (u32)m_pData;
                break;
            }
            setRno(this, 0, 1, 0, 3);
            break;
        case 2:
            motion = m_pData[263] + (u32)m_pData;
            seq = m_pData[264] + (u32)m_pData;
            setRno(this, 0, 113, 0, 0);
            break;
        case 3:
            motion = m_pData[770] + (u32)m_pData;
            seq = m_pData[771] + (u32)m_pData;
            setRno(this, 0, 103, 0, 0);
            break;
        case 6:
            switch (field_0x564) {
            default:
                motion = m_pData[38] + (u32)m_pData;
                seq = m_pData[39] + (u32)m_pData;
                break;
            case OBJ_ID_EM02:
            case OBJ_ID_EM03:
            case OBJ_ID_EM13:
            case OBJ_ID_EM16:
            case OBJ_ID_EM17:
            case OBJ_ID_EM29:
            case OBJ_ID_EM2A:
            case OBJ_ID_EM4B:
                motion = m_pData[402] + (u32)m_pData;
                seq = m_pData[403] + (u32)m_pData;
                break;
            case OBJ_ID_EM42:
            case OBJ_ID_EM43:
            case OBJ_ID_EM44:
                motion = m_pData[3443] + (u32)m_pData;
                seq = m_pData[3444] + (u32)m_pData;
                break;
            case OBJ_ID_EM56:
            case OBJ_ID_EM7E:
                motion = m_pData[2411] + (u32)m_pData;
                seq = m_pData[2412] + (u32)m_pData;
                break;
            case OBJ_ID_EM14:
            case OBJ_ID_EM15:
            case OBJ_ID_EM1A:
            case OBJ_ID_EM1B:
            case OBJ_ID_EM1C:
            case OBJ_ID_EM1D:
            case OBJ_ID_EM1E:
            case OBJ_ID_EM2C:
            case OBJ_ID_EM2D:
            case OBJ_ID_EM2E:
            case OBJ_ID_EM2F:
            case OBJ_ID_EM48:
            case OBJ_ID_EM49:
            case OBJ_ID_EM4C:
            case OBJ_ID_EM4E:
            case OBJ_ID_EM5A:
                motion = m_pData[1066] + (u32)m_pData;
                seq = m_pData[1067] + (u32)m_pData;
                break;
            case OBJ_ID_EM25:
            case OBJ_ID_EM4D:
                motion = m_pData[3874] + (u32)m_pData;
                seq = m_pData[3875] + (u32)m_pData;
                break;
            case OBJ_ID_EM52:
                motion = m_pData[2363] + (u32)m_pData;
                seq = m_pData[2364] + (u32)m_pData;
                break;
            case OBJ_ID_EM0A:
            case OBJ_ID_EM0B:
            case OBJ_ID_EM0D:
            case OBJ_ID_EM0E:
            case OBJ_ID_EM18:
            case OBJ_ID_EM45:
            case OBJ_ID_EM46:
            case OBJ_ID_EM47:
                motion = m_pData[522] + (u32)m_pData;
                seq = m_pData[523] + (u32)m_pData;
                break;
            case OBJ_ID_EM78:
            case OBJ_ID_EM79:
                motion = m_pData[2028] + (u32)m_pData;
                seq = m_pData[2029] + (u32)m_pData;
                break;
            case OBJ_ID_EM50:
            case OBJ_ID_EM51:
                motion = m_pData[1596] + (u32)m_pData;
                seq = m_pData[1597] + (u32)m_pData;
                break;
            case OBJ_ID_EM60:
                motion = m_pData[3086] + (u32)m_pData;
                seq = m_pData[3087] + (u32)m_pData;
                break;
            case OBJ_ID_EM64:
                motion = m_pData[3227] + (u32)m_pData;
                seq = m_pData[3228] + (u32)m_pData;
                break;
            case OBJ_ID_EM65:
                motion = m_pData[3529] + (u32)m_pData;
                seq = m_pData[3530] + (u32)m_pData;
                break;
            case OBJ_ID_EM6A:
                motion = m_pData[3917] + (u32)m_pData;
                seq = m_pData[3918] + (u32)m_pData;
                break;
            case OBJ_ID_EM0C:
            case OBJ_ID_EM4F:
                motion = m_pData[1963] + (u32)m_pData;
                seq = m_pData[1964] + (u32)m_pData;
                break;
            case OBJ_ID_EM05:
            case OBJ_ID_EM06:
            case OBJ_ID_EM07:
            case OBJ_ID_EM08:
            case OBJ_ID_EM24:
                motion = m_pData[1368] + (u32)m_pData;
                seq = m_pData[1369] + (u32)m_pData;
                break;
            case OBJ_ID_EM41:
                motion = m_pData[3712] + (u32)m_pData;
                seq = m_pData[3713] + (u32)m_pData;
                break;
            case OBJ_ID_EM09:
            case OBJ_ID_EM1F:
                motion = m_pData[3334] + (u32)m_pData;
                seq = m_pData[3335] + (u32)m_pData;
                break;
            case OBJ_ID_EM0F:
            case OBJ_ID_EM10:
            case OBJ_ID_EM11:
            case OBJ_ID_EM26:
            case OBJ_ID_EM70:
            case OBJ_ID_EM71:
            case OBJ_ID_EM72:
            case OBJ_ID_EM73:
            case OBJ_ID_EM74:
                motion = seq = m_pData[1007] + (u32)m_pData;
                break;
            case OBJ_ID_EM20:
            case OBJ_ID_EM21:
            case OBJ_ID_EM22:
                motion = m_pData[1776] + (u32)m_pData;
                seq = m_pData[1777] + (u32)m_pData;
                break;
            case OBJ_ID_EM23:
                motion = m_pData[2894] + (u32)m_pData;
                seq = m_pData[2895] + (u32)m_pData;
                break;
            case OBJ_ID_EM75:
            case OBJ_ID_EM76:
                motion = m_pData[2205] + (u32)m_pData;
                seq = m_pData[2206] + (u32)m_pData;
                break;
            }
            setRno(this, 0, 2, 0, 0);
            break;
        case 7:
            if (field_0x564 == OBJ_ID_EM0D) {
                motion = m_pData[1963] + (u32)m_pData;
                seq = m_pData[1964] + (u32)m_pData;
                setRno(this, 0, 38, 0, 0);
            } else {
                motion = seq = m_pData[1007] + (u32)m_pData;
                setRno(this, 0, 53, 0, 0);
            }
            break;
        case 8:
            motion = m_pData[1013] + (u32)m_pData;
            seq = m_pData[1014] + (u32)m_pData;
            setRno(this, 0, 114, 0, 0);
            break;
        case 10:
            motion = m_pData[269] + (u32)m_pData;
            seq = m_pData[270] + (u32)m_pData;
            setRno(this, 0, 118, 0, 0);
            break;
        case 11:
            motion = m_pData[1596] + (u32)m_pData;
            seq = m_pData[1597] + (u32)m_pData;
            setRno(this, 0, 119, 0, 0);
            break;
        case 12:
            switch (field_0x564) {
            default:
                motion = m_pData[38] + (u32)m_pData;
                seq = m_pData[39] + (u32)m_pData;
                break;
            case OBJ_ID_EM1C:
                motion = m_pData[1066] + (u32)m_pData;
                seq = m_pData[1067] + (u32)m_pData;
                break;
            case OBJ_ID_EM08:
                motion = m_pData[1368] + (u32)m_pData;
                seq = m_pData[1369] + (u32)m_pData;
                break;
            }
            if (field_0x564 != OBJ_ID_EM08) {
                field_0x6d0.x = -2.47f;
                field_0x6d0.y = 4.5f;
                field_0x6d0.z = -10.0f;
                field_0x6e0 = 0.0f;
            } else {
                field_0x6d0.x = 2.154f;
                field_0x6d0.y = 4.5f;
                field_0x6d0.z = -10.0f;
                field_0x6e0 = 0.0f;
            }
            setRno(this, 0, 116, 0, 1);
            break;
        case 13:
            motion = m_pData[830] + (u32)m_pData;
            seq = m_pData[831] + (u32)m_pData;
            setRno(this, 0, 123, 0, 0);
            break;
        case 14:
            motion = m_pData[1368] + (u32)m_pData;
            seq = m_pData[1369] + (u32)m_pData;
            setRno(this, 0, 124, 0, 0);
            break;
        case 15:
            setRno(this, 0, 125, 0, 0);
            motion = m_pData[1066] + (u32)m_pData;
            seq = m_pData[1067] + (u32)m_pData;
            break;
        case 16:
            motion = m_pData[1066] + (u32)m_pData;
            seq = m_pData[1067] + (u32)m_pData;
            setRno(this, 0, 121, 0, 0);
            break;
        case 17:
            motion = m_pData[862] + (u32)m_pData;
            seq = 0;
            setRno(this, 0, 135, 0, 0);
            break;
        case 18:
            motion = m_pData[3406] + (u32)m_pData;
            seq = m_pData[3408] + (u32)m_pData;
            setRno(this, 0, 139, 2, 0);
            initHp(this, 50);
            frame = 40.0f;
            g_CollSolidManage.SetActive(this, false);
            m_Flag2 |= 0x100002;
            field_0x4a8 |= 0x80000000;
            break;
        case 19:
            motion = m_pData[3406] + (u32)m_pData;
            seq = m_pData[3408] + (u32)m_pData;
            setRno(this, 0, 139, 2, 1);
            initHp(this, 50);
            frame = 40.0f;
            g_CollSolidManage.SetActive(this, false);
            m_Flag2 |= 0x100002;
            field_0x4a8 |= 0x80000000;
            break;
        case 20:
            motion = m_pData[3406] + (u32)m_pData;
            seq = m_pData[3408] + (u32)m_pData;
            setRno(this, 0, 139, 2, 2);
            initHp(this, 50);
            frame = 40.0f;
            g_CollSolidManage.SetActive(this, false);
            m_Flag2 |= 0x100002;
            field_0x4a8 |= 0x80000000;
            break;
        case 21:
            motion = m_pData[3406] + (u32)m_pData;
            seq = m_pData[3408] + (u32)m_pData;
            setRno(this, 0, 139, 2, 3);
            initHp(this, 50);
            frame = 40.0f;
            g_CollSolidManage.SetActive(this, false);
            m_Flag2 |= 0x100002;
            field_0x4a8 |= 0x80000000;
            break;
        case 22:
            motion = m_pData[3406] + (u32)m_pData;
            seq = m_pData[3408] + (u32)m_pData;
            setRno(this, 0, 139, 2, 4);
            initHp(this, 50);
            frame = 40.0f;
            g_CollSolidManage.SetActive(this, false);
            m_Flag2 |= 0x100002;
            field_0x4a8 |= 0x80000000;
            break;
        case 23:
            motion = m_pData[762] + (u32)m_pData;
            seq = m_pData[763] + (u32)m_pData;
            setRno(this, 0, 104, 0, 0);
            m_Flag |= FLAG_NOSE_DISP;
            break;
        case 26:
            setRno(this, 0, 144, 0, 0);
            break;
        case 27:
            setRno(this, 0, 145, 0, 0);
            break;
        case 28:
            motion = m_pData[781] + (u32)m_pData;
            seq = m_pData[782] + (u32)m_pData;
            frame = 80.0f;
            setRno(this, 0, 146, 0, 0);
            break;
        case 29:
            motion = m_pData[1066] + (u32)m_pData;
            seq = m_pData[1067] + (u32)m_pData;
            setRno(this, 0, 147, 0, 0);
            break;
        case 34:
            motion = m_pData[2012] + (u32)m_pData;
            seq = m_pData[2013] + (u32)m_pData;
            setRno(this, 0, 148, 0, 0);
            field_0x623 = 1;
            m_ModelFlag |= 2;
            break;
        case 35:
            switch (field_0x564) {
            case OBJ_ID_EM2D:
            default:
                motion = m_pData[3516] + (u32)m_pData;
                seq = m_pData[3517] + (u32)m_pData;
                break;
            case OBJ_ID_EM1C:
                motion = m_pData[3522] + (u32)m_pData;
                seq = m_pData[3523] + (u32)m_pData;
                break;
            case OBJ_ID_EM2C:
                motion = m_pData[3524] + (u32)m_pData;
                seq = m_pData[3525] + (u32)m_pData;
                break;
            }
            setRno(this, 0, 149, 0, 0);
            break;
        case 31:
            m_pPos->x = 7.403f;
            m_pPos->y = 7.129f;
            m_pPos->z = 13.5502f;
            m_PosOld = *m_pPos;
            m_Rot.y = PI;
            motion = m_pData[3053] + (u32)m_pData;
            seq = m_pData[3054] + (u32)m_pData;
            setRno(this, 0, 151, 0, 0);
            break;
        case 32:
            motion = m_pData[2130] + (u32)m_pData;
            seq = m_pData[2131] + (u32)m_pData;
            setRno(this, 0, 152, 0, 0);
            break;
        }
        SetMotion(this, motion, seq, 0, frame, 0, 0);
        break;
    case OBJ_ID_EM20:
    case OBJ_ID_EM21:
    case OBJ_ID_EM22:
        m_Flag2 |= 0x100000;
        if (m_Set.field_0x30 == 33) {
            m_Flag |= 0x30000;
            g_CollSolidManage.SetActive(this, false);
            setRno(this, 0, 160, 0, 0);
            SetMotion(this, m_pData[1888] + (u32)m_pData, m_pData[1889] + (u32)m_pData, 0, 0.0f, 0, 0);
            initHp(this, 100);
        } else if (m_Set.field_0x30 == 30) {
            setRno(this, 0, 0, 0, 0);
            SetMotion(this, m_pData[1776] + (u32)m_pData, m_pData[1777] + (u32)m_pData, 0, 0.0f, 0, 0);
        } else {
            Snd.SeCall(SE_BLK_0, 5, *this, 0, 0, 0, 0);
            g_CollSolidManage.SetActive(this, false);
            m_MutekiTime = 15.0f;
            startFadeIn();
            if (m_Set.m_Flag & 0x400000) {
                setRno(this, 0, 4, 2, 0);
                SetMotion(this, m_pData[1886] + (u32)m_pData, m_pData[1887] + (u32)m_pData, 0, 0.0f, 0, 0);
            } else if (m_Set.m_Flag & 0x2000000) {
                field_0x3ac |= 0x200;
                SetMotion(this, m_pData[1850] + (u32)m_pData, m_pData[1851] + (u32)m_pData, 0, 0.0f, 0, 0);
                setRno(this, 1, 14, 0, 0);
            } else if (m_Set.m_Flag & 0x1000000) {
                SetMotion(this, m_pData[1852] + (u32)m_pData, m_pData[1853] + (u32)m_pData, 0, 0.0f, 0, 0);
                setRno(this, 1, 14, 0, 0);
            } else {
                setRno(this, 0, 4, 0, 0);
                SetMotion(this, m_pData[1776] + (u32)m_pData, m_pData[1777] + (u32)m_pData, 0, 0.0f, 0, 0);
            }
        }
        break;
    case OBJ_ID_EM23:
        m_Flag2 |= 0x100000;
        if (m_Set.field_0x30 == 30) {
            setRno(this, 0, 0, 0, 0);
            SetMotion(this, m_pData[2894] + (u32)m_pData, m_pData[2895] + (u32)m_pData, 0, 0.0f, 0, 0);
        } else {
            Snd.SeCall(SE_BLK_0, 5, *this, 0, 0, 0, 0);
            g_CollSolidManage.SetActive(this, false);
            m_MutekiTime = 15.0f;
            startFadeIn();
            if (m_Set.m_Flag & 0x400000) {
                setRno(this, 0, 4, 4, 0);
                SetMotion(this, m_pData[3001] + (u32)m_pData, m_pData[3002] + (u32)m_pData, 0, 0.0f, 0, 0);
            } else {
                SetEffect((eEffDataType)123, (eEffId)183, this, &param, 1, (cObj *)-1);
                if (m_Set.m_Flag & 0x2000000) {
                    field_0x3ac |= 0x200;
                    SetMotion(this, m_pData[2975] + (u32)m_pData, m_pData[2976] + (u32)m_pData, 0, 0.0f, 0, 0);
                    setRno(this, 1, 13, 0, 0);
                } else if (m_Set.m_Flag & 0x1000000) {
                    SetMotion(this, m_pData[2975] + (u32)m_pData, m_pData[2976] + (u32)m_pData, 0, 0.0f, 0, 0);
                    setRno(this, 1, 13, 0, 0);
                } else {
                    setRno(this, 0, 4, 0, 0);
                    SetMotion(this, m_pData[2894] + (u32)m_pData, m_pData[2895] + (u32)m_pData, 0, 0.0f, 0, 0);
                }
            }
        }
        break;
    case OBJ_ID_EM09:
        if (CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM) {
            setRno(this, 0, 0, 0, 0);
            SetMotion(this, m_pData[3334] + (u32)m_pData, m_pData[3335] + (u32)m_pData, 0, 0.0f, 0, 0);
        } else if (m_Set.field_0x30 == 30) {
            setRno(this, 0, 0, 0, 0);
            SetMotion(this, m_pData[3334] + (u32)m_pData, m_pData[3335] + (u32)m_pData, 0, 0.0f, 0, 0);
        } else {
            Snd.SeCall(SE_BLK_0, 5, *this, 0, 0, 0, 0);
            g_CollSolidManage.SetActive(this, false);
            m_MutekiTime = 15.0f;
            startFadeIn();
            setRno(this, 0, 4, 6, 0);
            SetMotion(this, m_pData[3334] + (u32)m_pData, m_pData[3335] + (u32)m_pData, 0, 0.0f, 0, 0);
            cGameObj *pObj = (cGameObj *)CreateObj(OBJ_ID_OL2A, OBJ_ID_NONE);
            if (pObj) {
                cMatrix mtx;
                cVec pos;
                MtxInitRotY(mtx, m_Rot.y);
                pos.x = 0.0f;
                pos.y = 0.0f;
                pos.z = 1.0f;
                pos *= mtx;
                pos += *m_pPos;
                pObj->Initialize();
                *pObj->m_pPos = pos;
                pObj->m_PosOld = pos;
                pObj->m_Rot = m_Rot;
            }
        }
        break;
    case OBJ_ID_EM11:
        field_0x1738 = m_pPos->y;
        setRno(this, 0, 127, 0, 0);
        SetMotion(this, m_pData[830] + (u32)m_pData, m_pData[831] + (u32)m_pData, 0, 0.0f, 0, 0);
        break;
    case OBJ_ID_EM6A:
        setRno(this, 0, 107, 0, 0);
        SetMotion(this, m_pData[3917] + (u32)m_pData, m_pData[3918] + (u32)m_pData, 0, 0.0f, 0, 0);
        SetEffect((eEffDataType)194, (eEffId)12, this, &param, 1, (cObj *)-1);
        break;
    case OBJ_ID_EM3B:
        setRno(this, 0, 153, 0, 0);
        SetMotion(this, m_pData[175] + (u32)m_pData, m_pData[176] + (u32)m_pData, 0, 0.0f, 0, 0);
        break;
    case OBJ_ID_EM75:
        if (m_Set.field_0x30 == 1) {
            setRno(this, 0, 150, 0, 0);
            SetMotion(this, m_pData[2302] + (u32)m_pData, m_pData[2303] + (u32)m_pData, 0, 0.0f, 0, 0);
        } else {
            setRno(this, 0, 0, 0, 0);
            SetMotion(this, m_pData[2205] + (u32)m_pData, m_pData[2206] + (u32)m_pData, 0, 0.0f, 0, 0);
        }
        break;
    }
    if ((CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM) || g_Sce->m_IsExtraGame) {
        m_Flag2 |= FLAG2_ITEM_DROPPED;
    }
    moveMotion(this);
    if (m_Set.m_Flag & 0x80000) {
        StartAction();
    }
    calcParts();
    m_IK.InverseKinematics(this);
    calcWorldParts();
    if (field_0x564 != OBJ_ID_EM64) {
        KageInit(m_KageWork, HUMAN_SHADOWLIST);
    } else {
        KageInit(m_KageWork, Em64ShadowList);
    }
    if (field_0x564 == OBJ_ID_EM14) {
        g_EmManage.m_pPairEm = this;
    }
    if (field_0x564 == OBJ_ID_EM15) {
        g_EmManage.m_pPairEm2 = this;
    }
    if (field_0x564 == OBJ_ID_EM08) {
        g_EmManage.field_0x568 = this;
    }
    if (field_0x564 == OBJ_ID_EM0B) {
        g_EmManage.field_0x56c = this;
    }
    if (field_0x564 == OBJ_ID_EM1C) {
        g_EmManage.field_0x570 = this;
    }
    if (field_0x564 == OBJ_ID_EM70) {
        g_EmManage.entryEm270(this);
    }
    if (field_0x564 == OBJ_ID_EM71) {
        g_EmManage.entryEm270(this);
    }
    if (field_0x564 == OBJ_ID_EM72) {
        g_EmManage.entryEm270(this);
    }
    if (field_0x564 == OBJ_ID_EM73) {
        g_EmManage.entryEm270(this);
    }
    if (field_0x564 == OBJ_ID_EM74) {
        g_EmManage.entryEm270(this);
    }
    if (field_0x564 == OBJ_ID_EM78) {
        g_EmManage.field_0x588 = this;
    }
    if (field_0x564 == OBJ_ID_EM75) {
        g_EmManage.field_0x58c = this;
    }
    if (field_0x564 == OBJ_ID_EM1F && !(m_Flag2 & 0x100000)) {
        g_EmManage.field_0x590 = this;
    }
    if (field_0x564 == OBJ_ID_EM64) {
        g_EmManage.field_0x594 = this;
    }
    field_0x16cc = 0.4f;
    switch (field_0x564) {
    default:
        g_CollSolidManage.CreateUnit(this, (cCollisionSolidManageUnit::ePRIORITY)5, 0.2f);
        g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, 0.5f, 0.0f), 0.5f);
        break;
    case OBJ_ID_EM0A:
    case OBJ_ID_EM0B:
    case OBJ_ID_EM0C:
    case OBJ_ID_EM0D:
    case OBJ_ID_EM0E:
    case OBJ_ID_EM18:
    case OBJ_ID_EM45:
    case OBJ_ID_EM46:
    case OBJ_ID_EM47:
    case OBJ_ID_EM4F:
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
    case OBJ_ID_EM78:
    case OBJ_ID_EM79:
        g_CollSolidManage.CreateUnit(this, (cCollisionSolidManageUnit::ePRIORITY)5, 0.2f);
        g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, 0.5f, 0.0f), 0.7f);
        break;
    case OBJ_ID_EM0F:
    case OBJ_ID_EM10:
    case OBJ_ID_EM11:
    case OBJ_ID_EM26:
    case OBJ_ID_EM70:
    case OBJ_ID_EM71:
    case OBJ_ID_EM72:
    case OBJ_ID_EM73:
    case OBJ_ID_EM74:
        g_CollSolidManage.CreateUnit(this, (cCollisionSolidManageUnit::ePRIORITY)5, 0.2f);
        g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, 0.5f, 0.0f), 0.3f);
        break;
    case OBJ_ID_EM60:
        g_CollSolidManage.CreateUnit(this, (cCollisionSolidManageUnit::ePRIORITY)5, 0.2f);
        g_CollSolidManage.CreateSphere(this, getParts(0)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), 1.5f);
        field_0x16cc = 1.0f;
        break;
    case OBJ_ID_EM64:
        g_CollSolidManage.CreateUnit(this, cCollisionSolidManageUnit::PRIORITY_FIXED, 0.2f);
        g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, 0.5f, -0.2f), 1.4f);
        g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, 0.5f, 0.6f), 1.0f);
        g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, 0.5f, 1.0f), 1.0f);
        field_0x16cc = 1.0f;
        break;
    case OBJ_ID_EM65:
        g_CollSolidManage.CreateUnit(this, cCollisionSolidManageUnit::PRIORITY_FIXED, 0.2f);
        g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, 0.5f, 0.0f), 1.8f);
        g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, 0.5f, -0.8f), 1.0f);
        g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, 0.5f, -1.4f), 1.0f);
        g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, 0.5f, -2.0f), 1.0f);
        g_CollSolidManage.CreateSphere(this, m_Mtx, cVec(0.0f, 0.5f, -2.6f), 1.0f);
        field_0x16cc = 2.5f;
        break;
    case OBJ_ID_EM6A:
        g_CollSolidManage.CreateUnit(this, cCollisionSolidManageUnit::PRIORITY_FIXED, 0.2f);
        g_CollSolidManage.CreateSphere(this, getParts(16)->m_Mtx, cVec(0.0f, 0.2f, 0.0f), 2.5f);
        g_CollSolidManage.CreateSphere(this, getParts(9)->m_Mtx, cVec(0.0f, 0.1f, 0.0f), 2.5f);
        g_CollSolidManage.CreateSphere(this, getParts(14)->m_Mtx, cVec(0.0f, 0.1f, 0.0f), 2.5f);
        field_0x16cc = 1.0f;
        break;
    }
    switch (field_0x564) {
    default:
        setAlphaMode(true);
        break;
    case OBJ_ID_EM0E:
    case OBJ_ID_EM13:
    case OBJ_ID_EM17:
    case OBJ_ID_EM18:
    case OBJ_ID_EM1F:
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
    case OBJ_ID_EM52:
    case OBJ_ID_EM56:
    case OBJ_ID_EM64:
    case OBJ_ID_EM65:
    case OBJ_ID_EM6A:
    case OBJ_ID_EM75:
    case OBJ_ID_EM76:
    case OBJ_ID_EM78:
    case OBJ_ID_EM79:
    case OBJ_ID_EM7E:
        setAlphaMode(false);
        break;
    }
    if (m_Set.m_Flag & 0x20000) {
        setAlphaMode(false);
    }
    switch (field_0x564) {
    case OBJ_ID_EM20:
        m_HpBarType = 1;
        field_0x531 = 5;
        SetEffect((eEffDataType)88, (eEffId)3, this, &param, 1, (cObj *)-1);
        setAlphaMode(false);
        break;
    case OBJ_ID_EM21:
        m_HpBarType = 1;
        field_0x531 = 5;
        SetEffect((eEffDataType)88, (eEffId)60, this, &param, 1, (cObj *)-1);
        setAlphaMode(false);
        break;
    case OBJ_ID_EM22:
        m_HpBarType = 1;
        field_0x531 = 5;
        SetEffect((eEffDataType)88, (eEffId)59, this, &param, 1, (cObj *)-1);
        setAlphaMode(false);
        break;
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
        SetEffect((eEffDataType)168, (eEffId)1, this, &param, 1, (cObj *)-1);
        field_0x531 = 6;
        setAlphaMode(false);
        break;
    case OBJ_ID_EM64:
        SetEffect((eEffDataType)188, (eEffId)32, this, &param, 1, (cObj *)-1);
        field_0x531 = 6;
        setAlphaMode(false);
        break;
    case OBJ_ID_EM23:
        m_HpBarType = 1;
        field_0x531 = 5;
        setAlphaMode(false);
        break;
    case OBJ_ID_EM1F:
        m_IsBoss = 1;
        field_0x531 = 6;
        setAlphaMode(false);
        if (m_Flag2 & 0x100000) {
            m_IsBoss = 0;
        }
        break;
    case OBJ_ID_EM1C:
        if (Sys.m_Stage != 8) {
            field_0x531 = 6;
            setAlphaMode(false);
        }
        break;
    case OBJ_ID_EM08:
    case OBJ_ID_EM0B:
    case OBJ_ID_EM0E:
    case OBJ_ID_EM13:
    case OBJ_ID_EM14:
    case OBJ_ID_EM15:
    case OBJ_ID_EM17:
    case OBJ_ID_EM44:
    case OBJ_ID_EM4F:
    case OBJ_ID_EM52:
    case OBJ_ID_EM56:
    case OBJ_ID_EM60:
    case OBJ_ID_EM65:
    case OBJ_ID_EM6A:
    case OBJ_ID_EM70:
    case OBJ_ID_EM71:
    case OBJ_ID_EM72:
    case OBJ_ID_EM73:
    case OBJ_ID_EM74:
    case OBJ_ID_EM75:
    case OBJ_ID_EM76:
    case OBJ_ID_EM78:
    case OBJ_ID_EM79:
    case OBJ_ID_EM7E:
        field_0x531 = 6;
        setAlphaMode(false);
        break;
    case OBJ_ID_EM11:
        SetEffect((eEffDataType)105, (eEffId)1, this, &param, 1, (cObj *)-1);
        SetEffect((eEffDataType)105, (eEffId)3, this, &param, 9, (cObj *)-1);
        field_0x4a8 |= 0x80000000;
        m_Flag2 |= FLAG2_CLOTH_WIND;
        setAlphaMode(false);
        break;
    }
    m_AngerColorRate = 1.0f;
    switch (field_0x564) {
    case OBJ_ID_EM08:
    case OBJ_ID_EM09:
    case OBJ_ID_EM0B:
    case OBJ_ID_EM0E:
    case OBJ_ID_EM11:
    case OBJ_ID_EM13:
    case OBJ_ID_EM14:
    case OBJ_ID_EM15:
    case OBJ_ID_EM17:
    case OBJ_ID_EM1C:
    case OBJ_ID_EM1F:
    case OBJ_ID_EM20:
    case OBJ_ID_EM21:
    case OBJ_ID_EM22:
    case OBJ_ID_EM23:
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
    case OBJ_ID_EM52:
    case OBJ_ID_EM56:
    case OBJ_ID_EM5B:
    case OBJ_ID_EM60:
    case OBJ_ID_EM64:
    case OBJ_ID_EM65:
    case OBJ_ID_EM6A:
    case OBJ_ID_EM70:
    case OBJ_ID_EM71:
    case OBJ_ID_EM72:
    case OBJ_ID_EM73:
    case OBJ_ID_EM74:
    case OBJ_ID_EM75:
    case OBJ_ID_EM76:
    case OBJ_ID_EM78:
    case OBJ_ID_EM79:
    case OBJ_ID_EM7E:
        break;
    default:
        switch (field_0x564) {
        default:
            lot = 32;
            break;
        case OBJ_ID_EM04:
        case OBJ_ID_EM27:
        case OBJ_ID_EM28:
        case OBJ_ID_EM29:
        case OBJ_ID_EM2A:
        case OBJ_ID_EM2B:
        case OBJ_ID_EM2C:
        case OBJ_ID_EM2D:
        case OBJ_ID_EM2E:
        case OBJ_ID_EM2F:
        case OBJ_ID_EM3A:
        case OBJ_ID_EM4A:
        case OBJ_ID_EM4B:
        case OBJ_ID_EM5A:
            lot = 18;
            break;
        }
        if (g_EmManage.drawLot(lot) || (m_Set.m_Flag & 0x8000000)) {
            m_Flag |= FLAG_DEVIL;
        }
        if (m_Set.m_Flag & 0x4000000) {
            m_Flag &= ~FLAG_DEVIL;
        }
        break;
    }
    field_0x1774[0] = getMeshPtr("RH_00");
    field_0x1774[1] = getMeshPtr("RH_01");
    field_0x1774[2] = getMeshPtr("RH_02");
    field_0x1780[0] = getMeshPtr("LH_00");
    field_0x1780[1] = getMeshPtr("LH_01");
    field_0x1780[2] = getMeshPtr("LH_02");
    field_0x178c[0] = getMeshPtr("HD_00");
    field_0x178c[1] = getMeshPtr("HD_00_mip");
    field_0x178c[2] = getMeshPtr("HD_01");
    if (field_0x178c[2]) {
        field_0x178c[2]->m_Flag |= MESH::NO_DISP;
    }
    field_0x1798 = 0;
    switch (field_0x564) {
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
        field_0x1798 = getMeshPtr("body");
        break;
    case OBJ_ID_EM0B:
        field_0x1798 = getMeshPtr("niku");
        break;
    }
    switch (field_0x564) {
    case OBJ_ID_EM2B:
        pMesh = getMeshPtr("eyeP");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("eyeP_mip");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("eyeP2");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        break;
    case OBJ_ID_EM04:
        pMesh = getMeshPtr("eyeP2");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        break;
    case OBJ_ID_EM4A:
        pMesh = getMeshPtr("visor");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("visor_mip");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("visor_cut");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        break;
    case OBJ_ID_EM40:
        pMesh = getMeshPtr("visor_cut");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        break;
    case OBJ_ID_EM01:
    case OBJ_ID_EM28:
        pMesh = getMeshPtr("MOHI_01");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        break;
    case OBJ_ID_EM42:
        pMesh = getMeshPtr("ben_01");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("ben_00");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        pMesh = getMeshPtr("ben_mip");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        break;
    case OBJ_ID_EM43:
        pMesh = getMeshPtr("ben_01");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        break;
    case OBJ_ID_EM44:
        pMesh = getMeshPtr("ben_01");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
        break;
    case OBJ_ID_EM6A:
    case OBJ_ID_EM7E:
    default:
        break;
    }
    m_pNoseMesh = getMeshPtr("z_hana");
    if (m_pNoseMesh) {
        m_pNoseMesh->m_Flag |= MESH::NO_DISP;
    }
    pMesh = getMeshPtr("z_hana_m");
    if (pMesh) {
        pMesh->m_Flag |= MESH::NO_DISP;
    }
    if (field_0x564 == OBJ_ID_EM51) {
        pMesh = getMeshPtr("eye");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
    }
    if (field_0x564 == OBJ_ID_EM65) {
        pMesh = getMeshPtr("z_02");
        if (pMesh) {
            pMesh->m_Flag |= MESH::NO_DISP;
        }
    }
    field_0x17c3 = 0;
    if (m_Set.m_Flag & 0x20000000) {
        field_0x17c3 = 1;
        field_0x434 |= 2;
    }
    if (field_0x564 == OBJ_ID_EM21) {
        if (irand() & 1) {
            pMesh = getMeshPtr("RB");
            if (pMesh) {
                pMesh->m_Flag |= MESH::NO_DISP;
            }
            pMesh = getMeshPtr("RB_mip");
            if (pMesh) {
                pMesh->m_Flag |= MESH::NO_DISP;
            }
            field_0x17c3 = 1;
            field_0x434 |= 2;
            m_Flag |= 0x10000000;
        } else {
            pMesh = getMeshPtr("LB");
            if (pMesh) {
                pMesh->m_Flag |= MESH::NO_DISP;
            }
            pMesh = getMeshPtr("LB_mip");
            if (pMesh) {
                pMesh->m_Flag |= MESH::NO_DISP;
            }
            field_0x17c3 = 0;
            field_0x434 &= ~2;
        }
    }
    switch (field_0x564) {
    case OBJ_ID_EM15:
    case OBJ_ID_EM42:
    case OBJ_ID_EM43:
    case OBJ_ID_EM44:
    case OBJ_ID_EM56:
    case OBJ_ID_EM5B:
        field_0x17c3 = 1;
        field_0x434 |= 2;
        break;
    }
    if ((m_Set.m_Flag & 0x1) && field_0x6ec == 0) {
        setWeapon(createWeapon(OBJ_ID_OM61), OBJ_ID_OM61);
    }
    if ((m_Set.m_Flag & 0x2) && field_0x6ec == 0) {
        setWeapon(createWeapon(OBJ_ID_OM62), OBJ_ID_OM62);
    }
    if ((m_Set.m_Flag & 0x4) && field_0x6ec == 0) {
        setWeapon(createWeapon(OBJ_ID_OM63), OBJ_ID_OM63);
    }
    if ((m_Set.m_Flag & 0x10) && field_0x6ec == 0) {
        setWeapon(createWeapon(OBJ_ID_OM68), OBJ_ID_OM68);
    }
    if ((m_Set.m_Flag & 0x20) && field_0x6ec == 0) {
        setWeapon(createWeapon(OBJ_ID_OMB7), OBJ_ID_OMB7);
    }
    if ((m_Set.m_Flag & 0x8) && field_0x6f0 == 0) {
        setWeapon(createWeapon(OBJ_ID_OM66), OBJ_ID_OM66);
    }
    if ((m_Set.m_Flag & 0x40) && field_0x6ec == 0) {
        setWeapon(createWeapon(OBJ_ID_OM79), OBJ_ID_OM79);
    }
    if ((m_Set.m_Flag & 0x80) && field_0x6ec == 0) {
        setWeapon(createWeapon(OBJ_ID_OM80), OBJ_ID_OM80);
    }
    field_0x6f8 = 0;
    field_0x6fc = 0;
    field_0x700 = 0;
    field_0x708 = 0;
    field_0x704 = 0;
    field_0x738 = 0;
    switch (field_0x564) {
    case OBJ_ID_EM05:
    case OBJ_ID_EM07:
    case OBJ_ID_EM24:
        field_0x6f8 = createWeapon(OBJ_ID_OM65);
        holdWeapon(field_0x6f8, 0);
        field_0x6fc = createWeapon(OBJ_ID_OM65);
        holdWeapon(field_0x6fc, 1);
        break;
    case OBJ_ID_EM25:
    case OBJ_ID_EM4D:
        field_0x6f8 = createWeapon(OBJ_ID_OM7D);
        holdWeapon(field_0x6f8, 0);
        field_0x6fc = createWeapon(OBJ_ID_OM7D);
        holdWeapon(field_0x6fc, 1);
        break;
    case OBJ_ID_EM08:
        field_0x700 = createWeapon(OBJ_ID_OM67);
        attachWeapon(field_0x700, 0);
        break;
    case OBJ_ID_EM1E:
        field_0x700 = createWeapon(OBJ_ID_OM6C);
        attachWeapon(field_0x700, 2);
        break;
    case OBJ_ID_EM2F:
        field_0x700 = createWeapon(OBJ_ID_OM70);
        attachWeapon(field_0x700, 2);
        break;
    case OBJ_ID_EM1B:
    case OBJ_ID_EM2D:
        if (field_0x6f0 == 0) {
            field_0x700 = createWeapon(OBJ_ID_OM7F);
            attachWeapon(field_0x700, 10);
        }
        break;
    case OBJ_ID_EM76:
        field_0x700 = createWeapon(OBJ_ID_OM6E);
        attachWeapon(field_0x700, 4);
        break;
    case OBJ_ID_EM17:
        field_0x708 = createWeapon(OBJ_ID_OM6F);
        attachWeapon(field_0x708, 5);
        if (field_0x708) {
            field_0x708->setActB0();
        }
        break;
    case OBJ_ID_EM13:
        field_0x708 = createWeapon(OBJ_ID_OM7A);
        attachWeapon(field_0x708, 5);
        if (field_0x708) {
            field_0x708->setActB0();
        }
        break;
    case OBJ_ID_EM60:
        field_0x700 = createWeapon(OBJ_ID_OM74);
        attachWeapon(field_0x700, 7);
        if (field_0x700) {
            field_0x700->setWing();
        }
        break;
    }
    if (field_0x564 == OBJ_ID_EM24) {
        field_0x704 = createWeapon(OBJ_ID_OM75);
        attachWeapon(field_0x704, 8);
    }
    if (field_0x564 == OBJ_ID_EM09) {
        field_0x704 = createWeapon(OBJ_ID_OM77);
        setWeapon(field_0x704, OBJ_ID_OM77);
    }
    if (field_0x564 == OBJ_ID_EM1F) {
        field_0x704 = createWeapon(OBJ_ID_OM78);
        setWeapon(field_0x704, OBJ_ID_OM78);
    }
    field_0x734 = 0;
    if (field_0x564 == OBJ_ID_EM52) {
        setWeapon(createWeapon(OBJ_ID_OM69), OBJ_ID_OM69);
    }
    field_0x6f4 = 0;
    if (field_0x564 == OBJ_ID_EM23) {
        setWeapon(createWeapon(OBJ_ID_OM6D), OBJ_ID_OM6D);
    }
    m_SwellMax = 4.0f;
    field_0x70c = 0;
    field_0x1964 = 0;
    if (field_0x564 == OBJ_ID_EM11) {
        field_0x1964 = (cEm12 *)CreateObj(OBJ_ID_EM12, OBJ_ID_NONE);
        if (field_0x1964) {
            if (field_0x1964->Initialize()) {
                field_0x1964->SetParent(this, 2);
            } else {
                field_0x1964 = 0;
            }
        }
    }
    field_0x1968 = 0;
    if (field_0x564 == OBJ_ID_EM79) {
        field_0x1968 = (cEm7a *)CreateObj(OBJ_ID_EM7A, OBJ_ID_NONE);
        if (field_0x1968) {
            if (field_0x1968->Initialize()) {
                field_0x1968->SetParent(this, 2);
            } else {
                field_0x1968 = 0;
            }
        }
    }
    field_0x196c = 0;
    if (field_0x564 == OBJ_ID_EM52) {
        field_0x196c = (cEm53 *)CreateObj(OBJ_ID_EM53, OBJ_ID_NONE);
        if (field_0x196c) {
            if (field_0x196c->Initialize()) {
                field_0x196c->SetParent(this, 2);
            } else {
                field_0x196c = 0;
            }
        }
        field_0x73c = 0;
        field_0x73c = CreateObj(OBJ_ID_PL03, OBJ_ID_NONE);
        if (field_0x73c) {
            field_0x73c->Initialize();
        }
    }
    m_pEm63 = 0;
    if (field_0x564 == OBJ_ID_EM64) {
        m_pEm63 = (cEm63 *)CreateObj(OBJ_ID_EM63, OBJ_ID_NONE);
        if (m_pEm63) {
            if (m_pEm63->Initialize()) {
                cVec pos;
                cVec rot;
                pos.x = 0.0f;
                pos.y = 0.539800f;
                pos.z = 0.0f;
                rot.x = 0.0f;
                rot.y = 0.0f;
                rot.z = 0.0f;
                m_pEm63->setParent(this, 38, pos, rot);
            } else {
                m_pEm63 = 0;
            }
        }
    }
    m_pEm66 = 0;
    if (field_0x564 == OBJ_ID_EM65) {
        m_pEm66 = (cEm66 *)CreateObj(OBJ_ID_EM66, OBJ_ID_NONE);
        if (m_pEm66) {
            if (m_pEm66->Initialize()) {
                cVec pos;
                cVec rot;
                pos.x = 0.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
                rot.x = 0.0f;
                rot.y = 0.0f;
                rot.z = 0.0f;
                m_pEm66->setParent(this, 32, pos, rot);
            } else {
                m_pEm66 = 0;
            }
        }
    }
    m_pEm6b = 0;
    if (field_0x564 == OBJ_ID_EM6A) {
        m_pEm6b = (cEm6b *)CreateObj(OBJ_ID_EM6B, OBJ_ID_NONE);
        if (m_pEm6b) {
            if (m_pEm6b->Initialize()) {
                cVec pos;
                cVec rot;
                pos.x = 0.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
                rot.x = 0.0f;
                rot.y = 0.0f;
                rot.z = 0.0f;
                m_pEm6b->setParent(this, 16, pos, rot);
            } else {
                m_pEm6b = 0;
            }
        }
    }
    m_pEm6c = 0;
    if (field_0x564 == OBJ_ID_EM6A) {
        m_pEm6c = (cEm6c *)CreateObj(OBJ_ID_EM6C, OBJ_ID_NONE);
        if (m_pEm6c) {
            if (m_pEm6c->Initialize()) {
                cVec pos;
                cVec rot;
                pos.x = 0.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
                rot.x = 0.0f;
                rot.y = 0.0f;
                rot.z = 0.0f;
                m_pEm6c->setParent(this, 9, pos, rot);
            } else {
                m_pEm6c = 0;
            }
        }
    }
    m_pEm6c2 = 0;
    if (field_0x564 == OBJ_ID_EM6A) {
        m_pEm6c2 = (cEm6c *)CreateObj(OBJ_ID_EM6C, OBJ_ID_NONE);
        if (m_pEm6c2) {
            if (m_pEm6c2->Initialize()) {
                cVec pos;
                cVec rot;
                pos.x = 0.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
                rot.x = 0.0f;
                rot.y = 0.0f;
                rot.z = 0.0f;
                m_pEm6c2->setParent(this, 14, pos, rot);
                m_pEm6c2->setMirror();
            } else {
                m_pEm6c2 = 0;
            }
        }
    }
    field_0x1970 = 0;
    if (field_0x564 == OBJ_ID_EM56) {
        if (m_Id == OBJ_ID_EM58) {
            field_0x1970 = (cEm57 *)CreateObj(OBJ_ID_EM59, OBJ_ID_NONE);
        } else {
            field_0x1970 = (cEm57 *)CreateObj(OBJ_ID_EM57, OBJ_ID_NONE);
        }
        if (field_0x1970) {
            if (field_0x1970->Initialize()) {
                field_0x1970->SetParent(this, 17);
            } else {
                field_0x1970 = 0;
            }
        }
    }
    field_0x1974 = 0;
    if (field_0x564 == OBJ_ID_EM7E) {
        field_0x1974 = (cEm7f *)CreateObj(OBJ_ID_EM7F, OBJ_ID_NONE);
        if (field_0x1974) {
            if (field_0x1974->Initialize()) {
                field_0x1974->SetParent(this, 17);
            } else {
                field_0x1974 = 0;
            }
        }
    }
    field_0x16e4 = fRand0_1() * 5.0f * 30.0f + 150.0f;
    field_0x1720 = fRand0_1() * 5.0f * 30.0f + 150.0f;
    field_0x1724 = fRand0_1() * 5.0f * 30.0f + 150.0f;
    switch (field_0x564) {
    default:
        field_0x1869 = 0;
        break;
    case OBJ_ID_EM75:
    case OBJ_ID_EM76:
        field_0x1869 = 4;
        break;
    case OBJ_ID_EM64:
    case OBJ_ID_EM65:
        field_0x16e4 = 0.0f;
        break;
    case OBJ_ID_EM6A:
        field_0x16e4 = 90.0f;
        break;
    }
    switch (field_0x564) {
    default:
        field_0x17b9 = 1;
        break;
    case OBJ_ID_EM02:
    case OBJ_ID_EM03:
    case OBJ_ID_EM0A:
    case OBJ_ID_EM0F:
    case OBJ_ID_EM41:
    case OBJ_ID_EM45:
    case OBJ_ID_EM47:
    case OBJ_ID_EM64:
    case OBJ_ID_EM65:
    case OBJ_ID_EM6A:
    case OBJ_ID_EM70:
    case OBJ_ID_EM71:
    case OBJ_ID_EM72:
    case OBJ_ID_EM73:
    case OBJ_ID_EM74:
        field_0x17b9 = 0;
        break;
    case OBJ_ID_EM05:
    case OBJ_ID_EM06:
    case OBJ_ID_EM07:
    case OBJ_ID_EM09:
    case OBJ_ID_EM0C:
    case OBJ_ID_EM0D:
    case OBJ_ID_EM10:
    case OBJ_ID_EM11:
    case OBJ_ID_EM17:
    case OBJ_ID_EM24:
    case OBJ_ID_EM25:
    case OBJ_ID_EM26:
    case OBJ_ID_EM27:
    case OBJ_ID_EM28:
    case OBJ_ID_EM29:
    case OBJ_ID_EM2A:
    case OBJ_ID_EM2B:
    case OBJ_ID_EM2C:
    case OBJ_ID_EM2D:
    case OBJ_ID_EM2E:
    case OBJ_ID_EM2F:
    case OBJ_ID_EM3A:
    case OBJ_ID_EM42:
    case OBJ_ID_EM43:
    case OBJ_ID_EM46:
    case OBJ_ID_EM4A:
    case OBJ_ID_EM4B:
    case OBJ_ID_EM4D:
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
    case OBJ_ID_EM5A:
    case OBJ_ID_EM60:
    case OBJ_ID_EM75:
    case OBJ_ID_EM76:
        field_0x17b9 = 2;
        break;
    case OBJ_ID_EM04:
    case OBJ_ID_EM08:
    case OBJ_ID_EM0B:
    case OBJ_ID_EM13:
    case OBJ_ID_EM18:
    case OBJ_ID_EM1C:
    case OBJ_ID_EM20:
    case OBJ_ID_EM21:
    case OBJ_ID_EM22:
    case OBJ_ID_EM23:
    case OBJ_ID_EM44:
    case OBJ_ID_EM4F:
    case OBJ_ID_EM52:
    case OBJ_ID_EM56:
    case OBJ_ID_EM5B:
    case OBJ_ID_EM78:
    case OBJ_ID_EM79:
    case OBJ_ID_EM7E:
        field_0x17b9 = 3;
        break;
    case OBJ_ID_EM1F:
        if (m_Flag2 & 0x100000) {
            field_0x17b9 = 0;
        } else {
            field_0x17b9 = 2;
        }
        break;
    }
    switch (field_0x564) {
    default:
        field_0x17b8 = 1;
        break;
    case OBJ_ID_EM0F:
    case OBJ_ID_EM60:
    case OBJ_ID_EM64:
    case OBJ_ID_EM65:
    case OBJ_ID_EM6A:
    case OBJ_ID_EM70:
    case OBJ_ID_EM71:
    case OBJ_ID_EM72:
    case OBJ_ID_EM73:
    case OBJ_ID_EM74:
        field_0x17b8 = 0;
        break;
    case OBJ_ID_EM04:
    case OBJ_ID_EM05:
    case OBJ_ID_EM06:
    case OBJ_ID_EM07:
    case OBJ_ID_EM08:
    case OBJ_ID_EM09:
    case OBJ_ID_EM0B:
    case OBJ_ID_EM0C:
    case OBJ_ID_EM0D:
    case OBJ_ID_EM0E:
    case OBJ_ID_EM10:
    case OBJ_ID_EM11:
    case OBJ_ID_EM13:
    case OBJ_ID_EM17:
    case OBJ_ID_EM1C:
    case OBJ_ID_EM24:
    case OBJ_ID_EM26:
    case OBJ_ID_EM27:
    case OBJ_ID_EM28:
    case OBJ_ID_EM29:
    case OBJ_ID_EM2A:
    case OBJ_ID_EM2B:
    case OBJ_ID_EM2C:
    case OBJ_ID_EM2D:
    case OBJ_ID_EM2E:
    case OBJ_ID_EM2F:
    case OBJ_ID_EM3A:
    case OBJ_ID_EM41:
    case OBJ_ID_EM4A:
    case OBJ_ID_EM4B:
    case OBJ_ID_EM4F:
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
    case OBJ_ID_EM52:
    case OBJ_ID_EM56:
    case OBJ_ID_EM5A:
    case OBJ_ID_EM5B:
    case OBJ_ID_EM75:
    case OBJ_ID_EM76:
    case OBJ_ID_EM78:
    case OBJ_ID_EM79:
    case OBJ_ID_EM7E:
        field_0x17b8 = 2;
        break;
    case OBJ_ID_EM1F:
        if (m_Flag2 & 0x100000) {
            field_0x17b8 = 0;
        } else {
            field_0x17b8 = 2;
        }
        break;
    }
    field_0x17ba = 0;
    switch (field_0x564) {
    default:
        field_0x17ba = 0;
        break;
    case OBJ_ID_EM00:
    case OBJ_ID_EM01:
    case OBJ_ID_EM02:
    case OBJ_ID_EM03:
    case OBJ_ID_EM16:
    case OBJ_ID_EM3B:
    case OBJ_ID_EM40:
        field_0x17ba = 1;
        break;
    case OBJ_ID_EM13:
    case OBJ_ID_EM14:
    case OBJ_ID_EM15:
    case OBJ_ID_EM17:
    case OBJ_ID_EM27:
    case OBJ_ID_EM28:
    case OBJ_ID_EM29:
    case OBJ_ID_EM2A:
    case OBJ_ID_EM2B:
    case OBJ_ID_EM3A:
    case OBJ_ID_EM42:
    case OBJ_ID_EM43:
    case OBJ_ID_EM44:
    case OBJ_ID_EM4A:
    case OBJ_ID_EM4B:
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
    case OBJ_ID_EM79:
        field_0x17ba = 2;
        break;
    case OBJ_ID_EM04:
    case OBJ_ID_EM56:
    case OBJ_ID_EM5B:
    case OBJ_ID_EM7E:
        field_0x17ba = 3;
        break;
    case OBJ_ID_EM1F:
        if (m_Flag2 & 0x100000) {
            field_0x17ba = 0;
        } else {
            field_0x17ba = 2;
        }
        break;
    }
    field_0x17bd = 0;
    switch (field_0x564) {
    default:
        field_0x17bd = 1;
        break;
    case OBJ_ID_EM04:
    case OBJ_ID_EM06:
    case OBJ_ID_EM08:
    case OBJ_ID_EM09:
    case OBJ_ID_EM0B:
    case OBJ_ID_EM0C:
    case OBJ_ID_EM0D:
    case OBJ_ID_EM0E:
    case OBJ_ID_EM0F:
    case OBJ_ID_EM11:
    case OBJ_ID_EM13:
    case OBJ_ID_EM17:
    case OBJ_ID_EM1C:
    case OBJ_ID_EM25:
    case OBJ_ID_EM27:
    case OBJ_ID_EM28:
    case OBJ_ID_EM29:
    case OBJ_ID_EM2A:
    case OBJ_ID_EM2B:
    case OBJ_ID_EM2C:
    case OBJ_ID_EM2D:
    case OBJ_ID_EM2E:
    case OBJ_ID_EM2F:
    case OBJ_ID_EM3A:
    case OBJ_ID_EM4A:
    case OBJ_ID_EM4B:
    case OBJ_ID_EM4D:
    case OBJ_ID_EM4F:
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
    case OBJ_ID_EM52:
    case OBJ_ID_EM56:
    case OBJ_ID_EM5A:
    case OBJ_ID_EM5B:
    case OBJ_ID_EM60:
    case OBJ_ID_EM64:
    case OBJ_ID_EM65:
    case OBJ_ID_EM6A:
    case OBJ_ID_EM75:
    case OBJ_ID_EM76:
    case OBJ_ID_EM7E:
        field_0x17bd = 2;
        break;
    case OBJ_ID_EM1F:
        if (m_Flag2 & 0x100000) {
            field_0x17bd = 0;
        } else {
            field_0x17bd = 2;
        }
        break;
    }
    field_0x17bb = 1;
    switch (field_0x564) {
    default:
        field_0x17bb = 1;
        break;
    case OBJ_ID_EM0F:
    case OBJ_ID_EM10:
    case OBJ_ID_EM11:
    case OBJ_ID_EM23:
    case OBJ_ID_EM26:
    case OBJ_ID_EM60:
    case OBJ_ID_EM64:
    case OBJ_ID_EM65:
    case OBJ_ID_EM6A:
    case OBJ_ID_EM70:
    case OBJ_ID_EM71:
    case OBJ_ID_EM72:
    case OBJ_ID_EM73:
    case OBJ_ID_EM74:
    case OBJ_ID_EM75:
    case OBJ_ID_EM76:
        field_0x17bb = 0;
        break;
    case OBJ_ID_EM1F:
        if (!(m_Flag2 & 0x100000)) {
            field_0x17bb = 1;
        } else {
            field_0x17bb = 0;
        }
        break;
    }
    field_0x17bc = 0;
    switch (field_0x564) {
    case OBJ_ID_EM00:
    case OBJ_ID_EM01:
    case OBJ_ID_EM02:
    case OBJ_ID_EM03:
    case OBJ_ID_EM16:
    case OBJ_ID_EM3B:
    case OBJ_ID_EM40:
    case OBJ_ID_EM42:
        field_0x17bc = 1;
        break;
    case OBJ_ID_EM04:
    case OBJ_ID_EM13:
    case OBJ_ID_EM17:
    case OBJ_ID_EM25:
    case OBJ_ID_EM27:
    case OBJ_ID_EM28:
    case OBJ_ID_EM29:
    case OBJ_ID_EM2A:
    case OBJ_ID_EM2B:
    case OBJ_ID_EM3A:
    case OBJ_ID_EM4A:
    case OBJ_ID_EM4B:
    case OBJ_ID_EM4D:
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
    case OBJ_ID_EM5B:
    case OBJ_ID_EM60:
        field_0x17bc = 2;
        break;
    }
    if (field_0x564 == OBJ_ID_EM18 && Sys.m_RoomNo == 1) {
        field_0x17b9 = 0;
        field_0x17b8 = 0;
        field_0x17ba = 0;
        field_0x17bb = 0;
        field_0x17bc = 0;
    }
    switch (field_0x564) {
    case OBJ_ID_EM08:
    case OBJ_ID_EM0B:
    case OBJ_ID_EM0E:
    case OBJ_ID_EM11:
    case OBJ_ID_EM13:
    case OBJ_ID_EM14:
    case OBJ_ID_EM15:
    case OBJ_ID_EM17:
    case OBJ_ID_EM1C:
    case OBJ_ID_EM50:
    case OBJ_ID_EM51:
    case OBJ_ID_EM52:
    case OBJ_ID_EM56:
    case OBJ_ID_EM60:
    case OBJ_ID_EM64:
    case OBJ_ID_EM65:
    case OBJ_ID_EM70:
    case OBJ_ID_EM71:
    case OBJ_ID_EM72:
    case OBJ_ID_EM73:
    case OBJ_ID_EM74:
    case OBJ_ID_EM75:
    case OBJ_ID_EM78:
    case OBJ_ID_EM79:
    case OBJ_ID_EM7E:
        setNoLost();
        break;
    }
    int room = Sys.m_RoomNo;
    if (room < 0x806) {
        if (room >= 0x803) {
            setNoLost();
        }
    }
    isRate = 0;
    field_0x76c = 1.0f;
    switch (field_0x564) {
    case OBJ_ID_EM00:
    default:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM02:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM03:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM0A:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM0F:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM27:
        field_0x76c = 1.5f;
        isRate = 1;
        break;
    case OBJ_ID_EM29:
        field_0x76c = 1.5f;
        isRate = 1;
        break;
    case OBJ_ID_EM14:
        field_0x76c = 2.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM15:
        field_0x76c = 2.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM01:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM05:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM06:
        field_0x76c = 1.5f;
        isRate = 1;
        break;
    case OBJ_ID_EM1A:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM0C:
        field_0x76c = 1.5f;
        isRate = 1;
        break;
    case OBJ_ID_EM28:
        field_0x76c = 1.5f;
        isRate = 1;
        break;
    case OBJ_ID_EM08:
        field_0x76c = 2.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM0B:
        field_0x76c = 2.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM1C:
        field_0x76c = 2.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM1E:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM45:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM2B:
        field_0x76c = 1.5f;
        isRate = 1;
        break;
    case OBJ_ID_EM2C:
        field_0x76c = 1.5f;
        isRate = 1;
        break;
    case OBJ_ID_EM2F:
        field_0x76c = 1.5f;
        isRate = 1;
        break;
    case OBJ_ID_EM07:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM0D:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM1D:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM40:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM49:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM2E:
        field_0x76c = 1.5f;
        isRate = 1;
        break;
    case OBJ_ID_EM4A:
        field_0x76c = 1.5f;
        isRate = 1;
        break;
    case OBJ_ID_EM41:
        field_0x76c = 2.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM16:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM1B:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM42:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM4C:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM48:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM46:
        field_0x76c = 1.5f;
        isRate = 1;
        break;
    case OBJ_ID_EM2A:
        field_0x76c = 1.5f;
        isRate = 1;
        break;
    case OBJ_ID_EM2D:
        field_0x76c = 1.5f;
        isRate = 1;
        break;
    case OBJ_ID_EM43:
        field_0x76c = 1.5f;
        isRate = 1;
        break;
    case OBJ_ID_EM4B:
        field_0x76c = 1.5f;
        isRate = 1;
        break;
    case OBJ_ID_EM10:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM25:
        field_0x76c = 1.65f;
        isRate = 1;
        break;
    case OBJ_ID_EM4D:
        field_0x76c = 1.5f;
        isRate = 1;
        break;
    case OBJ_ID_EM24:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM26:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM3A:
        field_0x76c = 1.5f;
        isRate = 1;
        break;
    case OBJ_ID_EM04:
        field_0x76c = 2.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM44:
        field_0x76c = 4.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM47:
        field_0x76c = 2.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM4F:
        field_0x76c = 4.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM0E:
        field_0x76c = 2.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM13:
        field_0x76c = 3.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM17:
        field_0x76c = 2.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM20:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM21:
        field_0x76c = 1.25f;
        isRate = 1;
        break;
    case OBJ_ID_EM22:
        field_0x76c = 1.5f;
        isRate = 1;
        break;
    case OBJ_ID_EM23:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM70:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM71:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM72:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM73:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM74:
        field_0x76c = 1.0f;
        isRate = 1;
        break;
    case OBJ_ID_EM11:
        field_0x76c = 1.0f;
        break;
    case OBJ_ID_EM09:
        field_0x76c = 1.5f;
        break;
    case OBJ_ID_EM50:
        field_0x76c = 1.0f;
        break;
    case OBJ_ID_EM51:
        field_0x76c = 1.0f;
        break;
    case OBJ_ID_EM52:
        field_0x76c = 2.5f;
        isRate = 1;
        break;
    case OBJ_ID_EM56:
        field_0x76c = 0.8f;
        break;
    case OBJ_ID_EM60:
        field_0x76c = 1.0f;
        break;
    case OBJ_ID_EM64:
        field_0x76c = 1.0f;
        break;
    case OBJ_ID_EM65:
        field_0x76c = 1.0f;
        break;
    case OBJ_ID_EM6A:
        field_0x76c = 1.0f;
        break;
    case OBJ_ID_EM75:
        field_0x76c = 1.2f;
        break;
    case OBJ_ID_EM76:
        field_0x76c = 1.8f;
        break;
    case OBJ_ID_EM79:
        field_0x76c = 4.0f;
        break;
    case OBJ_ID_EM18:
        field_0x76c = 6.0f;
        break;
    case OBJ_ID_EM3B:
        field_0x76c = 0.0f;
        break;
    case OBJ_ID_EM1F:
    case OBJ_ID_EM5A:
    case OBJ_ID_EM5B:
    case OBJ_ID_EM78:
    case OBJ_ID_EM7E:
        field_0x76c = 2.0f;
        break;
    }
    if (isRate) {
        switch (field_0x186b) {
        case 1:
        default:
            break;
        case 2:
            field_0x76c *= 1.2f;
            break;
        case 3:
            field_0x76c *= 1.4f;
            break;
        case 4:
            field_0x76c *= 1.6f;
            break;
        case 5:
            field_0x76c *= 1.9f;
            break;
        case 6:
            field_0x76c *= 2.1f;
            break;
        case 7:
            field_0x76c *= 2.3f;
            break;
        case 8:
            field_0x76c *= 2.5f;
            break;
        }
    }
    if (field_0x564 == OBJ_ID_EM56 && field_0x186b == 8) {
        field_0x76c = 1.5f;
    }
    if (Sys.m_RoomNo == 0x801) {
        field_0x76c = 1.0f;
    }
    if (field_0x564 == OBJ_ID_EM1F && (m_Flag2 & 0x100000)) {
        field_0x76c = 1.0f;
    }
    if (Sys.m_Stage == 0) {
        switch (field_0x564) {
        case OBJ_ID_EM50:
            field_0x76c = 2.3f;
            break;
        case OBJ_ID_EM51:
            field_0x76c = 2.3f;
            break;
        case OBJ_ID_EM52:
            field_0x76c = 5.7f;
            break;
        case OBJ_ID_EM60:
            field_0x76c = 1.2f;
            break;
        case OBJ_ID_EM64:
            field_0x76c = 1.1f;
            break;
        case OBJ_ID_EM65:
            field_0x76c = 1.0f;
            break;
        }
        if ((bitCkTop(Sys.m_Flag58c, 144) || bitCkTop(Sys.m_Flag58c, 145)) && Sys.m_RoomNo == 0x45 && field_0x564 == OBJ_ID_EM50) {
            field_0x76c = 1.0f;
        }
    }
    switch (field_0x564) {
    case OBJ_ID_EM08:
    case OBJ_ID_EM0B:
    case OBJ_ID_EM0E:
    case OBJ_ID_EM11:
    case OBJ_ID_EM13:
    case OBJ_ID_EM14:
    case OBJ_ID_EM15:
    case OBJ_ID_EM17:
    case OBJ_ID_EM3B:
    case OBJ_ID_EM44:
    case OBJ_ID_EM4F:
    case OBJ_ID_EM70:
    case OBJ_ID_EM71:
    case OBJ_ID_EM72:
    case OBJ_ID_EM73:
    case OBJ_ID_EM74:
    case OBJ_ID_EM75:
    case OBJ_ID_EM76:
    case OBJ_ID_EM78:
    case OBJ_ID_EM79:
        Cockpit->m_MiddleBoss.setObj(this);
        m_HpBarOff = 1;
        break;
    case OBJ_ID_EM1C:
        if (Sys.m_Stage != 8) {
            Cockpit->m_MiddleBoss.setObj(this);
            m_HpBarOff = 1;
        }
        break;
    case OBJ_ID_EM1F:
        if (!(m_Flag2 & 0x100000)) {
            Cockpit->m_MiddleBoss.setObj(this);
        }
        m_HpBarOff = 1;
        break;
    case OBJ_ID_EM50:
        if (Sys.m_RoomNo != 0x504) {
            Cockpit->m_BossBar.m_pEm = this;
            m_IsBoss = 1;
        }
        break;
    case OBJ_ID_EM51:
    case OBJ_ID_EM52:
    case OBJ_ID_EM56:
    case OBJ_ID_EM60:
    case OBJ_ID_EM64:
    case OBJ_ID_EM65:
    case OBJ_ID_EM7E:
        Cockpit->m_BossBar.m_pEm = this;
        m_IsBoss = 1;
        break;
    case OBJ_ID_EM6A:
        Cockpit->m_LastBossBar.setEm(this);
        m_IsBoss = 1;
        break;
    }
    m_pDamageTake = g_DmgManage.CreateDamageTake(this, DMG_KIND_1);
    if (m_pDamageTake) {
        m_DamageTakeColl[4] = -1;
        switch (field_0x564) {
        default:
            m_DamageTakeColl[0] = m_pDamageTake->AddDamageCollSphere(getParts(1)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), m_Scale.z * 0.4f);
            m_DamageTakeColl[1] = m_pDamageTake->AddDamageCollSphere(getParts(3)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), m_Scale.z * 0.3f);
            m_DamageTakeColl[2] = m_pDamageTake->AddDamageCollSphere(getParts(19)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), m_Scale.z * 0.3f);
            m_DamageTakeColl[3] = m_pDamageTake->AddDamageCollSphere(getParts(23)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), m_Scale.z * 0.3f);
            break;
        case OBJ_ID_EM23:
            m_DamageTakeColl[0] = m_pDamageTake->AddDamageCollSphere(getParts(1)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), m_Scale.z * 0.3f);
            m_DamageTakeColl[1] = m_pDamageTake->AddDamageCollSphere(getParts(2)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), m_Scale.z * 0.3f);
            m_DamageTakeColl[2] = m_pDamageTake->AddDamageCollSphere(getParts(3)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), m_Scale.z * 0.3f);
            m_DamageTakeColl[3] = m_pDamageTake->AddDamageCollSphere(getParts(34)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), m_Scale.z * 0.3f);
            m_DamageTakeColl[4] = m_pDamageTake->AddDamageCollSphere(getParts(4)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), m_Scale.z * 0.5f);
            break;
        case OBJ_ID_EM60:
            m_DamageTakeColl[0] = m_pDamageTake->AddDamageCollSphere(getParts(1)->m_Mtx, cVec(0.0f, 0.0f, 0.2f), m_Scale.z * 0.6f);
            m_DamageTakeColl[1] = m_pDamageTake->AddDamageCollSphere(getParts(2)->m_Mtx, cVec(0.0f, 0.0f, 0.2f), m_Scale.z * 0.6f);
            m_DamageTakeColl[2] = m_pDamageTake->AddDamageCollSphere(getParts(19)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), m_Scale.z * 0.3f);
            m_DamageTakeColl[3] = m_pDamageTake->AddDamageCollSphere(getParts(23)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), m_Scale.z * 0.3f);
            break;
        case OBJ_ID_EM64:
            m_DamageTakeColl[0] = m_pDamageTake->AddDamageCollSphere(getParts(37)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), m_Scale.z * 0.5f);
            m_DamageTakeColl[1] = m_pDamageTake->AddDamageCollSphere(getParts(10)->m_Mtx, cVec(0.0f, 0.0f, 0.4f), m_Scale.z * 0.8f);
            m_DamageTakeColl[2] = m_pDamageTake->AddDamageCollSphere(getParts(21)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), m_Scale.z * 0.5f);
            m_DamageTakeColl[3] = m_pDamageTake->AddDamageCollSphere(getParts(31)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), m_Scale.z * 0.5f);
            m_DamageTakeColl[4] = m_pDamageTake->AddDamageCollSphere(getParts(2)->m_Mtx, cVec(0.0f, -0.5f, 0.0f), m_Scale.z * 1.0f);
            break;
        case OBJ_ID_EM65:
            m_DamageTakeColl[0] = m_pDamageTake->AddDamageCollSphere(getParts(2)->m_Mtx, cVec(0.0f, -0.3f, 0.0f), m_Scale.z * 0.7f);
            m_DamageTakeColl[1] = m_pDamageTake->AddDamageCollSphere(getParts(19)->m_Mtx, cVec(0.0f, -0.3f, 0.4f), m_Scale.z * 0.8f);
            m_DamageTakeColl[2] = m_pDamageTake->AddDamageCollSphere(getParts(32)->m_Mtx, cVec(0.0f, 0.0f, 0.0f), m_Scale.z * 0.7f);
            m_DamageTakeColl[3] = m_pDamageTake->AddDamageCollSphere(m_Mtx, cVec(0.0f, 0.5f, -2.0f), m_Scale.z * 0.8f);
            m_DamageTakeColl[4] = m_pDamageTake->AddDamageCollSphere(m_Mtx, cVec(0.0f, 0.5f, -3.0f), m_Scale.z * 0.6f);
            break;
        case OBJ_ID_EM6A:
            m_DamageTakeColl[0] = m_pDamageTake->AddDamageCollSphere(getParts(16)->m_Mtx, cVec(0.0f, 0.2f, -0.01f), m_Scale.z * 0.14f);
            m_DamageTakeColl[1] = m_pDamageTake->AddDamageCollSphere(getParts(16)->m_Mtx, cVec(0.0f, 0.2f, -0.12f), m_Scale.z * 0.14f);
            m_DamageTakeColl[2] = m_pDamageTake->AddDamageCollSphere(getParts(9)->m_Mtx, cVec(0.0f, 0.1f, 0.0f), m_Scale.z * 0.15f);
            m_DamageTakeColl[3] = m_pDamageTake->AddDamageCollSphere(getParts(14)->m_Mtx, cVec(0.0f, 0.1f, 0.0f), m_Scale.z * 0.15f);
            m_pDamageTake->m_Flag |= 1;
            break;
        }
    }
    field_0x670 = g_DmgManage.CreateDamageGive(DMG_KIND_1, this);
    field_0x674 = field_0x670->AddDamageCollSphere(m_Mtx, cVec(0.0f, 1.3f, 0.75f), 0.5f);
    field_0x670->SetDamageCollActive(false);
    field_0x678 = g_DmgManage.CreateDamageGive(DMG_KIND_1, this);
    field_0x67c = field_0x678->AddDamageCollCylinder(m_Mtx, cVec(0.0f, 1.3f, 0.75f), cVec(PI / 2.0f, 0.0f, 0.0f), 2.0f, 0.5f);
    field_0x678->SetDamageCollActive(false);
    field_0x680 = g_DmgManage.CreateDamageGive(DMG_KIND_1, this);
    field_0x684 = field_0x680->AddDamageCollSphere(m_Mtx, cVec(0.0f, 0.0f, 0.0f), 1.2f);
    field_0x680->SetDamageCollActive(false);
    field_0x688 = g_DmgManage.CreateDamageGive(DMG_KIND_1, this);
    field_0x68c = field_0x688->AddDamageCollBox(m_Mtx, cVec(0.0f, 1.3f, 0.0f), cVec(0.0f, 0.0f, 0.0f), cVec(1.0f, 0.5f, 1.0f));
    field_0x688->SetDamageCollActive(false);
    field_0x690 = g_DmgManage.CreateDamageGive(DMG_KIND_0, this);
    field_0x694 = field_0x690->AddDamageCollBox(m_Mtx, cVec(0.0f, 0.0f, 0.0f), cVec(0.0f, 0.0f, 0.0f), cVec(1.0f, 0.5f, 1.0f));
    field_0x690->SetDamageCollActive(false);
    field_0x1710 = 0.0f;
    field_0x170c = 0.02f;
    for (int i = 0; i < 2; i++) {
        field_0x754[i] = 0;
    }
    createFollowBall();
    m_DropItem = OBJ_ID_NONE;
    field_0x1728 = 0.0f;
    field_0x17a4 = 0;
    field_0x17a8 = 0;
    field_0x17be = 0;
    field_0x624 = 0;
    switch (field_0x564) {
    case OBJ_ID_EM04:
    case OBJ_ID_EM25:
    case OBJ_ID_EM27:
    case OBJ_ID_EM28:
    case OBJ_ID_EM29:
    case OBJ_ID_EM2A:
    case OBJ_ID_EM2B:
    case OBJ_ID_EM2C:
    case OBJ_ID_EM2D:
    case OBJ_ID_EM2E:
    case OBJ_ID_EM2F:
    case OBJ_ID_EM3A:
    case OBJ_ID_EM43:
    case OBJ_ID_EM44:
    case OBJ_ID_EM4A:
    case OBJ_ID_EM4B:
    case OBJ_ID_EM4D:
    case OBJ_ID_EM5A:
    case OBJ_ID_EM5B:
        if (irand() & 1) {
            m_DropItem = OBJ_ID_ITEM_GOLD_500;
        } else {
            m_DropItem = OBJ_ID_ITEM_NONE;
        }
        break;
    }
    if (field_0x564 == OBJ_ID_EM6A) {
        m_IdFlag &= ~0x40000000;
        World_light_work.Init_SatanLight(this);
    }
    field_0x1660 = *m_pPos;
    field_0x1670 = m_Rot.y;
    m_LockOff = 0;
    field_0x16c8 = 30.0f;
    field_0x1730 = 0.0f;
    field_0x172c = 450.0f;
    field_0x17c2 = 0;
    field_0x174c = 300.0f;
    field_0x1750 = 0.0f;
    field_0x1754 = 0.0f;
    m_SlopeSink = 0.0f;
    m_HitCount = irand() % 3;
    field_0x770 = 0.0f;
    field_0x1718 = 0.0f;
    field_0x17c0 = 0;
    field_0x1764 = 0.0f;
    field_0x1768 = 0.0f;
    field_0x16e0 = 0;
    if (field_0x564 == OBJ_ID_EM6A) {
        field_0x16e0 = 300;
        field_0x16e4 = 2700.0f;
    }
    return 1;
}
