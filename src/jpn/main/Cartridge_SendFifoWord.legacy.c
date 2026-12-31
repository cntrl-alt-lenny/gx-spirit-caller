#include "../game/cartridge_slot.h"

extern int PXI_SendWordByFifo(int tag, int data, int flag);
extern void WaitByLoop(int count);
void Cartridge_SendFifoWord(int arg) {
    if (PXI_SendWordByFifo(13, arg, 0) == 0) {
        return;
    }
    do {
        WaitByLoop(1);
    } while (PXI_SendWordByFifo(13, arg, 0) != 0);
}
