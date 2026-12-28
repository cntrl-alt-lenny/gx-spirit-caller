#include "../game/ov002_ai.h"

extern int Ov002_GetFittingSlotsInCurrentMode(Ov002Effect *effect);
extern int Ov002_AiPickSlotByScore(int player, unsigned int mask, Ov002AiScore scoreSlot);
extern int Ov002_GetSlotBaseAttack(int player, int slot);
extern int Ov002_AiScoreByBaseAttack(int player, int slotIndex);

int Ov002_AiRepliesWithEdgeHammer(Ov002Effect *effect) {
    int mask;
    int targetSlot;

    effect->startOK = 1;
    mask = Ov002_GetFittingSlotsInCurrentMode(effect);
    targetSlot = Ov002_AiPickSlotByScore(1 - effect->player, mask, Ov002_AiScoreByBaseAttack);
    effect->startOK = 0;
    if (targetSlot >= 0) {
        int baseAttack = Ov002_GetSlotBaseAttack(1 - effect->player, targetSlot);
        if (DUEL.players[(1 - effect->player) & 1].lifePoints <= baseAttack) {
            return 1;
        }
    }
    return 0;
}
