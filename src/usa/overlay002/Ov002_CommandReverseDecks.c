#include "../game/ov002_command.h"

extern void Ov002_SetDuelFlag(int bit, int set);
extern void func_ov002_021ba6e4(int idx);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);

void Ov002_CommandReverseDecks(void) {
    unsigned short reversed = COMMAND.a;

    if (COMMAND_QUEUE.step != 0) {
        return;
    }

    Ov002_SetDuelFlag(2, reversed);
    func_ov002_021ba6e4(0);
    func_ov002_021ba6e4(1);
    Ov002_StartScreenCommand(0x14, 0, DECK, 0);
    Ov002_StartScreenCommand(0x14, 1, DECK, 0);
    COMMAND_QUEUE.active = 0;
}
