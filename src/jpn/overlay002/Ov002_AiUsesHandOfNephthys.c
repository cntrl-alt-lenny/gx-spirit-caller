#include "../game/ov002_ai.h"

extern int Ov002_GetFittingSlotsInCurrentMode(Ov002Effect *effect);
extern int Ov002_AiPickExpendableSlot(int player, u32 mask, int limitTo1400);
extern int Ov002_AiHasListableCards(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_AiUsesHandOfNephthys(Ov002Effect *effect, Ov002Effect *previous) {
    int mask = Ov002_GetFittingSlotsInCurrentMode(effect);

    if (Ov002_AiPickExpendableSlot(effect->player, mask, 1) < 0) {
        return 0;
    }
    return Ov002_AiHasListableCards(effect, previous);
}
