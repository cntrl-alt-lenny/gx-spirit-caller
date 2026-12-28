/* Ov002_ResolveCliffTheTrapRemover: targets[2] keeps the option that the player chose, counted
 * from 1: destroy the target, or send two cards from the opponent's Deck to the Grave. */
#include "../game/ov002_effect.h"

extern int Ov002_TryDestroyFirstTarget(Ov002Effect *effect);
extern void Ov002_SendDeckTopToGrave(int x, int a, int b);
int Ov002_ResolveCliffTheTrapRemover(Ov002Effect *effect) {
    switch (effect->targets[2]) {
    case 1:
        Ov002_TryDestroyFirstTarget(effect);
        break;
    case 2:
        Ov002_SendDeckTopToGrave(1 - effect->player, 2, 1);
        break;
    }
    return 0;
}
