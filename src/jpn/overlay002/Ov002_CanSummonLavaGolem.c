#include "../game/ov002_summon.h"

/* Interior label for the flags of the player effect slot. */
extern char gOv002_Duel_PlayerFlags[];
enum { MASK_OF_RESTRICT = 0x13f2 };

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);

int Ov002_CanSummonLavaGolem(int player) {
    int playerOffset = (player & 1) * sizeof(Ov002Player);
    int count = 0;
    int playerFlags = *(int *)(gOv002_Duel_PlayerFlags + playerOffset);
    int slot, opponent;

    if (((u32)playerFlags >> 17) & 1) {
        return count;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, ULTIMATE_OFFERING) != 0) {
        return count;
    }
    if (Ov002_CountActiveCards(MASK_OF_RESTRICT) > 0) {
        return count;
    }

    slot = count;
    opponent = 1 - player;
    do {
        if (Ov002_CanTribute(opponent, opponent, slot) != 0) {
            count++;
        }
        slot++;
    } while (slot <= LAST_MONSTER_SLOT);

    return count >= 2;
}
