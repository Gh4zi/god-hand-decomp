/* The blows of the player: the table with all of them, and the list that a screen asks for. */
#ifndef CSKILLLISTMANAGER_H
#define CSKILLLISTMANAGER_H

#include "cCoreSave.h"

/* GUESS: the names of the members of the two types; the game has only those of the class and of its functions */
struct SKILL_DATA {
    enum {
        FLAG_FIRST = 0x1, /* the player has it from the beginning */
        FLAG_PUNCH = 0x2, /* the others are kicks */
        FLAG_4 = 0x4,     /* DataSort_StoT brings these to the front */
        /* the kinds */
        FLAG_KIND_1 = 0x8,
        FLAG_KIND_2 = 0x10,
        FLAG_KIND_3 = 0x20,
        FLAG_KIND_4 = 0x40,
        FLAG_KIND_5 = 0x80,
        FLAG_KIND_6 = 0x100,
        FLAG_KIND_7 = 0x200,
        FLAG_KIND_8 = 0x400,
        FLAG_KIND_9 = 0x800,
        FLAG_KIND_10 = 0x1000
    };

    bool isNotFirst() { return !m_Bit.m_First; }

    u32 m_Price;      /* 0x00 */
    u8 field_0x4[8];  /* 0x04 */
    union {
        u32 m_Flag;   /* 0x0C */
        struct {
            u32 m_First : 1; /* FLAG_FIRST */
        } m_Bit;
    };
    s16 m_NameNo;     /* 0x10 its message: + 0x304E */
    u16 m_Stage;      /* 0x12 it is sold when this stage is over; 0: always */
    s16 m_SortNo;     /* 0x14 its place in a list */
    u8 field_0x16[2]; /* 0x16 */
    s16 m_SkillNo;    /* 0x18 PL_SKILL */
    s16 m_NeedSkill;  /* 0x1A the player must have this one before; -1: none */
    u8 field_0x1c[8]; /* 0x1C */
    /* size 0x24 */
};

struct SKILL_DATA_HEAD {
    enum { MAGIC = 0x444C53 }; /* "SLD" */

    u32 m_Magic;    /* 0x0 */
    u32 m_Version;  /* 0x4 */
    u32 m_TableNum; /* 0x8 the blows in the table that follows */
};

class cSkillListManager {
public:
    /* for RenewList(). GUESS: the names */
    enum {
        LIST_HAVE = 0,
        LIST_BUY = 1,       /* the shop sells them */
        LIST_SELL = 2,      /* the player can sell them */
        LIST_COMBO_GET = 3, /* the list like LIST_HAVE; m_Combo is taken from the saved game */
        LIST_COMBO_SET = 4, /* m_Combo goes into the saved game */
        LIST_PUNCH = 5,
        LIST_KICK = 6,
        LIST_KIND_1 = 7,
        LIST_KIND_2 = 8,
        LIST_KIND_3 = 9,
        LIST_KIND_4 = 10,
        LIST_KIND_5 = 11,
        LIST_KIND_6 = 12,
        LIST_KIND_7 = 13,
        LIST_KIND_8 = 14,
        LIST_KIND_9 = 15,
        LIST_KIND_10 = 16
    };
    /* what cCoreSave remembers of a blow. GUESS: the names */
    enum {
        SKILL_NONE = -1,
        SKILL_HAVE = 0,
        SKILL_NEW = 1, /* he has it and has not looked at it yet */
        SKILL_SHOP = 2 /* the shop has it */
    };

    cSkillListManager();
    ~cSkillListManager();
    void AllRelease();
    int SetData(); /* reads the table and makes the list; 0: there is no table */
    SKILL_DATA *GetSaveData(int no); /* no: a place in the list */
    SKILL_DATA *GetData(int skill);
    void RenewList(u8 type);
    int SkipList(PL_SKILL skill); /* 1: a blow that is not sold */
    void Renew_List_Flag(PL_SKILL skill, u32 &num, u32 flag, u8 on);
    void DataSort_DataNo();
    void DataSort_SortNo();
    void DataSort_FontNo();
    void DataSort_TtoS();
    void DataSort_StoT();
    void DataSort_KtoP(); /* the kicks first */
    void DataSort_PtoK();
    void DataSort_Price();
    int ckData(int no);
    int ckNewData(int no);
    void dropNewData(int no); /* it is no longer new */
    void AddSkill(PL_SKILL skill, u8 value);
    void AddListSkill(int no, u8 value);
    void SubSkill(PL_SKILL skill);
    void SubListSkill(int no);
    u32 GetShopGold(); /* the price of what the shop still has in the combos */
    u32 getNum() { return m_Num; } /* GUESS: the name */

    SKILL_DATA *m_pTable;   /* 0x00 */
    SKILL_DATA_HEAD m_Head; /* 0x04 */
    u32 m_Num;              /* 0x10 blows in the list */
    s8 m_List[0x80];        /* 0x14 PL_SKILL */
    COMBO_SAVE m_Combo[6];  /* 0x94 */
    /* size 0x16C */
};

extern cSkillListManager g_SkillList;

#endif
