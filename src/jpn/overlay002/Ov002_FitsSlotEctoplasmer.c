#include "ov002_core.h"
extern char data_ov002_022cf0c4[];
extern int Ov002_CanTribute(int self, int player, int slot);

int Ov002_FitsSlotEctoplasmer(int unused0, int side, int idx) {
    if (Ov002_CanTribute(D016C->f_cec, side, idx) == 0) return 0;
    char *row = data_ov002_022cf0c4 + (side & 1) * 0x868;
    return *(unsigned short *)(row + idx * 0x14) != 0;
}
