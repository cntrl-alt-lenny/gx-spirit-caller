#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_CountFreeMonsterZones(int);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(void *effect, int);
extern void func_ov002_0227acc8(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);

int Ov002_ResolveReviveEligibleGroupMembers(Ov002Effect *effect, int previous) {
    int i, count, graveIndex;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
            return 0;
        }
        if (effect->id == WATER_DRAGON) {
            count = 0;
            for (i = 0; i < effect->unk7; i++) {
                graveIndex = Ov002_FindInGrave(effect->player, Ov002_GetTargetCopy(effect, i));
                if (graveIndex >= 0 && func_ov002_021c3304(effect->player, effect->player,
                        graveIndex) != 0) {
                    count++;
                }
            }
            if (Ov002_CountFreeMonsterZones(effect->player) < count) {
                return 0;
            }
        }
        func_ov002_021e2a4c();
        EFFECTS.targetIndex = 0;
        return 0x7f;
    case 0x7f:
        if (EFFECTS.targetIndex < effect->unk7 &&
                Ov002_CountFreeMonsterZones(effect->player) != 0) {
            graveIndex = Ov002_FindInGrave(effect->player, Ov002_GetTargetCopy(effect,
                    EFFECTS.targetIndex));
            if (graveIndex >= 0 && func_ov002_021c3304(effect->player, effect->player,
                        graveIndex) != 0) {
                func_ov002_0227acc8(effect->player,
                        &DUEL.players[effect->player & 1].grave[graveIndex], 1, effect->id << 16);
            }
            EFFECTS.targetIndex++;
            return 0x7f;
        }
        return 0x7e;
    case 0x7e:
        func_ov002_021e2b6c();
        return 0;
    default:
        return 0;
    }
}
