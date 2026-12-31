/* Complete, both tables equal. It cannot stand in src/ yet: tools/progress.py, removed(), stops with KeyError "gone" at a file without functions
   (it needs u.info.get("gone", ()); the file is protected). Then name the unit literals_42ab60 ShopTbl in config/units.csv and config/sections.csv. */
#include "cSubScrShopMain.h"

/* what the shop sells besides the blows: number, number that is needed before, texts of name and help, price, difficulty, how many, stage */
const SHOP_ITEM ShopItemTbl[18] = {
    { 0, 33, 0x20A7, 0x20B1, 9000, 2, 1, 0 },
    { 1, 0, 0x20A7, 0x20B1, 12000, 2, 1, 2 },
    { 2, 1, 0x20A7, 0x20B1, 15000, 2, 1, 4 },
    { 3, 2, 0x20A7, 0x20B1, 18000, 2, 1, 6 },
    { 4, 33, 0x20A8, 0x20B2, 18000, 2, 2, 1 },
    { 5, 4, 0x20A8, 0x20B2, 24000, 2, 2, 3 },
    { 6, 5, 0x20A8, 0x20B2, 30000, 2, 2, 5 },
    { 7, 33, 0x20A9, 0x20B3, 70000, 2, 3, 7 },
    { 8, 33, 0x20AA, 0x20B4, 10000, 2, 1, 0 },
    { 9, 8, 0x20AA, 0x20B4, 15000, 2, 1, 2 },
    { 10, 9, 0x20AA, 0x20B4, 20000, 2, 1, 4 },
    { 11, 10, 0x20AA, 0x20B4, 25000, 2, 1, 6 },
    { 12, 33, 0x20AE, 0x20B7, 15000, 2, 1, 1 },
    { 13, 12, 0x20AE, 0x20B7, 30000, 2, 1, 3 },
    { 14, 13, 0x20AE, 0x20B7, 30000, 1, 1, 5 },
    { 34, 34, 0x20AE, 0x20B7, 30000, 0, 1, 0 },
    { 16, 33, 0x20AF, 0x20B9, 5000, 2, 1, 0 },
    { 17, 16, 0x20B0, 0x20B9, 10000, 2, 1, 0 }
};

/* the blows for the reel */
const SHOP_COMMAND ShopCommandTbl[31] = {
    { 0, 0x30D1, 0x2085, 30000, 9, 1 },
    { 1, 0x30D2, 0x2086, 4000, -1, 1 },
    { 2, 0x30D3, 0x2087, 4000, -1, 1 },
    { 3, 0x30D4, 0x2088, 6000, -1, 1 },
    { 4, 0x30D5, 0x2089, 6000, 2, 1 },
    { 5, 0x30D6, 0x208A, 5000, 1, 2 },
    { 6, 0x30D7, 0x208B, 30000, 6, 3 },
    { 7, 0x30D8, 0x208C, 5000, -1, 1 },
    { 8, 0x30D9, 0x208D, 15000, 2, 2 },
    { 9, 0x30DA, 0x208E, 100000, 9, 3 },
    { 10, 0x30DB, 0x208F, 7000, 3, 2 },
    { 11, 0x30DC, 0x2090, 10000, -1, 0 },
    { 12, 0x30DD, 0x2091, 10000, 6, 2 },
    { 13, 0x30DE, 0x2092, 8000, 2, 1 },
    { 14, 0x30DF, 0x2093, 6000, -1, 1 },
    { 15, 0x30E0, 0x2094, 10000, -1, 1 },
    { 16, 0x30E1, 0x2095, 7000, 2, 1 },
    { 17, 0x30E2, 0x2096, 13000, 5, 2 },
    { 18, 0x30E3, 0x2097, 6000, 1, 1 },
    { 19, 0x30E4, 0x2098, 15000, 7, 1 },
    { 20, 0x30E5, 0x2099, 10000, 5, 1 },
    { 21, 0x30E6, 0x209A, 8000, 4, 1 },
    { 22, 0x30E7, 0x209B, 9000, 2, 1 },
    { 23, 0x30E8, 0x209C, 5000, -1, 2 },
    { 24, 0x30E9, 0x209D, 10000, -1, 3 },
    { 25, 0x30EA, 0x209E, 6000, 2, 1 },
    { 26, 0x30EB, 0x209F, 10000, 3, 1 },
    { 27, 0x30EC, 0x20A0, 8000, 3, 1 },
    { 28, 0x30ED, 0x20A1, 15000, -1, 2 },
    { 29, 0x30EE, 0x20A2, 12000, 4, 1 },
    { 30, 0x30EF, 0x20A3, 50000, 9, 2 }
};
