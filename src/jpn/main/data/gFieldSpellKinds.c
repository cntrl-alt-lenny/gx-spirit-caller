#include "../../game/card_tables.h"

/* 29 entries sorted by card ID for Ov002_FindFieldSpellEntry, then a sentinel and a zero row. */
FieldSpellKind gFieldSpellKinds[31] = {
    { 0x0000, 0 },  { 0x10f0, 1 },  { 0x10f1, 2 },  { 0x10f2, 3 },
    { 0x10f3, 4 },  { 0x10f4, 5 },  { 0x10f5, 6 },  { 0x1323, 7 },
    { 0x1344, 8 },  { 0x1345, 9 },  { 0x1346, 10 }, { 0x1347, 11 },
    { 0x1348, 12 }, { 0x1349, 13 }, { 0x149c, 14 }, { 0x14d1, 15 },
    { 0x150b, 16 }, { 0x159d, 17 }, { 0x169f, 18 }, { 0x175e, 19 },
    { 0x183f, 20 }, { 0x187f, 21 }, { 0x18ff, 22 }, { 0x19f2, 23 },
    { 0x1a0c, 24 }, { 0x1a66, 25 }, { 0x1a67, 26 }, { 0x1a77, 27 },
    { 0x1aa7, 28 },
    { 0xffff, 0 },   /* sentinel */
    { 0x0000, 0 },   /* trailing pad */
};
