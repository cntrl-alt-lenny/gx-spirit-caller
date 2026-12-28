#include "../game/ov002_chain.h"

extern int Ov002_CanActivateReviveUnmarkedSelf(Ov002Effect *effect, Ov002Effect *context);
extern void Ov002_QueueAddSlotEffectForCopy(int copy, int effect, int kindAndParameter,
        unsigned short value);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);

/* Puts a lasting effect on this copy of the card, then summons it from the graveyard if it may be
 * summoned. The effect is put on it either way. */
int Ov002_ResolveTwinHeadedBehemoth(Ov002Effect *effect, Ov002Effect *context) {
    int graveIndex;
    int player;

    if (Ov002_CanActivateReviveUnmarkedSelf(effect, context) == 0) {
        return 0;
    }
    Ov002_QueueAddSlotEffectForCopy(effect->copy, effect->id, 5, 0);
    graveIndex = Ov002_FindInGrave(effect->player, effect->copy);
    if (graveIndex < 0) {
        goto done;
    }
    player = effect->player;
    if (Ov002_CanSpecialSummonFromGrave(player, player, graveIndex) != 0) {
        player = effect->player;
        Ov002_StartSpecialSummonAskPosition(player, &DUEL.players[player & 1].grave[graveIndex], 1, 1);
    }
done:
    return 0;
}
