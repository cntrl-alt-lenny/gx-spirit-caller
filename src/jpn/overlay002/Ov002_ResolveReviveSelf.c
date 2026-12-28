#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);

int Ov002_ResolveReviveSelf(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int graveIndex;
    Ov002CardWord *card;

    if (!Ov002_CountFreeMonsterZones(effect->player)) {
        return 0;
    }
    if (!Ov002_CanSpecialSummon(effect->player)) {
        return 0;
    }
    graveIndex = Ov002_FindInGrave(effect->player, effect->copy);
    if (graveIndex >= 0) {
        if (Ov002_CanSpecialSummonFromGrave(effect->player, effect->player, graveIndex)) {
            card = &DUEL.players[effect->player & 1].grave[graveIndex];
            Ov002_StartSpecialSummonAskPosition(effect->player, card, 1, effect->id << 16);
        }
    }
    return 0;
}
