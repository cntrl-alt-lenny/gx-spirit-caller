#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_queue_moves.h"

/* Temporarily resolve the chosen Trap under its own ID before removing its copy. */
int Ov002_ResolveCopyGraveEffectAndRemove(Ov002Effect *effect, Ov002Effect *previous) {
    int copy = Ov002_GetTargetCopy(effect, 0);
    int graveIndex;
    int result;
    switch (EFFECTS.startState) {
    case 0:
        if (effect->choiceCount != 0) {
            if (Ov002_FindInGrave(effect->player, copy) >= 0) {
                (EFFECTS.startState)++;
                return 1;
            }
        }
        return 0;
    case 1:
        effect->id = DUEL.records[copy].id;
        result = Ov002_ResolveEffect(effect, previous);
        effect->id = 0x1935;
        if (result != 0) {
            return result;
        }
        (EFFECTS.startState)++;
        return 1;
    case 2:
        graveIndex = Ov002_FindInGrave(effect->player, copy);
        if (graveIndex >= 0) {
            Ov002_QueueRemoveFromPlayByGraveCopy(effect->player,
                    &DUEL.players[effect->player & 1].grave[graveIndex], 0);
        }
        EFFECTS.startState = 0;
        return 0;
    default:
        return 0;
    }
}
