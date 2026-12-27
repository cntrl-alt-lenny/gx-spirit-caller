#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "game/card_ids.h"

extern int Ov002_CountSlotEffects(int player, int slot, int effectId);
extern void Ov002_QueueShowCardEffect(int player, int cardId);
extern int Ov002_DrawCards(int player, int count);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);

int Ov002_ApplyGuardPenalty(void) {
    int pass;

    for (pass = 0; pass < 2; pass++) {
        int player = TURN.turnPlayer ^ pass;
        if (Ov002_CountSlotEffects(player, PLAYER_EFFECTS, GUARD_PENALTY)) {
            Ov002_QueueShowCardEffect(player, GUARD_PENALTY);
            Ov002_DrawCards(player, 1);
            Ov002_QueueRemoveSlotEffect(player, PLAYER_EFFECTS, GUARD_PENALTY, 0);
            return 1;
        }
    }
    return 0;
}
