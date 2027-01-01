#include "game/cartridge_slot.h"
#include "game/pxi_callbacks.h"
#include <nitro/pxi.h>

/* Tells the other processor that a card was pulled out; waits `count` rounds of a loop between two
 * tries. */
void Cartridge_SendPxiWord(int word, int count) {
    if (PXI_SendWordByFifo(PXI_TAG_CARD_PULLED_OUT, word, 0) == 0) {
        return;
    }
    do {
        WaitByLoop(count);
    } while (PXI_SendWordByFifo(PXI_TAG_CARD_PULLED_OUT, word, 0) != 0);
}
