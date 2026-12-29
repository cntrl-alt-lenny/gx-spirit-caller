#include "../game/ov002_command.h"

extern char gOv002_HandCounts[];
extern long long _u32_div_f(unsigned int, unsigned int);
#include "../game/ov002_screen_command.h"

void Ov002_CommandCycleHandHighlight(void) {
    int side = (COMMAND.p & DUEL_CMD_PLAYER_BIT) ? 1 : 0;

    unsigned int handCount =
            *(unsigned int *)(gOv002_HandCounts + (side & 1) * (int)sizeof(Ov002Player));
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
