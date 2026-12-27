#include "../game/ov002_turn.h"

typedef int (*DuelStep)(void);
extern DuelStep data_ov002_022ca888[];
extern int Ov002_ReceiveLinkMessage(void);
extern int Ov002_RunCommandQueue(void);

/* Drain commands first. Advancing the duel clears stepState but preserves turnStep. */
int Ov002_RunDuelStep(void) {
    if (data_ov002_022ca888[DUEL.duelStep] != 0) {
        if (DUEL.linked != 0) {
            if (Ov002_ReceiveLinkMessage() == 0) {
                return 1;
            }
        }
        if (Ov002_RunCommandQueue() == 0) {
            if (data_ov002_022ca888[DUEL.duelStep]() != 0) {
                DUEL.duelStep++;
                DUEL.stepState = 0;
            }
        }
        return 0;
    }
    DUEL_INFO.winner = DUEL.winner;
    if (DUEL.winner == WIN_OTHER) {
        DUEL_INFO.result = DUEL.players[(DUEL_INFO.localPlayer ^ 1) & 1].result;
    } else {
        DUEL_INFO.result = DUEL.players[DUEL_INFO.localPlayer & 1].result;
    }
    return 1;
}
