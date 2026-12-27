#include "../game/ov002_command.h"

extern int Ov002_StartScreenCommand(int command, int args, int b, int c);

void Ov002_CommandSetDuelFlag(void) {
    u16 enabled = COMMAND.b;
    u16 bit = COMMAND.a;

    if (enabled != 0) {
        DUEL.flags = DUEL.flags | (1 << bit);
    } else {
        DUEL.flags = DUEL.flags & ~(1 << bit);
    }
    Ov002_StartScreenCommand(0x24, 0, 0, 0);
    COMMAND_QUEUE.active = 0;
}
