#include "../game/ov002_ai.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesChthonianAlliance(Ov002Effect *effect) {
    int target = Ov002_AiPickSlotByScore(effect->player, Ov002_GetFittingSlotsInCurrentMode(effect),
            (void *)Ov002_CountOtherFaceUpMonstersWithSameName);
    if (target >= 0) {
        if (Ov002_CountOtherFaceUpMonstersWithSameName(effect->player, target) != 0) {
            return 1;
        }
    }
    return 0;
}
