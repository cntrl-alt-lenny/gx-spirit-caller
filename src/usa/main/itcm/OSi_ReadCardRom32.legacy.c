/* Read `size` bytes of the card's ROM by polling the card registers, a 0x200-byte page at a
 * time. Words before `src` in its first page are read and dropped. */
typedef unsigned char u8;
typedef unsigned int u32;
typedef volatile unsigned char vu8;
typedef volatile unsigned int vu32;

#define CARD_MASTER_CNT (*(vu8 *)0x040001a1)
#define CARD_CNT        (*(vu32 *)0x040001a4)
#define CARD_CMD(n)     (*(vu8 *)(0x040001a8 + (n)))
#define CARD_DATA       (*(vu32 *)0x04100010)

void OSi_ReadCardRom32(u32 src, void *dest, int size) {
    u32 control = (*(vu32 *)0x027ffe60 & ~0x07000000) | 0xa1000000;
    int pos = -(int)(src & 0x1ff);

    while (CARD_CNT & 0x80000000) {}
    CARD_MASTER_CNT = 0x80;
    for (src += pos; pos < size; src += 0x200) {
        CARD_CMD(0) = 0xb7;
        CARD_CMD(1) = src >> 24;
        CARD_CMD(2) = src >> 16;
        CARD_CMD(3) = src >> 8;
        CARD_CMD(4) = src;
        CARD_CMD(5) = 0;
        CARD_CMD(6) = 0;
        CARD_CMD(7) = 0;
        CARD_CNT = control;
        {
            u32 status;
            do {
                status = CARD_CNT;
                if (status & 0x00800000) {
                    u32 data = CARD_DATA;
                    if (pos >= 0 && pos < size)
                        *(u32 *)((u32)dest + pos) = data;
                    pos += 4;
                }
            } while (status & 0x80000000);
        }
    }
}
