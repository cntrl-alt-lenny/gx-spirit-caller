#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/card_text.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateMonsterToGraveByBattle(Ov002Effect *effect, Ov002Effect *unusedContext) {
    SlotDepartureEvent *details = &effect->departure;

    if (effect->event == EVENT_DESTROYED) {
        if (details->destination != GRAVE) {
            return 0;
        }
        return Card_IsMonster(DUEL.records[details->copy].id) != 0;
    }
    return 0;
}
