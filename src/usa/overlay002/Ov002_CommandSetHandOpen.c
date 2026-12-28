#include "../game/ov002_command.h"

extern char gOv002_Duel_PlayerFlags[];
extern void Ov002_SetPlayerFlag(int player, int bit, int enabled);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

void Ov002_CommandSetHandOpen(void) {
    int player = COMMAND_PLAYER;
    int open = COMMAND.a;

    switch (COMMAND_QUEUE.step) {
    case 0:
        Ov002_SetPlayerFlag(player, 1, open);
        Ov002_StartScreenCommand(0x12, player, open, 0);
        if (open != 0) {
            *(int *)(gOv002_Duel_PlayerFlags + (player & 1) * (int)sizeof(Ov002Player)) |= 4;
        }
        COMMAND_QUEUE.step += 1;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x12) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
