#include "../game/ov002_command.h"

extern int Ov002_StartScreenCommand(int command, int args, int b, int c);

void Ov002_CommandShowTributeSlot(void) {
    int player = (COMMAND.p & DUEL_CMD_PLAYER_BIT) ? 1 : 0;
    int slotIndex = COMMAND.a;
    Ov002CardWord *card = &SLOT(player, slotIndex).card;

    Ov002_StartScreenCommand(0x28, player, slotIndex, card->player + (card->index << 1));
    COMMAND_QUEUE.active = 0;
}
