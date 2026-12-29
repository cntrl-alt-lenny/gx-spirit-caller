#include "../game/ov019_core.h"

/* Says whether a duel spirit floats beside the portrait at this point of the story. */
int Ov019_HasSpirit(DuelistInfo *info, int duelist) {
    switch (duelist) {
    case DUELIST_JADEN:
        if ((u32)gSave.system.chapter >= 8) {
            return 1;
        }
        break;
    case DUELIST_CHAZZ_2:
        if ((u32)gSave.system.chapter >= 0x18) {
            return 1;
        }
        break;
    }
    return 0;
}
