#include "ov002_core.h"

extern int Card_IsMonster(int arg1);
extern int Ov002_GetSlotCardId(int self, int playerRow);

int Ov002_CountEnabledCardsWithCounter(int self, int arg1, int arg2) {
    int lo;
    int hi;
    int playerRow;
    int count;
    unsigned char *row;
    unsigned int f40;
    unsigned short f38;
    int check;

    count = 0;

    if (Card_IsMonster(arg1) != 0) {
        lo = count;
        hi = 4;
    } else {
        lo = 5;
        hi = 10;
    }

    if (lo <= hi) {
        row = data_ov002_022cf16c + (self & 1) * 0x868 + lo * 20;
        playerRow = lo;
        do {
            check = Ov002_GetSlotCardId(self, playerRow);
            if (check == arg1) {
                f40 = *(unsigned int *)(row + 0x40);
                f38 = *(unsigned short *)(row + 0x38);
                if ((f38 & ~((f40 >> 6) & 1) & ~(((f40 >> 1) | (f40 >> 2)) & 1)) != 0) {
                    if (arg2 == *(int *)(row + 0x3c)) {
                        count++;
                    }
                }
            }
            playerRow++;
            row += 0x14;
        } while (playerRow <= hi);
    }

    return count;
}
