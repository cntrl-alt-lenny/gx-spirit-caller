#include "../game/ov002_effect_steps.h"

extern char data_ov002_022cf09c[];
extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, int);

int Ov002_CanActivateOnceWithDeck(Ov002Effect *effect, int context) {
    unsigned int v = *(unsigned int *)(data_ov002_022cf09c + (effect->player & 1) *
            (int)sizeof(Ov002Player));

    if (v == 0) {
        return 0;
    }
    return Ov002_CanActivateOncePerTurn(effect, context);
}
