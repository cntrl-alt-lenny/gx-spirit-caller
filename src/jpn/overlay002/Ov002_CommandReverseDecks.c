#include "../game/ov002_command.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"

#include "../game/ov002_screen_command.h"

void Ov002_CommandReverseDecks(void) {
    unsigned short reversed = COMMAND.a;

    if (COMMAND_QUEUE.step != 0) {
        return;
    }

    Ov002_SetDuelFlag(2, reversed);
    Ov002_ReverseDeck(0);
    Ov002_ReverseDeck(1);
    Ov002_StartScreenCommand(0x14, 0, DECK, 0);
    Ov002_StartScreenCommand(0x14, 1, DECK, 0);
    COMMAND_QUEUE.active = 0;
}
