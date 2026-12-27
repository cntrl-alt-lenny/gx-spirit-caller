#include "../game/ov002_command.h"

extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

void Ov002_CommandShowTimeUp(void) {
    unsigned short notice = COMMAND.a;

    if (COMMAND_QUEUE.step == 0) {
        if (notice == 0) {
            DUEL.timeUpTurn = DUEL.turnCount;
        }
        Ov002_StartScreenCommand(0x3d, notice, 0, 0);
        COMMAND_QUEUE.step++;
    } else {
        if (Ov002_IsScreenCommandBusy(0x3d) == 0) {
            COMMAND_QUEUE.active = 0;
        }
    }
}
