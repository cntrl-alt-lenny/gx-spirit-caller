/* Cartridge_GetHeaderCopy: return const pointer 0x27ffa80. */

#include "../game/cartridge_slot.h"

void *Cartridge_GetHeaderCopy(void) {
    return (void *)0x27ffa80;
}
