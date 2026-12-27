/* The effects of a scene. */
#ifndef EFFEVENT_H
#define EFFEVENT_H

#include "types.h"

void EffEventDataRegist(void *pData);
void EffEventDataRelease();
void SetEventCutEffect(u32 cut); /* the effects that belong to a cut */
void EffectEventEndProc();
void putAlphaReg(u64 *&p, u8 mode); /* writes SCE_GS_ALPHA_1 into a packet, p goes on behind it; mode 0 to 10. GUESS: the name */

#endif
