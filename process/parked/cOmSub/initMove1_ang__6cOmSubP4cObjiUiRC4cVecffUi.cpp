/* initMove1_ang__6cOmSubP4cObjiUiRC4cVecffUi, As initMove1_pos (same cause); the flag is changed before the object is set. */

void cOmSub::initMove1_ang(cObj *obj, int parts, u32 time, const cVec &move, f32 begin, f32 end, u32 flag) {
    flag |= FLAG_KEEP_POS;
    setObj(obj, parts);
    setMove1_ang(time, move, begin, end, flag);
}
