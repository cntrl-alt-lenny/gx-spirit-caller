#include "game/cartridge_slot.h"
#include "game/hw_registers.h"

typedef unsigned int u32;
typedef volatile unsigned int vu32;

#define ROM_HEADER_CARD_CNT (*(vu32 *)0x027ffe60) /* REG_ROMCTRL as the ROM's header gives it */

#define CARD_READ_DATA 0xb7        /* the command */
#define ROM_PAGE 0x200

/* Reads `size` bytes of the card's ROM by polling the card registers, a page at a time. The words
 * of a page that lie outside the range are read and dropped. `source`, `destination` and `size`
 * are taken to be multiples of 4: only whole words are stored. */
void OSi_ReadCardRom32(u32 source, void *destination, int size) {
    u32 control = (ROM_HEADER_CARD_CNT & ~0x07000000) | 0xa1000000;
    int offset = -(int)(source & (ROM_PAGE - 1)); /* into `destination` */

    while (REG_ROMCTRL & ROMCTRL_BUSY) {}
    REG_AUXSPICNT_H = 0x80;
    for (source += offset; offset < size; source += ROM_PAGE) {
        REG_CARD_COMMAND(0) = CARD_READ_DATA;
        REG_CARD_COMMAND(1) = source >> 24;
        REG_CARD_COMMAND(2) = source >> 16;
        REG_CARD_COMMAND(3) = source >> 8;
        REG_CARD_COMMAND(4) = source;
        REG_CARD_COMMAND(5) = 0;
        REG_CARD_COMMAND(6) = 0;
        REG_CARD_COMMAND(7) = 0;
        REG_ROMCTRL = control;
        {
            u32 status;
            do {
                status = REG_ROMCTRL;
                if (status & ROMCTRL_DATA_READY) {
                    u32 data = REG_CARD_DATA;
                    if (offset >= 0 && offset < size) {
                        *(u32 *)((u32)destination + offset) = data;
                    }
                    offset += 4;
                }
            } while (status & ROMCTRL_BUSY);
        }
    }
}
