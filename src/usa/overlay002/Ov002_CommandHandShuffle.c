#include "../game/ov002_command.h"

extern char gOv002_Duel_PlayerFlags[];

extern int Ov002_ShuffleClosedHand(int player);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

void Ov002_CommandHandShuffle(void) {
    int player = COMMAND_PLAYER;
    u32 seed = COMMAND.a | (COMMAND.b << 16);

    switch (COMMAND_QUEUE.step) {
    case 0:
        if (Ov002_IsScreenCommandBusy(-1) != 0) {
            return;
        }
        DUEL.randomSeed = seed;
        if (Ov002_ShuffleClosedHand(player) != 0) {
            Ov002_StartScreenCommand(0x10, player, 0, 0);
        }
        *(u32 *)(gOv002_Duel_PlayerFlags + (player & 1) * (int)sizeof(Ov002Player)) &= ~4;
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x10) != 0) {
            return;
        }
        COMMAND_QUEUE.active = 0;
        return;
    default:
        break;
    }
}
