#include "game/ov002_command.h"
#include "game/ov002_screen.h"
#include "game/ov002_turn.h"

/* The result that Ov002_EndDuelWithPlayerLoss sends. */
enum { RESULT_PLAYER_LOSS = 11 };

/* The definition takes the last three as one structure; with that the calls here do not match. */
extern int Ov002_StartScreenCommand(int command, int a, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

/* COMMAND.a is the reason, RESULT_... It is stored as the result of the other player, who wins. */
void Ov002_CommandLoseDuel(void) {
    int loser = COMMAND_PLAYER;
    int result = COMMAND.a;

    switch (COMMAND_QUEUE.step) {
    case 0:
        if (result != RESULT_PLAYER_LOSS) {
            Ov002_StartScreenCommand(SCREEN_SURRENDER, loser, result, 0);
        }
        Ov002_StartScreenCommand(SCREEN_SET_LIFE, loser, 0, 0);
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (result != RESULT_PLAYER_LOSS && Ov002_IsScreenCommandBusy(SCREEN_SURRENDER) != 0) {
            return;
        }
        DUEL.players[loser & 1].lifePoints = 0;
        DUEL.players[(1 - loser) & 1].result = result;
        DUEL.over = 1;
        DUEL.winner = loser == DUEL_INFO.localPlayer ? WIN_OTHER : WIN_LOCAL;
        DUEL_INFO.result = result;
        COMMAND_QUEUE.active = 0;
        break;
    }
}
