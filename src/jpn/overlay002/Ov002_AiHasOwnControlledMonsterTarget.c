#include "../game/ov002_ai.h"
#include "../game/card_text.h"
#include "../game/ov002_slot_stats.h"

extern int Card_IsToken(int id);

int Ov002_AiHasOwnControlledMonsterTarget(Ov002Effect *effect, Ov002Effect *previous) {
    int i;
    int side, slot, id;
    int pair;

    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    for (i = 0; i < previous->targetCount; i++) {
        pair = Ov002_GetTargetSlot(previous, i);
        side = (u8)pair;
        slot = (u8)((u16)pair >> 8);
        if (side == effect->player && slot <= 4) {
            id = DUEL.players[side & 1].slots[slot].card.id;
            if (Card_IsMonster(id) != 0 && Card_IsToken(id) == 0) {
                if (Ov002_GetSlotController(side, slot, 1) == effect->player) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
