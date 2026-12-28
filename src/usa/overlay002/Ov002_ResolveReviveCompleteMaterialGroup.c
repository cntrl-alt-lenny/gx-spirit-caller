#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInGrave(int player, int copy);
extern void *Ov002_GetCardWordByCopy(int copy);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern int Ov002_CanSpecialSummon(int a);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);

/* Start only if there are zones for the whole group and every chosen target is still in the grave
 * and can be summoned. Then try to summon the group, one monster a call. unk7 counts the chosen
 * targets. */
int Ov002_ResolveReviveCompleteMaterialGroup(Ov002Effect *effect) {
    int groupSize;
    int i;

    switch (effect->id) {
    case VALKYRION_THE_MAGNA_WARRIOR:
        groupSize = 3;
        break;
    case 0x156a:
        groupSize = 2;
        break;
    case 0x18a4:
        groupSize = 3;
        break;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CountFreeMonsterZones(effect->player) < groupSize) {
            return 0;
        }
        if (Ov002_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        for (i = 0; i < effect->unk7; i++) {
            int copy = Ov002_GetTargetCopy(effect, i);
            int graveIndex = Ov002_FindInGrave(effect->player, copy);

            if (graveIndex < 0) {
                return 0;
            }
            if (Ov002_CanSpecialSummonFromGrave(effect->player, effect->player, graveIndex) == 0) {
                return 0;
            }
        }
        EFFECTS.targetIndex = 0;
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f: {
        int copy = Ov002_GetTargetCopy(effect, EFFECTS.targetIndex);
        Ov002CardWord *card = Ov002_GetCardWordByCopy(copy);

        Ov002_StartSpecialSummonAskPosition(effect->player, card, 1, effect->id << 16);
        EFFECTS.targetIndex++;
        return EFFECTS.targetIndex < groupSize ? 0x7f : 0x7e;
    }
    case 0x7e:
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
