#include "../game/ov002_effect_steps.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_events.h"
#include "../game/ov002_summon.h"

/* Both sides, the turn player's first. */
int Ov002_ResolveCurseOfAnubis(Ov002Effect *effect) {
    int player, slot, i;

    Ov002_BeginEventGroup();
    for (i = 0; i < 2; i++) {
        player = TURN.turnPlayer ^ i;
        for (slot = 0; slot < MONSTER_SLOTS; slot++) {
            if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
                Ov002_TryChangePosition(effect, player, slot, 0, 0);
                Ov002_TryAddSlotEffect(effect, player, slot, effect->id, 2, 0);
            }
        }
    }
    Ov002_EndEventGroup();
    return 0;
}
