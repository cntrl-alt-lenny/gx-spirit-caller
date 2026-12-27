#include "../game/ov002_command.h"

extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

void Ov002_CommandShowExodiaWin(void) {
    int winner = COMMAND_PLAYER;

    if (COMMAND_QUEUE.step == 0) {
        Ov002_StartScreenCommand(0x3a, winner, 0, 0);
        COMMAND_QUEUE.step++;
    } else {
        if (Ov002_IsScreenCommandBusy(0x3a) == 0) {
            COMMAND_QUEUE.active = 0;
        }
    }
}
