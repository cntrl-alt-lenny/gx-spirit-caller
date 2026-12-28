#include "../game/ov002_effect_steps.h"

extern char gOv002_HandCounts[];
extern int Ov002_CountHandExceptSource(Ov002Effect *, int bit0);

int Ov002_CanActivateWithCardsInBothHands(Ov002Effect *effect) {
    int handCount = *(int *)(gOv002_HandCounts + ((1 - effect->player) & 1) *
            (int)sizeof(Ov002Player));

    if (handCount != 0) {
        if (Ov002_CountHandExceptSource(effect, effect->player) > 0) {
            return 1;
        }
    }
    return 0;
}
