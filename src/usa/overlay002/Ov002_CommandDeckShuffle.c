#include "../game/ov002_command.h"

extern unsigned int data_ov002_022cf09c[];

extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);
extern void Ov002_ShuffleDeck(int side);

void Ov002_CommandDeckShuffle(void) {
    int player;
    int step;
    unsigned int low;
    unsigned int high;
    unsigned int seed;

    player = COMMAND_PLAYER;
    low = COMMAND.a;
    high = COMMAND.b;
    step = COMMAND_QUEUE.step;
    seed = low | (high << 16);

    switch (step) {
    case 0:
        if (*(unsigned int *)((char *)data_ov002_022cf09c +
                              (player & 1) * (int)sizeof(Ov002Player)) < 2) {
            COMMAND_QUEUE.active = 0;
            return;
        }
        Ov002_StartScreenCommand(0x13, player, 0, 0);
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x13) != 0) {
            return;
        }
        DUEL.randomSeed = seed;
        Ov002_ShuffleDeck(player);
        Ov002_StartScreenCommand(0x14, player, DECK, 0);
        COMMAND_QUEUE.active = 0;
        break;
    }
}
