#include "../game/ov002_command.h"

extern int Ov002_NextDuelRandom15(void);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

void Ov002_CommandShowCoinTosses(void) {
    int player;
    unsigned short choices;
    int state;
    unsigned short source;
    int tossCount;
    int calledSide;
    unsigned short results;
    u16 packedSource;
    u16 packedChoices;

    player = COMMAND_PLAYER;
    choices = COMMAND.b;
    state = COMMAND_QUEUE.step;
    tossCount = choices & 0xff;
    source = COMMAND.a;
    calledSide = (choices >> 8) & 0xff;
    results = COMMAND.c;

    if (state == 0) {
        Ov002_NextDuelRandom15();
        packedSource = (u16)((u8)player | ((u8)source << 8));
        packedChoices = (u16)((u8)tossCount | ((u8)calledSide << 8));
        Ov002_StartScreenCommand(0x37, packedSource, packedChoices, results);
        COMMAND_QUEUE.step = COMMAND_QUEUE.step + 1;
        return;
    }

    if (Ov002_IsScreenCommandBusy(0x37) == 0) {
        COMMAND_QUEUE.active = 0;
    }
}
