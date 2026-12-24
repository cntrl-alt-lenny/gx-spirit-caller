/* Ov002_CommandSetSlotFlag: feed the ce870 high-bit flag + unk2/4/6 to Ov002_WriteSlotFlag,
 * post a 0x24 event, and clear ce870.unk80C. */
#include "ov002_core.h"
extern void Ov002_WriteSlotFlag(int f, int a, int b, int c);

void Ov002_CommandSetSlotFlag(void) {
    int f = (*(unsigned short *)data_ov002_022ce870 & 0x8000) ? 1 : 0;
    Ov002_WriteSlotFlag(f, *(unsigned short *)(data_ov002_022ce870 + 2),
                        *(unsigned short *)(data_ov002_022ce870 + 4),
                        *(unsigned short *)(data_ov002_022ce870 + 6));
    func_ov002_0229acd0(0x24, 0, 0, 0);
    *(int *)(data_ov002_022ce870 + 0x80C) = 0;
}
