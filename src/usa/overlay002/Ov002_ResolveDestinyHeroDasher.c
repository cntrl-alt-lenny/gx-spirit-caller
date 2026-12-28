#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect,
        Ov002Effect *unusedContext);
extern int Ov002_FindInHand(int player, u32 copy);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp,
        int sourceAndFlags);

int Ov002_ResolveDestinyHeroDasher(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) != 0) {
        int handIndex = Ov002_FindInHand(effect->player, effect->targets[0]);
        if (handIndex >= 0) {
            Ov002_StartSpecialSummonAskPosition(effect->player,
                    &DUEL.players[effect->player & 1].hand[handIndex], 1, effect->id << 16);
        }
    }
    return 0;
}
