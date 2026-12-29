#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

int Ov002_CanActivateOnTakingDamage(Ov002Effect *effect) {
    switch (effect->event) {
    case EVENT_DAMAGE:
        if (((effect->value << 10) >> 31) == effect->player) {
            return 1;
        }
        break;
    case 16:
        if (((effect->value << 15) >> 31) == effect->player) {
            return 1;
        }
        break;
    }
    return 0;
}
