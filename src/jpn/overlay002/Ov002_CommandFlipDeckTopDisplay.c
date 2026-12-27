#include "../game/ov002_command.h"

extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

void Ov002_CommandFlipDeckTopDisplay(void) {
    int player;
    int step;
    int area;

    player = ((unsigned short)COMMAND.p & 0x8000) ? 1 : 0;
    step = COMMAND_QUEUE.step;
    area = (unsigned short)COMMAND.a;
    switch (step) {
    case 0:
        Ov002_StartScreenCommand(0x15, player, area, 0);
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x15) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
