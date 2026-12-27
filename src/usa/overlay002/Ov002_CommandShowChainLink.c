#include "../game/ov002_command.h"

extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);
extern void Ov002_UpdateDuelRecordMax(int id, int value);

void Ov002_CommandShowChainLink(void) {
    int player = COMMAND_PLAYER;
    unsigned int area = COMMAND.a;
    unsigned int linkNumber = COMMAND.b;

    if (COMMAND_QUEUE.step == 0) {
        Ov002_StartScreenCommand(0x2e, player, area, linkNumber);
        Ov002_UpdateDuelRecordMax(0x25, linkNumber);
        COMMAND_QUEUE.step++;
        return;
    }
    if (Ov002_IsScreenCommandBusy(0x2e) == 0) {
        COMMAND_QUEUE.active = 0;
    }
}
