#include "game/ov002_command.h"
#include "game/ov002_screen.h"

#include "game/ov002_screen_command.h"

void Ov002_CommandClearPendingActivation(void) {
    int player = (COMMAND.p & DUEL_CMD_PLAYER_BIT) ? 1 : 0;
    int slot = (unsigned char)COMMAND.a;
    Ov002Slot *card = &SLOT(player, slot);

    if (card->card.id != 0) {
        card->serial = ++DUEL.serial;
        Ov002_WriteSlotFlag(player, slot, SLOT_ACTIVATION_PENDING_BIT, 0);
        Ov002_StartScreenCommand(SCREEN_INVALIDATE_CARD_INFO, 0, 0, 0);
    }
    COMMAND_QUEUE.active = 0;
}
