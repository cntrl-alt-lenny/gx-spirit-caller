#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"

/* Before damage calculation, unless both battle sides are the same player: the effect's own
 * card must be in Defence Position. */
int Ov002_CanActivateDefenceBattleEvent(Ov002Effect *effect, Ov002Effect *unusedContext) {
    if (effect->event == EVENT_BEFORE_CALCULATION) {
        if (BATTLE.player != BATTLE.other) {
            if (SLOT(effect->player, effect->slot).battlePosition != 0) {
                return 1;
            }
        }
    }
    return 0;
}
