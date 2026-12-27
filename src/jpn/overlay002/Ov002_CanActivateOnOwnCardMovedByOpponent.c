#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

/* Event 27 tests bit 23 separately for the two back-row triggers. */
typedef struct {
    u32 copy : 9;
    u32 controller : 1;
    u32 slot : 4;
    u32 : 4;
    u32 sourcePlayer : 1;
    u32 destination : 4;
    u32 bit23 : 1;
    u32 : 8;
} MoveDetails;

extern unsigned int Card_GetType(int id);
extern int Card_IsMonster(int id);

int Ov002_CanActivateOnOwnCardMovedByOpponent(Ov002Effect *effect) {
    MoveDetails *details = (MoveDetails *)&effect->value;
    int id;

    if (effect->event != 0x1b) {
        return 0;
    }
    if (details->sourcePlayer != effect->player && details->controller == effect->player) {
        id = DUEL.records[details->copy].id;
        switch (effect->id) {
        case GUST:
            if (details->slot >= FIRST_BACK_ROW && Card_GetType(id) != CARD_TYPE_TRAP) {
                if (details->bit23 == 0 && details->destination == GRAVE) {
                    return 1;
                }
            }
            return 0;
        case DRIVING_SNOW:
            if (details->slot >= FIRST_BACK_ROW && Card_GetType(id) == CARD_TYPE_TRAP) {
                if (details->bit23 == 0 && details->destination == GRAVE) {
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
