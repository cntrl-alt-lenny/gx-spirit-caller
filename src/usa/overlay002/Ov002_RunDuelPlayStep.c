#include "../game/ov002_turn.h"

extern int Ov002_IsAtEndOfStoredCommandsStub(void);
extern int Ov002_IsPromptBusy(void);
extern int Ov002_RunFieldSelectionScreen(void);
extern int Ov002_RunPlayerRequest(void);
extern int Ov002_RunSummon(void);
extern int Ov002_RunSelectedAction(void);
extern int Ov002_RunChainsAndEvents(void);
extern int Ov002_DecideDuelWinner(void);
extern int Ov002_RunRemoteTurn(void);
extern int Ov002_RunTurnStep(void);

/* Service one busy handler at a time. Only an idle duel can advance the turn. */
int Ov002_RunDuelPlayStep(void) {
    int busy;
    int firstPlayerType = DUEL_INFO.playerType[0];
    int turnPlayer = TURN.turnPlayer;

    if (firstPlayerType == 3) {
        return Ov002_IsAtEndOfStoredCommandsStub();
    }

    if (TURN.linked != 0) {
        if (LINK_BUFFER.resultReady) {
            goto finished;
        }
    }
    if (TURN.over != 0) {
        goto finished;
    }
    goto play;

finished:
    return 1;

play:
    busy = Ov002_IsPromptBusy();
    if (busy == 0) {
        busy = Ov002_RunFieldSelectionScreen();
    }
    if (busy == 0) {
        busy = Ov002_RunPlayerRequest();
    }
    if (busy == 0) {
        busy = Ov002_RunSummon();
    }
    if (busy == 0) {
        busy = Ov002_RunSelectedAction();
    }
    if (busy == 0) {
        busy = Ov002_RunChainsAndEvents();
    }

    TURN.idle = (busy == 0);
    if (busy != 0) {
        return 0;
    }

    if (Ov002_DecideDuelWinner() != 0) {
        return 1;
    }

    if (PLAYER_TYPE[turnPlayer] == REMOTE_PLAYER) {
        Ov002_RunRemoteTurn();
    } else {
        Ov002_RunTurnStep();
    }
    return 0;
}
