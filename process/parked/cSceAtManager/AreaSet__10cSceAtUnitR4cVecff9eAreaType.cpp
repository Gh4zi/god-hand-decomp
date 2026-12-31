/* 80.00%: `andi $a2` belongs into the slot of the call, behind `mov.s $f13, $f12`; ours has it in front.
   Excluded: casts, locals, an inline function between. The rest is right. */
void cSceAtUnit::AreaSet(cVec &pos, f32 a, f32 b, eAreaType type) {
    m_Area.set(pos, type, a, a, b);
}
