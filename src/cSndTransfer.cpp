#include "cSndTransfer.h"
#include "string.h"

void *cSndTransfer::init() {
    return this;
}

int cSndTransfer::isUse() {
    return m_Flag & FLAG_USE;
}

void cSndTransfer::clear() {
    memset(this, 0, sizeof(*this));
}

void cSndTransfer::start(int mode, u8 *pSrc, u32 dst, u32 size, int id) {
    m_Flag = FLAG_USE;
    m_Mode = mode;
    m_pSrc = pSrc;
    if (mode == MODE_IOP) {
        m_IopAddr = dst;
        m_SpuAddr = 0;
    } else {
        m_SpuAddr = dst;
        m_IopAddr = 0;
    }
    m_Id = id;
    m_Rest = size;
    m_Ofst = 0;
}

void cSndTransfer::sendToIop(int no) {
    u32 size;
    if (m_Mode == MODE_IOP) {
        size = m_Rest;
    } else {
        u32 rest = m_Rest;
        size = m_BlockSize;
        if (rest < size) {
            size = rest;
        }
    }
    if (size == 0) {
        m_State[no] = STATE_END;
        return;
    }
    m_Dma[no].data = (u32)(m_pSrc + m_Ofst);
    if (m_Mode == MODE_IOP) {
        m_Dma[no].addr = m_IopAddr + m_Ofst;
    } else {
        m_Dma[no].addr = (u32)m_pIopBuf[no];
    }
    m_Dma[no].size = size;
    m_Dma[no].mode = 0;
    m_DmaId[no] = sceSifSetDma(&m_Dma[no], 1);
    m_Ofst += size;
    m_Rest -= size;
    m_Flag |= FLAG_BUSY;
}

void cSndTransfer::startSpu() {
    int shift = 0;
    m_SpuOfst = 0;
    m_SpuRest = m_Rest;
    m_SpuState = STATE_FREE;
    m_SpuSize = 0;
    int i;
    for (i = 0; i < BUF_NUM; i++) {
        m_State[i] = STATE_FREE;
        m_pIopBuf[i] = 0;
    }
    bool retry;
    do {
        retry = false;
        m_BlockSize = BLOCK_SIZE >> shift;
        shift++;
        for (i = 0; i < BUF_NUM; i++) {
            m_pIopBuf[i] = sceSifAllocIopHeap(m_BlockSize);
            if (m_pIopBuf[i] == 0) {
                retry = true;
                for (i = 0; i < BUF_NUM; i++) {
                    if (m_pIopBuf[i]) {
                        sceSifFreeIopHeap(m_pIopBuf[i]);
                    }
                    m_pIopBuf[i] = 0;
                }
                break;
            }
        }
    } while (retry);
    m_Flag |= FLAG_BUSY;
}

void cSndTransfer::move() {
    if (!isUse()) {
        return;
    }
    if (m_Mode == MODE_IOP) {
        if (m_Flag & FLAG_BUSY) {
            if (sceSifDmaStat(m_DmaId[0]) < 0) {
                clear();
            }
        } else {
            sendToIop(0);
        }
        return;
    }
    if (!(m_Flag & FLAG_BUSY)) {
        startSpu();
    }
    for (int i = 0; i < BUF_NUM; i++) {
        switch (m_State[i]) {
        case STATE_FREE:
            m_State[i] = STATE_TO_IOP;
            sendToIop(i);
            break;
        case STATE_TO_IOP:
            if (sceSifDmaStat(m_DmaId[i]) < 0 && m_SpuState == STATE_FREE) {
                m_SpuState = STATE_TO_IOP;
                m_SpuSize = m_SpuRest < m_BlockSize ? m_SpuRest : m_BlockSize;
                sceSdRemote(1, rSdVoiceTrans, 0, 0, m_pIopBuf[i], m_SpuAddr + m_SpuOfst, m_SpuSize);
                m_State[i] = STATE_TO_SPU;
            }
            break;
        case STATE_TO_SPU:
            if (sceSdRemote(1, rSdVoiceTransStatus, 0, 0) == 1) {
                m_SpuState = STATE_TO_SPU;
            }
            if (m_SpuState == STATE_TO_SPU) {
                m_SpuOfst += m_SpuSize;
                m_SpuRest -= m_SpuSize;
                if (m_Rest) {
                    m_State[i] = STATE_FREE;
                } else {
                    m_State[i] = STATE_END;
                }
                m_SpuState = STATE_FREE;
            }
        case STATE_END:
            if (m_SpuRest == 0) {
                for (i = 0; i < BUF_NUM; i++) {
                    if (m_pIopBuf[i]) {
                        sceSifFreeIopHeap(m_pIopBuf[i]);
                        m_pIopBuf[i] = 0;
                    }
                }
                clear();
                return;
            }
            break;
        }
    }
}
