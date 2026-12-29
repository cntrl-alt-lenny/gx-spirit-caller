#include "../game/ov002_player_fields.h"
#include "../game/ov002_command.h"

#include "../game/ov002_screen_command.h"

void Ov002_CommandSetPlayerFlag(void) {
    int player = COMMAND_PLAYER;
    u16 enabled = COMMAND.b;
    u16 bit = COMMAND.a;

    if (enabled != 0) {
        int *flags = (int *)((char *)gOv002_Duel_PlayerFlags + (player & 1) * (int)sizeof(Ov002Player));
        *flags = *flags | (1 << bit);
    } else {
        int *flags = (int *)((char *)gOv002_Duel_PlayerFlags + (player & 1) * (int)sizeof(Ov002Player));
        *flags = *flags & ~(1 << bit);
    }
    Ov002_StartScreenCommand(0x24, 0, 0, 0);
    COMMAND_QUEUE.active = 0;
}
