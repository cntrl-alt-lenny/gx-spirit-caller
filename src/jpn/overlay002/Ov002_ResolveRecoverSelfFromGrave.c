#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInGrave(unsigned player, unsigned copy);
extern int func_ov002_021d7c1c(void *self, int player, void *card);

int Ov002_ResolveRecoverSelfFromGrave(Ov002Effect *effect, int unusedPrevious) {
    int idx;
    char *ptr;

    idx = Ov002_FindInGrave(effect->player, effect->copy);
    if (idx >= 0) {
        ptr = ((char *)&DUEL) + (effect->player & 1) * (int)sizeof(Ov002Player) + 0x418 + idx * 4;
        func_ov002_021d7c1c(effect, effect->player, ptr);
    }
    return 0;
}
