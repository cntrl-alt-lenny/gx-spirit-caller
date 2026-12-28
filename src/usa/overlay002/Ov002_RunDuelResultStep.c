#include "../game/ov002_turn.h"
#include "../game/ov002_command.h"
#include "game/ov002_result.h"

extern int Ov002_IsPromptBusy(void);
/* Opens prompt mode 11 once the result command has finished. */
extern int Ov002_ShowResultPrompt(void);
extern void Ov002_SendShortLinkMessage(int message, int first, int second, int third);
extern void Ov002_QueueCommand(
        unsigned short command, unsigned short a, unsigned short b, unsigned short c);

/* One step of the end of the duel: special win screens and the result, then the result prompt. In
 * a linked duel on a remote player's turn it only waits for the result. Returns 1 when done. */
int Ov002_RunDuelResultStep(void) {
    int player = DUEL_INFO.localPlayer;

    if (Ov002_IsPromptBusy()) {
        return 0;
    }
    switch (DUEL.stepState) {
    case 0:
        if (DUEL.linked != 0 && PLAYER_TYPE[DUEL.turnPlayer] == REMOTE_PLAYER) {
            DUEL.stepState = 2;
            return 0;
        }
        if (DUEL.players[0].result == RESULT_EXODIA || DUEL.players[1].result == RESULT_EXODIA) {
            Ov002_QueueCommand(
                    ((DUEL.players[player & 1].result == RESULT_EXODIA ? player : 1 - player)
                                    ? DUEL_CMD_PLAYER_BIT
                                    : 0) |
                            DUEL_CMD_SHOW_EXODIA_WIN,
                    0, 0, 0);
        }
        if (DUEL.players[0].result == RESULT_DESTINY_BOARD ||
                DUEL.players[1].result == RESULT_DESTINY_BOARD) {
            Ov002_QueueCommand(
                    ((DUEL.players[player & 1].result == RESULT_DESTINY_BOARD ? player : 1 - player)
                                    ? DUEL_CMD_PLAYER_BIT
                                    : 0) |
                            DUEL_CMD_SHOW_DESTINY_BOARD_WIN,
                    0, 0, 0);
        }
        if (DUEL.players[0].result == RESULT_FINAL_COUNTDOWN ||
                DUEL.players[1].result == RESULT_FINAL_COUNTDOWN) {
            Ov002_QueueCommand(
                    ((DUEL.players[player & 1].result == RESULT_FINAL_COUNTDOWN ? player
                                                                                : 1 - player)
                                    ? DUEL_CMD_PLAYER_BIT
                                    : 0) |
                            DUEL_CMD_SHOW_FINAL_COUNTDOWN_WIN,
                    0, 0, 0);
        }
        Ov002_QueueCommand((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SHOW_DUEL_RESULT,
                DUEL.winner, DUEL.players[0].result, DUEL.players[1].result);
        DUEL.stepState++;
        break;
    case 1:
        if (COMMAND_QUEUE.count == 0) {
            if (DUEL.linked != 0) {
                Ov002_SendShortLinkMessage(LINK_RESULT, (unsigned short)DUEL.winner, 0, 0);
            }
            Ov002_ShowResultPrompt();
            DUEL.stepState++;
        }
        break;
    case 2:
        if (DUEL.linked == 0 || LINK_BUFFER.resultReady) {
            return 1;
        }
        break;
    }
    return 0;
}
