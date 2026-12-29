#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_battle.h"

int Ov002_CanActivateSpiritReturnOrEffect(Ov002Effect *effect, Ov002Effect *context) {
    if (effect->category == 1 && effect->event == 5) {
        return 2;
    }
    switch (effect->id) {
    case 0x1506:
        return Ov002_DidOpponentTakeBattleDamage(effect, context);
    case TSUKUYOMI:
        return Ov002_CanActivateTurnMonsterFaceDown(effect, context);
    default:
        return 1;
    }
}
