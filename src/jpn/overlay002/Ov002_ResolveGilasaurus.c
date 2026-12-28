#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummon(int player);
extern void Ov002_RequestCardPrompt(int player, int effectId);
extern void Ov002_RequestGraveCardChoice(int player, int effectId, int filter);
extern int Ov002_FindInGrave(int player, int copy);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp,
        int sourceAndFlags);

int Ov002_ResolveGilasaurus(Ov002Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_ListCards(1 - effect->player, effect->id, 0) == 0) {
            return 0;
        }
        if (Ov002_CountFreeMonsterZones(1 - effect->player) == 0) {
            return 0;
        }
        if (Ov002_CanSpecialSummon(1 - effect->player) == 0) {
            return 0;
        }
        Ov002_RequestCardPrompt(1 - effect->player, effect->id);
        return 0x7f;
    case 0x7f:
        if (DUEL.replyValues[0] == 0) {
            return 0;
        }
        Ov002_RequestGraveCardChoice(1 - effect->player, effect->id, 0);
        return 0x7e;
    case 0x7e:
        {
            int graveIndex;
            int side = 1 - effect->player;
            graveIndex = Ov002_FindInGrave(side, DUEL.replyValues[0]);
            /* graveIndex now holds the card's address to keep the same register. */
            graveIndex = (int)&DUEL.players[side & 1].grave[graveIndex];
            Ov002_StartSpecialSummonAskPosition(side, (Ov002CardWord *)graveIndex, 1, 0);
            return 0x7d;
        }
    }
    return 0;
}
