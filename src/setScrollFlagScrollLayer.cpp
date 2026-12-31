/* What the rooms and the characters share: turning to a place, tests of a place against simple shapes, the layers of the scenery,
   and the things that the player can do with the action button. */
#include "setScrollFlagScrollLayer.h"
#include "include_asm.h"
#include "bit.h"
#include "cActionButton.h"
#include "cCollisionScroll.h"
#include "cCollisionSolidManage.h"
#include "cEm00.h"
#include "cEmManage.h"
#include "cObjBaseArray.h"
#include "cOmItem.h"
#include "cOmWeapon.h"
#include "cSceAtManager.h"
#include "cScrArray.h"
#include "cSubScr.h"
#include "fpu.h"
#include "motion.h"
#include "mtx.h"
#include "objFind.h"
#include "objScroll.h"
#include "pl00.h"
#include "math.h"
#include "string.h"
#include "Sys.h"
#include "turn.h"

extern "C" f32 atanf(f32 x);

#define ABS(x) ((x) > 0.0f ? (x) : -(x))
/* GUESS: the names of the inline functions of this file */
static inline bool isFrom(int id, int min) { return id >= min; }
static inline bool isIdIn(int id, int min, int max) { return isFrom(id, min) && id < max; }

static inline f32 absV(const f32 &x) {
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

static inline f32 absAng(const f32 &x) { return x > 0.0f ? x : -x; }

/* an angle, at most max to each side */
static inline f32 limitTurn(f32 ang, f32 max) {
    f32 sign = -1.0f;
    if (ang > 0.0f) {
        sign = 1.0f;
    }
    if (!(max < ABS(ang))) {
        f32 a = ang;
        a = absAng(a);
        max = a;
    }
    return max * sign;
}

/* the angle of a direction */
static inline f32 getAng(f32 x, f32 z) {
    f32 ang;
    if (z != 0.0f) {
        ang = atanf(x / z);
        if (z < 0.0f) {
            ang -= PI;
        }
    } else {
        ang = x > 0.0f ? PI / 2.0f : -PI / 2.0f;
    }
    return ang;
}

/* between -PI and PI */
#define NORMALIZE_ANG(ang) \
    if (ang > PI) { \
        ang -= PI * 2.0f; \
    } \
    if (ang < -PI) { \
        ang += PI * 2.0f; \
    }

INCLUDE_ASM(Turn_dest__FPCffT0f);

f32 Turn_dest_dir(f32 ang, f32 dest, f32 max) {
    f32 diff = dest - ang;
    NORMALIZE_ANG(diff);
    return limitTurn(diff, max);
}

INCLUDE_ASM(Dest_ck__FPCffT0f);

INCLUDE_ASM(Turn_dest_Y__FPCfffT0ffPfT6);

f32 getTurnAng(const f32 *pos, f32 ang, const f32 *dest) {
    f32 x = dest[0] - pos[0];
    f32 z = dest[2] - pos[2];
    f32 diff = getAng(x, z) - ang;
    NORMALIZE_ANG(diff);
    return diff;
}

void Ang_mult_late(f32 ang, f32 dest, f32 rate) {
    dest = Adjust_theta(dest);
    ang = Adjust_theta(ang);
    Adjust_theta(dest + Adjust_theta(ang - dest) * rate);
}

f32 Diff_theta(f32 ang1, f32 ang2) {
    f32 diff = ang1 - ang2;
    if (diff > PI) {
        return diff - PI * 2.0f;
    }
    if (diff < -PI) {
        return diff + PI * 2.0f;
    }
    return diff;
}

void Add_nullspeed(cObjBase *obj) {
    sceVu0ApplyMatrix(*obj->m_pPos, obj->m_Mtx, obj->field_0x330);
}

void Add_nullspeedDir(cObjBase *obj, f32 angY) {
    cMatrix mtx;
    cVec rot;
    rot.y = angY;
    rot.x = 0.0f;
    rot.z = 0.0f;
    MtxInitCoord(mtx, *obj->m_pPos, rot, obj->m_Scale, obj->m_RotOrder);
    sceVu0ApplyMatrix(*obj->m_pPos, mtx, obj->field_0x330);
}

bool hitCkCylinder(const cVec *from, const cVec *to, const cVec *pos, f32 radius, f32 posRadius, f32 *pDist, cVec *pHit) {
    cVec v = *to - *from;
    f32 xz = fpuSqrt(v.x * v.x + v.z * v.z);
    f32 length = fpuSqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    cMatrix mtx;
    mtx.setUnit();
    sceVu0RotMatrixX(mtx, mtx, -capVu0Atan2(v.y, xz));
    sceVu0RotMatrixY(mtx, mtx, capVu0Atan2(v.x, v.z));
    sceVu0CopyVector(mtx.row(3), *from);
    cMatrix inv;
    sceVu0InversMatrix(inv, mtx);
    cVec p = inv * *pos;
    if (p.z > 0.0f && p.z < length) {
        f32 dist = fpuSqrt(p.x * p.x + p.y * p.y);
        if (dist < radius + posRadius) {
            if (pDist) {
                *pDist = dist;
            }
            if (pHit) {
                cVec hit(0.0f, 0.0f, p.z);
                *pHit = mtx * hit;
            }
            if (bitCkTop(Sys.m_Flag58c, 26)) {
                drawCircleLine(from, to, radius + 1.0f, 0xFFFF0000);
            }
            return true;
        }
    }
    if (bitCkTop(Sys.m_Flag58c, 26)) {
        drawCircleLine(from, to, radius, 0xFFFFFFFF);
    }
    return false;
}

bool hitCkBox(const cVec *from, const cVec *to, const cVec *pos, f32 width, f32 height, f32 posRadius, f32 *pDist, cVec *pHit) {
    cVec v = *to - *from;
    f32 xz = fpuSqrt(v.x * v.x + v.z * v.z);
    f32 length = fpuSqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    cMatrix mtx;
    mtx.setUnit();
    sceVu0RotMatrixX(mtx, mtx, -capVu0Atan2(v.y, xz));
    sceVu0RotMatrixY(mtx, mtx, capVu0Atan2(v.x, v.z));
    sceVu0CopyVector(mtx.row(3), *from);
    cMatrix inv;
    sceVu0InversMatrix(inv, mtx);
    cVec p = inv * *pos;
    if (p.z > 0.0f && p.z < length && p.y > -(height + posRadius) && p.y < height + posRadius &&
        p.x > -(width + posRadius) && p.x < width + posRadius) {
        if (pDist) {
            *pDist = fpuSqrt(p.x * p.x + p.y * p.y);
        }
        if (pHit) {
            cVec hit(0.0f, 0.0f, p.z);
            *pHit = mtx * hit;
        }
        return true;
    }
    return false;
}

int hitCkSphere(const cVec *center, const cVec *pos, f32 radius, f32 posRadius, f32 *pDist, cVec *pHit) {
    cVec v = *center - *pos;
    f32 dist = fpuSqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    if (dist < radius + posRadius) {
        if (pDist) {
            *pDist = dist;
        }
        if (pHit) {
            *pHit = *center;
        }
        return 1;
    }
    return 0;
}

int hitCkCylinderY(const cVec *center, const cVec *pos, f32 radius, f32 height, f32 posRadius, f32 *pDist, cVec *pHit) {
    cVec v = *center - *pos;
    f32 range = height + posRadius;
    if (v.y < -range || v.y > range) {
        return 0;
    }
    f32 dist = fpuSqrt(v.x * v.x + v.z * v.z);
    if (dist < radius + posRadius) {
        if (pDist) {
            *pDist = dist;
        }
        if (pHit) {
            *pHit = *center;
        }
        return 1;
    }
    return 0;
}

cObj *getNearestObj(int id, const cVec *pos, f32 distance) {
    cObj **p;
    if (pos == NULL) {
        for (p = objArray.begin(); p != objArray.end(); p++) {
            if ((*p)->m_Id == id && !((*p)->m_ModelFlag & 0xE0000000)) {
                return *p;
            }
        }
        return NULL;
    }
    cObj *near;
    if (distance >= 0.0f) {
        f32 min = distance;
        near = NULL;
        for (p = objArray.begin(); p != objArray.end(); p++) {
            if ((*p)->m_Id == id && !((*p)->m_ModelFlag & 0xE0000000)) {
                f32 length = capVu0LengthAB(*pos, *(*p)->m_pPos);
                if (length < min) {
                    near = *p;
                    min = length;
                }
            }
        }
    } else {
        f32 min = -1.0f;
        near = NULL;
        for (p = objArray.begin(); p != objArray.end(); p++) {
            if ((*p)->m_Id == id && !((*p)->m_ModelFlag & 0xE0000000)) {
                f32 length = capVu0LengthAB(*pos, *(*p)->m_pPos);
                if (min < 0.0f || length < min) {
                    near = *p;
                    min = length;
                }
            }
        }
    }
    return near;
}

void displayScrollLayer(u32 layer, bool on) {
    for (cObj **p = scrArray.begin(); p != scrArray.end(); p++) {
        if (layer == (*p)->field_0x2fd) {
            if (on) {
                (*p)->m_ModelFlag &= ~2;
            } else {
                (*p)->m_ModelFlag |= 2;
            }
        }
    }
}

void setAlphaScrollLayer(u32 layer, f32 alpha) {
    for (cObj **p = scrArray.begin(); p != scrArray.end(); p++) {
        if (layer == (*p)->field_0x2fd) {
            (*p)->m_Color.w = alpha;
            ((objScroll *)*p)->m_BaseColor.w = alpha;
        }
    }
}

void setColorScrollLayer(u32 layer, f32 r, f32 g, f32 b) {
    for (cObj **p = scrArray.begin(); p != scrArray.end(); p++) {
        if (layer == (*p)->field_0x2fd) {
            (*p)->m_Color.x = r;
            (*p)->m_Color.y = g;
            (*p)->m_Color.z = b;
            ((objScroll *)*p)->m_BaseColor.x = r;
            ((objScroll *)*p)->m_BaseColor.y = g;
            ((objScroll *)*p)->m_BaseColor.z = b;
        }
    }
}

void setScrollFlagScrollLayer(u32 layer, objScroll::ScrollFlags flag, bool on) {
    for (cObj **p = scrArray.begin(); p != scrArray.end(); p++) {
        if (layer == (*p)->field_0x2fd) {
            if (on == true) {
                bitOnTop(((objScroll *)*p)->m_ScrollFlag, flag);
            } else {
                bitOffTop(((objScroll *)*p)->m_ScrollFlag, flag);
            }
        }
    }
}

INCLUDE_ASM(displayOmLayer__FUib);

void SetSuspendScrollLayerAll(const u32 *pBit) {
    for (cObj **p = scrArray.begin(); p != scrArray.end(); p++) {
        cObj *pObj = *p;
        if (pBit[pObj->field_0x2fd >> 5] & (0x80000000 >> (pObj->field_0x2fd & 31))) {
            pObj->m_ModelFlag |= cObj::MODEL_SUSPEND;
        } else {
            pObj->m_ModelFlag &= ~cObj::MODEL_SUSPEND;
        }
    }
}

void GetViewScrollIdAll(u32 *pBit) {
    for (cObj **p = scrArray.begin(); p != scrArray.end(); p++) {
        u32 layer = (*p)->field_0x2fd;
        if (layer < 256 && ((*p)->m_ModelFlag & 2)) {
            bitOnTop(pBit, layer);
        }
    }
}

void SetViewScrollIdAll(const u32 *pBit) {
    for (cObj **p = scrArray.begin(); p != scrArray.end(); p++) {
        cObj *pObj = *p;
        u32 layer = pObj->field_0x2fd;
        if (layer < 256) {
            if (pBit[layer >> 5] & (0x80000000 >> (layer & 31))) {
                pObj->m_ModelFlag |= 2;
            } else {
                pObj->m_ModelFlag &= ~2;
            }
        }
    }
}

cPlBase *Getplayer() {
    return Sys.m_pPlayer;
}

cObjBase *GetJacket() {
    return (cObjBase *)Sys.m_pHair;
}

f32 getFloorHeight(const cVec &pos) {
    cVec from; /* pos should go into both */
    cVec to;
    cVec hit;
    from.y += 1.0f;
    from.y -= 50.0f;
    if (ChkLine(from, to, &hit, NULL, 2, 0, NULL, 0, NULL, NULL, 0, NULL, true) == 1) {
        return hit.y;
    }
    return pos.y;
}

void setEscapeActBtn() {
    g_ActBtn.set(SCE_PRIORITY_11, ACT_TYPE_19, ACT_BTN_TURN, NULL, NULL, ACT_FUNC_CALL);
}

void setMashActBtn() {
    g_ActBtn.set(SCE_PRIORITY_11, ACT_TYPE_20, ACT_BTN_DOWN, NULL, NULL, ACT_FUNC_CALL);
}

/* the player stands at the place, or he looks at it from near */
static bool isPlayerAt(const cVec &pos) {
    cPlBase *pl = Getplayer();
    f32 dist = capVu0MagnitudeSqXZ(*pl->m_pPos, pos);
    if (dist > 2.0f) {
        return false;
    }
    if (dist < 0.5f) {
        return true;
    }
    f32 diff = Turn_dest(*pl->m_pPos, pl->m_Rot.y, pos, PI);
    diff = absV(diff);
    if (diff < 15.0f * PI / 180.0f) {
        return true;
    }
    return false;
}

/* he lives, and nothing else goes on. GUESS: the names of both */
#define IS_FREE(pl) ((pl)->m_Hp > 0 && !((pl00 *)(pl))->func_0010B698() && g_EmManage.m_SlotWait <= 0)
#define IS_ACT_ENABLE(pl) (IS_FREE(pl) && !g_EmManage.CkPlCatched())

static void actPickUpItem(cOmItem *pItem);
static void actKickBomb();
static void actClearFire();
static void actStamp(cGameObj *obj);
static void actTakeWeapon();
static void actCreateWeapon();
static void actTakeNextWeapon();
static void actTakeThrowObj();
static void act23Front(cEm00 *pEm);
static void actCatched22(cEm00 *pEm);
static void actCatched39(cObj *pObj);
static void act23Back(cEm00 *pEm);
static void act68(cEm00 *pEm);
static void actJumpUp();
static void actJumpDown();

void SetActionPickUpItem(cOmItem *pItem) {
    cPlBase *pl = Getplayer();
    if (IS_FREE(pl) && pItem) {
        if (isPlayerAt(*pItem->m_pPos)) {
            g_ActBtn.set(SCE_PRIORITY_8, ACT_TYPE_6, ACT_BTN_TYPE_0, (void *)actPickUpItem, pItem, ACT_FUNC_CALL);
        } else {
            g_ActBtn.set(SCE_PRIORITY_7, ACT_TYPE_6, ACT_BTN_TYPE_0, (void *)actPickUpItem, pItem, ACT_FUNC_CALL);
        }
    }
}

static void actPickUpItem(cOmItem *pItem) {
    cPlBase *pl = Getplayer();
    if (IS_FREE(pl) && pItem) {
        if (!(pItem->m_ModelFlag & cObj::MODEL_RELEASED) && strcmp("cOmItem", pItem->m_pClassName) == 0) {
            pItem->setPickedUp();
        }
    }
}

void SetActionKickBomb() {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        g_ActBtn.set(SCE_PRIORITY_11, ACT_TYPE_3, ACT_BTN_TYPE_0, (void *)actKickBomb, NULL, ACT_FUNC_CALL);
    }
}

static void actKickBomb() {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        setRno(pl, pl00::R0_MOVE, 18, 0, 0);
    }
}

void SetActionClearFire() {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        g_ActBtn.set(SCE_PRIORITY_11, ACT_TYPE_4, ACT_BTN_TYPE_0, (void *)actClearFire, NULL, ACT_FUNC_CALL);
    }
}

static void actClearFire() {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        setRno(pl, pl00::R0_MOVE, 19, 0, 0);
    }
}

void SetActionStamp(void *obj) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_4, ACT_BTN_TYPE_0, (void *)actStamp, obj, ACT_FUNC_CALL);
    }
}

static void actStamp(cGameObj *obj) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        ((pl00 *)pl)->m_pTarget = obj;
        setRno(pl, pl00::R0_MOVE, 17, 0, 0);
        ((pl00 *)pl)->field_0x648 = 20;
        ((pl00 *)pl)->clearMotionCam(0, 0);
    }
}

void SetActionTakeWeapon(const cVec &pos) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        if (isPlayerAt(pos)) {
            g_ActBtn.set(SCE_PRIORITY_8, ACT_TYPE_6, ACT_BTN_TYPE_0, (void *)actTakeWeapon, NULL, ACT_FUNC_CALL);
        } else {
            g_ActBtn.set(SCE_PRIORITY_7, ACT_TYPE_6, ACT_BTN_TYPE_0, (void *)actTakeWeapon, NULL, ACT_FUNC_CALL);
        }
    }
}

static void actTakeWeapon() {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        setRno(pl, pl00::R0_MOVE, 45, 0, 0);
        ((pl00 *)pl)->clearMotionCam(0, 0);
    }
}

void SetActionCreateWeapon() {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        g_ActBtn.set(SCE_PRIORITY_7, ACT_TYPE_6, ACT_BTN_TYPE_0, (void *)actCreateWeapon, NULL, ACT_FUNC_CALL);
    }
}

static void actCreateWeapon() {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        setRno(pl, pl00::R0_MOVE, 46, 0, 0);
        ((pl00 *)pl)->clearMotionCam(0, 0);
    }
}

void SetActionTakeNextWeapon(const cVec &pos) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        if (isPlayerAt(pos)) {
            g_ActBtn.set(SCE_PRIORITY_8, ACT_TYPE_23, ACT_BTN_TYPE_0, (void *)actTakeNextWeapon, NULL, ACT_FUNC_CALL);
        } else {
            g_ActBtn.set(SCE_PRIORITY_7, ACT_TYPE_23, ACT_BTN_TYPE_0, (void *)actTakeNextWeapon, NULL, ACT_FUNC_CALL);
        }
    }
}

static void actTakeNextWeapon() {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        setRno(pl, pl00::R0_MOVE, 47, 0, 0);
        ((pl00 *)pl)->clearMotionCam(0, 0);
    }
}

void SetActionTakeThrowObj(const cVec &pos) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        if (isPlayerAt(pos)) {
            g_ActBtn.set(SCE_PRIORITY_8, ACT_TYPE_7, ACT_BTN_TYPE_0, (void *)actTakeThrowObj, NULL, ACT_FUNC_CALL);
        } else {
            g_ActBtn.set(SCE_PRIORITY_7, ACT_TYPE_7, ACT_BTN_TYPE_0, (void *)actTakeThrowObj, NULL, ACT_FUNC_CALL);
        }
    }
}

static void actTakeThrowObj() {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        setRno(pl, pl00::R0_MOVE, 48, 0, 0);
        ((pl00 *)pl)->clearMotionCam(0, 0);
    }
}

void SetAction23Front(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        g_ActBtn.set(SCE_PRIORITY_11, ACT_TYPE_12, ACT_BTN_TYPE_0, (void *)act23Front, pEm, ACT_FUNC_CALL);
    }
}

static void act23Front(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        setRno(pl, pl00::R0_MOVE, 23, 0, 0);
        Turn_dest(*pl->m_pPos, pl->m_Rot.y, *pEm->m_pPos, PI);
    }
}

void SetActionCatched22(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        g_ActBtn.set(SCE_PRIORITY_11, ACT_TYPE_33, ACT_BTN_TYPE_0, (void *)actCatched22, pEm, ACT_FUNC_CALL);
    }
}

static void actCatched22(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        setRno(pEm, 0, 93, 2, 0);
        ((pl00 *)pl)->setCatched(pEm, 22);
    }
}

void SetActionCatched39(cObj *pObj) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        g_ActBtn.set(SCE_PRIORITY_11, ACT_TYPE_12, ACT_BTN_TYPE_0, (void *)actCatched39, pObj, ACT_FUNC_CALL);
    }
}

static void actCatched39(cObj *pObj) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        setRno(pObj, 1, 28, 0, 0);
        ((pl00 *)pl)->setCatched((cEm00 *)pObj, 39);
    }
}

void SetAction23Back(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        g_ActBtn.set(SCE_PRIORITY_11, ACT_TYPE_12, ACT_BTN_TYPE_0, (void *)act23Back, pEm, ACT_FUNC_CALL);
    }
}

static void act23Back(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        setRno(pl, pl00::R0_MOVE, 23, 0, 1);
        pl->m_Rot.y += Turn_dest(*pl->m_pPos, pl->m_Rot.y, *pEm->m_pPos, PI) + PI;
        pl->m_Rot.y = Adjust_theta(pl->m_Rot.y);
    }
}

void SetAction68(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        if (capVu0MagnitudeSqXZ(*pEm->m_pPos, *pl->m_pPos) > 4.0f) {
            return;
        }
        f32 height = pl->m_pPos->y - pEm->m_pPos->y;
        height = absV(height);
        if (height > 0.5f) {
            return;
        }
        f32 diff = Turn_dest(*pl->m_pPos, pl->m_Rot.y, *pEm->m_pPos, PI);
        diff = absV(diff);
        if (diff > PI / 4.0f) {
            return;
        }
        g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_17, ACT_BTN_TYPE_0, (void *)act68, pEm, ACT_FUNC_CALL);
    }
}

static void act68(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        ((pl00 *)pl)->m_pCatchEm = pEm;
        setRno(pl, pl00::R0_MOVE, 68, 0, 0);
    }
}

void SetActionJumpUp() {
    cPlBase *pl = Getplayer();
    cVec to;
    f32 ang;
    if (IS_ACT_ENABLE(pl) && g_SceAt.getJumpUpPoint(*pl->m_pPos, &to, &ang)) {
        f32 diff = Turn_dest_dir(pl->m_Rot.y, ang, PI);
        diff = absV(diff);
        if (diff > 75.0f * (PI / 180.0f)) {
            return;
        }
        ((pl00 *)pl)->field_0x660 = to;
        ((pl00 *)pl)->field_0x670 = ang;
        g_ActBtn.set(SCE_PRIORITY_4, ACT_TYPE_8, ACT_BTN_TYPE_0, (void *)actJumpUp, NULL, ACT_FUNC_CALL);
    }
}

static void actJumpUp() {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        setRno(pl, pl00::R0_MOVE, 49, 0, 0);
    }
}

void SetActionJumpDown() {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        cVec from;
        cVec to;
        cVec hit;
        cVec normal;
        from.x = 0.0f;
        from.y = 0.5f;
        from.z = -0.5f;
        to.x = 0.0f;
        to.y = 0.5f;
        to.z = 1.0f;
        from *= pl->m_Mtx;
        to *= pl->m_Mtx;
        AK_HIT_INFO *pInfo;
        if (ChkLine(from, to, &hit, &normal, 1, 0, &pInfo, 1, NULL, NULL, 0, NULL, true) && (pInfo->m_Flag & 0x20)) {
            cMatrix mtx;
            cVec pos;
            f32 ang = capVu0Atan2(-normal.x, -normal.z);
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = -0.5f;
            MtxInitRotY(mtx, ang);
            pos *= mtx;
            pos += hit;
            pos.y = pl->m_pPos->y;
            ((pl00 *)pl)->field_0x660 = pos;
            ((pl00 *)pl)->field_0x670 = ang;
            g_ActBtn.set(SCE_PRIORITY_4, ACT_TYPE_9, ACT_BTN_TYPE_0, (void *)actJumpDown, NULL, ACT_FUNC_CALL);
        }
    }
}

static void actJumpDown() {
    cPlBase *pl = Getplayer();
    if (IS_ACT_ENABLE(pl)) {
        setRno(pl, pl00::R0_MOVE, 50, 0, 0);
    }
}

void actCatched28(cEm00 *pEm);
void actCatched29(cEm00 *pEm);
void actCatched30(cEm00 *pEm);
void actCatched31(cEm00 *pEm);
void actCatched32(cEm00 *pEm);
void actCatched33(cEm00 *pEm);
void actCatched34(cEm00 *pEm);
void actCatched35(cEm00 *pEm);
void actCatched36(cEm00 *pEm);
void actCatched37(cEm00 *pEm);
void actCatched38(cEm00 *pEm);

INCLUDE_ASM(SetActionCatch__FP5cEm00);

void actCatched28(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (pEm && IS_ACT_ENABLE(pl)) {
        ((pl00 *)pl)->m_pTarget = pEm;
        ((pl00 *)pl)->field_0x648 = 20;
        ((pl00 *)pl)->setCatched(pEm, 28);
    }
}

void actCatched29(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (pEm && IS_ACT_ENABLE(pl)) {
        pEm->m_MutekiTime = 30.0f;
        setRno(pEm, 1, 29, 0, 0);
        g_CollSolidManage.SetActive(pEm, false);
        ((pl00 *)pl)->setCatched(pEm, 29);
    }
}

void actCatched30(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (pEm && IS_ACT_ENABLE(pl)) {
        pEm->m_MutekiTime = 30.0f;
        setRno(pEm, 1, 30, 0, 0);
        g_CollSolidManage.SetActive(pEm, false);
        ((pl00 *)pl)->setCatched(pEm, 30);
    }
}

void actCatched31(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (pEm && IS_ACT_ENABLE(pl)) {
        pEm->m_MutekiTime = 30.0f;
        setRno(pEm, 1, 31, 0, 0);
        g_CollSolidManage.SetActive(pEm, false);
        ((pl00 *)pl)->setCatched(pEm, 31);
    }
}

void actCatched32(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (pEm && IS_ACT_ENABLE(pl)) {
        pEm->m_MutekiTime = 30.0f;
        setRno(pEm, 1, 32, 0, 0);
        g_CollSolidManage.SetActive(pEm, false);
        ((pl00 *)pl)->setCatched(pEm, 32);
    }
}

void actCatched33(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (pEm && IS_ACT_ENABLE(pl)) {
        pEm->m_MutekiTime = 30.0f;
        setRno(pEm, 1, 33, 0, 0);
        g_CollSolidManage.SetActive(pEm, false);
        ((pl00 *)pl)->setCatched(pEm, 33);
    }
}

void actCatched34(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (pEm && IS_ACT_ENABLE(pl)) {
        pEm->m_MutekiTime = 30.0f;
        if (pEm->field_0x770 > 0.0f && pEm->field_0x770 < 10.0f) {
            pEm->field_0x770 = 10.0f;
        }
        setRno(pEm, 1, 34, 0, 0);
        g_CollSolidManage.SetActive(pEm, false);
        ((pl00 *)pl)->setCatched(pEm, 34);
    }
}

void actCatched35(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (pEm && IS_ACT_ENABLE(pl)) {
        pEm->m_MutekiTime = 30.0f;
        setRno(pEm, 1, 36, 0, 0);
        g_CollSolidManage.SetActive(pEm, false);
        ((pl00 *)pl)->setCatched(pEm, 35);
    }
}

void actCatched36(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (pEm && IS_ACT_ENABLE(pl)) {
        pEm->m_MutekiTime = 30.0f;
        setRno(pEm, 1, 37, 0, 0);
        g_CollSolidManage.SetActive(pEm, false);
        ((pl00 *)pl)->setCatched(pEm, 36);
    }
}

void actCatched37(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (pEm && IS_ACT_ENABLE(pl)) {
        pEm->m_MutekiTime = 30.0f;
        setRno(pEm, 1, 38, 0, 0);
        g_CollSolidManage.SetActive(pEm, false);
        ((pl00 *)pl)->setCatched(pEm, 37);
    }
}

void actCatched38(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (pEm && IS_ACT_ENABLE(pl)) {
        pEm->m_MutekiTime = 30.0f;
        setRno(pEm, 1, 39, 0, 0);
        g_CollSolidManage.SetActive(pEm, false);
        ((pl00 *)pl)->setCatched(pEm, 38);
    }
}

INCLUDE_ASM(searchWeapon__FRC4cVecfi);

f32 getGroundHeight(const cVec &pos) {
    cVec from;
    cVec to;
    cVec hit;
    f32 height = pos.y;
    from = pos;
    to = pos;
    from.y += 0.5f;
    to.y -= 20.0f;
    if (ChkLine(from, to, &hit, NULL, 2, 0, NULL, 0, NULL, NULL, 0, NULL, true) == 1) {
        height = hit.y;
    }
    return height;
}

u32 getItemNumInRoom() {
    u32 num = 0;
    for (cObjBase **p = objbaseArray.begin(); p != objbaseArray.end(); p++) {
        if (isIdIn((*p)->m_Id, OBJ_ID_OM, OBJ_ID_EF)) {
            if (((cOmBase *)*p)->isItem() == true) {
                num++;
            }
        }
    }
    return num;
}

INCLUDE_ASM(GetEm00CharIndex__F6eObjIdT0);
