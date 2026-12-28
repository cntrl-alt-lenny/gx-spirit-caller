#include "../game/ov002_ai.h"

extern int Ov002_AiScoreCreatureSwapTarget(int player, int slotIndex);
extern int Ov002_CountMonsters(int player);
extern int Ov002_AiCompareBoards(int player);

int Ov002_AiUsesCreatureSwap(Ov002Effect *effect) {
    int i;

    for (i = 0; i < MONSTER_SLOTS; i++) {
        Ov002Slot *slots = DUEL.players[effect->player & 1].slots;
        if (slots[i].card.id) {
            if (Ov002_AiScoreCreatureSwapTarget(effect->player, i) != 0) {
                return 1;
            }
        }
    }
    if (Ov002_CountMonsters(1 - effect->player) == 1) {
        if (Ov002_AiCompareBoards(effect->player) < 0) {
            return 1;
        }
    }
    return 0;
}
