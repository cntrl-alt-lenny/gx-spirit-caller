#include "../game/display_tables.h"

/* The second index in the input selects the row and the first selects the column. */

const int gObjSizeToShape[4][4] = {
    { 0x00000000, 0x00004000, 0x40004000, 0x00000000 },
    { 0x00008000, 0x40000000, 0x80004000, 0x00000000 },
    { 0x40008000, 0x80008000, 0x80000000, 0xc0004000 },
    { 0x00000000, 0x00000000, 0xc0008000, 0xc0000000 },
};
