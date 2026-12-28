#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern char gOv002_Duel_SlotCounter[];
extern int Ov002_CanActivateExtraAttack(Ov002Effect *effect, Ov002Effect *context);
extern int Ov002_CanActivateMonsterToGraveByBattle(Ov002Effect *effect, Ov002Effect *unusedContext);

/* Event 6 is always allowed. The damage and destruction events each need their own bit in the
 * source slot's counter. */
int Ov002_CanActivateSummonOrMarkedBattleEffect(Ov002Effect *effect, Ov002Effect *context) {
    switch (effect->event) {
    case 6:
        return 1;
    case EVENT_DAMAGE: {
        int player = effect->player;
        int slot = effect->slot;
        if (*(int *)(gOv002_Duel_SlotCounter + PLAYER_OFFSET(player) + SLOT_OFFSET(slot)) & 2) {
            return Ov002_CanActivateExtraAttack(effect, context);
        }
        break;
    }
    case EVENT_DESTROYED: {
        int player = effect->player;
        int slot = effect->slot;
        if (*(int *)(gOv002_Duel_SlotCounter + PLAYER_OFFSET(player) + SLOT_OFFSET(slot)) & 4) {
            return Ov002_CanActivateMonsterToGraveByBattle(effect, context);
        }
        break;
    }
    }
    return 0;
}
