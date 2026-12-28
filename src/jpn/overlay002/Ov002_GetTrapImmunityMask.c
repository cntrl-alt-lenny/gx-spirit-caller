#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_GetSlotCardId(int player, int slot);

/* Bit 0 covers traps on the monster's side, bit 1 traps on the other side. */
int Ov002_GetTrapImmunityMask(int player, int slot) {
    int id = Ov002_GetSlotCardId(player, slot);

    if (id == 0) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (EFFECTS.ignoreSpellTrapImmunity != 0) {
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
