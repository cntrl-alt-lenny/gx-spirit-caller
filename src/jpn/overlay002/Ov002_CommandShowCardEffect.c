#include "../game/ov002_command.h"

extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

void Ov002_CommandShowCardEffect(void) {
    int player = COMMAND_PLAYER;
    int cardId = COMMAND.a;

    switch (COMMAND_QUEUE.step) {
    case 0:
        Ov002_StartScreenCommand(0x43, player, cardId, 0);
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x43) != 0) {
            return;
        }
        Ov002_StartScreenCommand(0x20, (player & 1) | 0x20, cardId, 0);
        COMMAND_QUEUE.step++;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(0x20) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
