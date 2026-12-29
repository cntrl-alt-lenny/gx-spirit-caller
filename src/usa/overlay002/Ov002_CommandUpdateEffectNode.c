#include "../game/ov002_command.h"

extern void Ov002_UpdateEffectNode(int player, int slot, int index, int kind, int value);

#include "../game/ov002_screen_command.h"

void Ov002_CommandUpdateEffectNode(void) {
    int player = (COMMAND.p & DUEL_CMD_PLAYER_BIT) ? 1 : 0;
    int slotAndNode = COMMAND.a;

    Ov002_UpdateEffectNode(player, (unsigned char)slotAndNode, (unsigned char)(slotAndNode >> 8),
            COMMAND.b, COMMAND.c);
    Ov002_StartScreenCommand(0x24, 0, 0, 0);
    COMMAND_QUEUE.active = 0;
}
