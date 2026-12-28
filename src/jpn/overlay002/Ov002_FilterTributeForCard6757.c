#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"

extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_IsDestinyHero(int id);

int Ov002_FilterTributeForCard6757(int player, int area, int index) {
    int slot = area + index;

    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }

    if (Ov002_CanTribute(SUMMON.player, player, slot) == 0) {
        return 0;
    }

    if (SUMMON.count == 0) {
        if (player != SUMMON.player) {
            char *row = gOv002_Duel_SlotActive + (player & 1) * sizeof(Ov002Player);
            if (*(u16 *)(row + slot * sizeof(Ov002Slot)) == 0) {
                return 0;
            }
        }
        if (Card_IsDestinyHero(Ov002_GetSlotCardId(player, slot)) == 0) {
            return 0;
        }
    } else {
        u16 location;
        int i;

        for (i = 0; i < SUMMON.count; i++) {
            location = (u8)player | ((u8)slot << 8);
            if (location == SUMMON.list[i]) {
                return 0;
            }
        }
    }

    return PICK_TARGET_MASK;
}
