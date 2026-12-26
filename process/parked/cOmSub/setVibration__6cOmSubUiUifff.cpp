/* setVibration__6cOmSubUiUifff, 73%, only the order: the game keeps "mtc1; nop; cvt.s.w; swc1" of each number together. It is the bare conversion pair that C++ does not give (process/leads/asm_conv_review.md): waits for that. */

void cOmSub::setVibration(u32 begin, u32 end, f32 rateBegin, f32 rate, f32 rateEnd) {
    m_Flag |= FLAG_VIBRATION;
    m_VibBegin = (int)begin;
    m_VibEnd = (int)end;
    m_VibRateBegin = rateBegin;
    m_VibRate = rate;
    m_VibRateEnd = rateEnd;
}
