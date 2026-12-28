#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect,
        Ov002Effect *unusedContext);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp,
        int sourceAndFlags);

/* Summons the targets from the graveyard, one at each call, while there are free zones. For
 * WATER_DRAGON there must be room for all that can be summoned. */
int Ov002_ResolveReviveEligibleGroupMembers(Ov002Effect *effect, Ov002Effect *context) {
    int i, count, graveIndex;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
            return 0;
        }
        if (effect->id == WATER_DRAGON) {
            count = 0;
            for (i = 0; i < effect->choiceCount; i++) {
                graveIndex = Ov002_FindInGrave(effect->player, Ov002_GetTargetCopy(effect, i));
                if (graveIndex >= 0 && Ov002_CanSpecialSummonFromGrave(effect->player,
                        effect->player, graveIndex) != 0) {
                    count++;
                }
            }
            if (Ov002_CountFreeMonsterZones(effect->player) < count) {
                return 0;
            }
        }
        Ov002_BeginEventGroup();
        EFFECTS.targetIndex = 0;
        return 0x7f;
    case 0x7f:
        if (EFFECTS.targetIndex < effect->choiceCount &&
                Ov002_CountFreeMonsterZones(effect->player) != 0) {
            graveIndex = Ov002_FindInGrave(effect->player,
                    Ov002_GetTargetCopy(effect, EFFECTS.targetIndex));
            if (graveIndex >= 0 && Ov002_CanSpecialSummonFromGrave(effect->player, effect->player,
                    graveIndex) != 0) {
                Ov002_StartSpecialSummonAskPosition(effect->player,
                        &DUEL.players[effect->player & 1].grave[graveIndex], 1, effect->id << 16);
            }
            EFFECTS.targetIndex++;
            return 0x7f;
        }
        return 0x7e;
    case 0x7e:
        Ov002_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}
