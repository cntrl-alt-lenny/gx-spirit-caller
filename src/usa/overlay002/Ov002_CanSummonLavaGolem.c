#include "game/ov002_effect_cards.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_summon_rules.h"

/* Interior label for the flags of the player effect slot. */
extern char gOv002_Duel_PlayerFlags[];

int Ov002_CanSummonLavaGolem(int player) {
    int count = 0;
    int playerFlags = (int)gOv002_Duel.players[player & 1].slots[PLAYER_EFFECTS].flags;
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
