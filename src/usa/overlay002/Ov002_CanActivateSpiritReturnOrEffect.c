#include "../game/ov002_effect_steps.h"

extern int Ov002_DidOpponentTakeBattleDamage(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_CanActivateTurnMonsterFaceDown(Ov002Effect *effect, Ov002Effect *unusedContext);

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
