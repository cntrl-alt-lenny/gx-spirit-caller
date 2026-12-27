#include "../game/ov002_command.h"

extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

/* Screen 0x3e is unhandled in EUR. The meaning of its arguments is unknown. */
void Ov002_CommandSendScreen3E(void) {
    int player = COMMAND_PLAYER;

    if (COMMAND_QUEUE.step == 0) {
        Ov002_StartScreenCommand(0x3e, player, COMMAND.a, COMMAND.b | (COMMAND.c << 16));
        COMMAND_QUEUE.step++;
    }
    if (Ov002_IsScreenCommandBusy(0x3e) == 0) {
        COMMAND_QUEUE.active = 0;
    }
}
