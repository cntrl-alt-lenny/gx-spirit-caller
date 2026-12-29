#include "../game/ov002_player_fields.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_activation.h"

/* Event 6 is always allowed. The damage and destruction events each need their own bit in the
 * source slot's counter. */
int Ov002_CanActivateSummonOrMarkedBattleEffect(Ov002Effect *effect, Ov002Effect *context) {
    switch (effect->event) {
    case 6:
        return 1;
    case EVENT_DAMAGE: {
        int player = effect->player;
        int slot = effect->slot;
        if ((int)gOv002_Duel.players[player & 1].slots[slot].counter & 2) {
            return Ov002_CanActivateExtraAttack(effect, context);
        }
        break;
    }
    case EVENT_DESTROYED: {
        int player = effect->player;
        int slot = effect->slot;
        if ((int)gOv002_Duel.players[player & 1].slots[slot].counter & 4) {
            return Ov002_CanActivateMonsterToGraveByBattle(effect, context);
        }
        break;
    }
    }
    return 0;
}
