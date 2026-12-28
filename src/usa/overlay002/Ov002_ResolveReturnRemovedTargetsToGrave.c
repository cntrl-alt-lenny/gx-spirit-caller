#include "../game/ov002_effect_steps.h"

extern int Ov002_GoesToGraveByOwnerAndKind(int player, int kind);
extern u32 Ov002_FindCard(u32 copy);
extern void Ov002_QueueMoveCopyRemovedToGrave(u32 player, u32 copy);

/* Takes one target per step and returns it to the Graveyard if it is still among the removed
 * cards. unk7 counts the targets left. */
int Ov002_ResolveReturnRemovedTargetsToGrave(Ov002Effect *effect) {
    int copy;
    int location;
    int area;

    if (Ov002_GoesToGraveByOwnerAndKind(effect->player, 1) == 0) {
        return 0;
    }
    if (effect->unk7 == 0) {
        goto none_left;
    }
    copy = Ov002_GetTargetCopy(effect, effect->unk7 - 1);
    location = Ov002_FindCard(copy);
    area = ((u16)location >> 8) & 0xff;
    if (area == REMOVED) {
        Ov002_QueueMoveCopyRemovedToGrave(location & 0xff, copy);
    }
    effect->unk7--;
    return RESOLVE_BEGIN;
none_left:
    /* A second return statement keeps the original block layout. */
    return 0;
}
