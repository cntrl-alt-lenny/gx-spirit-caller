#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_command.h"
#include "../game/ov002_field_selection.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_summon.h"

/* Service one busy handler at a time. Only an idle duel can advance the turn. */
int Ov002_RunDuelPlayStep(void) {
    int busy;
    int firstPlayerType = DUEL_INFO.playerType[0];
    int turnPlayer = TURN.turnPlayer;

    if (firstPlayerType == 3) {
        return Ov002_IsAtEndOfStoredCommandsStub();
    }

    if ((TURN.linked != 0 && LINK_BUFFER.resultReady) || TURN.over != 0) {
        return 1;
    }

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
