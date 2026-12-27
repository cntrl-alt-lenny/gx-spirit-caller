#include "../game/ov002_command.h"

extern void Ov002_WriteSlotFlag(int player, int slot, int bit, int enabled);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);

void Ov002_CommandClearSlotFlagOne(void) {
    int player = (COMMAND.p & DUEL_CMD_PLAYER_BIT) ? 1 : 0;
    int slot = (unsigned char)COMMAND.a;
    Ov002Slot *card = &SLOT(player, slot);

    if (card->card.id != 0) {
        card->serial = ++DUEL.serial;
        Ov002_WriteSlotFlag(player, slot, 1, 0);
        Ov002_StartScreenCommand(0x24, 0, 0, 0);
    }
    COMMAND_QUEUE.active = 0;
}
