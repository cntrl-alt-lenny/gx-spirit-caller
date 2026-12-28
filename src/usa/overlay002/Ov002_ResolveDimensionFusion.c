#include "../game/ov002_effect_steps.h"

#define SUMMON_PLAYER EFFECTS.targetIndex

extern void *Ov002_GetCardWordByCopy(int copy);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummon(int player);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_RequestCardListChoice(int player, int effectId, int value);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp,
        int sourceAndFlags);

/* Save both summon permissions in targets[2..3] before resolving the turn player first. */
int Ov002_ResolveDimensionFusion(Ov002Effect *effect) {
    int side = SUMMON_PLAYER;
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        SUMMON_PLAYER = DUEL.turnPlayer;
        effect->targets[2] = Ov002_CanSpecialSummon(0);
        effect->targets[3] = Ov002_CanSpecialSummon(1);
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        if (effect->targets[side + 2] == 0) {
            return 0x78;
        }
        if (Ov002_CountFreeMonsterZones(side) < Ov002_ListCards(side, effect->id, 0))
            effect->targets[1] = Ov002_CountFreeMonsterZones(side);
        else
            effect->targets[1] = Ov002_ListCards(side, effect->id, 0);
        if (effect->targets[1] == 0) {
            return 0x78;
        }
        return 0x7e;
    case 0x7e:
        Ov002_RequestCardListChoice(side, effect->id, effect->targets[1]);
        effect->targets[0] = 0;
        return 0x7d;
    case 0x7d:
        if (effect->targets[0] >= effect->targets[1]) {
            return 0x78;
        }
        Ov002_StartSpecialSummonAskPosition(side,
                Ov002_GetCardWordByCopy(DUEL.replyValues[effect->targets[0] + 1]), 1, 0);
        effect->targets[0]++;
        return 0x7d;
    case 0x78:
        SUMMON_PLAYER = 1 - side;
        if (SUMMON_PLAYER != DUEL.turnPlayer) {
            return 0x7f;
        }
        Ov002_EndEventGroup();
        return 0;
    default: return 0;
    }
}
