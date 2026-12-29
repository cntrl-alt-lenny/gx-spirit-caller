#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"

int Ov002_AiUsesMassDriver(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->category == 0) {
        return Ov002_AiAcceptsFieldDuplicate(effect, previous);
    }
    return Ov002_AiFindPreferredTribute(effect->player, 0) >= 0;
}
