#include "../game/ov002_records.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_chain.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);

void Ov002_RecordSpellTrapActivation(Ov002Effect *link, int index) {
    int opposing;
    unsigned int event;

    if (DUEL_INFO.localPlayer != (link->player ^ link->swapPlayer)) {
        return;
    }
    if (Card_GetType(link->id) == CARD_TYPE_TRAP) {
        Ov002_SetDuelRecord(RECORD_USED_TRAP, 1);
        if (link->category != 0) {
            return;
        }
        Ov002_AddToDuelRecord(RECORD_TRAP_COUNT, 1);
        if (Card_GetIcon(link->id) != 1) {
            return;
        }
        opposing = 0;
        if (index > 0 && link[-1].player != link->player) {
            opposing = 1;
        } else {
            if (link->id == NEGATE_ATTACK) {
                opposing = TURN.turnPlayer != link->player;
            }
            event = link->event;
            switch (event) {
            case RESPOND_NORMAL_SUMMON:
            case RESPOND_FLIP_SUMMON:
            case RESPOND_SPECIAL_SUMMON:
                opposing = ((Ov002SummonEvent *)&link->value)->player != link->player;
                break;
            }
        }
        if (opposing) {
            Ov002_AddToDuelRecord(RECORD_OPPOSING_TRAP_ICON_1, 1);
        }
    } else if (Card_GetType(link->id) == CARD_TYPE_SPELL) {
        Ov002_SetDuelRecord(RECORD_USED_SPELL, 1);
        if (link->category != 0) {
            return;
        }
        Ov002_AddToDuelRecord(RECORD_SPELL_COUNT, 1);
        if (TURN.turnPlayer != (DUEL_INFO.localPlayer ^ 1)) {
            return;
        }
        if (Card_GetIcon(link->id) != 5) {
            return;
        }
        Ov002_AddToDuelRecord(RECORD_OTHER_TURN_SPELL_ICON_5, 1);
    }
}
