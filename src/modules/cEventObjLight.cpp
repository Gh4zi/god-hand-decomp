#include <new>

#include "cEventObjLight.h"
#include "cEventEnv.h"
#include "string.h"
#include "worldLight.h"

void cEventObjLight::initPlay() {
    mappingSeq("OBJLIGHT");
    memset(&m_Origin, 0, sizeof(m_Origin));
    m_Origin.m_Color[0] = World_light_work.m_ObjColor.x;
    m_Origin.m_Color[1] = World_light_work.m_ObjColor.y;
    m_Origin.m_Color[2] = World_light_work.m_ObjColor.z;
    m_Origin.m_Color[3] = World_light_work.m_ObjColor.w;
}

void cEventObjLight::movePlay() {
    cEventSeqObjLight *pSeq = getPrevSeqPtr(CAMERA);
    cEventSeqObjLight *pNext = getNextSeqPtr(CAMERA);

    if (pSeq == 0) {
        pSeq = &m_Origin;
    }
    if (pSeq && (pSeq->m_Flag & cEventSeqObjLight::FLAG_COPY)) {
        copyFrom(pSeq);
    }
    if (pNext && (pNext->m_Flag & cEventSeqObjLight::FLAG_COPY)) {
        copyFrom(pNext);
    }
    if ((pSeq->m_Flag & cEventSeqObjLight::FLAG_INTER) && pNext && pSeq != pNext) {
        movePlayInter(pSeq, pNext);
    } else {
        movePlayDirect(pSeq);
    }
}

void cEventObjLight::movePlayDirect(const cEventSeqObjLight *pSeq) const {
    World_light_work.m_ObjColor.x = pSeq->m_Color[0];
    World_light_work.m_ObjColor.y = pSeq->m_Color[1];
    World_light_work.m_ObjColor.z = pSeq->m_Color[2];
}

void cEventObjLight::movePlayInter(const cEventSeqObjLight *pSeq, const cEventSeqObjLight *pNext) const {
    f32 rate = getInterRate(pSeq, pNext);

    cWorldLight *pWork = &World_light_work;

    pWork->m_ObjColor.x = EventInterpolateFloat(pSeq->m_Color[0], pNext->m_Color[0], rate);
    pWork->m_ObjColor.y = EventInterpolateFloat(pSeq->m_Color[1], pNext->m_Color[1], rate);
    pWork->m_ObjColor.z = EventInterpolateFloat(pSeq->m_Color[2], pNext->m_Color[2], rate);
}

void cEventObjLight::quitPlay() {
}

void cEventObjLight::copyFrom(cEventSeqObjLight *pSeq) {
    if (pSeq->m_CopyNo == cEventSeqObjLight::COPY_ORIGIN) {
        copyFromOrigin(pSeq);
    } else {
        copyFromRoomData(pSeq, pSeq->m_CopyNo);
    }
}

void cEventObjLight::copyFromRoomData(cEventSeqObjLight *pSeq, int no) {
    if (no >= cEventSeqObjLight::ROOM_LIGHT_NUM) {
        no = cEventSeqObjLight::ROOM_LIGHT_NUM - 1;
    }
    const ROOM_LIGHT_DATA *pLight = &World_light_work.m_RoomData.m_Light[no];

    pSeq->m_Color[0] = pLight->m_ObjColor.x;
    pSeq->m_Color[1] = pLight->m_ObjColor.y;
    pSeq->m_Color[2] = pLight->m_ObjColor.z;
}

void cEventObjLight::copyFromOrigin(cEventSeqObjLight *pSeq) {
    pSeq->m_Color[0] = m_Origin.m_Color[0];
    pSeq->m_Color[1] = m_Origin.m_Color[1];
    pSeq->m_Color[2] = m_Origin.m_Color[2];
}

cEventObjLight EventObjLight;
