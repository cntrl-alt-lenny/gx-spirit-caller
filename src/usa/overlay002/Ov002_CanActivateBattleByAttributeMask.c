#include "../game/ov002_duel.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern char gOv002_Duel_SlotCounter[]; /* The first slot's counter. */

/* Before damage calculation the defender must have an attribute in the mask that is kept in the
 * source slot's counter. Every other event passes. */
int Ov002_CanActivateBattleByAttributeMask(Ov002Effect *effect, Ov002Effect *unusedContext) {
    if (effect->event == EVENT_BEFORE_CALCULATION) {
        u32 attributes;
        u32 picked;

        if (gOv002_Battle.direct != 0) {
            return 0;
        }
        if (ACTIVE(PLAYER_OFFSET(gOv002_Battle.other), gOv002_Battle.otherSlot) == 0) {
            return 0;
        }
        attributes = Ov002_GetSlotAttributeMask(gOv002_Battle.other, gOv002_Battle.otherSlot);
        picked = gOv002_Duel.players[effect->player & 1].slots[effect->slot].counter;
        if (picked & attributes) {
            return 1;
        }
        return 0;
    }
    return 1;
}
