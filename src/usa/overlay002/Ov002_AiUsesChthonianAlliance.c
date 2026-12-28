#include "../game/ov002_ai.h"

extern int Ov002_GetFittingSlotsInCurrentMode(Ov002Effect *effect);
extern int Ov002_AiPickSlotByScore(int player, unsigned int mask, Ov002AiScore scoreSlot);
extern int Ov002_CountOtherFaceUpMonstersWithSameId(int player, int slot);

int Ov002_AiUsesChthonianAlliance(Ov002Effect *effect) {
    int target = Ov002_AiPickSlotByScore(effect->player, Ov002_GetFittingSlotsInCurrentMode(effect),
            (void *)Ov002_CountOtherFaceUpMonstersWithSameId);
    if (target >= 0) {
        if (Ov002_CountOtherFaceUpMonstersWithSameId(effect->player, target) != 0) {
            return 1;
        }
    }
    return 0;
}
