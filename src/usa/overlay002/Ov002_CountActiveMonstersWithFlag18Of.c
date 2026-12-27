#include "ov002_core.h"

extern int Ov002_GetSlotCardId(int player, int slot);

int Ov002_CountActiveMonstersWithFlag18Of(int player, int want)
{
    int i;
    int count;
    char *row = data_ov002_022cf08c + (player & 1) * 0x868;
    int bit;

    count = 0;
    bit = player << 4;
    for (i = 0; i < 5; i++, row += 0x14, bit++) {
        int r = Ov002_GetSlotCardId(player, i);
        if (r == want) {
            u32 v = *(u32 *)(row + 0x40);
            u16 h = *(u16 *)(row + 0x38);
            if ((h & ~((v >> 6) & 1)) & ~(((v >> 1) | (v >> 2)) & 1)) {
                if ((v >> 18) & 1) {
                    if ((*(u32 *)(data_ov002_022d008c + 0xd4) & (1 << bit)) == 0)
                        count++;
                }
            }
        }
    }
    return count;
}
