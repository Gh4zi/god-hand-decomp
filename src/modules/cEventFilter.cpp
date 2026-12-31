#include <new>

#include "cEventFilter.h"
#include "cEventConfig.h"
#include "cEventEnv.h"
#include "string.h"
#include "include_asm.h"

void cEventFilter::initPlay() {
    mappingSeq("FILTER");
    memset(&m_Origin, 0, sizeof(m_Origin));
    m_Origin.m_Filter = cFilter_tag.m_Work;
}

void cEventFilter::movePlay() {
    cEventSeqFilter *pSeq = getPrevSeqPtr(CAMERA);
    cEventSeqFilter *pNext = getNextSeqPtr(CAMERA);

    if (pSeq == 0) {
        pSeq = &m_Origin;
    }
    if (pSeq && (pSeq->m_Flag & cEventSeqFilter::FLAG_COPY)) {
        copyFrom(pSeq);
    }
    if (pNext && (pNext->m_Flag & cEventSeqFilter::FLAG_COPY)) {
        copyFrom(pNext);
    }
    if ((pSeq->m_Flag & cEventSeqFilter::FLAG_INTER) && pNext && pSeq != pNext) {
        movePlayInter(pSeq, pNext);
    } else {
        movePlayDirect(pSeq);
    }
}

void cEventFilter::movePlayDirect(const cEventSeqFilter *pSeq) const {
    cFilter_tag.m_Work = pSeq->m_Filter;
    cFilter_tag.m_Work.field_0x208 = m_Origin.m_Filter.field_0x208;
}

void cEventFilter::movePlayInter(const cEventSeqFilter *pSeq, const cEventSeqFilter *pNext) const {
    f32 rate = getInterRate(pSeq, pNext);

    m_Inter = *pSeq;

    const FILTER_WORK *pFrom = &pSeq->m_Filter;
    const FILTER_WORK *pTo = &pNext->m_Filter;
    FILTER_WORK *pWork = &m_Inter.m_Filter;

    pWork->field_0x008 = EventInterpolateFloat(pFrom->field_0x008, pTo->field_0x008, rate);
    pWork->field_0x00c = EventInterpolateFloat(pFrom->field_0x00c, pTo->field_0x00c, rate);
    pWork->field_0x010 = (int)EventInterpolateFloat(pFrom->field_0x010, pTo->field_0x010, rate);
    pWork->field_0x26c = (int)EventInterpolateFloat(pFrom->field_0x26c, pTo->field_0x26c, rate);
    pWork->field_0x26d = (int)EventInterpolateFloat(pFrom->field_0x26d, pTo->field_0x26d, rate);
    pWork->field_0x26e = (int)EventInterpolateFloat(pFrom->field_0x26e, pTo->field_0x26e, rate);
    pWork->field_0x270 = (int)EventInterpolateFloat(pFrom->field_0x270, pTo->field_0x270, rate);
    pWork->field_0x272 = (int)EventInterpolateFloat(pFrom->field_0x272, pTo->field_0x272, rate);
    ClutColorSetWorkInterpolate(&m_Inter.m_Filter.field_0x014, &pSeq->m_Filter.field_0x014, &pNext->m_Filter.field_0x014, rate);
    ClutColorSetWorkInterpolate(&m_Inter.m_Filter.field_0x078[0], &pSeq->m_Filter.field_0x078[0], &pNext->m_Filter.field_0x078[0], rate);
    ClutColorSetWorkInterpolate(&m_Inter.m_Filter.field_0x078[1], &pSeq->m_Filter.field_0x078[1], &pNext->m_Filter.field_0x078[1], rate);
    ClutColorSetWorkInterpolate(&m_Inter.m_Filter.field_0x078[2], &pSeq->m_Filter.field_0x078[2], &pNext->m_Filter.field_0x078[2], rate);
    ClutColorSetWorkInterpolate(&m_Inter.m_Filter.field_0x078[3], &pSeq->m_Filter.field_0x078[3], &pNext->m_Filter.field_0x078[3], rate);
    ClutColorSetWorkInterpolate(&m_Inter.m_Filter.field_0x274, &pSeq->m_Filter.field_0x274, &pNext->m_Filter.field_0x274, rate);
    movePlayDirect(&m_Inter);
}

void cEventFilter::quitPlay() {
    if (!EventConfig.flagCk(cEventConfig::KEEP_FILTER)) {
        movePlayDirect(&m_Origin);
    }
}

void cEventFilter::copyFrom(cEventSeqFilter *pSeq) {
    if (pSeq->m_CopyNo == cEventSeqFilter::COPY_ORIGIN) {
        copyFromOrigin(pSeq);
    } else {
        copyFromRoomData(pSeq, pSeq->m_CopyNo);
    }
}

void cEventFilter::copyFromRoomData(cEventSeqFilter *pSeq, int no) {
    const ROOM_FILTER_DATA *pRoom;

    if (no >= FILTER_FILE::ROOM_FILTER_NUM) {
        pRoom = &cFilter_tag.m_File.m_DefaultFilter;
    } else {
        pRoom = &cFilter_tag.m_File.m_RoomFilter[no];
    }

    pSeq->m_Filter.field_0x000 = pRoom->field_0x000;
    pSeq->m_Filter.field_0x008 = pRoom->field_0x008;
    pSeq->m_Filter.field_0x00c = pRoom->field_0x00c;
    pSeq->m_Filter.field_0x010 = pRoom->field_0x010;
    pSeq->m_Filter.field_0x014 = pRoom->field_0x014;
    pSeq->m_Filter.field_0x078[0] = pRoom->field_0x078[0];
    pSeq->m_Filter.field_0x078[1] = pRoom->field_0x078[1];
    pSeq->m_Filter.field_0x078[2] = pRoom->field_0x078[2];
    pSeq->m_Filter.field_0x078[3] = pRoom->field_0x078[3];
    pSeq->m_Filter.field_0x26c = pRoom->field_0x26c;
    pSeq->m_Filter.field_0x26d = pRoom->field_0x26d;
    pSeq->m_Filter.field_0x26e = pRoom->field_0x26e;
    pSeq->m_Filter.field_0x270 = pRoom->field_0x270;
    pSeq->m_Filter.field_0x272 = pRoom->field_0x272;
    pSeq->m_Filter.field_0x274 = pRoom->field_0x274;
}

void cEventFilter::copyFromOrigin(cEventSeqFilter *pSeq) {
    pSeq->m_Filter = m_Origin.m_Filter;
}

void ClutColorSetWorkInterpolate(CLUT_COLOR_SET_WORK *pWork, const CLUT_COLOR_SET_WORK *pFrom, const CLUT_COLOR_SET_WORK *pTo, f32 rate) {
    if (pTo == 0 || rate == 0.0f) {
        *pWork = *pFrom;
        return;
    }
    if (rate == 1.0f) {
        *pWork = *pTo;
        return;
    }
    if (pFrom->m_ColorNum != pTo->m_ColorNum || pFrom->m_AlphaNum != pTo->m_AlphaNum) {
        *pWork = *pFrom;
        return;
    }

    f32 rest = 1.0f - rate;

    *pWork = *pFrom;
    // Separate indices preserve the retail compiler's pointer setup order.
    int target = 0, color = 0;
    for (int i = 0; i < pFrom->m_ColorNum; target++, color++, i++) {
        const u16 &fromPos = pFrom->m_ColorPos[i];
        CLUT_COLOR_SET_WORK::COLOR &out = pWork->m_Color[i];
        const CLUT_COLOR_SET_WORK::COLOR *pA = &pFrom->m_Color[color];
        const CLUT_COLOR_SET_WORK::COLOR *pB = &pTo->m_Color[color];
        f32 r0 = pA->c.r;
        f32 g0 = pA->c.g;
        f32 b0 = pA->c.b;
        f32 r1 = pB->c.r;
        f32 g1 = pB->c.g;
        f32 b1 = pB->c.b;
        out.rgba = (u8)(r0 * rest + r1 * rate) | ((u8)(g0 * rest + g1 * rate) << 8) | ((u8)(b0 * rest + b1 * rate) << 16);
        pWork->m_ColorPos[i] = (int)EventInterpolateFloat(fromPos, pTo->m_ColorPos[target], rate);
    }
    pWork->m_ColorPos[pFrom->m_ColorNum - 1] = CLUT_COLOR_SET_WORK::POS_LAST;
    for (int i = 0; i < pFrom->m_AlphaNum; i++) {
        const CLUT_COLOR_SET_WORK::COLOR *pA = &pFrom->m_Alpha[i];
        const CLUT_COLOR_SET_WORK::COLOR *pB = &pTo->m_Alpha[i];
        u8 a0 = (pA->rgba >> 24);
        u8 a1 = (pB->rgba >> 24);
        pWork->m_Alpha[i].rgba = (u32)(int)(a0 * rest + a1 * rate) << 24;
        pWork->m_AlphaPos[i] = (int)EventInterpolateFloat(pFrom->m_AlphaPos[i], rest + pTo->m_AlphaPos[i], rate);
    }
    pWork->m_AlphaPos[pFrom->m_AlphaNum - 1] = CLUT_COLOR_SET_WORK::POS_LAST;
}

cEventFilter EventFilter;
