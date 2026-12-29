/* Call the BIOS directly in Thumb mode without a stack frame. */

#include "game/cartridge_slot.h"

#pragma thumb on

asm void WaitByLoop(int count) {
    nofralloc
    swi 0x3
    bx  lr
}

#pragma thumb reset
