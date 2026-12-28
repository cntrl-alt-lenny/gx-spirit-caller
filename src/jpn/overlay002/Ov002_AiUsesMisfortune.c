#include "../game/ov002_ai.h"

extern int Ov002_GetFittingSlotsInCurrentMode(Ov002Effect *effect);
extern int Ov002_AiPickSlotByScore(int player, unsigned int mask, Ov002AiScore scoreSlot);
extern int Ov002_GetSlotBaseAttack(int player, int slot);
extern int Ov002_AiScoreByBaseAttack(int player, int slotIndex);

int Ov002_AiUsesMisfortune(Ov002Effect *effect) {
    int mask = Ov002_GetFittingSlotsInCurrentMode(effect);
    int opponent = 1 - effect->player;
    int targetSlot = Ov002_AiPickSlotByScore(opponent, mask, Ov002_AiScoreByBaseAttack);

    if (targetSlot < 0) {
        goto fail;
    }
    opponent = 1 - effect->player;
    {
        int attack = Ov002_GetSlotBaseAttack(opponent, targetSlot);
        int half = attack / 2;
        opponent = 1 - effect->player;
        if (DUEL.players[opponent & 1].lifePoints <= attack / 2) {
            return 1;
        }
        if (half > 1000) {
            return 1;
        }
    }
fail:
    return 0;
}
