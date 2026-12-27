#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFreeMonsterZones(int bit);
extern int Ov002_CanSpecialSummon(int);
extern int Ov002_FindInGrave(unsigned player, unsigned copy);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);
extern void func_ov002_0227acc8(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);

int Ov002_ResolveReviveSelf(Ov002Effect *effect, int unusedPrevious) {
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
        if (func_ov002_021c3304(effect->player, effect->player, graveIndex)) {
            card = &DUEL.players[effect->player & 1].grave[graveIndex];
            func_ov002_0227acc8(effect->player, card, 1, effect->id << 16);
        }
    }
    return 0;
}
