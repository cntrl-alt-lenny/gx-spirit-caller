#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

/* Only the opposing monster that is attacking, if it is face up and not immune. */
int Ov002_FitsSlotDCounter(Ov002Effect *effect, int player, int slot) {
    Ov002CardWord *card;

    if (player == effect->player) {
        return 0;
    }
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    card = (Ov002CardWord *)((char *)&DUEL + PLAYER_OFFSET(player) + 0x30 + SLOT_OFFSET(slot));
    if (card->id == 0) {
        return 0;
    }
    if (ACTIVE(PLAYER_OFFSET(player), slot) == 0) {
        return 0;
    }
    if (gOv002_Battle.player != player || gOv002_Battle.slot != slot) {
        return 0;
    }
    return Ov002_IsSlotUnaffectedByEffect(effect, player, slot) == 0 ? 1 : 0;
}
