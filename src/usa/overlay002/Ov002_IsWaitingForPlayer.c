#include "../game/ov002_command.h"
#include "game/ov002_screen.h"
#include "../game/ov002_turn.h"

#define SELECTION_KIND (*(int *)TURN.padd48)    /* DUEL.selectionKind */

extern int Ov002_IsScreenCommandBusy(int screen);
extern int Ov002_IsAdjustedLinkBalancePositive(void);

/* Whether the duel appears to wait on this player; 0 while a command is queued or running. The
 * computer, the local player and the other console are each tested differently. */
int Ov002_IsWaitingForPlayer(int player) {
    int active = COMMAND_QUEUE.active;

    if (active != 0 || COMMAND_QUEUE.count != 0) {
        return 0;
    }
    if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
        if (TURN.turnPlayer == player && TURN.idle != 0 && TURN.turnStep == 3) {
            return 1;
        }
        return 0;
    }
    if (player == DUEL_INFO.localPlayer) {
        if (SELECTION_KIND != 0 || Ov002_IsScreenCommandBusy(SCREEN_PROMPT) != 0 ||
                Ov002_IsScreenCommandBusy(SCREEN_CARD_LIST) != 0) {
            return 1;
        }
        return 0;
    }
    if (LINK_BUFFER.resultReady == 0 && active == 0) {
        if (Ov002_IsAdjustedLinkBalancePositive() != 0) {
            return 1;
        }
    }
    return 0;
}
