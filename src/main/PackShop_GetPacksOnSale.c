/* Each even school level adds a pack. The switch falls through to include earlier levels. */
#include "game/save_io.h"

typedef struct {
    char pad[0x62];
    unsigned short level;
} PlayerLevel;

extern PlayerLevel data_0210593c;
extern int SysWork_CheckFirstShip(void);
extern int SysWork_CheckSecondShip(void);

unsigned int PackShop_GetPacksOnSale(void) {
    unsigned int onSale = 0;
    int i;
    int level;

    for (i = 0; i < 4; i++) {
        onSale |= 1 << i;
    }
    level = data_0210593c.level;
    if (level > 28) {
        level = 28;
    }
    if (level % 2 != 0) {
        level--;
    }
    switch (level) {
    case 28:
        onSale |= 0x2000000;
    case 26:
        onSale |= 0x1000000;
    case 24:
        onSale |= 0x800000;
    case 22:
        onSale |= 0x400000;
    case 20:
        onSale |= 0x200000;
    case 18:
        onSale |= 0x80000;
    case 16:
        onSale |= 0x20000;
    case 14:
        onSale |= 0x4000;
    case 12:
        onSale |= 0x1000;
    case 10:
        onSale |= 0x400;
    case 8:
        onSale |= 0x200;
    case 6:
        onSale |= 0x100;
    case 4:
        onSale |= 0x40;
    case 2:
        onSale |= 0x10;
    }
    if (SAVE_STATE.data.chapter >= 7) {
        onSale |= 0x80;
    }
    if (SAVE_STATE.data.chapter >= 24) {
        onSale |= 0x800;
    }
    if (SAVE_STATE.data.chapter >= 40) {
        onSale |= 0x40000;
    }
    if (SAVE_STATE.data.chapter >= 45) {
        onSale |= 0x100000;
    }
    if (SysWork_CheckFirstShip()) {
        if (SAVE_STATE.data.chapter >= 11) {
            onSale |= 0x20;
        }
        if (SAVE_STATE.data.chapter >= 18) {
            onSale |= 0x8000;
        }
    }
    if (SysWork_CheckSecondShip()) {
        if (SAVE_STATE.data.chapter >= 24) {
            onSale |= 0x2000;
        }
        if (SAVE_STATE.data.chapter >= 32) {
            onSale |= 0x10000;
        }
    }
    return onSale;
}
