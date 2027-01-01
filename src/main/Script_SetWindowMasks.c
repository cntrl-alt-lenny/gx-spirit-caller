#include "game/hw_registers.h"
#include "game/script_objects.h"

/* Writes the plane masks of the effect into WININ and WINOUT of its engine. */
int Script_SetWindowMasks(ScriptEffect *effect) {
    u16 *reg;

    switch (effect->window) {
    case 0:
        reg = (u16 *)REG_ADDR_WININ;
        reg[0] = (reg[0] & ~0x3f) | effect->windowInside | 0x20;
        reg[1] = (reg[1] & ~0x3f) | effect->windowOutside | 0x20;
        break;
    case 1:
        reg = (u16 *)REG_ADDR_WININ;
        reg[0] = (reg[0] & ~0x3f00) | (effect->windowInside << 8) | 0x2000;
        reg[1] = (reg[1] & ~0x3f) | effect->windowOutside | 0x20;
        break;
    case 2:
        reg = (u16 *)REG_ADDR_DB_WININ;
        reg[0] = (reg[0] & ~0x3f) | effect->windowInside | 0x20;
        reg[1] = (reg[1] & ~0x3f) | effect->windowOutside | 0x20;
        break;
    case 3:
        reg = (u16 *)REG_ADDR_DB_WININ;
        reg[0] = (reg[0] & ~0x3f00) | (effect->windowInside << 8) | 0x2000;
        reg[1] = (reg[1] & ~0x3f) | effect->windowOutside | 0x20;
        break;
    }
    return 1;
}
