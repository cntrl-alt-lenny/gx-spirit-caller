#include "game/ov002_effect_steps.h"
#include "game/ov002_battle.h"
#include "game/card_text.h"

extern unsigned int Card_GetType(int id);

int Ov002_CanActivateOnOwnCardMovedByOpponent(Ov002Effect *effect) {
    SlotDepartureEvent *details = &effect->departure;
    int id;

    if (effect->event != EVENT_SLOT_DEPARTURE) {
        return 0;
    }
    if (details->sourcePlayer != effect->player && details->controller == effect->player) {
        id = DUEL.records[details->copy].id;
        switch (effect->id) {
        case GUST:
            if (details->slot >= FIRST_BACK_ROW && Card_GetType(id) != CARD_TYPE_TRAP) {
                if (details->skipCheck == 0 && details->destination == GRAVE) {
                    return 1;
                }
            }
            return 0;
        case DRIVING_SNOW:
            if (details->slot >= FIRST_BACK_ROW && Card_GetType(id) == CARD_TYPE_TRAP) {
                if (details->skipCheck == 0 && details->destination == GRAVE) {
                    return 1;
                }
            }
            return 0;
        case MAJOR_RIOT:
            if (details->slot < MONSTER_SLOTS && Card_IsMonster(id) != 0) {
                if (details->destination == HAND) {
                    return 1;
                }
            }
            return 0;
        }
    }
    return 0;
}
