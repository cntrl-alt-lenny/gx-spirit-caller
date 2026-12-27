#include "../game/ov002_command.h"

extern char data_ov002_022cf0a0[];
extern char data_ov002_022cf0a8[];
extern unsigned int Ov002_FindCard(int copy);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_FindInRemoved(unsigned int a, unsigned int b);
extern void Ov002_MoveGraveCopyToEnd(int player, unsigned short id);
extern void Ov002_MoveRemovedCopyToEnd(int player, unsigned short id);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

void Ov002_CommandHighlightCard(void) {
    int player = COMMAND_PLAYER;
    int area;
    int copy = COMMAND.b;

    area = COMMAND.a;
    int index;
    if (copy == 0) {
        index = 0;
    } else {
        index = (unsigned short)(Ov002_FindCard(copy) >> 16);
    }
    switch (COMMAND_QUEUE.step) {
    case 0:
        if (area == GRAVE) {
            if (Ov002_FindInGrave(player, copy) !=
                    *(int *)(data_ov002_022cf0a0 + (player & 1) * (int)sizeof(Ov002Player)) - 1) {
                Ov002_MoveGraveCopyToEnd(player, (unsigned short)copy);
                Ov002_StartScreenCommand(0x16, player, area, copy);
            }
        }
        if (area == REMOVED) {
            if (Ov002_FindInRemoved(player, copy) !=
                    *(int *)(data_ov002_022cf0a8 + (player & 1) * (int)sizeof(Ov002Player)) - 1) {
                Ov002_MoveRemovedCopyToEnd(player, (unsigned short)copy);
                Ov002_StartScreenCommand(0x16, player, area, copy);
            }
        }
        COMMAND_QUEUE.step = COMMAND_QUEUE.step + 1;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x16) != 0) {
            return;
        }
        Ov002_StartScreenCommand(7, player, area, index);
        COMMAND_QUEUE.step = COMMAND_QUEUE.step + 1;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(7) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
