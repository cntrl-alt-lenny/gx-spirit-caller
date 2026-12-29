#include "../game/ov002_battle.h"
#include "../game/ov002_leave_field.h"

extern int Card_HasSameName(int first, int second);

int Ov002_CanActivateOnNamedMonsterSentToGrave(Ov002Effect *effect) {
    if (!Ov002_GoesToGrave(effect->copy)) {
        return 0;
    }

    if ((effect->event == EVENT_DESTROYED || effect->event == EVENT_SLOT_DEPARTURE) &&
            effect->departure.controller == effect->player) {
        if (effect->departure.slot <= LAST_MONSTER_SLOT && effect->departure.skipCheck == 0 &&
                effect->departure.countsAsDestroyed != 0) {
            if (effect->departure.destination == GRAVE) {
                Ov002CardRecord *record = &DUEL.records[effect->departure.copy];
                return Card_HasSameName(record->id, 0x1691);
            }
        }
    }
    return 0;
}
