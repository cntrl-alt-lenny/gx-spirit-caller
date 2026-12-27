#include "game/ov002_command.h"

struct Ov002Cd73c {
    char _pad0[4];
    int localPlayer;
    char _pad1[0x228 - 8];
    int result;
};
extern struct Ov002Cd73c data_ov002_022cd73c;

extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

/* Winner codes 1 and 2 are relative to the console that sent the result. */
void Ov002_CommandShowDuelResult(void) {
    int sender = COMMAND_PLAYER;
    int winner = COMMAND.a;

    if (COMMAND_QUEUE.step == 0) {
        int localPlayer = data_ov002_022cd73c.localPlayer;
        int remotePlayer = localPlayer ^ 1;
        int resultPlayer;

        if (sender == remotePlayer) {
            switch (winner) {
            case 1:
                winner = 2;
                break;
            case 2:
                winner = 1;
                break;
            }
            DUEL.winner = winner;
            DUEL.players[0].result = COMMAND.b;
            DUEL.players[1].result = COMMAND.c;
        }

        {
            int result;
            if (winner == 2) {
                resultPlayer = remotePlayer & 1;
                result = DUEL.players[resultPlayer].result;
            } else {
                resultPlayer = localPlayer & 1;
                result = DUEL.players[resultPlayer].result;
            }
            data_ov002_022cd73c.result = result;
            Ov002_StartScreenCommand(2, winner, result, 0);
        }

        COMMAND_QUEUE.step += 1;
        return;
    }

    if (Ov002_IsScreenCommandBusy(2) == 0) {
        COMMAND_QUEUE.active = 0;
    }
}
