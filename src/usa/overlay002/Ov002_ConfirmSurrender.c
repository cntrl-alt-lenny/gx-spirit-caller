#include "../game/ov002_turn.h"
#include "game/ov002_result.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_queue.h"

void Ov002_ConfirmSurrender(void) {
    switch (DUEL.actionState) {
    case 0:
        if (DUEL.turnCount + 1 < 10) {
            Ov002_ShowPrompt(DUEL.selectionPlayer, 0x52);
            DUEL.selectionDone = 0;
        } else {
            Ov002_AskYesNo(6);
            DUEL.actionState = DUEL.actionState + 1;
        }
        break;
    case 1:
        if (DUEL.dialogResult != 0) {
            Ov002_QueueCommand((u16)((DUEL.selectedPlayer != 0 ? DUEL_CMD_PLAYER_BIT : 0) |
                                       DUEL_CMD_LOSE_DUEL),
                    RESULT_SURRENDER, 0, 0);
        }
        DUEL.selectionDone = 0;
        break;
    }
}
