/* Unlike the European version, this one does not copy the result to DUEL_INFO.result here. */
#include "../game/ov002_duel_info.h"
#include "../game/ov002_command.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_screen.h"
#include "../game/ov002_turn.h"

#include "../game/ov002_screen_command.h"

/* WIN_LOCAL and WIN_OTHER are relative to the console that sent the result. */
void Ov002_CommandShowDuelResult(void) {
    int sender = COMMAND_PLAYER;
    int winner = COMMAND.a;

    if (COMMAND_QUEUE.step == 0) {
        int localPlayer = gOv002_DuelInfo.localPlayer;
        int remotePlayer = localPlayer ^ 1;
        int resultPlayer;

        if (sender == remotePlayer) {
            switch (winner) {
            case WIN_LOCAL:
                winner = WIN_OTHER;
                break;
            case WIN_OTHER:
                winner = WIN_LOCAL;
                break;
            }
            DUEL.winner = winner;
            DUEL.players[0].result = COMMAND.b;
            DUEL.players[1].result = COMMAND.c;
        }

        {
            int result;
            if (winner == WIN_OTHER) {
                resultPlayer = remotePlayer & 1;
                result = DUEL.players[resultPlayer].result;
            } else {
                resultPlayer = localPlayer & 1;
                result = DUEL.players[resultPlayer].result;
            }
            Ov002_StartScreenCommand(SCREEN_RESULT, winner, result, 0);
        }

        COMMAND_QUEUE.step += 1;
        return;
    }

    if (Ov002_IsScreenCommandBusy(SCREEN_RESULT) == 0) {
        COMMAND_QUEUE.active = 0;
    }
}
