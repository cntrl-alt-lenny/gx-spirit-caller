#include "../game/ov002_command.h"

extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

/* Screen 0x2f takes the link number during chain resolution. */
void Ov002_CommandShowResolvingLink(void) {
    int player = COMMAND_PLAYER;
    int step = COMMAND_QUEUE.step;
    u16 location = COMMAND.a;
    u16 linkNumber = COMMAND.b;

    if (step == 0) {
        Ov002_StartScreenCommand(0x2f, player, location, linkNumber);
        COMMAND_QUEUE.step++;
    } else {
        if (Ov002_IsScreenCommandBusy(0x2f) == 0) {
            COMMAND_QUEUE.active = 0;
        }
    }
}
