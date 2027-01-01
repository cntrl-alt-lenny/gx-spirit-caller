#include "game/ov002_ai_state.h"
#include "game/ov002_turn.h"
#include "game/card_ids.h"
#include "game/ov002_queue.h"
#include "game/ov002_slot_effects.h"

int Ov002_StartTurn(void) {
    int side = DUEL.turnPlayer;

    switch (DUEL.stepState) {
    case 0:
        Ov002_QueueCommand(
                (side != 0 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_WAIT_FOR_TURN_DISPLAY, 0, 0, 0);
        if (PLAYER_TYPE[side] == COMPUTER_PLAYER) {
            Ov002_ClearDuelBytes(&gOv002_AiState, sizeof(gOv002_AiState));
        }
        DUEL.stepState++;
        return 0;
    case 1:
        if (Ov002_SlotHasEffect(side, PLAYER_EFFECTS, GAMBLE) != 0) {
            Ov002_QueueSetPlayerFlag(side, PLAYER_TURN_SKIPPED_BIT, 1);
        }
        if (DUEL.duelKind != 1 && DUEL.turnCount == DUEL.timeUpTurn + 1) {
            Ov002_QueueCommand(
                    (side != 0 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SHOW_TIME_UP, 1, 0, 0);
        }
        if (DUEL.turnCount == DUEL.timeUpTurn + 4) {
            Ov002_QueueCommand(
                    (side != 0 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SHOW_TIME_UP, 2, 0, 0);
        }
        break;
    }
    return 1;
}
