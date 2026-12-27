/* The constructors of the table of programs (main:0x155dc8, __static_initialization_and_destruction_0$IK, 28.7%; main:0x1563d0 is its
   _GLOBAL_$I$src_IK.cpp and matches with it; both stand in config/symbols/IK.csv as `static` then, D_0040A3E0 needs a line too).
   Stuck: ours works the two addresses out in front of memset (they are parameters of the inline constructor) and keeps them in $s1, $s2;
   the game makes them after memset, both, for each entry. `const` parameters give the same. The order, the sizes and `>> 4` are right.
   Next idea: the constructor takes no pointers (a macro, a template, or references), or memset stands in a base class. */
extern "C" {
extern u8 D_003FD280[];
extern u8 D_003FD440[];
extern u8 D_003FD800[];
extern u8 D_003FDD40[];
extern u8 D_003FDD50[];
extern u8 D_003FF910[];
extern u8 D_004000C0[];
extern u8 D_004000D0[];
extern u8 D_004007E0[];
extern u8 D_004007F0[];
extern u8 D_00401580[];
extern u8 D_00402760[];
extern u8 D_00402770[];
extern u8 D_00403BA0[];
extern u8 D_00403BB0[];
extern u8 D_00403F40[];
extern u8 D_00403F50[];
extern u8 D_00405220[];
extern u8 D_00406480[];
extern u8 D_00406490[];
extern u8 D_00407690[];
extern u8 D_004076A0[];
extern u8 D_004088B0[];
extern u8 D_004088C0[];
extern u8 D_00409D40[];
extern u8 D_00409D50[];
extern u8 D_0040A0C0[];
extern u8 D_0040A3D0[];
extern u8 D_0040A3E0[];
}

/* A piece of code for the vector unit, with the commands that load it. GUESS: the name */
class cVuPrg {
public:
    cVuPrg() { memset(this, 0, sizeof(*this)); }
    cVuPrg(const u8 *const pStart, const u8 *const pEnd) {
        memset(this, 0, sizeof(*this));
        m_Addr = (u32)pStart;
        m_Num = (int)((u32)pEnd - (u32)pStart) >> 4;
    }

    u32 m_Addr; /* 0x0 */
    u32 m_Num;  /* 0x4 quadwords */
};

/* two for each program: the code and its start */
static cVuPrg VuPrgTbl[] = {
    cVuPrg(),
    cVuPrg(),
    cVuPrg(D_003FD800, D_003FDD40),
    cVuPrg(D_003FDD40, D_003FDD50),
    cVuPrg(D_00401580, D_00402760),
    cVuPrg(D_00402760, D_00402770),
    cVuPrg(),
    cVuPrg(),
    cVuPrg(),
    cVuPrg(),
    cVuPrg(D_00406490, D_00407690),
    cVuPrg(D_00407690, D_004076A0),
    cVuPrg(),
    cVuPrg(),
    cVuPrg(D_00403BB0, D_00403F40),
    cVuPrg(D_00403F40, D_00403F50),
    cVuPrg(D_00402770, D_00403BA0),
    cVuPrg(D_00403BA0, D_00403BB0),
    cVuPrg(D_0040A0C0, D_0040A3D0),
    cVuPrg(D_0040A3D0, D_0040A3E0),
    cVuPrg(),
    cVuPrg(),
    cVuPrg(),
    cVuPrg(),
    cVuPrg(D_004076A0, D_004088B0),
    cVuPrg(D_004088B0, D_004088C0),
    cVuPrg(D_003FD280, D_003FD280),
    cVuPrg(D_003FD280, D_003FD440),
    cVuPrg(D_00405220, D_00406480),
    cVuPrg(D_00406480, D_00406490),
    cVuPrg(D_004000D0, D_004007E0),
    cVuPrg(D_004007E0, D_004007F0),
    cVuPrg(D_003FF910, D_004000C0),
    cVuPrg(D_004000C0, D_004000D0),
    cVuPrg(D_004088C0, D_00409D40),
    cVuPrg(D_00409D40, D_00409D50),
};

