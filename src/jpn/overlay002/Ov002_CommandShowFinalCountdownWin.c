#include "../game/ov002_command.h"

extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

void Ov002_CommandShowFinalCountdownWin(void) {
    int winner = COMMAND_PLAYER;

    if (COMMAND_QUEUE.step == 0) {
        Ov002_StartScreenCommand(0x3c, winner, 0, 0);
        COMMAND_QUEUE.step += 1;
    } else {
        if (Ov002_IsScreenCommandBusy(0x3c) == 0) {
            COMMAND_QUEUE.active = 0;
        }
    }
}
