#include "../game/ov019_core.h"

/* The number of the portrait: that of the duelist at this point of the story. */
int Ov019_GetPortrait(DuelistInfo *info) {
    int duelist = info->duelist;

    switch (duelist) {
    case DUELIST_SYRUS:
        if ((u32)gSave.system.chapter >= 0x24) {
            duelist = DUELIST_SYRUS_2;
        }
        break;
    case DUELIST_CHUMLEY:
        if ((u32)gSave.system.chapter >= 0x29) {
            duelist = DUELIST_CHUMLEY_2;
        }
        break;
    case DUELIST_CHAZZ:
        if ((u32)gSave.system.chapter > 0x17) {
            duelist = DUELIST_CHAZZ_2;
        } else if ((u32)gSave.system.chapter == 0x17) {
            if (gSave.system.part >= 4) {
                duelist = DUELIST_CHAZZ_2;
            }
        }
        break;
    case DUELIST_ZANE:
        if ((u32)gSave.system.chapter > 0x2b) {
            duelist = DUELIST_DARK_ZANE;
        } else if ((u32)gSave.system.chapter == 0x2b) {
            if (gSave.system.part >= 3) {
                duelist = DUELIST_DARK_ZANE;
            }
        }
        break;
    case DUELIST_BLAIR:
        duelist = DUELIST_BLAIR_2;
        break;
    }
    return duelist;
}
