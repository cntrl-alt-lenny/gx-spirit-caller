#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_events.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_resolve_moves.h"

/* Recover the last remaining target first. The copy may have left the Graveyard. */
int Ov002_ResolveRecoverGraveTargets(Ov002Effect *effect) {
    int copyOrIndex;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        Ov002_BeginEventGroup();
    case 0x7f:
        if (effect->targetCount != 0) {
            copyOrIndex = Ov002_GetTargetCopy(effect, effect->targetCount - 1);
            copyOrIndex = Ov002_FindInGrave(effect->player, copyOrIndex);
            if (copyOrIndex >= 0) {
                Ov002_ReturnGraveCardToHandOrExtra(effect, effect->player,
                        &DUEL.players[effect->player & 1].grave[copyOrIndex]);
            }
            effect->targetCount = (unsigned short)(effect->targetCount + 0xffff);
            return 0x7f;
        }
        Ov002_EndEventGroup();
    }
    return 0;
}
