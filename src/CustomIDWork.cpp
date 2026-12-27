#include "CustomIDWork.h"
#include "bit.h"
#include "capVu0.h"
#include "include_asm.h"

#define DEG_TO_RAD(deg) ((deg) * 0.017453292f)

CustomIDWork::CustomIDWork() {
    field_0x00 = 0;
    m_MoveFlag = 0;
    m_OffsetFlag = 0;
    m_ColorFlag = 0;
    m_ScaleFlag = 0;
    m_pWork = 0;
}

CustomIDWork::~CustomIDWork() {
}

void CustomIDWork::Initialize(cIDWork *pWork) {
    if (pWork) {
        m_pWork = pWork;
        m_BaseX = pWork->m_X;
        m_BaseY = pWork->m_Y;
        m_BaseColor.rgba = pWork->m_Color.rgba;
        m_Layer = pWork->m_Layer;
    }
}

void CustomIDWork::Main() {
    if (m_pWork == 0) {
        return;
    }
    if (bitTest(m_MoveFlag, MOVE_ON)) {
        m_MoveCount++;
        f32 rate = (f32)m_MoveCount / m_MoveFrames;
        if (bitTest(m_MoveFlag, MOVE_X)) {
            m_pWork->m_X = m_MoveFromX + (m_MoveToX - m_MoveFromX) * rate;
        }
        if (bitTest(m_MoveFlag, MOVE_Y)) {
            m_pWork->m_Y = m_MoveFromY + (m_MoveToY - m_MoveFromY) * rate;
        }
        if (m_MoveFrames <= m_MoveCount) {
            m_MoveFlag = 0;
        }
    }
    if (bitTest(m_OffsetFlag, OFFSET_ON)) {
        if (bitTest(m_OffsetFlag, OFFSET_X) || bitTest(m_OffsetFlag, OFFSET_Y)) {
            m_OffsetCount++;
            f32 rate = (f32)m_OffsetCount / m_OffsetFrames;
            if (bitTest(m_OffsetFlag, OFFSET_X)) {
                m_pWork->field_0x30 = m_OffsetFromX + (m_OffsetToX - m_OffsetFromX) * rate;
            }
            if (bitTest(m_OffsetFlag, OFFSET_Y)) {
                m_pWork->field_0x34 = m_OffsetFromY + (m_OffsetToY - m_OffsetFromY) * rate;
            }
            if (m_OffsetFrames <= m_OffsetCount) {
                m_OffsetFlag = 0;
            }
        } else if (bitTest(m_OffsetFlag, OFFSET_X_SIN) || bitTest(m_OffsetFlag, OFFSET_Y_SIN)) {
            m_OffsetCount += m_OffsetFrames;
            if (m_OffsetCount >= SIN_END) {
                m_OffsetCount -= SIN_END;
            }
            if (bitTest(m_OffsetFlag, OFFSET_X_SIN)) {
                m_pWork->field_0x30 = capVu0Sin(DEG_TO_RAD(m_OffsetCount)) * m_OffsetSwingX;
            }
            if (bitTest(m_OffsetFlag, OFFSET_Y_SIN)) {
                m_pWork->field_0x34 = capVu0Sin(DEG_TO_RAD(m_OffsetCount)) * m_OffsetSwingY;
            }
        }
    }
    if (bitTest(m_ColorFlag, ANIM_ON)) {
        if (bitTest(m_ColorFlag, ANIM_NORMAL)) {
            m_ColorCount++;
            f32 rate = (f32)m_ColorCount / m_ColorFrames;
            m_pWork->m_Color.c.r = (u8)(m_ColorFrom.r + (m_ColorTo.r - m_ColorFrom.r) * rate);
            m_pWork->m_Color.c.g = (u8)(m_ColorFrom.g + (m_ColorTo.g - m_ColorFrom.g) * rate);
            m_pWork->m_Color.c.b = (u8)(m_ColorFrom.b + (m_ColorTo.b - m_ColorFrom.b) * rate);
            m_pWork->m_Color.c.a = (u8)(m_ColorFrom.a + (m_ColorTo.a - m_ColorFrom.a) * rate);
            if (m_ColorFrames <= m_ColorCount) {
                m_ColorFlag = 0;
            }
        } else if (bitTest(m_ColorFlag, ANIM_SIN)) {
            m_ColorCount += m_ColorFrames;
            if (m_ColorCount >= SIN_END) {
                m_ColorCount -= SIN_END;
            }
            m_pWork->m_Color.c.r = (u8)(capVu0Sin(DEG_TO_RAD(m_ColorCount)) * (m_ColorTo.r - m_ColorFrom.r) + m_ColorFrom.r);
            m_pWork->m_Color.c.g = (u8)(capVu0Sin(DEG_TO_RAD(m_ColorCount)) * (m_ColorTo.g - m_ColorFrom.g) + m_ColorFrom.g);
            m_pWork->m_Color.c.b = (u8)(capVu0Sin(DEG_TO_RAD(m_ColorCount)) * (m_ColorTo.b - m_ColorFrom.b) + m_ColorFrom.b);
            m_pWork->m_Color.c.a = (u8)(capVu0Sin(DEG_TO_RAD(m_ColorCount)) * (m_ColorTo.a - m_ColorFrom.a) + m_ColorFrom.a);
        }
    }
    if (bitTest(m_ScaleFlag, ANIM_ON)) {
        if (bitTest(m_ScaleFlag, ANIM_NORMAL)) {
            m_ScaleCount++;
            f32 rate = (f32)m_ScaleCount / m_ScaleFrames;
            m_pWork->m_ScaleX = m_ScaleFromX + (m_ScaleToX - m_ScaleFromX) * rate;
            m_pWork->m_ScaleY = m_ScaleFromY + (m_ScaleToY - m_ScaleFromY) * rate;
            if (m_ScaleFrames <= m_ScaleCount) {
                m_ScaleFlag = 0;
            }
        } else if (bitTest(m_ScaleFlag, ANIM_SIN)) {
            m_ScaleCount += m_ScaleFrames;
            if (m_ScaleCount >= SIN_END) {
                m_ScaleCount -= SIN_END;
            }
            m_pWork->m_ScaleX = capVu0Sin(DEG_TO_RAD(m_ScaleCount)) * (m_ScaleToX - m_ScaleFromX) + m_ScaleFromX;
            m_pWork->m_ScaleY = capVu0Sin(DEG_TO_RAD(m_ScaleCount)) * (m_ScaleToY - m_ScaleFromY) + m_ScaleFromY;
        }
    }
}

void CustomIDWork::SetDisp(bool isDisp) {
    if (m_pWork) {
        m_pWork->setHideFamily(!isDisp);
    }
}

void CustomIDWork::SetNoDisp(bool isNoDisp) {
    if (m_pWork) {
        m_pWork->setHide(isNoDisp);
    }
}

void CustomIDWork::SetChildNoDisp(bool isNoDisp) {
    if (m_pWork) {
        if (isNoDisp) {
            bitOn(m_pWork->m_Flag, cIDWork::NO_3);
        } else {
            bitOff(m_pWork->m_Flag, cIDWork::NO_3);
        }
    }
}

void CustomIDWork::SetNumber(int number) {
    if (m_pWork) {
        m_pWork->m_Number = number;
    }
}

void CustomIDWork::SetMessNo(int no) {
    if (m_pWork) {
        m_pWork->m_MessageNo = no;
    }
}

void CustomIDWork::SetW(int w) {
    if (m_pWork) {
        m_pWork->m_W = w;
    }
}

void CustomIDWork::SetH(int h) {
    if (m_pWork) {
        m_pWork->m_H = h;
    }
}

void CustomIDWork::GetH(f32 *pH) {
    if (m_pWork && pH) {
        *pH = m_pWork->m_H;
    }
}

void CustomIDWork::SetUV(f32 u0, f32 v0, f32 u1, f32 v1) {
    if (m_pWork) {
        m_pWork->m_U0 = u0;
        m_pWork->m_V0 = v0;
        m_pWork->m_U1 = u1;
        m_pWork->m_V1 = v1;
    }
}

void CustomIDWork::SetLocalPosX(int x) {
    if (m_pWork) {
        m_MoveFlag = 0;
        m_pWork->m_X = x;
    }
}

void CustomIDWork::SetLocalPosY(int y) {
    if (m_pWork) {
        m_MoveFlag = 0;
        m_pWork->m_Y = y;
    }
}

void CustomIDWork::SetLocalPosXY(int x, int y) {
    if (m_pWork) {
        m_MoveFlag = 0;
        m_pWork->m_X = x;
        m_pWork->m_Y = y;
    }
}

void CustomIDWork::SetOffsetPosX(int x) {
    if (m_pWork) {
        m_OffsetFlag = 0;
        m_pWork->field_0x30 = x;
    }
}

void CustomIDWork::SetOffsetPosY(int y) {
    if (m_pWork) {
        m_OffsetFlag = 0;
        m_pWork->field_0x34 = y;
    }
}

void CustomIDWork::SetOffsetPosXY(int x, int y) {
    if (m_pWork) {
        m_OffsetFlag = 0;
        m_pWork->field_0x30 = x;
        m_pWork->field_0x34 = y;
    }
}

void CustomIDWork::SetMoveOffsetPosX(int from, int to, u16 frames) {
    if (m_pWork) {
        m_OffsetFlag = 1 << OFFSET_ON | 1 << OFFSET_X;
        m_OffsetFromX = from;
        m_OffsetToX = to;
        m_OffsetFrames = frames;
        m_OffsetCount = 0;
    }
}

void CustomIDWork::SetMoveOffsetPosXSin(int to, u16 frames) {
    if (m_pWork) {
        m_OffsetFlag = 1 << OFFSET_ON | 1 << OFFSET_X_SIN;
        m_OffsetSwingX = to;
        m_OffsetFrames = frames;
        m_OffsetCount = 0;
    }
}

void CustomIDWork::SetMoveOffsetPosY(int from, int to, u16 frames) {
    if (m_pWork) {
        m_OffsetFlag = 1 << OFFSET_ON | 1 << OFFSET_Y;
        m_OffsetFromY = from;
        m_OffsetToY = to;
        m_OffsetFrames = frames;
        m_OffsetCount = 0;
    }
}

void CustomIDWork::SetMoveOffsetPosYSin(int to, u16 frames) {
    if (m_pWork) {
        m_OffsetFlag = 1 << OFFSET_ON | 1 << OFFSET_Y_SIN;
        m_OffsetSwingY = to;
        m_OffsetFrames = frames;
        m_OffsetCount = 0;
    }
}

void CustomIDWork::ResetMoveOffsetPos() {
    if (m_pWork) {
        m_OffsetFlag = 0;
        m_pWork->field_0x30 = 0.0f;
        m_pWork->field_0x34 = 0.0f;
    }
}

void CustomIDWork::SetColorAnimNormal(COL to, u16 frames) {
    if (m_pWork) {
        m_ColorFlag = 1 << ANIM_ON | 1 << ANIM_NORMAL;
        m_ColorFrom.rgba = m_pWork->m_Color.rgba;
        m_ColorTo = to;
        m_ColorFrames = frames;
        if (m_ColorFrames == 0) {
            m_ColorFrames = 1;
        }
        m_ColorCount = 0;
    }
}

void CustomIDWork::SetColorAnimNormal(COL from, COL to, u16 frames) {
    if (m_pWork) {
        m_ColorFlag = 1 << ANIM_ON | 1 << ANIM_NORMAL;
        m_ColorFrom = from;
        m_ColorTo = to;
        m_ColorFrames = frames;
        if (m_ColorFrames == 0) {
            m_ColorFrames = 1;
        }
        m_ColorCount = 0;
    }
}

void CustomIDWork::SetColorAnimSin(COL from, COL to, u16 frames) {
    if (m_pWork) {
        m_ColorFlag = 1 << ANIM_ON | 1 << ANIM_SIN;
        m_ColorFrom = from;
        m_ColorTo = to;
        m_ColorFrames = frames;
        if (m_ColorFrames == 0) {
            m_ColorFrames = 1;
        }
        m_ColorCount = 0;
    }
}

void CustomIDWork::ResetColorAnim() {
    if (m_pWork) {
        m_ColorFlag = 0;
        m_pWork->m_Color.rgba = m_BaseColor.rgba;
    }
}

void CustomIDWork::SetScaleAnimNormal(f32 from, f32 to, u16 frames) {
    if (m_pWork) {
        m_ScaleFlag = 1 << ANIM_ON | 1 << ANIM_NORMAL;
        m_ScaleFromX = from;
        m_ScaleToX = to;
        m_ScaleFromY = from;
        m_ScaleToY = to;
        m_ScaleFrames = frames;
        if (m_ScaleFrames == 0) {
            m_ScaleFrames = 1;
        }
        m_ScaleCount = 0;
    }
}

void CustomIDWork::SetScaleXAnimNormal(f32 from, f32 to, u16 frames) {
    if (m_pWork) {
        m_ScaleFlag = 1 << ANIM_ON | 1 << ANIM_NORMAL;
        m_ScaleFromX = from;
        m_ScaleToX = to;
        m_ScaleFromY = m_pWork->m_ScaleY;
        m_ScaleToY = m_pWork->m_ScaleY;
        m_ScaleFrames = frames;
        if (m_ScaleFrames == 0) {
            m_ScaleFrames = 1;
        }
        m_ScaleCount = 0;
    }
}

void CustomIDWork::SetScaleAnimSin(f32 from, f32 to, u16 frames) {
    if (m_pWork) {
        m_ScaleFlag = 1 << ANIM_ON | 1 << ANIM_SIN;
        m_ScaleFromX = from;
        m_ScaleToX = to;
        m_ScaleFromY = from;
        m_ScaleToY = to;
        m_ScaleFrames = frames;
        if (m_ScaleFrames == 0) {
            m_ScaleFrames = 1;
        }
        m_ScaleCount = 0;
    }
}

void CustomIDWork::ResetScaleAnim() {
    if (m_pWork) {
        m_ScaleFlag = 0;
        m_pWork->m_ScaleX = m_BaseScale;
        m_pWork->m_ScaleY = m_BaseScale;
    }
}

INCLUDE_ASM(LightData_Load__FP21LIGHT_1ROOM_SAVE_DATA);

INCLUDE_ASM(func_002D6D80);

INCLUDE_ASM(roomInit__11cWorldLight);

INCLUDE_ASM(roomExit__11cWorldLight);

INCLUDE_ASM(func_002D74B8);

INCLUDE_ASM(Move__11cWorldLight);

INCLUDE_ASM(func_002D7E50);

INCLUDE_ASM(func_002D8008);

INCLUDE_ASM(func_002D8070);

INCLUDE_ASM(func_002D81A0);

INCLUDE_ASM(func_002D82A0);

INCLUDE_ASM(Light_curent_set__11cWorldLightUi);

INCLUDE_ASM(Light_curent_set2__11cWorldLightUi);

INCLUDE_ASM(func_002D8A10);

INCLUDE_ASM(func_002D8C60);

INCLUDE_ASM(Gaibu_set_off__11cWorldLight);

INCLUDE_ASM(func_002D8E18);

INCLUDE_ASM(func_002D8EB0);

INCLUDE_ASM(func_002D8FF8);

INCLUDE_ASM(func_002D9000);

INCLUDE_ASM(func_002D9018);

INCLUDE_ASM(Get_LightData2__11cWorldLightUsUi);

INCLUDE_ASM(Set_LightData__11cWorldLightP14LIGHT_DATA_TBL);

INCLUDE_ASM(Del_LightData__11cWorldLightUsUi);

INCLUDE_ASM(func_002D9360);

INCLUDE_ASM(getFreeDelCode__11cWorldLight);

INCLUDE_ASM(func_002D9458);

INCLUDE_ASM(setSubScrLight__11cWorldLight);

INCLUDE_ASM(resetSubScrLight__11cWorldLight);

INCLUDE_ASM(Init_SatanLight__11cWorldLightP4cObj);

INCLUDE_ASM(func_002D9B70);

INCLUDE_ASM(func_002D9BA0);
