#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_events.h"
#include "../game/ov002_piles.h"

int Ov002_StartPhantasmalMartyrs(Ov002Effect *self) {
    unsigned int idx;
    if (self->event == EVENT_USE_SPELL_TRAP_TABLE) {
        return 1;
    }
    switch (gOv002_Chain.startState) {
    case 0:
        Ov002_BeginEventGroup();
        gOv002_Chain.startState++;
        return 0;
    case 1:
        idx = self->player;
        if ((int)gOv002_Duel.players[idx & 1].handCount != 0) {
            Ov002_SendHandCardToGrave(idx, gOv002_Duel.players[idx & 1].hand, 0);
            return 0;
        }
        Ov002_EndEventGroup();
        gOv002_Chain.startState++;
        return 0;
    }
    return 1;
}
