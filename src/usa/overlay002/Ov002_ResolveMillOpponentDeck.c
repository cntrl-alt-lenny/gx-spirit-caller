#include "../game/ov002_effect_steps.h"

extern int Ov002_CountInGrave(int side, unsigned int id);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);

int Ov002_ResolveMillOpponentDeck(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int r = 1;

    switch (effect->id) {
    case NEEDLE_WORM:
        r = 5;
        break;
    case 0x1744:
        r = 2;
        break;
    case 0x19d0:
        r = Ov002_CountInGrave(effect->player, effect->id);
        break;
    }
    Ov002_SendDeckTopToGrave(1 - effect->player, r, 1);
    return 0;
}
