#include "../game/ov002_prediction.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_GetHandCardLevel(int side, int copy);
extern int Ov002_GetNormalSummonOrSetMaskByMode(int player, int copy, int mode, int option);

int Ov002_AiGetTributeCount(int player, int copy, int checkSet) {
    int id = DUEL.records[copy].id;
    int level = Ov002_GetHandCardLevel(player, copy);
    int mask;

    switch (id) {
    case OBELISK_THE_TORMENTOR:
    case SLIFER_THE_SKY_DRAGON:
    case THE_WINGED_DRAGON_OF_RA:
    case VICTORY_DRAGON:
    case 0x1725:
    case 0x1729:
    case 0x1985:
    case 0x1986:
    case 0x1b2e:
    case 0x1b2f:
        return 3;
    }
    if (level <= 4) {
        return 0;
    }
    if (checkSet) {
        mask = SET_MONSTER_MASK;
    } else {
        mask = NORMAL_SUMMON_MASK;
    }
    if (mask & Ov002_GetNormalSummonOrSetMaskByMode(player, copy, 2, 0)) {
        return id == 0x1864;
    }
    if (level <= 6) {
        return 1;
    }
    return 2;
}
