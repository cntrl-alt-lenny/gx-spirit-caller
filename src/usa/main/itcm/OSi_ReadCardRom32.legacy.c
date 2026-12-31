#include "../../game/cartridge_slot.h"

typedef unsigned char u8;
typedef unsigned int u32;
typedef volatile unsigned char vu8;
typedef volatile unsigned int vu32;

#define CARD_MASTER_CNT (*(vu8 *)0x040001a1)
#define CARD_CNT        (*(vu32 *)0x040001a4)
#define CARD_CMD(n)     (*(vu8 *)(0x040001a8 + (n)))
#define CARD_DATA       (*(vu32 *)0x04100010)
#define ROM_HEADER_CARD_CNT (*(vu32 *)0x027ffe60) /* CARD_CNT as the ROM's header gives it */

#define CARD_BUSY 0x80000000       /* of CARD_CNT */
#define CARD_WORD_READY 0x00800000 /* of CARD_CNT */
#define CARD_READ_DATA 0xb7        /* the command */
#define ROM_PAGE 0x200

/* Reads `size` bytes of the card's ROM by polling the card registers, a page at a time. The words
 * of a page that lie outside the range are read and dropped. `source`, `destination` and `size`
 * are taken to be multiples of 4: only whole words are stored. */
void OSi_ReadCardRom32(u32 source, void *destination, int size) {
    u32 control = (ROM_HEADER_CARD_CNT & ~0x07000000) | 0xa1000000;
    int offset = -(int)(source & (ROM_PAGE - 1)); /* into `destination` */

    while (CARD_CNT & CARD_BUSY) {}
    CARD_MASTER_CNT = 0x80;
    for (source += offset; offset < size; source += ROM_PAGE) {
        CARD_CMD(0) = CARD_READ_DATA;
        CARD_CMD(1) = source >> 24;
        CARD_CMD(2) = source >> 16;
        CARD_CMD(3) = source >> 8;
        CARD_CMD(4) = source;
        CARD_CMD(5) = 0;
        CARD_CMD(6) = 0;
        CARD_CMD(7) = 0;
        CARD_CNT = control;
        {
            u32 status;
            do {
                status = CARD_CNT;
                if (status & CARD_WORD_READY) {
                    u32 data = CARD_DATA;
                    if (offset >= 0 && offset < size) {
                        *(u32 *)((u32)destination + offset) = data;
                    }
                    offset += 4;
                }
            } while (status & CARD_BUSY);
        }
    }
}
