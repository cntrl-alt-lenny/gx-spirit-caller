#include "../game/ov002_command.h"

#include "../game/ov002_screen_command.h"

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
