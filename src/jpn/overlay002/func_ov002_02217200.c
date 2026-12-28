#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_ReturnSlotToHand(Ov002Effect *effect, int player, int slot);

int Ov002_ResolveReturnAttackerToHand(Ov002Effect *effect) {
    Ov002BattleCard *entry = &gOv002_BattleSides[DUEL.turnPlayer];
    if (entry->destroy == 0) {
        Ov002CardWord *word = &DUEL.players[entry->player & 1].slots[entry->slot].card;
        if (entry->packed == (COPY_AT(word))) {
            Ov002_ReturnSlotToHand(effect, entry->player, entry->slot);
        }
    }
    return 0;
}
