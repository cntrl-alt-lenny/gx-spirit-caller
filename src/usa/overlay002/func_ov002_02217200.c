#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_ReturnSlotToHand(int, int, int);

int func_ov002_02217200(int effect) {
    Ov002BattleCard *entry = &gOv002_BattleSides[DUEL.turnPlayer];
    if (entry->destroy == 0) {
        Ov002CardWord *word = &DUEL.players[entry->player & 1].slots[entry->slot].card;
        if (entry->packed == (COPY_AT(word))) {
            Ov002_ReturnSlotToHand(effect, entry->player, entry->slot);
        }
    }
    return 0;
}
