#include "../game/ov003_core.h"

/* Jaden and Chazz have a spirit beside them from a chapter of the story on. */
int Ov003_HasSpirit(Janken *janken, int duelist) {
    switch (duelist) {
    case DUELIST_JADEN:
        if ((u32)gSave.system.chapter >= 8) {
            return 1;
        }
        break;
    case DUELIST_CHAZZ_2:
        if ((u32)gSave.system.chapter >= 23) {
            return 1;
        }
        break;
    }
    return 0;
}
