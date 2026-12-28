#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_GetSlotCardId(int player, int slot);

/* 3 for a face-up monster of three card ids whose slot flags 1, 2 and 6 are clear, else 0. Callers test
 * bit 0 for the effects of the card's own side and bit 1 for those of the other side. Always 0 while
 * the word at EFFECTS.pad5c4 is set. */
int Ov002_GetTrapImmunityMask(int player, int slot) {
    int id = Ov002_GetSlotCardId(player, slot);

    if (id == 0) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (*(int *)EFFECTS.pad5c4 != 0) {
        return 0;
    }
    if (ACTIVE(PLAYER_OFFSET(player), slot) == 0) {
        return 0;
    }
    if (((FLAGS(PLAYER_OFFSET(player), slot) >> 6) & 1) == 0) {
        if ((((FLAGS(PLAYER_OFFSET(player), slot) >> 1) |
              (FLAGS(PLAYER_OFFSET(player), slot) >> 2)) & 1) == 0) {
            switch (id) {
            case 0x1437:
            case ELEMENTAL_HERO_WILDHEART:
            case 0x19c3:
                return 3;
            }
        }
    }
    return 0;
}
