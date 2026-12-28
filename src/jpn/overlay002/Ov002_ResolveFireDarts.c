#include "../game/ov002_chain.h"

extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);
extern void Ov002_RequestMultipleDiceRolls(int player, int slot, int count);

/* Rolls three dice, then requests damage to the other player of 100 times their sum. */
int Ov002_ResolveFireDarts(Ov002Effect *effect, Ov002Effect *previous) {
    if (EFFECTS.resolveResult == 0x7f) {
        goto rolled;
    }
    if (EFFECTS.resolveResult != 0x80) {
        goto done;
    }
    Ov002_RequestMultipleDiceRolls(effect->player, effect->slot, 3);
    return 0x7f;
rolled: {
    int sum = DUEL.replyValues[0] + DUEL.replyValues[1] + DUEL.replyValues[2];
    Ov002_DealEffectDamage(effect, 1 - effect->player, sum * 100);
}
done:
    return 0;
}
