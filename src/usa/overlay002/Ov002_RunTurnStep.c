#include "../game/ov002_turn.h"
#include "game/card_ids.h"

typedef int (*TurnStep)(void);
extern TurnStep data_ov002_022ca898[];
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_RunLastTurn(void);

int Ov002_RunTurnStep(void) {
    TurnStep step;

    if (Ov002_SlotHasEffect(DUEL.turnPlayer, PLAYER_EFFECTS, LAST_TURN) != 0) {
        if (Ov002_RunLastTurn() == 0) {
            return 0;
        }
    }
    step = data_ov002_022ca898[DUEL.turnStep];
    if (step != 0) {
        if (step() != 0) {
            DUEL.stepState = 0;
            DUEL.turnStep++;
        }
        return 0;
    }
    return 1;
}
