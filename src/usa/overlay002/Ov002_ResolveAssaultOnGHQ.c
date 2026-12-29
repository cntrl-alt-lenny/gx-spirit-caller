#include "../game/ov002_effect_steps.h"
#include "../game/ov002_choose_targets.h"
#include "../game/ov002_piles.h"

int Ov002_ResolveAssaultOnGHQ(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        return Ov002_TryDestroyFirstTarget(effect) != 0 ? 0x7f : 0;
    case 0x7f:
        Ov002_SendDeckTopToGrave(1 - effect->player, 2, 1);
        return 0;
    }
    return 0;
}
