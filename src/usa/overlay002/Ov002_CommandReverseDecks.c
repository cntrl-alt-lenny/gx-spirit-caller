#include "../game/ov002_command.h"

extern void Ov002_SetDuelFlag(int bit, int set);
extern void Ov002_ReverseDeck(int player);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);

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
