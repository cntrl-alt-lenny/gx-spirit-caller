#include "../game/ov002_chain.h"

extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummonExceptSource(int player, int sourceId);
extern int Ov002_GetTargetCopy(Ov002Effect *effect, int index);
extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp,
        int sourceAndFlags);

/* Summons the target if there is exactly one and it is still in a graveyard. Returns 1 then. */
int Ov002_TrySummonSingleGraveTarget(Ov002Effect *effect) {
    int player = effect->player ^ effect->swapPlayer;

    if (Ov002_CountFreeMonsterZones(player) == 0) {
        return 0;
    }
    if (Ov002_CanSpecialSummonExceptSource(effect->player, effect->id) == 0) {
        return 0;
    }
    if (effect->choiceCount != 1) {
        goto fail;
    }
    {
        int location;
        u32 area;
        u32 gravePlayer;
        u32 graveIndex;

        location = Ov002_FindCard(Ov002_GetTargetCopy(effect, 0));
        area = ((u16)location >> 8) & 0xff;
        gravePlayer = location & 0xff;
        graveIndex = (u16)((u32)location >> 16);

        if (area != GRAVE) {
            goto fail;
        }
        if (Ov002_CanSpecialSummonFromGrave(player, gravePlayer, graveIndex) == 0) {
            goto fail;
        }
        Ov002_StartSpecialSummonAskPosition(player, &DUEL.players[gravePlayer &
                1].grave[graveIndex], 1,
                (int)effect->id << 16);
    }
    return 1;

fail:
    return 0;
}
