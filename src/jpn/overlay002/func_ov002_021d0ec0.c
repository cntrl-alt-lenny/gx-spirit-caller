/* Unlike the European version, this one does not copy the result to DUEL_INFO.result here. */
#include "../game/ov002_duel_info.h"
#include "../game/ov002_command.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_screen.h"

#include "../game/ov002_screen_command.h"

/* Winner codes 1 and 2 are relative to the console that sent the result. */
void Ov002_CommandShowDuelResult(void) {
    int sender = COMMAND_PLAYER;
    int winner = COMMAND.a;

    if (COMMAND_QUEUE.step == 0) {
        int localPlayer = gOv002_DuelInfo.localPlayer;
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
            Ov002_StartScreenCommand(2, winner, result, 0);
        }

        COMMAND_QUEUE.step += 1;
        return;
    }

    if (Ov002_IsScreenCommandBusy(2) == 0) {
        COMMAND_QUEUE.active = 0;
    }
}
