# Versions of createSaveItem (scratch/vc.cpp) and translateSaveItem (scratch/vt.cpp) for try.py --variants; run from the lane
# conversions: name -> (preamble, X(i) expression builder)
H='#define U 0.1f\n'
C={
'cast':(H,'((f32)%s.m_Pos[%d] * U)'),
'inlf':(H+'static inline f32 cv(s16 v) { return v; }\n','(cv(%s.m_Pos[%d]) * U)'),
'inli':(H+'static inline f32 cv(int v) { return (f32)v; }\n','(cv(%s.m_Pos[%d]) * U)'),
'inlwhole':(H+'static inline f32 cv(ITEM_SAVE &it, int i) { return it.m_Pos[i] * U; }\n','cv(%s, %d)'),
'inlloc':(H+'static inline f32 cv(ITEM_SAVE &it, int i) { int v = it.m_Pos[i]; f32 f = v; f *= U; return f; }\n','cv(%s, %d)'),
'refget':(H+'static inline s16 &cv(ITEM_SAVE &it, int i) { return it.m_Pos[i]; }\n','(cv(%s, %d) * U)'),
'constref':(H+'static inline f32 cv(const s16 &v) { return v * U; }\n','cv(%s.m_Pos[%d])'),
'volref':(H+'static inline f32 cv(volatile s16 &v) { return v * U; }\n','cv(%s.m_Pos[%d])'),
'volint':(H+'static inline f32 cv(int x) { volatile int v = x; return v * U; }\n','cv(%s.m_Pos[%d])'),
'volflt':(H+'static inline f32 cv(int x) { volatile f32 v = x; return v * U; }\n','cv(%s.m_Pos[%d])'),
'fixed':(H+'struct FX { s16 v; operator f32() const { return v * U; } };\n','(f32)((FX &)%s.m_Pos[%d])'),
'fixedval':(H+'struct FX { s16 v; FX(s16 a) : v(a) {} operator f32() const { return v * U; } };\n','(f32)FX(%s.m_Pos[%d])'),
'tmpl':(H+'template<class T, class S> inline T cv(S v) { return (T)v; }\n','(cv<f32>(%s.m_Pos[%d]) * U)'),
'loop0':(H+'static inline f32 cv(int x) { f32 f; do { f = x; } while (0); return f; }\n','(cv(%s.m_Pos[%d]) * U)'),
'loop1':(H+'static inline f32 cv(int x) { f32 f; while (1) { f = x; break; } return f; }\n','(cv(%s.m_Pos[%d]) * U)'),
'loop2':(H+'static inline f32 cv(int x) { do { return x * U; } while (0); }\n','cv(%s.m_Pos[%d])'),
'div10':(H,'(%s.m_Pos[%d] / 10.0f)'),
'dbl':(H,'(f32)(%s.m_Pos[%d] * 0.1)'),
'outref':(H+'static inline void cv(f32 &o, int v) { o = v * U; }\nstatic inline f32 cw(int v) { f32 o; cv(o, v); return o; }\n','cw(%s.m_Pos[%d])'),
'regvar':(H+'static inline f32 cv(int x) { register f32 f = x; return f * U; }\n','cv(%s.m_Pos[%d])'),
'barrier':(H+'static inline f32 cv(int x) { f32 f = x; __asm__ __volatile__("" : : : "memory"); return f * U; }\n','cv(%s.m_Pos[%d])'),
'barrierB':(H+'static inline f32 cv(int x) { __asm__ __volatile__("" : : : "memory"); f32 f = x; return f * U; }\n','cv(%s.m_Pos[%d])'),
'barrierf':(H+'static inline f32 cv(int x) { f32 f = x; __asm__ __volatile__("" : "=f"(f) : "0"(f) : "memory"); return f * U; }\n','cv(%s.m_Pos[%d])'),
'itof':(H+'static inline f32 cv(int x) { f32 r; __asm__ __volatile__("mtc1 %1, %0\\nnop\\ncvt.s.w %0, %0" : "=f"(r) : "r"(x) : "memory"); return r; }\n','(cv(%s.m_Pos[%d]) * U)'),
'itofmem':(H+'static inline f32 cv(s16 &x) { f32 r; int t; __asm__ __volatile__("lh %1, %2\\nmtc1 %1, %0\\nnop\\ncvt.s.w %0, %0" : "=f"(r), "=&r"(t) : "m"(x) : "memory"); return r; }\n','(cv(%s.m_Pos[%d]) * U)'),
}
A={'m':'m_pSave->m_Item[i]','sv':'sv().m_Item[i]','vp':'vsv()->m_Item[i]'}
P={
'ctor':'cVec pos(@0, @1, @2);',
'decl':'cVec pos; pos.set(@0, @1, @2);',
'mem':'NVEC n; n.x = @0; n.y = @1; n.z = @2; n.w = 1.0f; cVec &pos = (cVec &)n;',
'memw':'NVEC n; n.w = 1.0f; n.x = @0; n.y = @1; n.z = @2; cVec &pos = (cVec &)n;',
'arr':'f32 n[4]; n[0] = @0; n[1] = @1; n[2] = @2; n[3] = 1.0f; cVec &pos = (cVec &)n;',
'loc':'f32 x = @0; f32 y = @1; f32 z = @2; cVec pos(x, y, z);',
}
def out(fn,f):
    o=open(f,'w')
    for c,(h,e) in C.items():
        for a,ae in A.items():
            for p,pe in (P.items() if fn=='t' else [('-','')]):
                pre=h+'struct NVEC { f32 x, y, z, w; };\n'
                if a!='m': pre+='#define sv() (*(CORE_SAVE *&)m_pSave)\n#define vsv() (*(CORE_SAVE *volatile *)&m_pSave)\n'
                g=lambda i:e%(ae,i)
                o.write('//== %s.%s.%s\n%s'%(c,a,p,pre))
                if fn=='t':
                    q=pe
                    for i in range(3): q=q.replace('@%d'%i,g(i))
                    o.write('''void cCoreSave::translateSaveItem(u16 roomTo, u16 roomFrom, const cMatrix &mtx) {
    if (Sys.getStage() == 0) { return; }
    if (!m_pSave) { return; }
    for (u32 i = 0; i < SAVE_ITEM_NUM; i++) {
        if (m_pSave->m_Item[i].getRoomNo() == roomFrom) {
            m_pSave->m_Item[i].setRoomNo(roomTo);
            %s
            pos = mtx * pos;
            m_pSave->m_Item[i].setPosX(pos.x);
            m_pSave->m_Item[i].setPosY(pos.y);
            m_pSave->m_Item[i].setPosZ(pos.z);
        }
    }
}
'''%q)
                else:
                    o.write('''void cCoreSave::createSaveItem() {
    if (Sys.getStage() == 0) { return; }
    if (!m_pSave) { return; }
    for (u32 i = 0; i < SAVE_ITEM_NUM; i++) {
        if (m_pSave->m_Item[i].getRoomNo() != Sys.m_RoomNo) { continue; }
        cOmItem *pItem = (cOmItem *)CreateObj((eObjId)m_pSave->m_Item[i].getObjId(), OBJ_ID_NONE);
        if (!pItem) { continue; }
        pItem->m_ItemNo = m_pSave->m_Item[i].getNo();
        pItem->Initialize();
        pItem->m_DropItem = m_pSave->m_Item[i].getDropItem();
        pItem->m_pPos->x = %s;
        pItem->m_pPos->y = %s;
        pItem->m_pPos->z = %s;
        pItem->m_Rot.y = %s * 2.0f * (PI / 180.0f);
        pItem->m_ItemFlag = m_pSave->m_Item[i].m_Flag;
    }
}
'''%(g(0),g(1),g(2),('%s'%('cv(m_pSave->m_Item[i].m_AngY)' if c in('itof','inlf','inli') else '(f32)m_pSave->m_Item[i].m_AngY'))))
out('t','scratch/vt.cpp'); out('c','scratch/vc.cpp')
