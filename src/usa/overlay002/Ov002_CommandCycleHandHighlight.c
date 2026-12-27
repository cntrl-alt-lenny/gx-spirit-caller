#include "../game/ov002_command.h"

extern char data_ov002_022cf098[];
extern long long _u32_div_f(unsigned int, unsigned int);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);

void Ov002_CommandCycleHandHighlight(void) {
    int side = (COMMAND.p & DUEL_CMD_PLAYER_BIT) ? 1 : 0;

    unsigned int handCount =
            *(unsigned int *)(data_ov002_022cf098 + (side & 1) * (int)sizeof(Ov002Player));
    if (handCount < 2) {
        COMMAND_QUEUE.active = 0;
        return;
    }
    {
        unsigned int ticks = COMMAND_QUEUE.ticks;
        if (ticks > 0x20) {
            COMMAND_QUEUE.active = 0;
            return;
        }
        COMMAND_QUEUE.ticks = ticks + 1;
        {
            long long division = _u32_div_f(ticks >> 1, handCount);
            Ov002_StartScreenCommand(7, side, 0xb, (int)(division >> 32));
        }
    }
}
