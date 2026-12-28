#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Card_IsMonster(int id);

int Ov002_CanActivateMonsterToGraveByBattle(Ov002Effect *effect, Ov002Effect *unusedContext) {
    DestructionEvent *details = (DestructionEvent *)&effect->value;

    if (effect->event == EVENT_DESTROYED) {
        if (details->destination != GRAVE) {
            return 0;
        }
        return Card_IsMonster(DUEL.records[details->copy].id) != 0;
    }
    return 0;
}
