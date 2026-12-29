#include "../game/ov002_effect_steps.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_events.h"

/* Discards the whole hand as a cost, one card at each call. Event 35 has no cost. */
int Ov002_StartDiscardHandUnlessCostSkipped(Ov002Effect *effect) {
    if (effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
        return 1;
    }

    switch (EFFECTS.startState) {
    case 0:
        Ov002_BeginEventGroup();
        EFFECTS.startState++;
        return 0;
    case 1: {
        int player = effect->player;

        if (DUEL.players[player & 1].handCount != 0) {
            Ov002_DiscardHandCardAsCost(player, 0);
            return 0;
        }
        Ov002_EndEventGroup();
        EFFECTS.startState++;
        return 0;
    }
    default:
        return 1;
    }
}
