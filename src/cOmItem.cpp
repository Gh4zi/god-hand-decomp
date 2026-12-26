#include <new>
#include "include_asm.h"
#include "cOmItem.h"
#include "bit.h"
#include "capVu0.h"
#include "cCockpit.h"
#include "cCollisionScroll.h"
#include "cCoreSave.h"
#include "cDamageUnit.h"
#include "cParts.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "mtx.h"
#include "turn.h"

static void (cOmItem::*R0_func[])() = {
    &cOmItem::R0_wait,
    &cOmItem::R0_die
};

cOmItem::cOmItem() {
    m_pClassName = "cOmItem";
    m_ItemNo = 0;
    m_ItemFlag.m_Flag = 0;
    m_BlockObj = 0;
    m_pDamageGive = 0;
}

cOmItem::~cOmItem() {
    if (m_pDamageGive) {
        g_DmgManage.ReleaseDamageGive(m_pDamageGive);
        m_pDamageGive = 0;
    }
}

int cOmItem::Initialize() {
    cOmBase::Initialize();
    m_Gravity = 0.02f;
    m_Speed.x = 0.0f;
    m_Speed.y = m_Gravity * 10.0f;
    m_Speed.z = 0.0f;
    m_pParent = 0;
    m_ParentPartsNo = 0;
    m_IsTaken = 0;
    m_ActType = 0x31;
    m_IsPickUp = 0;
    field_0x675 = 0;
    switch (m_Id) {
    case OBJ_ID_OMBC:
        m_Scale.x = m_Scale.y = m_Scale.z = 4.0f;
        break;
    case OBJ_ID_ITEM_GOLD_1000:
    case OBJ_ID_ITEM_GOLD_500:
    case OBJ_ID_ITEM_GOLD_200:
    case OBJ_ID_ITEM_GOLD_3D6:
    case OBJ_ID_ITEM_GOLD_1000_3D7:
    case OBJ_ID_ITEM_GOLD_2000:
        m_Scale.x = m_Scale.y = m_Scale.z = 2.0f;
        break;
    case OBJ_ID_ITEM_3DA:
    case OBJ_ID_ITEM_3DB:
    case OBJ_ID_ITEM_3DC:
    case 0x3DD:
        m_Scale.x = m_Scale.y = m_Scale.z = 1.5f;
        m_ActType = 0;
        bitOn(m_OmFlag, OM_FLAG_CALC_ALWAYS);
        break;
    case 0x3ED:
        m_pDamageGive = g_DmgManage.CreateDamageGive(DMG_KIND_3, this);
        if (m_pDamageGive) {
            m_pDamageGive->AddDamageCollSphere(m_Mtx, cVec(0.0f, 0.0f, 0.0f), 2.5f);
            m_pDamageGive->field_0x46 = DAMAGE_NO_BOMB2;
            m_pDamageGive->m_Damage = 80;
            m_pDamageGive->SetDamageCollActive(false);
        }
        break;
    }
    switch (m_Id) {
    case OBJ_ID_OMBC:
    case OBJ_ID_ITEM_KEY:
    case OBJ_ID_ITEM_KEY_CARD:
        field_0x531 = 1;
        break;
    }
    setGetRangeLong(false);
    setScrCheck(true);
    bitOff(m_OmFlag, OM_FLAG_NO_SUSPEND);
    if (!bitTest(m_OmStat, OM_STAT_FIX_POS) && m_ItemNo == 0) {
        m_ItemNo = CoreSave.addSaveItem((eObjId)m_Id, getPos(), getRot(), m_DropItem, m_ItemFlag);
    }
    m_DropItemOld = m_DropItem;
    m_ItemFlagOld.m_Flag = m_ItemFlag.m_Flag;
    return 1;
}

void cOmItem::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        if (!field_0x675) {
            fadeNearCamera(0);
        }
        updateSave();
        moveEnd();
    }
}

void cOmItem::updateSave() {
    if (bitTest(m_OmStat, OM_STAT_FIX_POS) != 1) {
        if (m_DropItem != m_DropItemOld || m_ItemFlag.m_Flag != m_ItemFlagOld.m_Flag || m_PosOld != *m_pPos) {
            CoreSave.updateSaveItem(m_ItemNo, getPos(), getRot(), m_DropItem, m_ItemFlag);
        } else if (bitTest(m_ItemFlag.m_Flag, ITEM_FIX_POS) == 1 && m_RotOld != m_Rot) {
            CoreSave.updateSaveItem(m_ItemNo, getPos(), getRot(), m_DropItem, m_ItemFlag);
        }
        m_DropItemOld = m_DropItem;
        m_ItemFlagOld.m_Flag = m_ItemFlag.m_Flag;
    }
}

INCLUDE_ASM(R0_wait__7cOmItem);

void cOmItem::pickUp(cOmItem *pItem) {
    pItem->m_IsPickUp = 1;
}

INCLUDE_ASM(isInReach__7cOmItem);

void cOmItem::R0_die() {
    dieCommon();
}

void cOmItem::setParent(cObj *pParent, int partsNo, const cVec &pos, const cVec &rot) {
    m_pParent = pParent;
    m_ParentPartsNo = partsNo;
    m_ParentPos = pos;
    m_ParentRot = rot;
    m_Rno2 = 2;
    moveParent();
    calcParts();
}

void cOmItem::setTaken() {
    m_Rno2 = 6;
}

void cOmItem::setDrop() {
    m_pParent = 0;
    m_Rno2 = 2;
}

int cOmItem::isLying() {
    if (m_Rno0 != 0) {
        return 0;
    }
    switch (m_Rno2) {
    default:
        return 0;
    case 2:
    case 3:
    case 6:
    case 7:
        return 1;
    }
}

void cOmItem::clearParent() {
    m_pParent = 0;
}

void cOmItem::moveParent() {
    if (m_pParent) {
        cParts *pParts = m_pParent->getParts(m_ParentPartsNo);
        *m_pPos = m_ParentPos;
        *m_pPos *= pParts->m_Mtx;
    }
}

void cOmItem::addGold(int gold) {
    if (gold > 0) {
        if (CoreSave.getClearNum()) {
            gold *= 2;
        }
        CoreSave.addGold(gold, false);
        getCockpit()->m_GetPoint.setData(*m_pPos, gold, m_OtNo);
    }
}

bool cOmItem::isTaken() {
    return m_IsTaken != 0;
}

int cOmItem::isKeyItem() {
    switch (m_Id) {
    case OBJ_ID_OMBC:
    case OBJ_ID_ITEM_KEY:
    case OBJ_ID_ITEM_KEY_CARD:
        return 1;
    }
    return 0;
}

void cOmItem::setPickedUp() {
    m_Rno0 = 0;
    m_Rno1 = 0;
    m_Rno2 = 4;
    m_IsTaken = 1;
    m_pParent = 0;
    if (!bitTest(m_OmStat, OM_STAT_FIX_POS)) {
        CoreSave.deleteSaveItem(m_ItemNo);
    } else {
        g_RoomSave.setOmBreak(m_SaveName);
    }
}

INCLUDE_ASM(setBlockObj__7cOmItemPCc);

void cOmItem::setGetRangeLong(bool on) {
    if (on == true) {
        m_ItemFlag.m_Flag |= 1 << ITEM_RANGE_LONG;
    } else {
        m_ItemFlag.m_Flag &= ~(1 << ITEM_RANGE_LONG);
    }
}

void cOmItem::setScrCheck(bool on) {
    if (on == true) {
        m_ItemFlag.m_Flag |= 1 << ITEM_SCR_CHECK;
    } else {
        m_ItemFlag.m_Flag &= ~(1 << ITEM_SCR_CHECK);
    }
}

void cOmItem::setFixPos(const cVec &pos) {
    setPos(pos);
    m_ItemFlag.m_Flag |= 1 << ITEM_FIX_POS;
}

void cOmItem::setPos(const cVec &pos) {
    *m_pPos = pos;
    updateSave();
    m_PosOld = pos;
    bitOn(m_OmFlag, OM_FLAG_MOVED);
}

int cOmItem::isNear() {
    cPlBase *pl = Getplayer();
    f32 distance = capVu0MagnitudeSqXZ(*pl->m_pPos, *m_pPos);
    if (distance < 0.5f) {
        return 1;
    }
    if (distance > 2.0f) {
        return 0;
    }
    f32 ang = Turn_dest(*pl->m_pPos, pl->m_Rot.y, *m_pPos, PI);
    ang = absF(ang);
    if (ang < PI / 6.0f) {
        return 1;
    }
    return 0;
}
