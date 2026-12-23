#include "../game/ov019_core.h"

/* The number of the portrait: that of the duelist at this point of the story. */
int Ov019_GetPortrait(DuelistInfo *info) {
    int duelist = info->duelist;

    switch (duelist) {
    case DUELIST_SYRUS:
        if (data_02104e6c.chapter >= 0x24) {
            duelist = DUELIST_SYRUS_2;
        }
        break;
    case DUELIST_CHUMLEY:
        if (data_02104e6c.chapter >= 0x29) {
            duelist = DUELIST_CHUMLEY_2;
        }
        break;
    case DUELIST_CHAZZ:
        if (data_02104e6c.chapter > 0x17) {
            duelist = DUELIST_CHAZZ_2;
        } else if (data_02104e6c.chapter == 0x17) {
            if (data_02104e6c.part >= 4) {
                duelist = DUELIST_CHAZZ_2;
            }
        }
        break;
    case DUELIST_ZANE:
        if (data_02104e6c.chapter > 0x2b) {
            duelist = DUELIST_DARK_ZANE;
        } else if (data_02104e6c.chapter == 0x2b) {
            if (data_02104e6c.part >= 3) {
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
