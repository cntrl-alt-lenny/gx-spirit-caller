#include "game/ov002_effect_cards.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_events.h"

int Ov002_StartSerialSpell(Ov002Effect *effect, Ov002Effect *previous) {
    int side;
    switch (EFFECTS.startState) {
    case 0:
        Ov002_BeginEventGroup();
        EFFECTS.startState++;
        return 0;
    case 1:
        side = effect->player;
        if (gOv002_Duel.players[side & 1].handCount != 0) {
            Ov002_DiscardHandCardAsCost(side, 0);
            return 0;
        }
        Ov002_EndEventGroup();
        if (previous->id == DRAGONS_GUNFIRE) {
            effect->targets[2] = previous->targets[2];
        }
        EFFECTS.startState++;
        return 0;
    default:
        return 1;
    }
}
