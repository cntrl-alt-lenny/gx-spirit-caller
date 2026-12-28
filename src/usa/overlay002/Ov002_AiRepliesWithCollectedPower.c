#include "../game/ov002_ai.h"

extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, int player);
extern int Ov002_IsEquipCardAt(int player, int slot, int id);

int Ov002_AiRepliesWithCollectedPower(Ov002Effect *effect) {
    int i;

    if (Ov002_CountFittingSlotsOf(effect, effect->player) == 0) {
        return 0;
    }
    for (i = FIRST_BACK_ROW; i < FIELD_SLOT; i++) {
        int player = 1 - effect->player;
        if (DUEL.players[player & 1].slots[i].card.id != 0 && DUEL.players[player &
                1].slots[i].faceUp != 0) {
            if (Ov002_IsEquipCardAt(player, i, DUEL.players[player & 1].slots[i].card.id) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
