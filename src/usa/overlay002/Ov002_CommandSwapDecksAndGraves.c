#include "../game/ov002_command.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"

#include "../game/ov002_screen_command.h"

void Ov002_CommandSwapDecksAndGraves(void) {
    int i;

    switch (COMMAND_QUEUE.step) {
    case 0:
        Ov002_SwapDeckAndGrave(0);
        Ov002_SwapDeckAndGrave(1);
        COMMAND_QUEUE.step++;
        break;
    case 1:
        for (i = 0; i < 2; i++) {
            Ov002_StartScreenCommand(0x14, i, DECK, 0);
            Ov002_StartScreenCommand(0x14, i, GRAVE, 0);
        }
        COMMAND_QUEUE.active = 0;
        break;
    default:
        break;
    }
}
