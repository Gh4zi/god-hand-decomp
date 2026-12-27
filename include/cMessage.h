/* The messages on the screen: a list of them, sorted by their priority. */
#ifndef CMESSAGE_H
#define CMESSAGE_H

#include "messScript.h"
#include "types.h"

class cObj;

/* GUESS: that these are static functions of it */
class cMessCommon {
public:
    /* GUESS: the name; a word that stands for no letter and takes no place in the line */
    static int isSpaceCode(u16 code);
    static int isPageEndCode(u16 code);
    static int getCodeSize(u16 code);        /* words, with the arguments */
    static int getCodeTime(const u16 *code); /* GUESS: the name; how much later the text goes on behind it */
};

class cMessage {
public:
    enum { MESS_NONE = 0xFFFF };
    enum { MESS_NUM = 16 };
    /* the files with the texts; the number of a message holds it in its highest 4 bits */
    enum {
        DATA_SYSTEM = 0,
        DATA_ROOM = 1,
        DATA_ID = 2, /* a group of cIDBase */
        DATA_SYSTEM2 = 3 /* GUESS */
    };

    void systemInit();
    void roomInit();
    int getWorkNum(u8 group); /* GUESS: the name; the messages with this number at 0x2C */
    u8 isField0xbf0();

    const u16 *getMessageAddr(u16 no) const;
    const u16 *getRubyAddr(u16 no) const; /* 0: it has none; only the Japanese texts do */
    int create(u32 no, cObj *obj, u8 a, s16 b); /* MESS_NONE: it could not be made */
    int getMessNo(u16 kind, u16 no); /* GUESS: the name; the number of a message of the room */
    bool ckMessage(u16 no);
    int deleteMessNo(u16 no);
    void deleteAll();
    int deleteWorkId(u16 id);
    int searchWorkId(u16 id) const; /* 0: it is gone */
    void closeAll();
    void closeMessNo(u16 no);

    /* GUESS: the names of these seven */
    MessScript *searchMessNo(u16 no);
    void closeGroup(u8 group);
    MessScript *newWork(s16 priority);          /* 0: all are in use */
    MessScript *deleteWork(MessScript *mess);   /* the one behind it */
    void clearField0xbf0();
    void move();
    void draw();

    struct MESS_DATA {
        u16 field_0x0;
        u16 m_RoomTop; /* 0x2 GUESS: where the messages of the room itself begin */
        struct {
            int m_Text; /* 0x0 from the start of the file */
            int m_Ruby; /* 0x4 the small letters above the text; 0: none */
        } m_Entry[1];   /* 0x4 */
    };

    MESS_DATA *m_pData[4];          /* 0x000 DATA_... */
    MessScript *m_pTop;             /* 0x010 those on the screen */
    MessScript *m_pFree;            /* 0x014 */
    MessScript m_Mess[MESS_NUM];    /* 0x018 */
    u16 m_NextId;                   /* 0xBD8 */
    s16 m_Speed;           /* 0xBDA time that passes in a frame */
    u8 field_0xbdc[0x10];  /* 0xBDC */
    s16 m_Answer;          /* 0xBEC: GUESS: what the player chose; 0: yes */
    u16 m_ScrollMessNo;    /* 0xBEE: the line that cCockScroll shows */
    u8 field_0xbf0;        /* 0xBF0 */
};

enum eMessDrawFontPosAttr {
    MESS_DRAW_FONT_LEFT = 0, /* GUESS: the names */
    MESS_DRAW_FONT_RIGHT = 1,
    MESS_DRAW_FONT_CENTER = 3
};

/* Draws a text without a message for it. */
class cMessDrawFont {
public:
    void setEnvInit();
    void setMessage(u16 no); /* GUESS: the name */
    void setBodyData(const u16 *text, const u16 *a, const u16 *b);
    void setRubyData(const u16 *ruby, const u16 *a);
    void setDrawCounter(int from, int to);
    void setDrawPos(f32 x, f32 y, eMessDrawFontPosAttr attr);
    /* GUESS: the names of these five */
    void setSpace(f32 x, f32 y);
    void setScale(f32 x, f32 y);
    void setFont(int kind, int palette);
    void setOt(int type, int no);
    void setZ(f32 z);
    void draw(f32 *pW, f32 *pH);

    int m_Flag;            /* 0x00 */
    u8 field_0x04[0x8C];   /* 0x04 */
    /* size 0x90 */
};

extern cMessDrawFont MessDrawFont;

extern cMessage *Message;
inline cMessage *&getMessage() { return Message; }

#endif
