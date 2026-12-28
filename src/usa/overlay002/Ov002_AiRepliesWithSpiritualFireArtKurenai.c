#include "../game/ov002_ai.h"

extern int Ov002_GetFittingSlotsInCurrentMode(Ov002Effect *effect);
extern int Ov002_AiPickSlotByScore(int player, unsigned int mask, Ov002AiScore scoreSlot);
extern int Ov002_GetSlotBaseAttack(int player, int slot);
extern int Ov002_AiScoreByBaseAttack(int player, int slotIndex);

int Ov002_AiRepliesWithSpiritualFireArtKurenai(Ov002Effect *effect) {
    int mask = Ov002_GetFittingSlotsInCurrentMode(effect);
    int result = Ov002_AiPickSlotByScore(effect->player, mask, Ov002_AiScoreByBaseAttack);

    if (result >= 0) {
        int value = Ov002_GetSlotBaseAttack(effect->player, result);
        if (DUEL.players[(1 - effect->player) & 1].lifePoints <= value) {
            return 1;
        }
    }
    return 0;
}
