#include "../game/ov002_effect_steps.h"

extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_FindInGrave(int player, int copy);
extern int func_ov002_021d7c1c(Ov002Effect *self, int player, int *card);

/* Recover the last remaining target first. The copy may have left the Graveyard. */
int Ov002_ResolveRecoverGraveTargets(Ov002Effect *effect) {
    int copyOrIndex;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        func_ov002_021e2a4c();
    case 0x7f:
        if (effect->targetCount != 0) {
            copyOrIndex = Ov002_GetTargetCopy(effect, effect->targetCount - 1);
            copyOrIndex = Ov002_FindInGrave(effect->player, copyOrIndex);
            if (copyOrIndex >= 0) {
                func_ov002_021d7c1c(effect, effect->player, (int *)&DUEL.players[effect->player &
                        1].grave[copyOrIndex]);
            }
            effect->targetCount = (unsigned short)(effect->targetCount + 0xffff);
            return 0x7f;
        }
        func_ov002_021e2b6c();
    }
    return 0;
}
