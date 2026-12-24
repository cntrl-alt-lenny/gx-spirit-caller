/* Ov002_CommandSetSlotFlag: feed the ce950 high-bit flag + unk2/4/6 to Ov002_WriteSlotFlag,
 * post a 0x24 event, and clear ce950.unk80C. */
#include "ov002_core.h"
extern void Ov002_WriteSlotFlag(int f, int a, int b, int c);

void Ov002_CommandSetSlotFlag(void) {
    int f = (*(unsigned short *)data_ov002_022ce950 & 0x8000) ? 1 : 0;
    Ov002_WriteSlotFlag(f, *(unsigned short *)(data_ov002_022ce950 + 2),
                        *(unsigned short *)(data_ov002_022ce950 + 4),
                        *(unsigned short *)(data_ov002_022ce950 + 6));
    func_ov002_0229ade0(0x24, 0, 0, 0);
    *(int *)(data_ov002_022ce950 + 0x80C) = 0;
}
