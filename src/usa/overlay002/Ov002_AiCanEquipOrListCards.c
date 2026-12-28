#include "../game/ov002_ai.h"

extern int Ov002_GetCardListArgument(Ov002Effect *self);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern int Ov002_AiPickEquipTarget(Ov002Effect *effect, int player, int exclude, int allowFallback);
extern int Ov002_AiAcceptsFieldDuplicate(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_AiCanEquipOrListCards(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->category == 0) {
        if (Ov002_AiPickEquipTarget(effect, effect->player, -1, 0) >= 0) {
            if (Ov002_AiAcceptsFieldDuplicate(effect, previous)) {
                return 1;
            }
        }
        return 0;
    } else {
        int value = Ov002_GetCardListArgument(effect);
        return Ov002_CountListableCards(effect->player ^ effect->swapPlayer, effect->id, value) > 0;
    }
}
