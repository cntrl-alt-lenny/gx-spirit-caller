#include "../game/ov002_turn.h"
#include "game/card_ids.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_slot_effects.h"

typedef int (*TurnStep)(void);
extern TurnStep gOv002_TurnSteps[];

int Ov002_RunTurnStep(void) {
    TurnStep step;

    if (Ov002_SlotHasEffect(DUEL.turnPlayer, PLAYER_EFFECTS, LAST_TURN) != 0) {
        if (Ov002_RunLastTurn() == 0) {
            return 0;
        }
    }
    step = gOv002_TurnSteps[DUEL.turnStep];
    if (step != 0) {
        if (step() != 0) {
            DUEL.stepState = 0;
            DUEL.turnStep++;
        }
        return 0;
    }
    return 1;
}
