#include "../game/ov002_ai.h"

extern int Ov002_AiAcceptsFieldDuplicate(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_AiFindPreferredTribute(int player, int forSummon);

int Ov002_AiUsesMassDriver(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->category == 0) {
        return Ov002_AiAcceptsFieldDuplicate(effect, previous);
    }
    return Ov002_AiFindPreferredTribute(effect->player, 0) >= 0;
}
