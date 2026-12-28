#include "../game/ov002_ai.h"

extern int Ov002_AiCanReplaceDifferentFieldSpell(Ov002Effect *effect, Ov002Effect *);
extern int Ov002_CanActivateEffect(Ov002Effect *effect, Ov002Effect *context);

int Ov002_AiShouldActivateFieldEffect(Ov002Effect *effect, Ov002Effect *previous) {
    int canActivate;

    if (effect->category == 0) {
        if (Ov002_AiCanReplaceDifferentFieldSpell(effect, previous) == 0) {
            return 0;
        }
        effect->category = 3;
        canActivate = Ov002_CanActivateEffect(effect, previous);
        effect->category = 0;
        return canActivate;
    }
    return 1;
}
