#include "../game/ov002_effect_steps.h"

extern char data_ov002_022cf098[];
extern int Ov002_CountHandExceptSource(Ov002Effect *, int bit0);

int Ov002_CanActivateWithCardsInBothHands(Ov002Effect *effect) {
    int handCount = *(int *)(data_ov002_022cf098 + ((1 - effect->player) & 1) *
            (int)sizeof(Ov002Player));

    if (handCount != 0) {
        if (Ov002_CountHandExceptSource(effect, effect->player) > 0) {
            return 1;
        }
    }
    return 0;
}
