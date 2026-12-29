#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_queue_moves.h"

/* Takes one target per step and returns it to the Graveyard if it is still among the removed
 * cards. choiceCount counts the targets left. */
int Ov002_ResolveReturnRemovedTargetsToGrave(Ov002Effect *effect) {
    int copy;
    int location;
    int area;

    if (Ov002_GoesToGraveByOwnerAndKind(effect->player, 1) == 0) {
        return 0;
    }
    if (effect->choiceCount == 0) {
        goto none_left;
    }
    copy = Ov002_GetTargetCopy(effect, effect->choiceCount - 1);
    location = Ov002_FindCard(copy);
    area = ((u16)location >> 8) & 0xff;
    if (area == REMOVED) {
        Ov002_QueueMoveCopyRemovedToGrave(location & 0xff, copy);
    }
    effect->choiceCount--;
    return RESOLVE_BEGIN;
none_left:
    /* A second return statement keeps the original block layout. */
    return 0;
}
