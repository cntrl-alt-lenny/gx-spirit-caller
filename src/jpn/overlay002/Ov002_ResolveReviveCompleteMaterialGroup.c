#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInGrave(int player, int copy);
extern void *Ov002_GetCardWordByCopy(int copy);
extern int Ov002_CountFreeMonsterZones(int);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);
extern int Ov002_CanSpecialSummon(int);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern void func_ov002_0227acc8(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);

int Ov002_ResolveReviveCompleteMaterialGroup(Ov002Effect *effect) {
    int n;

    switch (effect->id) {
    case VALKYRION_THE_MAGNA_WARRIOR:
        n = 3;
        break;
    case 0x156a:
        n = 2;
        break;
    case 0x18a4:
        n = 3;
        break;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CountFreeMonsterZones(effect->player) < n) {
            return 0;
        }
        if (Ov002_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        for (n = 0; n < effect->unk7; n++) {
            int copy = Ov002_GetTargetCopy(effect, n);
            int index = Ov002_FindInGrave(effect->player, copy);
            if (index < 0) {
                return 0;
            }
            if (func_ov002_021c3304(effect->player, effect->player, index) == 0) {
                return 0;
            }
        }
        EFFECTS.targetIndex = 0;
        func_ov002_021e2a4c();
        return 0x7f;
    case 0x7f: {
        int copy = Ov002_GetTargetCopy(effect, EFFECTS.targetIndex);
        Ov002CardWord *card = Ov002_GetCardWordByCopy(copy);
        func_ov002_0227acc8(effect->player, card, 1, effect->id << 16);
    }
        EFFECTS.targetIndex++;
        return EFFECTS.targetIndex < n ? 0x7f : 0x7e;
    case 0x7e:
        func_ov002_021e2b6c();
        return 0;
    }
    return 0;
}
