#include "../game/ov002_battle.h"

extern int Ov002_GoesToGrave(int copy);
extern int Card_HasSameName(int first, int second);

int Ov002_CanActivateOnNamedMonsterSentToGrave(Ov002Effect *effect) {
    if (!Ov002_GoesToGrave(effect->copy)) {
        return 0;
    }

    if (effect->event != EVENT_DESTROYED && effect->event != EVENT_SLOT_DEPARTURE) {
        goto fail;
    }

    if (effect->departure.controller != effect->player) {
        goto fail;
    }
    if (effect->departure.slot > LAST_MONSTER_SLOT) {
        goto fail;
    }
    if (effect->departure.skipCheck != 0) {
        goto fail;
    }
    if (effect->departure.countsAsDestroyed == 0) {
        goto fail;
    }
    if (effect->departure.destination != GRAVE) {
        goto fail;
    }

    {
        Ov002CardRecord *record = &DUEL.records[effect->departure.copy];
        return Card_HasSameName(record->id, 0x1691);
    }

fail:
    return 0;
}
