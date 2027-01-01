#include "game/cartridge_slot.h"
#include "game/pxi_callbacks.h"

extern int PXI_SendWordByFifo(int tag, int data, int flag);
extern void WaitByLoop(int count);
/* Sends a word about the cartridge to the other processor, again and again until it goes out. */
void Cartridge_SendFifoWord(int word) {
    if (PXI_SendWordByFifo(PXI_TAG_CARTRIDGE, word, 0) == 0) {
        return;
    }
    do {
        WaitByLoop(1);
    } while (PXI_SendWordByFifo(PXI_TAG_CARTRIDGE, word, 0) != 0);
}
